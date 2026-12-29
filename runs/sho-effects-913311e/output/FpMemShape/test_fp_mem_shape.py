"""Synthetic byte/IR disagreement, stack shape and compiler-lowering tests (no guest execution)."""
from pathlib import Path
import sys
import unittest

HERE = Path(__file__).resolve().parent
# Also runnable from a staged source overlay: python -I -B test_fp_mem_shape.py --repo PATH
REPO = HERE.parent
if __name__ == '__main__' and sys.argv[1:2] == ['--repo']:
    REPO = Path(sys.argv[2])
    del sys.argv[1:3]
sys.path[:0] = [str(HERE), str(REPO / 'tools/lift/whole'), str(REPO / 'tools/lift/integer')]

import boot
from emit import Refuse
import x87_shapes as x87

PC = 0x401000
PREFIX = bytes(PC - 0x400000)
FIP = ('COPY', x87.FIP, (x87.imm(PC),))
SEL = ('space', 'ram', 0)
BASE = ('register', 24, 4)  # esi
INDEX = ('register', 4, 4)  # ecx
A, I, P = [('unique', n, 4) for n in (0x10, 0x20, 0x30)]
HOLD = ('unique', 0x40, 10)
SIB = [('INT_ADD', A, (x87.imm(0xfffffffc), BASE)),
       ('INT_MULT', I, (INDEX, x87.imm(4))), ('INT_ADD', P, (A, I))]
PUSH = [('COPY', HOLD, (x87.ST[7],)),
        *(('COPY', x87.ST[i], (x87.ST[i-1],)) for i in range(7, 0, -1)),
        ('COPY', x87.ST[0], (HOLD,))]
POP = [('COPY', x87.ST[i], (x87.ST[i+1],)) for i in range(7)]
CASES = [('FST', 'd9', 2, 4), ('FST', 'dd', 2, 8), ('FILD', 'df', 0, 2),
         ('FILD', 'db', 0, 4), ('FILD', 'df', 5, 8)]


def fixture(case, absolute=False, disp=0x7000):
    name, opcode, group, width = case
    data = bytes.fromhex(opcode) + bytes([(5 if absolute else 0x44) | group << 3])
    data += disp.to_bytes(4, 'little') if absolute else bytes.fromhex('8e fc')
    ops = [] if absolute else list(SIB)
    ops.append(FIP)
    value = ('ram', disp, width) if absolute else ('unique', 0x60, width)
    if name == 'FILD':
        ops.extend(PUSH)
        if not absolute:
            ops.append(('LOAD', value, (SEL, P)))
        ops.append(('INT2FLOAT', x87.ST[0], (value,)))
    else:
        ops.append(('FLOAT2FLOAT', value, (x87.ST[0],)))
        if not absolute:
            ops.append(('STORE', None, (SEL, P, value)))
    return [PC, len(data), name, ops], data, b'' if absolute else b'\4'


def match(row, data, side):
    return x87.validate(row, data, ram_id=417, selector_widths=side)


