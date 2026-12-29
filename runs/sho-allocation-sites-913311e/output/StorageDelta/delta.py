"""W25 offline storage-delta screen. Inputs are read only; stdout is a receipt, never a grant."""
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import re
import struct
import sys

HERE = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('storage_exposure', HERE/'exposure.py')
exposure = importlib.util.module_from_spec(spec); sys.modules[spec.name] = exposure; spec.loader.exec_module(exposure)
W23 = Path('runs/sho-data-ops-913311e'); W22 = Path('runs/sho-script-owners-913311e'); W18 = Path('runs/sho-lifetime-913311e')
W25_LEDGER = 'runs/sho-allocation-sites-913311e/approved.tsv'
INDEX = '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8'
SITES = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
OWNER = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OLD = '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'
GUARD = '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2'
WITNESS = 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b'
CTORS = 'feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500'
SH = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
AH = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
FH = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
SVH = b'va\tservice\timport\n'
SYMBOL = 'MSVCR80.dll!??2@YAPAXI@Z'
TARGET, SLOT = 0x694fd8, 0x8a4690
NAMED = {0x895424:'raw interior reference veto', 0x5df29f:'non-four-byte cleanup', 0x897a23:'old volatile ECX read'}
SPECIAL = {0x62350f:(0x6234c0,0x623507,0x200,0x623516), 0x68b5d2:(0x68b550,0x68b5cd,0x28,0x68b5d7)}
# Independently visible disqualifiers, in addition to both authors' complete veto tables.
FRESH_CUTS = {0x5c0b89:'interior generated partition',0x5c6636:'interior generated partition',0x586a95:'instruction in Catch@ handler body'}
# Monotone negative floor, never a permission. These 36 reviewed W23 rows include both partition cuts.
W23_NEGATIVE = {0x403e86,0x406cd4,0x42652c,0x42703c,0x427061,0x42f910,0x43ee18,0x43eead,0x4706b2,0x47d389,
    0x4902cb,0x490364,0x497001,0x497230,0x4986c6,0x4f298c,0x52a677,0x544c67,0x5495ca,0x56b523,0x56b555,0x56bf3c,
    0x56bf76,0x586a95,0x5b62e3,0x5c0b89,0x5c6636,0x623ea7,0x62405c,0x658095,0x658115,0x65a99f,0x6bb08c,0x7b81c3,0x7c45d8,0x81afbf}
# These existing parent/receipt-sensitive sites are contacts, not calls to their imports.
GUARDED = {0x403739:'canonicalize_path',0x404204:'resource_environment',0x7b2495:'scaled_allocate_new',0x7b2822:'move_secure',
           0x4014fb:'load_cursor',0x401531:'register_class',0x4015e8:'period_begin',0x4016c4:'period_end',
           0x42b3c5:'period_begin',0x42b3cb:'time_get',0x623e3e:'app_bind',0x623e4f:'app_invoke'}
PHASES = {0x694faa:'entry',0x694ce9:'crt',0x4014b0:'winmain',0x42b310:'config',0x42f170:'app',0x426650:'devices',
          0x42f830:'scripts',0x47eb70:'entities',0x42c040:'personality',0x42acf0:'main_loop'}
RULE = re.compile(rb'        \{(0x[0-9a-f]+)u,(0x[0-9a-f]+)u,Service::([a-z_]+)\},\n')
RULE_BEGIN = b'std::span<const StorageRule> storage_rules() noexcept {\n    static constexpr StorageRule rules[] = {\n'
RULE_END = b'    };\n    return rules;\n}\n'
HEX = re.compile(r'0x[1-9a-f][0-9a-f]{0,7}')
PIN = re.compile(r'[0-9a-f]{64}')

def need(ok, why):
    if not ok: raise ValueError(why)

def sha(raw): return hashlib.sha256(raw).hexdigest()

def pinned(path, expected):
    raw = path.read_bytes(); need(sha(raw) == expected, f'digest mismatch: {path}'); return raw

def file_sha(path):
    with path.open('rb') as f: return hashlib.file_digest(f,'sha256').hexdigest()

def canon(s):
    need(HEX.fullmatch(s), f'noncanonical positive u32: {s!r}'); return int(s,16)

def tsv(raw): return csv.DictReader(io.StringIO(raw.decode('ascii'), newline=''), delimiter='\t')

def receipt_json(raw):
    def unique(fields):
        obj = dict(fields); need(len(obj)==len(fields),'duplicate JSON key'); return obj
    return json.loads(raw, object_pairs_hook=unique)

def approved(raw):
    need(raw.startswith(AH) and raw.endswith(b'\n') and b'\r' not in raw,'approval must be canonical ASCII LF with exact W18 header')
    out = {}; last = 0
    for line in raw[len(AH):].decode('ascii').split('\n')[:-1]:
        row = line.split('\t'); need(len(row)==9 and row[5]=='allocate_new','unexpected service or column count')
        pc,own,resume,target,slot,push,size,cleanup = (canon(row[i]) for i in (0,1,2,3,4,6,7,8))
        need(last < pc and pc not in NAMED and (target,slot)==(TARGET,SLOT) and push < pc and resume==pc+5<=cleanup
             and size<=16<<20, f'out-of-scope or unordered approval: {pc:#x}')
        out[pc]=(own,push,size,cleanup); last=pc
    return out

