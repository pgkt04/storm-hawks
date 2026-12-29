"""Data-only synthetic controls. No game files, code, or disassembler required."""
import csv
import gzip
import json
from pathlib import Path
import random
import subprocess
import sys
import tempfile
import unittest

# Only this test's companion file may be imported with python -I.
sys.path.insert(0, str(Path(__file__).resolve().parent))
import extent_join as ej

TEXT = (0x1000, 0x1040)
A, B = 0x1010, 0x1020
OLD = {A: [(A, A+5), (A+9, A+12)], B: [(B, B+4)]}
POS = ej.Trial(A+2, A, A+5, A+9, 'consistent', 2, 4)
NEG = ej.Trial(B+1, B, B+4, B+7, 'incomplete_disassembly', 1, 0)
ITEMS = [POS, NEG]
REPAIRED = {A: [(A, A+12)], B: OLD[B]}


def report(new, items=ITEMS, listing=None, policy='w2-exact'):
    return ej.evaluate(OLD, new, TEXT, items, listing, policy)[0]


class ExtentTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def file(self, name, text):
        p = self.root / name
        p.write_text(text, encoding='utf-8')
        return p

    def instructions(self, rows):
        return self.file('instructions.tsv', 'va\tbytes\n' + ''.join(f'{a:x}\t{n}\n' for a, n in rows))

    def test_positive_whole_extents_denominators(self):
        # Adjacent ranges of the same owner are equivalent to one contiguous range.
        new = {A: [(A, A+6), (A+6, A+12)], B: OLD[B]}
        r = report(new, listing=self.instructions([(A, 5), (A+5, 1), (A+6, 3), (A+9, 3), (B, 4)]))
        self.assertTrue(r['passed'])
        self.assertEqual(r['delta']['gained_union_origin_bytes'], {'interior_old_gap': 4})
        self.assertEqual(r['delta']['net_vs_old_union'], {'numerator': 4, 'denominator': 12, 'ratio': 1/3})
        self.assertEqual(r['listing']['old_to_new_ownership_count'], {'whole->whole': 3, 'unowned->whole': 2})
        self.assertEqual(r['listing']['full_consistent_gaps_matching_listing_width_and_count'], 1)
        self.assertEqual(r['hypotheses']['by_verdict']['incomplete_disassembly']['sites_by_ownership'], {'absent': 1})

    def test_foreign_funclet_root_never_credited_as_its_caller(self):
        root = A+7
        roots = {root: 'catch', B: 'unwind'}
        r, _, _, _ = ej.evaluate(OLD, REPAIRED, TEXT, ITEMS, policy='monotone', roots=roots)
        self.assertFalse(r['passed'])
        self.assertEqual(r['funclets']['newly_foreign_root_owners'], {hex(root): hex(A)})
        split = {A: [(A, root), (A+9, A+12)], root: [(root, A+9)], B: OLD[B]}
        r, _, _, _ = ej.evaluate(OLD, split, TEXT, ITEMS, policy='monotone', roots=roots)
        self.assertTrue(r['passed'])
        self.assertEqual(r['funclets']['entry_byte_transitions']['catch'], {'unowned->self': 1})
        self.assertEqual(r['hypotheses']['by_verdict']['consistent']['wrong_only'], 2)
        identity, _, _, _ = ej.evaluate(OLD, OLD, TEXT, ITEMS, policy='monotone', roots=roots)
        self.assertEqual(identity['funclets']['entry_byte_transitions']['catch'], {'unowned->unowned': 1})

    def test_noop_is_not_recovery(self):
        r = report(OLD)
        self.assertFalse(r['passed'])
        self.assertEqual(r['violations'], ['consistent_gaps_not_all_fully_restored'])
        self.assertIsNone(r['hypotheses']['consistent_share_of_gained_union']['ratio'])
        self.assertIsNone(r['listing'])
        self.assertEqual(r['hypotheses']['by_verdict']['consistent']['trial_instructions_in_full_consistent_gaps'], 0)

    def test_net_growth_cannot_hide_old_shrink(self):
        r = report({A: [(A, A+1), (A+2, A+12)], B: OLD[B]})
        self.assertEqual(r['delta']['net_union_bytes'], 3)
        self.assertEqual(r['delta']['lost_union_bytes'], 1)
        self.assertEqual(r['delta']['entries_losing_bytes_despite_nonnegative_net'], 1)
        self.assertIn('old_owner_lost_bytes', r['violations'])

    def test_owner_swap_and_entry_replacement_not_hidden_by_equal_union(self):
        r = report({A: [(A, A+5), (A+9, A+11), (B+3, B+4)], B: [(A+11, A+12), (B, B+3)]}, None, policy='monotone')
        self.assertEqual(r['delta']['net_union_bytes'], 0)
        self.assertEqual(r['delta']['lost_union_bytes'], 0)
        self.assertEqual(r['delta']['entries_losing_bytes_despite_nonnegative_net'], 2)
        self.assertFalse(r['passed'])
        r = report({A: OLD[A], B+1: OLD[B]}, None, policy='monotone')
        self.assertEqual(r['delta']['retained_entries'], 1)
        self.assertEqual(r['delta']['new_entries'], 1)
        self.assertIn('missing_old_entry', r['violations'])

    def test_nested_ownership_counts_unique_and_excess_separately(self):
        r = report({**REPAIRED, A+5: [(A+5, A+9)], A+7: [(A+7, A+9)]})
        self.assertEqual(r['new']['duplicate_owner_bytes'], 4)
        self.assertEqual(r['new']['excess_owner_bytes'], 6)
        self.assertEqual(r['hypotheses']['by_verdict']['consistent']['ambiguous'], 4)
        self.assertEqual(r['hypotheses']['consistent_byte_recall']['numerator'], 0)
        self.assertIn('new_duplicate_ownership', r['violations'])

    def test_wrong_owner_partial_and_other_additions(self):
        new = {A: [(A-1, A+7), (A+9, A+12), (B+8, B+9)], B: [(A+7, A+9), (B, B+5)]}
        r = report(new)
        s = r['hypotheses']['by_verdict']['consistent']
        self.assertEqual((s['expected_only'], s['wrong_only']), (2, 2))
        self.assertEqual(r['hypotheses']['by_verdict']['incomplete_disassembly']['sites_by_ownership'], {'partial': 1})
        self.assertIn('w2_gap_owner_mismatch', r['violations'])
        self.assertIn('gained_bytes_not_in_approved_owner_and_gap', r['violations'])
        self.assertEqual(r['delta']['gained_union_origin_bytes'], {'before_old_body': 3, 'interior_old_gap': 2, 'after_old_body': 2})
        self.assertTrue(report(new, policy='monotone')['passed'])

    def test_equal_total_bytes_do_not_make_a_listing_match(self):
        for rows in [[(A+5, 4)], [(A+5, 1), (A+8, 1)], [(A+4, 2), (A+6, 3)]]:
            with self.subTest(rows=rows):
                r = report(REPAIRED, listing=self.instructions(rows))
                self.assertFalse(r['passed'])
                self.assertIn('listing_does_not_support_all_consistent_extents_and_counts', r['violations'])
        p = self.instructions([(A+4, 2), (A+6, 3)])
        _, _, _, records = ej.evaluate(OLD, REPAIRED, TEXT, ITEMS, p, 'w2-exact')
        self.assertEqual(records[0]['listed_boundary_crossers'], 1)
        self.assertEqual(records[0]['listed_expected_bytes'], 3)
        self.assertEqual(records[0]['listed_expected_instructions'], 1)

    def test_old_listing_separates_known_but_unowned_from_new_or_resized(self):
        before = self.file('before.tsv', 'va\tbytes\n1012\t1\n1015\t1\n1016\t2\n1020\t2\n')
        after = self.instructions([(A+5, 1), (A+6, 3), (B+2, 1)])
        r, _, _, _ = ej.evaluate(OLD, REPAIRED, TEXT, ITEMS, after, 'w2-exact', prior=before)
        self.assertTrue(r['passed'])
        d = r['listing']['observed_extent_delta']
        self.assertEqual((d['old_only'], d['new_only'], d['unchanged_extent'], d['resized_at_same_start']), (2,1,1,1))
        self.assertEqual((d['old_instructions'], d['net_instructions'], d['added_exact_extents'], d['removed_exact_extents'], d['net_listed_bytes']), (4,-1,2,3,-1))
        self.assertEqual(d['in_consistent_expected_owner'], {'unchanged_extent': 1, 'resized_at_same_start': 1})
        self.assertEqual(r['listing']['newly_wholly_owned_instructions'], 2)

    def test_credit_only_new_part_of_boundary_crossing_instruction(self):
        partial = self.instructions([(A+4, 2), (A+7, 1)])
        r, _, _, _ = ej.evaluate(OLD, REPAIRED, TEXT, ITEMS, partial, require_listed_gains=True)
        self.assertFalse(r['passed'])
        self.assertEqual(r['listing']['newly_wholly_owned_instruction_bytes'], 3)
        self.assertEqual(r['listing']['gained_union_bytes_in_whole_unique_instructions'], 2)
        self.assertEqual(r['listing']['unsubstantiated_gained_union_bytes'], 2)
        complete = self.instructions([(A+4, 2), (A+6, 3)])
        r, _, _, _ = ej.evaluate(OLD, REPAIRED, TEXT, ITEMS, complete, require_listed_gains=True)
        self.assertTrue(r['passed'])
        self.assertEqual(r['listing']['whole_instruction_coverage_of_gained_union']['ratio'], 1.0)
        # Range coverage does not imply the trial's disassembly extent partition matched.
        self.assertEqual(r['listing']['full_consistent_gaps_matching_listing_width_and_count'], 0)

    def test_instruction_crosses_adjacent_different_owners(self):
        r = report({A: [(A, B)], B: OLD[B]}, [], self.instructions([(B-1, 2)]), 'monotone')
        self.assertEqual(r['listing']['old_to_new_ownership_count'], {'crossing->crossing': 1})
        self.assertEqual(r['listing']['newly_wholly_owned_instructions'], 0)

    def test_w2_listing_shape_and_order(self):
        p = self.root / 'extent.jsonl.gz'
        with gzip.open(p, 'wt', encoding='utf-8') as f:
            f.write(json.dumps([A+5, 2, 'SYNTHETIC', []]) + '\n' + json.dumps([A+7, 2, 'SYNTHETIC', []]) + '\n')
        self.assertTrue(report(REPAIRED, listing=p)['passed'])
        with self.assertRaisesRegex(ValueError, 'overlapping'):
            report(REPAIRED, listing=self.instructions([(A+5, 3), (A+7, 2)]))
        with self.assertRaisesRegex(ValueError, 'expected'):
            report(REPAIRED, listing=self.file('invalid.jsonl', '[false, 1, "", []]\n'))

    def test_reject_stale_hypotheses(self):
        for t, msg in [(ej.Trial(B+1, A, B+4, B+5, 'consistent', 1, 1), 'baseline owner'),
                       (ej.Trial(A+2, A, A+5, A+10, 'consistent', 2, 5), 'already owned')]:
            with self.subTest(t=t), self.assertRaisesRegex(ValueError, msg):
                report(REPAIRED, [t])

    def test_invalid_ranges_or_duplicate_keys_are_never_silently_unioned(self):
        header = '\t'.join(ej.FUNCTIONS)+'\n'
        good = '1010\tF\t0\tDEFAULT\t1\t1010-1010\n'
        for content, msg in [(good+good, 'duplicate entry'), (good.replace('1010-1010', '1000-1010'), 'body_byte_count'),
                             (good.replace('1010-1010', '1010-1010;1010-1010'), 'overlapping ranges'),
                             (good.replace('1010-1010', '1011-1011'), 'entry not in'),
                             (good.replace('1010-1010', '0fff-1010'), 'out-of-bounds'),
                             (good.replace('1010-1010', '1010-1040'), 'out-of-bounds')]:
            with self.subTest(msg=msg), self.assertRaisesRegex(ValueError, msg):
                ej.functions(self.file('bad.tsv', header+content), TEXT)
        # The (legal) inclusive final text byte and entry lying in a later fragment.
        row = '103f\tF\t0\tDEFAULT\t2\t103f-103f;1000-1000\n'
        self.assertEqual(ej.functions(self.file('good.tsv', header+row), TEXT), {0x103f: [(0x1000, 0x1001), (0x103f, 0x1040)]})

    def test_independent_cuts_join_rejects_substitution_and_truncation(self):
        header = '\t'.join(ej.CUTS)+'\n'; r1 = '1010\tbody\t1012\t1030\t1015\t1019\t4\t4\n'
        r2 = '1020\tbody\t1021\t1030\t1024\t1027\t3\t1\n'
        ok = ej.join_cuts(self.file('cuts.tsv', header+r2+r1), ITEMS)
        self.assertEqual(ok, {'joined_sites': 2, 'by_callee': {'0x1030': 2}, 'reached_bytes': 5})
        for rows in [r1+r1, r1, r1+r2.replace('1024', '1023'), r1+r2.replace('1020', '1010')]:
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                ej.join_cuts(self.file('cuts.tsv', header+rows), ITEMS)

    def test_cli_status_and_details(self):
        header = '\t'.join(ej.FUNCTIONS)+'\n'
        source = self.file('old.tsv', header+'1010\tF\t0\tUSER\t3\t1010-1012\n')
        update = self.file('new.tsv', header+'1010\tF\t0\tUSER\t5\t1010-1010;1012-1015\n')
        cmd = [sys.executable, '-I', '-B', str(Path(ej.__file__)), str(source), str(update), '--text', '1000', '1040', '--details', str(self.root/'details')]
        ret = subprocess.run(cmd, capture_output=True, text=True, check=False, timeout=10)
        self.assertEqual(ret.returncode, 1, ret.stderr)
        self.assertEqual(json.loads(ret.stdout)['delta']['lost_union_bytes'], 1)
        with (self.root/'details'/'entry-deltas.tsv').open() as f:
            [row] = list(csv.DictReader(f, delimiter='\t'))
        self.assertEqual((row['lost_bytes'], row['gained_bytes'], row['net_bytes']), ('1', '3', '2'))
        update.write_text(header+'broken\n', encoding='utf-8')
        ret = subprocess.run(cmd, capture_output=True, text=True, check=False, timeout=10)
        self.assertEqual(ret.returncode, 2)
        self.assertIn('fields', ret.stderr)

    def test_bytewise_oracle_for_nested_and_disjoint_owners(self):
        # Fixed-seed differential check; oracle operates on bytes, not interval events.
        rng = random.Random(45623)
        def sample():
            r = {}
            for x in (4, 12, 20):
                mask = {x} | {a for a in range(25) if rng.randrange(5)==0}
                r[x] = [(a, a+1) for a in sorted(mask)]
            return r
        def owners(r):
            return [{x for x, spans in r.items() if any(a<=i<b for a,b in spans)} for i in range(25)]
        for _ in range(72):
            old, new = sample(), sample(); o, n = owners(old), owners(new)
            r, p, _, _ = ej.evaluate(old, new, (0,25)); d = r['delta']
            self.assertEqual(d['gained_union_bytes'], sum(not x and bool(y) for x,y in zip(o,n)))
            self.assertEqual(d['lost_owner_assignments_bytes'], sum(len(x-y) for x,y in zip(o,n)))
            self.assertEqual(r['new']['duplicate_owner_bytes'], sum(len(x)>1 for x in n))
            self.assertEqual(r['new']['excess_owner_bytes'], sum(max(0,len(x)-1) for x in n))
            a = rng.randrange(23); b = rng.randrange(a+1,26)
            def classify(m):
                if any(len(s)>1 for s in m[a:b]): return 'duplicate'
                if any(s!=m[a] for s in m[a:b]): return 'crossing'
                return 'whole' if m[a] else 'unowned'
            self.assertEqual(p.instruction(a,b), (classify(o), classify(n)))


if __name__ == '__main__':
    unittest.main()
