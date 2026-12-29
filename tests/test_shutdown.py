"""Check shutdown metadata and disjoint body boundaries with artificial bytes only."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from listing.shutdown import proposals


class RegistrationClaims(unittest.TestCase):
    header = b'entry\troot\tpush\tregistration_call\tend_exclusive\treason\n'
    tail = b'0x403000\t0x401000\t0x401010\t0x401015\t0x40300a\tregistered_direct_tail\n'
    plain = b'0x403010\t0x401100\t0x401110\t0x40112e\t0x40301b\tregistered_plain_return\n'

    def setUp(self):
        self.known = {0x401000, 0x401100, 0x402000}
        self.data = {0x401010: b'\x68\x00\x30\x40\x00', 0x401110: b'\x68\x10\x30\x40\x00',
                     0x403000: b'\xb9\x00\x50\xa5\x00\xe9\xf6\xef\xff\xff',
                     0x403010: b'\xc7\x05\x20\x50\xa5\x00\x20\x10\x8b\x00\xc3'}
        for pc in (0x401015, 0x40112e):
            self.data[pc] = b'\xe8' + (0x694c8c - pc - 5).to_bytes(4, 'little', signed=True)

    def parse(self, rows):
        return proposals(self.header + rows, self.known, lambda pc, size: self.data[pc][:size])

    def test_nonadjacent_registration_and_both_extents(self):
        records = self.parse(self.tail + self.plain)
        self.assertEqual(records[0x403000][:2], (0x403005, 0x40300a))
        self.assertEqual(records[0x403010][:2], (0x40301a, 0x40301b))

    def test_never_replaces_an_owner_or_accepts_a_partial_instruction(self):
        for rows in (b'', self.tail * 2, self.plain + self.tail, self.tail.replace(b'300a', b'3009'),
                     self.plain.replace(b'301b', b'301c'), self.tail.replace(b'401000', b'401001')):
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                self.parse(rows)
        self.known.add(0x403000)
        with self.assertRaises(ValueError):
            self.parse(self.tail)

    def test_invalid_push_call_target_and_indirect_terminal(self):
        for pc, offset in ((0x401010, 1), (0x40112e, 3), (0x403000, 6), (0x403000, 5), (0x403010, 10)):
            saved = self.data[pc]
            self.data[pc] = saved[:offset] + bytes([saved[offset] ^ 1]) + saved[offset+1:]
            with self.subTest(pc=pc, offset=offset), self.assertRaises(ValueError):
                self.parse(self.tail + self.plain)
            self.data[pc] = saved


if __name__ == '__main__':
    unittest.main()
