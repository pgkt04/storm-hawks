"""W40 negative-only audit: static labels, records, and image bytes, never execution.
No project, candidate, generated or guest imports. JSON receipt on stdout or fail closed.
"""
import argparse
from array import array
from bisect import bisect_right
from collections import Counter, defaultdict, deque
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

S = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
C = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
I = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
IMG = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W1 = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
IR = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OWN = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
SW = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
POL = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
TEXT, END, BASE = 0x401000, 0x8a37f7, 0x400000
W22 = 'runs/sho-script-owners-913311e'
HEAD = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
METHODS = {0x41fe40:'worldDrawEnabled', 0x43d430:'player', 0x44ff10:'cancelCallback', 0x652000:'isKeyDown', 0x6521a0:'axisDirection', 0x815110:'setMasterVolume'}
FLOW, STOP, RET, COND, JMP, CALL, INIT, SWITCH, SERVICE, DATA, BIND, INVOKE = range(1,13)
KINDS = dict(zip(b'native stop ret branch call initializer switch service data bind invoke'.split(), (FLOW,STOP,RET,COND,CALL,INIT,SWITCH,SERVICE,DATA,BIND,INVOKE)))
FALL = (FLOW,SERVICE,DATA,BIND,INVOKE)
SPECIAL = {SERVICE:'service', DATA:'data', BIND:'bind', INVOKE:'invoke', INIT:'initializer', SWITCH:'switch'}


def ck(ok,why):
    if not ok: raise ValueError(why)

def sha(raw): return hashlib.sha256(raw).hexdigest()
def pin(path,h):
    b=path.read_bytes(); ck(re.fullmatch('[0-9a-f]{64}', h) and sha(b)==h, 'digest '+str(path)); return b

def tab(raw): return csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t')
def u32(b,p): return struct.unpack_from('<I',b,p)[0]
def hxs(s): return [hex(v) for v in sorted(s)]
def digest_set(s): return {'count':len(s),'sha256_le32':sha(b''.join(struct.pack('<I',v) for v in sorted(s)))}
def span_list(vs):
    out=[]
    for a in sorted(vs):
        if not out or out[-1][1]+1!=a:out.append([a,a])
        else:out[-1][1]=a
    return ';'.join('%08x-%08x'%tuple(x) for x in out)

def select(b,allowed):
    lines=b.splitlines(keepends=True); ck(lines and lines[0]==HEAD,'approval header'); prev=0; selected=[]
    for row in lines[1:]:
        entry=int(row.split(b'\t',1)[0],16); ck(entry>prev and row==allowed.get(entry),'unproved, malformed, repeated or unordered approval row '+hex(entry)); selected.append(entry); prev=entry
    return selected

