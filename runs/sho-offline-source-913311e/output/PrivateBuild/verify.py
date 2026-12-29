"""Verify offline source-package membership, provenance and build isolation. No project tool is run."""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import stat
import sys

W45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
W49 = '8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
TOOL = 'review/query.py'
CAT = 'review/catalog.json'
REM = 'review/remaps.tsv'
SRC = 'source-manifest.json'
REMAP_PIN = '5571f8b9f208e70e364009ec00a79d897476a0a7990c2c3e0551b7bf548188dc'
QUERY_SOURCE = 'tools/lift/whole/query_source.py'
# Approved checkout reader was compared as bytes against the signed W49 tool (three insertion-only hunks).
QUERY_PIN = '9d1cd9305e0c6ab47305934f6cefef8dcfe150b2a704f61fb6cbc7496d3be215'
W50 = '382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5'
REPLACED = {CAT, TOOL}
ADDED = {REM}
# Four physical first-stop suffixes in the assignment, not a list of allowed edges.
SUFFIXES = tuple(tuple(('0x'+x) for x in row.split()) for row in (
    '6e76ca 6e76cd 6e76cf 6e76d6', '6e98b5 6e98b8 6e98ba 6e98c1',
    '6f1b04 6f1b07 6f1b09 6f1b10', '7090d3 7090d8 7090de 7090e5'))
TABLE_HEADER = 'pc owner cmp ja default load source_reg index_reg limit table remap targets selectors roots'.split()


def need(ok, message):
    if not ok:
        raise ValueError(message)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def valid_pin(value):
    need(isinstance(value, str) and re.fullmatch('[a-f0-9]{64}', value), 'malformed SHA-256')


def equal(a, b):
    # Normal dict equality considers 0 == False and 1 == True. Preserve JSON types.
    return json.dumps(a, sort_keys=True, allow_nan=False) == json.dumps(b, sort_keys=True, allow_nan=False)


def parse(raw):
    def unique(pairs):
        obj = dict(pairs)
        need(len(obj) == len(pairs), 'duplicate key in JSON')
        return obj
    return json.loads(raw, object_pairs_hook=unique)


def namesafe(name):
    need(isinstance(name, str) and all(re.fullmatch(r'[A-Za-z0-9_-][A-Za-z0-9 ._-]*', p)
         and not p.endswith(('.', ' ')) for p in name.split('/')), 'noncanonical package name: '+repr(name))


