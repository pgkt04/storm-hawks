"""Bounded byte-def/use on static labels, never evaluating operations or predicates."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from frames import *
from collections import defaultdict,deque
from functools import lru_cache
FLAGS={0x200,0x202,0x204,0x206,0x207,0x20b};CC=set(range(0x1090,0x1094));XMM=set(i+j for i in range(0x1200,0x1400,64) for j in range(16));EXPOSED=frozenset(set(range(4,12))|FLAGS|CC|XMM|set(range(0x10ac,0x10b0)));EAX=frozenset(range(4))
def byteset(v):
    if v[0]!='register':return set()
    k=set(range(v[1],v[1]+v[2]))
    k.update(f for f in FLAGS if 0x280+(f-0x200)//8 in k)
    if 0x10a3 in k:k|=CC
    return k

def uses(g):
    must=set();read=set();conditional=False
    for op,out,ins in g:
        for v in ins:read|=byteset(v)-must
        if op in ('CBRANCH','BRANCH','BRANCHIND'):conditional=True
        if out and not conditional:must|=byteset(out)
    return read&EXPOSED,must&EXPOSED

def aliases(g,current):
    regs=set(current);temp=set();bad=[];conditional=False;reads=set()
    for op,out,ins in g:
        taint=any(v[0]=='unique' and (v[1],v[2]) in temp or byteset(v)&regs for v in ins)
        if taint:
            reads.add(op)
            if op in ('CALLIND','BRANCHIND','RETURN'):bad.append('result-dependent indirect destination')
            if op=='STORE' and (ins[2][0]=='unique' and tuple(ins[2][1:]) in temp or byteset(ins[2])&regs):bad.append('unresolved result-derived spill')
        conditional|=op in ('CBRANCH','BRANCH','BRANCHIND')
        if not out:continue
        # Never equate a flag/branch on a tested result with arbitrary call authority.
        if out[0]=='register' and out[1]<32:
            loc=byteset(out)
            if not conditional:regs-=loc
            if taint:regs|=loc
        if out[0]=='unique':
            key=tuple(out[1:]);temp.discard(key)
            if taint:temp.add(key)
    return regs,bad,reads

class Graph:
    def __init__(self,d):
        self.d=d;b=(d.base/'program.cpp').read_bytes();need(digest(b)==d.cat['files']['program.cpp'],'dispatch pin');self.parts=[];self.edges={};self.parents=defaultdict(list)
        for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::[^}]*)?\},$',b,re.M):
            p,t,r=(int(v,16) for v in m.groups());self.edges[p]=(t,r);self.parents[t].append((p,r))
        for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&\w+\},$',b,re.M):self.parts.append(tuple(int(v,16) for v in m.groups()))
        need(len(self.parts)==45790 and len(self.edges)==61385,'dispatch or published edges inventory');self.ranges={};last=-1
        for m in re.finditer(rb'^0x([0-9a-f]{2})[0-9a-f]{4}\t',d.sites,re.M):
            band=int(m[1],16)<<16
            if band==last:continue
            if last!=-1:self.ranges[last][1]=m.start()
            self.ranges[band]=[m.start(),len(d.sites)];last=band
        self.switch={}
        if 'switches.tsv' in d.cat['files']:
            f=d.base/'switches.tsv';need(hashfile(f)==d.cat['files']['switches.tsv']=='f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390','switch pin')
            self.switch={int(r['pc'],16):tuple(int(x,16) for x in r['targets'].split(',')) for r in table(f)}
    @lru_cache(maxsize=32768)
    def label(self,p):
        r=self.d.label.get(p)
        if r is None:
            a,b=self.ranges[p&~65535];key=f'\n{p:#x}\t'.encode();j=self.d.sites.find(key,a-1,b);need(j>=0,'missing successor '+hex(p));r=self.d.sites[j+1:self.d.sites.index(b'\n',j+1)].decode().split('\t')
        v,n,_,o,op,k,t,_=r;need(int(v,16)==p,'label');return int(n),int(o,16) if o else None,op,k,int(t,16) if t else None
    def trace(self,pc):
        work=deque([(pc+5,(),EXPOSED,EAX)]);seen={};ends=set();first_use=set();down=set();up=set();witness=None
        while work:
            p,stack,dirty,reg=work.popleft();key=(p,stack);old=seen.get(key)
            if old is not None and dirty<=old[0] and reg<=old[1]:continue
            if old:dirty=dirty|old[0];reg=reg|old[1]
            seen[key]=(dirty,reg)
            if len(seen)>65536 or len(stack)>24:witness='unclosed finite static dataflow '+hex(p);break
            n,o,op,k,t=self.label(p);row=self.d.row(p);need(row[:3]==[p,n,op],'typed continuation label');g=row[3]
            read,kill=uses(g);r,bad,ru=aliases(g,reg)
            if ru:first_use.add((p,op,','.join(sorted(ru))))
            # A stopped instruction does not execute. An indirect call using the
            # result is an adverse control contact even if this call is stopped.
            if bad and (k in ('call','ret','native','branch','switch') or 'result-dependent indirect destination' in bad):witness=f'{bad[0]} {p:#x}';break
            if k not in ('call','ret','native','branch','switch'):
                if read&dirty and any(form in ('CALLIND','BRANCHIND') for form,_,_ in g):
                    witness=f'stale register at stopped indirect operand {p:#x}';break
                ends.add((p,k));continue
            if read&dirty:witness=f'stale-read {p:#x} {op} '+','.join(hex(r) for r in sorted(read&dirty));break
            dirty=dirty-kill
            if not dirty and not r:ends.add((p,'all killed'));continue
            def push(v,s=stack):work.append((v,s,dirty,frozenset(r)))
            if k=='call':
                need(self.edges[p]==(t,p+n) and self.d.owner(t)==t and self.d.owner(p)==o==self.d.owner(p+n) and self.d.bytes(p,n)==b'\xe8'+(t-p-n).to_bytes(4,'little',signed=True) and g==[SUB,['STORE',None,[RAM,ESP,['const',p+5,4]]],['CALL',None,[['ram',t,4]]]] and self.d.selectors(p)==b'\x08','nonmatching direct call');down.add((p,t,p+n));push(t,stack+(p+n,))
            elif k=='ret':
                raw=self.d.bytes(p,n);ip=['register',0x284,4];ret=[['LOAD',ip,[RAM,ESP]],['INT_ADD',ESP,[ESP,C4]]]
                if raw[:1]==b'\xc2' and len(raw)==3:ret.append(['INT_ADD',ESP,[ESP,['const',int.from_bytes(raw[1:],'little'),4]]])
                elif raw!=b'\xc3':witness=f'unmatched return form {p:#x}';break
                need(g==ret+[['RETURN',None,[ip]]] and self.d.selectors(p)==b'\x08','unmatched return graph');
                if stack:push(stack[-1],stack[:-1]);continue
                for c,resume in self.parents.get(o,()):
                    need(self.d.owner(resume)==self.d.owner(c)!=None and self.d.bytes(c,5)==b'\xe8'+(o-c-5).to_bytes(4,'little',signed=True) and c+5==resume,'invalid parent');up.add((p,c,resume));push(resume)
                if not self.parents.get(o):ends.add((p,'no published parent'))
            elif k=='switch':
                targets=self.switch[p];need(op=='JMP' and t is None and targets and all(self.d.owner(v)==o for v in targets),'unknown switch');
                for v in targets:push(v)
            else:
                dest=([p+n] if op!='JMP' else [])+([t] if k=='branch' else [])
                if not dest or any(self.d.owner(v)!=o for v in dest):
                    witness=f'cross-owner/unclosed continuation {p:#x}';break
                for v in dest:push(v)
        return {'hold':witness,'nodes':len(seen),'boundaries':sorted(ends),'calls':sorted(down),'parents':sorted(up),'result_uses':sorted(first_use)}
