"""Read-only W30 generated and linked publication audit. Run from checkout root with python -I -B.

This is not a selector, generator or client runner. A digest supplied by the reviewer, not a
candidate, is required. Only read ordinary files. Never load either image or execute input code.
"""
import argparse
from bisect import bisect_right
from collections import Counter
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

W28 = Path('runs/sho-transcendentals-913311e')
INDEX = '69af891e205bd663a8fb76f0f3d777b22e8b849d3bfa74ea6b9f20834d7edff4'
SITES = 'f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93'
CATALOG = '23fe5dcd456c40df6f88bffbb32dca73e116ee47e6954952d8350aefec7b8de1'
OLD_RULES = '63f7cd372627b1f16c22f697087d40e5ef926d46ab757ef6129c28125a3390c8'
CTOR_PAIRS = '73c4d930b0f64e2160f5023fcbc098b1034bc4fe1fe9937a0b05d2dca6c398d7'
PERMIT = 'runs/sho-aligned-storage-913311e/approved.tsv'
GEN = 'tools/lift/whole/generate.py'
MATCHER = 'tools/lift/whole/crt_calls.py'
# Independently reviewed negative floor, never an allowlist. 20 role exclusions plus seven
# further volatile-only exclusions (W29 scope holds digest db160d60e11035906d5c259022cb969c
# d76280d218cfe3f998318f3a75ae6c26). A pinned permit cannot revive these rows.
VETO = {0x441cba,0x492335,0x4a038f,0x4d839f,0x4d9dd1,0x504113,0x52b0b2,0x52d084,0x5304cd,
        0x535c8d,0x55d400,0x5741be,0x5ed30c,0x6038f2,0x6082f7,0x668b83,0x69f77c,0x6b8707,
        0x6d2bd8,0x6d2c74,0x6ff015,0x705055,0x71f8ee,0x753dc3,0x7e60f5,0x7f9295,0x822cca}
NAMES = ('c_allocate', 'aligned_allocate')
IMPORT = dict(zip(NAMES, ('MSVCR80.dll!malloc', 'MSVCR80.dll!_aligned_malloc'), strict=True))
HEADER = b'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup\n'
SH = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
EH = b'va\tservice\timport\n'
BLOCK = struct.Struct('<III4xQ')
EDGE = struct.Struct('<QQQI4xQQQ')
WORD3 = struct.Struct('<III')
HEX = rb'0x[1-9a-f][0-9a-f]*'
STOP = re.compile(rb'^('+HEX+rb')\t[0-9]+\t[0-9]+\t([^\t]*)\t([^\t]+)\tstop\t[^\t]*\t([^\n]+)\n', re.M)
SERVICE_SITE = re.compile(rb'^('+HEX+rb')\t([56])\t([34])\t('+HEX+rb')\tCALL\tservice\t(0x[0-9a-f]+|)\t\n', re.M)
# Existing storage-thunk contacts, alternate initializer boundaries and named W27 refusal controls
# cannot be consumed by even a separately pinned later numeric predecessor.
FLOOR_SITE = re.compile(rb'^(?:[^\n]*\t(?:0x694fd8|0x694b89|0x694fc6|0x69501a)\t[^\n]*|'
                        rb'(?:0x694d78|0x694da1|0x694bff|0x694c05|0x694c13|0x8a30ed|0x6a3f3f)\t[^\n]*|'
                        rb'[^\n]*\t(?:initializer|data|bind|invoke)\t[^\n]*)$', re.M)
SERVICE = re.compile(rb'^case (0x[0-9a-f]+):\n// guest \1 size=([56]) ops=([34]) kind=service\n'
                     rb'local_call\(m,\1,Service::([a-z][a-z_0-9]*)\);\n(?=case (0x[0-9a-f]+):\n|return \{(0x[0-9a-f]+),(0x[0-9a-f]+)\};\n)', re.M)
FUNCTION = re.compile(rb'Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n')
FUNC_LABEL = re.compile(rb'whole::((?:fn|part|orphan)_[0-9a-f]{8})\(whole::Client&, unsigned int\)')
SOURCES = re.compile(rb'^  "\$\{CMAKE_CURRENT_LIST_DIR\}/([a-z0-9_./]+\.cpp)"$', re.M)
RUNTIME = ('whole/main.cpp','whole/program.cpp','whole/image.cpp','whole/loader.cpp','whole/local_input.cpp','whole/service.cpp')
U32 = struct.Struct('<I')
I32 = struct.Struct('<i')


class Refused(ValueError):
    pass


def need(cond, why):
    if not cond:
        raise Refused(why)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pin(data, expected, label):
    need(re.fullmatch('[a-f0-9]{64}', expected) and sha(data) == expected, f'wrong SHA-256: {label}')
    return data


def unique(pairs):
    obj = dict(pairs)
    need(len(obj) == len(pairs), 'duplicate JSON key')
    return obj


def obj(data):
    return json.loads(data, object_pairs_hook=unique)


def n(s):
    v = int(s, 16)
    need(0 < v <= 0xffffffff and s == hex(v), f'noncanonical uint32: {s!r}')
    return v


@dataclass(frozen=True)
class Rule:
    pc: int
    owner: int
    resume: int
    slot: int
    service: str
    push: int
    size: int
    alignment: int
    cleanup: int

    def triple(self):
        return WORD3.pack(self.pc, self.size, self.alignment)


def approved(data):
    need(data.startswith(HEADER) and data.endswith(b'\n') and b'\r' not in data, 'approval header or line endings')
    rules = {}
    previous = 0
    for line in data[len(HEADER):].split(b'\n')[:-1]:
        pc, home, resume, slot, name, push, size, align, cleanup = line.decode('ascii').split('\t')
        r = Rule(n(pc),n(home),n(resume),n(slot),name,n(push),n(size),n(align) if align else 0,n(cleanup))
        need(r.pc > previous and r.resume == r.pc+6 and r.cleanup == r.resume and
             r.pc-r.push in (2,5) and (r.pc-r.push != 2 or r.size <= 127) and r.size <= 0x7fffffff,
             f'order, literal, FF15 length or cleanup at {pc}')
        need((name,r.slot,r.alignment) in ((NAMES[0],0x8a45bc,0),(NAMES[1],0x8a4624,16)), f'family/slot at {pc}')
        need(r.pc not in VETO, f'reviewed role/volatile hold: {pc}')
        rules[r.pc], previous = r, r.pc
    return rules


def enum(raw):
    raw = raw.replace(b'\r\n',b'\n')
    decl = re.findall(rb'^enum class Service \{\n([a-z0-9_,\s]+)\n\};$',raw,re.M)
    need(len(decl) == 1 and raw.count(b'enum class Service {') == 1, 'nonliteral Service enum')
    names = [s.strip().decode('ascii') for s in decl[0].split(b',')]
    need(len(names) == len(set(names)) and all(re.fullmatch('[a-z][a-z_0-9]*', s) for s in names), 'duplicate or altered ordinal')
    return names


