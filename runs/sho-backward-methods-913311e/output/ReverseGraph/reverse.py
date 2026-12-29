"""Negative structural screen for registered back-tails. Input tables and bytes only."""
import argparse
from array import array
from collections import defaultdict, Counter, deque
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct
import sys

S = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
C = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
I = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWN = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
POL = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W22 = 'runs/sho-script-owners-913311e'
SCRIPTS = {
 'PropertyRoots/anchors':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
 'PropertyRoots/maps':'26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba',
 'PropertyRoots/refusals':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
 'ProtocolRoots/anchors':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
 'ProtocolRoots/refusals':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
 'ProtocolRoots/tables':'03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943'}
FOCUS = {0x41fe40:0x41fd70, 0x43d430:0x43d3b0, 0x44ff10:0x44fe20,
         0x652000:0x651fb0, 0x6521a0:0x652150, 0x815110:0x8150c0}
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
BASE = 0x400000
STOP, FLOW, RET, CALL, JMP, COND, SWITCH, INIT = range(8)
KINDS = {b'stop':STOP,b'native':FLOW,b'service':FLOW,b'bind':FLOW,b'invoke':FLOW,
         b'data':FLOW,b'ret':RET,b'call':CALL,b'branch':COND,b'switch':SWITCH,b'initializer':INIT}


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def digest(data):
    return sha256(data).hexdigest()


def pinned(path, sig):
    raw = path.read_bytes()
    need(digest(raw) == sig, 'pin '+str(path))
    return raw


def tab(data):
    return csv.DictReader(io.StringIO(data.decode('utf8')), delimiter='\t')


def num(v):
    return int(v, 16)


def hx(values):
    return list(map(hex, sorted(values)))


def word(data, pos):
    return struct.unpack_from('<I', data, pos)[0]


def approved(raw, options):
    rows = raw.splitlines(keepends=True)
    need(rows and rows[0] == HEADER, 'approval header')
    keys = {row:key for key,row in options.items()}
    out = []
    for row in rows[1:]:
        need(row in keys and (not out or keys[row] > out[-1]), 'held, altered, repeated or unsorted approval')
        out.append(keys[row])
    return out


