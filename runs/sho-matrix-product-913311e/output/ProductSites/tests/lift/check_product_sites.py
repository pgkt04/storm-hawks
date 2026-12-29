"""A negative, static E8 frame witness. No translated operation or input module is run."""
import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import defaultdict, deque
import csv
from functools import lru_cache
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import unpack_from
from typing import NamedTuple

BASE, TARGET, SLOT = 0x400000, 0x696cac, 0x8a495c
NORMAL = 0x696cd6
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BASELINES = {'0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e':'4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1',
             'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc':'0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'}
SWHASH='f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
FNHASH='42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
GHASH='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
IHASH='5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WHASH='dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
REGHASH='f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
CHASH='9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
HEAD=b'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'

def req(test, why):
    if not test: raise ValueError(why)

def h(b): return sha256(b).hexdigest()
def pinned(p, pin):
    raw=p.read_bytes(); req(h(raw)==pin,'pin: '+str(p)); return raw

def records(raw): return csv.DictReader(raw.decode('ascii').splitlines(),delimiter='\t')
def hx(n): return hex(n)
def H(seq): return list(map(hex,seq))
def R(n): return ['register',n,4]
def K(n): return ['const',n,4]
ESP=R(16); RAM=['space','ram',0]

class Site(NamedTuple):
    size:int; count:int; owner:int; mnemonic:str; kind:str; target:int; reason:str

class Inst(NamedTuple):
    code:bytes; ops:list; widths:bytes; line:bytes

class Graph:
    def __init__(self,a):
        self.root=a.root; self.base=a.root/a.baseline; export=a.root/'runs/sho-script-owners-913311e/export'; typed=export/'indexed'; l=typed/'sho.text.jsonl.gz'
        req(BASELINES.get(a.baseline_sha)==a.baseline_catalog_sha,'unsupported input pairing')
        self.catalog=json.loads(pinned(self.base/'generated.json',a.baseline_catalog_sha)); files=self.catalog['files']; req(files['sites.tsv']==a.baseline_sha,'catalog/sites mismatch'); self.sites=pinned(self.base/'sites.tsv',a.baseline_sha)
        self.pe=pinned(a.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE); self.functions=pinned(export/'functions.tsv',FNHASH); self.gz=pinned(l,GHASH); self.w=pinned(l.with_suffix('.gz.widths'),WHASH); pinned(l.with_suffix('.gz.registers.tsv'),REGHASH)
        self.index={int(r['band_va'],16):r for r in records(pinned(l.with_suffix('.gz.tsv'),IHASH))}; self.prg=pinned(self.base/'program.cpp',files['program.cpp']); self.svc=pinned(self.base/'services.tsv',files['services.tsv'])
        self.switch={}
        if 'switches.tsv' in files:
            req(files['switches.tsv']==SWHASH,'switch pin'); self.switch={int(r['pc'],16):tuple(int(x,16) for x in r['targets'].split(',')) for r in records(pinned(self.base/'switches.tsv',SWHASH))}
        self.checkpoints=set()
        for r in records(pinned(a.root/'tools/offline/checkpoints.tsv',CHASH)):
            if r['image']=='sho': self.checkpoints.update(int(x,16) for x in (r['primary_va']+' '+r['additional_evidence_vas']).split() if x!='-')
        self.spans=[]
        for r in records(self.functions):
            if r['inclusive_ranges']:
                self.spans.extend((int(x.split('-')[0],16),int(x.split('-')[1],16),int(r['entry_va'],16)) for x in r['inclusive_ranges'].split(';'))
        self.spans.sort(); self.labels=array('I');self.off=array('I');self.pcs=[];self.other=[];self.edges={};self.parents=defaultdict(list)
        for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},$',self.prg,re.M):
            pc,d,r=(int(v,16) for v in m.groups()); self.edges[pc]=(d,r);self.parents[d].append(pc)
        req(len(self.edges)==61385,'ordinary/frame edge inventory')
        for m in re.finditer(rb'^(0x[0-9a-f]+)\t',self.sites,re.M):self.labels.append(int(m[1],16));self.off.append(m.start())
        req(len(self.labels)==1422697,'site census')
        for dest,into in ((TARGET,self.pcs),(NORMAL,self.other)):
            for m in re.finditer(rb'^([^\n]+)\tstop\t'+hex(dest).encode()+rb'\tcall-thunk$',self.sites,re.M):into.append(int(m[1].split(b'\t',1)[0],16))
        self.imports,self.physical=self.identity();req(sorted(self.pcs+[0x81f6f7])==self.physical and len(self.pcs)==210 and len(self.other)==83 and sum(self.s(p).owner==0 for p in self.pcs)==4,'raw/typed census')
        gap=b'0x81f6af\t0x81f730\t129\t45e0702f39b1de9b99b58326fe84df7c61004c087b293ab49c70f7b6b6a43a2f\n';req(gap in pinned(self.base/'gaps.tsv',files['gaps.tsv']) and h(self.pe[0x81f6af-BASE:0x81f730-BASE])==gap[:-1].split(b'\t')[-1].decode(),'immutable raw gap')

    def owner(self,pc):
        j=bisect_right(self.spans,(pc,1<<32,1<<32))-1
        if j>=0 and self.spans[j][0]<=pc<=self.spans[j][1]:return self.spans[j][2]
        return 0

    @lru_cache(maxsize=24576)
    def s(self,p):
        j=bisect_left(self.labels,p);req(j<len(self.labels) and self.labels[j]==p,f'no label {p:#x}');off=self.off[j];line=self.sites[off:self.sites.index(b'\n',off)].split(b'\t');_,n,k,o,m,t,d,z=line
        s=Site(int(n),int(k),int(o or b'0',16),m.decode(),t.decode(),int(d or b'0',16),z.decode());req(self.owner(p)==s.owner==self.owner(p+s.size-1),'byte ownership mismatch');return s

    def prev(self,p):
        j=bisect_left(self.labels,p);return self.labels[j-1] if j else 0

    @lru_cache(maxsize=4)
    def band(self,b):
        r=self.index[b];lo=int(r['file_offset']);raw=gzip.decompress(self.gz[lo:lo+int(r['compressed_bytes'])]);w=int(r['widths_offset']);lines={}
        for line in raw.splitlines(keepends=True):
            va=int(line[1:line.index(b',')]);n=line.count(b'["space",');lines[va]=(line,self.w[w:w+n]);w+=n
        req(w==int(r['widths_offset'])+int(r['widths_bytes']),'selector alignment');return lines

    @lru_cache(maxsize=24576)
    def ir(self,p):
        s=self.s(p);line,w=self.band(p&~65535)[p];pc,size,m,ops=json.loads(line);req((pc,size,m,len(ops))==(p,s.size,s.mnemonic,s.count),'W22 type/label mismatch');return Inst(self.pe[p-BASE:p-BASE+size],ops,w,line)

    def identity(self):
        b=self.pe; nt=unpack_from('<I',b,60)[0]; req(b[nt:nt+4]==b'PE\0\0' and unpack_from('<H',b,nt+4)[0]==0x14c and unpack_from('<H',b,nt+24)[0]==0x10b and unpack_from('<I',b,nt+52)[0]==BASE,'PE32 image')
        n=unpack_from('<H',b,nt+6)[0];t=nt+24+unpack_from('<H',b,nt+20)[0];sections=[]
        for i in range(n):
            off=t+40*i;vlen,rva,lenraw,raw=unpack_from('<4I',b,off+8);sections.append((b[off:off+8].rstrip(b'\0'),rva,raw,min(vlen,lenraw)))
        def file(rva):
            matches=[src+rva-start for _,start,src,n in sections if start<=rva<start+n];req(len(matches)==1,'section');return matches[0]
        start=unpack_from('<I',b,nt+128)[0];off=file(start);found=[]
        while True:
            ilt,_,_,name,iat=unpack_from('<5I',b,off)
            if not name:break
            def nameat(rva,skip=0):
                x=file(rva)+skip;return b[x:b.index(0,x)]
            if nameat(name)==b'd3dx9_36.dll':
                j=0
                while (hint:=unpack_from('<I',b,file(ilt+4*j))[0]):
                    if not hint>>31 and nameat(hint,2)==b'D3DXMatrixMultiply':
                        req(BASE+iat+4*j==SLOT and unpack_from('<I',b,file(iat+4*j))[0]==hint,'IAT');found.append(dict(descriptor_file=hex(off),ilt=hex(BASE+ilt+4*j),hint=hex(BASE+hint)))
                    j+=1
            off+=20
        req(len(found)==1,'unique import');_,rva,f,length=next(s for s in sections if s[0]==b'.text');req(rva==f,'RVA/code alignment');i=self.ir(TARGET);req(self.s(TARGET)==Site(6,1,TARGET,'JMP','stop',0,'indirect-or-local-branch') and i.code==b'\xff\x25'+SLOT.to_bytes(4,'little') and i.ops==[['BRANCHIND',None,[['ram',SLOT,4]]]] and not i.widths,'FF25');calls=[]
        for m in re.finditer(b'\xe8',b[f:f+length-4]):
            x=f+m.start();p=BASE+x
            if p+5+unpack_from('<i',b,x+1)[0]==TARGET:calls.append(p)
        self.text=(f,length);return found,calls


