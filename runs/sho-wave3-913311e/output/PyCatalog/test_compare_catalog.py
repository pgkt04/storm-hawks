"""Synthetic PyBuild bundle controls. No Python 2, source compilation or VM. No game bodies."""
import argparse
import copy
import json
import os
from pathlib import Path
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare_catalog as tool


def u32(n):
    return struct.pack('<I', n)


def string(v, intern=False):
    return (b't' if intern else b's') + u32(len(v)) + v


def seq(*items):
    return b'(' + u32(len(items)) + b''.join(items)


def code(name, label, constants, *, line=1, intern=False):
    # Compiler-shaped data, constructed directly, NEVER submitted to a VM.
    return (b'c' + struct.pack('<iiii', 0, 0, 1, 0) + string(b'd\0\0S') + seq(*constants) +
            seq() * 4 + string(label) + string(name, intern) + u32(line) + string(b''))


def artifact(value=17, *, mtime=123456, nested_label=b'/demo/Leaf.py', line=4, intern=False):
    inner = code(b'unit', nested_label, [b'i' + u32(value)], line=line, intern=intern)
    return tool.MAGIC + u32(mtime) + code(b'<module>', b'/demo/Leaf.py', [seq(inner)])


def put(root, rel, raw):
    p = root / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_bytes(raw)
    return p


def wire(doc):
    return (json.dumps(doc, sort_keys=True) + '\n').encode('ascii')


class BundleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory(dir=SCRATCH)
        cls.addClassCleanup(cls.tmp.cleanup)
        cls.repo = Path(cls.tmp.name) / 'repository'
        lib = 'tools/py25/pyc_compare.py'
        source = tool.read_file(REPO, lib, 64 << 10)
        if tool.sha(source) != tool.DECODER:
            raise ValueError('test requires the approved repository pair decoder')
        put(cls.repo, lib, source)

    def setUp(self):
        temp = tempfile.TemporaryDirectory(dir=self.tmp.name)
        self.addCleanup(temp.cleanup)
        self.base = Path(temp.name)
        self.bundle = self.base / 'bundle'
        self.name = 'demo/Leaf'
        self.key = 'demo/keys'
        raw, orig = b'pass\r\n# fixture', artifact()
        self.normalized = tool.sha(b'pass\n# fixture\n')
        self.selected = {}
        rows = []
        for mod in (self.name, self.key):
            src, target = 'sources/' + mod + '.py.txt', 'targets/' + mod + '.pyc.bin'
            req = {'module': mod, 'sha256': tool.sha(raw), 'mtime': 123456, 'source': '../' + src,
                   'co_filename': '/' + mod + '.py'}
            c = tool.Candidate(mod, src, target, req, tool.sha(orig), len(orig), 'synthetic')
            self.selected[mod] = c
            produced = orig if mod == self.name else b'restricted synthetic sentinel; not a compiled object'
            if mod == self.name:  # The excluded candidate deliberately has NO source or target file.
                put(self.repo, src, raw)
                put(self.repo, target, orig)
            put(self.bundle, c.artifact, produced)
            rows.append({**req, 'status': 'compiled', 'output': c.artifact, 'output_sha256': tool.sha(produced),
                         'code_objects': 2, 'compiled_text_sha256': self.normalized})
        self.trust = {'schema': 1, 'machine': '0x14c', 'provenance': 'synthetic control only',
                      'home': 'declared compiler location (never opened)',
                      'exe': 'python.exe', 'python_dll': ['python25.dll'],
                      'files': {'python.exe': [1, '2' * 64], 'python25.dll': [1, '3' * 64]}}
        trusted_bytes = wire(self.trust)
        self.trust_file = put(self.base, 'trust.json', trusted_bytes)
        self.trust_pin = tool.sha(trusted_bytes)
        self.doc = {'schema': 1, 'machine': self.trust['machine'], 'provenance': self.trust['provenance'],
                    'probe': {**tool.PROBE, 'version': '2.5.4'}, 'worker_sha256': next(iter(tool.WORKERS)),
                    'request_sha256': tool.REQUEST, 'trust_sha256': self.trust_pin, 'modules': rows,
                    'bytecode_equivalence': 'NOT_TESTED'}

    def run_bundle(self, *, doc=None, raw=None, report_pin=None, trust_pin=None):
        if raw is None:
            raw = wire(self.doc if doc is None else doc)
        put(self.bundle, 'report.json', raw)
        return tool.check_candidates(self.repo, self.selected, self.bundle, report_pin or tool.sha(raw),
                                     self.trust_file, trust_pin or self.trust_pin)

    def one(self, expected_exit, expected_status):
        result, exit_code = self.run_bundle()
        self.assertEqual(exit_code, expected_exit, result.get('bundle_error') or result['status_counts'])
        row = next(r for r in result['rows'] if r['module'] == self.name)
        self.assertEqual(row['status'], expected_status, row)
        return row

    def set_output(self, raw):
        put(self.bundle, self.selected[self.name].artifact, raw)
        self.doc['modules'][0]['output_sha256'] = tool.sha(raw)

    def refused(self, message, **kwargs):
        result, ec = self.run_bundle(**kwargs)
        self.assertEqual(ec, 2)
        self.assertIn(message, result['bundle_error'])
        self.assertEqual(result['structural_comparisons'], 0)
        self.assertEqual(result['status_counts'], {'BUNDLE_REJECTED': 2})

    def test_exact_and_exclusion(self):
        result, ec = self.run_bundle()
        self.assertEqual((ec, result['structural_comparisons'], result['input_pairs_rehashed']), (0, 1, 1))
        self.assertEqual(result['status_counts'], {'EXCLUDED_BODY_NOT_READ': 1, 'IDENTICAL': 1})
        a, b = result['rows']
        self.assertEqual(a['artifact_code_objects'], 2)
        self.assertEqual(a['normalized_text_sha256'], self.normalized)
        self.assertNotEqual(a['source_sha256'], a['normalized_text_sha256'])
        self.assertEqual(b['comparison'], 'NOT_TESTED')
        self.assertNotIn('artifact_sha256', b)

    def test_byte_identical_without_report_is_not_comparison(self):
        result, ec = tool.check_candidates(self.repo, self.selected)
        self.assertEqual((ec, result['structural_comparisons'], result['status_counts']),
                         (1, 0, {'NO_BUILD_OUTPUT': 2}))

    def test_nested_constant_mutation(self):
        self.set_output(artifact(19))
        row = self.one(1, 'CODE_FIELDS_DIFFER')
        self.assertEqual(row['first_delta_paths']['semantic'], ['root.co_consts[0][0].co_consts[0].int'])
        self.assertEqual(row['delta_counts'], {'semantic': 1, 'location': 0, 'header': 0})

    def test_metadata_vs_representation(self):
        self.set_output(artifact(line=15))
        row = self.one(1, 'METADATA_ONLY')
        self.assertEqual(row['first_delta_paths']['location'], ['root.co_consts[0][0].co_firstlineno'])
        self.set_output(artifact(intern=True))
        self.assertEqual(self.one(1, 'REPRESENTATION_ONLY')['delta_counts'], {'semantic': 0, 'location': 0, 'header': 0})

    def test_header_mtime_cannot_pass_as_equivalent(self):
        self.set_output(artifact(mtime=123457))
        row = self.one(2, 'INVALID_EVIDENCE')
        self.assertEqual(row['comparison'], 'METADATA_ONLY')
        self.assertEqual(row['first_delta_paths']['header'], ['header.mtime'])
        self.assertEqual((row['header_mtime'], row['artifact_header_mtime']), (123456, 123457))

    def test_output_nested_label_and_object_count(self):
        self.set_output(artifact(nested_label=b'/demo/other.py'))
        self.doc['modules'][0]['code_objects'] = 1
        row = self.one(2, 'INVALID_EVIDENCE')
        self.assertEqual(row['errors'], ['artifact nested code count differs from build report',
                         'artifact label differs from request: root.co_consts[0][0].co_filename'])

    def test_invalid_framing_and_magic(self):
        original = artifact()
        for raw in (b'', original[:-1], original + b'X', b'nope' + original[4:]):
            with self.subTest(n=len(raw)):
                self.set_output(raw)
                self.assertEqual(self.one(2, 'INVALID_EVIDENCE')['comparison'], 'NOT_TESTED')

    def test_input_output_identity_faults(self):
        r = self.doc['modules'][0]
        for field in ('sha256', 'source', 'co_filename', 'mtime'):
            with self.subTest(field=field):
                d = copy.deepcopy(self.doc)
                d['modules'][0][field] = 123455 if field == 'mtime' else 'wrong'
                self.refused('wrong source, label or timestamp', doc=d)
        r['compiled_text_sha256'] = r['sha256']
        self.assertEqual(self.one(2, 'INVALID_EVIDENCE')['errors'], ['wrong normalized compiler input digest'])
        r['compiled_text_sha256'] = self.normalized
        r['output_sha256'] = 'a' * 64
        self.assertEqual(self.one(2, 'INVALID_EVIDENCE')['errors'], ['artifact bytes differ from reported digest'])
        c = self.selected[self.name]
        put(self.repo, c.source, b'different')
        self.assertEqual(self.one(2, 'INVALID_EVIDENCE')['errors'], ['selected source bytes changed'])
        put(self.repo, c.source, b'pass\r\n# fixture')
        put(self.repo, c.origin, artifact(999))
        self.assertEqual(self.one(2, 'INVALID_EVIDENCE')['errors'], ['original bytes changed'])

    def test_report_and_trust_pins(self):
        self.refused('digest mismatch: report.json', report_pin='f' * 64)
        self.refused('digest mismatch: trust.json', trust_pin='e' * 64)
        for field, value, reason in [('trust_sha256', 'd' * 64, 'wrong compiler trust pin'),
                                     ('request_sha256', 'c' * 64, 'wrong build request'),
                                     ('worker_sha256', 'e' * 64, 'unknown compile worker'),
                                     ('machine', '0x8664', 'compiler identity disagrees'),
                                     ('provenance', 'unrelated', 'compiler identity disagrees'),
                                     ('probe', {**tool.PROBE, 'version': '3.12.9'}, 'wrong CPython build-probe')]:
            with self.subTest(field=field):
                self.refused(reason, doc={**self.doc, field: value})

    def test_duplicate_json_and_module_rows(self):
        self.refused('duplicate JSON key', raw=wire(self.doc).replace(b'"mtime":', b'"mtime": 1, "mtime":', 1))
        for name in (self.name, self.name.upper()):
            with self.subTest(name=name):
                d = copy.deepcopy(self.doc)
                d['modules'].append({**d['modules'][0], 'module': name})
                self.refused('duplicate module', doc=d)

    def test_traversal_duplicate_output_and_extra_entries(self):
        for path in ('../demo/Leaf.pyc.bin', '/demo/Leaf.pyc.bin', 'C:/outside', r'demo\Leaf.pyc.bin',
                     'demo/NUL', self.selected[self.key].artifact):
            with self.subTest(path=path):
                d = copy.deepcopy(self.doc)
                d['modules'][0]['output'] = path
                self.refused('wrong artifact path', doc=d)
        for name in ('../outside', r'demo\Leaf', 'aux', 'demo/../Leaf', '/absolute', 'X:/else'):
            with self.subTest(name=name):
                d = copy.deepcopy(self.doc)
                d['modules'][0]['module'] = name
                self.refused('unsafe path component', doc=d)
        d = copy.deepcopy(self.doc)
        d['modules'][0]['module'] = 'demo/Unknown'
        self.refused('unknown or differently cased', doc=d)
        put(self.bundle, 'extra/ignored.pyc.bin', b'unlisted')
        self.refused('unlisted or noncanonical bundle entry')

    def test_pinned_selection_logic(self):
        # Synthetic overlay: digest alone isn't enough to authorize another source path.
        m = self.name
        base = 'runs/W1/demo/Leaf.py.txt'
        orig = tool.ORIGINAL + m + '.pyc'
        patch = 'reconstructed/candidates/' + m + '.py.txt'
        initial, changed, target = (x * 64 for x in '123')
        candidate = {'sha256': initial, 'path': base}
        pyc = {'path': orig, 'sha256': target, 'size': 100, 'recorded_co_filename': ['/demo/Leaf.py'],
               'header_mtime': 123456, 'magic': tool.MAGIC.hex()}
        selected = {'module': m + '.pyc', 'selected': True, 'role': 'derived_correction',
                    'compiler_status': 'NOT_TESTED', 'candidate': candidate, 'pyc': pyc}
        stale = {**selected, 'selected': False, 'role': 'archived_stale'}
        inv = {'rows': [selected, stale]}
        entry = {'selected': True, 'source': base, 'output_sha256': changed, 'pyc': orig, 'source_sha256': initial,
                 'pyc_sha256': target, 'patches': [{}], 'relative_output': patch}
        ledger = {'records': [entry]}
        r = {**self.selected[m].request, 'source': 'derived/docstrings/' + patch, 'sha256': changed}
        request = {'modules': [r]}
        self.assertEqual(tool.bind(request, inv, ledger)[m].source, tool.WAVE + '/' + r['source'])
        for field, wrong in [('source', '../elsewhere/Leaf.py.txt'), ('sha256', initial), ('mtime', True),
                             ('co_filename', '/demo/Other.py')]:
            with self.subTest(field=field), self.assertRaisesRegex(tool.EvidenceError, 'request join mismatch'):
                tool.bind({'modules': [{**r, field: wrong}]}, inv, ledger)
        with self.assertRaisesRegex(tool.EvidenceError, 'duplicate module'):
            tool.bind(request, {'rows': [selected, {**stale, 'selected': True}]}, ledger)
        with self.assertRaisesRegex(tool.EvidenceError, 'correction path'):
            tool.bind(request, inv, {'records': [{**entry, 'relative_output': '../' + patch}]})
        with self.assertRaisesRegex(tool.EvidenceError, 'sets differ'):
            tool.bind(request, inv, {'records': []})

    def test_redirected_directory(self):
        real = self.bundle / 'demo'
        outside = self.base / 'outside'
        real.rename(outside)
        try:
            real.symlink_to(outside, target_is_directory=True)
        except OSError as exc:
            self.skipTest('directory symlinks unavailable: ' + str(exc))
        self.refused('linked/reparsed path')

    def test_links_not_followed(self):
        p = self.bundle / self.selected[self.name].artifact
        p.unlink()
        alias = put(self.base, 'alias.bin', artifact())
        try:
            os.link(alias, p)
        except OSError as exc:
            self.skipTest('hard links unavailable: ' + str(exc))
        self.refused('not an unaliased regular file')

    def test_missing_row_artifact_and_syntax(self):
        self.doc['modules'].pop(0)
        self.refused('unlisted or noncanonical bundle entry')  # orphan with no build row
        (self.bundle / self.selected[self.name].artifact).unlink()
        self.assertEqual(self.one(1, 'MISSING_BUILD_ROW')['comparison'], 'NOT_TESTED')
        row = {**self.selected[self.name].request, 'status': 'syntax_error', 'line': 2,
               'compiled_text_sha256': self.normalized}
        self.doc['modules'].insert(0, row)
        self.assertEqual(self.one(1, 'SYNTAX_ERROR_REPORTED')['reported_line'], 2)
        row.update(status='compiled', output=self.selected[self.name].artifact, output_sha256='c' * 64,
                   code_objects=2)
        self.refused('inconsistent compiled row')  # contradictory syntax and compiled statuses
        del row['line']
        self.assertEqual(self.one(1, 'MISSING_ARTIFACT')['comparison'], 'NOT_TESTED')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True, help='checkout with digest-pinned pair decoder')
    parser.add_argument('--scratch', type=Path, required=True, help='existing private scratch directory')
    args = parser.parse_args()
    REPO, SCRATCH = args.repo, args.scratch
    unittest.main(argv=[sys.argv[0]], verbosity=2)
