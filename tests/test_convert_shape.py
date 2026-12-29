"""Synthetic CVTSI2SS/CVTTSS2SI records, including hostile encodings and IR edits."""
from copy import deepcopy
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import convert_shape as convert
from emit import Refuse
from x87_shapes import Address


PC = 0x401000
PREFIX = bytes(0x1000)
SEL = ['space', 'ram', 0]
FORMS = {'CVTSI2SS': (0x2a, 'INT2FLOAT'), 'CVTTSS2SI': (0x2c, 'TRUNC')}


def xmm(number):
    return ['register', 0x1200 + 64 * number, 4]


def gpr(number):
    return ['register', 4 * number, 4]


def files(form):
    """(destination, source) register constructors."""
    return (xmm, gpr) if form == 'CVTSI2SS' else (gpr, xmm)


def decode(data, ops, side=b'', form='CVTSI2SS'):
    return convert.decode((PC, len(data), form, ops), PREFIX + data, side)


ADDR, SCALE, PTR, LOAD = (['unique', n, 4] for n in (32, 40, 48, 56))


def indexed(form):
    """reg 6, [ebp+edx*4-0x20]"""
    opcode, code = FORMS[form]
    ops = [['INT_ADD', ADDR, [['const', 0xffffffe0, 4], gpr(5)]],
           ['INT_MULT', SCALE, [gpr(2), ['const', 4, 4]]],
           ['INT_ADD', PTR, [ADDR, SCALE]], ['LOAD', LOAD, [SEL, PTR]],
           [code, files(form)[0](6), [LOAD]]]
    return bytes((0xf3, 0x0f, opcode, 0x74, 0x95, 0xe0)), ops