def call(p,t,i):
    req(i.code==b'\xe8'+(t-p-5).to_bytes(4,'little',signed=True) and i.widths==b'\x08' and i.ops==[['INT_SUB',ESP,[ESP,K(4)]],['STORE',None,[RAM,ESP,K(p+5)]],['CALL',None,[['ram',t,4]]]],'E8 graph')

def push(i):
    c=i.code
    if len(c)==1 and 0x50<=c[0]<=0x57: src=R((c[0]-0x50)*4);u=['unique',0x41500,4]
    elif c[0] in (0x68,0x6a) and len(c)==(5 if c[0]==0x68 else 2):src=K(int.from_bytes(c[1:],'little',signed=True)&0xffffffff);u=['unique',544512 if c[0]==0x68 else 543488,4]
    else:raise ValueError('nonliteral PUSH source')
    req(i.widths==b'\x08' and i.ops==[['COPY',u,[src]],['INT_SUB',ESP,[ESP,K(4)]],['STORE',None,[RAM,ESP,u]]],'PUSH width/graph');return src

def disp(c):
    if len(c)>=3 and c[0]==0x8d and c[1]&7==4 and c[2]==0x24 and c[1]>>6 in (1,2) and len(c)==(4 if c[1]>>6==1 else 7):return int.from_bytes(c[3:],'little',signed=True)
    return None

def lea(i):
    c=i.code;d=disp(c);req(d is not None and len(i.ops)==2 and not i.widths,'not an ESP LEA');u=i.ops[0][1];reg=R(4*((c[1]>>3)&7)); req(u[0]=='unique' and u[2]==4 and i.ops==[['INT_ADD',u,[K(d&0xffffffff),ESP]],['COPY',reg,[u]]],'LEA typed displacement');return reg,d

def mov(i):
    c=i.code; req(c[0] in (0x8b,0x89) and len(c)==2 and c[1]>=0xc0,'not a register MOV');d,s=R(4*((c[1]>>3)&7)),R(4*(c[1]&7));d,s=(d,s) if c[0]==0x8b else (s,d);req(i.ops==[['COPY',d,[s]]] and not i.widths,'register COPY');return d,s

def regbytes(x):return set(range(x[1],x[1]+x[2])) if x and x[0]=='register' else set()
FLAGS={0x200,0x202,0x204,0x206,0x207,0x20b};COND=set(range(0x1090,0x1094));EAX=set(range(4));VOL=set(range(4,12))|FLAGS|COND|{0x1200+64*j+k for j in range(8) for k in range(16)}

def refs(ops):
    read=set();kill=set()
    for _,d,ss in ops:
        for s in ss:
            a=regbytes(s)
            if a & set(range(0x280,0x284)):a |= FLAGS
            if a & {0x10a2,0x10a3}:a |= COND
            read |= a-kill
        kill |= regbytes(d)
    return read,kill

