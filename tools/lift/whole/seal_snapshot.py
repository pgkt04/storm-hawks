"""Seal a completed private build or compare a compiler-only rebuild. Never launch a target.

The operator owns the source checkout, check outputs and local build directories.
A seal binds their content for later review; it is not a signature, proof of the
origin of a log, or permission to execute or distribute the recovered client.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parent))
import source_tree as tree
from source_tree import local_file, need, read_record

ROOT = Path(__file__).resolve().parents[3]
EXE = 'skyrace-offline.exe'
EVIDENCE = {'program.json', 'sites.tsv', 'services.tsv', 'switches.tsv', 'functions.tsv', 'gaps.tsv',
            'link_symbols.txt', 'unlisted.bin', 'image_data.json'}
CASE = re.compile(r'\s*(\d+)/(\d+) Test\s+#(\d+): (\w+) [ .]+Passed\s+[\d.]+ sec')


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def ctest(text, fixtures):
    """No test count argument: every reviewed fixture must have its own successful result."""
    n = len(fixtures)
    summary = f'100% tests passed out of {n}'
    lines = text.splitlines()
    need(n and lines.count(summary) == 1, 'missing successful CTest summary')
    seen = set()
    for line in lines:
        if not re.search(r'Test\s+#', line):
            continue
        match = CASE.fullmatch(line)
        need(match and int(match[2]) == n and int(match[1]) == int(match[3]) == len(seen)+1 and
             match[4] in fixtures and match[4] not in seen, 'unexpected, duplicate or failed CTest case')
        seen.add(match[4])
    need(seen == fixtures, 'incomplete fixture results')
    return n


def python_cases(text):
    rows = re.findall(r'^Ran (\d+) tests? in [\d.]+s\n\nOK$', text, re.M)
    need(rows and len(rows) == text.count('Ran ') and not re.search('FAILED|Traceback|^ERROR|^FAIL:', text, re.M),
         'incomplete Python checks')
    return sum(map(int, rows))


def fixtures(files):
    return {Path(n).stem[5:] for n in files if n.startswith('tests/lift/') and n.endswith('.cpp')
            and Path(n).name.startswith('test_')}


def snapshot(destination, tests):
    paths = {tree.CMAKE, 'tools/lift/whole/host_imports.json', 'tools/lift/whole/services.tsv',
             'tools/ghidra_listing.py', 'tools/export_returns.py', 'tools/listing/shutdown.py',
             'tools/listing/owner_overlay.py', 'tools/listing/script_owners.py', 'tools/listing/backward.py',
             'tools/listing/player_method.py', 'tools/listing/gap_scan.py', 'tools/listing/gap_owners.py',
             'tools/listing/direct_gaps.py',
             'tools/listing/project_methods.py', 'tools/offline/pe_imports.py', 'tools/offline/checkpoints.tsv',
             'tests/link_regressions.py', 'tests/test_shutdown.py', 'tests/test_seal_snapshot.py'}
    paths.update(re.findall(r'^tests/test_\w+\.py$', tests, re.M))
    for base in ('tools/lift', 'tests/lift'):
        for path in (ROOT / base).rglob('*'):
            name = path.relative_to(ROOT).as_posix()
            if tree.SOURCE.fullmatch(name) or re.fullmatch(r'tools/lift/(?:\w+/)*\w+\.py', name):
                paths.add(name)
    result = {}
    for name in sorted(paths):
        src, out = local_file(ROOT, name), destination / name
        out.parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(src, out)
        result[name] = digest(out)
    return result


def bind(stats, files, reports, exe):
    audit, link, services = (reports[key] for key in ('audit', 'link', 'service-bindings'))
    need(audit['ok'] is True and stats['kinds'] == audit['kinds'] and
         stats['instructions'] == sum(stats['kinds'].values()) == audit['export']['instructions'] and
         stats['functions'] == audit['functions'] == link['functions'] and
         stats['instruction_bodies'] == link['operation_bodies'], 'source/link inventory mismatch')
    sealed = reports['register-proof']
    linked = services['linked']
    need(services['ok'] is True and sealed['ok'] is True and
         exe == link['sha256'] == linked['sha256'] == sealed['image_sha256'] and
         stats['local_effects'] == stats['kinds']['service'] == linked['service_calls'] == services['services'] and
         stats['blocks'] == link['blocks'] == linked['blocks'] and
         stats['verified_frame_edges'] == linked['typed_edges'] and
         linked['edges'] == stats['kinds']['call'] + stats['kinds']['initializer'] and
         len(sealed['linked']) == stats['kinds']['bind'] + stats['kinds']['invoke'], 'linked grant mismatch')
    image = reports['guest-image']
    need(image['ok'] is True and image['source_sha256'] == reports['linked-pages']['source_sha256'] == files['image_data.cpp']
         and image['metadata_sha256'] == files['image_data.json'], 'guest image mismatch')
    ctor = reports['constructors']
    need(ctor['authorized'] is False and ctor['roots'] == 1301 and not stats['offline_unlisted'] and
         services['cpp_stopped'] == '0x694da1' and reports['cold-controls']['controls'] > 0 and
         reports['startup']['entry_va'] == stats['entry'] == link['entry'] and
         reports['startup']['frontier']['truncated'] is False, 'incomplete startup or constructor review')
    if stats['kinds'].get('switch'):
        need(ctor.get('switches_sha256') == reports['sites-index'].get('switches_sha256') == files['switches.tsv'],
             'stale switch ledger')
    need(all(reports[key]['sites_sha256'] == files['sites.tsv'] for key in ('sites-index', 'cold-controls', 'constructors'))
         and reports['cold']['digests']['sites.tsv'] == files['sites.tsv'], 'stale startup ledger')


def fresh(path):
    need(not os.path.lexists(path), f'will not replace {path.name}')


def seal(root, sites):
    import generate

    root = root.resolve(strict=True)
    fresh(root / 'source')
    fresh(root / 'INDEX.json')
    generated = root / 'generated'
    check = root / 'checks'
    metadata = local_file(root, 'generated/generated.json')
    catalog = json.loads(metadata.read_bytes())
    files = catalog['files']
    need(files.keys() == tree.GENERATED | EVIDENCE and files['sites.tsv'] == sites, 'unexpected generation or sites')
    image = local_file(ROOT, 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    inputs = generate.generation_inputs(generate.EXPORT, image, ROOT / 'tools/offline/checkpoints.tsv')
    need(catalog['inputs'] == inputs and inputs['client'] == tree.IMAGE and inputs['functions'] == generate.FUNCTION_SHA
         and inputs['listing'] == generate.LISTING_SHA and inputs['policy'] == generate.CHECKPOINT_SHA,
         'generator or approved inputs changed')
    for name, pin in files.items():
        need(digest(local_file(generated, name)) == pin, 'changed generated file: ' + name)
    stats = json.loads((generated / 'program.json').read_bytes())
    reports = {path.stem: json.loads(local_file(check, path.name).read_bytes()) for path in check.glob('*.json')}
    binary = local_file(root, 'build/' + EXE)
    bind(stats, files, reports, digest(binary))
    need(reports['link']['bytes'] == binary.stat().st_size and stats['image'] == tree.IMAGE,
         'linked file size or client mismatch')
    need(Path(reports['service-bindings']['build_roots']['generated']).resolve() == generated and
         Path(reports['service-bindings']['build_roots']['runtime']).resolve() == ROOT / 'tools/lift', 'foreign build')
    tests = local_file(check, 'python.log').read_text(encoding='utf-8')
    base = reports['startup']['frontier']
    evidence = [metadata, local_file(root, 'build/skyrace-offline.map'), *sorted(check.glob('*.json')), *sorted(check.glob('*.log'))]
    integrity = {p.relative_to(root).as_posix(): digest(local_file(root, p.relative_to(root))) for p in evidence}
    integrity.update(('generated/' + n, files[n]) for n in ('program.json', 'sites.tsv', 'services.tsv', 'switches.tsv'))
    with TemporaryDirectory(dir=root) as tmp:
        source = Path(tmp) / 'source'
        copied = snapshot(source, tests)
        need(all(copied.get(name) == pin for name, pin in inputs['compiler'].items() if name.startswith('tools/')),
             'compiler changed during snapshot')
        result = {'input_sha256': tree.IMAGE, 'export': generate.EXPORT.relative_to(ROOT).as_posix(),
                  'program': {k: v for k, v in stats.items() if k not in ('sources', 'stops')},
                  'source_audit': reports['audit'], 'link': reports['link'],
                  'startup': {k: base[k] for k in ('states', 'truncated', 'first_stops')},
                  'tests': {'synthetic_cpp': ctest(local_file(check, 'ctest.log').read_text(), fixtures(copied)),
                            'python_cases': python_cases(tests)},
                  'warm': reports.get('warm'), 'source_snapshot': copied, 'integrity': integrity,
                  'live_clearance': False, 'observed_gameplay': False,
                  'scope': 'Static receipts and synthetic tests. No client launch by the sealer.'}
        list(tree.inventory(result, catalog))
        receipt = Path(tmp) / 'INDEX.json'
        receipt.write_text(json.dumps(result, indent=2, sort_keys=True) + '\n', encoding='ascii', newline='\n')
        pin = digest(receipt)
        source.rename(root / 'source')
        receipt.rename(root / 'INDEX.json')
    return {'index_sha256': pin, 'link': result['link']['sha256'], 'tests': result['tests'], 'live_clearance': False}


def compare(root, project, build, pin):
    root, project, build = (p.resolve(strict=True) for p in (root, project, build))
    need(build != root / 'build' and not project.is_relative_to(root) and not build.is_relative_to(project),
         'use separate source and build directories')
    index = read_record(local_file(root, 'INDEX.json'), pin)
    meta = 'generated/generated.json'
    catalog = read_record(local_file(root, meta), index['integrity'][meta])
    expected = {rel: sha for _, rel, sha in tree.inventory(index, catalog)}
    receipt = local_file(project, 'source-manifest.json')
    handoff = json.loads(receipt.read_bytes())
    need(handoff['snapshot_index_sha256'] == pin and handoff['live_clearance'] is False and
         handoff['space'] == catalog['space'] and handoff['files'] == expected, 'detached source manifest')
    need({p.relative_to(project).as_posix() for p in project.rglob('*') if not p.is_dir()} == expected.keys() | {receipt.name},
         'extra or missing source inputs')
    total = 0
    for name, sha in expected.items():
        path = local_file(project, name)
        need(digest(path) == sha, 'changed compiler input: ' + name)
        total += path.stat().st_size
    cache = local_file(build, 'CMakeCache.txt').read_text().replace('\\', '/').splitlines()
    need('CLIENT_SOURCE:PATH=' + project.as_posix() + '/generated' in cache and
         'CMAKE_HOME_DIRECTORY:INTERNAL=' + project.as_posix() + '/tools/lift' in cache, 'wrong CMake roots')
    log = local_file(build, 'checks/ctest.log')
    count = ctest(log.read_text(), fixtures(expected))
    link = local_file(build, 'checks/link.json')
    need(count == index['tests']['synthetic_cpp'] and json.loads(link.read_bytes()) == index['link'], 'different linked review')
    original, rebuilt = local_file(root, 'build/' + EXE), local_file(build, EXE)
    need(not rebuilt.samefile(original) and digest(rebuilt) == index['link']['sha256'] == digest(original),
         'not an independent matching rebuild')
    return {'snapshot_index': pin, 'source_receipt': digest(receipt), 'compile_inputs': len(expected),
            'input_bytes': total, 'ctest_log': digest(log), 'tests': count, 'static_link': digest(link),
            'exe_sha256': index['link']['sha256'], 'byte_length': rebuilt.stat().st_size,
            'independent_build_matched': True, 'live_clearance': False, 'observed_gameplay': False}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    commands = cli.add_subparsers(dest='command', required=True)
    create = commands.add_parser('seal')
    create.add_argument('snapshot', type=Path)
    create.add_argument('--sites-sha256', required=True)
    verify = commands.add_parser('compare')
    for arg in ('snapshot', 'source', 'build'):
        verify.add_argument(arg, type=Path)
    verify.add_argument('--index-sha256', required=True)
    args = cli.parse_args()
    try:
        report = (seal(args.snapshot, args.sites_sha256) if args.command == 'seal' else
                  compare(args.snapshot, args.source, args.build, args.index_sha256))
        print(json.dumps(report, indent=2))
    except (OSError, ValueError, TypeError, KeyError) as error:
        sys.exit(f'snapshot refused: {error}')