def joint(repo):
    guard = {}; witness = {}
    for row in tsv(pinned(repo/W18/'output/NewGuard/per_site.tsv',GUARD)):
        if (row['verdict'],row['service'],row['target'],row['slot']) != ('proved','allocate_new',hex(TARGET),hex(SLOT)): continue
        pc=canon(row['pc']); need(pc not in guard and canon(row['resume'])==pc+5,'bad historic guard row')
        guard[pc]=tuple(canon(row[k]) for k in ('owner','size_pc','size','cleanup'))
    for row in tsv(pinned(repo/W18/'output/NewWitness/witness.tsv',WITNESS)):
        if row['decision']!='outside-proposal-scope' or row['target']!=hex(TARGET): continue
        pc=canon(row['pc']); need(pc not in witness and canon(row['resume'])==pc+5,'bad historic witness row')
        witness[pc]=tuple(canon(row[k]) for k in ('owner','push','size','cleanup'))
    both={pc:g for pc,g in guard.items() if witness.get(pc)==g}; need(len(both)==986,'historic scope drift'); return both

def admit(rows, historical, pairs):
    domain = historical | SPECIAL
    for pc, value in rows.items():
        need(pc not in NAMED and domain.get(pc)==value, f'not the historical joint identity or separately reviewed exact special: {pc:#x}')
        need(any(l.get(pc)==value==r.get(pc) for l,r in pairs), f'no fresh pair agrees on all fields: {pc:#x}')
    need(0x68b5d2 not in rows or 0x68b59c in rows, 'second paired call without first')
    need(not rows.keys() & FRESH_CUTS.keys(), 'selection intersects named current holds')

def veto_sets(items, domain, selected):
    roles={}; union=set()
    for path,reviewed_sha in items:
        path=Path(path);name=path.resolve().parent.name
        need(name not in roles and path.name=='holds.tsv','expected distinct authors of canonical hold tables')
        veto=approved(pinned(path,reviewed_sha));need(all(domain.get(pc)==v for pc,v in veto.items()),'hold tuple outside exact current cohort')
        floor={'ArrivalAudit':{0x5c0b89,0x5c6636},'AllocationRefs':W23_NEGATIVE}.get(name,set());need(floor<=veto.keys(),'veto screen dropped a prior negative identity')
        roles[name]=dict(sha256=reviewed_sha,count=len(veto));union.update(veto)
    if selected:need({'ArrivalAudit','AllocationRefs'}<=roles.keys(),'both independent arrival/role veto tables required')
    need(not union.intersection(selected), 'approved set intersects a held identity');return roles,union

class PE:
    def __init__(self,raw):
        self.raw=raw; h=struct.unpack_from('<I',raw,0x3c)[0]; need(raw[h:h+4]==b'PE\0\0','not PE'); opt=h+24
        self.base=struct.unpack_from('<I',raw,opt+28)[0]; need(self.base==0x400000 and struct.unpack_from('<H',raw,opt)[0]==0x10b,'image base or format')
        first=opt+struct.unpack_from('<H',raw,h+20)[0]; self.sections=[]
        for i in range(struct.unpack_from('<H',raw,h+6)[0]):
            sec=first+40*i; rva,n,off=struct.unpack_from('<III',raw,sec+12); self.sections.append((self.base+rva,n,off))
        self.importdir=self.base+struct.unpack_from('<I',raw,opt+104)[0]
    def read(self,va,n):
        for start,size,offset in self.sections:
            if start<=va and va+n<=start+size: return self.raw[offset+va-start:offset+va-start+n]
        raise ValueError(f'not file-backed: {va:#x}+{n}')
    def word(self,va): return int.from_bytes(self.read(va,4),'little')
    def string(self,va): return self.read(va,128).split(b'\0',1)[0].decode('ascii')
    def provider(self):
        need(self.read(TARGET,6)==b'\xff\x25'+struct.pack('<I',SLOT),'scalar thunk bytes')
        address=self.importdir
        while True:
            orig,_,_,dll,iat=struct.unpack('<IIIII',self.read(address,20)); address+=20
            if not dll: break
            i=0
            while (name:=self.word(self.base+(orig or iat)+4*i)):
                if self.base+iat+4*i==SLOT:
                    need(not name>>31 and self.string(self.base+dll)+'!'+self.string(self.base+name+2)==SYMBOL,'scalar import identity');return
                i+=1
        raise ValueError('missing scalar IAT cell')

def literal_bytes(pe, rows):
    for pc,(own,push,size,cleanup) in rows.items():
        need(pe.read(pc,5)==b'\xe8'+struct.pack('<i',TARGET-pc-5) and pe.read(cleanup,3)==b'\x83\xc4\x04',f'call/cleanup bytes at {pc:#x}')
        op=pe.read(push,1); n={b'\x6a':1,b'\x68':4}.get(op)
        need(n and push+1+n<=pc and int.from_bytes(pe.read(push+1,n),'little',signed=True)==size, f'literal size at {pc:#x}')

def checked_pair_files(pairs):
    parsed=[]; pins=[]
    for left,right in pairs:
        need(not left.samefile(right) and left.resolve().parent!=right.resolve().parent,'need separately authored proposal files')
        l,r=left.resolve().parent.name,right.resolve().parent.name
        groups={frozenset(('LiteralJoin','ExtentGuard')):'joint',frozenset(('AppendBlock','AppendProof')):'append',frozenset(('CtorPair','CtorBalance')):'ctor'}
        kind=groups.get(frozenset((l,r)));need(kind and not any(q['scope']==kind for q in pins),'unrecognized or repeated pair')
        a,b = left.read_bytes(),right.read_bytes();aa,bb=approved(a),approved(b)
        mask=({0x62350f} if kind=='append' else {0x68b59c,0x68b5d2} if kind=='ctor' else None)
        if mask is not None:need((aa.keys()|bb.keys())<=mask,'special pair exceeds review scope')
        else:need(not (aa.keys()|bb.keys())&SPECIAL.keys(),'local pair cannot supersede special-review vetoes')
        parsed.append((aa,bb));pins.append({'scope':kind,l:sha(a),r:sha(b)})
    return parsed,pins