class Frame(NamedTuple):
    start:int; deltas:tuple; defs:tuple; pushes:tuple; copies:tuple; holds:tuple

def setup(g,p,target=TARGET):
    s=g.s(p);call(p,target,g.ir(p));req(s.kind=='stop' and s.target==target,'not exact stopped E8');own=s.owner;cur=p;need=defaultdict(list);ds=[None]*3;defs=[0]*3;pushes=[];copies=[];hold=[]
    if not own:return Frame(p,(),(),(),(),('unowned',))
    while len(pushes)!=3 or need:
        x=g.prev(cur);t=g.s(x)
        if x+t.size!=cur or t.owner!=own:hold.append('partition boundary '+hex(x));break
        if t.kind=='branch' and t.mnemonic=='MOVSD.REP' and t.target==x and len(pushes)==3:
            i=g.ir(x);rd,wr=refs(i.ops);cs=[(op[0],op[2][0]) for op in i.ops if op[0] in ('CBRANCH','BRANCH')]
            req(i.code==b'\xf3\xa5' and i.widths==b'\x04\x04' and cs==[('CBRANCH',['ram',x+2,4]),('BRANCH',['ram',x,4])] and wr==regbytes(R(4))|regbytes(R(24))|regbytes(R(28)),'unknown REP graph')
            if any(set(range(r,r+4))&wr for r in need):hold.append('REP writes outstanding source '+hex(x));break
            cur=x;continue
        if t.kind!='native':hold.append('prior '+t.kind+' '+hex(x));break
        i=g.ir(x);c=i.code
        if len(pushes)<3 and t.mnemonic=='PUSH':
            try:src=push(i)
            except ValueError as e: hold.append(str(e)+' '+hex(x));break
            j=len(pushes);pushes.append(x)
            if src[0]=='register' and src!=ESP:need[src[1]].append(j)
            else:defs[j]=x;hold.append(('immediate '+hex(src[1]) if src[0]=='const' else 'ESP not object')+' at '+hex(x))
        elif disp(c) is not None:
            reg,d=lea(i)
            for j in need.pop(reg[1],[]):ds[j]=d+4*len(pushes);defs[j]=x
        elif c[0] in (0x8b,0x89) and len(c)==2 and c[1]>=0xc0:
            d,src=mov(i)
            if d==ESP:hold.append('stack pivot '+hex(x));break
            if d[1] in need:
                idx=need.pop(d[1]);need[src[1]].extend(idx);copies.append((x,tuple(idx)))
        else:
            read,k=refs(i.ops)
            if k & set(range(16,20)):hold.append('unmatched ESP writer '+hex(x));break
            for r in list(need):
                if set(range(r,r+4))&k:
                    for j in need.pop(r):defs[j]=x;hold.append(f'arg{j} external or partial register definition {x:#x}:{c.hex()}')
            if len(pushes)<3 and any(op[0]=='STORE' for op in i.ops):
                # A separate local store cannot overwrite already pushed words iff its exact ESP-relative
                # location is above the entire already-pushed interval (at that historical ESP).
                stores=[op for op in i.ops if op[0]=='STORE']
                if c[0] in (0x89,0xf3) and len(stores)==1:
                    addr=stores[0][2][1];source=stores[0][2][2];adds=[op for op in i.ops if op[0]=='INT_ADD' and op[1]==addr];ok=bool(len(adds)==1 and adds[0][2][1]==ESP and adds[0][2][0][0]=='const' and 12<=adds[0][2][0][1]<0x10000 and source[2] in (1,2,4,8,16))
                else:ok=False
                if not ok:hold.append('unproved interleaved store '+hex(x));break
        cur=x
        if p-cur>256:hold.append('nonlocal unresolved source');break
    if not hold and p==0x50cd7f:
        # The repeat is before every argument PUSH. Demand positive definitions of *its*
        # incoming registers as well: literal count, source and destination, not a result
        # returned through EAX/ECX/EDX by the preceding stopped indirect instruction.
        req(cur==0x50cd6d and g.ir(0x50cd5d).code==b'\xb9\x10\x00\x00\x00' and g.ir(0x50cd5d).ops==[['COPY',R(4),[K(16)]]] and not g.ir(0x50cd5d).widths and lea(g.ir(0x50cd62))==(R(24),0xd4) and lea(g.ir(0x50cd69))==(R(28),0x54),'repeat definitions');cur=0x50cd5d
    if any(d is None for d in ds):hold.append('no full stack or typed heap authority')
    elif not alias(ds):hold.append('operand range or partial alias')
    return Frame(cur,tuple(ds),tuple(defs),tuple(pushes),tuple(copies),tuple(hold))

def alias(ds):return ds[1]!=ds[2] and all(12<=x<=0xffff and x%4==0 for x in ds) and all(a==b or abs(a-b)>=64 for a in ds for b in ds)

def prologue(g,o):
    req(g.ir(o).code==b'\x55' and push(g.ir(o))==R(20) and mov(g.ir(o+1))==(R(20),ESP),'no established EBP frame');req(g.ir(o+3).code==b'\x83\xe4\xf0' and ['INT_AND',ESP,[ESP,K(0xfffffff0)]] in g.ir(o+3).ops,'no aligned frame');x=o+6;alloc=None;save=[];hist=[]
    while x<o+176:
        s=g.s(x);i=g.ir(x);c=i.code; hist.append(x)
        if alloc is None and c[:2] in (b'\x81\xec',b'\x83\xec'):
            n=int.from_bytes(c[2:],'little',signed=True);req(n>0 and ['INT_SUB',ESP,[ESP,K(n)]] in i.ops,'reserve');alloc=(x,n)
        elif alloc and (s.kind!='native' or s.mnemonic=='PUSH' and (len(c)!=1 or c[0] not in (0x53,0x56,0x57) and not (c==b'\x50' and g.ir(g.prev(x)).code==b'\x33\xc4'))):break
        elif alloc and 16 in refs(i.ops)[1]:
            req(s.mnemonic=='PUSH','unclosed saved-register prefix');push(i);save.append(x)
        x+=s.size
    req(alloc is not None,'no positive local reserve');return dict(sub=alloc[0],bytes=alloc[1],saved=save,lo=12+4*len(save),hi=12+4*len(save)+alloc[1])


