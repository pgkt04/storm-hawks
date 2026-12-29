"""Static invented direct-call record controls. No client or instructions are run."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from listing.direct_gaps import destination, intervals


class DirectBounds(unittest.TestCase):
    def test_signed_relative_contact_requires_a_matching_return_literal_and_selector(self):
        sp = ['register', 16, 4]
        resume = ['const', 0x1015, 4]
        data = [0x1010, 5, 'CALL', [['INT_SUB', sp, [sp, ['const', 4, 4]]],
                                   ['STORE', None, [['space', 'ram', 0], sp, resume]],
                                   ['CALL', None, [['ram', 0x1000, 4]]]]]
        raw = bytes.fromhex('e8ebffffff')
        self.assertEqual(destination(data, b'\x08', raw), 0x1000)
        with self.assertRaisesRegex(ValueError, 'direct call'):
            destination(data, b'\x04', raw)
        with self.assertRaisesRegex(ValueError, 'disagreement'):
            destination(data, b'\x08', bytes.fromhex('e8eaffffff'))
        resume[1] -= 1
        with self.assertRaisesRegex(ValueError, 'continuation'):
            destination(data, b'\x08', raw)

    def test_aliases_and_neighboring_unlisted_bodies_bound_the_window(self):
        roster = (b'entry\tlimit\tgap\tend\tcells\n'
                  b'0x2000\t0x2010\t0x2000\t0x2040\t0x6100,0x6200\n'
                  b'0x2010\t0x2020\t0x2000\t0x2040\t0x7100\n')
        gaps = {(0x2000, 0x2040)}
        calls = {0x2000: [0x6100, 0x6200], 0x2010: [0x7100]}
        used = [(0x2020, 0x2027)]
        self.assertEqual(intervals(roster, gaps, calls, used), {0x2000: 0x2010, 0x2010: 0x2020})
        for bad in (roster.replace(b',0x6200', b''), roster.replace(b'0x2020', b'0x2040'),
                    roster.replace(b'0x2010', b'0x2011', 1), roster[:roster.rindex(b'\n0x2010')+1]):
            with self.assertRaises(ValueError):
                intervals(bad, gaps, calls, used)


if __name__ == '__main__':
    unittest.main()