def generated(path, sealed=None):
    cachepath=path/'generated.json'; raw=cachepath.read_bytes(); digest=sha(raw)
    if sealed: need(digest==sealed,'baseline generated manifest pin')
    catalog=receipt_json(raw); files=catalog['files']; ins=catalog['inputs']
    need((ins['client'],ins['functions'],ins['listing'],ins['policy'])==(IMAGE,OWNER,LISTING,POLICY),'input image, roles, listing or policy drift')
    need(ins['compiler'].get('runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz.widths')==WIDTHS and
         ins['compiler'].get('runs/sho-lifetime-913311e/approved.tsv')==OLD,'old evidence or selector drift')
    actual={p.relative_to(path).as_posix() for p in path.rglob('*') if p.is_file()}
    need(actual==set(files)|{'generated.json'},'generated file inventory disagrees with actual tree')
    for name,h in files.items():
        need(PIN.fullmatch(h) and not (path/name).is_symlink() and file_sha(path/name)==h, f'generated bytes not at catalog digest: {name}')
    return catalog,digest

def parse_rules(src):
    pre,sep,rest=src.partition(RULE_BEGIN); need(sep and pre==b'#include "service.hpp"\nnamespace whole {\n','storage table prefix')
    table,end,suffix=rest.partition(RULE_END); need(end, 'storage table terminator'); rows={};last=0
    for line in table.splitlines(keepends=True):
        match=RULE.fullmatch(line); need(match, 'storage rule grammar'); p,s,k=match.groups();pc=int(p,16);size=int(s,16)
        need(p.decode()==hex(pc) and s.decode()==hex(size) and last<pc,'noncanonical/duplicate storage rule');last=pc
        rows[pc]=size,k.decode()
    return rows,suffix

def service_rows(raw):
    need(raw.startswith(SVH) and raw.endswith(b'\n') and b'\r' not in raw,'service table schema'); out={};last=0
    for line in raw[len(SVH):].decode().splitlines():
        p,svc,imp=line.split('\t');pc=canon(p); need(last<pc and svc and '!' in imp,'bad service identity/order');last=pc;out[pc]=svc,imp
    return out

def expected_rules(repo):
    out={0x41f14f:(0x31138,'allocate_new'),0x62317e:(0x200,'allocate_new'),0x811b82:(0x30,'allocate_new')}
    for row in tsv(pinned(repo/W18/'approved.tsv',OLD)):
        pc=canon(row['pc']); need(pc not in out,'duplicate W18 rule');out[pc]=int(row['size'] or '0',16),row['service']
    need(len(out)==42 and 0x401212 not in out and 0x7b2495 not in out,'old storage roles');return out

def check_program(base, after, rows, prior):
    rules, suffix=parse_rules(base);need(rules==prior,'baseline changed old storage rules'); new={p:(v[2],'allocate_new') for p,v in rows.items()}
    need(rules.keys().isdisjoint(new),'approval shadows an existing storage rule')
    if after is not None:
        got, tail=parse_rules(after);need(tail==suffix,'changed dispatch blocks, declarations, call/resume/frame tables or entry');need(got==rules|new,'missing/extra/changed storage rule')
    return sha(suffix)

def compare_band(before,after,selected):
    # Compare every byte outside the selected stopped statement. A service at a block end
    # must explicitly return to precisely (owner,resume). No synthesized body is written.
    i=j=0
    for pc,(owner,_,_,_) in sorted(selected.items()):
        p=hex(pc).encode(); mark=b'case '+p+b':\n// guest '+p+b' size=5 ops=3 kind=';a=before.find(mark,i);b=after.find(mark,j)
        need(a>=0 and b>=0 and before[i:a]==after[j:b], f'unexpected generated code before {pc:#x}');i=a+len(mark);j=b+len(mark)
        stop=b'stop\nreturn stop('+p+b',"CALL","call-thunk"); // '; need(before.startswith(stop,i),f'wrong prior statement at {pc:#x}')
        i=before.index(b'\n',i+len(stop))+1
        stmt=b'service\nlocal_call(m,'+p+b',Service::allocate_new);\n'
        if before.startswith(b'default: return stop(pc,"dispatch","unaligned instruction");\n',i):
            stmt+=f'return {{{owner:#x},{pc+5:#x}}};\n'.encode()
        else:
            need(before.startswith(f'case {pc+5:#x}:\n'.encode(),i),'no same-block direct resume')
        need(after.startswith(stmt,j),f'wrong selected statement or resume at {pc:#x}');j+=len(stmt)
    need(before[i:]==after[j:],'unexpected generated code after last selected statement')

def function_table(base,export,candidate,by_owner):
    for raw in (base,candidate):
        if raw is not None:need(raw.endswith(b'\n') and b'\r' not in raw,'owner table must retain generated LF encoding')
    old=base.splitlines(); exp=export.splitlines(); need(len(old)==len(exp) and old[0]==FH+b'\tinstructions\tops\tstops' and exp[0]==FH,'bad owner table')
    later=candidate.splitlines() if candidate is not None else None
    if later is not None:need(len(later)==len(old) and later[0]==old[0],'missing/extra generated owner rows')
    thunks=set();funcs=set();lost=0; hit=set()
    for i,(line,e) in enumerate(zip(old[1:],exp[1:]),1):
        f=line.split(b'\t');need(len(f)==9 and b'\t'.join(f[:6])==e,'immutable W22 role/range/name mismatch');pc=int(f[0],16);funcs.add(pc)
        if f[2]==b'1': thunks.add(pc)
        n=by_owner.get(pc,0); oldstops=int(f[-1]);need(n<=oldstops,'owner stop underflow');lost+=n>0 and n==oldstops
        if n: hit.add(pc)
        if later is not None:
            want=line if not n else line[:line.rindex(b'\t')+1]+str(oldstops-n).encode();need(later[i]==want,f'generated owner delta at {pc:#x}')
    need(set(by_owner)==hit and not thunks.intersection(hit),'unknown or thunk owner'); return funcs,thunks,lost

