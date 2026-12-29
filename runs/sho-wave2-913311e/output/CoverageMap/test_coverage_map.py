"""Synthetic checks. No game bytes. Run: python -I -B test_coverage_map.py"""
import gzip
import json
import random
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coverage_map as cm

BASE, TEXT, RDATA = 0x400000, 0x401000, 0x402000


def make_image(code, rdata=b''):
    code, rdata = bytes(code), bytes(rdata).ljust(0x200, b'\0')
    raw = bytearray(0x400)
    raw[:2] = b'MZ'
    struct.pack_into('<I', raw, 0x3c, 0x80)
    raw[0x80:0x84] = b'PE\0\0'
    struct.pack_into('<HH12xH', raw, 0x84, 0x14c, 2, 0xe0)
    struct.pack_into('<H', raw, 0x98, 0x10b)
    struct.pack_into('<I', raw, 0x98 + 28, BASE)
    for i, (name, rva, size, at) in enumerate(((b'.text', 0x1000, len(code), 0x400),
                                                (b'.rdata', 0x2000, len(rdata), 0x1400))):
        head = 0x98 + 0xe0 + 40 * i
        raw[head:head + 8] = name.ljust(8, b'\0')
        struct.pack_into('<4I', raw, head + 8, size, 0x1000 + rva - 0x1000, size, at)
    return cm.Image(bytes(raw + code.ljust(0x1000, b'\0') + rdata))


def seed(size=None, redirect=None):
    return {'size': size, 'sources': ['t'], 'redirect': redirect}


def rel(at, target):
    return struct.pack('<i', target - at - 5)


def run(code, w0=None, seeds=None, rdata=b''):
    return cm.combine(make_image(code, rdata), w0 or {}, seeds or {})


def label_at(painter, va):
    return cm.LABELS[painter.labels[va - painter.lo]]


class Accounting(unittest.TestCase):
    def test_split_body_does_not_claim_its_hole(self):
        code = b'\x90' * 4 + b'\x33\xc0\x40' + b'\x90' * 4 + b'\xc3'
        w0 = {TEXT: ('F', False, [(TEXT, TEXT + 4), (TEXT + 7, TEXT + 12)])}
        _, out, _ = run(code, w0)
        self.assertEqual(out['bytes_by_label']['w0_body'], 9)
        self.assertEqual(out['bytes_by_label']['residual'], 3)

    def test_overlapping_w0_is_refused(self):
        w0 = {TEXT: ('A', False, [(TEXT, TEXT + 4)]), TEXT + 3: ('B', False, [(TEXT + 3, TEXT + 6)])}
        with self.assertRaises(cm.CoverageError):
            run(b'\x90' * 8, w0)

    def test_union_matches_set_arithmetic(self):
        rng = random.Random(1)
        image = make_image(b'\x90' * 600)
        for _ in range(200):
            painter, first, second = cm.Painter(image), set(), set()
            for label, dest in (('w0_body', first), ('w1_span', second)):
                for _ in range(rng.randrange(1, 9)):
                    lo = TEXT + rng.randrange(599)
                    hi = min(TEXT + 600, lo + rng.randrange(1, 90))
                    new = set(range(lo, hi)) - first - second
                    self.assertEqual(painter.paint(lo, hi, label), hi - lo - len(new))
                    dest |= new
            got = {'w0_body': 0, 'w1_span': 0, 'residual': 0}
            at = TEXT
            for lo, hi, label in painter.runs():
                self.assertEqual(lo, at)
                at, got[label] = hi, got[label] + hi - lo
            self.assertEqual(at, TEXT + 600)
            self.assertEqual(got, {'w0_body': len(first), 'w1_span': len(second),
                                   'residual': 600 - len(first) - len(second)})


