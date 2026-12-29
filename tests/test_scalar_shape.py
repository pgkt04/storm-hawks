"""Synthetic legacy SSE arithmetic records, including hostile encoding and IR edits."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import scalar_shape as scalar
from emit import Refuse
from x87_shapes import Address


PC = 0x401000
PREFIX = bytes(0x1000)
SEL = ['space', 'ram', 0]


def xmm(number):
    return ['register', 0x1200 + 64 * number, 4]


def arithmetic(dst, src, opcode='FLOAT_SUB'):
    return [opcode, xmm(dst), [xmm(dst), src]]


def decode(data, ops, side=b'', form='SUBSS'):
    return scalar.decode((PC, len(data), form, ops), PREFIX + data, side)


# subss xmm6, [ebp+edx*4-0x20]. SIB displacement precedes the base in W6 IR.
SIB = bytes.fromhex('f3 0f 5c 74 95 e0')
ADDR, SCALE, PTR, LOAD = (['unique', n, 4] for n in (32, 40, 48, 56))
OPS = [['INT_ADD', ADDR, [['const', 0xffffffe0, 4], ['register', 20, 4]]],
       ['INT_MULT', SCALE, [['register', 8, 4], ['const', 4, 4]]],
       ['INT_ADD', PTR, [ADDR, SCALE]], ['LOAD', LOAD, [SEL, PTR]], arithmetic(6, LOAD)]


class ScalarShape(unittest.TestCase):
    def test_legacy_two_operand_order_and_aliases(self):
        for form, byte, code, op in [('ADDSS', 0x58, 'FLOAT_ADD', 'add'),
                                     ('SUBSS', 0x5c, 'FLOAT_SUB', 'sub'),
                                     ('MULSS', 0x59, 'FLOAT_MULT', 'mul'),
                                     ('DIVSS', 0x5e, 'FLOAT_DIV', 'div')]:
            for dst in range(8):
                for src in range(8):
                    data = bytes((0xf3, 0x0f, byte, 0xc0 | dst << 3 | src))
                    ops = [arithmetic(dst, xmm(src), code)]
                    self.assertEqual(decode(data, ops, form=form), scalar.Scalar(op, dst, src))
                    if src != dst:
                        ops[0][2].reverse()
                        with self.assertRaises(Refuse):
                            decode(data, ops, form=form)

    def test_divss_single_low_lane_divisor(self):
        data = bytes.fromhex('f30f5e7495e0')
        ops = [*OPS[:-1], arithmetic(6, LOAD, 'FLOAT_DIV')]
        self.assertEqual(decode(data, ops, b'\4', 'DIVSS'),
                         scalar.Scalar('div', 6, Address(20, 8, 4, 0xffffffe0)))
        absolute = bytes.fromhex('f30f5e3534120000')
        direct = [arithmetic(6, ['ram', 0x1234, 4], 'FLOAT_DIV')]
        self.assertEqual(decode(absolute, direct, form='DIVSS'),
                         scalar.Scalar('div', 6, Address(None, None, 1, 0x1234)))
        with self.assertRaises(Refuse):
            decode(absolute, direct, b'\4', 'DIVSS')
        with self.assertRaises(Refuse):
            decode(absolute, [arithmetic(6, ['ram', 0x1235, 4], 'FLOAT_DIV')], form='DIVSS')
        for side in (b'', b'\10', b'\4\4'):
            with self.assertRaises(Refuse):
                decode(data, ops, side, 'DIVSS')
        for bad in (OPS, [*ops[:-1], ['FLOAT_DIV', xmm(6), [LOAD, xmm(6)]]],
                    [*ops[:-1], ['FLOAT_DIV', xmm(6), [xmm(7), LOAD]]],
                    [*ops, ['COPY', ['register', 0x1384, 4], [['const', 0, 4]]]]):
            with self.assertRaises(Refuse):
                decode(data, bad, b'\4', 'DIVSS')
        # Same ModRM/SIB and displacement do not make SUBSS, packed, double or VEX forms DIVSS.
        for prefix in ('f30f5c', '0f5e', '660f5e', 'f20f5e', 'c5ca5e', '64f30f5e'):
            with self.assertRaises(Refuse):
                decode(bytes.fromhex(prefix) + data[3:], ops, b'\4', 'DIVSS')

    def test_checked_m32_and_signed_addressing(self):
        self.assertEqual(decode(SIB, OPS, b'\4'), scalar.Scalar('sub', 6, Address(20, 8, 4, 0xffffffe0)))
        simple = [['LOAD', LOAD, [SEL, ['register', 20, 4]]], arithmetic(6, LOAD)]
        self.assertEqual(decode(bytes.fromhex('f30f5c7500'), simple, b'\4').src, Address(20, None, 1, 0))
        index = [OPS[1], ['INT_ADD', PTR, [['const', 0x1234, 4], SCALE]], *OPS[3:]]
        self.assertEqual(decode(bytes.fromhex('f30f5c349534120000'), index, b'\4').src,
                         Address(None, 8, 4, 0x1234))
        absolute = bytes.fromhex('f30f5c35fcffffff')
        op = [arithmetic(6, ['ram', 0xfffffffc, 4])]
        self.assertEqual(decode(absolute, op).src, Address(None, None, 1, 0xfffffffc))
        with self.assertRaises(Refuse):
            decode(absolute, op, b'\4')
        with self.assertRaises(Refuse):
            decode(bytes.fromhex('f30f5c35fdffffff'), [arithmetic(6, ['ram', 0xfffffffd, 4])])

    def test_encoding_disagreement_even_with_valid_operations(self):
        # Every bit is meaningful in this indexed encoding, including scale and signed offset.
        for i in range(len(SIB)):
            for bit in range(8):
                data = bytearray(SIB)
                data[i] ^= 1 << bit
                with self.subTest(byte=i, bit=bit), self.assertRaises(Refuse):
                    decode(bytes(data), OPS, b'\4')
        for raw in (SIB[1:], b'\x64' + SIB, b'\x67' + SIB, b'\x66' + SIB, SIB + b'\0', SIB[:-1], SIB[:4]):
            with self.assertRaises(Refuse):
                decode(raw, OPS, b'\4')
        with self.assertRaises(Refuse):
            decode(SIB, OPS, b'\4', form='MULSS')
        with self.assertRaises(Refuse):
            scalar.lower([PC, 6, 'SUBSS', OPS], PREFIX + SIB[:-1], b'\4')
        with self.assertRaises(Refuse):
            scalar.lower([PC - 1, 6, 'SUBSS', OPS], PREFIX[:-1] + SIB, b'\4')

    def test_selector_sidecar_and_compressed_dialect(self):
        for side in (None, b'', b'\0', b'\2', b'\10', b'\4\4', [4]):
            with self.assertRaises(Refuse):
                decode(SIB, OPS, side)
        for selector in (['space', 'io', 0], ['space', 'ram', False], ['space', 'ram', 4], ['const', 417, 4]):
            ops = deepcopy(OPS)
            ops[3][2][0] = selector
            with self.assertRaises(Refuse):
                decode(SIB, ops, b'\4')

    def test_no_upper_lane_or_implicit_writeback(self):
        for effect in (['COPY', ['register', 0x1384, 4], [['const', 0, 4]]],
                       ['COPY', ['register', 512, 1], [['const', 0, 1]]],
                       ['STORE', None, [SEL, PTR, LOAD]]):
            with self.assertRaises(Refuse):
                decode(SIB, [*OPS, effect], b'\4\4' if effect[0] == 'STORE' else b'\4')
        for width, offset in ((4, 4), (8, 0), (16, 0)):
            lane = ['register', 0x1380 + offset, width]
            with self.assertRaises(Refuse):
                decode(SIB, [*OPS[:-1], ['FLOAT_SUB', lane, [lane, LOAD]]], b'\4')

    def test_reject_every_damaged_node_or_flow(self):
        for i, (code, out, args) in enumerate(OPS):
            for n in range(1 + len(args)):
                for field, bad in ((0, 'bogus'), (1, True), (2, 8)):
                    ops = deepcopy(OPS)
                    node = ops[i][1] if not n else ops[i][2][n - 1]
                    node[field] = bad
                    with self.subTest(op=code, node=n, field=field), self.assertRaises(Refuse):
                        decode(SIB, ops, b'\4')
            with self.assertRaises(Refuse):
                decode(SIB, OPS[:i] + OPS[i+1:], b'\4')
        # Consistently rename one temp, but partly alias another; ordinary SSA equality is insufficient.
        overlap = deepcopy(OPS)
        overlap[1][1][1] = ADDR[1] + 2
        with self.assertRaises(Refuse):
            decode(SIB, overlap, b'\4')
        for rhs in (ADDR, PTR, xmm(6), ['ram', 0, 4]):
            with self.assertRaises(Refuse):
                decode(SIB, [*OPS[:-1], arithmetic(6, rhs)], b'\4')

    def test_compiler_operands(self):
        row = [PC, 6, 'SUBSS', OPS]
        self.assertEqual(scalar.lower(row, PREFIX + SIB, b'\4'),
                         ['sse32::mem(m,s,pc,sse32::Op::sub,6,u32(0xffffffe0u+s.reg(20,4)+s.reg(8,4)*4));'])
        row = [PC, 4, 'MULSS', [arithmetic(2, xmm(4), 'FLOAT_MULT')]]
        self.assertEqual(scalar.lower(row, PREFIX + bytes.fromhex('f30f59d4'), b''),
                         ['sse32::reg(m,s,pc,sse32::Op::mul,2,4);'])


if __name__ == '__main__':
    unittest.main()
