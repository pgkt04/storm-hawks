"""Independent W48/W49 static artifact comparison. No package code is loaded."""
import argparse
import ast
from collections import Counter
import csv
import hashlib
import json
from pathlib import Path, PurePosixPath
import posixpath
import re
import stat
import sys

H48 = 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
I45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
M45 = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
# RootGraphs and NamedCuts independently derived this same W45-based receipt.
F49 = '8105b8435b88743375897c4f9fa9c427b789829cef2fab853e4bfd551a3a2d88'
G45 = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
CAT, QUERY, NEW = 'review/catalog.json', 'review/query.py', 'review/frontiers.json'
MAN = 'source-manifest.json'
STATUS = {'entry': 997, 'unowned': 653, 'gap': 96, 'data': 97}
DOMAINS = ('active', 'methods', 'helpers', 'mixed')
SHA = re.compile(r'[0-9a-f]{64}\Z')
VA = re.compile(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})\Z')


def need(ok, message):
    if not ok:
        raise ValueError(message)


def canonical(obj):
    return (json.dumps(obj, ensure_ascii=True, sort_keys=True, separators=(',', ':'), allow_nan=False) + '\n').encode('ascii')


def strict_pairs(pairs):
    out = {}
    for key, value in pairs:
        need(key not in out, 'duplicate JSON key: ' + key)
        out[key] = value
    return out


