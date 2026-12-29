"""Synthetic legacy COMISS/UCOMISS byte, raw-IR, selector and call-site controls."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import compare_shape as compare
from emit import Refuse
from x87_shapes import Address


PC = 0x401000
PREFIX = bytes(0x1000)
SEL = ('space', 'ram', 0)
SIDE = b'\x04' * 3


def xmm(n):
    return ('register', 0x1200 + 64 * n, 4)


BASE, SCALE, EA, PAYLOAD = (('unique', i, 4) for i in (8, 16, 24, 32))
A, B, EQ, LT = (('unique', i, 1) for i in (40, 41, 42, 43))
PF = ('register', 514, 1)


def flags(lhs, rhs, pointer=None):
    ops = [['FLOAT_NAN', A, [lhs]], ['FLOAT_NAN', B, [rhs]], ['BOOL_OR', PF, [A, B]],
           ['FLOAT_EQUAL', EQ, [lhs, rhs]], ['INT_OR', ('register', 518, 1), [PF, EQ]],
           ['FLOAT_LESS', LT, [lhs, rhs]], ['INT_OR', ('register', 512, 1), [PF, LT]]]
    if pointer is not None:
        for i in (1, 4, 7):
            ops.insert(i, ['LOAD', rhs, [SEL, pointer]])
    return ops + [['COPY', ('register', reg, 1), [('const', 0, 1)]] for reg in (523, 516, 519)]


def replace(ops, old, new):
    def node(x):
        return new if x == old else x
    return [[code, node(out), list(map(node, args))] for code, out, args in ops]


def decode(data, ops, widths=b'', form='COMISS'):
    return compare.decode([PC, len(data), form, ops], PREFIX + data, widths)


# COMISS xmm6, [ebp+edx*4-32]. Deliberately exercise all sixteen operations.
SIB = bytes.fromhex('0f2f7495e0')
ADDR = [['INT_ADD', BASE, [('const', 0xffffffe0, 4), ('register', 20, 4)]],
        ['INT_MULT', SCALE, [('register', 8, 4), ('const', 4, 4)]],
        ['INT_ADD', EA, [BASE, SCALE]]]
INDIRECT = ADDR + flags(xmm(6), PAYLOAD, EA)


class CompareShape(unittest.TestCase):
    def test_register_pairs_and_opcode_identity(self):
        for name, op, other in (('COMISS', 0x2f, 'UCOMISS'), ('UCOMISS', 0x2e, 'COMISS')):
            for left in range(8):
                for right in range(8):
                    data = bytes((0x0f, op, 0xc0 | (left << 3) | right))
                    ops = flags(xmm(left), xmm(right))
                    self.assertEqual(decode(data, ops, form=name), compare.Compare(name.lower(), left, right))
                    with self.assertRaises(Refuse):
                        decode(data, ops, form=other)  # identical flag graphs, distinct NaN behavior
                    if left != right:
                        ops[5][2].reverse()
                        with self.assertRaises(Refuse):
                            decode(data, ops, form=name)

    def test_address_terms_and_modes(self):
        self.assertEqual(decode(SIB, INDIRECT, SIDE).src, Address(20, 8, 4, 0xffffffe0))
        index = [ADDR[1], ['INT_ADD', EA, [('const', 0x1234, 4), SCALE]], *INDIRECT[3:]]
        self.assertEqual(decode(bytes.fromhex('0f2e349534120000'), index, SIDE, 'UCOMISS').src,
                         Address(None, 8, 4, 0x1234))
        zero = flags(xmm(6), PAYLOAD, ('register', 20, 4))
        self.assertEqual(decode(bytes.fromhex('0f2f7500'), zero, SIDE).src, Address(20, None, 1, 0))
        stack = flags(xmm(6), PAYLOAD, ('register', 16, 4))
        self.assertEqual(decode(bytes.fromhex('0f2f3424'), stack, SIDE).src, Address(16, None, 1, 0))
        with self.assertRaises(Refuse):
            decode(bytes.fromhex('0f2f3464'), stack, SIDE)  # scale without index
        direct = bytes.fromhex('0f2f35fcffffff')
        ops = flags(xmm(6), ('ram', 0xfffffffc, 4))
        self.assertEqual(decode(direct, ops).src, Address(None, None, 1, 0xfffffffc))
        with self.assertRaises(Refuse):
            decode(direct, ops, SIDE)
        with self.assertRaises(Refuse):
            decode(bytes.fromhex('0f2f35fdffffff'), flags(xmm(6), ('ram', 0xfffffffd, 4)))
        for i in (1, 3, 5):
            wrong = deepcopy(ops)
            wrong[i][2][-1] = ('ram', 0xfffffff8, 4)
            with self.assertRaises(Refuse):
                decode(direct, wrong)

    def test_exact_instruction_extent_and_every_sib_bit(self):
        for i in range(len(SIB)):
            for bit in range(8):
                data = bytearray(SIB)
                data[i] ^= 1 << bit
                with self.subTest(i=i, bit=bit), self.assertRaises(Refuse):
                    decode(bytes(data), INDIRECT, SIDE)
        for data in (SIB[:-1], SIB[:3], SIB + b'\0', b'\x66' + SIB, b'\xf3' + SIB, b'\x67' + SIB,
                     b'\x64' + SIB, b'\xf2' + SIB, b'\xc5\xf8' + SIB[1:]):
            with self.assertRaises(Refuse):
                decode(data, INDIRECT, SIDE)
        for pc, image in ((PC - 1, PREFIX[:-1] + SIB), (PC, PREFIX + SIB[:-1]), (float(PC), PREFIX + SIB)):
            with self.assertRaises(Refuse):
                compare.lower([pc, len(SIB), 'COMISS', INDIRECT], image, SIDE)
        with self.assertRaises(Refuse):
            decode(bytes.fromhex('0f2fc000'), flags(xmm(0), xmm(0)))

    def test_all_three_loads_and_selectors_required(self):
        for side in (None, b'', b'\4', b'\4\4', SIDE + b'\4', b'\2\4\4', b'\4\0\4', b'\4\4\10', [4, 4, 4]):
            with self.assertRaises(Refuse):
                decode(SIB, INDIRECT, side)
        for i in (4, 7, 10):
            for selector in (('space', 'io', 0), ('space', 'ram', False), ('space', 'ram', 4), ('const', 417, 4)):
                ops = deepcopy(INDIRECT)
                ops[i][2][0] = selector
                with self.assertRaises(Refuse):
                    decode(SIB, ops, SIDE)
            bad = deepcopy(INDIRECT)
            bad[i][2][1] = BASE
            with self.assertRaises(Refuse):
                decode(SIB, bad, SIDE)
            # Even a locally consistent rewrite must reuse the original LOAD output.
            changed = deepcopy(INDIRECT)
            changed[i][1] = changed[i+1][2][-1] = ('unique', 56, 4)
            with self.assertRaises(Refuse):
                decode(SIB, changed, SIDE)
            with self.assertRaises(Refuse):
                decode(SIB, INDIRECT[:i] + INDIRECT[i+1:], SIDE[:-1])

    def test_no_unproved_temporary_overlap_or_alternate_lane(self):
        for old, new in ((A, B), (EQ, A), (LT, ('unique', 35, 1)), (A, ('unique', 27, 1)),
                         (PAYLOAD, ('unique', 23, 4)), (EA, ('unique', 17, 4)),
                         (PAYLOAD, ('unique', 0xfffffffe, 4)), (PAYLOAD, ('unique', 32, 1)),
                         (xmm(6), ('register', 0x1384, 4)), (xmm(6), ('register', 0x1380, 8))):
            with self.subTest(old=old, new=new), self.assertRaises(Refuse):
                decode(SIB, replace(INDIRECT, old, new), SIDE)
        # The actual temporary numbers are not a whitelist.
        self.assertEqual(decode(SIB, replace(INDIRECT, PAYLOAD, ('unique', 56, 4)), SIDE),
                         compare.Compare('comiss', 6, Address(20, 8, 4, 0xffffffe0)))

    def test_exact_effects_and_types(self):
        for i, (code, out, args) in enumerate(INDIRECT):
            with self.assertRaises(Refuse):
                decode(SIB, INDIRECT[:i] + INDIRECT[i+1:], SIDE)
            for n, node in enumerate([out, *args]):
                for field, bad in ((0, 'bad'), (1, False), (2, True), (2, 8)):
                    ops = deepcopy(INDIRECT)
                    changed = list(node)
                    changed[field] = bad
                    if n:
                        ops[i][2][n-1] = changed
                    else:
                        ops[i][1] = changed
                    with self.subTest(code=code, n=n, field=field), self.assertRaises(Refuse):
                        decode(SIB, ops, SIDE)
        data = bytes.fromhex('0f2fc1')
        for i, new in ((2, 'INT_OR'), (3, 'FLOAT_NOTEQUAL'), (4, 'BOOL_OR'), (5, 'FLOAT_LESSEQUAL')):
            ops = flags(xmm(0), xmm(1))
            ops[i][0] = new
            with self.assertRaises(Refuse):
                decode(data, ops)
        for i in range(7, 10):
            ops = flags(xmm(0), xmm(1))
            ops[i][2] = [('const', 1, 1)]
            with self.assertRaises(Refuse):
                decode(data, ops)
        for effect in (['COPY', xmm(0), [xmm(1)]], ['COPY', PF, [EQ]], ['STORE', None, [SEL, EA, xmm(1)]]):
            with self.assertRaises(Refuse):
                decode(data, [*flags(xmm(0), xmm(1)), effect], b'\4' if effect[0] == 'STORE' else b'')

    def test_architectural_flag_identities_and_dependencies(self):
        data = bytes.fromhex('0f2fc1')
        for i, flag in ((2, 518), (4, 512), (6, 518), (7, 516), (8, 519), (9, 523)):
            ops = flags(xmm(0), xmm(1))
            ops[i][1] = ('register', flag, 1)
            with self.assertRaises(Refuse):
                decode(data, ops)
        for i, wrong in ((2, [A, A]), (4, [A, EQ]), (6, [PF, EQ]), (6, [('register', 518, 1), LT])):
            ops = flags(xmm(0), xmm(1))
            ops[i][2] = wrong
            with self.assertRaises(Refuse):
                decode(data, ops)

    def test_ordered_service_arguments_and_wrapped_address(self):
        row = [PC, len(SIB), 'COMISS', INDIRECT]
        self.assertEqual(compare.lower(row, PREFIX + SIB, SIDE),
                         ['cmp32::mem(m,s,pc,cmp32::Op::comiss,6,u32(0xffffffe0u+s.reg(20,4)+s.reg(8,4)*4));'])
        row = [PC, 3, 'UCOMISS', flags(xmm(3), xmm(7))]
        self.assertEqual(compare.lower(row, PREFIX + bytes.fromhex('0f2edf'), b''),
                         ['cmp32::reg(m,s,pc,cmp32::Op::ucomiss,3,7);'])


if __name__ == '__main__':
    unittest.main()
