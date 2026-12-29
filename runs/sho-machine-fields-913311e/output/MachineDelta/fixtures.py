"""Original synthetic metadata and source-only controls; never builds or runs a target."""
from pathlib import Path
import json
import sys
import tempfile
import unittest

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import machine_delta as d


LINE = b'0x110\t0x100\t0x100\t0x117\t0x4\t0x0\t0x18\n'


class Controls(unittest.TestCase):
    def test_roster(self):
        self.assertEqual(d.parse_roster(d.HEADER), [])
        self.assertEqual(d.parse_roster(d.HEADER + LINE), [d.Triple(272, 256, 256, 279, 4, 0, 24)])
        other = LINE.replace(b'110', b'111').replace(b'117', b'118')
        for bad in (LINE[:-1], LINE.replace(b'0x110', b'0x0110'), LINE.replace(b'0x4', b'0x0'),
                    LINE.replace(b'0x18', b'0x10'), LINE.replace(b'0x18', b'0x1A'), LINE + LINE,
                    LINE + other, LINE[:-1] + b'\r' + other, LINE + b'\n', LINE.replace(b'117', b'109')):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                d.parse_roster(d.HEADER + bad)

    def test_sparse_edit(self):
        self.assertEqual(d.patch_sha(b'0123456789', [(6, 8, b'!'), (1, 4, b'-')]), d.sha(b'0-45!89'))
        with self.assertRaises(ValueError):
            d.patch_sha(b'0123456789', [(2, 4, b''), (3, 5, b'')])

    def test_manifest(self):
        raw = b'fn_00001000\norphan_00001100\nop_A\nop_C\n'
        old = {b'op_A': None, b'op_C': None}
        self.assertEqual(d.link_symbols(raw, 2, old, {b'op_B': None}),
                         b'fn_00001000\norphan_00001100\nop_A\nop_B\nop_C\n')
        for bad in (raw.replace(b'op_C', b'op_D'), raw + b'op_C\n', raw.replace(b'op_A\n', b'')):
            with self.assertRaises(ValueError):
                d.link_symbols(bad, 2, old, {})
        with self.assertRaises(ValueError):
            d.link_symbols(raw, 2, old, old)

    def test_owner_clear_and_keep(self):
        data = b'fields\n00000100\towner-A\t1\n00000200\towner-B\t20\n00000300\tkept\t5\n'
        a = d.parse_roster(d.HEADER + LINE)[0]
        b = a._replace(owner=0x200)
        expected = b'fields\n00000100\towner-A\t0\n00000200\towner-B\t18\n00000300\tkept\t5\n'
        self.assertEqual(d.owners(data, [a, b, b]), (d.sha(expected), 1))
        with self.assertRaises(ValueError):
            d.owners(data, [a, a])

    def test_held_rows(self):
        # Deliberately artificial address ledger. Ordered stop ties matter for program.json.
        t = d.Triple(0x106, 0x100, 0x100, 0x10d, 4, 0, 24)
        first = (b'header\n0x100\t5\t1\t0x100\tMOV\tnative\t\t\n'
                 b'0x105\t1\t3\t0x100\tPUSH\tnative\t\t\n'
                 b'0x106\t7\t3\t0x100\tMOV\tstop\t\tunknown-thread-field\n'
                 b'0x10d\t3\t4\t0x100\tMOV\tnative\t\t\n')
        held = b''.join(f'{i:#x}\t6\t3\t\tMOV\tstop\t\tunknown-thread-field\n'.encode()
                        for i in range(0x200, 0x2e0, 16))
        packed = b''.join(f'{i:#x}\t3\t6\t\tMOVAPS\tstop\t\tsse-packed-memory\n'.encode()
                          for i in range(0x300, 0x350, 16))
        raw = first + held + packed
        expected = first.replace(b'stop\t\tunknown-thread-field', b'native\t\t') + held + packed.replace(
            b'stop\t\tsse-packed-memory', b'native\t\t')
        sig, selected, reasons, held_pcs = d.ledger(raw, [t])
        self.assertEqual(sig, d.sha(expected))
        self.assertEqual(set(selected), {0x100, 0x106, 0x10d, *range(0x300, 0x350, 16)})
        self.assertEqual(reasons, {'unknown-thread-field': 14})
        self.assertEqual(held_pcs, list(range(0x200, 0x2e0, 16)))
        for bad in (raw.replace(b'PUSH', b'CALL'), raw.replace(b'PUSH', b'MOV'),
                    raw.replace(b'0x105', b'0x104'), raw.replace(b'\t\tMOVAPS', b'\t0x300\tMOVAPS'),
                    raw.replace(b'0x100\tPUSH', b'0x105\tPUSH'), raw.replace(b'MOVAPS', b'MOVUPS')):
            with self.assertRaises(ValueError):
                d.ledger(bad, [t])

    def test_band(self):
        graph = [['LOAD', ['unique', 32, 16], [['space', 'ram', 0], ['register', 24, 4]]],
                 ['COPY', ['unique', 64, 16], [['unique', 32, 16]]]]
        graph += [['COPY', ['register', 0x1300 + n, 4], [['unique', 64 + n, 4]]] for n in (0, 4, 8, 12)]
        old = b'return stop(0x200,"MOVAPS","sse-packed-memory"); // ' + json.dumps(graph).encode()
        prefix = d.NAMESPACE + b'void op_ADD_0000000000000000(Client& m,u32 pc);\n'
        before = b'Transfer orphan_00000200() {\ncase 0x200:\n// guest 0x200 size=3 ops=6 kind='
        after = b'\ncase 0x203:\nreturn stop();\n}\n}\n'
        source = prefix + before + b'stop\n' + old + after
        rows = {0x200: b'0x200\t3\t6\t\tMOVAPS\tstop\t\tsse-packed-memory'.split(b'\t')}
        additions = {}
        new = d.project_band(source, rows, {}, {}, additions, {})
        name, = additions
        self.assertEqual(new, prefix + b'void ' + name + b'(Client& m,u32 pc,Word p0);\n' + before +
                         b'native\n' + name + b'(m,0x200,0x0u);' + after)
        self.assertEqual(additions[name], b'void ' + name + b'(Client& m,u32 pc,Word p0) {\n'
                         b'    Step s(m,pc,3);\n    packed_move::load_aligned(m,s,pc,4,u32(p0+s.reg(24,4)));\n}\n')
        graph[-1][1][1] -= 4
        with self.assertRaises(ValueError):
            d.aligned_source(3, b'held // ' + json.dumps(graph).encode())

    def test_closed_tree(self):
        with tempfile.TemporaryDirectory(dir=HERE) as temp:
            root = Path(temp)
            files = {'bands/a.cpp': b'bound arm', 'services.tsv': b'no new grants'}
            (root / 'bands').mkdir()
            expected = {k: d.sha(v) for k, v in files.items()}
            catalog = d.formatted({'files': expected}, sort=True)
            for k, v in files.items():
                (root / k).write_bytes(v)
            (root / 'generated.json').write_bytes(catalog)
            d.check_tree(root, expected, d.sha(catalog))
            for k in ('services.tsv', 'bands/a.cpp', 'bands/extra.cpp', 'generated.json'):
                (root / k).write_bytes(b'substitution')
                with self.assertRaises(ValueError):
                    d.check_tree(root, expected, d.sha(catalog))
                if k in files:
                    (root / k).write_bytes(files[k])
                elif k != 'generated.json':
                    (root / k).unlink()


if __name__ == '__main__':
    unittest.main()
