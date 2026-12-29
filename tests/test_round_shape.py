"""Synthetic FRNDINT byte and graph controls; no instruction execution."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import round_shape as shape
from emit import Refuse, TEXT


RAW = b'\xd9\xfc'
PC = TEXT[0] + 0x123


def record(pc=PC):
    return [pc, 2, 'FRNDINT', [
        ['COPY', ['register', 0x10ac, 4], [['const', pc, 4]]],
        ['ROUND', ['register', 0x1100, 10], [['register', 0x1100, 10]]]]]


class RoundShapeTests(unittest.TestCase):
    def reject(self, row, raw=RAW, widths=b''):
        with self.assertRaises(Refuse, msg=(row, raw, widths)):
            shape.lower(row, raw, widths)

    def test_only_unprefixed_encoding_at_both_text_edges(self):
        for pc in (TEXT[0], TEXT[1] - 2):
            admitted = []
            for second in range(256):
                try:
                    shape.lower(record(pc), bytes((0xd9, second)), b'')
                except Refuse:
                    continue
                admitted.append(second)
            self.assertEqual(admitted, [0xfc])
        for data in (b'\xda\xfc', RAW[:1], RAW + b'\x00', b'\x9b' + RAW, b'\x66' + RAW,
                     b'\xf3' + RAW, bytearray(RAW)):
            self.reject(record(), data)
        for widths in (None, b'\x04', b'\x08', (), bytearray()):
            self.reject(record(), widths=widths)
        for pc in (TEXT[0] - 1, TEXT[1] - 1, 0xffffffff, float(PC)):
            self.reject(record(pc))
        row = record()
        self.reject(row[:3])
        self.reject([PC, 2.0, *row[2:]])
        self.reject([PC, 3, *row[2:]], b'\x9b' + RAW)
        for other in ('FISTP', 'FSQRT', 'ROUND', 'frndint', None):
            self.reject([PC, 2, other, row[3]])

    def test_order_and_side_effects(self):
        fip, rnd = record()[3]
        for ops in ([rnd], [fip], [rnd, fip], [fip, rnd, fip],
                    [fip, rnd, ['COPY', rnd[1], [['register', 0x1110, 10]]]],
                    [fip, rnd, ['CALLOTHER', None, [['const', 1, 4]]]],
                    [fip, ['CALLOTHER', rnd[1], [['const', 1, 4], rnd[1]]]],
                    [fip, ['TRUNC', *rnd[1:]]], [fip, ['FLOAT_SQRT', *rnd[1:]]],
                    [fip, ['ROUND', rnd[1], []]], [fip, ['ROUND', rnd[1], rnd[2] * 2]]):
            self.reject([PC, 2, 'FRNDINT', ops])

    def test_every_varnode_position_is_typed_and_bound(self):
        for op in (0, 1):
            for output in (True, False):
                row = record()
                item = row[3][op]
                node = item[1] if output else item[2][0]
                space, offset, width = node
                for bad in (['unique', offset, width], ['ram', offset, width],
                            [space, offset + (16 if op else 1), width],
                            [space, offset, 8], [space, offset, float(width)],
                            [space, float(offset), width], [space, offset]):
                    with self.subTest(op=op, output=output, node=bad):
                        node[:] = bad
                        self.reject(row)
        # Retargeting the input and output together is not an in-place ST(0) round.
        row = record()
        row[3][1][1][1] = row[3][1][2][0][1] = 0x1110
        self.reject(row)


if __name__ == '__main__':
    unittest.main()
