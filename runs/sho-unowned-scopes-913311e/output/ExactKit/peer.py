"""Compare independent filing evidence to ScopePack's ledger and result. No code imports."""
import argparse
from collections import Counter
from hashlib import sha256, file_digest
import json
from pathlib import Path
import re


def same(a, b, where):
    if a != b:
        raise ValueError(f'{where}: {a!r} != {b!r}')


def digest(path):
    with path.open('rb') as handle:
        return file_digest(handle, 'sha256').hexdigest()


def read(path):
    return json.loads(path.read_bytes())


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root', type=Path, required=True)
    cli.add_argument('--peer', type=Path, required=True)
    args = cli.parse_args()
    own = read(Path(__file__).with_name('evidence.json'))
    theirs = read(args.peer/'proof.json')
    w45 = args.root/'runs/sho-machine-fields-913311e'
    kit = args.root/'runs/sho-readable-913311e/project'
    baseline, report = own['baseline'], theirs['baseline']
    files = read(kit/'source-manifest.json')['files']
    parts = {f'review/{n}': p for n, p in read(kit/'review/catalog.json')['files'].items()}
    expected = {**files, **parts, 'source-manifest.json':own['source_manifest'], 'review/catalog.json':baseline['catalog']}
    for key, value in {'physical_bytes':baseline['bytes'], 'physical_dirs':baseline['directories'],
                       'physical_files':baseline['files'], 'review_payload_bytes':baseline['review']['bytes'],
                       'review_payloads':len(parts), 'source_bytes':baseline['compiler']['bytes'],
                       'source_files':len(files), 'source_extension_census':Counter(Path(n).suffix for n in files),
                       'source_prefix_census':Counter(n.split('/')[0] for n in files),
                       'root_source_manifest_sha256':own['source_manifest'], 'baseline_catalog_sha256':baseline['catalog'],
                       'expected_post_physical_files':own['predicted']['files'], 'unchanged_review_payloads_post':len(parts)-1,
                       'W45_compiler_receipts':dict(snapshot_index_sha256=own['snapshot'],
                           generated_receipt_sha256=digest(w45/'generated/generated.json'))}.items():
        same(report[key], value, key)
    old = args.root/'runs/sho-gap-methods-913311e/export/functions.tsv'
    published = kit/'review/functions.tsv'
    same(dict(original=digest(old), published=digest(published)), own['owners'], 'owner receipts')
    with old.open('rb') as a, published.open('rb') as b:
        for line, (before, after) in enumerate(zip(a,b,strict=True)):
            same(before.rstrip(b'\r\n'), b'\t'.join(after.split(b'\t')[:6]), f'owner row {line}')
    same(report['owners'], dict(own['owners'], rows=line), 'owner summary')
    ledger = args.peer/'file-delta.tsv'
    lines = ledger.read_text('ascii').splitlines()
    additions = {'review/'+n:item['sha256'] for n, item in own['expected'].items()}
    paths = set(expected) | set(additions)
    actions = Counter()
    for row in lines[1:]:
        name, action, basis, size, previous, future = row.split('\t')
        paths.remove(name)
        actions[action] += 1
        if name in additions:
            same((action,size,previous,future), ('add','','',additions[name]), name)
            continue
        same((size,previous), (str((kit/name).stat().st_size),expected[name]), name)
        if name in ('review/catalog.json', 'review/query.py'):
            same((action,future), ('replace',''), name)
        else:
            same((action,future), ('unchanged',previous), name)
            if name in files:
                parent = 'runs/sho-machine-fields-913311e/' + ('' if name.startswith('generated/') else 'source/')
                same(basis, parent+name, name+' W45 correspondent')
            elif name in parts:
                same(basis, 'W47 catalog files/'+name[7:], name+' evidence')
            else:
                same(basis, 'W47 root source manifest', name)
    same(paths, set(), 'unreported paths')
    same(actions, {'unchanged':512,'replace':2,'add':2}, 'operation counts')
    graph, cmake = theirs['compile_graph'], own['cmake']
    reach = dict(both_reached=cmake['shared'], offline_reached=cmake['client_literal_closure'],
                 synthetic_union_reached=cmake['test_literal_closure'],
                 manifested_but_not_transitively_reached=cmake['no_literal_reference'],
                 target_dependent_bindings=cmake['context_bindings'],
                 literal_directives_all_inputs=dict(angle=cmake['angle_includes'],quoted=cmake['quoted_includes']))
    same(graph['literal_include_reach'], reach, 'compiler include sets')
    same(graph['offline_generated'], cmake['generated_units'], 'generated units')
    same(graph['offline_authored'], cmake['client_units']-cmake['generated_units'], 'authored units')
    same(graph['cmake_sha256'], files['tools/lift/CMakeLists.txt'], 'CMake')
    same(graph['generated_cmake_sha256'], files['generated/sources.cmake'], 'CMake list')
    # Literal translation-unit / object / executable names in the historical text only.
    raw = (w45/'build/build.ninja').read_bytes()
    same(sha256(raw).hexdigest(),graph['ninja_text_sha256_corroborating'],'Ninja text')
    text = raw.decode('utf-8')
    obj = {}
    for artifact, source in re.findall(r'^build (\S+): CXX_COMPILER__\S+ (\S+)', text, re.M):
        match = re.search(r'/(tools/lift/.*|tests/lift/.*|generated/.*)\.cpp$',source)
        if not match or artifact in obj:
            raise ValueError(source)
        obj[artifact] = match[1]+'.cpp'
    same(len(obj), cmake['test_cases']+cmake['test_support_mentions']+cmake['client_units'], 'all inputs')
    same(len(obj), graph['all_compiler_edges'], 'peer edges')
    same(set(obj.values()), {n for n in files if n.endswith('.cpp')}, 'all translation units')
    links = re.findall(r'^build (\S+)\.exe: CXX_EXECUTABLE_LINKER__\S+ (.*)$', text, re.M)
    same(len(links)-1, graph['synthetic_executables'], 'test executable count')
    for binary, linked in links:
        units = [obj.pop(o) for o in linked.split()]
        if binary == 'skyrace-offline':
            same(len(units), graph['offline_unique_translation_units'], 'offline unit count')
            same(Counter(units), Counter(n for n in files if n.endswith('.cpp') and not n.startswith('tests/')), 'offline list')
        else:
            same([Path(n).stem for n in units if n.startswith('tests/')], [binary], 'synthetic test')
            same(any(n.startswith('generated/') for n in units), False, 'test isolation')
    same(obj, {}, 'unlinked objects')
    same(graph['detached_review_link_operands'], 0, 'review operands')
    data = theirs['derived_data']
    for n,v in own['expected'].items():
        same(v, data[n], n)
    for domain, ownrows in own['domains'].items():
        projected = data['contact_domains'][domain]
        same((projected['sites'], projected['contact_rows'], projected['kinds']),
             (ownrows['sites'], ownrows['contacts'], ownrows['kinds']), domain)
        if domain != 'active':
            dpath = 'review/'+domain+'/manifest.json'
            m = read(kit/dpath)
            same(report['detached_manifests'][domain], dict(linked=False, runtime_authority=False,
                 manifest_sha256=parts[dpath], scope=m['scope'],review_cpp_sha256=ownrows['detached_cpp']), domain)
    same(own['orphan_totals'], data['orphan_site_census'], 'vacant site totals')
    same(own['refusals'], data['orphan_stops'], 'preserved stops')
    same(own['nonordinary'], data['nonordinary_extent_rows'], 'nonordinary fragments')
    trial = read(args.root/'runs/sho-unowned-scopes-913311e/trial/index.json')
    same(theirs['trial_index_sha256'], own['trial'], 'trial index')
    same(theirs['trial_packets_sha256'], trial['packets'], 'trial packets')
    same(sum(map(len,trial['ranges'].values())), data['orphan_fragments'], 'fragment count')
    print(json.dumps(dict(peer='ScopePack', status='OK', compared=actions, ledger_sha256=digest(ledger),
                          owners=line, edges=graph['all_compiler_edges'], literal_includes=reach,
                          linked_targets=len(links), added=own['expected'], domains=len(own['domains']),
                          detached=len(report['detached_manifests']), refusal_kinds=len(own['refusals']),
                          nonordinary_extents=len(own['nonordinary'])), sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