class Graph:
    def __init__(self,raw,program,switch,img):
        self.img=img;self.va=array('I',[0]);self.owner=array('I',[0]);self.size=bytearray([0]);self.kind=bytearray([0]);self.tar=array('I',[0]);self.idx=array('I',[0])*(END-TEXT); self.why={}; self.edges={}; self.brsource={};self.cases={};self.frame={};self.regs={};self.scopes=set();self.pushes=set();self.priv=defaultdict(set);self.special={};self.ctorpush={}
        q=io.BytesIO(raw);ck(q.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','site header');last=0; prev=0;hold=None;local=set()
        for n,line in enumerate(q,1):
            pc,sz,ops,owner,m,k,t,why=line[:-1].split(b'\t'); pc=int(pc,16); size=int(sz); o=int(owner,16) if owner else 0; target=int(t,16) if t else 0; typ=KINDS[k]; typ=JMP if typ==COND and m==b'JMP' else typ
            ck(TEXT<=pc and last<=pc and pc+size<=END,'listing bounds'); self.va.append(pc);self.idx[pc-TEXT]=n;self.owner.append(o);self.size.append(size);self.kind.append(typ);self.tar.append(target)
            if why:self.why[n]=why.decode()
            if why.startswith((b'import:',b'import-value:')):
                symbol=why.split(b'!',1)[-1]
                if symbol in (b'CreateMutexA',b'CreateSemaphoreA'): self.priv['refused-creator'].add(pc)
                if symbol in (b'_beginthreadex',b'CreateThread'): self.priv['refused-thread-creator'].add(pc)
            if typ in SPECIAL:self.priv[SPECIAL[typ]].add(pc)
            if why.startswith(b'offline:') and target:self.priv['gated-callee'].add(target)
            if typ==STOP and (m==b'CALL' or m.startswith(b'J')):self.priv['stopped-transfer'].add(pc)
            if typ in (CALL,INIT):
                ck(pc not in self.edges,'duplicate caller site');self.edges[pc]=(target,pc+size)
            if typ==CALL and target==0x65a6a0:self.priv['method-creator-call'].add(pc);self.priv['method-creator-owner'].add(o)
            if m==b'CALL' and target==0x694c8c and typ==CALL:
                ck(hold and hold[2]==o,'unbound exit registration');self.regs[pc]=hold[:2];self.priv['atexit-registration'].update((hold[0],pc));self.priv['exit-callback'].add(hold[1]); self.priv['registration-owner'].add(o)
            if last!=pc or self.owner[-2]!=o:hold=None
            if m==b'PUSH':hold=(pc,u32(img,pc-BASE+1),o) if size==5 and img[pc-BASE]==0x68 else None
            elif m not in (b'MOV',b'MOVSS'):hold=None
            if size==6 and img[pc-BASE:pc-BASE+6]==b'\x64\xa1\0\0\0\0' and prev+5==pc and img[prev-BASE]==0x68:
                self.priv['installer'].add(prev)
                if o:self.priv['installer-owner'].add(o)
                if img[pc-BASE-12:pc-BASE-9]==b'\x6a\xfe\x68':self.scopes.add(u32(img,pc-BASE-9))
            if m==b'RDTSC':self.priv['timestamp'].add(pc)
            prev=pc;last=pc+size
        ck(len(self.va)==1422698,'listing census'); parts=program.split(b'> edges{{\n',1);ck(len(parts)==2,'missing edges');found={}
        for line in parts[1].split(b'}};\n',1)[0].splitlines():
            a,t,r,*frame=line[1:-2].split(b',');a,t,r=map(lambda s:int(s,16),(a,t,r)); found[a]=(t,r)
            if frame:
                ck(len(frame)==4,'frame schema'); self.frame[a]=line.decode(); self.priv['frame'].update((a,t,r,int(frame[2],16),int(frame[3],16)))
                if frame[0]==b'FrameAction::open':self.scopes.add(u32(img,a-BASE-4))
        ck(found==self.edges and len(found)==61385 and len(self.frame)==16,'full edge identity/frame census')
        for row in tab(switch):
            pc,o,cmp,ja,d,table=(int(row[k],16) for k in ('pc','owner','cmp','ja','default','table'));arms=tuple(int(s,16) for s in row['targets'].split(','));ck(arms==struct.unpack_from('<5I',img,table-BASE),'switch words'); q=self.id(pc);j=self.id(ja); ck(self.kind[q]==SWITCH and self.kind[j]==COND and self.tar[j]==d and ja+self.size[j]==pc and self.owner[j]==o and cmp+self.size[self.id(cmp)]==ja,'switch JA or owner'); self.cases[q]=tuple(self.id(a) for a in arms); ck(all(self.owner[v]==o for v in self.cases[q]),'foreign switch arm');self.priv['switch-identity'].update((pc,o,cmp,ja,d,table,*arms))
        ck(len(self.cases)==2,'switch count');self.first=self.id(0x694ec8);self.second=self.id(0x6958aa)

    def id(self,pc): return self.idx[pc-TEXT] if TEXT<=pc<END else 0
    def containing(self,pc):
        q=bisect_right(self.va,pc)-1
        return q if q and self.va[q]<=pc<self.va[q]+self.size[q] else 0

    def derive(self,e):
        seen=set();todo=[self.id(e)];ck(todo[0],'missing wrapper');ck(self.img[e-BASE:e-BASE+4] in (b'\x8b\x44\x24\x08',b'\x8b\x4c\x24\x08',b'\x8b\x54\x24\x08'),'wrapper load');jump=self.id(e+4); dest=self.tar[jump]; ck(self.kind[jump]==JMP and self.img[e-BASE+4]==0xe9 and self.size[jump]==5 and dest<e,'wrapper jump')
        while todo:
            q=todo.pop()
            if q in seen:continue
            ck(q and not self.owner[q] and dest<=self.va[q]<e+9,'orphan extent escapes or straddles');seen.add(q);k=self.kind[q];p=self.va[q];n=self.id(p+self.size[q]);t=self.id(self.tar[q]);why=self.why.get(q)
            if k==RET:continue
            if k in (JMP,COND):todo.append(t)
            if k!=JMP:
                ck(k in (FLOW,COND) or (k==STOP and why in ('call-unowned-resume','not-near-direct-call')),'unreviewed shape '+hex(p));todo.append(n)
        area={p for q in seen for p in range(self.va[q],self.va[q]+self.size[q])};return dest,seen,area

    def link(self):
        n=len(self.va);self.nxt=array('I',[0])*n; self.to=array('I',[0])*n;self.back=defaultdict(list)
        for u in range(1,n):
            o=self.owner[u];k=self.kind[u]
            if not o:continue
            p=self.va[u];v=self.id(p+self.size[u]);d=self.id(self.tar[u]);
            if k in (*FALL,COND,CALL,INIT) and self.owner[v]==o:self.nxt[u]=v
            if k in (CALL,JMP,COND,INIT):
                if k==INIT:d=self.first
                if k in (INIT,CALL):ck(d and self.nxt[u] and self.owner[d]==self.va[d],'bad caller identity '+hex(p))
                if d and (k in (CALL,INIT) or self.owner[d]==o or (k==JMP and self.owner[d]==self.va[d])):self.to[u]=d;self.back[d].append(u)
            if k==SWITCH:
                for v in self.cases[u]:self.back[v].append(u)

    def returns(self,clean=False):
        ret=bytearray(len(self.va));q=deque()
        for u in range(1,len(ret)):
            if self.owner[u] and self.kind[u]==RET: q.append(u);ret[u]=1
        while q:
            x=q.popleft()
            for u in (*self.back.get(x,()),x-1):
                if ret[u] or not self.owner[u]:continue
                k=self.kind[u];n=self.nxt[u];t=self.to[u]
                if clean and k in SPECIAL:continue
                if k in (INIT,CALL):v=ret[n] and ret[t]
                elif k==SWITCH:v=any(ret[d] for d in self.cases[u])
                else:v=ret[n] or ret[t]
                if v:ret[u]=1;q.append(u)
        return ret

    def walk(self,start,ret,loose=False,cut=False):
        seen=set();q=[start] if isinstance(start,int) else list(start);ends=set()
        while q:
            u=q.pop()
            if not u or u in seen:continue
            seen.add(u);k=self.kind[u]
            if not self.owner[u] or k==STOP or (cut and k in SPECIAL):ends.add(u);continue
            if k==RET:continue
            if k==SWITCH:q.extend(self.cases[u]);continue
            t,n=self.to[u],self.nxt[u]
            if t:q.append(t)
            if n and (k not in (CALL,INIT) or loose or ret[t]):q.append(n)
            if k==INIT and (loose or ret[t]):q.append(self.second)
        return seen,ends


def handlers(g,img):
    p=u32(img,60); opt=p+24;b=u32(img,opt+28);ck(b==BASE and u32(img,opt+16)+BASE==0x694faa,'image/entry');tl=u32(img,opt+96+9*8);ck(u32(img,u32(img,tl+12)-BASE)==0,'TLS callback array');cfg=u32(img,opt+96+10*8);tabva,n=struct.unpack_from('<II',img,cfg+64); safe={BASE+x for x in struct.unpack_from('<%dI'%n,img,tabva-BASE)};matches=list(re.finditer(rb'\x68....\x64\xa1\0\0\0\0',img,re.S)); ck(safe=={u32(img,m.start()+1) for m in matches} and len(safe)==len(matches)==6870,'SafeSEH binding');g.priv['raw-installer']={m.start()+BASE for m in matches};unwind=set();catch=set()
    for m in re.finditer(rb'[\x20-\x22]\x05\x93\x19',img):
        _,states,actions,ntry,tries=struct.unpack_from('<5I',img,m.start());ck(states<5000 and ntry<500,'FuncInfo shape');unwind.update(a for _,a in struct.iter_unpack('<2I',memoryview(img)[actions-BASE:actions-BASE+states*8]) if a)
        for j in range(ntry):
            count,tabva=struct.unpack_from('<2I',img,tries-BASE+20*j+12);ck(count<500,'catch count');catch.update(u32(img,tabva-BASE+16*i+12) for i in range(count))
    scoped=set()
    for scope in g.scopes:
        j=0
        while True:
            par,f,d=struct.unpack_from('<3I',img,scope-BASE+16+12*j)
            if not((par==0xfffffffe or par<j) and TEXT<=d<END and (not f or TEXT<=f<END)):break
            scoped.add(d)
            if f:scoped.add(f)
            j+=1
    g.priv['handler']=safe|unwind|catch|scoped;ck((len(g.scopes),len(unwind),len(catch),len(scoped),len(g.priv['handler']),len(g.priv['installer-owner']))==(9,14773,1457,16,23116,6866),'handler/installer census');ctors={v for v, in struct.iter_unpack('<I',img[0x8a4a48-BASE:0x8a68d0-BASE]) if v};g.priv['constructor']=ctors;ck(struct.unpack_from('<3I',img,0x8a68d4-BASE)==(0,0x694ec8,0x6958aa),'C slots');g.priv['activation'].update((0x694faa,0x694da1,0x694d78,0x694ec8,0x6958aa,0x4012b0,0x695734));


def ingress(g,area,img):
    evidence={e:defaultdict(list) for e in METHODS}; target={pc:e for e,cs in area.items() for pc in cs};p=u32(img,60);n=struct.unpack_from('<H',img,p+6)[0]; h=p+24+struct.unpack_from('<H',img,p+20)[0];segs=[(0,BASE,0x400)]
    for i in range(n):
        s=h+i*40;rv,sz,off=struct.unpack_from('<III',img,s+12);segs.append((off,BASE+rv,sz))
    segs.sort();ck(segs[1][0]==segs[0][2] or segs[1][0]==u32(img,p+24+60),'section coverage');segs[0]=(0,BASE,segs[1][0]);ck(all(a+s==z for (a,_,s),(z,_,_) in zip(segs,segs[1:])) and sum(z for _,_,z in segs)==len(img),'complete image');offs=[x[0] for x in segs]
    for sh in range(4):
        end=sh+(len(img)-sh)//4*4
        for i,(v,) in enumerate(struct.iter_unpack('<I',memoryview(img)[sh:end])):
            if v in target:
                src=sh+4*i;off,addr,_=segs[bisect_right(offs,src)-1]; evidence[target[v]]['absolute'].append([hex(addr+src-off),hex(v)])
    near=re.compile(rb'(?=(\xe8|\xe9|\x0f[\x80-\x8f]))');short=re.compile(rb'[\x70-\x7f\xe0-\xe3\xeb]')
    for regex,mode in ((near,'near'),(short,'short')):
        for m in regex.finditer(img,TEXT-BASE,END-BASE):
            a=m.start()+BASE
            if mode=='near':p=m.end(1);d=(BASE+p+4+u32(img,p))&0xffffffff
            else:d=a+2+struct.unpack_from('<b',img,m.end())[0]
            e=target.get(d)
            if e:
                q=g.containing(a);p=g.va[q];known=q and p==a and g.tar[q]==d; cls='listed' if known else ('embedded-source' if q and p!=a else 'unaccounted');evidence[e]['relative'].append([mode,hex(a),hex(d),hex(p) if q else None,cls])
    for q in range(1,len(g.va)):
        p=g.va[q];t=g.tar[q];n=p+g.size[q];e=target.get(t)
        if e and p not in area[e]:evidence[e]['foreign-static-target'].append([hex(p),hex(t)])
        e=target.get(n)
        if e and p not in area[e] and g.kind[q] not in (RET,JMP,SWITCH):evidence[e]['foreign-next'].append([hex(p),hex(n),g.kind[q]])
    return evidence


def source_roles(root,idx,cat,base,g):
    v=g.priv; services={}
    for row in tab(pin(base/'services.tsv',cat['files']['services.tsv'])):
        p=int(row['va'],16);services[p]=row['service'];
        if row['service'] in ('semaphore_create','mutex_create'):v['creator'].add(p);v['creator-owner'].add(g.owner[g.id(p)])
    ck(len(v['creator'])==21 and len(services)==1969,'service/creator count');
    withpolicy=pin(root/'tools/offline/checkpoints.tsv',POL)
    for r in tab(withpolicy):
        if r['image']!='sho':continue
        if r['primary_va']!='-':v['checkpoint'].add(int(r['primary_va'],16))
        if r['if_presented'] in ('unsupported','gated'):
            p=int(r['primary_va'],16);ck(g.why.get(g.id(p))=='offline:'+r['id'],'checkpoint lost '+hex(p));v['policy'].add(p)
        if r['additional_evidence_vas']!='-':v['checkpoint-evidence'].update(int(s,16) for s in r['additional_evidence_vas'].split())
    binds=json.loads(pin(base.parent/'checks/service-bindings.json',idx['integrity']['checks/service-bindings.json']));v['service-refusal'].update(int(s,16) for s in binds['not_services']);st=json.loads(pin(base.parent/'checks/startup.json',idx['integrity']['checks/startup.json']));v['review'].update(int(r['entry'],16) for r in st['native_review']);ck(len(v['policy'])==39 and len(v['review'])==9 and len(g.regs)==1084,'policy, review or registration census');rel=W22+'/checks/preflight.json';pf=json.loads(pin(root/rel,cat['inputs']['compiler'][rel]));v['prior-script-owner'].update(int(s,16) for s in pf['records']);
    for d in pf['summary']['clear_destination_closures'].values():v['prior-script-owner'].update(int(s,16) for s in d['owners'])
    for rel,ss in cat['inputs']['compiler'].items():
        if rel.startswith('runs/sho-') and rel.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/verified-owners.json')):v['prior-authority-witness'].update(int(m[0],16) for m in re.finditer(rb'0x[0-9A-Fa-f]+',pin(root/rel,ss)))
    for rel,ss in idx['source_snapshot'].items():
        if rel.startswith(('tools/lift/whole/','tools/lift/integer/')) and rel.endswith(('.hpp','.cpp','.py')):v['runtime-anchor'].update(int(m[0],16) for m in re.finditer(rb'(?<!\w)0[xX][0-9a-fA-F]+',pin(base.parent/'source'/rel,ss)))
    for rel,ss in {'PropertyRoots/anchors':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab','PropertyRoots/maps':'26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba','PropertyRoots/refusals':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610','ProtocolRoots/anchors':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9','ProtocolRoots/refusals':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b','ProtocolRoots/tables':'03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943'}.items():
        v['script-witness'].update(int(m[0],16) for m in re.finditer(rb'0[xX][0-9a-fA-F]+',pin(root/W22/'output'/(rel+'.tsv'),ss)))
    members=pin(root/'runs/sho-wave1-913311e/output/EngineTypes/members.tsv','c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397')
    for row in tab(members):
        if row['method_creator_call_va']:
            p=int(row['method_creator_call_va'],16);ck(g.img[p-BASE]==0xe8 and (p+5+u32(g.img,p-BASE+1))&0xffffffff==0x6f94a0,'member-method creator target');v['member-method-creator-reference'].add(p)
    v['method-creator-helper'].add(0x65a6a0); v['member-method-creator-helper'].add(0x6f94a0)
    v['W22-registration-helper'].add(0x694c8c)
    # Separate unlisted descriptor initializer and its raw near-call. Do not model a gap edge.
    p=0x6564d1;ck(not g.id(0x6564c0) and not g.id(p) and g.img[p-BASE]==0xe8 and (p+5+u32(g.img,p-BASE+1))&0xffffffff==0x6e9610,'descriptor initializer gap');v['descriptor-initializer-gap'].update((0x6564c0,p));v['descriptor-helper'].add(0x6e9610)
    v['allocation-site'].update(p for p,name in services.items() if name in ('c_allocate','allocate_new','allocate_array','aligned_allocate'))
    return services


def owner_routes(g,targets):
    """W22-style overapproximation: all validated old inter-owner rows, ignoring intrabody cuts."""
    out=defaultdict(dict);ends=defaultdict(dict)
    for q in range(1,len(g.va)):
        if g.owner[q] and g.kind[q] in (CALL,INIT,COND,JMP) and g.tar[q]:
            v=g.id(g.tar[q]);d=g.owner[v];o=g.owner[q]
            if d and o!=d:out[o].setdefault(d,(g.va[q],g.tar[q]))
    watched=('stopped-transfer','service','creator','refused-creator','refused-thread-creator','handler','installer','frame','checkpoint','checkpoint-evidence','gated-callee','atexit-registration','data','bind','invoke','initializer','switch','method-creator-helper','method-creator-owner','descriptor-helper','member-method-creator-helper','allocation-site','W22-registration-helper')
    for k in watched:
        for v in sorted(g.priv[k]):
            if (q:=g.id(v)) and (o:=g.owner[q]):ends[o].setdefault(k,v)
    result={}
    for target in sorted(targets):
        queue=deque([target]);prev={target:None};witness={}
        while queue:
            o=queue.popleft()
            for k,p in ends[o].items():
                if k not in witness:
                    seq=[];current=o
                    while prev[current] is not None:
                        parent,a,d=prev[current];seq.append([hex(a),hex(d)]);current=parent
                    witness[k]={'owner_edges':seq[::-1],'site':hex(p)}
            for d,(a,t) in out[o].items():
                if d not in prev:prev[d]=(o,a,t);queue.append(d)
        result[hex(target)]={'owner_count':len(prev),'shortest_witnesses':witness}
    return result


def typed_witness(root,g,areas,byreg):
    path=root/W22/'export/indexed/sho.text.jsonl.gz'; raw=pin(path,IR);regs=pin(Path(str(path)+'.registers.tsv'),'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'); ck([r for r in tab(regs) if r['name']=='FPUInstructionPointer']==[{'offset':'0x10ac','bytes':'4','name':'FPUInstructionPointer'}],'FIP register geometry');index=pin(Path(str(path)+'.tsv'),'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'); allbytes={p:e for e,vs in areas.items() for p in vs};prefix=b'|'.join(sorted({str(p).encode()[:-2] for p in allbytes}));needle=re.compile(rb'\["(?:ram|const)",(?:'+prefix+rb')[0-9]{2},'); seen={e:[] for e in METHODS}; rows={}; start=0
    for r in tab(index):
        off=int(r['file_offset']);s=int(r['compressed_bytes']);ck(start==off,'gzip band continuity');start+=s; band=int(r['band_va'],16);b=gzip.decompress(memoryview(raw)[off:start]); matched=set()
        for m in needle.finditer(b):
            l=b.rfind(b'\n',0,m.start())+1
            if l in matched:continue
            matched.add(l);pc,sz,form,ops=json.loads(b[l:b.index(b'\n',l)])
            for n,(code,out,inputs) in enumerate(ops):
                if out and out[0] in ('ram','const') and out[1] in allbytes:
                    seen[allbytes[out[1]]].append([hex(pc),form,n,code,'out',out[0],hex(out[1]),'unaccounted'])
                for j,node in enumerate(inputs):
                    if node[0] not in ('ram','const') or node[1] not in allbytes:continue
                    v=node[1];e=allbytes[v];q=g.id(pc);cls='unaccounted'
                    if node==['ram',v,4] and pc in areas[e] and n==len(ops)-1 and code in ('BRANCH','CBRANCH') and j==0 and g.tar[q]==v:cls='same-owner-flow'
                    if node==['const',v,4] and pc==byreg[e] and form=='PUSH' and v==e and code=='COPY' and j==0:cls='registration-literal'
                    if pc in areas[e] and form=='CALL' and j==2 and n==len(ops)-2 and v==pc+sz and node==['const',v,4]:
                        sp=['register',16,4];sub=['INT_SUB',sp,[sp,['const',4,4]]];store=['STORE',None,[['space','ram',0],sp,node]]
                        if ops==[sub,store,['CALL',None,[['ram',g.tar[q],4]]]] and g.why.get(q)=='call-unowned-resume':cls='call-own-resume-literal'
                        elif n==2 and ops[1:3]==[sub,store] and ops[-1][0]=='CALLIND' and g.why.get(q)=='not-near-direct-call':cls='denied-indirect-resume-literal'
                    fip={'FLD':b'\xd9\x04\x24','FSTP':b'\xd9\x1c\x24'}
                    if node==['const',pc,4] and pc in areas[e] and n==0 and code=='COPY' and out==['register',0x10ac,4] and len(inputs)==1 and g.img[pc-BASE:pc-BASE+sz]==fip.get(form):cls='FIP-self-metadata'
                    seen[e].append([hex(pc),form,n,code,j,node[0],hex(v),cls])
        if any(band<=p<band+65536 for p in METHODS):
            for line in b.splitlines():
                pc=int(line[1:line.find(b',')]);e=allbytes.get(pc)
                if not e:continue
                a,sz,m,ops=json.loads(line);q=g.id(pc);ck(q and g.size[q]==sz,'typed site mismatch');rows[pc]=(m,ops)
                if g.kind[q] in (JMP,COND) or g.why.get(q)=='call-unowned-resume':
                    code,_,inputs=ops[-1];ck(code in ('CALL','BRANCH','CBRANCH') and inputs[0]==['ram',g.tar[q],4],'typed target mismatch '+hex(pc))
    ck(start==len(raw),'last gzip member')
    for pc,(_,ops) in rows.items():
        for op,_,args in ops:
            if ['register',0x10ac,4] in args:seen[allbytes[pc]].append([hex(pc),'FIP-read',op,'unaccounted'])
    return seen,rows


def old_edges(program):
    m=re.search(rb'static constinit const std::array<CallEdge,([0-9]+)> edges\{\{\n(.*?)\}\};\n',program,re.S);ck(m,'missing direct edges');out={};last=-1
    for line in m[2].splitlines():
        pc=int(line[1:line.index(b',')],16);ck(pc>last,'unordered/duplicate program edge');out[pc]=line;last=pc
    ck(len(out)==int(m[1]),'declared direct edge count');return out


def projected_sites(raw,model):
    h=hashlib.sha256();changed={k.encode():v for k,v in model.items()};stream=io.BytesIO(raw);h.update(stream.readline());batch=bytearray()
    for line in stream:
        item=changed.get(line[:line.find(b'\t')]);
        if item:
            owner,opens=item;c=line[:-1].split(b'\t');ck(not c[3],'old owner');c[3]=hex(owner).encode()
            if opens:ck((c[5],c[7])==(b'stop',b'call-unowned-resume'),'changed non-call');c[5]=b'call';c[7]=b''
            line=b'\t'.join(c)+b'\n'
        batch.extend(line)
        if len(batch)>65536:h.update(batch);batch.clear()
    h.update(batch);return h.hexdigest()


def postcheck(a,exp,before,program,rows,calls,base_cat):
    ck(a.owners and a.owners_sha,'post requires pinned owners'); own=pin(a.owners,a.owners_sha);old={r.split(b'\t',1)[0]:r for r in before.splitlines()[1:]};new={}
    for e,b in rows.items():
        fields=b.split(b'\t');spans=fields[-1].strip().decode().split(';');n=sum(int(z,16)-int(s,16)+1 for s,z in (p.split('-') for p in spans));key='%08x'%e;new[key.encode()]=f'{key}\tFUN_{key}\t0\tDEFAULT\t{n}\t'.encode()+fields[-1].strip()
    expected=before.splitlines()[0:1]+[r for _,r in sorted((old|new).items())];ck(own.splitlines()==expected,'post owner tuples');cat=json.loads((a.post/'generated.json').read_bytes());f=cat['files'];ck(cat['inputs']['functions']==a.owners_sha and f['sites.tsv']==exp,'post owner/sites pin');pin(a.post/'sites.tsv',exp); after=old_edges(pin(a.post/'program.cpp',f['program.cpp'])); want=old_edges(program)
    for p,(d,n) in calls.items():ck(p not in want,'old edge overwritten');want[p]=f'{{{p:#x},{d:#x},{n:#x}}},'.encode()
    ck(after==want,'physical source does not encode exactly the projected call/resume/frame rows');
    for name in ('services.tsv','switches.tsv'):
        ck(f[name]==base_cat['files'][name],'changed '+name);pin(a.post/name,f[name]);
    return {'owners_sha256':sha(own),'checked_edges':len(after),'independent_post_site_digest':exp,'physical_host_checked':False}


def audit(a):
    ck((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==(S,C,I),'unrecognized W38 baseline tuple');base=a.baseline;root=a.root;idx=json.loads(pin(base.parent/'INDEX.json',I));cat=json.loads(pin(base/'generated.json',C));f=cat['files'];ck(idx['integrity']['generated/generated.json']==C and f['sites.tsv']==S==idx['integrity']['generated/sites.tsv'] and f['switches.tsv']==SW,'baseline manifest chain');img=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG);ck((cat['inputs']['functions'],cat['inputs']['listing'],cat['inputs']['client'],cat['inputs']['policy'])==(OWN,IR,IMG,POL),'W38 input tuple');before=pin(root/W22/'export/functions.tsv',OWN);owners={int(r['entry_va'],16):r for r in tab(before)};thunks={o for o,r in owners.items() if r['thunk']=='1'};sites=pin(base/'sites.tsv',S);program=pin(base/'program.cpp',f['program.cpp']);g=Graph(sites,program,pin(base/'switches.tsv',SW),img);handlers(g,img);services=source_roles(root,idx,cat,base,g);specific={};starts={};areas={};required={};roots={};slots={};targets=set();calls={};held=defaultdict(set);manifest=pin(a.approved,a.approved_sha)
    for r in tab(pin(root/'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv',W1)):
        e=int(r['target_va'],16)
        if r['module']!='BigWorld' or e not in METHODS or r['kind']!='method':continue
        ck(e not in roots and METHODS[e]==r['member'] and r['name_source']=='literal' and int(r['registrar_va'],16)==0x65a6a0,'ambiguous method identity');roots[e]=int(r['registration_va'],16);slots[e]=int(r['crt_slot_va'],16)
    ck(roots.keys()==METHODS.keys(),'method set');w39=tab(pin(root/'runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'));names=[(int(r['target'],16),r['name'],int(r['witness'],16)) for r in w39 if r['source']=='exports' and r['scope']=='BigWorld' and r['role']=='method' and int(r['target'],16) in METHODS];ck(sorted(names)==sorted((e,METHODS[e],roots[e]) for e in METHODS),'W39 export corroboration')
    for e in METHODS:
        d,seen,area=g.derive(e);starts[e]=seen;areas[e]=area; reg=roots[e];slot=slots[e]; ck(reg in g.priv['constructor'] and u32(img,slot-BASE)==reg and img[reg-BASE]==0x68 and u32(img,reg-BASE+1)==e,'registration/slot provenance'); rs=span_list(area);required[e]=f'{e:#x}\t{METHODS[e]}\t{reg:#x}\t{slot:#x}\t{d:#x}\t{rs}\n'.encode();calls[e]={}
        for q in seen:
            p=g.va[q];target=g.tar[q];n=p+g.size[q];why=g.why.get(q);k=g.kind[q]
            if why=='call-unowned-resume':
                ck(target in owners and target not in thunks and g.owner[g.id(target)]==target and g.size[q]==5 and img[p-BASE]==0xe8 and (n+u32(img,p-BASE+1))&0xffffffff==target and g.id(n) in seen,'unproved ordinary call/triple '+hex(p));calls[e][p]=(target,n);targets.add(target)
                for label in ('gated-callee','handler','policy','activation','constructor','frame','raw-installer','atexit-registration','exit-callback','switch-identity','service','bind','invoke','data','initializer','creator-owner','method-creator-helper','member-method-creator-helper','descriptor-helper'):
                    if target in g.priv[label]:held[e].add('protected direct destination '+hex(target)+':'+label)
            elif k==STOP:held[e].add('retained stopped transfer '+hex(p)+':'+str(why))
        protected={k:hxs(v&area) for k,v in g.priv.items() if v&area and k not in ('stopped-transfer',)}
        if protected:held[e].add('sensitive role overlap')
        specific[e]={'name':METHODS[e],'registration':hex(reg),'slot':hex(slot),'lower_destination':hex(d),'ranges':rs,'rows':len(seen),'bytes':len(area),'protected_local':protected,'existing_indirect_stops':{hex(g.va[q]):g.why[q] for q in sorted(seen) if g.kind[q]==STOP and g.why[q]!='call-unowned-resume'},'registration_calls':{hex(p):list(map(hex,(t,n))) for p,(t,n) in sorted(g.edges.items()) if g.owner[g.id(p)]==reg},'exit_registration':{hex(p):list(map(hex,v)) for p,v in g.regs.items() if g.owner[g.id(p)]==reg}}
    ingress_report=ingress(g,areas,img); typed,ir=typed_witness(root,g,areas,roots);routes=owner_routes(g,targets);g.link();r0=g.returns(); ck(sum(r0)==796243,'original normal-return least fixed point');
    for e in METHODS:
        x=ingress_report[e];x['absolute'].sort(key=lambda t:int(t[0],16));expected=[hex(roots[e]+1),hex(e)]
        ck(expected in x['absolute'],'missing registration literal');
        if x['absolute']!=[expected]:held[e].add('extra PE absolute address word')
        if x.get('foreign-static-target') or x.get('foreign-next') or any(z[-1]=='unaccounted' for z in x['relative']):held[e].add('foreign/unaccounted control contact')
        if any(r[-1]=='unaccounted' for r in typed[e]):held[e].add('unaccounted typed address')
        ck(sum(t[-1]=='registration-literal' for t in typed[e])==1,'missing distinct typed registration'); s=specific[e];s['ingress']=x;s['typed_mentions']=typed[e];s['scope_only']='W22 getter-style owner-wide route veto remains; this unused registered method is not a getter or runtime grant.';s['held']=sorted(held[e]); s['local_ops']=dict(sorted(Counter(op[0] for q in starts[e] for op in ir[g.va[q]][1]).items()));s['outgoing_calls']={hex(p):{'target':hex(t),'own_resume':hex(n),'old_callee_may_return':bool(r0[g.id(t)]),'old_exact_kind':'stop:call-unowned-resume'} for p,(t,n) in sorted(calls[e].items())}
    # No proposed body has even a listed foreign target or fallthrough. Thus trial projections
    # can be measured in parallel without a path crossing from one new body into another.
    ck(all(not z.get('foreign-static-target') and not z.get('foreign-next') for z in ingress_report.values()),'independent cohort isolation not proved');allowed={e:required[e] for e in METHODS if not held[e]};selection=select(manifest,allowed)
    for e in METHODS:
        for q in starts[e]:g.owner[q]=e
        for p in calls[e]:g.kind[g.id(p)]=CALL
    g.link();ret=g.returns();clean=g.returns(clean=True);allnew={q for v in starts.values() for q in v};ck(all(ret[q]==r0[q] for q in range(1,len(ret)) if q not in allnew),'old returnability changed');role_codes={k:{g.id(pc) for pc in vs if g.id(pc)} for k,vs in g.priv.items()};
    for e in METHODS:
        s=specific[e];s['trial_returnable_local']=hxs(g.va[q] for q in starts[e] if ret[q]);s['trial_analysis_not_approval']=True;ee=g.id(e);s['entry_may_return']=bool(ret[ee]);s['entry_may_return_before_effect']=bool(clean[ee]);s['models']={}
        for name,r,loose,cut in [('matched',ret,False,False),('loose_own_resume',ret,True,False),('first_effect',clean,False,True)]:
            seen,ends=g.walk(ee,r,loose,cut); local=starts[e]&seen; terminal={hex(g.va[q]):(g.why[q] if g.kind[q]==STOP else services.get(g.va[q],SPECIAL.get(g.kind[q],'unowned'))) for q in sorted(ends)};rr={k:sorted(g.va[q] for q in vs&seen) for k,vs in role_codes.items() if vs&seen}; services_seen={hex(g.va[q]):services[g.va[q]] for q in sorted(role_codes['service']&seen)}
            s['models'][name]={'all_labels':digest_set(set(g.va[q] for q in seen)),'local_labels':hxs(g.va[q] for q in local),'local_returns':hxs(g.va[q] for q in local if g.kind[q]==RET),'local_call_sites':hxs(g.va[q] for q in local if g.kind[q]==CALL),'local_call_resumes_possible':hxs(n for p,(d,n) in calls[e].items() if g.id(p) in local and (loose or r[g.id(d)])),'terminals':terminal,'old_service_labels':services_seen,'role_contacts':{k:hxs(v) for k,v in sorted(rr.items())}}
    old_activations={}
    for name in ('activation','review','constructor','creator-owner','exit-callback','prior-script-owner','policy','handler','installer-owner','registration-owner','refused-creator','refused-thread-creator','switch','frame','service','data','bind','invoke','method-creator-owner','method-creator-call','member-method-creator-reference','descriptor-helper','method-creator-helper','member-method-creator-helper'):
        old_activations[name]={}
        for mode,loose in [('matched',False),('loose_own_resume',True)]:
            union,_=g.walk(role_codes[name],ret,loose);ck(not union&allnew,'preexisting role reaches a new body: '+name);old_activations[name][mode]=digest_set({g.va[q] for q in union});old_activations[name][mode]['candidate_labels']=[]
    ck(g.why[g.id(0x694da1)]=='offline:crt.constructor_dispatch','constructor dispatcher no longer stopped')
    ctrows=list(tab(pin(base.parent/'checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e')));ctrs={int(r['root'],16):r for r in ctrows};ck(g.priv['constructor']==ctrs.keys() and len(ctrows)==1301 and all(u32(img,int(r['slot_va'],16)-BASE)==int(r['root'],16) for r in ctrows),'C++ constructor slot census');ctor_report=json.loads(pin(base.parent/'checks/constructors.json',idx['integrity']['checks/constructors.json']));ck(ctor_report['sites_sha256']==S and not ctor_report['authorized'],'constructor evidence pin');
    for e,reg in roots.items():
        ck(g.edges.get(reg+20)==(0x65a6a0,reg+25) and g.edges.get(reg+30)==(0x694c8c,reg+35) and g.regs[reg+30][0]==reg+25,'creator call/resume or exit registration');row=ctrs[reg];ck(int(row['slot_va'],16)==slots[e] and row['first_site']=='0x694bff' and row['class']=='blocked-after-optional','creator constructor classification');record=specific[e]['isolated_constructor']={'entry_may_return':bool(r0[g.id(reg)]),'role':'hypothetical data-table root, never an edge to the method','prior_ledger':row}
        for p,z in specific[e]['outgoing_calls'].items():
            t=int(z['target'],16);z['exact_old_target_roles']=sorted(k for k,v in g.priv.items() if t in v)
        for mode,loose in [('matched',False),('loose_own_resume',True),('first_effect',False)]:
            cut=mode=='first_effect';reach,ends=g.walk(g.id(reg),clean if cut else ret,loose,cut);loc=[q for q in reach if g.owner[q]==reg];record[mode]={'local_labels':hxs(g.va[q] for q in loc),'local_calls':hxs(g.va[q] for q in loc if g.kind[q]==CALL),'local_returns':hxs(g.va[q] for q in loc if g.kind[q]==RET),'terminals':{hex(g.va[q]):g.why[q] if g.kind[q]==STOP else SPECIAL[g.kind[q]] for q in sorted(ends)},'creator_contacts':hxs(g.va[q] for q in reach&role_codes['creator']),'method_contacts':hxs(g.va[q] for q in reach&allnew)}
    for e,method in specific.items():
        method['isolated_constructor']['ordered_execution']=False
        # First boundary without assuming a call returns; only native and in-body branch steps continue.
        q=[g.id(e)];visited=set();cut={}
        while q:
            u=q.pop()
            if u in visited:continue
            visited.add(u);k=g.kind[u];ck(u in starts[e],'first local frontier left owner')
            if k in (CALL,RET,STOP) or k in SPECIAL:cut[hex(g.va[u])]=hex(g.tar[u]) if k==CALL else g.why.get(u,'RET');continue
            q.extend(v for v in (g.nxt[u],g.to[u]) if v)
        method['first_local_boundary']={'labels':hxs(g.va[u] for u in visited),'contacts':cut}
    projected={hex(g.va[q]):(e,g.va[q] in calls[e]) for e in selection for q in starts[e]};exp=projected_sites(sites,projected);cc={p:pair for e in selection for p,pair in calls[e].items()};post=postcheck(a,exp,before,program,{e:required[e] for e in selection},cc,cat) if a.post else None;ck(a.post or not(a.owners or a.owners_sha),'owners without post');
    return {'scope':'W40 static label/effect/return proof, not permission or host execution','baseline':S,'catalog':C,'index':I,'approved_sha256':sha(manifest),'selected':hxs(selection),'eligible':hxs(allowed),'proposed_rows':[r.decode().rstrip('\n') for r in allowed.values()],'roles':{k:len(v) for k,v in sorted(g.priv.items())},'methods':{hex(e):v for e,v in specific.items()},'W22_ownerwide_routes':routes,'old_graph':{'calls_and_initializer':len(g.edges),'frame_actions':len(g.frame),'returnable_labels':sum(r0),'prior_seed_reachability':old_activations},'selected_projection':{'site_sha256':exp,'new_ordinary_calls':{hex(p):list(map(hex,v)) for p,v in sorted(cc.items())},'new_role_or_old_origin_activation':False,'reason':'No structural predecessor outside the method, TLS or constructor root, switch arm, old return resume, privileged or script dispatcher role in the admitted bodies. Callees never flow backward into callers without the exact admitted site. Old owner and all old matched-return/loose paths are invariant. Registration pointer is data, not ingress.','returnable_labels':sum(r0)+sum(ret[q] for e in selection for q in starts[e]),'ownerless_labels_removed':len(projected),'services_added':0,'switches_added':0,'host_checked':False},'post':post}


def synthetic():
    # Invented label graph. No operand, byte, guest, service implementation or executable input.
    g=Graph.__new__(Graph);g.va=list(range(29));g.owner=[0]+[1]*28;g.kind=[STOP]*29;g.nxt=[0]*29;g.to=[0]*29;g.back=defaultdict(list);g.cases={8:(12,13)};g.first=14;g.second=28
    for u,k,n,t in ((1,CALL,2,10),(2,FLOW,3,0),(3,RET,0,0),(4,CALL,5,10),(5,STOP,0,0),(6,CALL,7,14),(7,RET,0,0),(8,SWITCH,0,0),(9,RET,0,0),(10,COND,11,16),(11,RET,0,0),(12,STOP,0,0),(13,RET,0,0),(14,CALL,15,14),(15,RET,0,0),(16,STOP,0,0),(17,CALL,18,20),(18,RET,0,0),(20,SERVICE,21,0),(21,RET,0,0),(22,INIT,23,14),(23,RET,0,0),(28,RET,0,0)):
        g.kind[u]=k;g.nxt[u]=n;g.to[u]=t
        if t:g.back[t].append(u)
    for v in g.cases[8]:g.back[v].append(8)
    r=g.returns(); clean=g.returns(clean=True)
    ck(r[1] and not r[4] and not r[14] and not r[6] and not r[22],'call AND own continuation, no circular success')
    ck(g.walk(1,r)[0]=={1,2,3,10,11,16} and g.walk(4,r)[0]=={4,5,10,11,16},'crossed continuations')
    ck(g.walk(6,r)[0]=={6,14} and g.walk(6,r,True)[0]=={6,7,14,15},'nonreturning call own-resume stress')
    ck(g.walk(8,r)[0]=={8,12,13} and r[8],'switch adds no nearby default/fallthrough')
    ck(bool(r[17]) and not clean[17] and g.walk(17,clean,False,True)==({17,20},{20}),'first-effect cut hides contingent continuation')
    ck(g.walk(22,r)[0]=={22,14} and 28 not in g.walk(14,r)[0],'unreturned C1 did not admit C2')
    a=b'0xb\tblue\t0x80\t0x70\t0x5\t00000005-00000008;0000000b-0000000c\n';b=b'0x21\tgrey\t0xa0\t0x90\t0x11\t00000011-00000013;00000021-00000022\n';rows={11:a,33:b}
    ck(select(HEAD,rows)==[] and select(HEAD+b,rows)==[33] and select(HEAD+a+b,rows)==[11,33],'canonical subset parser');rejects={}
    for reason,raw in {'reordered':HEAD+b+a,'duplicate':HEAD+a+a,'foreign':HEAD+a.replace(b'0xb',b'0xc',1),'offcut':HEAD+a.replace(b'00000005-',b'00000006-'),'foreign-name':HEAD+b.replace(b'grey',b'blue'),'missing-LF':HEAD+a[:-1],'CRLF':(HEAD+a).replace(b'\n',b'\r\n'),'added-blank':HEAD+a+b'\n','changed-slot':HEAD+a.replace(b'0x70',b'0x71')}.items():
        try:select(raw,rows)
        except ValueError:rejects[reason]=True
        else:raise ValueError('accepted invalid '+reason)
    return {'all_toy_controls':True,'failed_closed':sorted(rejects),'matched_reached_from_6':sorted(g.walk(6,r)[0]),'loose_reached_from_6':sorted(g.walk(6,r,True)[0]),'first_effect_cut_from_17':sorted(g.walk(17,clean,False,True)[1])}


def main():
    if sys.argv[1:]==['--synthetic']:
        print(json.dumps(synthetic(),sort_keys=True));return
    ap=argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    for name in ('root','baseline','approved'):ap.add_argument('--'+name,type=Path,required=True)
    for name in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):ap.add_argument('--'+name,required=True)
    ap.add_argument('--post',type=Path);ap.add_argument('--owners',type=Path);ap.add_argument('--owners-sha');a=ap.parse_args()
    try:result=audit(a)
    except (ValueError,KeyError,IndexError,OSError,struct.error) as exc:ap.exit(2,'refused: '+str(exc)+'\n')
    print(json.dumps(result,sort_keys=True,indent=2))

if __name__=='__main__':main()
