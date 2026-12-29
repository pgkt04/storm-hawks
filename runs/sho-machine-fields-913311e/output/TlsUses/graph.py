"""Instruction-label relations only; no register, stack, memory or predicate execution."""
from array import array
from collections import Counter, defaultdict, deque
import io
import re
import struct
from common import BASE, need, word

N = lambda: array('I',[0])
FALL = {b'native',b'service',b'data',b'bind',b'invoke',b'call',b'initializer'}

class Graph:
    def __init__(self,e):
        self.pc=N(); self.owner=N(); self.linear=bytearray(b'\0'); self.sz=bytearray(b'\0'); self.rev=defaultdict(list); self.fork={}; self.call={}; self.ret=[]; self.terminal={};self.effects={};self.roles=roles=defaultdict(set);self.census=Counter()
        self.ids=array('I',[0])*0x4a4000
        block=re.findall(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&\w+\},$',e.program,re.M)
        block=[tuple(int(x,16) for x in row) for row in block]; need(len(block)==45821,'dispatch partitions'); self.blocks=block
        edge_section=e.program.split(b'> edges{{\n',1)[1].split(b'}};\n',1)[0]; self.edges={};self.frames={}
        for l in edge_section.splitlines():
            raw=l[1:-2].split(b','); p,t,n=(int(x,16) for x in raw[:3]);need(p not in self.edges,'duplicate edge'); self.edges[p]=(t,n)
            if len(raw)>3:
                need(len(raw)==7,'frame payload'); self.frames[p]=tuple(raw[3:]);roles['frame'].update([p,t,n,int(raw[-1],16),int(raw[-2],16)])
        need(len(self.edges)==61464 and len(self.frames)==16,'call counts')
        switches={int(r['pc'],16):tuple(int(x,16) for x in r['targets'].split(',')) for r in e.switches}; self.switches=switches
        for r in e.switches:
            addr=int(r['table'],16);need(struct.unpack_from('<5I',e.image,addr-BASE)==switches[int(r['pc'],16)],'PE switch'); roles['switch-cuts'].update(int(r[k],16) for k in ('pc','owner','cmp','ja','default'));roles['switch-cuts'].update(switches[int(r['pc'],16)])
        b=0;prev_end=prev_owner=0; last_push=0; oldb=-1;pending={};f=io.BytesIO(e.sites);next(f)
        for line in f:
            va,size,_,owner,m,k,t,w=line[:-1].split(b'\t');p=int(va,16);n=int(size);o=int(owner,16) if owner else 0;target=int(t,16) if t else 0
            i=len(self.pc);self.pc.append(p);self.owner.append(o);self.sz.append(n);self.ids[p-BASE]=i;self.census[k.decode()]+=1
            while block[b][1]<=p:b+=1
            need(block[b][0]<=p and p+n<=block[b][1] and block[b][2]==o,'scope: partition disagreement')
            if prev_end!=p or prev_owner!=o or not o:
                self.linear[-1]=0;last_push=0
            elif b!=oldb and self.linear[-1]:
                # The generator explicitly returns the next coordinate at a band cut.
                # A CALL with its private resume at the cut already names that resume.
                if self.pc[-2] not in self.edges:
                    band='bands/%08x.cpp'%(self.pc[-2]&~65535)
                    from common import pin
                    src=pin(e.base/band,e.pins[band]);before=self.pc[-2];case=src.split(('case %s:\n'%hex(before)).encode(),1)[1].split(b'case ',1)[0].split(b'default:',1)[0]
                    fall=('return {%s,%s};'%(hex(o),hex(p))).encode()
                    branch=re.escape(('return branch(%s,'%hex(o)).encode())+rb'0x[0-9a-f]+,'+hex(p).encode()+b','
                    need(fall in case or re.search(branch,case),'unconfirmed cross-partition '+hex(p))
            prev_end=p+n;prev_owner=o;oldb=b
            self.linear.append(bool(o and (k in FALL or (k==b'branch' and m!=b'JMP'))))
            if k==b'stop':self.terminal[i]=w.decode()
            if k in {b'service',b'data',b'bind',b'invoke',b'initializer',b'switch'}:
                self.effects[i]=k.decode();roles[k.decode()].add(p)
            if k==b'stop' and w.startswith(b'offline:'):
                roles['policy-stop'].add(p)
                if target: roles['beyond-policy-target'].add(target)
            if m==b'RDTSC':roles['timing'].add(p)
            if m==b'PUSH':last_push=p if n==5 and e.image[p-BASE]==0x68 else 0
            if k==b'call' and target==0x694c8c:
                need(last_push,'exit literal');roles['exit'].add(word(e.image,last_push+1));roles['registrar'].update((p,last_push));roles['registrar-owner'].add(o)
            if m not in (b'PUSH',b'MOV',b'MOVSS'):last_push=0
            if k==b'call' and target in (0x65a6a0,0x6f94a0):roles['method-creator'].add(p);roles['method-creator-owner'].add(o)
            if not o:continue
            if k==b'ret':self.ret.append(i)
            if k in (b'call',b'initializer'):
                need(self.edges.get(p)==(target,p+n),'bad call');pending[i]=(k,(target,));roles['resume'].add(p+n)
            elif k==b'branch':pending[i]=(m,(target,) if target else (p,))
            elif k==b'switch':pending[i]=(k,switches[p])
            elif k not in FALL|{b'stop',b'ret'}:raise ValueError('unhandled kind')
        self.linear[-1]=0;need(len(self.pc)==1423106 and self.census['stop']==59265,'site size')
        for i,(kind,targetpcs) in pending.items():
            o=self.owner[i];ts=tuple(self.ident(x) for x in targetpcs);need(all(ts),'destination not listed')
            if kind in (b'call',b'initializer'):
                need(self.owner[ts[0]]==self.pc[ts[0]] and self.linear[i] and self.owner[i+1]==o,'target/resume')
                self.call[i]=tuple(self.ident(x) for x in (0x694ec8,0x6958aa)) if kind==b'initializer' else ts
                ts=self.call[i]
            elif kind==b'JMP':ts=tuple(t for t in ts if self.owner[t] in (o,self.pc[t]))
            else:ts=tuple(t for t in ts if self.owner[t]==o)
            self.fork[i]=ts
            for t in set(ts): self.rev[t].append(i)
        need(len(self.call)==len(self.edges),'call projection')
    def ident(self,p):return self.ids[p-BASE] if BASE<=p<BASE+len(self.ids) else 0
    def open_fields(self,pcs):
        for p in pcs:
            i=self.ident(p);need(self.terminal.get(i)=='unknown-thread-field' and self.owner[i] and self.owner[i]==self.owner[i+1] and p+self.sz[i]==self.pc[i+1],'not a closed TLS stop');self.linear[i]=1
    def solve(self):
        can=bytearray(len(self.pc));q=deque(self.ret)
        for i in q:can[i]=1
        while q:
            j=q.popleft()
            for i in (j-1,*self.rev.get(j,())):
                if not i or can[i]:continue
                if i in self.call:
                    if not (can[i+1] and all(can[t] for t in self.call[i])):continue
                elif not ((i+1==j and self.linear[i]) or j in self.fork.get(i,())):continue
                can[i]=1;q.append(i)
        return can
    def outgoing(self,i,can,loose):
        if i in self.call:
            for t in self.call[i]:
                yield t
                if not (loose or can[t]):return
        else:yield from self.fork.get(i,())
        if self.linear[i]:yield i+1
    def reverse(self,pcs,can,loose):
        seen=array('H',[0])*len(self.pc);q=deque()
        for k,p in enumerate(pcs):
            i=self.ident(p);need(i and self.owner[i],'unowned seed');seen[i]|=1<<k;q.append(i)
        while q:
            j=q.popleft();bits=seen[j]
            for i in (j-1,*self.rev.get(j,())):
                if not i or (bits&~seen[i])==0:continue
                if i in self.call:
                    if j not in self.outgoing(i,can,loose):continue
                elif not (i+1==j and self.linear[i]) and j not in self.fork.get(i,()):continue
                seen[i]|=bits;q.append(i)
        return seen
    def forward(self,pcs,can,loose):
        seen=set();q=[self.ident(p) for p in pcs]
        while q:
            i=q.pop()
            if i and i not in seen:
                # Include an explicitly named orphan start once, as a dispatch rejection.
                seen.add(i)
                if not self.owner[i]:continue
                if self.linear[i] and i not in self.call:q.append(i+1)
                if i in self.fork:q.extend(self.outgoing(i,can,loose) if i in self.call else self.fork[i])
        return seen