def incoming(g,frames):
    packets={}
    for p,f in frames.items():
        if not f.holds:
            end=p+5;own=g.s(p).owner
            while g.s(end).owner==own and g.s(end).kind=='native':end+=g.s(end).size
            end=max(end,p+5+g.s(p+5).size)
            for v in range(f.start,end):packets.setdefault(v,[]).append(p)
    hidden=defaultdict(list); owners={g.s(p).owner for p in frames if not frames[p].holds}; owner_of={k:o for lo,hi,o in g.spans if o in owners for k in range(lo,hi+1)}
    hits=defaultdict(set)
    def add(src,d,why):
        for p in packets.get(d,()):
            f=frames[p]
            if why=='ledger' and src==d and f.start<=src<p and g.s(src).mnemonic=='MOVSD.REP':continue
            if why in ('relative','ledger') and d==f.start and g.owner(src)==g.s(p).owner and g.s(src).kind=='branch' and g.s(src).target==d:continue
            if src is not None and why in ('return','dispatch-resume') and (src==p and d==p+5 or src+g.s(src).size==f.start==d):continue
            hits[p].add((why,src,d))
    for p in g.checkpoints:add(None,p,'checkpoint')
    for m in re.finditer(rb'^(0x[0-9a-f]+)\t\d+\t\d+\t[^\t]*\t[^\t]+\t[^\t]+\t(0x[0-9a-f]+)\t',g.sites,re.M):
        p,d=int(m[1],16),int(m[2],16);add(p,d,'ledger')
        if d in owner_of and owner_of.get(p)!=owner_of[d] and (p not in g.edges or g.edges[p]!=(d,p+5) or d!=owner_of[d]):hidden[owner_of[d]].append(('foreign-ledger',p,d))
    for p,(d,r) in g.edges.items():add(p,d,'dispatch-target');add(p,r,'dispatch-resume')
    for p,arms in g.switch.items():
        for d in arms:add(p,d,'switch-arm')
    for m in re.finditer(rb'(?=(..[\x40-\x8f]\0))',g.pe,re.S):
        d=int.from_bytes(m[1],'little'); add(m.start(),d,'file-u32')
        if d in owner_of:hidden[owner_of[d]].append(('file-u32',m.start(),d))
    st,n=g.text;b=g.pe;end=st+n
    for m in re.finditer(rb'[\x70-\x7f\xe0-\xe3\xe8\xe9\xeb\x0f]',b[st:end]):
        off=st+m.start();op=b[off];pc=BASE+off
        size=5 if op in (0xe8,0xe9) else 6 if op==0x0f and 0x80<=b[off+1]<=0x8f else 0 if op==0x0f else 2
        if not size:continue
        d=pc+size+int.from_bytes(b[off+(2 if size==6 else 1):off+size],'little',signed=True)
        if d not in packets and d not in owner_of and (op!=0xe8 or pc+5 not in packets):continue
        j=bisect_right(g.labels,pc)-1;prior=g.labels[j];inside=prior<pc<prior+g.s(prior).size
        if not inside:
            add(pc,d,'relative')
            if d in owner_of and owner_of.get(pc)!=owner_of[d] and (op!=0xe8 or pc not in g.edges or d!=owner_of[d] or g.edges[pc]!=(d,pc+5)):hidden[owner_of[d]].append(('foreign-relative',pc,d))
            if op==0xe8:
                if prior==pc:add(pc,pc+5,'return')
                else:add(pc,pc+5,'unlisted-return')
    return hits,hidden


def ret(i):
    c=i.code;req(c==b'\xc3' or len(c)==3 and c[0]==0xc2,'not a near return');extra=int.from_bytes(c[1:],'little');eip=R(0x284);req(i.ops==[['LOAD',eip,[RAM,ESP]],['INT_ADD',ESP,[ESP,K(4)]]]+([['INT_ADD',ESP,[ESP,K(extra)]]] if extra else [])+[['RETURN',None,[eip]]],'return width or cleanup');return extra

def suffix(g,p,permitted):
    # A monotone, byte-granular read-before-overwrite walk, not a value model. A selected
    # subsequent boundary must start another independent proof; no assumed nested return.
    todo=deque([(p+5,(),frozenset(VOL|EAX))]);seen=defaultdict(set);first=set();cuts=set();holds=set();joins=set();walk=[]
    while todo:
        v,stack,left=todo.popleft();live=left-seen[v,stack]
        if not live:continue
        if len(seen)>4096 or len(stack)>12:holds.add(('unclosed continuation',v));break
        seen[v,stack]|=live;s=g.s(v);walk.append(v)
        if s.kind=='stop' and v not in permitted:cuts.add((v,'stop',s.reason));continue
        if v in permitted and p==0x50cd7f and v==0x50cd94:
            # The only composition. Six native nodes, no flag/XMM/CC read and no input
            # from the first result, before the separately certified second stack frame.
            req(tuple(walk)==(0x50cd84,0x50cd8b,0x50cd8c,0x50cd90,0x50cd91,0x50cd93,0x50cd94) and not stack and not (live & (EAX|set(range(4,12)))) and setup(g,v).deltas==(0x60,0x60,0x120),'unclosed two-product chain');call(v,TARGET,g.ir(v));cuts.add((v,'certified-composition','fresh EAX and volatile bytes'));todo.append((v+5,(),frozenset(VOL|EAX)));continue
        if s.kind=='service' or v in permitted:
            # A following boundary is not a stop. Conservatively require a separately justified
            # service contract: no implicit volatile register arguments, flag inputs or XMM reads.
            holds.add(('reaches service with undischarged state',v));continue
        read,wr=refs(g.ir(v).ops)
        if live&read&VOL:holds.add(('observable volatile '+','.join(H(sorted(live&read&VOL))),v));continue
        if live&EAX&(read|wr):first.add((v,'read' if read&live&EAX else 'overwrite'))
        remain=frozenset(live-wr)
        if not remain:continue
        n=v+s.size
        if s.kind=='call':
            call(v,s.target,g.ir(v));req(g.edges.get(v)==(s.target,n),'missing caller edge');joins.add((v,s.target,n));todo.append((s.target,stack+(n,),remain))
        elif s.kind=='ret':
            ret(g.ir(v));parent=[stack[-1]-5] if stack else g.parents[s.owner];sub=stack[:-1] if stack else ()
            if not parent:holds.add(('no published caller for RET',v))
            for x in parent:
                if g.s(x).kind!='call' or g.edges[x]!=(s.owner,x+5) or g.s(x).owner!=g.s(x+5).owner:holds.add(('nonordinary return',x));continue
                call(x,s.owner,g.ir(x));joins.add((v,x,x+5));todo.append((x+5,sub,remain))
        elif s.kind in ('branch','native','switch'):
            d=(list(g.switch[v]) if s.kind=='switch' else ([n] if s.mnemonic!='JMP' else [])+([s.target] if s.kind=='branch' else []))
            for x in d:
                if g.owner(x)!=s.owner:holds.add(('foreign continuation',x));continue
                todo.append((x,stack,remain))
        else:holds.add(('unclassified '+s.kind,v))
    return dict(first=sorted(first),cuts=sorted(cuts),holds=sorted(holds),joins=sorted(joins),walk=sorted(set(walk)))


