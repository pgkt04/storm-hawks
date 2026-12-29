"""Offline inventory of W2 candidate/artifact pairs. Python 3.12+, standard library.

Inputs are data. The only project Python loaded is the digest-pinned, integrated
pyc_compare source library (never the compiler, a candidate, or a .pyc).
"""
import argparse
from collections import Counter
from dataclasses import dataclass
import hashlib
from importlib.abc import SourceLoader
from importlib.util import module_from_spec, spec_from_loader
import json
import os
from pathlib import Path
import posixpath
import re
import stat
import sys


WAVE = 'runs/sho-wave2-913311e'
ORIGINAL = 'Storm Hawks Sky Race/dev/res/'
REQUEST = '8c78ae0e887210acd89869657fa3f0bcd3b4cb9ab20bb875ea86a87adf2148fb'
INVENTORY = '16c6659f42e633e25a98c6e25102bb3b2c44effd12df51e460491008279340d6'
LEDGER = 'a99dd7c8d27195edb22120775cfb7e2f379b553312040a2bae4bba38c2f7225d'
DECODER = '779ac6204ea0ddfcb6c1a64aef304da705ed93d570a1724614193d1a7046da2d'
WORKERS = {'58608c5d35171b5f4c5d04d1cd506740090207e9c2bee720fcd269ade0cf9f12': 'integrated',
           '4b88cbac0055461f8cfaec16d873fb5441ebf9fd3ede20af90beb51f8ac0110f': 'W2 PyBuild'}
MAGIC = bytes.fromhex('b3f20d0a')
MAX_JSON, MAX_SOURCE, MAX_PYC = 2 << 20, 4 << 20, 8 << 20
PROBE = {'release': 'final', 'build': 'CPython', 'magic': MAGIC.hex(), 'marshal': '2', 'debug': 'True',
         'maxunicode': '65535', 'byteorder': 'little', 'file_modules': '', 'banned': ''}


class EvidenceError(ValueError):
    pass


def need(ok, message):
    if not ok:
        raise EvidenceError(message)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def digest(s):
    return type(s) is str and re.fullmatch('[a-f0-9]{64}', s) is not None


def components(rel):
    need(type(rel) is str and 0 < len(rel) < 512, 'bad relative path')
    parts = rel.split('/')
    for p in parts:
        need(re.fullmatch(r'[a-zA-Z0-9_][a-zA-Z0-9_. -]*', p) and p[-1] not in '. ' and
             not re.fullmatch('CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9]', p.split('.')[0], re.I),
             'unsafe path component')
    return parts


def inspect(path, directory):
    s = path.lstat()
    need(not stat.S_ISLNK(s.st_mode) and not (getattr(s, 'st_file_attributes', 0) & 0x400),
         'linked/reparsed path: ' + path.name)
    if directory:
        need(stat.S_ISDIR(s.st_mode), 'not a directory: ' + path.name)
    else:
        need(stat.S_ISREG(s.st_mode) and s.st_nlink == 1, 'not an unaliased regular file: ' + path.name)
    return s


def read_file(root, rel, limit):
    parts = components(rel)
    inspect(root, True)
    path = root
    for p in parts[:-1]:
        path /= p
        inspect(path, True)
    path /= parts[-1]
    before = inspect(path, False)
    need(before.st_size <= limit, 'oversize file: ' + rel)
    with path.open('rb') as f:
        opened = os.fstat(f.fileno())
        need(os.path.samestat(before, opened) and opened.st_nlink == 1 and opened.st_size == before.st_size,
             'file identity changed: ' + rel)
        raw = f.read(before.st_size + 1)
    need(len(raw) == before.st_size, 'file size changed: ' + rel)
    return raw


def unique_keys(pairs):
    result = {}
    for k, v in pairs:
        need(k not in result, 'duplicate JSON key')
        result[k] = v
    return result


def pinned_json(root, path, pin):
    need(digest(pin), 'missing or invalid pin for ' + path)
    raw = read_file(root, path, MAX_JSON)
    need(sha(raw) == pin, 'digest mismatch: ' + path)
    def rejection(_):
        raise EvidenceError('non-JSON constant')
    try:
        doc = json.loads(raw.decode('utf-8'), object_pairs_hook=unique_keys, parse_constant=rejection)
    except (UnicodeError, RecursionError, json.JSONDecodeError) as exc:
        raise EvidenceError('malformed JSON: ' + path) from exc
    need(type(doc) is dict, 'expected JSON object: ' + path)
    return doc