def program_stats(base,candidate,n,lost):
    wanted=receipt_json(base);k=wanted['kinds'];s=wanted['stops']; need(k['stop']>=n and s['call-thunk']>=n,'summary underflow')
    k['stop']-=n;k['service']+=n;s['call-thunk']-=n
    if not s['call-thunk']: del s['call-thunk']
    wanted['local_effects']+=n;wanted['functions_with_stops']-=lost
    if candidate is not None:need(receipt_json(candidate)==wanted,'unexpected generated summary delta')
    return wanted

def exact_site(line,other,rows):
    p=line[:line.index(b'\t')]; pc=int(p,16)
    if pc not in rows:
        need(line==other,f'unapproved site delta at {p.decode()}');return
    own=rows[pc][0];prefix=f'{pc:#x}\t5\t3\t{own:#x}\tCALL\t'.encode();attr=f'{TARGET:#x}'.encode()
    need(line==prefix+b'stop\t'+attr+b'\tcall-thunk\n','baseline scalar E8 site mismatch')
    need(other==prefix+b'service\t'+attr+b'\t\n',f'missing or changed service row at {p.decode()}')

def successor(ref,path,rfiles,files):
    need(files.keys()==rfiles.keys(),'later baseline source inventory drift')
    for n in files:
        if n in ('program.json','functions.tsv','sites.tsv','link_symbols.txt') or n.startswith(('operations/','bands/')): continue
        need(files[n]==rfiles[n],'later baseline changed immutable authority/data: '+n)
    before=io.BytesIO(pinned(ref/'sites.tsv',SITES))
    with (path/'sites.tsv').open('rb') as later:
        for old in before:
            new=later.readline()
            if old!=new:successor_row(old,new)
        need(not later.readline(),'surplus later baseline sites')

def successor_row(old,new):
    a=old.split(b'\t');b=new.split(b'\t')
    need(len(a)==len(b)==8 and a[:5]==b[:5] and a[6]==b[6] and a[5]==b'stop' and b[5]==b'native' and b[7]==b'\n'
         and a[4] not in (b'CALL',b'JMP',b'RET') and not a[6] and not a[7].startswith((b'offline:',b'import',b'call-')),
         f'authority/layout drift in separately pinned successor at {a[0]!r}')

def ctor_roots(pe,repo):
    history={}; slots={}
    for row in tsv(pinned(repo/W23/'checks/constructors.tsv',CTORS)):
        i=int(row['slot_index']); root=canon(row['root']); need(i not in history and canon(row['slot_va'])==0x8a4a48+4*i,'bad W23 slot/index metadata');history[i]=root
        if row['first_site']=='0x68b59c':need(row['class']=='blocked-unless-error','constructor label drift');slots[i]=root
    actual={i:x[0] for i,x in enumerate(struct.iter_unpack('<I',pe.read(0x8a4a48,0x8a68d0-0x8a4a48))) if x[0]}
    need(actual==history and len(actual)==len(set(actual.values()))==1301 and len(slots)==146,'constructor roots/related record drift')
    return actual,slots


def edges(suffix):
    marker=re.search(rb'^static constinit const std::array<CallEdge,([0-9]+)> edges\{\{\n',suffix,re.M);need(marker,'missing active call table')
    body=suffix[marker.end():].split(b'}};\n',1)[0];out={};frames={}
    for line in body.splitlines():
        match=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(,FrameAction::(?:open|close),[0-9]+,0x[0-9a-f]+,0x[0-9a-f]+)?\},',line)
        need(match,'malformed active call row');pc,t,r=(int(v,16) for v in match.groups()[:3]);need(pc not in out,'duplicate call PC');out[pc]=(t,r)
        if match[4]:frames[pc]=match[4][1:].decode('ascii')
    need(len(out)==int(marker[1]) and len(frames)==16,'call/frame inventory');return out,frames

