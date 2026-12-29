"""W36 static publication/link verifier. No generator import, image load or execution.

Pins supplied on the command line are independent trust inputs, never receipts
computed from the candidate. A successful static projection grants no entry.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys
from types import ModuleType
from typing import NamedTuple

W34 = 'runs/sho-switch-data-913311e'
W35 = 'runs/sho-matrix-product-913311e'
W36 = 'runs/sho-sync-roots-913311e'
W35_SEALS = ('11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51',
             '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95')
W35_MANIFEST = 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8'
W35_INDEX = 'a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4'
W35_GENERATOR = 'f646b6c9e4b60f179ea30932a02ad0ebf13392bcc7d1791f3fcd833b4786e8a7'
W35_MATCHER = '1a99def24f882150d069307cb25291a07de01676574dbb542a1a4a64f3356067'
W31 = 'runs/sho-mutex-issuance-913311e'
INDEX = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
SITES = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
OLD = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
CTORS = '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16'
EDGES = '5887e86831f1d3100c0e0c1200a5d580ac66c2ae269a1b981a796d467bcf0a07'
MHELP = W31+'/output/MutexLink/tools/lift/check_mutex_link.py'
M_SHA = '15c436a72c98bbe9af0fa7471cc3f29aa7c7b3964f69c32ea5a3f83fcac4ba9b'
T_DIR = W34+'/verifiers/tools/lift/whole/'
T_SHA = 'daeeb6a32d3a65d28ba299c2e76e3f83c8243bd318829580f1ca178351bbd21e'
G_SHA = '00225ed855d67930558f17055d2a0a27e92d76c9e1e5ae7a6d939664856ef95e'
# Independently reconstructed from the paired/checked W36 patches against the
# sealed W34 snapshot (all comparisons LF-normalized). Not post-derived seals.
FRAME_ISSUER = {'mutex_create.hpp':'b57d49210c7f47ffde1db10da5fd35579c552a06273a75361754fb34b1971a5f',
                'anon_mutex.hpp':'a1d3375074e05ecad43ce169f834daeee09be22c415a094904b2a2f974746e4e',
                'mutex_guest.hpp':'7f940a086d06fe68643567fb9a7b7c22dd6714dc469075314a8414aff22c228a',
                'semaphore_create.hpp':'dcecc9152097df553f2a2932f32665d06bdf064ac666f14c4b74dbe09e116603'}
GEN = 'tools/lift/whole/generate.py'
PROD = 'tools/lift/whole/sync_calls.py'
PRODUCER_SHA = 'a68768943f25825f6e92e7eb322ec370ce898de1724aa5aee7b9d25d385e976e'
MUTEX, SEM = 'mutex_create', 'semaphore_create'
IMPORT = {MUTEX:'KERNEL32.dll!CreateMutexA', SEM:'KERNEL32.dll!CreateSemaphoreA'}
PRODUCTS = {'matrix_product':(0x696cac,0x8a495c,'d3dx9_36.dll!D3DXMatrixMultiply'),
            'normal_product':(0x696cd6,0x8a49d8,'d3dx9_36.dll!D3DXVec3TransformNormal')}
HEADER = 'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
PRODUCT_HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'


def need(value, message):
    if not value:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()


def pin(path, seal):
    data = path.read_bytes()
    need(sha(data) == seal, f'wrong seal: {path}')
    return data


def trusted(path, seal):
    # Only reviewed, immutable static readers; never code from --post or --lift.
    raw = pin(path,seal)
    name = '_sync_link_'+seal
    module = ModuleType(name)
    module.__file__ = str(path)
    sys.modules[name] = module
    exec(compile(raw, str(path), 'exec'), module.__dict__)
    return module


class Row(NamedTuple):
    pc: int
    owner: int
    resume: int
    slot: int
    service: str
    save: int
    cell: int
    registration: int
    exit: int
    close: int

    def tsv(self):
        return '\t'.join(x if isinstance(x,str) else hex(x) for x in self)+'\n'


# A ceiling, not a grant. W31's veto remains effective without independently
# approved full rows, structural proof, ingress review and separate issuer checks.
CEILING = (
    Row(0x89725b,0x897250,0x897261,0x8a40b0,SEM,0x897266,0xa67558,0x89726b,0x8a1340,0x8a1346),
    Row(0x89728b,0x897280,0x897291,0x8a40b0,SEM,0x897296,0xa6755c,0x89729b,0x8a1350,0x8a1356),
    Row(0x89a356,0x89a350,0x89a35c,0x8a40fc,MUTEX,0x89a361,0xa6ecd0,0x89a36d,0x8a2b40,0x8a2b6d),
    Row(0x89a396,0x89a390,0x89a39c,0x8a40fc,MUTEX,0x89a3a1,0xa6ed38,0x89a3ad,0x8a2b80,0x8a2bad))


def selection(raw):
    lines = raw.decode('ascii').splitlines(keepends=True)
    need(lines[:1] == [HEADER], 'approval header or line endings')
    by_line = {r.tsv():r for r in CEILING}
    need(all(s in by_line for s in lines[1:]),'approval outside exact four-row ceiling')
    chosen = [by_line[s] for s in lines[1:]]
    need(chosen == sorted(set(chosen)), 'duplicate or unordered approval')
    return chosen


def inventory(folder, files):
    need(folder.is_dir() and not folder.is_symlink() and not folder.is_junction(),'aliased publication root')
    entries = set(files) | {'generated.json'}
    dirs = {Path(name).parent.as_posix() for name in entries} - {'.'}
    for name in ['.',*dirs]:
        children = set()
        for p in (folder/name).iterdir():
            key = p.relative_to(folder).as_posix()
            need(not p.is_symlink() and not p.is_junction() and
                 (p.is_dir() if key in dirs else p.is_file()),f'foreign publication object: {key}')
            children.add(key)
        need(children == {k for k in entries|dirs if Path(k).parent.as_posix()==name},'generated file set drift')


def verify_files(folder, files):
    inventory(folder,files)
    for rel, expected in files.items():
        need(digest(folder/rel)==expected, f'payload drift: {rel}')


def ledger(raw):
    lines = raw.decode('ascii').splitlines(keepends=True)
    need(lines[:1]==['va\tservice\timport\n'],'service ledger header')
    rows = {}
    for line in lines[1:]:
        m = re.fullmatch(r'(0x[1-9a-f][0-9a-f]*)\t([a-z][a-z0-9_]*)\t([^\t\n\r]+)\n',line)
        need(m, 'malformed service row')
        pc = int(m[1],16)
        need(pc>next(reversed(rows),0),'duplicate or unordered service')
        rows[pc] = (m[2],m[3])
    return rows


class Effect(NamedTuple):
    pc: int
    owner: int
    service: str
    label: str
    target: int = 0
    offsets: tuple = ()

    def dimensions(self):
        return (5,3,hex(self.target),'call-thunk') if self.target else (6,4,'','import:'+self.label)

    def site(self,active):
        size,ops,target,reason = self.dimensions()
        kind = 'service' if active else 'stop'
        return f'{self.pc:#x}\t{size}\t{ops}\t{self.owner:#x}\tCALL\t{kind}\t{target}\t{"" if active else reason}\n'.encode()

    def band_edit(self,data):
        size,ops,_,reason = self.dimensions()
        pre = f'case {self.pc:#x}:\n// guest {self.pc:#x} size={size} ops={ops} kind='.encode()
        a = data.index(pre)
        need(a>0 and data[a-1]==10 and data.find(pre,a+1)<0,'ambiguous source case')
        prefix = pre+f'stop\nreturn stop({self.pc:#x},"CALL","{reason}"); // '.encode()
        need(data.startswith(prefix,a),'not original stop arm')
        end = data.index(b'\n',a+len(prefix))+1
        new = pre+f'service\nlocal_call(m,{self.pc:#x},Service::{self.service});\n'.encode()
        if data.startswith(b'default:',end):
            need(self.target,'sync resume not in same dispatch block')
            new += f'return {{{self.owner:#x},{self.pc+size:#x}}};\n'.encode()
        else:
            need(data.startswith(f'case {self.pc+size:#x}:\n'.encode(),end),'wrong ordinary continuation')
        return data[a:end],new


def product_projection(raw, image):
    lines = raw.decode('ascii').splitlines(keepends=True)
    need(lines[:1] == [PRODUCT_HEADER],'W35 approval schema')
    changes = []
    imports = image.imports()
    for line in lines[1:]:
        fields = line.removesuffix('\n').split('\t')
        need(len(fields)==9 and fields[5] in PRODUCTS and line.endswith('\n'), 'unapproved predecessor service')
        pc,owner,resume,target,slot = map(lambda s:int(s,16), fields[:5])
        service = fields[5]
        t,s,label = PRODUCTS[service]
        need(all(re.fullmatch(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})',x) for x in fields[6:]), 'noncanonical W35 offsets')
        need(fields[:5]==list(map(hex,(pc,owner,resume,target,slot))) and (target,slot)==(t,s) and
             resume==pc+5 and (not changes or changes[-1].pc<pc), 'incorrect product tuple')
        need(image.guest(pc,5)==b'\xe8'+struct.pack('<i',t-resume) and
             image.guest(t,6)==b'\xff\x25'+struct.pack('<I',s) and imports[label]==[s], 'wrong product E8/slot/import')
        changes.append(Effect(pc,owner,service,label,t,tuple(int(x,16) for x in fields[6:])))
    return changes


def projected(helper, folder, catalog, effects):
    files = dict(catalog['files'])
    def read(k): return pin(folder/k,files[k])
    sites = read('sites.tsv')
    services = ledger(read('services.tsv'))
    prior = len(services)
    blocks,starts,edges = helper.tables(read('program.cpp'))
    by_pc = {e.pc:e for e in effects}
    groups = defaultdict(list)
    for e in effects:
        need(e.pc not in services and helper.block_for(e.pc,blocks,starts)[2]==e.owner,'already active or wrong dispatch owner')
        groups[f'bands/{e.pc & ~65535:08x}.cpp'].append(e)
        services[e.pc] = (e.service,e.label)
    files['sites.tsv'] = helper.exact_hash(sites,[(e.site(False),e.site(True)) for e in effects],'sites.tsv')
    for rel,group in groups.items():
        data = read(rel)
        files[rel] = helper.exact_hash(data,[e.band_edit(data) for e in group],rel)
    files['services.tsv'] = sha(b'va\tservice\timport\n'+b''.join(f'{p:#x}\t{s}\t{n}\n'.encode() for p,(s,n) in sorted(services.items())))
    files['functions.tsv'],cleared = helper.owner_changes(read('functions.tsv'),by_pc)
    stats = helper.obj(read('program.json'))
    need(stats['local_effects']==stats['kinds']['service']==prior and stats['kinds']['switch']==2, 'bad predecessor census')
    stats['local_effects'] += len(effects)
    stats['kinds']['service'] += len(effects)
    stats['kinds']['stop'] -= len(effects)
    stats['functions_with_stops'] -= cleared
    # Regenerate *order* as well as counts; equal frequencies retain order of
    # first still-held occurrence (not predecessor frequency rank).
    stop_counts = Counter()
    for line in io.BytesIO(sites):
        if b'\tstop\t' in line:
            pc,_,_,_,_,_,_,reason = line[:-1].split(b'\t')
            if int(pc,16) not in by_pc:
                stop_counts[reason.decode('ascii')] += 1
    need(sum(stop_counts.values())==stats['kinds']['stop'],'original stop accounting')
    stats['stops'] = dict(stop_counts.most_common())
    files['program.json'] = sha((json.dumps(stats,indent=2)+'\n').encode())
    return files,services,(blocks,starts,edges),sites


def original(helper, root, image, chosen):
    rows = list(csv.DictReader(io.StringIO(pin(root/W34/'checks/constructors.tsv',CTORS).decode('ascii')),delimiter='\t'))
    need(len(rows)==1301,'wrong dormant population')
    by_slot = {int(r['slot_index']):r for r in rows}
    imports = image.imports()
    policy = csv.DictReader(io.StringIO(pin(root/'tools/offline/checkpoints.tsv',helper.POLICY).decode('utf8')),delimiter='\t')
    denied = {int(r['primary_va'],16) for r in policy if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    need(0x694da1 in denied,'missing constructor traversal veto')
    for r in chosen:
        i = CEILING.index(r)
        entry = by_slot[(1224,1225,1641,1643)[i]]
        need(entry['class']=='blocked-certain' and entry['first_effect']=='import:'+IMPORT[r.service] and not entry['call_path'] and
             (entry['root'],entry['first_owner'],entry['first_site'],entry['first_mnemonic'])==(hex(r.owner),hex(r.owner),hex(r.pc),'CALL') and
             image.data(int(entry['slot_va'],16)-image.base,4)==helper.dword(r.owner),'dormant slot/first effect drift')
        need(imports[IMPORT[r.service]]==[r.slot] and imports['KERNEL32.dll!CloseHandle']==[0x8a40f8],'IAT/ILT name drift')
        need(not denied.intersection(range(r.owner,r.registration+7)) and not denied.intersection(range(r.exit,r.close+7)),'policy veto')
        pack = helper.dword
        pro = bytes.fromhex('6a0068ff7f00006a006a00') if r.service==SEM else bytes.fromhex('6a006a006a00')
        tail = b'' if r.service==SEM else b'\xc6\x05'+pack(r.cell+4)+b'\x00'
        need(image.guest(r.owner,r.registration+7-r.owner)==pro+b'\xff\x15'+pack(r.slot)+b'\x68'+pack(r.exit)+
             b'\xa3'+pack(r.cell)+tail+b'\xe8'+struct.pack('<i',0x694c8c-r.registration-5)+b'\x59\xc3','root byte relation')
        prefix = b'' if r.service==SEM else (b'\xa1'+pack(r.cell-8)+bytes.fromhex('85c0741e568d9b000000008b3050e8')+
                 struct.pack('<i',0x69501a-(r.exit+24))+bytes.fromhex('83c40485f68bc6a3')+pack(r.cell-8)+bytes.fromhex('75ea5e'))
        need(image.guest(r.exit,r.close+7-r.exit)==prefix+b'\xa1'+pack(r.cell)+b'\x50\xff\x15'+pack(0x8a40f8)+b'\xc3','wrong deferred exit/stop topology')


def compiler_inputs(root, before, approved, generator, producer):
    need(producer==PRODUCER_SHA,'not the independently reviewed W36 producer')
    need(all(isinstance(s,str) and re.fullmatch('[0-9a-f]{64}',s) for s in (generator,producer)) and generator!=producer and
         before[GEN]!=generator and PROD not in before and W36+'/approved.tsv' not in before,'independent current generator/producer pins required')
    pin(root/GEN,generator); pin(root/PROD,producer)
    need((root/W36/'approved.tsv').read_bytes()==approved,'active producer approval bytes mismatch')
    return {**before,GEN:generator,PROD:producer,W36+'/approved.tsv':sha(approved)}


def publication(post, before, files, compiler):
    verify_files(post,files)
    expected = {**before,'files':files,'inputs':{**before['inputs'],'compiler':compiler}}
    raw = (json.dumps(expected,indent=2,sort_keys=True)+'\n').encode()
    need((post/'generated.json').read_bytes()==raw,'candidate catalog differs from independent projection')
    return sha(raw)


def runtime(helper, root, predecessor, snapshot, rows):
    lift = root/'tools/lift'
    whole = lift/'whole'
    def prior(name):
        rel = 'tools/lift/whole/'+name
        return pin(predecessor/'source'/rel,snapshot[rel]).decode('utf8')
    def text(name): return (whole/name).read_text(encoding='utf8')
    def body(s): return helper.plain(s.replace('\r\n','\n')).strip()
    def lines(s): return [line.strip() for line in body(s).splitlines() if line.strip()]
    has_sem = bool(rows[SEM])
    def stem(name): return 'tools/lift/whole/'+name
    # Only the reviewed, local issuer/frame sources may move; no bootstrap,
    # startup, control policy, loader, ordinary transfer or machine changes.
    existing = {k for k in snapshot if k.startswith('tools/lift/') and Path(k).suffix in {'.cpp','.hpp','.h','.inc'}}
    mutable = {stem(n) for n in ('service.cpp','service.hpp','mutex_sites.hpp','mutex_create.hpp','mutex_guest.hpp','anon_mutex.hpp')}
    extra = {stem('semaphore_sites.hpp'),stem('semaphore_create.hpp')} if has_sem else set()
    actual = {p.relative_to(root).as_posix() for p in lift.rglob('*') if p.suffix in {'.hpp','.cpp','.h','.inc'}}
    need(actual==existing|extra,'foreign or missing runtime source/header')
    for name in existing-mutable:
        need(digest(root/name)==snapshot[name],f'changed predecessor runtime: {name}')
    for n,seal in FRAME_ISSUER.items():
        if n=='semaphore_create.hpp' and not has_sem: continue
        allowed={seal} if has_sem else {seal,sha(prior(n).replace('\r\n','\n').encode('utf8'))}
        need(sha(text(n).encode('utf8')) in allowed,'unreviewed issuer/frame runtime: '+n)
    for d in (lift,whole):
        need(not any(p.is_file() and not p.suffix for p in d.iterdir()),'possible standard-header shadow')
    enum = helper.enum_names(text('service.hpp'))
    prior_enum = helper.enum_names(prior('service.hpp'))
    new_names = [*prior_enum, *([SEM] if has_sem else [])]
    need(list(enum)==new_names,'wrong or reordered Service ordinals')
    def without_enum(s):
        stripped,n=re.subn(r'(?m)^enum class Service\s*\{[^{}]*\};','',body(s))
        need(n==1,'ambiguous Service declaration')
        return lines(stripped)
    need(without_enum(text('service.hpp'))==without_enum(prior('service.hpp')),'Frame/ABI header drift')
    impl = body(text('service.cpp'))
    if has_sem:
        label=r'case Service::semaphore_create\s*:'
        signature=r'return\s*\{\s*4\s*,\s*false\s*,\s*true\s*\}\s*;'
        for expr in (r'^#include "semaphore_create.hpp"$', label+r'\s*(?:whole::)?semaphore_create\(m,\s*frame\);\s*break;'):
            impl,n = re.subn(expr,'',impl,flags=re.M)
            need(n==1,'missing unique semaphore include/dispatch')
        # The new signature may have its own literal return, or share an
        # existing adjacent case group returning exactly the same tuple.
        sig=re.search(label+r'\s*((?:case Service::[a-z_]+\s*:\s*)*)'+signature,impl)
        need(sig,'missing exact four-dword stdcall signature')
        original=prior('service.cpp')
        short=re.sub(label,'',impl,count=1)
        if lines(short)==lines(original): impl=short
        else: impl=impl[:sig.start()]+sig[1]+impl[sig.end():]
    need(lines(impl)==lines(prior('service.cpp')),'prior service dispatcher, call length or common finish changed')
    for family in (MUTEX,SEM):
        if not rows[family]: continue
        namespace = family.split('_')[0]+'_guest'
        hdr = text(family.split('_')[0]+'_sites.hpp')
        # W31 parses the full canonical grammar; change a single namespace token,
        # not arbitrary content or type names, to reuse that exact check.
        need(body(hdr).count('namespace whole::'+namespace)==1,'wrong rule namespace')
        helper.rule_header(hdr.replace('namespace whole::'+namespace,'namespace whole::mutex_guest'),{r.pc:r for r in rows[family]})
    return enum


def host_imports(pe):
    need(struct.unpack_from('<I',pe.raw,pe.dd-4)[0]==16 and all(struct.unpack_from('<II',pe.raw,pe.dd+8*i)==(0,0) for i in (0,11,13,14)),
         'extra export/bound/delay import or managed entry')
    at,size = struct.unpack_from('<II',pe.raw,pe.dd+8)
    imports = {}
    for off in range(at,at+size-19,20):
        lookup,stamp,chain,module,iat = struct.unpack('<5I',pe.data(off,20,b'.rdata'))
        if not any((lookup,stamp,chain,module,iat)):
            return imports
        dll = pe.string(module)
        need(lookup and iat and not stamp and dll not in imports,'duplicate/bound host DLL')
        names = []
        for i in range(65536):
            raw = pe.data(lookup+8*i,8)
            need(pe.data(iat+8*i,8)==raw,'host ILT/IAT differ')
            value, = struct.unpack('<Q',raw)
            if not value: break
            need(value < 2**32,'ordinal or invalid host import')
            names.append(pe.string(value+2))
        else: raise ValueError('unbounded host import table')
        need(len(set(names))==len(names),'duplicate host import')
        imports[dll] = sorted(names)
    raise ValueError('unterminated host import descriptors')


SIG = b'(anonymous namespace)::signature(unsigned int, whole::Service)'
SIG_SWITCH = re.compile(rb'\x48\x83\xec(?P<stack>.)\x48\x89\x4c\x24(?P<out>.)\x48\x89\xc8\x48\x89\x44\x24(?P<ret>.)\x48\x89\x4c\x24.\x89\x54\x24.\x44\x89\x44\x24(?P<ord>.)\x8b\x44\x24(?P=ord)\x48\x89\x44\x24(?P<idx>.)\x48\x83\xe8(?P<max>.)\x0f\x87(?P<default>.{4})\x48\x8b\x4c\x24(?P=idx)\x48\x8d\x05(?P<table>.{4})\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


def signatures(h,pe,at,end,enum):
    m = SIG_SWITCH.match(pe.data(at,min(80,end-at),b'.text'))
    need(m and m['max'][0]==len(enum)-1<128,'unbound or stale signature ordinal table')
    t = at+m.end('table')+h.s32(m['table'])
    cases = [t+x for x, in struct.iter_unpack('<i',pe.data(t,4*len(enum),b'.rdata'))]
    default = at+m.end('default')+h.s32(m['default'])
    need(all(at+m.end()<=a<end for a in cases+[default]),'foreign signature destination')
    for name,n in ((MUTEX,3),(SEM,4)):
        if name not in enum: continue
        case = cases[enum[name]]
        record = b'\x48\x8b\x44\x24'+m['out']+b'\xc7\x00'+h.dword(n)+bytes.fromhex('c6400400c6400501c6400600c7400804000000')
        need(case+len(record)+5<=end and pe.data(case,len(record),b'.text')==record,'wrong linked stdcall arguments/result width')
        jump = case+len(record)
        tail = pe.data(jump,5,b'.text')
        ep = jump+5+h.s32(tail,1) if tail[0]==0xe9 else jump+2+int.from_bytes(tail[1:2],'little',signed=True) if tail[0]==0xeb else jump
        expected = b'\x48\x8b\x44\x24'+m['ret']+b'\x48\x83\xc4'+m['stack']+b'\xc3'
        need(at<=ep<end and pe.data(ep,len(expected),b'.text')==expected,'signature result not returned')


def no_interior_keys(cases,default,lo,hi,allowed):
    need(lo<hi and not lo<=default<hi,'default enters the selected create/push/save chain')
    need(all(not lo<=addr<hi or allowed.get(key)==addr for key,addr in enumerate(cases)) and
         all(0<=key<len(cases) and cases[key]==addr for key,addr in allowed.items()),
         'other switch key enters selected create/push/save chain')


def chain(h,pe,r,lo,end,sy,ordinal,calls):
    result=h.selected_case(pe,r,lo,end,sy,ordinal,calls)
    a,b,c=(int(result[k],16) for k in ('case_rva','resume_rva','save_rva'))
    m=h.SWITCH.match(pe.data(lo,min(80,end-lo),b'.text'))
    t=lo+m.end('table')+h.s32(m['table']); default=lo+m.end('default')+h.s32(m['default'])
    cases=[t+x for x, in struct.iter_unpack('<i',pe.data(t,4*(1+m['max'][0]),b'.rdata'))]
    # selected_case checked a's complete Client/pc/ordinal/CALL and adjacent
    # continuation b. From c the actual Win64 EAX-save helper setup consumes
    # load (5), PC (5), cell (6), E8 (5). In the no-push W31 shape b == c.
    need(c+21<=end,'save call leaves unwind extent')
    no_interior_keys(cases,default,a,c+21,{r.pc-r.owner:a,r.resume-r.owner:b,r.save-r.owner:c})
    return result


def frame_dispatch(h,pe,sy,windows,enum,families,earlier=()):
    body = sy[h.BODY]; end = windows[body]
    code = pe.data(body,end-body,b'.text')
    pro = h.BODY_PROLOGUE.match(code)
    need(pro,'unknown local body frame')
    matches = [m for m in h.BODY_SWITCH.finditer(code) if m['ordinal']==pro['ordinal']]
    need(len(matches)==1,'ambiguous local Service ordinal switch')
    m = matches[0]
    first = -int.from_bytes(m['neg'],'little',signed=True); bound=m['max'][0]
    need(first>=0 and bound<128 and first+bound==len(enum)-1,'wrong local Body Service bound')
    t = body+m.end('table')+h.s32(m['table'])
    cases = [t+x for x, in struct.iter_unpack('<i',pe.data(t,4*(bound+1),b'.rdata'))]
    default = body+m.end('default')+h.s32(m['default'])
    need(all(body+m.end()<=a<end for a in cases+[default]),'foreign body case')
    reference = None
    for n,sym in [('move_secure',h.MOVE),('control_precision',h.PRECISION),*families.items()]:
        idx = enum[n]-first
        need(0<=idx<=bound,'missing body ordinal')
        a = cases[idx]
        need(a+26<=end,'truncated body case')
        row = pe.data(a,26,b'.text')
        need(row[:8]==b'\x48\x8b\x8c\x24'+pro['client'] and row[8:12]==b'\x48\x8d\x94\x24' and h.target(pe,a+16)==sy[sym],f'{n}: wrong native frame dispatch')
        if n in families:
            need(not a<=default<a+21 and all(j==idx or not a<=other<a+21 for j,other in enumerate(cases)), 'cross-ordinal or default guard entry')
        after=a+21
        finish=after+5+h.s32(row,22) if row[21]==0xe9 else after+2+int.from_bytes(row[22:23],'little',signed=True) if row[21]==0xeb else after
        identity=(row[12:16],finish)
        need(body<=finish<end and (reference is None or identity==reference),f'{n}: mismatched Frame/retirement')
        reference=identity
    for names,symbol in earlier:
        keys={enum[name]-first for name in names}
        need(all(0<=key<=bound for key in keys),'missing earlier rule-table ordinal')
        arms={cases[key] for key in keys}
        need(len(arms)==1,'split earlier rule-table dispatch')
        a=arms.pop()
        # Unlike the two typed sync frames, these adapters also receive the
        # original spilled Service in R8D. All approved ordinals and *only*
        # those ordinals can reach this previous common adapter setup.
        prefix=b'\x48\x8b\x8c\x24'+pro['client']+b'\x44\x8b\x84\x24'+pro['ordinal']+b'\x48\x8d\x94\x24'+reference[0]
        after=a+len(prefix)+5
        need(after+5<=end and pe.data(a,len(prefix),b'.text')==prefix and h.target(pe,after-5)==sy[symbol],
             'changed previous rule adapter, client, Service or Frame')
        need(not a<=default<after and all(i in keys or not a<=addr<after for i,addr in enumerate(cases)),
             'foreign ordinal enters earlier rule adapter')
        row=pe.data(after,5,b'.text')
        finish=after+5+h.s32(row,1) if row[0]==0xe9 else after+2+int.from_bytes(row[1:2],'little',signed=True) if row[0]==0xeb else after
        need(finish==reference[1],'earlier rule adapter has a different retirement')
    return hex(reference[1])


def rule_span(pe,linkmap,addr,ns,length,seal):
    symbol = f'_ZN5whole{len(ns)}{ns}5rulesE'.encode()
    pattern = rb'(?m)^([0-9a-fA-F]{8}) ([0-9a-fA-F]{8}) +(\d+) +(CMakeFiles/skyrace-offline\.dir/[^:\r\n]+\.obj):\(\.rdata\$'+symbol+rb'\)\r?$'
    members = set(re.findall(pattern,linkmap))
    need(len(members)==1,'ambiguous or missing typed rule contribution')
    va,size,_,owner=members.pop()
    need(owner==b'CMakeFiles/skyrace-offline.dir/whole/service.cpp.obj' and int(va,16)==addr and int(size,16)==length and addr%4==0 and
         sha(pe.data(addr,length,b'.rdata'))==seal,'stale/oversized/cross-family rule contributions')
    return {'rva':hex(addr),'bytes':length,'sha256':seal,'object':owner.decode()}


def rules_object(h,pe,linkmap,addr,family,rows):
    packed=b''.join(struct.pack('<III',r.pc,r.save,r.cell) for r in rows)
    return rule_span(pe,linkmap,addr,family.split('_')[0]+'_guest',len(packed),sha(packed))


def preflight_rva(linkmap,namespace,arity):
    # Clang/LLD may retain the deduced return type in this template's name.
    pattern = (rb'(?m)^([0-9a-fA-F]{8}) 00000000 +0 +(?:auto const& |auto const &|const auto& )?whole::sync_frame_detail::preflight<'
               +rb'(?:\(?&?whole::'+namespace.encode()+rb'::rules\)?), '+str(arity).encode()+rb'u>\(whole::Client&, whole::Frame&\)\r?$')
    matches={int(x,16) for x in re.findall(pattern,linkmap)}
    need(len(matches)==1,'missing/ambiguous typed preflight specialization for '+namespace)
    return matches.pop()


def calls_to(h,pe,windows,at,target):
    need(at in windows and target in windows, 'unbounded helper/callee')
    return list(h.near(pe.data(at,windows[at]-at,b'.text'),at,target))


def has_table(h,pe,windows,at,address):
    code = pe.data(at,windows[at]-at,b'.text')
    return any(at+m.end()+h.s32(m[1])==address for m in re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d](.{4})',code,re.S))


HOLD = re.compile(rb'(?m)^(0x[0-9a-f]+)\t\d+\t\d+\t(?:0x[0-9a-f]+)?\t([A-Z0-9]+)\tstop\t[^\t\n]*\t((?:import|import-value):KERNEL32\.dll!(?:CreateMutex[AW]|CreateSemaphore[AW]|WaitForSingleObject|ReleaseMutex|ReleaseSemaphore|CloseHandle|DuplicateHandle)|offline:crt\.constructor_dispatch|import-value:MSVCR80\.dll!_decode_pointer)\n')


# These compiler forms cover the *actual* short-root and long-CRT -O0
# switches. Match the incoming EDX spill through to the signed table load;
# a stop signature elsewhere in the right function is not an active refusal.
GATE_SWITCH = re.compile(rb'(?:\x48\x83\xec.|\x48\x81\xec.{4})'
    rb'(?:\x48\x89\x4c\x24.|\x48\x89\x8c\x24.{4})'
    rb'(?:\x89\x54\x24(?P<p8>.)\x8b\x44\x24(?P=p8)|\x89\x94\x24(?P<p32>.{4})\x8b\x84\x24(?P=p32))'
    rb'\x05(?P<neg>.{4})\x89\xc1\x48\x89\x4c\x24(?P<idx>.)'
    rb'(?:\x83\xe8(?P<b8>.)|\x2d(?P<b32>.{4}))'
    rb'(?:\x0f\x87(?P<d32>.{4})|\x77(?P<d8>.))\x48\x8b\x4c\x24(?P=idx)'
    rb'\x48\x8d\x05(?P<table>.{4})\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


def gate_case(h,pe,start,end,lo,hi,pc,stop,reason):
    m=GATE_SWITCH.match(pe.data(start,min(end-start,110),b'.text'))
    need(m and h.s32(m['neg'])==-lo,'unbound held switch origin')
    bound=int.from_bytes(m['b8'] or m['b32'],'little',signed=True)
    key=pc-lo
    need(0<=key<=bound<hi-lo<=0x1000,'held switch bound is not owned')
    field='d8' if m['d8'] else 'd32'
    default=start+m.end(field)+int.from_bytes(m[field],'little',signed=True)
    table=start+m.end('table')+h.s32(m['table'])
    targets=[table+x for x, in struct.iter_unpack('<i',pe.data(table,4*(bound+1),b'.rdata'))]
    arm=targets[key]
    need(all(start+m.end()<=a<end for a in targets+[default]) and arm+24<=end and not arm<=default<arm+24 and
         all(i==key or not arm<=a<arm+24 for i,a in enumerate(targets)),'aliased/out-of-owner held case')
    row=pe.data(arm,24,b'.text')
    need(row[:5]==b'\xb9'+h.dword(pc) and row[5:8]==b'\x48\x8d\x15' and row[12:15]==b'\x4c\x8d\x05' and
         h.target(pe,arm+19)==stop and (pe.string(arm+12+h.s32(row,8)),pe.string(arm+19+h.s32(row,15)))==reason,
         'actual held switch arm not bound to its own PC, mnemonic and reason')
    return hex(arm)


def held(sites,selected):
    result = {int(m[1],16):(m[2].decode(),m[3].decode()) for m in HOLD.finditer(sites) if int(m[1],16) not in selected}
    for pc,owner in ((0x8a2b53,0x8a2b40),(0x8a2b93,0x8a2b80)):
        need(f'\n{pc:#x}\t5\t3\t{owner:#x}\tCALL\tstop\t0x69501a\tcall-thunk\n'.encode() in sites,'lost held array-delete edge')
        result[pc]=('CALL','call-thunk')
    need({0x694da1,0x694bff,*[r.close for r in CEILING]}<=result.keys(),'missing shutdown or startup gate')
    return result


def native_ingress(code,base,windows,allowed):
    starts=sorted(allowed); seen=set()
    for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',code):
        field=m.end()
        if field+4>len(code): continue
        target=base+field+4+struct.unpack_from('<i',code,field)[0]
        i=bisect_right(starts,target)-1
        if i<0 or target>=windows[starts[i]]: continue
        home=starts[i]; at=base+m.start()
        if home<=at<windows[home] and target!=home: continue
        need(m[0]==b'\xe8' and target==home and allowed[home]==at,'foreign native transfer into sync guard/preflight/issuer')
        seen.add(home)
    need(seen==allowed.keys(),'missing native issuance caller')


def prior_rule_specs(product,enum):
    specs={'crt_reserve_detail':('crt_reserve',240,'839c4297c11f7a1d1a2f81f68d74be00c3b5b4f56f6a508402b4cd1c74958731'),
           'matrix_detail':('matrix_boundary',128,'27c3ec6624354824c1b69e921db18233d4a79f061921e21eb364d51561563659')}
    if product:
        packed=b''.join(struct.pack('<5I',e.pc,enum[e.service],*e.offsets) for e in product)
        specs['product_detail']=('product_boundary',len(packed),sha(packed))
    return specs


def physical(h,pe,linkmap,services,enum,tables,rows,holds,old_frame,imports,product=()):
    blocks,starts,edges = tables
    family_syms={f:(f+'(whole::Client&, whole::Frame&)').encode() for f in rows if rows[f]}
    rule_syms={f:(f.split('_')[0]+'_guest::rules').encode() for f in family_syms}
    issuers={f:('mutex_guest::State::'+('create_semaphore' if f==SEM else 'create')+
                '(pcode::GuestMemory&, unsigned int, unsigned int, unsigned int, unsigned int)').encode() for f in family_syms}
    wanted = {h.CALL,h.STOP,h.PUSH,h.SAVE,h.BODY,h.MOVE,h.PRECISION,SIG,b'program()',b'client',b'blocks',b'edges',
              *family_syms.values(),*rule_syms.values(),*issuers.values(),*(b[3] for b in blocks)}
    specs=prior_rule_specs(product,enum)
    table_symbols={ns:((ns+'::rules').encode(),(g+'(whole::Client&, whole::Frame&, whole::Service)').encode()) for ns,(g,_,_) in specs.items()}
    wanted.update(s for pair in table_symbols.values() for s in pair)
    wanted.update((b'storage_rules()',b'storage_rules()::rules'))
    sy = h.symbols(linkmap,wanted)
    prog,client,bt,et = (sy[k] for k in (b'program()',b'client',b'blocks',b'edges'))
    need(host_imports(pe)=={k:sorted(v) for k,v in imports.items()},'changed linked DLL/name import set')
    need(pe.data(prog,8,b'.text')==b'\x48\x8d\x05'+struct.pack('<i',client-prog-7)+b'\xc3' and
         struct.unpack('<I4xQQQQ',pe.data(client,40,b'.rdata'))==(0x694faa,pe.base+bt,len(blocks),pe.base+et,len(edges)),'inactive program or changed spans')
    for b,x in zip(blocks,h.BR.iter_unpack(pe.data(bt,len(blocks)*h.BR.size,b'.rdata')),strict=True):
        need(x==(*b[:3],pe.base+sy[b[3]]),'physical dispatch pointer/PC/owner drift')
    need(sha(pe.data(et,len(edges)*h.ER.size,b'.rdata'))==EDGES,'physical ordinary/typed edge authority drift')
    windows = h.unwind(pe)
    prior_tables={}
    for ns,(_,length,seal) in specs.items():
        span,guard=(sy[s] for s in table_symbols[ns])
        prior_tables[ns]=rule_span(pe,linkmap,span,ns,length,seal)
        need(guard in windows and has_table(h,pe,windows,guard,span) and len(calls_to(h,pe,windows,sy[h.BODY],guard))==1,
             'unbound predecessor rules: '+ns)
    storage=sy[b'storage_rules()::rules']; guard=sy[b'storage_rules()']
    need(storage+12000==client and sha(pe.data(storage,12000,b'.rdata'))=='63f7cd372627b1f16c22f697087d40e5ef926d46ab757ef6129c28125a3390c8' and
         has_table(h,pe,windows,guard,storage),'predecessor allocation/release rules drift')
    prior_tables['allocation_release']={'rva':hex(storage),'records':1000,'bytes':12000}
    expected = {}
    for pc,(s,_) in services.items():
        _,_,owner,fn=h.block_for(pc,blocks,starts)
        need(owner and sy[fn] in windows,'service outside active owner')
        expected[pc]=enum[s],sy[fn]
    start,end,_,_=pe.sections[b'.text']; code=pe.data(start,end-start,b'.text')
    physical_calls=h.physical_calls(code,start,sy[h.CALL],expected,windows)
    held_count=h.held_calls(code,start,pe,sy,windows,blocks,starts,holds)
    gates={}
    for pc in sorted(({0x694da1,0x694bff,0x8a2b53,0x8a2b93}|{r.pc for r in CEILING}|{r.close for r in CEILING}) & holds.keys()):
        lo,hi,_,name=h.block_for(pc,blocks,starts); host=sy[name]
        gates[hex(pc)]=gate_case(h,pe,host,windows[host],lo,hi,pc,sy[h.STOP],holds[pc])
    need(len(calls_to(h,pe,windows,sy[h.CALL],sy[h.BODY]))==1 and len(calls_to(h,pe,windows,sy[h.BODY],sy[SIG]))==1,'missing live local_call/body/signature')
    signatures(h,pe,sy[SIG],windows[sy[SIG]],enum)
    prior_groups={'crt_reserve_detail':('c_allocate','aligned_allocate'),
                  'matrix_detail':('matrix_translation','matrix_scaling','matrix_transpose'),
                  'product_detail':('matrix_product','normal_product')}
    finish=frame_dispatch(h,pe,sy,windows,enum,family_syms,[(prior_groups[ns],pair[1]) for ns,pair in table_symbols.items()])
    result={}; guards={}; receipt_sites={}; allowed_native={}
    for f,callee in family_syms.items():
        addr = sy[rule_syms[f]]; guard = sy[callee]
        result[f]=rules_object(h,pe,linkmap,addr,f,rows[f])
        home = guard if old_frame else preflight_rva(linkmap,f.split('_')[0]+'_guest',3 if f==MUTEX else 4)
        need(home in windows and (old_frame or len(calls_to(h,pe,windows,guard,home))==1) and
             has_table(h,pe,windows,home,addr),'typed preflight not bound to its own rule object')
        adapters=[(sy[h.BODY],guard),(guard,sy[issuers[f]])]+([] if old_frame else [(guard,home)])
        for src,dst in adapters:
            refs=calls_to(h,pe,windows,src,dst)
            need(dst not in allowed_native and len(refs)==1,'missing, aliased or repeated typed issuer path')
            allowed_native[dst]=refs[0]
        guards[f]=(home,guard)
        for r in rows[f]:
            lo=sy[h.block_for(r.pc,blocks,starts)[3]]
            receipt_sites[hex(r.pc)]=chain(h,pe,r,lo,windows[lo],sy,enum[f],physical_calls)
    native_ingress(code,start,windows,allowed_native)
    if len(guards)==2:
        spans=sorted((sy[rule_syms[f]],sy[rule_syms[f]]+result[f]['bytes']) for f in guards)
        need(spans[0][1]<=spans[1][0],'overlapping typed rule storage')
        for f,other in ((MUTEX,SEM),(SEM,MUTEX)):
            home,guard=guards[f]
            need(not has_table(h,pe,windows,home,sy[rule_syms[other]]) and not calls_to(h,pe,windows,guard,guards[other][0]) and
                 not calls_to(h,pe,windows,guard,sy[issuers[other]]) and guards[other][0]!=home,'cross-family table/issuer reference')
    return {'local_calls':len(physical_calls),'held_refusals':held_count,'active_hold_cases':gates,'blocks':len(blocks),'edges':len(edges),'rules':result,'prior_tables':prior_tables,
            'ordinals':{f:enum[f] for f in family_syms},'receipt_cases':receipt_sites,'finish_rva':finish,
            'host_sha':sha(pe.raw),'map_sha':sha(linkmap),'host_imports':sum(map(len,imports.values()))}


def predecessor(a,h,root,ref,index,image):
    baseline = a.baseline.resolve()
    w34 = root/W34
    seals = a.baseline_sha,a.baseline_catalog_sha
    if seals==(SITES,CATALOG):
        return w34,index,ref,[]
    need(seals==W35_SEALS and baseline==(root/W35/'generated').resolve(), 'unrecognized predecessor; never trust an arbitrary catalog')
    before = h.obj(pin(baseline/'generated.json',a.baseline_catalog_sha))
    need(before['files']['sites.tsv']==a.baseline_sha,'W35 baseline pins disagree')
    old=ref['inputs']['compiler']; new=before['inputs']['compiler']; manifest=W35+'/approved.tsv'
    need(new=={**old,GEN:W35_GENERATOR,'tools/lift/whole/product_calls.py':W35_MATCHER,manifest:W35_MANIFEST},'W35 compiler/provenance drift')
    product=product_projection(pin(root/manifest,W35_MANIFEST),image)
    need([(e.pc,e.service) for e in product]==[(pc,'matrix_product') for pc in (0x50cd7f,0x50cd94,0x5693a1)],'W35 scope drift')
    expected,_,_,_ = projected(h,w34/'generated',ref,product)
    need(before=={**ref,'files':expected,'inputs':{**ref['inputs'],'compiler':new}},'W35 changed more than the accepted E8 product projection')
    need(expected['sites.tsv']==a.baseline_sha,'incorrect W35 ledger')
    # Separately published W35 index, not a self-reported source/build digest.
    successor = h.obj(pin(root/W35/'INDEX.json',W35_INDEX))
    need(successor['integrity']['generated/generated.json']==a.baseline_catalog_sha and successor['live_clearance'] is False,
         'W35 source/build seal not for the supplied baseline')
    keys={k for k in index['source_snapshot'] if k.startswith('tools/lift/') and Path(k).suffix in {'.hpp','.h','.cpp','.inc'}}
    allowed={'tools/lift/whole/service.cpp','tools/lift/whole/service.hpp','tools/lift/whole/matrix_boundary.hpp'}
    introduced={k for k in successor['source_snapshot'] if k.startswith('tools/lift/') and Path(k).suffix in {'.hpp','.h','.cpp','.inc'}}-keys
    need(introduced=={'tools/lift/whole/'+n+'.hpp' for n in ('matrix_frame','matrix_product','product_boundary','product_sites')},'foreign W35 component')
    need(all(successor['source_snapshot'].get(k)==index['source_snapshot'][k] for k in keys-allowed),'W35 changed nonproduct production control')
    return root/W35,successor,before,product


def switches(root,path,build,lift,h):
    # Use the sealed readers' pure APIs, not table.verify's path-based module
    # loader: neither candidate Python nor a cached bytecode file is trusted.
    directory=root/T_DIR
    graph=trusted(directory/'check_local_services.py',G_SHA)
    table=trusted(directory/'table_link.py',T_SHA)
    sources=(path/'sources.cmake').read_bytes()
    files=graph.active_sources(sources.decode('ascii'),(lift/'CMakeLists.txt').read_text('utf8'))
    ninja=(build/'build.ninja').read_text('utf8')
    roots=graph.ninja_sources(ninja,files)
    h.graph(ninja,lift,path,sources)
    need(roots=={'runtime':lift.as_posix()+'/', 'generated':path.as_posix()+'/'},'stale Ninja roots')
    objects={}
    includes=['-I'+p.as_posix() for p in (lift/'whole',path,lift)]
    for m in re.finditer(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj): \S+ (\S+)[^\n]*\n((?:  [^\n]*\n)*)',ninja,re.M):
        src=m[2].replace('$:',':'); flags=re.findall(r'^  FLAGS = (.*)$',m[3],re.M)
        inc=re.findall(r'^  INCLUDES = (.*)$',m[3],re.M)
        need(len(flags)==len(inc)==1 and inc[0].split()==includes and set(flags[0].split())<=table.EXACT_FLAGS and
             [s for s in flags[0].split() if s.startswith('-O')][-1:]==['-O0'],'foreign compile profile or include precedence')
        if src.startswith(roots['generated']): objects[src[len(roots['generated']):]]=m[1]
    need(set(objects)==set(files),'missing generated object mapping')
    raw=pin(path/'switches.tsv',SWITCHES)
    rows=list(csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t'))
    evidence=table.active_cpp((path/'program.cpp').read_text('ascii'),rows)
    table.active_cases(path,evidence[0],evidence[3],rows)
    host=table.Image((build/'skyrace-offline.exe').read_bytes())
    with (build/'skyrace-offline.map').open(encoding='utf8') as mapfile:
        result=table.physical(host,mapfile,*evidence,objects,build.as_posix())
    need(result['edges_sha']==EDGES and result['edges']==61385 and result['calls'].keys()=={r['pc'] for r in rows},'linked switch/control drift')
    return result


def verify(a):
    root=a.root.resolve(); w34=root/W34; baseline=a.baseline.resolve()
    h=trusted(root/MHELP,M_SHA)
    index=h.obj(pin(w34/'INDEX.json',INDEX)); ref=h.obj(pin(w34/'generated/generated.json',CATALOG))
    need(index['integrity']['generated/generated.json']==CATALOG and ref['files']['sites.tsv']==SITES and
         ref['files']['switches.tsv']==SWITCHES and ref['inputs']['compiler'][W31+'/approved.tsv']==OLD and
         index['live_clearance'] is False and index['observed_gameplay'] is False,'W34 trust anchor drift')
    verify_files(w34/'generated',ref['files'])
    image=h.PE(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',h.CLIENT),False)
    raw=pin(a.approved,a.approved_sha); selected=selection(raw)
    original(h,root,image,selected)
    epoch,seal,before,product=predecessor(a,h,root,ref,index,image)
    need(pin(baseline/'generated.json',a.baseline_catalog_sha)==(json.dumps(before,sort_keys=True,indent=2)+'\n').encode(), 'baseline not canonical')
    if baseline!=(w34/'generated').resolve(): verify_files(baseline,before['files'])
    effects=[Effect(r.pc,r.owner,r.service,IMPORT[r.service]) for r in selected]
    files,services,tables,sites=projected(h,baseline,before,effects)
    old=[Row(r.pc,r.owner,r.resume,r.slot,MUTEX,r.save,r.cell,r.registration,r.exit,r.close)
         for r in h.selection(pin(root/W31/'approved.tsv',OLD)).values()]
    need(len(old)==17 and all(services.get(r.pc)==(MUTEX,IMPORT[MUTEX]) for r in old),'earlier 17 issuer receipts changed')
    rows={f:sorted(r for r in old+selected if r.service==f) for f in (MUTEX,SEM)}
    need(len(services)==1961+len(product)+len(selected),'incorrect prior/local effects census')
    prior_stops=held(sites,set()); current_stops=held(sites,{r.pc for r in selected})
    report={'ok':True,'mode':'pre','authority':'none','baseline_sha':a.baseline_sha,'baseline_catalog_sha':a.baseline_catalog_sha,
            'approved_sha':a.approved_sha,'approved':[hex(r.pc) for r in selected],'projected_services':len(services),'prior_mutex':17,
            'matrix_product_predecessor_additions':len(product),'dormant':1301,'traversal':False,'earlier_constructor_dispatch':'0x694da1',
            'registration_decode_hold':'0x694bff','projected':{k:v for k,v in files.items() if before['files'][k]!=v},
            'held':len(current_stops),'unchanged_switches_sha':SWITCHES,'unchanged_edges_sha':EDGES}
    if a.reference_link:
        build=epoch/'build'
        pe=h.PE(pin(build/'skyrace-offline.exe',seal['link']['sha256']),True)
        linkmap=pin(build/'skyrace-offline.map',seal['integrity']['build/skyrace-offline.map'])
        rel='tools/lift/whole/service.hpp'
        enum=h.enum_names(pin(epoch/'source'/rel,seal['source_snapshot'][rel]).decode('utf8'))
        report['reference']=physical(h,pe,linkmap,ledger(pin(baseline/'services.tsv',before['files']['services.tsv'])),enum,tables,
                                     {MUTEX:old,SEM:[]},prior_stops,True,index['link']['imports'],product)
    if a.post:
        need(a.lift and a.build and a.lift.resolve()==(root/'tools/lift').resolve(),'linked post needs actual lift and configured build')
        lift,post,build=a.lift.resolve(),a.post.resolve(),a.build.resolve()
        compiler=compiler_inputs(root,before['inputs']['compiler'],raw,a.generator_sha,a.producer_sha)
        report['post_catalog_sha']=publication(post,before,files,compiler)
        enum=runtime(h,root,epoch,seal['source_snapshot'],rows)
        report['switch_link']=switches(root,post,build,lift,h)
        host=h.PE((build/'skyrace-offline.exe').read_bytes(),True)
        linkmap=(build/'skyrace-offline.map').read_bytes()
        # If no semaphore was authorized Main may leave the W31 frame in place.
        # The old direct reference is accepted only for the byte-identical guard.
        old_direct = not rows[SEM] and digest(lift/'whole/mutex_create.hpp')==index['source_snapshot']['tools/lift/whole/mutex_create.hpp']
        report['linked']=physical(h,host,linkmap,services,enum,tables,rows,current_stops,old_direct,index['link']['imports'],product)
        report.update(mode='linked',generator_sha=a.generator_sha,producer_sha=a.producer_sha)
    return report


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,default=Path.cwd())
    for name in ('baseline','approved'): p.add_argument('--'+name,type=Path,required=True)
    for name in ('baseline-sha','baseline-catalog-sha','approved-sha'): p.add_argument('--'+name,required=True)
    for name in ('post','lift','build'): p.add_argument('--'+name,type=Path)
    for name in ('generator-sha','producer-sha'): p.add_argument('--'+name)
    p.add_argument('--reference-link',action='store_true',help='also check the authenticated inert predecessor PE and map')
    a=p.parse_args()
    if len({x is None for x in (a.post,a.lift,a.build)})!=1: p.error('--post --lift --build go together')
    try: result=verify(a)
    except (OSError,ValueError,IndexError,KeyError,TypeError,struct.error) as e:
        result={'ok':False,'authority':'none','error':str(e)}
    print(json.dumps(result,indent=2,sort_keys=True))
    return int(not result['ok'])


if __name__=='__main__':
    raise SystemExit(main())
