"""Negative controls on invented build receipts; never load or start a binary."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import seal_snapshot as seal


class Receipts(unittest.TestCase):
    def test_duplicate_omitted_or_unexpected_test_cannot_hide_behind_summary(self):
        names = {'GuestRam', 'VolatileGpr'}
        report = ('1/2 Test #1: GuestRam ....   Passed  0.03 sec\n'
                  '2/2 Test #2: VolatileGpr ....   Passed  0.03 sec\n100% tests passed out of 2\n')
        self.assertEqual(seal.ctest(report, names), 2)
        for wrong in ('GuestRam', 'foreign', 'skyrace-offline'):
            with self.assertRaises(ValueError):
                seal.ctest(report.replace('VolatileGpr', wrong), names)
        for wrong in (report.split('\n', 1)[1], report.replace('Passed', 'Failed'),
                      report.replace('2/2', '1/2'), report.replace('#2', '#3')):
            with self.assertRaises(ValueError):
                seal.ctest(wrong, names)

    def test_failed_or_incomplete_python_file_not_lost(self):
        passed = 'Ran 4 tests in 0.17s\n\nOK\n'
        self.assertEqual(seal.python_cases(passed * 2), 8)
        for tail in ('Ran 1 test in 0.01s\n', 'Traceback (most recent call last):',
                     'Ran 2 tests in 0.02s\n\nFAILED (failures=1)\n'):
            with self.assertRaises(ValueError):
                seal.python_cases(passed + tail)

    def test_stale_startup_and_linked_services_cannot_be_sealed(self):
        stats = dict(functions=1, instructions=2, instruction_bodies=1, blocks=1, local_effects=1,
                     kinds=dict(bind=0, invoke=0, call=0, initializer=1, service=1), entry='entry',
                     verified_frame_edges=0, offline_unlisted=[])
        files = {'sites.tsv': 'current', 'image_data.cpp': 'image', 'image_data.json': 'metadata'}
        reports = {
            'audit': dict(ok=True, kinds=stats['kinds'], functions=1, export={'instructions': 2}),
            'link': dict(sha256='build', functions=1, operation_bodies=1, blocks=1, entry='entry'),
            'service-bindings': dict(ok=True, services=1, cpp_stopped='0x694da1',
                                     linked=dict(sha256='build', service_calls=1, blocks=1, edges=1, typed_edges=0)),
            'register-proof': dict(ok=True, linked={}, image_sha256='build'),
            'guest-image': dict(ok=True, source_sha256='image', metadata_sha256='metadata'),
            'linked-pages': dict(source_sha256='image'), 'sites-index': dict(sites_sha256='current'),
            'constructors': dict(authorized=False, roots=1301, sites_sha256='current'),
            'cold-controls': dict(controls=1, sites_sha256='current'), 'cold': dict(digests={'sites.tsv': 'current'}),
            'startup': dict(entry_va='entry', frontier=dict(truncated=False))}
        stats['kinds']['switch'] = 1
        stats['instructions'] = reports['audit']['export']['instructions'] = 3
        files['switches.tsv'] = reports['constructors']['switches_sha256'] = 'arms'
        reports['sites-index']['switches_sha256'] = 'stale'
        with self.assertRaisesRegex(ValueError, 'stale switch'):
            seal.bind(stats, files, reports, 'build')
        reports['sites-index']['switches_sha256'] = 'arms'
        seal.bind(stats, files, reports, 'build')
        for group, key, value in (('constructors', 'authorized', True), ('cold-controls', 'sites_sha256', 'old'),
                                  ('register-proof', 'image_sha256', 'other'), ('linked-pages', 'source_sha256', 'other'),
                                  ('service-bindings', 'services', 0), ('audit', 'functions', 2)):
            bad = reports | {group: reports[group] | {key: value}}
            with self.subTest(group=group), self.assertRaises(ValueError):
                seal.bind(stats, files, bad, 'build')


if __name__ == '__main__':
    unittest.main()
