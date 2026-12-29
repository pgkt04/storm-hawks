"""Read-only W2 lineage audit. The request supplies no paths to open.
Optional controls exercise only the pinned repository's static `check` command,
with standalone comments under a trusted scratch directory, never W2 source.
"""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import stat
import subprocess
import sys
import tempfile

W1 = 'runs/sho-wave1-913311e/'
W2 = 'runs/sho-wave2-913311e/'
DOC = 'derived/docstrings/'
INDEX = 'f1df56ba08eb17478fe53854a19a5916541b60ce678befd7191bc6ecff9d72ab'
MANIFEST = '16c6659f42e633e25a98c6e25102bb3b2c44effd12df51e460491008279340d6'
REQUEST = '8c78ae0e887210acd89869657fa3f0bcd3b4cb9ab20bb875ea86a87adf2148fb'
CHAR = 'entities/client/Bitcasters/CharacterModel'
META = 'entities/client/keys'
CLI = 'tools/py25/py25_compile.py'


class Denied(ValueError):
    pass


def require(ok, reason):
    if not ok:
        raise Denied(reason)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def checked(path, directory=False):
    """Only ordinary, local files; reject redirects before traversing them."""
    require(path.is_absolute() and '..' not in path.parts and not path.drive.startswith('\\\\'), 'root')
    part = Path(path.anchor)
    for name in path.parts[1:]:
        require(':' not in name, 'path')
        part /= name
        info = part.lstat()
        require(not (stat.S_ISLNK(info.st_mode) or getattr(info, 'st_file_attributes', 0) & 0x400), 'link')
        if directory or part != path:
            require(stat.S_ISDIR(info.st_mode), 'directory')
        else:
            require(stat.S_ISREG(info.st_mode) and info.st_nlink == 1, 'not_single_regular_file')
            require(info.st_size <= 4 << 20, 'oversize')
    require(str(path.resolve(strict=True)) == str(path), 'redirect_or_case')
    return path


def read_pin(root, relative, pin):
    # Every caller uses an independently pinned index/manifest or a constant.
    require(relative == Path(relative).as_posix() and not Path(relative).anchor, 'relative_path')
    require(not relative.endswith(('/keys.py.txt', '/keys.pyc')), 'metadata_only')
    data = checked(root / relative).read_bytes()
    require(sha(data) == pin, 'digest: ' + relative)
    return data


def request_bytes(rows):
    return (json.dumps({'schema': 1, 'modules': rows}, indent=1) + '\n').encode('ascii')


def bind(data, pin, expected):
    require(sha(data) == pin, 'digest_mismatch')
    # Includes spelling, order, exact schema, types and absence of duplicate keys.
    require(data == expected, 'lineage_mismatch')


def character(original, derived, edits):
    result = bytearray()
    last = 0
    for edit in sorted(edits, key=lambda e: e['byte_start']):
        a, b = edit['byte_start'], edit['byte_end']
        require(last <= a <= b <= len(original) and original[a:b] == edit['expected'].encode('ascii'), 'edit')
        result.extend(original[last:a])
        result.extend(edit['replacement'].encode('ascii'))
        last = b
    result.extend(original[last:])
    require(result == derived, 'character_derivative')


def check_spans(before, after, target, patches):
    """The accessible W2 spans all have this narrow spelling. Reject others."""
    i = j = 0
    for patch in patches:
        a, b = patch['span']
        require(i <= a < b <= len(before) and before[i:a] == after[j:j + a - i], 'gap')
        start = j + a - i
        token = before[a:b]
        old = token[3:-3]
        require(token == b'"""' + old + b'"""' and b'\\' not in old, 'old_spelling')
        require(sha(token) == patch['old_token_sha256'], 'old_token')
        require(patch['old'] == dict(type='str', bytes=len(old), sha256=sha(old)), 'old_value')
        require(after.startswith(b'"""', start), 'new_spelling')
        j = start + 3
        value = bytearray()
        for _ in range(patch['new']['bytes']):
            if after[j:j + 1] == b'\\':
                j += 1
                require(after[j:j + 1] in (b'\\', b'"'), 'escape')
            require(j < len(after), 'truncated')
            value.append(after[j])
            j += 1
        require(after.startswith(b'"""', j), 'delimiter')
        j += 3
        require(sha(after[start:j]) == patch['new_token_sha256'], 'new_token')
        require(patch['new']['type'] == 'str' and sha(value) == patch['new']['sha256'], 'new_value')
        require(old.split() == value.split(), 'not_whitespace_only')
        require(target.startswith(b'c', patch['code_file_offset']) and value in target, 'target_witness')
        i = b
    require(before[i:] == after[j:], 'suffix')


def fixed_request(candidate, trusted):
    # A request's location determines its source base. Compare before resolving
    # or opening anything supplied by the caller, including network paths.
    require(candidate == str(trusted), 'wrong_request_location')
    return checked(trusted).read_bytes()


