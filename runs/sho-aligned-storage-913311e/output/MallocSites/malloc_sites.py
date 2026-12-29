"""Read-only static malloc collar proof. Inputs are bytes and metadata; no guest imports or execution."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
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

W22 = Path('runs/sho-script-owners-913311e/export')
W28 = Path('runs/sho-transcendentals-913311e')
EXE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
LIST = W22 / 'indexed/sho.text.jsonl.gz'
PINS = {EXE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
        W22/'functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
        LIST:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        Path(str(LIST)+'.widths'):'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
        Path(str(LIST)+'.registers.tsv'):'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
        W28/'INDEX.json':'69af891e205bd663a8fb76f0f3d777b22e8b849d3bfa74ea6b9f20834d7edff4',
        W28/'generated/sites.tsv':'f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93',
        W28/'generated/generated.json':'23fe5dcd456c40df6f88bffbb32dca73e116ee47e6954952d8350aefec7b8de1'}
SLOT = 0x8a45bc
NAME = 'MSVCR80.dll!malloc'
SERVICE = 'c_allocate'
CALL = b'\xff\x15' + struct.pack('<I', SLOT)
H = b'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup\n'
SH = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
BH = b'va\tservice\timport\n'
MAX = 16 * 1024 * 1024
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
PERMIT = 'runs/sho-aligned-storage-913311e/approved.tsv'


def need(ok, why):
    if not ok:
        raise ValueError(why)


def sha(data): return hashlib.sha256(data).hexdigest()


def pin(path, expected):
    b = path.read_bytes()
    need(sha(b) == expected, 'digest: ' + str(path))
    return b


def fields(line): return line.rstrip(b'\r\n').split(b'\t')

def canonical(s):
    n = int(s, 16)
    need(0 < n <= 0xffffffff and hex(n) == s, 'noncanonical positive u32: '+s)
    return n


def tsv(header, rows):
    return header + b''.join(('\t'.join(row)+'\n').encode('ascii') for row in rows)


def occurs(blob, pat):
    p = -1
    while (p := blob.find(pat, p+1)) != -1:
        yield p


class PE:
    def __init__(self,b):
        self.b=b
        nt,=struct.unpack_from('<I',b,60); opt=nt+24
        need(b[:2]==b'MZ' and b[nt:nt+6]==b'PE\0\0L\x01' and b[opt:opt+2]==b'\x0b\x01','PE32 i386')
        self.base,=struct.unpack_from('<I',b,opt+28)
        self.dirs=opt+96; self.entry=self.base+struct.unpack_from('<I',b,opt+16)[0]
        n,=struct.unpack_from('<H',b,nt+6); loc=opt+struct.unpack_from('<H',b,nt+20)[0]
        self.secs=[]
        for p in range(loc,loc+40*n,40):
            name,vsize,vr,rawsize,off=struct.unpack_from('<8sIIII',b,p)
            flags,=struct.unpack_from('<I',b,p+36)
            self.secs.append((name.rstrip(b'\0').decode(),self.base+vr,min(vsize,rawsize),off,flags))
        code=[s for s in self.secs if s[4]&0x20000000]
        need(len(code)==1 and code[0][0]=='.text' and code[0][4]>>29==3,'unique RX code')
        self.code=code[0]

    def span(self,va,n,sec=None):
        hit=[s for s in self.secs if s[1]<=va and va+n<=s[1]+s[2]]
        need(n>0 and len(hit)==1 and (sec is None or hit[0][0]==sec),f'unmapped {va:#x}+{n}')
        _,base,_,off,_=hit[0]; i=off+va-base
        need(i+n<=len(self.b),'truncated PE section')
        return self.b[i:i+n]

    def offloc(self,p):
        return next(((name,base+p-off) for name,base,n,off,_ in self.secs if off<=p<off+n),('file',p))

    def read32(self,va,sec=None): return int.from_bytes(self.span(va,4,sec),'little')

    def string(self,rva):
        va=self.base+rva; n=0
        while n<256 and self.span(va+n,1,'.rdata')!=b'\0': n+=1
        need(0<n<256,'bad named import'); return self.span(va,n,'.rdata').decode('ascii')

    def provider(self):
        r,n=struct.unpack_from('<II',self.b,self.dirs+8); hits=[]; terminated=False
        for off in range(0,n,20):
            desc=self.base+r+off
            ilt,time,chain,dll,iat=struct.unpack('<IIIII',self.span(desc,20,'.rdata'))
            if not any((ilt,time,chain,dll,iat)):
                terminated=True; break
            need(ilt and iat,'missing lookup table'); i=0
            while (hint:=self.read32(self.base+ilt+4*i,'.rdata')):
                va=self.base+iat+4*i
                if va==SLOT:
                    need(time==chain==0 and hint<0x80000000 and self.read32(va,'.rdata')==hint,'bound/ordinal or inconsistent malloc slot')
                    hits.append((self.string(dll)+'!'+self.string(hint+2),hex(desc),hex(self.base+ilt+4*i),hex(self.base+hint)))
                i+=1
        need(terminated and len(hits)==1 and hits[0][0]==NAME,'not unique named malloc provider')
        return hits[0]

    def roots(self):
        yield 'PE.entry',self.entry
        u=lambda i:struct.unpack_from('<I',self.b,i)[0]
        need(not u(self.dirs) and not u(self.dirs+3*8),'unreviewed PE export/exception directory')
        cfg=self.base+u(self.dirs+10*8); need(self.read32(cfg)>=72,'load-config extent')
        table,n=struct.unpack('<II',self.span(cfg+64,8));
        for (r,) in struct.iter_unpack('<I',self.span(table,n*4)):
            yield 'PE.handler-RVA',self.base+r
        tls=self.base+u(self.dirs+9*8); table=self.read32(tls+12)
        if table:
            while (v:=self.read32(table)):
                yield 'PE.TLS-table',v; table+=4


def reg(off): return ['register',off,4]
def flag(off): return ['register',off,1]
def tmp(off,n=4): return ['unique',off,n]
def c(x,n=4): return ['const',x,n]
def ram(x): return ['ram',x,4]
def op(name,d,*inputs): return [name,d,list(inputs)]
SPACE=['space','ram',0]; SP=reg(16); EAX=reg(0); ESI=reg(24); FOUR=c(4)
DOWN=op('INT_SUB',SP,SP,FOUR)


def flags(x):
    a,b,k=tmp(301056),tmp(301312,1),tmp(301568,1)
    return [op('INT_SLESS',flag(519),x,c(0)),op('INT_EQUAL',flag(518),x,c(0)),op('INT_AND',a,x,c(255)),
            op('POPCOUNT',b,a),op('INT_AND',k,b,c(1,1)),op('INT_EQUAL',flag(514),k,c(0,1))]


def push_ir(n,short):
    t=tmp(543488 if short else 544512)
    return [op('COPY',t,c(n)),DOWN,op('STORE',None,SPACE,SP,t)]


def call_ir(resume):
    t=tmp(388864)
    return [op('COPY',t,ram(SLOT)),DOWN,op('STORE',None,SPACE,SP,c(resume)),op('CALLIND',None,t)]


CLEAN=[op('INT_CARRY',flag(512),SP,FOUR),op('INT_SCARRY',flag(523),SP,FOUR),op('INT_ADD',SP,SP,FOUR)]+flags(SP)
T=tmp(673280)
TEST=[op('COPY',flag(512),c(0,1)),op('COPY',flag(523),c(0,1)),op('INT_AND',T,EAX,EAX)]+flags(T)
A,B=tmp(404736),tmp(405248)
CMP=[op('COPY',A,reg(12)),op('INT_LESS',flag(512),EAX,A),op('INT_SBORROW',flag(523),EAX,A),op('INT_SUB',B,EAX,A)]+flags(B)
ADDR,WORD=tmp(26112),tmp(41728)
STORE=[op('INT_ADD',ADDR,ESI,c(12)),op('COPY',WORD,EAX),op('STORE',None,SPACE,ADDR,WORD)]
USES={bytes.fromhex('85c0'):('TEST',TEST,b'','full-dword EAX self-test'),
      bytes.fromhex('3bc3'):('CMP',CMP,b'','full-dword EAX comparison with preserved EBX'),
      bytes.fromhex('89460c'):('MOV',STORE,b'\x04','retain full EAX word at preserved ESI+12')}


@dataclass
class Row:
    pc:int; n:int; k:int; owner:int; m:str; kind:str; target:int; why:str; code:bytes
    ops:list|None=None; widths:bytes=b''
    @property
    def end(self): return self.pc+self.n
    @property
    def native(self): return (self.kind,self.target,self.why)==('native',0,'')


def row(vals,pe):
    v,n,k,owner,m,kind,t,why=vals
    pc=int(v,16); n=int(n)
    return Row(pc,n,int(k),int(owner,16) if owner else 0,m.decode(),kind.decode(),int(t,16) if t else 0,why.decode(),pe.span(pc,n,'.text'))


def exact(r,m,ops,widths):
    need((r.m,r.k,r.ops,r.widths)==(m,len(ops),ops,widths),f'{r.pc:#x} {m} typed graph/count/width')


def size_of(p):
    b=p.code
    need((len(b),b[:1]) in ((2,b'\x6a'),(5,b'\x68')),'no adjacent exact signed literal push')
    size=int.from_bytes(b[1:],'little',signed=True)
    need(0<size<=MAX,'nonpositive or oversize literal')
    return size


def prove(win):
    need(len(win)==4,'incomplete collar')
    p,q,r,u=win
    need(all(z.end==v.pc for z,v in zip(win,win[1:])),'gap between collar rows')
    need(q.owner and all(z.owner==q.owner for z in win),'owner break or orphan')
    need(q.code==CALL and (q.kind,q.target,q.why)==('stop',0,'import:'+NAME),'not exact stopped FF15 malloc')
    need(p.native and r.native and u.native,'non-native collar row')
    size=size_of(p); exact(p,'PUSH',push_ir(size,len(p.code)==2),b'\x08'); exact(q,'CALL',call_ir(q.end),b'\x08')
    need(r.code==b'\x83\xc4\x04','cleanup not 83c404 at pc+6'); exact(r,'ADD',CLEAN,b'')
    need(u.code in USES,'no qualified full EAX use immediately after cleanup')
    m,ops,widths,role=USES[u.code]; exact(u,m,ops,widths)
    return (hex(q.pc),hex(q.owner),hex(r.pc),hex(SLOT),SERVICE,hex(p.pc),hex(size),'',hex(r.pc)),role


def ownership(b):
    spans=[]; entries={}
    for l in b.splitlines()[1:]:
        ent,_,th,_,count,rgs=fields(l); e=int(ent,16); total=0
        need(e not in entries and th in (b'0',b'1'),'duplicate or unclassified owner'); entries[e]=th==b'0'
        for rg in rgs.split(b';'):
            lo,hi=map(lambda a:int(a,16),rg.split(b'-')); total+=hi+1-lo; spans.append((lo,hi+1,e))
        need(total==int(count),'owner body geometry')
    spans.sort(); need(all(a[1]<=b[0] for a,b in zip(spans,spans[1:])),'overlapping owner ranges')
    return spans,[s[0] for s in spans],entries


def local_inventory(blob,pe):
    # Discover from the named W28/successor ledger; retain contiguous rows, not a nearest push search.
    stream=io.BytesIO(blob); need(stream.readline()==SH,'site header'); windows={}; prev=None; tail=None
    for line in stream:
        if tail is not None:
            tail.append(row(fields(line),pe))
            if len(tail)==4: tail=None
        if line.rstrip(b'\r\n').endswith(b'!malloc'):
            q=row(fields(line),pe); p=row(fields(prev),pe); tail=windows[q.pc]=[p,q]
        prev=line
    return windows


class Ingress:
    def __init__(self,local):
        self.at={}; self.win=local; self.holds=defaultdict(set); self.events=defaultdict(list)
        for q,win in local.items():
            p,_,_,u=win
            for v in range(p.pc,u.end):
                need(v not in self.at,'overlapping independent malloc collars'); self.at[v]=q

    def event(self,kind,src,dst,own=False,embedded=False):
        q=self.at.get(dst)
        if q is None: return
        p,_,r,_=self.win[q]
        if embedded: verdict='non-label bytes'
        elif dst==p.pc: verdict='producer head'
        elif own and src==q and dst==r.pc: verdict='own call resume'
        else:
            verdict='interior arrival'; self.holds[q].add((kind,src,dst))
        self.events[q].append([kind,hex(src),hex(dst),verdict])


FLOWPAT=re.compile(rb'^\[(\d+),(\d+),"([^"]+)",\[')
ROLEPAT=re.compile(rb'^case (0x[0-9a-f]+):\n// guest (0x[0-9a-f]+) size=(\d+) ops=(\d+) kind=(\w+)\n',re.M)
EDGE=re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},')
BLOCK=re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(?:fn|part|orphan)_[0-9a-f]{8}\},')


def preliminary(windows):
    collars={}; reasons={}
    for pc,win in windows.items():
        p,q,r,u=win
        try:
            need(q.m=='CALL','named import-value alias (not a call)'); need(q.code==CALL,'not FF15 of the malloc IAT')
            need(p.end==pc,'gap before call'); size_of(p); need(r.pc==q.end and r.code==bytes.fromhex('83c404'),'delayed or absent exact cleanup at resume')
            need(r.end==u.pc and u.code in USES,'no immediate qualified full result consumer')
        except ValueError as e: reasons[pc]=str(e)
        else: collars[pc]=win
    return collars,reasons


def iter_index(siteblob,packed,widths,pe,collars,arrival,probeowners):
    # Global ledger/listing and effective selector alignment. Decode only operand-bearing references or local witnesses.
    s=io.BytesIO(siteblob); need(s.readline()==SH,'site header')
    start,ncode=pe.code[1:3]; geometry=bytearray(ncode); nrows=ns=last=total=0; masks=[bytes(range(1,n+1)) for n in range(16)]
    hits={v.pc:v for w in collars.values() for v in w}; got=set(); allrows={}; alias=[]
    slotpat=b'['+b'"ram",'+str(SLOT).encode()+b','; constpat=b'["const",'+str(SLOT).encode()+b','
    # Windows contain a few dozen addresses; the alternation skips all irrelevant JSON operands in C.
    keys=b'|'.join(str(v).encode() for v in sorted(arrival.at)); narrow=re.compile(rb'\["(?:ram|const)",('+keys+rb'),\d+\]') if keys else None
    with gzip.GzipFile(fileobj=io.BytesIO(packed)) as source:
        for line,jline in itertools.zip_longest(s,source):
            need(line is not None and jline is not None,'ledger/list length')
            v,num,k,o,m,kind,t,why=fields(line); pc=int(v,16); n=int(num); end=pc+n; i=pc-start
            h=FLOWPAT.match(jline); need(h and (int(h[1]),int(h[2]),h[3])==(pc,n,m) and 0<=i and end<=start+ncode and last<=pc and 1<=n<16,'ledger/list geometry')
            geometry[i:i+n]=masks[n]; last=end; nrows+=1; total+=int(k)
            old=ns; ns+=jline.count(b'["space",'); owner=int(o,16) if o else 0
            if t: arrival.event('ledger.target',pc,int(t,16))
            if m==b'CALL': arrival.event('ledger.return',pc,end,own=True)
            found=hits.get(pc); have_slot=slotpat in jline or constpat in jline
            if found or owner in probeowners or have_slot or (narrow and narrow.search(jline)):
                _,_,_,ops=json.loads(jline); need(len(ops)==int(k),'op count'); sw=widths[old:ns]
                if owner in probeowners: allrows[pc]=Row(pc,n,int(k),owner,m.decode(),kind.decode(),int(t,16) if t else 0,why.decode(),pe.span(pc,n,'.text'),ops,sw)
                if found: found.ops=ops; found.widths=sw; got.add(pc)
                for idx,(tag,d,inputs) in enumerate(ops):
                    for pos,node in enumerate([d,*inputs]):
                        if node and node[0] in ('ram','const'):
                            value=node[1]
                            if value==SLOT: alias.append([hex(pc),m.decode(),kind.decode(),tag,'dst' if pos==0 else 'in'+str(pos-1),node])
                            if value in arrival.at:
                                own=found is not None and found.pc in collars and ops==call_ir(end) and idx==2 and pos==3
                                arrival.event('IR.'+tag,pc,value,own=own)
    need(got==set(hits) and (nrows,total,ns)==(1422697,6214283,len(widths)),'incomplete role or width coverage')
    return geometry,alias,allrows


def relative(b,i):
    op=b[i]; j=i+1
    if op in (0xe8,0xe9): w=4
    elif op==0x0f and j<len(b) and 0x80<=b[j]<=0x8f: j+=1; w=4
    elif 0x70<=op<=0x7f or 0xe0<=op<=0xe3 or op==0xeb: w=1
    else: return None
    if j+w>len(b): return None
    return j+w-i,int.from_bytes(b[j:j+w],'little',signed=True)


PREFIX=frozenset(bytes.fromhex('f2 f3 2e 36 3e 26 64 65 66 67'))


def call_encoding(raw,i):
    """Size of a near/far CALL at a candidate byte boundary (including operand/address-size prefixes)."""
    p=i; operand16=addr16=False
    while p<len(raw) and p-i<15 and raw[p] in PREFIX:
        operand16|=raw[p]==0x66; addr16|=raw[p]==0x67; p+=1
    if p>=len(raw): return 0
    opcode=raw[p]; p+=1
    if opcode==0xe8: p+=2 if operand16 else 4
    elif opcode==0x9a: p+=4 if operand16 else 6
    elif opcode==0xff and p<len(raw):
        mod,extension,rm=raw[p]>>6,(raw[p]>>3)&7,raw[p]&7; p+=1
        if extension not in (2,3) or (extension==3 and mod==3): return 0
        if mod!=3:
            if addr16: p+=(2 if rm==6 else 0,1,2)[mod]
            else:
                if rm==4:
                    if p>=len(raw): return 0
                    rm=raw[p]&7; p+=1
                p+=(4 if rm==5 else 0,1,4)[mod]
    else: return 0
    return p-i if p<=len(raw) and p-i<=15 else 0


def pe_references(pe,arrival,geometry,labels,owners):
    start,ncode=pe.code[1:3]; raw=pe.span(start,ncode); owner_words=defaultdict(list)
    # All offsets in all file sections, including overlapping unaligned words and file-only bytes.
    for va in arrival.at.keys()|owners:
        for off in occurs(pe.b,struct.pack('<I',va)):
            sec,src=pe.offloc(off); arrival.event('PE.word.'+sec,src,va)
            if va in owners: owner_words[va].append([sec,hex(src)])
    for kind,dst in pe.roots(): arrival.event(kind,dst,dst)
    # Every near Jcc/JMP/CALL/loop byte pattern, even in a listed tile's operand or an unlisted gap.
    counts=Counter()
    for match in re.finditer(rb'[\x70-\x7f\xe0-\xe3\xe8\xe9\xeb\x0f]',raw):
        i=match.start(); a=relative(raw,i)
        if a is None: continue
        n,d=a; pc=start+i; dst=(pc+n+d)&0xffffffff
        if dst not in arrival.at: continue
        cell=geometry[i]; inner=cell>1 and labels[i]==0 and geometry[i+1-cell]==labels[i+1-cell]==1
        counts['inside' if inner else ('listed' if cell==1 else 'gap')]+=1
        arrival.event('PE.rel.target',pc,dst,embedded=inner)
    # The only possible prior x86 CALL starts are in the preceding 15 bytes. Include ModRM/SIB,
    # addr16, ptr16:32/16 and operand-size overrides. A CALL return here is never a generic edge.
    probes={i for v in arrival.at for i in range(max(0,v-start-15),v-start)}
    for i in sorted(probes):
        n=call_encoding(raw,i); pc=start+i
        if not n or pc+n not in arrival.at: continue
        cell=geometry[i]; inner=cell>1 and not labels[i] and geometry[i+1-cell]==labels[i+1-cell]==1
        arrival.event('PE.raw-CALL-return',pc,pc+n,own=raw[i:i+n]==CALL,embedded=inner)
    return owner_words,dict(counts)


def generated(gen,cat,pe,geometry,arrival):
    files=cat['files']; prog=pin(gen/'program.cpp',files['program.cpp']); start,ncode=pe.code[1:3]; labels=bytearray(ncode)
    begin=prog.index(b'static constinit const Block blocks[] = {\n')+len(b'static constinit const Block blocks[] = {\n'); stop=prog.index(b'};\n',begin)
    spans=[]
    for l in prog[begin:stop].splitlines():
        m=BLOCK.fullmatch(l); need(m,'block row'); lo,hi,owner=map(lambda s:int(s,16),m.groups()); spans.append((lo,hi,owner)); arrival.event('program.block-start',lo,lo)
    need(all(a[1]<=b[0] for a,b in zip(spans,spans[1:])),'overlapping program partitions')
    starts=[s[0] for s in spans]; expected={r.pc:r for w in arrival.win.values() for r in w}
    checked=set(); count=0
    for name,h in sorted(files.items()):
        if not re.fullmatch(r'bands/[0-9a-f]{8}\.cpp',name): continue
        data=pin(gen/name,h); found=0
        for m in ROLEPAT.finditer(data):
            need(m[1]==m[2],'case/guest PC mismatch'); pc=int(m[1],16); i=pc-start
            need(0<=i<ncode and geometry[i]==1 and not labels[i],'non-tile/duplicate generated label'); labels[i]=1; found+=1
            if pc in expected:
                r=expected[pc]; need((int(m[3]),int(m[4]),m[5].decode())==(r.n,r.k,r.kind),'generated collar metadata')
                ix=bisect_right(starts,pc)-1; need(ix>=0 and spans[ix][0]<=pc and r.end<=spans[ix][1] and spans[ix][2]==r.owner,'wrong emitted owner')
                stmt=data[m.end():data.index(b'\n',m.end())]
                if r.kind=='stop': need(stmt.startswith(f'return stop({pc:#x},"CALL","import:{NAME}");'.encode()),'malloc did not stop')
                else: need(stmt.startswith(('op_'+r.m+'_').encode()) and b'return ' not in stmt,'non-sequential collar')
                checked.add(pc)
        need(found==data.count(b'\ncase '),'unaccounted case label'); count+=found
    need(count==1422697 and checked==set(expected),'generated labels incomplete')
    head=re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n',prog); need(head,'missing call table')
    end=prog.index(b'}};\n',head.end()); incoming=defaultdict(list); seen=set()
    for line in prog[head.end():end].splitlines():
        m=EDGE.fullmatch(line); need(m,'edge syntax'); pc,t,r=map(lambda s:int(s,16),m.groups()); need(pc not in seen,'duplicate call edge'); seen.add(pc)
        arrival.event('program.call-target',pc,t); arrival.event('program.return',pc,r)
        i=bisect_right(starts,pc)-1; own=spans[i][2] if i>=0 and pc<spans[i][1] else 0
        incoming[t].append((pc,r,own))
    need(len(seen)==int(head[1]),'edge count'); return labels,incoming


def owner_collar(win,layout):
    spans,starts,entries=layout; p,q,_,u=win
    need(entries.get(q.owner),'no unique ordinary owner')
    for pc in range(p.pc,u.end):
        i=bisect_right(starts,pc)-1
        need(i>=0 and spans[i][0]<=pc<spans[i][1] and spans[i][2]==q.owner,'owner span does not cover every byte')
        need(pc==p.pc or pc not in entries,'interior owner entry')


def approved(blob,own):
    need(blob.startswith(H) and blob.endswith(b'\n') and b'\r' not in blob,'expected canonical manifest')
    out={}; last=0
    for l in blob[len(H):].splitlines():
        f=tuple(l.decode('ascii').split('\t')); need(len(f)==9,'manifest columns'); pc,owner,res,slot,sv,push,size,align,clean=f
        p,o,r,t,q,n,z=map(canonical,(pc,owner,res,slot,push,size,clean)); need(p>last and q<p and r==p+6==z and n<=MAX,'manifest geometry/order'); last=p
        if sv==SERVICE: need(f==own.get(p),'not an exact C proposal: '+pc)
        else: need((sv,t,align)==('aligned_allocate',0x8a4624,'0x10'),'unknown family or invalid alignment')
        out[p]=f
    need(blob==tsv(H,out.values()),'manifest serialization'); return out


def post_rows(base,post,bindings,new_bindings,grants):
    out=io.BytesIO(post); need(out.readline()==SH,'post site header'); seen=set()
    inp=io.BytesIO(base); need(inp.readline()==SH,'base site header')
    for a,b in itertools.zip_longest(inp,out):
        need(a is not None and b is not None,'post geometry'); va=a.partition(b'\t')[0]; pc=int(va,16)
        if pc not in grants:
            need(a==b,'unapproved delta: '+hex(pc)); continue
        f=grants[pc]; n=NAME if f[4]==SERVICE else 'MSVCR80.dll!_aligned_malloc'; old=fields(a)
        need(old[1:]==[b'6',b'4',f[1].encode(),b'CALL',b'stop',b'',('import:'+n).encode()],'baseline selector disagreement')
        need(b==b'\t'.join(old[:5]+[b'service',b'',b''])+b'\n','bad post malloc row'); seen.add(pc)
    need(seen==set(grants),'approved site missing')
    need(bindings.startswith(BH),'bindings header'); rules={}
    for l in bindings[len(BH):].splitlines():
        v,sv,n=fields(l); pc=int(v,16); need(pc not in rules,'duplicate old service binding'); rules[pc]=(v.decode(),sv.decode(),n.decode())
    for pc,f in grants.items():
        need(pc not in rules,'already bound call'); rules[pc]=(f[0],f[4],NAME if f[4]==SERVICE else 'MSVCR80.dll!_aligned_malloc')
    need(new_bindings==tsv(BH,(v for _,v in sorted(rules.items()))),'post service table disagreement')


def permit_binding(compiler,grants,digest):
    if grants or PERMIT in compiler:
        need(compiler.get(PERMIT)==digest and re.fullmatch('[0-9a-f]{64}',compiler.get('tools/lift/whole/crt_calls.py','')),'post producer or permit not committed by catalog')


def post_delta(gen,base,bindings,grants,digest):
    catalog_raw=(gen/'generated.json').read_bytes(); cat=json.loads(catalog_raw); ins=cat['inputs']
    need((ins['client'],ins['listing'],ins['functions'],ins['policy'])==(PINS[EXE],PINS[LIST],PINS[W22/'functions.tsv'],POLICY),'post catalog inputs mismatch')
    permit_binding(ins['compiler'],grants,digest)
    post=pin(gen/'sites.tsv',cat['files']['sites.tsv']); post_rows(base,post,bindings,pin(gen/'services.tsv',cat['files']['services.tsv']),grants)
    return {'new_C':sum(f[4]==SERVICE for f in grants.values()),'projection_only_other_family':sum(f[4]!=SERVICE for f in grants.values()),'sites_sha':sha(post),'catalog_sha':sha(catalog_raw)}


def parent_edges(prog):
    # Bootstrap the extra finite owner rows needed to inspect RET-to-verified-caller exposure.
    groups=defaultdict(set)
    blocks=[tuple(int(x,16) for x in m.groups()) for m in BLOCK.finditer(prog)]
    starts=[a for a,_,_ in blocks]
    for e in EDGE.finditer(prog):
        src,t,_=map(lambda x:int(x,16),e.groups()); i=bisect_right(starts,src)-1
        if i>=0 and src<blocks[i][1] and blocks[i][2]: groups[t].add(blocks[i][2])
    return groups


# Runtime stage_external_clobbers clears ECX/EDX, six flags, XMM and x87 condition definitions.
# EAX is defined only on successful allocation. Number bits here are *byte identity indices*.
OFFSETS=(*range(4,12),512,514,516,518,519,523,*range(0x1090,0x1094),
         *(o+i for o in range(0x1200,0x1400,0x40) for i in range(16)))
VOLBITS={o:1<<i for i,o in enumerate(OFFSETS)}
EXTERNAL=(1<<len(OFFSETS))-1


def register_mask(node,read=False):
    if not node or node[0]!='register': return 0
    _,a,n=node
    mask=sum(VOLBITS.get(i,0) for i in range(a,a+n))
    if read and a<0x284 and 0x280<a+n: mask|=sum(VOLBITS[o] for o in (512,514,516,518,519,523))
    if read and a<0x10a4 and 0x10a2<a+n: mask|=sum(VOLBITS[o] for o in range(0x1090,0x1094))
    return mask


def contacts(r,stale,aliases):
    """Use-before-def and dword-copy edges within one typed row. Unique nodes are instruction-local."""
    copied={}; hits=[]; old_reads=[]; bad_transfer=False
    def ref(v):
        if not v or v[2]!=4: return False
        if v[0]=='register' and v[1] in range(0,32,4): return bool(aliases & (1<<(v[1]//4)))
        return v[0]=='unique' and copied.get(tuple(v),False)
    for idx,(tag,d,inputs) in enumerate(r.ops):
        for pos,v in enumerate(inputs):
            old=stale & register_mask(v,read=True)
            if old: old_reads.append((idx,pos,v[1],v[2],old))
            if ref(v):
                hits.append((idx,tag,pos))
                if pos==0 and tag in ('CALLIND','BRANCHIND','RETURN'): bad_transfer=True
        fullcopy=(tag=='COPY' and len(inputs)==1 and ref(inputs[0]))
        if d and d[0]=='register':
            stale &= ~register_mask(d)
            for g in range(8):
                if d[1]<g*4+4 and g*4<d[1]+d[2]: aliases &= ~(1<<g)
            if fullcopy and d[1] in range(0,32,4) and d[2]==4: aliases|=1<<(d[1]//4)
        elif d and d[0]=='unique':
            # A narrower write invalidates any earlier dword copy at an overlapping temporary address.
            a,n=d[1:]; copied={k:v for k,v in copied.items() if not (a<k[1]+k[2] and k[1]<a+n)}
            if fullcopy: copied[tuple(d)]=True
    return stale,aliases,old_reads,hits,bad_transfer


RET_IR=[op('LOAD',reg(644),SPACE,SP),op('INT_ADD',SP,SP,FOUR),op('RETURN',None,reg(644))]


def near_return(r):
    need((r.code,r.m,r.n,r.ops,r.widths)==(b'\xc3','RET',1,RET_IR,b'\x08'),'unreviewed return bytes/graph/width at '+hex(r.pc))


def direct_edge(r,destination,resume):
    need((r.m,r.kind,r.end,r.target,r.why,r.k,r.code,r.ops,r.widths)==('CALL','call',resume,destination,'',3,
         b'\xe8'+struct.pack('<i',destination-resume),[DOWN,op('STORE',None,SPACE,SP,c(resume)),op('CALL',None,ram(destination))],b'\x08'),
         'noncanonical matched caller at '+hex(r.pc))


def trace(owner,pc,rows,*,stale=EXTERNAL,aliases=1,limit=4096):
    # Non-evaluating local graph search. Both branch labels regardless of TEST outcome;
    # no symbolic operand values or speculative transfer into an unrelated routine.
    work=[(pc,stale,aliases)]; seen=set(); bounds=set(); old=set(); uses=set(); bad=set(); returns=set()
    while work:
        s=work.pop()
        if s in seen: continue
        seen.add(s); addr,mask,tags=s
        if len(seen)>limit:
            bounds.add((addr,'analysis bound',mask,tags)); break
        r=rows.get(addr)
        if r is None or r.owner!=owner:
            bounds.add((addr,'outside owner',mask,tags)); continue
        if r.kind in ('stop','call','service','bind','invoke','initializer','data'):
            # Even a stopped FF /2 or /4 is an unsafe use if its target is the result itself.
            if any(t in ('CALLIND','BRANCHIND') for t,_,_ in r.ops):
                if contacts(r,mask,tags)[-1]: bad.add(addr)
            bounds.add((addr,r.kind+':'+(r.why or hex(r.target)),mask,tags)); continue
        if r.kind=='ret':
            near_return(r); bounds.add((addr,'RET',mask,tags)); returns.add((addr,mask,tags)); continue
        need(r.kind in ('native','branch'),'unreviewed local tail kind '+r.kind)
        newmask,newtags,old_inputs,touchers,bad_target=contacts(r,mask,tags)
        for i,p,o,w,b in old_inputs: old.add((addr,i,p,o,w,b))
        for i,t,p in touchers: uses.add((addr,i,t,p))
        if bad_target: bad.add(addr)
        if r.kind=='branch':
            need(r.target and any(t in ('BRANCH','CBRANCH') and ins[0]==ram(r.target) for t,_,ins in r.ops),'branch target mismatch '+hex(addr))
            work.append((r.target,newmask,newtags))
        if r.m!='JMP': work.append((r.end,newmask,newtags))
    return dict(states=len(seen),boundaries=[[hex(a),k,hex(b),hex(t)] for a,k,b,t in sorted(bounds)],
                volatile_inputs=[[hex(a),i,p,o,w,hex(b)] for a,i,p,o,w,b in sorted(old)],
                exact_EAX_copy_contacts=[[hex(a),i,t,p] for a,i,t,p in sorted(uses)],
                result_as_control=[hex(a) for a in sorted(bad)],local_returns=[[hex(a),b,t] for a,b,t in sorted(returns)])


def return_users(callee,continuation,incoming,rows):
    out={}
    # A RET alone admits no caller. For each independently tabulated direct return, inspect the first
    # result-user or full EAX definition (max 24 sequential rows). A branch, call, gap, opaque use or
    # return before such a witness is explicitly unresolved, not an implicit pointer grant.
    returns=continuation['local_returns']
    if not returns: return out
    for site,res,owner in incoming:
        if owner: direct_edge(rows[site],callee,res)
        addr=res; desc='bound'; first=None
        for _ in range(24):
            r=rows.get(addr)
            if not owner or r is None or r.owner!=owner:
                desc='unowned or missing continuation'; break
            if r.kind!='native':
                desc='boundary before evidenced use: '+r.kind; break
            _,newalias,_,uses,bad=contacts(r,0,1)
            if uses or not newalias&1:
                desc=('unsafe code use' if bad else 'full-register contact' if uses else 'overwritten, no full use'); first=uses; break
            addr=r.end
        paths=[]
        for ret,mask,tags in returns:
            suffix=trace(owner,res,rows,stale=mask,aliases=tags) if owner and rows.get(res) else None
            paths.append({'from_ret':ret,'result_exact_in_EAX':bool(tags&1),'source_unknown_mask':hex(mask),
                          'continuation':suffix})
        out[hex(site)]={'owner':hex(owner),'return_to':hex(res),'first':hex(addr),'outcome':desc,'uses':first,'paths':paths}
    return out


def return_issues(users):
    for site,parent in users.items():
        for p in parent['paths']:
            s=p['continuation']; prefix=(p['from_ret'],site,parent['owner'],parent['return_to'])
            if s is None: yield (*prefix,'','unowned matched return user')
            else:
                for pc,idx,pos,off,n,mask in s['volatile_inputs']:
                    yield (*prefix,pc,f'volatile read before definition: op {idx}, input {pos}, register byte {off:#x}, width {n}, unknown mask {mask}')
                for pc in s['result_as_control']: yield (*prefix,pc,'full allocation-result copy used as control')
                for pc,bound,_,_ in s['boundaries']:
                    if bound=='analysis bound': yield (*prefix,pc,'bounded projection incomplete')


def emitted_contact(gen,cat,pc):
    band=f'bands/{pc & ~0xffff:08x}.cpp'; data=pin(gen/band,cat['files'][band]); head=f'case {pc:#x}:\n'.encode()
    need(data.count(head)==1,'nonunique caller dispatch'); lines=data[data.index(head)+len(head):].split(b'\n',2); stmt=lines[1]
    m=re.fullmatch(rb'(op_[A-Za-z0-9_]+_([a-f0-9]{16}))\(m,(0x[a-f0-9]+)(?:,[^;]*)?\);',stmt)
    need(m and int(m[3],16)==pc,'unreviewed volatile read emission'); opfile='operations/'+m[2][:1].decode()+'.cpp'; file=pin(gen/opfile,cat['files'][opfile])
    decl=b'void '+m[1]+b'('; need(file.count(decl)==1,'missing volatile operand body'); i=file.index(decl); body=file[i:file.index(b'\n}',i)+2]
    return {'band':band,'statement':stmt.decode(),'body_file':opfile,'definition':body.decode(),'definition_sha':sha(body)}


def baseline_data(args):
    root=args.root; seal=json.loads(pin(root/W28/'INDEX.json',PINS[W28/'INDEX.json']))
    need(seal['input_sha256']==PINS[EXE] and seal['integrity']['generated/generated.json']==PINS[W28/'generated/generated.json'] and seal['integrity']['generated/sites.tsv']==PINS[W28/'generated/sites.tsv'],'W28 INDEX commitment')
    frozen=root/W28/'generated'; w28=pin(frozen/'sites.tsv',PINS[W28/'generated/sites.tsv']); fcat=json.loads(pin(frozen/'generated.json',PINS[W28/'generated/generated.json']))
    need(bool(args.baseline)==bool(args.baseline_sha)==bool(args.baseline_catalog_sha),'baseline requires directory and both independent SHA values')
    if args.baseline:
        gen=args.baseline; base=pin(gen/'sites.tsv',args.baseline_sha); cat=json.loads(pin(gen/'generated.json',args.baseline_catalog_sha))
    else: gen,base,cat=frozen,w28,fcat
    need(cat['files']['sites.tsv']==sha(base) and (cat['inputs']['client'],cat['inputs']['listing'],cat['inputs']['functions'],cat['inputs']['policy'])==(PINS[EXE],PINS[LIST],PINS[W22/'functions.tsv'],POLICY),'generated catalog identity')
    return w28,gen,base,cat


def audit(args):
    root=args.root; w28,gen,base,cat=baseline_data(args); get=lambda k:pin(root/k,PINS[k]); pe=PE(get(EXE)); provider=pe.provider()
    regs={(int(o,16),int(n)):s for o,n,s in [fields(l) for l in get(Path(str(LIST)+'.registers.tsv')).splitlines()[1:]]}
    need(all(regs.get((4*i,4))==s for i,s in enumerate(b'EAX ECX EDX EBX ESP EBP ESI EDI'.split())) and all(regs.get((o,1))==s for o,s in ((512,b'CF'),(514,b'PF'),(518,b'ZF'),(519,b'SF'),(523,b'OF'))),'register selectors')
    layout=ownership(get(W22/'functions.tsv'))
    windows=local_inventory(base,pe); collars,reasons=preliminary(windows)
    if args.baseline:
        old=local_inventory(w28,pe); old_full,_=preliminary(old)
        need({pc:w[1] for pc,w in old.items()}=={pc:w[1] for pc,w in windows.items()} and old_full==collars,
             'successor changed malloc contact or qualifying collar')
    arrival=Ingress(collars); owners={w[1].owner for w in collars.values()}
    parents=parent_edges(pin(gen/'program.cpp',cat['files']['program.cpp'])); probes=owners|set().union(*(parents[o] for o in owners))
    geometry,aliases,rows=iter_index(base,get(LIST),get(Path(str(LIST)+'.widths')),pe,collars,arrival,probes)
    labels,incoming=generated(gen,cat,pe,geometry,arrival); owner_words,rel=pe_references(pe,arrival,geometry,labels,owners)
    for e in layout[2]: arrival.event('W22.owner-entry',e,e)
    policy=(root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n'); need(sha(policy)==POLICY,'checkpoint policy pin')
    policy_fields=fields(policy.splitlines()[0]); protected=set()
    for line in policy.splitlines()[1:]:
        record=dict(zip(policy_fields,fields(line),strict=True));
        if record[b'image']==b'sho' and record[b'if_presented'] in (b'gated',b'unsupported'):
            va=int(record[b'primary_va'],16); protected.add(va); arrival.event('policy.deny',va,va)
    index={}; receipts={}; tails={}; return_holds=[]; return_veto=set(); nstates=0
    for pc,w in sorted(collars.items()):
        p,q,r,u=w; owner=q.owner
        a=trace(owner,r.pc,rows); users=return_users(owner,a,incoming[owner],rows); nstates+=a['states']
        issues=sorted(set(return_issues(users))); emitted={v:emitted_contact(gen,cat,int(v,16)) for v in {h[4] for h in issues if h[4] and h[5].startswith('volatile read')}}
        tails[hex(pc)]={**a,'matched_return_users':users,'return_issues':issues,'emitted_contacts':emitted}
        if issues:
            return_veto.add(pc); return_holds.extend((hex(pc),hex(owner),*i) for i in issues)
        detail={'owner':hex(owner),'window':[hex(p.pc),hex(u.end)],'tile_bytes':[z.code.hex() for z in w],
                'widths':[z.widths.hex() for z in w], 'first_use':hex(u.pc),'graph_sha':[sha(json.dumps(z.ops,separators=(',',':')).encode()) for z in w],
                'arrivals':arrival.events[pc], 'owner_address_words':owner_words[owner],
                'incoming_owner_calls':[[hex(s),hex(r),hex(o)] for s,r,o in incoming[owner]]}
        try:
            owner_collar(w,layout); proposal,role=prove(w); detail['use']=role
            need(owner not in protected and not any(v in protected for v in range(p.pc,u.end)),'checkpoint-denied owner or collar')
            need(not arrival.holds[pc],'interior direct/absolute/return/operand or block ingress')
            need(not a['result_as_control'],'exact allocation-result copy used as control target')
            need(not a['volatile_inputs'],'possible volatile input before definition in local admitted native suffix')
            need(not any(k=='analysis bound' for _,k,_,_ in a['boundaries']),'incomplete local suffix screen')
        except ValueError as e: reasons[pc]=str(e)
        else: index[pc]=proposal
        detail['verdict']=reasons.get(pc,'qualified local collar'); receipts[hex(pc)]=detail
    slot_words=[]; start,ncode=pe.code[1:3]
    for off in occurs(pe.b,struct.pack('<I',SLOT)):
        sec,va=pe.offloc(off); cell=geometry[va-start] if sec=='.text' and 0<=va-start<ncode else 0
        pc=va+1-cell if cell else None
        what='listed slot address in instruction' if cell else ('unlisted slot word' if sec=='.text' else 'non-code slot word')
        if pc in windows: what=reasons.get(pc,'qualified local collar')
        slot_words.append([sec,hex(va),hex(pc) if pc is not None else None,what])
    ff15=[]
    for off in occurs(pe.span(start,ncode),CALL):
        va=start+off; ff15.append((va,geometry[off]==1))
    need({v for v,head in ff15 if head}=={v for v,w in windows.items() if w[1].code==CALL},'listed raw FF15/name census mismatch')
    need(set(pc for pc,w in windows.items() if w[1].code==CALL).issubset({int(a[0],16) for a in aliases}),'missing typed slot references')
    proposed=tsv(H,(v for _,v in sorted(index.items()))); holdrows=[]
    for pc,why in sorted(reasons.items()):
        p,q,r,u=windows[pc]; holdrows.append((hex(pc),hex(q.owner),q.m,p.code.hex(),r.code.hex(),u.code.hex(),why))
    holds=tsv(b'pc\towner\tcontact\tprev_bytes\tresume_bytes\tuse_bytes\tfirst_hold\n',holdrows)
    ret_h=tsv(b'pc\towner\tret\tcaller_pc\tcaller_owner\tcaller_resume\tcontact\tfirst_hold\n',return_holds)
    narrowed={pc:f for pc,f in index.items() if pc not in return_veto}
    strict=tsv(H,narrowed.values())
    summary={'provider_name_descriptor_lookup_hint':provider,'immutable_pins':{k.as_posix():v for k,v in PINS.items()},'baseline':str(gen),'baseline_sites_sha':sha(base),'baseline_catalog_sha':args.baseline_catalog_sha or PINS[W28/'generated/generated.json'],
             'raw_ff15':len(ff15),'unlisted_ff15':[hex(v) for v,head in ff15 if not head],'slot_words':slot_words,'typed_slot_contacts':aliases,
             'named_contacts':len(windows),'immediate_literal':sum(w[0].code[:1] in (b'\x68',b'\x6a') and w[1].code==CALL for w in windows.values()),'full_literal_cleanup_use_collars':len(collars),
             'proposals':len(index),'proposed_sha':sha(proposed),'holds_sha':sha(holds),'hold_counts':dict(Counter(reasons.values())), 'relative_target_contacts':rel,
             'local_suffix_states':nstates,'matched_return_veto':[hex(x) for x in sorted(return_veto)],'return_holds_sha':sha(ret_h),'strict_after_returns_sha':sha(strict),'strict_after_returns_count':len(narrowed),
             'volatile_mask_bit_to_register_byte_offset':[hex(x) for x in OFFSETS],'collars':receipts}
    if args.approved:
        grants=approved(pin(args.approved,args.approved_sha),narrowed); summary['approved_selection']={'sha':args.approved_sha,'scoped_C':sum(v[4]==SERVICE for v in grants.values()),'other_family_not_certified':sum(v[4]!=SERVICE for v in grants.values())}
        if args.post: summary['post']=post_delta(args.post,base,pin(gen/'services.tsv',cat['files']['services.tsv']),grants,args.approved_sha)
    return summary,proposed,holds,tails,ret_h,strict


def controls():
    # Invented addresses/operands/row metadata. Only graph, byte and manifest comparisons; no PE opened.
    from copy import deepcopy
    from dataclasses import replace
    count=0; names=[]
    def refuse(name,fn):
        try: fn()
        except (ValueError,UnicodeError): names.append(name)
        else: raise ValueError('negative accepted: '+name)
    def witness(short,m,ops,sw,role):
        pc=0x201311; n=0x37 if short else 0x1234; data=(b'\x6a'+bytes([n])) if short else (b'\x68'+struct.pack('<i',n))
        enc=next(v for v,s in USES.items() if s[0]==m); own=0x201300; res=pc+6
        return [Row(pc-len(data),len(data),3,own,'PUSH','native',0,'',data,push_ir(n,short),b'\x08'),
                Row(pc,6,4,own,'CALL','stop',0,'import:'+NAME,CALL,call_ir(res),b'\x08'),
                Row(res,3,9,own,'ADD','native',0,'',b'\x83\xc4\x04',CLEAN),
                Row(res+3,len(enc),len(ops),own,m,'native',0,'',enc,ops,sw)]
    for s in (True,False):
        for form in USES.values():
            w=witness(s,*form); _,text=prove(w); need(text==form[-1],'positive use role'); count+=1
    w=witness(True,*USES[b'\x85\xc0']); p,q,r,u=w; rule=prove(w)[0]
    for i,kw,k in [(0,{'code':b'\x50'},'register-arg'),(0,{'code':b'\x6a\xff'},'sign-extension-imm8'),(0,{'code':b'\x68\x00\x00\x00\x80'},'signed-imm32'),
                   (0,{'code':b'\x6a\x00'},'zero'),(0,{'code':b'\x68\x01\x00\x00\x01'},'over-budget'),(0,{'widths':b'\x04'},'push-selector'),
                   (0,{'pc':p.pc-1},'missing-byte'),(0,{'owner':q.owner+1},'wrong-producer-owner'),(0,{'kind':'stop'},'unadmitted-producer'),
                   (1,{'code':CALL[:-1]+b'\x01'},'sibling-slot'),(1,{'code':b'\xff\x25'+CALL[2:]},'tail-thunk-not-call'),(1,{'m':'MOV'},'slot-alias'),
                   (1,{'kind':'service'},'already-approved'),(1,{'widths':b'\x04'},'return-selector'),(1,{'why':'import:MSVCR80.dll!_aligned_malloc'},'name-only-confusion'),
                   (1,{'ops':call_ir(q.end+1)},'forged-resume'),(2,{'code':b'\x83\xc4\x08'},'wrong-stack-cleanup'),(2,{'pc':r.pc+1},'delayed-cleanup'),
                   (2,{'ops':CLEAN[:-1]},'partial-cleanup-graph'),(3,{'code':b'\x84\xc0'},'partial-result'),(3,{'code':b'\x3b\xc1'},'volatile-compare'),
                   (3,{'code':b'\x89\x01'},'volatile-destination'),(3,{'code':b'\xff\xd0'},'result-as-call'),(3,{'code':b'\xc3'},'return-before-use'),(3,{'code':b'\x89\xc6'},'copy-only'),
                   (3,{'widths':b'\x08'},'spurious-selector'),(3,{'kind':'ret'},'terminal-ledger-role'),(3,{'ops':[]},'empty-consumer')]:
        v=w.copy(); v[i]=replace(v[i],**kw); refuse(k,lambda:prove(v))
    for idx,n in ((0,'wrong-push-byte-width'),(1,'wrong-return-constant-width'),(2,'wrong-stack-output-width'),(3,'wrong-test-input-width')):
        v=deepcopy(w)
        if idx==0: v[0].ops[-1][2][-1][2]=1
        elif idx==1: v[1].ops[2][2][-1][2]=2
        elif idx==2: v[2].ops[2][1][2]=2
        else: v[3].ops[2][2][-1][2]=1
        refuse(n,lambda:prove(v))
    a=Ingress({q.pc:w}); a.event('producer-entry',0x26663,p.pc); a.event('own',q.pc,r.pc,own=True)
    a.event('embedded',p.pc+1,r.pc,embedded=True); need(not a.holds,'expected harmless contacts')
    for idx,(target,src,own) in enumerate(((p.pc+1,0x26663,False),(q.pc,u.pc,False),(r.pc,0x26663,True),(u.pc,q.pc,True),(q.pc+1,0x26664,False))):
        a.event('bad'+str(idx),src,target,own); need(('bad'+str(idx),src,target) in a.holds[q.pc],'lost interior contact')
    need(relative(b'\xeb\xfe',0)==(2,-2) and relative(b'\xe8\x02\x00\x00\x00',0)==(5,2) and relative(b'\x0f\x81\xff',0) is None,'relative boundary shapes')
    layout=([(p.pc,u.end,q.owner)],[p.pc],{q.owner:True}); owner_collar(w,layout)
    refuse('owner-thunk',lambda:owner_collar(w,(layout[0],layout[1],{q.owner:False})))
    refuse('owner-entry-in-middle',lambda:owner_collar(w,(layout[0],layout[1],{q.owner:True,r.pc:True})))
    refuse('owner-range-one-byte-short',lambda:owner_collar(w,([(p.pc,u.end-1,q.owner)],[p.pc],layout[2])))
    known={q.pc:rule}; token=tsv(H,[rule]); need(approved(token,known)==known and not approved(H,known),'manifest positives')
    for what,b in [('duplicate',token+token[len(H):]),('crlf',token.replace(b'\n',b'\r\n')),('no-final-lf',token[:-1]),('uppercase',token.replace(b'0x',b'0X')),
                   ('empty-grant',token.replace(b'c_allocate',b'')),('size-change',token.replace(b'0x37\t',b'0x38\t')),('C-alignment',token.replace(b'\t\t',b'\t0x10\t')),
                   ('noncanonical',token.replace(b'0x37\t',b'0x037\t')),('forged-PC',token.replace(rule[0].encode(),b'0x222222'))]:
        refuse(what,lambda:approved(b,known))
    oldrow=f'{q.pc:#x}\t6\t4\t{q.owner:#x}\tCALL\tstop\t\timport:{NAME}\n'.encode(); newrow=oldrow.split(b'\tstop')[0]+b'\tservice\t\t\n'
    guard=b'0x2210fd\t6\t4\t0x221000\tCALL\tstop\t\timport:example!held\n'; nb=tsv(BH,[(hex(q.pc),SERVICE,NAME)])
    post_rows(SH+oldrow+guard,SH+newrow+guard,BH,nb,known)
    for what,pre,post,bs in [('lost-stop',oldrow+guard,newrow,nb),('unapproved-extra',oldrow+guard,newrow+guard.replace(b'stop',b'service'),nb),
                             ('missing-binding',oldrow,newrow,BH),('forged-service-name',oldrow,newrow,nb.replace(b'malloc',b'free')),
                             ('wrong-pre-owner',oldrow.replace(hex(q.owner).encode(),b'0x221003'),newrow,nb),('not-changed',oldrow,oldrow,nb)]:
        refuse('post-'+what,lambda:post_rows(SH+pre,SH+post,BH,bs,known))
    refuse('post-missing-signed-permit',lambda:permit_binding({},known,sha(token)))
    refuse('post-missing-producer',lambda:permit_binding({PERMIT:sha(token)},known,sha(token)))
    permit_binding({PERMIT:sha(token),'tools/lift/whole/crt_calls.py':'0'*64},known,sha(token)); permit_binding({}, {}, sha(H))
    # Check the graph walker at precise operand uses. Inputs are checked before outputs, including
    # address inputs, partial-register read-after-narrow-write and return/control identities.
    q0=replace(u,pc=0x217210,ops=[op('COPY',['register',4,1],c(0,1)),op('COPY',reg(12),reg(4))]); new,tag,old,_,_=contacts(q0,255,1)
    need(old==[(1,0,4,4,14)] and new==254,'CL is not ECX')
    q1=replace(q0,ops=[op('COPY',tmp(96),EAX),op('COPY',reg(24),tmp(96)),op('CALLIND',None,reg(24))]); need(contacts(q1,255,1)[-1],'copied result target')
    q2=replace(q1,ops=q1.ops[:1]+[op('COPY',tmp(97,1),c(0,1))]+q1.ops[1:]); need(not contacts(q2,255,1)[-1],'overwritten local temporary')
    q3=replace(q1,ops=[op('COPY',reg(8),reg(8))]); need(contacts(q3,255,1)[2][0][-1]==240,'EDX read-before-write')
    q4=replace(q1,ops=[op('STORE',None,SPACE,reg(4),reg(8))]); need(len(contacts(q4,255,1)[2])==2,'stale address and payload')
    q5=replace(q1,ops=[op('COPY',reg(4),c(8)),op('COPY',reg(8),reg(4))]); need(contacts(q5,255,1)[0]==0 and not contacts(q5,255,1)[2],'full writes ordered')
    for raw,length in [('ffd0',2),('ff1511223344',6),('ff542408',4),('67ff168888',5),('66e81234',4),('669a12340000',6),('ff10',2),('ff18',2),('ff2d11223344',0),('ffd8',0)]:
        need(call_encoding(bytes.fromhex(raw),0)==length,'CALL encoding '+raw)
    for off,n in ((516,1),(0x280,4),(0x10a2,2),(0x1092,1),(0x1204,4)):
        need(contacts(replace(q1,ops=[op('COPY',tmp(40,n),['register',off,n])]),EXTERNAL,1)[2],'lost volatile contact '+hex(off))
    q6=replace(q1,kind='ret',m='RET',code=b'\xc3',n=1,k=3,ops=RET_IR,widths=b'\x08'); projection=trace(q6.owner,q6.pc,{q6.pc:q6}); need(projection['local_returns']==[[hex(q6.pc),EXTERNAL,1]],'RET EAX exposed only')
    refuse('narrow-return-selector',lambda:near_return(replace(q6,widths=b'\x04')))
    refuse('wrong-return-register',lambda:near_return(replace(q6,ops=RET_IR[:-1]+[op('RETURN',None,EAX)])))
    parent,site=0x220000,0x220010; res=site+5
    call=Row(site,5,3,parent,'CALL','call',q6.owner,'',b'\xe8'+struct.pack('<i',q6.owner-res),[DOWN,op('STORE',None,SPACE,SP,c(res)),op('CALL',None,ram(q6.owner))],b'\x08')
    bad=replace(q3,owner=parent,pc=res); after=replace(q6,owner=parent,pc=bad.end); projections=return_users(q6.owner,projection,[(site,res,parent)],{site:call,res:bad,after.pc:after}); need(len(list(return_issues(projections)))==1,'missed matched-return stale EDX')
    refuse('wrong-return-edge',lambda:direct_edge(call,q6.owner,res+1)); refuse('wrong-return-destination',lambda:direct_edge(call,q6.owner+1,res))
    qb=replace(q1,pc=q1.pc-2,n=2,kind='branch',m='JNZ',target=q6.pc+12,ops=[op('CBRANCH',None,ram(q6.pc+12),flag(518))]); both=trace(qb.owner,qb.pc,{qb.pc:qb,q6.pc:q6}); need(len(both['boundaries'])==2,'unresolved alternative retained')
    return {'positive_literal_collars':count,'explicit_refusals':len(names),'refused':names,'ingress_role_controls':8,'raw_call_forms':10,'volatile_selector_controls':5,'matched_return_stale_control':True}


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,default=Path.cwd()); ap.add_argument('--controls',action='store_true'); ap.add_argument('--out',type=Path)
    ap.add_argument('--approved',type=Path); ap.add_argument('--approved-sha'); ap.add_argument('--baseline',type=Path); ap.add_argument('--baseline-sha'); ap.add_argument('--baseline-catalog-sha'); ap.add_argument('--post',type=Path)
    args=ap.parse_args(); need(bool(args.approved)==bool(args.approved_sha),'approved requires file and SHA'); need(not args.post or args.approved,'post requires explicit permit')
    if args.controls:
        need(not any((args.out,args.approved,args.baseline,args.baseline_sha,args.baseline_catalog_sha,args.post)),'controls use no external inputs'); print(json.dumps(controls(),sort_keys=True)); return
    need(not args.out or not any((args.approved,args.baseline,args.post)),'later-baseline/approval checks are read-only')
    summary,prop,holds,tails,ret_h,strict=audit(args)
    if args.out:
        root=args.out; root.mkdir(parents=True,exist_ok=True)
        for name,blob in (('proposed.tsv',prop),('holds.tsv',holds),('return_holds.tsv',ret_h),('after_returns.tsv',strict),('receipt.json',(json.dumps(summary,indent=2,sort_keys=True)+'\n').encode()),('continuations.json',(json.dumps(tails,indent=2,sort_keys=True)+'\n').encode())):
            (root/name).write_bytes(blob)
    print(json.dumps({k:v for k,v in summary.items() if k not in ('immutable_pins','slot_words','typed_slot_contacts','collars','volatile_mask_bit_to_register_byte_offset')},indent=2,sort_keys=True))


if __name__=='__main__':
    try: main()
    except (ValueError,KeyError,OSError,IndexError,struct.error) as exc: sys.exit('REFUSED: '+str(exc))
