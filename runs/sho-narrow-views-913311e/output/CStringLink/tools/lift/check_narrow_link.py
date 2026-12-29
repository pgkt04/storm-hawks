"""W33 negative-only publication check. Reads PE bytes; never runs a client or generator."""
import argparse
import csv
import hashlib
import io
import json
import re
import struct
import types
from collections import Counter, defaultdict
from pathlib import Path
from typing import NamedTuple

W22 = 'runs/sho-script-owners-913311e/export'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W31 = 'runs/sho-mutex-issuance-913311e'
W32 = 'runs/sho-matrix-data-913311e'
W33 = 'runs/sho-narrow-views-913311e'
INDEX = '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'
SITES = 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'
CATALOG = '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'
READER = '15c436a72c98bbe9af0fa7471cc3f29aa7c7b3964f69c32ea5a3f83fcac4ba9b'
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'
SLOT = 0x8a4354
IMPORT = 'MSVCP80.dll!?c_str@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ'
MATRIX = {0x696cfa:(0x8a49c0,'matrix_translation','D3DXMatrixTranslation'),
          0x696d18:(0x8a49ac,'matrix_scaling','D3DXMatrixScaling'),
          0x696d0c:(0x8a49b4,'matrix_transpose','D3DXMatrixTranspose')}
MATRIX_HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
MATRIX_INDEX = '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'
MATRIX_PE = 'e9349bed739298215b87f6e13971e97e5b46730f7a5a8b6c3ae9d3ef691f83fd'
MATRIX_SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
MATRIX_CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
MATRIX_APPROVED = '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'
MATRIX_DELTAS = '2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860'
RULES = b'narrow_detail::rules'
CALLEE = b'narrow_view(whole::Client&, whole::Frame&)'
HOLD = re.compile(rb'(?m)^(0x[0-9a-f]+)\t\d+\t\d+\t(?:0x[0-9a-f]+)?\t([^\t\n]+)\tstop\t[^\t\n]*\t([^\t\n]+)\n')
SERVICES = b'va\tservice\timport\n'


def need(test, reason):
    if not test:
        raise ValueError(reason)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pin(path, seal):
    raw = path.read_bytes()
    need(sha(raw) == seal, f'unsealed: {path}')
    return raw


def sealed_reader(root):
    # Only this exact audited predecessor module; no imports from the candidate.
    path = root/W31/'output/MutexLink/tools/lift/check_mutex_link.py'
    old = types.ModuleType('sealed_w31_static_readers')
    exec(compile(pin(path, READER), str(path), 'exec'), old.__dict__)
    return old


class View(NamedTuple):
    pc: int
    owner: int
    resume: int
    slot: int
    lea: int
    delta: int
    sink: int
    cleanup: int


def selection(raw):
    need(raw.startswith(HEADER), 'wrong narrow approval header')
    chosen = {}
    for line in raw[len(HEADER):].splitlines(keepends=True):
        fields = line.removesuffix(b'\n').split(b'\t')
        need(line.endswith(b'\n') and len(fields)==9 and fields.pop(4)==b'narrow_view' and
             all(re.fullmatch(rb'0x(?:0|[1-9a-f][0-9a-f]{0,7})', f) for f in fields), 'noncanonical narrow approval')
        r = View(*(int(x,16) for x in fields))
        need(r.pc>next(reversed(chosen),0) and r.owner<=r.lea<r.pc and r.resume==r.pc+6 and r.slot==SLOT and
             r.sink==r.resume+6 and (r.cleanup==r.sink+5 or (r.pc,r.cleanup)==(0x404382,0x40439b)) and
             r.delta%4==0 and r.delta<=0x7fffffff-28,'wrong approval geometry, order or duplicate')
        chosen[r.pc] = r
    return chosen


def issued_floor(chosen):
    # A digest authenticates bytes, not a creator or the imported getter's
    # pointer identity and no-write behavior. W33 certified no real receivers.
    need(not chosen,'W33 lifetime floor: no certified real narrow receiver; a matching approval digest cannot issue one')


class Change(NamedTuple):
    pc: int
    owner: int
    size: int
    ops: int
    target: str
    reason: str
    service: str
    label: str

    def site(self, active):
        kind, reason = ('service','') if active else ('stop',self.reason)
        return f'{self.pc:#x}\t{self.size}\t{self.ops}\t{self.owner:#x}\tCALL\t{kind}\t{self.target}\t{reason}\n'.encode()