def effects(raw):
    need(raw.startswith(EH) and raw.endswith(b'\n'), 'service ledger header')
    result = {}
    for row in raw[len(EH):].decode('ascii').splitlines():
        pc, name, imp = row.split('\t')
        key = n(pc)
        need(key not in result and re.fullmatch('[a-z][a-z_0-9]*',name), 'ambiguous service ledger')
        result[key] = name, imp
    need(list(result) == sorted(result), 'unsorted services')
    return result


def output_effects(table):
    return EH + ''.join(f'{pc:#x}\t{name}\t{imp}\n' for pc,(name,imp) in sorted(table.items())).encode()


def catalog(gen, digest=None):
    raw = (gen/'generated.json').read_bytes()
    if digest:
        pin(raw,digest,gen/'generated.json')
    data = obj(raw)
    need(set(data) == {'inputs','space','files'}, 'unexpected catalog fields')
    files = data['files']
    found = set()
    for p in gen.rglob('*'):
        need(not p.is_symlink() and p.resolve().is_relative_to(gen.resolve()), 'linked catalog member')
        if p.is_file():
            found.add(p.relative_to(gen).as_posix())
    need(found == files.keys() | {'generated.json'}, 'extra or missing generated file')
    for name, code in files.items():
        with (gen/name).open('rb') as f:
            need(hashlib.file_digest(f,'sha256').hexdigest() == code, f'catalog/file differ: {name}')
    return data,sha(raw)


def safe_inputs(base,post,permit):
    left,right = base['inputs'],post['inputs']
    need(base['space']==post['space'] and left.keys()==right.keys() and
         all(left[k]==right[k] for k in left if k!='compiler'), 'generation identity changed')
    a,b = left['compiler'],right['compiler']
    if a==b and not permit:
        return
    need(b.keys() == a.keys() | {MATCHER,PERMIT} and b[PERMIT]==permit and
         all(b[k]==v for k,v in a.items() if k!=GEN), 'modified or unsealed compiler/evidence inputs')
    for name in (GEN, MATCHER):
        pin(Path(name).read_bytes(),b[name],name)


def protected(reason):
    # W29 may change numeric services, never storage, handlers, init gates, or synchronization.
    return reason.startswith((b'offline:',b'import:MSVCR80.dll!malloc',b'import-value:MSVCR80.dll!malloc')) or any(
        word in reason for word in (b'!free',b'!_aligned_',b'!realloc',b'!_errno',b'invalid_parameter',
                                    b'Mutex',b'Semaphore',b'WaitForSingleObject',b'WaitForMultipleObjects'))


def stops(raw):
    need(raw.startswith(SH), 'site ledger header')
    result = {}
    for m in STOP.finditer(raw):
        pc = int(m[1],16)
        need(pc not in result,'duplicate stop')
        result[pc] = int(m[2] or b'0',16),m[3],m[4]
    need(len(result)==raw.count(b'\tstop\t'), 'stop parse incomplete')
    return result


def service_sites(raw,effects):
    rows={}
    for m in SERVICE_SITE.finditer(raw):
        pc,width,ops,home=(int(m[1],16),int(m[2]),int(m[3]),int(m[4],16))
        need(pc not in rows and ops==width-2 and bool(m[5])==(width==5),'service VA/width/target shape')
        rows[pc]=home,width
    need(rows.keys()==effects.keys() and len(rows)==raw.count(b'\tservice\t'), 'generated service PC sets differ')
    return rows


def replace_rows(raw,changes,label):
    # Anchor each row to both full lines and check exact-once before replacement.
    edits = []
    for a,b in changes:
        i = raw.find(b'\n'+a)
        need(i>=0 and raw.find(b'\n'+a,i+1)<0, f'missing or duplicate {label}: {a[:80]!r}')
        edits.append((i+1,i+1+len(a),b))
    return changed(raw,edits)


def changed(raw, edits):
    parts, pos = [], 0
    for i,j,replacement in sorted(edits):
        need(pos<=i<j<=len(raw), 'overlapping or out-of-range changes')
        parts.extend((memoryview(raw)[pos:i],replacement)); pos=j
    parts.append(memoryview(raw)[pos:])
    return b''.join(parts) if edits else raw


def project_ledgers(gen,files,rules,before,held):
    changes=[]
    owner_counts=Counter(r.owner for r in rules.values())
    for r in rules.values():
        key=IMPORT[r.service]
        prefix=f'{r.pc:#x}\t6\t4\t{r.owner:#x}\tCALL\t'
        changes.append(((prefix+'stop\t\timport:'+key+'\n').encode(),(prefix+'service\t\t\n').encode()))
        need(held.get(r.pc)==(r.owner,b'CALL',('import:'+key).encode()) and r.pc not in before,
             f'not the required predecessor stop: {r.pc:#x}')
    raw=(gen/'sites.tsv').read_bytes()
    result=dict(files)
    result['sites.tsv']=sha(replace_rows(raw,changes,'sites.tsv'))
    after=before | {r.pc:(r.service,IMPORT[r.service]) for r in rules.values()}
    result['services.tsv']=sha(output_effects(after))
    funcs=(gen/'functions.tsv').read_bytes(); edits=[]; cleared=0
    for home,count in owner_counts.items():
        key=f'\n{home:08x}\t'.encode(); a=funcs.find(key)
        need(a>=0 and funcs.find(key,a+1)<0, 'missing or duplicate function owner')
        z=funcs.index(b'\n',a+1); i=funcs.rindex(b'\t',a,z)+1; old=int(funcs[i:z]); row=funcs[a+1:z].split(b'\t')
        need(row[2]==b'0' and old>=count, 'thunk or negative stop count')
        edits.append((i,z,str(old-count).encode())); cleared+=old==count
    result['functions.tsv']=sha(changed(funcs,edits))
    stats=obj((gen/'program.json').read_bytes()); stats['kinds']['service']+=len(rules); stats['kinds']['stop']-=len(rules)
    stats['functions_with_stops']-=cleared; stats['local_effects']+=len(rules)
    reasons=Counter(reason.decode('ascii') for pc,(_,_,reason) in held.items() if pc not in rules)
    stats['stops']=dict(reasons.most_common())
    need(stats['kinds']['stop']==sum(reasons.values()) and stats['kinds']['service']==stats['local_effects']==len(after), 'counter drift')
    if not rules:
        need(stats==obj((gen/'program.json').read_bytes()), 'predecessor summary disagrees with ledgers')
    result['program.json']=sha((json.dumps(stats,indent=2)+'\n').encode())
    return result,after