def anchors(root, base, idx, cat, roles, pe):
    def check(name):
        rel = 'checks/'+name+'.json'
        return json.loads(pinned(base.parent/rel, idx['integrity'][rel]))
    def scan(role, data):
        roles[role].update(num(m[1]) for m in re.finditer(rb'(?<!\w)0[xX]([a-fA-F0-9]+)', data))
    for name, sig in idx['source_snapshot'].items():
        if name.startswith(('tools/lift/whole/', 'tools/lift/integer/')) and name.endswith(('.py','.hpp','.cpp')):
            scan('runtime-anchor', pinned(base.parent/'source'/name, sig))
    compiler = cat['inputs']['compiler']
    for name, sig in compiler.items():
        if name.startswith('runs/sho-') and name.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/verified-owners.json')):
            scan('previous-authority', pinned(root/name, sig))
    for name, sig in SCRIPTS.items():
        scan('script-witness', pinned(root/W22/'output'/(name+'.tsv'), sig))
    rel = W22+'/checks/preflight.json'
    old = json.loads(pinned(root/rel, compiler[rel]))
    roles['script'].update(map(num,old['records']))
    for closure in old['summary']['clear_destination_closures'].values():
        roles['script'].update(map(num, closure['owners']))
    roles['native-review'].update(num(r['entry']) for r in check('startup')['native_review'])
    roles['not-service'].update(map(num,check('service-bindings')['not_services']))
    policy = {}
    data = (root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n')
    need(digest(data)==POL, 'policy')
    for r in tab(data):
        if r['image']!='sho': continue
        if r['primary_va']!='-': roles['checkpoint'].add(num(r['primary_va']))
        ev = {num(v) for v in r['additional_evidence_vas'].split() if v!='-'}
        roles['all-evidence'].update(ev)
        if r['if_presented'] in ('unsupported','gated'):
            policy[num(r['primary_va'])] = 'offline:'+r['id']
            roles['checkpoint-evidence'].update(ev)
    ctors = list(tab(pinned(base.parent/'checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e')))
    cells = [(va,word(pe,va-BASE)) for va in range(0x8a4a48,0x8a68d0,4) if word(pe,va-BASE)]
    need(cells == [(num(r['slot_va']),num(r['root'])) for r in ctors] and len(cells)==1301, 'constructor table')
    roles['constructor'].update(v for _,v in cells)
    ctor = check('constructors')
    need(ctor['sites_sha256']==S and not ctor['authorized'] and ctor['first_blocked_slot']['site']=='0x694bff','constructor gate')
    need(len(policy)==39 and len(roles['native-review'])==9 and len(roles['script'])==42, 'role census')
    return policy, {num(r['root']):r for r in ctors}


def handlers(pe, roles, edges):
    opt = word(pe,60)+24
    need(word(pe,opt+28)==BASE and BASE+word(pe,opt+16)==0x694faa, 'entry')
    tls = word(pe,opt+96+9*8)
    need(word(pe,word(pe,tls+12)-BASE)==0 and struct.unpack_from('<3I',pe,0x8a68d4-BASE)==(0,0x694ec8,0x6958aa), 'TLS or initializer')
    roles['activation'].update((0x694faa,0x694ec8,0x6958aa,0x4012b0,0x695734,0x694da1))
    cfg = word(pe,opt+96+10*8)
    table,n = struct.unpack_from('<II',pe,cfg+64)
    safe = {BASE+v for v in struct.unpack_from('<%dI'%n,pe,table-BASE)}
    regions = []
    for ix in range(struct.unpack_from('<H',pe,opt-18)[0]):
        name,vs,rva,size,off = struct.unpack_from('<8sIIII',pe,opt+224+40*ix)
        regions.append((name.rstrip(b'\0').decode(),off,off+min(size,vs),rva+BASE))
    (_,text,end,va),(_,rd,re_,rva) = regions[:2]
    need(va-text==rva-rd==BASE,'section mismatch')
    installs = {BASE+m.start():word(pe,m.start()+1) for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0',re.S).finditer(pe,text,end)}
    need(set(installs.values())==safe and len(installs)==len(safe)==6870 and table==0x993040,'SafeSEH vs FS')
    roles['installer'].update(installs)
    scopes = {word(pe,m.start()+3) for m in re.compile(rb'\x6a\xfe\x68....\x68....\x64\xa1\0\0\0\0',re.S).finditer(pe,text,end)}
    for pc,(target,resume,extra) in edges.items():
        if not extra: continue
        action,_,limit,pair = extra.split(',')
        roles['typed-frame'].update((pc,target,resume,num(limit),num(pair)))
        if action=='FrameAction::open':
            need(pe[pc-BASE-5]==0x68,'scope reference')
            scopes.add(word(pe,pc-BASE-4))
    targets = set()
    for scope in scopes:
        j = 0
        while True:
            level,filter_,body = struct.unpack_from('<III',pe,scope-BASE+16+12*j)
            if not ((level==0xfffffffe or level<j) and va<=body<BASE+end and (not filter_ or va<=filter_<BASE+end)): break
            targets.add(body)
            if filter_: targets.add(filter_)
            j += 1
        need(j,'empty scope')
    catches,unwind = set(),set()
    records = 0
    for pos in range(rd,re_-3,4):
        if not 0x19930520 <= word(pe,pos) <= 0x19930522: continue
        records += 1
        count,um,tries,blocks = struct.unpack_from('<4I',pe,pos+4)
        unwind.update(word(pe,um-BASE+8*j+4) for j in range(count))
        for j in range(tries):
            cnt,loc = struct.unpack_from('<2I',pe,blocks-BASE+20*j+12)
            catches.update(word(pe,loc-BASE+16*k+12) for k in range(cnt))
    roles['handler'].update(safe | targets | catches | (unwind-{0}))
    need((records,len(scopes),len(targets),len(roles['handler']))==(6869,9,16,23116),'EH coverage')
    return regions,dict(scope_targets=hx(targets),scopes=hx(scopes),catch_count=len(catches),unwind_count=len(unwind-{0}),func_info=records,safe=len(safe))


def edges_from(data):
    count,rest = data.split(b'std::array<CallEdge,')[1].split(b'> edges{{\n')
    result = {}
    for line in rest.split(b'}};\n')[0].decode('ascii').splitlines():
        a,t,n,*extra = line[1:-2].split(',')
        result[num(a)] = (num(t),num(n),','.join(extra))
    need(len(result)==int(count) and list(result)==sorted(result),'edge order')
    return result


def switches(data, pe, roles):
    tables = {}
    for r in tab(data):
        pc,own,cmp_,ja,default,table = [num(r[k]) for k in ('pc','owner','cmp','ja','default','table')]
        vec = tuple(map(num,r['targets'].split(',')))
        need(vec==struct.unpack_from('<5I',pe,table-BASE),'case order')
        roles['switch-cut'].update((pc,own,cmp_,ja,default,table,*vec))
        tables[pc] = (own,cmp_,ja,default,vec)
    need(len(tables)==2,'switch count')
    return tables


class Graph:
    """Dense row indices. A zero index is a dead edge, never a start."""
    def __init__(self, raw, pe, edges, tables, policy, roles):
        self.index = array('I',[0])*0x4b0000
        self.address = array('I',[0]); self.owner = array('I',[0]); self.size = bytearray([0])
        self.k = bytearray([0]); self.target = array('I',[0]); self.next = array('I',[0])
        self.rev = defaultdict(list); self.special = {}; self.stop = {}; self.arms = {}
        self.exterior = defaultdict(list); self.rows = defaultdict(dict); self.owner_edges = defaultdict(dict)
        self.contacts = defaultdict(dict); self.roles = roles
        self.zone = {p:a for a,d in FOCUS.items() for p in range(d,a+9)}
        self.creators = {}; self.registrations = {}
        stream = io.BytesIO(raw); stream.readline()
        last = prev = old = calls = 0; push = None
        tally = Counter()
        for j,line in enumerate(stream,1):
            v,n,ops,o,m,k,t,why = line[:-1].split(b'\t')
            a = int(v,16); length=int(n); owner=int(o,16) if o else 0; dst=int(t,16) if t else 0
            end = a+length; typ = JMP if k==b'branch' and m==b'JMP' else KINDS[k]
            self.index[a-BASE]=j; self.address.append(a); self.size.append(length); self.owner.append(owner)
            self.k.append(typ if owner else STOP); self.target.append(dst); self.next.append(0)
            tally[k]+=1
            if owner!=old or last!=a: push=None
            if m==b'PUSH': push=(a,word(pe,a+1-BASE)) if length==5 and pe[a-BASE]==0x68 else None
            if typ==CALL and dst==0x694c8c:
                need(push,'exit literal'); self.registrations[a]=push
                roles['exit'].add(push[1]); roles['registration'].update((a,push[0]))
            if m not in (b'PUSH',b'MOV',b'MOVSS'): push=None
            if typ==CALL and dst==0x65a6a0: self.creators[a]=owner
            if typ in (CALL,INIT):
                need(owner and edges[a][:2]==(dst,end),'triple '+v.decode()); calls+=1
                roles['resume'].add(end)
            if typ==STOP:
                self.stop[j]=why.decode()
                if why.startswith((b'import:',b'import-value:')):
                    symbol=why.split(b'!')[-1]
                    if symbol in (b'CreateMutexA',b'CreateSemaphoreA'): roles['refused-creator'].add(a)
                    if symbol in (b'_beginthreadex',b'CreateThread'): roles['refused-thread-creator'].add(a)
                if owner and (m==b'CALL' or m.startswith(b'J')):
                    self.contacts[owner].setdefault('stopped-transfer',[hex(a),why.decode()])
            if k not in (b'stop',b'native',b'branch',b'ret',b'call'):
                self.special[j]=k.decode(); roles[k.decode()].add(a)
                if owner: self.contacts[owner].setdefault(k.decode(),[hex(a)])
            if m==b'RDTSC': roles['timestamp'].add(a)
            if a in policy:
                need(typ==STOP and why.decode()==policy[a],'checkpoint cut')
                roles['denied'].add(a)
                if dst: roles['denied-target'].add(dst)
            focus = self.zone.get(a)
            if focus:
                need(not owner and self.zone.get(end-1)==focus,'baseline ownership or offcut')
                self.rows[focus][a]=line
                if last==a and self.zone.get(prev)!=focus and self.k[j-1] not in (JMP,RET,STOP):
                    self.exterior[focus].append((hex(prev),'fallthrough',hex(a)))
            elif end-1 in self.zone: raise ValueError('row spans focus boundary')
            for ref,kind in ((dst,'target'),(end if m==b'CALL' else 0,'resume')):
                if ref in self.zone and self.zone[ref]!=focus:
                    self.exterior[self.zone[ref]].append((hex(a),kind,hex(ref)))
            last=end; prev=a; old=owner
        need((j,calls,len(self.registrations),len(roles['denied-target']))==(1422697,61385,1084,26) and roles['denied']==policy.keys(),'site counts')
        self.counts={k.decode():v for k,v in tally.items()}
        self.connect(tables)
        for kind in ('handler','installer','typed-frame','denied','checkpoint-evidence','denied-target'):
            for pc in sorted(roles[kind]):
                ix=self.at(pc)
                if ix and self.owner[ix]: self.contacts[self.owner[ix]].setdefault(kind,[hex(pc)])
        self.contacts[0x694c8c]['registration']=['0x694c8c']
        roles['installer-owner'].update(self.owner[self.at(pc)] for pc in roles['installer'] if self.owner[self.at(pc)])
        need(len(roles['installer-owner'])==6866,'installer owners')

    def at(self, pc):
        return self.index[pc-BASE] if BASE<=pc<BASE+len(self.index) else 0

    def connect(self, tables):
        for i in range(1,len(self.k)):
            pc=self.address[i]; o=self.owner[i]; kind=self.k[i]; dst=self.target[i]
            self.target[i]=0
            if kind in (STOP,RET): continue
            if kind in (FLOW,CALL,INIT,COND) and i+1<len(self.k) and self.address[i+1]==pc+self.size[i] and self.owner[i+1]==o:
                self.next[i]=i+1
            if kind==SWITCH:
                own,cmp_,ja,default,vec=tables[pc]
                self.arms[i]=tuple(self.at(t) for t in vec)
                need(own==o and all(self.owner[t]==o for t in self.arms[i]) and self.next[self.at(cmp_)]==self.at(ja) and self.next[self.at(ja)]==i and self.target[self.at(ja)]==self.at(default),'switch geometry')
                for t in self.arms[i]: self.rev[t].append(i)
            if kind not in (CALL,INIT,JMP,COND): continue
            if kind in (CALL,INIT):
                need(self.next[i] and self.owner[self.at(dst)]==dst,'call continuation')
            d=self.at(0x694ec8 if kind==INIT else dst)
            if d and (self.owner[d]==o or (kind in (CALL,INIT,JMP) and self.owner[d]==self.address[d])):
                self.target[i]=d; self.rev[d].append(i)
            if self.owner[self.at(dst)] and self.owner[self.at(dst)]!=o:
                self.owner_edges[o].setdefault(self.owner[self.at(dst)],(pc,dst))

    def returns(self, clean=False):
        ready=bytearray(len(self.k)); queue=deque()
        for i,kind in enumerate(self.k):
            if kind==RET: ready[i]=1; queue.append(i)
        while queue:
            d=queue.popleft()
            for i in (*self.rev.get(d,()),d-1):
                if not i or ready[i] or (clean and i in self.special): continue
                kind=self.k[i]; n=ready[self.next[i]]; t=ready[self.target[i]]
                if kind==SWITCH: yes=any(ready[v] for v in self.arms[i])
                elif kind in (CALL,INIT): yes=n and t
                else: yes=n or t
                if yes: ready[i]=1; queue.append(i)
        return ready

    def walk(self, roots, ready, loose, local=False, clean=False):
        seen=set(); todo=[self.at(pc) for pc in roots]
        while todo:
            i=todo.pop()
            if not i or i in seen: continue
            seen.add(i); k=self.k[i]; t=self.target[i]; nxt=self.next[i]
            if clean and i in self.special: continue
            if k in (CALL,INIT):
                if not local: todo.append(t)
                if loose or ready[t]:
                    if k==INIT and not local: todo.append(self.at(0x6958aa))
                    todo.append(nxt)
            elif k==SWITCH: todo.extend(self.arms[i])
            else: todo.extend((t,nxt))
        return seen

    def cut(self, roots, ready, loose, local=False, clean=False):
        seen=self.walk(roots,ready,loose,local,clean)
        boundaries={}
        for i in sorted(seen):
            if i in self.stop: why=self.stop[i]
            elif self.k[i]==RET: why='RET'
            elif i in self.special: why=self.special[i]
            elif self.k[i]==CALL and not ready[self.target[i]]: why='call:no-return-proof'
            else: continue
            boundaries[hex(self.address[i])]=why
        return dict(labels=len(seen),keys_sha256=digest(b''.join(struct.pack('<I',self.address[i]) for i in sorted(seen))),boundaries=boundaries)

    def switch_cuts(self, tables, ready):
        out={}
        for pc,(o,cmp_,ja,default,vec) in tables.items():
            cut=self.walk([ja],ready,False)
            need(len(cut)==26 and all(self.owner[i]==o for i in cut) and {self.address[i] for i in cut if self.k[i]==STOP}=={default} and self.stop[self.at(default)]=='indirect-or-local-branch','switch island')
            out[hex(pc)]=hx(self.address[i] for i in cut)
        return out

    def routes(self, root):
        parent={root:None}; todo=deque([root]); results={}; all_roles=Counter()
        while todo:
            o=todo.popleft()
            for kind,detail in self.contacts.get(o,{}).items():
                all_roles[kind]+=1
                if kind in results: continue
                path=[]; key=o
                while parent[key]:
                    prev,pc,t=parent[key]; path.append((hex(prev),hex(pc),hex(t))); key=prev
                results[kind]=dict(path=path[::-1],owner=hex(o),evidence=detail)
            for d,(pc,target) in self.owner_edges.get(o,{}).items():
                if d not in parent: parent[d]=(o,pc,target); todo.append(d)
        return dict(owners=len(parent),owner_sha256=digest(b''.join(struct.pack('<I',v) for v in sorted(parent))),by_role=all_roles,shortest=results)


def inputs(args):
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha)==(S,C,I),'unrecognized W38 pins')
    root=args.root; base=args.baseline
    idx=json.loads(pinned(base.parent/'INDEX.json',I)); cat=json.loads(pinned(base/'generated.json',C))
    pins=cat['files']
    need(idx['integrity']['generated/generated.json']==C and pins['sites.tsv']==S and cat['inputs']['functions']==OWN,'W38 chain')
    pe=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    export=pinned(root/W22/'export/functions.tsv',OWN)
    roles=defaultdict(set)
    for r in tab(export):
        pc=num(r['entry_va']); roles['entry'].add(pc)
        if r['thunk']=='1': roles['thunk'].add(pc)
    policy,ctors=anchors(root,base,idx,cat,roles,pe)
    def read(name): return pinned(base/name,pins[name])
    edges=edges_from(read('program.cpp'))
    need(sum(bool(e[2]) for e in edges.values())==16,'frames')
    regions,eh=handlers(pe,roles,edges)
    tables=switches(read('switches.tsv'),pe,roles)
    sites=read('sites.tsv'); g=Graph(sites,pe,edges,tables,policy,roles)
    g.services={num(r['va']):r['service'] for r in tab(read('services.tsv'))}
    need(g.services.keys()==roles['service'],'service agreement')
    roles['creator'].update(pc for pc,name in g.services.items() if name in ('mutex_create','semaphore_create'))
    roles['allocation'].update(pc for pc,name in g.services.items() if name in ('c_allocate','allocate_new','allocate_array','aligned_allocate'))
    roles['creator-owner'].update(g.owner[g.at(pc)] for pc in roles['creator'])
    roles['registration-owner'].update(g.owner[g.at(pc)] for pc in g.registrations)
    roles['method-creator-call'].update(g.creators)
    roles['method-creator-owner'].update(g.creators.values())
    roles['method-creator-helper'].add(0x65a6a0)
    roles['member-method-creator-helper'].add(0x6f94a0)
    roles['descriptor-helper'].add(0x6e9610)
    members=pinned(root/'runs/sho-wave1-913311e/output/EngineTypes/members.tsv','c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397')
    for row in tab(members):
        if row['method_creator_call_va']:
            pc=num(row['method_creator_call_va'])
            need(pe[pc-BASE]==0xe8 and pc+5+struct.unpack_from('<i',pe,pc+1-BASE)[0]==0x6f94a0,'member call field')
            roles['member-method-creator-reference'].add(pc)
    need(len(roles['creator'])==21 and not g.at(0x6564c0) and not g.at(0x6564d1),'creator roles')
    for kind in ('creator','allocation','refused-creator','refused-thread-creator','method-creator-owner','method-creator-helper','descriptor-helper','member-method-creator-helper','registration'):
        for pc in sorted(roles[kind]):
            o=g.owner[g.at(pc)]
            if o: g.contacts[o].setdefault(kind,[hex(pc)])
    ready=g.returns()
    g.clean=g.returns(clean=True)
    need(sum(ready)==796243 and not ready[g.at(0x694ec8)] and ready[g.at(0x6958aa)],'matched return closure '+str(sum(ready)))
    need(g.stop[g.at(0x694da1)]=='offline:crt.constructor_dispatch','constructor hold')
    summary=dict(baseline=S,catalog=C,index=I,kinds=g.counts,roles={k:len(v) for k,v in roles.items()},handlers=eh,
                 switches=g.switch_cuts(tables,ready),returns=sum(ready),edges=len(edges),creators=len(g.creators))
    return g,ready,summary,ctors,pe,regions,export,sites,edges,pins