class Seeds(unittest.TestCase):
    def status(self, code, seeds, w0=None):
        painter, out, _ = run(code, w0, seeds)
        return out['entries']['w1_status'], out['bytes_by_label']['w1_span'], out

    def test_straight_body_is_proven(self):
        self.assertEqual(self.status(b'\x33\xc0\xc3\xcc', {TEXT: seed(3)})[:2], ({'span_proven': 1}, 3))

    def test_size_of_a_jump_out_body_is_not_a_range(self):
        # 5-byte JMP plus a 3-byte far tail: size 8, but the 3 bytes after the JMP are not in it.
        code = b'\xe9' + rel(TEXT, TEXT + 0x20) + b'\xcc' * 27 + b'\x33\xc0\xc3'
        self.assertEqual(self.status(code, {TEXT: seed(8)})[:2], ({'extent_unproven': 1}, 0))

    def test_unreached_or_open_ended_span_is_unproven(self):
        for code, size in ((b'\xc3\x33\xc0\xc3', 4), (b'\x33\xc0\x40\xc3', 3), (b'\x33\xc0\xcc\xc3', 4)):
            self.assertEqual(self.status(code, {TEXT: seed(size)})[0], {'extent_unproven': 1})

    def test_known_entry_keeps_w0_ranges(self):
        w0 = {TEXT: ('F', False, [(TEXT, TEXT + 1)])}
        status, added, _ = self.status(b'\xc3\x33\xc0\xc3', {TEXT: seed(4)}, w0)
        self.assertEqual((status, added), ({'w0_size_conflict': 1}, 0))

    def test_redirect_must_match_its_jump(self):
        code = b'\xe9' + rel(TEXT, TEXT + 8) + b'\xcc' * 3 + b'\xc3'
        _, _, out = self.status(code, {TEXT: seed(5, TEXT + 8), TEXT + 8: seed(1)})
        self.assertEqual(out['entries']['union'], 2)
        self.assertEqual(out['entries']['union_without_aliases'], 1)
        with self.assertRaises(cm.CoverageError):
            run(code, seeds={TEXT: seed(5, TEXT + 7)})


class ExceptionTiers(unittest.TestCase):
    def build(self):
        # body, unwind funclet, catch funclet, name-only funclet, then the handler stub
        code = bytearray(b'\xc3' * 4)
        code += b'\xb8' + struct.pack('<I', RDATA) + b'\xe9' + struct.pack('<i', -14)
        rdata = struct.pack('<5I', 0x19930522, 1, RDATA + 0x20, 1, RDATA + 0x40).ljust(0x20, b'\0')
        rdata += struct.pack('<iI', -1, TEXT + 1).ljust(0x20, b'\0')
        rdata += struct.pack('<4iI', 0, 0, 1, 1, RDATA + 0x60).ljust(0x20, b'\0')
        rdata += struct.pack('<IIiI', 0, 0, 0, TEXT + 2)
        names = ('FUN', 'Unwind@1', 'Catch@2', 'Unwind@3')
        w0 = {TEXT + i: (n, False, [(TEXT + i, TEXT + i + 1)]) for i, n in enumerate(names)}
        return code, w0, rdata

    def test_only_listed_unwind_code_and_stub_are_excluded(self):
        code, w0, rdata = self.build()
        painter, out, _ = run(code, w0, rdata=rdata)
        self.assertEqual([label_at(painter, TEXT + i) for i in range(5)],
                         ['w0_body', 'w0_unwind', 'w0_catch', 'w0_eh_name_only', 'eh_stub'])
        tiers = out['tiers']
        self.assertEqual(tiers['T1_minus_padding_and_tables'], 14)
        self.assertEqual(tiers['T2_minus_compiler_exception_code'], 3)
        self.assertEqual(tiers['T2_known_extent'], 2)

    def test_wrong_magic_excludes_nothing(self):
        code, w0, rdata = self.build()
        _, out, _ = run(code, w0, rdata=b'\x23' + rdata[1:])
        self.assertEqual(out['exception_data']['handler_stubs'], 0)
        self.assertEqual(out['bytes_by_label']['w0_unwind'], 0)

    def test_bad_unwind_state_is_refused(self):
        code, w0, rdata = self.build()
        rdata = rdata[:0x20] + struct.pack('<i', 5) + rdata[0x24:]
        with self.assertRaises(cm.CoverageError):
            run(code, w0, rdata=rdata)