def scan_sites(raw, later, rows, hist, graph, expected_edges, services, policy, evidence, guards, funcs, thunks):
    stream=io.BytesIO(raw); need(stream.readline()==SH,'baseline site header'); after=io.BytesIO(later) if later is not None else None
    if after is not None:need(after.readline()==SH,'candidate site header')
    allsites=Counter(); contacts={}; literals={}; calls=set();svcs=set(); gate_seen={};role_seeds=defaultdict(set);all_pcs=set(hist)|set(SPECIAL)|set(NAMED)
    intrinsic=set(rows)|set(NAMED)|set(SPECIAL)|{0x68b59c,0x694da1,0x694bff,0x694fd8,0x401212,0x7b2495,0x7b2822,0x62216d,0x50aac3}
    probes=defaultdict(list)
    for pc,(owner,push,size,cleanup) in rows.items():
        for role,at in (('push',push),('call',pc),('resume',pc+5),('cleanup',cleanup)): probes[at].append((pc,role,owner))
    got_roles=Counter(); layout=hashlib.sha256();xfer=hashlib.sha256();targets=hashlib.sha256();rolehash=hashlib.sha256();last=0
    for line in stream:
        p,n,ops,o,m,k,t,why=line[:-1].split(b'\t');pc=int(p,16);size=int(n);owner=int(o,16) if o else 0;target=int(t,16) if t else 0
        kind=k.decode();form=m.decode();reason=why.decode();allsites[kind]+=1
        need(pc>=last and n and line.endswith(b'\n'),f'overlap/ordering at {pc:#x}');last=pc+size
        if after is not None:
            nxt=after.readline()
            if pc in rows or line!=nxt:exact_site(line,nxt,rows)
        if pc in probes:
            for grant,role,expected in probes[pc]:
                need(owner==expected and owner in funcs and owner not in thunks and
                     ((role=='call' and (kind,form,size,ops,target,reason)==('stop','CALL',5,b'3',TARGET,'call-thunk')) or
                      (role=='push' and kind=='native' and form=='PUSH') or
                      (role=='cleanup' and (kind,form,size)==('native','ADD',3)) or
                      (role=='resume' and kind=='native')), f'wrong {role} row for {grant:#x}')
                got_roles[grant]+=1
        if pc in all_pcs:
            need((size,ops,form,kind,target,reason)==(5,b'3','CALL','stop',TARGET,'call-thunk') and owner in funcs and owner not in thunks,
                 f'prior candidate/hold row drift: {pc:#x}')
            if pc in hist or pc in SPECIAL:need(owner==(hist[pc] if pc in hist else SPECIAL[pc])[0],f'historic owner drift at {pc:#x}')
            literals[pc]=owner
        if pc in intrinsic:contacts[hex(pc)]=dict(owner=hex(owner),mnemonic=form,kind=kind,target=t.decode(),reason=reason)
        if target:allsites['raw_targets_including_stops']+=1
        if kind in ('call','initializer'):
            need(expected_edges.get(pc)==(target,pc+size),f'missing literal policy edge at {pc:#x}');calls.add(pc)
        if kind=='service':need(pc in services,f'missing service identity at {pc:#x}');svcs.add(pc)
        if pc in policy:
            need(kind=='stop' and reason=='offline:'+policy[pc],f'checkpoint no longer held at {pc:#x}');gate_seen[pc]=owner;role_seeds[owner].add('held-policy-owner:'+policy[pc]);
            if target in funcs:role_seeds[target].add('held-policy-target:'+policy[pc])
        if pc in evidence and owner:role_seeds[owner].update('checkpoint-evidence-owner:'+s for s in evidence[pc])
        if pc in guards and owner:role_seeds[owner].add('guard-owner:'+guards[pc])
        if kind in ('bind','invoke','initializer','data'):role_seeds[owner].add('sealed-role:'+kind)
        if kind=='stop' and reason.startswith('offline:'):need(pc in policy,'untracked policy label')
        layout.update(b'\t'.join((p,n,ops,o,m,t))+b'\n')
        if t:targets.update(b'\t'.join((p,m,t))+b'\n')
        if kind in ('branch','call','initializer','ret'):
            xfer.update(line)
        elif kind in ('service','bind','invoke','data'):rolehash.update(line)
        graph.add(pc,size,owner,form,kind,target,reason)
    if after is not None:need(not after.readline(),'surplus candidate sites')
    need(set(literals)==all_pcs and calls==expected_edges.keys() and svcs==services.keys() and gate_seen.keys()==policy.keys(),'incomplete policy/old roles/calls/services')
    need(all(got_roles[p]==4 for p in rows),'incomplete approved window roles')
    need(contacts['0x694da1']['reason']=='offline:crt.constructor_dispatch' and contacts['0x694bff']['kind']=='stop' and
         contacts['0x694fd8']['kind']=='stop' and contacts['0x401212']['kind']=='service' and all(contacts[hex(pc)]['kind']=='stop' for pc in (0x62216d,0x50aac3)), 'named holds/bindings drift')
    # A raw target field at a stopped E8 is not executable. The only added control semantics
    # are local continuations, with no new call-stack edge or provider dispatch.
    n_targets=allsites.pop('raw_targets_including_stops',0)
    resume_hash=sha(b''.join(struct.pack('<III',pc,own,pc+5) for pc,(own,*_) in sorted(rows.items())))
    return dict(kinds=dict(allsites),nonzero_raw_target_columns=n_targets,layout_sha256=layout.hexdigest(),all_target_columns_sha256=targets.hexdigest(),executable_transfer_rows_sha256=xfer.hexdigest(),old_special_rows_sha256=rolehash.hexdigest(),added_local_resume_triples_sha256=resume_hash,named_sites=contacts),role_seeds

def pins_cli(entries):
    out={}
    for item in entries:
        name,equal,h=item.partition('=');need(equal and PIN.fullmatch(h) and name not in out,'expected unique PATH=reviewed_sha256');out[name]=h
    return out

def compiler_inputs(before,after,changes,approved_sha):
    left=before['inputs'].copy();right=after['inputs'].copy();lc=left.pop('compiler');rc=right.pop('compiler')
    need(left==right and before['space']==after['space'] and before.keys()==after.keys(),'compiler roots, policy, owner evidence or profile changed')
    for name in changes:
        ok=name in ('tools/lift/whole/generate.py','tools/lift/whole/storage_calls.py') or name not in lc and (
            re.fullmatch(r'tools/lift/whole/[a-z0-9_]+\.py',name) or re.fullmatch(r'runs/sho-allocation-sites-913311e/output/[A-Za-z]+/[a-zA-Z0-9_]+\.(?:json|tsv)',name))
        need(ok and changes[name]!=lc.get(name),'compiler pin outside allocation integration scope or redundant')
    extra={W25_LEDGER:approved_sha} if approved_sha is not None else {}
    need(rc==lc|changes|extra,'unexpected compiler/evidence digests (or final approved.tsv absent)')

def runtime_sources(source,baseline_index,pin_overrides):
    # This comparison is exact except for explicitly pinned allocation-only integration inputs.
    # A pin names human-reviewed content, NOT a proof of its semantics. No binary is opened here.
    def selected(name):return name.startswith('tools/lift/') and (name.endswith(('.hpp','.cpp','.inc','.c','.h')) or name=='tools/lift/CMakeLists.txt')
    orig={n:h for n,h in baseline_index['source_snapshot'].items() if selected(n)}
    for name,h in pin_overrides.items():
        ok=name in ('tools/lift/CMakeLists.txt','tools/lift/whole/service.cpp','tools/lift/whole/program.hpp','tools/lift/whole/allocation.hpp',
                    'tools/lift/whole/ctor_storage.hpp','tools/lift/whole/ctor_receipt.hpp','tools/lift/whole/ctor_sources.hpp')
        need(ok and h!=orig.get(name),'runtime pin outside allocation integration scope or redundant')
    have={p.relative_to(source).as_posix():file_sha(p) for p in (source/'tools/lift').rglob('*') if p.is_file() and selected(p.relative_to(source).as_posix())}
    want=orig|pin_overrides;need(have==want,'runtime/CMake file set or content drift: '+str(sorted(n for n in have.keys()|want.keys() if have.get(n)!=want.get(n))[:12]))
    return {'unchanged':len(want)-len(pin_overrides),'independently_pinned_exceptions':pin_overrides}


