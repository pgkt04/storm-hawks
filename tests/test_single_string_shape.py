"""Synthetic record controls only; no instruction or emitted C++ is executed."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse
from single_string_shape import lower


def sample(width):
    # Independent, literal unique IDs, in producer order. A fresh tree per control.
    if width == 1:
        ids = (86016, 86272, 86528, 86784, 76032, 76288, 76544, 76800, 77312, 87296)
        form, raw = 'MOVSB', b'\xa4'
    else:
        ids = (89344, 89600, 89856, 90112, 79360, 79616, 79872, 80128, 80640, 90624)
        form, raw = 'MOVSW', b'\x66\xa5'

    def u(i):
        return ['unique', ids[i], 4 if i < 8 else width]

    def step(off, i):
        reg = ['register', off, 4]
        return [['COPY', u(i), [reg]],
                ['INT_ADD', u(i+1), [reg, ['const', width, 4]]],
                ['INT_ZEXT', u(i+2), [['register', 522, 1]]],
                ['INT_MULT', u(i+3), [['const', width*2, 4], u(i+2)]],
                ['INT_SUB', reg, [u(i+1), u(i+3)]]]

    ram = ['space', 'ram', 0]
    ops = [*step(28, 0), *step(24, 4), ['LOAD', u(8), [ram, u(4)]],
           ['COPY', u(9), [u(8)]], ['STORE', None, [ram, u(0), u(9)]]]
    return [0x600123, len(raw), form, ops], raw, b'\x04\x04'


class SingleString(unittest.TestCase):
    def test_width_dispatch(self):
        for width in (1, 2):
            self.assertEqual(lower(*sample(width)), [f'single_move_string<{width}>(s);', 's.retire();'])

    def test_opcode_and_selectors(self):
        for width in (1, 2):
            row, raw, selectors = sample(width)
            for wrong in (b'\xf3'+raw, b'\xf2'+raw, b'\x67'+raw, b'\x64'+raw, b'\xa5', raw+b'\x90'):
                with self.subTest(raw=wrong), self.assertRaises(Refuse):
                    lower([row[0], len(wrong), *row[2:]], wrong, selectors)
            for wrong in (b'', b'\x04', b'\x02\x04', b'\x04\x02', b'\x04'*3, bytearray(selectors)):
                with self.subTest(selectors=wrong), self.assertRaises(Refuse):
                    lower(row, raw, wrong)
            with self.assertRaises(Refuse):
                lower([*row[:2], row[2]+'.REP', row[3]], raw, selectors)
            with self.assertRaises(Refuse):
                lower([*row[:2], 'MOVSW' if width == 1 else 'MOVSB', row[3]], raw, selectors)

    def test_mismatched_flow(self):
        # Replace a single consumer, leaving the bytes, opcodes, counts and widths intact.
        for width in (1, 2):
            for op, operand, wrong in ((2, 0, ['register', 512, 1]),      # CF instead of DF
                                       (7, 0, ['register', 523, 1]),      # only ESI update altered
                                       (8, 0, ['const', width, 4]),      # wrong DF multiplier
                                       (5, 0, ['register', 24, 2]),      # truncated source pointer
                                       (0, 0, ['register', 24, 4]),      # source used for destination
                                       (10, 1, ['register', 24, 4]),     # post-update source
                                       (12, 1, ['register', 28, 4]),     # post-update destination
                                       (12, 0, ['space', 'ram', False]), # JSON scalar type alias
                                       (10, 0, ['const', 417, 4])):      # no normalized selector
                row, raw, selectors = sample(width)
                row[3][op][2][operand] = wrong
                with self.subTest(op=op, operand=operand), self.assertRaises(Refuse):
                    lower(row, raw, selectors)
            row, raw, selectors = sample(width)
            row[3][12][2][2] = row[3][10][1]  # bypass the witnessed memory-value COPY
            with self.assertRaises(Refuse):
                lower(row, raw, selectors)
            row, raw, selectors = sample(width)
            row[3].append(['BRANCH', None, [['ram', row[0], 4]]])
            with self.assertRaises(Refuse):
                lower(row, raw, selectors)


if __name__ == '__main__':
    unittest.main()
