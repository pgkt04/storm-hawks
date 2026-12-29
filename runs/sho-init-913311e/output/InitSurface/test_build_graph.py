"""Controls on inert, in-memory edits of the pinned bytes. No instruction from the file is run."""
import struct
import sys
import unittest
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_graph as g

REPO = Path(sys.argv.pop(1)).resolve()
RAW = (REPO / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()


def edited(va, value):
    data = bytearray(RAW)
    for _, start, _, stored, offset in g.File(RAW).sections:
        if start <= va < start + stored:
            va = offset + va - start
            break
    else:
        va -= g.BASE
    data[va:va + len(value)] = value
    return bytes(data)


def sites(graph, root='0x694ec8'):
    return [[b['va'] for b in p['barriers']] for p in graph['paths'][root]]


class Decisions(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.base = g.assemble(REPO, RAW)

    def test_default_matherr_flag_selects_import(self):
        self.assertFalse(any('0x694f89' in p for p in sites(self.base)))
        self.assertTrue(all('0x694f89' in p for p in sites(g.assemble(REPO, edited(0xa141bc, bytes(4))))))

    def test_locale_sentinel_selects_import(self):
        self.assertFalse(any('0x694fa0' in p for p in sites(self.base)))
        changed = g.assemble(REPO, edited(0xa141b8, b'\xff' * 4))
        self.assertTrue(any('0x694fa0' in p for p in sites(changed)))

    def test_header_mismatch_joins_the_success_path(self):
        graph = self.base
        entry = next(b for b in graph['blocks'] if b['id'] == '0x694ec8')
        self.assertEqual([(e['to'], e['when'], e['status']) for e in entry['edges']],
                         [('0x694ed7', True, 'selected'), ('0x694ed3', False, 'not-selected')])
        fail = next(b for b in graph['blocks'] if b['id'] == '0x694ed3')
        self.assertEqual(fail['edges'], [{'to': '0x694f28', 'kind': 'jump'}])

    def test_small_directory_count_skips_clr_read(self):
        for path in sites(g.assemble(REPO, edited(0x40017c, struct.pack('<I', 14)))):
            self.assertIn('0x694f12', path)
            self.assertNotIn('0x694f1d', path)

    def test_changed_unlisted_code_is_refused(self):
        for va in (0x6955fe, 0x695758, 0x695817, 0x6958d6):
            with self.assertRaisesRegex(ValueError, 'byte pin'):
                g.assemble(REPO, edited(va, b'\xcc'))

    def test_every_edge_ends_at_a_block_or_import(self):
        ids = {b['id'] for b in self.base['blocks']}
        for block in self.base['blocks']:
            for edge in block['edges']:
                target = edge.get('to', '')
                self.assertTrue(not target.startswith('0x') or target in ids, (block['id'], edge))

    def test_failure_is_never_a_nonzero_return(self):
        ends = {p['end'] for ps in self.base['paths'].values() for p in ps}
        self.assertEqual(ends, {'initializer returns EAX=0', 'noreturn:MSVCR80.dll!_invoke_watson'})


if __name__ == '__main__':
    unittest.main()
