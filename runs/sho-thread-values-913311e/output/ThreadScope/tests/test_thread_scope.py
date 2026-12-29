"""Synthetic graph/ledger controls for the thread scope veto. No generated code."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import thread_scope as scope


class ReturnControls(unittest.TestCase):
    def test_matched_private_resume(self):
        g = scope.Graph(100)
        g.call(1, 10, 3)
        g.call(5, 10, 7)
        g.rets.extend([10, 7])
        yes = g.may_return()
        self.assertFalse(yes[1])
        self.assertTrue(yes[5])
        self.assertEqual(g.sources(7, yes), {7,5})
        self.assertEqual(g.sources(10, yes), {10,1,5})

    def test_recursion_cannot_prove_own_return(self):
        g = scope.Graph(100)
        g.call(4, 12, 6)
        g.call(12, 4, 14)
        g.rets.extend([6,14])
        yes = g.may_return()
        self.assertEqual(yes.count(1), 2)
        self.assertEqual(g.sources(6, yes), {6})
        self.assertEqual(g.sources(6), {4,6,12})

    def test_nested_call_needs_both_operands(self):
        g = scope.Graph(100)
        g.call(1, 5, 3)
        g.call(5, 9, 7)
        g.rets.extend([3,7])
        self.assertFalse(g.may_return()[1])
        g.rets.append(9)
        self.assertTrue(g.may_return()[1])

    def test_switch_includes_last_target_not_adjacent_label(self):
        g = scope.Graph(100)
        g.switch(10, 8, (24,24,40), {24:8,40:8})
        g.rets.append(40)
        self.assertTrue(g.may_return()[10])
        self.assertEqual(g.sources(11), {11})
        self.assertEqual(g.sources(24), {24,10})
        self.assertEqual(g.sources(40), {40,10})

    def test_switch_foreign_or_missing_ordinal(self):
        for owners in ({24:8,40:9}, {24:8}):
            with self.assertRaisesRegex(ValueError, 'owner'):
                scope.Graph(100).switch(10, 8, (24,40), owners)


class ObserverControls(unittest.TestCase):
    def setUp(self):
        self.g = scope.Graph(100)
        self.g.prev[21] = 1
        self.g.prev[17] = 2

    def check(self):
        self.g.closed(17,20,21,self.g.may_return())

    def test_only_the_use_and_terminal_gain_the_producer_origins(self):
        self.check()
        g = self.g
        pre = [g.sources(i) for i in range(100)]
        g.prev[20] = 3
        changed = {i: g.sources(i)-pre[i] for i in range(100) if g.sources(i)!=pre[i]}
        self.assertEqual(changed, {20:{15,17},21:{15,17}})

    def test_dormant_switch_landing_in_observer_refuses(self):
        self.g.switch(30, 14, (20,28), {20:14,28:14})
        with self.assertRaisesRegex(ValueError, 'ingress'):
            self.check()

    def test_unreturnable_call_resume_is_still_foreign(self):
        self.g.call(3, 8, 21)
        self.assertNotIn(3,self.g.sources(21,self.g.may_return()))
        with self.assertRaisesRegex(ValueError, 'ingress'):
            self.check()

    def test_branch_to_nonreturning_observer_refuses(self):
        self.g.jumps[27].append(20)
        with self.assertRaisesRegex(ValueError, 'side transfer'):
            self.check()

    def test_fallthrough_after_denial_refuses(self):
        self.g.prev[27] = 6
        with self.assertRaisesRegex(ValueError, 'fallthrough'):
            self.check()

    def test_terminal_return_refuses(self):
        self.g.rets.append(21)
        with self.assertRaisesRegex(ValueError, 'return'):
            self.check()


class LedgerControls(unittest.TestCase):
    def test_duplicate_unapproved_and_counter_roles(self):
        for item in (scope.ONE + scope.ONE.splitlines(keepends=True)[1], scope.HEAD,
                     scope.ONE.replace(b'current_thread',b'counter_increment'),
                     scope.ONE.replace(b'0x626a39',b'0x6269e1'),
                     scope.ONE.replace(b'0x626a3f',b'0x626a40'),
                     scope.ONE.replace(b'0x8a4078',b'0x8a407c'),
                     scope.ONE+b'0x74f581\t0x74f570\t0x74f587\t0x8a4144\tcounter_decrement\n'):
            with self.assertRaisesRegex(ValueError, 'selection'):
                scope.selection(item)

    def test_no_edit_on_empty_control(self):
        with self.assertRaisesRegex(ValueError, 'selection'):
            scope.selection(scope.ONE, True)
        self.assertEqual(scope.selection(scope.HEAD,True), {})

    def test_projection_preserves_old_service_and_remaining_stop(self):
        before = b'va\tservice\timport\n0x105\tscalar\tA!Read\n0x135\tprevious\tB!Other\n'
        sites = (b'header\n0x115\t6\t4\t0x110\tCALL\tstop\t\timport:B!Read\n'
                 b'0x120\t6\t4\t0x110\tCALL\tstop\t\timport:B!Act\n')
        delta = {0x115:(0x110,'read','B!Read')}
        digest, ledger = scope.project(sites,before,delta)
        self.assertEqual(digest,scope.sha(sites.replace(b'stop\t\timport:B!Read',b'service\t\t')))
        self.assertEqual(ledger,before.replace(b'0x135',b'0x115\tread\tB!Read\n0x135'))
        with self.assertRaisesRegex(ValueError, 'original stopped row'):
            scope.project(sites+sites,before,delta)


if __name__ == '__main__':
    unittest.main()