def local(path, directory):
    info = path.lstat()
    need(not (getattr(info, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT)
         and (stat.S_ISDIR(info.st_mode) if directory else stat.S_ISREG(info.st_mode)),
         'not an ordinary '+('directory: ' if directory else 'file: ')+str(path))
    return path


def rootpath(base, value):
    path = base/Path(value)
    need(path.absolute() == path.resolve(strict=True) and path.is_relative_to(base),
         'noncanonical, indirect, linked or nonlocal root: '+str(path))
    return local(path, True)


def inside(root, key):
    namesafe(key)
    path = root
    parts = key.split('/')
    for p in parts[:-1]:
        path = local(path/p, True)
    return local(path/parts[-1], False)


def pinned(root, key, pin):
    valid_pin(pin)
    raw = inside(root, key).read_bytes()
    need(sha(raw) == pin, 'digest mismatch: '+key)
    return raw


def digests(root, key, pin):
    return parse(pinned(root, key, pin))


def digestmap(mapping):
    need(type(mapping) is dict, 'expected a digest mapping')
    for key, pin in mapping.items():
        namesafe(key)
        valid_pin(pin)
    need(len(mapping) == len({s.casefold() for s in mapping}), 'case aliases in file map')
    return mapping


def physical(root, expected):
    """Deny undeclared entries before descent or opening; include empty/linked directories."""
    sizes = {}
    children = defaultdict(set)
    for key in expected:
        parts = key.split('/')
        for i, part in enumerate(parts):
            children['/'.join(parts[:i])].add(part)
    work = ['']
    while work:
        parent = work.pop()
        here = root/parent
        with os.scandir(here) as listing:
            actual = {e.name for e in listing}
        wanted = children[parent]
        need(actual == wanted, f'wrong directory membership {parent!r}: {sorted(actual ^ wanted)}')
        for name in sorted(actual):
            rel = (parent+'/' if parent else '')+name
            if rel in expected:
                file = local(here/name, False)
                with file.open('rb') as f:
                    size = os.fstat(f.fileno()).st_size
                    got = hashlib.file_digest(f, 'sha256').hexdigest()
                need(got == expected[rel], 'wrong physical bytes: '+rel)
                sizes[rel] = size
            else:
                local(here/name, True)
                work.append(rel)
    need(sizes.keys() == expected.keys(), 'incomplete physical project')
    return sizes


def source_plan(index, gen):
    # Data/test include fragments and recipe are inputs, independent of extension-only TU counts.
    out = {k:v for k,v in digestmap(index['source_snapshot']).items()
           if k == 'tools/lift/CMakeLists.txt' or Path(k).suffix in {'.cpp','.hpp','.inc'}}
    out.update({'generated/'+k:v for k,v in digestmap(gen['files']).items()
                if k == 'sources.cmake' or Path(k).suffix in {'.cpp','.hpp'}})
    need(all(k.startswith(('tools/lift/', 'tests/lift/', 'generated/')) for k in out), 'foreign source domain')
    return out


def snapshot(root, external):
    need(external == W45, 'not the approved snapshot index pin')
    idx = digests(root, 'INDEX.json', external)
    need(idx['live_clearance'] is False and idx['observed_gameplay'] is False, 'snapshot authority')
    genkey = 'generated/generated.json'
    gen = digests(root, genkey, idx['integrity'][genkey])
    need(gen['inputs']['client'] == idx['input_sha256'], 'generated reference image mismatch')
    plan = source_plan(idx, gen)
    for key, pin in gen['files'].items():
        measured(root, 'generated/'+key, pin)
    for key, pin in plan.items():
        if not key.startswith('generated/'):
            measured(root, 'source/'+key, pin)
    return idx, gen, plan


def measured(root, key, pin):
    valid_pin(pin)
    with inside(root, key).open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == pin, 'pinned input mismatch: '+key)
        return os.fstat(f.fileno()).st_size


def generator_inputs(base, idx, gen, plan):
    inputs = gen['inputs']
    members = digestmap(inputs['compiler'])
    export = idx['export']
    seeds = dict(client='Storm Hawks Sky Race/dev/game/sho.exe', functions=export+'/functions.tsv',
                 listing=export+'/indexed/sho.text.jsonl.gz', policy='tools/offline/checkpoints.tsv')
    need(set(inputs) == {'compiler', *seeds}, 'generator input schema changed')
    observers = {QUERY_SOURCE, 'tools/lift/whole/package_review.py', 'tools/lift/whole/review_remaps.py'}
    need(all(k.startswith(('tools/', 'runs/sho-')) for k in members) and
         observers.isdisjoint(members) and observers.isdisjoint(plan), 'unexpected generator dependency')
    totals = Counter()
    for key, pin in members.items():
        category = 'python' if key.endswith('.py') else 'tool_data' if key.startswith('tools/') else 'run_data'
        totals[category] += measured(base, key, pin)
    extra = {k:{'path':key, 'sha256':inputs[k], 'bytes':measured(base, key, inputs[k])} for k,key in seeds.items()}
    checkout = {k:v for k,v in plan.items() if not k.startswith('generated/')}
    for key,pin in checkout.items():
        measured(base,key,pin)
    return dict(active_inputs=len(members), active_input_bytes=sum(totals.values()), active_bytes_by_role=dict(totals),
                seed_inputs=extra, compile_checkout_files=len(checkout), snapshot_generated_files=len(gen['files']))


def project(root, catalog_pin, plan, space):
    cat = digests(root, CAT, catalog_pin)
    need(cat['source_manifest'] == MANIFEST, 'wrong compiler manifest anchor')
    mf = digests(root, SRC, MANIFEST)
    return assembly(cat, catalog_pin, mf, plan, space)


