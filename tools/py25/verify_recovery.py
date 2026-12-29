"""Recover compiler-confirmed Python 2.5 source from the immutable first-pass catalog.

Never imports a game module. Only repairs supported by both the original typed
records and an actual compiler refusal/difference are considered. Keep the first
pass and the independently verified, inert source tree separate.
"""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
import re
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare_catalog as catalog
from compare_catalog import need, sha


REPO = Path(__file__).resolve().parents[2]
WORKER = '58608c5d35171b5f4c5d04d1cd506740090207e9c2bee720fcd269ade0cf9f12'
ACCEPTED = {'IDENTICAL', 'METADATA_ONLY', 'REPRESENTATION_ONLY'}


def recover_import(lib, source, code, line):
    """A dot changes the import level. Require one matching top-level wildcard import."""
    lines = source.split(b'\n')
    need(1 <= line <= len(lines), 'invalid syntax location')
    match = re.fullmatch(rb'from (\.)([A-Za-z_]\w*) import \*', lines[line-1])
    need(match is not None, 'not a recoverable import')
    module = match[2]
    ops = list(lib.instructions(code.code))
    witnesses = []
    for i in range(2, len(ops)-1):
        pc, op, name = ops[i]
        if op != 107 or code.names[name] != module:
            continue
        prefix, items, _, star = ops[i-2:i+2]
        need(prefix[1] == items[1] == 100 and star[1] == 84, 'not an original wildcard import')
        level, values = code.consts[prefix[2]], code.consts[items[2]]
        need(level == lib.Value('int', -1) and values == lib.Value('tuple', (lib.Value('bytes', b'*'),)),
             'relative, absolute-only or different import tuple')
        witnesses.append(pc)
    need(len(witnesses) == 1 and lines.count(match[0]) == 1, 'missing or ambiguous import')
    lines[line-1] = match[0][:match.start(1)] + match[0][match.end(1):]
    return b'\n'.join(lines), dict(rule='implicit_import_level', name=module.decode('ascii'), line=line,
                                  original_offset=witnesses[0], original_level=-1)


def recover_global(lib, source, original, candidate):
    """Move an unused-global decompiler annotation back to its original binding."""
    diff = lib.Differences(1)
    diff.code(original, candidate, 'root')
    need(diff.counts['semantic'] == 1, 'not an isolated module-store difference')
    change = diff.details['semantic'][0]
    need(re.fullmatch(r'root\.co_code\.instruction\[\d+\]', change['path']), 'not a module instruction')
    left, right = change['left'], change['right']
    need(left and right and left['mnemonic'] == 'STORE_GLOBAL' and right['mnemonic'] == 'STORE_NAME' and
         left['offset'] == right['offset'] and left['arg'] == right['arg'], 'not a dropped global declaration')
    name = original.names[left['arg']]
    need(re.fullmatch(rb'[A-Za-z_]\w*', name), 'not a simple global name')
    warning = b'# global ' + name + b' ## Warning: Unused global'
    lines = source.split(b'\n')
    stores = [i for i, text in enumerate(lines) if text.startswith(name+b' = ')]
    need(lines.count(warning) == 1 and len(stores) == 1 and lines.index(warning) > stores[0],
         'missing or ambiguous global annotation')
    lines.remove(warning)
    lines.insert(stores[0], b'global ' + name)
    return b'\n'.join(lines), dict(rule='module_store_global', name=name.decode('ascii'), line=stores[0]+1,
                                  original_offset=left['offset'], original_name_index=left['arg'])


def compiler(trust, trust_pin):
    # The read-only verifier does not need the historical compiler installed.
    import py25_compile as adapter
    identity = adapter.load_trust(trust, trust_pin)
    adapter.static_version(identity)
    adapter.registry_clear()
    home = Path(identity['home'])
    exe = home/identity['exe']
    expected = dict(adapter.PY25, version='2.5.2')
    need(sha(adapter.WORKER.read_bytes()) == WORKER, 'compile worker changed')
    adapter.run_worker(exe, expected, adapter.PY25_FLAGS)

    def compile_changed(request, source):
        module = request['module']
        need(source.isascii() and b'\x00' not in source and b'\r' not in source and
             not any(adapter.COOKIE.search(s) for s in source.split(b'\n', 2)[:2]), 'unsafe compiler input')
        text = source if source.endswith(b'\n') else source+b'\n'
        _, result, payload, stderr = adapter.run_worker(exe, expected, adapter.PY25_FLAGS,
                                                        text, request['co_filename'])
        need(result['status'] == 'compiled' and not stderr, 'compilation did not pass cleanly: '+module)
        data, _ = adapter.assemble(request, payload)
        need(adapter.snapshot(home) == identity['files'], 'compiler changed during compilation')
        return data

    return compile_changed


def compare_final(lib, target, artifact, candidate):
    """Require exact code and typed fields, including every nested code object."""
    diff = lib.compare_bytes(target, artifact, max_diffs=0)
    need(diff['semantic_equal'] and not diff['counts']['header'] and
         diff['left']['code_objects'] == diff['right']['code_objects'] == diff['paired_code_objects'],
         'executable fields or header differ: '+candidate.module)
    label = candidate.request['co_filename'].encode('ascii')
    left, right = lib.Reader(target).root(), lib.Reader(artifact).root()
    need(not catalog.first_bad_filename(left, label) and not catalog.first_bad_filename(right, label),
         'different code filename: '+candidate.module)
    pending = [(left, right)]
    count = 0
    while pending:
        a, b = pending.pop()
        if isinstance(a, lib.Code):
            need(a.code == b.code, 'raw instruction bytes differ: '+candidate.module)
            count += 1
            pending.extend(zip(a.consts, b.consts, strict=True))
        elif a.kind == 'code':
            pending.append((a.data, b.data))
        elif a.kind == 'tuple':
            pending.extend(zip(a.data, b.data, strict=True))
    need(count == diff['paired_code_objects'], 'missing nested code')
    return dict(status=diff['verdict'], code_objects=count, instruction_bytes=diff['left']['opcode_bytes'],
                location_differences=diff['counts']['location'], artifact_sha256=diff['right']['sha256'])


