"""Small synthetic fixtures only. Set SITEFAST_TMP to choose the temporary parent."""
from hashlib import sha256
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift'))
from sitefast import build, HEADER, Inspector


# Crosses a 64 KiB seam at 0x1fffe, a hole after 0x20002, and the 32-bit end.
ROWS = [
    (0x1fff7, 2, '0x1fff7', 'MOV', 'native', '', ''),
    (0x1fff9, 1, '0x1fff7', 'CALL', 'service', '', ''),
    (0x1fffa, 3, '0x1fff7', 'JMP', 'stop', '0x20001', 'denied-target'),
    (0x1fffd, 1, '0x1fff7', 'ADD', 'native', '', ''),
    (0x1fffe, 3, '0x1fff7', 'MOV', 'native', '', ''),
    (0x20001, 1, '0x1fff7', 'NOP', 'native', '', ''),
    (0x20002, 2, '0x1fff7', 'JNZ', 'branch', '0x1fff7', ''),
    (0x20008, 5, '0x20008', 'CALL', 'call', '0x1fff7', ''),
    (0x2000d, 1, '0x20008', 'RET', 'ret', '', ''),
    (0x2000e, 1, '', 'NOP', 'native', '', ''),
    (0x2000f, 1, '0x2000f', 'MOV', 'native', '', ''),
    (0x20010, 1, '0x20010', 'MOV', 'native', '', ''),
    (0xffffffff, 1, '0xffffffff', 'NOP', 'native', '', ''),
]


def fixture(root, rows):
    sites, bands = [HEADER.decode()], {}
    for va, size, owner, form, kind, target, reason in rows:
        pc = hex(va)
        count = '4' if kind == 'switch' else '1'
        sites.append('\t'.join((pc, str(size), count, owner, form, kind, target, reason)))
        code = {
            'native': f'op_{form}_0(m,{pc});', 'service': f'local_call(m,{pc},Service::sample);',
            'call': f'return call(m,{owner},{pc},{target},{va+size:#x});',
            'branch': f'return branch({owner},{target},{va+size:#x},op_{form}_0(m,{pc}));',
            'switch': f'return table_branch<0x20110,0x20111,0x20110>(m,{pc},{owner},0x8);',
            'ret': f'return ret(m,{pc},{size},0);',
            'data': f'load_npos_cell(m,{pc});',
            'stop': f'return stop({pc},{json.dumps(form)},{json.dumps(reason)}); // [["BRANCH",null,[]]]',
        }[kind]
        lines = bands.setdefault(f'{va & ~65535:08x}.cpp', ['// leading source text'])
        lines.extend((f'case {pc}:', f'// guest {pc} size={size} ops={count} kind={kind}', code))
    (root / 'sites.tsv').write_bytes(('\r\n'.join(sites) + '\r\n').encode())
    for name, lines in bands.items():
        (root / 'bands' / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode())


class InspectorTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(dir=os.environ.get('SITEFAST_TMP'))
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name) / 'generated'
        (self.root / 'bands').mkdir(parents=True)
        self.index = Path(tmp.name) / 'i.sidx'
        fixture(self.root, ROWS)
        build(self.root, self.index, stride=2)
        self.ins = Inspector(self.root, self.index)

    def test_pointer_load_cannot_be_rebound_to_the_command_address(self):
        rows = ROWS[:-1] + [(0x401751, 5, '0x401750', 'MOV', 'data', '', '')] + ROWS[-1:]
        fixture(self.root, rows)
        build(self.root, self.index, stride=2)
        info = Inspector(self.root, self.index).preview(0x401751, limit=1)
        self.assertEqual(info['sites'][0]['kind'], 'data')
        path = self.root / 'bands/00400000.cpp'
        path.write_bytes(path.read_bytes().replace(b'load_npos_cell', b'load_command_cell'))
        with self.assertRaises(ValueError):
            build(self.root, self.index, stride=2)

    def test_indexed_branch_preserves_order_multiplicity_and_separate_default(self):
        pc = 0x20105
        switch = ('pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
                  '0x20105\t0x20100\t0x20100\t0x20103\t0x20112\t0x8\t0x20120\t0x20110,0x20111,0x20110\n')
        path = self.root / 'switches.tsv'
        path.write_bytes(switch.encode())
        rows = ROWS[:-1] + [
            (0x20100, 3, '0x20100', 'CMP', 'native', '', ''),
            (0x20103, 2, '0x20100', 'JA', 'branch', '0x20112', ''),
            (pc, 7, '0x20100', 'JMP', 'switch', '', ''),
            *((v, 1, '0x20100', 'RET', 'ret', '', '') for v in range(0x20110, 0x20113)),
            ROWS[-1]]
        fixture(self.root, rows)
        build(self.root, self.index, stride=2)
        inspector = Inspector(self.root, self.index)
        site = inspector.explain(pc)['site']
        self.assertEqual(site['targets'], ['0x20110', '0x20111', '0x20110'])
        self.assertEqual((site['default'], site['table'], site['target']), ('0x20112', '0x20120', ''))
        self.assertEqual(inspector.preview(pc)['boundary'], 'emitted-switch')
        path.write_bytes(switch.replace('0x20110,0x20111', '0x20111,0x20110').encode())
        with self.assertRaisesRegex(ValueError, 'digest'):
            Inspector(self.root, self.index, local=True)
        with self.assertRaisesRegex(ValueError, 'switch statement'):
            build(self.root, self.index)
        path.unlink()
        with self.assertRaisesRegex(ValueError, 'switch statement'):
            build(self.root, self.index)

    def test_exact_statement_and_crlf_binary_offsets(self):
        site = self.ins.explain(0x1fffa)['site']
        self.assertEqual((site['va'], site['size'], site['owner'], site['target'], site['reason']),
                         ('0x1fffa', 3, '0x1fff7', '0x20001', 'denied-target'))
        self.assertEqual(site['statement'], 'return stop(0x1fffa,"JMP","denied-target"); // [["BRANCH",null,[]]]')
        with (self.root / site['band']).open('rb') as src, (self.root / 'sites.tsv').open('rb') as table:
            src.seek(site['case_offset'])
            table.seek(site['sites_offset'])
            self.assertEqual(src.readline(), b'case 0x1fffa:\r\n')
            self.assertEqual(table.readline().split(b'\t')[:3], [b'0x1fffa', b'3', b'1'])

    def test_interior_through_seam_and_unlisted_are_not_starts(self):
        hit = self.ins.explain(0x20000)
        self.assertEqual((hit['mapping'], hit['offset'], hit['site']['band']), ('interior', 2, 'bands/00010000.cpp'))
        self.assertEqual(self.ins.preview(0x20000)['sites'], [])
        for va, left, right in [(0, None, '0x1fff7'), (0x20006, '0x20002', '0x20008'),
                                (0x20011, '0x20010', '0xffffffff')]:
            with self.subTest(va=va):
                result = self.ins.explain(va)
                self.assertEqual((result['mapping'], result['previous_start'], result['next_start']),
                                 ('unlisted', left, right))
                self.assertNotIn('site', result)

    def test_stop_blocks_adjacent_row_and_static_target(self):
        r = self.ins.preview(0x1fff7, limit=3)
        self.assertEqual((r['boundary'], r['at']), ('emitted-stop', '0x1fffa'))
        self.assertEqual([s['va'] for s in r['sites']], ['0x1fff7', '0x1fff9', '0x1fffa'])
        # Independent request at a later address is not a continuation after the stop.
        p = self.ins.preview(0x1fffd)
        self.assertEqual([s['va'] for s in p['sites']], ['0x1fffd', '0x1fffe', '0x20001', '0x20002'])
        self.assertEqual(p['boundary'], 'emitted-branch')

    def test_other_boundaries_and_limits(self):
        for va, boundary in [(0x20008, 'emitted-call'), (0x2000d, 'emitted-ret'), (0x2000e, 'unowned'),
                             (0x2000f, 'owner-change'), (0x20010, 'unlisted'), (0xffffffff, 'address-end')]:
            with self.subTest(va=va):
                p = self.ins.preview(va)
                self.assertEqual((p['boundary'], [x['va'] for x in p['sites']]), (boundary, [hex(va)]))
        self.assertEqual(self.ins.preview(0x1fff7, limit=1)['boundary'], 'row-limit')
        for va in [-1, 1 << 32, True]:
            with self.assertRaises(ValueError):
                self.ins.explain(va)
        for limit in [0, 257]:
            with self.assertRaises(ValueError):
                self.ins.preview(0, limit=limit)

    def test_same_length_same_timestamp_edit_rejected_even_on_cached_query(self):
        for name, before, after in [('sites.tsv', b'\tdenied-target', b'\tforged-target'),
                                    ('bands/00010000.cpp', b'"denied-target"', b'"forged-target"')]:
            with self.subTest(name=name):
                path = self.root / name
                raw, stamp = path.read_bytes(), path.stat()
                ins = Inspector(self.root, self.index, local=True)
                ins.explain(0x1fffa)
                path.write_bytes(raw.replace(before, after))
                os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
                self.assertEqual(path.stat().st_size, len(raw))
                with self.assertRaisesRegex(ValueError, 'block changed'):
                    ins.explain(0x1fffa)
                with self.assertRaisesRegex(ValueError, 'digest changed'):
                    Inspector(self.root, self.index)
                path.write_bytes(raw)

    def test_global_verification_vs_explicit_local_only(self):
        path = self.root / 'bands/ffff0000.cpp'
        path.write_bytes(path.read_bytes().replace(b'leading', b'changed'))  # unrelated preamble, same length
        local = Inspector(self.root, self.index, local=True)
        self.assertEqual(local.explain(0x1fff7)['check'], 'consulted-blocks')
        with self.assertRaisesRegex(ValueError, 'digest changed'):
            local.verify()
        path.unlink()
        with self.assertRaisesRegex(ValueError, 'inventory changed'):
            Inspector(self.root, self.index, local=True)

    def test_index_seal_and_truncation(self):
        path = self.root / 'sites.tsv'
        path.write_bytes(path.read_bytes()[:-1])
        with self.assertRaisesRegex(ValueError, 'size changed'):
            Inspector(self.root, self.index, local=True)
        self.index.write_bytes(self.index.read_bytes()[:-1])
        with self.assertRaisesRegex(ValueError, 'checksum'):
            Inspector(self.root, self.index)

    def test_join_mismatch_and_failed_rebuild_preserves_index(self):
        path = self.root / 'bands/00010000.cpp'
        raw = path.read_bytes()
        old_index = self.index.read_bytes()
        for src, message in [(raw.replace(b'ops=1', b'ops=2'), 'marker differ'),
                             (raw.replace(b'case 0x1fffa:', b'case 0x1fffb:'), 'unpaired'),
                             (raw.replace(b'denied-target', b'forged-target'), 'stop statement differs'),
                             (raw.replace(b'op_MOV_0(m,0x1fff7);', b'return stop(0x1fff7,"MOV","blocked");'),
                              'native statement differs'),
                             (raw.replace(b'local_call(m,0x1fff9,', b'local_call(m,0x1fffd,'),
                              'service statement differs'),
                             (raw + b'// guest 0x1ffff size=1 ops=1 kind=native\n', 'unpaired')]:
            with self.subTest(message=message):
                path.write_bytes(src)
                with self.assertRaisesRegex(ValueError, message):
                    build(self.root, self.index)
                self.assertEqual(self.index.read_bytes(), old_index)

    def test_overlapping_sites_or_extra_row_rejected(self):
        rows = list(ROWS)
        rows[0] = (rows[0][0], 3, *rows[0][2:])
        fixture(self.root, rows)
        with self.assertRaisesRegex(ValueError, 'overlapping'):
            build(self.root, self.index)
        fixture(self.root, ROWS)
        with (self.root / 'sites.tsv').open('ab') as out:
            out.write(b'0xffffffff\t1\t1\t\tNOP\tnative\t\t\n')
        with self.assertRaisesRegex(ValueError, 'extra rows'):
            build(self.root, self.index)

    def test_manifest_check_and_input_write_protection(self):
        files = {p.relative_to(self.root).as_posix(): sha256(p.read_bytes()).hexdigest()
                 for p in [self.root / 'sites.tsv', *(self.root / 'bands').glob('*.cpp')]}
        manifest = self.root / 'manifest.json'
        manifest.write_text(json.dumps({'files': files}), encoding='ascii')
        build(self.root, self.index, manifest=manifest)
        path = self.root / 'bands/ffff0000.cpp'
        raw = path.read_bytes()
        path.write_bytes(raw.replace(b'leading', b'changed'))
        with self.assertRaisesRegex(ValueError, 'manifest'):
            build(self.root, self.index, manifest=manifest)
        with self.assertRaisesRegex(ValueError, 'outside'):
            build(self.root, path)
        self.assertEqual(path.read_bytes(), raw.replace(b'leading', b'changed'))


if __name__ == '__main__':
    unittest.main()