def assembly(cat, catalog_pin, mf, plan, space):
    payload = digestmap(cat['files'])
    scope = dict(schema=1, scope='static-source-review', observed_gameplay=False,
                 runtime_authority=False, linked_index=W45, source_manifest=MANIFEST)
    need(equal({k:v for k,v in cat.items() if k!='files'}, scope), 'catalog schema, scope or authority changed')
    expected_meta = dict(live_clearance=False, space=space, snapshot_index_sha256=W45,
                         scope='Private compile inputs only; no client launch or redistribution.')
    need(equal({k:v for k,v in mf.items() if k!='files'}, expected_meta), 'compiler authority changed')
    need(digestmap(mf['files']) == plan, 'source manifest differs from complete snapshot compile plan')
    files = {SRC:MANIFEST, CAT:catalog_pin, **plan, **{'review/'+k:v for k,v in payload.items()}}
    need(len(files) == len(plan)+len(payload)+2, 'overlapping manifests')
    return cat, files


def delta(before, after):
    add = after.keys()-before.keys()
    drop = before.keys()-after.keys()
    change = {k for k in before.keys() & after.keys() if before[k]!=after[k]}
    need(add == ADDED and not drop and change == REPLACED,
         f'wrong package delta: added={sorted(add)}, removed={sorted(drop)}, changed={sorted(change)}')
    return {'added':sorted(add), 'removed':sorted(drop), 'changed':sorted(change), 'identical':len(before)-len(change)}


def linked_sources(root, plan):
    # This deliberately recognizes the signed recipe's literal source lists only; no CMake evaluation.
    recipe = 'tools/lift/CMakeLists.txt'
    cmake = pinned(root, recipe, plan[recipe]).decode('ascii')
    need(cmake.count('include("${CLIENT_SOURCE}/sources.cmake")') == 1, 'missing generated recipe link')
    declaration = re.findall(r'add_executable\(skyrace-offline\s+([^)]*)\)', cmake)
    need(len(declaration)==1, 'client target declaration')
    fixed = declaration[0].split()
    need(fixed.pop() == '${WHOLE_SOURCES}' and all(re.fullmatch(r'whole/\w+\.cpp', k) for k in fixed),
         'unrecognized private target source')
    client = ['tools/lift/'+k for k in fixed]
    text = pinned(root, 'generated/sources.cmake', plan['generated/sources.cmake']).decode('ascii').splitlines()
    need(text[0] == 'set(WHOLE_SOURCES' and text[-1] == ')', 'generated source recipe changed')
    for line in text[1:-1]:
        m = re.fullmatch(r'  "\$\{CMAKE_CURRENT_LIST_DIR\}/([A-Za-z0-9_/]+\.cpp)"', line)
        need(m, 'indirect generated source or unexpected CMake command')
        client.append('generated/'+m[1])
    expected = {k for k in plan if k.endswith('.cpp') and not k.startswith('tests/')}
    need(set(client)==expected and len(set(client))==len(client), 'client compilation set differs from recipe')
    need(cmake.count('target_link_libraries(skyrace-offline PRIVATE lift)') == 1 and
         cmake.count('target_include_directories(skyrace-offline PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/whole" "${CLIENT_SOURCE}")') == 1 and
         cmake.count('target_include_directories(lift INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")') == 1,
         'client libraries/includes differ from pinned recipe')
    dirs = ('tools/lift/whole', 'generated', 'tools/lift')
    # Validate all transitive project headers; system-header names are only classified, not opened.
    work = list(client)
    seen, sys_headers, edges = set(), set(), set()
    for key in work:
        if key in seen:
            continue
        seen.add(key)
        raw = pinned(root, key, plan[key])
        need(not any(token in raw for token in (b'review/', b'review\\', b'query.py', b'remaps.tsv',
                 b'catalog.json', b'source-manifest.json')), 'literal review input reference in client source: '+key)
        for inc in re.finditer(rb'^[ \t]*#[ \t]*include[ \t]*([^\r\n]+)', raw, re.M):
            tok = inc[1].decode('ascii').strip()
            angle = re.fullmatch(r'<([A-Za-z0-9_.]+)>(?:\s*//.*)?', tok)
            quoted = re.fullmatch(r'"([A-Za-z0-9_./-]+)"(?:\s*//.*)?', tok)
            need(angle or quoted, 'nonliteral include in '+key)
            if angle:
                need(all(folder+'/'+angle[1] not in plan for folder in dirs), 'local file shadows system include')
                sys_headers.add(angle[1]); continue
            name = quoted[1]
            namesafe(name)
            search = (str(PurePosixPath(key).parent), *dirs)
            dest = next((folder+'/'+name for folder in search if folder+'/'+name in plan), None)
            need(dest and dest.startswith(('generated/','tools/lift/')), 'unbound or non-client header: '+name)
            edges.add((key, dest))
            if dest not in seen:
                work.append(dest)
    return dict(direct=len(fixed), generated=len(client)-len(fixed), translation_units=len(client),
                included_project_headers=len(seen)-len(client), quoted_include_edges=len(edges),
                external_header_names=sorted(sys_headers), client_tus=sorted(client),
                client_headers=sorted(seen-set(client)), recipes={k:plan[k] for k in (recipe,'generated/sources.cmake')})


