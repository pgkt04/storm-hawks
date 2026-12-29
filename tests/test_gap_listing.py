"""Invented boundaries and distinct selector tapes, never a captured operation."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from listing.gap_scan import windows
from lift.whole.generate import Refuse, merge_packets


class GapListing(unittest.TestCase):
    def test_original_tape_is_independent_of_inserted_loads_and_stores(self):
        first = b'[10,2,"A",[["a",null,[["space","ram",0]]]]]\n'
        last = b'[30,1,"B",[["b",null,[["space","ram",0],["space","ram",0]]]]]\n'
        extra = ((13, b'[13,4,"C",[]]\n', b''),
                 (20, b'[20,2,"D",[["d",null,[["space","ram",0]]]]]\n', b'\x08'))
        self.assertEqual(list(merge_packets([first, last], b'\x01\x04\x02', extra)),
                         [(10, first, b'\x01'), *extra, (30, last, b'\x04\x02')])
        with self.assertRaisesRegex(Refuse, 'selector count'):
            list(merge_packets([first, last], b'\x01\x04', extra))
        with self.assertRaisesRegex(Refuse, 'unconsumed'):
            list(merge_packets([first], b'\x01', extra))

    def test_foreign_descriptor_and_overlapping_disassembly_are_refused(self):
        gaps = b'start\tend_exclusive\n0x401000\t0x401020\n'
        seed = b'entry\tlimit\tgap\tend\tcells\n0x401004\t0x401020\t0x401000\t0x401020\t0x8a4100\n'
        image = bytearray(0x4a4104)
        image[-4:] = (0x401004).to_bytes(4, 'little')
        self.assertEqual(list(windows(seed, gaps, image)), [(0x401004, 0x401020)])
        with self.assertRaisesRegex(ValueError, 'overlap'):
            list(windows(seed + seed.splitlines(keepends=True)[1], gaps, image))
        image[-4] ^= 1
        with self.assertRaisesRegex(ValueError, 'cell'):
            list(windows(seed, gaps, image))


if __name__ == '__main__':
    unittest.main()