def by_module(rows, name):
    need(type(rows) is list, 'expected a row array')
    result, folded = {}, set()
    for r in rows:
        need(type(r) is dict, 'expected a row object')
        m = name(r)
        components(m)
        need(re.fullmatch(r'[A-Za-z_]\w*(?:/[A-Za-z_]\w*)*', m, re.ASCII), 'invalid module')
        need(m.lower() not in folded, 'duplicate module: ' + m)
        folded.add(m.lower())
        result[m] = r
    return result


@dataclass(frozen=True)
class Candidate:
    module: str
    source: str              # safe, repo-relative path; NOT taken from the submitted report
    origin: str
    request: dict
    target_sha: str
    target_size: int
    lineage: str

    @property
    def artifact(self):
        return self.module + '.pyc.bin'

    @property
    def excluded(self):
        return self.module.rsplit('/', 1)[-1].lower() == 'keys'


def bind(request, inventory, ledger):
    """Validate the three-way selection join; never open a request-supplied source path."""
    req = by_module(request['modules'], lambda r: r['module'])
    inv = by_module([r for r in inventory['rows'] if r['selected'] is True],
                    lambda r: r['module'].removesuffix('.pyc'))
    rec = by_module([r for r in ledger['records'] if r['selected'] is True],
                    lambda r: r['pyc'].removeprefix(ORIGINAL).removesuffix('.pyc'))
    need(req.keys() == inv.keys() == rec.keys(), 'selected module sets differ')
    out, paths = {}, set()
    for m, spec in req.items():
        row, corr = inv[m], rec[m]
        c, p = row['candidate'], row['pyc']
        origin = ORIGINAL + m + '.pyc'
        need(row['module'] == m + '.pyc' and origin == p['path'] == corr['pyc'] and
             p['sha256'] == corr['pyc_sha256'] and c['path'] == corr['source'] and
             c['sha256'] == corr['source_sha256'] and row['compiler_status'] == 'NOT_TESTED',
             'candidate lineage mismatch: ' + m)
        if corr['patches']:
            rel = 'reconstructed/candidates/' + m + '.py.txt'
            need(corr['relative_output'] == rel, 'unexpected correction path: ' + m)
            source = WAVE + '/derived/docstrings/' + rel
            lineage = 'docstring_overlay'
        else:
            need('relative_output' not in corr and c['sha256'] == corr['output_sha256'],
                 'unexpected unchanged digest/path: ' + m)
            source, lineage = c['path'], row['role']
        components(source)
        need(source.lower() not in paths, 'duplicate selected source')
        paths.add(source.lower())
        labels = p['recorded_co_filename']
        need(type(labels) is list and len(labels) == 1, 'ambiguous original filename label: ' + m)
        expect = {'module': m, 'source': posixpath.relpath(source, WAVE), 'sha256': corr['output_sha256'],
                  'co_filename': labels[0], 'mtime': p['header_mtime']}
        need(spec == expect and type(spec['mtime']) is int and
             0 <= spec['mtime'] < (1 << 32) and p['magic'] == MAGIC.hex(), 'request join mismatch: ' + m)
        out[m] = Candidate(m, source, origin, spec, p['sha256'], p['size'], lineage)
    return out


def load_catalog(repo):
    req = pinned_json(repo, WAVE + '/request.json', REQUEST)
    inv = pinned_json(repo, WAVE + '/output/PyInventory/manifest.json', INVENTORY)
    ledger = pinned_json(repo, WAVE + '/derived/docstrings/ledger.json', LEDGER)
    catalog = bind(req, inv, ledger)
    need(len(catalog) == 106 and sum(c.excluded for c in catalog.values()) == 1, 'unexpected W2 scope')
    return catalog


