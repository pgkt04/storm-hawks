"""Read-only W47 physical payload verifier; input artifacts are never imported or run."""
import argparse
from collections import Counter
import hashlib
import json
import mmap
import os
from pathlib import Path
import re
import stat
import subprocess
import sys
import tempfile

W42 = 'runs/sho-gap-methods-913311e'
W45 = 'runs/sho-machine-fields-913311e'
NATIVE = 'runs/sho-native-fields-913311e'
W42_INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CATALOG = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
OVERLAYS = {
    'methods': ('runs/sho-detached-methods-913311e', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c', 'detached-source-only', {'locations.tsv','review.cpp','sites.tsv'}),
    'helpers': ('runs/sho-motion-helpers-913311e', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e', 'detached-helpers-only', {'locations.tsv','origins.tsv','review.cpp','sites.tsv'}),
    'mixed': ('runs/sho-mixed-tails-913311e', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1', 'detached-mixed-only', {'locations.tsv','provenance.tsv','review.cpp','sites.tsv','tables.tsv'}),
}
PINNED_COPIES = {
    'constructors.tsv': (W45+'/checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'),
    'labels.tsv': ('runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'),
    'refs.tsv': ('runs/sho-source-labels-913311e/refs.tsv','5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'),
    'uses.tsv': ('runs/sho-wave1-913311e/output/ApiReach/sites.tsv','b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'),
}
FIXED_STAGE = ('startup.json','cold.json','constructors.json')
FIXED_GENERATED = ('functions.tsv','gaps.tsv','services.tsv','switches.tsv')
BANDS = tuple(f'{n:08x}' for n in range(0x400000,0x8b0000,0x10000))
DERIVED = {'kernels.tsv','targets.tsv', *('bands/'+band+'.tsv' for band in BANDS)}
CMAKE = 'tools/lift/CMakeLists.txt'
QUERY = 'tools/lift/whole/query_source.py'
HEX = re.compile('[0-9a-f]{64}\\Z')
RESERVED = re.compile(r'(?:CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9])(?:\..*)?\Z', re.I|re.ASCII)


class Refused(ValueError):
    def __init__(self, code, subject):
        self.code, self.subject = code, str(subject)
        super().__init__(f'{code}: {subject}')


def demand(ok, code, subject):
    if not ok:
        raise Refused(code, subject)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def valid_pin(pin):
    return type(pin) is str and HEX.fullmatch(pin) is not None


def parts(name):
    demand(type(name) is str, 'path', name)
    bits = name.split('/')
    for item in bits:
        demand(re.fullmatch(r'[A-Za-z0-9_-][A-Za-z0-9_.-]*', item) and not item.endswith('.') and not RESERVED.fullmatch(item), 'path', name)
    return bits


def table_names(names):
    seen = {}
    for name in names:
        bits = parts(name)
        for i in range(1,len(bits)+1):
            spelling = '/'.join(bits[:i]); ident = spelling.lower()
            demand(seen.setdefault(ident,spelling) == spelling,'case-alias',name)
        demand(all('/'.join(bits[:i]) not in names for i in range(1,len(bits))), 'file-as-parent', name)


def strict_json(raw):
    def unique(pairs):
        out = {}
        for key,value in pairs:
            demand(key not in out,'duplicate-json-key',key)
            out[key] = value
        return out
    return json.loads(raw,object_pairs_hook=unique)


def meta(st, kind, name):
    demand(not (getattr(st,'st_file_attributes',0) & 0x400) and not stat.S_ISLNK(st.st_mode), 'link',name)
    demand((stat.S_ISREG if kind=='f' else stat.S_ISDIR)(st.st_mode),'type',name)
    if kind=='f':
        demand(st.st_nlink==1,'hardlink',name)


def get_path(root, name):
    path=root
    for i,bit in enumerate(bits:=parts(name)):
        path = path / bit
        meta(path.lstat(), 'f' if i==len(bits)-1 else 'd',name)
    demand(path.resolve(strict=True).as_posix()==path.as_posix(),'directory-alias',name)
    return path


def read_one(path, name, pin, *, data=False):
    demand(pin is None or valid_pin(pin),'pin-format',name)
    first=path.lstat(); meta(first,'f',name)
    with path.open('rb') as f:
        held=os.fstat(f.fileno()); meta(held,'f',name)
        demand(os.path.samestat(first,held),'changed',name)
        if data:
            raw=f.read(); actual=digest(raw)
        else:
            raw=None; actual=hashlib.file_digest(f,'sha256').hexdigest()
        last=os.fstat(f.fileno())
    end=path.lstat(); meta(end,'f',name)
    demand(os.path.samestat(held,end) and held.st_mtime_ns==last.st_mtime_ns==end.st_mtime_ns and held.st_size==last.st_size==end.st_size,'changed',name)
    demand(pin is None or actual==pin,'digest',name)
    return {'sha256':actual,'bytes':held.st_size}, raw


def kinds(root, expected):
    table_names(expected)
    want={n:'f' for n in expected}
    for name in expected:
        p=name
        while '/' in p:
            p=p.rsplit('/',1)[0]; want[p]='d'
    meta(root.lstat(),'d','.')
    demand(root.resolve(strict=True).as_posix()==root.as_posix(),'directory-alias','physical tree')
    found=set(); stack=[('',root)]
    while stack:
        prefix,parent=stack.pop()
        with os.scandir(parent) as iterator:
            for item in iterator:
                name=prefix+item.name
                demand(name in want,'unexpected-entry',name)
                kind=want[name]; meta(Path(item.path).lstat(),kind,name)
                found.add(name)
                if kind=='d': stack.append((name+'/',Path(item.path)))
    missing=want.keys()-found
    demand(not missing,'missing-entry',min(missing,default=''))
    return len(want)-len(expected)


def streams(root):
    # Metadata-only shell builtin: no artifact path is interpolated into a command.
    if os.name=='nt':
        cmd=Path(os.environ['SystemRoot'])/'System32/cmd.exe'
        out=subprocess.run([str(cmd),'/d','/u','/c','dir /a /r /s'],cwd=root,stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=40,check=True)
        demand(':$DATA' not in out.stdout.decode('utf-16-le').upper(),'named-stream','physical tree')


def walk(root, expected):
    dirs=kinds(root,expected)
    streams(root)
    rows={name:read_one(root/name,name,pin)[0] for name,pin in sorted(expected.items())}
    return rows,dirs


def cmake_inputs(root, native):
    path = 'generated/sources.cmake'
    _, raw = read_one(root/path,path,native[path],data=True)
    lines=raw.decode('ascii').splitlines()
    demand(lines[:1]==['set(WHOLE_SOURCES'] and lines[-1:]==[')'],'cmake-shape',path)
    targets=[]
    for line in lines[1:-1]:
        match=re.fullmatch(r'\s*"\$\{CMAKE_CURRENT_LIST_DIR\}/([a-zA-Z0-9_./]+)"',line)
        demand(match is not None,'cmake-target',line); targets.append('generated/'+match[1])
    expected={n for n in native if n.startswith('generated/') and n.endswith('.cpp')}
    demand(len(targets)==len(expected) and set(targets)==expected,'cmake-closure',path)
    _, cmake=read_one(root/CMAKE,CMAKE,native[CMAKE],data=True)
    demand(not re.search(rb'\b(?:glob(?:_recurse)?|aux_source_directory)\b|(?:[/"\s])review/',cmake,re.I),'cmake-discovery',CMAKE)
    demand(b'include("${CLIENT_SOURCE}/sources.cmake")' in cmake,'cmake-input',CMAKE)
    rows=re.findall(rb'\badd_executable\(skyrace-offline\s+([^)]*)\)',cmake)
    demand(len(rows)==1,'cmake-target',CMAKE); members=rows[0].decode('ascii').split()
    demand(members.count('${WHOLE_SOURCES}')==1,'cmake-target',CMAKE)
    explicit=['tools/lift/'+name for name in members if name!='${WHOLE_SOURCES}']
    impl={k for k in native if k.startswith('tools/') and k.endswith('.cpp')}
    demand(len(explicit)==len(impl) and set(explicit)==impl,'cmake-explicit',CMAKE)
    return {'listed_cpp':len(targets),'explicit_cpp':sorted(explicit),'offline_target_cpp':len(explicit)+len(targets),'cmake_files':sorted([CMAKE,path]),'review_units_in_list':0}


def include_edges(root, native):
    # Count physical include lines, not macro expansion or C++ preprocessing.
    line=re.compile(rb'^[ \t]*#[ \t]*(include_next|include|import)\b([^\r\n]*)',re.M)
    literal=re.compile(rb'[ \t]*(?:<([^<>]+)>|"([^"<>]+)")[ \t]*(?://.*)?')
    edges=Counter(); names=set()
    for name in native:
        if not name.endswith(('.cpp','.hpp','.inc')): continue
        with (root/name).open('rb') as f:
            if not os.fstat(f.fileno()).st_size: continue
            with mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as source:
                demand(source.find(b'__has_include')==-1,'include-probe',name)
                for decl in line.finditer(source):
                    item=literal.fullmatch(decl[2]); demand(decl[1]==b'include' and item is not None,'include-shape',name)
                    value=(item[1] or item[2]).decode('ascii'); components=parts(value)
                    demand('review' not in (c.lower() for c in components),'detached-include',value)
                    edges['angle' if item[1] else 'quoted']+=1; names.add(value)
    return {'physical_literal_lines':sum(edges.values()),'by_form':dict(edges),'distinct_names':len(names),'review_path_components':0,'has_include_tokens':0}


def pre(root):
    receipts={}
    def one(name,pin,record=False):
        rec,raw=read_one(get_path(root,name),name,pin,data=record)
        receipts[name]=rec
        return strict_json(raw) if record else rec['sha256']
    index=one(W45+'/INDEX.json',INDEX,True)
    integrity=index['integrity']; cat=one(W45+'/generated/generated.json',CATALOG,True)
    demand(integrity['generated/generated.json']==CATALOG and integrity['generated/sites.tsv']==cat['files']['sites.tsv']==SITES,'baseline-chain','sites')
    demand(index['observed_gameplay'] is False and index['live_clearance'] is False,'authority','W45')
    one(W45+'/generated/sites.tsv',SITES)
    old=one(W42+'/INDEX.json',W42_INDEX,True)
    oldcat=one(W42+'/generated/generated.json',old['integrity']['generated/generated.json'],True)
    owners=cat['inputs']['functions']; demand(owners==oldcat['inputs']['functions'],'owner-chain','W42/W45')
    one(W42+'/export/functions.tsv',owners)
    m=one(NATIVE+'/source-manifest.json',MANIFEST,True)
    demand(m['snapshot_index_sha256']==INDEX and m['live_clearance'] is False and m['space']==cat['space'],'compiler-chain',NATIVE)
    native=m['files']; s=index['source_snapshot']
    original={k:v for k,v in s.items() if k.lower().endswith(('.cpp','.hpp','.inc')) or k==CMAKE}
    original.update({'generated/'+k:v for k,v in cat['files'].items() if k.lower().endswith(('.cpp','.hpp','.cmake'))})
    demand(original==native and len(native)==408,'compiler-set','W45 vs native manifest')
    for name,pin in original.items():
        src=(W45+'/' if name.startswith('generated/') else W45+'/source/')+name
        read_one(get_path(root,src),src,pin)
    nr,nd=walk(root/NATIVE,{**native,'source-manifest.json':MANIFEST}); del nr['source-manifest.json']
    nbytes=sum(v['bytes'] for v in nr.values()); demand(nbytes==195402100,'compiler-bytes',nbytes)
    cmake=cmake_inputs(root/NATIVE,native); cmake['includes']=include_edges(root/NATIVE,native)
    fixed={}; copies=dict(PINNED_COPIES)
    for name in FIXED_GENERATED: copies[name]=(W45+'/generated/'+name,cat['files'][name])
    for name in FIXED_STAGE: copies[name]=(W45+'/checks/'+name,integrity['checks/'+name])
    for name,(source,pin) in sorted(copies.items()): fixed[name]=one(source,pin)
    for domain,(run,pin,scope,names) in OVERLAYS.items():
        d=one(run+'/sources/manifest.json',pin,True)
        demand(set(d['files'])==names and d['linked'] is False and d['runtime_authority'] is False and d['scope']==scope and d['predecessor_index']==W42_INDEX and d['owners']==owners,'detached-chain',domain)
        one(run+'/inspection.tsv',d['roster'])
        if domain=='methods': one(W42+'/trial/packets.jsonl',d['trial'])
        elif domain=='helpers':
            demand(d['parent_manifest']==OVERLAYS['methods'][1],'detached-chain',domain)
            for key in ('trial','second'): one(run+'/'+key+'/packets.jsonl',d[key])
        else:
            trials=[W42+'/trial',run+'/trial',run+'/second',run+'/last']
            demand(len(d['trials'])==len(trials),'trial-chain',domain)
            for trial,idx in zip(trials,d['trials']):
                meta_index=one(trial+'/index.json',idx,True)
                one(trial+'/packets.jsonl',meta_index['packets'])
        content={**d['files'],'manifest.json':pin}
        dr,_=walk(root/run/'sources',content)
        for name,record in dr.items():
            fixed[domain+'/'+name]=record['sha256']; receipts[run+'/sources/'+name]=record
    def ledger(mapping):
        return digest(''.join(f'{k}\t{v}\n' for k,v in sorted(mapping.items())).encode('ascii'))
    sizes={record['sha256']:record['bytes'] for record in receipts.values()}
    cpp=Counter('tests' if k.startswith('tests/') else 'non_test' for k in native if k.endswith('.cpp'))
    evidence={'compiler':{'files':len(native),'bytes':nbytes,'directories':nd,'ledger':ledger(native),'cpp':dict(cpp),'by_directory':dict(sorted(Counter(k.rsplit('/',1)[0] for k in native).items())),'source_manifest':MANIFEST,'snapshot_index':INDEX,'cmake':cmake},
              'review':{'copies':dict(sorted(fixed.items())),'copy_ledger':ledger(fixed),'copy_bytes':sum(sizes[v] for v in fixed.values()),'overlay_bytes':{d:sum(sizes[v] for k,v in fixed.items() if k.startswith(d+'/')) for d in OVERLAYS},'derived_files':len(DERIVED),'pinned_catalog_entries':len(fixed)+len(DERIVED)+1,'physical_review_files':len(fixed)+len(DERIVED)+2,'physical_project_files':len(native)+len(fixed)+len(DERIVED)+2},
              'receipts':dict(sorted(receipts.items())), 'runtime_authority':False,'observed_gameplay':False}
    return native,fixed,evidence


def catalog_policy(catalog, names):
    required={'schema','scope','linked_index','source_manifest','runtime_authority','observed_gameplay','files'}
    demand(type(catalog) is dict and set(catalog)==required,'catalog-schema','keys')
    demand(type(catalog['schema']) is int and catalog['schema']==1 and catalog['scope']=='static-source-review' and catalog['linked_index']==INDEX and catalog['source_manifest']==MANIFEST and catalog['runtime_authority'] is False and catalog['observed_gameplay'] is False,'catalog-schema','metadata')
    files=catalog['files']; demand(type(files) is dict,'catalog-schema','files'); table_names(files)
    demand(set(files)==set(names),'catalog-files','allowlist')
    demand(all(valid_pin(pin) for pin in files.values()),'pin-format','catalog entries')
    return files


def post(root, tree, pin, native, fixed, manifest=MANIFEST):
    demand(valid_pin(pin),'pin-format','post')
    review_names=set(fixed)|DERIVED|{'query.py'}
    expected=set(native)|{'source-manifest.json','review/catalog.json'}|{'review/'+name for name in review_names}
    dirs=kinds(tree,expected)
    streams(tree)
    read_one(tree/'source-manifest.json','source-manifest.json',manifest)
    _,raw=read_one(tree/'review/catalog.json','review/catalog.json',pin,data=True)
    c=catalog_policy(strict_json(raw),review_names)
    query=read_one(get_path(root,QUERY),QUERY,None)[0]['sha256']
    for name,source_pin in {**fixed,'query.py':query}.items():
        demand(c[name]==source_pin,'source-copy',name)
    compiler={name:read_one(tree/name,name,v)[0] for name,v in native.items()}
    review={name:read_one(tree/'review'/name,'review/'+name,v)[0] for name,v in c.items()}
    return {'catalog':pin,'query':query,'files':len(expected),'directories':dirs,'compiled_bytes':sum(row['bytes'] for row in compiler.values()),'review_members':dict(sorted(review.items())),'catalog_bytes':len(raw),'runtime_authority':False,'observed_gameplay':False}


def positive_controls():
    cases={}; valid={'schema':1,'scope':'static-source-review','linked_index':INDEX,'source_manifest':MANIFEST,'runtime_authority':False,'observed_gameplay':False,'files':{'invented.tsv':'a'*64}}
    names={'invented.tsv'}; catalog_policy(valid,names)
    def deny(label,code,fn):
        try: fn()
        except Refused as exc:
            demand(exc.code==code,'control-returned-wrong-code',label); cases[label]=exc.code
        else: raise Refused('control-not-rejected',label)
    for key,value in [('schema',True),('scope','runtime'),('linked_index','b'*64),('source_manifest','c'*64),('runtime_authority',True),('observed_gameplay',1)]:
        deny('catalog-'+key,'catalog-schema',lambda:catalog_policy({**valid,key:value},names))
    deny('surplus-metadata','catalog-schema',lambda:catalog_policy({**valid,'extra':False},names))
    deny('duplicate-json-key','duplicate-json-key',lambda:strict_json(b'{"files":{},"files":{}}'))
    for label,extra,code in [('catalog-self','catalog.json','catalog-files'),('new-cmake','methods/CMakeLists.txt','catalog-files'),('launch-file','start.py','catalog-files'),('case-fold','INVENTED.tsv','case-alias'),('parent-case-fold','Mixed/one.tsv','case-alias'),('parent-component','../outside.tsv','path'),('empty-component','nested//one.tsv','path'),('dos-device','AUX.tsv','path'),('trailing-dot','invented.tsv.','path'),('alternate-stream','invented.tsv:notes','path'),('drive','C:/name.tsv','path'),('backslash','extra\\name.tsv','path'),('absolute','/name.tsv','path'),('file-parent','invented.tsv/child','file-as-parent')]:
        items={**valid['files'],extra:'d'*64}
        if label=='parent-case-fold': items['mixed/two.tsv']='e'*64
        deny(label,code,lambda:catalog_policy({**valid,'files':items},names))
    deny('missing-catalog-member','catalog-files',lambda:catalog_policy({**valid,'files':{}},names))
    deny('invalid-sha','pin-format',lambda:catalog_policy({**valid,'files':{'invented.tsv':'0'}},names))
    return cases


def physical_controls(scratch):
    # All fixture files have newly invented text only. No repository member is copied.
    tree=scratch/'project'; src='tools/lift/CMakeLists.txt'; src_text=b'# invented compile recipe\n'
    q= scratch/QUERY; q.parent.mkdir(parents=True); q.write_bytes(b'# invented query witness; never loaded\n')
    compiled=tree/src; compiled.parent.mkdir(parents=True); compiled.write_bytes(src_text)
    rev=tree/'review'; (rev/'bands').mkdir(parents=True); (rev/'methods').mkdir()
    frozen='methods/review.cpp'; fixed_bytes=b'// inert detached source witness\n'; (rev/frozen).write_bytes(fixed_bytes)
    native={src:digest(src_text)}; fixed={frozen:digest(fixed_bytes)}; (rev/'query.py').write_bytes(q.read_bytes())
    files={**fixed,'query.py':digest(q.read_bytes())}
    for n in DERIVED:
        data=('invented record '+n+'\n').encode('ascii'); (rev/n).write_bytes(data); files[n]=digest(data)
    rc=rev/'catalog.json'
    def seal(entries):
        doc={'schema':1,'scope':'static-source-review','linked_index':INDEX,'source_manifest':MANIFEST,'runtime_authority':False,'observed_gameplay':False,'files':entries}
        b=json.dumps(doc,sort_keys=True).encode('ascii'); rc.write_bytes(b); return digest(b)
    pin=seal(files)
    root_receipt=tree/'source-manifest.json'
    candidate=b'{"invented":"source receipt"}\n'
    root_receipt.write_bytes(candidate)
    def run(value=pin): return post(scratch,tree,value,native,fixed,digest(candidate))
    good=run(); out={'positive_exact_tree':{'accepted':True,'files':good['files']}}
    def deny(label,code,action=run):
        try: action()
        except Refused as e:
            demand(e.code==code,'control-returned-wrong-code',label+':'+e.code); out[label]=e.code
        else: raise Refused('control-not-rejected',label)
    root_receipt.unlink(); deny('missing_compiler_manifest','missing-entry')
    root_receipt.write_bytes(candidate+b' '); deny('stale_compiler_manifest','digest')
    root_receipt.write_bytes(candidate)
    deny('wrong_external_catalog','digest',lambda:run('0'*64))
    rc.write_bytes(rc.read_bytes()+b'\n'); deny('stale_catalog_after_whitespace_change','digest'); seal(files)
    (rev/frozen).write_bytes(b'// other invented source\n'); fresh=seal({**files,frozen:digest((rev/frozen).read_bytes())})
    deny('fresh_catalog_wrong_detached_copy','source-copy',lambda:run(fresh)); (rev/frozen).write_bytes(fixed_bytes); seal(files)
    (rev/'query.py').write_bytes(b'# wrong workspace query copy\n'); fresh=seal({**files,'query.py':digest((rev/'query.py').read_bytes())})
    deny('fresh_catalog_wrong_query','source-copy',lambda:run(fresh)); (rev/'query.py').write_bytes(q.read_bytes()); seal(files)
    compiled.write_bytes(src_text+b'# detached inclusion\n'); deny('compiler_build_recipe_drift','digest'); compiled.write_bytes(src_text)
    derived=rev/'targets.tsv'; data=derived.read_bytes(); derived.write_bytes(b'x'*len(data)); deny('same_length_altered_index','digest'); derived.write_bytes(data)
    derived.unlink(); deny('missing_declared_index','missing-entry'); derived.write_bytes(data)
    alt=rev/'TARGETS.tsv'; derived.rename(alt); deny('case_changed_on_disk','unexpected-entry'); alt.rename(derived)
    for label,p in [('added_root_launch',tree/'launch.cmd'),('added_detached_build',rev/'methods/CMakeLists.txt'),('added_catalog_sibling',rev/'catalog.old')]:
        p.write_bytes(b'# inert unrelated file\n'); deny(label,'unexpected-entry'); p.unlink()
    p=rev/'unused'; p.mkdir(); deny('unlisted_empty_directory','unexpected-entry'); p.rmdir()
    derived.unlink(); derived.mkdir(); deny('directory_in_place_of_file','type'); derived.rmdir(); derived.write_bytes(data)
    # Byte-identical ordinary hardlinks are not independent physical payloads.
    origin=scratch/'standalone.txt'; origin.write_bytes(data); derived.unlink(); os.link(origin,derived)
    deny('byte_identical_external_hardlink','hardlink'); derived.unlink(); derived.write_bytes(data)
    try:
        alias=scratch/'dirlink'; alias.symlink_to(tree,target_is_directory=True)
    except OSError as e:
        out['directory_symlink']={'not_available':getattr(e,'winerror',e.errno)}
    else:
        deny('directory_symlink','link',lambda:post(scratch,alias,pin,native,fixed)); alias.unlink()
    if os.name=='nt':
        stream=Path(str(derived)+':invented'); stream.write_bytes(b'invented secondary stream')
        deny('extra_named_stream','named-stream'); stream.unlink()
    return out


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    if sys.argv[1:2]==['--invented']:
        parser.add_argument('--invented',required=True,type=Path,help='existing scratch directory; only a new temporary child is used')
        scratch=parser.parse_args().invented.resolve(strict=True)
        with tempfile.TemporaryDirectory(dir=scratch,prefix='invented-') as tmp:
            results=physical_controls(Path(tmp))
        print(json.dumps({'ok':True,'mode':'invented','physical_controls':results,'metadata_controls':positive_controls()},indent=2,sort_keys=True)); return
    parser.add_argument('--root',type=Path,required=True); parser.add_argument('--baseline',type=Path,required=True)
    for k in ('baseline-sha','baseline-catalog-sha','baseline-index-sha'): parser.add_argument('--'+k,required=True)
    parser.add_argument('--post',type=Path); parser.add_argument('--post-sha')
    a=parser.parse_args(); root=Path(os.path.abspath(a.root)); meta(root.lstat(),'d','root')
    demand((root/a.baseline).as_posix()==(root/W45/'generated').as_posix(),'baseline-path',a.baseline)
    demand((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==(SITES,CATALOG,INDEX),'baseline-pin','supplied baseline SHA')
    demand((a.post is None)==(a.post_sha is None),'post-pin','supply --post and --post-sha together')
    controls=positive_controls(); native,fixed,proof=pre(root)
    out={'ok':True,'mode':'pre','evidence':proof,'synthetic_controls':controls}
    if a.post is not None:
        out['mode']='post'; out['post']=post(root,root/a.post,a.post_sha,native,fixed)
    print(json.dumps(out,sort_keys=True,indent=2))


if __name__=='__main__':
    # The optional fixture mode is isolated from all real artifact paths.
    try: main()
    except (Refused,OSError,KeyError,TypeError,UnicodeError,ValueError,subprocess.SubprocessError) as e:
        print(json.dumps({'ok':False,'code':getattr(e,'code',type(e).__name__),'subject':getattr(e,'subject',str(e))},sort_keys=True)); sys.exit(1)
