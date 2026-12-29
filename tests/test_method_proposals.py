"""Synthetic read-only table witnesses; never load any client code."""
import hashlib
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from export_returns import method_roots
from listing.project_methods import select


class MethodProposals(unittest.TestCase):
    header = 'entry\tcell\trun_start\trun_end\tknown\treason\n'
    row = '0x402000\t0x8b0004\t0x8b0000\t0x8b0008\t1\tinstalled\n'

    def check(self, rows, *, values=(0x401000, 0x402000), stale=False):
        cells = {0x8b0000 + 4 * i: va for i, va in enumerate(values)}
        with TemporaryDirectory() as work:
            proposal = Path(work) / 'proposed.tsv'
            data = (self.header + rows).encode('ascii')
            proposal.write_bytes(data)
            return method_roots(proposal, hashlib.sha256(data + (b'!' if stale else b'')).hexdigest(),
                                cells.__getitem__, {0x401000})

    def test_projection_preserves_prior_bytes_and_withholds_whole_disputed_bodies(self):
        prior = b'header\r\n00401000\told\t0\tUSER\t1\t00401000-00401000\r\n'
        accepted = b'00402000\tnew\t0\tDEFAULT\t2\t00402000-00402001\r\n'
        table = prior + accepted + b'00403000\tsplit\t0\tDEFAULT\t4\t00403000-00403003\r\n'
        cells = {0x402000: 0x8b0004, 0x403000: 0x8b0008}
        verdict = {'single_extent_candidates': ['0x402000'], 'records': {
            '0x402000': {'cells': ['0x8b0004'], 'hold': [], 'bytes': 2,
                         'components': [{'start': '0x402000', 'end_exclusive': '0x402002'}]},
            '0x403000': {'cells': ['0x8b0008'], 'hold': ['unresolved jump']}}}
        projected, held = select(prior, table, verdict, cells)
        self.assertEqual(projected, prior + accepted)
        self.assertEqual(held, {'0x403000': ['unresolved jump']})
        for broken in (table.replace(b'USER', b'DEFAULT'), table.replace(b'00402001', b'00402002'),
                       table.replace(b'new\t0', b'new\t1'), table + accepted):
            with self.assertRaises(ValueError):
                select(prior, broken, verdict, cells)
        with self.assertRaisesRegex(ValueError, 'unconfirmed'):
            select(prior, table, verdict, {**cells, 0x402000: 0x8b0000})
        verdict['single_extent_candidates'].append('0x403000')
        with self.assertRaisesRegex(ValueError, 'inconsistent holds'):
            select(prior, table, verdict, cells)

    def test_column_selects_the_actual_entry(self):
        self.assertEqual(self.check(self.row), {0x402000: 0x8b0004})
        for words in ((0x401000, 0x401000), (0x403000, 0x402000), (0, 0x402000), (0x8a37f7, 0x402000)):
            with self.subTest(words=words), self.assertRaises(ValueError):
                self.check(self.row, values=words)

    def test_refuses_changed_digest_or_extent(self):
        with self.assertRaisesRegex(ValueError, 'unreviewed'):
            self.check(self.row, stale=True)
        for rows in ('', self.row * 2, self.row.replace('0x402000', '0x401000'),
                     self.row.replace('0x8b0004', '0x8b0003'), self.row.replace('0x8b0004', '0x8b0008'),
                     self.row.replace('0x8b', '0xa1'), self.row.replace('0x8b0000', '0x8a68d4'),
                     self.row.replace('\t1\t', '\t2\t'), self.row.replace('installed', '')):
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                self.check(rows)


if __name__ == '__main__':
    unittest.main()
