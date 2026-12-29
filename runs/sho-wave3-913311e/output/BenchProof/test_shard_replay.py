"""Synthetic control cases only; no dependency on repository inputs."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from shard_replay import digest, plan, receipt, verify

A, B, C = 0x550000, 0x560000, 0x570000
MEMBERS = {n: digest(str(n).encode()) for n in (A, B, C)}
UNIT = digest(b'unit')
CONTEXT = digest(b'context')
SELECTION = digest(b'selection')
OTHER = digest(b'changed')
# One region spans a band; a different region starts exactly at its exclusive end.
REGIONS = [(B-2, B+1, 2, 2, UNIT), (B+1, B+3, 1, 2, UNIT), (C, C+4, 1, 1, UNIT)]


def proposal(rows=REGIONS, members=MEMBERS, context=CONTEXT, selection=SELECTION):
    return plan(rows, members, context, selection)


def keys(value):
    return {s['owner']: s['key'] for s in value['shards']}


class Controls(unittest.TestCase):
    def setUp(self):
        self.plan = proposal()
        self.files = {name: b'non-code synthetic: '+name.encode() for s in self.plan['shards']
                      for name in s['outputs']}
        self.record = receipt(self.plan, self.files)
        self.pin = digest(self.record)

    def test_address_identity_and_order(self):
        alt = proposal(reversed(REGIONS))
        reverse_files = dict(reversed(self.files.items()))
        self.assertTrue(verify(alt, reverse_files, self.record, self.pin))
        self.assertEqual([list(s['dependencies']) for s in alt['shards']],
                         [['00550000', '00560000'], ['00560000'], ['00570000']])
        self.assertEqual(len({n.casefold() for n in self.files}), 9)
        self.assertEqual(sum(len(s['regions']) for s in alt['shards']), 3)

    def test_exclusive_end_does_not_acquire_neighbor(self):
        self.assertEqual(list(proposal([(B-2, B, 1, 1, UNIT)], {A: MEMBERS[A]})['shards'][0]['dependencies']),
                         ['00550000'])

    def test_reject_bad_domains(self):
        for rows in ([], REGIONS + [REGIONS[0]], REGIONS + [(B, B+1, 1, 1, UNIT)],
                     [(A, A, 0, 0, UNIT)], [(A, A+16, 1, 1, UNIT)], [(A, A+2, 2, 0, UNIT)],
                     [(A, A+2, True, 1, UNIT)], [(A, A+1, 1, 1, 'x')], [(0, 1, 1, 1, UNIT)]):
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                proposal(rows, {**MEMBERS, 0: UNIT})
        with self.assertRaises(ValueError):
            proposal([REGIONS[0]], {A: MEMBERS[A]})

    def test_local_drift_and_global_membership(self):
        changed_unit = [(*REGIONS[0][:4], OTHER), *REGIONS[1:]]
        for new, wanted in ((proposal(members={**MEMBERS, B: OTHER}), {'00550000', '00560000'}),
                            (proposal(changed_unit), {'00550000'}),
                            (proposal(context=OTHER), {'00550000','00560000','00570000'}),
                            (proposal(selection=OTHER), set()),
                            (proposal(REGIONS[:-1]), {'00570000'})):
            with self.subTest(wanted=wanted):
                self.assertEqual({a for a,k in keys(self.plan).items() if keys(new).get(a) != k}, wanted)
                with self.assertRaises(ValueError):
                    verify(new, self.files, self.record, self.pin)

    def test_exact_file_set_no_aliases(self):
        first, *others = self.files
        missing = {k: self.files[k] for k in others}
        for files in (missing, {**self.files, 'stray.cpp': b'x'}, {**self.files, first: b''},
                      {**missing, '../'+first: self.files[first]}, {**missing, first.upper(): self.files[first]},
                      {**self.files, first+':alias': self.files[first]}):
            with self.subTest(names=list(files)), self.assertRaises(ValueError):
                verify(self.plan, files, self.record, self.pin)

    def test_same_size_corruption_and_forged_receipt(self):
        name = next(iter(self.files))
        files = {**self.files, name: self.files[name][::-1]}
        for record in (self.record, receipt(self.plan, files), self.record+b' ', b'{}'):
            with self.assertRaises(ValueError):
                verify(self.plan, files, record, self.pin)

    def test_swapped_artifacts(self):
        first, second, *_ = self.files
        swapped = {**self.files, first: self.files[second], second: self.files[first]}
        with self.assertRaises(ValueError):
            verify(self.plan, swapped, self.record, self.pin)


if __name__ == '__main__':
    unittest.main()