class Gaps(unittest.TestCase):
    def test_code_after_a_cut_call(self):
        # call X | add esp,4; ret | X: ret
        code = b'\xe8' + rel(TEXT, TEXT + 9) + b'\x83\xc4\x04\xc3' + b'\xc3'
        w0 = {TEXT: ('F', False, [(TEXT, TEXT + 5)]), TEXT + 9: ('operator_delete', True, [(TEXT + 9, TEXT + 10)])}
        _, out, tables = run(code, w0)
        self.assertEqual(out['bytes_by_label']['cont_body'], 4)
        self.assertEqual(tables['cut_ranges'][0][-2:], (4, 4))

    def test_throw_ends_the_continuation(self):
        code = b'\xe8' + rel(TEXT, TEXT + 13) + b'\x83\xc4\x04' + b'\xe8' + rel(TEXT + 8, TEXT + 14) + b'\xc3\xc3'
        for name, reached in (('_CxxThrowException', 8), ('other', 0)):
            w0 = {TEXT: ('F', False, [(TEXT, TEXT + 5)]),
                  TEXT + 13: ('operator_delete', True, [(TEXT + 13, TEXT + 14)]),
                  TEXT + 14: (name, True, [(TEXT + 14, TEXT + 15)])}
            self.assertEqual(run(code, w0)[2]['cut_ranges'][0][-1], reached)

    def test_continuation_may_fall_into_a_fragment_but_not_an_entry(self):
        # call X | add esp,4 | xor eax,eax; ret | X: ret
        code = b'\xe8' + rel(TEXT, TEXT + 11) + b'\x83\xc4\x04' + b'\x33\xc0\xc3' + b'\xc3'
        x = ('operator_delete', True, [(TEXT + 11, TEXT + 12)])
        split = {TEXT: ('F', False, [(TEXT, TEXT + 5), (TEXT + 8, TEXT + 11)]), TEXT + 11: x}
        apart = {TEXT: ('F', False, [(TEXT, TEXT + 5)]), TEXT + 8: ('G', False, [(TEXT + 8, TEXT + 11)]), TEXT + 11: x}
        self.assertEqual(run(code, split)[1]['bytes_by_label']['cont_body'], 3)
        self.assertEqual(run(code, apart)[1]['bytes_by_label']['after_call'], 3)

    def test_fillers(self):
        for data in (b'\x90', b'\x8d\x49\0', b'\xeb\x03\x8d\x49\0', b'\xeb\x06\x8d\x9b\0\0\0\0'):
            self.assertTrue(cm.is_filler(data), data.hex())
        for data in (b'\x8d\x49\x04', b'\xeb\x02\x8d\x49\0', b'\x90\x33\xc9', b'\x90' * 16):
            self.assertFalse(cm.is_filler(data), data.hex())

    def test_switch_tables(self):
        # movzx eax,[eax+sel]; jmp [eax*4+tab]; ret; pad | tab: 2 dwords | sel: 0,1 | CC
        tab, sel = TEXT + 16, TEXT + 24
        code = (b'\x0f\xb6\x80' + struct.pack('<I', sel) + b'\xff\x24\x85' + struct.pack('<I', tab)
                + b'\xc3\x90' + struct.pack('<2I', TEXT + 14, TEXT + 14) + b'\0\1\xcc\xcc')
        w0 = {TEXT: ('F', False, [(TEXT, TEXT + 15)])}
        _, out, _ = run(code, w0)
        self.assertEqual([out['bytes_by_label'][n] for n in ('jump_table', 'index_table', 'npad', 'pad_cc', 'residual')],
                         [8, 2, 1, 2, 0])


