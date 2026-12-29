"""Synthetic, instruction-independent tests of the thread operand classifier."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from thread_view import Field, Operand, stack_base_use, thread_operand


def reg(n):
    return ['register', n, 4]


def unique(n):
    return ['unique', n, 4]


def number(n):
    return ['const', n, 4]


def memory(width=4, *, indexed=False):
    return ['const', 901, width] if indexed else ['space', 'ram', 0]


def mov(off, register=0, *, base=0x110, store=False, indexed=False):
    addr, value = unique(8), unique(16)
    add = ['INT_ADD', addr, [reg(base), number(off)]]
    if store:
        return [add, ['COPY', value, [reg(register)]],
                ['STORE', None, [memory(indexed=indexed), unique(8), unique(16)]]]
    return [add, ['LOAD', value, [memory(indexed=indexed), unique(8)]],
            ['COPY', reg(register), [unique(16)]]]


def push():
    return mov(0, indexed=True)[:2] + [
        ['COPY', unique(24), [unique(16)]],
        ['INT_SUB', reg(16), [reg(16), number(4)]],
        ['STORE', None, [memory(8, indexed=True), reg(16), unique(24)]]]


class ThreadOperandTests(unittest.TestCase):
    def test_thread_fields(self):
        self.assertEqual(thread_operand(6, 'MOV', mov(0)), Operand(Field.EXCEPTION_LIST, 'read', 0))
        self.assertEqual(thread_operand(7, 'MOV', mov(0, 4, store=True)), Operand(Field.EXCEPTION_LIST, 'write', 4))
        self.assertEqual(thread_operand(6, 'MOV', mov(24)), Operand(Field.SELF, 'read', 0))
        tls = thread_operand(7, 'MOV', mov(44, 8))
        self.assertEqual(tls.field, Field.TLS_VECTOR)
        self.assertFalse(tls.supported)
        for off in (4, 8, 12, 0x30, 0x100000018, -1):
            self.assertIsNone(thread_operand(6, 'MOV', mov(off)))
        for off in (24, 44):
            self.assertIsNone(thread_operand(6, 'MOV', mov(off, store=True)))

    def test_def_use_and_width(self):
        for path, replacement in [((0, 2, 0), reg(0x108)), ((0, 2, 1), reg(24)),
                                  ((1, 2, 1), unique(9)), ((2, 2, 0), unique(12)),
                                  ((1, 1, 2), 2), ((2, 1, 2), 8), ((1, 2, 0), ['space', 'io', 0]),
                                  ((2, 1, 1), 1), ((2, 1, 1), 32), ((2, 1, 1), 0x110)]:
            with self.subTest(path=path, replacement=replacement):
                ops = mov(24)
                i, j, k = path
                ops[i][j][k] = replacement
                self.assertIsNone(thread_operand(7, 'MOV', ops))
        overlap = mov(24)
        overlap[1][1] = overlap[2][2][0] = unique(10)
        self.assertIsNone(thread_operand(6, 'MOV', overlap))
        self.assertIsNone(thread_operand(6, 'MOV', mov(24, 4)))
        self.assertIsNone(thread_operand(6, 'LEA', mov(24)))
        for bad in ([], mov(24)[:-1], mov(24) + mov(0), mov(24, indexed=True)):
            self.assertIsNone(thread_operand(6, 'MOV', bad))

    def test_push_stack_is_not_thread_store(self):
        self.assertEqual(thread_operand(7, 'PUSH', push(), ram_id=901), Operand(Field.EXCEPTION_LIST, 'push', None))
        for idx, arg, replacement in [(0, 1, number(24)), (1, 0, memory(8, indexed=True)),
                                      (3, 1, number(8)), (4, 0, memory(4, indexed=True)),
                                      (4, 1, unique(8)), (4, 2, unique(16))]:
            bad = push()
            bad[idx][2][arg] = replacement
            self.assertIsNone(thread_operand(7, 'PUSH', bad, ram_id=901))
        self.assertIsNone(thread_operand(7, 'PUSH', push(), ram_id=902))

    def test_adjacent_stack_base(self):
        head = [100, 7, 'MOV', mov(24, 12)]
        tail = [107, 3, 'MOV', mov(4, 28, base=12)]
        self.assertEqual(stack_base_use(head, tail), Operand(Field.STACK_BASE, 'read', 28))
        for bad in [[108, *tail[1:]], [107, 3, 'MOV', mov(4, base=8)],
                    [107, 3, 'MOV', mov(8, base=12)], [107, 3, 'MOV', mov(4, base=12, store=True)]]:
            self.assertIsNone(stack_base_use(head, bad))
        self.assertIsNone(stack_base_use([100, 7, 'MOV', mov(44, 12)], tail))


if __name__ == '__main__':
    unittest.main()
