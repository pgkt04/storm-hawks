"""Invented interval, label-graph and publication controls for the private verifier."""
from collections import defaultdict
from pathlib import Path
import runpy
import struct
import tempfile
import unittest

v = runpy.run_path(str(Path(__file__).with_name('verify.py')))
Intervals, Switch = v['Intervals'], v['Switch']
BASE, DATA = 0x539000, 0x777010
CMP, JA, PC = BASE + 0x30, BASE + 0x33, BASE + 0x35
A, B, C, D, STOP = BASE + 0x3c, BASE + 0x3d, BASE + 0x3f, BASE + 0x41, BASE + 0x44


def fixture():
    s = Switch(PC, BASE, CMP, JA, STOP, 20, DATA, 3, (A, D, D))
    # A diamond, a repeated template slot and a separate adjacent table anchor.
    rows = {BASE: (1, b'RET', b'ret', 0), CMP: (3, b'CMP', b'native', 0),
            JA: (2, b'JA', b'branch', STOP), PC: (7, b'JMP', b'stop', 0),
            A: (1, b'MOV', b'native', 0), B: (2, b'JNZ', b'branch', D),
            C: (2, b'JMP', b'branch', STOP), D: (3, b'MOV', b'native', 0),
            STOP: (7, b'JMP', b'stop', 0)}
    words = [(DATA, A), (DATA+4, D), (DATA+8, D)]
    return s, rows, words, {DATA: {PC}, DATA+12: {STOP}}


def result(s, rows, words, anchors):
    edges, pred = v['local_graph'](rows, {s.pc: s.cases})
    return v['cut'](s, rows, edges, pred, words, anchors)


class Tables(unittest.TestCase):
    def test_containment_and_adjacent_table(self):
        buf = b'GAP!' + struct.pack('<5I', D, D, A, 0xdeadbeef, 0x10203040)
        gap = Intervals([(DATA-4, DATA+20, 0)])
        s = fixture()[0]
        s.cases = ()
        self.assertEqual(s.data_span(gap, Intervals([]), buf), '')
        self.assertEqual(s.cases, (D, D, A))
        self.assertEqual(s.end, DATA+12)
        broken = Intervals([(DATA, DATA+4, 4), (DATA+4, DATA+20, 8)])
        self.assertEqual(s.data_span(broken, Intervals([]), buf), 'not-one-immutable-gap')
        overlay = Intervals([(DATA+11, DATA+13, BASE)])
        self.assertEqual(s.data_span(gap, overlay, buf), 'data-in-owner-body')
        s.table += 1
        self.assertEqual(s.data_span(gap, Intervals([]), buf), 'unaligned-data')
        s.table = 0xfffffffc
        self.assertEqual(s.data_span(gap, Intervals([]), buf), 'wrapped-data')
        with self.assertRaises(ValueError):
            Intervals([(DATA, DATA+4, 0), (DATA+3, DATA+8, 0)])

    def test_split_owners_and_exact_starts(self):
        s = fixture()[0]
        owners = Intervals([(BASE, A+1, BASE), (D, D+3, BASE), (STOP, STOP+7, STOP)])
        gap = Intervals([(C, D, 0)])
        found = {A: (1, BASE, b'MOV'), B: (2, 0, b'JNZ'), D: (3, BASE, b'MOV'), STOP: (7, STOP, b'JMP')}
        check = lambda point: v['destination'](s, point, found, owners, gap)
        self.assertEqual([check(p) for p in (A, B, C, D, D+1, STOP, 0)],
                         ['', 'unowned', 'gap', '', 'interior', 'foreign', 'outside-text'])
        found[D] = 4, BASE, b'MOV'
        self.assertEqual(check(D), 'outside-body')

    def test_overlapping_anchors_and_cross_guard(self):
        s, _, _, anchors = fixture()
        t = Switch(PC+64, BASE, CMP+64, JA+64, STOP+64, 4, DATA+4, 2, (D, JA))
        anchors[t.table] = {t.pc}
        v['protected']([s, t], anchors, {})
        self.assertTrue({'other-table-anchor', 'overlapping-table', 'case-bypassing-guard-or-into-table'} <= s.veto)
        self.assertIn('edge-into-guard-or-table', t.veto)

    def test_unaligned_words_and_explicit_bypass(self):
        s, _, _, anchors = fixture()
        protected = v['protected']([s], anchors, {})
        v['arrival'](protected, CMP, JA, 'next')
        v['arrival'](protected, JA, PC, 'next')
        v['address_words']([(PC+3, struct.pack('<I', DATA))], [s], protected, {})
        self.assertFalse(s.veto)
        v['arrival'](protected, STOP, JA, 'ledger')
        v['address_words']([(0x126000, b'!' + struct.pack('<II', PC+3, DATA+11))], [s], protected, {})
        self.assertTrue({'alternate-guard-arrival', 'unexplained-word-into-guard',
                         'unexplained-word-into-table'} <= s.veto)


