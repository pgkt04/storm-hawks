"""Read-only W38 negative evidence. No IR interpretation, native execution or grants.

Rows give a static may graph. For matched continuation, compute the least fixed point
R[ret]=1, R[call]=R[callee] & R[own resume], R[branch]=OR(R[arms]). The
conservative graph additionally allows every admitted call's own resume regardless
of returns. Never connect an arbitrary RET to every call. Known C initializer uses
its first callback, not the import thunk; optional second callback requires a first
return, never an implicit constructor edge. No predicate, argument or success is
assumed as an observed fact. Existing service-like rows may fall through; this is
an overapproximation (in particular parent/profile refusals can stop earlier).
"""
import argparse
from array import array
from bisect import bisect_right
from collections import defaultdict, deque
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct

W36='runs/sho-sync-roots-913311e'
W22='runs/sho-script-owners-913311e'
S36='b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca'
C36='6c9d356ea94d056bbcd25f284c296b4ab91b3187f8d93c7441cd86be40993fec'
I36='56a1fa3836a4275a179de95297c1cb134abccd3dd10f1337778c2e5e0c9c9c70'
S37='8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f'
C37='ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899'
I37='1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'
VERSIONS={S36:(I36,C36,'4b986cdd538ec3df23d76eb706533848e57096a3ed370b7fcbfddae691bb0fa6'),S37:(I37,C37,'211ed3278e909fc6127c6c636c08280fc7de16feb284059bb8f51d32497b1084')}
SW='f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
IR='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OWN='42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
POL='9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
SCR={'PropertyRoots/anchors':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab','PropertyRoots/maps':'26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba','PropertyRoots/refusals':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610','ProtocolRoots/anchors':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9','ProtocolRoots/refusals':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b','ProtocolRoots/tables':'03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943'}
NARROW,WIDE=0x8a434c,0x8a4258
HDR=b'pc\towner\tresume\tslot\treg\n'
FLOW,STOP,RET,CALL,JMP,COND,SWITCH,INIT=range(1,9)
K={b'native':FLOW,b'service':FLOW,b'invoke':FLOW,b'bind':FLOW,b'data':FLOW,b'stop':STOP,b'ret':RET,b'call':CALL,b'branch':COND,b'switch':SWITCH,b'initializer':INIT}

def ck(ok,msg):
    if not ok: raise ValueError(msg)

def dig(b): return sha256(b).hexdigest()
def pin(path,s):
    b=path.read_bytes(); ck(dig(b)==s,'digest '+str(path)); return b
def tab(b): return csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t')
def i(s): return int(s,16)
def addrs(values): return [hex(v) for v in sorted(values)]
def word(b,p): return struct.unpack_from('<I',b,p)[0]
def sealed_set(s): return {'count':len(s),'sha256':dig(b''.join(struct.pack('<I',v) for v in sorted(s)))}
def summarize(s,cap=100): return addrs(s) if len(s)<=cap else sealed_set(s)

def manifest(raw,forms):
    ck(raw.startswith(HDR),'manifest header'); rows=[]
    for line in raw[len(HDR):].splitlines(keepends=True):
        vals=tuple(int(s,16) for s in line.split()); ck(len(vals)==5 and line==('\t'.join(map(hex,vals))+'\n').encode(),'noncanonical entry'); pc,*rest=vals
        ck(forms.get(pc)==tuple(rest) and rest[0] and (not rows or pc>rows[-1]),'unknown, ambiguous or unordered tuple '+hex(pc)); rows.append(pc)
    return rows

