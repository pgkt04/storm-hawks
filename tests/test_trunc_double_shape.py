"""Synthetic CVTTSD2SI byte and graph evidence only; no guest values are evaluated."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import trunc_double_shape as shape
from emit import TEXT, Refuse


def fixture(dst=6, unique=0xabc0, pc=0x402468):
    raw = bytes((0xf2, 0x0f, 0x2c, 0x04 | dst << 3, 0x24))
    # Independent lists for each occurrence: mutating a definition must not
    # accidentally rewrite its use as well.
    ops = [['LOAD', ['unique', unique, 8], [['space', 'ram', 0], ['register', 16, 4]]],
           ['TRUNC', ['register', dst * 4, 4], [['unique', unique, 8]]]]
    return [pc, len(raw), 'CVTTSD2SI', ops], raw, b'\x04'


class TruncDoubleShape(unittest.TestCase):
    def refuse(self, row, raw, widths):
        with self.assertRaises(Refuse):
            shape.lower(row, raw, widths)

    def test_output_binds_destination_and_old_esp(self):
        # The 8-byte temporary is an opaque identity, not a fixed magic offset.
        for dst in range(8):
            for off, va in ((0, TEXT[0]), (0xfffffff8, TEXT[1] - 5)):
                with self.subTest(dst=dst, off=off):
                    self.assertEqual(shape.lower(*fixture(dst, off, va)),
                                     [f'sse32::cvttsd2si_mem(m,s,pc,{4 * dst},s.reg(16,4));'])

    def test_every_changed_encoding_bit_requires_new_evidence(self):
        row, raw, side = fixture()
        for pos, byte in enumerate(raw):
            for bit in range(8):
                bad = raw[:pos] + bytes([byte ^ (1 << bit)]) + raw[pos + 1:]
                with self.subTest(raw=bad.hex()):
                    self.refuse(row, bad, side)

    def test_neighboring_instructions_and_unreviewed_address_forms(self):
        row, raw, side = fixture()
        # Supply a self-consistent declared size, so the instruction evidence
        # itself must distinguish near neighbors of the same length.
        for altered in ('f30f2c3424', 'f20f2d3424', '660f2c3424', '0f2c3424', 'c5fb2c3424',
                        'f2480f2c3424', 'f2660f2c3424', '67f20f2c3424', 'f0f20f2c3424',
                        'f20f2ce4', 'f20f2c30', 'f20f2c742400', 'f20f2c3500000000',
                        'f20f2c3464', 'f20f2c3425', 'f20f2c', 'f20f2c342400'):
            b = bytes.fromhex(altered)
            with self.subTest(raw=altered):
                self.refuse([row[0], len(b), *row[2:]], b, side)
        for form in ('CVTTSS2SI', 'CVTSD2SI', 'CVTTPD2DQ', 'VCVTTSD2SI', 'cvttsd2si', None):
            self.refuse([*row[:2], form, row[3]], raw, side)
        # A graph appropriate to a register-source instruction is still outside
        # this service, irrespective of what the mnemonic claims.
        reg_src = [['TRUNC', ['register', 24, 4], [['register', 0x1200, 8]]]]
        self.refuse([row[0], 4, row[2], reg_src], bytes.fromhex('f20f2cf0'), b'')
        self.refuse([*row[:3], reg_src], raw, side)

    def test_widths_are_distinct_from_the_selector_sidecar(self):
        row, raw, side = fixture()
        for bad in (b'', b'\x00', b'\x02', b'\x08', b'\x04\x04', None, [4], bytearray(side)):
            self.refuse(row, raw, bad)
        for selector in (['space', 'io', 0], ['space', 'RAM', 0], ['space', 'ram', 4],
                         ['space', 'ram', False], ['const', 417, 4], ['ram', 417, 4], None):
            edited = deepcopy(row)
            edited[3][0][2][0] = selector
            self.refuse(edited, raw, side)
        # Coherent definition/use changes cannot smuggle m32/m128 or a RAM
        # alias into the qword transfer. Extent, not alignment, bounds a temp.
        for source in (['unique', 0xabc0, 4], ['unique', 0xabc0, 16], ['unique', 0xfffffff9, 8],
                       ['unique', False, 8], ['unique', -1, 8], ['register', 0x1200, 8],
                       ['ram', 0xabc0, 8], ['const', 0xabc0, 8]):
            edited = deepcopy(row)
            edited[3][0][1] = edited[3][1][2][0] = source
            self.refuse(edited, raw, side)

    def test_exact_nodes_edges_and_effects(self):
        row, raw, side = fixture()
        load, trunc = row[3]
        for n, path, values in ((0, (2, 1), (['register', 20, 4], ['register', 16, 8], ['unique', 16, 4])),
                                  (1, (1,), (['register', 24, 2], ['register', 24, 8], ['register', 20, 4],
                                             ['register', 25, 4], ['register', 0x200, 4], ['unique', 24, 4], None)),
                                  (1, (2, 0), (['unique', 0xabc1, 8], ['unique', 0xabc0, 4],
                                                ['register', 0x1200, 8], ['ram', 0xabc0, 8]))):
            for bad in values:
                edited = deepcopy(row)
                node = edited[3][n]
                for ix in path[:-1]:
                    node = node[ix]
                node[path[-1]] = bad
                self.refuse(edited, raw, side)
        for code in ('ROUND', 'FLOAT2FLOAT', 'INT2FLOAT', 'INT_TRUNC', 'SUBPIECE', 'COPY'):
            self.refuse([*row[:3], [load, [code, *trunc[1:]]]], raw, side)
        for ops in ([], [load], [trunc], [trunc, load], [load, load, trunc], [load, trunc, trunc],
                    [[load[0], load[1], load[2][::-1]], trunc], [load, [*trunc[:2], trunc[2] * 2]],
                    [load, trunc, ['COPY', ['register', 0x200, 1], [['const', 0, 1]]]]):
            self.refuse([*row[:3], ops], raw, side)
        self.refuse([*row[:3], [load, trunc, ['STORE', None, [*load[2], load[1]]]]], raw, side * 2)

    def test_record_extent_and_missing_bytes(self):
        row, raw, side = fixture()
        for va in (True, TEXT[0] - 1, TEXT[1] - 4, 0x100000000):
            self.refuse([va, *row[1:]], raw, side)
        for size in (True, 4, 5.0, 6):
            self.refuse([row[0], size, *row[2:]], raw, side)
        for bad in (None, bytearray(raw), raw[:-1], raw + b'\x00'):
            self.refuse(row, bad, side)
        self.refuse(row[:3], raw, side)


if __name__ == '__main__':
    unittest.main()
