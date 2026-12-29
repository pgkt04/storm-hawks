"""Invented RCR records: structural comparisons only; never run emitted instructions."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import carry_ring_shape
from emit import Refuse, TEXT


PC = 0x525210
EAX = b'\xd1\xd8'


def u(slot, width=1):
    return ['unique', slot, width]


def c(value, width=1):
    return ['const', value, width]


def graph(offset, width=4):
    reg = ['register', offset, width]
    cf, of = ['register', 512, 1], ['register', 523, 1]
    return [['INT_AND', u(570112), [c(1), c(31)]],
            ['INT_EQUAL', u(570368), [u(570112), c(1)]],
            ['INT_SLESS', u(570624), [reg, c(0, 4)]],
            ['INT_XOR', u(570880), [cf, u(570624)]],
            ['COPY', u(0), [u(570368)]],
            ['INT_MULT', u(256), [u(0), u(570880)]],
            ['BOOL_NEGATE', u(512), [u(570368)]],
            ['COPY', u(768), [u(512)]],
            ['INT_MULT', u(1024), [u(768), of]],
            ['INT_OR', of, [u(256), u(1024)]],
            ['INT_ZEXT', u(571136, 8), [cf]],
            ['INT_LEFT', u(571392, 8), [u(571136, 8), c(32, 4)]],
            ['INT_ZEXT', u(571648, 8), [reg]],
            ['INT_OR', u(572160, 8), [u(571392, 8), u(571648, 8)]],
            ['INT_RIGHT', u(572416, 8), [u(572160, 8), u(570112)]],
            ['INT_SUB', u(572672), [c(33), u(570112)]],
            ['INT_LEFT', u(572928, 8), [u(572160, 8), u(572672)]],
            ['INT_OR', u(572160, 8), [u(572416, 8), u(572928, 8)]],
            ['SUBPIECE', reg, [u(572160, 8), c(0, 4)]],
            ['INT_EQUAL', u(573696), [u(570112), c(0)]],
            ['INT_AND', u(573952, 8), [u(572160, 8), c(4294967296, 8)]],
            ['INT_NOTEQUAL', u(574208), [u(573952, 8), c(0, 8)]],
            ['COPY', u(0), [u(573696)]],
            ['INT_MULT', u(256), [u(0), cf]],
            ['BOOL_NEGATE', u(512), [u(573696)]],
            ['COPY', u(768), [u(512)]],
            ['INT_MULT', u(1024), [u(768), u(574208)]],
            ['INT_OR', cf, [u(256), u(1024)]]]


def mutations(node):
    if type(node) is list:
        for i, part in enumerate(node):
            for changed in mutations(part):
                yield [*node[:i], changed, *node[i+1:]]
    elif type(node) is int:
        yield node ^ 1
        yield float(node)
        if node in (0, 1):
            yield bool(node)
    else:
        yield node + '!'


def lower(raw, ops, widths=b''):
    return carry_ring_shape.lower([PC, len(raw), 'RCR', ops], raw, widths)


class CarryRingShape(unittest.TestCase):
    def test_modrm_binds_both_reads_and_write(self):
        for raw, dst in ((EAX, 0), (b'\xd1\xd9', 4), (b'\xd1\xdb', 12)):
            ops = graph(dst)
            self.assertEqual(lower(raw, ops), [f'whole::rcr_reg<4>(s,{dst},0x1u);', 's.retire();'])
            for modrm in range(256):
                if modrm != raw[1]:
                    with self.assertRaises(Refuse):
                        lower(bytes((0xd1, modrm)), ops)
        for index in (2, 4, 5, 6, 7):
            with self.assertRaises(Refuse):
                lower(bytes((0xd1, 0xd8 + index)), graph(index * 4))

    def test_no_alternate_count_size_prefix_or_selector(self):
        for data in ('d3 d8', 'c1 d8 01', 'c1 d8 21', 'd0 d8', 'd2 d8', '66 d1 d8',
                     '67 d1 d8', 'f0 d1 d8', '64 d1 d8', 'd1 1c 24', 'd1 d8 00'):
            with self.assertRaises(Refuse):
                lower(bytes.fromhex(data), graph(0))
        for source in (c(33), c(1, 4), ['register', 4, 1]):
            ops = graph(0)
            ops[0][2][0] = source
            with self.assertRaises(Refuse):
                lower(EAX, ops)
        for width in (1, 2, 8):
            with self.assertRaises(Refuse):
                lower(EAX, graph(0, width))
        for widths in (None, (), bytearray(), b'\x00', b'\x04', b'\x04\x04'):
            with self.assertRaises(Refuse):
                lower(EAX, graph(0), widths)

    def test_all_typed_edges_and_effect_order(self):
        ops = graph(0)
        for changed in mutations(ops):
            with self.assertRaises(Refuse):
                lower(EAX, changed)
        for i, op in enumerate(ops):
            with self.assertRaises(Refuse):
                lower(EAX, ops[:i] + ops[i+1:])
            with self.assertRaises(Refuse):
                lower(EAX, ops[:i] + [op] + ops[i:])
            if i:
                with self.assertRaises(Refuse):
                    lower(EAX, ops[:i-1] + [op, ops[i-1]] + ops[i+1:])

    def test_malformed_evidence(self):
        ops = graph(0)
        row = (PC, 2, 'RCR', ops)
        for wrong in (None, (), row[:3], (PC, 2, 'RCL', ops), (PC, 2, [], ops),
                      (TEXT[0] - 1, 2, 'RCR', ops), (TEXT[1] - 1, 2, 'RCR', ops),
                      (float(PC), 2, 'RCR', ops), (PC, 2.0, 'RCR', ops),
                      (PC, 3, 'RCR', ops), (PC, 2, 'RCR', None)):
            with self.assertRaises(Refuse):
                carry_ring_shape.lower(wrong, EAX, b'')
        for raw in (None, bytearray(EAX), b'', EAX[:1], EAX + b'\x90'):
            with self.assertRaises(Refuse):
                carry_ring_shape.lower(row, raw, b'')


if __name__ == '__main__':
    unittest.main()
