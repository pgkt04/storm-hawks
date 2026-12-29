"""Invented packed-single byte/graph witnesses only. Never evaluate the operations."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
import packed_math_shape as packed
from x87_shapes import Address


PC = 0x510000


def reg(offset, size=4):
    return ['register', offset, size]


def lanes(code, dst, space, src):
    return [[code, reg(dst + i), [reg(dst + i), [space, src + i, 4]]] for i in (0, 4, 8, 12)]


def fixture(form, encoding, graph, widths=b''):
    raw = bytes.fromhex(encoding)
    return [PC, len(raw), form, graph], raw, widths


def memory(disp='d0', offset=0xffffffd0, snapshot=902400):
    return fixture('MULPS', '0f 59 74 24 ' + disp, [
        ['INT_ADD', ['unique', 30208, 4], [['const', offset, 4], reg(16)]],
        ['LOAD', ['unique', 42496, 16], [['space', 'ram', 0], ['unique', 30208, 4]]],
        ['COPY', ['unique', snapshot, 16], [['unique', 42496, 16]]],
        *lanes('FLOAT_MULT', 0x1380, 'unique', snapshot)], b'\x04')


def cases():
    yield fixture('ADDPS', '0f 58 ef', lanes('FLOAT_ADD', 0x1340, 'register', 0x13c0)), ('add', 5, 7)
    yield fixture('SUBPS', '0f 5c d3', lanes('FLOAT_SUB', 0x1280, 'register', 0x12c0)), ('sub', 2, 3)
    yield fixture('MULPS', '0f 59 e4', lanes('FLOAT_MULT', 0x1300, 'register', 0x1300)), ('mul', 4, 4)
    yield fixture('MAXPS', '0f 5f f9', [
        ['CALLOTHER', reg(0x13c0, 16), [['const', 129, 4], reg(0x13c0, 16), reg(0x1240, 16)]]
    ]), ('max', 7, 1)
    yield fixture('MINPS', '0f 5d ca', [
        ['CALLOTHER', reg(0x1240, 16), [['const', 131, 4], reg(0x1240, 16), reg(0x1280, 16)]]
    ]), ('min', 1, 2)
    yield memory(), ('mul', 6, Address(16, None, 1, 0xffffffd0))
    yield memory('10', 16), ('mul', 6, Address(16, None, 1, 16))


def corrupt(node):
    # Alter one edge only, including a repeated use of the right temporary.
    if type(node) is list:
        for i, item in enumerate(node):
            for bad in corrupt(item):
                yield [*node[:i], bad, *node[i+1:]]
    elif type(node) is int:
        yield node ^ 4
        if node in (4, 16):
            yield 20 - node  # a valid width, but for the wrong operand
        if node == 0:
            yield False
    else:
        yield node + '!'


class PackedMathShape(unittest.TestCase):
    def test_ordered_operands(self):
        for args, expected in cases():
            with self.subTest(raw=args[1]):
                plan = packed.decode(*args)
                self.assertEqual((plan.op, plan.dst, plan.src), expected)

    def test_exact_graph(self):
        for (row, raw, widths), _ in cases():
            graph = row[3]
            for change in corrupt(graph):
                with self.assertRaises(Refuse):
                    packed.lower([*row[:3], change], raw, widths)
            for i in range(len(graph)):
                with self.assertRaises(Refuse):
                    packed.lower([*row[:3], graph[:i] + graph[i+1:]], raw, widths)
            for change in (graph + graph[:1], graph[:-1] + [[graph[-1][0], None, graph[-1][2]]]):
                with self.assertRaises(Refuse):
                    packed.lower([*row[:3], change], raw, widths)
            if len(graph) > 1:
                with self.assertRaises(Refuse):
                    packed.lower([*row[:3], [*graph[:-2], graph[-1], graph[-2]]], raw, widths)

    def test_no_commutation_or_extrema_substitution(self):
        for (row, raw, widths), (_, dst, src) in cases():
            inputs = row[3][-1][2]
            if row[2] in ('MINPS', 'MAXPS'):
                inputs[0][1] ^= 2  # exchange the two valid userop IDs
                with self.assertRaises(Refuse):
                    packed.lower(row, raw, widths)
                inputs[0][1] ^= 2
            if dst != src:
                inputs[-2:] = inputs[-2:][::-1]
                with self.assertRaises(Refuse):
                    packed.lower(row, raw, widths)

    def test_exact_bytes_extent_and_widths(self):
        for (row, raw, widths), _ in cases():
            for i in range(len(raw)):
                for bit in (1, 8, 64):
                    with self.assertRaises(Refuse):
                        packed.lower(row, raw[:i] + bytes([raw[i] ^ bit]) + raw[i+1:], widths)
            for other in (b'\xf3' + raw, b'\x66' + raw, raw + b'\x00\x00', raw[:-1]):
                with self.assertRaises(Refuse):
                    packed.lower([PC, len(other), *row[2:]], other, widths)
            for bad in (None, bytearray(widths), widths + b'\x04', b'\x10', b'\x08', b'' if widths else b'\x00'):
                with self.assertRaises(Refuse):
                    packed.lower(row, raw, bad)
            for bad in ([TEXT[1] - 1, *row[1:]], [PC, True, *row[2:]], [PC, len(raw), [], row[3]]):
                with self.assertRaises(Refuse):
                    packed.lower(bad, raw, widths)
            with self.assertRaises(Refuse):
                packed.lower(row, bytearray(raw), widths)

    def test_memory_is_one_typed_snapshot(self):
        for args in (memory(offset=0xd0), memory(snapshot=42496), memory(snapshot=902416)):
            with self.assertRaises(Refuse):
                packed.lower(*args)
        row, raw, widths = memory()
        for selector in (['const', 417, 4], ['space', 'ram', False], ['space', 'register', 0]):
            row[3][1][2][0] = selector
            with self.assertRaises(Refuse):
                packed.lower(row, raw, widths)
        row, raw, widths = memory()
        row[3][-1][2][-1][1] = 42496 + 12  # valid lane, wrong snapshot
        with self.assertRaises(Refuse):
            packed.lower(row, raw, widths)
        row, raw, widths = memory()
        for op in row[3][3:]:
            op[0] = 'FLOAT_ADD'
        with self.assertRaises(Refuse):
            packed.lower([PC, 5, 'ADDPS', row[3]], b'\x0f\x58' + raw[2:], widths)


if __name__ == '__main__':
    unittest.main()
