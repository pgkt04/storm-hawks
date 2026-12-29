"""W27 literal operand-order screen for W25 direct ungranted storage-release continuations.
No repository imports, native binding, guest operation evaluation or execution.
"""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from dataclasses import dataclass, replace
from pathlib import Path

W25 = 'runs/sho-allocation-sites-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W18 = 'runs/sho-lifetime-913311e/'
LIST = W22 + 'indexed/sho.text.jsonl.gz'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W25+'INDEX.json': 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',
    W25+'generated/sites.tsv': 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5',
    W25+'generated/services.tsv': 'f36a16b910c371aa17bde818da40008fb4c3aefab56db3501acbaf4091a3cfee',
    W25+'approved.tsv': 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',
    W18+'approved.tsv': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    W22+'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    W22+'indexed/index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    LIST: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LIST+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    LIST+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    LIST+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    W25+'source/tools/lift/whole/program.hpp': '5bb57d134b98b5edc0f577a6b8465e42fffd96369286eb78709c7b78a4101cdc',
    W25+'source/tools/lift/integer/emit.py': 'd16b7c94de7d1ab900f627dd5f6374b0bfdf1081804b1a9bfde7f1e4e58ed918',
}
SERVICES = {0x694fc6: (0x8a46a0,'release_new','MSVCR80.dll!??3@YAXPAX@Z'),
            0x69501a: (0x8a4658,'release_array','MSVCR80.dll!??_V@YAXPAX@Z')}
NAMED = {0x62216d, 0x65a235, 0x62310a, 0x5a744b, 0x6a3f34, 0x6a3f3f, 0x621368}
LEGACY = {0x403b0a:0x694fc6,0x605e7b:0x69501a,0x62236c:0x694fc6}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
SITE_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
COUNT = 16
VOL = (0,4,8)
FLAGS = {512,514,516,518,519,523}
SFZP = {519,518,514}
ESP, FOUR, RAM = ['register',16,4], ['const',4,4], ['space','ram',0]

def require(ok, why):
    if not ok:
        raise ValueError(why)

def sha(b):
    return hashlib.sha256(b).hexdigest()

def pinned(path, digest):
    b = path.read_bytes()
    require(sha(b) == digest, 'digest mismatch: '+str(path))
    return b

def table(b):
    return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t', quoting=csv.QUOTE_NONE)

def reg(n):
    return ['register',n,4]

def flag(n):
    return ['register',n,1]

def con(n, w=4):
    return ['const',n,w]

def tmp(n, w=4):
    return ['unique',n,w]

CLEAN_OPS = [
    ['INT_CARRY',flag(512),[ESP,FOUR]], ['INT_SCARRY',flag(523),[ESP,FOUR]],
    ['INT_ADD',ESP,[ESP,FOUR]], ['INT_SLESS',flag(519),[ESP,con(0)]],
    ['INT_EQUAL',flag(518),[ESP,con(0)]], ['INT_AND',tmp(301056),[ESP,con(255)]],
    ['POPCOUNT',tmp(301312,1),[tmp(301056)]], ['INT_AND',tmp(301568,1),[tmp(301312,1),con(1,1)]],
    ['INT_EQUAL',flag(514),[tmp(301568,1),con(0,1)]],
]

def pe_text(b):
    nt = struct.unpack_from('<I', b, 60)[0]
    require(b[:2]==b'MZ' and b[nt:nt+6]==b'PE\0\0L\x01' and b[nt+24:nt+26]==b'\x0b\x01','PE32 identity')
    base = struct.unpack_from('<I',b,nt+52)[0]
    count, opt = struct.unpack_from('<H',b,nt+6)[0], struct.unpack_from('<H',b,nt+20)[0]
    sections = []
    for i in range(count):
        at = nt+24+opt+40*i
        name,vsize,rva,nraw,off = struct.unpack_from('<8sIIII',b,at)
        if name.rstrip(b'\0')==b'.text' and struct.unpack_from('<I',b,at+36)[0]>>29==3:
            sections.append((base+rva,off,min(vsize,nraw)))
    require(len(sections)==1,'unique file-backed executable text required')
    va,off,n = sections[0]
    require(off+n <= len(b),'short text')
    def text(pc,size):
        require(va<=pc and pc+size<=va+n,'outside mapped text')
        return b[off+pc-va:off+pc-va+size]
    return text

class Owners:
    def __init__(self,b):
        self.thunks = set()
        self.special = set()
        spans = []
        for row in table(b):
            p = int(row['entry_va'],16)
            intervals = [tuple(int(x,16) for x in pair.split('-')) for pair in row['inclusive_ranges'].split(';')]
            require(any(a<=p<=z for a,z in intervals) and sum(z-a+1 for a,z in intervals)==int(row['body_byte_count']), 'owner range framing')
            if row['thunk']=='1': self.thunks.add(p)
            if not row['name'].startswith('FUN_'): self.special.add(p)
            spans.extend((a,z+1,p) for a,z in intervals)
        self.spans=sorted(spans); self.keys=[s[0] for s in self.spans]
        require(all(a[1]<=b[0] for a,b in zip(self.spans,self.spans[1:])), 'multiple W22 owners')
    def covers(self,owner,pc,end):
        i=bisect.bisect_right(self.keys,pc)-1
        return i>=0 and owner not in self.thunks and self.spans[i][2]==owner and end<=self.spans[i][1]

@dataclass(slots=True)
class Row:
    pc:int; n:int; k:int; owner:int; form:str; kind:str; target:int; reason:str
    raw:bytes; line:bytes; ops:object=None; widths:object=None
    @property
    def end(self): return self.pc+self.n