class Cuts(unittest.TestCase):
    def test_complete_path_not_merely_one_sink(self):
        self.assertEqual(result(*fixture()), ('', [A, B, C, D, STOP]))
        for addr, changed in [(B, (2, b'JNZ', b'branch', A)), (C, (2, b'JMP', b'branch', CMP)),
                              (C, (2, b'JMP', b'branch', D+1)), (D, (3, b'CALL', b'call', BASE)),
                              (D, (3, b'MOV', b'stop', 0)), (STOP, (7, b'JMP', b'branch', A)),
                              (D, (2, b'MOV', b'native', 0))]:
            with self.subTest(addr=addr, changed=changed):
                s, rows, words, anchors = fixture()
                rows[addr] = changed
                self.assertTrue(result(s, rows, words, anchors)[0])

    def test_alternate_arrival_and_neighbor(self):
        s, rows, words, anchors = fixture()
        rows[BASE+7] = (2, b'JMP', b'stop', C)
        self.assertEqual(result(s, rows, words, anchors)[0], 'other-local-explicit')
        del rows[BASE+7]
        self.assertEqual(result(s, rows, words+[(DATA+1, D)], anchors)[0], 'other-address-word')
        self.assertEqual(result(s, rows, words, {s.end+4: {STOP}})[0], 'not-adjacent-distinct-table')
        s.cases = (A, D, STOP+7)
        self.assertEqual(result(s, rows, words, anchors)[0], 'target-outside-cut')

    def test_transitive_contact_including_private_resume(self):
        # Disconnected entry, but a stopped exterior label can name an interior CALL.
        for origin, blocked in [(BASE, False), (CMP-6, True), (CMP-1, True), (A, True)]:
            s, rows, words, anchors = fixture()
            rows[CMP-6] = 5, b'CALL', b'call', 0x5ad000
            rows[CMP-1] = 1, b'MOV', b'native', 0
            incoming = {BASE: {(BASE-10, origin, 'orphan-target')}}
            v['isolate']([s], {BASE: rows}, incoming, {BASE: words}, anchors,
                         Intervals([(BASE, STOP+7, BASE)]))
            self.assertEqual('denied-ingress-contact' in s.veto, blocked)

    def test_root_word_is_not_a_template_operand(self):
        s, rows, words, anchors = fixture()
        rows[CMP-1] = 1, b'MOV', b'native', 0
        words.append((DATA+12, CMP-1))
        v['isolate']([s], {BASE: rows}, defaultdict(set), {BASE: words}, anchors,
                     Intervals([(BASE, STOP+7, BASE)]))
        self.assertEqual(s.veto, {'address-word-contact'})


class Publication(unittest.TestCase):
    def test_canonical_subset(self):
        s = fixture()[0]
        header, line = v['HEADER'], s.row()
        selected = {PC: line}
        self.assertEqual(v['subset']((header+line).encode(), selected), {PC})
        s.cases = (D, D, A)
        for bad in [header, header+line+line, header+line.rstrip(), header+s.row(), header+line.upper()]:
            with self.assertRaises(ValueError):
                v['subset'](bad.encode(), selected)

    def test_default_denial_unchanged(self):
        first = f'{PC:#x}\t7\t4\t{BASE:#x}\tJMP'.encode()
        second = f'{STOP:#x}\t7\t4\t{BASE:#x}\tJMP'.encode()
        held, admitted = b'\tstop\t\tindirect-or-local-branch\n', b'\tswitch\t\t\n'
        approved = (v['HEADER'] + fixture()[0].row()).encode()
        with tempfile.TemporaryDirectory(dir=Path(__file__).parent) as tmp:
            path = Path(tmp)
            (path/'switches.tsv').write_bytes(approved)
            files = {}
            for name in ('gaps.tsv', 'unlisted.bin'):
                (path/name).write_bytes(b'invented')
                files[name] = v['sha256'](b'invented').hexdigest()
            def check(left, right):
                (path/'sites.tsv').write_bytes(first+left+second+right)
                v['postflight'](path, first+held+second+held, approved, {PC}, files)
            check(admitted, held)
            for bad in [(admitted, admitted), (held, held), (b'\tswitch\t0x1\t\n', held)]:
                with self.assertRaises(ValueError):
                    check(*bad)


if __name__ == '__main__':
    unittest.main()
