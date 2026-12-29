"""Invented operand/byte/selector signatures only; no guest instructions are executed."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
import wide_shapes


PC = 0x500000


def r(off, w=4):
    return ['register', off, w]


def u(off, w=8):
    return ['unique', off, w]


def c(value):
    return ['const', value, 4]


def op(code, out, *inputs):
    return [code, out, list(inputs)]


def fixture(form, hex_bytes, src, address=None, addition=None):
    prefix = [] if addition is None else [addition]
    read = [] if address is None else [op('LOAD', src, ['space', 'ram', 0], address)]
    if form == 'MUL':
        a, b, product = u(531712), u(531968), u(532480)
        graph = [*prefix, op('INT_ZEXT', a, r(0)), *read, op('INT_ZEXT', b, src),
                 op('INT_MULT', product, a, b), op('SUBPIECE', r(8), product, c(4)),
                 op('INT_NOTEQUAL', r(512, 1), r(8), c(0)), op('COPY', r(523, 1), r(512, 1)),
                 op('SUBPIECE', r(0), product, c(0))]
    else:
        if form == 'DIV':
            slots = (437248, 437504, 437760, 438016, 438528, 439040, 439808)
            extend, divide, remainder = 'INT_ZEXT', 'INT_DIV', 'INT_REM'
        else:
            slots = (469248, 469504, 469760, 470016, 470528, 471040, 471808)
            extend, divide, remainder = 'INT_SEXT', 'INT_SDIV', 'INT_SREM'
        b, hi, shift, lo, pair, q, rem = map(u, slots)
        graph = [*prefix, *read, op(extend, b, src), op('INT_ZEXT', hi, r(8)),
                 op('INT_LEFT', shift, hi, c(32)), op('INT_ZEXT', lo, r(0)),
                 op('INT_OR', pair, shift, lo), op(divide, q, pair, b), op('SUBPIECE', r(0), q, c(0)),
                 op(remainder, rem, pair, b), op('SUBPIECE', r(8), rem, c(0))]
    raw = bytes.fromhex(hex_bytes)
    return [PC, len(raw), form, graph], raw, b'\x04' if read else b''


def cases():
    # Explicit architectural source aliases low/high and distinct from both.
    yield fixture('MUL', 'f7 e2', r(8)), (8, None)
    yield fixture('IDIV', 'f7 f8', r(0)), (0, None)
    yield fixture('DIV', 'f7 f1', r(4)), (4, None)
    # Both address-alias operations must read RAM before changing EAX or EDX.
    ptr, val = u(26112, 4), u(94720, 4)
    yield fixture('MUL', 'f7 62 91', val, ptr, op('INT_ADD', ptr, r(8), c(0xffffff91))), (8, 0xffffff91)
    ptr = u(26624, 4)
    yield fixture('IDIV', 'f7 b8 00 00 00 80', val, ptr, op('INT_ADD', ptr, r(0), c(0x80000000))), (0, 0x80000000)
    ptr = u(30208, 4)
    yield fixture('DIV', 'f7 74 24 f8', val, ptr, op('INT_ADD', ptr, c(0xfffffff8), r(16))), (16, 0xfffffff8)
    yield fixture('DIV', 'f7 35 fc ff ff ff', ['ram', 0xfffffffc, 4]), (None, 0xfffffffc)


def mutations(node):
    # Replace individual leaves only, including single uses of an otherwise
    # correctly typed/addressed temporary reused by multiple operations.
    if type(node) is list:
        for i, part in enumerate(node):
            for changed in mutations(part):
                yield [*node[:i], changed, *node[i + 1:]]
    elif type(node) is int:
        yield node ^ 1
        if node in (1, 4, 8):
            yield 4 if node == 8 else 8  # wrong width even though the other node width is supported
        if node in (0, 1):
            yield bool(node)
        if node in (0, 1, 4):
            yield float(node)
    else:
        yield node + '!'


class WideShapes(unittest.TestCase):
    def test_prewrite_operand_identity(self):
        for (row, raw, widths), expected in cases():
            with self.subTest(form=row[2], raw=raw):
                operand = wide_shapes.decode(row, raw, widths)
                self.assertEqual((operand.reg, operand.disp), expected)

    def test_whole_graph_and_typed_operands(self):
        for (row, raw, widths), _ in cases():
            for changed in mutations(row[3]):
                with self.assertRaises(Refuse):
                    wide_shapes.decode([*row[:3], changed], raw, widths)
            for j in range(len(row[3])):
                with self.assertRaises(Refuse):
                    wide_shapes.decode([*row[:3], row[3][:j] + row[3][j+1:]], raw, widths)
            with self.assertRaises(Refuse):
                wide_shapes.decode([*row[:3], row[3] + row[3][:1]], raw, widths)

    def test_operand_aliases_and_operation_order(self):
        (row, raw, widths), _ = next(cases())  # MUL EDX
        ops = row[3]
        for changed in ([ops[1], ops[0], *ops[2:]],  # swap entry snapshots
                        [*ops[:5], op('COPY', r(512, 1), r(523, 1)), ops[6]],
                        [*ops[:3], op('SUBPIECE', r(0), u(532480), c(4)), *ops[4:]]):
            with self.assertRaises(Refuse):
                wide_shapes.decode([*row[:3], changed], raw, widths)
        # A self-consistent rename with the same width/def-use is not the pinned exporter shape.
        row, raw, widths = fixture('DIV', 'f7 f0', r(0))
        for item in row[3]:
            for node in [item[1], *item[2]]:
                if node[0] == 'unique' and node[1] == 437248:
                    # One aliasing object can be shared by sibling uses in this synthetic fixture.
                    node[1] = 0x34000
        with self.assertRaises(Refuse):
            wide_shapes.decode(row, raw, widths)

    def test_encoding_and_width_evidence(self):
        for (row, raw, widths), _ in cases():
            for other in (None, bytearray(widths), b'\x01', b'\x08', widths + b'\x04',
                          b'' if widths else b'\x00'):
                with self.assertRaises(Refuse):
                    wide_shapes.decode(row, raw, other)
            for prefix in (b'\x66', b'\x67', b'\xf0', b'\x64'):
                with self.assertRaises(Refuse):
                    wide_shapes.decode([PC, len(raw)+1, *row[2:]], prefix + raw, widths)
            for bad in (raw + b'\x00', b'\xf6' + raw[1:], bytes([raw[0], raw[1] ^ 8]) + raw[2:],
                        bytes([raw[0], raw[1] ^ 1]) + raw[2:]):
                with self.assertRaises(Refuse):
                    wide_shapes.decode([PC, len(bad), *row[2:]], bad, widths)
            for badrow in ([False, *row[1:]], [TEXT[1] - 1, *row[1:]], [PC, float(len(raw)), *row[2:]]):
                with self.assertRaises(Refuse):
                    wide_shapes.decode(badrow, raw, widths)

    def test_memory_shapes_not_interchangeable(self):
        absolute, raw, widths = fixture('DIV', 'f7 35 ff ff ff ff', ['ram', 0xffffffff, 4])
        with self.assertRaises(Refuse):
            wide_shapes.decode(absolute, raw, widths)
        for form, modrm in [('MUL', '25'), ('IDIV', '3d')]:
            with self.assertRaises(Refuse):
                wide_shapes.decode(*fixture(form, 'f7 '+modrm+' 78 56 34 12', ['ram', 0x12345678, 4]))
        (row, raw, widths), _ = list(cases())[-2]
        for bad_sib in (0x23, 0x25, 0x64, 0xa4):
            with self.assertRaises(Refuse):
                wide_shapes.decode(row, raw[:2] + bytes([bad_sib]) + raw[3:], widths)
        for selector in (['const', 417, 4], ['space', 'ram', False], ['space', 'register', 0]):
            ptr = u(30208, 4)
            bad = [row[3][0], op('LOAD', u(94720, 4), selector, ptr), *row[3][2:]]
            with self.assertRaises(Refuse):
                wide_shapes.decode([*row[:3], bad], raw, widths)


if __name__ == '__main__':
    unittest.main()
