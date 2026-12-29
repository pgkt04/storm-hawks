"""Read pinned, inert predecessor dispatch/effect tables. No translator or native calls."""
from array import array
from collections import Counter, defaultdict, deque
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W40 = 'sho-backward-methods-913311e'
W41 = 'sho-player-method-913311e'
PINS = {W40: ('b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d','096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66','83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356','fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954')}
PINS[W41]=('237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915','3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068','6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb','662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c')
POL = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
HDR = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
STOP,FLOW,RET,CALL,JMP,COND,SWITCH,INIT = range(8)
K = {b'stop':STOP,b'native':FLOW,b'service':FLOW,b'bind':FLOW,b'invoke':FLOW,b'data':FLOW,b'ret':RET,b'call':CALL,b'branch':COND,b'switch':SWITCH,b'initializer':INIT}

def ok(value, why):
    if not value: raise ValueError(why)

def sha(b): return hashlib.sha256(b).hexdigest()

def pin(path, digest):
    data=path.read_bytes(); ok(sha(data)==digest, f'pin:{path}'); return data

def tab(data):return csv.DictReader(io.StringIO(data.decode('utf8')), delimiter='\t')
def n(s):return int(s,16)
def u(data,off):return struct.unpack_from('<I',data,off)[0]
def sig(numbers):
    h=hashlib.sha256()
    for a in sorted(numbers):h.update(struct.pack('<I',a))
    return h.hexdigest()

def parameter_key(form,raw,num):
    # The sole variable encoded field is the last 4 bytes. Never mask an address,
    # selector, operation kind, width, register, or control operand.
    if ((form==b'PUSH' and len(raw)==5 and raw[0]==0x68) or
        (form==b'MOV' and len(raw)==5 and 0xb8<=raw[0]<=0xbf) or
        (form==b'IMUL' and len(raw)==6 and raw[0]==0x69 and raw[1]>=0xc0) or
        (len(raw)==6 and raw[0]==0x81 and ((form==b'ADD' and 0xc0<=raw[1]<=0xc7) or (form==b'XOR' and 0xf0<=raw[1]<=0xf7)))):
        return ('imm32',form,raw[:-4],num)
    return None

def branch_key(form,raw,num):
    if len(raw)==2 and (0x70<=raw[0]<=0x7f or raw[0]==0xeb):prefix=raw[:1]
    elif len(raw)==5 and raw[0]==0xe9:prefix=raw[:1]
    elif len(raw)==6 and raw[0]==15 and 0x80<=raw[1]<=0x8f:prefix=raw[:2]
    else:return None
    return ('rel',form,prefix,num) if form.startswith(b'J') else None

def program(raw):
    syntax=re.compile(rb'\bstd::array<CallEdge,([0-9]+)> edges\{\{\n(.*?)\}\};\n',re.S);m=syntax.search(raw);ok(m and syntax.search(raw,m.end()) is None,'missing or ambiguous named edges table')
    edges={};frames={};previous=-1
    for line in m[2].splitlines():
        ok(line.startswith(b'{') and line.endswith(b'},'),'edge braces'); a,t,r,*extra=line[1:-2].split(b','); a,t,r=map(n,(a,t,r));ok(a>previous,'duplicate or unsorted call site');edges[a]=(t,r);previous=a
        if extra:
            action,delta,limit,pair=extra;ok(action in (b'FrameAction::open',b'FrameAction::close'),'frame action');frames[a]=(action,int(delta),n(limit),n(pair))
    ok(len(edges)==int(m[1]) and len(frames)==16,'edge table size');return edges,frames

