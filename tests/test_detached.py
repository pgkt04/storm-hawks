"""Invented static metadata fits the same transport as the detached viewer."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import detached


class DetachedCases(unittest.TestCase):
    roster = b'entry\tranges\n0x100\t00000100-00000101;00000107-00000107\n'
    body = (b'// prefix\ncase 0x100:\n// guest 0x100 size=2 ops=1 kind=stop\n'
            b'return stop(0x100,"CALL","held"); // []\n'
            b'// gap\ncase 0x107:\n// guest 0x107 size=1 ops=1 kind=ret\nreturn ret(m,0x107,1,0);\n')
    sites = (b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
             b'0x100\t2\t1\t\tCALL\tstop\t\theld\n0x107\t1\t1\t\tRET\tret\t\t\n')

    def test_split_range_maps_to_one_inactive_name(self):
        spans = detached.intervals(self.roster, [(0xff, 0x102), (0x107, 0x110)])
        self.assertEqual(detached.case_map(self.body, spans, self.sites),
                         b'entry\tend\tpc\tline\n0x100\t0x108\t0x100\t2\n0x100\t0x108\t0x107\t6\n')
        with self.assertRaisesRegex(ValueError, 'overlap'):
            detached.intervals(self.roster, [(0xff, 0x101), (0x107, 0x110)])
        with self.assertRaisesRegex(ValueError, 'missing inspection cases'):
            detached.case_map(self.body.split(b'// gap')[0], spans, self.sites.rsplit(b'0x107', 1)[0])

    def test_call_and_fake_ownership_are_not_accepted_as_views(self):
        spans = detached.intervals(self.roster, [(0x100, 0x108)])
        with self.assertRaisesRegex(ValueError, 'mismatch'):
            detached.case_map(self.body, spans, self.sites.replace(b'\t\tCALL', b'\t0x100\tCALL'))
        with self.assertRaisesRegex(ValueError, 'active call'):
            detached.case_map(self.body.replace(b'kind=stop', b'kind=service'), spans,
                              self.sites.replace(b'\tstop\t', b'\tservice\t'))


if __name__ == '__main__':
    unittest.main()