def load_decoder(repo):
    # SourceLoader's optional path_stats is NOT implemented. No on-disk .pyc is
    # consulted; the only bytes the loader can obtain are these approved source bytes.
    rel = 'tools/py25/pyc_compare.py'
    source = read_file(repo, rel, 64 << 10)
    need(sha(source) == DECODER, 'unrecognized integrated pair decoder')
    class PinnedSource(SourceLoader):
        def get_filename(self, fullname):
            return rel
        def get_data(self, path):
            if path != rel:
                raise OSError('not the pinned source')
            return source
    name = '_w2_py25_pair_' + DECODER
    spec = spec_from_loader(name, PinnedSource())
    lib = module_from_spec(spec)
    sys.modules[name] = lib       # dataclasses consult their own module namespace
    spec.loader.exec_module(lib)
    return lib


def read_trust(path, pin):
    need(path is not None and path.suffix.lower() == '.json', 'expected an explicit trust JSON file')
    record = pinned_json(path.parent, path.name, pin)
    need(type(record.get('schema')) is int and record['schema'] == 1 and
         record.get('python_dll') == ['python25.dll'] and record.get('machine') in ('0x14c', '0x8664') and
         type(record.get('provenance')) is str and bool(record['provenance'].strip()), 'bad compiler trust record')
    files = record.get('files')
    exe = record.get('exe')
    need(type(record.get('home')) is str and bool(record['home'].strip()), 'missing compiler home label')
    need(type(files) is dict and type(exe) is str and len(components(exe)) == 1 and exe.lower().endswith('.exe') and
         exe in files, 'missing compiler executable identity')
    folded = {k.casefold() for k in files}
    need(len(folded) == len(files) and 'python25.dll' in folded, 'ambiguous or missing compiler file identity')
    for desc in files.values():
        # These are inventory labels, not paths to visit; no compiler files are read.
        need(type(desc) is list and len(desc) == 2 and type(desc[0]) is int and desc[0] >= 0 and digest(desc[1]),
             'bad compiler inventory entry')
    return record


def check_envelope(doc, trust_pin, trust):
    need(type(doc.get('schema')) is int and doc['schema'] == 1, 'unsupported build-report schema')
    need(doc.get('request_sha256') == REQUEST, 'wrong build request')
    need(digest(trust_pin) and doc.get('trust_sha256') == trust_pin, 'wrong compiler trust pin')
    need(type(doc.get('worker_sha256')) is str and doc['worker_sha256'] in WORKERS, 'unknown compile worker')
    need(doc.get('machine') == trust['machine'] and doc.get('provenance') == trust['provenance'],
         'compiler identity disagrees with pinned trust record')
    probe = doc.get('probe')
    need(type(probe) is dict and type(probe.get('version')) is str and
         re.fullmatch(r'2\.5\.[0-9]+', probe['version']) and all(probe.get(k) == v for k, v in PROBE.items()),
         'wrong CPython build-probe facts')
    need(doc.get('bytecode_equivalence') == 'NOT_TESTED', 'unexpected producer equivalence claim')


def check_build_row(c, r):
    need(all(r.get(k) == v for k, v in c.request.items()) and type(r.get('mtime')) is int,
         'wrong source, label or timestamp in build row: ' + c.module)
    need(digest(r.get('compiled_text_sha256')), 'missing normalized source digest: ' + c.module)
    if r.get('status') == 'compiled':
        need(r.get('output') == c.artifact, 'wrong artifact path: ' + c.module)
        need('line' not in r and digest(r.get('output_sha256')) and type(r.get('code_objects')) is int and
             r['code_objects'] > 0, 'inconsistent compiled row identity/count: ' + c.module)
    else:
        need(r.get('status') == 'syntax_error' and type(r.get('line')) is int and r['line'] >= 0 and
             not {'output', 'output_sha256', 'code_objects'}.intersection(r), 'bad build status: ' + c.module)


def artifact_index(root, expected):
    """Closed bundle: inspect only expected subdirectories, never follow an entry."""
    dirs = {s[:i] for s in expected for i, ch in enumerate(s) if ch == '/'}
    found = set()
    def walk(path, prefix):
        inspect(path, True)
        with os.scandir(path) as it:
            for entry in it:
                rel = prefix + entry.name
                if rel in dirs:
                    walk(Path(entry.path), rel + '/')
                else:
                    need(rel in expected, 'unlisted or noncanonical bundle entry: ' + rel)
                    inspect(Path(entry.path), False)
                    found.add(rel)
    walk(root, '')
    return found


