"""Synthetic mutation cases for audit_markers.py. No guest-derived input; everything is built in a temp directory."""
import contextlib
import gzip
import hashlib
import importlib.util
import io
import json
import tempfile
import unittest
from pathlib import Path

spec = importlib.util.spec_from_file_location('audit_markers', Path(__file__).with_name('audit_markers.py'))
audit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(audit)

# A: split body straddling a band edge, entry not lowest. B sits inside A's gap. C has an op-free row. D is refused.
FUNCTIONS = {0x1fffa: [(0x1fff0, 0x1fff4), (0x1fffa, 0x20006)], 0x1fff4: [(0x1fff4, 0x1fff9)],
             0x20010: [(0x20010, 0x20016)], 0x20020: [(0x20020, 0x20024)]}
ROWS = [(0x1fff0, 4, 1), (0x1fff4, 2, 3), (0x1fff6, 3, 1), (0x1fffa, 5, 2), (0x1ffff, 3, 2), (0x20002, 4, 1),
        (0x20010, 2, 2), (0x20012, 1, 0), (0x20013, 3, 1), (0x20020, 4, 5)]
OPS = {va: ops for va, _, ops in ROWS}
A, B, C, D = FUNCTIONS
SHARDS = {'s0.cpp': (A, B), 's1.cpp': (C,)}


def owned(entry):
    return [va for va, _, _ in ROWS if any(a <= va < b for a, b in FUNCTIONS[entry])]


def block(entry):
    lines = [f'void f_{entry:x}(State& s) {{', "    char q = '}'; int k = 1'000; const char* t = \"{ guest 0x1fff0\";"]
    for va in owned(entry):
        lines += [f'    // guest 0x{va:x}', '    s.step();' if OPS[va] else '']
    return lines + ['}', '']


