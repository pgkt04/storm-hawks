"""Static closed-interval evidence only. No decoding, operation evaluation or dispatch."""
import argparse
from array import array
from bisect import bisect_left
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass, field
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys


REPO = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
SELF = Path(__file__).resolve().parent
W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
W6 = 'runs/sho-init-913311e/export/indexed/'
W17 = 'runs/sho-shutdown-913311e/export/'
W20 = 'runs/sho-window-contracts-913311e/'
W2 = 'runs/sho-wave2-913311e/derived/coverage/'
IMG = 'Storm Hawks Sky Race/dev/game/sho.exe'
IR = 'sho.text.jsonl.gz'
PINS = {
    W1+'members.tsv': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    W1+'protocols.tsv': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
    W1+'slots.tsv': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
    W1+'types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    W6+'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    W6+IR: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W6+IR+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    W6+IR+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W17+'indexed/index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    W17+'functions.tsv': '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    W20+'generated/sites.tsv': '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7',
    W20+'INDEX.json': '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e',
    W2+'funclets.tsv': '9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6',
    W2+'eh_stubs.tsv': '1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8',
    W2+'seeds.tsv': '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17',
    W2+'intervals.tsv': '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9',
    'tools/offline/checkpoints.tsv': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
    IMG: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
}

def require(ok, why):
    if not ok:
        raise ValueError(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def tab(data):
    return csv.DictReader(io.StringIO(data.decode('utf-8'), newline=''), delimiter='\t')


@dataclass(slots=True)
class Image:
    data: bytes
    text: int
    limit: int
    offset: int
    seh: set
    scopes: dict = field(default_factory=dict)
    regions: tuple = ()

    def mapped(self,va,n):
        found=[o+va-v for v,sz,o in self.regions if v<=va and va+n<=v+sz]
        require(len(found)==1,'VA without unique original mapped bytes'); return found[0]

    def raw(self, lo, hi):
        require(self.text <= lo <= hi <= self.limit, 'unmapped .text span')
        p = self.offset + lo - self.text
        return self.data[p:p+hi-lo]


def image(data):
    u16 = lambda p: struct.unpack_from('<H', data, p)[0]
    u32 = lambda p: struct.unpack_from('<I', data, p)[0]
    require(data[:2] == b'MZ', 'DOS signature')
    pe = u32(60)
    require(data[pe:pe+4] == b'PE\0\0' and u16(pe+4) == 0x14c, 'PE signature/machine')
    opt = pe+24
    require(u16(opt) == 0x10b and u32(opt+92) >= 11, 'PE32 headers')
    base = u32(opt+28)
    secs = opt+u16(pe+20)
    regions = []; descriptors = []; code = None
    for i in range(u16(pe+6)):
        h = secs+40*i
        name, virtual, rva, size, offset = struct.unpack_from('<8sIIII', data, h)
        require(offset+size <= len(data), 'PE section raw span')
        regions.append((base+rva, min(size,virtual), offset))
        if name.rstrip(b'\0') in (b'.rdata',b'.data'):
            descriptors.append(regions[-1])
        if name.rstrip(b'\0') == b'.text':
            require(code is None and 0 < virtual <= size and u32(h+36) & 0x20000000, '.text extent')
            code = base+rva, base+rva+virtual, offset
    require(code is not None, 'missing .text')
    def mapped(va, n):
        matches = [at+va-start for start, size, at in regions if start <= va and va+n <= start+size]
        require(len(matches) == 1, 'ambiguous PE metadata span')
        return matches[0]
    seh = set()
    config_rva, size = struct.unpack_from('<II',data,opt+96+10*8)
    if config_rva:
        require(size>=4,'load-config directory without size field')
        h=mapped(base+config_rva,4); declared=u32(h)
        # This PE has a 64-byte directory entry and a mapped 72-byte structure.
        # Bound both independently; using only the directory length drops all handlers.
        require(declared>=72,'load-config without a complete SafeSEH declaration')
        h=mapped(base+config_rva,declared); table,count=struct.unpack_from('<II',data,h+64)
        require(count and table,'missing SafeSEH table'); p=mapped(table,4*count)
        seh.update(base+u32(p+4*i) for i in range(count))
        require(len(seh)==count and all(code[0]<=a<code[1] for a in seh),'invalid SafeSEH entries')
    # EH4 scope-table records are negative cookie offsets/zero XOR offsets and
    # a top-level (-2) entry; nested records can name only earlier levels.
    # Scan data-section descriptor words, never code for new instructions.
    scopes={}; lo,hi,_=code
    for va,n,off in descriptors:
        for q in range(off,off+n-27,4):
            gs,gx,eh,ex,level,flt,handler=struct.unpack_from('<iiiiiII',data,q)
            if not ((gs==-2 or gs<0 and gs%4==0) and gx==0 and eh<0 and eh%4==0 and ex==0 and
                    level==-2 and (flt<=1 or lo<=flt<hi) and lo<=handler<hi): continue
            p=q+16; depth=0; dest=set()
            while p+12<=off+n:
                level,flt,handler=struct.unpack_from('<iII',data,p)
                if (level!=-2 and not 0<=level<depth) or (flt>1 and not lo<=flt<hi) or not lo<=handler<hi: break
                dest.add(handler)
                if lo<=flt<hi: dest.add(flt)
                p+=12; depth+=1
            scopes[va+q-off]=dest
    return Image(data,*code,seh,scopes,tuple(regions))


@dataclass(slots=True)
class Site:
    va: int
    n: int
    m: str
    k: str
    t: int | None = None
    why: str = ''
    flow: tuple = ()


@dataclass
class Facts:
    pe: Image
    w1: dict
    roots: set
    occupied: bytearray
    entries: set
    thunks: set
    eh: set
    eh_words: set
    policy: set
    other_roots: set
    sites: dict = field(default_factory=dict)
    all_starts: array = field(default_factory=lambda: array('I'))
    prev: dict = field(default_factory=dict)
    literal_refs: dict = field(default_factory=dict)
    flow_refs: dict = field(default_factory=dict)
    checked_entries: set = field(default_factory=set)
    stats: dict = field(default_factory=dict)
    excluded_ranges: bytearray = field(default_factory=bytearray)
    aliases: dict = field(default_factory=lambda: defaultdict(set))
    resumes: dict = field(default_factory=dict)


def build_tables(inp):
    pe = image(inp[IMG]); w1 = defaultdict(set); other = set(); roles = defaultdict(set)
    for row in tab(inp[W1+'members.tsv']):
        for role in ('getter','setter'):
            if row[role+'_va']:
                t = int(row[role+'_va'],16); roles[role].add(t)
                w1[t].add((role,int(row[role+'_literal_va'],16),int(row['writer_va'],16)))
        if row['method_va']:
            other.add(int(row['method_va'],16))
    for row in tab(inp[W1+'protocols.tsv']):
        t = int(row['target_va'],16); roles['protocol'].add(t)
        w1[t].add(('protocol',int(row['cell_va'],16),int(row['type_va'],16)))
    for row in tab(inp[W1+'slots.tsv']):
        if row['target_va']:
            other.add(int(row['target_va'],16))
    entries=set(); thunks=set(); occupied=bytearray(pe.limit-pe.text); spans=0
    for row in tab(inp[W17+'functions.tsv']):
        a=int(row['entry_va'],16); require(a not in entries,'duplicate W17 entry'); entries.add(a)
        if row['thunk']=='1': thunks.add(a)
        total=0
        for interval in row['inclusive_ranges'].split(';'):
            lo,hi=(int(x,16) for x in interval.split('-')); require(pe.text<=lo<=hi<pe.limit,'W17 range')
            size=hi-lo+1; occupied[lo-pe.text:hi-pe.text+1]=b'\x01'*size; total+=size; spans+=1
        require(total==int(row['body_byte_count']), 'invalid W17 ranges')
    scope_targets=set().union(*pe.scopes.values()); eh=set(pe.seh)|scope_targets; eh_words=eh|pe.scopes.keys(); policy=set()
    for row in tab(inp[W2+'funclets.tsv']):
        eh.add(int(row['va'],16)); eh_words.add(int(row['va'],16))
    for row in tab(inp[W2+'eh_stubs.tsv']):
        s,info=int(row['stub'],16),int(row['funcinfo'],16)
        eh.add(s); eh_words.update((s,info))
        eh.update(int(x,16) for x in re.findall(r'0x[0-9a-fA-F]+',row['parent_entries']))
    for row in tab(inp[W2+'seeds.tsv']):
        other.add(int(row['va'],16))
        if row['redirect']:
            other.add(int(row['redirect'],16))
    for row in tab(inp['tools/offline/checkpoints.tsv']):
        if row['image']=='sho':
            policy.add(int(row['primary_va'],16))
            policy.update(int(x,16) for x in row['additional_evidence_vas'].split() if x!='-')
    facts=Facts(pe,dict(w1),set(),occupied,entries,thunks,eh,eh_words,policy,other|w1.keys())
    historical=bytearray(pe.limit-pe.text)
    for row in tab(inp[W2+'intervals.tsv']):
        label=row['label']
        if label in {'eh_stub','w0_unwind','w0_catch','w0_eh_name_only','cont_unwind','w0_thunk','jump_table','index_table','npad','pad_cc','pad_cc_inner'}:
            a,b=int(row['lo'],16),int(row['hi_exclusive'],16); require(pe.text<=a<b<=pe.limit,'historical extent range')
            historical[a-pe.text:b-pe.text]=b'\x01'*(b-a)
    facts.excluded_ranges=historical
    facts.stats.update(w17_entries=len(entries),w17_spans=spans,w17_thunks=len(thunks),safe_seh=len(pe.seh),eh4_tables=len(pe.scopes),eh4_handler_filter_targets=len(scope_targets),inline_scope_addresses={hex(k):[hex(v) for v in sorted(vs)] for k,vs in sorted(pe.scopes.items())},eh_addresses=len(eh),eh_words=len(eh_words),exception_thunk_table_pad_exclusion_bytes=sum(historical),policy_addresses=len(policy),w1_all_targets=len(w1))
    return facts,roles


FLOW = {'BRANCH','CBRANCH','CALL','RETURN','BRANCHIND','CALLIND','CALLOTHER','UNIMPLEMENTED'}
DIRECT = {'BRANCH','CBRANCH','CALL'}

def mark(table,target,source):
    # Traversed in address order. Extremes suffice to test for exterior sources.
    old=table.get(target)
    table[target]=(source,source) if old is None else (min(source,old[0]),max(source,old[1]))


def build_ledger(inp,f):
    lo,hi=f.pe.text,f.pe.limit; mask=bytearray(hi-lo); prev=None; tracked={}
    member_wit=defaultdict(set); verified_witnesses=set(); checkpoint_markers=set(f.policy)
    for root,records in f.w1.items():
        for role,witness,owner in records:
            if role=='protocol':
                off=f.pe.mapped(witness,4)
                if f.pe.data[off:off+4]==root.to_bytes(4,'little'): f.aliases[root].add(off)
            else: member_wit[witness].add((root,owner))
    def ledger():
        it=io.BytesIO(inp[W20+'generated/sites.tsv']); require(next(it).rstrip(b'\r\n')==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','W20 schema')
        return it
    count=0
    for line in ledger():
        a,n,ops,owner,m,k,t,why=line.rstrip(b'\r\n').split(b'\t')
        va,size=int(a,16),int(n); require(lo<=va and va+size<=hi and 1<=size<=15 and (prev is None or prev.va+prev.n<=va),'W20 tile ordering')
        row=Site(va,size,m.decode(),k.decode(),int(t,16) if t else None,why.decode()); f.all_starts.append(va)
        if owner:
            ledger_owner=int(owner,16)
            if ledger_owner==va and va in f.entries: f.checked_entries.add(va)
            if va in checkpoint_markers:
                f.policy.add(ledger_owner)
                if row.t is not None: f.policy.add(row.t)
            if va in member_wit and m==b'MOV' and size>=5:
                for root,writer in member_wit[va]:
                    if writer==ledger_owner and f.pe.raw(va+size-4,va+size)==root.to_bytes(4,'little'):
                        f.aliases[root].add(f.pe.offset+va+size-4-lo)
                        verified_witnesses.add((va,root))
        else:
            f.sites[va]=row; mask[va-lo:va-lo+size]=b'\x01'*size
            if va in f.w1:
                f.roots.add(va)
                if prev:
                    f.prev[va]=prev; tracked[prev.va]=prev
        if row.why.startswith('offline:'): f.policy.add(va)
        prev=row; count+=1
    require(f.checked_entries==f.entries,'W17/W20 existing entry mismatch')
    stored=tracked|f.sites
    report=json.loads(inp[W6+'index.json']); offset=width_offset=rows=0
    widthdata=inp[W6+IR+'.widths']; require(not set(widthdata).difference((4,8)), 'selector width inventory')
    other=iter(ledger()); indirect=Counter(); ops_total=0; decoded=0; raw_direct=0
    for band in tab(inp[W6+IR+'.tsv']):
        band_va=int(band['band_va'],16); nb=int(band['compressed_bytes']); nw=int(band['widths_bytes'])
        require(int(band['file_offset'])==offset and int(band['widths_offset'])==width_offset,'band offsets')
        packed=inp[W6+IR][offset:offset+nb]; require(digest(packed)==report['bands'][f'0x{band_va:08x}'],'IR band pin')
        unpacked=gzip.decompress(packed); require(unpacked.count(b'["space",')==nw,'typed selector inventory')
        band_n=band_bytes=band_ops=0
        for raw in io.BytesIO(unpacked):
            pc,n,m,ops=json.loads(raw)
            a,sz,opcnt,owner,mn,k,t,_why=next(other).rstrip(b'\r\n').split(b'\t')
            require((int(a,16),int(sz),mn.decode(),int(opcnt))==(pc,n,m,len(ops)) and pc & ~65535 == band_va,'W6/W20 site disagreement')
            selected=stored.get(pc); controls=[] if selected else None
            if t:
                val=int(t,16)
                if lo<=val<hi and not f.occupied[val-lo]: mark(f.flow_refs,val,pc)
            if m in ('CALL','JMP') or m in JCC:
                val=relative_target(f.pe.raw(pc,pc+n),m,pc)
                if val is not None:
                    raw_direct+=1
                    if lo<=val<hi and not f.occupied[val-lo]: mark(f.flow_refs,val,pc)
            for op,out,args in ops:
                if op in FLOW:
                    if op=='BRANCHIND': indirect[(k.decode(),_why.decode())]+=1
                    arg=args[0] if args else None
                    if selected: controls.append((op,tuple(arg) if arg else ()))
                    if op in DIRECT and arg and arg[0]=='ram' and lo<=arg[1]<hi and not f.occupied[arg[1]-lo]:
                        mark(f.flow_refs,arg[1],pc)
                # A value-shaped typed reference need not be a genuine pointer.
                # Still veto it, even when emitted by a site naming itself. Keep
                # only corroborated W1 literal fields, direct edges, and CALL's
                # own listed resume field separate for the exterior checks.
                if out and out[0] in ('ram','const') and lo<=out[1]<hi and not f.occupied[out[1]-lo]:
                    mark(f.literal_refs,out[1],pc)
                for i,arg in enumerate(args):
                    if arg[0] not in ('ram','const') or not lo<=arg[1]<hi or f.occupied[arg[1]-lo]: continue
                    if op in DIRECT and i==0 and arg[0]=='ram': continue
                    if op=='COPY' and i==0 and arg[0]=='const' and arg[2]==4 and (pc,arg[1]) in verified_witnesses: continue
                    if op=='STORE' and i==2 and arg==['const',pc+n,4] and m=='CALL' and k==b'stop' and _why==b'call-unowned-resume':
                        mark(f.resumes,arg[1],pc); continue
                    mark(f.literal_refs,arg[1],pc)
            if selected: selected.flow=tuple(controls)
            band_n+=1; band_bytes+=n; band_ops+=len(ops)
        require((band_n,band_bytes,band_ops)==tuple(int(band[k]) for k in ('instructions','decoded_bytes','ops')),'W6 band counts')
        rows+=band_n; decoded+=band_bytes; ops_total+=band_ops; offset+=nb; width_offset+=nw
    require(next(other,None) is None and offset==len(inp[W6+IR]) and width_offset==len(widthdata) and rows==count,'IR/ledger inventory')
    require(all(k=='stop' for k,_ in indirect),'baseline enables an indirect jump')
    f.stats.update(listed_sites=rows,listed_bytes=decoded,typed_ops_count=ops_total,selector_widths=width_offset,unowned_sites=len(f.sites),unowned_bytes=sum(mask),w1_unowned_roots=len(f.roots),excluded_policy_addresses=len(f.policy),all_indirect_jumps={k+':'+r:n for (k,r),n in indirect.items()},raw_near_transfer_fields=raw_direct,w1_declared_pointer_fields=sum(len(f.aliases[x]) for x in f.roots))


class Hold(Exception):
    def __init__(self, reason, at): self.reason,self.at=reason,at

def keep(ok,reason,at):
    if not ok: raise Hold(reason,at)


JCC = ('JO','JNO','JC','JNC','JZ','JNZ','JBE','JA','JS','JNS','JP','JNP','JL','JGE','JLE','JG')

def relative_target(raw,m,src):
    # Compare only the already-listed form/size/target. Never scan for a new instruction.
    n=len(raw)
    if m=='CALL' and n==5: pre=b'\xe8'
    elif m=='JMP' and n in (2,5): pre=b'\xeb' if n==2 else b'\xe9'
    elif m in JCC and n in (2,6):
        c=JCC.index(m); pre=bytes((0x70+c,)) if n==2 else bytes((0x0f,0x80+c))
    else: return None
    if raw.startswith(pre): return src+n+int.from_bytes(raw[len(pre):],'little',signed=True)
    return None


def relative_bytes(raw,m,src,t):
    return t is not None and relative_target(raw,m,src)==t


def typed_direct(s,tag):
    return s.flow==((tag,('ram',s.t,4)),)


def ordinary_return(s,b):
    return (s.m=='RET' and s.k=='ret' and not s.why and s.t is None and
            (b==b'\xc3' or (len(b)==3 and b.startswith(b'\xc2'))) and
            s.flow==(('RETURN',('register',644,4)),))


def former_fence(f,start):
    prev=f.prev.get(start); keep(prev is not None and start%16==0,'entry-fence',start)
    end=prev.va+prev.n; keep(0<=start-end<=15 and f.pe.raw(end,start)==b'\xcc'*(start-end),'entry-padding',start)
    b=f.pe.raw(prev.va,end)
    terminal=ordinary_return(prev,b) or (prev.m=='JMP' and typed_direct(prev,'BRANCH') and relative_bytes(b,prev.m,prev.va,prev.t))
    keep(terminal,'previous-not-return-or-direct-jump',prev.va)
    if prev.m=='JMP':
        keep(prev.t in f.checked_entries and prev.t not in f.thunks and prev.t not in f.eh and prev.t not in f.policy,'previous-jump-neighbor-not-ordinary',prev.va)


def next_fence(f,end):
    if end==f.pe.limit: return
    j=bisect_left(f.all_starts,end)
    keep(j<len(f.all_starts),'missing-next-listed-boundary',end)
    after=f.all_starts[j]; gap=after-end
    keep(0<=gap<=15 and f.pe.raw(end,after)==b'\xcc'*gap,'exit-padding',end)
    keep(after%16==0 or after in f.entries or after in f.roots,'next-boundary-not-corroborated',after)
    if not gap:
        keep(after in f.entries or after in f.roots,'unseparated-next-orphan',after)


def edges(f,s):
    pc=s.va; resume=pc+s.n; raw=f.pe.raw(pc,resume)
    for byte in raw:
        if byte in (0x64,0x65): raise Hold('thread-or-handler-segment-prefix',pc)
        if byte not in (0xf0,0xf2,0xf3,0x2e,0x36,0x3e,0x26,0x66,0x67): break
    if any(op=='BRANCHIND' for op,_ in s.flow): raise Hold('indirect-jump',pc)
    if any(op=='CALLIND' for op,_ in s.flow): raise Hold('indirect-call',pc)
    if ordinary_return(s,raw): return (),True
    if s.m=='CALL':
        keep(s.k=='stop' and s.why=='call-unowned-resume','held-call-boundary',pc)
        keep(typed_direct(s,'CALL') and relative_bytes(raw,'CALL',pc,s.t),'direct-call-byte-ir-mismatch',pc)
        keep(s.t in f.checked_entries and s.t not in f.thunks and s.t not in f.eh and s.t not in f.policy,'excluded-call-destination',s.t)
        return (resume,),False
    if s.m=='JMP' or s.m in JCC:
        keep(s.k=='branch' and not s.why and typed_direct(s,'BRANCH' if s.m=='JMP' else 'CBRANCH') and relative_bytes(raw,s.m,pc,s.t),'unclosed-or-unverified-branch',pc)
        keep(s.t>pc,'backward-or-self-transfer',pc)
        return ((s.t,) if s.m=='JMP' else (s.t,resume)),False
    keep(s.k=='native' and not s.flow and not s.why and s.t is None,'unqualified-site-form',pc)
    return (resume,),False


def geometry(f,start):
    former_fence(f,start)
    pending=[start]; reached={}; returns=set()
    while pending:
        pc=pending.pop()
        if pc in reached: continue
        keep(pc>=start,'leaves-before-entry',pc)
        keep(pc==start or pc not in f.other_roots,'other-root',pc)
        s=f.sites.get(pc); keep(s is not None,'unlisted-or-owned-successor',pc)
        keep(not any(f.occupied[pc-f.pe.text:pc-f.pe.text+s.n]),'w17-owned-byte',pc)
        keep(not any(f.excluded_ranges[pc-f.pe.text:pc-f.pe.text+s.n]),'exception-thunk-table-or-padding-range',pc)
        keep(not (s.va in f.eh or s.va in f.thunks or s.va in f.policy),'excluded-site',pc)
        nexts,ret=edges(f,s); reached[pc]=s.n
        if ret: returns.add(pc)
        for to in nexts:
            if to not in reached: pending.append(to)
    keep(bool(returns),'no-proven-return',start)
    end=start
    for pc,n in sorted(reached.items()):
        keep(pc==end,'noncontiguous-reachable-tile',end); end+=n
    next_fence(f,end)
    root_in=f.flow_refs.get(start); keep(not root_in or start<=root_in[0]<=root_in[1]<end,'external-transfer-to-entry',start)
    before=f.prev[start].va+f.prev[start].n
    after=f.all_starts[bisect_left(f.all_starts,end)] if end<f.pe.limit else end
    for side in (range(before,start),range(end,after)):
        for pc in side:
            keep(not f.occupied[pc-f.pe.text] and pc not in f.eh and pc not in f.policy,'occupied-or-excluded-padding',pc)
            keep(pc not in f.flow_refs and pc not in f.literal_refs and pc not in f.resumes,'referenced-fence-padding',pc)
    for pc in range(start,end):
        keep(pc not in f.eh and pc not in f.policy and pc not in f.thunks,'excluded-byte',pc)
        keep(pc not in f.literal_refs,'uncorroborated-typed-literal',pc)
        if pc>start:
            keep(pc not in f.other_roots,'other-root',pc)
            for table,reason in ((f.flow_refs,'external-transfer-to-interior'),(f.resumes,'exterior-resume-reference')):
                span=table.get(pc)
                keep(not span or start<=span[0]<=span[1]<end,reason,pc)
    data=f.pe.raw(start,end)
    for q in range(len(data)-3):
        keep(struct.unpack_from('<I',data,q)[0] not in f.eh_words,'handler-or-funcinfo-reference',start+q)
    return end,len(reached)


def pe_words(data,candidates,aliases,fences):
    interior={a:root for root,end in candidates.items() for a in range(root+1,end)}
    found={}; extra={}; pads={}; memory=memoryview(data)
    # Exact all-offset scan, includes headers, all sections, padding, overlay and intra-body literals.
    for phase in range(min(4,len(data))):
        tail=phase+(len(data)-phase)//4*4
        for i,(word,) in enumerate(struct.iter_unpack('<I',memory[phase:tail])):
            if word in fences:
                at=phase+4*i
                for root in fences[word]:
                    if root not in pads or at<pads[root][1]: pads[root]=(word,at)
            if word in candidates and phase+4*i not in aliases.get(word,()):
                at=phase+4*i
                if word not in extra or at<extra[word]: extra[word]=at
            root=interior.get(word)
            if root is not None:
                at=phase+4*i
                if root not in found or at<found[root][1]: found[root]=(word,at)
    return found,extra,pads


def derive(repo):
    inp={}
    for name,expected in PINS.items():
        data=(repo/name).read_bytes(); require(digest(data)==expected,'pin mismatch: '+name); inp[name]=data
    idx=json.loads(inp[W20+'INDEX.json']); require(idx['integrity']['generated/sites.tsv']==PINS[W20+'generated/sites.tsv'] and idx['input_sha256']==PINS[IMG],'W20 seals')
    f,roles=build_tables(inp); build_ledger(inp,f)
    f.stats['w1_unowned_distinct']={k:len(v & f.roots) for k,v in roles.items()}
    f.stats['members_union']=len((roles['getter']|roles['setter']) & f.roots)
    candidates={}; counts={}; held={}
    for start in sorted(f.roots):
        try: candidates[start],counts[start]=geometry(f,start)
        except Hold as e: held[start]=(e.reason,hex(e.at) if e.at is not None else '-')
    fences=defaultdict(set)
    for root,end in candidates.items():
        prev=f.prev[root]; after=f.all_starts[bisect_left(f.all_starts,end)] if end<f.pe.limit else end
        for side in (range(prev.va+prev.n,root),range(end,after)):
            for byte in side: fences[byte].add(root)
    inner,aliases,pads=pe_words(f.pe.data,candidates,f.aliases,fences)
    for a,(b,off) in inner.items():
        del candidates[a]; held[a]=('raw-pe-literal-to-interior',f'{hex(b)}@file+{hex(off)}')
    for a,off in aliases.items():
        if a in candidates:
            del candidates[a]; held[a]=('unexpected-raw-entry-alias',f'file+{hex(off)}')
    for a,(word,off) in pads.items():
        if a in candidates:
            del candidates[a]; held[a]=('raw-pe-literal-to-fence',f'{hex(word)}@file+{hex(off)}')
    for a in tuple(candidates):
        if not f.aliases.get(a): del candidates[a]; held[a]=('no-corroborated-raw-w1-field',hex(a))
    f.stats.update(raw_interior_hold_count=len(inner),raw_root_alias_hold_count=len(aliases),raw_fence_hold_count=len(pads),overlap_raw_hold_count=len(inner.keys() & aliases.keys()))
    prev_end=0; site_kinds=Counter(); tiled=hashlib.sha256()
    for start,end in sorted(candidates.items()):
        require(prev_end<=start<end,'proposed extent overlap'); prev_end=end
        pc=start
        while pc<end:
            s=f.sites[pc]; site_kinds[s.k if s.k!='stop' else s.why]+=1
            tiled.update(struct.pack('<II',pc,s.n)); tiled.update(f.pe.raw(pc,pc+s.n)); pc+=s.n
    f.stats.update(qualified_tile_kind=dict(site_kinds),qualified_address_width_bytes_sha256=tiled.hexdigest())
    f.stats.update(qualified=len(candidates),qualified_bytes=sum(e-a for a,e in candidates.items()),qualified_sites=sum(counts[a] for a in candidates),held=len(held),first_hold_reasons=dict(sorted(Counter(x[0] for x in held.values()).items())),pe_bytes_scanned=len(f.pe.data),pe_dword_windows=len(f.pe.data)-3,authorization='none')
    return f,candidates,held


PROPOSED='entry\tend_exclusive\trole\twitness\towner'
HEX=re.compile(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})\Z')

def proposal(data,ext,w1,expected=None):
    if expected is not None: require(digest(data)==expected,'proposed hash mismatch')
    require(data.endswith(b'\n') and b'\r' not in data,'noncanonical proposed line endings')
    rows=data[:-1].decode('ascii').split('\n'); require(rows[0]==PROPOSED,'proposed header')
    last=0; count=0
    for i,line in enumerate(rows[1:],2):
        fields=line.split('\t'); require(len(fields)==5,'proposed columns')
        a,z,role,w,o=fields
        require(all(HEX.fullmatch(x) for x in (a,z,w,o)),f'noncanonical VA line {i}')
        a,z,w,o=(int(x,16) for x in (a,z,w,o))
        require(a>=last and z>a and ext.get(a)==z,f'held, disputed or unordered extent line {i}')
        require((role,w,o) in w1.get(a,()),f'not a W1 role/witness/owner tuple line {i}')
        last=z; count+=1
    return count


def ext_bytes(ext):
    return ('entry\tend_exclusive\n'+''.join(f'{a:#x}\t{z:#x}\n' for a,z in sorted(ext.items()))).encode('ascii')


def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--repo',type=Path,default=REPO)
    p.add_argument('--proposed',type=Path); p.add_argument('--proposal-sha256'); p.add_argument('--emit',action='store_true'); p.add_argument('--controls',action='store_true'); a=p.parse_args()
    require(a.proposed or not a.proposal_sha256,'--proposal-sha256 requires --proposed')
    if a.controls:
        controls()
        if not (a.emit or a.proposed): return
    f,ext,held=derive(a.repo); data=ext_bytes(ext); f.stats['extents_sha256']=digest(data)
    if a.proposed:
        raw=sys.stdin.buffer.read() if str(a.proposed)=='-' else a.proposed.read_bytes()
        count=proposal(raw,ext,f.w1,a.proposal_sha256); print(f'PASS_BODY_SUBSET rows={count} sha256={digest(raw)} authorization=none')
    if a.emit:
        (SELF/'extents.tsv').write_bytes(data)
        (SELF/'holds.tsv').write_bytes(('entry\tfirst_hold\twitness\n'+''.join(f'{x:#x}\t{r}\t{v}\n' for x,(r,v) in sorted(held.items()))).encode('ascii'))
        (SELF/'evidence.json').write_bytes((json.dumps({'pins':PINS,'summary':f.stats},indent=2,sort_keys=True)+'\n').encode('ascii'))
    print(json.dumps(f.stats,sort_keys=True))


def controls():
    # Entirely invented records and byte arrays. Checks metadata predicates,
    # never transfers control or evaluates any instruction/operation.
    start=0x2000; z=start+4; lo=start-16
    def fixture():
        buf=b'\xc3'+b'\xcc'*15+b'\x90'*3+b'\xc3'+b'\xcc'*12+b'\xc3'
        pe=Image(buf,lo,lo+len(buf),0,set()); root={start}
        f=Facts(pe,{start:{('getter',0x33,0x22)}},root,bytearray(len(buf)),{start+16},set(),set(),set(),set(),set(root)); f.excluded_ranges=bytearray(len(buf))
        f.all_starts=array('I',[lo,start,start+1,start+2,start+3,start+16]); rt=(('RETURN',('register',644,4)),)
        f.prev[start]=Site(lo,1,'RET','ret',flow=rt); f.sites={v:Site(v,1,'NOP','native') for v in range(start,z-1)}
        f.sites[z-1]=Site(z-1,1,'RET','ret',flow=rt); return f
    expect=[]
    def neg(label,change,reason):
        f=fixture(); change(f)
        try: geometry(f,start)
        except Hold as h: require(h.reason==reason,f'{label}: unexpected rejection {h.reason}'); expect.append(label); return
        raise ValueError('missed control: '+label)
    require(geometry(fixture(),start)==(z,4),'positive contiguous synthetic metadata')
    neg('off-entry alternate root',lambda f:f.other_roots.add(start+1),'other-root')
    def partial(f):
        f.sites[start].n=2; del f.sites[start+1]; f.occupied[17]=1
    neg('partial old owner inside listed word',partial,'w17-owned-byte')
    neg('outside direct entry transfer',lambda f:f.flow_refs.update({start:(lo,lo)}),'external-transfer-to-entry')
    neg('EH body exclusion',lambda f:f.excluded_ranges.__setitem__(17,1),'exception-thunk-table-or-padding-range')
    neg('nonterminal predecessor',lambda f:setattr(f.prev[start],'m','NOP'),'previous-not-return-or-direct-jump')
    neg('outside direct transfer',lambda f:f.flow_refs.update({start+2:(lo,lo)}),'external-transfer-to-interior')
    neg('outside IR literal',lambda f:f.literal_refs.update({start+2:(z,z)}),'uncorroborated-typed-literal')
    neg('self IR literal',lambda f:f.literal_refs.update({start:(start,start)}),'uncorroborated-typed-literal')
    neg('padding has incoming edge',lambda f:f.flow_refs.update({start-1:(z,z)}),'referenced-fence-padding')
    neg('unlisted interior',lambda f:f.sites.pop(start+1),'unlisted-or-owned-successor')
    neg('explicit stop',lambda f:setattr(f.sites[start+1],'k','stop'),'unqualified-site-form')
    neg('handler root',lambda f:f.eh.add(start),'excluded-site')
    neg('thunk root',lambda f:f.thunks.add(start),'excluded-site')
    neg('checkpoint byte',lambda f:f.policy.add(start+2),'excluded-site')
    neg('returned form disagrees with bytes',lambda f:setattr(f.pe,'data',f.pe.data[:19]+b'\x90'+f.pe.data[20:]),'unqualified-site-form')
    neg('bad right fence',lambda f:setattr(f.pe,'data',f.pe.data[:20]+b'\x01'+f.pe.data[21:]),'exit-padding')
    neg('unresolved jump',lambda f:setattr(f.sites[start],'flow',(('BRANCHIND',('register',0,4)),)),'indirect-jump')
    neg('unresolved call',lambda f:setattr(f.sites[start],'flow',(('CALLIND',('register',0,4)),)),'indirect-call')
    def branch(f,to,n=2):
        f.sites[start]=Site(start,n,'JMP','branch',to,flow=(('BRANCH',('ram',to,4)),))
        f.pe.data=f.pe.data[:16]+b'\xeb'+bytes(((to-start-2)&255,))+f.pe.data[18:]
    neg('backedge only',lambda f:branch(f,start),'backward-or-self-transfer')
    neg('reachable tile has a hole',lambda f:branch(f,start+3),'noncontiguous-reachable-tile')
    neg('jump exits tile',lambda f:branch(f,start+16),'unlisted-or-owned-successor')
    def wrong_target(f):
        branch(f,start+2); f.sites[start].t=start+3
    neg('transfer target mismatch',wrong_target,'unclosed-or-unverified-branch')
    call=Site(start,5,'CALL','stop',start+16,'call-unowned-resume',(('CALL',('ram',start+16,4)),))
    f=fixture(); f.checked_entries.add(start+16); f.pe.data=f.pe.data[:16]+b'\xe8\x0b\x00\x00\x00'+f.pe.data[21:]
    require(edges(f,call)==((start+5,),False),'typed direct call resume')
    for label,bag in [('thunk callee',f.thunks),('handler callee',f.eh),('policy callee',f.policy)]:
        bag.add(start+16)
        try: edges(f,call)
        except Hold as h: require(h.reason=='excluded-call-destination',label); expect.append(label)
        else: raise ValueError('missed control: '+label)
        bag.clear()
    for offset in range(4):
        raw=b'\xee'*offset+(start+1).to_bytes(4,'little')+b'\xee'
        require(pe_words(raw,{start:z},{},{})==({start:(start+1,offset)},{},{}),'all-phase raw PE literal'); expect.append(f'raw phase {offset}')
    endpoint=start.to_bytes(4,'little')+z.to_bytes(4,'little')
    require(pe_words(endpoint,{start:z},{start:{0}},{})==({},{},{}),'half-open scan endpoints')
    require(pe_words(endpoint,{start:z},{start:{1}},{})==({},{start:0},{}),'unwitnessed root word'); expect.append('off-witness root word')
    shared=(start-1).to_bytes(4,'little'); both={start-1:{start,lo}}
    require(pe_words(shared,{}, {},both)[2]=={a:(start-1,0) for a in (start,lo)},'shared fence vetoes both'); expect.append('shared padding pointer')
    f=fixture(); line=f'{start:#x}\t{z:#x}\tgetter\t0x33\t0x22\n'.encode(); head=(PROPOSED+'\n').encode(); base=head+line
    require(proposal(base,{start:z},f.w1,digest(base))==1,'valid proposal')
    for label,raw,h in [('false end',base.replace(b'0x2004',b'0x2005'),None),('false role',base.replace(b'getter',b'setter'),None),('unknown witness',base.replace(b'0x33',b'0x32'),None),('foreign owner',base.replace(b'0x22',b'0x23'),None),('duplicate root',base+line,None),('noncanonical VA',base.replace(b'0x2000',b'0x02000'),None),('wrong SHA',base,'0'*64),('extra column',base.replace(b'0x22\n',b'0x22\tx\n'),None)]:
        try: proposal(raw,{start:z},f.w1,h)
        except ValueError: expect.append(label)
        else: raise ValueError('missed control: '+label)
    print('PASS_SYNTHETIC_BODY_METADATA',json.dumps(expect),f'negatives={len(expect)}')


if __name__=='__main__':
    try: main()
    except (ValueError,KeyError,IndexError,StopIteration,struct.error,OSError) as e:
        sys.exit('REFUSED: '+str(e))
