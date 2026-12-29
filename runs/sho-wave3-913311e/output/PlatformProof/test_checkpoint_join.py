"""Synthetic controls only; no repository or client input is read."""
import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location('checkpoint_join', Path(__file__).with_name('checkpoint_join.py'))
cj = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cj)

W0 = 'entry_va\tinclusive_ranges\n00001000\t00001000-00001007;00001010-00001013\n'
SEEDS = {0x2000: ('span_proven', 8, 'x'), 0x3000: ('extent_unproven', 8, 'x'), 0x1000: ('w0_same_size', 12, 'x')}


def flow(target='-', kind='computed-unknown', op='CALLIND'):
    return [(7, {'op_index': '2', 'op': op, 'target_class': kind, 'target_va': target})]


class JoinTest(unittest.TestCase):
    def setUp(self):
        self.rows = {0x1000: (2, []), 0x1002: (2, []), 0x1004: (4, [['LOAD', None, [['ram', 0x9000, 4]]]]),
                     0x1008: (2, []), 0x1010: (4, []), 0x2000: (2, []), 0x2002: (6, []), 0x3000: (2, []), 0x4000: (2, [])}
        self.flows = {0x1004: flow(), 0x2002: flow('00001000', 'direct-ram', 'CALL'), 0x3000: flow(), 0x4000: flow()}

    def join(self, seeds=SEEDS, w0=W0):
        return cj.Join(cj.w0_ranges(w0), seeds, [(0x4000, 0x4010, 'residual')], [(0x4000, 0x4010, 0x1000)],
                       self.flows, self.rows.get)

    def site(self, key, size=2, **info):
        return self.join().site(key, {'bytes': '90' * size, 'instruction': 'x', **info}, ['c'])

    def expect(self, row, disposition, reason):
        self.assertEqual((row['disposition'], row['reasons']), (disposition, reason))

    def test_next_flow_keeps_step_count_and_computed_target_unresolved(self):
        r = self.site('sho:0x1000')
        self.expect(r, 'joined', '-')
        self.assertEqual((r['owner_kind'], r['owner_entry'], r['flow_relation'], r['flow_site'], r['steps'], r['target_state'], r['targets']),
                         ('w0', '00001000', 'next_contiguous', '00001004', 2, 'computed-unknown', '-'))

    def test_inclusive_end_and_split_body_hole(self):
        join = self.join()
        self.assertEqual([join.owner(a)[0] for a in (0x1007, 0x1008, 0x100f, 0x1010, 0x1013, 0x1014)],
                         ['w0', '-', '-', 'w0', 'w0', '-'])
        self.assertEqual([join.owner(a)[1] for a in (0x2000, 0x2007, 0x2008)], [0x2000, 0x2000, None])

    def test_flow_search_stops_at_fragment_end(self):
        self.expect(self.site('sho:0x1010', 4), 'missing', 'missing:no_flow_before_range_end_00001014')

    def test_flow_search_does_not_cross_an_unlisted_byte(self):
        self.rows[0x1000] = (1, [])
        self.expect(self.site('sho:0x1000', 1), 'missing', 'missing:listing_gap_before_flow_at_00001001')

    def test_absent_listing_row_is_missing_even_when_owned(self):
        r = self.site('sho:0x1006')
        self.expect(r, 'missing', 'missing:instruction_not_listed')
        self.assertEqual((r['owner_entry'], r['flow_relation']), ('00001000', 'unavailable'))

    def test_unproven_extent_is_refused_and_gap_hint_is_not_ownership(self):
        self.expect(self.site('sho:0x3000'), 'refused', 'refused:w1_extent_unproven')
        r = self.site('sho:0x4000')
        self.expect(r, 'missing', 'missing:no_containing_entry_record')
        self.assertEqual((r['owner_entry'], r['cut_entry_hint'], r['flow_relation']), ('-', '00001000', 'exact'))

    def test_foreign_namespace_never_uses_client_tables(self):
        r = self.site('event:0x1000')
        self.expect(r, 'refused', 'refused:other_image_namespace')
        self.assertEqual((r['owner_entry'], r['flow_site']), ('-', '-'))

    def test_pinned_evidence_conflicts_are_refused(self):
        self.expect(self.site('sho:0x2002', 6, direct_target_va='0x1000'), 'joined', '-')
        self.expect(self.site('sho:0x2002', 6, direct_target_va='0x1004'), 'refused', 'refused:pinned_target_conflict')
        self.expect(self.site('sho:0x1004', 4, slot_va='0x9000'), 'joined', '-')
        self.expect(self.site('sho:0x1004', 4, slot_va='0x9004'), 'refused', 'refused:pinned_slot_conflict')
        self.expect(self.site('sho:0x2000', direct_target_va='0x1000'), 'refused', 'refused:pinned_transfer_has_no_flow_row')
        self.expect(self.site('sho:0x1000', 3), 'refused', 'refused:listing_length_conflict')

    def test_ambiguous_ownership(self):
        join = self.join({0x1002: ('span_proven', 2, 'x')})
        self.assertEqual(join.owner(0x1002)[4], 'refused:w0_and_w1_both_contain_site')
        with self.assertRaises(cj.Refused):
            self.join(w0=W0 + '00001005\t00001005-00001006\n')
        with self.assertRaises(cj.Refused):
            self.join(w0=W0 + '00001000\t00005000-00005001\n')

    def test_unlisted_bytes_are_not_counted(self):
        join = self.join()
        self.assertEqual((join.listed_bytes(0x1000, 0x1008), join.listed_bytes(0x2000, 0x200c), join.listed_bytes(0x5000, 0x5008)),
                         (8, 8, 0))

    def test_changed_checkpoint_bytes_are_rejected(self):
        ledger = {'instructions': {'sho:0x400001': {'bytes': '9090', 'file_offset': '0x1'}}}
        cj.verify_bytes(b'\0\x90\x90', ledger)
        with self.assertRaises(cj.Refused):
            cj.verify_bytes(b'\0\x90\x91', ledger)


if __name__ == '__main__':
    unittest.main()