def projected_sink(g,p,goal):
    # Negative-only over-approximation. Show a path into a prior protected sink when
    # all *listed* product resumes are projected. No target is activated by the walk.
    q=deque([p+5]);prior={p+5:0};overlay=set(g.pcs+g.other)
    while q:
        v=q.popleft()
        if v==goal:
            a=[]
            while v:a.append(v);v=prior[v]
            return list(reversed(a))
        t=g.s(v);n=v+t.size;nexts=[]
        if t.kind=='native' or t.kind=='service' or v in overlay:nexts=[n]
        elif t.kind=='switch':nexts=g.switch[v]
        elif t.kind=='branch':nexts=[t.target]+([] if t.mnemonic=='JMP' else [n])
        elif t.kind=='call':nexts=[t.target,n]
        for d in nexts:
            if d not in prior and g.owner(d) and (d==t.target or g.owner(d)==t.owner):prior[d]=v;q.append(d)
    raise ValueError(f'missing negative witness {p:#x}->{goal:#x}')

# Following an already-held call neither proves its cleanup nor grants its effects.
# These independent, final source/contact proofs augment, never replace, the scope role veto.
BOUND={0x50cd7f:(0x50cae0,0x60,0x60,0xa0),0x50cd94:(0x50cae0,0x60,0x60,0x120),0x5693a1:(0x568ea0,0x50,0x50,0x90)}

def typed_arrivals(g,frames):
    # Search all compressed members for any operand equal to a byte of a final packet.
    # Parse each matched instruction once; the exporter never places its own row PC
    # inside a varnode. Parent, packet-start, own-return and REP cases are disjoint.
    wanted=defaultdict(set)
    for p in BOUND:
        f=frames[p];v=p+5
        while g.s(v).kind=='native':v+=g.s(v).size
        for d in range(f.start,v):wanted[d].add(p)
    targets=b'|'.join(str(v).encode() for v in sorted(wanted));pat=re.compile(rb'\["(?:const|ram)",(?:'+targets+rb'),');hits=defaultdict(list);count=0
    for band,r in g.index.items():
        lo=int(r['file_offset']);raw=gzip.decompress(g.gz[lo:lo+int(r['compressed_bytes'])]);count+=raw.count(b'\n');end=0
        for match in pat.finditer(raw):
            if match.start()<end:continue
            st=raw.rfind(b'\n',0,match.start())+1;end=raw.index(b'\n',match.end())+1;q,n,m,ops=json.loads(raw[st:end])
            for op,d,args in ops:
                for cell in [d,*args]:
                    if not cell or cell[0] not in ('const','ram') or cell[1] not in wanted:continue
                    addr=cell[1]
                    for p in wanted[addr]:
                        f=frames[p];kind=None
                        if op=='STORE' and args==[RAM,ESP,K(q+n)] and m=='CALL' and addr==q+n and (addr==f.start or q==p):kind='preceding-or-own saved resume'
                        elif m=='MOVSD.REP' and f.start<=q<p and ((op=='CBRANCH' and addr==q+n) or (op=='BRANCH' and addr==q)):kind='internal REP edge'
                        elif (p,q,addr)==(0x50cd7f,0x50cd41,f.start) and op=='CBRANCH' and args==[['ram',0x50cd5d,4],['register',518,1]] and g.s(q).owner==g.s(p).owner and g.s(q).target==addr and g.ir(q).code==bytes.fromhex('741a'):kind='same-owner branch to first definition only'
                        req(kind is not None,f'foreign typed arrival {q:#x}->{addr:#x}: {op}');hits[p].append((hx(q),hx(addr),kind))
    req(count==1422697,'full typed census');return hits