class ConvertShape(unittest.TestCase):
    def refuse(self, *args, **kw):
        with self.assertRaises(Refuse):
            decode(*args, **kw)

    def test_every_register_pair_and_file(self):
        for form, (opcode, code) in FORMS.items():
            to, of = files(form)
            for dst in range(8):
                for src in range(8):
                    data = bytes((0xf3, 0x0f, opcode, 0xc0 | dst << 3 | src))
                    good = [[code, to(dst), [of(src)]]]
                    want = (dst, 4 * src) if form == 'CVTSI2SS' else (4 * dst, src)
                    plan = decode(data, good, form=form)
                    self.assertEqual((plan.op, plan.dst, plan.src), (form.lower(), *want))
                    self.refuse(data, good, b'\4', form=form)
                    # Same numbers, wrong register file or exchanged operands.
                    self.refuse(data, [[code, of(dst), [to(src)]]], form=form)
                    self.refuse(data, [[code, of(src), [to(dst)]]], form=form)
                    if src != dst:
                        self.refuse(data, [[code, to(src), [of(dst)]]], form=form)

    def test_memory_addressing(self):
        for form, (opcode, code) in FORMS.items():
            out = files(form)[0](6)
            head = bytes((0xf3, 0x0f, opcode))
            last = [['LOAD', LOAD, [SEL, PTR]], [code, out, [LOAD]]]

            def at(base):
                return [['LOAD', LOAD, [SEL, base]], [code, out, [LOAD]]]
            cases = [
                ('30', at(gpr(0)), Address(0, None, 1, 0)),
                ('7500', at(gpr(5)), Address(20, None, 1, 0)),
                ('3424', at(gpr(4)), Address(16, None, 1, 0)),
                ('75f8', [['INT_ADD', PTR, [gpr(5), ['const', 0xfffffff8, 4]]], *last],
                 Address(20, None, 1, 0xfffffff8)),
                ('b194000000', [['INT_ADD', PTR, [gpr(1), ['const', 148, 4]]], *last],
                 Address(4, None, 1, 148)),
                ('742408', [['INT_ADD', PTR, [['const', 8, 4], gpr(4)]], *last], Address(16, None, 1, 8)),
                ('349534120000', [['INT_MULT', SCALE, [gpr(2), ['const', 4, 4]]],
                                  ['INT_ADD', PTR, [['const', 0x1234, 4], SCALE]], *last],
                 Address(None, 8, 4, 0x1234)),
            ]
            for tail, ops, ea in cases:
                data = head + bytes.fromhex(tail)
                with self.subTest(form=form, tail=tail):
                    self.assertEqual(decode(data, ops, b'\4', form).src, ea)
                    self.refuse(data, ops, b'', form)
                    self.refuse(data, ops[:-1], b'\4', form)
            data, ops = indexed(form)
            self.assertEqual(decode(data, ops, b'\4', form).src, Address(20, 8, 4, 0xffffffe0))
            # The SIB and plain base+displacement operand orders are distinct evidence.
            self.refuse(head + bytes.fromhex('742408'),
                        [['INT_ADD', PTR, [gpr(4), ['const', 8, 4]]], *last], b'\4', form)

            absolute = head + bytes.fromhex('35fcffffff')
            direct = [[code, out, [['ram', 0xfffffffc, 4]]]]
            self.assertEqual(decode(absolute, direct, form=form).src, Address(None, None, 1, 0xfffffffc))
            self.refuse(absolute, direct, b'\4', form)
            self.refuse(absolute, [[code, out, [['ram', 0xfffffff8, 4]]]], form=form)
            self.refuse(head + bytes.fromhex('35fdffffff'), [[code, out, [['ram', 0xfffffffd, 4]]]], form=form)

    def test_neighbouring_instructions(self):
        for form in FORMS:
            data, ops = indexed(form)
            reg = [[FORMS[form][1], files(form)[0](6), [files(form)[1](0)]]]
            for tail, body, side in ((data[3:], ops, b'\4'), (b'\xf0', reg, b'')):
                own = f'f30f{data[2]:02x}'
                self.assertIsNotNone(decode(bytes.fromhex(own) + tail, body, side, form))
                # MMX, packed, double, rounding, 64-bit, VEX and additionally prefixed spellings.
                for head in ('0f2a', '660f2a', 'f20f2a', 'f3480f2a', 'f34c0f2a', '48f30f2a', 'c5fa2a',
                             '0f2c', '660f2c', 'f20f2c', 'f3480f2c', 'f34c0f2c', '48f30f2c', 'c5fa2c',
                             '0f2d', '660f2d', 'f20f2d', 'f30f2d', '0f5b', '660f5b', 'f30f5b', 'f30fe6',
                             'f30f5a', 'f30f10', '66f30f2a', 'f366' + '0f2a', 'f3f30f2a', 'f0f30f2a',
                             '67f30f2a', '64f30f2a', '66f30f2c', 'f3660f2c', 'f3f30f2c', 'f0f30f2c',
                             '67f30f2c', '64f30f2c', *({'f30f2a', 'f30f2c'} - {own})):
                    with self.subTest(form=form, head=head):
                        self.refuse(bytes.fromhex(head) + tail, body, side, form)
                for name in ('CVTSI2SD', 'CVTTSD2SI', 'CVTSS2SI', 'CVTPI2PS', 'CVTTPS2PI', 'CVTDQ2PS',
                             'CVTTPS2DQ', 'VCVTSI2SS', 'cvtsi2ss', None, *(FORMS.keys() - {form})):
                    self.refuse(bytes.fromhex(own) + tail, body, side, name)

    def test_every_encoding_bit_and_extent(self):
        for form in FORMS:
            data, ops = indexed(form)
            for i in range(len(data)):
                for bit in range(8):
                    raw = bytearray(data)
                    raw[i] ^= 1 << bit
                    with self.subTest(form=form, byte=i, bit=bit):
                        self.refuse(bytes(raw), ops, b'\4', form)
            for raw in (data[1:], data + b'\0', data[:-1], data[:4], data[:3], b''):
                self.refuse(raw, ops, b'\4', form)
            # SIB without an index has no scale to ignore.
            self.refuse(data[:3] + bytes.fromhex('746408'),
                        [['INT_ADD', PTR, [['const', 8, 4], gpr(4)]], ['LOAD', LOAD, [SEL, PTR]], ops[-1]],
                        b'\4', form)
            for row, image, side in (((PC, 6, form, ops), PREFIX + data[:-1], b'\4'),
                                     ((PC - 1, 6, form, ops), PREFIX[:-1] + data, b'\4'),
                                     ((True, 6, form, ops), PREFIX + data, b'\4'),
                                     ((PC, 6, form), PREFIX + data, b'\4'),
                                     ((PC, 6, form, ops), bytearray(PREFIX + data), b'\4')):
                with self.assertRaises(Refuse):
                    convert.decode(row, image, side)

    def test_selector_sidecar_and_space(self):
        for form in FORMS:
            data, ops = indexed(form)
            for side in (None, b'', b'\0', b'\2', b'\10', b'\4\4', [4], bytearray(b'\4')):
                self.refuse(data, ops, side, form)
            for selector in (['space', 'io', 0], ['space', 'ram', False], ['space', 'ram', 4],
                             ['const', 417, 4]):
                bad = deepcopy(ops)
                bad[3][2][0] = selector
                self.refuse(data, bad, b'\4', form)

    def test_damaged_nodes_flow_and_effects(self):
        for form in FORMS:
            data, ops = indexed(form)
            for i, (code, out, args) in enumerate(ops):
                for n in range(1 + len(args)):
                    for field, bad in ((0, 'bogus'), (1, True), (1, 3), (2, 2), (2, 8), (2, True)):
                        # Unlike deepcopy, this separates each definition from its uses.
                        edited = json.loads(json.dumps(ops))
                        node = edited[i][1] if not n else edited[i][2][n - 1]
                        node[field] = bad
                        with self.subTest(form=form, op=code, node=n, field=field):
                            self.refuse(data, edited, b'\4', form)
                self.refuse(data, ops[:i] + ops[i + 1:], b'\4', form)
                self.refuse(data, ops[:i + 1] + ops[i:], b'\4', form)
            renamed = deepcopy(ops)     # definition and use together: the offset itself is arbitrary
            renamed[3][1][1] = 0x17200
            self.assertEqual(decode(data, renamed, b'\4', form), decode(data, ops, b'\4', form))
            for a, b in ((0, 2), (1, 2), (0, 1), (2, 3)):   # temporaries overlapping by two bytes
                edited = deepcopy(ops)
                edited[b][1][1] = edited[a][1][1] + 2
                self.refuse(data, edited, b'\4', form)
            out, code = ops[-1][1], ops[-1][0]
            for source in (ADDR, SCALE, PTR, gpr(6), xmm(6), ['ram', 0, 4], ['const', 0, 4]):
                self.refuse(data, [*ops[:-1], [code, out, [source]]], b'\4', form)
            # No other conversion, rounding step or second input is equivalent evidence.
            for other in ('INT2FLOAT', 'TRUNC', 'FLOAT2FLOAT', 'ROUND', 'FLOOR', 'CEIL', 'COPY'):
                if other != code:
                    self.refuse(data, [*ops[:-1], [other, out, [LOAD]]], b'\4', form)
            self.refuse(data, [*ops[:-1], [code, out, [LOAD, LOAD]]], b'\4', form)
            self.refuse(data, [*ops[:-1], [code, None, [LOAD]]], b'\4', form)
            for effect in (['COPY', ['register', 0x1384, 4], [['const', 0, 4]]],
                           ['COPY', ['register', 0x1384, 4], [['register', 0x1384, 4]]],
                           ['COPY', ['register', 512, 1], [['const', 0, 1]]],
                           ['COPY', gpr(7), [gpr(7)]]):
                self.refuse(data, [*ops, effect], b'\4', form)
            self.refuse(data, [*ops, ['STORE', None, [SEL, PTR, LOAD]]], b'\4\4', form)

    def test_no_wider_or_upper_lane(self):
        for form, (opcode, code) in FORMS.items():
            to, of = files(form)
            data = bytes((0xf3, 0x0f, opcode, 0xd1))
            for width, offset in ((2, 0), (8, 0), (16, 0), (4, 4), (4, 32)):
                for side in (0, 1):
                    nodes = [to(2), of(1)]
                    nodes[side] = ['register', nodes[side][1] + offset, width]
                    self.refuse(data, [[code, nodes[0], [nodes[1]]]], form=form)

    def test_service_operands(self):
        reg = {'CVTSI2SS': ('d1', xmm(2), gpr(1), 'cvtsi2ss_reg(m,s,pc,2,4)'),
               'CVTTSS2SI': ('d1', gpr(2), xmm(1), 'cvttss2si_reg(m,s,pc,8,1)')}
        dst = {'CVTSI2SS': 6, 'CVTTSS2SI': 24}
        for form, (tail, out, source, call) in reg.items():
            opcode, code = FORMS[form]
            data = bytes((0xf3, 0x0f, opcode)) + bytes.fromhex(tail)
            self.assertEqual(convert.lower([PC, 4, form, [[code, out, [source]]]], PREFIX + data, b''),
                             [f'sse32::{call};'])
            data, ops = indexed(form)
            self.assertEqual(convert.lower([PC, 6, form, ops], PREFIX + data, b'\4'),
                             [f'sse32::{form.lower()}_mem(m,s,pc,{dst[form]},'
                              'u32(0xffffffe0u+s.reg(20,4)+s.reg(8,4)*4));'])


if __name__ == '__main__':
    unittest.main()