class Graph:
    def __init__(self,raw,sidecar,program,img):
        self.va=array('I',[0]); self.lookup={}; self.k=bytearray([0]); self.end=array('I',[0]); self.owner=array('I',[0]); self.t=array('I',[0]); self.nxt=array('I',[0]); self.rev=defaultdict(list); self.special={}; self.reason={}; self.forms={}; self.roles=defaultdict(set); self.mentions=defaultdict(list)
        roles=self.roles; pc=sz=prevprev=0; push=None; self.scopes=set(); self.registrations={}; self.calls={}
        f=io.BytesIO(raw); ck(f.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','site header')
        for r,line in enumerate(f,1):
            a,n,ops,ow,m,k,t,why=line[:-1].split(b'\t'); prev,prevsz=pc,sz; pc=i(a); sz=int(n); owner=i(ow) if ow else 0; target=i(t) if t else 0; off=pc-0x400000; ck(pc>=prev+prevsz,'unsorted site'); self.va.append(pc); self.lookup[pc]=r; self.owner.append(owner); self.end.append(pc+sz); typ=K[k]; typ=JMP if typ==COND and m==b'JMP' else typ; self.k.append(typ); self.t.append(target); self.nxt.append(0)
            if target: self.mentions[target].append((pc,k.decode(),owner))
            if not owner:
                if target: roles['orphan-reference'].add(target)
                if m==b'CALL': roles['orphan-reference'].add(pc+sz)
            if why: self.reason[r]=why.decode()
            if k in (b'data',b'invoke',b'bind',b'service',b'initializer',b'switch'):
                name=k.decode(); roles[name].add(pc); self.special[r]=name
            if m==b'RDTSC': roles['timestamp'].add(pc)
            if prev+prevsz==pc and self.owner[-2]!=owner: roles['foreign-next'].add(pc)
            if k in (b'call',b'initializer'): self.calls[pc]=(target,pc+sz); roles['resume'].add(pc+sz)
            if prev+prevsz!=pc or self.owner[-2]!=owner: push=None
            if m==b'PUSH': push=(pc,word(img,off+1)) if sz==5 and img[off]==0x68 else None
            if k==b'call' and target==0x694c8c:
                ck(push is not None,'registration missing literal'); roles['registration'].update((push[0],pc)); roles['exit'].add(push[1]); self.registrations[pc]=push
            if m not in (b'PUSH',b'MOV',b'MOVSS'): push=None
            if sz==6 and img[off:off+6]==b'\x64\xa1\0\0\0\0' and prev==pc-5 and img[off-5]==0x68:
                handler=word(img,off-4)
                if 0x401000<=handler<0x8a37f7:
                    roles['FS-installer'].add(prev); roles['handler'].add(handler)
                    if owner:roles['installer-owner'].add(owner)
                    if prevprev==pc-10 and img[off-12:off-9]==b'\x6a\xfe\x68': self.scopes.add(word(img,off-9))
            if why.startswith(b'import-value:MSVCP80.dll!?npos@'):
                op=img[off:off+sz]; reg=0 if sz==5 and op[:1]==b'\xa1' else 4 if sz==6 and op[:2]==b'\x8b\x0d' else 8 if sz==6 and op[:2]==b'\x8b\x15' else -1; slot=word(op,len(op)-4); ck(k==b'stop' and m==b'MOV' and not t and ops==b'1' and reg>=0 and slot in (NARROW,WIDE),'candidate bytes'); self.forms[pc]=(owner,pc+sz,slot,reg)
            prevprev=prev
        ck(len(self.forms)==84 and len(self.lookup)==1422697,'W22 site census')
        # Every explicit call row must agree with its actual generated return edge.
        eb=program.split(b'> edges{{\n',1)[1].split(b'}};\n',1)[0]; observed={}
        for line in eb.splitlines():
            a,t,n,*frame=line[1:-2].split(b','); a,t,n=map(i,(a,t,n)); observed[a]=(t,n)
            if frame:
                roles['frame'].update((a,t,n,i(frame[2]),i(frame[3])))
                if frame[0]==b'FrameAction::open': self.scopes.add(word(img,a-4-0x400000))
        ck(observed==self.calls and len(observed)==61385,'call edge triples')
        row_index=1
        for line in program.split(b'static constinit const Block blocks[] = {\n',1)[1].split(b'};\n',1)[0].splitlines():
            a,b,o,symbol=line[1:-2].split(b','); start,end,owner=map(i,(a,b,o))
            expected=('orphan' if not owner else 'fn' if start==owner else 'part')+f'_{start:08x}'
            ck(symbol==('&'+expected).encode(),'dispatch block identity')
            roles['partition'].add(start)
            cursor=start
            while cursor<end:
                ck(self.va[row_index]==cursor and self.owner[row_index]==owner,'foreign block owner or row')
                cursor=self.end[row_index];row_index+=1
            ck(cursor==end,'block cuts a row')
        ck(row_index==len(self.va) and len(roles['partition'])==45790,'incomplete dispatch table')
        cases={i(r['pc']):tuple(map(i,r['targets'].split(','))) for r in tab(sidecar)}; ck(len(cases)==2 and all(len(t)==5 for t in cases.values()),'switch arms')
        self.cases={self.lookup[p]:tuple(self.lookup[v] for v in vs) for p,vs in cases.items()}; self.first=self.lookup[0x694ec8]; self.second=self.lookup[0x6958aa]; self.init=self.lookup[0x694d78]; self.fret=self.lookup[0x694fa9]
        for r in range(1,len(self.va)):
            pc=self.va[r]; o=self.owner[r]; typ=self.k[r]; end=self.end[r]; nx=self.lookup.get(end,0); target=self.t[r]; dest=self.lookup.get(target,0)
            if not o: self.k[r]=STOP; self.t[r]=0; continue
            if typ in (FLOW,CALL,COND,INIT) or pc in self.forms: self.nxt[r]=nx if nx and self.owner[nx]==o else 0
            if typ in (CALL,INIT):ck(self.nxt[r],'missing same-owner matched resume')
            if typ in (COND,JMP,CALL):
                if typ==CALL: ck(dest and self.owner[dest]==target,'call not owner entry')
                elif not dest or (self.owner[dest]!=o and not (typ==JMP and self.owner[dest]==target)): dest=0
                self.t[r]=dest
                if dest:self.rev[dest].append(r)
            elif typ==INIT: self.t[r]=self.first; self.rev[self.first].append(r)
            elif typ==SWITCH:
                self.t[r]=0
                for d in self.cases[r]: ck(self.owner[d]==o,'foreign switch'); self.rev[d].append(r)
            else: self.t[r]=0
        ck(self.k[self.init]==INIT and self.k[self.fret]==RET,'initializer shape')

    def returns(self,sel):
        k=self.k; n=self.nxt; t=self.t; ret=bytearray(len(k)); q=deque()
        for v in range(1,len(k)):
            if k[v]==RET: ret[v]=1; q.append(v)
        while q:
            v=q.popleft()
            for u in (*self.rev.get(v,()),v-1):
                if not u or ret[u]:continue
                typ=k[u]
                if typ in (CALL,INIT): good=ret[t[u]] and ret[n[u]]
                elif typ==SWITCH: good=any(ret[d] for d in self.cases[u])
                elif typ in (COND,JMP): good=ret[t[u]] or ret[n[u]]
                else: good=(typ==FLOW or u in sel) and ret[n[u]]
                if good: ret[u]=1; q.append(u)
        return ret

    def adj(self,u,sel,ret,flat):
        typ=self.k[u]; n=self.nxt[u]; t=self.t[u]
        if typ in (CALL,INIT):
            yield t
            if flat or ret[t]:
                if typ==INIT: yield self.second
                if n: yield n
        elif typ in (COND,JMP):
            if t:yield t
            if n:yield n
        elif typ==SWITCH: yield from self.cases[u]
        elif (typ==FLOW or u in sel) and n: yield n

    def reached(self,roots,sel,ret,flat):
        todo=list(roots); seen=set(todo)
        while todo:
            for d in self.adj(todo.pop(),sel,ret,flat):
                if d not in seen:seen.add(d);todo.append(d)
        return seen

    def preimage(self,seeds,sel,ret,flat):
        todo=list(seeds); seen=set(todo)
        while todo:
            v=todo.pop(); cand=(*self.rev.get(v,()),v-1)
            if v==self.second:cand=(*cand,self.init)
            for u in cand:
                if u and u not in seen and v in self.adj(u,sel,ret,flat):seen.add(u);todo.append(u)
        return seen

    def cut(self,pc,sel):
        start=self.lookup[pc]; todo=[start]; seen=set(); terminal={}; o=self.owner[start]; ck(start in sel,'missing selected start')
        while todo:
            u=todo.pop()
            if u in seen:continue
            seen.add(u); typ=self.k[u]; here=self.va[u]
            if self.owner[u]!=o: terminal[here]='foreign-owner'
            elif u in self.special: terminal[here]=self.special[u]
            elif typ==STOP and u not in sel:terminal[here]=self.reason.get(u,'unowned')
            elif typ==RET:terminal[here]='RET'
            elif typ==CALL:terminal[here]='call:'+hex(self.va[self.t[u]])
            else:
                ds=list(self.adj(u,sel,None,False)); todo.extend(ds)
                if not ds:terminal[here]='no same-owner continuation'
        return {self.va[u] for u in seen},terminal


def role_inputs(g,root,img,startup,functions):
    roles=g.roles; p=word(img,60); nsec=struct.unpack_from('<H',img,p+6)[0]; opt=struct.unpack_from('<H',img,p+20)[0]; base=word(img,p+24+28); ck(base==0x400000,'image base'); roles['PE'].add(base+word(img,p+24+16)); roles['C-callback'].update((0x694ec8,0x6958aa)); roles['dispatch'].add(0x694da1)
    ck(struct.unpack_from('<3I',img,0x8a68d4-base)==(0,0x694ec8,0x6958aa),'C initializer slots')
    tls=word(img,p+24+96+9*8); cbs=word(img,tls+12); ck(word(img,cbs-base)==0,'unexpected TLS callback'); roles['activation'].update((0x694faa,0x695734,0x694ec8,0x6958aa,0x4012b0))
    physical_installers={base+m.start() for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0',re.S).finditer(img,0x1000,0x4a37f7)}
    ck(roles['FS-installer']<=physical_installers and len(physical_installers)==6870,'FS installer windows'); roles['raw-installer'].update(physical_installers)
    roots=[]
    for x in range(0x8a4a48,0x8a68d0,4):
        v=word(img,x-base)
        if v:roots.append(((x-0x8a4a48)//4,v));roles['constructor'].add(v)
    ck(len(roots)==1301 and (1241,0x8974b0) in roots,'constructor slots')
    cfg=word(img,p+24+96+10*8); seh,n=struct.unpack_from('<II',img,cfg+64); ck(n==6870,'SafeSEH count'); roles['handler'].update(base+v for v, in struct.iter_unpack('<I',img[seh-base:seh-base+4*n]))
    for addr in g.scopes:
        j=0
        while True:
            lev,f,b=struct.unpack_from('<III',img,addr-base+16+12*j)
            if not ((lev==0xfffffffe or lev<j) and 0x401000<=b<0x8a37f7 and (not f or 0x401000<=f<0x8a37f7)):break
            roles['handler'].add(b)
            if f:roles['handler'].add(f)
            j+=1
        ck(j,'empty scope')
    for r in tab(functions):
        va=i(r['entry_va']); roles['entry'].add(va)
        if r['thunk']=='1':roles['thunk'].add(va)
        if r['name'].startswith(('Catch','Unwind')):roles['handler'].add(va)
    ck(len(roles['handler'])==23116 and len(roles['FS-installer'])==6869,'typed and raw handler census')
    for name,h in SCR.items():
        raw=pin(root/W22/'output'/(name+'.tsv'),h); roles['script-witness'].update(i(m[0]) for m in re.finditer(rb'0x[0-9a-fA-F]+',raw))
    for r in tab(pin(root/'tools/offline/checkpoints.tsv',POL)):
        if r['image']=='sho':
            if r['primary_va']!='-':roles['checkpoint'].add(i(r['primary_va']))
            if r['if_presented'] in ('unsupported','gated'):
                pva=i(r['primary_va']); q=g.lookup[pva];ck(g.k[q]==STOP and g.reason[q]=='offline:'+r['id'],'refusal at '+hex(pva)); roles['policy'].add(pva)
            if r['additional_evidence_vas']!='-':roles['checkpoint-evidence'].update(map(i,r['additional_evidence_vas'].split()))
    roles['review'].update(i(r['entry']) for r in startup['native_review'])
    ck(len(roles['review'])==9 and len(g.registrations)==1084 and len(g.scopes)==9,'role census')
    # All overlapping PE LE32 windows; a numeric match is negative evidence,
    # not a recovered pointer or permission to enter its destination.
    sections=[(base,0,word(img,p+24+60))]
    for j in range(nsec):
        s=p+24+opt+40*j; vsize,rva,rawsize,off=struct.unpack_from('<IIII',img,s+8); sections.append((base+rva,off,rawsize))
    cursor=0
    for _,off,size in sections:
        ck(off==cursor,'gap or overlap in raw section coverage');cursor+=size
    ck(cursor==len(img),'trailing image bytes')
    aliases=defaultdict(list); local={}
    for pc,form in g.forms.items():
        if not form[0]:continue
        local[pc]=g.cut(pc,{g.lookup[pc]})
    for va,off,n in sections:
        # Four alignments give each overlapping start once; retain physical
        # source VAs without conflating a section's RVA with its raw offset.
        for shift in range(4):
            size=(n-shift)//4*4
            for j,(v,) in enumerate(struct.iter_unpack('<I',memoryview(img)[off+shift:off+shift+size])):
                if 0x401000<=v<0x8a37f7:
                    roles['raw-code-word'].add(v)
                    aliases[v].append(va+shift+4*j)
        # Conservative contacts across a raw-file section boundary are still
        # counted as literal windows, not as guest memory accesses.
        for p in range(off+n-3,min(off+n,len(img)-3)):
            v=word(img,p)
            if 0x401000<=v<0x8a37f7:
                roles['raw-code-word'].add(v);aliases[v].append(va+p-off)
    return roots,aliases,local


def enrich_roles(g,root,base,idx,cat,sidecar,img):
    def scan(name,raw):
        g.roles[name].update(i(m[1]) for m in re.finditer(rb'(?<!\w)0[xX]([0-9a-fA-F]+)',raw))
    # Predecessor authority: targeted signed runtime/fixed producer files and
    # signed authority manifests, not new grants or guessed indirect sources.
    for rel,sha in idx['source_snapshot'].items():
        if rel.startswith(('tools/lift/whole/','tools/lift/integer/')) and rel.endswith(('.hpp','.cpp','.py')):
            scan('timing-review' if rel.endswith('/stamp_paths.py') else 'runtime-anchor',pin(base/'source'/rel,sha))
    for dest,items in g.mentions.items():
        if any(a in g.roles['policy'] for a,k,o in items):g.roles['denied-target'].add(dest)
    q='checks/service-bindings.json'; binds=json.loads(pin(base/q,idx['integrity'][q])); g.roles['service-refusal'].update(i(v) for v in binds['not_services']); ck(binds['data']=='0x694de2' and binds['cpp_stopped']=='0x694da1','service contract')
    rel=W22+'/checks/preflight.json'; sf=json.loads(pin(root/rel,cat['inputs']['compiler'][rel]));g.roles['script'].update(map(i,sf['records']))
    for rec in sf['summary']['clear_destination_closures'].values():g.roles['script'].update(map(i,rec['owners']))
    ck(len(g.roles['script'])==42 and len(g.roles['policy'])==39 and len(g.roles['denied-target'])==26,'policy or script roles')
    for rel,sha in cat['inputs']['compiler'].items():
        if rel.startswith('runs/sho-') and rel.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/verified-owners.json')):
            scan('previous-authority-evidence',pin(root/rel,sha))
    switch_proof={}
    for row in tab(sidecar):
        pc,owner,cmp,ja,default,table=(i(row[k]) for k in ('pc','owner','cmp','ja','default','table')); cases=tuple(map(i,row['targets'].split(','))); p=g.lookup[pc]; j=g.lookup[ja]
        ck(tuple(g.va[u] for u in g.cases[p])==cases==struct.unpack_from('<5I',img,table-0x400000),'switch literal order')
        ck(g.k[j]==COND and g.va[g.t[j]]==default and g.nxt[j]==p and g.owner[j]==owner and g.va[g.nxt[g.lookup[cmp]]]==ja,'switch predecessor/default')
        # Every path after the signed JA is made of local branches and native
        # rows, hence the two models coincide here (no call/return summarizing).
        vis=g.reached([j],set(),None,False);stops={g.va[u] for u in vis if g.k[u]==STOP}
        ck(len(vis)==26 and stops=={default} and g.reason[g.lookup[default]]=='indirect-or-local-branch','switch default cut'); ck(all(g.k[u] in (FLOW,COND,JMP,SWITCH,STOP) and g.owner[u]==owner for u in vis),'switch control class')
        g.roles['switch-cut'].update((cmp,ja,pc,default,table,*cases));switch_proof[hex(pc)]={'case_vector':[hex(v) for v in cases],'JA_default':hex(default),'cut':addrs({g.va[u] for u in vis})}
    return switch_proof


def source_site(g,va):
    ix=bisect_right(g.va,va)-1
    return g.va[ix] if ix>0 and va<g.end[ix] else None


def raw_ingress(g,img,regions):
    # A displacement pattern inside another signed row is not its own edge.
    # Reject unlisted-start forms into protected bytes; do not turn near/short
    # byte matches into new control-flow permissions.
    near=defaultdict(list); short=defaultdict(list); starts=set().union(*regions.values()) if regions else set()
    for m in re.compile(rb'(?=(\xe8|\xe9|\x0f[\x80-\x8f]))').finditer(img,0x1000,0x4a37f7):
        p=m.end(1);dest=(0x400000+p+4+word(img,p))&0xffffffff
        if dest in starts:near[dest].append(0x400000+m.start())
    for m in re.compile(rb'[\x70-\x7f\xe0-\xe3\xeb]').finditer(img,0x1000,0x4a37f7):
        a=0x400000+m.start(); dest=a+2+struct.unpack_from('b',img,m.end())[0]
        if dest in starts:short[dest].append(a)
    out={}
    for pc,body in regions.items():
        rows=[]; unaccounted=[]
        for dest in sorted(body):
            for mode,hits in [('near',near.get(dest,())),('short',short.get(dest,()))]:
                for a in hits:
                    start=source_site(g,a); labels=g.mentions.get(dest,()); known=any(s==a for s,_,_ in labels)
                    if not known and (start is None or start==a):unaccounted.append((a,dest))
                    rows.append([mode,hex(a),hex(dest),None if start is None else hex(start),'listed' if known else 'inside-row' if start is not None and start!=a else 'unaccounted'])
        out[pc]=(rows,unaccounted)
    return out


def all_start_delta(g,sel,R,T,flat,role_rows):
    # All graph edges unchanged except selected fallthroughs and any newly
    # justified call-site resumes. Enumerating deltas of reverse preimages for
    # each label reachable from those edge heads proves the new-label relation
    # for every possible start (including a hypothetical interior caller).
    gain_seeds=set(sel)
    if not flat:
        for callee,(old,new) in enumerate(zip(R,T)):
            if old!=new:
                gain_seeds.update(v for v in g.rev.get(callee,()) if g.k[v] in (CALL,INIT))
    edges=[]
    for u in gain_seeds:
        before=set(g.adj(u,set(),R,flat)); after=set(g.adj(u,sel,T,flat));ck(before<=after,'negative edge delta');edges.extend((u,v) for v in after-before)
    cone=g.reached([v for u,v in edges],sel,T,flat); delta=defaultdict(set); potential=g.preimage(sel,set(),R,flat)
    for v in cone:
        b=g.preimage({v},set(),R,flat); a=g.preimage({v},sel,T,flat); ck(b<=a,'negative destination preimage');
        for u in a-b:delta[u].add(v)
    ck(set(delta)<=potential,'unexplained source reachability change')
    groups=defaultdict(set)
    for u,vs in delta.items():groups[tuple(sorted(g.va[v] for v in vs))].add(u)
    def role_summary(rows):return {k:addrs({g.va[u] for u in vs&rows}) for k,vs in role_rows.items() if vs&rows}
    contacts={}
    for r in sorted(sel):
        pc=g.va[r]; roots=g.preimage({r},set(),R,flat); contacts[hex(pc)]={'starts':sealed_set({g.va[u] for u in roots}),'roles':role_summary(roots),'callers':{hex(site):{'owner':hex(o),'owner_can_reach_site':g.lookup[o] in g.preimage({g.lookup[site]},set(),R,flat),'added_from_call':addrs({g.va[d] for d in delta.get(g.lookup[site],())}),'added_from_caller_entry':addrs({g.va[d] for d in delta.get(g.lookup[o],())})} for site,kind,o in g.mentions[g.owner[r]] if kind=='call'}}
    return {'new_edges':[[hex(g.va[u]),hex(g.va[v])] for u,v in sorted(edges)],'all_destinations':addrs({g.va[v] for v in cone}),'changed_origins':sealed_set({g.va[u] for u in delta}),'groups':[{'new_labels':list(map(hex,k)),'origins':addrs({g.va[u] for u in rows}),'role_contacts':role_summary(rows)} for k,rows in sorted(groups.items())],'per_producer':contacts}


def neighbor_cuts(g,img,roots,sel,R,T):
    # A table successor is data, not an edge. Inspect adjacent slots from
    # independent hypothetical entries; never feed one RET into a next slot.
    gates=(0x694da1,0x694bff,0x88e82a,0x8974da)
    for v in gates:ck(g.k[g.lookup[v]]==STOP and g.lookup[v] not in sel,'required unchanged stop')
    ck(g.reason[g.lookup[0x694da1]]=='offline:crt.constructor_dispatch','C++ gate')
    table=dict(roots); pairs={1:0x694c9e,2:0x88e820,1241:0x8974b0,1242:0x8974c0,1243:0x8974d0,1244:0x8974f0}; out={}
    for slot,pc in pairs.items():
        ck(table[slot]==pc,'slot '+str(slot));u=g.lookup[pc]; before=g.reached([u],set(),R,False); after=g.reached([u],sel,T,False); stops={g.va[q]:g.reason.get(q,'unowned') for q in after if g.k[q]==STOP and q not in sel};rets={g.va[q] for q in after if g.k[q]==RET};ck(not ((before^after)-({g.lookup[0x8974b5],g.lookup[0x8974b7],g.lookup[0x8974bd]} if slot==1241 else set())),'neighbor cross-activation')
        out[str(slot)]={'entry':hex(pc),'table_word':hex(0x8a4a48+4*slot),'before_returnable':bool(R[u]),'after_returnable':bool(T[u]),'before_labels':sealed_set({g.va[q] for q in before}),'added':addrs({g.va[q] for q in after-before}),'after_stops':{hex(a):b for a,b in stops.items()},'structural_RET_labels':addrs(rets)}
    ck('0x694bff' in out['1']['after_stops'] and '0x88e82a' in out['2']['after_stops'] and '0x8974da' in out['1243']['after_stops'],'prior and next slot stops')
    ck((R[g.first],R[g.second])==(T[g.first],T[g.second]),'changed C callback returnability')
    out['C_callback_returnability_from_independent_entries']={hex(g.va[q]):bool(T[q]) for q in (g.first,g.second)}
    return out


def source_frontiers(base,idx,sites,roots,selected,startup):
    checks=base.parent/'checks'; integ=idx['integrity']
    ledger_seal=VERSIONS[sites][2]
    ledger=list(tab(pin(checks/'constructors.tsv',ledger_seal)))
    observed=[(int(r['slot_index']),i(r['root'])) for r in ledger]
    ck(observed==roots and all(i(r['slot_va'])==0x8a4a48+4*int(r['slot_index']) for r in ledger),'physical slot versus ledger')
    ctor=json.loads(pin(checks/'constructors.json',integ['checks/constructors.json']))
    ck(ctor['sites_sha256']==sites and ctor['switches_sha256']==SW and not ctor['authorized'] and ctor['roots']==1301,'constructor scope')
    ck(ctor['dispatch_gate']=={'site':'0x694da1','reason':'offline:crt.constructor_dispatch'} and ctor['first_blocked_slot']['site']=='0x694bff','first gate or ordered C++ slot')
    witnesses={r['index']:r for r in ctor['closed_inputs'] if r['index'] in (1242,1244)}
    ck(set(witnesses)=={1242,1244},'alias ledger slots')
    for row in witnesses.values():
        ck(row['earlier_writers']==[{'cell':'0xa67b80','slot':1241,'root':'0x8974b0','writer_has_clean_path':False}],'isolated write dependency')
    frontier=startup['frontier']; phases=startup['native_review']
    ck(not frontier['truncated'] and len(phases)==9 and all(r['review_only'] and not r['truncated'] for r in phases),'truncated predecessor root proof')
    return {'startup_sha256':integ['checks/startup.json'],'constructor_tsv_sha256':ledger_seal,
            'constructor_json_sha256':integ['checks/constructors.json'],'states_from_PE':frontier['states'],
            'PE_first_stops':[r['va'] for r in frontier['first_stops']],
            'review_states':{r['name']:r['states'] for r in phases},'baseline_constructor_classes':ctor['classes'],
            'first_blocked_slot':ctor['first_blocked_slot'],'writer_before':witnesses,
            'isolated_writer_structurally_returnable_after':0x8974b0 in selected,
            'ordered_writer_activated':False}


def projection(raw,selected):
    h=sha256(); stream=io.BytesIO(raw); h.update(stream.readline())
    for line in stream:
        if i(line.split(b'\t',1)[0]) in selected:
            fields=line[:-1].split(b'\t')
            ck(fields[5:7]==[b'stop',b''],'wrong selected stop')
            fields[5:]=[b'data',b'',b'']; line=b'\t'.join(fields)+b'\n'
        h.update(line)
    return h.hexdigest()


def model(g,roots,aliases,sel,R,T,flat,role_rows):
    baseline=g.preimage(sel,set(),R,flat); after=g.preimage(sel,sel,T,flat)
    active=g.roles['activation']|g.roles['review']|g.roles['dispatch']
    ctor_hits={v for _,v in roots if g.lookup[v] in after}
    def hits(rows):return {k:summarize({g.va[u] for u in vs&rows}) for k,vs in role_rows.items() if vs&rows}
    decisions={}
    for va in sorted(active|ctor_hits):
        start=[g.lookup[va]]; a=g.reached(start,set(),R,flat);b=g.reached(start,sel,T,flat)
        ck(a<=b,'nonmonotone closure'); diff=b-a; first={g.va[u] for u in a&sel}
        decisions[hex(va)]={'before':sealed_set({g.va[u] for u in a}),'added':addrs({g.va[u] for u in diff}),
                            'selected_before':addrs(first),'selected_after':addrs({g.va[u] for u in b&sel}),
                            'new_stops':addrs({g.va[u] for u in diff if g.k[u]==STOP and u not in sel}),
                            'new_returns':addrs({g.va[u] for u in diff if g.k[u]==RET})}
    slots=[k for k,v in roots if g.lookup[v] in after]
    ck(not any(g.lookup[v] in after for v in active),'activation or review contact')
    ck(slots==([1241] if g.lookup[0x8974b0] in sel else []),'foreign constructor exposure')
    no_contacts=('handler','script','script-witness','registration','exit','C-callback','checkpoint','checkpoint-evidence','denied-target','bind','invoke','initializer','data','switch-cut','frame','service-refusal','runtime-anchor','timing-review','orphan-reference')
    for role in no_contacts:
        ck(not role_rows.get(role,set())&after,'potential contact from '+role)
    raw_evidence={}
    for u in after&role_rows['raw-code-word']:
        dest=g.va[u]; visits=[]
        for source in aliases[dest]:
            start=source_site(g,source)
            visits.append({'source':hex(source),'enclosing_listed_start':None if start is None else hex(start),
                           'crosses_instruction':start is not None and source+4>g.end[g.lookup[start]]})
        raw_evidence[hex(dest)]=visits
    delta=all_start_delta(g,sel,R,T,flat,role_rows)
    # If a new caller resume had slipped through or a new tail reached a special
    # role, the graph relation below would no longer be a closed local cut.
    ck(delta['new_edges']==[[hex(g.va[u]),hex(g.va[g.nxt[u]])] for u in sorted(sel)],'unexpected caller resume or foreign activation')
    return {'preimage_before':sealed_set({g.va[u] for u in baseline}),'preimage_after':sealed_set({g.va[u] for u in after}),
            'roles_before':hits(baseline),'roles_after':hits(after),'literal_origins':raw_evidence,
            'constructor_slots':slots,'activation':decisions,'all_start_delta':delta}


def catalogue(g,local,sel,aliases,regions,raw_edges,owner_reached,screening,img):
    inventory={}
    for pc,(owner,*_) in g.forms.items():
        if not owner:
            inventory[hex(pc)]={'hold':['unowned']};continue
        nodes,term=g.cut(pc,sel) if g.lookup[pc] in sel else local[pc]
        region={v for a in nodes for v in range(a,g.end[g.lookup[a]])}|{owner}
        ck(region==regions[pc],'interaction between selected local cuts')
        words={hex(v):addrs(aliases[v]) for v in region if v in aliases}
        incoming={}
        for v in region:
            refs=[[hex(a),k,hex(o)] for a,k,o in g.mentions.get(v,()) if a not in nodes]
            if refs:incoming[hex(v)]=refs
        role={k:addrs(vs&region) for k,vs in g.roles.items() if vs&region}
        reasons=[]
        if g.lookup[pc] not in owner_reached[owner]:reasons.append('not reachable before an earlier denial from owner')
        if raw_edges[pc][1]:reasons.append('unaccounted literal transfer window')
        if region&(g.roles['resume']|g.roles['switch-cut']):reasons.append('foreign resume or switch role')
        if region&(g.roles['runtime-anchor']|g.roles['previous-authority-evidence']):reasons.append('prior runtime/policy evidence')
        if region&(g.roles['raw-installer']|g.roles['orphan-reference']|g.roles['denied-target']):reasons.append('orphan, denied destination, or raw installer at cut')
        if words and not (pc==0x8974b0 and words=={'0x8974b0':['0x8a5dac']}):reasons.append('unclassified absolute VA')
        if any(k!='call' or v!=hex(owner) for v,entries in incoming.items() for a,k,o in entries):reasons.append('foreign/interior direct arrival')
        if any(k in role for k in ('PE','C-callback','dispatch','handler','FS-installer','installer-owner','checkpoint','checkpoint-evidence','script-witness','frame','registration','exit','thunk','switch','service','bind','invoke','initializer','timestamp','script','timing-review')):reasons.append('special role at owner or cut')
        if not term or any(not(s.startswith('import:MSVCP80.dll!') or pc==0x8974b0 and v==0x8974bd and s=='RET') for v,s in term.items()):reasons.append('unclosed or non-string first terminal')
        if pc in screening:
            ck(len(term)==1 and all(g.k[g.lookup[v]]==FLOW and g.lookup[v] not in g.special for v in nodes-{pc}-term.keys()),'unexpected branch, call or special role in selected prefix')
            if pc!=0x8974b0:
                end,why=next(iter(term.items()))
                ck(pc==owner+1 and g.nxt[g.lookup[owner]]==g.lookup[pc] and img[pc-0x400000:pc-0x400000+7]==bytes.fromhex('a14c438a008b08') and img[end-0x400000:end-0x400000+6]==bytes.fromhex('ff1548438a00') and why.startswith('import:MSVCP80.dll!?find_last_of@'),'unexpected app entry, consumer or first terminal')
        if pc==0x8974b0:
            ck(nodes=={pc,0x8974b5,0x8974b7,0x8974bd} and not incoming and words=={'0x8974b0':['0x8a5dac']} and img[pc-0x400000:pc-0x400000+14]==bytes.fromhex('a14c438a008b08890d807ba600c3'),'isolated C++ initializer cut')
        inventory[hex(pc)]={'owner':hex(owner),'first_terminal':{hex(v):s for v,s in term.items()},'labels':addrs(nodes),
                            'raw_words':words,'foreign_arrivals':incoming,'roles':role,'hold':reasons,'raw_transfer_windows':raw_edges[pc][0]}
    ck({i(pc) for pc,r in inventory.items() if not r['hold']}==screening,'scope conflict; hold selection pending review')
    return inventory


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','approved'):ap.add_argument('--'+name,type=Path,required=True)
    for name in ('baseline-sha','baseline-catalog-sha','approved-sha'):ap.add_argument('--'+name,required=True)
    ap.add_argument('--baseline-index-sha');ap.add_argument('--post',type=Path)
    args=ap.parse_args();root=args.root.resolve();base=root/args.baseline;sig=args.baseline_sha
    ck(sig in VERSIONS,'unknown predecessor')
    ix,catsig,_=VERSIONS[sig]
    ck((args.baseline_index_sha or ix)==ix and args.baseline_catalog_sha==catsig,'unknown index or catalog')
    idx=json.loads(pin(base.parent/'INDEX.json',ix));h=idx['integrity']
    ck((h['generated/sites.tsv'],h['generated/generated.json'])==(sig,catsig),'INDEX payload disagreement')
    cat=json.loads(pin(base/'generated.json',catsig)); inputs=cat['inputs'];f=cat['files']
    ck((inputs['client'],inputs['listing'],inputs['functions'],inputs['policy'])==(IMAGE,IR,OWN,POL),'input closure')
    ck(f['sites.tsv']==sig and f['switches.tsv']==SW,'site or switch seal')
    raw=pin(base/'sites.tsv',sig);sidecar=pin(base/'switches.tsv',SW)
    img=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    g=Graph(raw,sidecar,pin(base/'program.cpp',f['program.cpp']),img)
    startup=json.loads(pin(base.parent/'checks/startup.json',h['checks/startup.json']))
    roots,aliases,local=role_inputs(g,root,img,startup,pin(base/'functions.tsv',f['functions.tsv']))
    selected=set(manifest(pin(root/args.approved,args.approved_sha),g.forms));sel={g.lookup[v] for v in selected}
    R=g.returns(set())
    owner_reached={o:g.reached([g.lookup[o]],set(),R,False) for o in {form[0] for form in g.forms.values() if form[0]}}
    screening={pc for pc,(o,*_) in g.forms.items() if o and o not in g.roles['installer-owner'] and g.lookup[pc] in owner_reached[o]}
    ck(selected<=screening,'selected held orphan, installer, or post-stop site')
    ck(len(screening)==4 and sum(R)==796242,'original first-effect scope or return relation')
    T=g.returns(sel) if sel else R
    changed={g.va[u] for u,(a,b) in enumerate(zip(R,T)) if a!=b}
    ck(changed==selected&{0x8974b0} and all(T[g.lookup[v]] for v in changed),'unexpected returnability delta')
    switch_proof=enrich_roles(g,root,base.parent,idx,cat,sidecar,img)
    neighbors=neighbor_cuts(g,img,roots,sel,R,T)
    regions={pc:{v for a in nodes for v in range(a,g.end[g.lookup[a]])}|{g.forms[pc][0]} for pc,(nodes,_) in local.items()}
    inventory=catalogue(g,local,sel,aliases,regions,raw_ingress(g,img,regions),owner_reached,screening,img)
    role_rows={k:{g.lookup[v] for v in vs if v in g.lookup} for k,vs in g.roles.items()}
    models={name:model(g,roots,aliases,sel,R,T,flat,role_rows) for name,flat in (('matched',False),('conservative',True))}
    diag=source_frontiers(base,idx,sig,roots,selected,startup);proj=projection(raw,selected);unchanged={}
    if args.post:
        post=root/args.post;pin(post/'sites.tsv',proj)
        for name in ('switches.tsv','services.tsv','program.cpp','gaps.tsv','unlisted.bin'):
            pin(post/name,f[name]);unchanged[name]=f[name]
    print(json.dumps({'authority':'none: potential structural labels only; no dataflow execution, successful effects or grants',
                      'baseline_index':ix,'catalog':catsig,'sites':sig,'switches':SW,'switch_islands':switch_proof,
                      'signed_diagnostics':diag,'neighbor_slots':neighbors,'approved':args.approved_sha,'selected':addrs(selected),
                      'projected':proj,'post_ledger_verified':bool(args.post),'post_unchanged':unchanged,
                      'returns_before':sum(R),'returns_after':sum(T),'newly_returnable':addrs(changed),
                      'roles':{k:len(v) for k,v in g.roles.items()},'models':models,'catalogue':inventory,'veto':{}},sort_keys=True))

if __name__=='__main__':main()