def lineage(root, candidate):
    idx = json.loads(read_pin(root, W2 + 'INDEX.json', INDEX))
    pins = idx['artifacts']
    tools = {k: v for k, v in idx['source_files'].items() if k.startswith('tools/py25/')}
    for name, pin in tools.items():
        read_pin(root, name, pin)
    manifest = json.loads(read_pin(root, W2 + 'output/PyInventory/manifest.json', MANIFEST))
    require(manifest['revision'] == idx['input_revision'], 'revision')
    for name, pin in manifest['evidence'].items():
        raw = read_pin(root, name, pin)
        if name == W1 + 'output/CharacterDelta/ledger.json':
            edits = json.loads(raw)['edits']
    ledger = json.loads(read_pin(root, W2 + DOC + 'ledger.json', pins[DOC + 'ledger.json']))
    require(ledger['source_manifest_sha256'] == manifest['evidence'][W1 + 'output/SourceSelect/export/manifest.json'],
            'export_pin')
    require(ledger['equivalence'] == 'NOT_TESTED', 'equivalence')
    expected, overlays, counts = [], [], Counter()
    archived = None
    for row, rec in zip(manifest['rows'], ledger['records'], strict=True):
        mod = row['module'].removesuffix('.pyc')
        cand, pyc = row['candidate'], row['pyc']
        require((rec['source'], rec['source_sha256'], rec['pyc'], rec['pyc_sha256'], rec['selected']) ==
                (cand['path'], cand['sha256'], pyc['path'], pyc['sha256'], row['selected']), 'lineage: ' + mod)
        require(row['compiler_status'] == 'NOT_TESTED' and pyc['magic'] == 'b3f20d0a', 'target')
        require(pyc['path'] == 'Storm Hawks Sky Race/dev/res/' + mod + '.pyc', 'target_path')
        if not row['selected']:
            require(mod == CHAR and row['role'] == 'archived_stale', 'stale_role')
            archived = row
            continue
        require(cand['path'].startswith(W1), 'candidate_path')
        path = '../' + cand['path'].removeprefix('runs/')
        patches = rec['patches']
        counts['alerts'] += len(rec['alerts'])
        if patches:
            path = DOC + 'reconstructed/candidates/' + mod + '.py.txt'
            require(path == DOC + rec['relative_output'] and pins[path] == rec['output_sha256'], 'overlay_path')
            overlays.append(dict(module=mod, patches=len(patches), output_sha256=pins[path],
                                 verification='METADATA_ONLY' if mod == META else 'BYTES_AND_SPANS'))
        else:
            require(cand['sha256'] == rec['output_sha256'], 'unmodified')
        label, = pyc['recorded_co_filename']
        expected.append(dict(module=mod, source=path, sha256=rec['output_sha256'], co_filename=label,
                             mtime=pyc['header_mtime']))
        if mod == META:
            continue
        source = read_pin(root, cand['path'], cand['sha256'])
        target = read_pin(root, pyc['path'], pyc['sha256'])
        require(len(source) == cand['size'] and len(target) == pyc['size'], 'sizes')
        require(target[:8] == bytes.fromhex(pyc['magic']) + pyc['header_mtime'].to_bytes(4, 'little') and
                label.encode('ascii') in target, 'header_or_label')
        if mod == CHAR:
            require(row['role'] == 'derived_correction' and archived is not None, 'character_role')
            stale = archived['candidate']
            require(stale['sha256'] != cand['sha256'], 'stale_selected')
            character(read_pin(root, stale['path'], stale['sha256']), source, edits)
            counts['character_edits'] = len(edits)
        if patches:
            output = read_pin(root, W2 + path, pins[path])
            check_spans(source, output, target, patches)
            counts['overlays_checked'] += 1
            counts['patches_checked'] += len(patches)
            source = output
        require(source.isascii() and b'\0' not in source, 'ascii')
        text = source.replace(b'\r\n', b'\n').replace(b'\r', b'\n')
        require(not any(re.search(rb'coding[:=]\s*[-\w.]+', line) for line in text.split(b'\n', 2)[:2]), 'cookie')
        counts['source_target_pairs_checked'] += 1
        counts['input_bytes_checked'] += len(source)
        counts['needs_final_lf'] += not text.endswith(b'\n')
        counts['line_ending_changes'] += source != text
        counts['nondefault_labels'] += label != '/' + mod + '.py'
    require(len(expected) == len({e['module'].casefold() for e in expected}) == 106, 'module_set')
    require(len({e['source'].casefold() for e in expected}) == 106, 'path_set')
    require({DOC + 'reconstructed/candidates/' + e['module'] + '.py.txt' for e in overlays} ==
            {path for path in pins if path.startswith(DOC + 'reconstructed/')}, 'overlay_set')
    require(pins['request.json'] == REQUEST, 'request_pin')
    trusted = root / W2 / 'request.json'
    raw = fixed_request(str(trusted) if candidate is None else candidate, trusted)
    bind(raw, REQUEST, request_bytes(expected))
    for path, report in [('checks/request.json', dict(modules=106, request_sha256=REQUEST, compiler_equivalence='NOT_TESTED')),
                         ('checks/py25-request.json', dict(modules=106, compiled=0))]:
        require(json.loads(read_pin(root, W2 + path, pins[path])) == report, 'historic_report')
    return dict(index_sha256=INDEX, manifest_sha256=MANIFEST, ledger_sha256=pins[DOC + 'ledger.json'],
                request_sha256=REQUEST, request_size=len(raw), modules=len(expected), metadata_only=[META],
                counts=counts, tools=tools, overlays=overlays, bytecode_equivalence='NOT_TESTED'), expected, archived