def tables(raw):
    blocktext=raw.split(b'static constinit const Block blocks[] = {\n')[1].split(b'};\n')[0]
    blocks=[]
    for row in blocktext.splitlines():
        m=re.fullmatch(rb'\{(0x\w+),(0x\w+),(0x\w+),&((?:fn|part|orphan)_[0-9a-f]{8})\},',row)
        need(m,'invalid block record'); blocks.append((*[int(x,16) for x in m.groups()[:3]],m[4]))
    need(all(x[0]<x[1]<=y[0] for x,y in zip(blocks,blocks[1:])) and blocks[-1][0]<blocks[-1][1], 'overlapping blocks')
    match=re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n(.*?)\}\};\n',raw,re.S)
    edgebytes=bytearray(); prev=0
    for row in match[2].splitlines():
        m=re.fullmatch(rb'\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::(open|close),(\d+),(0x\w+),(0x\w+))?\},',row)
        need(m,'invalid edge record'); pc,target,resume=(int(x,16) for x in m.groups()[:3]); need(pc>prev,'edge order'); prev=pc
        edgebytes+=EDGE.pack(pc,target,resume,{None:0,b'open':1,b'close':2}[m[4]],int(m[5] or 0),int(m[6] or b'0',16),int(m[7] or b'0',16))
    need(len(edgebytes)==int(match[1])*EDGE.size,'edge extent')
    return blocks,[b[0] for b in blocks],edgebytes


def at(blocks,starts,pc):
    i=bisect_right(starts,pc)-1
    need(i>=0 and pc<blocks[i][1],f'unmapped PC {pc:#x}'); return blocks[i]


def push(pc,amount,width):
    if width==2 and amount==4:
        op='op_PUSH_31da19997186bf0e'; args='0x4u'
    else:
        op='op_PUSH_'+{2:'28a7df0b9706372b',5:'d0c2eb326264bb66'}[width]; args=f'{amount:#x}u,0x4u'
    return f'case {pc:#x}:\n// guest {pc:#x} size={width} ops=3 kind=native\n{op}(m,{pc:#x},{args});\n'.encode()


