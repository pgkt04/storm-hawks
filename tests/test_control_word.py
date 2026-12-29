"""Synthetic static byte/IR disagreement cases; no host or guest execution."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))

import control_word as cw
from emit import Refuse


PC = 0x401020
ESP = ('register', 0x10, 4)
FCW = ('register', 0x10a0, 2)
STATUS = ('register', 0x10a2, 2)
P = ('unique', 0xc0, 4)
V = ('unique', 0x52, 2)
RAM = ('space', 'ram', 0)
SIDE = b'\x04'


def fixture(form='FLDCW', *, wide=False, disp=-13):
    mrm = 0xac if wide else 0x6c
    if form == 'FNSTCW':
        mrm += 0x10
    data = bytes((0xd9, mrm, 0x24)) + disp.to_bytes(4 if wide else 1, 'little', signed=True)
    ops = [('INT_ADD', P, (('const', disp & 0xffffffff, 4), ESP))]
    if form == 'FLDCW':
        ops += [('LOAD', V, (RAM, P)), ('COPY', FCW, (V,))]
    else:
        ops += [('COPY', V, (FCW,)), ('STORE', None, (RAM, P, V))]
    return [PC, len(data), form, ops], data


class ControlWordTests(unittest.TestCase):
    def test_memory_direction_width_displacement_and_site(self):
        for name, wide, d, ordinal, method in [('FLDCW', False, -128, 1, 'fldcw_m16'),
                                               ('FLDCW', True, -0x12345, 1, 'fldcw_m16'),
                                               ('FNSTCW', False, 117, 2, 'fnstcw_m16')]:
            row, raw = fixture(name, wide=wide, disp=d)
            with self.subTest(name=name, wide=wide):
                plan = cw.decode(row, raw, SIDE)
                self.assertEqual((method, ordinal), (plan.method, plan.memory_op))
                self.assertEqual((16, None, 1, d & 0xffffffff), (plan.address.base, plan.address.index,
                                                                  plan.address.scale, plan.address.disp))

    def test_control_family_and_address_must_match_bytes(self):
        row, raw = fixture()
        for other in (b'\x9b' + raw, b'\x66' + raw, raw[1:], raw + b'\0', raw[:3] + b'\x72',
                      b'\xd9\x7c' + raw[2:], b'\xdd' + raw[1:], b'\xd9\x6c\x2c' + raw[3:],
                      b'\xd9\xed' + raw[2:]):
            with self.subTest(other=other.hex()), self.assertRaises(Refuse):
                cw.lower([PC, len(other), row[2], row[3]], other, SIDE)
        for form in ('FSTCW', 'FNSTSW', 'FLDENV'):
            with self.subTest(form=form), self.assertRaises(Refuse):
                cw.lower([PC, len(raw), form, row[3]], raw, SIDE)
        row, raw = fixture('FNSTCW', wide=True)
        with self.assertRaises(Refuse):  # no such m32 displacement store family was observed
            cw.lower(row, raw, SIDE)

    def test_displaced_address_requires_signed_disp_exact_operand_order_and_width(self):
        row, raw = fixture(disp=-1)
        for terms in ((ESP, ('const', 0xffffffff, 4)), (('const', 255, 4), ESP),
                      (('const', 0xffffffff, 4), ('register', 20, 4)), (('const', 0xffffffff, 2), ESP)):
            with self.subTest(terms=terms), self.assertRaises(Refuse):
                cw.lower([*row[:3], [('INT_ADD', P, terms), *row[3][1:]]], raw, SIDE)

    def test_cannot_assume_selector_or_alias_host_registers(self):
        for name in ('FLDCW', 'FNSTCW'):
            row, raw = fixture(name)
            for side in (None, b'', bytearray(SIDE), b'\x08', b'\x04\x04'):
                with self.subTest(side=side, form=name), self.assertRaises(Refuse):
                    cw.lower(row, raw, side)
            for selector in (('const', 417, 4), ('space', 'io', 0), ('space', 'ram', False)):
                ops = row[3].copy()
                slot = 1 if name == 'FLDCW' else 2
                op, out, inputs = ops[slot]
                ops[slot] = (op, out, (selector, *inputs[1:]))
                with self.subTest(selector=selector, form=name), self.assertRaises(Refuse):
                    cw.lower([*row[:3], ops], raw, SIDE)
            variants = [((P[0], P[1]+3, 2), FCW), (('register', V[1], 2), FCW),
                        (('unique', 0xffffffff, 2), FCW), (('unique', False, 2), FCW),
                        ((V[0], V[1], 4), FCW), (V, STATUS), (V, (FCW[0], FCW[1], 4))]
            for value, reg in variants:
                ends = ([('LOAD', value, (RAM, P)), ('COPY', reg, (value,))] if name == 'FLDCW'
                        else [('COPY', value, (reg,)), ('STORE', None, (RAM, P, value))])
                with self.subTest(value=value, reg=reg, form=name), self.assertRaises(Refuse):
                    cw.lower([*row[:3], [row[3][0], *ends]], raw, SIDE)

    def test_no_fabricated_fip_or_other_effects(self):
        for name in ('FLDCW', 'FNSTCW'):
            row, raw = fixture(name)
            ops = row[3]
            fip = ('COPY', ('register', 0x10ac, 4), (('const', PC, 4),))
            for bad in (ops[:-1], ops[1:], [ops[0], ops[2], ops[1]], [fip, *ops], [*ops, fip],
                        [ops[0], fip, *ops[1:]], [*ops, ops[-1]]):
                with self.subTest(form=name, ops=bad), self.assertRaises(Refuse):
                    cw.lower([*row[:3], bad], raw, SIDE)
            op, out, terms = ops[-1]
            # Reference a different word despite a well-typed operation and complete byte slice.
            wrong = (op, out, (*terms[:-1], ('unique', V[1]+2, 2)))
            with self.assertRaises(Refuse):
                cw.lower([*row[:3], [*ops[:-1], wrong]], raw, SIDE)


if __name__ == '__main__':
    unittest.main()