def parser():
    p=argparse.ArgumentParser(allow_abbrev=False)
    p.add_argument('--root',required=True,type=Path)
    p.add_argument('--baseline',required=True,type=Path)
    for arg in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):
        p.add_argument('--'+arg,required=True)
    p.add_argument('--approved',required=True,type=Path)
    p.add_argument('--post',type=Path); p.add_argument('--owners',type=Path); p.add_argument('--owners-sha')
    return p


def literals(pe,regions,g):
    # Every file offset, including section tails. A raw equality is not a pointer.
    words=defaultdict(list)
    for p in range(len(pe)-3):
        a=word(pe,p); focus=g.zone.get(a)
        if not focus: continue
        sec,src='file',p
        for name,start,end,v in regions:
            if start<=p and p+4<=end:
                sec,src=name,v+p-start; break
        rec=dict(source=hex(src),section=sec,target=hex(a),listed=bool(g.at(a)))
        if 0x993040<=src<0x999b98 and src%4==0:
            need(a+BASE in g.roles['handler'],'unresolved handler RVAs')
            rec['plus_base_handler']=hex(a+BASE)
        words[focus].append(rec)
    return words


def raw_windows(pe,regions,g):
    # Byte-pattern census, including windows not starting on a signed row.
    _,lo,end,va=regions[0]; result=defaultdict(list)
    for m in re.compile(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f(?=[\x80-\x8f])').finditer(pe,lo,end):
        p=m.start(); op=pe[p]; pc=va+p-lo
        width=6 if op==15 else 5 if op in (232,233) else 2
        if p+width>end: continue
        field=struct.unpack_from('<b' if width==2 else '<i',pe,p+width-(1 if width==2 else 4))[0]
        dst=pc+width+field; focus=g.zone.get(dst)
        if not focus: continue
        i=g.at(pc)
        if i and g.size[i]==width and pc in g.rows[focus]:
            t=g.rows[focus][pc].split(b'\t')[6]
            if t and num(t)==dst: continue
        container=next((pc-z for z in range(1,15) if g.at(pc-z) and g.size[g.at(pc-z)]>z),None)
        need(not i and container is not None,'unclassified raw relative window '+hex(pc))
        result[focus].append(dict(pc=hex(pc),embedded_in=hex(container),bytes=pe[p:p+width].hex(),target=hex(dst),key=bool(g.at(dst))))
    return result


def bindings(root):
    raw=pinned(root/'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv','bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8')
    labels=pinned(root/'runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27')
    out={}
    for r in tab(raw):
        if r['module']=='BigWorld' and r['kind']=='method' and num(r['target_va']) in FOCUS:
            a=num(r['target_va']); need(a not in out and num(r['registrar_va'])==0x65a6a0,'W1 root')
            out[a]=(r['member'],num(r['registration_va']),num(r['crt_slot_va']))
    named=[(num(r['target']),r['name'],num(r['witness'])) for r in tab(labels) if r['source']=='exports' and r['scope']=='BigWorld' and r['role']=='method' and num(r['target']) in FOCUS]
    need(sorted(named)==sorted((a,name,reg) for a,(name,reg,slot) in out.items()) and out.keys()==FOCUS.keys(),'W39 identity')
    return out


def describe(rows):
    parts=[]; size=0
    for pc,line in rows.items():
        n=int(line.split(b'\t')[1]); size+=n
        if parts and parts[-1][1]==pc: parts[-1][1]+=n
        else: parts.append([pc,pc+n])
    return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in parts),size


