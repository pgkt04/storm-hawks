"""Original synthetic event graphs; no client fixtures or guest operations."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ownership as o


def graph(*rows):
    nodes = {row.pc: row for row in rows}
    entry, arcs, refs, sites = o.relationships(nodes)
    costs, debts = o.returns(nodes, arcs)
    return nodes, entry, arcs, refs, sites, costs, debts


def node(pc, owner, kind, target=0, op='', family=''):
    return o.Node(pc, pc, owner, kind, op, pc+1, target, '', family)


class StorageGraph(unittest.TestCase):
    def test_matched_callee_debt_and_no_unrelated_resume(self):
        # Two callers of the same nested helper have different continuations.
        nodes, entry, arcs, _, _, costs, debts = graph(
            node(1, 1, 'call', 10), node(2, 1, 'stop', family='delete'), node(3, 1, 'ret'),
            node(5, 5, 'call', 10), node(6, 5, 'stop', family='new[]'), node(7, 5, 'ret'),
            node(10, 10, 'call', 20), node(11, 10, 'ret'),
            node(20, 20, 'stop', family='new'), node(21, 20, 'ret'))
        visits = o.prefixes(entry[1], nodes, arcs, costs, debts)
        self.assertEqual(visits[20][1:], ((1, 10), ()))
        self.assertEqual(visits[2][1:], ((), (20,)))
        self.assertEqual(debts[1], (20, 2))
        self.assertNotIn(6, visits)
        self.assertEqual(o.gaps((2,), entry, nodes, arcs, costs, {}), ('0x1', '0x2', '', '0x1'))

    def test_call_with_no_return_does_not_fall_through(self):
        nodes, entry, arcs, refs, sites, costs, debts = graph(
            node(1, 1, 'call', 8), node(2, 1, 'stop', family='new'), node(3, 1, 'ret'),
            node(8, 8, 'call', 8), node(9, 8, 'ret'))
        self.assertNotIn(8, costs)
        self.assertNotIn(1, costs)
        self.assertEqual(list(o.reference_paths(1, refs, sites)), [(2, ())])
        self.assertNotIn(2, o.prefixes(entry[1], nodes, arcs, costs, debts))

    def test_shortest_owner_reference_can_be_blocked(self):
        # The direct route lies beyond an opaque stop; the valid path is longer.
        nodes, entry, arcs, refs, sites, costs, debts = graph(
            node(1, 1, 'branch', 5, 'JZ'), node(2, 1, 'stop'),
            node(3, 1, 'call', 30), node(4, 1, 'ret'),
            node(5, 1, 'call', 20), node(6, 1, 'ret'),
            node(20, 20, 'branch', 30, 'JMP'),
            node(30, 30, 'stop', family='new'), node(31, 30, 'ret'))
        refs = dict(o.reference_paths(1, refs, sites))
        self.assertEqual(refs[30], (3,))
        self.assertEqual(o.gaps(refs[30]+(30,), entry, nodes, arcs, costs, {}), ('0x1', '0x3', '0x2', '0x5'))
        self.assertEqual(o.prefixes(entry[1], nodes, arcs, costs, debts)[30][1:], ((5, 20), ()))

    def test_split_owner_does_not_start_at_lowest_fragment(self):
        nodes, entry, arcs, _, _, costs, debts = graph(
            node(1, 10, 'stop', family='delete[]'), node(2, 10, 'ret'),
            node(10, 10, 'initializer'))
        self.assertEqual(set(o.prefixes(entry[10], nodes, arcs, costs, debts)), {10})
        self.assertNotIn(10, costs)

    def test_clean_path_beats_shorter_path_with_debt(self):
        nodes, entry, arcs, _, _, costs, debts = graph(
            node(1, 1, 'branch', 6, 'JZ'), node(2, 1, 'stop', family='new'),
            node(3, 1, 'ret'), node(6, 1, 'service', family='new'),
            node(7, 1, 'branch', 8, 'JMP'), node(8, 1, 'branch', 3, 'JMP'))
        self.assertEqual(costs[1], (0, 5))  # 1 -> 6 -> 7 -> 8 -> 3, RET included
        self.assertEqual(o.prefixes(entry[1], nodes, arcs, costs, debts)[3][2], ())
        self.assertNotIn(1, debts)

    def test_no_conflation_of_viable_and_blocked_result_arms(self):
        nodes, _, arcs, _, _, costs, debts = graph(
            node(1, 1, 'stop', family='new'), node(2, 1, 'branch', 4, 'JZ'),
            node(3, 1, 'stop'), node(4, 1, 'ret'))
        target, fall = o.continuations({1}, nodes, arcs, costs, debts)
        self.assertEqual((target['arm'], target['suffix_ret_debt']), ('target', 0))
        self.assertEqual((fall['arm'], fall['suffix_ret_debt'], fall['suffix_first_stops']), ('fall', '', '0x3'))

    def test_cross_owner_interior_jump_rejected(self):
        with self.assertRaisesRegex(ValueError, 'non-entry transfer'):
            graph(node(1, 1, 'branch', 9, 'JMP'), node(8, 8, 'stop'), node(9, 8, 'ret'))

    def test_debt_retains_repeated_site_occurrences(self):
        _, _, _, _, _, _, debts = graph(
            node(1, 1, 'call', 10), node(2, 1, 'call', 10), node(3, 1, 'ret'),
            node(10, 10, 'stop', family='new'), node(11, 10, 'ret'))
        self.assertEqual(debts[1], (10, 10))


if __name__ == '__main__':
    unittest.main()
