"""W25 read-only incoming-reference screen. A clean arrival screen grants nothing.

Compare inert bytes, declared listing nodes and generated dispatch labels only.
No input code is imported, compiled, loaded or interpreted. --emit writes only
this worker's holds and static evidence. --approved never trusts cached results.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import gzip
import hashlib
import io
import itertools
import json
from pathlib import Path
import re
import struct
import sys

REPO = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
OUT = Path(__file__).resolve().parent
W18 = 'runs/sho-lifetime-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W23 = 'runs/sho-data-ops-913311e/'
GEN = W23+'generated/'
GUARD = W18+'output/NewGuard/per_site.tsv'
WITNESS = W18+'output/NewWitness/witness.tsv'
PRIOR = W18+'approved.tsv'
OWNER = W22+'functions.tsv'
LIST = W22+'indexed/sho.text.jsonl.gz'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    GUARD:'66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',
    WITNESS:'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',
    PRIOR:'94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    OWNER:'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    LIST:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LIST+'.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    IMAGE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W23+'INDEX.json':'6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
}
SEALED = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
SITES_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
NEW, SLOT = 0x694fd8, 0x8a4690
SPECIAL = {
    # Separate exact reviewed envelopes, not findings about argument or object provenance.
    0x62350f:(0x6234c0,0x623507,0x200,0x623516,0x62351b,'6800020000 83c701 e8c41a0700 8be8 83c404 85ed'),
    0x68b5d2:(0x68b550,0x68b5cd,0x28,0x68b5d7,0x68b5dc,'6a28 894620 e8019a0000 83c404 3bc3'),
}
OLD = (0x895424,0x5df29f,0x897a23)

def need(ok, msg):
    if not ok: raise ValueError(msg)

def sha(b): return hashlib.sha256(b).hexdigest()

def pin(p, expected):
    b=p.read_bytes(); need(sha(b)==expected, 'changed input: '+str(p)); return b

def tab(b): return csv.DictReader(io.StringIO(b.decode('ascii'),newline=''),delimiter='\t',quoting=csv.QUOTE_NONE)

def hx(s): return int(s,16)

def ident(pc,owner,push,size,cleanup):
    return (hex(pc),hex(owner),hex(pc+5),hex(NEW),hex(SLOT),'allocate_new',hex(push),hex(size),hex(cleanup))

@dataclass
class Window:
    pc:int; owner:int; push:int; size:int; cleanup:int; end:int; tiles:dict
    @property
    def row(self): return ident(self.pc,self.owner,self.push,self.size,self.cleanup)

def tiles(push, enc):
    table={}; p=push
    for s in enc.split():
        b=bytes.fromhex(s); need(0<len(b)<=15,'bad historical tile'); table[p]=b; p+=len(b)
    return table,p

def inventory(inp):
    ds={hx(r['pc']):r for r in tab(inp[GUARD])}; ws={hx(r['pc']):r for r in tab(inp[WITNESS])}
    prior={hx(r['pc']) for r in tab(inp[PRIOR])}; wins={}
    for pc,r in ws.items():
        if r['decision']!='outside-proposal-scope': continue
        g=ds[pc]; need(g['verdict']=='proved' and g['service']=='allocate_new' and hx(g['slot'])==SLOT and hx(g['target'])==NEW,'joint role')
        need(all(r[a]==g[b] for a,b in [('owner','owner'),('resume','resume'),('target','target'),('push','size_pc'),('size','size'),('cleanup','cleanup'),('first','first'),('use','use')]),'historical disagreement')
        owner,push,size,cleanup,end=map(hx,(r['owner'],r['push'],r['size'],r['cleanup'],r['end_exclusive']))
        t,last=tiles(push,r['bytes']); need(r['window_start']==r['push'] and last==end and hx(r['resume'])==pc+5,'bad witness envelope')
        t2={hx(a):bytes.fromhex(b) for a,b in (s.split(':') for s in (g['pre']+' '+g['post']).split())}
        need(t2=={p:b for p,b in t.items() if p!=pc},'historical window byte mismatch')
        wins[pc]=Window(pc,owner,push,size,cleanup,end,t)
    need(len(wins)==986,'joint count')
    for pc,(owner,push,size,cleanup,end,enc) in SPECIAL.items():
        g,r=ds[pc],ws[pc]; need(g['verdict']=='held' and r['decision']!='outside-proposal-scope' and hx(g['owner'])==owner==hx(r['owner']) and hx(r['window_start'])==push and r['bytes'].split()[:len(enc.split())]==enc.split(),'special envelope identity')
        t,last=tiles(push,enc); need(last==end and pc not in wins,'special geometry'); wins[pc]=Window(pc,owner,push,size,cleanup,end,t)
    need(prior.isdisjoint(wins) and all(x not in wins for x in OLD),'prior exclusion')
    return wins,{'guard_rows':len(ds),'witness_rows':len(ws),'prior_rows':len(prior),'scope':'986 joint rows + exactly 2 separately reviewed envelopes; every other row excluded',
                 'named_vetoes':{hex(x):[ds[x]['reason'],ws[x]['decision']] for x in OLD},
                 'outside_scope':{hex(p):r['decision'] for p,r in ws.items() if p not in wins}}

@dataclass(frozen=True)
class Section:
    name:str; va:int; virtual:int; raw:int; length:int; flags:int

class Image:
    def __init__(self,data):
        self.data=data; nt=struct.unpack_from('<I',data,60)[0]; opt=nt+24; self.optional=opt
        need(data[:2]==b'MZ' and data[nt:nt+6]==b'PE\0\0L\x01' and data[opt:opt+2]==b'\x0b\x01','not PE32/i386')
        self.base=struct.unpack_from('<I',data,opt+28)[0]; ap=opt+struct.unpack_from('<H',data,nt+20)[0]; self.sections=[]
        for i in range(struct.unpack_from('<H',data,nt+6)[0]):
            at=ap+40*i; name,vs,rva,length,raw=struct.unpack_from('<8sIIII',data,at); flags=struct.unpack_from('<I',data,at+36)[0]
            need(raw+length<=len(data),'section outside raw image'); self.sections.append(Section(name.rstrip(b'\0').decode(),self.base+rva,vs,raw,length,flags))
        code=[s for s in self.sections if s.flags&0x20000000]; need(len(code)==1 and code[0].name=='.text','unexpected executable sections'); self.code=code[0]
        need(self.code.virtual<=self.code.length,'uninitialized executable tail')
    def offset(self,va,n):
        for s in self.sections:
            if s.va<=va and va+n<=s.va+min(s.length,s.virtual): return s.raw+va-s.va
        raise ValueError('unmapped image word at '+hex(va))
    def roots(self,a):
        # Only PE-defined code address fields, not every scalar that looks like an RVA.
        d=self.data; dr=self.optional+96; base=self.base; u32=lambda i:struct.unpack_from('<I',d,i)[0]
        need(u32(dr)==0 and u32(dr+3*8)==0,'unreviewed export/exception directory')
        entry=base+u32(self.optional+16); a.event('pe.entry-rva',self.optional+16,entry)
        ld=base+u32(dr+10*8); la=self.offset(ld,72); need(u32(la)>=72,'unsupported code-root table layout'); tab,n=struct.unpack_from('<II',d,la+64); off=self.offset(tab,4*n)
        for i in range(n): a.event('pe.handler-rva',off+4*i,base+u32(off+4*i))
        tls=base+u32(dr+9*8); off=self.offset(tls,24); callbacks=u32(off+12); tls_roots=[]
        if callbacks:
            pc_off=callbacks
            while True:
                pos=self.offset(pc_off,4); target=u32(pos)
                if not target: break
                a.event('pe.tls-callback',pos,target); tls_roots.append(hex(target)); pc_off+=4
        return dict(entry=hex(entry),handler_rva_cells=n,callback_cells=tls_roots,export_entries=0,exception_directory_entries=0)
    def text(self,pc,n):
        s=self.code; off=pc-s.va; need(0<=off and off+n<=s.virtual,'outside listed text'); return self.data[s.raw+off:s.raw+off+n]
    def nameoff(self,off):
        # offsets and VAs are not interchangeable for all sections of this PE.
        for s in self.sections:
            if s.raw<=off and off+4<=s.raw+s.length: return [s.name,hex(s.va+off-s.raw)]
        return ['file-only-or-cross-section',None]

class Audit:
    def __init__(self,wins):
        self.wins=wins; self.at={}; self.tile={}; self.prev={}; self.records=defaultdict(list); self.holds=defaultdict(list); self.counts=Counter()
        for pc,w in wins.items():
            for v in range(w.push,w.end):
                need(v not in self.at,'overlapping windows'); self.at[v]=pc
            for p,b in w.tiles.items(): self.tile[p]=(pc,b); self.prev[p+len(b)]=p
    def issue(self,pc,why,detail): self.holds[pc].append([why,detail])
    def event(self,kind,src,dst,detail=None,misaligned=False):
        pc=self.at.get(dst)
        if pc is None: return
        w=self.wins[pc]
        if dst==w.push: role='push-start'
        elif misaligned: role='overlapping-bytes-not-dispatchable'
        elif kind in ('ledger.physical','typed.physical','emitted.sequential') and w.push<=src<dst and self.prev.get(dst)==src: role='local-sequence'
        elif kind in ('ledger.resume','typed.resume','typed.return-store','raw.e8-return','program.resume','emitted.call-resume') and src==pc and dst==pc+5: role='own-return'
        else: role='hold'
        self.counts[kind+'/'+role]+=1
        if role=='hold': self.issue(pc,kind,dict(src=hex(src),dst=hex(dst),evidence=detail))
        # Physical expected tiles have an exact compact representation in window.tiles below.
        if role!='local-sequence': self.records[pc].append([kind,hex(src),hex(dst),role,detail])

def owners(raw,a):
    spans=[]; tokens={}
    for r in tab(raw):
        e=hx(r['entry_va']); need(e not in tokens,'duplicate owner'); tokens[e]=r['thunk']=='1'
        a.event('owner.entry',e,e)
        for rg in r['inclusive_ranges'].split(';'):
            l,h=map(hx,rg.split('-')); spans.append((l,h+1,e))
    spans.sort(); need(all(l<h and (i==0 or spans[i-1][1]<=l) for i,(l,h,_) in enumerate(spans)),'exported spans overlap')
    starts=[s[0] for s in spans]
    for pc,w in a.wins.items():
        for p in range(w.push,w.end):
            i=bisect_right(starts,p)-1; own=spans[i][2] if i>=0 and p<spans[i][1] else None
            if own!=w.owner or tokens.get(own,True): a.issue(pc,'stale-or-thunk-W22-owner',[hex(p),hex(own) if own is not None else None])
    return {'entries':len(tokens),'thunks':sum(tokens.values()),'inclusive_spans':len(spans)}

LINEROW=re.compile(rb'^\[(\d+),(\d+),"([^"]+)",\[')
VALUE=re.compile(rb'\["(?:ram|const)",([1-9]\d{6}),\d+\]')
FLOW={'CALL','BRANCH','CBRANCH'}

def call_graph(pc):
    esp=['register',16,4]
    return [['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['space','ram',0],esp,['const',pc+5,4]]],['CALL',None,[['ram',NEW,4]]]]

def typed(a,pc,n,ops):
    if any(op[0] in ('CALL','CALLIND') for op in ops): a.event('typed.resume',pc,pc+n)
    for i,(op,out,ins) in enumerate(ops):
        for pos,node in enumerate([out,*ins]):
            if not node or node[0] not in ('ram','const') or node[1] not in a.at: continue
            dst=node[1]; w=a.wins[a.at[dst]]
            if pos==1 and op in FLOW and node[0]=='ram': kind='typed.'+op
            elif pc==w.pc and ops==call_graph(pc) and i==1 and pos==3 and dst==pc+5: kind='typed.return-store'
            else: kind='typed.operand'
            a.event(kind,pc,dst,[i,op,'out' if pos==0 else f'in[{pos-1}]',node])

MASK=[bytes(range(1,n+1)) for n in range(16)]

def ledger(data,listing,widths,im,a):
    block=im.code; geom=bytearray(block.length); sizes=bytearray(block.length); row_count=op_count=sel_count=decoded=0; seen=set(); last_end=0
    ctl=Counter(); view=io.BytesIO(data); need(view.readline()==SITES_HEADER,'sites header'); narrow=a.at
    with gzip.GzipFile(fileobj=io.BytesIO(listing)) as source:
        for row,line in itertools.zip_longest(view,source):
            need(row is not None and line is not None,'ledger/listing length mismatch')
            p,n,k,owner,m,knd,tar,why=row.rstrip(b'\r\n').split(b'\t'); pc=int(p,16); n=int(n); k=int(k); z=pc+n; idx=pc-block.va
            h=LINEROW.match(line); need(h and (int(h[1]),int(h[2]),h[3])==(pc,n,m) and 1<=n<=15 and pc>=last_end and 0<=idx<=block.virtual-n,'ledger/listing geometry'); last_end=z
            geom[idx:idx+n]=MASK[n]; sizes[idx]=n; row_count+=1; decoded+=n; op_count+=k
            # Count consumed space selectors in exact listing order without evaluating any operation.
            count=line.count(b'["space",'); sw=sel_count; sel_count+=count
            a.event('ledger.physical',pc,z); a.event('typed.physical',pc,z)
            if tar: a.event('ledger.target',pc,int(tar,16),[m.decode(),knd.decode(),why.decode()])
            if m==b'CALL': a.event('ledger.resume',pc,z,[knd.decode(),why.decode()])
            found=a.tile.get(pc)
            if found:
                site,code=found; w=a.wins[site]; seen.add(pc)
                if (owner.decode(),knd,tar,why)!=(hex(w.owner),b'stop' if site==pc else b'native',hex(NEW).encode() if site==pc else b'',b'call-thunk' if site==pc else b''): a.issue(site,'stale-ledger-kind-owner-or-target',[hex(pc),row.decode().strip()])
                if n!=len(code) or im.text(pc,n)!=code: a.issue(site,'changed-W18-window-bytes',hex(pc))
            # A decimal typed address inside this PE has exactly seven digits. Non-addresses,
            # operation indices, register offsets and unique temporaries never enter this join.
            inspect=found or (z in narrow and (b'"CALL"' in line or b'"CALLIND"' in line)) or any(int(v[1]) in narrow for v in VALUE.finditer(line))
            if inspect:
                p2,n2,m2,ops=json.loads(line); need((pc,n,k,m.decode())==(p2,n2,len(ops),m2),'typed row/ledger field mismatch'); typed(a,pc,n,ops)
                if found and pc==found[0] and not (m==b'CALL' and ops==call_graph(pc) and widths[sw:sel_count]==b'\x08' and im.text(pc,5)==b'\xe8'+struct.pack('<i',NEW-pc-5)): a.issue(pc,'wrong-E8-graph-width-or-bytes',hex(pc))
            if m in (b'CALL',b'JMP') or knd in (b'branch',b'call',b'ret',b'service',b'bind',b'invoke',b'initializer'): ctl[(m,knd)]+=1
    need(row_count==1422697 and decoded==4409493 and op_count==6214283 and sel_count==len(widths),'incomplete W22/W23 projection')
    for p in a.tile.keys()-seen: a.issue(a.tile[p][0],'missing-listed-boundary',hex(p))
    return geom,sizes,dict(rows=row_count,listed_bytes=decoded,ops=op_count,selector_bytes=sel_count,targets_by_kind={f'{m.decode()}:{k.decode()}':v for (m,k),v in sorted(ctl.items())})

# Program tables and generated switch labels are data, never compiled or called.
BLOCK=re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},')
EDGE=re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},')
FUN=re.compile(rb'^Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n',re.M)
CASE=re.compile(rb'^case (0x[0-9a-f]+):\n// guest (0x[0-9a-f]+) size=(\d+) ops=\d+ kind=(\w+)\n',re.M)
CALL=re.compile(rb'return (call|initialize_c)\(m,(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)\);')
BRANCH=re.compile(rb'return branch\((0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),')
NEXT_KINDS={b'native',b'service',b'data',b'bind',b'invoke'}
DEFAULT=b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}'

def dispatch(gen,files,program,im,geom,sizes,a):
    bb,eo=program.split(b'static constinit const Block blocks[] = {\n')[1].split(b'};\nstatic constinit const std::array<CallEdge,')
    count,er=eo.split(b'> edges{{\n'); er=er.split(b'}};\n')[0]; blocks={}; edges=0; end=0
    for row in bb.splitlines():
        m=BLOCK.fullmatch(row); need(m,'block syntax'); lo,hi,owner=map(hx,m.groups()[:3]); need(end<=lo<hi and m[4] not in blocks,'block ordering/identity'); end=hi
        blocks[m[4]]=(lo,hi,owner); a.event('program.block-start',lo,lo,[hex(hi),hex(owner)])
    edge_set=set()
    for row in er.splitlines():
        m=EDGE.fullmatch(row); need(m,'CallEdge syntax'); pc,t,r=map(hx,m.groups()); a.event('program.call',pc,t); a.event('program.resume',pc,r); edges+=1; edge_set.add((pc,t,r))
    need(edges==int(count),'edge count'); seen=set(); count_case=0; defaults=0; labelmap=bytearray(len(sizes)); pins={}
    bands=sorted(n for n in files if re.fullmatch(r'bands/[0-9a-f]{8}\.cpp',n)); need(len(bands)==75,'band count'); kinds=Counter(); partitions={}; tails={}
    for name in bands:
        src=pin(gen/name,files[name]); pins[name]=files[name]; functions=list(FUN.finditer(src)); need(functions and len(functions)==src.count(b'switch(pc) {')==src.count(DEFAULT),'noncanonical switch/default in '+name)
        for i,m in enumerate(functions):
            sym=m[1]; lo,hi,own=blocks[sym]; need(sym not in seen,'duplicate emitted block'); seen.add(sym); end=functions[i+1].start() if i+1<len(functions) else len(src)
            # Restrict the complete label/default check to this exact block, not the band.
            cut=src.index(DEFAULT,m.end(),end); need(src.count(b'default:',m.end(),end)==1 and src.count(b'case ',cut,end)==0,'ambiguous dispatch body'); defaults+=1
            cursor=lo; labels=0
            for c in CASE.finditer(src,m.end(),cut):
                v=hx(c[1]); n=int(c[3]); k=v-im.code.va
                need(v==cursor and c[1]==c[2] and 0<=k<len(sizes) and sizes[k]==n and geom[k]==1 and not labelmap[k],'unaligned/duplicate/missing dispatch case'); labelmap[k]=1; cursor+=n; labels+=1
                kind=c[4]; kinds[kind]+=1; statement_end=src.index(b'\n',c.end()); z=v+n
                if v in a.tile and own!=a.wins[a.tile[v][0]].owner: a.issue(a.tile[v][0],'stale-block-owner',hex(v))
                if kind==b'branch':
                    b=BRANCH.match(src,c.end(),statement_end); need(b and hx(b[3])==z,'emitted branch missing physical alternative'); a.event('emitted.branch-target',v,hx(b[2])); a.event('emitted.branch-alternate',v,z)
                elif kind in (b'call',b'initializer'):
                    cf=CALL.fullmatch(src,c.end(),statement_end); need(cf and hx(cf[2])==own and hx(cf[3])==v and hx(cf[5])==z,'emitted call not current owner/PC/resume'); t=hx(cf[4]); need((v,t,z) in edge_set,'emitted call without table entry'); edge_set.remove((v,t,z)); a.event('emitted.call-target',v,t); a.event('emitted.call-resume',v,z)
                elif kind in NEXT_KINDS:
                    need(not src.startswith(b'return ',c.end()),'terminal statement labeled sequential'); a.event('emitted.sequential',v,z)
                elif kind==b'stop': need(src.startswith(b'return stop(',c.end()),'non-stopping stop')
                elif kind==b'ret': need(src.startswith(b'return ret(',c.end()),'non-returning RET')
                else: raise ValueError('unreviewed emitted role: '+repr(kind))
                if z==hi:
                    tail=src[statement_end+1:cut]; expected=f'return {{{own:#x},{z:#x}}};\n'.encode() if kind in NEXT_KINDS else b''; need(tail==expected,'unexpected generated block exit')
                    if z in a.at and z!=a.wins[a.at[z]].push:
                        tails[z]=dict(symbol=sym.decode(),block_lo=hex(lo),block_hi=hex(hi),source=hex(v),statement=src[c.end():statement_end].split(b' //',1)[0].decode(),literal_tail=tail.decode().strip())
                if v==lo and v in a.at and v!=a.wins[a.at[v]].push:
                    partitions[v]=dict(symbol=sym.decode(),owner=hex(own),block_lo=hex(lo),block_hi=hex(hi),window=hex(a.at[v]),entry_statement=src[c.end():statement_end].decode())
            need(cursor==hi and labels==src.count(b'case ',m.end(),cut),'block not exactly tiled'); count_case+=labels
    need(len(seen)==len(blocks) and count_case==1422697 and not edge_set,'dispatch coverage')
    for v,detail in partitions.items(): detail['predecessor_partition']=tails.get(v)
    return labelmap,dict(blocks=len(blocks),cases=count_case,default_stops=defaults,call_or_initializer_edges=edges,emitted_roles={k.decode():v for k,v in sorted(kinds.items())},crossed_partitions={hex(k):v for k,v in partitions.items()},band_sha256=pins)

RAW_BRANCH=re.compile(rb'[\x70-\x7f\xe0-\xe3\xe8\xe9\xeb\x0f]')

def relative_at(data,i,limit,va):
    op=data[i]
    if op in (0xe8,0xe9): n=5; start=1
    elif op==0x0f:
        if i+1>=limit or not 0x80<=data[i+1]<=0x8f: return None
        n=6; start=2
    elif 0x70<=op<=0x7f or 0xe0<=op<=0xe3 or op==0xeb: n=2; start=1
    else: return None
    if i+n>limit:return None
    disp=struct.unpack_from('<b' if n-start==1 else '<i',data,i+start)[0]
    return (va+n+disp)&0xffffffff,n

def raw_words(data,targets):
    # A PE-wide all-offset LE32 scan; fixed high halves are only a lossless prefilter.
    halves={t>>16 for t in targets}
    pat=re.compile(b'(?=(?:'+b'|'.join(re.escape(struct.pack('<H',h)) for h in sorted(halves))+b'))')
    # Lookahead permits adjacent overlapping matches, including at either file boundary.
    for m in pat.finditer(data,2):
        off=m.start()-2; t=struct.unpack_from('<I',data,off)[0]
        if t in targets: yield off,t

def discharge_overlap(k,geom,sizes,labels):
    pos=geom[k]; base=k+1-pos
    need(pos>1 and 0<=base<k and geom[base]==1 and sizes[base]>=pos and labels[base] and not labels[k],'raw source is not proven strictly inside a single non-dispatchable tile')
    return base,sizes[base]
def raw_scan(im,geom,sizes,labels,a):
    old=set(OLD); targets=old|a.at.keys(); words=Counter(); old_hits=defaultdict(list)
    for off,dst in raw_words(im.data,targets):
        ctx=im.nameoff(off); words[ctx[0]]+=1
        if dst in old: old_hits[hex(dst)].append([hex(off),ctx]); continue
        a.event('pe.absolute-word',off,dst,dict(section=ctx[0],source_va=ctx[1],offset=hex(off)))
    need(old_hits['0x895424']==[['0x79398',['.text','0x479398']],['0x7aeb5',['.text','0x47aeb5']]],'old absolute-word veto')
    s=im.code; lo=s.raw; limit=lo+s.length; hits=0; patterns=0; gaps=0; starts=0; interior=0; overlap=Counter(); overlap_windows=set()
    for m in RAW_BRANCH.finditer(im.data,lo,limit):
        i=m.start(); k=i-lo; pc=s.va+k; got=relative_at(im.data,i,limit,pc)
        if got is None: continue
        dst,n=got; patterns+=1
        edges=[]
        if dst in a.at: edges.append(('raw.relative',dst))
        if im.data[i]==0xe8 and pc+5 in a.at: edges.append(('raw.e8-return',pc+5))
        if not edges: continue
        hits+=1; pos=geom[k]; detail={'bytes':im.data[i:i+n].hex(),'section':s.name,'file_offset':hex(i)}
        if pos>1:
            base,nrow=discharge_overlap(k,geom,sizes,labels); interior+=1
            detail.update(row=hex(s.va+base),row_end=hex(s.va+base+nrow),row_bytes=im.data[lo+base:lo+base+nrow].hex(),case_at_row_start=True,case_at_source=False,default='unaligned instruction')
        elif pos==1:
            need(labels[k] and sizes[k],'start has no case'); detail.update(row=hex(pc),row_bytes=im.text(pc,sizes[k]).hex(),case_at_source=True); starts+=1
        else:
            need(not labels[k],'unlisted dispatch case'); detail.update(source='unlisted',case_at_source=False); gaps+=1
        for kind,d in edges:
            if pos>1:
                overlap[(kind,'push-start' if d==a.wins[a.at[d]].push else 'interior')]+=1; overlap_windows.add(a.at[d])
            a.event(kind,pc,d,detail,misaligned=pos>1)
    return dict(all_file_le32_offsets=len(im.data)-3,matched_words_by_section=dict(words),old_named_words=dict(old_hits),executable_file_bytes=s.length,executable_virtual_bytes=s.virtual,complete_relative_patterns=patterns,sources_naming_windows=hits,source_listed=starts,source_inside_other_row=interior,source_unlisted=gaps,overlap_only={k+'/'+v:n for (k,v),n in sorted(overlap.items())},windows_with_overlap_only_sources=len(overlap_windows))

def approved(data,wins,holds):
    need(data.startswith(HEADER) and data.endswith(b'\n') and b'\r' not in data,'approved must be canonical LF ASCII W18 nine-column table'); count=0; previous=-1
    for row in data[len(HEADER):].splitlines():
        cells=tuple(row.decode('ascii').split('\t')); need(len(cells)==9,'approved column count'); pc=hx(cells[0]); need(pc>previous,'duplicate or unsorted approved PCs'); previous=pc
        need(pc in wins and cells==wins[pc].row,'out of scope/changed row: '+cells[0])
        if pc in holds: raise ValueError('arrival hold: '+cells[0]+': '+holds[pc][0][0])
        count+=1
    return count

def run(args):
    root=args.repo; inp={k:pin(root/k,v) for k,v in PINS.items()}; act=Path(args.baseline) if args.baseline else root/GEN
    need(not args.baseline or (args.baseline_sha or act.resolve()==(root/GEN).resolve()),'alternate baseline needs independently supplied --baseline-sha'); expected=args.baseline_sha or SEALED
    index=json.loads(inp[W23+'INDEX.json'])['integrity']; manifest=pin(root/GEN/'generated.json',index['generated/generated.json']); sealed=json.loads(manifest)
    mraw=(act/'generated.json').read_bytes(); mf=json.loads(mraw); need(mf['inputs']['client']==PINS[IMAGE] and mf['files']['sites.tsv']==expected and sealed['files']['sites.tsv']==SEALED,'baseline manifest identity')
    if expected==SEALED: need(mraw==manifest,'sealed baseline manifest mismatch')
    for key in ('client','functions','listing','policy'): need(mf['inputs'][key]==sealed['inputs'][key],'changed baseline input: '+key)
    if args.approved_sha: need(args.approved is not None,'--approved-sha requires --approved')
    ppin=sealed['files']['program.cpp']; program=pin(act/'program.cpp',ppin); need(mf['files']['program.cpp']==ppin,'dispatch/edge/storage program changed')
    sites=pin(act/'sites.tsv',expected); im=Image(inp[IMAGE]); wins,history=inventory(inp); a=Audit(wins); om=owners(inp[OWNER],a)
    pe_roots=im.roots(a); geom,sizes,ls=ledger(sites,inp[LIST],inp[LIST+'.widths'],im,a); del sites
    labels,ds=dispatch(act,mf['files'],program,im,geom,sizes,a); rs=raw_scan(im,geom,sizes,labels,a)
    is_held=set(a.holds); emitrows=HEADER+b''.join(('\t'.join(wins[p].row)+'\n').encode('ascii') for p in sorted(is_held))
    report=dict(role='Static arrival screen ONLY; no grant, activation, feasibility or runtime success.',baseline_sha256=expected,manifest_sha256=sha(mraw),program_sha256=ppin,pins=PINS,owners=om,ledger=ls,dispatch=ds,raw=rs,pe_roots=pe_roots,history=history,
                counts=dict(sorted(a.counts.items())),holds={hex(p):h for p,h in sorted(a.holds.items())},holds_tsv_sha256=sha(emitrows),
                windows={hex(p):{'row':w.row,'end_exclusive':hex(w.end),'tiles':[[hex(v),b.hex()] for v,b in w.tiles.items()],'references':a.records[p]} for p,w in sorted(wins.items())})
    result=dict(scope=len(wins),joint=986,separate=len(SPECIAL),arrival_holds=len(is_held),held_pcs=[hex(p) for p in sorted(is_held)],holds_sha256=sha(emitrows),raw=rs,counts=report['counts'],baseline_sha256=expected,authorization='none')
    if args.approved:
        b=args.approved.read_bytes()
        if args.approved_sha: need(sha(b)==args.approved_sha,'approved SHA mismatch')
        result.update(approved_rows=approved(b,wins,a.holds),approved_sha256=sha(b))
    if args.emit:
        (OUT/'holds.tsv').write_bytes(emitrows); (OUT/'audit.json').write_bytes((json.dumps(report,sort_keys=True,separators=(',',':'))+'\n').encode('ascii'))
    print(json.dumps(result,sort_keys=True))


def controls():
    # Invented metadata and inert strings only. No operation is evaluated, even here.
    p=0x712312; q=p-3; w=Window(p,0x712300,q,0x14,p+5,p+9,{q:b'abc',p:b'12345',p+5:b'zzzz'}); wins={p:w}; a=Audit(wins); checks=[]
    def test(name,pred): need(pred,'synthetic: '+name); checks.append(name)
    a.event('ledger.target',99,q); a.event('ledger.physical',q,p); a.event('typed.resume',p,p+5); a.event('typed.return-store',p,p+5)
    test('push-start and exact local continuation allowed',not a.holds)
    for name,src,dst in [('ledger.target',1,p),('owner.entry',p+1,p+1),('program.block-start',p+1,p+1),('ledger.resume',p-1,p+5),('ledger.physical',q-1,p),('ledger.physical',q,p+1),('typed.BRANCH',q,p+1),('pe.absolute-word',5,q+1),('raw.relative',1,p+2)]:
        old=len(a.holds.get(p,())); a.event(name,src,dst); test(name+':'+hex(dst),len(a.holds[p])==old+1)
    a=Audit(wins); typed(a,p,5,call_graph(p)); test('exact explicit return-word distinguished',not a.holds)
    typed(a,p,5,[['COPY',None,[['const',p+5,4]]]]); test('other reference at own call not free',p in a.holds)
    a=Audit(wins); typed(a,0x610297,2,[['CBRANCH',None,[['ram',q+1,4],['const',1,1]]]]); test('typed target inside push bytes',p in a.holds)
    a=Audit(wins); a.event('raw.relative',0x385322,p+1,misaligned=True); test('no-dispatch raw overlap diagnostic',not a.holds)
    test('confirmed middle byte',discharge_overlap(2,b'\x01\x02\x03',b'\x03\0\0',b'\x01\0\0')==(0,3))
    for name,fields in [('independent case at pattern',(b'\x01\x02',b'\x02\0',b'\x01\x01')),('no containing case',(b'\x01\x02',b'\x02\0',b'\0\0')),('short containing row',(b'\x01\x02',b'\x01\0',b'\x01\0')),('unlisted pattern',(b'\x01\0',b'\x01\0',b'\x01\0'))]:
        try: discharge_overlap(1,*fields)
        except ValueError: checks.append('refuse '+name)
        else: raise ValueError('synthetic unsupported overlap: '+name)
    for shift in range(4):
        synthetic=b'x'*shift+struct.pack('<I',p)+b'\x00'*4; test('raw word phase '+str(shift),list(raw_words(synthetic,{p}))==[(shift,p)])
    test('overlapping word windows',list(raw_words(b'\x01\x02\x03\x04\x05',{0x04030201,0x05040302}))==[(0,0x04030201),(1,0x05040302)])
    for code,n,t in [(b'\xeb\xfe',2,0x8888),(b'\xe3\x02',2,0x888c),(b'\x79\x80',2,0x880a),(b'\x0f\x85\xfc\xff\xff\xff',6,0x888a),(b'\xe8\x01\x01\x00\x00',5,0x898e),(b'\xe9\xfe\xff\xff\xff',5,0x888b)]:
        test('relative tuple '+code.hex(),relative_at(code,0,len(code),0x8888)==(t,n))
    test('partial displacement not a hit',relative_at(b'\xe8\x01',0,2,0x8888) is None)
    line=('\t'.join(w.row)+'\n').encode(); test('exact proposed tuple',approved(HEADER+line,wins,{})==1)
    for name,data,holds in [('duplicate',HEADER+line+line,{}),('held',HEADER+line,{p:[['raw',0]]}),('wrong extent',HEADER+line.replace(b'0x14\t',b'0x13\t'),{}),('unknown site',HEADER+line.replace(hex(p).encode(),b'0x1234',1),{}),('noncanonical',HEADER+line.replace(b'0x14\t',b'0x014\t'),{}),('CRLF',HEADER+line.replace(b'\n',b'\r\n'),{})]:
        try: approved(data,wins,holds)
        except ValueError: checks.append('refuse '+name)
        else: raise ValueError('synthetic false acceptance: '+name)
    print(json.dumps({'passed':len(checks),'names':checks}))

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('--repo',type=Path,default=REPO); ap.add_argument('--baseline',type=Path); ap.add_argument('--baseline-sha'); ap.add_argument('--emit',action='store_true'); ap.add_argument('--approved',type=Path); ap.add_argument('--approved-sha'); ap.add_argument('--controls',action='store_true'); args=ap.parse_args()
    try:
        if args.controls: controls()
        else: run(args)
    except (ValueError,OSError,KeyError,IndexError,struct.error) as e: sys.exit('REFUSED: '+str(e))