def closure(entry,arcs):
    result=set(); todo=[entry]
    while todo:
        pc=todo.pop()
        if pc in result: continue
        need(pc in arcs,'offcut or unlisted successor '+hex(pc))
        result.add(pc); todo.extend(arcs[pc])
    return result


def method(g,ready,pe,a,identity,words,windows,ctors):
    name,reg,slot=identity; rows=g.rows[a]; dest=FOCUS[a]
    need(word(pe,slot-BASE)==reg and num(ctors[reg]['slot_va'])==slot and pe[reg-BASE]==0x68 and word(pe,reg-BASE+1)==a,'creator slot')
    need(g.creators[reg+20]==reg and g.registrations[reg+30][0]==reg+25,'creator contacts')
    need(not g.exterior[a],'incoming reference')
    need(rows[a].split(b'\t')[1:7]==[b'4',b'3',b'',b'MOV',b'native',b''] and num(rows[a+4].split(b'\t')[6])==dest,'registered wrapper')
    region=set(range(dest,a+9))
    contacts={k:hx(v&region) for k,v in g.roles.items() if v&region}
    need(not contacts,'protected role '+str(contacts))
    literals=[w for w in words if w['source']==hex(reg+1) and w['target']==hex(a) and w['section']=='.text']
    need(len(literals)==1,'literal registration')
    veto=[]
    if len(words)!=1: veto.append('unresolved-raw-word')
    edges={}; arc={}; returns=set(); indirect=[]; branch={}
    for pc,line in rows.items():
        v,n,ops,o,m,k,t,why=line[:-1].split(b'\t'); end=pc+int(n)
        if k==b'native': arc[pc]=[end]
        elif k==b'ret': arc[pc]=[]; returns.add(pc)
        elif k==b'branch':
            arc[pc]=[num(t)] if m==b'JMP' else [num(t),end]
            branch[hex(pc)]=list(map(hex,arc[pc]))
        else:
            need(m==b'CALL' and k==b'stop','unexpected role')
            arc[pc]=[end]
            if why==b'not-near-direct-call' and not t:
                indirect.append(pc); continue
            need(why==b'call-unowned-resume' and int(n)==5 and pe[pc-BASE]==0xe8,'call form')
            target=num(t)
            need(target==end+struct.unpack_from('<i',pe,pc-BASE+1)[0] and target==g.owner[g.at(target)] and target not in g.roles['thunk'],'callee identity')
            need(all(target not in g.roles[k] for k in ('handler','denied-target','denied','activation','constructor','typed-frame','installer','registration','exit','switch-cut','service','bind','invoke','data','initializer')),'direct privileged target')
            edges[pc]=(target,end,'')
    need(closure(a,arc)==rows.keys() and returns,'whole discontiguous body')
    if indirect: veto.append('indirect-denial')
    reports={}
    for mode,loose,cut in (('matched',False,False),('loose',True,False),('first_effect',False,True)):
        proof=g.clean if cut else ready
        adj={pc:([] if pc in indirect or (not loose and pc in edges and not proof[g.at(edges[pc][0])]) else succ) for pc,succ in arc.items()}
        live=closure(a,adj)
        roots={edges[pc][0] for pc in live if pc in edges}
        reached=g.walk(roots,proof,loose,clean=cut)
        external={g.address[i] for i in reached}
        roles={k:hx(v&external) for k,v in g.roles.items() if k not in ('entry','resume','runtime-anchor','previous-authority') and v&external}
        terminals={hex(g.address[i]):g.stop[i] if i in g.stop else g.services.get(g.address[i],g.special[i]) for i in reached if i in g.stop or (cut and i in g.special)}
        terminals.update({hex(pc):g.stop[g.at(pc)] for pc in indirect if pc in live})
        creator=g.walk([reg],proof,loose,clean=cut)
        need(all(g.address[i] not in g.zone for i in creator),'constructor reachability')
        reports[mode]=dict(labels=hx(live),calls=hx(live&edges.keys()),returns=hx(live&returns),external_count=len(external),external_roles=roles,
                           all_labels=sealed(external|live),terminals=terminals,resumes=hx(edges[pc][1] for pc in live&edges.keys() if adj[pc]),
                           local_cuts=hx(pc for pc in live if not adj[pc]),creator=g.cut([reg],proof,loose,local=True,clean=cut),
                           creator_labels=hx(g.address[i] for i in creator if g.owner[i]==reg),
                           creator_contacts=hx(g.roles['creator']&{g.address[i] for i in creator}))
        if mode=='matched':
            can_return=set(returns)
            while True:
                more={pc for pc,vs in adj.items() if any(n in can_return for n in vs)}-can_return
                if not more: break
                can_return.update(more)
            reports[mode]['returnable']=hx(can_return)
    spans,count=describe(rows)
    line=f'{a:#x}\t{name}\t{reg:#x}\t{slot:#x}\t{dest:#x}\t{spans}\n'.encode('ascii')
    calls={hex(pc):dict(owner=hex(a),target=hex(t),resume=hex(n),callee_may_return=bool(ready[g.at(t)])) for pc,(t,n,_) in edges.items()}
    rec=dict(row=line.decode().strip(),hold=veto,role_hits=contacts,words=words,raw_nonedge_windows=windows,exterior=g.exterior[a],instruction_count=len(rows),byte_count=count,
             branches=branch,creator=dict(registration=hex(reg),slot=hex(slot),literal=hex(reg+1),registrar_call=hex(reg+20),exit_call=hex(reg+30),teardown=hex(g.registrations[reg+30][1]),ctor_first_site=ctors[reg]['first_site']),
             calls=calls,indirect_stops=hx(indirect),returns=hx(returns),models=reports)
    return line,rec,edges


