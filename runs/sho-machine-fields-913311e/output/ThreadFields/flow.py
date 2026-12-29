"""W45 independent static label and role census. No dispatch or guest values."""
from array import array
from collections import defaultdict
import csv
import hashlib
import io
import json
import re
import struct

BASE = 0x400000
H = 0x8a4000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
MEMBERS = 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'


def need(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(path, sha):
    raw = path.read_bytes()
    need(hashlib.sha256(raw).hexdigest() == sha, str(path))
    return raw


def rows(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf8')), delimiter='\t')


def addr(s):
    return int(s,16)


def hx(values):
    return [hex(x) for x in sorted(values)]


def populate(root, base, pe, roles):
    w = base.parent
    idx = json.loads(pinned(w/'INDEX.json', INDEX))
    cat = json.loads(pinned(base/'generated.json', CAT))
    need(cat['files']['sites.tsv']==SITES==idx['integrity']['generated/sites.tsv'], 'roster scope')
    def check(name):
        key = 'checks/'+name+'.json'
        return json.loads(pinned(w/key,idx['integrity'][key]))
    def file(name):
        return pinned(base/name,cat['files'][name])
    def word(p):
        return struct.unpack_from('<I',pe,p-BASE)[0]
    roles['owner'].update(addr(r['entry_va']) for r in rows(file('functions.tsv')))
    roles['PE'].add(0x694faa)
    roles['callback'].update((0x694ec8,0x6958aa))
    roles['window-procedure'].add(0x4012b0)
    roles['dispatch-stop'].add(0x694da1)
    roles['activation'].update(roles['PE'],roles['callback'],(0x4012b0,0x695734,0x694d78,0x694da1))
    roles['activation-without-call'] = roles['activation']-{0x694d78}
    roles['constructor'].update(filter(None,struct.unpack_from('<1954I',pe,0x8a4a48-BASE)))
    need(len(roles['constructor'])==1301 and check('constructors')['authorized'] is False,'constructor roster')
    roles['native-review'].update(addr(r['entry']) for r in check('startup')['native_review'])
    roles['not-service'].update(map(addr,check('service-bindings')['not_services']))
    for r in rows(pinned(w/'source/tools/offline/checkpoints.tsv',cat['inputs']['policy'])):
        if r['image']=='sho':
            roles['all-evidence'].update(addr(x) for x in r['additional_evidence_vas'].split() if x!='-')
            if r['primary_va']!='-':
                roles['checkpoint'].add(addr(r['primary_va']))
            if r['if_presented'] in ('gated','unsupported'):
                roles['denied'].add(addr(r['primary_va']))
    compiler = cat['inputs']['compiler']
    for key,sig in compiler.items():
        if key.startswith('runs/sho-') and key.endswith('/proposed.tsv') and ('methods-' in key or 'player-method-' in key):
            entries = {addr(r['entry']) for r in rows(pinned(root/key,sig))}
            roles['method-witness'].update(entries)
            if 'backward-methods-' in key or 'player-method-' in key:
                roles['recent-method'].update(entries)
            if 'gap-methods-' in key:
                roles['W42'].update(entries)
    roles['old-method'] = roles['method-witness'] & roles['owner']
    key = 'runs/sho-script-owners-913311e/checks/preflight.json'
    script = json.loads(pinned(root/key,compiler[key]))
    roles['script'].update(map(addr,script['records']))
    for rec in script['summary']['clear_destination_closures'].values():
        roles['script'].update(map(addr,rec['owners']))
    for r in rows(pinned(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS)):
        for key,k in (('target','script-label'),('witness','script-source')):
            if r[key].startswith('0x'):
                roles[k].add(addr(r[key]))
    for r in rows(pinned(root/'runs/sho-wave1-913311e/output/EngineTypes/members.tsv', MEMBERS)):
        if r['method_creator_call_va']:
            roles['member-method-creator-reference'].add(addr(r['method_creator_call_va']))
    roles['method-creator-helper'].add(0x65a6a0)
    roles['member-method-creator-helper'].add(0x6f94a0)
    roles['descriptor-helper'].add(0x6e9610)
    roles['metadata-helper'].update((0x65a6a0,0x6f94a0,0x6e9610,0x694c8c))
    for r in rows(file('services.tsv')):
        if r['service'] in ('mutex_create','semaphore_create'):
            roles['creator'].add(addr(r['va']))
        if r['service'] in ('allocate_new','allocate_array','c_allocate','aligned_allocate'):
            roles['allocation'].add(addr(r['va']))
    switches = {}
    for r in rows(file('switches.tsv')):
        p,o,c,j,d,a = (addr(r[k]) for k in ('pc','owner','cmp','ja','default','table'))
        vec = tuple(map(addr,r['targets'].split(',')))
        need(vec==struct.unpack_from('<5I',pe,a-BASE),'switch records')
        switches[p]=vec
        roles['switch-cut'].update((p,o,c,j,d,*vec,*range(a,a+20)))
    scopes = set()
    program=file('program.cpp')
    blocks=re.findall(rb'^\{(0x[0-9a-f]+),0x[0-9a-f]+,(0x[0-9a-f]+),&\w+\},$',program,re.M)
    need(len(blocks)==45821,'dispatch block count')
    roles['block-start'].update(addr(start) for start,owner in blocks if addr(owner))
    edge_data=program.split(b'> edges{{\n')[1].split(b'}};\n')[0]
    edges = {}
    for line in edge_data.splitlines():
        p,t,n,*payload=line[1:-2].split(b',')
        site,dest,resume=map(addr,(p,t,n))
        edges[site]=(dest,resume)
        if payload:
            kind,_,limit,twin = payload
            roles['typed-frame'].update((site,dest,resume,addr(limit),addr(twin)))
            if kind==b'FrameAction::open':
                scopes.add(word(site-4))
    need((len(roles['owner']),len(edges),len(switches),len(roles['typed-frame']))==(34277,61464,2,36),'link counts')
    opt = word(BASE+60)+24
    cfg = word(BASE+opt+96+80)
    table,n = struct.unpack_from('<II',pe,cfg+64)
    safe = {BASE+i for i in struct.unpack_from(f'<{n}I',pe,table-BASE)}
    handlers=set()
    for m in re.compile(rb'\x68(.{4})\x64\xa1\0{4}',re.DOTALL).finditer(pe,0x1000,H-BASE):
        roles['installer'].add(m.start()+BASE)
        handlers.add(int.from_bytes(m[1],'little'))
        if pe[m.start()-7:m.start()-4]==b'\x6a\xfe\x68':
            scopes.add(word(m.start()+BASE-4))
    need(handlers==safe and len(safe)==6870==len(roles['installer']),'SEH cross-check')
    for scope in scopes:
        p=scope+16
        while True:
            link,f,b=struct.unpack_from('<III',pe,p-BASE)
            if (link!=0xfffffffe and link>=(p-scope-16)//12) or not BASE+0x1000<=b<H or (f and not BASE+0x1000<=f<H):
                break
            roles['scope-label'].add(b)
            if f:
                roles['scope-label'].add(f)
            p+=12
    _,v,at,s,off=struct.unpack_from('<8sIIII',pe,opt+224+40)
    need(at==off,'rdata correspondence')
    infos = 0
    for m in re.compile(rb'[\x20-\x22]\x05\x93\x19').finditer(pe,off,off+min(v,s)):
        if m.start()%4:
            continue
        infos+=1
        n,uw,t,tries=struct.unpack_from('<4I',pe,m.end())
        roles['unwind'].update(word(p) for p in range(uw+4,uw+8*n,8))
        for p in range(tries,tries+20*t,20):
            count,handlers=struct.unpack_from('<II',pe,p-BASE+12)
            roles['catch'].update(word(k) for k in range(handlers+12,handlers+16*count,16))
    roles['unwind'].discard(0)
    roles['handler'].update(roles['scope-label'],roles['unwind'],roles['catch'],safe)
    roles['safe-seh']=safe
    need((len(scopes),len(roles['scope-label']),infos,len(roles['unwind']),len(roles['catch']),len(roles['handler']))==(9,16,6869,14773,1457,23116),'all handlers')
    return edges,switches


class Graph:
    """Index 0 is an absent label. Preserve explicit stops even for liberal stress."""
    def __init__(self,root,base,candidates):
        pe=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
        self.roles=r=defaultdict(set)
        edges,switches=populate(root,base,pe,r)
        self.pc=pc=array('I',[0]);self.own=own=array('I',[0]);self.index=ix=array('I',[0])*(H-BASE)
        self.linear=lin=bytearray(1);self.jmp=jump=array('I',[0]);self.call=call=bytearray(1)
        self.ret=ret=[];self.rev=rev=defaultdict(list);self.stops=stops={};self.fans=fans={}
        self.inbound=inbound=defaultdict(list)
        linear={b'native',b'service',b'data',b'invoke',b'bind',b'call',b'initializer'}
        extra={b'service',b'data',b'invoke',b'bind',b'initializer',b'switch'}
        pending=[]; fall=False;end=0;old=0;push=None
        with (base/'sites.tsv').open('rb') as f:
            need(hashlib.file_digest(f,'sha256').hexdigest()==SITES,'baseline roster')
            f.seek(0);next(f)
            for i,line in enumerate(f,1):
                a,n,_,o,m,k,t,y=line[:-1].split(b'\t')
                p=int(a,16);o=int(o,16) if o else 0;t=int(t,16) if t else 0
                if p==end and o==old and o:
                    lin[-1]=fall
                else:
                    push=None
                end=p+int(n);old=o
                ix[p-BASE]=i;pc.append(p);own.append(o);lin.append(0);jump.append(0);call.append(0)
                fall=k in linear or (k==b'branch' and m!=b'JMP')
                if p in candidates:
                    need(o and k==b'stop' and y==b'unknown-thread-field','original TLS cut')
                    fall=True
                if k==b'stop':
                    stops[p]=y.decode()
                    if y.startswith((b'import:',b'import-value:')):
                        sym=y.rsplit(b'!',1)[-1]
                        if sym in (b'_beginthreadex',b'CreateThread'):
                            r['refused-thread-creator'].add(p)
                        if sym in (b'CreateMutexA',b'CreateSemaphoreA'):
                            r['refused-creator'].add(p)
                if p in r['denied']:
                    need(k==b'stop' and y.startswith(b'offline:'),'checkpoint opened')
                    if t:
                        r['denied-target'].add(t)
                if k in extra:
                    r[k.decode()].add(p)
                if m==b'PUSH':
                    push=p if n==b'5' and pe[p-BASE]==104 else None
                if m==b'RDTSC':
                    r['timestamp'].add(p)
                if o and k in (b'call',b'initializer'):
                    need(edges.pop(p)==(t,end),'call record')
                    if t==0x694c8c:
                        need(push is not None,'exit argument')
                        r['registration'].update((push,p));r['registration-owner'].add(o)
                        r['exit'].add(struct.unpack_from('<I',pe,push-BASE+1)[0])
                    if t in (0x65a6a0,0x6f94a0):
                        r['combined-creator-owner'].add(o)
                    if t==0x65a6a0:
                        r['method-creator-owner'].add(o);r['method-creator-call'].add(p)
                    inbound[t].append(p);call[i]=1
                    pending.append((i,t,True))
                elif o and k==b'branch':
                    pending.append((i,t,m==b'JMP'))
                elif o and k==b'ret':
                    ret.append(i)
                if m not in (b'PUSH',b'MOV',b'MOVSS'):
                    push=None
        need(not edges and len(pc)==1423106 and len(stops)==59265,'site counts')
        need(stops[0x694da1]=='offline:crt.constructor_dispatch','constructor gate')
        self.init=ix[0x694d78-BASE];self.second=ix[0x6958aa-BASE]
        for i,t,ext in pending:
            j=ix[t-BASE] if BASE<=t<H else 0
            if call[i]:
                need(own[j]==t and lin[i],'own continuation')
            if j and (own[i]==own[j] or ext and own[j]==t):
                if i==self.init:
                    j=ix[0x694ec8-BASE]
                jump[i]=j;rev[j].append(i)
        for p,targets in switches.items():
            i=ix[p-BASE];fans[i]=tuple(ix[t-BASE] for t in targets)
            for j in fans[i]:
                rev[j].append(i)
        for role in ('handler','installer','creator'):
            r[role+'-owner'].update(own[ix[p-BASE]] for p in r[role] if own[ix[p-BASE]])
        r['denied-creator']=r['refused-creator']|r['refused-thread-creator']
        need((len(r['handler-owner']),len(r['installer-owner']),len(r['creator']),len(r['denied']),len(r['denied-target']))==(16234,6866,21,39,26),'role counts')
        self.candidates={ix[p-BASE] for p in candidates}
        need(all(lin[i] for i in self.candidates),'no TLS continuation')

    def labels(self,pcs):
        return {self.index[p-BASE] for p in pcs if BASE<=p<H}-{0}

    def addresses(self,labels):
        return {self.pc[i] for i in labels}

    def returns(self,cut,prior=None):
        # Positive equations, one call continuation and target per call label.
        lin,call,jump=self.linear,self.call,self.jmp
        if prior is None:
            known=bytearray(len(lin)); stack=[i for i in self.ret if i not in cut]
        else:
            known=prior.copy(); stack=[i for i in self.candidates-cut if known[i+1]]
        for i in stack:
            known[i]=1
        while stack:
            j=stack.pop()
            for i in (j-1,*self.rev.get(j,())):
                if known[i] or i in cut or (i==j-1 and not lin[i] and jump[i]!=j and j not in self.fans.get(i,())):
                    continue
                if call[i] and not (known[jump[i]] and known[i+1]):
                    continue
                known[i]=1;stack.append(i)
        return known

    def walk(self,roots,can,cut,liberal=False):
        stack=list(roots);seen=set();lin,call,jump=self.linear,self.call,self.jmp
        while stack:
            i=stack.pop()
            if i in seen:
                continue
            seen.add(i)
            if i in cut:
                continue
            if jump[i]:
                stack.append(jump[i])
            if call[i]:
                if not liberal and not can[jump[i]]:
                    continue
                if i==self.init:
                    stack.append(self.second)
            if lin[i]:
                stack.append(i+1)
            elif i in self.fans:
                stack.extend(self.fans[i])
        return seen
