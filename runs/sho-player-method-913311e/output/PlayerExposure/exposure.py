"""W41 static label exposure. No image loading, evaluation, execution or authority."""
import argparse
import csv
import hashlib
import io
import json
from array import array
from collections import Counter, defaultdict, deque
from pathlib import Path
import re
import struct

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W22 = 'runs/sho-script-owners-913311e'
W38 = 'runs/sho-string-sentinels-913311e'
W40 = 'runs/sho-backward-methods-913311e'
BASELINES = {
 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d': (
 W40,'096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66',
 '83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356',
 'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'),
 '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26': (
 W38, '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64',
 '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5',
 '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')}
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
PLAYER, CANCEL = 0x43d430, 0x44ff10
METHODS = {PLAYER: ('player', 118, 120, 0x88f750, 0x8a4ee8, 0x43d3b0, 48),
           CANCEL: ('cancelCallback', 59, 6, 0x890070, 0x8a5018, 0x44fe20, 83)}
ZONE = {pc:e for e, info in METHODS.items() for pc in range(info[5],e+9)}
ALIAS = {0x687338:0x43d3e8, 0x994348:0x43d3c9, 0x99434c:0x43d3f9,
         0x994350:0x43d429, 0x9956a8:0x44fe40, 0x9956ac:0x44fe6b}
CB1, CB2 = 0x694ec8, 0x6958aa
STOP, SEQ, RET, CALL, JUMP, FORK, SWITCH, INIT = range(8)
KINDS = {b'stop':STOP,b'native':SEQ,b'ret':RET,b'branch':FORK,b'call':CALL,
         b'initializer':INIT,b'switch':SWITCH,b'data':SEQ,b'bind':SEQ,b'invoke':SEQ,b'service':SEQ}


def require(predicate, why):
    if not predicate:
        raise ValueError(why)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    require(sha(raw)==expected, 'pin: '+str(path))
    return raw