def sealed(keys):
    return dict(count=len(keys),sha256_le32=digest(b''.join(struct.pack('<I',v) for v in sorted(keys))))


def origins(g,ready):
    out={}
    for role in ('activation','native-review','constructor','creator-owner','exit','script','denied','handler','installer-owner','registration-owner','refused-creator','refused-thread-creator','switch','typed-frame','service','data','bind','invoke','method-creator-owner','method-creator-call','member-method-creator-reference','descriptor-helper','method-creator-helper','member-method-creator-helper'):
        out[role]={}
        for name,loose in (('matched',False),('loose',True)):
            labels={g.address[i] for i in g.walk(g.roles[role],ready,loose)}
            need(not labels.intersection(g.zone),'old origin hit: '+role)
            out[role][name]=sealed(labels)
    return out


def replace_once(data,old,new):
    need(data.count(old)==1,'missing unique source row')
    return data.replace(old,new,1)


def projection(args,selected,g,sites,export,edges,add,pins):
    catalog={}; inserts=[]; revised={}; triples={}
    raw=pinned(args.baseline/'program.cpp',pins['program.cpp'])
    for a in selected:
        rows=g.rows[a]; ranges,count=describe(rows)
        inserts.append(f'{a:08x}\tFUN_{a:08x}\t0\tDEFAULT\t{count}\t{ranges}\n'.encode())
        for span in ranges.split(';'):
            lo,hi=[num(v) for v in span.split('-')]
            old=f'orphan_{lo:08x}'; symbol=('fn' if lo==a else 'part')+f'_{lo:08x}'
            raw=replace_once(raw,f'Transfer {old}(Client&,u32);'.encode(),f'Transfer {symbol}(Client&,u32);'.encode())
            raw=replace_once(raw,f'{{{lo:#x},{hi+1:#x},0x0,&{old}}},'.encode(),f'{{{lo:#x},{hi+1:#x},{a:#x},&{symbol}}},'.encode())
        for pc,line in rows.items():
            fields=line[:-1].split(b'\t'); fields[3]=hex(a).encode()
            if pc in add[a]:
                need(pc not in edges,'existing edge overlap')
                triples[pc]=add[a][pc]; fields[5]=b'call'; fields[7]=b''
            revised[pc]=b'\t'.join(fields)+b'\n'
    if inserts:
        lines=export.splitlines(keepends=True)
        export=lines[0]+b''.join(sorted(lines[1:]+inserts))
    def render(values):
        rows=[f'std::array<CallEdge,{len(values)}> edges{{{{\n']
        for p,(t,n,extra) in sorted(values.items()):
            rows.append(f'{{{p:#x},{t:#x},{n:#x}'+(','+extra if extra else '')+'},\n')
        return ''.join(rows).encode()
    raw=replace_once(raw,render(edges),render(edges|triples))
    h=sha256(); start=0
    for pc,updated in sorted(revised.items()):
        orig=g.rows[g.zone[pc]][pc]; pos=sites.index(orig,start)
        h.update(memoryview(sites)[start:pos]); h.update(updated); start=pos+len(orig)
    h.update(memoryview(sites)[start:]); site_sha=h.hexdigest()
    catalog.update({'sites.tsv':site_sha,'program.cpp':digest(raw)})
    for key in ('switches.tsv','services.tsv','gaps.tsv','unlisted.bin','image_data.cpp','image_data.json','guest_command.hpp','observed_header_fields.hpp','vfs_bootstrap_catalog.hpp'):
        catalog[key]=pins[key]
    if args.post:
        need(args.owners_sha==digest(export) and pinned(args.owners,args.owners_sha)==export,'owner delta')
        post=json.loads((args.post/'generated.json').read_bytes())
        need(post['inputs']['functions']==args.owners_sha,'post owner input')
        for key,hsh in catalog.items():
            need(post['files'][key]==hsh,'post catalog '+key); pinned(args.post/key,hsh)
    return dict(owners_sha256=digest(export),files=catalog,site_count=len(revised),added_edges={hex(p):[hex(t),hex(n)] for p,(t,n,_) in triples.items()},
                post_checked=bool(args.post),stops=g.counts['stop']-len(triples),edges=len(edges)+len(triples))


