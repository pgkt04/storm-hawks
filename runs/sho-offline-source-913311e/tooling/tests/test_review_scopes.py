"""Synthetic native reference and non-minimum unowned geometry cases."""
from pathlib import Path
import io
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import query_source as query
import review_scopes as scopes


class SourceSpans(unittest.TestCase):
    labels = {0x110: {'status': 'unowned'}, 0x130: {'status': 'entry'}}
    ranges = {'0x110': [[0x100, 0x105], [0x110, 0x113]]}
    observed = {0x100: (5, 'CALL', 3), 0x110: (2, 'JMP', 1), 0x112: (1, 'RET', 3)}
    sites = {p: dict(size=str(size), mnemonic=form, ops=str(n), owner='', kind=kind, target=target)
             for p, size, form, n, kind, target in ((0x100, 5, 'CALL', 3, 'stop', '0x130'),
                                                    (0x110, 2, 'JMP', 1, 'branch', '0x100'),
                                                    (0x112, 1, 'RET', 3, 'ret', ''))}

    def test_entry_is_not_minimum_and_missing_bytes_are_not_part_of_the_range(self):
        output = scopes.roster(self.ranges, self.labels, self.observed, self.sites)
        self.assertEqual(output.splitlines()[1], b'0x110\t00000100-00000104;00000110-00000112\t3\t8\t7\t0\t1\t1\t1')
        records = {r['entry']: r for r in query.rows(output)}
        self.assertEqual(list(query.fragments(records)), [(0x100, 0x105, '0x110'), (0x110, 0x113, '0x110')])
        for change in ([[0x100, 0x113]], [[0x100, 0x104], [0x110, 0x113]], [[0x110, 0x113]],
                       [[0x100, 0x105], [0x110, 0x112], [0x112, 0x113]]):
            with self.assertRaises(ValueError):
                scopes.roster({'0x110': change}, self.labels, self.observed, self.sites)

    def test_ownership_or_transfer_changes_refuse_the_observation(self):
        for pc, changes in ((0x100, dict(kind='call')), (0x110, dict(target='0x101')),
                            (0x112, dict(owner='0x110')), (0x112, dict(ops='4'))):
            with self.assertRaises(ValueError):
                scopes.roster(self.ranges, self.labels, self.observed, self.sites | {pc: self.sites[pc] | changes})
        with self.assertRaises(ValueError):
            scopes.roster(self.ranges, self.labels | {0x100: {'status': 'unowned'}}, self.observed, self.sites)

    def test_physical_rows_require_exact_keys_and_disjoint_fragments(self):
        data = b'va\tsize\ttarget\n0x100\t5\t0x111\n0x110\t2\t0x100\n0x112\t1\t\n'
        self.assertEqual([r['va'] for r in query.band_rows(data, {'0x100', '0x111'})], ['0x100'])
        spans = [(0x110, 0x113, '0x110'), (0x100, 0x105, '0x110')]
        self.assertEqual([r['va'] for _, r in query.range_rows(data, spans)], ['0x100', '0x110', '0x112'])
        for start, limit in ((0x101, 0x105), (0x100, 0x112), (0x110, 0x111)):
            with self.assertRaises(ValueError):
                list(query.range_rows(data, [(start, limit, '0x110')]))

    def test_repeated_held_and_default_references_are_not_calls(self):
        targets = {'0x200': dict(targets='0x210,0x220,0x210', default='0x210')}
        out = io.StringIO()
        scopes.contacts(out, 'active', '0x120', 'stop', '0x210', {})
        scopes.contacts(out, 'mixed', '0x200', 'stop', '', targets)
        self.assertEqual(out.getvalue().splitlines(), ['active\t0x120\tstop\t0x210\t',
            'mixed\t0x200\theld-table\t0x210\t0', 'mixed\t0x200\theld-table\t0x220\t1',
            'mixed\t0x200\theld-table\t0x210\t2', 'mixed\t0x200\theld-table\t0x210\tdefault'])
        with self.assertRaises(ValueError):
            scopes.contacts(out, 'mixed', '0x200', 'switch', '', targets)


if __name__ == '__main__':
    unittest.main()