class MemoryShapes(unittest.TestCase):
    def test_all_widths_explicit_and_inline_ram(self):
        for case in CASES:
            for absolute in (False, True):
                row, data, side = fixture(case, absolute)
                name, _, _, width = case
                plan = match(row, data, side)
                fip = 0 if absolute else 3
                is_push = name == 'FILD'
                convert = fip + (10 + int(not absolute) if is_push else 1)
                mem = convert if absolute else convert + (-1 if is_push else 1)
                form = f'{name.lower()}_m{8 * width}'
                self.assertEqual((plan.form, plan.fip_op, plan.convert_op, plan.memory_op, plan.width,
                                  plan.delta, plan.st_read), (form, fip, convert, mem, width, int(is_push), int(not is_push)))
                self.assertEqual(plan.ea, x87.Address(None, None, 1, 0x7000) if absolute else
                                 x87.Address(24, 4, 4, 0xfffffffc))
                ea = '0x7000u' if absolute else '0xfffffffcu+s.reg(24,4)+s.reg(4,4)*4'
                self.assertEqual(boot.scalar_ops(row, PREFIX + data, side), [
                    f'const Status status=m.x87.with_memory(m.ram).{form}(Insn{{pc,{len(data)}}},{fip},{convert},{mem},u32({ea}));',
                    'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();'])

    def test_addressing_bits_prefixes_register_pop_or_mnemonic_must_agree(self):
        for case in CASES:
            row, data, side = fixture(case)
            for i in range(len(data)):
                for bit in range(8):
                    bad = bytearray(data)
                    bad[i] ^= 1 << bit
                    with self.subTest(case=case, i=i, bit=bit), self.assertRaises(x87.Rejected):
                        match(row, bytes(bad), side)
            for bad in (b'\x66' + data, b'\x67' + data, b'\x64' + data, b'\x9b' + data,
                        data[:2], data + b'\0', b'\xdd\xd0', b'\xd9\x18'):
                with self.assertRaises(x87.Rejected):
                    match([PC, len(bad), *row[2:]], bad, side)
            for mnemonic in ('FLD', 'FSTP', 'fild', 'FISTP'):
                with self.assertRaises(x87.Rejected):
                    match([PC, len(data), mnemonic, row[3]], data, side)
            with self.assertRaises(Refuse):
                boot.scalar_ops(row, PREFIX + data[:-1], side)
            with self.assertRaises(Refuse):
                boot.scalar_ops([PC-1, *row[1:]], PREFIX[1:] + data, side)

    def test_no_selector_inference(self):
        for case in CASES:
            row, data, side = fixture(case)
            for wrong in (b'', b'\2', b'\10', b'\4\4', None, [4]):
                with self.assertRaises(x87.Rejected):
                    match(row, data, wrong)
            for bad in (('space', 'ram', 4), ('space', 'ram', False), ('space', 'io', 0), x87.imm(417)):
                ops = [(code, out, (bad, *args[1:]) if code in ('LOAD', 'STORE') else args)
                       for code, out, args in row[3]]
                with self.assertRaises(x87.Rejected):
                    match([*row[:3], ops], data, side)
            row, data, _ = fixture(case, True)
            for wrong in (None, b'\4'):
                with self.assertRaises(x87.Rejected):
                    match(row, data, wrong)
            with self.assertRaises(x87.Rejected):
                x87.validate(row, data, ram_id=418, selector_widths=b'')

    def test_exact_pcode_does_not_admit_pop_extra_store_or_float_load(self):
        for case in CASES:
            row, data, side = fixture(case)
            ops = row[3]
            edits = [ops[:i] + ops[i+1:] for i in range(len(ops))]
            edits.extend(ops[:i] + [ops[i+1], ops[i]] + ops[i+2:] for i in range(len(ops)-1))
            edits += [ops + POP, ops + [FIP], ops + [('STORE', None, (SEL, P, A))]]
            for i, (code, out, args) in enumerate(ops):
                wrong_code = 'FLOAT2FLOAT' if code == 'INT2FLOAT' else 'INT2FLOAT'
                edits.append(ops[:i] + [(wrong_code, out, args)] + ops[i+1:])
                for j, node in enumerate(args):
                    if node != SEL:
                        wrong = (node[0], node[1] + 1, node[2])
                        edits.append(ops[:i] + [(code, out, (*args[:j], wrong, *args[j+1:]))] + ops[i+1:])
            for bad in edits:
                with self.assertRaises(x87.Rejected):
                    match([*row[:3], bad], data, side)

    def test_mutually_consistent_wrong_width_and_temp_alias(self):
        for case in CASES:
            row, data, side = fixture(case)
            width = case[3]
            good = ('unique', 0x60, width)
            for bad in (('unique', 0x60, 8 if width != 8 else 2),
                        ('unique', A[1]+1, width), ('unique', 0xffffffff, width), ('register', 0x60, width)):
                ops = [(code, bad if out == good else out, tuple(bad if n == good else n for n in args))
                       for code, out, args in row[3]]
                with self.assertRaises(x87.Rejected):
                    match([*row[:3], ops], data, side)
            with self.assertRaises(x87.Rejected):
                match(*fixture(case, True, 0x100000001-width))

    def test_legacy_float_and_pop_disjoint_from_new_shapes(self):
        row, data, side = fixture(CASES[0])
        fstp = bytes([data[0], data[1] + 8]) + data[2:]
        with self.assertRaises(x87.Rejected):
            match([PC, len(data), 'FSTP', row[3]], fstp, side)
        self.assertEqual(match([PC, len(data), 'FSTP', row[3]+POP], fstp, side).delta, -1)
        row, data, side = fixture(CASES[3])
        fld = b'\xd9' + data[1:]
        with self.assertRaises(x87.Rejected):
            match([PC, len(data), 'FLD', row[3]], fld, side)
        op, dst, args = row[3][-1]
        self.assertEqual(match([PC, len(data), 'FLD', row[3][:-1]+[('FLOAT2FLOAT', dst, args)]], fld, side).form,
                         'fld_m32')

    def test_nonpop_stack_and_integer_exact_extrema(self):
        lanes = tuple(bytes([i]) * 10 for i in range(8))
        before = x87.StackImage(0, 1, 0, lanes)
        for case in CASES:
            plan = match(*fixture(case, True))
            if case[0] == 'FST':
                x87.check_transition(plan, before, before, raw_lanes=lanes)
                with self.assertRaises(x87.Rejected):
                    x87.check_before(plan, x87.StackImage(0, 0, 0, lanes))
                for wrong in (x87.StackImage(1, 0, 0x800, lanes[1:]+lanes[:1]),
                              x87.StackImage(0, 1, 0, lanes[:7]+lanes[:1])):
                    with self.assertRaises(x87.Rejected):
                        x87.check_transition(plan, before, wrong)
            else:
                n = case[3] * 8
                for bits, significand, sign_exp in [(0, 0, 0), ((1 << n)-1, 1<<63, 0xbfff),
                                                    (1 << (n-1), 1<<63, 0xbffe+n),
                                                    ((1 << (n-1))-1, ((1<<(n-1))-1) << (65-n), 0x3ffd+n)]:
                    value = significand.to_bytes(8, 'little') + sign_exp.to_bytes(2, 'little')
                    after = x87.StackImage(7, 0x81, 7<<11, (value, *lanes[:7]))
                    x87.check_transition(plan, before, after, source_bits=bits)
                    with self.assertRaises(x87.Rejected):
                        x87.check_transition(plan, before, after, source_bits=bits ^ 1)


if __name__ == '__main__':
    unittest.main()