def audit(args):
    need((args.post is None)==(args.owners is None)==(args.owners_sha is None),'incomplete post group')
    raw=pinned(args.approved,args.approved_sha)
    g,ready,out,ctors,pe,regions,export,sites,edges,pins=inputs(args)
    b=bindings(args.root); words=literals(pe,regions,g); windows=raw_windows(pe,regions,g)
    proposals={}; records={}; calls={}; routes={}
    for a in FOCUS:
        line,rec,calls[a]=method(g,ready,pe,a,b[a],words[a],windows[a],ctors)
        for t,_,_ in calls[a].values():
            if hex(t) not in routes:
                routes[hex(t)]=g.routes(t)
                routes[hex(t)]['exact_roles']=sorted(k for k,v in g.roles.items() if t in v)
        rec['getter_exposure_veto']=hx({t for t,_,_ in calls[a].values() if set(routes[hex(t)]['by_role'])&{'handler','installer','typed-frame','service','data','bind','invoke','initializer','denied','denied-target','checkpoint-evidence','stopped-transfer'}})
        records[hex(a)]=rec
        if not rec['hold']: proposals[a]=line
    selected=approved(raw,proposals)
    proj=projection(args,selected,g,sites,export,edges,calls,pins)
    proj['returns']=out['returns']+sum(len(records[hex(a)]['models']['matched']['returnable']) for a in selected)
    out.update(authority=False,selected=hx(selected),approval_sha=args.approved_sha,methods=records,projection=proj,
               eligible=hx(proposals),prior_seeds=origins(g,ready),owner_adjacency=routes,clean_returns=sum(g.clean))
    return out


if __name__=='__main__':
    try:
        print(json.dumps(audit(parser().parse_args()),sort_keys=True,indent=2))
    except (ValueError,KeyError,IndexError,TypeError,OSError,struct.error) as err:
        print('REFUSED:',err,file=sys.stderr); sys.exit(2)
