"""Synthetic grammar controls; no image, interpreter, or numerical evaluation."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
from trig_shape import lower


CASES = {'FPATAN': (0xf3, 111), 'FSIN': (0xfe, 114), 'FCOS': (0xff, 108), 'FPTAN': (0xf2, 112)}


def fixture(form, va=0x688801):
    def st(i):
        return ['register', 4352 + 16*i, 10]

    def copy(dst, src):
        return ['COPY', dst, [src]]

    ops = [copy(['register', 4268, 4], ['const', va, 4])]
    selector = ['const', CASES[form][1], 4]
    if form == 'FPATAN':
        ops.append(['CALLOTHER', st(1), [selector, st(1), st(0)]])
        ops.extend(copy(st(i), st(i+1)) for i in range(7))
    else:
        ops.append(['CALLOTHER', st(0), [selector, st(0)]])
        if form == 'FPTAN':
            ops.append(['INT2FLOAT', ['unique', 732928, 10], [['const', 1, 4]]])
            ops.extend(copy(st(i), st(i-1)) for i in range(7, 0, -1))
            ops.append(copy(st(0), ['unique', 732928, 10]))
    return [va, 2, form, ops]


def raw(form):
    return bytes((217, CASES[form][0]))


class TrigShapes(unittest.TestCase):
    def test_graph_mnemonic_and_bytes_agree(self):
        for graph in CASES:
            for name in CASES:
                for encoding in CASES:
                    row = fixture(graph)
                    row[2] = name
                    with self.subTest(graph=graph, name=name, encoding=encoding):
                        if graph == name == encoding:
                            self.assertIn(f'.{name.lower()}(Insn{{pc,2}},0,1)', lower(row, raw(encoding), b'')[0])
                        else:
                            with self.assertRaises(Refuse):
                                lower(row, raw(encoding), b'')

    def test_order_and_number_of_effects(self):
        for form in CASES:
            row = fixture(form)
            ops = row[3]
            mutations = [ops[:-1], ops + [ops[0]]]
            for i in range(len(ops)-1):
                mutations.append(ops[:i] + [ops[i+1], ops[i]] + ops[i+2:])
            for altered in mutations:
                with self.subTest(form=form), self.assertRaises(Refuse):
                    lower(row[:3] + [altered], raw(form), b'')

    def test_operand_identity_order_width_and_types(self):
        for form, path, replacement in (
            ('FPATAN', (1, 2), [['const', 111, 4], ['register', 4352, 10], ['register', 4368, 10]]),
            ('FPATAN', (1, 1, 1), 4352), ('FPATAN', (8, 2, 0, 1), 4448),
            ('FPTAN', (2, 0), 'FLOAT2FLOAT'), ('FPTAN', (2, 2, 0, 1), True),
            ('FPTAN', (2, 1, 1), 732929), ('FPTAN', (10, 2, 0, 0), 'register'),
            ('FPTAN', (9, 2, 0, 1), 4368), ('FCOS', (0, 2, 0, 1), 0x688800),
            ('FSIN', (0, 1, 1), 4272), ('FSIN', (1, 2, 0, 2), 4.0),
            ('FSIN', (1, 2, 0, 0), 'unique'), ('FSIN', (1, 2, 1, 2), 4),
        ):
            row = fixture(form)
            item = row[3]
            for key in path[:-1]:
                item = item[key]
            item[path[-1]] = replacement
            with self.subTest(form=form, path=path), self.assertRaises(Refuse):
                lower(row, raw(form), b'')

    def test_extent_prefixes_and_selector_evidence(self):
        form = 'FPTAN'
        for va in (TEXT[0]-1, TEXT[1]-1, True):
            with self.subTest(va=va), self.assertRaises(Refuse):
                lower(fixture(form, va), raw(form), b'')
        for data, widths in ((b'\x66' + raw(form), b''), (raw(form)[:1], b''),
                             (bytearray(raw(form)), b''), (raw(form), b'\x04'), (raw(form), None)):
            with self.subTest(data=data, widths=widths), self.assertRaises(Refuse):
                lower(fixture(form), data, widths)


if __name__ == '__main__':
    unittest.main()