def exception_roles(pe,edges,frames,roles):
    opt=u(pe,60)+24; ok(u(pe,opt+28)==BASE and BASE+u(pe,opt+16)==0x694faa,'image identity')
    image_base=u(pe,opt+28)
    sec={}
    for j in range(struct.unpack_from('<H',pe,opt-18)[0]):
        name,vs,rva,size,raw=struct.unpack_from('<8sIIII',pe,opt+224+40*j);sec[name.rstrip(b'\0')]=(raw,raw+min(size,vs),rva+image_base)
    b,e,v=sec[b'.text'];rd,re_,rv=sec[b'.rdata'];ok(v-b==rv-rd==BASE,'mapped roles')
    def at(a): return u(pe,a-BASE)
    lcfg=u(pe,opt+96+10*8);table,count=struct.unpack_from('<II',pe,lcfg+64)
    safe={BASE+x for x in struct.unpack_from('<%dI'%count,pe,table-BASE)}
    installs={BASE+m.start():u(pe,m.start()+1) for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0',re.S).finditer(pe,b,e)}
    ok(set(installs.values())==safe and count==len(installs)==6870,'FS, load-config coverage')
    scopes={u(pe,m.start()+3) for m in re.compile(rb'\x6a\xfe\x68....\x68....\x64\xa1\0\0\0\0',re.S).finditer(pe,b,e)}
    for a,(kind,delta,limit,pair) in frames.items():
        roles['frame'].update((a,*edges[a],limit,pair))
        if kind==b'FrameAction::open':ok(pe[a-BASE-5]==0x68,'bound frame table');scopes.add(at(a-4))
    scope_entries=set();metadata=set()
    for scope in scopes:
        j=0; metadata.add(scope)
        while True:
            off=scope+16+12*j; level,test,body=struct.unpack_from('<III',pe,off-BASE)
            if not ((level==0xfffffffe or level<j) and v<=body<BASE+e and (not test or v<=test<BASE+e)):break
            metadata.add(off);scope_entries.add(body)
            if test:scope_entries.add(test)
            j+=1
        ok(j,'scope empty')
    catches=set();unwinds=set();infos=0
    for off in range(rd,re_-3,4):
        if u(pe,off) not in (0x19930520,0x19930521,0x19930522):continue
        infos+=1;num,um,tries,tm=struct.unpack_from('<IIII',pe,off+4);metadata.update((off+BASE,um,tm));unwinds.update(at(um+8*i+4) for i in range(num))
        for i in range(tries):
            numc,cm=struct.unpack_from('<II',pe,tm-BASE+20*i+12);metadata.add(cm);catches.update(at(cm+16*k+12) for k in range(numc))
    unwinds.discard(0);metadata.discard(0)
    roles.update(handler=safe|unwinds|catches|scope_entries, installer=set(installs), handler_metadata=metadata)
    ok((infos,len(scopes),len(scope_entries),len(unwinds),len(catches),len(roles['handler']))==(6869,9,16,14773,1457,23116),'handler coverage')
    tls=u(pe,opt+96+9*8);ok(at(u(pe,tls+12))==0 and struct.unpack_from('<III',pe,0x8a68d4-BASE)==(0,0x694ec8,0x6958aa),'initializer and TLS')
    roles['activation'].update((0x694faa,0x694ec8,0x6958aa,0x4012b0,0x695734,0x694da1))
    roles['constructor'].update(at(a) for a in range(0x8a4a48,0x8a68d0,4) if at(a));ok(len(roles['constructor'])==1301,'constructor roots')
    return {'SEH':len(safe),'FuncInfo':infos,'unwind':len(unwinds),'catch':len(catches),'scopes':len(scopes),'scope_targets':len(scope_entries),'TLS_callbacks':0}

def anchors(root,name,roles):
    q=root/'runs'/name; _,cat_hash,idx_hash,_=PINS[name];idx=json.loads(pin(q/'INDEX.json',idx_hash));cat=json.loads(pin(q/'generated/generated.json',cat_hash))
    def checked(key):return json.loads(pin(q/key,idx['integrity'][key]))
    roles['native_review'].update(n(x['entry']) for x in checked('checks/startup.json')['native_review'])
    roles['not_services'].update(map(n,checked('checks/service-bindings.json')['not_services']))
    pattern=re.compile(rb'(?<!\w)0[xX]([A-Fa-f0-9]+)');scan=lambda key,data:roles[key].update(n(m[1]) for m in pattern.finditer(data))
    for name,h in idx['source_snapshot'].items():
        if name.startswith(('tools/lift/whole/','tools/lift/integer/')) and name.endswith(('.py','.hpp','.cpp')):scan('runtime_anchor',pin(q/'source'/name,h))
    for name,h in cat['inputs']['compiler'].items():
        if name.startswith('runs/sho-') and name.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/verified-owners.json','/sites.tsv','/operands.tsv')):
            data=pin(root/name,h);scan('prior_grant',data)
            if name.endswith('/proposed.tsv') and ('methods-' in name or 'player-method-' in name):roles['prior_all_method'].update(n(r['entry']) for r in tab(data))
    key='runs/sho-script-owners-913311e/checks/preflight.json';old=json.loads(pin(root/key,cat['inputs']['compiler'][key]));roles['prior_script'].update(map(n,old['records']))
    for group in old['summary']['clear_destination_closures'].values():roles['prior_script'].update(map(n,group['owners']))
    ok(len(roles['prior_script'])==42,'old script roots');roles['descriptor_gap'].update((0x6564c0,0x6564d1));roles['metadata_helper'].update((0x65a6a0,0x6f94a0,0x6e9610,0x694c8c))
    mem=pin(root/'runs/sho-wave1-913311e/output/EngineTypes/members.tsv','c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397');roles['member_creator_reference'].update(n(x['method_creator_call_va']) for x in tab(mem) if x['method_creator_call_va'])
    pol=(root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n');ok(sha(pol)==POL,'checkpoint pin');denied={}
    for row in tab(pol):
        if row['image']!='sho':continue
        if row['primary_va']!='-':roles['checkpoint'].add(n(row['primary_va']))
        roles['checkpoint_evidence'].update(n(v) for v in row['additional_evidence_vas'].split() if v!='-')
        if row['if_presented'] in ('unsupported','gated'):denied[n(row['primary_va'])]='offline:'+row['id']
    ok(len(denied)==39,'checkpoint coverage'); roles['denied'].update(denied);return denied

class Graph:
    """Dense indices, implicit next-site predecessor, explicit nonlocal reverse lists."""
    def __init__(self,capacity=0x4b0000):
        self.ix=array('I',[0])*capacity; self.va=array('I',[0]);self.own=array('I',[0]);self.nxt=array('I',[0]);self.dst=array('I',[0]);self.kind=bytearray([STOP]);self.sz=bytearray([0]);self.arms={};self.cut={};self.effects={}
    def at(self,a):return self.ix[a-BASE] if BASE<=a<BASE+len(self.ix) else 0
    def add(self,pc,own,size,k,t):
        i=len(self.va);self.ix[pc-BASE]=i;self.va.append(pc);self.own.append(own);self.sz.append(size);self.kind.append(k if own else STOP);self.nxt.append(0);self.dst.append(t);return i
    def finish(self,sw):
        self.back=defaultdict(list)
        for i in range(1,len(self.va)):
            k=self.kind[i];a=self.va[i];o=self.own[i];t=self.dst[i];self.dst[i]=0
            if k in (STOP,RET):continue
            if k in (FLOW,COND,INIT,CALL) and i+1<len(self.va) and a+self.sz[i]==self.va[i+1] and o==self.own[i+1]:self.nxt[i]=i+1
            if k in (CALL,INIT,JMP,COND):
                dest=0x694ec8 if k==INIT else t;j=self.at(dest)
                if k in (CALL,INIT):ok(j and self.nxt[i] and self.own[j]==dest,'exact call and own resume')
                if j and self.own[j] and (self.own[j]==o or self.own[j]==dest):self.dst[i]=j;self.back[j].append(i)
            elif k==SWITCH:
                vec=tuple(self.at(x) for x in sw[a]);ok(all(v and self.own[v]==o for v in vec),'switch labels');self.arms[i]=vec
                for j in vec:self.back[j].append(i)
    def returns(self,first=False):
        yes=bytearray(len(self.va));todo=deque()
        for i,k in enumerate(self.kind):
            if k==RET and not (first and i in self.effects):yes[i]=1;todo.append(i)
        while todo:
            j=todo.popleft(); explicit=self.back.get(j,())
            for preds in (((j-1,) if self.nxt[j-1]==j else ()),explicit):
                for i in preds:
                    if yes[i] or (first and i in self.effects):continue
                    if self.kind[i] in (CALL,INIT) and not(yes[self.nxt[i]] and yes[self.dst[i]]):continue
                    yes[i]=1;todo.append(i)
        return yes
    def walk(self,roots,yes,loose=False,first=False):
        seen=set();todo=[self.at(a) for a in roots];second=self.at(0x6958aa)
        while todo:
            i=todo.pop()
            if not i or i in seen:continue
            seen.add(i)
            if first and i in self.effects:continue
            k=self.kind[i];d=self.dst[i];t=self.nxt[i]
            if k in (CALL,INIT):
                todo.append(d)
                if loose or yes[d]:
                    todo.append(t)
                    if k==INIT:todo.append(second)
            elif k==SWITCH:todo.extend(self.arms[i])
            else:
                if t:todo.append(t)
                if d:todo.append(d)
        return seen

def load(root,name,roles,pe,zones,pre_reasons,witness_keys):
    p=root/'runs'/name; gen=p/'generated';S,C,I,O=PINS[name];idx=json.loads(pin(p/'INDEX.json',I));cat=json.loads(pin(gen/'generated.json',C));fp=cat['files'];ok(idx['integrity']['generated/generated.json']==C and fp['sites.tsv']==S and cat['inputs']['functions']==O,'baseline chain')
    def get(k):return pin(gen/k,fp[k])
    owners={n(x['entry_va']):x['thunk']=='1' for x in tab(pin(p/'export/functions.tsv',O))};roles['entry'].update(owners);roles['thunk'].update(k for k,v in owners.items() if v)
    w40_rows=tab(pin(root/'runs'/W40/'proposed.tsv','f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589'));roles['prior_dormant_method'].update(n(r['entry']) for r in w40_rows)
    if name==W41:roles['prior_dormant_method'].add(0x43d430)
    ok(all(v in owners and not owners[v] for v in roles['prior_dormant_method']),'prior dormant entry')
    edges,frames=program(get('program.cpp')); eh=exception_roles(pe,edges,frames,roles);denied=anchors(root,name,roles);sw={};sv={n(x['va']):x['service'] for x in tab(get('services.tsv'))};roles['creator'].update(k for k,v in sv.items() if v in ('mutex_create','semaphore_create'));roles['allocation'].update(k for k,v in sv.items() if v in ('c_allocate','allocate_new','allocate_array','aligned_allocate'))
    for row in tab(get('switches.tsv')):
        a,t=n(row['pc']),n(row['table']);vec=tuple(map(n,row['targets'].split(',')));ok(vec==struct.unpack_from('<5I',pe,t-BASE),'PE switch arm vector');sw[a]=vec;roles['switch_record'].update((*vec,*(n(row[k]) for k in ('pc','owner','cmp','ja','default','table'))))
    roles['historical_method_witness']=roles['prior_all_method'];roles['prior_all_method']=set(owners)&roles['historical_method_witness']
    excluded_witness=roles['runtime_anchor']|roles['prior_grant']|roles['checkpoint']|roles['denied']|roles['handler']|roles['installer']|roles['frame']|roles['not_services']
    g=Graph();kinds=Counter(); h=hashlib.sha256();oldtargets=Counter();expected=idx['program']['kinds'];matches=defaultdict(dict);prev=last=oprev=push=0;imports=defaultdict(set);callseen=0
    def incoming(a,role,pc):
        for e in zones.get(a,()):pre_reasons[e].add(f'{role}:{pc:#x}->{a:#x}')
    with (gen/'sites.tsv').open('rb') as file:
        line=file.readline();ok(line==HDR,'site schema');h.update(line)
        for line in file:
            h.update(line);v,length,oc,os,m,k,target,r=line.rstrip(b'\n').split(b'\t');pc=n(v);size=int(length);end=pc+size;own=n(os) if os else 0;t=n(target) if target else 0;kind=JMP if k==b'branch' and m==b'JMP' else K[k];kinds[k.decode()]+=1;i=g.add(pc,own,size,kind,t)
            if last and last>pc:raise ValueError('site overlap')
            if t in zones:incoming(t,'old-table-target',pc)
            if end in zones and (kind not in (STOP,JMP,RET,SWITCH) or m==b'CALL'):incoming(end,'old-next-or-own-resume',pc)
            if pc in zones or end-1 in zones:incoming(pc,'old-start-overlap',pc);incoming(end-1,'old-tail-overlap',pc)
            if m==b'CALL' and size==5 and pe[pc-BASE]==0xe8:
                field=end+struct.unpack_from('<i',pe,pc-BASE+1)[0]
                if field in zones:incoming(field,'old-direct-field',pc)
            if pc in denied:ok(kind==STOP and r.decode()==denied[pc],'denied cut');roles['denied_target'].update((t,) if t else ())
            if k in (b'service',b'data',b'bind',b'invoke',b'initializer',b'switch'):g.effects[i]=k.decode();roles[k.decode()].add(pc)
            if kind==STOP:
                why=r.decode();g.cut[i]=why
                if m==b'CALL' and t:roles['any_stopped_call_destination'].add(t)
                if own and why.startswith('import-noreturn:') and t:roles['no_return_target'].add(t)
                if why.startswith(('import:','import-value:','import-noreturn:')):
                    imports[own].add(why);sym=why.split('!')[-1]
                    if sym in ('CreateMutexA','CreateSemaphoreA','_beginthreadex','CreateThread'):roles['denied_creator'].add(pc)
            if kind in (CALL,INIT):
                ok(edges.get(pc)==(t,end),'old triple '+v.decode());oldtargets[t]+=1;roles['resume'].add(end);callseen+=1
            if last!=pc or oprev!=own:push=0
            if m==b'PUSH':push=pc if size==5 and pe[pc-BASE]==0x68 else 0
            if kind==CALL and t==0x694c8c:
                ok(push,'exit record');roles['exit'].add(u(pe,push+1-BASE));roles['registration'].update((pc,push));roles['registration_owner'].add(own)
            if kind==CALL and t==0x65a6a0:roles['method_creator'].add(pc);roles['method_creator_owner'].add(own)
            if m not in (b'PUSH',b'MOV',b'MOVSS'):push=0
            if m==b'RDTSC':roles['timestamp'].add(pc)
            raw=pe[pc-BASE:end-BASE];numops=int(oc);key=(m,raw,numops)
            if key in witness_keys and own and pc not in excluded_witness and k in (b'stop',b'native',b'branch',b'ret'):
                tag=(k.decode(),r.decode());bucket=matches[key];bucket.setdefault(tag,pc)
            pkey=parameter_key(m,raw,numops)
            if pkey in witness_keys and own and pc not in excluded_witness and k==b'native':
                bucket=matches[pkey]
                if len(bucket)<4:bucket.setdefault(('native-imm32',raw[-4:].hex()),pc)
            bkey=branch_key(m,raw,numops)
            if bkey in witness_keys and own and pc not in excluded_witness and k==b'branch' and t:
                bucket=matches[bkey];tag=('branch-field',raw.hex())
                if len(bucket)<2:bucket.setdefault(tag,pc)
            prev,last,oprev=pc,end,own
    ok(h.hexdigest()==S and kinds==expected and len(edges)==callseen,'site seals');ok(roles['service']==sv.keys() and len(sv)==1969 and len(roles['bind'])==3 and len(roles['invoke'])==5 and len(roles['data'])==5 and len(sw)==2,'unchanged service scope')
    roles['only_stopped_call_destination']=roles['any_stopped_call_destination']-oldtargets.keys()
    for a,vec in sw.items():
        for t in vec:incoming(t,'old-switch-arm',a)
    for role in ('installer','creator','handler'):
        roles[role+'_owner'].update(g.own[g.at(a)] for a in roles[role] if g.at(a) and g.own[g.at(a)])
    g.finish(sw);ok(g.cut[g.at(0x694da1)]=='offline:crt.constructor_dispatch','constructor dispatcher');yes=g.returns();ok(not yes[g.at(0x694ec8)] and yes[g.at(0x6958aa)],'initializer first-cut')
    edge_census={}
    for role in ('handler','handler_owner','installer','installer_owner','frame','metadata_helper','denied','denied_target','constructor','registration_owner','method_creator_owner','service','bind','invoke'):
        vals=roles[role];edge_census[role]={}
        for key,sites0 in [('source',[a for a in edges if a in vals]),('target',[a for a,(t,r) in edges.items() if t in vals]),('own_resume',[a for a,(t,r) in edges.items() if r in vals])]:
            edge_census[role][key]=(len(sites0),sig(sites0),[hex(x) for x in sites0[:3]])
    h_edges=[{'site':hex(a),'owner':hex(g.own[g.at(a)]),'target':hex(t),'own_resume':hex(r),'frame_action':frames[a][0].decode() if a in frames else None} for a,(t,r) in sorted(edges.items()) if t in roles['handler']]
    return g,yes,owners,oldtargets,sv,imports,matches,dict(handler_census=eh,old_edge_role_contacts=edge_census,old_handler_calls=h_edges,excluded_support_witness_addresses=len(excluded_witness),edges=len(edges),frames=len(frames),switches=len(sw),kinds=dict(kinds),returnable=sum(yes),pins=dict(sites=S,catalog=C,index=I,owners=O))
