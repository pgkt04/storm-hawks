"""Synthetic ADC/SBB shape and mutation tests. No translated instructions are executed."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import carry_shapes
from emit import BASE, TEXT, Refuse

PC = TEXT[0]
PREFIX = bytes(PC - BASE)


def reg(n, width=4):
    return ['register', n, width]


def tmp(n, width=4):
    return ['unique', n, width]


def imm(n, width=4):
    return ['const', n, width]


def fixture(form, a, b, *, address=None, prefix=()):
    """Raw test vector with explicit IDs, including duplicate accesses to a memory slot."""
    n = a[2]
    cf, of = reg(512, 1), reg(523, 1)
    if form == 'ADC':
        saved, first, carry, overflow = tmp(295168, n), tmp(296192, n), tmp(296448, 1), tmp(296960, 1)
        unsigned, signed, op = 'INT_CARRY', 'INT_SCARRY', 'INT_ADD'
    else:
        saved, first, carry, overflow = tmp(297984, n), tmp(299008, n), tmp(299264, 1), tmp(299776, 1)
        unsigned, signed, op = 'INT_LESS', 'INT_SBORROW', 'INT_SUB'
    lo, bits, lsb = tmp(301056, n), tmp(301312, 1), tmp(301568, 1)
    ops = [*prefix,
           ['INT_ZEXT' if n == 4 else 'COPY', saved, [cf]],
           [unsigned, cf, [a, b]],
           [signed, of, [a, b]],
           [op, first, [a, b]],
           [unsigned, carry, [first, saved]],
           ['BOOL_OR', cf, [cf, carry]],
           [signed, overflow, [first, saved]],
           ['BOOL_XOR', of, [of, overflow]],
           [op, a, [first, saved]],
           ['INT_SLESS', reg(519, 1), [a, imm(0, n)]],
           ['INT_EQUAL', reg(518, 1), [a, imm(0, n)]],
           ['INT_AND', lo, [a, imm(255, n)]],
           ['POPCOUNT', bits, [lo]],
           ['INT_AND', lsb, [bits, imm(1, 1)]],
           ['INT_EQUAL', reg(514, 1), [lsb, imm(0, 1)]]]
    if address is None:
        return ops, b''
    write = a[0] == 'unique'
    port = ['space', 'ram', 0]
    read = ['LOAD', a if write else b, [port, address]]
    if write:
        for i in (11, 10, 9):
            ops.insert(i + len(prefix), read)
        ops.insert(9 + len(prefix), ['STORE', None, [port, address, a]])
    for i in (3, 2, 1):
        ops.insert(i + len(prefix), read)
    return ops, b'\x04' * (7 if write else 3)


def vectors():
    yield 'SBB', '1b c0', fixture('SBB', reg(0), reg(0)), 'carry_reg<Carry::subtract,4>(s,0,s.reg(0,4));'
    yield 'SBB', '1a e5', fixture('SBB', reg(1, 1), reg(5, 1)), 'carry_reg<Carry::subtract,1>(s,1,s.reg(5,1));'
    yield 'SBB', '83 db 80', fixture('SBB', reg(12), imm(0xffffff80)), 'carry_reg<Carry::subtract,4>(s,12,0xffffff80u);'
    yield 'ADC', '81 d2 12 34 56 80', fixture('ADC', reg(8), imm(0x80563412)), 'carry_reg<Carry::add,4>(s,8,0x80563412u);'
    yield 'ADC', '13 c2', fixture('ADC', reg(0), reg(8)), 'carry_reg<Carry::add,4>(s,0,s.reg(8,4));'
    absolute = ['ram', 0x12345678, 4]
    yield 'ADC', '11 15 78 56 34 12', fixture('ADC', absolute, reg(8)), 'carry_mem<Carry::add,4>(s,0x12345678u,s.reg(8,4));'
    yield 'SBB', '1b 3d 78 56 34 12', fixture('SBB', reg(28), absolute), 'carry_reg<Carry::subtract,4>(s,28,s.load(0x12345678u,4));'
    yield 'ADC', '10 00', fixture('ADC', tmp(41216, 1), reg(0, 1), address=reg(0)), 'carry_mem<Carry::add,1>(s,s.reg(0,4),s.reg(0,1));'
    mem = fixture('ADC', tmp(41728), imm(0xffffffff), address=tmp(30208),
                  prefix=[['INT_ADD', tmp(30208), [imm(28), reg(16)]]])
    yield 'ADC', '83 54 24 1c ff', mem, 'carry_mem<Carry::add,4>(s,u32(s.reg(16,4)+0x1cu),0xffffffffu);'
    mem = fixture('ADC', reg(0), tmp(94720), address=tmp(26112),
                  prefix=[['INT_ADD', tmp(26112), [reg(0), imm(0xffffff94)]]])
    yield 'ADC', '13 40 94', mem, 'carry_reg<Carry::add,4>(s,0,s.load(u32(s.reg(0,4)+0xffffff94u),4));'
    mem = fixture('SBB', reg(8), tmp(94720), address=tmp(32512),
                  prefix=[['INT_ADD', tmp(32512), [imm(512), reg(16)]]])
    yield 'SBB', '1b 94 24 00 02 00 00', mem, 'carry_reg<Carry::subtract,4>(s,8,s.load(u32(s.reg(16,4)+0x200u),4));'


def cases():
    for form, encoding, (ops, widths), statement in vectors():
        raw = bytes.fromhex(encoding)
        yield (PC, len(raw), form, ops), PREFIX + raw, widths, statement


def changed_leaves(value):
    # Rebuild only the path to one leaf; identical register or LOAD nodes elsewhere
    # in the fixture must not silently follow the changed occurrence.
    if type(value) is list:
        for i, child in enumerate(value):
            for mutation in changed_leaves(child):
                yield [*value[:i], mutation, *value[i + 1:]]
    elif type(value) is int:
        yield value ^ 1
        if value in (0, 1):
            yield bool(value)
    elif value is None:
        yield reg(0)
    else:
        yield value + '_other'


class CarryShapes(unittest.TestCase):
    def test_checked_access_and_retirement(self):
        for row, image, widths, line in cases():
            with self.subTest(line=line):
                self.assertEqual(carry_shapes.lower(row, image, widths), [line, 's.retire();'])

    def test_each_encoded_bit_is_bound(self):
        for row, image, widths, _ in cases():
            for i in range(len(PREFIX), len(image)):
                for bit in range(8):
                    mutated = image[:i] + bytes([image[i] ^ (1 << bit)]) + image[i+1:]
                    with self.assertRaises(Refuse):
                        carry_shapes.lower(row, mutated, widths)

    def test_every_ir_leaf_and_effect_is_bound(self):
        for row, image, widths, _ in cases():
            ops = row[3]
            for mutation in changed_leaves(ops):
                with self.assertRaises(Refuse):
                    carry_shapes.lower((*row[:3], mutation), image, widths)
            for i in range(len(ops)):
                with self.assertRaises(Refuse):
                    carry_shapes.lower((*row[:3], ops[:i] + ops[i + 1:]), image, widths)
            with self.assertRaises(Refuse):
                carry_shapes.lower((*row[:3], ops + [ops[0]]), image, widths)

    def test_saved_input_not_new_cf(self):
        row, image, widths, _ = next(cases())
        for i in (4, 6, 8):
            ops = deepcopy(row[3])
            ops[i][2][1] = reg(512, 1)
            with self.assertRaises(Refuse):
                carry_shapes.lower((*row[:3], ops), image, widths)
        # A consistent renaming that aliases the saved CF and partial difference
        # destroys the input even if all widths and opcodes still look correct.
        ops = deepcopy(row[3])
        ops[0][1][1] = 299008
        with self.assertRaises(Refuse):
            carry_shapes.lower((*row[:3], ops), image, widths)

    def test_each_selector_width_and_count_is_exact(self):
        for row, image, widths, _ in cases():
            wrong = [None, bytearray(widths), widths + b'\x04']
            if widths:
                wrong.append(widths[:-1])
                wrong.extend(widths[:i] + b'\x08' + widths[i+1:] for i in range(len(widths)))
            for mutation in wrong:
                with self.assertRaises(Refuse):
                    carry_shapes.lower(row, image, mutation)

    def test_unproved_encodings_and_extent(self):
        row, image, widths, _ = next(cases())
        for bad in ((), (True, *row[1:]), (PC, 2.0, *row[2:]), (PC, 2, 'ADC', row[3]),
                    (TEXT[1] - 1, *row[1:]), (PC, 2, 'SBB', None)):
            with self.assertRaises(Refuse):
                carry_shapes.lower(bad, image, widths)
        for prefix in (b'\xf0', b'\x66', b'\x67', b'\x64', b'\xf3'):
            with self.assertRaises(Refuse):
                carry_shapes.lower((PC, 3, *row[2:]), PREFIX + prefix + b'\x1b\xc0', widths)
        with self.assertRaises(Refuse):
            carry_shapes.lower(row, image[:-1], widths)
        ops, widths = fixture('ADC', ['ram', 0xfffffffe, 4], reg(8))
        with self.assertRaises(Refuse):
            carry_shapes.lower((PC, 6, 'ADC', ops), PREFIX + bytes.fromhex('11 15 fe ff ff ff'), widths)


if __name__ == '__main__':
    unittest.main()