def prior_boundary(root, cat, idx):
    files = cat['files']
    def record(name):
        return digests(root, 'review/'+name, files[name])
    held = {}
    for domain in ('methods','helpers','mixed'):
        group = record(domain+'/manifest.json')
        need(group['linked'] is False and group['runtime_authority'] is False, 'held source gained authority')
        sub = {k.removeprefix(domain+'/'):v for k,v in files.items()
               if k.startswith(domain+'/') and k!=domain+'/manifest.json'}
        need(sub == group['files'], 'held manifest differs from review payload: '+domain)
        held[domain] = {k:group[k] for k in ('linked','runtime_authority','scope','entries','rows','kernels','kinds')}
    for name in ('cold.json','constructors.json','startup.json'):
        need(files[name]==idx['integrity']['checks/'+name], 'control receipt differs from signed snapshot: '+name)
    startup = record('startup.json')
    ctor = record('constructors.json')
    need(ctor['authorized'] is False, 'constructor dispatch authorized')
    f = record('frontiers.json')
    need(f['linked_index']==W45 and f['runtime_authority'] is False and f['observed_gameplay'] is False,
         'named frontiers acquired authority')
    receipts = {row[-1]: {'suffix':row,'roots':set(),'owners':set()} for row in SUFFIXES}
    labels = 0
    for name, graph in f['roots'].items():
        for stop in graph['first_stops']:
            labels += 1
            pc = stop['va']
            if pc not in receipts:
                continue
            r = receipts[pc]
            need(tuple(stop['path'][-4:])==r['suffix'] and stop['path'][0]==name and stop['kind']=='stop' and
                 stop['cause']=='emitted-stop' and stop['reason']=='indirect-or-local-branch' and
                 stop['destination'] is None and not stop['target'] and name not in r['roots'],
                 'invalid named cut receipt at '+pc)
            r['roots'].add(name); r['owners'].add(stop['owner'])
    need(all(len(r['owners'])==1 and r['roots'] for r in receipts.values()), 'missing or ambiguous named cut')
    return receipts, dict(held=held, named_roots=len(f['roots']), first_stop_records=labels,
        cut_references={pc:len(r['roots']) for pc,r in receipts.items()},
        constructor_dispatch=ctor['dispatch_gate'], constructor_authorized=ctor['authorized'],
        startup_scope=startup['scope'], entry= startup['entry_va'], startup_cut_records=len(startup['frontier']['first_stops']),
        snapshot_live_clearance=idx['live_clearance'], observed_gameplay=idx['observed_gameplay'],
        historical_link={k:idx['link'][k] for k in ('entry','functions','blocks','operation_bodies','scope','sha256')},
        original_kinds=idx['program']['kinds'], generated_instruction_rows=idx['program']['instructions'])


def review_ledger(raw, receipts):
    # No lookup into the remap bytes or dword list. Compare labels, ownership, lengths and serialization only.
    lines = raw.decode('ascii').split('\n')
    need(lines[0]=='\t'.join(TABLE_HEADER) and lines[-1]=='' and len(lines)==len(receipts)+2, 'remap ledger framing')
    keys = sorted(receipts, key=lambda k:int(k,16))
    for pc, line in zip(keys, lines[1:-1], strict=True):
        row = dict(zip(TABLE_HEADER,line.split('\t'), strict=True)); r = receipts[pc]
        need((row['cmp'],row['ja'],row['load'],row['pc']) == r['suffix'] and row['owner'] in r['owners'], 'remap suffix/owner')
        need(row['roots'].split(',')==sorted(r['roots'],key=lambda k:int(k,16)), 'remap root contact set')
        for token in [*(row[k] for k in TABLE_HEADER[:11]), *row['targets'].split(',')]:
            need(re.fullmatch(r'0x(?:0|[1-9a-f][0-9a-f]*)', token), 'noncanonical address or literal')
        need(re.fullmatch(r'(?:[0-9a-f]{2})+',row['selectors']) and len(row['selectors'])//2==int(row['limit'],16)+1,
             'selector byte serialization')


