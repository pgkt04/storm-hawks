"""Synthetic, static IR inputs only. No instruction semantics or guest code are run."""

from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from cfg_edges import check_region


def row(va, n, m, code, *args):
    return [va, n, m, [[code, None, list(args)]]]


def edges(report):
    return [(e['kind'], e['target'], e['resolution']) for e in report['edges']]


class Edges(unittest.TestCase):
    def test_branch_into_gap_is_not_next_listed_instruction(self):
        b = row(20, 2, 'JNZ', 'CBRANCH', ['ram', 25, 4], ['register', 7, 1])
        r = check_region([b, [24, 3, 'NOP', []]], ranges=[(18, 29)], entry=20)
        self.assertEqual(r['holes'], [(18, 20), (22, 24), (27, 29)])
        self.assertEqual(edges(r), [('branch_taken', 25, 'interior'), ('branch_false', 22, 'hole'),
                                    ('fallthrough', 27, 'hole')])
        self.assertEqual(r['unreached'], [24])

    def test_fragment_exclusion_and_nonlowest_entry(self):
        rows = [row(10, 2, 'JMP', 'BRANCH', ['ram', 14, 4]),
                row(20, 2, 'JMP', 'BRANCH', ['ram', 10, 4])]
        r = check_region(rows, ranges=[(10, 12), (20, 22)], entry=20)
        self.assertEqual(r['holes'], [])
        self.assertEqual(r['unreached'], [])
        self.assertEqual(edges(r), [('jump', 14, 'exit'), ('jump', 10, 'row')])
        self.assertEqual(edges(check_region(rows))[0], ('jump', 14, 'hole'))

    def test_loop_and_call_are_not_fallthrough(self):
        rows = [row(0, 5, 'CALL', 'CALL', ['ram', 7, 4]),
                row(5, 2, 'JMP', 'BRANCH', ['ram', 5, 4]),
                row(7, 1, 'RET', 'RETURN', ['register', 4, 4])]
        r = check_region(rows)
        self.assertEqual(r['unreached'], [7])
        self.assertEqual(edges(r), [('call', 7, 'row'), ('resume_if_returned', 5, 'row'),
                                    ('jump', 5, 'row'), ('return', None, 'dynamic')])

    def test_computed_ram_targets_and_call_boundary(self):
        r = check_region([row(0, 2, 'JMP', 'BRANCHIND', ['ram', 2, 4]),
                          row(2, 2, 'CALL', 'CALLIND', ['ram', 0, 4])])
        self.assertEqual(edges(r), [('indirect_jump', None, 'dynamic'),
                                    ('indirect_call', None, 'dynamic'), ('resume_if_returned', 4, 'exit')])

    def test_trap_wins_over_artificial_calls(self):
        r = check_region([[0, 1, 'INT3', [['CALLOTHER', None, [['const', 1, 4]]],
                                          ['CALLIND', None, [['unique', 0, 4]]],
                                          ['RETURN', None, [['const', 0, 1]]]]]])
        self.assertEqual(edges(r), [('trap', None, 'trap')])

    def test_unknown_never_invents_a_successor(self):
        for r in ([0, 2, 'JZ', []], [0, 1, 'MOV', []], [0, 1, 'XYZ', [['COPY', None, []]]],
                  [0, 1, 'MOV', [['CALLOTHER', None, []]]], [0, 2, 'JZ', [['CBRANCH', None, []]]],
                  row(0, 2, 'JMP', 'BRANCH', ['const', 0, 4]),
                  row(0, 2, 'JZ', 'CBRANCH', ['ram', 1, 4], ['register', 1, 4]),
                  row(0, 2, 'JMP', 'BRANCH', ['ram', True, 4]),
                  row(0, 2, 'RET', 'BRANCH', ['ram', 0, 4]),
                  [0, 2, 'MOVSD.REP', [['CBRANCH', None, [['ram', 2, 4], ['unique', 0, 1]]],
                                       ['BRANCH', None, [['ram', 0, 4]]]]]):
            with self.subTest(row=r):
                self.assertEqual(edges(check_region([r])), [('unknown', None, 'unknown')])

    def test_empty_range_and_overflow(self):
        r = check_region([], ranges=[(0, 4)])
        self.assertEqual((r['entry_resolution'], r['holes']), ('hole', [(0, 4)]))
        r = check_region([[0xfffffffe, 2, 'NOP', []]], entry=0xffffffff)
        self.assertEqual(r['entry_resolution'], 'interior')
        self.assertEqual(edges(r), [('fallthrough', 1 << 32, 'overflow')])

    def test_no_ambiguous_row_or_fragment_membership(self):
        n = [0, 2, 'NOP', []]
        for rows, ranges in (([n, n], None), ([n], [(0, 1), (1, 2)]), ([n], [(2, 3)]),
                             ([n], [(0, 3), (2, 4)]), ([[1, 0, 'NOP', []]], None),
                             ([[0xffffffff, 2, 'NOP', []]], None), ([], None)):
            with self.subTest(rows=rows, ranges=ranges), self.assertRaises(ValueError):
                check_region(rows, ranges=ranges)


if __name__ == '__main__':
    unittest.main()