def load_bundle(root, report_pin, trust_path, trust_pin, catalog):
    doc = pinned_json(root, 'report.json', report_pin)
    check_envelope(doc, trust_pin, read_trust(trust_path, trust_pin))
    built = by_module(doc.get('modules'), lambda r: r.get('module'))
    need(built.keys() <= catalog.keys(), 'unknown or differently cased build module')
    expected = {'report.json'}
    for m, r in built.items():
        c = catalog[m]
        check_build_row(c, r)
        if r['status'] == 'compiled':
            expected.add(c.artifact)
    return built, artifact_index(root, expected), {'report_sha256': report_pin, 'trust_sha256': trust_pin,
            'reported_worker_sha256': doc['worker_sha256'], 'reported_version': doc['probe']['version']}


def source_inputs(repo, c):
    raw = read_file(repo, c.source, MAX_SOURCE)
    need(sha(raw) == c.request['sha256'], 'selected source bytes changed')
    text = raw.replace(b'\r\n', b'\n').replace(b'\r', b'\n')
    text_hash = sha(text if text.endswith(b'\n') else text + b'\n')
    target = read_file(repo, c.origin, MAX_PYC)
    need(len(target) == c.target_size and sha(target) == c.target_sha, 'original bytes changed')
    need(len(target) >= 8 and target[:4] == MAGIC and int.from_bytes(target[4:8], 'little') == c.request['mtime'],
         'original header differs from selection')
    return text_hash, target


def first_bad_filename(code, label, path='root'):
    if code.filename != label:
        return path + '.co_filename'
    def values(seq, path):
        for i, item in enumerate(seq):
            if item.kind in ('tuple', 'code'):
                here = f'{path}[{i}]'
                bad = (values(item.data, here) if item.kind == 'tuple' else
                       first_bad_filename(item.data, label, here))
                if bad:
                    return bad
        return None
    return values(code.consts, path + '.co_consts')


def compare_pair(lib, target, artifact, c, r):
    def parse(raw, side):
        try:
            reader = lib.Reader(raw)
            return reader.root(), reader.codes
        except lib.Invalid as exc:
            raise EvidenceError(side + ' invalid or unsupported: ' + str(exc)) from exc
    orig, n_orig = parse(target, 'original')
    identical = target == artifact
    output, n_out = (orig, n_orig) if identical else parse(artifact, 'artifact')
    diffs = lib.Differences(8)
    mtime = int.from_bytes(artifact[4:8], 'little')
    errors = []
    if mtime != c.request['mtime']:
        errors.append('artifact header timestamp differs from request')
        diffs.add('header', None, 'header.mtime', c.request['mtime'], mtime)
    if n_out != r['code_objects']:
        errors.append('artifact nested code count differs from build report')
    label = c.request['co_filename'].encode('ascii')
    bad = first_bad_filename(output, label)
    if bad:
        errors.append('artifact label differs from request: ' + bad)
    if not identical:
        diffs.code(orig, output, 'root')
    counts = diffs.counts
    comparison = ('IDENTICAL' if identical else 'CODE_FIELDS_DIFFER' if counts['semantic'] else
                  'METADATA_ONLY' if counts['header'] or counts['location'] else 'REPRESENTATION_ONLY')
    return {'comparison': comparison, 'status': 'INVALID_EVIDENCE' if errors else comparison,
            'errors': errors, 'original_code_objects': n_orig, 'artifact_code_objects': n_out,
            'artifact_header_mtime': mtime, 'delta_counts': counts,
            'changed_scope_count': len(diffs.scopes),
            'first_delta_paths': {k: [d['path'] for d in ds] for k, ds in diffs.details.items()}}


