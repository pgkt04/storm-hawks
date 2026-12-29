"""Offline metadata only. No evaluation of operations, guest values or conditions."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from array import array
from collections import defaultdict, deque, namedtuple
from pathlib import Path

W25 = 'runs/sho-allocation-sites-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W18 = 'runs/sho-lifetime-913311e/'
GZ = W22+'indexed/sho.text.jsonl.gz'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {W25+'INDEX.json':'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',W25+'approved.tsv':'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',W18+'approved.tsv':'94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',W18+'output/StartupOwners/inventory.tsv':'67ffe99df91ea281ff1124b671c19cc6c073f13db119d494065347bea39c047d',W18+'output/NewGuard/per_site.tsv':'66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',W18+'output/NewWitness/witness.tsv':'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',GZ:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',GZ+'.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',GZ+'.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',GZ+'.registers.tsv':'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',W22+'functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',IMAGE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'}
PINS[W25+'checks/constructors.tsv']='edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
PHASE = {0x4014b0:'winmain',0x42b310:'config',0x42f170:'app'}
PARENTS={0x403739:(0x404085,0x404e56),0x404204:(0x404880,),0x7b2495:(0x622119,),0x7b2822:(0x62212f,),0x4014fb:(0x694e24,),0x401531:(0x694e24,),0x4015e8:(0x694e24,),0x4016c4:(0x694e24,),0x42b3c5:(0x401600,),0x42b3cb:(0x401600,),0x623e3e:(0x88f112,0x42f1a3),0x623e4f:(0x88f112,0x42f1a3)}
ANCESTRY={0x694e24:(0x694e24,),0x401600:(0x694e24,0x401600),0x42f1a3:(0x694e24,0x401611,0x42f1a3)}
HOLDS=(0x5a744b,0x621368,0x62216d,0x62310a,0x65a235,0x6a3f34)
FOCAL=(0x62216d,0x6262c2)
FAMILIES={0x694fc6:'release_new',0x69501a:'release_array',0x694fd8:'allocate_new'}
Node=namedtuple('Node','pc size owner op kind target reason')

def need(ok,why):
    if not ok: raise ValueError(why)

def digest(data):return hashlib.sha256(data).hexdigest()
def rows(raw):return csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t')
def hx(n):return hex(n) if n is not None else ''
def vlist(seq):return ';'.join(map(hex,seq))
def emit(out,name,header,records):
    body='\t'.join(header.split())+'\n'+''.join('\t'.join(str(i) for i in r)+'\n' for r in records)
    (out/(name+'.tsv')).write_bytes(body.encode('ascii'))

class Inputs:
    def __init__(self,root):
        self.root=root; self.pins=PINS.copy(); self.used={}
        ix=json.loads(self.get(W25+'INDEX.json'))
        self.pins.update({W25+p:h for p,h in ix['integrity'].items()})
        self.pins.update({W25+'generated/'+p:h for p,h in json.loads(self.get(W25+'generated/generated.json'))['files'].items()})
        self.pins.update({W25+'source/'+p:h for p,h in ix['source_snapshot'].items()})
    def get(self,path):
        raw=(self.root/path).read_bytes(); h=digest(raw); need(h==self.pins[path], 'digest mismatch: '+path); self.used[path]=h;return raw

class Graph:
    # Compact native stretches to the next observable instruction, without crossing a gap or owner.
    def __init__(self,sites,watch):
        self.nodes=[]; self.by_pc={}; self.at=array('i',[-1])*(0x8a4000-0x401000); self.calls=defaultdict(list);pending=[];prev=(0,0)
        for line in io.BytesIO(sites):
            if line.startswith(b'va\t'):continue
            p,s,ops,o,m,k,t,r=line.rstrip(b'\r\n').split(b'\t');pc=int(p,16);size=int(s);owner=int(o,16) if o else 0;target=int(t,16) if t else 0
            if prev!=(pc,owner):pending.clear()
            prev=(pc+size,owner)
            if not owner and pc not in watch:continue
            pending.append(pc)
            if k==b'native' and pc not in watch and m!=b'RDTSC':continue
            n=Node(pc,size,owner,m.decode(),k.decode(),target,r.decode());i=len(self.nodes);self.nodes.append(n);self.by_pc[pc]=i
            for a in pending:self.at[a-0x401000]=i
            pending.clear()
            if n.kind=='call':self.calls[target].append(pc)
    def idx(self,pc):return self.at[pc-0x401000] if 0x401000<=pc<0x8a4000 else -1
    def succ(self,i):
        n=self.nodes[i]; resume=self.idx(n.pc+n.size);dest=self.idx(n.target)
        if resume>=0 and self.nodes[resume].owner!=n.owner:resume=-1
        if dest>=0:
            owner=self.nodes[dest].owner
            if n.kind=='call' and owner!=n.target:dest=-1
            if n.kind=='branch' and owner!=n.owner and not(n.op=='JMP' and owner==n.target):dest=-1
        if n.kind=='call':return dest,resume
        if n.kind=='branch':return dest,-1 if n.op=='JMP' else resume
        if n.kind in ('stop','ret','initializer') or not n.owner:return -1,-1
        return resume,-1

class Edges:
    def __init__(self,g,cuts):
        self.next=[];self.ret=bytearray(len(g.nodes));self.choice={};rev=defaultdict(list);q=deque()
        for i,n in enumerate(g.nodes):
            a,b=g.succ(i) if n.pc not in cuts else (-1,-1);self.next.append((a,b))
            if n.kind=='ret':self.ret[i]=1;q.append(i)
            for j in {a,b}:
                if j>=0:rev[j].append(i)
        while q:
            child=q.popleft()
            for i in rev[child]:
                if self.ret[i]:continue
                a,b=self.next[i]
                if g.nodes[i].kind=='call' and not(a>=0 and b>=0 and self.ret[a] and self.ret[b]):continue
                self.ret[i]=1;self.choice[i]=(a,b) if g.nodes[i].kind=='call' else (child,);q.append(i)
    def witness(self,g,goal,roots,changed):
        # Backward BFS for one shortest event prefix. A skipped direct call needs a
        # finite derivation ending at a RET; expand that derivation for its W25 obligations.
        rev=defaultdict(list)
        for i,(a,b) in enumerate(self.next):
            if a>=0:rev[a].append((i,False))
            if b>=0 and (g.nodes[i].kind!='call' or a>=0 and self.ret[a]):rev[b].append((i,True))
        end=g.by_pc[goal];q=deque([end]);parent={end:None}
        while q:
            j=q.popleft()
            for i,right in rev[j]:
                if i not in parent:parent[i]=(j,right);q.append(i)
        for r in sorted(roots):
            i=g.idx(r);need(i in parent,'unreachable witness');chain=[];new=[];guarded=[];solved=set()
            while i!=end:
                n=g.nodes[i];j,right=parent[i]
                if n.pc in changed:new.append(n.pc)
                if n.pc in PARENTS:guarded.append(n.pc)
                if n.kind=='call':
                    if right:
                        todo=[self.next[i][0]]
                        while todo:
                            v=todo.pop()
                            if v in solved:continue
                            solved.add(v);z=g.nodes[v]
                            if z.pc in changed:new.append(z.pc)
                            if z.pc in PARENTS:guarded.append(z.pc)
                            todo.extend(reversed(self.choice.get(v,())))
                    else:chain.append(n.pc)
                i=j
            yield r,chain,sorted(set(new)),sorted(set(guarded))
    def prefix(self,g,root):
        entry=g.idx(root);need(entry>=0,'unlisted seed');paths={entry:()};q=deque([entry])
        while q:
            i=q.popleft();a,b=self.next[i];n=g.nodes[i];path=paths[i]
            if n.kind=='call' and (a<0 or not self.ret[a]):b=-1
            for j in (a,b):
                if j>=0 and j not in paths:paths[j]=path+(n.pc,) if n.kind=='call' and j==a else path;q.append(j)
        return paths
    def reverse_roots(self,g,goal,roots):
        # Can contact goal without mismatching any resume; entering a callee and matched skipping are different edges.
        rev=defaultdict(list)
        for i,(a,b) in enumerate(self.next):
            if a>=0:rev[a].append(i)
            if b>=0 and (g.nodes[i].kind!='call' or a>=0 and self.ret[a]):rev[b].append(i)
        hit={g.by_pc[goal]};q=deque(hit)
        while q:
            for j in rev[q.popleft()]:
                if j not in hit:hit.add(j);q.append(j)
        return {r for r in roots if g.idx(r) in hit}

def parent_ok(pc,stack):
    if not stack or stack[-1] not in PARENTS[pc]:return False
    if stack[-1] in ANCESTRY:return stack==ANCESTRY[stack[-1]]
    if stack[-1]==0x62212f:return stack[-3:]==(0x6237e6,0x623572,0x62212f)
    return True

def active(g,root,extra_cuts=()):
    # Exact active call identities, not guest stack values. No service body, indirect edge, callback or RDTSC pass.
    seen=set();q=deque([(g.idx(root),())]);hits={};held=set(extra_cuts)
    while q:
        i,stack=q.popleft()
        if i<0 or (i,stack) in seen:continue
        need(len(stack)<48 and len(seen)<200000,'incomplete structural frontier');seen.add((i,stack));n=g.nodes[i];a,b=g.succ(i)
        why=None
        if n.kind in ('stop','initializer'):why=n.reason or n.kind
        elif n.pc in held:why='cut'
        elif n.op=='RDTSC':why='missing-cpu-feature'
        elif n.pc in (0x401212,0x40349a) and not stack:why='missing-parent'
        elif n.pc in PARENTS and not parent_ok(n.pc,stack):why='wrong-parent' if stack else 'missing-parent'
        elif n.pc==0x68b5d2:why='paired-history-not-proved'
        if why is not None:hits.setdefault((n.pc,why),set()).add(stack);continue
        if n.kind=='ret':
            if stack:
                caller=g.nodes[g.by_pc[stack[-1]]]; resume=g.idx(caller.pc+caller.size)
                if resume>=0 and g.nodes[resume].owner==caller.owner:q.append((resume,stack[:-1]))
        elif n.kind=='call':q.append((a,stack+(n.pc,)))
        else:q.extend((j,stack) for j in (a,b) if j>=0)
    return hits

# All typed register inputs precede that operation's output. No opcode is evaluated.
# Track individual covered register bytes; a narrow low write cannot define the rest.
VOL=tuple('EAX ECX EDX'.split())
def use_def(ops,mask):
    seen=[];writes=[]
    for op,out,ins in ops:
        for v in ins:
            if v[0]!='register':continue
            for i in range(max(0,v[1]),min(12,v[1]+v[2])):
                if mask & 1<<i and VOL[i//4] not in seen:seen.append(VOL[i//4])
        if out and out[0]=='register':
            for i in range(max(0,out[1]),min(12,out[1]+out[2])):
                if mask & 1<<i:mask ^= 1<<i;writes.append(i)
    return mask,seen,writes

def pic(raw):
    e=struct.unpack_from('<I',raw,60)[0];n,sz=struct.unpack_from('<H',raw,e+6)[0],struct.unpack_from('<H',raw,e+20)[0]; opt=e+24;base=struct.unpack_from('<I',raw,opt+28)[0]; spans=[]
    for j in range(n):
        a=opt+sz+40*j;rva,length,start=struct.unpack_from('<III',raw,a+12);spans.append((base+rva,base+rva+length,start))
    def take(pc,count):
        match=[s+pc-l for l,h,s in spans if l<=pc and pc+count<=h];need(len(match)==1,'ambiguous/non-file-backed PE VA');return raw[match[0]:match[0]+count]
    start,length=struct.unpack_from('<II',raw,opt+104);iat,ilen=struct.unpack_from('<II',raw,opt+192);got=[]
    for off in range(base+start,base+start+length,20):
        orig,time,forward,dll,table=struct.unpack('<IIIII',take(off,20))
        if not dll:break
        if take(base+dll,12).lower()!=b'msvcr80.dll\0':continue
        need(orig and not time and not forward,'unbound CRT import descriptor')
        for target,slot,name in [(0x694fc6,0x8a46a0,b'??3@YAXPAX@Z'),(0x69501a,0x8a4658,b'??_V@YAXPAX@Z'),(0x694fd8,0x8a4690,b'??2@YAPAXI@Z')]:
            index=slot-base-table;need(0<=index and not index%4 and base+iat<=slot<base+iat+ilen,'slot not in CRT IAT');hint=int.from_bytes(take(slot,4),'little');need(take(base+orig+index,4)==take(slot,4) and take(base+hint+2,len(name)+1)==name+b'\0' and take(target,6)==b'\xff\x25'+struct.pack('<I',slot),'operator PE import mismatch');got.append(target)
    need(len(got)==3,'missing or duplicated CRT imports');return take

def typed(inputs,ranges):
    data=inputs.get(GZ); widths=inputs.get(GZ+'.widths'); bands=list(rows(inputs.get(GZ+'.tsv')));rev={}
    for band in bands:
        b=int(band['band_va'],16)
        if not any(lo<b+65536 and hi>b for lo,hi in ranges):continue
        p,n=int(band['file_offset']),int(band['compressed_bytes']);w=int(band['widths_offset'])
        for line in gzip.decompress(data[p:p+n]).splitlines():
            pc=int(line[1:line.index(b',')]);count=line.count(b'["space",')
            if any(lo<=pc<hi for lo,hi in ranges):
                _,size,op,ops=json.loads(line);rev[pc]=(size,op,ops,widths[w:w+count]);need(sum(x[0] in ('LOAD','STORE') for x in ops)==count,'selector join')
            w+=count
        need(w==int(band['widths_offset'])+int(band['widths_bytes']),'sidecar coverage')
    return rev


def expansion(text):
    out=set()
    for part in filter(None,text.split(',')):
        ends=list(map(int,part.split('-')));out.update(range(ends[0],ends[-1]+1))
    return out

RANGES=[(0x622153,0x62218d),(0x6231f3,0x6231fe),(0x623572,0x623589),(0x65a227,0x65a255),(0x65a59e,0x65a5aa),(0x658e40,0x658e4f),(0x623101,0x623128),(0x5a73dd,0x5a7453),(0x6a3f25,0x6a3f50),(0x6262b7,0x6262ce),(0x621368,0x62136d)]

def material(inp):
    take=pic(inp.get(IMAGE)); tr=typed(inp,RANGES); idx=rows(inp.get(W22+'functions.tsv')); owners={}
    for row in idx:
        for pair in row['inclusive_ranges'].split(';'):
            if not pair:continue
            lo,hi=map(lambda s:int(s,16),pair.split('-'))
            for a,b in RANGES:
                if max(lo,a)>=min(hi+1,b):continue
                for pc in tr:
                    if a<=pc<b and lo<=pc and pc+tr[pc][0]-1<=hi:owners.setdefault(pc,set()).add((int(row['entry_va'],16),row['thunk']))
    return take,tr,owners

def exact_call(n,target,take):
    raw=take(n.pc,n.size);return n.op=='CALL' and n.size==5 and n.target==target and raw[:1]==b'\xe8' and n.pc+5+int.from_bytes(raw[1:],'little',signed=True)==target

def trace(g,tr,site,start,mask):
    details=[];pc=start
    while pc in tr:
        size,op,ops,_=tr[pc]; n=g.nodes[g.by_pc[pc]];need(op==n.op and size==n.size,'typed row mismatch');mask,read,writes=use_def(ops,mask)
        if read:details.append((pc,'input-before-definition',','.join(read)));break
        if writes:details.append((pc,'write',';'.join(f'{VOL[r//4]}:{r%4}' for r in writes)))
        if mask==0 or n.kind!='native':
            details.append((pc,'all-covered' if mask==0 else n.kind,';'.join(VOL[i//4]+':'+str(i%4) for i in range(12) if mask>>i&1)));break
        pc+=size
    return mask,details


def emitted(inp,g,tr,ranges):
    """Read direct register accessor statements in the sealed generated operation bodies.
    With s.put(...,s.reg(...)), the value argument is necessarily read before the write.
    A template parameter is never substituted or calculated; all offsets/widths here are literal.
    """
    gen=W25+'generated/';bands={};bodies={};proof={};metadata={}
    for pc,(size,op,ir,w) in tr.items():
        if not any(lo<=pc<hi for lo,hi in ranges):continue
        band=pc>>16
        if band not in bands:bands[band]=inp.get(gen+f'bands/{band<<16:08x}.cpp')
        name=hex(pc).encode();marker=b'case '+name+b':\n';s=bands[band];p=s.index(marker)+len(marker);need(s.find(marker,p)<0,'nonunique dispatch case '+hex(pc));p=s.index(b'\n',p)+1;code=s[p:s.index(b'\n',p)]
        kind=g.nodes[g.by_pc[pc]].kind
        if kind=='ret' or kind=='call':
            need(code.startswith(b'return '+kind.encode()+b'(m,'),'unexpected transfer in tail');metadata[pc]=(size,op,[],w);proof[pc]=(code.decode(),[],[]);continue
        m=re.search(rb'(op_\w+_([0-9a-f]{16}))\(m,'+name+rb'[,)]',code);need(m is not None,'unexpected scoped call '+hex(pc));symbol=m[1];bucket=m[2][:1].decode();key=gen+'operations/'+bucket+'.cpp'
        if key not in bodies:bodies[key]=inp.get(key)
        where=b' '+symbol+b'(Client& m,u32 pc';s=bodies[key];p=s.index(where)+len(where);need(s.find(where,p)<0,'duplicate operation '+symbol.decode());body=s[p:s.index(b'\n}',p)]
        ops=[];reads=[];writes=[]
        for line in body.splitlines()[1:]:
            ri=re.findall(rb's\.reg\((\d+),(\d+)\)',line);wo=re.findall(rb's\.put\((\d+),(\d+),',line);need(line.count(b's.reg(')==len(ri) and line.count(b's.put(')==len(wo)<=1,'nonliteral GPR accessor');need(not re.search(rb'\b(?:if|switch|for|while)\s*\(|\bm\.|s\.(?!reg\(|put\(|load\(|store\(|set_flag\(|prior_flag\(|keep_unknown\(5[12][0-9],|flag\(|retire\(|invalidate\()',line),'unreviewed helper or control in scoped kernel '+line.decode())
            iv=[['register',int(a),int(b)] for a,b in ri];ov=[['register',int(a),int(b)] for a,b in wo];reads.extend(v[1:] for v in iv if v[1]<12);writes.extend(v[1:] for v in ov if v[1]<12)
            if iv or ov:ops.append(('statement',ov[0] if ov else None,iv))
        metadata[pc]=(size,op,ops,w);proof[pc]=(symbol.decode(),reads,writes)
    return metadata,proof

def storage_rows(g,services,paths):
    return [(i,n) for i in paths if (n:=g.nodes[i]).target in (0x694fc6,0x69501a) and n.kind in ('stop','service') and n.op=='CALL']

def nearest(g,services):
    arcs=defaultdict(list); release=defaultdict(list)
    for n in g.nodes:
        if n.op=='CALL' and n.kind in ('stop','service') and n.target in (0x694fc6,0x69501a) and n.owner:release[n.owner].append(n)
        if n.kind=='call' or n.kind=='branch' and n.op=='JMP':
            j=g.idx(n.target)
            if j>=0 and g.nodes[j].owner==n.target and n.owner!=n.target:arcs[n.owner].append((n.pc,n.target))
    for root in PHASE:
        paths={root:()};q=deque([root]);best={};allrows=[]
        while q:
            own=q.popleft();path=paths[own]
            for n in release[own]:
                key=(n.kind,n.target);d=best.setdefault(key,len(path))
                if d==len(path):allrows.append((n,path))
            for pc,t in arcs[own]:
                if t not in paths:paths[t]=path+(pc,);q.append(t)
        for n,path in sorted(allrows,key=lambda v:v[0].pc):yield(hex(root),hex(n.pc),hex(n.owner),FAMILIES[n.target],n.kind,len(path),vlist(path))

def main(root,out):
    inp=Inputs(root);take,tr,owner_sets=material(inp);gen=W25+'generated/';take_reg=rows(inp.get(GZ+'.registers.tsv'));rr={(int(r['offset'],16),int(r['bytes'])):r['name'] for r in take_reg};need([rr[i,4] for i in (0,4,8)]==list(VOL),'register identities')
    control=json.loads(inp.get(W25+'checks/postflight.log'))['exposure'];seeds=[int(s.split('\t')[0],16) for s in control['seeds']];need(len(seeds)==len(set(seeds))==1388,'root scope');ctors={int(r['root'],16):int(r['slot_index']) for r in rows(inp.get(W25+'checks/constructors.tsv'))};need(set(seeds[:1301])==set(ctors),'constructor scope')
    for r,slot in ctors.items():need(int.from_bytes(take(0x8a4a48+4*slot,4),'little')==r,'PE root mismatch')
    services={int(r['va'],16):r['service'] for r in rows(inp.get(gen+'services.tsv'))};new={int(r['pc'],16) for r in rows(inp.get(W25+'approved.tsv'))};oldrel={int(r['pc'],16) for r in rows(inp.get(W18+'approved.tsv')) if r['service'].startswith('release_')};need(len(services)==1902 and len(new)==951 and new<=services.keys() and oldrel=={0x403b0a,0x605e7b,0x62236c},'service seal')
    frames={int(s,16) for s in re.findall(rb'^\{(0x[0-9a-f]+),[^\n]+,FrameAction::',inp.get(gen+'program.cpp'),re.M)};need(len(frames)==16,'frame set');watch=set(tr)|set(seeds)|set(PARENTS)|{0x694c8c,0x68b5d2}|frames
    g=Graph(inp.get(gen+'sites.tsv'),watch);guard=set(PARENTS)|{0x694c8c,0x68b5d2}|frames|{n.pc for n in g.nodes if n.kind in ('bind','invoke')};need(all(p in g.by_pc for p in guard),'missing protected contact')
    need(g.calls[0x622070]==[0x6231f3,0x623572] and g.calls[0x626270]==[0x6263da] and g.calls[0x65a190]==[0x65a59e] and not g.calls[0x623010], 'direct caller roster')
    need(take(0x694fc6,6).hex()=='ff25a0468a00' and take(0x69501a,6).hex()=='ff2558468a00' and take(0x694fd8,6).hex()=='ff2590468a00','literal provider thunks')
    for pc in tr:
        n=g.nodes[g.by_pc[pc]];size,op,ops,widths=tr[pc];need((n.size,n.op)==(size,op) and owner_sets.get(pc,set())==({(n.owner,'0')} if n.owner else set()),'owner/width/typed join '+hex(pc))
    historical={int(r['pc'],16):r for r in rows(inp.get(W18+'output/StartupOwners/inventory.tsv')) if int(r['pc'],16) in (*HOLDS,*FOCAL)}
    for pc in (*HOLDS,0x6262c2):
        n=g.nodes[g.by_pc[pc]];h=historical[pc];need(n.kind=='stop' and n.reason=='call-thunk' and exact_call(n,int(h['target'],16),take) and take(pc,5).hex()==h['encoding'] and n.owner==int(h['owner'] or '0',16),'historical site mismatch')
    for sub,field,value in [('NewGuard/per_site.tsv','reason','0x6262c0 8801: no full literal size; intervening store not a disjoint fixed ESP store'),('NewWitness/witness.tsv','decision','not-displacement-addressed:8801')]:
        pick=[r for r in rows(inp.get(W18+'output/'+sub)) if r['pc']=='0x6262c2'];need(len(pick)==1 and pick[0][field]==value,'lost W18 allocation hold')
    need(g.nodes[g.by_pc[0x5a73e3]].target==0x5a743e and take(0x6262bb,7).hex()=='68d00300008801','entry or intervening store mismatch')
    # Source text and lifted-kernel product, not the execution of either.
    source=W25+'source/tools/lift/';runtime={s:inp.get(source+s) for s in ('whole/release_storage.hpp','guest_heap.hpp','whole/service.cpp','whole/vector_frame.hpp','whole/scale_storage.hpp','whole/ctor_storage.hpp','startup.py')}
    need(b'if (!ptr) return ok;' in runtime['guest_heap.hpp'] and b'GuestHeap::release_new_array_storage' in runtime['whole/release_storage.hpp'] and b'stage_external_clobbers(step)' in runtime['whole/service.cpp'],'legacy semantics')
    ker=inp.get(gen+'operations/9.cpp').split(b'void op_XOR_988346022badd88f(',1)[1].split(b'\n}',1)[0];need(ker.index(b's.put(4,4,Word{0})')<ker.index(b's.reg(4,4)') and b'op_XOR_988346022badd88f(m,0x6a3f3f' in inp.get(gen+'bands/006a0000.cpp'),'emitted XOR effects')
    trace_rows=[]; cases=[(0x62216d,0x622172,4095,0),(0x62216d,0x6231f8,0xf0,0x6231f3),(0x62216d,0x623577,0xf0,0x623572),(0x65a235,0x65a23a,4095,0),(0x65a235,0x65a5a3,0xf00,0x65a59e),(0x62310a,0x62310f,4095,0),(0x6a3f34,0x6a3f39,4095,0)]
    expected=[(240,0x62218a,'ret'),(0,0x6231fa,'all-covered'),(0,0x623586,'all-covered'),(3840,0x65a252,'ret'),(3840,0x65a5a5,'call'),(3854,0x623127,'ret'),(None,0x6a3f3f,'input-before-definition')]
    for (pc,start,mask,caller),(want,end,why) in zip(cases,expected):
        rem,events=trace(g,tr,pc,start,mask);need((want is None or rem==want) and events[-1][:2]==(end,why),'suffix witness '+hex(pc)+' '+repr(events))
        for va,label,what in events:trace_rows.append((hex(pc),hx(caller or None),hex(start),hex(va),take(va,tr[va][0]).hex(),label,what))
    emit(out,'volatile','pc caller start witness bytes event register_bytes',sorted(trace_rows,key=lambda r:tuple(int(r[i] or '0',16) for i in (0,1,2,3))))
    ranges=[(0x622172,0x62218d),(0x6231f8,0x6231fe),(0x623577,0x623589),(0x65a23a,0x65a255),(0x65a5a3,0x65a5aa),(0x658e40,0x658e4f),(0x62310f,0x623128),(0x6a3f39,0x6a3f4e)]
    product,kernels=emitted(inp,g,tr,ranges); machine=inp.get(source+'integer/machine.hpp');need(b'next.gpr_known &= ~gpr_mask(0, 12);' in machine,'external mask changed');prog=inp.get(source+'whole/program.cpp');need(b'(pc != 0x401287 && pc != 0x4012a1)' in prog and b'return step.ret(cleanup);' in prog,'ordinary RET veneer changed')
    for marker in (b'Transfer call(u32 owner',b'Transfer ret(unsigned cleanup'):
        body=machine.split(marker,1)[1].split(b'\n    }',1)[0];need(re.findall(rb'\breg\(([^)]+)\)',body)==[b'esp, 4'],'ordinary call/return GPR use')
    extra=[(0x65a235,0x658e40,0xf00,0x65a5a5),(0x65a235,0x658e48,0xf00,0x65a5a5),(0x65a235,0x658e4c,0xf00,0x65a5a5)]
    actual=expected[:-1]+[(0,0x6a3f49,'all-covered'),(0xf00,0x658e46,'branch'),(0,0x658e48,'all-covered'),(0,0x658e4c,'all-covered')];prodrows=[]
    for (pc,start,mask,caller),(want,end,why) in zip(cases+extra,actual,strict=True):
        rem,events=trace(g,product,pc,start,mask);need(rem==want and events[-1][:2]==(end,why),'emitted suffix mismatch '+hex(pc)+' '+repr(events))
        for va,label,what in events:prodrows.append((hex(pc),hx(caller or None),hex(start),hex(va),kernels[va][0],label,what))
    need(g.nodes[g.by_pc[0x658e46]].target==0x658e4c and tr[0x658e48][1]=='XOR' and use_def(tr[0x658e48][2],0xf00)[1]==['EDX'],'alternate branch did not preserve historical XOR edge')
    emit(out,'emitted_volatile','pc caller start witness emitted event register_bytes',sorted(prodrows,key=lambda r:tuple(int(r[i] or '0',16) for i in (0,1,2,3))))
    alloc=inp.get(source+'whole/allocation.hpp');path=inp.get(source+'whole/win_paths.hpp');need(b'frame.site.va == 0x401212' in alloc and b'!m.policy.depth()' in alloc and b'frame.site.va != 0x40349a' in path and b'!policy.depth()' in path,'nonempty frame gate')
    emit(out,'cuts','pc owner kind role',[(hex(p),hex(g.nodes[g.by_pc[p]].owner),g.nodes[g.by_pc[p]].kind,'frame' if p in frames else 'registration' if p==0x694c8c else 'constructor-second' if p==0x68b5d2 else 'named-parent' if p in PARENTS else 'sealed') for p in sorted(guard)])
    starts={p for lo,hi in RANGES for p in tr if lo<=p<hi}; emit(out,'identity','pc owner bytes mnemonic kind target selector_widths',[(hex(p),hx(g.nodes[g.by_pc[p]].owner or None),take(p,tr[p][0]).hex(),tr[p][1],g.nodes[g.by_pc[p]].kind,hx(g.nodes[g.by_pc[p]].target or None),tr[p][3].hex()) for p in sorted(starts)])
    emits=[]; phase_rows=[]; expected_new={};roots=set(seeds)
    for mode,extra in [('guard_contacts_terminal',guard),('guard_continuations_structural_only',set())]:
        archive=control['profiles'][mode];curr=Edges(g,extra);prev=Edges(g,extra|new)
        for pc in FOCAL:
            before=prev.reverse_roots(g,pc,roots);after=curr.reverse_roots(g,pc,roots);delta=after-before;need(not before-after,'nonmonotone');a=expansion(archive['new_contacts'].get(hex(pc)+'/stop/call-thunk',''));need(delta=={seeds[i] for i in a},'W25 postflight root delta differs')
            if hex(pc) in archive['baseline_watched_contacts']:need(before=={seeds[i] for i in expansion(archive['baseline_watched_contacts'][hex(pc)])},'W25 unchanged roots differ')
            for rootva in sorted(after):emits.append((hex(pc),hex(rootva),ctors.get(rootva,''),mode,'new' if rootva in delta else 'unchanged',control['seeds'][seeds.index(rootva)].split('\t')[1]))
            expected_new[pc,mode]=delta
        for r in PHASE:
            paths=curr.prefix(g,r)
            for i,n in storage_rows(g,services,paths):phase_rows.append((hex(r),hex(n.pc),mode,n.kind,FAMILIES[n.target],vlist(paths[i]),vlist(c+5 for c in paths[i])))
    emit(out,'contacts','pc root ctor_slot profile w25_change role',sorted(emits,key=lambda x:(int(x[0],16),int(x[1],16),x[3])))
    emit(out,'phase_release','root pc profile kind family active_calls active_resumes',sorted(phase_rows,key=lambda x:(int(x[0],16),int(x[1],16),x[2])))
    emit(out,'nearest','root pc owner family kind lexical_depth calls_or_tail_jumps',nearest(g,services))
    startup={r['name']:r for r in json.loads(inp.get(W25+'checks/startup.json'))['native_review']};true_rows=[]
    for r in PHASE:
        phase=PHASE[r];arch=startup[phase];need(not arch['truncated'],'archived startup was truncated');hits=active(g,r);real={p for p,why in hits};need(real=={int(h['va'],16) for h in arch['first_stops']},'exact caller frontier disagreement '+phase+repr(real))
        for h in arch['first_stops']:
            p=int(h['va'],16);stack=tuple(int(s,16)-5 for s in h['pending_resumes']);cause=h['cause'];key=cause if cause in ('missing-parent','wrong-parent') else g.nodes[g.by_pc[p]].reason
            need(stack in hits.get((p,key),()),'archived pending caller chain disagreement '+hex(p))
        for (p,why),stacks in hits.items():
            for stack in sorted(stacks):true_rows.append((hex(r),hex(p),why,vlist(stack),vlist(c+5 for c in stack)))
    emit(out,'active','root pc cause active_calls active_resumes',sorted(true_rows,key=lambda x:(int(x[0],16),int(x[1],16),x[3])))
    # All exact caller VAs used as active-stack evidence must really have an E8 and their own
    # same-owner resume; no stopped transfer is repurposed into a frame or a callback.
    frame_pcs={int(c,16) for row in true_rows for c in row[3].split(';') if c}|{0x623572,0x6237e6,0x6263da,0x65a59e,0x65a5a5}
    caller_rows=[]
    for pc in sorted(frame_pcs):
        n=g.nodes[g.by_pc[pc]];resume=g.idx(pc+n.size);need(n.kind=='call' and exact_call(n,n.target,take) and resume>=0 and g.nodes[resume].owner==n.owner,'active call frame mismatch')
        caller_rows.append((hex(pc),hex(n.owner),take(pc,5).hex(),hex(n.target),hex(pc+5)))
    emit(out,'callers','pc owner bytes target resume',caller_rows)
    # Reconcile the grandfathered positive sites with the caller-aware first frontier. A stopped
    # callee is never entered, and removing a guarded call does not silently remove its branch bypass.
    app=0x42f170;cut_report=[]
    for blocked in [0x622119,0x7b2495,0x62212f,0x7b2822,0x62213d,0x62214e,0x6231f3,0x623572,0x62350f,0x50aac3]:
        h=active(g,app,{blocked});contact=any(p==0x62216d for p,_ in h);cut_report.append((hex(app),hex(blocked),hex(0x62216d),int(contact),'matched-parent'))
        need(contact==(blocked in (0x7b2822,0x623572,0x62350f,0x50aac3)),'app cut mismatch '+hex(blocked))
    for r in [0x623e00,0x6236e0,0x6234c0]:
        for blocked in (0,0x7b2495,0x7b2822,0x62350f,0x623572):
            h=active(g,r,{blocked} if blocked else ());contact=any(p==0x62216d for p,_ in h);cut_report.append((hex(r),hx(blocked or None),hex(0x62216d),int(contact),'matched-parent'))
    emit(out,'cut_effects','root terminal_cut goal contact profile',sorted(cut_report,key=lambda r:(int(r[0],16),int(r[1] or '0',16))))
    relaxed=Edges(g,set());rrow=[]
    for r,stack,oblig,named in relaxed.witness(g,0x62216d,[0x42f170,0x623e00],new):rrow.append((hex(r),hex(0x62216d),vlist(stack),vlist(c+5 for c in stack),vlist(oblig),vlist(named)))
    emit(out,'release_prefixes','root pc active_calls active_resumes prior_w25_allocations_on_one_derivation named_gate_contacts_on_one_derivation',rrow)
    hold_reasons={0x5a744b:(0x5a73e3,'foreign-in-span arrival 0x5a743e bypasses 0x5a7437 reload; retained hold'),0x621368:(0x621368,'no W22 full-span owner or W25 owned continuation'),0x62216d:(0x62218a,'ECX undefined across RET 12; both listed caller resumes subsequently define ECX; old origin and protected history not proved'),0x62310a:(0x623127,'only AL defined; EAX upper bytes and EDX missing through RET; no ordinary direct caller'),0x65a235:(0x65a252,'EDX undefined through RET 4 and following caller CALL 0x65a5a5'),0x6a3f34:(0x6a3f3f,'W22 typed XOR reads ECX before write; W25 emitted self-XOR puts zero first; retain historical hold'),0x6262c2:(0x6262c0,'allocation, not release; intervening byte store through ECX is not proved disjoint from pushed size or protected memory')}
    emit(out,'retained','pc owner resume family witness reason',[(hex(p),hx(g.nodes[g.by_pc[p]].owner or None),hx(p+5 if g.nodes[g.by_pc[p]].owner else None),FAMILIES[g.nodes[g.by_pc[p]].target],hex(w),why) for p,(w,why) in sorted(hold_reasons.items())])
    # Guard-cut witnesses include their own skipped callees' finite RET derivations.
    goal=0x6262c2; profiles=[expected_new[goal,m] for m in ('guard_contacts_terminal','guard_continuations_structural_only')];need(len(profiles[0])==23 and profiles[0]==profiles[1],'allocation contact drift');newrows=[]
    strict=Edges(g,guard)
    for r,stack,oblig,guarded in strict.witness(g,goal,profiles[0],new):
        need(oblig and not guarded and stack[-1]==0x6263da,'unexpected allocator witness');newrows.append((hex(r),ctors.get(r,''),hex(goal),vlist(stack),vlist(c+5 for c in stack),vlist(oblig)))
    emit(out,'allocation_prefixes','root ctor_slot pc active_calls active_resumes prior_w25_allocations_on_one_derivation',newrows)
    need(all(row[-1]=='0x62646f' for row in newrows),'unexpected prior allocations');need(not Edges(g,guard|{0x62646f}).reverse_roots(g,goal,roots),'earlier allocation cut did not remove allocator frontier')
    # Each exact witness uses only 62646f among W25 additions; now check the converse by leaving all other new calls terminal.
    need(Edges(g,guard|(new-{0x62646f})).reverse_roots(g,goal,roots)==profiles[0],'62646f-alone frontier differs')
    emit(out,'pins','sha256 input',[(h,p) for p,h in sorted(inp.used.items())]);print(f'W25 sealed, 1388 independent seeds; {len(guard)} historical guard cuts, {len(true_rows)} phase frontier tuples, {len(newrows)} newly exposed allocator caller tuples. No release grant.')


def controls():
    cases=0
    def chk(ok,label):
        nonlocal cases
        need(ok,'control: '+label);cases+=1
    def e(pc,owner,m,k,d=0,size=1):return '\t'.join([hex(pc),str(size),'1',hex(owner),m,k,hex(d) if d else '','hold' if k=='stop' else ''])+'\n'
    a,b,c,d,f=0x401000,0x401020,0x401040,0x401060,0x401080
    # Three callers, one no-return cycle, one stopped literal and an unrelated RET.
    raw=(e(a,a,'CALL','call',b,5)+e(a+5,a,'RET','ret')+e(b,b,'CALL','call',b,5)+e(b+5,b,'RET','ret')+e(c,c,'CALL','stop',b,5)+e(c+5,c,'RET','ret')+e(d,d,'CALL','call',f,5)+e(d+5,d,'RET','ret')+e(f,f,'RET','ret')).encode()
    g=Graph(raw,set());x=Edges(g,set());paths=lambda p:{g.nodes[i].pc for i in x.prefix(g,p)}
    chk(paths(a)=={a,b},'cycle has no matched base RET');chk(paths(c)=={c},'stopped E8 literal not an edge');chk(paths(d)=={d,f,d+5},'matched caller resumes only own frame');chk(not Edges(g,{d}).ret[g.idx(d)],'cut removes call');chk(not x.ret[g.idx(b)],'unreachable local RET cannot summarize recursion')
    chk(parent_ok(0x7b2822,(0x6237e6,0x623572,0x62212f)),'exact prefix');chk(not parent_ok(0x7b2822,(0x6231f3,0x62212f)),'wrong outer prefix');chk(not parent_ok(0x7b2822,(0x6237e6,0x623572,0x62214e)),'suffix is not prefix');chk(not parent_ok(0x7b2822,(0x623572,0x6237e6,0x62212f)),'permuted ancestors');chk(not parent_ok(0x4014fb,()),'missing WinMain parent');chk(not parent_ok(0x42b3c5,(0x401600,)),'missing config grandparent');chk(not parent_ok(0x623e3e,(0x42f1a3,)),'isolated app missing ancestry');chk(parent_ok(0x623e3e,(0x694e24,0x401611,0x42f1a3)),'exact app ancestry');chk(not parent_ok(0x623e3e,(a,0x694e24,0x401611,0x42f1a3)),'absolute app ancestry')
    v=lambda i,w:['register',i,w];chk(use_def([('COPY',v(0,1),[])],4095)[0]==4094,'partial AL does not define EAX');chk(use_def([('COPY',v(4,4),[v(4,4)])],240)[1]==['ECX'],'read precedes full write');chk(use_def([('COPY',v(4,4),[]),('COPY',None,[v(4,4)])],240)[:2]==(0,[]),'write before later read');chk(use_def([('COPY',None,[v(5,1)])],240)[1]==['ECX'],'partial input alias');chk(use_def([('COPY',v(4,4),[v(8,2)])],240)[:2]==(0,[]),'DX read independent of ECX');chk(use_def([('COPY',v(4,4),[v(8,2)])],4080)[1]==['EDX'],'do not suppress stale source')
    rec=Node(a,5,a,'CALL','stop',b,'call-thunk');disp=struct.pack('<i',b-a-5)
    for lead,want in [(b'\xe8',True),(b'\xe9',False),(b'\xff',False)]:chk(exact_call(rec,b,lambda p,n:lead+disp)==want,'direct E8 identity')
    chk(not exact_call(rec,b+1,lambda p,n:b'\xe8'+disp),'wrong family target');chk(not exact_call(rec,b,lambda p,n:b'\xe8'+struct.pack('<i',b-a-4)),'wrong E8 displacement')
    split=Graph((e(a,a,'NOP','native')+e(a+1,a+1,'RET','ret')+e(b,b,'JMP','branch',a+1)+e(c,c,'JZ','branch',a+1)+e(c+1,c,'RET','ret')+e(d,d,'CALL','call',f,5)+e(d+5,d,'RET','ret')+e(f,f,'CALL','service',b,5)+e(f+5,f,'RET','ret')).encode(),{a});se=Edges(split,set());chk(se.next[split.idx(a)]==(-1,-1),'no fallthrough across owner');chk(se.next[split.idx(b)][0]==split.idx(a+1),'exact entry tail JMP');chk(se.next[split.idx(c)][0]==-1,'conditional cannot skip into another owner');chk(list(se.witness(split,d+5,[d],{f}))[0][2]==[f],'matched callee obligation kept after return');chk(not Edges(split,{f}).reverse_roots(split,d+5,{d}),'blocking callee suppresses only its own resume')
    print(f'{cases} synthetic adverse/control checks passed')


def compare_peer(out,peer):
    pins={'active.tsv':'4bb43eab3cb498177dd992ae03aea7b32928c19a45ab28b879a06706ac86dd8f','exposures.tsv':'4e622f0841e869a4e1b2100dadf448eaada813d976f823d7f7f84b0140e0e156','guards.tsv':'c1482d6196602dd653b9bfea3ba3bddaf76133113965c87d551f8dd70dd86e05'}
    data={p:(peer/p).read_bytes() for p in pins};need(all(digest(data[p])==h for p,h in pins.items()),'peer baseline evidence SHA mismatch');need(data['active.tsv']==(out/'active.tsv').read_bytes(),'active caller-resume sets differ')
    peer_alloc={int(r['root'],16) for r in rows(data['guards.tsv']) if r['pc']=='0x6262c2' and r['before']=='emitted-stop'};ours_alloc={int(r['root'],16) for r in rows((out/'allocation_prefixes.tsv').read_bytes())};need(peer_alloc==ours_alloc and len(peer_alloc)==23,'peer allocator origins differ')
    exp=list(rows(data['exposures.tsv']));peer_rel={int(r['root'],16) for r in exp if r['pc']=='0x62216d'};baseline_rel={int(r['root'],16) for r in rows((out/'contacts.tsv').read_bytes()) if r['pc']=='0x62216d' and r['w25_change']=='unchanged'};need(peer_rel==baseline_rel and len(peer_rel)==15,'peer caller-aware release roots differ');phase_rel={(int(r['root'],16),int(r['pc'],16)) for r in exp if int(r['root'],16) in PHASE};need(phase_rel=={(0x42f170,0x62216d)},'peer phase family frontier differs')
    emit(out,'peer','artifact sha256 comparison',[(p,h,{'active.tsv':'16 identical ordered active caller/resume records','exposures.tsv':'15 matched release roots; singleton App release; WinMain/config none','guards.tsv':'23 exact scalar allocation roots'}[p]) for p,h in sorted(pins.items())]);print('Independent peer: 16 exact active tuples, 23 allocation roots, 15 release roots and all three phase release frontiers agree.')
if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--root',type=Path,default=Path('.'));ap.add_argument('--out',type=Path);ap.add_argument('--controls',action='store_true');ap.add_argument('--peer-results',type=Path,help='optional sealed CleanupLedger baseline tables');args=ap.parse_args()
    if args.peer_results and not args.out:ap.error('--peer-results needs --out')
    if args.controls:controls()
    if args.out:
        main(args.root,args.out)
        if args.peer_results:compare_peer(args.out,args.peer_results)
    elif not args.controls:ap.error('choose --out DIR or --controls')