def summary(args):
    base = Path(args.root).resolve(strict=True)
    old = rootpath(base, args.baseline)
    snap = rootpath(base, args.snapshot)
    need(args.baseline_sha==W49, 'not the externally approved prior catalog')
    idx, gen, plan = snapshot(snap, args.snapshot_sha)
    cat, files = project(old, W49, plan, gen['space'])
    sizes = physical(old, files)
    need(len(plan)==408 and len(cat['files'])==107 and len(files)==517 and sum(sizes[k] for k in plan)==195402100,
         'unexpected prior project totals')
    receipts, authority = prior_boundary(old, cat, idx)
    report = dict(phase='pre', snapshot=W45, baseline=W49, source_manifest=MANIFEST,
        generated_manifest=idx['integrity']['generated/generated.json'], original_image=idx['input_sha256'],
        compile_counts=dict(sorted(Counter(k.split('/')[0]+':'+Path(k).suffix for k in plan).items())),
        compile_files=len(plan), compile_bytes=sum(sizes[k] for k in plan),
        review_files=len(cat['files']), project_files=len(files), package_bytes=sum(sizes.values()),
        link_sources=linked_sources(old,plan), authority=authority, generator=generator_inputs(base,idx,gen,plan))
    # Project the final external pin from the old catalog and exactly two reviewed payload pins.
    # Do not inspect a candidate in preflight, or copy a catalog from it to define expectations.
    predicted, catalog_bytes = projection(cat, files, QUERY_PIN, REMAP_PIN)
    need(predicted[CAT]==W50, 'reviewed payloads do not reproduce the externally announced W50 catalog')
    query_size = measured(base, QUERY_SOURCE, QUERY_PIN)
    report['projected'] = dict(delta=delta(files,predicted), files=len(predicted), catalog_bytes=catalog_bytes,
        query_bytes=query_size, receipt_bytes=5961,
        project_bytes=sum(sizes.values())-sizes[CAT]-sizes[TOOL]+catalog_bytes+query_size+5961,
        changes={k:{'before':files.get(k),'after':predicted[k]} for k in sorted(REPLACED|ADDED)})
    if args.post is not None:
        need(args.post_sha == W50, 'different external post catalog than the reviewed projection')
        post = rootpath(base, args.post)
        after_cat, after = project(post, args.post_sha, plan, gen['space'])
        report['delta'] = delta(files, after)
        aligned(after, predicted)
        newsizes = physical(post, after)
        review_ledger(pinned(post,REM,after[REM]), receipts)
        report.update(phase='post', post=args.post_sha, post_files=len(after), post_review_files=len(after_cat['files']),
                      post_bytes=sum(newsizes.values()), changes={k:{'before':files.get(k),'after':after[k]} for k in sorted(REPLACED|ADDED)})
    if args.inventory:
        report['baseline_file_sha256'] = dict(sorted(files.items()))
        report['generator']['active_input_sha256'] = dict(sorted(gen['inputs']['compiler'].items()))
    return report


def projection(catalog, baseline_files, query_pin, remap_pin):
    files = {**catalog['files'], 'query.py':query_pin, 'remaps.tsv':remap_pin}
    raw = (json.dumps({**catalog,'files':files}, sort_keys=True, indent=2)+'\n').encode('ascii')
    return {**baseline_files, CAT:sha(raw), TOOL:query_pin, REM:remap_pin}, len(raw)


def aligned(after, projected):
    need(after == projected, 'different files than the independently projected package')


def cli():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','baseline-sha','snapshot','snapshot-sha'):
        parser.add_argument('--'+name, required=True)
    parser.add_argument('--post'); parser.add_argument('--post-sha'); parser.add_argument('--inventory', action='store_true')
    args = parser.parse_args()
    if (args.post is None) != (args.post_sha is None):
        parser.error('--post and --post-sha must be supplied together')
    try:
        print(json.dumps(summary(args), indent=2, sort_keys=True, allow_nan=False))
    except (ValueError, OSError, KeyError, TypeError, IndexError) as e:
        sys.exit('HOLD: '+str(e))


if __name__ == '__main__':
    cli()