def band_change(raw,r,blocks,starts):
    lo,hi,home,symbol=at(blocks,starts,r.pc)
    a=r.push-2 if r.alignment else r.push
    need(home==r.owner and lo<=a and r.resume+3<=hi,'collar crosses dispatch/owner')
    first=(push(a,16,2) if r.alignment else b'')+push(r.push,r.size,r.pc-r.push)
    lead=f'case {r.pc:#x}:\n// guest {r.pc:#x} size=6 ops=4 kind='.encode()
    old=f'stop\nreturn stop({r.pc:#x},"CALL","import:{IMPORT[r.service]}"); // '.encode()
    i=raw.find(b'\n'+first+lead+old); need(i>=0,'size/alignment/PUSH or stop body mismatch')
    f=raw.rfind(b'\nTransfer ',0,i)+1; fn=FUNCTION.match(raw,f)
    need(fn and fn[1]==symbol and b'\n}' not in raw[f:i], 'nonactive predecessor stop')
    j=i+1+len(first)+len(lead); z=raw.index(b'\n',j+len(old))
    tail=(f'\ncase {r.resume:#x}:\n// guest {r.resume:#x} size=3 ops=9 kind=native\n'
          f'op_ADD_550b8d89abd783d6(m,{r.resume:#x},{8 if r.alignment else 4:#x}u,0x0u,0xffu,0x1u);\n').encode()
    need(raw.startswith(tail,z), 'not adjacent stack cleanup')
    expected=[['COPY',['unique',388864,4],[['ram',r.slot,4]]],['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
              ['STORE',None,[['space','ram',0],['register',16,4],['const',r.resume,4]]],['CALLIND',None,[['unique',388864,4]]]]
    need(obj(raw[j+len(old):z])==expected,'wrong inert FF15 operation records')
    pc=r.resume+3; start=z+len(tail)
    prefix=f'case {pc:#x}:\n// guest {pc:#x} '.encode()
    need(raw.startswith(prefix,start),'result not consumed at adjacent case')
    i=start+len(prefix); stop=raw.index(b'\n',raw.index(b'\n',i)+1)
    consumer=raw[i:stop]; outcome=None
    mov=('MOV_834776b916396762',3,3,'0xffffffd4u') if r.alignment else ('MOV_86f7651bd69468ce',3,3,'0xcu')
    for op,width,ops,arg in [('TEST_c2261b5cf518534a',2,9,'0x0u,0xffu,0x1u'),
                             ('CMP_999f6b5df60e36f7',2,10,'0x0u,0xffu,0x1u'),mov]:
        want=f'size={width} ops={ops} kind=native\nop_{op}(m,{pc:#x},{arg});'.encode()
        if consumer==want: outcome=op,(None if op.startswith(('TEST','CMP')) else int(arg[:-1],16)),width
    if r.alignment and not outcome:
        m=re.fullmatch(rb'size=4 ops=3 kind=native\nop_MOV_d1c8161cfba4e4ff\(m,'+hex(pc).encode()+rb',(0x[0-9a-f]+)u\);',consumer)
        if m:
            disp=int(m[1],16)
            if 0<disp<=127 and disp%4==0: outcome='MOV_d1c8161cfba4e4ff',disp,4
    need(outcome and pc+outcome[2]<=hi,'unreviewed or split immediate EAX consumer')
    return (j,z,f'service\nlocal_call(m,{r.pc:#x},Service::{r.service});'.encode()),outcome[:2]


def project_bands(gen,projected,rules,base_services,site_shapes,blocks,starts):
    where={}; byband={}; consumers={}
    for r in rules.values():
        byband.setdefault(f'bands/{r.pc & ~65535:08x}.cpp',[]).append(r)
    for path in projected:
        if not path.startswith('bands/'):
            continue
        raw=(gen/path).read_bytes()
        edits=[]
        for r in byband.pop(path,()):
            edit,consumers[r.pc]=band_change(raw,r,blocks,starts); edits.append(edit)
        projected[path]=sha(changed(raw,edits))
        count=0
        for m in SERVICE.finditer(raw):
            pc=int(m[1],16); sz=int(m[2]); name=m[4].decode(); lo,hi,home,sym=at(blocks,starts,pc)
            i=raw.rfind(b'\nTransfer ',0,m.start())+1; fn=FUNCTION.match(raw,i)
            need(fn and fn[1]==sym and b'\n}' not in raw[i:m.start()] and path==f'bands/{pc & ~65535:08x}.cpp' and
                 int(m[3])==sz-2 and int(m[5] or m[7],16)==pc+sz and (not m[6] or int(m[6],16)==home) and
                 pc not in where and site_shapes.get(pc)==(home,sz) and base_services.get(pc,(None,None))[0]==name,
                 f'active local_call {pc:#x}')
            where[pc]=sym; count+=1
        need(count==raw.count(b'local_call(')==raw.count(b' kind=service\n'), f'extra or hidden service: {path}')
    need(not byband and where.keys()==base_services.keys(),'missing active service or band')
    return consumers


def graph(gen,build):
    listing=(gen/'sources.cmake').read_bytes(); members=[x.decode() for x in SOURCES.findall(listing)]
    need(len(members)==len(set(members))==93 and (b'set(WHOLE_SOURCES\n'+b''.join(
         b'  "${CMAKE_CURRENT_LIST_DIR}/'+s.encode()+b'"\n' for s in members)+b')\n')==listing,'active source list')
    lift=Path('tools/lift').resolve().as_posix(); root=gen.resolve().as_posix()
    names={f'{root}/{s}':s for s in members}|{f'{lift}/{s}':s for s in RUNTIME}
    data=(build/'build.ninja').read_bytes(); text=data.decode().replace('\r\n','\n').replace('$:',':').replace('$ ',' ')
    objects={}
    for target,src,conf in re.findall(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj): CXX_COMPILER__skyrace-offline\S+ (\S+) [^\n]*\n((?:  [^\n]*\n)*)',text,re.M):
        name=names.get(src); need(name and name not in objects and '  DEFINES' not in conf and
             re.findall('^  FLAGS = (.*)$',conf,re.M)==['-O3 -DNDEBUG -std=gnu++20 -O0 -g0 -Wall -Wextra -Wpedantic -Werror -ffp-contract=off'] and
             re.findall('^  INCLUDES = (.*)$',conf,re.M)==[f'-I{lift}/whole -I{root} -I{lift}'],'wrong build source or flags')
        objects[name]=target.encode()
    links=re.findall(r'^build skyrace-offline\.exe: CXX_EXECUTABLE_LINKER__skyrace-offline\S+ ([^|\n]+)',text,re.M)
    need(len(links)==1 and set(objects)==set(names.values()) and Counter(links[0].encode().split())==Counter(objects.values()), 'configured link differs')
    return objects,sha(data)


class Image:
    def __init__(self,raw):
        off=U32.unpack_from(raw,60)[0]; sig,machine,count,opt=struct.unpack_from('<4sHH12xH',raw,off)
        need(raw[:2]==b'MZ' and (sig,machine,opt)==(b'PE\0\0',0x8664,240) and raw[off+24:off+26]==b'\x0b\x02','not an inert x64 PE32+ file')
        self.base=struct.unpack_from('<Q',raw,off+48)[0]; self.raw=raw; self.sec={}; end=0
        for i in range(count):
            name,vs,va,rs,start,flags=struct.unpack_from('<8sIIII12xI',raw,off+24+opt+i*40); name=name.rstrip(b'\0');
            need(name not in self.sec and end<=va and start+rs<=len(raw) and (not flags&0x20000000 or name==b'.text'),'ambiguous executable section')
            end=va+vs; self.sec[name]=(va,vs,start,rs,flags)
        for k,f in ((b'.text',0x60000020),(b'.rdata',0x40000040)):
            _,vs,_,rs,flags=self.sec[k]; need(0<vs<=rs and flags==f,'unbacked or writable section')

    def read(self,sec,va,count):
        base,vs,start,_,_=self.sec[sec]; i=va-base
        need(count>=0 and 0<=i<=i+count<=vs,f'{sec!r}: nonphysical RVA {va:#x}')
        return memoryview(self.raw)[start+i:start+i+count]


SYMBOLS={b'whole::client':('client','program.cpp'),b'whole::blocks':('blocks','program.cpp'),b'whole::edges':('edges','program.cpp'),
         b'whole::program()':('program','program.cpp'),b'whole::storage_rules()::rules':('old','program.cpp'),
         b'whole::storage_rules()':('getter','program.cpp'),b'whole::local_call(whole::Client&, unsigned int, whole::Service)':('local','whole/service.cpp'),
         b'whole::stop(unsigned int, char const*, char const*)':('stop','whole/program.cpp'),
         b'main':('main','whole/main.cpp'),
         b'whole::initialize_thread(whole::Client&, unsigned int, unsigned int, unsigned int)':('thread','whole/program.cpp'),
         b'whole::storage_permitted(whole::Client const&, unsigned int, whole::Service, unsigned int)':('permit','whole/service.cpp'),
         b'whole::release_storage(whole::Client&, whole::Frame&, whole::Service)':('release','whole/service.cpp'),
         b'whole::Frame::reject(char const*) const':('reject','whole/service.cpp'),
         b'whole::(anonymous namespace)::signature(unsigned int, whole::Service)':('signature','whole/service.cpp'),
         b'whole::crt_reserve_detail::rules':('rules','whole/service.cpp'),
         b'whole::crt_reserve(whole::Client&, whole::Frame&, whole::Service)':('reserve','whole/service.cpp'),
         b'whole::(anonymous namespace)::local_call_body(whole::Client&, pcode::integer::Step&, pcode::Site, whole::Service)':('body','whole/service.cpp')}
OP_COUNTS={'PUSH_28a7df0b9706372b':2,'PUSH_d0c2eb326264bb66':2,'PUSH_31da19997186bf0e':1,
           'ADD_550b8d89abd783d6':4,'TEST_c2261b5cf518534a':3,'CMP_999f6b5df60e36f7':3,
           'MOV_d1c8161cfba4e4ff':1,'MOV_834776b916396762':1,'MOV_86f7651bd69468ce':1}
OPS={('whole::op_'+op+'(whole::Client&, unsigned int'+', unsigned long long'*count+')').encode():
     (op,f'operations/{op.split("_")[1][0]}.cpp') for op,count in OP_COUNTS.items()}
SPAN=re.compile(rb'std::__1::span<whole::(StorageRule|crt_reserve_detail::Rule) const, 18446744073709551615ull>::span\[abi:\w+\]<([0-9]+)ull>\(whole::\1 const \(&\) \[\2ull\]\)')
INNER=re.compile(rb'whole::crt_reserve_detail::reserve\(whole::Client&, whole::Frame&, whole::Service, std::__1::span<whole::crt_reserve_detail::Rule const, 18446744073709551615ull>\)')


def maptable(raw,objects,image,new_count):
    syms={}; funcs={}; sections=set(); group=None; symbols_by_group={}; groups={}
    for line in raw.splitlines():
        if not (b':(.' in line or b'whole::' in line or line.endswith((b' .text',b' .rdata',b' main'))):
            continue
        addr,size,_,label=line.rstrip().split(None,3); va=int(addr,16); length=int(size,16)
        if b':(.' in label:
            obj,sec=label.split(b':(',1); group=obj,sec[:-1],va,va+length; continue
        if label in (b'.text',b'.rdata'):
            need(label not in sections and image.sec[label][:2]==(va,length),'map/PE section mismatch'); sections.add(label); continue
        if group and group[1].startswith(b'.text') and group[2]<=va<group[3] and length==0:
            symbols_by_group.setdefault(group,set()).add(va)
        info=SYMBOLS.get(label) or OPS.get(label); fn=FUNC_LABEL.fullmatch(label); sp=SPAN.fullmatch(label)
        if sp:
            old=sp[1]==b'StorageRule'; need(int(sp[2])==(1000 if old else new_count),'map table extent')
            info=('ctor' if old else 'new_ctor','program.cpp' if old else 'whole/service.cpp')
        elif INNER.fullmatch(label):
            info=('inner','whole/service.cpp')
        if not info and not fn:
            continue
        need(group is not None and length==0 and group[2]<=va<group[3], 'misplaced map symbol')
        objname,section,start,end=group
        if fn:
            name=fn[1]; band=int(name.rsplit(b'_',1)[1],16)&~65535
            need(section==b'.text' and objname==objects[f'bands/{band:08x}.cpp'] and
                 funcs.setdefault(va,(name,end))==(name,end), 'function maps to wrong or duplicate band')
            continue
        key,src=info; seg=b'.rdata' if key in ('client','old','blocks','edges','rules') else b'.text'
        need(objname==objects[src] and (section==seg or section.startswith(seg+b'$')) and
             syms.setdefault(key,(va,end,start))==(va,end,start),'wrong or ambiguous mapped symbol: '+key)
        groups[key]=group
        if key=='rules':
            need(va==start and end-va==new_count*12,'new rule extent')
    for key,(va,end,start) in syms.items():
        if groups[key] in symbols_by_group:
            syms[key]=(va,min((v for v in symbols_by_group[groups[key]] if v>va),default=end),start)
    want={'client','blocks','edges','old','getter','program','ctor','local','stop','body','main','thread','permit','signature','release'}
    want.add('reject'); want.update(OP_COUNTS)
    if new_count:
        want|={'rules','reserve','inner','new_ctor'}
    need(len(sections)==2 and set(syms)==want and len({v[0] for v in syms.values()})==len(syms) and
         len(funcs)==len({n for n,_ in funcs.values()}),'missing or aliased mapped symbols')
    return syms,funcs


SPAN_PREFIX=bytes.fromhex('4883ec1048894c240848891424488b442408488b0c2448890848c74008')
SPAN_END=bytes.fromhex('4883c410c3')
GETTER=bytes.fromhex('4883ec384889c8488944242848894c2430488d15')
GETTER_END=bytes.fromhex('488b4424284883c438c3')


def rels(text,base,opcode,target):
    return [m.start() for m in re.finditer(re.escape(opcode),text) if m.end()+4<=len(text) and
            base+m.end()+4+I32.unpack_from(text,m.end())[0]==target]


def projections(image,syms,funcs,blocks,edges,rules):
    va={k:v[0] for k,v in syms.items()}; text=lambda a,n:image.read(b'.text',a,n); data=lambda a,n:image.read(b'.rdata',a,n)
    old=data(va['old'],12000); pin(old,OLD_RULES,'old storage 1000 triplets')
    need(va['client']==(va['old']+12000+7)&~7,'old table extent')
    need(text(va['getter'],39)==GETTER+struct.pack('<iBi',va['old']-va['getter']-24,0xe8,va['ctor']-va['getter']-29)+GETTER_END,
         'old table disconnected from getter')
    need(text(va['ctor'],38)==SPAN_PREFIX+U32.pack(1000)+SPAN_END,'wrong old storage span')
    need(text(va['program'],8)==b'\x48\x8d\x05'+I32.pack(va['client']-va['program']-7)+b'\xc3','disconnected program()')
    need(struct.unpack('<I4xQQQQ',data(va['client'],40))==(0x694faa,image.base+va['blocks'],len(blocks),image.base+va['edges'],len(edges)//EDGE.size), 'detached client spans')
    need(data(va['edges'],len(edges))==edges, 'linked edges or typed frame operands changed')
    for item,(lo,hi,home,address) in zip(blocks,BLOCK.iter_unpack(data(va['blocks'],BLOCK.size*len(blocks))),strict=True):
        need((lo,hi,home,funcs.get(address-image.base,(None,))[0])==item,'wrong linked dispatch function')
    _,size,off,_,_=image.sec[b'.rdata']; marker=WORD3.pack(0x439830,0x88f720,0xa55788); i=image.raw.find(marker,off,off+size)
    need(i>=off and i+146*12<=off+size and image.raw.find(marker,i+1,off+size)<0,'missing or ambiguous constructor witnesses')
    pin(memoryview(image.raw)[i:i+146*12],CTOR_PAIRS,'constructor pairs')
    return new_projection(image,syms,rules) if rules else None


def new_projection(image,syms,rules):
    va={k:v[0] for k,v in syms.items()}; text=lambda a,n:image.read(b'.text',a,n); data=lambda a,n:image.read(b'.rdata',a,n)
    triples=b''.join(r.triple() for r in rules.values()); need(data(va['rules'],len(triples))==triples, 'wrong C storage permit table')
    need(text(va['new_ctor'],38)==SPAN_PREFIX+U32.pack(len(rules))+SPAN_END,'wrong approved span size')
    start,end,_=syms['reserve']; code=text(start,end-start)
    ptr=rels(code,start,b'\x48\x8d\x15',va['rules']); ctor=rels(code,start,b'\xe8',va['new_ctor']); inner=rels(code,start,b'\xe8',va['inner'])
    need(len(ptr)==len(ctor)==len(inner)==1 and ptr[0]+7==ctor[0]<inner[0], 'new table disconnected from reserve wrapper')
    span_forward(code,ptr[0],ctor[0]+5,inner[0])
    return dict(sha256=sha(triples),rva=hex(va['rules']),extent=len(triples),wrapper=hex(start),span_call=hex(start+ctor[0]),reserve_call=hex(start+inner[0]))


# A nearby LEA alone is not a table binding. The exact span constructed from the array must
# be the fourth argument to the active helper, directly or after a literal 16-byte POD copy.
def span_forward(code,at,begin,end):
    before=bytes(code[max(0,at-8):at]); out=re.search(rb'\x48\x8d(?:\x4c\x24(.)|\x8c\x24(.{4}))$',before,re.S)
    need(out,'span constructor has no local destination')
    slot=int.from_bytes(out[1] or out[2],'little',signed=True); tail=bytes(code[begin:end]); seen=set(); cur=0; temp=None
    loads=(('client',rb'\x48\x8b(?:\x4c\x24.|\x8c\x24.{4})'),('frame',rb'\x48\x8b(?:\x54\x24.|\x94\x24.{4})'),
           ('service',rb'\x44\x8b(?:\x44\x24.|\x84\x24.{4})'),('span',rb'\x4c\x8d(?:\x4c\x24(.)|\x8c\x24(.{4}))'),
           ('copy',rb'\x0f(?:\x10|\x28)(?:\x44\x24(.)|\x84\x24(.{4}))\x0f(?:\x11|\x29)(?:\x44\x24(.)|\x84\x24(.{4}))'))
    while cur<len(tail):
        for role,pattern in loads:
            m=re.match(pattern,tail[cur:],re.S)
            if m: break
        else: raise Refused('unrecognized span forwarding instruction')
        need(role not in seen,'overwritten span or service argument'); seen.add(role); cur+=len(m[0])
        if role=='copy':
            need('span' not in seen and int.from_bytes(m[1] or m[2],'little',signed=True)==slot,'copy of different span')
            temp=int.from_bytes(m[3] or m[4],'little',signed=True)
        elif role=='span':
            need(int.from_bytes(m[1] or m[2],'little',signed=True)==(slot if temp is None else temp),'wrong span passed to reserve')
    need({'client','frame','service','span'}<=seen,'incomplete reserve forwarding')


ASSIGN=re.compile(rb'\x48\x8d\x8d(.{4})\xba\x00\x00\x10\x00\x41\xb8\x00\x00\x20\x00'
                  rb'\xe8(.{4})\xeb\x00\x48\x8d\x4d(.)\xe8(.{4})\x0f\x10\x45\3\x0f\x11\x85(.{4})',re.S)
MEMBER=re.compile(rb'\x48\x8b\x4c\x24.\x48\x81\xc1(.{4})\xe8',re.S)


def old_span_binding(text,i,address,syms,permit):
    m=ASSIGN.fullmatch(text[i-29:i+16]); need(m,'old storage span not copied from getter')
    client,thread,get,field=(I32.unpack(m[j])[0] for j in (1,2,4,5)); offset=field-client
    need(syms['main'][0]<=address-29<address+16<=syms['main'][1] and
         address-6+thread==syms['thread'][0] and address+5+get==syms['getter'][0] and
         offset>0 and offset%8==0 and MEMBER.findall(permit)==[I32.pack(offset)]*3,'inactive previous storage span')
    return offset


# Frozen Clang Win64 -O0 selectors, not an instruction interpreter. Match the register spill,
# range check, indexed table load and relative target, then bind the case's actual literal calls.
BODY_SWITCH=re.compile(rb'\x8b\x84\x24(.{4})\x83\xc0(.)\x89\xc1\x48\x89\x4c\x24(.)'
                       rb'\x83\xe8(.)\x0f\x87.{4}\x48\x8b\x4c\x24\3\x48\x8d\x05(.{4})'
                       rb'\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)
SIG_SWITCH=re.compile(rb'\x44\x89\x44\x24(.)\x8b\x44\x24\1\x48\x89\x44\x24(.)'
                      rb'\x48\x83\xe8(.)\x0f\x87.{4}\x48\x8b\x4c\x24\2\x48\x8d\x05(.{4})'
                      rb'\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


def switch(image,syms,key,ordinals):
    start,end,_=syms[key]; code=image.read(b'.text',start,end-start); body=key=='body'
    hits=list((BODY_SWITCH if body else SIG_SWITCH).finditer(code)); need(len(hits)==1, 'nonunique or unknown '+key+' selector')
    m=hits[0]; first=-int.from_bytes(m[2],'little',signed=True) if body else 0
    if body:
        need(code[:m.start()].tobytes().count(b'\x44\x89\x8c\x24'+m[1])==1,'switch does not consume the incoming service')
    count=m[4 if body else 3][0]+1; field=5 if body else 4
    need(0<=first<ordinals and first+count<=ordinals, 'service switch extends beyond enum')
    table=start+m.end(field)+I32.unpack(m[field])[0]
    entries=[table+disp for disp, in I32.iter_unpack(image.read(b'.rdata',table,4*count))]
    need(all(start<=e<end for e in entries), 'service case outside mapped function')
    return {i+first:e for i,e in enumerate(entries)}


def case_payload(image,syms,start,entries,key):
    end=min((pos for pos in entries.values() if pos>start),default=syms[key][1])
    return bytes(image.read(b'.text',start,end-start))


def signature_fields(code,words):
    # W29 may extend Signature for x87. Require the established integer return shape and
    # default DWORD width; additional fields must match an existing equivalent ABI below.
    prefix=b'\x48\x8b\x44\x24'+code[4:5]+b'\xc7\x00'+U32.pack(words)+bytes.fromhex('c6400401c6400501c6400600')
    need(code.startswith(prefix) and bytes.fromhex('c7400804000000') in code[:48], 'wrong cdecl argument/result width')
    core=re.split(rb'\xeb.|\xe9....',code,maxsplit=1,flags=re.S)[0]
    return core


def dispatch_cases(image,syms,names,new_rules):
    body=switch(image,syms,'body',len(names)); sig=switch(image,syms,'signature',len(names))
    idx=names.index; release=body[idx('release_new')]; need(release==body[idx('release_array')], 'split old release gate')
    code=case_payload(image,syms,release,body,'body'); p=rels(code,release,b'\xe8',syms['permit'][0]); q=rels(code,release,b'\xe8',syms['release'][0]);
    need(len(p)==len(q)==1 and p[0]<q[0] and code[p[0]-3:p[0]]==b'\x45\x31\xc9' and
         code[p[0]+5:p[0]+8]==b'\xa8\x01\x75','old releases bypass zero-size permit')
    j=p[0]+9; target=j+int.from_bytes(code[j-1:j],'little',signed=True)
    reject=rels(code,release,b'\xe8',syms['reject'][0]); need(len(reject)==1,'old release denial is detached')
    denial=re.fullmatch(rb'\x48\x8d\x8c\x24(.{4})\x48\x8d\x15(.{4})\xe8.{4}',code[j:target],re.S)
    reason=b'unconfirmed storage release\0'
    need(denial and target==reject[0]+5 and code[target:q[0]].endswith(b'\x48\x8d\x94\x24'+denial[1]) and
         image.read(b'.rdata',release+reject[0]+I32.unpack(denial[2])[0],len(reason))==reason,'old release rejection changed')
    if not new_rules:
        return {}
    p0,p1=(idx(name) for name in NAMES); new_case=body[p0]
    need(new_case==body[p1] and {i for i,addr in body.items() if addr==new_case}=={p0,p1},'joined old case or split CRT dispatch')
    crt=case_payload(image,syms,new_case,body,'body'); calls=rels(crt,new_case,b'\xe8',syms['reserve'][0]); need(len(calls)==1,'new case detached from reserve')
    args=crt[:calls[0]]
    need(len(args)>=15 and code[q[0]-len(args):q[0]]==args and
         re.fullmatch(rb'\x48\x8b\x8c\x24.{4}\x44\x8b\x84\x24.{4}\x48\x8d\x94\x24.{4}',args,re.S),
         'new case does not forward the same Client, Service and Frame')
    for ordinal,words,other in ((p0,1,'allocate_new'),(p1,2,'string_token')):
        def shape(i): return signature_fields(case_payload(image,syms,sig[i],sig,'signature'),words)
        need(shape(ordinal)==shape(idx(other)), 'new signature differs from retained integer cdecl ABI')
    return dict(case_rva=hex(new_case),signature_rvas=[hex(sig[p0]),hex(sig[p1])])


def payload(data,i):
    if i>=11 and data[i-11]==0xba and data[i-6:i-4]==b'\x41\xb8':
        return U32.unpack_from(data,i-10)[0],U32.unpack_from(data,i-4)[0]
    if i>=8 and data[i-8]==0xba and data[i-3:i]==b'\x45\x31\xc0':
        return U32.unpack_from(data,i-7)[0],0
    raise Refused('unrecognized local_call immediate arguments')


LOAD=re.compile(rb'\x48\x8b(?:\x4c\x24.|\x8c\x24.{4}|\x4d.|\x8d.{4})',re.S)
CLEANUP=bytes.fromhex('31c04189c148c7442420ff00000048c744242801000000')
COMPARE=bytes.fromhex('31c04189c041b9ff00000048c744242001000000')


def linked_collar(text,base,i,r,ordinal,consumer,addr,bounds):
    # Physical adjacent host statements. No condition or guest operation is evaluated.
    m=LOAD.match(text,i+5); need(m,'absent cleanup receiver'); load=m[0]
    pcarg=lambda pc: b'\xba'+U32.pack(pc)
    arg=lambda value: b'\x41\xb8'+U32.pack(value)
    def push_op(pc,value,width):
        short=width==2 and value==4
        name='PUSH_'+('31da19997186bf0e' if short else '28a7df0b9706372b' if width==2 else 'd0c2eb326264bb66')
        return load+pcarg(pc)+arg(value)+(b'' if short else b'\x41\xb9'+U32.pack(4)),addr[name]
    prefix=[]
    if r.alignment: prefix.append(push_op(r.push-2,16,2))
    prefix.append(push_op(r.push,r.size,r.pc-r.push))
    mid=(load+pcarg(r.pc)+arg(ordinal)) if ordinal is not None else bytes(text[i-19:i])
    begin=i-len(mid)-sum(len(args)+5 for args,_ in prefix); cursor=begin; calls=[]
    def call(args,to):
        nonlocal cursor
        pos=cursor+len(args); need(0<=cursor<=pos and pos+5<=len(text) and text[cursor:pos]==args and
             text[pos]==0xe8 and base+pos+5+I32.unpack_from(text,pos+1)[0]==to,f'detached linked collar at {r.pc:#x}')
        cursor=pos+5; calls.append(hex(base+pos))
    for args,to in prefix: call(args,to)
    call(mid,addr['local' if ordinal is not None else 'stop'])
    call(load+pcarg(r.cleanup)+arg(8 if r.alignment else 4)+CLEANUP,addr['ADD_550b8d89abd783d6'])
    op,value=consumer; call(load+pcarg(r.cleanup+3)+(COMPARE if value is None else arg(value)),addr[op]);
    need(bounds[0]<=base+begin<=base+cursor<=bounds[1],'linked collar outside dispatch function')
    return calls


def link(gen,services,names,held,blocks,starts,edges,rules,collars,consumers,index=None):
    build=gen.parent/'build'; objects,ninja=graph(gen,build)
    raw=(build/'skyrace-offline.exe').read_bytes(); mapraw=(build/'skyrace-offline.map').read_bytes()
    if index:
        pin(raw,index['link']['sha256'],'sealed W28 linked PE'); pin(mapraw,index['integrity']['build/skyrace-offline.map'],'sealed W28 map')
    image=Image(raw); syms,funcs=maptable(mapraw,objects,image,len(rules)); new_table=projections(image,syms,funcs,blocks,edges,rules)
    cases=dispatch_cases(image,syms,names,rules); frames={}
    va={k:v[0] for k,v in syms.items()}; bound,stopped={},{}; callers=[]; copies=[]; host_starts=sorted(funcs)
    permit=image.read(b'.text',va['permit'],syms['permit'][1]-va['permit'])
    base,vs,_,_,_=image.sec[b'.text']; text=image.read(b'.text',base,vs); ords={s:i for i,s in enumerate(names)}
    for m in re.finditer(b'\xe8',text):
        i=m.start()
        if i+5>len(text): continue
        address=base+i; dest=address+5+I32.unpack_from(text,i+1)[0]
        if dest==va['getter']:
            copies.append((address,old_span_binding(text,i,address,syms,permit)))
        if dest==va.get('reserve'):
            callers.append(address)
        if dest==va['local']:
            pc,ordinal=payload(text,i)
            need(pc in services and pc not in bound and ords[services[pc][0]]==ordinal,f'wrong, extra or duplicate linked service {pc:#x}/{ordinal}')
            bound[pc]=(ordinal,address)
        elif dest==va['stop'] and i>=19 and text[i-19]==0xb9 and text[i-14:i-11]==b'\x48\x8d\x15' and text[i-7:i-4]==b'\x4c\x8d\x05':
            pc=U32.unpack_from(text,i-18)[0]; need(pc in held and pc not in stopped,f'wrong, extra or duplicate linked stop {pc:#x}')
            home,form,why=held[pc]
            for pos,abs_,word in ((i-11,address-7,form),(i-4,address,why)):
                need(image.read(b'.rdata',abs_+I32.unpack_from(text,pos)[0],len(word)+1)==word+b'\0',f'wrong literal stop reason or form {pc:#x}')
            stopped[pc]=address
        else:
            continue
        idx=bisect_right(host_starts,address)-1; lo,hi,home,symbol=at(blocks,starts,pc)
        need(idx>=0 and funcs[host_starts[idx]][0]==symbol and address+5<=funcs[host_starts[idx]][1] and
             (pc not in held or held[pc][0]==home),f'{pc:#x} linked in wrong function')
        if pc in collars:
            upper=min(funcs[host_starts[idx]][1],host_starts[idx+1] if idx+1<len(host_starts) else base+vs)
            frames[pc]=linked_collar(text,base,i,collars[pc],bound[pc][0] if pc in services else None,consumers[pc],va,(host_starts[idx],upper))
    need(bound.keys()==services.keys() and stopped.keys()==held.keys(),f'missing linked service/stop ({len(services)-len(bound)}/{len(held)-len(stopped)})')
    need(frames.keys()==collars.keys() and len(copies)==1,'missing collar or nonunique previous storage consumer')
    if rules:
        need(len(callers)==1 and syms['body'][0]<=callers[0]<syms['body'][1],'no unique dispatcher-to-reserve edge')
        new_table.update(dispatcher_call=hex(callers[0]),**cases)
    ordered=b''.join(WORD3.pack(pc,*bound[pc]) for pc in sorted(bound))
    return dict(services=len(bound),stops=len(stopped),blocks=len(blocks),edges=len(edges)//EDGE.size,storage_rules=1000,
                storage_sha256=OLD_RULES,constructor_pairs_sha256=CTOR_PAIRS,pe_sha256=sha(raw),map_sha256=sha(mapraw),
                previous_span_consumer=hex(copies[0][0]),previous_span_member=hex(copies[0][1]),
                ninja_sha256=ninja,pc_ordinal_rva_sha256=sha(ordered),crt_rules=new_table),frames


def run(a):
    index=obj(pin((W28/'INDEX.json').read_bytes(),INDEX,'sealed W28 INDEX'))
    base=a.baseline or W28/'generated'; is_w28=base.resolve()==(W28/'generated').resolve()
    digest=a.baseline_catalog_sha or CATALOG; site_pin=a.baseline_sha or SITES
    if is_w28:
        need((digest,site_pin)==(CATALOG,SITES),'cannot repin W28')
    sealed=index if is_w28 else None
    if base.resolve()==Path('runs/sho-numeric-abi-913311e/generated').resolve():
        sealed=obj(pin((base.parent/'INDEX.json').read_bytes(),'c8b9a7b9984fb2e1610e018f74aec72a043f7b26f8507ef1e29850ab5771d109','sealed W29 INDEX'))
        need(digest==sealed['integrity']['generated/generated.json'] and site_pin==sealed['integrity']['generated/sites.tsv'],'cannot repin W29')
    approved_raw=pin(a.approved.read_bytes(),a.approved_sha,'independent approved.tsv') if a.approved else HEADER
    rules=approved(approved_raw)
    cat,cat_hash=catalog(base,digest); files=cat['files']; need(files['sites.tsv']==site_pin,'wrong baseline sites pin')
    frozen=obj(pin((W28/'generated/generated.json').read_bytes(),CATALOG,'W28 catalog'))
    need(files.keys()==frozen['files'].keys() and files['program.cpp']==frozen['files']['program.cpp'],'baseline program/old rule table drift')
    for key in ('client','listing','functions','policy'):
        need(cat['inputs'][key]==frozen['inputs'][key],'wrong baseline identity')
    enumpath=Path('tools/lift/whole/service.hpp'); raw_enum=pin((W28/'source'/enumpath).read_bytes(),index['source_snapshot'][enumpath.as_posix()],'W28 service enum')
    old_names=enum(raw_enum)
    if is_w28:
        names=old_names
    else:
        snapshot=base.parent/'source'/enumpath
        if snapshot.is_file():
            snapshot_bytes=snapshot.read_bytes()
            if sealed: pin(snapshot_bytes,sealed['source_snapshot'][enumpath.as_posix()],'sealed previous enum')
            names=enum(snapshot_bytes)
        else:
            # A built, explicitly pinned predecessor may not have its frozen source archive yet.
            # Only its compiled, exhaustively observed post-W28 ordinals may extend the old enum.
            names=enum(enumpath.read_bytes())
            if names[-2:]==list(NAMES): names=names[:-2]
        need(names[:len(old_names)]==old_names,'prior Service ordinals changed')
    need(set(names).isdisjoint(NAMES),'baseline already includes W30')
    base_services=effects((base/'services.tsv').read_bytes()); raw_sites=(base/'sites.tsv').read_bytes(); held=stops(raw_sites)
    site_shapes=service_sites(raw_sites,base_services)
    if not is_w28:
        need(snapshot.is_file() or set(names[len(old_names):])<={name for name,_ in base_services.values()},
             'no sealed declaration or compiled witness for trailing ordinals')
        old_services=effects(pin((W28/'generated/services.tsv').read_bytes(),frozen['files']['services.tsv'],'W28 old services'))
        old_raw=pin((W28/'generated/sites.tsv').read_bytes(),SITES,'W28 old stops'); old_stops=stops(old_raw)
        old_class={name for name,_ in old_services.values()}
        need({pc:v for pc,v in base_services.items() if v[0] in old_class}==old_services and all(
             held.get(pc)==binding for pc,binding in old_stops.items() if protected(binding[2])),'previous control promoted or lost')
        need(FLOOR_SITE.findall(old_raw)==FLOOR_SITE.findall(raw_sites),'existing storage thunk/initializer floor changed')
        need(all(files[k]==frozen['files'][k] for k in ('gaps.tsv','unlisted.bin','image_data.cpp','image_data.json',
             'sources.cmake','guest_command.hpp','observed_header_fields.hpp','vfs_bootstrap_catalog.hpp')),'baseline gap/image/source control changed')
    projected,after=project_ledgers(base,files,rules,base_services,held)
    blocks,starts,edges=tables((base/'program.cpp').read_bytes()); consumers=project_bands(base,projected,rules,base_services,site_shapes,blocks,starts)
    pre,pre_frames=link(base,base_services,names,held,blocks,starts,edges,{},rules,consumers,sealed)
    diff={k:v for k,v in projected.items() if v!=files[k]}; result=dict(ok=True,mode='preflight' if a.approved else 'sealed-control',
        approved_sha256=a.approved_sha,baseline_sites=site_pin,baseline_catalog=cat_hash,baseline=pre,projection_sha256=diff,
        proposed=[dict(pc=hex(pc),service=r.service,ordinal=len(names)+NAMES.index(r.service),block=at(blocks,starts,pc)[3].decode(),
                       previous_push_stop_cleanup_use_rvas=pre_frames[pc],consumer=consumers[pc][0]) for pc,r in rules.items()],
        projected_services=len(after),projected_stops=len(held)-len(rules),projected_crt_rule_sha256=sha(b''.join(r.triple() for r in rules.values())))
    need(rules or not diff, 'identity projection changed a generated file')
    if a.post:
        post,post_hash=catalog(a.post); need(post['files']==projected,'post tree differs from exact projection: '+str(
             sorted(k for k in post['files'].keys()|projected.keys() if post['files'].get(k)!=projected.get(k))[:5]))
        safe_inputs(cat,post,a.approved_sha if rules or post['inputs']!=cat['inputs'] else None)
        if rules:
            need(enum(enumpath.read_bytes())==names+list(NAMES),'new enum not exactly appended')
        after_stops={pc:v for pc,v in held.items() if pc not in rules}
        linked,post_frames=link(a.post,after,names+list(NAMES) if rules else names,after_stops,blocks,starts,edges,rules,rules,consumers)
        result.update(mode='postflight',post_catalog=post_hash,linked=linked)
        for row in result['proposed']:
            row['linked_push_call_cleanup_use_rvas']=post_frames[int(row['pc'],16)]
    return result


def main():
    p=argparse.ArgumentParser(description=__doc__,allow_abbrev=False); mode=p.add_mutually_exclusive_group(required=True)
    mode.add_argument('--control',action='store_true'); mode.add_argument('--approved',type=Path)
    p.add_argument('--approved-sha'); p.add_argument('--baseline',type=Path); p.add_argument('--baseline-sha'); p.add_argument('--baseline-catalog-sha'); p.add_argument('--post',type=Path)
    a=p.parse_args()
    if bool(a.approved)!=bool(a.approved_sha) or a.control and (a.post or a.baseline):
        p.error('use --control alone, or --approved FILE --approved-sha SHA [--post GENERATED_DIR]')
    if len({bool(a.baseline),bool(a.baseline_sha),bool(a.baseline_catalog_sha)})!=1:
        p.error('supply all three explicit baseline parameters together')
    try:
        result=run(a)
    except (OSError, ValueError, KeyError, TypeError, IndexError, struct.error, AttributeError) as exc:
        print(json.dumps({'ok':False,'error':str(exc)},sort_keys=True)); return 1
    print(json.dumps(result,indent=2,sort_keys=True)); return 0


if __name__=='__main__':
    sys.exit(main())
