"""Check the sealed source/review split. Read only; never load the reader or compile a unit."""
import argparse
from collections import Counter
import csv
import hashlib
import json
import os
from pathlib import Path
import posixpath
import re
import stat


I45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
H48 = 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
SOURCE = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
# Independently authored graph receipts: NamedCuts, RootGraphs, CallerSteps.
GRAPH = '8105b8435b88743375897c4f9fa9c427b789829cef2fab853e4bfd551a3a2d88'
# Static inspection of the authored tools/lift/whole/query_source.py delta.
READER = '4ab0ad336bf54d5d096684e8794996d6627075a0f6709bd2c94594be6e01fa14'
CAT = 'review/catalog.json'
MAN = 'source-manifest.json'
CMAKE = 'tools/lift/CMakeLists.txt'
GEN = 'generated/sources.cmake'
REPLACED = {CAT, 'review/query.py'}
ADDED = {'review/frontiers.json'}


def require(ok, why):
    if not ok:
        raise ValueError(why)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def compact(obj):
    return (json.dumps(obj, sort_keys=True, separators=(',', ':'))+'\n').encode('ascii')


def catalog_bytes(obj):
    return (json.dumps(obj, sort_keys=True, indent=2)+'\n').encode('ascii')


def plain(path, directory=False):
    info = path.lstat()
    kind = stat.S_ISDIR if directory else stat.S_ISREG
    require(kind(info.st_mode) and not getattr(info, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT,
            'linked or irregular item '+str(path))
    return info


def pinned(path, pin):
    plain(path)
    require(path.resolve(strict=True) == path.absolute(), 'indirect input '+str(path))
    raw = path.read_bytes()
    require(sha(raw) == pin, 'wrong receipt '+str(path))
    return raw


def inventory(folder):
    """Collect physical files first, never open a path supplied by an unchecked catalog."""
    plain(folder, True)
    require(folder.absolute() == folder.resolve(strict=True), 'indirect tree')
    digests, sizes, dirs = {}, {}, set()
    work = [folder]
    while work:
        for path in work.pop().iterdir():
            name = path.relative_to(folder).as_posix()
            if path.is_dir():
                plain(path, True)
                dirs.add(name)
                work.append(path)
            else:
                info = plain(path)
                require(info.st_nlink == 1, 'shared project file '+name)
                sizes[name] = info.st_size
                with path.open('rb') as stream:
                    digests[name] = hashlib.file_digest(stream, 'sha256').hexdigest()
    expected_dirs = {name[:i] for name in digests for i, c in enumerate(name) if c == '/'}
    require(dirs == expected_dirs, 'unlisted directory')
    return digests, sizes


def snapshot(root):
    idx = json.loads(pinned(root/'INDEX.json', I45))
    gen = json.loads(pinned(root/'generated/generated.json', idx['integrity']['generated/generated.json']))
    require(idx['observed_gameplay'] is False and idx['live_clearance'] is False and
            idx['input_sha256'] == gen['inputs']['client'] and idx['source_audit']['ok'] is True, 'W45 scope')
    source = {f: pin for f, pin in idx['source_snapshot'].items()
              if f == CMAKE or f.endswith(('.cpp', '.hpp', '.inc'))}
    source.update(('generated/'+f, pin) for f, pin in gen['files'].items() if f.endswith(('.cmake', '.hpp', '.cpp')))
    for f, pin in source.items():
        pinned(root/(f if f.startswith('generated/') else 'source/'+f), pin)
    review = {f: gen['files'][f] for f in ('functions.tsv', 'services.tsv', 'gaps.tsv', 'switches.tsv')}
    review.update((f, idx['integrity']['checks/'+f]) for f in ('startup.json', 'cold.json', 'constructors.json'))
    for f, pin in review.items():
        pinned(root/('checks' if f.endswith('.json') else 'generated')/f, pin)
    return source, review, gen['space'], idx['program']


def units(cmake, generated, files):
    # Explicit CMake list grammar of the pinned project, not a CMake interpreter.
    match = re.fullmatch(r'set\(WHOLE_SOURCES\s+((?:"\$\{CMAKE_CURRENT_LIST_DIR\}/[a-z0-9_/]+\.cpp"\s+)+)\)\s*', generated)
    require(match and 'review/' not in cmake, 'CMake source list')
    gen = ['generated/'+s for s in re.findall(r'\}/([^"\s]+)"', match[1])]
    target = re.findall(r'add_executable\(skyrace-offline\s+([^)]*)\)', cmake)
    require(len(target) == 1 and 'include("${CLIENT_SOURCE}/sources.cmake")' in cmake, 'client source selection')
    words = target[0].split()
    require(words[-1] == '${WHOLE_SOURCES}', 'generated source variable')
    native = ['tools/lift/'+s for s in words[:-1]]
    selected = native + gen
    expected = {f for f in files if f.startswith(('tools/', 'generated/')) and f.endswith('.cpp')}
    require(len(selected) == len(set(selected)) and set(selected) == expected, 'client unit closure')
    return set(selected)


def includes(root, source, starts):
    work, seen = list(starts), set(starts)
    local = external = 0
    while work:
        f = work.pop()
        data = (root/f).read_bytes()
        for token in re.findall(rb'#\s*include\s*([^\r\n]+)', data):
            if re.fullmatch(rb'<[a-zA-Z0-9_.]+>', token):
                external += 1
                continue
            name = re.fullmatch(rb'"([a-zA-Z0-9_./]+)"(?:\s*//.*)?', token)
            require(name, 'nonliteral include in '+f)
            local += 1
            for directory in (posixpath.dirname(f), 'tools/lift/whole', 'generated', 'tools/lift'):
                dependency = posixpath.normpath(directory+'/'+name[1].decode('ascii'))
                if dependency in source:
                    require(dependency.startswith(('tools/', 'generated/')), 'nonclient include')
                    if dependency not in seen:
                        seen.add(dependency)
                        work.append(dependency)
                    break
            else:
                raise ValueError('include outside compiler input set: '+str(token))
    return dict(files=len(seen), quoted=local, external=external, paths_sha256=sha(compact(sorted(seen))))


def rows(path):
    with path.open(encoding='utf-8', newline='') as stream:
        yield from csv.DictReader(stream, delimiter='\t')


def eligible(labels, entries, locators):
    named = set(labels)
    roots = named & entries
    require(named == locators.keys(), 'missing/extra named locator')
    for va, r in locators.items():
        require(hex(int(va, 16)) == va, 'noncanonical VA')
        active = bool(r['active'])
        detached = any(r[k] for k in ('methods', 'helpers', 'mixed'))
        require(not (active and detached), 'ambiguous source')
        status = 'entry' if va in roots else 'unowned' if active else 'gap' if detached else 'data'
        require(r['status'] == status and r['owner'] == (va if va in roots else '') and
                (va not in roots or active), 'wrong named classification '+va)
    return roots


def domain(root, program):
    review = root/'review'
    original = [hex(int(r['entry_va'], 16)) for r in rows(review/'functions.tsv')]
    entries = set(original)
    require(len(entries) == len(original) == program['functions'], 'original entries')
    data = (root/'generated/program.cpp').read_bytes()
    block = re.findall(rb'^\{(0x[0-9a-f]+),0x[0-9a-f]+,(0x[0-9a-f]+),&fn_([0-9a-f]{8})\},$', data, re.M)
    require(len(block) == len(entries) and all(pc == owner == hex(int(fn, 16)).encode() for pc, owner, fn in block)
            and {pc.decode() for pc, _, _ in block} == entries, 'linked entry labels')
    labels = [r['target'] for r in rows(review/'labels.tsv')]
    table = list(rows(review/'targets.tsv'))
    locators = {r['target']: r for r in table}
    require(len(table) == len(locators), 'repeated locator')
    roots = eligible(labels, entries, locators)
    classes = Counter(r['status'] for r in table)
    require(classes == dict(entry=997, unowned=653, gap=96, data=97), 'named partition')
    return roots, dict(original_entries=len(entries), labels=len(labels), named=len(table), statuses=classes,
                       root_array_sha256=sha(compact(sorted(roots))))


def frontier(data, roots):
    obj = json.loads(data)
    require(compact(obj) == data, 'noncanonical frontier bytes')
    graphs = obj.pop('roots')
    require(compact(obj) == compact(dict(linked_index=I45, schema=1, scope='named-static-frontiers',
                                        observed_gameplay=False, runtime_authority=False)), 'frontier authority')
    require(graphs.keys() == roots, 'frontier domain')
    counts = Counter()
    for va, g in graphs.items():
        require(g.keys() == {'max_states', 'max_depth', 'states', 'cut_edges', 'truncated', 'first_stops'} and
                g['max_states'] == 2000 and g['max_depth'] == 32 and type(g['states']) is int and
                1 <= g['states'] <= g['max_states'] and g['truncated'] is bool(g['cut_edges']) and
                g['cut_edges'].keys() <= {'depth', 'states'} and
                all(type(n) is int and n > 0 for n in g['cut_edges'].values()), 'report shape '+va)
        counts['states'] += g['states']
        counts['truncated'] += g['truncated']
        counts['cuts'] += len(g['first_stops'])
        for rank, stop in enumerate(g['first_stops'], 1):
            path = stop['path']
            require(path and path[0] == va and path[-1] == stop['va'] and len(path) == stop['steps']+1 and
                    stop['rank'] == rank and len(stop['pending_resumes']) <= g['max_depth'], 'path envelope '+va)
    return counts


def delta(before, after):
    changes = {p for p in before.keys() & after.keys() if before[p] != after[p]}
    require(not before.keys()-after.keys() and changes == REPLACED and after.keys()-before.keys() == ADDED,
            'unauthorized file change')
    return dict(identical=len(before)-len(changes), replaced=sorted(changes), added=sorted(ADDED))


def project(before, catalog, reader, graph):
    expected = dict(catalog, files=dict(catalog['files'], **{'query.py': reader, 'frontiers.json': graph}))
    return {**before, CAT: sha(catalog_bytes(expected)), 'review/query.py': reader, 'review/frontiers.json': graph}


def exact(actual, expected):
    require(actual == expected, 'unexpected path or digest: '+str(sorted(actual.keys() ^ expected.keys()) or
            [p for p in expected if actual.get(p) != expected[p]]))


def verify(args):
    require(args.baseline_sha == H48 and args.snapshot_sha == I45, 'unexpected predecessor or origin')
    root = args.root.absolute()
    base = root/args.baseline
    sources, reviews, space, program = snapshot(root/args.snapshot)
    before, sizes = inventory(base)
    require(before[MAN] == SOURCE and before[CAT] == H48, 'manifest anchors')
    manifest = json.loads((base/MAN).read_bytes())
    require(manifest['files'] == sources and manifest['live_clearance'] is False and
            manifest['snapshot_index_sha256'] == I45 and manifest['space'] == space, 'compiler boundary')
    catalog = json.loads((base/CAT).read_bytes())
    require(catalog['runtime_authority'] is False and catalog['observed_gameplay'] is False and
            catalog['linked_index'] == I45 and catalog['source_manifest'] == SOURCE and
            reviews.items() <= catalog['files'].items(), 'review metadata')
    expected = {**sources, MAN: SOURCE, CAT: H48}
    expected.update(('review/'+f, pin) for f, pin in catalog['files'].items())
    exact(before, expected)
    for d in ('methods', 'helpers', 'mixed'):
        info = json.loads((base/'review'/d/'manifest.json').read_bytes())
        require(info['runtime_authority'] is False and info['linked'] is False and
                all(before['review/'+d+'/'+k] == v for k, v in info['files'].items()), 'detached review '+d)
    selected = units((base/CMAKE).read_text('ascii'), (base/GEN).read_text('ascii'), sources)
    closure = includes(base, sources, selected)
    roots, classification = domain(base, program)
    compiler_bytes = sum(sizes[name] for name in sources)
    require(len(before) == 516 and len(sources) == 408 and compiler_bytes == 195402100, 'original size')
    projected = project(before, catalog, READER, GRAPH)
    result = dict(baseline_catalog=H48, snapshot_index=I45, source_manifest=SOURCE, files=len(before),
                  bytes=sum(sizes.values()), baseline_tree_sha256=sha(compact(before)), compiler_files=len(sources),
                  compiler_bytes=compiler_bytes, client_units=len(selected), units_sha256=sha(compact(sorted(selected))),
                  client_includes=closure, domain=classification, projected_catalog=projected[CAT],
                  projected_tree_sha256=sha(compact(projected)), projected_delta=delta(before, projected),
                  projected_files=len(projected), reviewed_reader=READER, derived_frontier=GRAPH,
                  live_clearance=False, observed_gameplay=False, runtime_authority=False)
    if args.post is not None:
        require(args.post_sha == projected[CAT], 'external digest differs from reconstructed catalog')
        after, lengths = inventory(root/args.post)
        changes = delta(before, after)
        exact(after, projected)
        counts = frontier((root/args.post/'review/frontiers.json').read_bytes(), roots)
        result['post'] = dict(files=len(after), bytes=sum(lengths.values()), catalog=after[CAT],
                              tree_sha256=sha(compact(after)), delta=changes, frontier=counts)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--baseline', type=Path, required=True)
    parser.add_argument('--baseline-sha', required=True)
    parser.add_argument('--snapshot', type=Path, required=True)
    parser.add_argument('--snapshot-sha', required=True)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--post-sha')
    args = parser.parse_args()
    if (args.post is None) != (args.post_sha is None):
        parser.error('supply both --post and --post-sha')
    try:
        print(json.dumps(verify(args), sort_keys=True, indent=2))
    except (ValueError, OSError, KeyError, TypeError) as exc:
        parser.error(str(exc))


if __name__ == '__main__':
    main()