def rejected_nonlocals(g):
    # None of these positive histories supplies a live-allocation identity. They are
    # rejection evidence for every nonlocal matrix row left by the separate role audit.
    p=0x510f81;x=0x510f6e;call(x,0x5a74f0,g.ir(x));req(g.edges[x]==(0x5a74f0,x+5),'getter edge');req(g.ir(0x5a7542).code==bytes.fromhex('b88029a600') and g.ir(0x5a7542).ops==[['COPY',R(0),[K(0xa62980)]]] and ret(g.ir(0x5a7556))==0,'fixed address return');v=0x5a7547
    while v<0x5a7556:req(not refs(g.ir(v).ops)[1]&EAX,'overwritten literal');v+=g.s(v).size
    req(g.ir(x+5).code==bytes.fromhex('05e0000000') and ['INT_ADD',R(0),[R(0),K(0xe0)]] in g.ir(x+5).ops and push(g.ir(0x510f78))==R(0),'right receiver field');out={hx(p):dict(reason='normal return branch supplies fixed 0xa62980 + 0xe0; not a live allocation',windows=[window(g,0x5a7542,0x5a7556),window(g,x,p)])}
    for p,owner,src,off,last,issuer,load in [(0x58a414,0x58a360,0x58a371,0x4100,0x58a3f7,0x4a34ba,0x4a348a),(0x58a564,0x58a4b0,0x58a4c1,0x4140,0x58a547,0x4a354a,0x4a351a)]:
        req(mov(g.ir(src))==(R(12),R(4)) and ['INT_ADD',R(12),[R(12),K(off)]] in g.ir(last).ops and push(g.ir(last+6))==R(12),'unbacked receiver field');req(g.ir(load).code==bytes.fromhex('8b38') and ['LOAD',['unique',94720,4],[RAM,R(0)]] in g.ir(load).ops and mov(g.ir(issuer-2))==(R(4),R(28)) and issuer in g.parents[owner],'parent loaded receiver');call(issuer,owner,g.ir(issuer));out[hx(p)]=dict(reason='incoming receiver copied to EBX and offset to a field; parent loads receiver from another pointer; allocation/field ownership not established',windows=[window(g,src,src),window(g,last,p),window(g,load,load),window(g,issuer-2,issuer)],parents=H(g.parents[owner]),out_left_delta=hx(0x2c),right_field=hx(off))
    req(mov(g.ir(0x59df3c))==(R(12),R(4)) and g.ir(0x59dfa1).code==bytes.fromhex('8d4320') and g.ir(0x59dfa1).ops[0][2]==[R(12),K(32)] and mov(g.ir(0x586a63))==(R(4),R(24)) and mov(g.ir(0x5869db))==(R(24),R(4)) and g.parents[0x59df10]==[0x586a65],'unbacked nested receiver');call(0x586a65,0x59df10,g.ir(0x586a65));out['0x59dfaa']=dict(reason='EBX+0x20 left from incoming ECX; sole parent passes ESI, itself borrowed receiver, across other calls; no object receipt',out_right_delta='0x30',windows=[window(g,0x5869db,0x5869db),window(g,0x586a62,0x586a65),window(g,0x59df3c,0x59df3c),window(g,0x59df8d,0x59dfaa)])
    return out


def final_packet(g,p,f):
    o,*ds=BOUND[p];req(tuple(ds)==f.deltas and o==g.s(p).owner,'bad final operand tuple');bs=g.s(g.prev(f.start));prev=g.prev(f.start);req(prev+bs.size==f.start and bs.kind=='stop' and bs.owner==o,'predecessor unresolved transfer');par=g.parents[o];req(par==([0x4c5545] if o==0x50cae0 else [0x56a662,0x56d9f3]),'issuer provenance');issuers=[]
    for x in par:
        s=g.s(x);call(x,o,g.ir(x));req(s.kind=='call' and s.target==o and g.edges[x]==(o,x+5) and g.s(x+5).owner==s.owner,'issuer join');issuers.append(window(g,x,x+5))
    first={0x50cd7f:0x50cd8c,0x50cd94:0x50cd99,0x5693a1:0x5693a6}[p];r,k=lea(g.ir(first));priorpush=4 if p==0x50cd7f else 0;req(k+12-priorpush==ds[0],'post-cleanup first output re-address');use={0x50cd7f:0x50cd90,0x50cd94:0x50cd9d,0x5693a1:0x56945e}[p];req(push(g.ir(use))==r,'consumer address PUSH');
    if p==0x5693a1:
        req(g.s(0x5693aa).target==0x569456 and g.ir(0x5693aa).ops==[['BRANCH',None,[['ram',0x569456,4]]]] and lea(g.ir(0x569456))==(R(8),0x114) and push(g.ir(0x56945d))==R(8),'preserved output reference after JMP')
    bounds=prologue(g,o);return dict(conditional_after_stop=hx(prev),reason=bs.reason,never_assume_prior_cleanup=True,issuer_windows=issuers,prologue=window(g,o,bounds['saved'][-1]),first_output_reference=[hx(first),hx(k),'ESP+12 since success, less '+hx(priorpush)+' subsequently pushed'],first_output_push=hx(use),output_register=hx(r[1]))


def row(p,o,d):
    return ('\t'.join((*H((p,o,p+5,TARGET,SLOT)),'matrix_product',*H(d)))+'\n').encode('ascii')

def selected(raw,pin,g,frames,allow):
    req(h(raw)==pin and raw.startswith(HEAD),'approval pin/header');sel={}
    for line in raw[len(HEAD):].splitlines(keepends=True):
        fields=line[:-1].split(b'\t');req(len(fields)==9 and line.endswith(b'\n'),'approval fields');nums=[int(x,16) for x in fields[:5]+fields[6:]];p,o,r,t,slot,*ds=nums;svc=fields[5];req(line==('\t'.join((*H(nums[:5]),svc.decode(),*H(ds)))+'\n').encode() and all(0<=x<=0xffffffff for x in nums) and not any(x>=p for x in sel),'noncanonical approval')
        req(r==p+5 and o and g.s(p).owner==o==g.s(r).owner,'owner or resume')
        req(svc==b'matrix_product' and p in allow and line==row(p,o,frames[p].deltas),'held, unaudited family or wrong tuple '+hex(p))
        req(g.s(p).kind=='stop' and g.s(p).target==t and g.s(p).reason=='call-thunk','baseline stop');call(p,t,g.ir(p));sel[p]=svc
    return sel