def owner_identity(original,generated):
    # Keep names, thunk flags, provenance, byte counts and *every* disjoint
    # inclusive interval, not merely the set of entry addresses.
    need(original.startswith(b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n'),'unexpected owner export schema')
    n=0
    for source,line in zip(io.BytesIO(original),io.BytesIO(generated),strict=True):
        declared,*stats=line.rstrip(b'\n').rsplit(b'\t',3)
        need(len(stats)==3 and declared==source.rstrip(b'\n'),'original owner name, thunk status or address intervals changed')
        n+=1
    return n-1


def ledger(raw):
    need(raw.startswith(SERVICES), 'bad service header')
    rows = {}
    for line in raw[len(SERVICES):].splitlines(keepends=True):
        m = re.fullmatch(rb'(0x[1-9a-f][0-9a-f]*)\t([a-z][a-z0-9_]*)\t([^\r\n\t]+)\n',line)
        need(m, 'bad service row')
        pc = int(m[1],16)
        need(pc>next(reversed(rows),0),'noncanonical service address order')
        rows[pc] = (m[2].decode('ascii'),m[3].decode('ascii'))
    return rows


def projected_services(prior, changes):
    rows = dict(prior)
    for c in changes:
        need(c.pc not in rows,'existing or repeated service')
        rows[c.pc] = c.service,c.label
    rows=dict(sorted(rows.items()))
    return rows, SERVICES+b''.join(f'{pc:#x}\t{name}\t{label}\n'.encode() for pc,(name,label) in rows.items())


def check_views(old, chosen, image, sites, tables):
    blocks,starts,edges=tables
    need(image.imports().get(IMPORT)==[SLOT] and image.guest(0x520c80,1)==b'\xc3','wrong named getter or logging target')
    edge_map={e[0]:e for e in edges}
    changes=[]
    for r in chosen.values():
        owner=r.owner
        def row(pc,n,op,mn,kind,target=''):
            need(f'\n{pc:#x}\t{n}\t{op}\t{owner:#x}\t{mn}\t{kind}\t{target}\t\n'.encode() in sites,f'{pc:#x}: missing same-owner active {mn}')
            need(old.block_for(pc,blocks,starts)[2]==owner,f'{pc:#x}: wrong dispatch owner')
        prefix=image.guest(r.lea,r.pc-r.lea)
        if len(prefix)==7 and prefix[:3]==b'\x8d\x8c\x24': delta=old.s32(prefix,3)
        elif len(prefix)==4 and prefix[:3]==b'\x8d\x4c\x24': delta=int.from_bytes(prefix[3:],'little',signed=True)
        elif prefix==b'\x8d\x0c\x24': delta=0
        else: raise ValueError('not LEA ECX,[ESP+disp]')
        need(delta==r.delta,'wrong receiver offset')
        row(r.lea,len(prefix),2,'LEA','native')
        call=image.guest(r.pc,17)
        need(call[:8]==b'\xff\x15'+struct.pack('<I',SLOT)+b'\x50\x68' and call[12]==0xe8 and
             r.sink+5+old.s32(call,13)==0x520c80 and image.guest(r.cleanup,3)==b'\x83\xc4\x08','original getter, observer or cleanup mismatch')
        literal,=struct.unpack_from('<I',call,8)
        image.data(literal-image.base,1,b'.rdata'); image.string(literal-image.base)
        row(r.resume,1,3,'PUSH','native'); row(r.resume+1,5,3,'PUSH','native'); row(r.sink,5,3,'CALL','call','0x520c80'); row(r.cleanup,3,9,'ADD','native')
        need(edge_map.get(r.sink)==(r.sink,0x520c80,r.sink+5,0,0,0,0),'logging edge not the ordinary typed return')
        if r.cleanup!=r.sink+5:
            need(image.guest(r.sink+5,8)==bytes.fromhex('8b4f0c8b118b5210'),'unreviewed delayed cleanup')
            for pos,n,ops in ((0x404393,3,3),(0x404396,2,2),(0x404398,3,3)): row(pos,n,ops,'MOV','native')
        c=Change(r.pc,owner,6,4,'','import:'+IMPORT,'narrow_view',IMPORT)
        need(b'\n'+c.site(False) in sites and old.block_for(r.pc,blocks,starts)[2]==owner,'inactive, moved or already approved getter')
        changes.append(c)
    return changes


def source_edit(src,c,block):
    lo,hi,owner,name=block
    need(c.owner==owner and lo<=c.pc<hi,'wrong source dispatch owner')
    head=f'case {c.pc:#x}:\n// guest {c.pc:#x} size={c.size} ops={c.ops} kind='.encode()
    i=src.find(head); need(i>=0 and src.find(head,i+1)<0,'source case not unique')
    start=src.rfind(b'\nTransfer ',0,i)
    need(start>=0 and src.startswith(b'\nTransfer '+name.split(b'(')[0]+b'([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n',start) and
         src.find(b'\n}\n',start,i)<0,'case is not in the active dispatched function')
    want=head+f'stop\nreturn stop({c.pc:#x},"CALL","{c.reason}"); // '.encode()
    need(src.startswith(want,i),'prior refusal body changed')
    end=src.index(b'\n',i+len(want))+1
    new=head+f'service\nlocal_call(m,{c.pc:#x},Service::{c.service});\n'.encode()
    if src.startswith(b'default:',end):
        need(c.service!='narrow_view' and c.pc+c.size==hi,'unreviewed split resume')
        new+=f'return {{{owner:#x},{c.pc+c.size:#x}}};\n'.encode()
    else:
        need(src.startswith(f'case {c.pc+c.size:#x}:\n'.encode(),end),'wrong source continuation')
    return src[i:end],new


def projection(old, baseline, before, sites, prior, changes, tables, post=None, after=None):
    files=before['files']; blocks,starts,_=tables
    changes=sorted(changes,key=lambda c:c.pc)
    rows,service_bytes=projected_services(prior,changes)
    listed=[int(m[1],16) for m in re.finditer(rb'(?m)^(0x[0-9a-f]+)\t[56]\t[34]\t0x[0-9a-f]+\tCALL\tservice\t[^\n]*\n',sites)]
    need(listed==list(prior),'ledger and baseline active sites disagree')
    expected=dict(files)
    expected['sites.tsv']=old.exact_hash(sites,((c.site(False),c.site(True)) for c in changes),'sites.tsv')
    expected['services.tsv']=sha(service_bytes)
    bands=defaultdict(list)
    for c in changes:
        block=old.block_for(c.pc,blocks,starts)
        bands[f'bands/{block[0]&~65535:08x}.cpp'].append((c,block))
    for rel,items in bands.items():
        src=pin(baseline/rel,files[rel]); edits=[source_edit(src,c,b) for c,b in items]
        expected[rel]=old.exact_hash(src,edits,rel)
    expected['functions.tsv'],clean=old.owner_changes(pin(baseline/'functions.tsv',files['functions.tsv']),{c.pc:c for c in changes})
    if post is not None:
        need(before['files'].keys()==after['files'].keys() and before['space']==after['space'] and
             {k:v for k,v in before['inputs'].items() if k!='compiler'}=={k:v for k,v in after['inputs'].items() if k!='compiler'},'changed generated scope or inputs')
        actual={p.relative_to(post).as_posix() for p in post.rglob('*') if p.is_file()}
        need(actual==expected.keys()|{'generated.json'},'missing or unlisted generated file')
        if changes:
            stats=old.obj(pin(baseline/'program.json',files['program.json'])); n=len(changes)
            stats['functions_with_stops']-=clean; stats['local_effects']+=n; stats['kinds']['stop']-=n; stats['kinds']['service']+=n
            for reason,count in Counter(c.reason for c in changes).items():
                stats['stops'][reason]-=count
                if not stats['stops'][reason]: del stats['stops'][reason]
            raw=pin(post/'program.json',after['files']['program.json']); need(old.obj(raw)==stats,'program census drift'); expected['program.json']=sha(raw)
        for rel,h in expected.items():
            need(after['files'][rel]==h,f'{rel}: collateral publication change')
            pin(post/rel,h)
    return rows,expected['sites.tsv']


def matrix_delta(old,root,base,before,prior,image,sites):
    # Caller-supplied sites AND catalog pins are required. Only a published W32
    # may supplement W31. No trust in the new services.tsv to name its own PCs.
    run=root/W32; need(base==(run/'generated').resolve(),'not a published W32 baseline')
    need(before['inputs']['compiler'][W32+'/approved.tsv']==MATRIX_APPROVED,'W32 catalog approval mismatch')
    raw=pin(run/'approved.tsv',MATRIX_APPROVED); need(raw.startswith(MATRIX_HEADER) and raw.endswith(b'\n') and b'\r' not in raw,'noncanonical W32 approvals')
    lines=raw.decode('ascii').splitlines(); rd=csv.DictReader(lines,delimiter='\t')
    frozen={}
    for row in rd:
        pc=int(row['pc'],16); need(pc>next(reversed(frozen),0) and row['pc']==hex(pc),'unordered W32 approvals'); frozen[pc]=row
    cur=ledger(pin(base/'services.tsv',before['files']['services.tsv']))
    need(all(cur.get(pc)==value for pc,value in prior.items()) and cur.keys()-prior.keys()==frozen.keys(),'changed inherited local effects or W32 scope')
    imports=image.imports(); changes=[]
    for pc,row in frozen.items():
        service,label=cur[pc]; owner=int(row['owner'],16); call=image.guest(pc,5); thunk=pc+5+old.s32(call,1)
        need(call[:1]==b'\xe8' and thunk in MATRIX,'not one of the three original E8 matrix targets')
        slot,expected,name=MATRIX[thunk]; imp='d3dx9_36.dll!'+name
        need(image.guest(thunk,6)==b'\xff\x25'+struct.pack('<I',slot) and imports.get(imp)==[slot] and label==imp and
             service==row['service']==expected and None not in row,'wrong matrix service or thunk/IAT/ILT')
        for field,value in [('owner',owner),('resume',pc+5),('slot',slot),('target',thunk)]:
            need(row[field]==hex(value),f'inconsistent W32 {field}')
        c=Change(pc,owner,5,3,hex(thunk),'call-thunk',service,label); need(b'\n'+c.site(False) in sites,'non-W31 or unowned matrix precursor'); changes.append(c)
    offsets=pin(run/'deltas.tsv',MATRIX_DELTAS); need(offsets.startswith(b'pc\tout_delta\tin_delta\n'),'W32 receiver schema')
    deltas={int(row['pc'],16):(int(row['out_delta'],16),int(row['in_delta'],16)) for row in csv.DictReader(offsets.decode('ascii').splitlines(),delimiter='\t')}
    need(len(changes)==8 and list(deltas)==list(frozen),'W32 receivers do not exactly cover the eight bindings')
    return changes,deltas


def source_rules(old,text,chosen):
    text=old.plain(text)
    body=re.sub(r'(?m)^\s*#(?:pragma once|include (?:"(?:pcode_runtime|service|program)\.hpp"|<array>))\s*$', '', text)
    outer=re.fullmatch(r'\s*namespace\s+whole::narrow_detail\s*\{\s*(?:using\s+pcode::u32\s*;\s*)?struct\s+Rule\s*\{\s*u32\s+pc\s*,\s*delta\s*;\s*\}\s*;\s*(.*?)\s*\}\s*',body,re.S)
    need(outer,'unexpected runtime rule header')
    definition=outer[1]
    if not chosen and re.fullmatch(r'inline\s+constexpr\s+std::array\s*<\s*Rule\s*,\s*0\s*>\s+rules\s*\{\s*\}\s*;',definition): return
    a=re.fullmatch(r'inline\s+constexpr\s+Rule\s+rules\s*\[\s*\]\s*=\s*\{(.*)\}\s*;',definition,re.S)
    need(a and chosen,'wrong or zero-sized C array')
    entry=r'\s*\{\s*(0x(?:0|[1-9a-f][0-9a-f]*))u\s*,\s*(0x(?:0|[1-9a-f][0-9a-f]*))u\s*\}\s*'
    need(re.fullmatch(entry+r'(?:,'+entry+r')*,?\s*',a[1]),'malformed rule entry')
    actual=[tuple(int(x,16) for x in pair) for pair in re.findall(entry,a[1])]
    need(actual==[(r.pc,r.delta) for r in chosen.values()],'runtime PC/receiver rows disagree')


def runtime(old,lift,run,seal,chosen,w31_enum):
    snapshot=seal['source_snapshot']; whole=lift/'whole'; hpp='tools/lift/whole/service.hpp'; cpp='tools/lift/whole/service.cpp'
    original=pin(run/'source'/hpp,snapshot[hpp]).decode('utf8'); previous=old.enum_names(original)
    matrix_enum={name:len(w31_enum)+i for i,(_,name,_) in enumerate(MATRIX.values())}
    need(previous==w31_enum or previous=={**w31_enum,**matrix_enum},'W32 changed W31 ordinals or matrix ordinal order')
    hdr=(whole/'service.hpp').read_text(encoding='utf8'); enum=old.enum_names(hdr); active='narrow_view' in enum
    need(enum==(dict(previous,narrow_view=len(previous)) if active else previous),'unexpected runtime service/ordinal delta')
    need(active or not chosen,'narrow selector missing')
    for path,sealhash in snapshot.items():
        if path.startswith('tools/lift/') and path.endswith(('.cpp','.hpp')) and (not active or path not in (cpp,hpp)):
            pin(lift/path[len('tools/lift/'):],sealhash)
    rules=whole/'narrow_sites.hpp'
    if not chosen: need(not active and not rules.exists(),'empty W33 floor must not publish a production selector or rule table')
    if active: source_rules(old,rules.read_text(encoding='utf8'),chosen)
    if active:
        def code_tokens(text):
            return re.findall(r'"[^"\n]*"|[a-zA-Z0-9_]+|[^\s]',old.plain(text))
        text=old.plain((whole/'service.cpp').read_text(encoding='utf8'))
        for pattern in [r'(?m)^\s*#include "narrow_view\.hpp"\s*$',
                        r'case Service::narrow_view\s*:\s*return\s*\{\s*0\s*,\s*false\s*,\s*true\s*\}\s*;',
                        r'case Service::narrow_view\s*:\s*(?:whole::)?narrow_view\(m,\s*frame\);\s*break;']:
            text,n=re.subn(pattern,'',text); need(n==1,'wrong narrow include/signature/common-finish path')
        need(code_tokens(text)==code_tokens(pin(run/'source'/cpp,snapshot[cpp]).decode()),'non-view service implementation changed')
        trimmed,n=re.subn(r',\s*narrow_view\s*(?=\})','',hdr); need(n==1 and code_tokens(trimmed)==code_tokens(original),'unrelated Frame/service declaration changed')
        helper=old.plain((whole/'narrow_view.hpp').read_text(encoding='utf8'))
        wrapper=r'inline\s+void\s+narrow_view\(Client&\s+(\w+)\s*,\s*Frame&\s+(\w+)\s*\)\s*\{\s*narrow_detail::view\(\1,\s*\2,\s*narrow_detail::rules\);\s*\}'
        need(len(re.findall(wrapper,helper))==1 and '#include "narrow_sites.hpp"' in helper,'wrapper is not bound solely to the immutable rules')
    return enum,active


# Accepted Clang -O0 switch encodings. Inputs are original PE instruction
# address and captured displacement fields, not an instruction interpreter.
CASE_SWITCH=re.compile(rb'(?:\x48\x81\xec....|\x48\x83\xec.)(?:\x48\x89\x8c\x24(?P<c4>....)|\x48\x89\x4c\x24(?P<c1>.))'
    rb'(?:\x89\x94\x24(?P<p4>....)\x8b\x84\x24(?P=p4)|\x89\x54\x24(?P<p1>.)\x8b\x44\x24(?P=p1))'
    rb'\x05(?P<neg>....)\x89\xc1\x48\x89\x4c\x24(?P<idx>.)(?:\x2d(?P<b4>....)|\x83\xe8(?P<b1>.))'
    rb'\x0f\x87(?P<default>....)\x48\x8b\x4c\x24(?P=idx)\x48\x8d\x05(?P<table>....)\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


def active_cases(old,pe,home,end,block,pcs):
    lo,hi,_,_=block
    m=CASE_SWITCH.match(pe.data(home,min(96,end-home),b'.text')); need(m and old.s32(m['neg'])==-lo,'unrecognized live owner PC switch')
    bound=int.from_bytes(m['b4'] or m['b1'],'little',signed=True)
    need(0<=bound<hi-lo,'case index exceeds original block')
    table=home+m.end('table')+old.s32(m['table']); default=home+m.end('default')+old.s32(m['default'])
    targets=[table+x for (x,) in struct.iter_unpack('<i',pe.data(table,4*(bound+1),b'.rdata'))]
    need(all(home+m.end()<=x<end for x in [*targets,default]),'case target leaves active block')
    cases={}; uses=Counter(targets)
    for pc in pcs:
        need(lo<=pc<=lo+bound,'PC outside active case table'); addr=targets[pc-lo]
        need(addr!=default and uses[addr]==1,'aliased live case entry'); cases[pc]=addr
    load=b'\x48\x8b\x8c\x24'+m['c4'] if m['c4'] else b'\x48\x8b\x4c\x24'+m['c1']
    return cases,load,targets,default


def bound_calls(old,pe,home,end,sy,r,block,ordinal):
    cases,load,targets,default=active_cases(old,pe,home,end,block,(r.pc,r.resume))
    addr,resume=cases[r.pc],cases[r.resume]; prefix=load+b'\xba'+old.dword(r.pc)+b'\x41\xb8'+old.dword(ordinal)
    need(pe.data(addr,len(prefix),b'.text')==prefix and old.target(pe,addr+len(prefix))==sy[old.CALL] and addr+len(prefix)+5==resume,'inactive/incorrect linked case or resume')
    need(not any(addr<t<resume for t in [*targets,default]),'alternate case enters service setup')
    push=load+b'\xba'+old.dword(r.resume)+b'\x41\xb8'+old.dword(4)
    need(pe.data(resume,len(push),b'.text')==push and old.target(pe,resume+len(push))==sy[PUSH_EAX],'resume is not the original EAX observer')
    return {'case_rva':hex(addr),'resume_rva':hex(resume),'delta':hex(r.delta)}


PUSH_EAX=b'op_PUSH_577c44190275928e(whole::Client&, unsigned int, unsigned long long)'


def frame_route(old,pe,sy,win,enum):
    home=sy[old.BODY]; end=win[home]; code=pe.data(home,end-home,b'.text'); p=old.BODY_PROLOGUE.match(code)
    need(p,'unrecognized runtime body prologue')
    switches=[m for m in old.BODY_SWITCH.finditer(code) if m['ordinal']==p['ordinal']]; need(len(switches)==1,'ambiguous live service selector'); m=switches[0]
    first=-int.from_bytes(m['neg'],'little',signed=True); bound=int.from_bytes(m['max'],'little',signed=True)
    need(first>=0 and 0<=bound<128,'unbounded runtime switch')
    table=home+m.end('table')+old.s32(m['table']); default=home+m.end('default')+old.s32(m['default'])
    cases=[table+n for n, in struct.iter_unpack('<i',pe.data(table,4*(bound+1),b'.rdata'))]
    need(all(home+m.end()<=t<end for t in [*cases,default]),'runtime selector escapes body'); routes=[]
    for name,symbol in (('mutex_create',old.CALLEE),('narrow_view',CALLEE)):
        i=enum[name]-first; need(0<=i<=bound,'non-dispatched ordinal'); c=cases[i]
        need(c+26<=end and not c<=default<c+21 and not any(c<=v<c+21 for j,v in enumerate(cases) if j!=i),'default or other ordinal aliases dispatch')
        row=pe.data(c,26,b'.text'); need(row[:8]==b'\x48\x8b\x8c\x24'+p['client'] and row[8:12]==b'\x48\x8d\x94\x24' and old.target(pe,c+16)==sy[symbol],'wrong Client, Frame or helper')
        ret=c+21
        if row[21]==0xe9: ret+=5+old.s32(row,22)
        elif row[21]==0xeb: ret+=2+int.from_bytes(row[22:23],'little',signed=True)
        need(home<=ret<end,'no common service retirement'); routes.append((row[12:16],ret))
    need(routes[0]==routes[1],'narrow route changes Frame or finish'); return hex(routes[0][1])


def rule_object(pe,linkmap,rva,chosen):
    section=rb'(?m)^([0-9a-fA-F]{8}) ([0-9a-fA-F]{8}) +\d+ +CMakeFiles/skyrace-offline\.dir/[^:\r\n]+\.obj:\(\.rdata\$_ZN5whole13narrow_detail5rulesE\)\r?$'
    entries={(int(a,16),int(n,16)) for a,n in re.findall(section,linkmap)}
    need(len(entries)==1,'ambiguous or missing linked rules contribution'); at,size=entries.pop()
    packed=b''.join(struct.pack('<II',r.pc,r.delta) for r in chosen.values())
    need(at==rva and (size==len(packed) if packed else 0<size<8),'wrong rules address or extent')
    need(pe.data(at,size,b'.rdata')==(packed or bytes(size)),'linked PC/receiver offset mismatch')


# O0 Win64 range adapter: two incoming references are saved across construction
# of a by-value dynamic span, then forwarded unmodified alongside that span.
# Compare actual stack operands and the span constructor's count/word stores;
# an unrelated LEA of the table or a shorter span is not evidence of use.
WRAPPER=re.compile(rb'\x48\x83\xec(?P<frame>.)\x48\x89\x4c\x24(?P<c>.)\x48\x89\x54\x24(?P<f>.)'
    rb'\x48\x8b\x44\x24(?P=c)\x48\x89\x44\x24(?P<sc>.)\x48\x8b\x44\x24(?P=f)\x48\x89\x44\x24(?P<sf>.)'
    rb'\x48\x8d\x4c\x24(?P<span>.)\x48\x8d\x15(?P<table>....)\xe8(?P<ctor>....)'
    rb'\x48\x8b\x4c\x24(?P=sc)\x48\x8b\x54\x24(?P=sf)\x4c\x8d\x44\x24(?P=span)\xe8(?P<view>....)'
    rb'\x90?\x48\x83\xc4(?P=frame)\xc3',re.S)


def range_adapter(old,pe,sy,win,view,count):
    home=sy[CALLEE]; b=pe.data(home,win[home]-home,b'.text'); m=WRAPPER.fullmatch(b)
    need(m,'unrecognized or nonexclusive linked range adapter')
    span=m['span'][0]; slots=[(m[s][0],m[s][0]+8) for s in ('c','f','sc','sf')]+[(span,span+16)]
    slots.sort(); need(all(32<=lo<hi<=m['frame'][0]<128 and lo%8==0 for lo,hi in slots) and
                      all(a[1]<=b[0] for a,b in zip(slots,slots[1:])),'aliased or unbounded adapter scratch')
    def to(group): return home+m.end(group)+old.s32(m[group])
    need(to('table')==sy[RULES] and to('view')==sy[view],'wrong rule object or view destination')
    ctor=to('ctor'); need(ctor in win and sy[view] in win,'unbounded span constructor or scoped view')
    expected=bytes.fromhex('4883ec1048894c240848891424488b442408488b0c2448890848c74008')+old.dword(count)+bytes.fromhex('4883c410c3')
    need(pe.data(ctor,win[ctor]-ctor,b'.text')==expected,'wrong span pointer/count or alternate runtime action')


def linked_views(old,pe,lm,enum,chosen,tables,active):
    if not active:
        for name in (RULES,CALLEE): need(not re.search(rb' +whole::'+re.escape(name)+rb'\r?$',lm,re.M),'unexpected linked narrow helper/rules')
        return {'narrow_ordinal':None,'selected':{}}
    viewnames=set(re.findall(rb'(?m)^\w{8} \w{8} +\d+ +whole::(narrow_detail::view\(whole::Client&, whole::Frame&, std::[^\r\n]+\))\r?$',lm)); need(len(viewnames)==1,'missing or ambiguous scoped view implementation')
    view=viewnames.pop(); blocks,starts,_=tables; sy=old.symbols(lm,{RULES,CALLEE,view,old.BODY,old.CALLEE,old.RULES,old.MOVE,old.PRECISION,old.CALL,PUSH_EAX,b'blocks',b'edges'}|{old.block_for(r.pc,blocks,starts)[3] for r in chosen.values()}); win=old.unwind(pe)
    rule_object(pe,lm,sy[RULES],chosen); finish=frame_route(old,pe,sy,win,enum)
    range_adapter(old,pe,sy,win,view,len(chosen))
    checks={}
    for r in chosen.values():
        b=old.block_for(r.pc,blocks,starts); start=sy[b[3]]; checks[hex(r.pc)]=bound_calls(old,pe,start,win[start],sy,r,b,enum['narrow_view'])
    return {'narrow_ordinal':enum['narrow_view'],'selected':checks,'rules_rva':hex(sy[RULES]),'common_finish_rva':finish}


def compiler_delta(before,after,approval_hash,nonempty):
    a=before['inputs']['compiler']; b=after['inputs']['compiler']
    if not nonempty:
        need(a==b,'empty floor cannot publish a different compiler/approval catalog')
        return
    changed={k for k in a if b.get(k)!=a[k]}; added=b.keys()-a.keys(); key=W33+'/approved.tsv'
    need(a.keys()<=b.keys() and changed<={'tools/lift/whole/generate.py'} and added<={key,'tools/lift/whole/narrow_calls.py'},'removed or replaced compiler dependency')
    if key in b or nonempty: need(b.get(key)==approval_hash,'missing or incorrect catalog approval seal')


def unchanged_sections(ref,pe):
    checked=[]
    for section in (b'.text',b'.rdata',b'.pdata'):
        lo,hi,pos,flags=ref.sections[section]; a,b,q,f=pe.sections[section]
        need(ref.base==pe.base and (lo,hi,flags)==(a,b,f) and memoryview(ref.raw)[pos:pos+hi-lo]==memoryview(pe.raw)[q:q+b-a],f'nonidentical {section!r} in inactive publication')
        checked.append(section.decode())
    return checked


def matrix_rules(old,refpe,reflm,pe,lm,enum,changes,deltas):
    name=b'matrix_detail::rules'; symbol=rb' +whole::matrix_detail::rules\r?$'
    if not re.search(symbol,reflm,re.M):
        need(not changes and not re.search(symbol,lm,re.M),'missing/extra inherited matrix rule table'); return 0
    def contents(image,linkmap):
        at=old.symbols(linkmap,{name,old.RULES,b'blocks',b'edges'})[name]
        hits=re.findall(rb'(?m)^([\da-fA-F]{8}) ([\da-fA-F]{8}) +\d+ +CMakeFiles/skyrace-offline\.dir/[^:\r\n]+\.obj:\(\.rdata\$_ZN5whole13matrix_detail5rulesE\)\r?$',linkmap)
        extents={(int(x,16),int(y,16)) for x,y in hits}; need(len(extents)==1,'ambiguous matrix rule contribution'); addr,size=extents.pop()
        need(addr==at and (size==16*len(changes) if changes else 0<size<16),'wrong inherited matrix rule extent'); raw=image.data(addr,size,b'.rdata')
        if changes:
            for c,record in zip(changes,struct.iter_unpack('<4I',raw),strict=True):
                need(record==(c.pc,enum[c.service],*deltas[c.pc]),'inherited matrix PC/ordinal/out/in mismatch')
        else: need(raw==bytes(size),'nonzero empty matrix object')
        return raw
    need(contents(refpe,reflm)==contents(pe,lm),'inherited matrix out/in receiver offsets changed'); return len(changes)


def verify(args):
    root=args.root.resolve(); old=sealed_reader(root); w31=root/W31; base=args.baseline.resolve(); refdir=w31/'generated'
    index=old.obj(pin(w31/'INDEX.json',INDEX)); ref=old.manifest(refdir,CATALOG); files=ref['files']; need(index['integrity']['generated/generated.json']==CATALOG and files['sites.tsv']==SITES,'broken W31 seal chain')
    client=old.PE(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',old.CLIENT),False)
    oldsites=pin(refdir/'sites.tsv',SITES); prior=ledger(pin(refdir/'services.tsv',files['services.tsv'])); tables=old.tables(pin(refdir/'program.cpp',files['program.cpp']))
    need(ref['inputs']['functions']==OWNERS and owner_identity(pin(root/W22/'functions.tsv',OWNERS),pin(refdir/'functions.tsv',files['functions.tsv']))==34243,'original W22/W31 owner binding')
    need(len(prior)==1953 and sum(1 for _ in HOLD.finditer(oldsites))==59312,'unexpected W31 census')
    chosen=selection(pin(args.approved,args.approved_sha)); before=old.manifest(base,args.baseline_catalog_sha); need(before['files']['sites.tsv']==args.baseline_sha,'baseline site and catalog pins disagree')
    if base==refdir:
        need((args.baseline_sha,args.baseline_catalog_sha)==(SITES,CATALOG),'W31 pins disagree'); sites=oldsites; current=prior; matrix=[]; run=w31; seal=index
    else:
        need((args.baseline_sha,args.baseline_catalog_sha)==(MATRIX_SITES,MATRIX_CATALOG),'wrong frozen W32 sites/catalog pair')
        matrix,deltas=matrix_delta(old,root,base,before,prior,client,oldsites); current,_=projection(old,refdir,ref,oldsites,prior,matrix,tables,base,before)
        sites=pin(base/'sites.tsv',args.baseline_sha); run=root/W32
        seal=old.obj(pin(run/'INDEX.json',MATRIX_INDEX))
        need(seal['integrity']['generated/generated.json']==MATRIX_CATALOG and seal['integrity']['generated/sites.tsv']==MATRIX_SITES and seal['link']['sha256']==MATRIX_PE,'W32 index/catalog/PE mismatch')
    changes=check_views(old,chosen,client,sites,tables)
    issued_floor(chosen)
    after=old.manifest(args.post) if args.post else None
    if args.post:
        compiler_delta(before,after,args.approved_sha,bool(changes))
        if not chosen: pin(args.post/'generated.json',args.baseline_catalog_sha)
    services,expected_sites=projection(old,base,before,sites,current,changes,tables,args.post,after)
    report={'ok':True,'authority':'none','mode':'preflight','approved':len(chosen),'approved_sha':args.approved_sha,'baseline_sha':args.baseline_sha,'baseline_catalog_sha':args.baseline_catalog_sha,'prior_services':len(current),'matrix_delta':len(matrix),'projected_sites_sha':expected_sites,'projected_services':len(services)}
    report['lifetime_floor']='no issued real views'
    report['original_owners']=34243; report['owner_map_sha']=OWNERS
    if args.post:
        need(args.lift and args.build,'post requires --lift and --build'); lift=args.lift.resolve(); build=args.build.resolve()
        graph_lift=lift
        if args.reference_link:
            need(args.post.resolve()==base and build==(run/'build').resolve() and lift==(run/'source/tools/lift').resolve(),'reference control must use the complete canonical snapshot')
            # Sealed historical Ninja edges name the checkout at original build
            # time. Verify those path identities but read the sealed snapshot.
            graph_lift=root/'tools/lift'
        old.graph((build/'build.ninja').read_text(encoding='utf8'),graph_lift,args.post,(args.post/'sources.cmake').read_bytes())
        header='tools/lift/whole/service.hpp'; w31_enum=old.enum_names(pin(w31/'source'/header,index['source_snapshot'][header]).decode())
        enum,active=runtime(old,lift,run,seal,chosen,w31_enum)
        held={int(m[1],16):(m[2].decode(),m[3].decode()) for m in HOLD.finditer(sites)}
        for r in chosen.values(): del held[r.pc]
        need(len(held)==59312-len(matrix)-len(chosen),'unexpected remaining stop census')
        if args.reference_link:
            pe=old.PE(pin(build/'skyrace-offline.exe',seal['link']['sha256']),True); lm=pin(build/'skyrace-offline.map',seal['integrity']['build/skyrace-offline.map'])
        else:
            pe=old.PE((build/'skyrace-offline.exe').read_bytes(),True); lm=(build/'skyrace-offline.map').read_bytes()
        mutex_pin=ref['inputs']['compiler'][W31+'/approved.tsv']; mutex=old.selection(pin(w31/'approved.tsv',mutex_pin))
        result=old.linked(pe,lm,services,enum,*tables,mutex,held)
        result['inherited_mutex_cases']=result.pop('selected'); report.update(result,mode='linked'); report.update(linked_views(old,pe,lm,enum,chosen,tables,active))
        if not active or run!=w31:
            refpe=pe if args.reference_link else old.PE(pin(run/'build/skyrace-offline.exe',seal['link']['sha256']),True)
            if not active:
                need(report['linked_sha']==seal['link']['sha256'] and report['map_sha']==seal['integrity']['build/skyrace-offline.map'],'empty floor changed the predecessor PE or map')
                report['unchanged_link_sections']=unchanged_sections(refpe,pe)
            if run!=w31:
                reflm=lm if args.reference_link else pin(run/'build/skyrace-offline.map',seal['integrity']['build/skyrace-offline.map'])
                report['inherited_matrix_rules']=matrix_rules(old,refpe,reflm,pe,lm,enum,matrix,deltas)
        if args.reference_link: report['mode']='sealed-reference'
    else:
        need(not args.build and not args.lift and not args.reference_link,'--build, --lift and --reference-link require --post')
    return report


def main():
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','approved','post','lift','build'):
        p.add_argument('--'+name,type=Path,required=name in ('root','baseline','approved'))
    for name in ('approved-sha','baseline-sha','baseline-catalog-sha'): p.add_argument('--'+name,required=True)
    p.add_argument('--reference-link',action='store_true',help='explicit sealed predecessor control, not a candidate attestation')
    a=p.parse_args()
    try: result=verify(a)
    except (OSError,ValueError,KeyError,IndexError,struct.error,TypeError,OverflowError) as err: result={'ok':False,'error':str(err),'authority':'none'}
    print(json.dumps(result,sort_keys=True)); return int(not result['ok'])


if __name__=='__main__':
    raise SystemExit(main())
