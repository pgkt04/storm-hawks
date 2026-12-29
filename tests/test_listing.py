import gzip
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import ghidra_listing as listing


class ListingTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.directory = Path(tmp.name)
        self.path = self.directory / listing.LISTING
        load = ['LOAD', ['register', 0, 4], [['space', 'ram', 0], ['register', 16, 4]]]
        data = [[0x40fffc, 2, 'MOV', [load]], [0x40fffe, 2, 'MOV', [load]], [0x410000, 1, 'RET', [load]]]
        rows = [(json.dumps(row, separators=(',', ':')) + '\n').encode() for row in data]
        a, b = gzip.compress(rows[0] + rows[1]), gzip.compress(rows[2])
        self.path.write_bytes(a + b)
        (self.directory / (listing.LISTING + '.tsv')).write_text(
            'band_va\tfile_offset\tcompressed_bytes\tinstructions\tdecoded_bytes\tops\tempty_ops\twidths_offset\twidths_bytes\n'
            f'0x00400000\t0\t{len(a)}\t2\t4\t2\t0\t0\t2\n'
            f'0x00410000\t{len(a)}\t{len(b)}\t1\t1\t1\t0\t2\t1\n', encoding='ascii')
        (self.directory / (listing.LISTING + '.widths')).write_bytes(bytes([4, 8, 4]))
        (self.directory / (listing.LISTING + '.registers.tsv')).write_text(
            'offset\tbytes\tname\n0x0\t4\tEAX\n0x10\t4\tESP\n', encoding='ascii')
        listing.seal(self.directory, [3, 5, 3, 0, 2], 'x86:LE:32:default', '12.2', 'windows', 417)

    def test_cross_band_subrange_keeps_selector_widths(self):
        db = listing.Listing(self.directory)
        first, second = db.instructions(0x40fffe, 0x410001)
        self.assertEqual([first[0], second[0]], [0x40fffe, 0x410000])
        self.assertEqual(first[3][0][2][0], ['const', 417, 8])
        self.assertEqual(second[3][0][2][0], ['const', 417, 4])

    def test_cannot_widen_request_to_unowned_or_partial_bytes(self):
        db = listing.Listing(self.directory)
        for bounds in ((0x40fffc, 0x40fffd), (0x40fffd, 0x410001), (0x410000, 0x410002), (0, 4)):
            with self.assertRaises(ValueError):
                list(db.instructions(*bounds))
        with self.assertRaisesRegex(ValueError, 'wrong client'):
            db.select(b'unrelated', [(0x410000, 0x410000, 0x410001)])

    def test_changed_band_and_metadata_are_rejected(self):
        db = listing.Listing(self.directory)
        data = self.path.read_bytes()
        self.path.write_bytes(data[:-1] + bytes([data[-1] ^ 1]))
        with self.assertRaisesRegex(ValueError, 'modified instruction band'):
            list(db.instructions(0x410000, 0x410001))
        (self.directory / (listing.LISTING + '.widths')).write_bytes(bytes([4, 4, 4]))
        with self.assertRaisesRegex(ValueError, 'modified memory'):
            listing.Listing(self.directory)


if __name__ == '__main__':
    unittest.main()