def project(g,sel):
    sha=sha256();prev=0;svc=g.svc.splitlines(keepends=True);extra=[]
    for p,name in sel.items():
        ix=bisect_left(g.labels,p);off=g.off[ix];end=g.sites.index(b'\n',off)+1;original=g.sites[off:end];new=original.replace(b'\tstop\t',b'\tservice\t').replace(b'\tcall-thunk\n',b'\t\n');req(new!=original,'not stopped');sha.update(memoryview(g.sites)[prev:off]);sha.update(new);prev=end
        extra.append(hex(p).encode()+b'\t'+name+b'\td3dx9_36.dll!D3DXMatrixMultiply\n')
    sha.update(memoryview(g.sites)[prev:]);totals=defaultdict(int)
    for p in sel:totals[g.s(p).owner]+=1
    before=pinned(g.base/'functions.tsv',g.catalog['files']['functions.tsv']);count_sha=sha256();start=0
    for owner,drop in sorted(totals.items()):
        off=before.index(f'\n{owner:08x}\t'.encode(),start)+1;end=before.index(b'\n',off);field=before.rindex(b'\t',off,end)+1;n=int(before[field:end]);req(n>=drop,'stop accounting');count_sha.update(memoryview(before)[start:field]);count_sha.update(str(n-drop).encode());start=end
    count_sha.update(memoryview(before)[start:]);return {'sites.tsv':sha.hexdigest(),'services.tsv':h(svc[0]+b''.join(sorted(svc[1:]+extra,key=lambda x:int(x.split(b'\t',1)[0],16)))),'functions.tsv':count_sha.hexdigest()}

def window(g,st,last):
    lines=sha256();bits=bytearray();pcs=[];v=st
    while v<=last:
        i=g.ir(v);lines.update(i.line);bits+=i.widths;pcs.append(v);v+=len(i.code)
    req(pcs and pcs[-1]==last,'graph window end');return dict(first=hx(st),last=hx(last),size=v-st,count=len(pcs),bytes_sha=h(memoryview(g.pe)[st-BASE:v-BASE]),typed_sha=lines.hexdigest(),widths=bits.hex())

def run(a):
    g=Graph(a);frames={p:setup(g,p) for p in g.pcs};hits,hidden=incoming(g,frames);local={p for p,f in frames.items() if not f.holds};allow=set();caps={};details={}
    for p,f in frames.items():
        o=g.s(p).owner;reasons=list(f.holds);de=dict(owner=hx(o),first=hx(f.start),pushes=H(f.pushes),defs=H(f.defs),copies=[[hx(x),list(js)] for x,js in f.copies],deltas=[None if d is None else hx(d) for d in f.deltas]);details[hx(p)]=de
        if not reasons:
            de['window']=window(g,f.start,p+5);de['callers']=H(g.parents[o]);de['arrivals']=[[k,hx(x) if x is not None else '-',hx(v)] for k,x,v in sorted(hits[p],key=str)]
            if hits[p]:reasons.append('exterior arrival')
            if not g.parents[o]:reasons.append('no ordinary caller authority')
            de['owner_exposures']=[[k,hx(x),hx(v)] for k,x,v in hidden[o]]
            if hidden[o]:reasons.append('foreign or materialized owner ingress')
            try:
                if o not in caps:caps[o]=prologue(g,o)
                bound=caps[o];de['nominal_bounds']=dict(sub=hx(bound['sub']),reserve=hx(bound['bytes']),saves=H(bound['saved']),lo=hx(bound['lo']),hi=hx(bound['hi']));req(all(bound['lo']<=v and v+64<=bound['hi'] for v in f.deltas),'nominal range excludes operand')
            except ValueError as e:reasons.append(str(e))
            su=suffix(g,p,set());de['continuation']={'cuts':[[hx(v),k,z] for v,k,z in su['cuts']],'first_eax':[[hx(v),k] for v,k in su['first']],'holds':[[k,hx(v)] for k,v in su['holds']],'joins':[H(j) for j in su['joins']],'visited':len(su['walk'])}
            reasons.extend(k+' '+hx(v) for k,v in su['holds'])
        if not reasons and p in (0x5111ff,0x511463):
            de['projected_protected_path']=H(projected_sink(g,p,0x694bf4));reasons.append('projected protected frame contact')
        if not reasons:
            req(p in BOUND,'unexpected tentative witness: review required '+hex(p));de['authority']=final_packet(g,p,f);allow.add(p)
        de['holds']=reasons
    req(allow==BOUND.keys(),'final upper bound changed')
    whole_arrivals=typed_arrivals(g,frames)
    for p in allow:details[hx(p)]['typed_packet_arrivals']=whole_arrivals[p]
    for key,e in rejected_nonlocals(g).items():details[key]['negative_provenance']=e
    selection=None;projection=None
    if a.approved or a.approved_sha or a.post:
        req(a.approved and a.approved_sha,'explicit approval and SHA needed');selection=selected((a.root/a.approved).read_bytes(),a.approved_sha,g,frames,allow)
        for p in selection:
            if p in frames:
                su=suffix(g,p,set(selection));req(not su['holds'], 'selected continuation '+hex(p)+': '+str(su['holds']));details[hx(p)]['selected_suffix']={'cuts':[[hx(v),k,z] for v,k,z in su['cuts']],'walk':H(su['walk'])}
        projection=project(g,selection)
        if a.post:
            post=a.root/a.post;co=json.loads((post/'generated.json').read_bytes())
            if not selection:req(co==g.catalog,'nonidentity empty post catalog')
            def fixed(names):return {k for k in names if k.startswith('operations/') or k in ('program.cpp','gaps.tsv','unlisted.bin','switches.tsv')}
            frozen=fixed(g.catalog['files']);req(frozen==fixed(co['files']),'changed immutable graph membership')
            for name,digest in {**projection,**{k:g.catalog['files'][k] for k in frozen}}.items():
                req(co['files'].get(name)==digest,'post catalog '+name);pinned(post/name,digest)
            if selection:req(co['inputs']['compiler'].get('runs/sho-matrix-product-913311e/approved.tsv')==a.approved_sha,'post approval pin')
    if a.emit:
        a.emit.mkdir(parents=True,exist_ok=True);products={'local.tsv':local,'proposed.tsv':allow}
        for name,ps in products.items():(a.emit/name).write_bytes(HEAD+b''.join(row(p,g.s(p).owner,frames[p].deltas) for p in sorted(ps)))
        (a.emit/'windows.tsv').write_bytes(b'pc\tfirst\tlast\n'+b''.join(f'{p:#x}\t{frames[p].start:#x}\t{p+5:#x}\n'.encode() for p in sorted(local)))
    return dict(baseline=a.baseline_sha,catalog=a.baseline_catalog_sha,physical=len(g.physical),unlisted_gap='0x81f6f7',listed=len(frames),orphan=[hx(p) for p in frames if not g.s(p).owner],import_identity=g.imports,all_local=H(sorted(local)),survive_local_checks=H(sorted(allow)),selected=None if selection is None else H(selection),projection=projection,post=bool(a.post),sites=details)