def ledger_row(line,text):
    pc,n,k,owner,form,kind,target,reason = line.decode('ascii').split('\t')
    pc,n=int(pc,16),int(n)
    return Row(pc,n,int(k),int(owner or '0',16),form,kind,int(target or '0',16),reason,text(pc,n),line)

@dataclass(slots=True)
class Window:
    push: Row; call: Row; tail: list; ordinary: bool=True
    def manifest(self):
        c=self.call; slot,service,_=SERVICES[c.target]
        return ('\t'.join([hex(c.pc),hex(c.owner),hex(c.end),hex(c.target),hex(slot),service,
                           hex(self.push.pc),'',hex(c.end)])+'\n').encode('ascii')

def cohort(ledger, text, owners, prior):
    require(ledger.startswith(SITE_HEADER),'W25 site schema')
    idx = {}; windows = {}; counts=collections.Counter()
    def row(a,z):
        line=ledger[a:z]; key=int(line[:line.index(b'\t')],16)
        if key not in idx: idx[key]=ledger_row(line,text)
        return idx[key]
    needle=rb'\tCALL\tstop\t0x(?:694fc6|69501a)\tcall-thunk\n'
    for m in re.finditer(needle,ledger):
        a=ledger.rfind(b'\n',0,m.start())+1; end=m.end()
        c=row(a,end-1); counts['ungranted']+=1
        require(c.pc not in prior and c.n==5 and c.k==3 and c.raw==b'\xe8'+struct.pack('<i',c.target-c.end),'stopped E8 identity')
        if not owners.covers(c.owner,c.pc,c.end): continue
        counts['owned']+=1
        h=row(end,ledger.index(b'\n',end))
        if (h.pc,h.owner,h.form,h.kind,h.target,h.reason,h.raw)!=(c.end,c.owner,'ADD','native',0,'',b'\x83\xc4\x04') or not owners.covers(c.owner,h.pc,h.end): continue
        counts['immediate_cleanup']+=1
        p=row(ledger.rfind(b'\n',0,a-1)+1,a-1)
        if not (p.end==c.pc and p.n==1 and p.owner==c.owner and p.form=='PUSH' and p.kind=='native' and
                not p.target and not p.reason and 0x50<=p.raw[0]<=0x57 and p.raw[0]!=0x54 and owners.covers(c.owner,p.pc,p.end)): continue
        counts['adjacent_reg_push']+=1
        tail=[]; nxt=end; pc=c.end
        for _ in range(COUNT):
            z=ledger.index(b'\n',nxt); r=row(nxt,z); nxt=z+1
            if r.pc!=pc or r.owner!=c.owner or not owners.covers(c.owner,p.pc,r.end): break
            tail.append(r)
            if r.kind!='native' or r.target or r.reason: break
            pc=r.end
        windows[c.pc]=Window(p,c,tail,c.owner not in owners.special)
    # Keep only actual cohort records, not unowned or non-cleanup lookahead.
    rows={r.pc:r for w in windows.values() for r in [w.push,w.call,*w.tail]}
    return windows,rows,counts

def load_typed(listing, widths, bandtab, index, rows):
    require(index['sha256']==PINS[IMAGE] and index['language']=='x86:LE:32:default' and index['ram_id']==417,'W22 export identity')
    pos=side=nrec=0
    for b in table(bandtab):
        n=int(b['compressed_bytes']); w=int(b['widths_bytes'])
        require(int(b['file_offset'])==pos and int(b['widths_offset'])==side,'noncontiguous indexed bands')
        parcel=listing[pos:pos+n]; pos+=n
        require(sha(parcel)==index['bands'][b['band_va']],'indexed band digest')
        payload=gzip.decompress(parcel); start_side=side; count=0
        for line in io.BytesIO(payload):
            pc=int(line[1:line.index(b',')]); ns=line.count(b'["space",'); count+=1
            if pc in rows:
                r=rows[pc]; a,size,m,ops=json.loads(line)
                require(r.ops is None and (a,size,m,len(ops))==(r.pc,r.n,r.form,r.k),'W25 site/W22 instruction join')
                require(ns==sum(name in ('LOAD','STORE') and inputs[0]==RAM for name,_,inputs in ops),'typed selector count')
                r.ops=ops; r.widths=widths[side:side+ns]
            side+=ns
        nrec+=count
        require(count==int(b['instructions']) and start_side+w==side,'indexed sidecar alignment')
    require(pos==len(listing) and side==len(widths) and nrec==index['export']['instructions']==1422697 and
            all(r.ops is not None for r in rows.values()),'W22 listing coverage')

def exact_setup(w):
    if not w.tail: return False
    p,c,r=w.push,w.call,w.tail[0]
    return (c.target in SERVICES and c.form=='CALL' and c.kind=='stop' and c.reason=='call-thunk' and
            c.raw==b'\xe8'+struct.pack('<i',c.target-c.end) and c.n==5 and p.form=='PUSH' and p.kind=='native' and
            p.n==1 and len(p.raw)==1 and 0x50<=p.raw[0]<=0x57 and p.raw[0]!=0x54 and
            p.end==c.pc and c.end==r.pc and p.owner==c.owner==r.owner and r.form=='ADD' and r.n==3 and
            p.widths==b'\x08' and p.ops==[['COPY',tmp(267520),[reg(4*(p.raw[0]-0x50))]],['INT_SUB',ESP,[ESP,FOUR]],
            ['STORE',None,[RAM,ESP,tmp(267520)]]] and c.widths==b'\x08' and c.ops==[
            ['INT_SUB',ESP,[ESP,FOUR]],['STORE',None,[RAM,ESP,con(c.end)]],['CALL',None,[['ram',c.target,4]]]] and
            r.raw==b'\x83\xc4\x04' and not r.widths and r.ops==CLEAN_OPS)

