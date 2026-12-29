"""Synthetic byte and graph evidence only. No guest operations are executed."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
from scan_swap_shape import lower


PC = 0x500000


def r(offset, size=4):
    return ['register', offset, size]


def u(offset, size=4):
    return ['unique', offset, size]


def c(value, size=4):
    return ['const', value, size]


def bsr():
    ops = [
        ['INT_ADD', u(30208), [c(16), r(16)]],
        ['COPY', u(349184), [c(31)]],
        ['LOAD', u(94720), [['space', 'ram', 0], u(30208)]],
        ['INT_EQUAL', r(518, 1), [u(94720), c(0)]],
        ['INT_EQUAL', u(349696, 1), [r(518, 1), c(1, 1)]],
        ['CBRANCH', None, [c(7), u(349696, 1)]],
        ['LOAD', u(94720), [['space', 'ram', 0], u(30208)]],
        ['INT_RIGHT', u(349952), [u(94720), u(349184)]],
        ['INT_NOTEQUAL', u(350208, 1), [u(349952), c(0)]],
        ['CBRANCH', None, [c(3), u(350208, 1)]],
        ['INT_SUB', u(349184), [u(349184), c(1)]],
        ['BRANCH', None, [c(4294967291)]],
        ['COPY', r(0), [u(349184)]],
    ]
    return [PC, 5, 'BSR', ops], bytes.fromhex('0f bd 44 24 10'), b'\x04\x04'


def swap(code, offset):
    ops = [['COPY', u(679168), [r(0)]],
           ['COPY', r(0), [r(offset)]],
           ['COPY', r(offset), [u(679168)]]]
    return [PC, 1, 'XCHG', ops], bytes([code]), b''


def cases():
    yield bsr(), 'whole::bsr_mem32<0>(s,u32(s.reg(16,4)+0x10u));'
    yield swap(0x91, 4), 'whole::xchg_reg32<0,4>(s);'
    yield swap(0x94, 16), 'whole::xchg_reg32<0,16>(s);'


def mutations(node):
    # Change one use at a time, even when both LOADs or copies look alike.
    if type(node) is list:
        yield node[:-1]
        yield node + node[:1]
        for i, part in enumerate(node):
            for changed in mutations(part):
                yield [*node[:i], changed, *node[i+1:]]
    elif type(node) is int:
        yield node ^ 1
        yield float(node)
        if node in (0, 1):
            yield bool(node)
    elif node is None:
        yield r(0)
    else:
        yield node + '!'


class ScanSwapShape(unittest.TestCase):
    def test_checked_operands_one_retirement_no_transfer(self):
        for (row, raw, widths), stmt in cases():
            for pc in (TEXT[0], PC, TEXT[1] - len(raw)):
                self.assertEqual(lower([pc, *row[1:]], raw, widths), [stmt, 's.retire();'])

    def test_complete_typed_graph_and_order(self):
        for (row, raw, widths), _ in cases():
            ops = row[3]
            for changed in mutations(ops):
                with self.assertRaises(Refuse):
                    lower([*row[:3], changed], raw, widths)
            for i in range(1, len(ops)):
                changed = [*ops[:i-1], ops[i], ops[i-1], *ops[i+1:]]
                with self.assertRaises(Refuse):
                    lower([*row[:3], changed], raw, widths)

    def test_no_external_or_alternate_local_edges(self):
        for index in (5, 9, 11):
            for target in (['ram', PC, 4], ['ram', PC + 5, 4], c(13 - index), c(-5), c(0), r(0)):
                row, raw, widths = bsr()
                row[3][index][2][0] = target
                with self.assertRaises(Refuse):
                    lower(row, raw, widths)

    def test_exact_address_and_both_ram_selectors(self):
        for index in (2, 6):
            for selector in (c(417), ['space', 'ram', 4], ['space', 'register', 0]):
                row, raw, widths = bsr()
                row[3][index][2][0] = selector
                with self.assertRaises(Refuse):
                    lower(row, raw, widths)
            row, raw, widths = bsr()
            row[3][index][2][1] = r(16)
            with self.assertRaises(Refuse):
                lower(row, raw, widths)
        row, raw, widths = bsr()
        row[3][0][2].reverse()
        with self.assertRaises(Refuse):
            lower(row, raw, widths)
        for widths in (b'', b'\x04', b'\x08\x04', b'\x04\x08', b'\x04' * 3):
            with self.assertRaises(Refuse):
                lower(bsr()[0], raw, widths)

    def test_unwitnessed_encodings_even_with_consistent_operands(self):
        for code, offset in ((0x90, 0), (0x92, 8), (0x91, 16), (0x94, 4)):
            with self.assertRaises(Refuse):
                lower(*swap(code, offset))
        row, raw, widths = bsr()
        row[3][0][2][0] = c(20)
        with self.assertRaises(Refuse):
            lower(row, raw[:-1] + b'\x14', widths)
        row, raw, widths = bsr()
        row[3][-1][1] = r(4)
        with self.assertRaises(Refuse):
            lower(row, bytes.fromhex('0f bd 4c 24 10'), widths)

    def test_record_encoding_and_sidecar(self):
        for (row, raw, widths), _ in cases():
            for off in range(len(raw)):
                for bit in range(8):
                    mutated = bytearray(raw)
                    mutated[off] ^= 1 << bit
                    with self.assertRaises(Refuse):
                        lower(row, bytes(mutated), widths)
            for prefix in (b'\x66', b'\x67', b'\xf0', b'\xf3', b'\x64'):
                with self.assertRaises(Refuse):
                    lower([PC, len(raw)+1, *row[2:]], prefix + raw, widths)
            for evidence in (None, bytearray(widths), widths + b'\x04'):
                with self.assertRaises(Refuse):
                    lower(row, raw, evidence)
            for encoding in (None, bytearray(raw), raw[:-1], raw + b'\x00'):
                with self.assertRaises(Refuse):
                    lower(row, encoding, widths)
            for bad in (None, row[:-1], [TEXT[0] - 1, *row[1:]], [TEXT[1] - len(raw) + 1, *row[1:]],
                        [float(PC), *row[1:]], [PC, float(len(raw)), *row[2:]], [PC, True, *row[2:]],
                        [PC, len(raw), 'BSR' if row[2] == 'XCHG' else 'XCHG', row[3]]):
                with self.assertRaises(Refuse):
                    lower(bad, raw, widths)


if __name__ == '__main__':
    unittest.main()
