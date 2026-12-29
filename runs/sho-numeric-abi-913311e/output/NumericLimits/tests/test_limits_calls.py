"""Synthetic adversarial scoped-call inputs; no guest code or effects."""
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import limits_calls


MAX, EPS = 0x8a4284, 0x8a42c8


def instruction(pc, slot):
    return [pc, 6, 'CALL', [
        ['COPY', ['unique', 388864, 4], [['ram', slot, 4]]],
        ['INT_SUB', ['register', 16, 4], [['register', 16, 4], ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], ['register', 16, 4], ['const', pc + 6, 4]]],
        ['CALLIND', None, [['unique', 388864, 4]]],
    ]]


class LimitsCalls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = bytearray(0x4a0000)

    def recognize(self, row, owner, slot, *, width=b'\x08', denied=False, lost=False, thunk=False,
                  op=b'\xff\x15', operand=None):
        pc = row[0]
        start = pc - 0x400000
        self.image[start:start+6] = op + (slot if operand is None else operand).to_bytes(4, 'little')
        layout = SimpleNamespace(owner=lambda v: 0 if lost and v == pc + 6 else owner,
                                 thunks={owner} if thunk else set())
        approved = {} if denied else {pc: (owner, slot)}
        return limits_calls.match(approved, row, owner, self.image, layout, width)

    def test_pair_remains_two_separate_calls(self):
        for pc in (0x898cb1, 0x898cba):
            row = instruction(pc, MAX)
            self.assertEqual(self.recognize(row, 0x898cb0, MAX), 'limits_max')
            for change in ({'denied': True}, {'lost': True}, {'thunk': True}, {'width': b'\x04'},
                           {'width': b'\x08\x08'}, {'op': b'\xff\x25'}, {'operand': EPS}):
                with self.subTest(pc=pc, change=change):
                    self.assertIsNone(self.recognize(row, 0x898cb0, MAX, **change))

    def test_same_slot_or_consistent_relabel_is_not_authority(self):
        self.assertEqual(self.recognize(instruction(0x82058a, EPS), 0x81fe60, EPS), 'limits_epsilon')
        for pc, owner, slot in ((0x82058a, 0x81fe60, MAX), (0x82058a, 0x824900, EPS),
                                (0x820590, 0x81fe60, EPS), (0x898cb7, 0x898cb0, MAX)):
            with self.subTest(pc=pc, owner=owner, slot=slot):
                self.assertIsNone(self.recognize(instruction(pc, slot), owner, slot))

    def test_complete_return_and_indirection_graph(self):
        pc = 0x598b77
        for path, value in (((1,), 5), ((2,), 'JMP'), ((3,0,2,0,1), EPS), ((3,1,2,1,1), 8),
                            ((3,2,2,0,1), 'io'), ((3,2,2,1,1), 20), ((3,2,2,2,1), pc+5),
                            ((3,2,2,2,2), 8), ((3,3,0), 'BRANCHIND'), ((3,3,2,0,1), 388865)):
            row = instruction(pc, MAX)
            node = row
            for index in path[:-1]:
                node = node[index]
            node[path[-1]] = value
            with self.subTest(path=path):
                self.assertIsNone(self.recognize(row, 0x598680, MAX))


if __name__ == '__main__':
    unittest.main()