class Case:
    def __init__(self, root):
        self.root = root
        self.rows = []
        for shard, entries in SHARDS.items():
            for entry in entries:
                self.rows.append([f'{entry:08x}', 'emitted', '', str(len(owned(entry))),
                                  str(sum(OPS[v] for v in owned(entry))), shard])
        self.rows.append([f'{D:08x}', 'refused', 'unsupported_op', '1', '5', ''])
        self.header = list(audit.COLUMNS)
        self.text = {name: '#include "x.hpp"\nnamespace n {\n' + '\n'.join(sum(map(block, entries), [])) + '} // namespace n\n'
                     for name, entries in SHARDS.items()}
        self.listing = [list(r) for r in ROWS]
        self.edit_listing = None
        self.extra = []

    def swap(self, name, old, new, count=1):
        if self.text[name].count(old) < 1:
            raise AssertionError(f'mutation has no target: {old!r}')
        self.text[name] = self.text[name].replace(old, new, count)

    def run(self):
        shards = self.root / 'shards'
        listing = self.root / 'listing'
        shards.mkdir()
        listing.mkdir()
        for name, text in self.text.items():
            (shards / name).write_bytes(text if isinstance(text, bytes) else text.encode())
        regions = self.root / 'regions.tsv'
        regions.write_bytes(''.join('\t'.join(r) + '\n' for r in [self.header, *self.rows]).encode())
        functions = self.root / 'functions.tsv'
        functions.write_bytes(('entry_va\tbody_byte_count\tinclusive_ranges\n' + ''.join(
            f'{e:08x}\t{sum(b - a for a, b in p)}\t' + ';'.join(f'{a:08x}-{b - 1:08x}' for a, b in p) + '\n'
            for e, p in FUNCTIONS.items())).encode())
        blob, table, hashes = b'', 'band_va\tfile_offset\tcompressed_bytes\tinstructions\tops\n', {}
        for base in (0x10000, 0x20000):
            part = [r for r in self.listing if r[0] // 65536 * 65536 == base]
            data = gzip.compress(b''.join(json.dumps([v, n, 'X', [['COPY', None, []]] * k]).encode() + b'\n'
                                          for v, n, k in part), mtime=0)
            table += f'{base:#010x}\t{len(blob)}\t{len(data)}\t{len(part)}\t{sum(r[2] for r in part)}\n'
            hashes[f'{base:#010x}'] = hashlib.sha256(data).hexdigest()
            blob += data
        files = {audit.LISTING: blob, audit.LISTING + '.tsv': table.encode()}
        index = {'bands': hashes, 'artifacts': {n: hashlib.sha256(d).hexdigest() for n, d in files.items()}}
        if self.edit_listing:
            self.edit_listing(files)
        for name, data in files.items():
            (listing / name).write_bytes(data)
        (listing / 'index.json').write_text(json.dumps(index))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = audit.main([str(regions), str(shards), '--functions', str(functions), '--listing', str(listing),
                               '--emitted', 'emitted', '--omitted', 'refused', *self.extra])
        return code, json.loads(out.getvalue())


class Audit(unittest.TestCase):
    def check(self, mutate, code, **kinds):
        with tempfile.TemporaryDirectory() as root:
            case = Case(Path(root))
            mutate(case)
            got, report = case.run()
        self.assertEqual((got, report.get('finding_counts')), (code, kinds if code < 2 else None), report)
        return report

    def test_complete(self):
        report = self.check(lambda c: None, 0)
        self.assertEqual(report['accounting'], {
            'claimed_instructions': 9, 'reference_instructions': 9, 'markers': 9, 'distinct_markers': 9,
            'missing_markers': 0, 'claimed_ops': 13, 'reference_ops': 13})
        self.assertEqual((report['regions']['emitted'], report['regions']['fully_marked']), (3, 3))
        self.assertEqual(report['not_enforced']['omitted_rows_counts_unchecked'], 1)

    def test_crlf_and_entry_first_order_are_accepted(self):
        def change(c):
            c.text['s1.cpp'] = c.text['s1.cpp'].replace('\n', '\r\n')
            first = '    // guest 0x1fff0\n    s.step();\n'
            c.swap('s0.cpp', first, '')
            c.swap('s0.cpp', '    // guest 0x20002\n    s.step();\n', '    // guest 0x20002\n    s.step();\n' + first)
        report = self.check(change, 0)
        self.assertEqual(report['not_enforced']['descending_markers'], 1)

    # Markers
    def test_dropped_marker(self):
        report = self.check(lambda c: c.swap('s0.cpp', '    // guest 0x1ffff\n', ''), 1, missing_markers=1)
        self.assertEqual(report['findings']['missing_markers'][0], {'entry_va': '0x1fffa', 'first_va': '0x1ffff', 'detail': '1 of 4'})

    def test_every_single_marker_is_load_bearing(self):
        for shard, entries in SHARDS.items():
            for va in sum(map(owned, entries), []):
                with self.subTest(va=hex(va)):
                    self.check(lambda c: c.swap(shard, f'    // guest {va:#x}\n', ''), 1, missing_markers=1)

    def test_duplicate_that_preserves_the_marker_count(self):
        self.check(lambda c: c.swap('s1.cpp', '0x20013', '0x20010'), 1, duplicate_marker=1, missing_markers=1)

    def test_duplicate_in_another_shard(self):
        self.check(lambda c: c.swap('s1.cpp', '    // guest 0x20010', '    // guest 0x1fff0\n    // guest 0x20010'), 1,
                   duplicate_marker=1)

    def test_region_moved_to_the_wrong_shard(self):
        def change(c):
            c.rows[1][5] = 's1.cpp'
        self.check(change, 1, wrong_shard=2)

    def test_unknown_markers_are_classified(self):
        for va, kind in ((0x20011, 'mid_instruction_marker'), (0x1fff9, 'unowned_marker'), (0x20020, 'marker_for_unemitted_region'),
                         (0xffffffff, 'unowned_marker')):
            with self.subTest(kind=kind, va=va):
                self.check(lambda c: c.swap('s1.cpp', '    // guest 0x20010', f'    // guest {va:#x}\n    // guest 0x20010'),
                           1, **{kind: 1})

    def test_noncanonical_markers_never_count(self):
        for text in ('// guest 0x00020013', '// guest 0x2001A', '// guest 20013', '//guest 0x20013', '// guest 0x20013 again',
                     '// Guest 0x20013', '; // guest 0x20013', '// guest 0X20013', '// guest 0x120020013'):
            with self.subTest(text=text):
                self.check(lambda c: c.swap('s1.cpp', '// guest 0x20013', text), 1, malformed_marker=1, missing_markers=1)

    def test_dead_text_never_counts(self):
        line = '    // guest 0x20013\n    s.step();\n'
        for text, kinds in ((f'/*\n{line}*/\n', {'dead_marker': 1, 'missing_markers': 1}),
                            (f'auto r = R"x(\n{line})x";\n', {'dead_marker': 1, 'missing_markers': 1}),
                            (f'// note \\\n{line}', {'malformed_marker': 1, 'missing_markers': 1}),
                            (f'#if 0\n{line}#endif\n', {'conditional_marker': 1})):
            with self.subTest(text=text[:8]):
                self.check(lambda c: c.swap('s1.cpp', line, text), 1, **kinds)

    def test_marker_outside_any_body(self):
        def change(c):
            c.swap('s1.cpp', '    // guest 0x20013\n', '')
            c.text['s1.cpp'] += '// guest 0x20013\n'
        self.check(change, 1, marker_outside_body=1)

    def test_marker_without_statement(self):
        def change(c):
            c.swap('s1.cpp', '    // guest 0x20010\n    s.step();\n', '    // guest 0x20010\n    L_20010:\n')
        self.assertEqual(self.check(change, 0)['not_enforced']['markers_without_statement'], 1)

        def strict(c):
            change(c)
            c.extra = ['--require-statement']
        self.check(strict, 1, marker_without_statement=1)     # the op-free row at 0x20012 stays legal

    # Truncation
    def test_every_proper_prefix_of_a_shard_fails(self):
        with tempfile.TemporaryDirectory() as root:
            text = Case(Path(root)).text['s1.cpp']
        for size in range(len(text)):
            with self.subTest(size=size), tempfile.TemporaryDirectory() as root:
                case = Case(Path(root))
                case.text['s1.cpp'] = text[:size]
                self.assertEqual(case.run()[0], 1)

    def test_cut_after_the_last_marker(self):
        def change(c):
            c.text['s1.cpp'] = c.text['s1.cpp'].split('0x20013\n')[0] + '0x20013\n'
        self.check(change, 1, truncated_shard=1)

    def test_empty_missing_and_binary_shards(self):
        def empty(c):
            c.text['s1.cpp'] = ''
        self.check(empty, 1, empty_shard=1, missing_markers=1)
        self.check(lambda c: c.text.pop('s1.cpp'), 1, missing_shard=1, missing_markers=1)

        def binary(c):
            c.text['s1.cpp'] = b'\xff' + c.text['s1.cpp'].encode()
        self.check(binary, 1, undecodable_shard=1, missing_markers=1)

    def test_shard_and_its_manifest_rows_both_lost(self):
        def change(c):
            c.text.pop('s1.cpp')
            del c.rows[2]
        self.check(change, 1, missing_region=1)

        def subset(c):
            change(c)
            c.extra = ['--subset', '--expect-emitted', '3', '--expect-instructions', '9']
        self.check(subset, 1, expectation_mismatch=2)

    def test_stale_shard(self):
        def change(c):
            c.text['old.cpp'] = c.text['s1.cpp']
        self.check(change, 1, unlisted_shard_with_markers=1, duplicate_marker=3)

    # Manifest
    def test_manifest_rows(self):
        def field(row, column, value):
            def change(c):
                c.rows[row][column] = value
            return change
        for name, change, kinds in (
                ('duplicate', lambda c: c.rows.append(['0x20010', *c.rows[2][1:]]), {'duplicate_region': 1}),
                ('unknown entry', lambda c: c.rows.append(['20012', *c.rows[2][1:]]), {'unknown_region': 1}),
                ('missing', lambda c: c.rows.pop(3), {'missing_region': 1}),
                ('short row', lambda c: c.rows[3].pop(), {'malformed_row': 1, 'missing_region': 1}),
                ('bad va', field(3, 0, 'main'), {'malformed_row': 1, 'missing_region': 1}),
                ('unknown status', field(3, 1, 'Emitted'), {'unknown_status': 1}),
                ('refused silently', field(3, 2, '-'), {'omitted_without_reason': 1}),
                ('refused with shard', field(3, 5, 's1.cpp'), {'omitted_with_shard': 1}),
                ('instructions', field(2, 3, '2'), {'count_mismatch': 1}),
                ('ops', field(2, 4, '4'), {'count_mismatch': 1}),
                ('blank count', field(2, 3, ''), {'malformed_count': 1}),
                ('padded count', field(2, 3, '03'), {'malformed_count': 1}),
                ('no shard', field(2, 5, ''), {'emitted_without_shard': 1, 'unlisted_shard_with_markers': 1, 'wrong_shard': 3}),
                ('escape', field(2, 5, '../s1.cpp'), {'unsafe_shard_name': 1, 'unlisted_shard_with_markers': 1, 'wrong_shard': 3}),
                ('case', field(2, 5, 'S1.cpp'), {'missing_shard': 1, 'unlisted_shard_with_markers': 1, 'wrong_shard': 3})):
            with self.subTest(name):
                self.check(change, 1, **kinds)

    def test_compensating_counts_still_fail(self):
        def change(c):
            c.rows[0][3], c.rows[2][3] = '3', '4'
        report = self.check(change, 1, count_mismatch=2)
        self.assertEqual(report['accounting']['claimed_instructions'], report['accounting']['reference_instructions'])

    def test_omitted_counts_only_on_request(self):
        def change(c):
            c.rows[3][3] = '9'
        self.check(change, 0)

        def strict(c):
            change(c)
            c.extra = ['--check-omitted']
        self.check(strict, 1, omitted_count_mismatch=1)

    def test_nothing_emitted_is_not_a_pass(self):
        def change(c):
            c.rows = [[r[0], 'refused', 'later', '', '', ''] for r in c.rows]
            c.text = {}
        self.check(change, 1, nothing_emitted=1)

    # Reference
    def test_reference_hole_is_not_coverage(self):
        def change(c):
            c.listing = [r for r in c.listing if r[0] != 0x1ffff]
            c.rows[0][3:5] = ['3', '4']
            c.swap('s0.cpp', '    // guest 0x1ffff\n', '')
        self.check(change, 1, incomplete_reference=1)

    def test_modified_listing_or_header_is_unusable(self):
        def corrupt(files):
            files[audit.LISTING] = files[audit.LISTING][:-1] + b'\1'

        def change(c):
            c.edit_listing = corrupt
        self.check(change, 2)
        self.check(lambda c: c.header.__setitem__(1, 'reason'), 2)


if __name__ == '__main__':
    unittest.main()
