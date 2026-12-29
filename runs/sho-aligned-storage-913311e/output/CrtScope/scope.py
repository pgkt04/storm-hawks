"""W30: negative-only static scope audit; no client, services or translated operations run."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict, deque
from dataclasses import dataclass, field
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

BASE, LO, END = 0x400000, 0x401000, 0x8a37f7
PLAIN, ALIGNED = 0x8a45bc, 0x8a4624
NAMES = {PLAIN: ('c_allocate','MSVCR80.dll!malloc'), ALIGNED: ('aligned_allocate','MSVCR80.dll!_aligned_malloc')}
INDEX = '69af891e205bd663a8fb76f0f3d777b22e8b849d3bfa74ea6b9f20834d7edff4'
CAT = '23fe5dcd456c40df6f88bffbb32dca73e116ee47e6954952d8350aefec7b8de1'
W28 = 'f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93'
CTOR = 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
HEAD = b'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup\n'
NUMERIC = {**dict.fromkeys((0x4ad0de,0x508d5c),('floor_value','MSVCR80.dll!floor')),
           **dict.fromkeys((0x598b77,0x598b81,0x59ebba),('limits_max','MSVCP80.dll!?max@?$numeric_limits@M@std@@SAMXZ')),
           **dict.fromkeys((0x82058a,0x824b75),('limits_epsilon','MSVCP80.dll!?epsilon@?$numeric_limits@M@std@@SAMXZ'))}
BOUNDARIES = {0x62216d,0x65a235,0x62310a,0x5a744b,0x621368,0x6a3f21,0x6a3f34,0x68aa7c,0x604d7e,
              0x50aac3,0x895424,0x5df29f,0x897a23,0x623f00,0x420518,0x42f327,0x694da1,0x605e10}
DETACHED = 0x89b588
W29 = '399daf68fc1c7c8110b3120f9edf27bd8423d8f3d0a6bb98172dc4b9e2ae8bbb'
CAT29 = 'd489b379ce00546dae3168bddfa6fcdd0e27c126bc54d7993a03823d9332548d'
NUMERIC_PIN = 'a12a3568a4d15535e82b725ae31365e1ca1b9a4f34c2281505e0462b017d2ab1'
SUFFIX = {0x492335,0x4a038f,0x52b0b2,0x52d084,0x535c8d,0x55d400,0x6038f2,0x6082f7,0x668b83,0x6b8707,0x6d2c74,0x7e60f5,0x7f9295,0x822cca}
SUFFIX_PIN = '492343a8d485e3e632bd928ec44f18abd442ac285a518cfb74d9ad3ee8de4ee9'


def require(ok, why):
    if not ok:
        raise ValueError(why)


def sha(b): return hashlib.sha256(b).hexdigest()


def pin(path, digest):
    raw = path.read_bytes()
    require(sha(raw)==digest, 'digest '+str(path))
    return raw


def rows(raw): return csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t')
def hx(s): return int(s,16) if s else 0
def pack(n): return struct.pack('<I',n)
def table(header, items): return (header+'\n'+''.join('\t'.join(map(str,row))+'\n' for row in items)).encode('ascii')


def change(before, after, wanted):
    """Byte-identical rows outside a nonempty exact set of stop -> service edits."""
    require(wanted and before.endswith(b'\n') and after.endswith(b'\n'), 'delta LF/empty')
    seen=set()
    for old,new in zip(io.BytesIO(before),io.BytesIO(after),strict=True):
        if old==new: continue
        a,n,k,o,m,kind,t,why=old[:-1].split(b'\t')
        pc=hx(a)
        require(pc in wanted and pc not in seen and m==b'CALL' and kind==b'stop','unrelated change '+hex(pc))
        floor=wanted[pc][0]=='floor_value'
        require((n,k,t,why)==((b'5',b'3',b'0x69521e',b'call-thunk') if floor else
                (b'6',b'4',b'',b'import:'+wanted[pc][1].encode())), 'old contact '+hex(pc))
        require(new==b'\t'.join([a,n,k,o,m,b'service',t,b'\n']), 'noncanonical service delta')
        seen.add(pc)
    require(seen==wanted.keys(), 'missing changed sites')


def service_delta(old,new,wanted):
    lines=old.splitlines(keepends=True)
    lines.extend(f'{p:#x}\t{name}\t{imp}\n'.encode() for p,(name,imp) in wanted.items())
    require(new==lines[0]+b''.join(sorted(lines[1:])), 'service ledger drift')


def evidence(args):
    b=args.root/'runs/sho-transcendentals-913311e'; g=b/'generated'
    idx=json.loads(pin(b/'INDEX.json',INDEX)); first=json.loads(pin(g/'generated.json',CAT))
    program=pin(g/'program.cpp',first['files']['program.cpp'])
    require(first['files']['sites.tsv']==W28,'W28 sites declaration')
    sites=pin(g/'sites.tsv',W28); services=pin(g/'services.tsv',first['files']['services.tsv'])
    def unique_object(pairs):
        result=dict(pairs); require(len(result)==len(pairs),'duplicate catalog field')
        return result
    def successor(folder,catalog,ledger,wanted):
        data=pin(folder/'generated.json',catalog) if catalog else (folder/'generated.json').read_bytes()
        meta=json.loads(data,object_pairs_hook=unique_object); files=meta['files']
        require(meta['space']==first['space'] and files.keys()==first['files'].keys(),'catalog schema')
        if ledger:
            require(meta['inputs']['compiler']['runs/sho-numeric-abi-913311e/approved.tsv']==NUMERIC_PIN,'W29 permit')
        elif wanted:
            require(meta['inputs']['compiler']['runs/sho-aligned-storage-913311e/approved.tsv']==args.approved_sha,'post permit')
            if args.baseline:
                require(meta['inputs']['compiler']['runs/sho-numeric-abi-913311e/approved.tsv']==NUMERIC_PIN,'post numeric permit')
        for label in ('functions','listing','client','policy'):
            require(meta['inputs'][label]==first['inputs'][label],'input drift '+label)
        for label in ('program.cpp','unlisted.bin','gaps.tsv'):
            require(files[label]==first['files'][label],'topology change '+label)
            pin(folder/label,files[label])
        if ledger: require(ledger==files['sites.tsv'],'successor ledger pin')
        new=pin(folder/'sites.tsv',files['sites.tsv']); svc=pin(folder/'services.tsv',files['services.tsv'])
        if wanted:
            change(sites,new,wanted); service_delta(services,svc,wanted)
        else:
            require(sha(data)==(CAT29 if args.baseline else CAT) and new==sites and svc==services,'identity control drift')
        return new,svc,sha(data)
    catalog=CAT
    if args.baseline:
        require((args.baseline_sha,args.baseline_catalog_sha)==(W29,CAT29),'not sealed W29')
        sites,services,catalog=successor(args.baseline,CAT29,W29,NUMERIC)
    return b,idx,first,sites,services,program,catalog,successor


@dataclass
class Contact:
    pc: int
    slot: int
    form: str
    owner: int=0
    start: int=0
    push: int=0
    size: int=0
    end: int=0
    first: str=''
    holds: set=field(default_factory=set)

    def row(self):
        p=self.pc
        return f'{p:#x}\t{self.owner:#x}\t{p+6:#x}\t{self.slot:#x}\t{NAMES[self.slot][0]}\t{self.push:#x}\t{self.size:#x}\t{"0x10" if self.slot==ALIGNED else ""}\t{p+6:#x}\n'.encode()


def permit(raw, contacts):
    require(raw.startswith(HEAD) and raw.endswith(b'\n') and len(raw)>len(HEAD),'permit schema/nonempty')
    prior=0; result={}
    for line in io.BytesIO(raw[len(HEAD):]):
        pc=hx(line.partition(b'\t')[0]); x=contacts.get(pc)
        require(pc>prior and x and x.end and not x.holds and line==x.row(),'not exact eligible ordered subset '+hex(pc))
        prior=pc; result[pc]=NAMES[x.slot]
    return result


class PE:
    def __init__(self,raw):
        self.raw=raw; opt=self.word(60)+24; self.sec={}
        require(self.word(opt+28)==BASE and self.word(opt+16)+BASE==0x694faa,'image base/entry')
        for i in range(struct.unpack_from('<H',raw,opt-18)[0]):
            name,n,rva,size,f=struct.unpack_from('<8sIIII',raw,opt+224+40*i)
            self.sec[name.rstrip(b'\0')]=(BASE+rva,min(n,size),f,size)
        require(self.sec[b'.text']==(LO,END-LO,4096,4861952),'code section')
        self.config=BASE+self.word(opt+176); desc=BASE+self.word(opt+104); imports={}
        while self.u(desc+12):
            dll=self.cstr(BASE+self.u(desc+12)); iat=BASE+self.u(desc+16); q=BASE+(self.u(desc) or self.u(desc+16))
            while self.u(q):
                v=self.u(q)
                if iat in NAMES:
                    require(self.u(iat)==v and iat not in imports,'IAT identity')
                    imports[iat]=dll+'!'+self.cstr(BASE+v+2)
                iat+=4; q+=4
            desc+=20
        require(imports=={k:v[1] for k,v in NAMES.items()},'physical imports')

    def word(self,pos): return struct.unpack_from('<I',self.raw,pos)[0]
    def offset(self,va):
        for start,n,pos,_ in self.sec.values():
            if start<=va<=start+n-4: return pos+va-start
        raise ValueError('unbacked metadata '+hex(va))
    def u(self,va): return self.word(self.offset(va))
    def cstr(self,va):
        p=self.offset(va); return self.raw[p:self.raw.index(b'\0',p)].decode('ascii')
    def code(self,p,n): return self.raw[p-BASE:p-BASE+n]

    def census(self):
        contacts={}
        for slot in NAMES:
            for m in re.finditer(re.escape(pack(slot)),self.raw):
                p=m.start()+BASE-2; op=self.code(p,2)
                require(LO<=p<END and p not in contacts, 'slot outside code')
                form={b'\xff\x15':'CALL',b'\xff\x25':'JMP'}.get(op,'MOV')
                require(form!='MOV' or op[0]==139 and op[1]&199==5,'unknown operand')
                contacts[p]=Contact(p,slot,form)
        require(Counter(c.slot for c in contacts.values())=={PLAIN:104, ALIGNED:100},'slot counts')
        return dict(sorted(contacts.items()))

    def exception_roles(self,frames):
        kinds=defaultdict(set); installers={}; scopes={self.u(p-4) for p,a in frames.items() if a[0]=='open'}
        def add(kind,addr):
            if LO<=addr<END: kinds[kind].add(addr)
        table=self.u(self.config+64)
        for j in range(self.u(self.config+68)): add('safe',BASE+self.u(table+4*j))
        for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0',re.S).finditer(self.raw,4096,END-BASE):
            pc=BASE+m.start(); target=self.u(pc+1); add('fs',target); installers[pc]=target
            if self.code(pc-7,3)==b'\x6a\xfe\x68': scopes.add(self.u(pc-4))
        for s in scopes:
            j=0
            while True:
                record=s+16+12*j; level=self.u(record); filt=self.u(record+4); dest=self.u(record+8)
                if level!=0xfffffffe and level>=j or not LO<=dest<END or filt and not LO<=filt<END: break
                add('scope',filt); add('scope',dest); j+=1
            require(j,'empty scope')
        start,n,_,_=self.sec[b'.rdata']
        for p in range(start,start+n-3,4):
            if self.u(p) not in (0x19930520,0x19930521,0x19930522): continue
            unwind,block=self.u(p+8),self.u(p+16)
            for i in range(self.u(p+4)): add('unwind',self.u(unwind+8*i+4))
            for i in range(self.u(p+12)):
                addr=block+20*i; first=self.u(addr+16)
                for k in range(self.u(addr+12)): add('catch',self.u(first+16*k+12))
        require({k:len(v) for k,v in kinds.items()}==dict(safe=6870,fs=6870,scope=16,unwind=14773,catch=1457) and len(scopes)==9,'EH provenance')
        return kinds,installers


class Layout:
    def __init__(self,owners,program):
        self.ranges=[]; self.ordinary=set(); self.parts=[]; self.calls={}; self.frames={}
        for row in rows(owners):
            a=hx(row['entry_va'])
            if row['thunk']=='0' and row['name'].startswith('FUN_'): self.ordinary.add(a)
            for interval in row['inclusive_ranges'].split(';'):
                lo,hi=map(hx,interval.split('-')); self.ranges.append((lo,hi+1,a))
        self.ranges.sort(); self.keys=[r[0] for r in self.ranges]
        require(all(x[1]<=y[0] for x,y in zip(self.ranges,self.ranges[1:])),'overlapping ranges')
        for line in program.splitlines():
            if not line.startswith(b'{0x'): continue
            a,b,c,*other=line[1:-2].split(b','); p,t,z=map(hx,(a,b,c))
            if len(other)==1:
                require(self.owner(p)==z==self.owner(t-1),'dispatch owner'); self.parts.append((p,t,z))
            else:
                self.calls[p]=(t,z)
                if other:
                    act,size,ret,pair=other; self.frames[p]=(act.split(b'::')[1].decode(),int(size),hx(ret),hx(pair))
        require((len(self.parts),len(self.calls),len(self.frames))==(45790,61385,16),'program geometry')
        for p,(act,n,ret,pair) in self.frames.items():
            other,m,_,back=self.frames[pair]
            require({act,other}=={'open','close'} and n==m and back==p and self.owner(pair)==self.owner(p)
                    and self.owner(ret)==self.calls[p][0],'frame provenance')

    def owner(self,p):
        i=bisect_right(self.keys,p)-1
        return self.ranges[i][2] if i>=0 and p<self.ranges[i][1] else 0


def collar(x,pe,tiles,layout):
    def tile(a,n,m): return tiles.get(a)==(n,x.owner,m,'native',0,'')
    p=x.pc; aligned=x.slot==ALIGNED
    if p not in tiles: return 'unlisted'
    n,x.owner,m,k,t,why=tiles[p]; expected=NAMES[x.slot][1]
    require((n,m,k,t)==(6,x.form,'stop',0),'import shape '+hex(p))
    if m=='JMP':
        require(why=='indirect-or-local-branch','JMP retention'); return 'indirect-transfer'
    require(why==('import:' if m=='CALL' else 'import-value:')+expected,'named import '+hex(p))
    if m!='CALL': return 'import-value'
    if x.owner not in layout.ordinary: return 'owner'
    for width,byte in ((2,106),(5,104)):
        if tile(p-width,width,'PUSH') and pe.code(p-width,1)==bytes([byte]):
            x.push=p-width; x.size=int.from_bytes(pe.code(x.push+1,width-1),'little',signed=True); break
    if not x.push or x.size<=0: return 'no-positive-literal'
    x.start=x.push-(2 if aligned else 0)
    if aligned and not (tile(x.start,2,'PUSH') and pe.code(x.start,2)==b'\x6a\x10'): return 'alignment'
    if not tile(p+6,3,'ADD') or pe.code(p+6,3)!=bytes([131,196,8 if aligned else 4]): return 'cleanup'
    a=p+9; raw=pe.code(a,4)
    patterns=[('TEST','85c0'),('CMP','3bc3'),('MOV','8945d4' if aligned else '89460c')]
    if aligned and 0<raw[3]<128: patterns.append(('MOV','894424'+raw[3:].hex()))
    for m,signature in patterns:
        n=len(signature)//2
        if raw[:n].hex()==signature and tile(a,n,m):
            x.first=signature; x.end=a+n; return ''
    return 'result'


class Graph:
    def __init__(self,n):
        self.step=bytearray(n); self.back=bytearray(n); self.dest={}; self.sources=defaultdict(list); self.returns=set()

    def edge(self,a,b): self.dest[a]=b; self.sources[b].append(a)
    def linear(self,a,b): self.step[a]=self.back[b]=b-a

    def walk(self,roots,reverse,overlay,cut=(),omit_calls=()):
        parent=dict.fromkeys(sorted(roots)); todo=deque(parent)
        while todo:
            a=todo.popleft()
            if a in cut: continue
            if reverse:
                n=6 if a-6 in overlay else self.back[a]; b=a-n
                for target in self.sources.get(a,()):
                    if target not in parent and target not in omit_calls: parent[target]=a; todo.append(target)
            else:
                n=6 if a in overlay else self.step[a]; b=a+n; target=self.dest.get(a)
                if target and target not in parent and a not in omit_calls: parent[target]=a; todo.append(target)
            if n and b not in parent: parent[b]=a; todo.append(b)
        return parent


def census(sites,services,pe,layout,contacts,policy,roles):
    graph=Graph(END+1); shape=bytearray(END-BASE); tiles={}; relevant={q for p in contacts for q in range(p-7,p+13)}
    parts=iter(layout.parts); cursor,stop,owner=next(parts); pending=last=prev=0
    ledger=io.BytesIO(sites); require(ledger.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites schema')
    seen=set(); counts=Counter(); mandatory=set(); calls=0; registrations={}; labels={}; named=Counter()
    for line in ledger:
        v,n,_,o,m,k,t,why=line[:-1].decode('ascii').split('\t'); p=hx(v); n=int(n); w=hx(o); t=hx(t); b=p+n
        if not (p==cursor and owner==w and b<=stop): raise ValueError('geometry '+v)
        if b==stop: cursor,stop,owner=next(parts,(0,0,0))
        else: cursor=b
        counts[k]+=1; shape[p-BASE:b-BASE]=bytes(range(1,n+1))
        if p in relevant: tiles[p]=(n,w,m,k,t,why)
        if p in policy:
            require(k=='stop' and why=='offline:'+policy[p],'policy '+v); seen.add(p)
            if t: roles['denied'].add(t)
        if p in BOUNDARIES:
            require(k=='stop','retained refusal '+v); mandatory.add(p)
        if k in ('bind','invoke','data','initializer','service'): roles[k].add(p)
        if k in ('call','initializer'):
            require(layout.calls.get(p)==(t,b),'edge '+v); calls+=1
        if k=='stop':
            if re.search(r'!(_?aligned_|malloc|free|realloc|calloc|_errno|_invalid_parameter|_set_invalid|_set_new|_callnew)',why):
                roles['retained-import'].add(p); named[why]+=1
            if w in (0x694bed,0x694ce9,0x69572e,0x695734) or p in (0x6dece1,0x8a30ed): labels[p]=why
        if w and k=='ret': graph.returns.add(p)
        if w and k not in ('stop','ret'):
            if m!='JMP' and b==cursor and owner==w: graph.linear(p,b)
            if t and k in ('branch','call','initializer'): graph.edge(p,t)
        if t==0x694c8c:
            require(k=='call' and m=='CALL' and pending and last==p and prev==w,'registration origin '+v)
            target=pe.u(pending+1); require(LO<=target<END,'exit target')
            registrations[p]=(pending,target); roles['exit'].add(target); roles['registration'].add(p)
        if m=='PUSH': pending=p if n==5 and pe.code(p,1)==b'\x68' else 0
        elif m not in ('MOV','MOVSS') or last!=p or prev!=w: pending=0
        last=b; prev=w
    require(not cursor and sum(counts.values())==1422697 and calls==len(layout.calls),'tiling')
    require(seen==policy.keys() and len(roles['denied'])==26 and mandatory==BOUNDARIES,'policy or old gates')
    require(roles['service']==services.keys() and (counts['bind'],counts['invoke'],counts['data'],counts['initializer'])==(3,5,1,1),'authority drift')
    require(len(registrations)==1084 and len(roles['exit'])==1080,'registration count')
    require(labels[0x694da1]=='offline:crt.constructor_dispatch' and labels[0x694bff]=='import-value:MSVCR80.dll!_decode_pointer'
            and labels[0x694c05]=='not-near-direct-call' and labels[0x694c13]=='import:MSVCR80.dll!_onexit'
            and labels[0x8a30ed]=='not-near-direct-call' and labels[0x69572e]==labels[0x695734]=='indirect-or-local-branch',
            'initializer or registration gates')
    for x in contacts.values():
        reason=collar(x,pe,tiles,layout)
        if reason: x.holds.add(reason)
    return graph,shape,registrations,counts,named


def ingress(pe,windows,shape,sites,layout,export,compiler):
    at={a:x for x in windows.values() for a in range(x.start,x.end)}
    require(len(at)==sum(x.end-x.start for x in windows.values()),'overlapping candidates')
    contacts=[]; events=Counter()
    def hit(a,b,kind,own=False,embedded=False):
        x=at.get(b)
        if not x: return
        state='source' if b==x.start else 'own' if own and a==x.pc and b==x.pc+6 else 'embedded' if embedded else 'hold'
        if state=='hold': x.holds.add('ingress:'+kind)
        events[kind]+=1; contacts.append((hex(x.pc),hex(a),hex(b),kind,state))
    for a,b,o in layout.ranges: hit(o,a,'range'); hit(o,o,'entry')
    for a,b,o in layout.parts: hit(o,a,'dispatch')
    for p,(t,z) in layout.calls.items(): hit(p,t,'program.target'); hit(p,z,'program.resume')
    for m in re.finditer(rb'(?m)^(0x\w+)\t(\d+)\t\d+\t\w*\t([^\t]+)\t\w+\t(0x\w*)?\t',sites):
        p=hx(m[1]); events['ledger']+=1
        if m[4]: hit(p,hx(m[4]),'ledger.target')
        if m[3]==b'CALL': hit(p,p+int(m[2]),'ledger.resume',True)
    require(events['ledger']==1422697,'ledger scan')
    for m in re.finditer(rb'[\x40-\x8a]\x00',pe.raw):
        if m.start()>=2: hit(m.start()-2,pe.word(m.start()-2),'file.le32')
    end=4096+pe.sec[b'.text'][3]
    for m in re.compile(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f(?=[\x80-\x8f])').finditer(pe.raw,4096,end):
        i=m.start(); op=pe.raw[i]; n=6 if op==15 else 5 if op in (232,233) else 2
        if i+n>end: continue
        d=struct.unpack_from('<b' if n==2 else '<i',pe.raw,i+(2 if op==15 else 1))[0]
        p=i+BASE; depth=shape[i] if i<len(shape) else 0
        kind='unlisted' if not depth else 'head' if depth==1 else 'embedded'
        hit(p,(p+n+d)&0xffffffff,'raw.'+kind,embedded=depth>1)
        if op==232: hit(p,p+n,'raw.resume.'+kind,embedded=depth>1)
        events['relative']+=1
    key='runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz'
    def get(s): return pin(export/'indexed'/('sho.text.jsonl.gz'+s),compiler[key+s])
    widths=get('.widths'); stream=pin(export/'indexed/sho.text.jsonl.gz','fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    pattern=re.compile(rb'\["(?:ram|const)",([4-9]\d{6}),\d+\]'); exact=set()
    for band in rows(get('.tsv')):
        off=int(band['file_offset']); data=gzip.decompress(stream[off:off+int(band['compressed_bytes'])]); prev=-1
        events['typed']+=data.count(b'\n'); selector=int(band['widths_offset']); cursor=0
        for m in pattern.finditer(data):
            if m.start()<prev or int(m[1]) not in at: continue
            i=data.rfind(b'\n',0,m.start())+1; prev=data.index(b'\n',m.end()); selector+=data.count(b'["space",',cursor,i); cursor=i
            p,n,form,ops=json.loads(data[i:prev]); x=windows.get(p)
            if x:
                tmp=['unique',388864,4]; esp=['register',16,4]
                require(n==6 and form=='CALL' and widths[selector:selector+1]==b'\x08' and ops==[
                    ['COPY',tmp,[['ram',x.slot,4]]],['INT_SUB',esp,[esp,['const',4,4]]],
                    ['STORE',None,[['space','ram',0],esp,['const',p+6,4]]],['CALLIND',None,[tmp]]], 'typed FF15')
                exact.add(p)
            for j,(op,out,args) in enumerate(ops):
                for k,node in enumerate([out,*args]):
                    if node and node[0] in ('const','ram'): hit(p,node[1],'typed.'+op, bool(x and j==2 and k==3))
        events['selectors']+=data.count(b'["space",')
    require(exact==windows.keys() and events['typed']==1422697 and events['selectors']==len(widths),'typed retention')
    return contacts,events


def role_inputs(root,b,idx,compiler,layout,pe,roles,services):
    def check(name): return json.loads(pin(b/'checks'/name,idx['integrity']['checks/'+name]))
    bindings=check('service-bindings.json'); ctor=check('constructors.json')
    require(bindings['ok'] and bindings['callbacks']==['0x694ec8','0x6958aa'] and bindings['helper']=='0x695734'
            and bindings['cpp_stopped']=='0x694da1' and bindings['typed_edges']==16 and not ctor['authorized'] and ctor['sites_sha256']==W28,'W28 activation')
    roles['activation']={0x694faa,0x694ec8,0x6958aa,0x4012b0,0x695734}
    require((pe.u(0x8a68d4),pe.u(0x8a68d8),pe.u(0x8a68dc))==(0,0x694ec8,0x6958aa),'C slots')
    roles['review']={hx(r['entry']) for r in check('startup.json')['native_review'] if r['review_only']}
    for r in rows(pin(b/'checks/constructors.tsv',CTOR)):
        a=hx(r['root']); s=hx(r['slot_va']); require(pe.u(s)==a,'ctor table')
        if a==0x89b560:
            require((s,r['slot_index'],r['first_site'],r['class'])==(0x8a6660,'1798','0x89b588','blocked-certain'),'detached slot')
        roles['detached'].add(a)
    require(len(roles['detached'])==1301 and len(roles['review'])==9,'review roots')
    w='runs/sho-script-owners-913311e/checks/preflight.json'; prior=json.loads(pin(root/w,compiler[w]))
    roles['script']={hx(a) for a in prior['records']}
    for entry in prior['summary']['clear_destination_closures'].values(): roles['script'].update(map(hx,entry['owners']))
    require(len(roles['script'])==42,'script closure')
    for name,digest in [('PropertyRoots/anchors','a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab'),
                        ('PropertyRoots/refusals','d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610'),
                        ('ProtocolRoots/anchors','c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9'),
                        ('ProtocolRoots/refusals','261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b')]:
        for r in rows(pin(root/'runs/sho-script-owners-913311e/output'/(name+'.tsv'),digest)):
            roles['script-doc'].add(hx(r['entry']))
            if LO<=hx(r['witness'])<END: roles['script-doc'].update(map(hx,(r['witness'],r['owner'])))
    roles['registration-helper']={0x694c8c,0x694bed}; roles['old-refusal']=BOUNDARIES|{0x6a3f3f,0x5a73e3,0x5a743e}
    roles['frames']=set(layout.frames)|{x[2] for x in layout.frames.values()}|{layout.calls[p][0] for p in layout.frames}
    roles['release']={p for p,(svc,_) in services.items() if svc.startswith('release_')}
    roles['prior-alloc']={p for p,(svc,_) in services.items() if svc.startswith('allocate_')}
    roles['guard-service']={p for p,(svc,_) in services.items() if svc in ('period_begin','period_end','time_get','load_cursor','register_class','move_secure')}
    roles['guard-service'].update((0x7b2495,0x68b59c,0x68b5d2,0x62350f))
    require(len(roles['release'])==10 and len(roles['prior-alloc'])==992,'lifetime bindings')
    for rel in ('sho-allocation-sites-913311e','sho-release-sites-913311e'):
        key='runs/'+rel+'/approved.tsv'
        for row in rows(pin(root/key,compiler[key])):
            p=hx(row['pc']); require(services[p][0]==row['service'] and hx(row['resume'])==p+5,'previous rule')
            if p in roles['release']:
                require(pe.code(p-8,8).hex()=='8b430485c0740950','guarded release source')
                roles['release-collar'].update(range(p-8,p+23))
    for key,digest in idx['source_snapshot'].items():
        if not key.startswith('tools/lift/whole/') or not key.endswith(('.hpp','.cpp')): continue
        src=pin(b/'source'/key,digest)
        text=re.sub(rb'//[^\r\n]*|/\*.*?\*/',b' ',src,flags=re.S)
        for word in re.findall(rb'\b0[xX]([\da-fA-F]{1,8})[uUlL]*\b',text):
            a=hx(word)
            if LO<=a<END and layout.owner(a): roles['guard-literal'].add(a)
        if key.endswith('ctor_sources.hpp'):
            for wrap,caller in re.findall(rb'^    \{(0x[0-9a-f]+), (0x[0-9a-f]+), 0x[0-9a-f]+\},',src,re.M):
                w,r=map(hx,(wrap,caller)); require(r in roles['detached'] and layout.calls[r+5]==(w,r+10) and layout.calls[w+70]==(0x68b550,w+75),'paired provenance')
                roles['paired'].update((r,w))
    require(len(roles['paired'])==292 and {0x694da1,0x623e4f,0x68b59c,0x7b2495}<=roles['guard-literal'],'guard markers')
    kinds,installers=pe.exception_roles(layout.frames); roles['handlers']=set.union(*kinds.values()); roles['installer']=set(installers)
    require(len(roles['handlers'])==23116 and installers[0x89b562]==0x888a1b,'exception metadata')
    return {k:len(v) for k,v in kinds.items()},installers


def expose(windows,roles,layout,g,pe,registrations):
    paths=[]; profiles={}; overlay=set(windows)
    roles['retained-import'].difference_update(windows)
    roots={'activation','review','exit','detached','script','script-doc','handlers','denied','frames','paired','registration-helper'}
    protected={'policy','evidence','denied','handlers','exit','script','script-doc','activation','frames','bind','invoke','initializer','data',
               'old-refusal','paired','registration-helper','guard-literal','detached'}
    sinks=protected|{'release','release-collar','prior-alloc','registration','guard-service','retained-import'}
    require(registrations[0x89b5be]==(0x89b5b9,0x8a30d0) and pe.code(0x89b5b9,10).hex()=='68d0308a00e8c996dfff'
            and layout.calls[0x694c90]==(0x694bed,0x694c95) and layout.frames[0x694bf4]==('open',20,0x6955c0,0x694c7d),'registration capsule')
    require({m.start() for m in re.finditer(re.escape(pack(0x89b560)),pe.raw)}=={0x8a6660-BASE},'ctor root word')
    # Registration's direct helper has a mandatory _decode_pointer stop before any exit dispatch.
    # Its paired entry/return and all prior stops are fixed by the baseline topology checks.
    require(not g.step[0x694bff] and 0x694bff not in g.dest and g.dest[0x694c90]==0x694bed and
            all(g.step[a]==z-a for a,z in zip((0x694c8c,0x694bed,0x694bef,0x694bf4,0x694bf9),
                                               (0x694c90,0x694bef,0x694bf4,0x694bf9,0x694bff))), 'helper cut')
    # Exact detached exception: unique table word, no second detached issuer,
    # no published direct call into this owner, no authorization to enter it.
    require(not any(layout.owner(t)==0x89b560 for t,z in layout.calls.values()) and
            DETACHED not in g.walk(roles['detached']-{0x89b560},False,overlay),'other constructor caller')
    require(not g.step[0x8a30ed] and 0x8a30ed not in g.dest and not layout.owner(0x8a30ed),'orphan exit refusal')
    # A call's own conditional resume is not a universal RET edge. Find an actual
    # caller target reaching the collar and an actual RET on the suffix with nested
    # calls kept opaque, then expose only that caller's single stated continuation.
    matched={}; match_rows=[]
    for p,x in windows.items():
        local=g.walk([p+6],False,overlay,{0x89b5be},layout.calls)
        returns=sorted(g.returns.intersection(local))
        if not returns: continue
        before=g.walk([p],True,overlay,(),layout.calls)
        for t in sorted(before):
            for src in g.sources.get(t,()):
                if src not in layout.calls: continue
                target,resume=layout.calls[src]; require(target==t,'caller target mismatch')
                matched.setdefault(p,[]).append((src,resume))
                match_rows.append((hex(p),hex(t),hex(src),hex(resume),';'.join(map(hex,returns))))
    for name,points in sorted(roles.items()):
        owners={layout.owner(a) for a in points}-{0}; profiles[name]={'sites':len(points),'owners':len(owners)}
        for p,x in windows.items():
            if any(a in points for a in range(x.start,x.end)):
                x.holds.add('overlap:'+name)
            if name in protected and x.owner in owners and not (p==DETACHED and name=='detached'):
                x.holds.add('owner:'+name)
    for reverse,names in ((False,roots),(True,sinks)):
        direction='to' if reverse else 'from'
        for name in sorted(names):
            for phase,added in (('stopped',set()),('projected',overlay)):
                tree=g.walk(roles[name],reverse,added); count=0
                for p,x in windows.items():
                    endpoint=p+6 if reverse else next((a for a in range(x.start,x.end) if a in tree),None)
                    if endpoint not in tree: continue
                    count+=1; seq=[]; cursor=endpoint
                    while cursor is not None: seq.append(cursor); cursor=tree[cursor]
                    if not reverse: seq.reverse()
                    # A held free/CRT import is a protected frontier, not an admitted lifetime effect.
                    state='frontier' if name=='retained-import' else 'hold'
                    if p==DETACHED:
                        if not reverse and name=='detached' and seq[0]==0x89b560:
                            state='detached-only'
                        if reverse and 0x89b5be in seq and name in {'registration','registration-helper','frames','guard-literal'}:
                            state='registration-cut'
                    if state=='hold': x.holds.add(direction+':'+name)
                    arcs=';'.join(f'{a:#x}>{b:#x}' for a,b in zip(seq,seq[1:]) if a in added or layout.owner(a)!=layout.owner(b))
                    paths.append((hex(p),phase,direction,name,state,hex(seq[0]),hex(seq[-1]),len(seq),arcs))
                profiles[name][direction+'_'+phase]=[len(tree),count]
                if reverse and added:
                    for p,parents in matched.items():
                        for caller,resume in parents:
                            if resume not in tree: continue
                            seq=[]; cursor=resume
                            while cursor is not None: seq.append(cursor); cursor=tree[cursor]
                            arcs=';'.join(f'{a:#x}>{b:#x}' for a,b in zip(seq,seq[1:]) if a in added or layout.owner(a)!=layout.owner(b))
                            state='frontier' if name=='retained-import' else 'hold'
                            if state=='hold': windows[p].holds.add('matched:'+name)
                            paths.append((hex(p),phase,'return:'+hex(caller),name,state,hex(resume),hex(seq[-1]),len(seq),arcs))
    # Independently check for non-registration routes into the detached frame/guard sinks.
    isolated=g.walk([DETACHED+6],False,overlay,{0x89b5be})
    for name in ('frames','guard-literal','registration-helper'):
        if roles[name].intersection(isolated): windows[DETACHED].holds.add('outside-registration:'+name)
    require(0x89b5be in isolated and 0x694bff not in isolated,'detached registration path')
    return profiles,paths,match_rows


def peer_check(args,windows,sites,svc,program,catalog):
    """Compare a pinned, non-authorizing CrtBinding projection and its predecessor RVAs."""
    peer=json.loads(pin(args.peer,args.peer_sha)); before=peer['baseline']; w29=catalog==CAT29
    b=args.root/'runs'/('sho-numeric-abi-913311e' if w29 else 'sho-transcendentals-913311e')
    idx=json.loads(pin(b/'INDEX.json','c8b9a7b9984fb2e1610e018f74aec72a043f7b26f8507ef1e29850ab5771d109' if w29 else INDEX))
    def source(file):
        key='tools/lift/whole/'+file
        return pin(b/'source'/key,idx['source_snapshot'][key])
    names=[s.strip() for s in source('service.hpp').split(b'enum class Service {')[1].split(b'};')[0].strip().split(b',')]
    require(len(names)==(40 if w29 else 36),'service ordinal basis')
    triples=b''.join(struct.pack('<III',hx(a),hx(n),names.index(s)) for a,n,s in
                   re.findall(rb'\{(0x\w+?)u,(0x\w+?)u,Service::(\w+)\},',program))
    pairs=b''.join(struct.pack('<III',*map(hx,t)) for t in re.findall(rb'\{(0x\w+), (0x\w+), (0x\w+)\},',source('ctor_sources.hpp')))
    require(len(triples)==12000 and sha(triples)==before['storage_sha256'] and len(pairs)==146*12 and
            sha(pairs)==before['constructor_pairs_sha256'],'binding prior storage or ctor projection')
    require(peer['ok'] and peer['baseline_catalog']==catalog and peer['baseline_sites']==sha(sites)
            and peer['approved_sha256']==sha(HEAD+b''.join(x.row() for x in windows.values())), 'binding diagnostic identity')
    require((before['blocks'],before['edges'],before['services'],before['stops'])==
            (45790,61385,sites.count(b'\tservice\t'),sites.count(b'\tstop\t')),'binding counts')
    additions=bytearray(); crt=bytearray(); projected=hashlib.sha256(); prior=0
    image=pin(b/'build/skyrace-offline.exe',idx['link']['sha256'])
    require(before['pe_sha256']==sha(image) and before['map_sha256']==idx['integrity']['build/skyrace-offline.map'],'binding image')
    off=struct.unpack_from('<I',image,60)[0]+264
    name,n,va,size,f=struct.unpack_from('<8sIIII',image,off)
    require(name.rstrip(b'\0')==b'.text' and n<=size and triples in image and pairs in image,'binding fixed tables')
    targets=defaultdict(set); calls=0
    for (p,x),r in zip(windows.items(),peer['proposed'],strict=True):
        service,imp=NAMES[x.slot]; aligned=x.slot==ALIGNED
        require((r['pc'],r['service'],r['ordinal'])==(hex(p),service,len(names)+aligned),'binding family or ordinal')
        require(r['consumer'].startswith({0x89:'MOV_',0x85:'TEST_',0x3b:'CMP_'}[hx(x.first[:2])]),'binding first consumer')
        old=f'{p:#x}\t6\t4\t{x.owner:#x}\tCALL\tstop\t\timport:{imp}\n'.encode(); start=sites.index(old,prior)
        projected.update(memoryview(sites)[prior:start]); prior=start+len(old)
        projected.update(old.partition(b'\tstop')[0]+b'\tservice\t\t\n')
        additions.extend(f'{p:#x}\t{service}\t{imp}\n'.encode()); crt.extend(struct.pack('<III',p,x.size,16 if aligned else 0))
        # RVA coordinates are peer observations. Independently map them to the sealed
        # host image; verify adjacent PC/immediate and transfer signatures, no execution.
        expected=([(x.start,16,'push2')] if aligned else [])+[(x.push,x.size,'push'+str(p-x.push)),(p,0,'stop'),
                  (p+6,8 if aligned else 4,'cleanup'),(p+9,0,r['consumer'])]
        last=0
        for rva,(pc,value,role) in zip(map(hx,r['previous_push_stop_cleanup_use_rvas']),expected,strict=True):
            require(max(va,last)<rva<=va+n-5 and (not last or rva-last<64),'binding coordinate')
            j=rva-va+f; begin=j-48 if not last else last-va+f+5
            prior_bytes=image[begin:j]; needle=(b'\xb9' if role=='stop' else b'\xba')+pack(pc)
            if value: needle+=b'\x41\xb8'+pack(value)
            require(image[j]==232 and needle in prior_bytes,'binding immediate '+hex(pc))
            role='push4-short' if value==4 and role=='push2' else role
            targets[role].add(rva+5+struct.unpack_from('<i',image,j+1)[0]); last=rva; calls+=1
    projected.update(memoryview(sites)[prior:]); effects=svc.splitlines(keepends=True)
    digest=sha(effects[0]+b''.join(sorted(effects[1:]+additions.splitlines(keepends=True))))
    require(len(set.union(*targets.values()))==len(targets) and all(len(s)==1 for s in targets.values()),'binding target grouping')
    require(peer['projected_crt_rule_sha256']==sha(crt) and peer['projection_sha256']['sites.tsv']==projected.hexdigest()
            and peer['projection_sha256']['services.tsv']==digest and peer['projected_services']==before['services']+len(windows)
            and peer['projected_stops']==before['stops']-len(windows),'binding hypothetical tranches')
    return dict(sha256=args.peer_sha,scope=f'{len(windows)} inert predecessor collars only; no selection',
                calls=calls,groups={k:hex(next(iter(v))) for k,v in targets.items()},projected_sites=projected.hexdigest(),
                projected_services=digest,triples=sha(crt),storage=sha(triples),pairs=sha(pairs))


def controls():
    """Invented labels/ledgers only. No instructions, state or client."""
    rejected=[]
    def deny(label,fn,*args):
        try: fn(*args)
        except ValueError: rejected.append(label); return
        raise ValueError('false acceptance '+label)
    a=Contact(0x124,PLAIN,'CALL',0x120,0x122,0x122,7,0x130)
    b=Contact(0x228,ALIGNED,'CALL',0x210,0x221,0x223,0x140,0x235)
    contacts={x.pc:x for x in (a,b)}; one=a.row(); two=b.row(); valid=HEAD+one+two
    require(permit(valid,contacts)=={a.pc:NAMES[PLAIN],b.pc:NAMES[ALIGNED]} and list(permit(HEAD+two,contacts))==[b.pc],'proper subset')
    for name,raw in [('empty',HEAD),('duplicate',HEAD+two+two),('descending',HEAD+two+one),('CR',valid.replace(b'\n',b'\r\n')),
                     ('padding',valid.replace(b'0x124',b'0x0124')),('trailing',valid+b'\n'),('no final LF',valid[:-1])]:
        deny(name,permit,raw,contacts)
    for i in range(9):
        col=two.split(b'\t'); col[i]=b'0x1'+(b'\n' if i==8 else b''); deny('column'+str(i),permit,HEAD+b'\t'.join(col),contacts)
    a.holds.add('role'); deny('role veto',permit,valid,contacts)
    want={a.pc:NAMES[PLAIN]}; line=b'0x124\t6\t4\t0x120\tCALL\t'; stop=line+b'stop\t\timport:MSVCR80.dll!malloc\n'; local=line+b'service\t\t\n'
    change(stop,local,want)
    for name,old,new in [('wrong original',stop.replace(b'malloc',b'free'),local),('wrong home',stop,local.replace(b'120',b'110')),
                         ('duplicate edit',stop+stop,local+local),('drop',stop+stop,local),('missing edit',stop,stop),('tail',stop,local+b'\n')]:
        deny(name,change,old,new,want)
    g=Graph(80); g.linear(2,4); g.edge(2,20); g.linear(20,24); g.edge(30,45); g.linear(30,35); g.edge(35,50)
    require(45 not in g.walk([2],False,set()) and 45 in g.walk([2],False,{24}) and 45 not in g.walk([2],False,{24},{30}), 'overlay or cut')
    require(45 not in g.walk([2],False,{24},(),{2}) and 2 not in g.walk([45],True,{24},(),{2}),'matched call isolation')
    for mask in (set(),{24}):
        for p in (2,4,20,24,30,35,45,50):
            forward=g.walk([p],False,mask)
            for q in (2,4,20,24,30,35,45,50): require((q in forward)==(p in g.walk([q],True,mask)),'dual closure')
    print(json.dumps(dict(rejections=rejected,duals=128,scope='invented labels only')))


def run(args):
    b,idx,first,sites,svc,program,catalog,successor=evidence(args)
    inputs=first['inputs']; compiler=inputs['compiler']; export=args.root/'runs/sho-script-owners-913311e/export'
    pe=PE(pin(args.root/'Storm Hawks Sky Race/dev/game/sho.exe',inputs['client'])); contacts=pe.census()
    layout=Layout(pin(export/'functions.tsv',inputs['functions']),program)
    services={hx(r['va']):(r['service'],r['import']) for r in rows(svc)}
    roles=defaultdict(set); policy={}
    for row in rows(pin(args.root/'tools/offline/checkpoints.tsv',inputs['policy'])):
        if row['image']=='sho' and row['if_presented'] in ('gated','unsupported'):
            policy[hx(row['primary_va'])]=row['id']; roles['evidence'].update(hx(x) for x in row['additional_evidence_vas'].split() if x!='-')
    require(len(policy)==39 and len(roles['evidence'])==120,'policy size'); roles['policy']=set(policy)
    graph,shape,regs,counts,named=census(sites,services,pe,layout,contacts,policy,roles)
    windows={p:x for p,x in contacts.items() if x.end}
    require(Counter(x.slot for x in windows.values())=={PLAIN:13,ALIGNED:42},'collar count')
    eh,installers=role_inputs(args.root,b,idx,compiler,layout,pe,roles,services)
    hits,events=ingress(pe,windows,shape,sites,layout,export,compiler)
    profiles,paths,matched=expose(windows,roles,layout,graph,pe,regs)
    role_held={p:sorted(x.holds) for p,x in windows.items() if x.holds}
    # Subtract, never add, the independently corroborated negative def/use records.
    require(sha(HEAD+b''.join(windows[p].row() for p in sorted(SUFFIX)))==SUFFIX_PIN,'paired aligned exclusions')
    for p in SUFFIX: windows[p].holds.add('independent:aligned-volatile')
    require(pe.code(0x75481d,3)==b'\x8d\x49\x00' and
            any(r[:4]==('0x753dc3','0x753c30','0x7547e2','0x7547e7') and '0x75408f' in r[4] for r in matched), 'paired plain exclusion')
    windows[0x753dc3].holds.add('independent:plain-matched-volatile')
    held={p:sorted(x.holds) for p,x in windows.items() if x.holds}
    summary=dict(authority='none',index=INDEX,catalog=catalog,sites=sha(sites),program=sha(program),services=sha(svc),
                 image=inputs['client'],owners=inputs['functions'],listing=inputs['listing'],policy=inputs['policy'],
                 profile=profiles,counts=counts,events=events,retained=named,handlers=eh,physical=len(contacts),
                 local=len(windows),held={hex(p):v for p,v in held.items()},eligible=len(windows)-len(held))
    diagnostic=windows
    if args.approved:
        raw=pin(args.approved,args.approved_sha)
        if raw==HEAD and args.post and not args.peer:
            selected={}; summary['mode']='identity-control-only'
        else:
            selected=permit(raw,contacts); diagnostic={p:windows[p] for p in selected}
        summary['checked']=args.approved_sha
        if args.post:
            post,bindings,manifest=successor(args.post,None,None,selected)
            summary['post']=dict(catalog=manifest,sites=sha(post),services=sha(bindings))
    if args.peer: summary['peer']=peer_check(args,diagnostic,sites,svc,program,catalog)
    details=[]
    for p,x in contacts.items():
        fs=';'.join(f'{a:#x}>{installers[a]:#x}' for a in roles['installer'] if layout.owner(a)==x.owner) if x.end else ''
        details.append((hex(p),hex(x.slot),x.form,hex(x.owner),hex(x.start),hex(x.end),x.first,fs,';'.join(sorted(x.holds))))
    outputs={'physical.tsv':table('pc\tslot\tform\towner\tstart\tend_exclusive\tuse\tfs_issuer\tholds',details),
             'holds.tsv':table('pc\treasons',((hex(p),';'.join(v)) for p,v in held.items())),
             'role_holds.tsv':table('pc\treasons',((hex(p),';'.join(v)) for p,v in role_held.items())),
             'matched.tsv':table('pc\ttarget\tcaller\tresume\treturns',matched),
             'ingress.tsv':table('pc\tsource\tdestination\trole\tdecision',sorted(hits)),
             'paths.tsv':table('pc\tgraph\tdirection\trole\tdecision\tfirst\tlast\tnodes\tcrossings',paths)}
    summary['digests']={k:sha(v) for k,v in outputs.items()}
    if args.out:
        args.out.mkdir(exist_ok=True,parents=True)
        for name,raw in outputs.items(): (args.out/name).write_bytes(raw)
        (args.out/'receipt.json').write_bytes((json.dumps(summary,indent=2,sort_keys=True)+'\n').encode())
    print(json.dumps({k:summary[k] for k in ('authority','sites','physical','local','eligible','held','digests')}))


def main():
    p=argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    p.add_argument('--root',type=Path,default=Path.cwd()); p.add_argument('--out',type=Path)
    p.add_argument('--approved',type=Path); p.add_argument('--approved-sha')
    p.add_argument('--baseline',type=Path); p.add_argument('--baseline-sha'); p.add_argument('--baseline-catalog-sha')
    p.add_argument('--peer',type=Path); p.add_argument('--peer-sha'); p.add_argument('--controls',action='store_true')
    p.add_argument('--post',type=Path); args=p.parse_args()
    require(bool(args.peer)==bool(args.peer_sha),'peer pair')
    if args.controls:
        require(not any((args.approved,args.approved_sha,args.baseline,args.baseline_sha,args.baseline_catalog_sha,args.post,args.peer,args.out)), 'controls only')
        controls(); return
    require(bool(args.approved)==bool(args.approved_sha) and (not args.post or args.approved),'paired permit + post')
    require(bool(args.baseline)==bool(args.baseline_sha)==bool(args.baseline_catalog_sha),'paired baseline')
    run(args)


if __name__=='__main__':
    try: main()
    except (ValueError,KeyError,OSError,struct.error) as exc: sys.exit('REFUSED: '+str(exc))