def controls():
    def fails(fn):
        try:fn()
        except ValueError:return True
        return False
    p=0x323450;t=0x411000;code=b'\xe8'+(t-p-5).to_bytes(4,'little',signed=True);ops=[['INT_SUB',ESP,[ESP,K(4)]],['STORE',None,[RAM,ESP,K(p+5)]],['CALL',None,[['ram',t,4]]]];i=Inst(code,ops,b'\x08',b'');call(p,t,i)
    req(fails(lambda:call(p,t,i._replace(widths=b'\x04'))) and fails(lambda:call(p,t,i._replace(ops=ops[:1]+[['STORE',None,[RAM,ESP,K(p+4)]]]+ops[2:]))),'stale selector/return accepted')
    req(alias((0x50,0x10,0x50)) and not alias((0x4c,0x10,0x4c)) and not alias((8,0x48,8)),'alias/argument boundary')
    rd,wr=refs([['COPY',['register',5,1],[['const',0,1]]],['COPY',R(0),[R(4)]]]);req(rd&VOL=={4,6,7} and 5 in wr,'CH/full ECX lane confusion')
    req(FLAGS<=refs([['COPY',R(0),[R(0x280)]]])[0] and COND<=refs([['COPY',R(0),[['register',0x10a2,2]]]])[0],'packed status aliases')
    class Invented:
        def __init__(self):self.nodes={};self.ins={};self.parents=defaultdict(list);self.switch={};self.edges={}
        def s(self,x):return self.nodes[x]
        def ir(self,x):return self.ins[x]
        def owner(self,x):return self.nodes[x].owner
        def prev(self,x):return max(k for k in self.nodes if k<x)
        def add(self,x,c,m,ops,w=b'',kind='native',d=0):
            self.nodes[x]=Site(len(c),len(ops),0x311000,m,kind,d,'synthetic');self.ins[x]=Inst(c,ops,w,b'');return x+len(c)
    def synthetic_frame(stale=False,immediate=False):
        g=Invented();v=0x311100;u=['unique',91648,4]
        def L(v,d,r):return g.add(v,bytes((0x8d,0x44+8*r,0x24,d)),'LEA',[['INT_ADD',u,[K(d),ESP]],['COPY',R(4*r),[u]]])
        def P(v,r):
            tmp=['unique',0x41500,4];return g.add(v,bytes([0x50+r]),'PUSH',[['COPY',tmp,[R(r*4)]],['INT_SUB',ESP,[ESP,K(4)]],['STORE',None,[RAM,ESP,tmp]]],b'\x08')
        v=L(v,112,2);v=P(v,2);v=L(v,36,0);v=P(v,0)
        if stale:v=g.add(v,b'\x8b\x45\x08','MOV',[['INT_ADD',u,[R(20),K(8)]],['LOAD',R(0),[RAM,u]]],b'\x04')
        if immediate:
            tmp=['unique',544512,4];v=g.add(v,b'\x68\x10\x11\x22\x33','PUSH',[['COPY',tmp,[K(0x33221110)]],['INT_SUB',ESP,[ESP,K(4)]],['STORE',None,[RAM,ESP,tmp]]],b'\x08')
        else:v=g.add(v,b'\x8b\xc8','MOV',[['COPY',R(4),[R(0)]]]);v=P(v,1)
        code=b'\xe8'+(t-v-5).to_bytes(4,'little',signed=True);g.add(v,code,'CALL',[['INT_SUB',ESP,[ESP,K(4)]],['STORE',None,[RAM,ESP,K(v+5)]],['CALL',None,[['ram',t,4]]]],b'\x08','stop',t);return setup(g,v,t)
    good=synthetic_frame();req(not good.holds and good.deltas==(44,44,124) and good.defs[0]==good.defs[1]!=good.defs[2],'PUSH-biased full LEAs');req(synthetic_frame(stale=True).holds and synthetic_frame(immediate=True).holds,'borrowed or immediate address substitution');req(not alias((40,104,104)),'source/source alias')
    g=Invented();base=0x313000;sw=base+5;arms=(sw+0x20,sw+0x42);g.add(sw,b'\x90','JMP',[],kind='switch');g.switch[sw]=arms
    for x in arms:g.add(x,b'\x90','CALL',[],kind='stop')
    g.add(sw+1,b'\x90','MOV',[['COPY',R(0),[R(4)]]]);r=suffix(g,base,set());req(not r['holds'] and {c[0] for c in r['cuts']}==set(arms),'switch fallthrough or missing arm');g.add(arms[1],b'\x90','MOV',[['COPY',R(0),[['register',0x1248,4]]]]);r=suffix(g,base,set());req(any('0x1248' in why and x==arms[1] for why,x in r['holds']),'skipped stale XMM lane')
    return dict(checks=['E8 selector','wrong saved PC','64-byte alias','argument overlap','partial register','packed FLAGS','packed FSW','PUSH-biased LEA/COPY','stale register','immediate is not local','source/source alias','no switch fallthrough','second-arm stale lane'])

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--root',type=Path,default=Path('.'));parser.add_argument('--baseline',type=Path);parser.add_argument('--baseline-sha');parser.add_argument('--baseline-catalog-sha');parser.add_argument('--approved',type=Path);parser.add_argument('--approved-sha');parser.add_argument('--post',type=Path);parser.add_argument('--emit',type=Path);parser.add_argument('--controls',action='store_true');a=parser.parse_args();print(json.dumps(controls() if a.controls else run(a),indent=2,sort_keys=True))