def obj(raw):
    return json.loads(raw, object_pairs_hook=strict_pairs)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def hashfile(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def plain(path, directory=False):
    s = path.lstat()
    need(not (getattr(s, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT), 'linked directory or file: ' + str(path))
    need((stat.S_ISDIR if directory else stat.S_ISREG)(s.st_mode), 'not a plain local path: ' + str(path))
    return s.st_size


def project_dir(root, name):
    path = root / name
    need('..' not in path.parts and path == path.resolve(strict=True), 'not a direct project path')
    plain(path, True)
    return path


def inventory(root):
    files, dirs, folded, sizes = {}, set(), set(), {}
    def visit(directory):
        for path in directory.iterdir():
            key = path.relative_to(root).as_posix()
            need(key.casefold() not in folded, 'ambiguous path: ' + key)
            folded.add(key.casefold())
            s = path.lstat()
            if stat.S_ISDIR(s.st_mode):
                plain(path, True)
                dirs.add(key)
                visit(path)
            else:
                sizes[key] = plain(path)
                files[key] = hashfile(path)
    visit(root)
    return files, dirs, sizes


def sealed(root, name, pin):
    path = root / name
    need(path == path.resolve(strict=True), 'linked evidence: ' + name)
    plain(path)
    raw = path.read_bytes()
    need(sha(raw) == pin, 'unexpected sealed input: ' + name)
    return obj(raw)


def entry_dirs(paths):
    return {p.as_posix() for n in paths for p in PurePosixPath(n).parents if p != PurePosixPath('.')}


def compare_map(got, want, what):
    if got != want:
        missing = sorted(want.keys() - got.keys()); extra = sorted(got.keys() - want.keys())
        changed = sorted(k for k in got.keys() & want.keys() if got[k] != want[k])
        raise ValueError(f'{what}: missing={missing[:5]}, extra={extra[:5]}, changed={changed[:5]}')


def source_inputs(snapshot, pin):
    need(pin == I45, 'unexpected W45 receipt')
    idx = sealed(snapshot, 'INDEX.json', pin)
    need(idx['observed_gameplay'] is False and idx['live_clearance'] is False, 'source snapshot authority')
    need(idx['integrity']['generated/generated.json'] == G45, 'generated inventory not linked')
    gen = sealed(snapshot, 'generated/generated.json', G45)
    source = {k:v for k,v in idx['source_snapshot'].items() if k == 'tools/lift/CMakeLists.txt' or k.endswith(('.cpp','.hpp','.inc'))}
    generated = {'generated/'+k:v for k,v in gen['files'].items() if k.endswith(('.cpp','.hpp','.cmake'))}
    need(len(source) == 311 and len(generated) == 97 and not source.keys() & generated.keys(), 'source set')
    return source | generated, gen['files']['functions.tsv']


def cmake_closure(source, listing, project):
    lines = listing.splitlines()
    need(lines[:1] == ['set(WHOLE_SOURCES'] and lines[-1:] == [')'], 'generated CMake scope')
    inferred = []
    for line in lines[1:-1]:
        m = re.fullmatch(r'\s*"\$\{CMAKE_CURRENT_LIST_DIR\}/((?:[a-z0-9_]+/)?[a-z0-9_]+\.cpp)"', line)
        need(m is not None, 'nonliteral generated input: ' + line)
        inferred.append('generated/' + m[1])
    want = {n for n in source if n.startswith('generated/') and n.endswith('.cpp')}
    need(set(inferred) == want and len(inferred) == len(want), 'generated build source closure differs')
    definitions = re.findall(r'add_executable\(skyrace-offline\s+([^)]*)\)', project)
    need(len(definitions) == 1, 'offline target definition')
    words = definitions[0].split()
    need(words.count('${WHOLE_SOURCES}') == 1 and 'include("${CLIENT_SOURCE}/sources.cmake")' in project, 'unbound generated input')
    host = ['tools/lift/'+w for w in words if w != '${WHOLE_SOURCES}']
    need(len(host) == 6 and len(set(host)) == 6 and all(n in source and n.startswith('tools/lift/whole/') and n.endswith('.cpp') for n in host), 'native target closure differs')
    # The physical CMake bytes must already equal the index-linked source-manifest pins.
    need(not re.search(r'(?im)^\s*(?:target_sources\(skyrace-offline\b|[^#\n]*(?:["/ ]review/|\bGLOB(?:_RECURSE)?\b))', project), 'extra offline target source rule')
    return sorted(host + inferred)


def local_include_closure(project, sources, translation_units):
    # Literal includes from all branches, not conditional preprocessing. Angle
    # headers are external only if no project search directory supplies them.
    search = ['tools/lift/whole', 'generated', 'tools/lift']
    directives = re.compile(rb'(?m)^[ \t]*#[ \t]*include[ \t]*([^\r\n]*)')
    token = re.compile(rb'(?:"([A-Za-z0-9._/-]+)"|<([A-Za-z0-9._/-]+)>)(?:[ \t]*(?://.*)?)?')
    pending = set(translation_units); seen = set(); local = external = 0
    while pending:
        n = pending.pop(); seen.add(n)
        for raw in directives.finditer((project/n).read_bytes()):
            h = token.fullmatch(raw[1]); need(h is not None,'nonliteral include in '+n)
            dirs = [posixpath.dirname(n), *search] if h[1] else search
            name = (h[1] or h[2]).decode('ascii')
            matches = {rel for d in dirs if (rel:=posixpath.normpath(posixpath.join(d,name))) in sources}
            if not matches and h[2]:
                external += 1
                continue
            need(len(matches)==1, 'unknown or ambiguous local include: '+n+': '+name)
            (found,) = matches; local += 1
            if found not in seen:
                pending.add(found)
    need(not any(p.startswith(('review/','tests/')) for p in seen), 'review or test enters client source closure')
    return dict(files=len(seen), local_includes=local, external_include_directives=external, sorted_paths_sha256=sha(canonical(sorted(seen))))


def read_rows(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def physical_labels(path):
    """Literal table labels and row counts only. Never follow an edge."""
    entries, kinds, edge_count, frames = set(), Counter(), 0, Counter()
    block_digest, edge_digest = hashlib.sha256(), hashlib.sha256()
    label = rb'0x[0-9a-f]+'
    block = re.compile(rb'\{('+label+rb'),'+label+rb',('+label+rb'),&(fn|part|orphan)_([0-9a-f]{8})\},')
    edge = re.compile(rb'\{'+label+rb','+label+rb','+label+rb'(?:,FrameAction::(open|close),[0-9]+,'+label+rb','+label+rb')?\},')
    with path.open('rb') as lines:
        for line in lines:
            if line.rstrip() == b'static constinit const Block blocks[] = {':
                break
        else:
            raise ValueError('missing physical block table')
        for line in lines:
            raw = line.rstrip(b'\r\n')
            if raw == b'};':
                break
            m = block.fullmatch(raw)
            need(m is not None, 'nonliteral block label')
            pc, owner, kind, symbol = m.groups()
            need(pc == hex(int(symbol,16)).encode() and (kind == b'fn') == (owner == pc) and (kind == b'orphan') == (owner == b'0x0'), 'physical owner label mismatch')
            kinds[kind.decode()] += 1
            if kind == b'fn':
                entries.add(pc.decode())
            block_digest.update(line)
        h = re.fullmatch(rb'static constinit const std::array<CallEdge,([0-9]+)> edges\{\{',next(lines,b'').rstrip())
        need(h is not None,'missing physical edge table')
        for line in lines:
            raw=line.rstrip(b'\r\n')
            if raw == b'}};':
                break
            e = edge.fullmatch(raw)
            need(e is not None,'nonliteral physical call tuple')
            if e[1] is not None:
                frames[e[1].decode()] += 1
            edge_digest.update(line); edge_count += 1
        need(edge_count == int(h[1]) and next(lines,b'').rstrip() == b'static constinit const Program client{0x694faa,blocks,edges};', 'program binding/edge count')
    need(kinds == {'fn':34277,'orphan':9674,'part':1870} and len(entries)==34277, 'physical label receipt differs')
    return entries, dict(block_classes=dict(kinds), block_rows_sha256=block_digest.hexdigest(), call_tuples=edge_count, framed_calls=dict(frames), call_rows_sha256=edge_digest.hexdigest(), original_static_entry='0x694faa')


def eligible(project, original_fn_pin, files):
    need(files['review/functions.tsv'] == original_fn_pin, 'physical function inventory not W45')
    entries = {hex(int(r['entry_va'], 16)) for r in read_rows(project/'review/functions.tsv')}
    named, types = set(), set()
    for r in read_rows(project/'review/labels.tsv'):
        named.add(r['target'])
        if r['role'] == 'type':
            types.add(r['target'])
    by_status = {}; counts = Counter()
    for r in read_rows(project/'review/targets.tsv'):
        k, status = r['target'], r['status']
        need(k not in by_status and VA.fullmatch(k), 'duplicate or noncanonical target: ' + k)
        by_status[k] = status
        counts[status] += 1
        if status == 'entry':
            need(r['owner'] == k and r['active'], 'unowned or detached entry')
    need(named == set(by_status) and counts == STATUS and len(entries) == 34277, 'baseline named coverage')
    physical, physical_receipt = physical_labels(project/'generated/program.cpp')
    need(physical == entries,'physical fn labels and W45 function list diverge')
    roots = named & entries
    need(roots == {k for k,s in by_status.items() if s == 'entry'}, 'original entries differ from named roots')
    need(types == {k for k,s in by_status.items() if s == 'data'}, 'type-data role falsely conferred upon a target')
    return roots, physical_receipt


def reader_domains(raw):
    # Syntax only: never import, compile to a code object, or run the supplied reader.
    decl = [n.value for n in ast.parse(raw).body if isinstance(n, ast.Assign) and any(isinstance(t, ast.Name) and t.id == 'DOMAINS' for t in n.targets)]
    need(len(decl) == 1 and isinstance(decl[0], (ast.Tuple, ast.List)), 'physical reader domains declaration')
    need(all(isinstance(e, ast.Constant) for e in decl[0].elts) and tuple(e.value for e in decl[0].elts) == DOMAINS, 'frontier became a physical source domain')


def catalog(project, pin, compiled, expected_files, ids):
    files, dirs, sizes = inventory(project)
    need(files.get(CAT) == pin and files.get(MAN) == M45, 'tree root receipt mismatch')
    meta = obj((project/CAT).read_bytes()); manifest = obj((project/MAN).read_bytes())
    need(set(meta) == {'schema','scope','source_manifest','linked_index','observed_gameplay','runtime_authority','files'} and type(meta['schema']) is int and meta['schema'] == 1 and meta['scope'] == 'static-source-review' and meta['source_manifest'] == M45 and meta['linked_index'] == I45 and meta['runtime_authority'] is False and meta['observed_gameplay'] is False, 'catalog scope or authority')
    need(manifest['snapshot_index_sha256'] == I45 and manifest['live_clearance'] is False, 'source manifest scope')
    compare_map(manifest['files'], compiled, 'snapshot-to-compiler closure')
    need(len(meta['files']) == ids and len(files) == expected_files, 'project or review cardinality')
    want = {MAN:M45,CAT:pin, **compiled, **{'review/'+k:v for k,v in meta['files'].items()}}
    compare_map(files, want, 'physical tree vs manifests')
    need(dirs == entry_dirs(want), 'extra or missing directory')
    need(sum(sizes[k] for k in compiled) == 195402100, 'compiler-input byte count')
    reader_domains((project/QUERY).read_bytes())
    return files, meta, sizes


def delta(old, new):
    need(new.keys()-old.keys() == {NEW}, 'only review/frontiers.json may be added')
    need(not old.keys()-new.keys(), 'W48 path removed')
    changed = {k for k in old if new[k] != old[k]}
    need(changed == {CAT,QUERY}, 'wrong changed paths: '+str(sorted(changed)))
    return len(old)-len(changed)


def catalog_delta(before, after):
    fixed = {k:v for k,v in before.items() if k != 'files'}
    need(canonical(fixed) == canonical({k:v for k,v in after.items() if k != 'files'}), 'changed catalog envelope')
    a, b = before['files'], after['files']
    need(b.keys()-a.keys() == {'frontiers.json'} and not a.keys()-b.keys() and {k for k in a if a[k]!=b[k]} == {'query.py'}, 'wrong catalog payload delta')


def frontier_bytes(raw, roots):
    f = obj(raw)
    need(raw == canonical(f), 'frontier is not canonical ASCII JSON with one LF')
    expect = dict(schema=1, scope='named-static-frontiers', linked_index=I45, runtime_authority=False, observed_gameplay=False)
    need(canonical({k:v for k,v in f.items() if k!='roots'}) == canonical(expect), 'wrong frontier scope or authority')
    reports = f['roots']; need(type(reports) is dict and set(reports) == roots, 'not the exact independently derived original named entry set')
    for root, r in reports.items():
        need(set(r) == {'states','max_states','max_depth','truncated','cut_edges','first_stops'}, 'unexpected report fields')
        need(type(r['states']) is int and 0 < r['states'] <= 2000 and r['max_states'] == 2000 and r['max_depth'] == 32 and type(r['max_states']) is int and type(r['max_depth']) is int, 'report bounds')
        cuts = r['cut_edges']; need(type(cuts) is dict and set(cuts) <= {'depth','states'} and all(type(n) is int and n>0 for n in cuts.values()) and r['truncated'] is bool(cuts), 'truncation mismatch')
        need(type(r['first_stops']) is list, 'non-list stops')
        for i, stop in enumerate(r['first_stops'],1):
            path = stop['path']
            need(type(stop['rank']) is int and stop['rank']==i and type(stop['steps']) is int and type(path) is list and len(path) == stop['steps']+1 and path and path[0]==root and path[-1]==stop['va'] and all(isinstance(p,str) and VA.fullmatch(p) for p in path), 'invalid ranked path envelope')
    return len(reports)


def main():
    q = argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','snapshot'):
        q.add_argument('--'+name,type=Path,required=True)
    q.add_argument('--post',type=Path)
    for name in ('baseline','snapshot','post'):
        q.add_argument('--'+name+'-sha',required=name!='post')
    args = q.parse_args()
    need(bool(args.post) == bool(args.post_sha), 'supply both post arguments')
    need(args.baseline_sha == H48, 'unexpected W48 catalog receipt')
    root=args.root.resolve(strict=True); base=project_dir(root,args.baseline); snap=project_dir(root,args.snapshot)
    source, fn_pin = source_inputs(snap,args.snapshot_sha)
    files, meta, sizes = catalog(base,H48,source,516,106)
    build=cmake_closure(source,(base/'generated/sources.cmake').read_text(encoding='ascii'),(base/'tools/lift/CMakeLists.txt').read_text(encoding='ascii'))
    roots, physical=eligible(base,fn_pin,files)
    out = dict(baseline_catalog=H48, snapshot_index=I45, baseline_tree_sha256=sha(canonical(files)), baseline_files=len(files), baseline_bytes=sum(sizes.values()), compiler_files=len(source), compiler_bytes=sum(sizes[n] for n in source), cmake_units=len(build), cmake_list_sha256=sha(canonical(build)), cmake_native=[n for n in build if n.startswith('tools/')], review_cpp_outside_build=sorted(n for n in files if n.startswith('review/') and n.endswith('.cpp')), review_files=len(meta['files']), named_status=STATUS, roots=len(roots), roots_sha256=sha(canonical(sorted(roots))), live_clearance=False, runtime_authority=False, observed_gameplay=False)
    out['static_program'] = physical
    out['literal_client_include_closure'] = local_include_closure(base,source,build)
    out['fixed_authority_inputs'] = {k:files[k] for k in ('generated/program.cpp','generated/sources.cmake','tools/lift/CMakeLists.txt','tools/lift/whole/program.cpp','tools/lift/whole/service.cpp','review/targets.tsv','review/services.tsv','review/startup.json','review/switches.tsv')}
    if args.post:
        need(SHA.fullmatch(args.post_sha) and args.post_sha != H48, 'expected independent new post SHA-256')
        post=project_dir(root,args.post); after, cat, post_sizes=catalog(post,args.post_sha,source,517,107)
        held=delta(files,after); catalog_delta(meta,cat)
        need(held==514, 'retained paths')
        need(after[NEW] == F49, 'frontier differs from the two independent static reconstructions')
        n=frontier_bytes((post/NEW).read_bytes(),roots)
        out.update(post_catalog=args.post_sha, post_files=len(after), post_bytes=sum(post_sizes.values()), post_tree_sha256=sha(canonical(after)), unchanged_files=held, replacements={k:(files[k],after[k]) for k in (CAT,QUERY)}, added={NEW:after[NEW]}, post_roots=n)
    print(json.dumps(out,sort_keys=True,indent=2))


if __name__=='__main__':
    try:
        main()
    except (ValueError,TypeError,KeyError,IndexError,OSError,SyntaxError) as e:
        sys.exit('RouteTree refused: '+str(e))
