"""Structural ROL/ROR translation tests. Never execute a guest operation or emitted code."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import rotate_shapes
from emit import BASE, TEXT, Refuse

PC = TEXT[0]
PREFIX = bytes(PC - BASE)


def t(offset, width=4):
    return ['unique', offset, width]


def c(value):
    return ['const', value, 4]


CF, OF = ['register', 512, 1], ['register', 523, 1]
ECX = ['register', 4, 4]


def implicit():
    return [['INT_SLESS', CF, [ECX, c(0)]],
            ['INT_LEFT', t(594688), [ECX, c(1)]],
            ['INT_ZEXT', t(594944), [CF]],
            ['INT_OR', ECX, [t(594688), t(594944)]],
            ['INT_SLESS', t(595456, 1), [ECX, c(0)]],
            ['INT_XOR', OF, [CF, t(595456, 1)]]]


def immediate(form, amount):
    # ECX overlaps CL; the source here must still be the literal byte, never CL.
    if form == 'ROL':
        count, zero, carry = t(597760), t(309760, 1), t(310272, 1)
        one, sign, overflow = t(310528, 1), t(310784, 1), t(311040, 1)
        head = [['INT_AND', count, [c(amount), c(31)]],
                ['INT_LEFT', t(598016), [ECX, count]],
                ['INT_SUB', t(598272), [c(32), count]],
                ['INT_RIGHT', t(598528), [ECX, t(598272)]],
                ['INT_OR', ECX, [t(598016), t(598528)]],
                ['INT_EQUAL', zero, [count, c(0)]],
                ['INT_AND', t(310016), [ECX, c(1)]],
                ['INT_NOTEQUAL', carry, [t(310016), c(0)]]]
        middle = [['INT_SLESS', sign, [ECX, c(0)]]]
    else:
        count, zero, carry = t(615680), t(311296, 1), t(311552, 1)
        one, sign, overflow = t(311808, 1), t(312320, 1), t(312576, 1)
        head = [['INT_AND', count, [c(amount), c(31)]],
                ['INT_RIGHT', t(615936), [ECX, count]],
                ['INT_SUB', t(616192), [c(32), count]],
                ['INT_LEFT', t(616448), [ECX, t(616192)]],
                ['INT_OR', ECX, [t(615936), t(616448)]],
                ['INT_EQUAL', zero, [count, c(0)]],
                ['INT_SLESS', carry, [ECX, c(0)]]]
        middle = [['INT_LEFT', t(312064), [ECX, c(1)]],
                  ['INT_SLESS', sign, [t(312064), c(0)]]]
    return [*head,
            ['COPY', t(0, 1), [zero]],
            ['INT_MULT', t(256, 1), [t(0, 1), CF]],
            ['BOOL_NEGATE', t(512, 1), [zero]],
            ['COPY', t(768, 1), [t(512, 1)]],
            ['INT_MULT', t(1024, 1), [t(768, 1), carry]],
            ['INT_OR', CF, [t(256, 1), t(1024, 1)]],
            ['INT_EQUAL', one, [count, c(1)]],
            *middle,
            ['INT_XOR', overflow, [CF, sign]],
            ['COPY', t(0, 1), [one]],
            ['INT_MULT', t(256, 1), [t(0, 1), overflow]],
            ['BOOL_NEGATE', t(512, 1), [one]],
            ['COPY', t(768, 1), [t(512, 1)]],
            ['INT_MULT', t(1024, 1), [t(768, 1), OF]],
            ['INT_OR', OF, [t(256, 1), t(1024, 1)]]]


def cases():
    yield 'ROL', b'\xd1\xc1', implicit(), 'rotate_reg<Rotate::left,4>(s,4,0x1u);'
    yield 'ROL', b'\xc1\xc1\x21', immediate('ROL', 33), 'rotate_reg<Rotate::left,4>(s,4,0x21u);'
    yield 'ROR', b'\xc1\xc9\xe0', immediate('ROR', 224), 'rotate_reg<Rotate::right,4>(s,4,0xe0u);'


def mutations(node):
    # Replace a single occurrence, even for a repeated varnode or a reused scratch slot.
    if type(node) is list:
        for i, child in enumerate(node):
            for changed in mutations(child):
                yield [*node[:i], changed, *node[i+1:]]
    elif type(node) is int:
        yield node ^ 1
        yield float(node)
        if node in (0, 1):
            yield bool(node)
    else:
        yield node + '_other'


def rename(node, before, after):
    if node == before:
        return after
    if type(node) is list:
        return [rename(n, before, after) for n in node]
    return node


def lower(form, raw, ops, widths=b''):
    return rotate_shapes.lower((PC, len(raw), form, ops), PREFIX + raw, widths)


class RotateShapes(unittest.TestCase):
    def test_checked_calls_keep_the_unmasked_byte(self):
        for form, raw, ops, line in cases():
            self.assertEqual(lower(form, raw, ops), [line, 's.retire();'])
        for form, modrm, op in (('ROL', 0xc1, 'left'), ('ROR', 0xc9, 'right')):
            for n in (0, 1, 2, 31, 32, 33, 127, 128, 255):
                self.assertEqual(lower(form, bytes((0xc1, modrm, n)), immediate(form, n)),
                                 [f'rotate_reg<Rotate::{op},4>(s,4,{n:#x}u);', 's.retire();'])

    def test_all_bytes_and_selectors_bound(self):
        for form, raw, ops, _ in cases():
            for i in range(len(raw)):
                for bit in range(8):
                    other = raw[:i] + bytes([raw[i] ^ (1 << bit)]) + raw[i+1:]
                    with self.assertRaises(Refuse):
                        lower(form, other, ops)
            for widths in (None, bytearray(), (), b'\x04', b'\x00', b'\x04\x04'):
                with self.assertRaises(Refuse):
                    lower(form, raw, ops, widths)
            for other in ('RCL', 'RCR', 'ROR' if form == 'ROL' else 'ROL', None):
                with self.assertRaises(Refuse):
                    lower(other, raw, ops)

    def test_every_ir_leaf_order_and_effect_bound(self):
        for form, raw, ops, _ in cases():
            for wrong in mutations(ops):
                with self.assertRaises(Refuse):
                    lower(form, raw, wrong)
            for i in range(len(ops)):
                with self.assertRaises(Refuse):
                    lower(form, raw, ops[:i] + ops[i+1:])
                with self.assertRaises(Refuse):
                    lower(form, raw, ops[:i] + [ops[i]] + ops[i:])
                if i:
                    with self.assertRaises(Refuse):
                        lower(form, raw, ops[:i-1] + [ops[i], ops[i-1]] + ops[i+1:])

    def test_reused_temporaries_do_not_license_aliases(self):
        for form, raw, ops, _ in cases():
            if len(raw) != 3:
                continue
            count, first = ops[0][1], ops[1][1]
            for before, after in ((count, first), (first, t(count[1] + 1)), (count, ECX),
                                  (count, t(0)), (t(768, 1), t(256, 1)), (CF, OF), (ECX, ['ram', 4, 4])):
                with self.assertRaises(Refuse):
                    lower(form, raw, rename(ops, before, after))
            # The same masked distance cannot license a different immediate or a CL read.
            for source in (c(raw[2] & 31), ['register', 4, 1], ECX):
                with self.assertRaises(Refuse):
                    lower(form, raw, [['INT_AND', count, [source, c(31)]], *ops[1:]])

    def test_unwitnessed_memory_cl_width_and_prefix_forms(self):
        for form, raw, ops, _ in cases():
            for prefix in (b'\x66', b'\x67', b'\xf0', b'\x64', b'\xf3'):
                with self.assertRaises(Refuse):
                    lower(form, prefix + raw, ops)
            for opcode in (0xd0, 0xd2, 0xd3, 0xc0):
                with self.assertRaises(Refuse):
                    lower(form, bytes((opcode, raw[1])) + (raw[2:] if opcode == 0xc0 else b''), ops)
            memory = bytes((raw[0], raw[1] & 63)) + raw[2:]
            with self.assertRaises(Refuse):
                lower(form, memory, ops)
            slot, ram = t(41728), ['space', 'ram', 0]
            access = [['LOAD', slot, [ram, ECX]], *rename(ops, ECX, slot), ['STORE', None, [ram, ECX, slot]]]
            with self.assertRaises(Refuse):
                lower(form, memory, access, b'\x04\x04')
        for form, raw, ops in (('ROR', b'\xd1\xc9', immediate('ROR', 1)),
                               ('ROL', b'\xd1\xc1', immediate('ROL', 1)), ('ROL', b'\xc1\xc1\x01', implicit())):
            with self.assertRaises(Refuse):
                lower(form, raw, ops)

    def test_malformed_rows_are_refusals(self):
        form, raw, ops, _ = next(cases())
        image = PREFIX + raw
        for row in (None, (), (PC, 2, form), (True, 2, form, ops), (PC, 2.0, form, ops),
                    (TEXT[1] - 1, 2, form, ops), (PC, 2, form, None), (PC, 2, form, [None])):
            with self.assertRaises(Refuse):
                rotate_shapes.lower(row, image, b'')
        for wrong in (image[:-1], None, bytearray(image)):
            with self.assertRaises(Refuse):
                rotate_shapes.lower((PC, 2, form, ops), wrong, b'')


if __name__ == '__main__':
    unittest.main()