def expect_denial(action, reason):
    try:
        action()
    except Denied as exc:
        if str(exc) == reason:
            return reason
        raise
    raise Denied('missed_negative: ' + reason)


def controls(root, scratch, expected, archived):
    results = {}
    baseline = request_bytes(expected)
    at = next(i for i, entry in enumerate(expected) if entry['module'] == CHAR)
    stale = archived['candidate']
    overlay = next(i for i, entry in enumerate(expected) if entry['source'].startswith(DOC))
    variants = {'missing': expected[:-1], 'duplicate': expected + [expected[0]],
                'reordered': [expected[1], expected[0], *expected[2:]]}
    for name, slot, changes in [
        ('stale_character', at, dict(sha256=stale['sha256'], source='../' + stale['path'].removeprefix('runs/'))),
        ('overlay_alias', overlay, dict(source='./' + expected[overlay]['source'])),
        ('wrong_label', at, dict(co_filename=expected[0]['co_filename'])),
        ('mtime', at, dict(mtime=expected[at]['mtime'] ^ 1)),
    ]:
        rows = expected.copy()
        rows[slot] = dict(rows[slot], **changes)
        variants[name] = rows
    for name, rows in variants.items():
        changed = request_bytes(rows)
        results[name] = expect_denial(lambda: bind(changed, sha(changed), baseline), 'lineage_mismatch')

    with tempfile.TemporaryDirectory(dir=checked(scratch, directory=True)) as tmp:
        folder = Path(tmp)
        source = folder / 'sample.txt'
        request = folder / 'request.json'
        data = b'# inert synthetic comment\n'
        source.write_bytes(data)
        entry = dict(module='Sample', source=source.name, sha256=sha(data), co_filename='Sample.py', mtime=0)
        original = request_bytes([entry])

        def run(name, raw, pin, outcome, path=request):
            path.write_bytes(raw)
            result = subprocess.run([sys.executable, '-I', '-B', str(root / CLI), 'check', '--request', str(path),
                                     '--request-sha256', pin], cwd=folder, timeout=10, capture_output=True)
            parsed = json.loads(result.stdout)
            require(not result.stderr and result.returncode == (2 if outcome else 0), 'cli_status: ' + name)
            require(parsed.get('refused') == outcome if outcome else parsed == {'compiled': 0, 'modules': 1},
                    'cli_result: ' + name)
            results[name] = dict(exit=result.returncode, result=parsed)

        run('valid', original, sha(original), None)
        run('stale_digest', original + b' ', sha(original), 'digest_mismatch')
        source.write_bytes(data + b'\n')
        run('stale_file', original, sha(original), 'source_changed')
        source.write_bytes(data)
        alias = folder / 'duplicate.txt'
        alias.write_bytes(data)
        redirected = request_bytes([dict(entry, source=alias.name)])
        run('redirect_original_pin', redirected, sha(original), 'digest_mismatch')
        run('redirect_updated_pin', redirected, sha(redirected), None)
        results['redirect_updated_pin']['lineage'] = expect_denial(
            lambda: bind(redirected, sha(redirected), original), 'lineage_mismatch')
        relocated = folder / 'relocated' / request.name
        relocated.parent.mkdir()
        (relocated.parent / source.name).write_bytes(data)
        request.write_bytes(original)
        bind(fixed_request(str(request), request), sha(original), original)
        run('relocated_same_pin', original, sha(original), None, relocated)
        results['relocated_same_pin']['lineage'] = expect_denial(
            lambda: fixed_request(str(relocated), request), 'wrong_request_location')
        alias.unlink()
        alias.hardlink_to(source)
        results['same_pin_hardlink'] = expect_denial(lambda: checked(source), 'not_single_regular_file')
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', required=True, type=Path, help='trusted absolute canonical local repository')
    parser.add_argument('--request', help='optional exact native spelling of the W2 request, no relocation')
    parser.add_argument('--controls-scratch', type=Path, help='trusted absolute scratch outside repository')
    args = parser.parse_args()
    try:
        root = checked(args.repo, directory=True)
        report, expected, archived = lineage(root, args.request)
        if args.controls_scratch:
            require(not args.controls_scratch.is_relative_to(root), 'scratch_in_repo')
            report['controls'] = controls(root, args.controls_scratch, expected, archived)
    except (OSError, ValueError, KeyError, TypeError, subprocess.TimeoutExpired) as error:
        print(json.dumps(dict(refused=str(error))))
        return 2
    print(json.dumps(report, indent=2, sort_keys=True))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
