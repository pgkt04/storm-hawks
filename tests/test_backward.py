"""Nonminimum entry and gap controls on synthetic records only."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from listing.backward import candidates
from listing.owner_overlay import components


class BackwardBodies(unittest.TestCase):
    root, slot, entry, dest = 0x710010, 0x8a4d90, 0x443020, 0x443000
    proposal = (b'entry\tname\tregistration\tslot\tdestination\tranges\n'
                b'0x443020\titem\t0x710010\t0x8a4d90\t0x443000\t00443000-00443001;00443020-00443028\n')

    def setUp(self):
        def word(x):
            return (x & 0xffffffff).to_bytes(4, 'little')
        self.wrapper = b'\x8b\x44\x24\x08\xe9' + word(self.dest-self.entry-9)
        self.image = {self.slot: word(self.root), 0x8a7000: b'item\0', 0x8a7100: b'BigWorld\0',
                      self.root: (b'\x68' + word(self.entry) + b'\x68' + word(0x8a7000) + b'\x68' + word(0x8a7100) +
                                  b'\xb9' + word(0x8a7060) + b'\xe8' + word(0x65a6a0-self.root-25)),
                      self.dest: b'\x90', self.dest+1: b'\xc3', self.entry: self.wrapper, self.entry+4: self.wrapper[4:]}
        self.listed = dict(self.image)
        self.listed[self.entry] = self.wrapper[:4]

    def parse(self, raw):
        return candidates(raw, {self.root}, lambda pc, n: self.image[pc][:n], self.listed.get)

    def test_wrapper_is_the_entry_even_when_the_first_range_is_lower(self):
        body = self.parse(self.proposal)
        self.assertEqual(components(self.entry, body[self.entry]), [(self.dest, self.dest+2), (self.entry, self.entry+9)])
        with self.assertRaises(ValueError):
            self.parse(self.proposal.replace(b'00443001', b'0044301f').replace(b';00443020-00443028', b''))
        with self.assertRaisesRegex(ValueError, 'not an instruction start'):
            components(self.entry+1, body[self.entry])
        with self.assertRaisesRegex(ValueError, 'touching'):
            components(self.dest, [(self.dest, [b'A']), (self.dest+1, [b'B'])])

    def test_wrong_selector_tail_registration_and_body(self):
        for pc, off in ((self.entry, 3), (self.entry, 5), (self.slot, 1), (self.root, 20), (self.dest, 0)):
            with self.subTest(pc=pc, offset=off), self.assertRaises(ValueError):
                old = self.image[pc]
                self.image[pc] = old[:off] + bytes([old[off] ^ 1]) + old[off+1:]
                try:
                    self.parse(self.proposal)
                finally:
                    self.image[pc] = old
        with self.assertRaisesRegex(ValueError, 'identity'):
            self.parse(self.proposal.replace(b'item', b'Item'))
        with self.assertRaisesRegex(ValueError, 'partial'):
            self.parse(self.proposal.replace(b'00443028', b'00443027'))


if __name__ == '__main__':
    unittest.main()
