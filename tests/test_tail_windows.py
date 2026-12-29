"""Independent synthetic control-flow literals. No machine state or guest execution."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from listing.tail_windows import transfer, windows


class BranchEvidence(unittest.TestCase):
    def test_conditional_and_signed_near_destinations(self):
        temp = ['unique', 0x2000, 1]
        cond = [['BOOL_NEGATE', temp, [['register', 518, 1]]],
                ['CBRANCH', None, [['ram', 0x2015, 4], temp]]]
        short = [0x201d, 2, 'JNZ', cond]
        self.assertEqual(transfer(short, b'', b'\x75\xf6'), 0x2015)
        long = [0x2020, 6, 'JNZ', cond]
        self.assertEqual(transfer(long, b'', bytes.fromhex('0f85efffffff')), 0x2015)
        with self.assertRaises(ValueError):
            transfer(long, b'', bytes.fromhex('0f85eeffffff'))
        with self.assertRaises(ValueError):
            transfer(short, b'', b'\x77\xf6')
        near = [0x2020, 5, 'JMP', [['BRANCH', None, [['ram', 0x2015, 4]]]]]
        self.assertEqual(transfer(near, b'', bytes.fromhex('e9f0ffffff')), 0x2015)
        for raw in ('e9f1ffffff', 'e8f0ffffff', 'e9f0ffff'):
            with self.assertRaises(ValueError):
                transfer(near, b'', bytes.fromhex(raw))
        cond[-1][2][-1] = ['unique', 0x2001, 1]
        with self.assertRaises(ValueError):
            transfer(short, b'', b'\x75\xf6')

    def test_table_and_earlier_fragments_clip_unaligned_landings(self):
        data = (b'entry\tlimit\tgap\tend\tcells\n'
                b'0x2015\t0x201a\t0x2010\t0x2040\t0x1000,0x1040\n'
                b'0x201a\t0x2020\t0x2010\t0x2040\t0x1010\n')
        gaps = {(0x2010, 0x2040)}
        protected = [(0x2020, 0x2038)]
        calls = {0x2015: [0x1000, 0x1040], 0x201a: [0x1010]}
        self.assertEqual(windows(data, gaps, protected, calls), {0x2015: 0x201a, 0x201a: 0x2020})
        for bad in (data.replace(b',0x1040', b''), data.replace(b'0x201a', b'0x201b', 1),
                    data.replace(b'0x2020', b'0x2040'), data.splitlines(keepends=True)[0]):
            with self.assertRaises(ValueError):
                windows(bad, gaps, protected, calls)
        with self.assertRaises(ValueError):
            windows(data, gaps, protected+[(0x2011, 0x2016)], calls)


if __name__ == '__main__':
    unittest.main()