# Explicitly total only over this straight integer data vocabulary. Nothing implicitly
# produces a register across a control transfer, opaque operation, conditional write or hole.
SAFE_FORMS=set('MOV MOVSX MOVZX LEA ADD SUB CMP TEST INC DEC NEG NOT AND OR XOR IMUL SHL SHR SAR PUSH POP CDQ CWDE NOP'.split())
SAFE_FORMS.update('SET'+s for s in 'O NO C NC Z NZ BE A S NS P NP L GE LE G'.split())
BIN=set('INT_ADD INT_SUB INT_MULT INT_AND INT_OR INT_XOR INT_LEFT INT_RIGHT INT_SRIGHT'.split())
CMP=set('INT_CARRY INT_SCARRY INT_SBORROW INT_EQUAL INT_NOTEQUAL INT_LESS INT_LESSEQUAL INT_SLESS INT_SLESSEQUAL'.split())
BOOL={'BOOL_AND','BOOL_OR','BOOL_XOR'}
UNARY={'COPY','INT_2COMP','INT_NEGATE','POPCOUNT','INT_ZEXT','INT_SEXT','BOOL_NEGATE'}
SHIFTS={'SHL','SHR','SAR'}

class Deny(Exception): pass

def demand(ok, why):
    if not ok: raise Deny(why)

def overlap(a,n,b,m): return a<b+m and b<a+n

def shape(op,out,ins):
    if op=='LOAD':
        return len(ins)==2 and ins[0]==RAM and ins[1][2]==4 and out is not None
    if op=='STORE':
        return len(ins)==3 and ins[0]==RAM and ins[1][2]==4 and out is None
    if out is None: return False
    w=out[2]
    if op in BIN:
        return len(ins)==2 and ins[0][2]==w and (op in {'INT_LEFT','INT_RIGHT','INT_SRIGHT'} or ins[1][2]==w)
    if op in CMP:
        return len(ins)==2 and w==1 and ins[0][2]==ins[1][2]
    if op in BOOL:
        return len(ins)==2 and w==ins[0][2]==ins[1][2]==1
    if op in UNARY:
        return (len(ins)==1 and ((op in ('INT_ZEXT','INT_SEXT') and ins[0][2]<w) or op=='POPCOUNT' or
                (op in ('COPY','INT_2COMP','INT_NEGATE') and ins[0][2]==w) or (op=='BOOL_NEGATE' and ins[0][2]==w==1)))
    if op=='SUBPIECE':
        return len(ins)==2 and ins[1][0]=='const' and ins[1][1]+w<=ins[0][2]
    return False