class Files(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name)

    def w0(self, *rows):
        path = self.dir / 'w0.tsv'
        path.write_text('entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n' + ''.join(rows))
        return cm.load_w0(path)

    def test_inclusive_ranges_become_half_open(self):
        got = self.w0('00401000\tF\t0\tDEFAULT\t3\t00401000-00401001;00401004-00401004\n')
        self.assertEqual(got[TEXT][2], [(TEXT, TEXT + 2), (TEXT + 4, TEXT + 5)])

    def test_bad_w0_rows(self):
        good = '00401000\tF\t0\tD\t2\t00401000-00401001\n'
        for rows in (('00401000\tF\t0\tD\t3\t00401000-00401001\n',), (good, good),
                     ('00401000\tF\t0\tD\t2\t00401002-00401003\n',), ('00401000\tF\t0\tD\t0\t00401001-00401000\n',)):
            with self.assertRaises(cm.CoverageError):
                self.w0(*rows)

    def test_seed_reports_must_agree(self):
        def report(name, size, sha='x'):
            (self.dir / name).write_text(json.dumps({'input': sha, 'results': [
                {'address': '0x401000', 'target': '0x401000', 'body_size': size, 'error': None}]}))
        report('mcp-a.json', 4)
        report('mcp-b.json', 4)
        self.assertEqual(cm.load_w1(self.dir, 'x')[0][TEXT]['sources'], ['mcp-a', 'mcp-b'])
        with self.assertRaises(cm.CoverageError):
            cm.load_w1(self.dir, 'y')
        report('mcp-b.json', 5)
        with self.assertRaises(cm.CoverageError):
            cm.load_w1(self.dir, 'x')

    def scan(self, *rows):
        path = self.dir / 'x.jsonl.gz'
        path.write_bytes(gzip.compress(b''.join(json.dumps(r, separators=(',', ':')).encode() + b'\n' for r in rows)))
        painter = cm.Painter(make_image(b'\x90' * 16))
        painter.paint(TEXT, TEXT + 4, 'w0_body')
        return cm.scan_listing(path, painter)

    def test_listing_counts_bytes_and_crossings(self):
        got = self.scan([TEXT, 3, 'A', []], [TEXT + 3, 2, 'B', []], [TEXT + 9, 1, 'C', []])
        self.assertEqual({k: v for k, v in got['bytes_by_label'].items() if v}, {'w0_body': 4, 'residual': 2})
        self.assertEqual({k: v for k, v in got['unlisted_bytes_by_label'].items() if v}, {'residual': 10})
        self.assertEqual((got['instructions'], got['instructions_crossing_labels']), (3, 1))

    def test_saved_intervals_restore_the_labels(self):
        painter = cm.Painter(make_image(b'\x90' * 16))
        painter.paint(TEXT + 2, TEXT + 5, 'w1_span')
        path = self.dir / 'intervals.tsv'
        rows = [(f'{lo:#x}', f'{hi:#x}', hi - lo, label) for lo, hi, label in painter.runs()]
        header = ('lo', 'hi_exclusive', 'bytes', 'label')
        cm.write_tsv(path, header, rows)
        got = cm.ListingCount.from_intervals(path)
        self.assertEqual((got.lo, got.labels), (TEXT, painter.labels))
        cm.write_tsv(path, header, rows[:1] + rows[2:])
        with self.assertRaises(cm.CoverageError):
            cm.ListingCount.from_intervals(path)

    def test_listing_refusals(self):
        for rows in (([TEXT, 3, 'A', []], [TEXT + 2, 1, 'B', []]), ([TEXT + 4, 1, 'A', []], [TEXT, 1, 'B', []]),
                     ([TEXT, 0, 'A', []],), ([TEXT + 15, 2, 'A', []],), ({'va': 1},)):
            with self.assertRaises(cm.CoverageError):
                self.scan(*rows)


if __name__ == '__main__':
    unittest.main()
