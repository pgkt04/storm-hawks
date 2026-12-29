"""Synthetic metadata only. No target instruction is run."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from listing.script_owners import claims, tiles


class ScriptOwners(unittest.TestCase):
    header = b'entry\tend_exclusive\trole\twitness\towner\n'
    row = b'0x407050\t0x407056\tgetter\t0x406302\t0x406100\n'
    literal = b'\xbf\x50\x70\x40\x00'
    sites = (b'0x406302\t5\t1\t0x406100\tMOV\tnative\t\t\n'
             b'0x407050\t5\t3\t\tCALL\tstop\t0x402000\tcall-unowned-resume\n'
             b'0x407055\t1\t4\t\tRET\tret\t\t\n')

    def qualify(self, row, literal, ledger):
        extents, writers = claims(self.header + row, {0x406100}, lambda pc: literal)
        return tiles(extents, writers, ledger.splitlines(keepends=True), lambda pc, size: bytes([pc & 255]) * size)

    def test_exact_writer_and_unowned_ret(self):
        self.assertEqual(self.qualify(self.row, self.literal, self.sites), {0x407050: [b'PPPPP', b'U']})

    def test_wrong_role_conflicting_bound_or_changed_immediate(self):
        for row in (self.row.replace(b'getter', b'setter'), self.row * 2, self.row.replace(b'7056', b'7057'),
                    self.row.replace(b'7056', b'7054'), self.row.replace(b'6100', b'6101')):
            with self.subTest(row=row), self.assertRaises(ValueError):
                self.qualify(row, self.literal, self.sites)
        for literal in (b'\x68' + self.literal[1:], self.literal[:-1], self.literal.replace(b'P', b'Q')):
            with self.subTest(literal=literal), self.assertRaises(ValueError):
                self.qualify(self.row, literal, self.sites)

    def test_lost_owner_boundary_or_unsafe_transfer(self):
        for old, new in ((b'406100', b'406101'), (b'6302', b'6301'), (b'\t\tCALL', b'\t0x407050\tCALL'),
                         (b'call-unowned-resume', b'call-thunk'), (b'7055', b'7056'), (b'RET', b'JMP')):
            with self.subTest(old=old), self.assertRaises(ValueError):
                self.qualify(self.row, self.literal, self.sites.replace(old, new))


if __name__ == '__main__':
    unittest.main()