def receipt_files(ctor_roots, author):
    names=('ctor_receipt.hpp','ctor_sources.hpp','ctor_storage.hpp','integration.patch'); files={n:(author/n).read_bytes() for n in names}
    by_root={root:0x8a4a48+4*index for index,root in ctor_roots.items()};tuples=[]
    for m in re.finditer(rb'^    \{(0x[0-9a-f]+), (0x[0-9a-f]+), (0x[0-9a-f]+)\},$',files['ctor_sources.hpp'],re.M):
        wrapper,root,base=(int(v,16) for v in m.groups());need(root in by_root,'receipt table outside pinned PE roots');tuples.append((by_root[root],wrapper,root,base))
    need(len(tuples)==146 and sha(b''.join(struct.pack('<4I',*t) for t in tuples))=='41ccb9571dc430f34decbe26d463befd10a917d36fd62932f41cac44a8af9f12','verified tuple set/order does not match paired evidence')
    bundle=sha(b''.join((n+'\t'+sha(files[n])+'\n').encode('ascii') for n in names));return files,bundle

def receipt_runtime_hashes(files,base,idx):
    # Compute hashes of the strictly additive, externally reviewed runtime hunks in memory. Never patch an input.
    expected={'tools/lift/whole/'+k:sha(v) for k,v in files.items() if k.endswith('.hpp')}; blocks=files['integration.patch'].split(b'--- a/');need(blocks.pop(0)==b'','unexpected patch preamble')
    seen=set(); allowed={'tools/lift/whole/'+n for n in ('program.hpp','service.cpp','allocation.hpp')}
    for block in blocks:
        lines=block.splitlines(keepends=True);name=lines[0][:-1].decode('ascii');need(lines[1]==b'+++ b/'+lines[0] and name not in seen,'ambiguous runtime patch paths');seen.add(name)
        if name=='tools/lift/CMakeLists.txt':continue  # project-specific test registration is separately pinned
        need(name in allowed,'unreviewed runtime patch target');old=pinned(base.parent/'source'/name,idx['source_snapshot'][name]);chunks=[];i=2;cursor=0
        while i<len(lines):
            need(re.fullmatch(rb'@@ -\d+,\d+ \+\d+,\d+ @@\n',lines[i]),'bad insertion hunk');i+=1;before=[];after=[];insert=False
            while i<len(lines) and not lines[i].startswith(b'@@ '):
                op=lines[i][:1];need(op in (b' ',b'+'),'guard patch must not edit/delete an old runtime statement');text=lines[i][1:]
                if op==b' ':before.append(text)
                else:insert=True
                after.append(text);i+=1
            anchor=b''.join(before);need(insert and anchor and old.count(anchor)==1,'missing/ambiguous runtime anchor');at=old.index(anchor);need(at>=cursor,'overlapping runtime hunks');chunks.extend((old[cursor:at],b''.join(after)));cursor=at+len(anchor)
        chunks.append(old[cursor:]);expected[name]=sha(b''.join(chunks))
    need(allowed<=seen,'incomplete receipt runtime integration');return expected

def args_parse():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--repo',type=Path,default=Path.cwd());ap.add_argument('--approved',type=Path);ap.add_argument('--approved-sha');ap.add_argument('--pair',type=Path,nargs=2,action='append',default=[],metavar=('LEFT','RIGHT'))
    ap.add_argument('--union',action='store_true',help='project only the union of supplied per-pair exact intersections minus all supplied vetoes; no publication')
    ap.add_argument('--veto',nargs=2,action='append',default=[],metavar=('HOLDS_TSV','REVIEWED_SHA'))
    ap.add_argument('--receipt-sha',help='independently reviewed CtorPair three-header + integration.patch bundle; mandatory for an approved second call')
    ap.add_argument('--candidate-index-sha',help='if the candidate is already sealed, verify its independent index and its explicit no-activation status')
    ap.add_argument('--baseline',type=Path);ap.add_argument('--baseline-sha');ap.add_argument('--baseline-index-sha');ap.add_argument('--candidate',type=Path);ap.add_argument('--exposure-sha',help='digest of independently reviewed preflight exposure, required at postflight')
    ap.add_argument('--compiler-pin',action='append',default=[],metavar='PATH=SHA');ap.add_argument('--source-root',type=Path,help='checkout or candidate source snapshot (contains tools/lift), defaults to repo on postflight');ap.add_argument('--source-pin',action='append',default=[],metavar='PATH=SHA');return ap.parse_args()