def ordered(row, defs, flags):
    demand(row.kind=='native' and not row.reason and not row.target,'boundary:'+row.kind)
    demand(row.k==len(row.ops) and row.n==len(row.raw) and 0<row.n<=15,'row-framing')
    demand(row.form in SAFE_FORMS,'unsupported-form:'+row.form)
    if not row.ops:
        demand(row.form=='NOP' and row.raw==b'\x90' and not row.widths,'empty-operations'); return
    temps=set(); prior=flags.copy(); si=0
    for op,dst,ins in row.ops:
        demand(shape(op,dst,ins),'unsupported-op:'+op)
        if op in ('LOAD','STORE'):
            # Width sidecar describes the address-space selector, not the data width.
            demand(si<len(row.widths) and row.widths[si] in (4,8),'selector-width'); si+=1
            inputs=ins[1:]
        else: inputs=ins
        for is_output,nodes in ((False,inputs),(True,[] if dst is None else [dst])):
            for space,off,n in nodes:
                demand(type(off) is int and off>=0 and n in (1,2,4,8),'operand-shape')
                if space=='register':
                    if off in FLAGS and n==1:
                        if is_output: flags.add(off)
                        else: demand(off in flags,'undefined-flag-'+hex(off))
                    else:
                        demand(off<32 and n<=4 and off//4==(off+n-1)//4,'unsupported-register')
                        base=(off//4)*4
                        if base in VOL:
                            if not is_output: demand(base in defs,'undefined-'+('EAX','ECX','EDX')[base//4])
                            elif off==base and n==4: defs.setdefault(base,row.pc)
                elif space=='unique':
                    if is_output:
                        temps.difference_update([t for t in temps if overlap(*t,off,n)])
                        temps.add((off,n))
                    else: demand((off,n) in temps,'unproved-temporary')
                elif space=='ram': demand(off+n<=1<<32,'absolute-memory-span')
                else: demand(not is_output and space=='const','unsupported-space')
    demand(si==len(row.widths),'unmatched-selector')
    # Pinned generator invalidation supersedes a literal flag write in the exported
    # operations. Do not infer AF from derived native arithmetic or prior flag values.
    if row.form in ('AND','OR','XOR','TEST'): flags.discard(516)
    elif row.form=='IMUL': flags.difference_update(SFZP|{516})
    elif row.form in SHIFTS:
        flags.difference_update({512,516,523}|(SFZP-prior))

def literal_footprint(r):
    """Independent byte-level register, memory and status footprint; ModRM/SIB is
    parsed as encoded fields only. No effective address or data result is computed.
    Refuse any positive tail lacking this second, smaller byte vocabulary.
    """
    b=r.raw; demand(b and len(b)==r.n,'raw-length')
    op=b[0]; mem=[]; reads=set(); writes=set(); flagin=set(); flagout=set()
    def g(i,width=4):
        # AL..BL or AH..BH if byte operand; elsewhere dword GPR numbers.
        start=(i%4)*4+(i//4) if width==1 else i*4
        return set(range(start,start+width))
    def require_form(name): demand(r.form==name,'raw-form')
    arith=FLAGS-{516}  # Actual W22 p-code flags (AF has no literal output).
    if op==0x90 and len(b)==1: require_form('NOP')
    elif b==b'\x83\xc4\x04':
        require_form('ADD'); reads|=g(4); writes|=g(4); flagout|=arith
    elif 0x50<=op<=0x5f and len(b)==1:
        i=op&7; demand(i!=4,'stack-register-special-case'); reads|=g(4); writes|=g(4)
        if op<0x58: require_form('PUSH'); reads|=g(i); mem.append(('write',4))
        else: require_form('POP'); writes|=g(i); mem.append(('read',4))
    elif 0xb0<=op<=0xbf:
        require_form('MOV'); width=1 if op<0xb8 else 4
        demand(len(b)==1+width,'immediate-length'); writes|=g(op&7,width)
    else:
        demand(op in (0x8b,0x8a,0x89,0x88,0x8d,0x03,0x2b,0xc1) and len(b)>=2,'raw-vocabulary')
        mod,rr,rm=b[1]>>6,(b[1]>>3)&7,b[1]&7; cursor=2; addr=set()
        if mod!=3:
            base=rm
            if rm==4:
                demand(cursor<len(b),'short-sib'); sib=b[cursor]; cursor+=1
                idx=(sib>>3)&7; base=sib&7
                if idx!=4: addr|=g(idx)
            if mod or base!=5: addr|=g(base)
            cursor+=(4 if mod==2 or (not mod and base==5) else 1 if mod==1 else 0)
        demand(len(b)==cursor+(op==0xc1),'modrm-length')
        reads|=addr; width=1 if op in (0x88,0x8a) else 4
        if op in (0x8b,0x8a):
            require_form('MOV'); writes|=g(rr,width)
            if mod==3: reads|=g(rm,width)
            else: mem.append(('read',width))
        elif op in (0x89,0x88):
            require_form('MOV'); reads|=g(rr,width)
            if mod==3: writes|=g(rm,width)
            else: mem.append(('write',width))
        elif op==0x8d:
            require_form('LEA'); demand(mod!=3,'register-lea'); writes|=g(rr)
        elif op in (0x03,0x2b):
            require_form('ADD' if op==3 else 'SUB'); reads|=g(rr); writes|=g(rr); flagout|=arith
            if mod==3: reads|=g(rm)
            else: mem.append(('read',4))
        else:
            require_form('SHL'); demand(mod==3 and rr==4,'shift-form')
            reads|=g(rm); writes|=g(rm); flagin|=arith; flagout|=arith
    rd=set(); wr=set(); fi=set(); fo=set(); typedmem=[]; selectors=[]
    for name,out,args in r.ops:
        for idx,node in enumerate([*args,out]):
            if not node: continue
            is_out=idx==len(args); space,off,n=node
            if space=='register' and off<32:
                bits=set(range(off,off+n))
                if is_out: wr|=bits
                else: rd|=bits-wr
            elif space=='register':
                if is_out: fo.add(off)
                elif off not in fo: fi.add(off)
            elif space=='ram': typedmem.append(('write' if is_out else 'read',n))
        if name in ('LOAD','STORE'):
            typedmem.append(('read',out[2]) if name=='LOAD' else ('write',args[-1][2]))
            selectors.append(8 if r.form in ('PUSH','POP') else 4)
    demand((reads,writes,flagin,flagout,mem,bytes(selectors))==(rd,wr,fi,fo,typedmem,r.widths),'byte-typed-footprint')

def walk(w,first,start):
    # Starting at the cleanup and starting at its exact end are separate checks.
    # Neither start inherits any of the three volatile GPRs or the six status flags.
    defs={}; flags=set(); pc=start
    for i in range(first,min(len(w.tail),COUNT)):
        r=w.tail[i]
        if r.pc!=pc or r.owner!=w.call.owner: return None,(pc,'discontinuous-owner')
        if i and r.raw==b'\x83\xc4\x04': return None,(pc,'second-cdecl-adjustment')
        try: ordered(r,defs,flags)
        except Deny as e: return None,(pc,str(e))
        if all(o in defs for o in VOL):
            for j in range(first,i+1):
                try: literal_footprint(w.tail[j])
                except Deny as e: return None,(w.tail[j].pc,str(e))
            return (r.end,*(defs[o] for o in VOL)),None
        pc=r.end
    return None,(pc,'bound' if len(w.tail)>=COUNT else 'discontinuous-owner')

def proof(w):
    demand(exact_setup(w),'push-call-cleanup-shape')
    return walk(w,0,w.call.end)

def join_witness(w,target,expected):
    # Data-only certificate at the first postcleanup row. This NEVER identifies
    # an allowed incoming edge or waives a contact. Exact guard ownership, origin,
    # TEST/CMP, branch and both destinations remain separate mandatory evidence.
    return (w.ordinary and len(w.tail)>1 and target==w.call.end+3==w.tail[0].end==w.tail[1].pc and
            walk(w,1,target)[0]==expected)

def dword_only(w,end):
    # Independent conservative paired selection policy. No partial GPR contacts and
    # no incoming status-byte dependence, even where earlier instructions wrote it.
    for r in w.tail:
        if r.pc>=end: break
        local=set()
        for _,out,ins in r.ops:
            for node in ins:
                if node[0]=='register' and (node[1]<32 and node[2]!=4 or node[1] in FLAGS and node[1] not in local):
                    return False
            if out and out[0]=='register':
                off,n=out[1:]
                if off<32 and n!=4: return False
                if off in FLAGS: local.add(off)
    return True

def named_lines(ledger,legacy):
    fixed={}
    for p in NAMED|legacy.keys():
        prefix=b'\n'+hex(p).encode()+b'\t'; at=ledger.index(prefix)+1
        fixed[p]=ledger[at:ledger.index(b'\n',at)]
    return fixed

def inspect(root):
    paths={k:pinned(root/k,v) for k,v in PINS.items()}
    metadata=json.loads(paths[W25+'INDEX.json'])
    require(metadata['input_sha256']==PINS[IMAGE] and metadata['export']==W22.rstrip('/') and
            all(metadata['integrity'][p]==PINS[W25+p] for p in ('generated/sites.tsv','generated/services.tsv')),'W25 lineage')
    text=pe_text(paths[IMAGE]); owners=Owners(paths[W22+'functions.tsv'])
    regs={row['name']:(int(row['offset'],16),int(row['bytes'])) for row in table(paths[LIST+'.registers.tsv'])}
    require([regs[x] for x in ('EAX','ECX','EDX','ESP')]==[(0,4),(4,4),(8,4),(16,4)] and
            {regs[x] for x in ('CF','PF','AF','ZF','SF','OF')}=={(x,1) for x in FLAGS},'W22 volatile register identities')
    for p,(slot,_,_) in SERVICES.items(): require(text(p,6)==b'\xff\x25'+struct.pack('<I',slot),'provider bytes')
    prior={int(r['pc'],16) for w in (W18,W25) for r in table(paths[w+'approved.tsv'])}
    baseline_services={int(r['va'],16):(r['service'],r['import']) for r in table(paths[W25+'generated/services.tsv'])}
    require(len(baseline_services)==1902 and all(baseline_services[p]==SERVICES[t][1:] for p,t in LEGACY.items()),'incumbent service gates')
    prior.update(baseline_services)
    windows,rows,counts=cohort(paths[W25+'generated/sites.tsv'],text,owners,prior)
    require(counts==dict(ungranted=4380,owned=4243,immediate_cleanup=2890,adjacent_reg_push=2830), 'W25 release census')
    load_typed(paths[LIST],paths[LIST+'.widths'],paths[LIST+'.tsv'],json.loads(paths[W22+'indexed/index.json']),rows)
    yes={}; no={}
    for pc,w in windows.items():
        try: pos,neg=proof(w)
        except Deny as e: pos,neg=None,(w.call.end,str(e))
        if pos: yes[pc]=pos
        else: no[pc]=neg
    legacy={int(r['pc'],16):int(r['target'],16) for w in (W18,W25) for r in table(paths[w+'approved.tsv']) if r['service'].startswith('release_')}
    require(legacy==LEGACY,'legacy release gates changed')
    return windows,yes,no,dict(counts),named_lines(paths[W25+'generated/sites.tsv'],legacy)

def subset(b, windows, yes):
    require(b.startswith(HEADER) and b.endswith(b'\n'),'noncanonical approved schema')
    lines=b[len(HEADER):].splitlines(keepends=True); out=[]
    for line in lines:
        pc=int(line.split(b'\t',1)[0],16)
        require(pc not in NAMED and pc in yes and line==windows[pc].manifest(),f'unsupported release tuple {pc:#x}')
        require(not out or out[-1]<pc,'unsorted/duplicate release row'); out.append(pc)
    return out

def generated(directory, windows, yes, pcs, protected):
    if not pcs:
        # A canonical signed header-only proposal may attest no addition. Never
        # treat it as evidence of a delta, even if selected-site comparisons are vacuous.
        for f in ('sites.tsv','services.tsv'): pinned(directory/f,PINS[W25+'generated/'+f])
        return
    expected=protected.copy(); wanted={p:SERVICES[t][1:] for p,t in LEGACY.items()}; prior_calls=set(pcs)
    for pc in pcs:
        w=windows[pc]; c=w.call
        expected[c.pc]=c.line.replace(b'\tCALL\tstop\t',b'\tCALL\tservice\t').removesuffix(b'call-thunk')
        for r in [w.push,*w.tail]:
            if r.pc<yes[pc][0] and r.pc not in prior_calls: expected[r.pc]=r.line
        wanted[pc]=SERVICES[c.target][1:]
    with (directory/'sites.tsv').open('rb') as f: candidate_sites(f,expected)
    candidate_services((directory/'services.tsv').read_bytes(),wanted)

def candidate_sites(f,expected):
    have=set()
    require(f.readline()==SITE_HEADER,'candidate site schema')
    for line in f:
        pc=int(line.split(b'\t',1)[0],16)
        if pc in expected:
            require(pc not in have and line==expected[pc]+b'\n',f'candidate window mismatch {pc:#x}'); have.add(pc)
    require(have==expected.keys(),'candidate window coverage')

def candidate_services(raw,wanted):
    header=b'va\tservice\timport\n'; require(raw.startswith(header) and raw.endswith(b'\n'),'candidate binding schema')
    have=set()
    for line in io.BytesIO(raw[len(header):]):
        pc=int(line.split(b'\t',1)[0],16)
        require(pc not in NAMED,'named veto acquired service binding')
        if pc in wanted:
            require(pc not in have and line==('\t'.join((hex(pc),*wanted[pc]))+'\n').encode('ascii'),'candidate import tuple'); have.add(pc)
    require(have==wanted.keys(),'candidate service coverage')

def tsv(header, rows):
    return ('\t'.join(header)+'\n'+''.join('\t'.join(hex(x) if type(x) is int else x for x in row)+'\n' for row in rows)).encode('ascii')

def controls():
    """Invented metadata only. Exercise dependency/refusal boundaries, never evaluate an op."""
    fixed=0x401050; positives=[]; refusals=[]
    def record(b,form,ops=(),widths=b'',kind='native',target=0):
        return Row(0,len(b),len(ops),fixed,form,kind,target,'',b,b'',list(ops),widths)
    def window(rest,pc=0x401088):
        push=replace(record(b'\x53','PUSH',[['COPY',tmp(267520),[reg(12)]],['INT_SUB',ESP,[ESP,FOUR]],
                    ['STORE',None,[RAM,ESP,tmp(267520)]]],b'\x08'),pc=pc-1)
        target=0x694fc6; end=pc+5
        call=replace(record(b'\xe8'+struct.pack('<i',target-end),'CALL',[['INT_SUB',ESP,[ESP,FOUR]],
                     ['STORE',None,[RAM,ESP,con(end)]],['CALL',None,[['ram',target,4]]]],b'\x08','stop',target),pc=pc,reason='call-thunk')
        tail=[]
        for r in [record(b'\x83\xc4\x04','ADD',CLEAN_OPS),*rest]:
            tail.append(replace(r,pc=end)); end+=r.n
        return Window(push,call,tail)
    def imm(i):
        return record(bytes([0xb8+i,7,0,0,0]),'MOV',[['COPY',reg(4*i),[con(7)]]])
    def mov(out,inp,b):
        return record(bytes.fromhex(b),'MOV',[['COPY',out,[inp]]])
    def test(name,w,allow):
        try: yes,no=proof(w)
        except Deny as exc: yes,no=None,(w.call.pc,str(exc))
        require((yes is not None)==allow,f'control {name}: {(yes,no)}'); (positives if allow else refusals).append(name)
        return yes or no
    seeds=[imm(i) for i in range(3)]
    load=record(b'\x8b\x08','MOV',[['LOAD',tmp(64),[RAM,reg(0)]],['COPY',reg(4),[tmp(64)]]],b'\x04')
    lea=record(b'\x8d\x54\x43\x08','LEA',[
        ['INT_MULT',tmp(64),[reg(0),con(2)]],['INT_ADD',tmp(80),[reg(12),tmp(64)]],
        ['INT_ADD',tmp(96),[tmp(80),con(8)]],['COPY',reg(8),[tmp(96)]]])
    w=window([imm(0),load,lea]); got=test('dependent-load-and-sib',w,True)
    require(got==(w.tail[-1].end,*(r.pc for r in w.tail[1:])),'first defining PCs')
    require(join_witness(w,w.tail[1].pc,got),'independent post-cleanup restart'); positives.append('unseeded-join')
    require(not join_witness(w,w.tail[1].end,got),'join may not skip first post-cleanup row'); refusals.append('late-join')
    status=record(b'\x0f\x94\xc3','SETZ',[['COPY',['register',12,1],[flag(518)]]]); early=window([status,*seeds])
    require(walk(early,1,early.tail[1].pc)[1][1]=='undefined-flag-0x206','join relied on cleanup status'); refusals.append('join-needs-cleanup-flags')
    al=record(b'\xb0\x07','MOV',[['COPY',['register',0,1],[con(7,1)]]]); nop=record(b'\x90','NOP')
    test('partial-followed-by-full',window([al,*seeds]),True)
    test('exact-16-inclusive',window([nop]*12+seeds),True)
    test('definition-at-17',window([nop]*13+seeds),False)
    test('second-cdecl-adjustment',window([record(b'\x83\xc4\x04','ADD',CLEAN_OPS),*seeds]),False)
    test('partial-is-not-full',window([al,imm(1),imm(2)]),False)
    test('duplicate-full-is-not-a-new-register',window([imm(0),imm(1),imm(1)]),False)
    test('old-address',window([load,*seeds]),False)
    test('old-sib-index',window([lea,*seeds]),False)
    test('old-high-byte',window([mov(['register',12,1],['register',5,1],'88eb'),*seeds]),False)
    test('old-word',window([mov(['register',12,2],['register',8,2],'668bda'),*seeds]),False)
    test('partial-does-not-license-read',window([al,mov(['register',12,1],['register',0,1],'88c3'),*seeds]),False)
    test('old-store-address',window([record(b'\x89\x1a','MOV',[['STORE',None,[RAM,reg(8),reg(12)]]],b'\x04'),*seeds]),False)
    test('old-store-data',window([record(b'\x89\x03','MOV',[['STORE',None,[RAM,reg(12),reg(0)]]],b'\x04'),*seeds]),False)
    for name,opcode in [('XOR','INT_XOR'),('SUB','INT_SUB')]:
        test('old-self-'+name,window([record(bytes.fromhex('33c0' if name=='XOR' else '2bc0'),name,[[opcode,reg(0),[reg(0),reg(0)]]]),*seeds]),False)
    for form,kind in [('CALL','call'),('JMP','branch'),('RET','ret'),('CALL','service'),('JMP','stop')]:
        test('boundary-'+kind,window([imm(0),record(b'\x90',form,kind=kind),imm(1),imm(2)]),False)
    for op in ('BRANCH','CBRANCH','CALL','CALLIND','RETURN','CALLOTHER'):
        test('embedded-'+op,window([*seeds[:2],replace(imm(2),k=2,ops=imm(2).ops+[[op,None,[['ram',fixed,4]]]])]),False)
    test('missing-temp',window([mov(reg(0),tmp(444),'8bc3'),*seeds]),False)
    partial_tmp=record(b'\x8b\xc3','MOV',[['COPY',tmp(64),[reg(12)]],['COPY',tmp(65,1),[con(3,1)]],['COPY',reg(0),[tmp(64)]]])
    test('overlapping-temp-kill',window([partial_tmp,*seeds]),False)
    test('temp-cannot-survive-instruction',window([record(b'\x90','NOP',[['COPY',tmp(64),[con(9)]]]),mov(reg(0),tmp(64),'8bc3'),*seeds]),False)
    test('aggregate-EFLAGS',window([mov(reg(0),reg(640),'8bc3'),*seeds]),False)
    test('unrestored-AF',window([record(b'\x90','MOV',[['COPY',['register',12,1],[flag(516)]]]),*seeds]),False)
    test('unaligned-wide-output',window([mov(['register',1,4],reg(12),'8bc3'),*seeds]),False)
    test('typed-store-is-not-ignored',window([record(b'\x89\x03','MOV',[['COPY',reg(0),[reg(12)]]]),imm(1),imm(2)]),False)
    test('raw-load-base-mismatch',window([imm(0),replace(load,raw=b'\x8b\x0a'),imm(2)]),False)
    test('raw-SIB-index-mismatch',window([imm(0),imm(1),replace(lea,raw=b'\x8d\x54\x53\x08')]),False)
    test('raw-destination-mismatch',window([replace(imm(0),raw=b'\xb9\x07\0\0\0'),imm(1),imm(2)]),False)
    test('wrong-selector',window([imm(0),replace(load,widths=b'\x08'),imm(2)]),False)
    test('trailing-byte',window([imm(0),imm(1),replace(lea,raw=lea.raw+b'\x90',n=lea.n+1)]),False)
    for i,mut in enumerate((replace(w.push,raw=b'\x54'),replace(w.push,pc=w.push.pc-1),replace(w.push,widths=b'\x04'))):
        test('bad-push-'+str(i),replace(w,push=mut),False)
    for i,mut in enumerate((replace(w.call,raw=b'\xe9'+w.call.raw[1:]),replace(w.call,target=0x69501a),replace(w.call,ops=w.call.ops[:-1]),replace(w.call,kind='service'))):
        test('bad-call-'+str(i),replace(w,call=mut),False)
    for i,mut in enumerate((replace(w.tail[0],raw=b'\x83\xc4\x08'),replace(w.tail[0],ops=w.tail[0].ops[:-1]),replace(w.tail[0],pc=w.call.end+1))):
        test('bad-cdecl-'+str(i),replace(w,tail=[mut,*w.tail[1:]]),False)
    test('owner-split',replace(w,tail=[*w.tail[:-1],replace(w.tail[-1],owner=fixed+1)]),False)
    test('hole',replace(w,tail=[*w.tail[:-1],replace(w.tail[-1],pc=w.tail[-1].pc+1)]),False)
    # Validity labels only: a zero-producing literal is never calculated here.
    defs={0:1}; flags=FLAGS.copy()
    logical=record(b'\x33\xc0','XOR',[['INT_XOR',reg(0),[reg(0),reg(0)]]]); ordered(logical,defs,flags)
    require(516 not in flags and 518 in flags,'logic status invalidation'); positives.append('logical-flag-invalidation')
    mult=replace(logical,form='IMUL',ops=[['INT_MULT',reg(0),[reg(0),reg(0)]]]); ordered(mult,defs,flags)
    require(not (flags&(SFZP|{516})),'undefined IMUL flags'); positives.append('imul-flag-invalidation')
    setz=record(b'\x0f\x94\xc3','SETZ',[['COPY',['register',12,1],[flag(518)]]])
    try: ordered(setz,defs,flags)
    except Deny: refusals.append('status-after-IMUL')
    else: raise ValueError('accepted invalidated status flag')
    require(not dword_only(window([al,*seeds]),1<<32) and not dword_only(window([setz,*seeds]),1<<32) and dword_only(w,got[0]),'paired restricted vocabulary')
    pc=w.call.pc; w2=window(seeds,pc+64); yes={pc:got,w2.call.pc:proof(w2)[0]}; windows={pc:w,w2.call.pc:w2}
    body=w.manifest(); require(subset(HEADER+body+w2.manifest(),windows,yes)==[pc,w2.call.pc],'valid sorted exact subset')
    positives.append('manifest-subset'); fields=body[:-1].split(b'\t')
    require(subset(HEADER,{}, {})==[],'canonical no-additions ledger'); positives.append('signed-schema-no-additions')
    bad=[('missing-header',b''),('repeat',HEADER+body+body),('reverse',HEADER+w2.manifest()+body),('CRLF',(HEADER+body).replace(b'\n',b'\r\n')),
         ('padded-va',HEADER+body.replace(hex(pc).encode(),f'0x{pc:08x}'.encode(),1)),('truncated',HEADER+body[:-1]),('foreign-header',b'#'+HEADER+body)]
    for i in range(9):
        broken=fields.copy(); broken[i]=b'release_array' if i==5 else b'0x2'
        bad.append((f'field-{i}',HEADER+b'\t'.join(broken)+b'\n'))
    for name,raw in bad:
        try: subset(raw,windows,yes)
        except ValueError: refusals.append('manifest-'+name)
        else: raise ValueError('accepted invalid '+name)
    held=window(seeds,0x5a744b)
    try: subset(HEADER+held.manifest(),{held.call.pc:held},{held.call.pc:got})
    except ValueError: refusals.append('named-veto-even-with-local-end')
    else: raise ValueError('accepted named veto')
    # Narrow postflight: enforce the selected caller/cleanup plus protected rows and names.
    site_rows={pc:f'{pc:#x}\t5\t3\t{fixed:#x}\tCALL\tservice\t0x694fc6\t'.encode(),
               pc+5:f'{pc+5:#x}\t3\t9\t{fixed:#x}\tADD\tnative\t\t'.encode()}
    si=SITE_HEADER+b'\n'.join(site_rows.values())+b'\n'; candidate_sites(io.BytesIO(si),site_rows)
    names={pc:SERVICES[0x694fc6][1:]}; sh=b'va\tservice\timport\n'
    sl=('\t'.join([hex(pc),*names[pc]])+'\n').encode(); svc=sh+sl; candidate_services(svc,names)
    positives.append('candidate-caller-cleanup-binding')
    for label,data,checker in [
        ('site-missing',SITE_HEADER+site_rows[pc]+b'\n',lambda b:candidate_sites(io.BytesIO(b),site_rows)),
        ('site-repeat',si+site_rows[pc+5]+b'\n',lambda b:candidate_sites(io.BytesIO(b),site_rows)),
        ('site-boundary',si.replace(b'\tnative\t',b'\tstop\t'),lambda b:candidate_sites(io.BytesIO(b),site_rows)),
        ('site-target',si.replace(b'0x694fc6',b'0x69501a'),lambda b:candidate_sites(io.BytesIO(b),site_rows)),
        ('binding-header',svc.replace(b'\timport\n',b'\tname\n'),lambda b:candidate_services(b,names)),
        ('binding-repeat',svc+sl,lambda b:candidate_services(b,names)),
        ('binding-family',svc.replace(b'release_new',b'release_array'),lambda b:candidate_services(b,names)),
        ('binding-symbol',svc.replace(b'??3',b'??_V'),lambda b:candidate_services(b,names)),
        ('binding-missing',sh,lambda b:candidate_services(b,names)),
        ('binding-named',svc+sl.replace(hex(pc).encode(),b'0x62216d'),lambda b:candidate_services(b,names))]:
        try: checker(data)
        except ValueError: refusals.append(label)
        else: raise ValueError('accepted '+label)
    print(json.dumps(dict(synthetic_positive=len(positives),synthetic_refusal=len(refusals),negative_cases=refusals),sort_keys=True))

def main():
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('--root',type=Path,default=Path('.'))
    ap.add_argument('--out',type=Path); ap.add_argument('--approved',type=Path); ap.add_argument('--approved-sha'); ap.add_argument('--candidate',type=Path)
    ap.add_argument('--peer',type=Path,help='independent DropVolatile after.tsv'); ap.add_argument('--peer-sha')
    ap.add_argument('--peer-definitions',type=Path); ap.add_argument('--peer-definitions-sha')
    ap.add_argument('--controls',action='store_true'); a=ap.parse_args()
    if a.controls:
        require(not (a.out or a.approved or a.approved_sha or a.candidate or a.peer or a.peer_sha or a.peer_definitions or a.peer_definitions_sha),'synthetic controls are a separate mode')
        controls(); return
    require(bool(a.approved)==bool(a.approved_sha) and (not a.candidate or a.approved),'approved, digest and candidate pairing')
    selected=pinned(a.approved,a.approved_sha) if a.approved else None
    require(bool(a.peer)==bool(a.peer_sha) and bool(a.peer_definitions)==bool(a.peer_definitions_sha) and
            (not a.peer_definitions or a.peer),'peer inputs require exact paired digests')
    windows,yes,no,counts,protected=inspect(a.root)
    strict={p:t for p,t in yes.items() if windows[p].ordinary and dword_only(windows[p],t[0])}
    approved=subset(selected,windows,strict) if selected is not None else []
    if a.candidate: generated(a.candidate,windows,yes,approved,protected)
    def endpoints(proofs): return tsv(('pc','end_exclusive'),((p,proofs[p][0]) for p in sorted(proofs)))
    after=endpoints(yes); narrow={p:t for p,t in strict.items() if p not in NAMED}; paired=endpoints(narrow)
    joints={p:(windows[p].call.end+3,t[0]) for p,t in narrow.items() if join_witness(windows[p],windows[p].call.end+3,t)}
    require(joints.keys()==narrow.keys(),'independent restart after cleanup lost a volatile definition')
    joins=tsv(('pc','target','end_exclusive'),((p,*joints[p]) for p in sorted(joints)))
    if a.peer: require(pinned(a.peer,a.peer_sha)==paired,'peer differs on nonvetoed dword/no-incoming-flags endpoints')
    if a.peer_definitions:
        witness=tsv(('pc','end_exclusive','eax','ecx','edx','rows'),
                    ((p,*narrow[p],str(sum(r.pc<narrow[p][0] for r in windows[p].tail))) for p in sorted(narrow)))
        require(pinned(a.peer_definitions,a.peer_definitions_sha)==witness,'peer first-definition PCs or counts differ')
    if a.out:
        a.out.mkdir(exist_ok=True,parents=True)
        (a.out/'after.tsv').write_bytes(after)
        (a.out/'definitions.tsv').write_bytes(tsv(('pc','eax','ecx','edx'),((p,*yes[p][1:]) for p in sorted(yes))))
        (a.out/'refused.tsv').write_bytes(tsv(('pc','at','reason'),((p,*no[p]) for p in sorted(no))))
        (a.out/'joins.tsv').write_bytes(joins)
    print(json.dumps(dict(counts=counts,positive=len(yes),refused=len(no),after_sha=sha(after),approved=len(approved),candidate=bool(a.candidate),
                     strict_before_named=len(strict),paired=len(narrow),paired_sha=sha(paired),peer_checked=bool(a.peer),
                     peer_definitions_checked=bool(a.peer_definitions),joins=len(joints),joins_sha=sha(joins),
                     reasons=collections.Counter(x[1] for x in no.values())),sort_keys=True))

if __name__=='__main__':
    try: main()
    except (ValueError,OSError,KeyError,IndexError,struct.error) as exc:
        sys.exit('REFUSED: '+str(exc))
