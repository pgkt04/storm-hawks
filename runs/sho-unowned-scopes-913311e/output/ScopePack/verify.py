"""Static file correspondence only. Does not import the package or run its reader/build."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import hashlib
import json
import mmap
import os
import posixpath
from pathlib import Path
import re
import stat
import sys
import tempfile

BASE_PIN = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
MAN_PIN = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
TRIAL_PIN = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
INDEX_PIN = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
GEN_PIN = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
PACKET_PIN = '72e30269c57600b33b90ecb6d15264a8b9fad6165614a80f9869ec95fc06d5dd'
TARGET_PIN = 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a'
W45 = 'runs/sho-machine-fields-913311e'
HEX = re.compile(r'[0-9a-f]{64}')
DOMAINS = ('active', 'methods', 'helpers', 'mixed')
ORPHAN_HEADER = b'entry\tranges\trows\tbytes\tops\tnative\tbranch\tret\tstops\n'
CONTACT_HEADER = b'domain\tpc\tkind\ttarget\tordinal\n'


class Rejected(Exception):
    pass


def req(ok, message):
    if not ok:
        raise Rejected(message)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def hashed(p):
    with p.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def obj(pairs):
    d = {}
    for k, v in pairs:
        req(k not in d, f'duplicate object key {k}')
        d[k] = v
    return d


def document(p, pin):
    raw = p.read_bytes()
    req(HEX.fullmatch(pin) and sha(raw) == pin, f'pin mismatch: {p.name}')
    return json.loads(raw, object_pairs_hook=obj)


def typed(v):
    return json.dumps(v, sort_keys=True, separators=(',', ':'), allow_nan=False)


def stream_inventory():
    # Windows directory enumeration excludes named data streams. Enumerate names only,
    # using the ordinary OS file metadata API; do not load or inspect any kit binary.
    if os.name!='nt':
        return None
    import ctypes as ct
    from ctypes import wintypes as wt
    class Entry(ct.Structure):
        _fields_=[('size',ct.c_int64),('name',ct.c_wchar*296)]
    api=ct.WinDLL('kernel32',use_last_error=True)
    first=api.FindFirstStreamW; first.argtypes=(wt.LPCWSTR,ct.c_int,ct.POINTER(Entry),wt.DWORD); first.restype=wt.HANDLE
    advance=api.FindNextStreamW; advance.argtypes=(wt.HANDLE,ct.POINTER(Entry)); advance.restype=wt.BOOL
    close=api.FindClose; close.argtypes=(wt.HANDLE,); close.restype=wt.BOOL
    def inspect(path):
        e=Entry(); h=first(str(path),0,ct.byref(e),0)
        if h==ct.c_void_p(-1).value:
            req(ct.get_last_error()==38,'stream enumeration unavailable: '+path.name)
            return
        try:
            while True:
                req(e.name=='::$DATA', 'unlisted named data stream: '+path.name)
                if not advance(h,ct.byref(e)):
                    req(ct.get_last_error()==38,'stream enumeration incomplete: '+path.name); break
        finally:
            close(h)
    return inspect


def regular_tree(p):
    """Enumerate before resolving any package paths; include empty directories and hidden names."""
    inspect=stream_inventory()
    def info(path):
        s = path.lstat()
        req(not stat.S_ISLNK(s.st_mode) and not (getattr(s, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT), f'link/reparse entry: {path.name}')
        if stat.S_ISREG(s.st_mode): req(s.st_nlink==1, 'shared physical file: '+path.name)
        if inspect is not None: inspect(path)
        return s
    req(stat.S_ISDIR(info(p).st_mode), 'project root is not a directory')
    files, dirs = {}, set()
    todo = [p]
    while todo:
        for e in todo.pop().iterdir():
            s = info(e)
            rel = e.relative_to(p).as_posix()
            if stat.S_ISDIR(s.st_mode):
                dirs.add(rel)
                todo.append(e)
            else:
                req(stat.S_ISREG(s.st_mode), f'not a regular file: {rel}')
                files[rel] = s.st_size
    return files, dirs


def names(got, want, label):
    g, w = set(got), set(want)
    if g != w:
        raise Rejected(f'{label}: missing={sorted(w-g)[:8]} extra={sorted(g-w)[:8]}')


def project_files(root, tree, source, source_pin, review, catalog_pin):
    expected = {**source, **{'review/'+k:v for k,v in review.items()},
                'source-manifest.json': source_pin, 'review/catalog.json': catalog_pin}
    req(len(expected) == len(source)+len(review)+2, 'governance path collision')
    files, dirs = tree
    names(files, expected, 'physical files')
    parents = {d.as_posix() for k in expected for d in Path(k).parents if d != Path('.')}
    names(dirs, parents, 'physical directories')
    for rel, digest in expected.items():
        req(hashed(root/rel) == digest, f'payload mismatch: {rel}')
    return {'physical_files': len(files), 'physical_dirs': len(dirs), 'physical_bytes': sum(files.values()),
            'source_files': len(source), 'source_bytes': sum(files[k] for k in source),
            'review_payloads': len(review), 'review_payload_bytes': sum(files['review/'+k] for k in review)}


def resolve_header(origin, token, quoted, include_dirs, known, physical):
    req(not posixpath.isabs(token) and ':' not in token and '\\' not in token, 'non-relative include operand')
    search = ((posixpath.dirname(origin),) if quoted else ()) + include_dirs
    for directory in search:
        candidate = posixpath.normpath(posixpath.join(directory, token))
        if candidate in physical:
            req(candidate in known, 'include resolves outside source manifest: '+candidate)
            return candidate
    req(not quoted, 'unresolved quoted operand: '+origin+' -> '+token)
    return None


def include_graph(kit, source, physical, edges, raw_includes, receipt_root):
    directives = {}
    literal_counts = Counter()
    scan = re.compile(rb'(?m)^[ \t]*#[ \t]*include\b[ \t]*([^\r\n]+)')
    literal = re.compile(rb'(?:"([^"]+)"|<([^>]+)>)(?:[ \t]*(?://[^\n]*|/\*[^\n]*\*/))?[ \t]*')
    for k in source:
        if not k.endswith(('.cpp','.hpp','.inc')):
            continue
        entries=[]
        with (kit/k).open('rb') as f:
            if f.seek(0,2):
                with mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as buf:
                    for hit in scan.finditer(buf):
                        m=literal.fullmatch(hit[1]); req(m, 'nonliteral include in '+k)
                        quoted=m[1] is not None; token=(m[1] or m[2]).decode('ascii')
                        entries.append((quoted,token)); literal_counts['quoted' if quoted else 'angle']+=1
        directives[k]=entries
    reach={}; bindings=defaultdict(set)
    for target,records in edges.items():
        scope=defaultdict(set)
        for objfile,unit in records:
            dirs=[]
            for d in raw_includes[objfile].split():
                req(d.startswith('-I'+receipt_root+'/'), 'include path outside compiler receipt root')
                part=posixpath.normpath(d[len(receipt_root)+3:])
                if part==W45+'/generated' or part.startswith(W45+'/generated/'):
                    part=part[len(W45)+1:]
                req(any(k.startswith(part+'/') for k in source), 'unknown include root '+part)
                dirs.append(part)
            scope[tuple(dirs)].add(unit)
        all_seen=set()
        for dirs,units in scope.items():
            todo=list(units); seen=set()
            while todo:
                k=todo.pop()
                if k in seen: continue
                seen.add(k)
                for quoted,token in directives[k]:
                    to=resolve_header(k,token,quoted,dirs,source,physical)
                    if to is not None:
                        todo.append(to); bindings[k+' -> '+token].add(to)
            all_seen.update(seen)
        reach[target]=all_seen
    client=reach['skyrace-offline']; synthetic=set().union(*(v for k,v in reach.items() if k!='skyrace-offline'))
    req(not any(p.startswith('tests/') for p in client), 'test fixture appeared in offline include closure')
    req(not any(p.startswith('generated/') for p in synthetic), 'historical generated input appeared in synthetic include closure')
    return {'literal_directives_all_inputs':dict(sorted(literal_counts.items())), 'offline_reached':len(client),
            'synthetic_union_reached':len(synthetic), 'both_reached':len(client&synthetic),
            'manifested_but_not_transitively_reached':sorted(set(directives)-client-synthetic),
            'target_dependent_bindings':{k:sorted(v) for k,v in sorted(bindings.items()) if len(v)>1}}


def compile_graph(kit, w45, source, physical):
    # Parse only literal source operands in the two sealed CMake files. No CMake invocation.
    cm = (kit/'tools/lift/CMakeLists.txt').read_text('ascii')
    gen = (kit/'generated/sources.cmake').read_text('ascii').splitlines()
    req(gen[0]=='set(WHOLE_SOURCES' and gen[-1]==')', 'generated source-list command')
    units = []
    for line in gen[1:-1]:
        m = re.fullmatch(r'\s*"\$\{CMAKE_CURRENT_LIST_DIR\}/([A-Za-z0-9._/]+\.cpp)"', line)
        req(m, 'nonliteral generated source operand')
        units.append('generated/'+m[1])
    gen_files = {s for s in source if s.startswith('generated/') and s.endswith('.cpp')}
    names(units, gen_files, 'generated compile list')
    req(len(units)==len(gen_files), 'duplicate generated compile operand')
    literal = re.findall(r'add_executable\(skyrace-offline\s+([^()]*)\)', cm)
    req(len(literal)==1, 'offline CMake target count')
    tokens = literal[0].split()
    req(tokens[-1]=='${WHOLE_SOURCES}', 'offline CMake list variable')
    authored = ['tools/lift/'+t for t in tokens[:-1]]
    names(authored, {s for s in source if s.startswith('tools/') and s.endswith('.cpp')}, 'authored offline compile list')
    req(len(set(authored))==len(authored) and 'include("${CLIENT_SOURCE}/sources.cmake")' in cm, 'offline CMake operands')
    req(not re.search(r'^\s*(add_test|target_sources)\([^\n)]*skyrace-offline', cm, re.M), 'unexpected offline test/source activation')
    # Unexecuted historical Ninja text corroborates the independently pinned CMake byte lists.
    # Do not use the current working compiler tree, open any historical object, or run Ninja.
    ninja = w45/'build/build.ninja'
    edges, links, inc = defaultdict(list), {}, {}
    roots = set(); current=None
    for line in ninja.read_text('utf-8').splitlines():
        if line.startswith('build '): current=None
        if line.startswith('build CMakeFiles/') and ': CXX_COMPILER__' in line:
            bits = line.split(); o = bits[1][:-1]; operand = bits[3].replace('$:',':')
            target = re.fullmatch(r'CMakeFiles/([^/]+)\.dir/.+\.obj', o)
            req(target, 'unknown compile edge')
            found = []
            for marker, prefix in [('/'+W45+'/generated/','generated/'),('/tests/lift/','tests/lift/'),('/tools/lift/','tools/lift/')]:
                before, match, after = operand.rpartition(marker)
                if match:
                    found.append(prefix+after); roots.add(before)
            req(len(found)==1 and found[0] in source, 'unrecognized compiler receipt operand: '+operand)
            edges[target[1]].append((o,found[0])); current=o
        elif current is not None and line.startswith('  INCLUDES = '):
            req(current not in inc, 'duplicate include search lists'); inc[current]=line.split(' = ',1)[1]
        elif line.startswith('build ') and '.exe: CXX_EXECUTABLE_LINKER__' in line:
            bits = line.split(); target = bits[1][:-5]
            req(target not in links, 'duplicate link edge')
            links[target] = bits[3:]
    req(len(roots)==1,'compiler receipt has mixed project roots')
    names(edges, links, 'linked executable targets')
    for target, records in edges.items():
        req([o for o,_ in records] == links[target], 'link operands mismatch: '+target)
    req([s for _,s in edges['skyrace-offline']] == authored+units, 'offline compiled sources differ from sealed CMake list')
    primaries = []
    for t, records in edges.items():
        if t == 'skyrace-offline':
            continue
        s = [k for _,k in records]
        req(t.startswith('test_') and sum(k.startswith('tests/') for k in s)==1 and all(not k.startswith('generated/') for k in s), 'synthetic target operands: '+t)
        primary = next(k for k in s if k.startswith('tests/'))
        req(Path(primary).stem == t, 'synthetic target primary mismatch')
        primaries.append(primary)
    names(primaries, {k for k in source if k.startswith('tests/') and k.endswith('.cpp')}, 'synthetic test compile list')
    req(len(primaries)==len(set(primaries)), 'duplicate synthetic primary')
    return {'cmake_sha256': source['tools/lift/CMakeLists.txt'], 'generated_cmake_sha256':source['generated/sources.cmake'],
            'ninja_text_sha256_corroborating': hashed(ninja), 'offline_authored':len(authored), 'offline_generated':len(units),
            'offline_unique_translation_units':len(authored+units), 'synthetic_executables':len(primaries),
            'all_compiler_edges':sum(map(len,edges.values())), 'detached_review_link_operands':0,
            'literal_include_reach':include_graph(kit,source,physical,edges,inc,next(iter(roots)))}


def baseline(root, kit, pin):
    tree = regular_tree(kit)
    req(pin==BASE_PIN, 'W47 trust anchor')
    cat = document(kit/'review/catalog.json', pin)
    man = document(kit/'source-manifest.json', MAN_PIN)
    req(cat['runtime_authority'] is False and cat['observed_gameplay'] is False and man['live_clearance'] is False, 'authority markers')
    req(cat['source_manifest']==MAN_PIN and man['snapshot_index_sha256']==cat['linked_index']==INDEX_PIN, 'W47 source/catalog linkage')
    w45=root/W45
    idx = document(w45/'INDEX.json', INDEX_PIN)
    req(idx['integrity']['generated/generated.json']==GEN_PIN, 'W45 generated receipt linkage')
    generated = document(w45/'generated/generated.json', GEN_PIN)
    req(man['space']==generated['space'], 'profile mismatch')
    source = {}
    source_suffix = {'.cpp','.hpp','.inc','.cmake'}
    for prefix, receipts, location in [('', idx['source_snapshot'], w45/'source'), ('generated/', generated['files'], w45/'generated')]:
        for k,v in receipts.items():
            if Path(k).suffix in source_suffix or Path(k).name=='CMakeLists.txt':
                req(hashed(location/k)==v, 'W45 source/reference bytes differ: '+k)
                source[prefix+k] = v
    req(source==man['files'], 'root source manifest differs from compiler receipt projection')
    stats = project_files(kit, tree, source, MAN_PIN, cat['files'], pin)
    req((stats['physical_files'],stats['source_bytes'],stats['source_files'])==(514,195402100,408), 'unexpected W47 inventory')
    stats['source_prefix_census'] = dict(sorted(Counter(p.partition('/')[0] for p in source).items()))
    stats['source_extension_census'] = dict(sorted(Counter(Path(p).suffix for p in source).items()))
    stats['baseline_catalog_sha256']=pin
    stats['root_source_manifest_sha256']=MAN_PIN
    stats['W45_compiler_receipts']={'snapshot_index_sha256':INDEX_PIN,'generated_receipt_sha256':GEN_PIN}
    # The W47 roster appends three counts to the six original physical owner fields;
    # the distinct pins refer to different schemas, not different owners.
    original=root/idx['export']/'functions.tsv'; published=kit/'review/functions.tsv'; owner_rows=0
    req(generated['files']['functions.tsv']==cat['files']['functions.tsv'], 'W45/W47 owner receipt')
    with original.open('rb') as f, published.open('rb') as g:
        for six,nine in zip(f,g,strict=True):
            req(six==nine.rsplit(b'\t',3)[0]+b'\n','original owner fields differ'); owner_rows+=1
    original_pin=hashed(original)
    stats['owners']={'original':original_pin,'published':cat['files']['functions.tsv'],'rows':owner_rows-1}
    detached={}
    for domain in DOMAINS[1:]:
        m= document(kit/'review'/domain/'manifest.json', cat['files'][domain+'/manifest.json'])
        req(m['linked'] is False and m['runtime_authority'] is False and m['owners']==original_pin, 'detached domain markers/roster: '+domain)
        prefix=domain+'/'
        names({prefix+k for k in m['files']}, {k for k in cat['files'] if k.startswith(prefix) and k!=prefix+'manifest.json'}, 'sealed detached subcatalog')
        req(all(cat['files'][prefix+k]==v for k,v in m['files'].items()), 'detached subcatalog payload disagreement')
        detached[domain]={'scope':m['scope'],'linked':m['linked'],'runtime_authority':m['runtime_authority'],
                          'review_cpp_sha256':m['files']['review.cpp'],'manifest_sha256':cat['files'][prefix+'manifest.json']}
    stats['detached_manifests']=detached
    stats['unchanged_review_payloads_post']=len(cat['files'])-1
    stats['expected_post_physical_files']=stats['physical_files']+2
    return cat, source, stats, compile_graph(kit,w45,source,tree[0])


def canonical(v):
    n = int(v,16)
    req(v==hex(n), 'noncanonical VA')
    return n


def tsv(p):
    with p.open('rt', encoding='ascii', newline='') as f:
        header = next(f).removesuffix('\n').split('\t')
        req(len(header)==len(set(header)) and '\r' not in header[-1], 'TSV header')
        for line in f:
            req(line.endswith('\n') and '\r' not in line,'TSV line ending')
            words = line[:-1].split('\t')
            req(len(words)==len(header), 'TSV field count '+p.name)
            yield dict(zip(header, words))


def trial_records(trial, pin, review, cat):
    req(pin==TRIAL_PIN, 'W48 trial trust anchor')
    idx = document(trial/'index.json', pin)
    req(idx['catalog']==BASE_PIN and idx['targets']==cat['files']['targets.tsv']==TARGET_PIN, 'trial/W47 linkage')
    req(idx['authorized'] is False and idx['read_only'] is True and not idx['held'], 'trial authority markers')
    packet = trial/'packets.jsonl'
    req(idx['packets']==PACKET_PIN and hashed(packet)==PACKET_PIN, 'trial packet pin')
    declarations = {canonical(r['target']) for r in tsv(review/'targets.tsv') if r['status']=='unowned' and not r['owner']}
    ranges = {canonical(k):vv for k,vv in idx['ranges'].items()}
    names(ranges, declarations, 'unowned target set')
    for entry, rr in ranges.items():
        req(sum(a<=entry<b for a,b in rr)==1 and sorted(rr)==rr and all(a<b for a,b in rr), 'invalid trial entry range')
    segments = sorted((a,b,entry) for entry,rr in ranges.items() for a,b in rr)
    starts = [a for a,_,_ in segments]
    req(all(b<=c for (_,b,_),(c,_,_) in zip(segments,segments[1:])), 'overlapping ranges')
    next_byte = list(starts); pcs = {}; last = -1
    with packet.open('rb') as f:
        for line in f:
            (pc, size, mnemonic, ops), _, raw = json.loads(line)
            pos = bisect_right(starts,pc)-1
            req(pos>=0 and pc>last and pc==next_byte[pos], 'trial packet order or coverage')
            _,end,entry=segments[pos]
            req(size>0 and size==len(bytes.fromhex(raw)) and pc+size<=end, 'trial packet byte extent')
            pcs[pc]=(entry,size,len(ops),mnemonic); next_byte[pos] += size; last=pc
    req(len(pcs)==idx['rows'] and next_byte==[e for _,e,_ in segments], 'incomplete trial records')
    return ranges, pcs


class Sink:
    def __init__(self, header):
        self.h=hashlib.sha256(header); self.rows=0; self.size=len(header)
    def add(self,*fields):
        b=('\t'.join(map(str,fields))+'\n').encode('ascii'); self.h.update(b); self.rows+=1; self.size+=len(b)
    def result(self):
        return {'sha256':self.h.hexdigest(), 'rows':self.rows, 'bytes':self.size}


def emit_table(out, domain, pc, label, record):
    arms = record['targets'].split(','); default=record['default']
    for i,target in enumerate(arms):
        canonical(target); out.add(domain,pc,label,target,i)
    canonical(default); out.add(domain,pc,label,default,'default')
    return 1+len(arms)


def projections(kit, cat, trial, pin):
    review = kit/'review'
    ranges, pcs = trial_records(trial,pin,review,cat)
    contacts = Sink(CONTACT_HEADER); orphans=Sink(ORPHAN_HEADER)
    counts=defaultdict(Counter); domains={}; stops=Counter(); orphan_sites=0
    for domain in DOMAINS:
        if domain=='active':
            paths = [review/k for k in sorted(cat['files']) if k.startswith('bands/')]
            table_path = review/'switches.tsv'; table_kind = 'switch'
        else:
            paths = [review/domain/'sites.tsv']; table_kind = 'held-table'; table_path=review/'mixed/tables.tsv' if domain=='mixed' else None
        tables = {r['pc']:r for r in tsv(table_path)} if table_path else {}
        added=Counter(); nsites=0; last=-1; found_tables=0
        for p in paths:
            for row in tsv(p):
                va=row['va']; pc=canonical(va); kind=row['kind']; dest=row['target']; nsites+=1
                req(pc>last, 'unordered sites in '+domain); last=pc
                if dest:
                    canonical(dest); contacts.add(domain,va,kind,dest,''); added[kind]+=1
                if va in tables:
                    found_tables+=1
                    added[table_kind]+=emit_table(contacts,domain,va,table_kind,tables[va])
                if domain=='active' and pc in pcs:
                    entry,size,ops,form=pcs[pc]; orphan_sites+=1
                    req(not row['owner'] and (int(row['size']), int(row['ops']),row['mnemonic'])==(size,ops,form), f'orphan site metadata differs {va}')
                    req(kind in {'native','branch','ret','stop'}, f'unexpected orphan kind {kind}')
                    count=counts[entry]; count['rows']+=1; count['bytes']+=size; count['ops']+=ops; count[kind]+=1
                    if kind=='stop':
                        stops[row['mnemonic']+' / '+row['reason']]+=1
        req(found_tables==len(tables), 'table missing a literal site')
        domains[domain]={'sites':nsites,'kinds':dict(sorted(added.items())), 'contact_rows':sum(added.values()), 'literal_tables':found_tables}
    req(orphan_sites==len(pcs),'trial site missing from W47 active bands')
    total=Counter(); examples={}
    for entry,rr in sorted(ranges.items()):
        c=counts[entry]; total.update(c)
        geometry=';'.join(f'{a:08x}-{b-1:08x}' for a,b in rr)
        fields=[hex(entry),geometry]+[c[k] for k in ('rows','bytes','ops','native','branch','ret','stop')]
        orphans.add(*fields)
        if len(rr)>1 or entry!=rr[0][0]: examples[hex(entry)]=fields[1:]
    return {'orphans.tsv':orphans.result(),'contacts.tsv':contacts.result(),'orphan_site_census':dict(sorted(total.items())),
            'orphan_stops':dict(sorted(stops.items())),'orphan_fragments':sum(map(len,ranges.values())),
            'nonordinary_extent_rows':examples,'contact_domains':domains}


def compare_post(post, pin, old, source, source_pin, data):
    tree=regular_tree(post)
    cat=document(post/'review/catalog.json', pin)
    oldmeta={k:v for k,v in old.items() if k!='files'}
    req(typed({k:v for k,v in cat.items() if k!='files'}) == typed(oldmeta), 'catalog metadata changed')
    files=cat['files']; reader=files.get('query.py','')
    req(isinstance(reader,str) and HEX.fullmatch(reader) and reader!=old['files']['query.py'], 'reader not replaced')
    expect={**old['files'],'query.py':reader, **{k:v['sha256'] for k,v in data.items()}}
    req(files==expect, 'review delta differs from exact expected file map')
    # Root manifest is an expected physical file, not just a digest carried in catalog metadata.
    stats=project_files(post,tree,source,source_pin,expect,pin)
    return {**stats, 'catalog_sha256':pin, 'reader_sha256':reader,'old_reader_sha256':old['files']['query.py']}


def controls():
    # Only synthetic text and fixture files inside this verifier's own directory; never modify an evidence tree.
    passed=[]
    def deny(tag, fn):
        try: fn()
        except (Rejected, FileNotFoundError): passed.append(tag)
        else: raise Rejected('synthetic invalid fixture accepted: '+tag)
    with tempfile.TemporaryDirectory(prefix='synthetic-',dir=Path(__file__).resolve().parent) as d:
        root=Path(d); review=root/'review'; review.mkdir(); (root/'generated').mkdir()
        compiled={'generated/a.cpp':b'// inert synthetic source\n'}
        for k,v in compiled.items(): (root/k).write_bytes(v)
        source={k:sha(v) for k,v in compiled.items()}
        mp=root/'source-manifest.json'; mp.write_text(typed({'files':source}),'ascii'); mpin=hashed(mp)
        old={'source_manifest':mpin,'runtime_authority':False,'observed_gameplay':False,'scope':'synthetic review',
             'files':{'query.py':sha(b'old opaque reader\n'),'held.tsv':sha(b'unchanged\n')}}
        fixture={'held.tsv':b'unchanged\n','query.py':b'new opaque reader\n',
                 'orphans.tsv':ORPHAN_HEADER+b'0x21\t00000020-00000021\t2\t2\t0\t1\t0\t0\t1\n',
                 'contacts.tsv':CONTACT_HEADER+b'mixed\t0x20\theld-table\t0x39\t0\nmixed\t0x20\theld-table\t0x39\t1\nmixed\t0x20\theld-table\t0x37\tdefault\n'}
        newdata={k:{'sha256':sha(fixture[k])} for k in ('orphans.tsv','contacts.tsv')}
        def reset():
            for k,v in fixture.items(): (review/k).write_bytes(v)
            return {**old, 'files':{k:sha(v) for k,v in fixture.items()}}
        def test(cat):
            p=review/'catalog.json'; p.write_text(typed(cat),'ascii'); pin=hashed(p)
            return compare_post(root,pin,old,source,mpin,newdata)
        req(test(reset())['physical_files']==7,'clean fixture'); passed.append('accept_exact_fixture')
        # Match strict type (0 is not false), not just Python dictionary equality.
        for k,v in [('scope','broader'),('observed_gameplay',0),('runtime_authority',True),('source_manifest',sha(b'wrong'))]:
            c=reset(); c[k]=v; deny('metadata_'+k,lambda:test(c))
        c=reset(); del c['scope']; deny('missing_catalog_field',lambda:test(c))
        c=reset(); c['extra']=None; deny('extra_catalog_field',lambda:test(c))
        c=reset(); p=review/'unregistered.cpp'; p.write_bytes(b'opaque'); deny('extra_review_source',lambda:test(c)); p.unlink()
        c=reset(); p=root/'.extra'; p.write_bytes(b'opaque'); deny('extra_root_file',lambda:test(c)); p.unlink()
        c=reset(); p=root/'empty'; p.mkdir(); deny('extra_empty_folder',lambda:test(c)); p.rmdir()
        c=reset()
        with tempfile.TemporaryDirectory(prefix='synthetic-link-',dir=Path(__file__).resolve().parent) as ext:
            os.link(review/'held.tsv',Path(ext)/'twin'); deny('byte_identical_external_hardlink',lambda:test(c))
        if os.name=='nt':
            p=Path(str(review/'held.tsv')+':unlisted'); p.write_bytes(b'opaque'); deny('unlisted_named_data_stream',lambda:test(c)); p.unlink()
        c=reset(); prior=mp.read_bytes(); mp.unlink(); deny('physical_source_manifest_missing',lambda:test(c)); mp.write_bytes(prior)
        c=reset(); mp.write_bytes(prior+b' '); deny('root_manifest_modified',lambda:test(c)); mp.write_bytes(prior)
        c=reset(); p=root/'generated/a.cpp'; prior=p.read_bytes(); p.write_bytes(prior+b' '); deny('compiled_input_modified',lambda:test(c)); p.write_bytes(prior)
        c=reset(); c['files']['additional.tsv']=sha(b''); (review/'additional.tsv').write_bytes(b''); deny('extra_catalogued_file',lambda:test(c)); (review/'additional.tsv').unlink()
        c=reset(); (review/'held.tsv').unlink(); del c['files']['held.tsv']; deny('old_payload_removed_and_resealed',lambda:test(c))
        c=reset(); (review/'held.tsv').write_bytes(b'changed\n'); c['files']['held.tsv']=hashed(review/'held.tsv'); deny('old_payload_changed_and_resealed',lambda:test(c))
        c=reset(); (review/'orphans.tsv').unlink(); deny('missing_added_data',lambda:test(c))
        c=reset(); (review/'query.py').write_bytes(b'wrong reader bytes'); deny('reader_pin_unmatched',lambda:test(c))
        c=reset(); c['files']['query.py']=old['files']['query.py']; (review/'query.py').write_bytes(b'old opaque reader\n'); deny('stale_reader',lambda:test(c))
        for label,k,bad in [
            ('contacts_duplicate_arm_elided','contacts.tsv',fixture['contacts.tsv'].replace(b'mixed\t0x20\theld-table\t0x39\t1\n',b'')),
            ('contacts_default_target_replaced','contacts.tsv',fixture['contacts.tsv'].replace(b'0x37\tdefault',b'0x39\tdefault')),
            ('orphans_entry_clipped','orphans.tsv',fixture['orphans.tsv'].replace(b'00000020-',b'00000021-')),
            ('orphans_refusal_omitted','orphans.tsv',fixture['orphans.tsv'].replace(b'\t0\t0\t1\n',b'\t0\t0\t0\n')),
            ('crlf_reencoding','contacts.tsv',fixture['contacts.tsv'].replace(b'\n',b'\r\n'))]:
            c=reset(); (review/k).write_bytes(bad); c['files'][k]=sha(bad); deny(label,lambda:test(c))
        c=reset(); test(c); deny('wrong_catalog_pin',lambda:compare_post(root,sha(b'wrong'),old,source,mpin,newdata))
        deny('duplicate_json_key',lambda:json.loads('{"scope":0,"scope":1}',object_pairs_hook=obj))
        out=Sink(CONTACT_HEADER); n=emit_table(out,'mixed','0x20','held-table',{'targets':'0x39,0x39','default':'0x37'})
        req(n==3 and out.result()['sha256']==newdata['contacts.tsv']['sha256'], 'literal repeated-arm preservation'); passed.append('accept_ordinal_repetition_and_separate_default')
        local={'generated/field.hpp','tests/fixture/field.hpp','tools/use.hpp'}; physical=local|{'review/field.hpp'}
        req(resolve_header('tools/use.hpp','field.hpp',True,('generated','tests/fixture'),local,physical)=='generated/field.hpp' and resolve_header('tools/use.hpp','field.hpp',True,('tests/fixture',),local,physical)=='tests/fixture/field.hpp','target include disambiguation')
        passed.append('accept_target_specific_same_basename')
        deny('include_from_detached_review',lambda:resolve_header('tools/use.hpp','field.hpp',True,('review','generated'),local,physical))
        deny('missing_local_include',lambda:resolve_header('tools/use.hpp','field.hpp',True,('elsewhere',),local,physical))
    return passed


def delta_ledger(kit, cat, source, seals):
    # One row per expected physical path. Empty W47 cells mean genuinely new;
    # empty W48 digest means Main supplies the new catalog anchor or sealed reader.
    rows={}
    for k,h in source.items():
        basis=W45+'/'+k if k.startswith('generated/') else W45+'/source/'+k
        rows[k]=('unchanged',basis,h,h)
    for k,h in cat['files'].items():
        if k=='query.py': rows['review/'+k]=('replace','W48 catalog files/query.py',h,'')
        else: rows['review/'+k]=('unchanged','W47 catalog files/'+k,h,h)
    rows['source-manifest.json']=('unchanged','W47 root source manifest',MAN_PIN,MAN_PIN)
    rows['review/catalog.json']=('replace','W48 external catalog pin',BASE_PIN,'')
    for k,v in seals.items():
        rows['review/'+k]=('add','independent signed-data projection','',v['sha256'])
    print('path\toperation\tbasis\tW47_bytes\tW47_sha256\tfixed_W48_sha256')
    for path,(op,basis,h,g) in sorted(rows.items()):
        print(path,op,basis,(kit/path).stat().st_size if h else '',h,g,sep='\t')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.')); parser.add_argument('--baseline',type=Path); parser.add_argument('--baseline-sha'); parser.add_argument('--trial',type=Path); parser.add_argument('--trial-sha'); parser.add_argument('--post',type=Path); parser.add_argument('--post-sha'); parser.add_argument('--controls-only',action='store_true')
    parser.add_argument('--ledger',action='store_true',help='Output the file-by-file W47 to W48 acceptance ledger instead of JSON')
    a=parser.parse_args()
    if a.controls_only:
        print(json.dumps({'synthetic_controls':controls()},indent=2)); return
    if None in (a.baseline,a.baseline_sha,a.trial,a.trial_sha) or (a.post is None)!=(a.post_sha is None): parser.error('supply baseline and trial pins, and post path/pin together')
    base=a.root/a.baseline
    cat,source,inv,graph=baseline(a.root,base,a.baseline_sha)
    data=projections(base,cat,a.root/a.trial,a.trial_sha)
    seals={k:data[k] for k in ('orphans.tsv','contacts.tsv')}
    result={'baseline':inv,'compile_graph':graph,'trial_index_sha256':a.trial_sha,'trial_packets_sha256':PACKET_PIN,'derived_data':data}
    if a.post is not None: result['post']=compare_post(a.root/a.post,a.post_sha,cat,source,MAN_PIN,seals)
    if a.ledger: delta_ledger(base,cat,source,seals)
    else: print(json.dumps(result,indent=2,sort_keys=True))


if __name__=='__main__':
    try: main()
    except (Rejected,ValueError,KeyError,TypeError,OSError) as exc:
        sys.exit('REJECTED: '+str(exc))