def run(a):
    repo=a.repo.resolve(); ref=repo/W23/'generated';idx=receipt_json(pinned(repo/W23/'INDEX.json',INDEX));need(idx['live_clearance'] is False and idx['observed_gameplay'] is False,'W23 scope');base=(a.baseline or ref).resolve(); later=base!=ref.resolve()
    need(bool(a.baseline)==bool(a.baseline_sha) and bool(a.approved)==bool(a.approved_sha),'supply paths and externally reviewed SHA pins together')
    need(a.candidate is None or a.approved and a.exposure_sha and a.candidate.resolve()!=base,'postflight needs pinned approved set, reviewed exposure and a distinct directory')
    need(not a.baseline_index_sha or a.baseline,'index pin without baseline');need(not(a.source_pin or a.compiler_pin) or a.candidate,'postflight-only source pins')
    hist=joint(repo);row_sha=None;new={}; pairs,pair_shas=checked_pair_files(a.pair)
    if a.approved:row_sha=a.approved_sha;new=approved(pinned(a.approved,row_sha));admit(new,hist,pairs)
    veto_requested=a.union or bool(new)
    vetted,vetoes=veto_sets(a.veto,hist|SPECIAL,new)
    if veto_requested:need({'ArrivalAudit','AllocationRefs'}<=vetted.keys(),'missing independently issued hold table')
    if a.union:
        need(a.pair and not (a.approved or a.candidate or a.approved_sha),'--union is a proposal-only preflight')
        for l,r in pairs:
            for pc,v in l.items():
                if r.get(pc)==v and pc not in vetoes and pc not in FRESH_CUTS:
                    need(pc not in new or new[pc]==v,'conflicting exact pair intersections');new[pc]=v
        admit(new,hist,pairs)
    pe=PE(pinned(repo/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE));pe.provider();literal_bytes(pe,new)
    ctor,associated=ctor_roots(pe,repo); idxpin=INDEX; seal=idx['integrity']['generated/generated.json'];refcat=receipt_json(pinned(ref/'generated.json',seal));need(refcat['files']['sites.tsv']==SITES,'W23 sealing chain')
    if later:
        if a.baseline_index_sha:
            idxpin=a.baseline_index_sha;idx=receipt_json(pinned(base.parent/'INDEX.json',idxpin));need(idx['live_clearance'] is False and idx['observed_gameplay'] is False,'later scope');seal=idx['integrity']['generated/generated.json']
        else:
            need(not a.candidate,'a later postflight needs its independently sealed INDEX for baseline runtime/data and generator inputs');idxpin=seal=None
    elif a.baseline_index_sha:need(a.baseline_index_sha==INDEX,'wrong W23 index pin')
    bc,bd=generated(base,seal);files=bc['files'];need(files['sites.tsv']==(a.baseline_sha or SITES),'explicit baseline sites pin')
    if later:successor(ref,base,refcat['files'],files)
    receipt=None;receipt_pin=None
    if 0x68b5d2 in new:
        receipt,receipt_pin=receipt_files(ctor,HERE.parent/'CtorPair')
        if not a.union or a.receipt_sha:need(a.receipt_sha==receipt_pin,'second-call projection/selection needs an independently reviewed matching runtime receipt bundle')
    else:need(not a.receipt_sha,'receipt override without conditional second call')
    candidate=a.candidate; cc=cd=None;changed=[];by_band=defaultdict(dict);counts=Counter()
    for pc,v in new.items():by_band[f'bands/{pc&~0xffff:08x}.cpp'][pc]=v;counts[v[0]]+=1
    def old(n):return pinned(base/n,files[n])
    def post(n):return pinned(candidate/n,cc['files'][n]) if candidate else None
    sealed_candidate=None
    if a.candidate_index_sha:need(candidate,'candidate index pin without candidate directory')
    if candidate:
        if (candidate.parent/'INDEX.json').exists() or a.candidate_index_sha:
            need(a.candidate_index_sha,'candidate already has an INDEX: supply its independently reviewed SHA')
            sealed_candidate=receipt_json(pinned(candidate.parent/'INDEX.json',a.candidate_index_sha));need(sealed_candidate['live_clearance'] is False and sealed_candidate['observed_gameplay'] is False and sealed_candidate['input_sha256']==IMAGE,'candidate activation or image scope changed')
        cc,cd=generated(candidate,sealed_candidate['integrity']['generated/generated.json'] if sealed_candidate else None);need(cc['files'].keys()==files.keys(),'candidate generated inventory drift')
        compiler_changes=pins_cli(a.compiler_pin);compiler_inputs(bc,cc,compiler_changes,row_sha)
        for name,h in compiler_changes.items():
            path=(a.source_root or repo)/name if name.startswith('tools/') else repo/name
            need(file_sha(path)==h,'reviewed integration file does not match its generation input: '+name)
        changed=sorted(n for n,h in files.items() if cc['files'][n]!=h)
        need(set(changed)<=set(by_band)|{'sites.tsv','functions.tsv','services.tsv','program.cpp','program.json'},'unapproved emitted file changed: '+str(sorted(set(changed)-set(by_band)-{'sites.tsv','functions.tsv','services.tsv','program.cpp','program.json'})))
        for band,selected in by_band.items():compare_band(old(band),post(band),selected)
    services=service_rows(old('services.tsv'));need(not services.keys()&new.keys(),'already-bound service');want=services|{pc:('allocate_new',SYMBOL) for pc in new}
    if candidate:need(service_rows(post('services.tsv'))==want,'unapproved/missing service, old binding, slot or import')
    prior=expected_rules(repo);need(all(pc in services and services[pc][0]==role for pc,(_,role) in prior.items()) and services[0x401212]==('allocate_array',SYMBOL),'unbound old storage rule or dynamic array caller')
    program=old('program.cpp');dispatch=check_program(program,post('program.cpp'),new,prior);etable,frames=edges(parse_rules(program)[1])
    exp=pinned(repo/W22/'export/functions.tsv',OWNER);functions,thunks,lost=function_table(old('functions.tsv'),exp,post('functions.tsv'),counts)
    summary=program_stats(old('program.json'),post('program.json'),len(new),lost)
    policy={};evidence=defaultdict(set)
    for row in tsv(pinned(repo/'tools/offline/checkpoints.tsv',POLICY)):
        if row['image']=='sho' and row['if_presented'] in ('gated','unsupported'):
            pc=int(row['primary_va'],16);need(pc not in policy,'duplicate offline denial');policy[pc]=row['id']
            for e in row['additional_evidence_vas'].split():
                if e!='-':evidence[int(e,16)].add(row['id'])
    guards=GUARDED|{p:k for p,k in frames.items()}|{0x694c8c:'registration-entry-no-callback'}
    marks={p:'service:'+v[0] for p,v in services.items()}|{p:'guard:'+k for p,k in guards.items()}|{p:'policy:'+k for p,k in policy.items()}
    # Any second-call local guard would be conditional; project it as a cut in the guarded profile.
    protected=set(guards)|{0x68b5d2}; graph=exposure.Skeleton(0x401000,0x8a37f7,marks,protected,new,
        hist.keys()|SPECIAL.keys()|NAMED.keys()|{0x68b59c,0x7b2495,0x7b2822,0x62216d,0x50aac3,0x694da1,0x694bff})
    facts,role_seeds=scan_sites(old('sites.tsv'),post('sites.tsv'),new,hist,graph,etable,services,policy,evidence,guards,functions,thunks)
    need(all(root in functions and root not in thunks for root in ctor.values()),'unowned/thunk constructor seed')
    for root,label in PHASES.items():role_seeds[root].add('independent-seed:'+label)
    seeds=[(root,f'cxx-slot:{i}') for i,root in sorted(ctor.items())]+[(root,';'.join(sorted(tags))) for root,tags in sorted(role_seeds.items()) if root]
    ex=exposure.closure_report(graph,seeds);exsha=sha(json.dumps(ex,separators=(',',':'),sort_keys=True).encode('ascii'))
    if a.exposure_sha:need(a.exposure_sha==exsha,'structural exposure differs from separately reviewed preflight')
    source_changes=pins_cli(a.source_pin)
    need(source_changes.keys()<={'tools/lift/CMakeLists.txt'},'only a separately reviewed test registration may override CMake; runtime receipt hashes are derived from the reviewed bundle')
    if candidate and receipt:source_changes.update(receipt_runtime_hashes(receipt,base,idx))
    runtime=runtime_sources(a.source_root or repo,idx,source_changes) if candidate or a.source_root else None
    if sealed_candidate:
        need(sealed_candidate['program']=={k:summary[k] for k in idx['program']} and sealed_candidate['source_audit']['ok'] is True,'candidate seal has stale program or failed audit')
        def compiled(source):return {n:h for n,h in source.items() if n.startswith('tools/lift/') and (n.endswith(('.hpp','.cpp','.inc','.c','.h')) or n=='tools/lift/CMakeLists.txt')}
        need(compiled(sealed_candidate['source_snapshot'])==compiled(idx['source_snapshot']|source_changes),'candidate index misstates runtime source set or content')
    union_rows=AH+b''.join(f'{p:#x}\t{o:#x}\t{p+5:#x}\t{TARGET:#x}\t{SLOT:#x}\tallocate_new\t{push:#x}\t{size:#x}\t{clean:#x}\n'.encode() for p,(o,push,size,clean) in sorted(new.items()))
    if row_sha:need(row_sha==sha(union_rows),'approval bytes differ from canonical selected rows')
    return {'status':'POST_EXACT_GENERATED_DELTA' if candidate else 'PRE_STRUCTURAL_PROJECTION' if a.approved else 'PROPOSED_PAIR_UNION_NO_GRANT' if a.union else 'BASELINE_INVENTORY',
            'selected_canonical_tsv_sha256':sha(union_rows),
            'conditional_second_receipt_bundle_sha256':receipt_pin,'candidate_index_sha256':a.candidate_index_sha,
            'authorization':'none','execution':False,'pins':dict(index=idxpin,baseline_catalog=bd,baseline_sites=files['sites.tsv'],export=OWNER,listing=LISTING,widths=WIDTHS,image=IMAGE,policy=POLICY,historical_guard=GUARD,historical_witness=WITNESS,historical_approved=OLD,approved=row_sha,proposal_pairs=pair_shas,current_vetoes=vetted,candidate_catalog=cd,candidate_sites=cc['files']['sites.tsv'] if cc else None),
            'service_delta':{'baseline':len(services),'projected':len(want),'new_pcs':list(map(hex,sorted(new))),'old_storage_rules':len(prior),'old_storage_bindings':{hex(p):[s,imp] for p,(s,imp) in services.items() if s in ('allocate_new','allocate_array','release_new','release_array')},'historical_joint_not_selected':len(hist.keys()-new.keys()),'old_vetoes_except_two':'outside historical intersection and exact special tuples: ineligible','always_held':{hex(p):v for p,v in NAMED.items()}},
            'immutable':{'owners':len(functions),'thunks':len(thunks),'ordinary_plus_initializer_edges':len(etable),'typed_frames':len(frames),'program_cpp_after_rules_sha256':dispatch,'held_policy_sites':len(policy),'constructor_gate':'0x694da1: stop; table records are independent seeds only'},
            'projected_kinds':summary['kinds'],'ledger':facts,'changed_generated_files':changed,'runtime_file_check':runtime,
            'historical_W23_first_required_68b59c':{'count':len(associated),'slot_indices':exposure.intervals(associated),'class':'blocked-unless-error; not new reaches or returns'},
            'exposure_sha256':exsha,'exposure':ex,
            'limits':'Lexical/matched static contacts, independent seeds, both conditional labels. Guard-continuation profile is an upper bound, not guard success. C initializer and stops opaque. No null result, constructor return, activation, filesystem, callback, host service or boot permission. Requires independent current-site, arrival, policy-role, runtime semantic and linked readbacks.'}

if __name__=='__main__':
    try: print(json.dumps(run(args_parse()),separators=(',',':'),sort_keys=True))
    except (ValueError,KeyError,IndexError,OSError,struct.error) as e:sys.exit('REFUSED: '+str(e))
