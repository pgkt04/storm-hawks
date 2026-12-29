"""Invented label graphs and byte records only. No target instructions are executed."""
from collections import defaultdict
from pathlib import Path
from types import SimpleNamespace
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import switch_safety as safety


class Cuts(unittest.TestCase):
    def setUp(self):
        self.x = safety.Switch(105, 80, 100, 103, 128, 4, 224, (112, 116, 112))
        self.selected = {105:self.x}
        self.layout = SimpleNamespace(owner=lambda a: 80 if 80 <= a <= 135 else (170 if 170 <= a < 210 else 0))
        self.starts = bytearray(256)
        for p,n in ((80,1),(99,1),(100,3),(103,2),(105,7),(112,4),(116,4),(120,8),(128,7),(180,1),(190,1)):
            self.starts[p] = n
        self.guards = set(self.x.guard())
        self.g = safety.Graph(256)
        for a,b in ((99,100),(100,103),(103,105),(112,116),(116,120),(120,128)):
            self.g.fall(a,b)
        self.g.edge(103,128)
        self.g.edge(116,128)
        self.g.stops = {105:'indirect-or-local-branch', 128:'indirect-or-local-branch'}
        self.g.project(self.selected)
        self.g.literal[112].extend([224,232])
        self.g.literal[116].append(228)
        self.g.literal[224].append(108)

    def cut(self, resumes=()):
        return safety.case_cut(self.g,self.x,self.layout.owner,self.starts,self.guards,resumes)

    def test_only_default_denial_and_exact_cells(self):
        self.assertEqual(self.cut(), ({112,116,120,128},{128},set()))
        # Same target, but its source is not this table's exact cell.
        self.g.literal[112].append(228)
        self.assertIn('alternate-word', self.cut()[2])

    def test_cycle_with_possible_exit_is_not_a_universal_cut(self):
        self.g.edge(120,112)
        self.assertIn('case-cycle', self.cut()[2])

    def test_preguard_can_reenter_guard_transitively(self):
        self.g.edge(120,99)
        self.assertTrue({'case-preguard','case-guard'} <= self.cut()[2])

    def test_wrong_default_and_escaped_arm(self):
        self.g.stops[128] = 'other-effect'
        self.assertIn('not-default-denial',self.cut()[2])
        self.g.edge(120,180)
        self.assertIn('case-escape',self.cut()[2])

    def test_a_return_is_never_a_denial(self):
        del self.g.stops[128]
        self.g.returns.add(128)
        self.assertTrue({'case-frame','case-not-denied'} <= self.cut()[2])

    def test_other_guard_and_its_independent_resumes(self):
        self.assertIn('alternate-resume',self.cut({119})[2])
        self.g.references[102].append(181)
        self.assertIn('alternate-transfer',self.cut()[2])
        self.g.references.clear()
        self.g.references[128].append(175)
        self.assertIn('alternate-transfer',self.cut()[2])

    def test_two_switches_sharing_one_label_not_independent(self):
        other = self.x._replace(pc=185, owner=170, cmp=180, ja=183, targets=(112,112))
        self.g.stops[185] = 'indirect-or-local-branch'
        self.g.project({105:self.x,185:other})
        self.assertIn('alternate-transfer', self.cut()[2])
        self.g.project(self.selected)
        self.assertEqual(self.g.inc[112], [105])
        self.assertEqual(self.cut()[2], set())

    def test_non_edge_and_stopped_orphan_remain_negative_seeds(self):
        self.g.orphan_neighbors[80] = (79,'orphan-adjacent')
        self.g.orphan_stops[80] = ['orphan-to-80-stopped']
        roles = {'exterior-next':{80},'orphan-denied':{80}}
        def replay():
            return safety.replay(self.g,self.selected,self.layout,self.starts,self.guards,roles,set())
        record = replay()['0x69']
        self.assertEqual(record['ingress']['contacts']['0x50']['adjacent_successors'], [])
        self.assertEqual(record['owner_reached'],['0x50'])
        self.g.edge(80,99)
        with self.assertRaisesRegex(ValueError,'protected arrival'):
            replay()

    def test_adjacent_orphan_cannot_gain_an_edge(self):
        self.g.orphan_neighbors[80] = (79,'orphan-adjacent')
        self.g.fall(79,80)
        with self.assertRaisesRegex(ValueError,'boundary lost'):
            safety.perimeter(self.g,self.x,self.layout,set(),{'exterior-next':{80}})

    def test_protected_caller_and_incoming_handler(self):
        self.g.edge(180,80)
        self.g.calls[180] = 80,181
        self.g.edge(190,99)
        roles = {'handler':{190}}
        veto = defaultdict(set)
        safety.expose(self.g,self.selected,roles,{'handler':{170}},veto,self.layout,self.starts,set(),self.guards)
        self.assertTrue({'from:handler','caller:handler'} <= veto[105])

    def test_matched_outer_resumes_do_not_cross_nonreturning_parent(self):
        self.g.edge(180,99)
        self.g.calls[180] = 99,181
        self.g.edge(190,180)
        self.g.calls[190] = 180,191
        self.assertEqual(self.g.parents(105,set()),{180:181})
        self.assertEqual(self.g.parents(105,{181}),{180:181,190:191})

    def test_unaligned_absolute_word_is_not_ignored(self):
        q = safety.LOW + 0x123
        starts = bytearray(q+1)
        starts[q] = 2
        roles = defaultdict(set)
        safety.literal_roles(b'\x01'+q.to_bytes(4,'little'), SimpleNamespace(entries=set()),starts,{},roles,self.g)
        self.assertEqual(roles['interior-address'], {q})
        self.assertEqual(self.g.literal[q], [safety.BASE+1])

    def test_pinned_subset_not_reordered_or_empty(self):
        h, r = safety.HEADER, self.x.line()
        self.assertEqual(safety.manifest(h+r,self.selected,{}),self.selected)
        for bad in (h,h+r+r,h+r[:-1],h+r.replace(b'0x70,0x74',b'0x74,0x70'),h+r.replace(b'\n',b'\r\n')):
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                safety.manifest(bad,self.selected,{})
        with self.assertRaisesRegex(ValueError,'veto'):
            safety.manifest(h+r,self.selected,{105:{'case-cycle'}})

    def test_post_digest_preserves_orphan_and_terminal_controls(self):
        old = b'\tstop\t\tindirect-or-local-branch\n'
        prior = b'header\n0x69\t7\t4\t0x50\tJMP'+old+b'0x80\t7\t4\t0x50\tJMP'+old+b'0x86\t2\t1\t\tJZ\tstop\t0x50\tout-of-body-branch\n'
        expected = safety.expected_sites(prior,self.selected)
        correct = prior.replace(old,b'\tswitch\t\t\n',1)
        self.assertEqual(expected,safety.digest(correct))
        for bad in (prior,correct.replace(old,b'\tswitch\t\t\n'),correct.replace(b'0x50\tout',b'0x63\tout')):
            self.assertNotEqual(expected,safety.digest(bad))


if __name__ == '__main__':
    unittest.main()