def check_candidates(repo, catalog, artifact_root=None, report_pin=None, trust_path=None, trust_pin=None):
    """Produce a row even for missing/rejected evidence. Work on a quiescent, private snapshot."""
    built, found, producer, bundle_error = {}, set(), None, None
    if artifact_root is not None:
        try:
            built, found, producer = load_bundle(artifact_root, report_pin, trust_path, trust_pin, catalog)
        except (ValueError, OSError) as exc:
            bundle_error = str(exc)
    lib, rows = None, []
    for m, c in sorted(catalog.items()):
        row = {'module': m, 'lineage': c.lineage, 'source': c.source, 'source_sha256': c.request['sha256'],
               'original': c.origin, 'original_sha256': c.target_sha, 'header_mtime': c.request['mtime'],
               'expected_label': c.request['co_filename'], 'expected_artifact': c.artifact,
               'body_policy': 'METADATA_ONLY' if c.excluded else 'ALLOWED', 'input_bytes_verified': False,
               'comparison': 'NOT_TESTED'}
        rows.append(row)
        try:
            if bundle_error:
                row['status'] = 'BUNDLE_REJECTED'
                continue
            if not c.excluded:
                text_hash, target = source_inputs(repo, c)
                row.update(input_bytes_verified=True, normalized_text_sha256=text_hash)
            if artifact_root is None:
                row['status'] = 'NO_BUILD_OUTPUT'
            elif m not in built:
                row['status'] = 'MISSING_BUILD_ROW'
            else:
                r = built[m]
                row['producer_status'] = r['status']
                if not c.excluded:
                    need(r['compiled_text_sha256'] == text_hash, 'wrong normalized compiler input digest')
                if r['status'] == 'syntax_error':
                    row.update(status='SYNTAX_ERROR_REPORTED', reported_line=r['line'])
                elif c.artifact not in found:
                    row['status'] = 'MISSING_ARTIFACT'
                elif c.excluded:
                    row['status'] = 'EXCLUDED_BODY_NOT_READ'
                else:
                    artifact = read_file(artifact_root, c.artifact, MAX_PYC)
                    actual = sha(artifact)
                    row['artifact_sha256'] = actual
                    need(actual == r['output_sha256'], 'artifact bytes differ from reported digest')
                    if lib is None:
                        lib = load_decoder(repo)
                    row.update(compare_pair(lib, target, artifact, c, r))
        except (ValueError, OSError) as exc:
            row.update(status='INVALID_EVIDENCE', errors=[str(exc)])
    counts = Counter(r['status'] for r in rows)
    report = {'schema': 'w2-offline-pair-catalog/1', 'selection_sha256':
              {'request': REQUEST, 'inventory': INVENTORY, 'correction_ledger': LEDGER},
              'mode': 'NO_BUILD_OUTPUT_SUPPLIED' if artifact_root is None else 'SUBMITTED_BUNDLE',
              'producer': producer, 'bundle_error': bundle_error, 'selected': len(rows),
              'input_pairs_rehashed': sum(r['input_bytes_verified'] for r in rows),
              'structural_comparisons': sum(r['comparison'] != 'NOT_TESTED' for r in rows),
              'status_counts': dict(sorted(counts.items())), 'rows': rows}
    if bundle_error or counts['INVALID_EVIDENCE']:
        return report, 2
    complete = counts['IDENTICAL'] + counts['EXCLUDED_BODY_NOT_READ'] == len(rows)
    return report, 0 if complete else 1


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True, help='private checkout containing the W1/W2 dossiers')
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--artifacts', type=Path, help='complete separate PyBuild output directory')
    mode.add_argument('--no-output', action='store_true', help='explicitly record absent compiler evidence')
    parser.add_argument('--report-sha256', help='independent pin of submitted report.json')
    parser.add_argument('--trust-record', type=Path, help='separate approved PyBuild compiler trust JSON')
    parser.add_argument('--trust-sha256', help='independent pin of the approved compiler trust record')
    args = parser.parse_args(argv)
    if args.no_output and any(x is not None for x in (args.report_sha256, args.trust_sha256, args.trust_record)):
        parser.error('trust and pins apply only to a submitted bundle')
    if args.artifacts is not None and not (args.trust_record and digest(args.report_sha256) and digest(args.trust_sha256)):
        parser.error('--artifacts requires --trust-record and both external SHA-256 pins')
    try:
        repo = args.repo.absolute()
        catalog = load_catalog(repo)
        report, code = check_candidates(repo, catalog, args.artifacts, args.report_sha256, args.trust_record,
                                        args.trust_sha256)
    except (OSError, ValueError) as exc:
        report, code = {'schema': 'w2-offline-pair-catalog/1', 'selection_error': str(exc)}, 2
    sys.stdout.buffer.write((json.dumps(report, sort_keys=True, indent=1) + '\n').encode('ascii'))
    return code


if __name__ == '__main__':
    sys.exit(main())