def recover(run, output, trust_pin, report_pin, *, verify):
    trust = run/'trust.json'
    first = run/'compiled'
    selected = catalog.load_catalog(REPO)
    baseline, rc = catalog.check_candidates(REPO, selected, first, report_pin, trust, trust_pin)
    need(rc != 2 and baseline['input_pairs_rehashed'] == len(selected),
         baseline['bundle_error'] or 'invalid baseline inputs')
    need(baseline['producer']['reported_version'] == '2.5.2' and
         baseline['producer']['reported_worker_sha256'] == WORKER, 'wrong first-pass compiler or worker')
    lib = catalog.load_decoder(REPO)
    rebuild = None if verify else compiler(trust, trust_pin)
    expected = {'report.json', 'request.json'}
    results, requests = [], []

    def material(rel, data):
        expected.add(rel)
        if verify:
            need(catalog.read_file(output, rel, catalog.MAX_PYC) == data, 'changed verified file: '+rel)
        else:
            path = output/rel
            path.parent.mkdir(exist_ok=True, parents=True)
            with path.open('xb') as f:
                f.write(data)

    for row in baseline['rows']:
        name, before = row['module'], row['status']
        c = selected[name]
        raw = catalog.read_file(REPO, c.source, catalog.MAX_SOURCE)
        need(sha(raw) == c.request['sha256'], 'changed source: '+name)
        _, target = catalog.source_inputs(REPO, c)
        artifact = None
        if before in ACCEPTED or before == 'CODE_FIELDS_DIFFER':
            artifact = catalog.read_file(first, c.artifact, catalog.MAX_PYC)
            need(sha(artifact) == row['artifact_sha256'], 'changed first-pass artifact')
        change = None
        if before == 'SYNTAX_ERROR_REPORTED':
            raw, change = recover_import(lib, raw, lib.Reader(target).root(), row['reported_line'])
        elif before == 'CODE_FIELDS_DIFFER':
            raw, change = recover_global(lib, raw, lib.Reader(target).root(), lib.Reader(artifact).root())
        else:
            need(before in ACCEPTED, 'unverified input: '+name)
        text_path = 'sources/'+name+'.py.txt'
        request = dict(c.request, source=text_path, sha256=sha(raw))
        if change:
            artifact = (catalog.read_file(output, 'compiled/'+c.artifact, catalog.MAX_PYC) if verify else
                        rebuild(request, raw))
        info = compare_final(lib, target, artifact, c)
        material(text_path, raw)
        material('compiled/'+c.artifact, artifact)
        requests.append(request)
        results.append(dict(module=name, first_status=before, original_sha256=c.target_sha,
                            selected_sha256=c.request['sha256'], source_sha256=request['sha256'],
                            correction=change, **info))
    request_bytes = (json.dumps(dict(schema=1, modules=requests), indent=1)+'\n').encode('ascii')
    material('request.json', request_bytes)
    summary = dict(modules=len(results), code_objects=sum(r['code_objects'] for r in results),
                   instruction_bytes=sum(r['instruction_bytes'] for r in results),
                   corrected=sum(bool(r['correction']) for r in results),
                   status_counts=Counter(r['status'] for r in results))
    report = dict(schema=1, compiler='CPython 2.5.2', runtime_authority=False, gameplay_tested=False,
                  selection_sha256=catalog.REQUEST, trust_sha256=trust_pin, worker_sha256=WORKER,
                  first_pass_sha256=report_pin, request_sha256=sha(request_bytes), rows=results, **summary)
    data = (json.dumps(report, indent=2, sort_keys=True)+'\n').encode('ascii')
    material('report.json', data)
    need(catalog.artifact_index(output, expected) == expected, 'incomplete output')
    return dict(summary, report_sha256=sha(data), request_sha256=sha(request_bytes))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('run', type=Path, help='directory with trust.json and original compiled/ bundle')
    parser.add_argument('--trust-sha256', required=True)
    parser.add_argument('--report-sha256', required=True, help='original compiled/report.json pin')
    parser.add_argument('--verify', metavar='EXPECTED_REPORT_SHA256', help='static readback of verified/; no compiler')
    args = parser.parse_args()
    run = args.run.absolute()
    catalog.inspect(run, True)
    destination = run/'verified'
    pins = args.trust_sha256, args.report_sha256
    if args.verify is not None:
        catalog.pinned_json(destination, 'report.json', args.verify)
        result = recover(run, destination, *pins, verify=True)
    else:
        need(not os.path.lexists(destination), 'refuse to replace prior results')
        with TemporaryDirectory(dir=run) as tmp:
            stage = Path(tmp)/'verified'
            result = recover(run, stage, *pins, verify=False)
            stage.rename(destination)
    print(json.dumps(result, sort_keys=True, indent=2))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError) as error:
        sys.exit(str(error))