def rows(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def num(v):
    return int(v,16)


def hx(values):
    return list(map(hex, sorted(values)))


def seal(values):
    numbers = sorted(values)
    return {'count':len(numbers), 'sha256_le32':sha(struct.pack('<%dI'%len(numbers),*numbers))}


def manifest(raw):
    name,_,_,reg,slot,d,_ = METHODS[PLAYER]
    row = f'{PLAYER:#x}\t{name}\t{reg:#x}\t{slot:#x}\t{d:#x}\t{d:08x}-{PLAYER+8:08x}\n'.encode()
    require(raw in (HEADER,HEADER+row),'scope: empty or canonical player only')
    return raw!=HEADER


def edge_table(raw):
    marker = b'std::array<CallEdge,'
    require(raw.count(marker)==1 and raw.count(b'Program client{0x694faa,blocks,edges};')==1, 'program root/table')
    n,data = raw.split(marker)[1].split(b'> edges{{\n')
    edges = {}
    for row in data.split(b'}};\n')[0].decode('ascii').splitlines():
        require(re.fullmatch(r'\{0x[0-9a-f]+,0x[0-9a-f]+,0x[0-9a-f]+(?:,FrameAction::(?:open|close),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},',row),'edge syntax')
        a,t,r,*frame = row[1:-2].split(',')
        edges[num(a)] = (num(t),num(r),tuple(frame))
    require(len(edges)==int(n) and list(edges)==sorted(edges), 'edge multiplicity/order')
    return edges


def old_roles(root, run, idx, cat, roles):
    def check(key):
        path='checks/'+key+'.json'
        return json.loads(pinned(run/path,idx['integrity'][path]))
    def record(kind, data):
        roles[kind].update(n for n in map(num,re.findall(rb'\b0[xX]([a-fA-F\d]+)',data)) if n<=0xffffffff)
    for name,sig in idx['source_snapshot'].items():
        if name.startswith(('tools/lift/whole/', 'tools/lift/integer/')) and name.endswith(('.py','.cpp','.hpp')):
            record('runtime-literal',pinned(run/'source'/name,sig))
    for name,sig in cat['inputs']['compiler'].items():
        if name.startswith('runs/sho-') and name.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/verified-owners.json')):
            record('prior-approval-literal',pinned(root/name,sig))
    cold=check('startup')
    boundary=check('cold')['conditional_cold']
    require(boundary['entered_second_callback_in_graph'] is False,'prior cold hold')
    roles['conditional-cold-frontier'].update(num(r['va']) for r in boundary['frontier'])
    roles['old-startup-frontier'].update(num(r['va']) for r in cold['frontier']['first_stops'])
    roles['virtual-caller'].add(0x404371)
    roles['virtual-owner'].add(0x404190)
    roles['unrelated-refusal'].add(0x419ec4)
    roles['held-C++-dispatcher'].add(0x694da1)
    roles['window-procedure'].add(0x4012b0)
    roles['unlisted-descriptor-pair'].update((0x6564c0,0x6564d1))
    roles['held-W22-shared-callee'].add(0x658180)
    roles['held-W22-shared-contact'].add(0x6581a3)
    for name,sig in {
        'PropertyRoots/anchors':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
        'PropertyRoots/maps':'26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba',
        'PropertyRoots/refusals':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
        'ProtocolRoots/anchors':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
        'ProtocolRoots/refusals':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
        'ProtocolRoots/tables':'03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943'}.items():
        record('W22-script-witness',pinned(root/W22/'output'/(name+'.tsv'),sig))
    roles['review-only'].update(num(r['entry']) for r in cold['native_review'])
    roles['not-service'].update(map(num,check('service-bindings')['not_services']))
    gate=check('constructors')
    require(gate['authorized'] is False and gate['sites_sha256']==cat['files']['sites.tsv'] and gate['dispatch_gate']=={'site':'0x694da1','reason':'offline:crt.constructor_dispatch'} and gate['first_blocked_slot']['site']=='0x694bff','constructor hold')
    roles['entry'].add(0x694faa)
    roles['C-callback'].update((CB1,CB2))
    roles['C-return'].update((0x694fa9,0x6958b6))
    roles['bootstrap'].update((0x694faa,0x694ce9,0x694d78,0x694d7d,0x695734,0x694da1,0x69572e,0x694da6,0x4012b0,CB1,CB2))
    old=json.loads(pinned(root/W22/'checks/preflight.json','c693d4582f8dc7e6d1991261ca41839bec0d2feca1afd2065e8ce054c8252f03'))
    roles['W22-getter'].update(map(num,old['records']))
    for rec in old['summary']['clear_destination_closures'].values():
        roles['W22-getter-closure'].update(map(num,rec['owners']))
    held=pinned(root/W22/'output/ExposureGate/holds.tsv','2e1a42d9f1ea51104233e42f7ad57d2cf44ea2d30d085873fcdb88902cdeb149')
    for r in rows(held):
        a=num(r['entry']); end=num(r['end_exclusive'])
        roles['W22-hold'].add(a)
        require(ZONE.keys().isdisjoint(range(a,end)),'held envelope')
    labels=pinned(root/'runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27')
    refs=pinned(root/'runs/sho-source-labels-913311e/refs.tsv','5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73')
    uses=defaultdict(list)
    for r in rows(refs): uses[int(r['export_line'] or 0)].append(int(r['source_line']))
    require(uses[0]==[45], 'W39 unresolved line')
    names={}
    for r in rows(labels):
        a,w = num(r['target']),num(r['witness'])
        roles['label-witness'].add(w)
        if a in ZONE:
            require(a in METHODS and a not in names,'foreign label')
            name,index,count,reg,*_=METHODS[a]
            require((r['source'],int(r['line']),r['scope'],r['name'],r['role'],w)==('exports',index,'BigWorld',name,'method',reg) and len(uses[index])==count,'exact W39 witness')
            names[a]={'label':r,'use_source_lines':uses[index]}
        else:
            roles['label-'+r['role']].add(a)
    require(names.keys()==METHODS.keys(),'missing label')
    bindings=pinned(root/'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv','bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8')
    for index,r in enumerate(rows(bindings),2):
        a,w = num(r['target_va']),num(r['registration_va'])
        roles['binding-registration'].add(w)
        if a in ZONE:
            require(a in names and 'binding' not in names[a],'unexpected binding')
            name,line,_,reg,slot,*_=METHODS[a]
            require((index,r['module'],r['member'],r['kind'],w,num(r['crt_slot_va']),num(r['registrar_va']))==(line,'BigWorld',name,'method',reg,slot,0x65a6a0),'binding identity')
            names[a]['binding']=r
        else: roles['other-binding'].add(a)
    require(all('binding' in n for n in names.values()),'binding census')
    members=pinned(root/'runs/sho-wave1-913311e/output/EngineTypes/members.tsv','c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397')
    for r in rows(members):
        if r['method_creator_call_va']: roles['member-call'].add(num(r['method_creator_call_va']))
    roles['registrar-helper'].update((0x65a6a0,0x6f94a0,0x6e9610,0x694c8c))
    roles['prior-four'].update((0x41fe40,0x652000,0x6521a0,0x815110))
    roles['W22-all-clear']=roles['W22-getter']|roles['W22-getter-closure']
    require(len(roles['W22-all-clear'])==42,'previous closure')
    if run.name==Path(W40).name:
        prior=pinned(root/W40/'proposed.tsv','f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589')
        require(roles['prior-four']=={num(r['entry']) for r in rows(prior)} and roles['prior-four']<=roles['old-entry'],'W40 predecessor seeds')
    raw=(root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n')
    require(sha(raw)==POLICY,'checkpoint pin')
    denied={}
    for r in rows(raw):
        if r['image']!='sho': continue
        if r['primary_va']!='-': roles['checkpoint'].add(num(r['primary_va']))
        evidence={num(x) for x in r['additional_evidence_vas'].split() if x!='-'}
        roles['checkpoint-reference'].update(evidence)
        if r['if_presented'] in ('unsupported','gated'):
            denied[num(r['primary_va'])]='offline:'+r['id']
            roles['denied-evidence'].update(evidence)
    require((len(denied),len(roles['review-only']),len(roles['W22-getter']),len(roles['W22-hold']))==(39,9,37,643),'root counts')
    return denied,names


def file_roles(pe,edges,roles,ctors):
    # Use only pinned file-backed sections. No reliance on the undocumented directory tail.
    def field(at): return struct.unpack_from('<I',pe,at)[0]
    def word(a): return field(a-BASE)
    opt=field(60)+24
    require(field(opt+28)==BASE and BASE+field(opt+16)==0x694faa,'PE root')
    sections=[]
    for i in range(2):
        name,virtual,rva,raw,offset=struct.unpack_from('<8sIIII',pe,opt+224+40*i)
        require(rva==offset and name.rstrip(b'\0')==(b'.text',b'.rdata')[i] and offset+raw<=len(pe),'input interval')
        sections.append((offset,offset+min(virtual,raw)))
    (start,stop),(rd,last)=sections
    tls=field(opt+96+9*8)
    require(word(field(tls+12))==0 and struct.unpack_from('<III',pe,0x8a68d4-BASE)==(0,CB1,CB2),'callback literals')
    cells=[(i,a,word(a)) for i,a in enumerate(range(0x8a4a48,0x8a68d0,4)) if word(a)]
    require(len(cells)==1301 and cells==[(int(r['slot_index']),num(r['slot_va']),num(r['root'])) for r in ctors],'complete C++ cells')
    roles['constructor'].update(t for _,_,t in cells)
    for r in ctors: roles['constructor-'+r['class']].add(num(r['root']))
    # Conservatively protect the union of independent installer and record labels; never invoke any.
    installers={BASE+m.start():field(m.start()+1) for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0',re.S).finditer(pe,start,stop)}
    table=0x993040-BASE
    require(rd<=table and table+4*6870<=last,'RVA interval')
    rvas=struct.unpack_from('<6870I',pe,table)
    labels={BASE+x for x in rvas}
    require(len(labels)==len(installers)==6870 and labels==set(installers.values()),'independent protected roles')
    roles['installer'].update(installers)
    roles['protected-record'].update(labels)
    scopes={field(m.start()+3) for m in re.compile(rb'\x6a\xfe\x68....\x68....\x64\xa1\0\0\0\0',re.S).finditer(pe,start,stop)}
    frames={}
    for a,(t,r,f) in edges.items():
        if f:
            action,_,ret,partner=f
            frames[a]=num(partner)
            roles['typed-frame'].update((a,t,r,num(ret),num(partner)))
            if action.endswith('open'):
                require(pe[a-BASE-5]==0x68,'scope literal')
                scopes.add(word(a-4))
    require(len(frames)==16 and all(frames[p]==a for a,p in frames.items()),'frame partners')
    for addr in scopes:
        i=0
        while True:
            level,flt,body=struct.unpack_from('<III',pe,addr-BASE+16+12*i)
            if not ((level==0xfffffffe or level<i) and start<=body-BASE<stop and (not flt or start<=flt-BASE<stop)): break
            roles['scope'].add(body)
            if flt: roles['scope'].add(flt)
            i+=1
        require(i,'empty scope data')
    count=0
    for at in range(rd,last-3,4):
        if 0x19930520<=field(at)<=0x19930522:
            count+=1
            n,vector,nb,blocks=struct.unpack_from('<IIII',pe,at+4)
            roles['unwind'].update(word(vector+8*i+4) for i in range(n))
            for j in range(nb):
                m,vec=struct.unpack_from('<II',pe,blocks-BASE+j*20+12)
                roles['catch'].update(word(vec+i*16+12) for i in range(m))
    roles['unwind'].discard(0)
    roles['handler']=set.union(*(roles[k] for k in ('scope','catch','unwind','protected-record')))
    require((count,len(scopes),len(roles['scope']),len(roles['handler']))==(6869,9,16,23116),'protected coverage')
    observations=[]
    for source,value in ALIAS.items():
        require(word(source)==value and value in ZONE,'retained raw word')
        obs={'cell':hex(source),'file_offset':hex(source-BASE),'raw':hex(value),'observed':pe[source-BASE:source-BASE+4].hex(),'W40_hold_retained':True}
        if source==0x687338:
            require(edges[source]==(0x68b710,source+5,()),'cross-field call record')
            obs['old_call']=['0x687338','0x68b710','0x68733d']
        else:
            va=BASE+value
            require(va in labels and rvas[(source-BASE-table)//4]==value,'separate record role')
            obs.update(record_va=hex(va),installer=hex(next(a for a,x in installers.items() if x==va)))
            roles['collision-handler'].add(va)
        observations.append(obs)
    return observations


def disjoint(role,values):
    collision=ZONE.keys() & values
    require(not collision, 'foreign '+role+' at '+','.join(hx(collision)))


class Index:
    """Dense node numbers. Lost owner, unchecked resume or an unlisted target never adds an arc."""
    def __init__(self, raw, pe, edges, switches, roles, denied, services):
        self.addr=array('I',[0]); self.owner=array('I',[0]); self.kind=bytearray([STOP])
        self.next=array('I',[0]); self.to=array('I',[0]); self.off=array('I',[0])*0x4b0000
        self.stop={}; self.extra={}; self.arms={}; self.roles=roles
        self.special=set(); self.sources=defaultdict(list); self.body=defaultdict(dict)
        self.saved={}; self.at_exit={}; self.register={}; self.site_counts=Counter()
        self.shared=defaultdict(list)
        focus={num(m[1]) for m in re.finditer(rb'(?m)^0x(?:43d[34]|44f[ef])[0-9a-f]{2}\t\d+\t\d+\t\tCALL\tstop\t(0x[0-9a-f]+)\t',raw) if num(m[0].split(b'\t')[0]) in ZONE}
        stream=io.BytesIO(raw)
        require(stream.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites schema')
        end=last_owner=0; push=None; calls=0; pending=[]
        for i,line in enumerate(stream,1):
            v,n,ops,o,m,k,t,reason=line[:-1].split(b'\t')
            pc=num(v); size=int(n); owner=num(o) if o else 0; target=num(t) if t else 0
            require(end<=pc,'overlapping site')
            typ=JUMP if k==b'branch' and m==b'JMP' else KINDS[k]
            contiguous=end==pc and last_owner==owner
            if not contiguous: push=None
            if self.kind[-1] in (SEQ,FORK,CALL,INIT) and contiguous: self.next[-1]=i
            if pc in ZONE:
                e=ZONE[pc]
                require(not owner and ZONE.get(pc+size-1)==e,'owner or extent')
                self.body[e][pc]=line
                self.saved[pc]=stream.tell()-len(line)
            else:
                require(pc+size-1 not in ZONE and target not in ZONE,'exterior target/overlap')
                if typ not in (STOP,RET,SWITCH,JUMP) or m==b'CALL':
                    require(pc+size not in ZONE,'incoming linear edge')
            self.addr.append(pc); self.owner.append(owner); self.kind.append(typ if owner else STOP)
            self.to.append(0); self.next.append(0); self.off[pc-BASE]=i
            self.site_counts[k]+=1
            if owner and typ in (FORK,JUMP,CALL,INIT): pending.append((i,target))
            if target in focus: self.shared[target].append((pc,owner,k.decode(),reason.decode()))
            if m==b'PUSH':
                push=(pc,struct.unpack_from('<I',pe,pc+1-BASE)[0]) if size==5 and pe[pc-BASE]==0x68 else None
            if typ in (CALL,INIT):
                require(owner and edges[pc][:2]==(target,pc+size),'call agreement')
                roles['resume'].add(pc+size); calls+=1
                if target==0x694c8c:
                    require(push,'missing exit literal')
                    roles['exit'].add(push[1]); roles['registration'].update((push[0],pc))
                    self.at_exit[pc]=push
                if target in roles['registrar-helper']:
                    roles['helper-call-'+hex(target)].add(pc); self.register[pc]=target
            if m not in (b'PUSH',b'MOV',b'MOVSS'): push=None
            if typ==STOP:
                self.stop[i]=reason.decode('ascii')
                if m==b'CALL' or m.startswith(b'J'):
                    roles['held-transfer'].add(pc)
                    if target: roles['held-target'].add(target)
                    if not target: roles['held-unresolved-transfer'].add(pc)
                sym=reason.split(b'!')[-1]
                if sym in (b'CreateMutexA',b'CreateSemaphoreA',b'CreateThread',b'_beginthreadex',b'_beginthread',b'SetTimer',b'QueueUserWorkItem',b'_onexit'):
                    roles['refused-'+sym.decode()].add(pc)
            if pc in denied:
                require(typ==STOP and self.stop[i]==denied[pc],'checkpoint refusal')
                roles['denied'].add(pc)
                if target: roles['denied-target'].add(target)
            if k not in (b'call',b'ret',b'stop',b'branch',b'native'):
                roles[k.decode()].add(pc); self.special.add(i)
                self.extra[i]=k.decode()+(':'+services[pc] if k==b'service' else '')
            if m==b'RDTSC': roles['timestamp'].add(pc)
            last_owner=owner; end=pc+size
        require(i==1422697 and len(edges)==calls and roles['denied']==denied.keys() and len(roles['denied-target'])==26 and len(self.at_exit)==1084,'whole label census')
        require(roles['service']==services.keys() and roles['initializer']=={0x694d78},'service or initializer')
        require(self.stop[self.at(0x694da1)]=='offline:crt.constructor_dispatch' and self.stop[self.at(0x694bff)].endswith('!_decode_pointer'),'constructor cut')
        for pc,dest in services.items():
            if dest in ('allocate_array','allocate_new','c_allocate','aligned_allocate'): roles['allocation'].add(pc)
            if dest in ('mutex_create','semaphore_create'): roles['creator'].add(pc)
        for i,t in pending:
            pc=self.addr[i]; typ=self.kind[i]; d=self.at(t)
            if typ in (CALL,INIT):
                require(self.next[i] and t and self.owner[d]==t,'invalid ordinary endpoints')
                if typ==INIT:
                    require(edges[pc]==(0x695734,0x694d7d,()),'C edge')
                    d=self.at(CB1)
            elif not d or self.owner[i]!=self.owner[d] and not (typ==JUMP and self.owner[d]==t):
                self.extra[i]='dispatch-refused:'+hex(t)
                continue
            self.to[i]=d; self.sources[d].append(i)
        for r in switches:
            pc,owner,cmp_,ja,default,table=(num(r[k]) for k in ('pc','owner','cmp','ja','default','table'))
            dest=tuple(map(num,r['targets'].split(',')))
            require(dest==struct.unpack_from('<5I',pe,table-BASE),'switch fields')
            roles['switch-fields'].update((pc,owner,cmp_,ja,default,table,*dest))
            i=self.at(pc); self.arms[i]=tuple(map(self.at,dest))
            require(self.kind[i]==SWITCH and self.next[self.at(cmp_)]==self.at(ja) and self.next[self.at(ja)]==i and self.to[self.at(ja)]==self.at(default) and all(self.owner[x]==owner for x in self.arms[i]),'switch geometry')
            for d in self.arms[i]: self.sources[d].append(i)
        require(len(self.arms)==len(roles['switch'])==2,'switch count')
        for k in list(roles):
            if k in ('installer','registration','creator','held-transfer','member-call','typed-frame','denied','collision-handler') or k.startswith('helper-call-'):
                roles[k+'-owner'].update(self.owner[self.at(a)] for a in roles[k])
                roles[k+'-owner'].discard(0)
        require(len(roles['installer-owner'])==6866 and len(roles['creator'])==21,'installer or creator census')
        roles['listed-installer'].update(a for a in roles['installer'] if self.at(a))
        require(len(roles['listed-installer'])==6869 and len(roles['exit'])==1080,'installer or exit domain')
        require(not any(self.at(p) for p in roles['unlisted-descriptor-pair']),'descriptor gap no longer unlisted')
        for pc,why in ((0x404371,'not-near-direct-call'),(0x419ec4,'import:KERNEL32.dll!GetFileAttributesExA'),(0x6581a3,'not-near-direct-call'),(0x694f37,'import:MSVCR80.dll!_encode_pointer')):
            require(self.stop[self.at(pc)]==why,'protected caller refusal')
        for e,(_,_,_,reg,_,_,_) in METHODS.items():
            roles['named-registration-'+hex(e)].add(reg)
            roles['named-exit-'+hex(e)].add(self.at_exit[reg+30][1])
        for k,values in roles.items():
            if k not in ('held-transfer','held-unresolved-transfer'):
                disjoint(k,values)
        require(roles['held-transfer'] & ZONE.keys()=={a for parts in self.body.values() for a,line in parts.items() if b'\tCALL\tstop\t' in line},'held calls')
        require(roles['held-unresolved-transfer'] & ZONE.keys()=={0x44fe97,0x44feb1},'indirect refusals')
        for a in roles['protected-record']:
            require(self.at(a) and not self.owner[self.at(a)],'protected record owner')

    def at(self,pc):
        return self.off[pc-BASE] if BASE<=pc<BASE+len(self.off) else 0

    def productive(self,barriers=()):
        # Least fixed point: a call requires *both* its own continuation and its target.
        proves=bytearray(len(self.kind)); todo=deque()
        for i,k in enumerate(self.kind):
            if k==RET and i not in barriers: proves[i]=1; todo.append(i)
        while todo:
            node=todo.popleft()
            for i in (node-1,*self.sources.get(node,())):
                if proves[i] or i in barriers: continue
                k=self.kind[i]; n=proves[self.next[i]]; t=proves[self.to[i]]
                if k in (CALL,INIT): ok=n and t
                elif k==SWITCH: ok=any(proves[a] for a in self.arms[i])
                else: ok=n or t
                if ok: proves[i]=1; todo.append(i)
        return proves

    def visit(self, roots, proof, barriers=(), detailed=False):
        # No RET-to-all-callers edge. Successful old effect continuations are an upper bound.
        todo=deque(); parent={}
        for a in sorted(roots):
            i=self.at(a)
            if i and self.owner[i]: todo.append(i); parent[i]=0
        while todo:
            i=todo.popleft()
            if i in barriers: continue
            k=self.kind[i]; n=self.next[i]; t=self.to[i]
            if k==SWITCH: dest=self.arms[i]
            elif k in (CALL,INIT):
                if proof is not None and not proof[t]: dest=(t,)
                elif k==INIT: dest=(t,self.at(CB2),n)
                else: dest=(t,n)
            else: dest=(n,t)
            for d in dest:
                if d and d not in parent: parent[d]=i if detailed else 0; todo.append(d)
        return parent

    def report(self,roots,proof,barriers,matched,detail):
        parent=self.visit(roots,proof,barriers,detail)
        labels={self.addr[i] for i in parent}
        require(not labels.intersection(ZONE),'prior origin reaches method')
        stops={}; effects={}; cuts={}; resumes=set(); dangling=[]; returns=[]; conditional=set()
        for i in parent:
            pc=self.addr[i]; k=self.kind[i]
            if i in self.stop: stops[hex(pc)]=self.stop[i]
            if i in self.extra: effects[hex(pc)]=self.extra[i]
            if k in (CALL,INIT):
                if not matched[self.to[i]]: cuts[hex(pc)]=hex(self.addr[self.to[i]])
                if i not in barriers and not (proof if proof is not None else matched)[self.to[i]]: conditional.add(pc)
                if i not in barriers and (proof is None or proof[self.to[i]]): resumes.add(self.addr[self.next[i]])
            if k==RET: returns.append(pc)
            if k in (SEQ,FORK,CALL,INIT) and not self.next[i] or k in (JUMP,FORK) and not self.to[i]: dangling.append(pc)
        def path(pc):
            seq=[]; i=self.at(pc)
            while i:
                seq.append(hex(self.addr[i])); i=parent[i]
            return seq[::-1]
        counts={k:len(labels&v) for k,v in self.roles.items() if not labels.isdisjoint(v)}
        summary=dict(labels=seal(labels),owners=seal({self.owner[i] for i in parent}),roles=counts,
                     refusals=Counter(stops.values()),effects=Counter(effects.values()),nonproductive=len(cuts),
                     continuations=seal(resumes),rets=seal(returns),unmapped_or_cross_owner=hx(dangling),
                     cut_relative_nonproductive=seal(conditional))
        if detail:
            role_pcs={k:hx(labels & self.roles[k]) for k in counts if k not in ('resume','old-entry','runtime-literal','prior-approval-literal')}
            role_paths={k:path(next(self.addr[i] for i in parent if self.addr[i] in self.roles[k])) for k in role_pcs}
            first={}
            for a,why in (*stops.items(),*effects.items()):
                if why not in first: first[why]=path(num(a))
            summary.update(terminal_sites=stops,effect_sites=effects,no_return_witness=cuts,roles_by_site=role_pcs,
                           cut_relative_nonproductive_sites=hx(conditional),
                           shortest_role_path=role_paths,first_terminal_or_effect_path=first,ret_sites=hx(returns))
        return summary,labels


def owner_slice(g,root,proof,barriers=()):
    live=set(); work=[g.at(root)]
    while work:
        i=work.pop()
        if not i or i in live or g.owner[i]!=root: continue
        live.add(i)
        if i in barriers: continue
        if g.kind[i] in (CALL,INIT):
            if proof is None or proof[g.to[i]]: work.append(g.next[i])
        elif g.kind[i]==SWITCH: work.extend(g.arms[i])
        else: work.extend((g.next[i],g.to[i]))
    return {g.addr[i] for i in live}


def caller_table(g,targets,modes):
    table={}; cached={}
    for t in sorted(targets):
        records=[]; counts=Counter()
        for pc,owner,kind,why in g.shared[t]:
            if owner and owner not in cached:
                cached[owner]={k:owner_slice(g,owner,p,b) for k,(p,b) in modes.items()}
            live=[k for k,v in cached.get(owner,{}).items() if pc in v]
            label='unowned' if not owner else 'held' if kind=='stop' else 'ordinary' if kind=='call' else kind
            counts[label]+=1
            for name in live: counts[label+'-'+name]+=1
            records.append({'site':hex(pc),'owner':hex(owner),'kind':kind,'reason':why,'local_label_reached':live})
        table[hex(t)]={'counts':counts,'all_target_column_sources':records}
    return table


def derivative(g,trial_record,callers,modes):
    """Require prior, own-entry-qualified witnesses for *every* scoped target.
    A caller that is merely listed, dead after an old STOP, or itself held is not evidence.
    """
    out={}
    for tag,(proof,barriers) in modes.items():
        trial=trial_record['models'][tag]
        pe={g.addr[i] for i in g.visit(g.roles['entry'],proof,barriers)}
        observed={}; coverage=defaultdict(set); union=set()
        for t in trial['direct_entries']:
            candidates=[row for row in callers[t]['all_target_column_sources'] if row['kind']=='call' and tag in row['local_label_reached'] and g.at(num(row['site'])) not in barriers]
            require(candidates,'no old witness '+tag+' '+t)
            witness=candidates[0]; owner=num(witness['owner']); site=num(witness['site'])
            old=g.visit([owner],proof,barriers)
            cone=g.visit([num(t)],proof,barriers)
            require(g.at(site) in old and g.to[g.at(site)]==g.at(num(t)) and cone.keys()<=old.keys(),'unqualified witness')
            projected={g.addr[i] for i in cone}
            union.update(projected)
            role_hits={k:hx(v&projected) for k,v in g.roles.items() if k not in ('held-target','held-transfer','held-transfer-owner','held-unresolved-transfer','runtime-literal','old-entry','resume','prior-approval-literal') and not v.isdisjoint(projected)}
            for i in cone:
                if i in g.stop or i in g.extra or i in barriers: coverage[hex(g.addr[i])].add(t)
            observed[t]={'eligible_sites':seal(num(c['site']) for c in candidates),'owner_call':[hex(owner),hex(site)],'cone':seal(projected),
                         'protected_contact_sites':role_hits,'pe_overlap':seal(projected&pe),'terminal_sites':seal(g.addr[i] for i in cone if i in g.stop)}
        require(trial['external']['labels']==seal(union),'novel derivative labels')
        require(trial['external']['terminal_sites'].keys()<=coverage.keys() and trial['external']['effect_sites'].keys()<=coverage.keys(),'incomplete role provenance')
        out[tag]={'by_target':observed,'old_cone_union':seal(union),'pe_intersection':seal(union&pe),
                  'service_not_in_pe_cut':hx((union&g.roles['service'])-pe),
                  'terminal_and_effect_provenance':{a:sorted(v) for a,v in coverage.items()}}
    return out


def walk_local(entry,links):
    reached=set(); todo=[entry]
    while todo:
        a=todo.pop()
        if a in reached: continue
        reached.add(a); todo.extend(links[a])
    return reached


def trial(g,e,pe,names,ctors,modes):
    name,_,_,reg,slot,d,n=METHODS[e]
    body=g.body[e]; local={}; calls={}; indirect=set(); rets=set(); changes={}
    require(len(body)==n and min(body)==d and max(body)==e+4 and g.register[reg+20]==0x65a6a0 and g.at_exit[reg+30][0]==reg+25,'registration and extent')
    require(pe[reg-BASE]==0x68 and struct.unpack_from('<I',pe,reg-BASE+1)[0]==e and reg in g.roles['constructor'],'registration label')
    ctor=next(r for r in ctors if num(r['slot_va'])==slot)
    require(num(ctor['root'])==reg and num(ctor['first_site'])==0x694bff,'constructor witness')
    expected=d
    for pc,line in body.items():
        v,size,ops,o,m,k,t,why=line[:-1].split(b'\t'); end=pc+int(size)
        require(pc==expected,'body gap'); expected=end
        if k==b'native': local[pc]=(end,)
        elif k==b'branch': local[pc]=(num(t),) if m==b'JMP' else (num(t),end)
        elif k==b'ret': local[pc]=(); rets.add(pc)
        else:
            require(m==b'CALL' and k==b'stop','new effect')
            if not t:
                require(why==b'not-near-direct-call','unresolved direct')
                indirect.add(pc); local[pc]=()
            else:
                dest=num(t)
                require(why==b'call-unowned-resume' and size==b'5' and pe[pc-BASE]==0xe8 and end+struct.unpack_from('<i',pe,pc+1-BASE)[0]==dest,'literal call')
                require(g.owner[g.at(dest)]==dest and dest in g.roles['old-entry'],'existing callee')
                deny=('handler','constructor','typed-frame','installer','thunk','denied','denied-target','registrar-helper','registration','exit','service','data','bind','invoke','switch','initializer','bootstrap')
                require(not any(dest in g.roles[key] for key in deny),'protected direct target')
                calls[pc]=(dest,end,()); local[pc]=(end,)
                k=b'call'; why=b''
        changes[pc]=b'\t'.join((v,size,ops,hex(e).encode(),m,k,t,why))+b'\n'
    require(expected==e+9 and local[e]==(e+4,) and local[e+4]==(d,) and len(rets)==3,'wrapper or RET')
    require((not indirect and len(calls)==7) if e==PLAYER else (indirect=={0x44fe97,0x44feb1} and len(calls)==4),'mandatory hold')
    require(all(t in local for successors in local.values() for t in successors),'external jump or fallthrough')
    modes_out={}
    matched=modes['matched'][0]
    teardown=g.at_exit[reg+30][1]
    for tag,(proof,barriers) in modes.items():
        blocked={pc for pc,(t,_,_) in calls.items() if proof is not None and not proof[g.at(t)]}
        adj={pc:() if pc in blocked else succ for pc,succ in local.items()}
        live=walk_local(e,adj)
        preimages={hex(x):hx(a for a in local if x in walk_local(a,adj)) for x in (e,d)}
        external={calls[pc][0] for pc in live if pc in calls}
        reachable=live & rets
        returnable={a for a in live if not walk_local(a,adj).isdisjoint(reachable)}
        out,labels=g.report(external,proof,barriers,matched,True)
        creator,clabels=g.report({reg},proof,barriers,matched,True)
        exit_report,xlabels=g.report({teardown},proof,barriers,matched,False)
        roles=g.roles
        modes_out[tag]={'local_labels':hx(live),'ret_labels':hx(reachable),'local_may_return':hx(returnable),
                        'local_preimages':preimages,'whole_cut':seal(labels|live),'blocked_local_calls':hx(live & blocked),
                        'local_resumes':hx(calls[pc][1] for pc in live & calls.keys()-blocked),
                        'retained_indirect_stops':hx(live & indirect),'external':out,'direct_entries':hx(external),
                        'registrar':creator,'registrar_local':hx(owner_slice(g,reg,proof,barriers)),
                        'teardown':exit_report,'register_or_exit_method_hits':hx((clabels|xlabels)&ZONE.keys()),
                        'transitive_contacts_at_named_reg_or_exit':hx(labels&{reg,teardown}),
                        'old_direct_targets_also_protected_parents':{k:hx(roles[k]&external) for k in roles if k.endswith('-owner') and not roles[k].isdisjoint(external)}}
        if e==PLAYER:
            require(preimages[hex(e)]==[hex(e)] and preimages[hex(d)]==hx((d,e,e+4)),'foreign wrapper or body preimage')
            if tag=='liberal': require(live==body.keys(),'dead labels in ordinary envelope')
    for pc,(t,_,_) in calls.items():
        modes_by_entry={k:bool(p[g.at(t)]) for k,(p,_) in modes.items() if p is not None}
        names[e].setdefault('ordinary_records_if_owned',{})[hex(pc)]={'target':hex(t),'resume':hex(pc+5),'callee_productivity':modes_by_entry,
            'site_in_models':[tag for tag,r in modes_out.items() if hex(pc) in r['local_labels']]}
    result={'identity':names[e],'constructor_slot':ctor,'registration_exit_literal':hex(teardown),
            'direct_calls':len(calls),'indirect_refusals':hx(indirect),'status':'HOLD: indirect stops' if indirect else 'dormant metadata only; other independent gates required',
            'models':modes_out}
    return result,calls,changes


def origins(g,modes):
    # Every old owner receives the same exhaustive exterior-predecessor check in Index;
    # named categories below are additionally walked by instruction, not by owner adjacency.
    groups={k:v for k,v in g.roles.items() if k not in ('old-entry','resume','runtime-literal','prior-approval-literal') and v}
    reports={}
    for name,seeds in sorted(groups.items()):
        valid={a for a in seeds if g.owner[g.at(a)]}
        result={'all':seal(seeds),'owned_labels':seal(valid),'unowned_or_not_a_site':seal(seeds-valid)}
        for mode in ('matched','liberal'):
            proof,barriers=modes[mode]
            if name in ('entry','bootstrap','prior-four','C-callback','W22-getter','review-only','virtual-caller','unrelated-refusal','held-W22-shared-contact'):
                cut,seen=g.report(valid,proof,barriers,modes['matched'][0],name=='entry')
            else:
                seen={g.addr[i] for i in g.visit(valid,proof,barriers)}
                cut={'labels':seal(seen)}
            disjoint(name,seen)
            cut['named_registrations']=hx(seen&{m[3] for m in METHODS.values()})
            cut['named_teardowns']=hx(seen&{g.at_exit[m[3]+30][1] for m in METHODS.values()})
            cut['method_labels']=hx(seen&ZONE.keys()); result[mode]=cut
        reports[name]=result
    return reports


def project(a,run,cat,base_sites,old_owners,g,selected,edges,add,changes):
    all_edges=edges|add if selected else edges
    require(len(all_edges)==len(edges)+(7 if selected else 0),'edge collision')
    site_hash=hashlib.sha256(); prev=0; view=memoryview(base_sites)
    if selected:
        for pc,repl in sorted(changes.items()):
            at=g.saved[pc]; site_hash.update(view[prev:at]);site_hash.update(repl)
            prev=at+len(g.body[PLAYER][pc])
    site_hash.update(view[prev:]); site_digest=site_hash.hexdigest()
    owner_data=old_owners
    if selected:
        row=b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438\n'
        mid=old_owners.index(b'0043d4a0\t'); owner_data=old_owners[:mid]+row+old_owners[mid:]
    out={'sites':site_digest,'owners':sha(owner_data),'edges':len(all_edges),'changed_labels':len(changes) if selected else 0,
         'new_ordinary_edges':[[hex(pc),hex(t),hex(resume)] for pc,(t,resume,_) in sorted(add.items())] if selected else [],
         'old_owner_arrivals':[],'post_checked':False,'runtime_authority':False}
    if a.post:
        require(pinned(a.owners,a.owners_sha)==owner_data,'post owners')
        postcat=json.loads((a.post/'generated.json').read_bytes())
        require(postcat['inputs']['functions']==out['owners'] and postcat['files']['sites.tsv']==site_digest,'post linkage')
        pinned(a.post/'sites.tsv',site_digest)
        for key in ('services.tsv','switches.tsv','image_data.json','image_data.cpp','guest_command.hpp','observed_header_fields.hpp','vfs_bootstrap_catalog.hpp','gaps.tsv','unlisted.bin'):
            require(postcat['files'][key]==cat['files'][key],'invariant '+key)
            pinned(a.post/key,cat['files'][key])
        new=pinned(a.post/'program.cpp',postcat['files']['program.cpp'])
        require(edge_table(new)==all_edges,'new edge or old effect')
        old=pinned(run/'generated/program.cpp',cat['files']['program.cpp'])
        if not selected:
            require(old==new,'non-identity program')
        else:
            # Strip only exact reviewed deltas from already-existing records in memory.
            # Program text, entry, setup, service tables and every other row must be identical.
            strip={b'Transfer part_0043d3b0(Client&,u32);':b'Transfer orphan_0043d3b0(Client&,u32);',
                   b'Transfer fn_0043d430(Client&,u32);':None,
                   b'{0x43d3b0,0x43d430,0x43d430,&part_0043d3b0},':b'{0x43d3b0,0x43d439,0x0,&orphan_0043d3b0},',
                   b'{0x43d430,0x43d439,0x43d430,&fn_0043d430},':None,
                   b'static constinit const std::array<CallEdge,61410> edges{{':b'static constinit const std::array<CallEdge,61403> edges{{'}
            for pc,(t,resume,_) in add.items(): strip[f'{{{pc:#x},{t:#x},{resume:#x}}},'.encode()]=None
            prior=io.BytesIO(old); consume=None
            for row in io.BytesIO(new):
                require(row.endswith(b'\n'),'unterminated record')
                key=row[:-1]
                if consume is not None: require(key==consume,'split must stay adjacent')
                consume=None
                if key in strip:
                    if key.startswith(b'Transfer part_'): consume=b'Transfer fn_0043d430(Client&,u32);'
                    if key.startswith(b'{0x43d3b0,'): consume=b'{0x43d430,0x43d439,0x43d430,&fn_0043d430},'
                    base=strip.pop(key)
                    if base is None: continue
                    row=base+b'\n'
                require(row==prior.readline(),'changed non-projected program bytes')
            require(not strip and not prior.read(1) and consume is None,'incomplete program delta')
        out['post_checked']=True
    return out


def audit(a):
    selected=manifest(pinned(a.approved,a.approved_sha))
    require(a.baseline_sha in BASELINES,'unapproved predecessor')
    src,c,i,own=BASELINES[a.baseline_sha]
    require((a.baseline_catalog_sha,a.baseline_index_sha)==(c,i),'predecessor tuple')
    run=a.baseline.parent; root=a.root
    require(a.baseline.resolve()==(root/src/'generated').resolve(),'predecessor path')
    if any((a.post,a.owners,a.owners_sha)):
        require(all((a.post,a.owners,a.owners_sha)),'incomplete post tuple')
        require(src==W40,'W38 preview only')
        expected=root/('runs/sho-player-method-913311e' if selected else W40)
        require(a.post.resolve()==(expected/'generated').resolve() and a.owners.resolve()==(expected/'export/functions.tsv').resolve(),'wrong post lineage')
    idx=json.loads(pinned(run/'INDEX.json',i)); cat=json.loads(pinned(a.baseline/'generated.json',c))
    require(idx['integrity']['generated/generated.json']==c and cat['files']['sites.tsv']==a.baseline_sha and cat['inputs']['functions']==own and cat['inputs']['client']==IMAGE and cat['inputs']['policy']==POLICY,'input links')
    require(idx['integrity']['generated/sites.tsv']==a.baseline_sha and cat['inputs']['listing']=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','producer seals')
    def source(key): return pinned(a.baseline/key,cat['files'][key])
    pe=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    old_owners=pinned(root/(W22 if src==W38 else W40)/'export/functions.tsv',own)
    roles=defaultdict(set)
    for r in rows(old_owners):
        pc=num(r['entry_va']); roles['old-entry'].add(pc)
        if r['thunk']=='1': roles['thunk'].add(pc)
    denied,names=old_roles(root,run,idx,cat,roles)
    ctor_sha='1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'
    ctors=list(rows(pinned(run/'checks/constructors.tsv',ctor_sha)))
    if src==W40: pinned(root/W38/'checks/constructors.tsv',ctor_sha)
    edges=edge_table(source('program.cpp'))
    aliases=file_roles(pe,edges,roles,ctors)
    services={num(r['va']):r['service'] for r in rows(source('services.tsv'))}
    sites=source('sites.tsv')
    g=Index(sites,pe,edges,rows(source('switches.tsv')),roles,denied,services)
    require(len(edges)==(61403 if src==W40 else 61385) and len(services)==1969,'ordinary and service count')
    for record in aliases:
        record['raw_as_VA_is_listed_start']=bool(g.at(num(record['raw'])))
        if 'record_va' in record:
            record['record_va_is_unowned']=not g.owner[g.at(num(record['record_va']))]
    require([o['raw'] for o in aliases if o['raw_as_VA_is_listed_start']]==['0x43d429'],'interior-position change')
    barriers=set(g.special)
    for k in ('installer','handler','typed-frame','registration','registrar-helper','denied','constructor','exit','creator','timestamp'):
        barriers.update(map(g.at,roles[k]))
    barriers.discard(0)
    modes={'matched':(g.productive(),()),'liberal':(None,()),'first-effect':(g.productive(g.special),g.special),'first-protected':(g.productive(barriers),barriers)}
    # Keep the stricter root-as-barrier result. The alternate cut treats named constructors
    # as hypothetical roots only, so their first transfer can be compared separately.
    alt={g.at(a) for role in ('handler','installer','typed-frame','registration','exit','checkpoint','service','bind','invoke','data','initializer','switch-fields','creator') for a in roles[role] if g.at(a)}
    alt.update((g.at(0x65a6a0),g.at(0x6f94a0)))
    modes['protected-from-registration']=(g.productive(alt),alt)
    proof=modes['matched'][0]
    require(not proof[g.at(CB1)] and proof[g.at(CB2)] and not proof[g.at(0x694d78)],'C path boundary')
    if src==W38: require(sum(proof)==796243,'predecessor return set')
    evidence={}
    for e in METHODS:
        rec,ad,delta=trial(g,e,pe,names,ctors,modes)
        evidence[hex(e)]=rec
        if e==PLAYER: add,changes=ad,delta
    projection=project(a,run,cat,sites,old_owners,g,selected,edges,add,changes)
    callers=caller_table(g,g.shared,modes)
    derivative_proof=derivative(g,evidence[hex(PLAYER)],callers,modes)
    return {'scope':'Unexecuted label-graph cuts. Not reachable-state evidence. No script/entry/service/handler or runtime permission.',
            'baseline':a.baseline_sha,'baseline_index':i,'baseline_catalog':c,'approved':a.approved_sha,'methods':evidence,
            'roles':{k:seal(v) for k,v in roles.items()},'origins':origins(g,modes),'all_prior_records':callers,
            'labels_with_return_witness':{k:sum(p) for k,(p,_) in modes.items() if p is not None},
            'raw_observations_not_authority':aliases,'projection':projection,'prior_witnesses':derivative_proof}


def parse():
    p=argparse.ArgumentParser(allow_abbrev=False)
    for key in ('root','baseline','approved','post','owners'):
        p.add_argument('--'+key,required=key not in ('post','owners'),type=Path)
    for key in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha'):
        p.add_argument('--'+key,required=key!='owners-sha')
    return p.parse_args()


if __name__=='__main__':
    print(json.dumps(audit(parse()),sort_keys=True,indent=1))
