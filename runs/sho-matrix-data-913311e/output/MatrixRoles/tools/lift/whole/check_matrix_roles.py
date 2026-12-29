"""W32 negative-only site/ingress audit. Reads inert data, never loads a client module.

The graph is a may-contact graph of published labels. No edge, service, argument,
return, handler, or callback is authorized by discovery. Local proofs are separate.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict, deque
import csv
from dataclasses import dataclass, field
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

BASE, LO, END = 0x400000, 0x401000, 0x8a37f7
W30 = 'runs/sho-aligned-storage-913311e'
W31 = 'runs/sho-mutex-issuance-913311e'
W22 = 'runs/sho-script-owners-913311e'
INDEX = 'b925dbc665976284da6d7d22688fad11e0a07ff64a622443691a4fe81b3793fe'
CAT = 'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11'
SITES = 'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380'
MUTEX_SITES = 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'
MUTEX_SVC = 'fa5fa2fb9f50e94c9f7336bc418c41306da3d0739b8585a32422f03e6f26cb88'
MUTEX_PERMIT = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
MUTEX_INDEX = '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'
MUTEX_CAT = '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'
CTOR = '2fb3928868569955019ee4435f6ca998393046a6bdb4020ca06c59add1533ddd'
# Exact tuple identities, never an IAT-slot permit.
FAMILIES = {0x696cfa: (0x8a49c0, 'matrix_translation', 'd3dx9_36.dll!D3DXMatrixTranslation'),
            0x696d18: (0x8a49ac, 'matrix_scaling', 'd3dx9_36.dll!D3DXMatrixScaling'),
            0x696d0c: (0x8a49b4, 'matrix_transpose', 'd3dx9_36.dll!D3DXMatrixTranspose')}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
CALLER_STOPS = {0x4f0ec1: 'continuation 0x4f0ecc reads four old XMM0 lanes',
                0x51a208: 'EBP-0x90 at 0x51a1fa; stopped indirect issuer 0x51a166; no ESP-local proof'}
OLD_STOPS = {0x62216d,0x65a235,0x62310a,0x5a744b,0x621368,0x6a3f21,0x6a3f34,0x68aa7c,0x604d7e,
             0x50aac3,0x895424,0x5df29f,0x897a23,0x623f00,0x420518,0x42f327,0x694da1,0x605e10}


def need(test, why):
    if not test: raise ValueError(why)


def sha(b): return hashlib.sha256(b).hexdigest()
def pin(file, digest):
    data = file.read_bytes()
    need(sha(data) == digest, 'seal mismatch: '+str(file)); return data

def hx(s): return int(s, 16) if s else 0
def rows(b): return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')
def word(b, i): return struct.unpack_from('<I', b, i)[0]
def table(header, records): return ('\t'.join(header)+'\n'+''.join('\t'.join(map(str,r))+'\n' for r in records)).encode('ascii')


class Image:
    def __init__(self,b):
        self.b=b; pe=word(b,60); opt=pe+24
        need(b[:2]==b'MZ' and b[pe:pe+4]==b'PE\0\0' and word(b,opt+28)==BASE and BASE+word(b,opt+16)==0x694faa,'PE identity')
        self.sections={}
        for i in range(struct.unpack_from('<H',b,pe+6)[0]):
            name,n,rva,m,f=struct.unpack_from('<8sIIII',b,opt+224+40*i)
            self.sections[name.rstrip(b'\0')]=(BASE+rva,f,min(m,n),m)
        need(self.sections[b'.text']==(LO,4096,END-LO,4861952),'text layout')
        self.config=BASE+word(b,opt+176)
        slots={slot:name for slot,_,name in FAMILIES.values()}; names={}
        desc=BASE+word(b,opt+104)
        while self.u(desc+12):
            dll=self.string(BASE+self.u(desc+12)); iat=BASE+self.u(desc+16); src=BASE+(self.u(desc) or self.u(desc+16))
            while self.u(src):
                if iat in slots:
                    need(iat not in names and self.u(iat)==self.u(src),'physical IAT identity')
                    names[iat]=dll+'!'+self.string(BASE+self.u(src)+2)
                iat+=4; src+=4
            desc+=20
        need(names==slots,'DLL and symbol names')

    def offset(self,a):
        for start,f,n,_ in self.sections.values():
            if start<=a<=start+n-4: return f+a-start
        raise ValueError(f'unbacked VA {a:#x}')

    def u(self,a): return word(self.b,self.offset(a))
    def string(self,a):
        i=self.offset(a); return self.b[i:self.b.index(0,i)].decode('ascii')

    def exceptions(self,frames):
        kinds=defaultdict(set); installers={}; scopes={self.u(a-4) for a in frames if frames[a][0]=='open'}
        def mark(k,a):
            if LO<=a<END: kinds[k].add(a)
        p=self.u(self.config+64)
        for i in range(self.u(self.config+68)): mark('safe',BASE+self.u(p+4*i))
        for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0',re.S).finditer(self.b,4096,END-BASE):
            i=m.start(); a=BASE+i; t=word(self.b,i+1); mark('fs',t); installers[a]=t
            if self.b[i-7:i-4]==b'\x6a\xfe\x68': scopes.add(word(self.b,i-4))
        for s in scopes:
            j=0
            while True:
                a=s+16+12*j; parent,filt,dest=(self.u(a+k) for k in (0,4,8))
                if parent!=0xfffffffe and parent>=j or not LO<=dest<END or filt and not LO<=filt<END: break
                mark('scope',filt); mark('scope',dest); j+=1
            need(j>0,'scope extent')
        start,off,n,_=self.sections[b'.rdata']
        for i in range(off,off+n-3,4):
            if word(self.b,i) not in (0x19930520,0x19930521,0x19930522): continue
            unwind,tries=word(self.b,i+8),word(self.b,i+16)
            for k in range(word(self.b,i+4)): mark('unwind',self.u(unwind+8*k+4))
            for k in range(word(self.b,i+12)):
                a=tries+20*k; handlers=self.u(a+16)
                for j in range(self.u(a+12)): mark('catch',self.u(handlers+16*j+12))
        need({k:len(v) for k,v in kinds.items()}=={'safe':6870,'fs':6870,'scope':16,'unwind':14773,'catch':1457},'exception roles')
        return kinds,installers


class Layout:
    def __init__(self,fs,program):
        self.ranges=[]; self.ordinary=set(); self.parts=[]; self.calls={}; self.frames={}; self.entries=set()
        for r in rows(fs):
            a=hx(r['entry_va']); self.entries.add(a)
            if r['thunk']=='0' and r['name'].startswith('FUN_'): self.ordinary.add(a)
            for x in r['inclusive_ranges'].split(';'):
                lo,hi=map(hx,x.split('-')); self.ranges.append((lo,hi+1,a))
        self.ranges.sort(); self.starts=[s for s,_,_ in self.ranges]
        need(all(x[1]<=y[0] for x,y in zip(self.ranges,self.ranges[1:])), 'owner overlap')
        for l in program.splitlines():
            if not l.startswith(b'{0x'): continue
            a,b,c,*rest=l[1:-2].split(b','); p,t,z=map(hx,(a,b,c))
            if len(rest)==1:
                need(self.owner(p)==self.owner(t-1)==z,'partition owner'); self.parts.append((p,t,z))
            else:
                need(p not in self.calls,'duplicate edge'); self.calls[p]=(t,z)
                if rest: self.frames[p]=(rest[0].split(b'::')[1].decode(),int(rest[1]),hx(rest[2]),hx(rest[3]))
        need((len(self.entries),len(self.parts),len(self.calls),len(self.frames))==(34243,45790,61385,16),'authority table dimensions')
        for p,(act,n,r,pair) in self.frames.items():
            oth,m,_,back=self.frames[pair]; need({act,oth}=={'open','close'} and m==n and back==p and self.owner(r)==self.calls[p][0],'paired SEH role')

    def owner(self,a):
        i=bisect_right(self.starts,a)-1
        return self.ranges[i][2] if i>=0 and a<self.ranges[i][1] else 0


class Graph:
    """Adjacency only. No state, computed transfer, operation or RET execution."""
    def __init__(self,n):
        self.step=bytearray(n); self.back=bytearray(n); self.target={}; self.sources=defaultdict(list); self.returns=set()

    def fall(self,a,b): self.step[a]=self.back[b]=b-a
    def edge(self,a,b): self.target[a]=b; self.sources[b].append(a)
    def walk(self,seeds,*,reverse=False,overlay=(),omit=()):
        parent=dict.fromkeys(sorted(seeds)); todo=deque(parent)
        while todo:
            a=todo.popleft()
            if reverse:
                n=5 if a-5 in overlay else self.back[a]; b=a-n
                for q in self.sources.get(a,()):
                    if q not in parent and q not in omit: parent[q]=a; todo.append(q)
            else:
                n=5 if a in overlay else self.step[a]; b=a+n; q=self.target.get(a)
                if q and q not in parent and a not in omit: parent[q]=a; todo.append(q)
            if n and b not in parent: parent[b]=a; todo.append(b)
        return parent


@dataclass
class Site:
    pc:int
    target:int
    owner:int=0
    start:int=0
    end:int=0
    holds:set=field(default_factory=set)

    def row(self):
        slot,name,_=FAMILIES[self.target]
        return f'{self.pc:#x}\t{self.owner:#x}\t{self.pc+5:#x}\t{self.target:#x}\t{slot:#x}\t{name}\n'.encode('ascii')


def select(raw,sites):
    need(raw.startswith(HEADER) and raw.endswith(b'\n'),'approval schema/LF')
    wanted={}; last=0
    for line in io.BytesIO(raw[len(HEADER):]):
        p=hx(line.partition(b'\t')[0]); x=sites.get(p)
        need(p>last and x and x.owner and not x.holds and p not in CALLER_STOPS and line==x.row(),f'not an ordered, exact non-vetoed tuple: {p:#x}')
        wanted[p]=x; last=p
    return wanted


def physical(image):
    raw=image.b; found={}; slots={}
    for t,(s,name,imp) in FAMILIES.items():
        need(raw[t-BASE:t-BASE+6]==b'\xff\x25'+struct.pack('<I',s),'expected FF25')
        hits=[m.start() for m in re.finditer(re.escape(struct.pack('<I',s)),raw)]
        slots[t]=hits
        need(hits==[t-BASE+2],'slot-value alias or unexpected thunk')
        need(struct.pack('<I',t) not in raw,'materialized thunk address')
    for m in re.compile(b'\xe8').finditer(raw,4096,4096+image.sections[b'.text'][3]-4):
        i=m.start(); p=i+BASE; t=(p+5+struct.unpack_from('<i',raw,i+1)[0])&0xffffffff
        if t in FAMILIES: found[p]=Site(p,t)
    need(Counter(x.target for x in found.values())=={0x696cfa:22,0x696d18:15,0x696d0c:8},'physical E8 set')
    return found


def topology(ledger,layout,sites,image,policy,roles,svc):
    graph=Graph(END+1); shape=bytearray(END-BASE); counts=Counter(); listed=set(); chain=0
    parts=iter(layout.parts); cursor,stop,owner=next(parts); lastpush=prev=last=0; registrations={}; published=seen_policy=stops=thunks=0
    lines=io.BytesIO(ledger); need(lines.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites columns')
    for line in lines:
        v,n,ops,o,m,k,t,why=line[:-1].split(b'\t'); p=hx(v); n=int(n); w=hx(o); t=hx(t); z=p+n
        need(p==cursor and w==owner and z<=stop,'untiled site '+v.decode())
        if z==stop: cursor,stop,owner=next(parts,(0,0,0))
        else: cursor=z
        counts[k]+=1; shape[p-BASE:z-BASE]=bytes(range(1,n+1))
        if w!=prev or last!=p: chain=0
        if p-5 in sites and sites[p-5].owner and sites[p-5].owner==w: sites[p-5].end=z
        if k in (b'call',b'initializer'):
            need(layout.calls.get(p)==(t,z),'nonpublished edge'); published+=1
        if p in policy:
            need(k==b'stop' and why==b'offline:'+policy[p].encode(),'offline refusal '+v.decode()); seen_policy+=1
            if t: roles['denied'].add(t)
        if p in OLD_STOPS: need(k==b'stop','retained refusal'); stops+=1
        if p in FAMILIES:
            need((n,ops,m,k,t,why)==(6,b'1',b'JMP',b'stop',0,b'indirect-or-local-branch'),'thunk itself was admitted'); thunks+=1
        if p in sites:
            x=sites[p]; need((n,ops,m,k,t,why)==(5,b'3',b'CALL',b'stop',x.target,b'call-thunk'),'stopped E8 identity')
            listed.add(p); x.owner=w; x.start=(chain or p) if w else 0
        if t in FAMILIES: need(p in sites and sites[p].target==t,'unexpected thunk-targeting transfer')
        if k in (b'bind',b'invoke',b'data',b'initializer'): roles[k.decode()].add(p)
        if k==b'service': need(p in svc,'unbound service')
        if k==b'ret' and w: graph.returns.add(p)
        if w and k not in (b'stop',b'ret'):
            if m!=b'JMP' and cursor==z and owner==w: graph.fall(p,z)
            if t and k in (b'call',b'branch',b'initializer'): graph.edge(p,t)
        if t==0x694c8c:
            need(k==b'call' and lastpush and prev==w and last==p,'unproved exit registration'); exitpc=image.u(lastpush+1)
            need(LO<=exitpc<END,'exit address'); registrations[p]=exitpc
        if m==b'PUSH': lastpush=p if n==5 and image.b[p-BASE]==104 else 0
        elif m not in (b'MOV',b'MOVSS') or last!=p or prev!=w: lastpush=0
        chain=(chain or p) if w and k==b'native' and not m.startswith(b'J') else 0
        prev=w; last=z
    need(len(registrations)==1084 and len(set(registrations.values()))==1080,'registration population')
    roles['registration']=set(registrations); roles['exit']=set(registrations.values())
    need(not cursor and sum(counts.values())==1422697 and published==len(layout.calls) and counts[b'service']==len(svc),'incomplete ledger')
    need(seen_policy==len(policy)==39 and stops==len(OLD_STOPS) and thunks==3 and len(roles['denied'])==26,'old stops missing')
    need([counts[k] for k in (b'bind',b'invoke',b'data',b'initializer')]==[3,5,1,1],'existing special authority drift')
    # Conservative packet: entire single straight predecessor chain after nearest
    # transfer, extending through the complete first resume instruction. A same-owner
    # normal branch may enter at its start, not partway through the packet.
    for p,x in sites.items():
        if p not in listed: x.holds.add('unlisted-E8'); continue
        if not x.owner: x.holds.add('orphan'); continue
        if x.owner not in layout.ordinary: x.holds.add('nonordinary-owner')
        if not x.end: x.holds.add('unowned-resume')
        if x.start==p: x.holds.add('no-straight-setup')
    return graph,shape,counts


def static_roles(root,baseline,idx,compiler,layout,image,policy,roles,services):
    def receipt(name):
        return json.loads(pin(root/W30/'checks'/name,idx['integrity']['checks/'+name]))
    def check_src(name):
        return pin(root/W30/'source'/name,idx['source_snapshot'][name])
    role=receipt('service-bindings.json'); ctor=receipt('constructors.json')
    need(role['ok'] and not ctor['authorized'] and role['cpp_stopped']=='0x694da1' and role['callbacks']==['0x694ec8','0x6958aa'],'predecessor authority')
    roles['launch']={0x694faa,0x694ec8,0x6958aa,0x4012b0,0x695734}; roles['policy']=set(policy)
    need([image.u(a) for a in (0x8a68d4,0x8a68d8,0x8a68dc)]==[0,0x694ec8,0x6958aa],'C callback words')
    roles['review']={hx(r['entry']) for r in receipt('startup.json')['native_review'] if r['review_only']}
    for r in rows(pin(root/W30/'checks/constructors.tsv',CTOR)):
        a=hx(r['root']); need(image.u(hx(r['slot_va']))==a,'constructor word'); roles['ctor'].add(a)
    need(len(roles['ctor'])==1301 and len(roles['review'])==9,'review/constructor census')
    key=W22+'/checks/preflight.json'; script=json.loads(pin(root/key,compiler[key])); roles['script'].update(map(hx,script['records']))
    for r in script['summary']['clear_destination_closures'].values(): roles['script'].update(map(hx,r['owners']))
    for src,digest in [('PropertyRoots/anchors','a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab'),
                       ('PropertyRoots/refusals','d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610'),
                       ('ProtocolRoots/anchors','c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9'),
                       ('ProtocolRoots/refusals','261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b')]:
        for r in rows(pin(root/W22/'output'/(src+'.tsv'),digest)):
            roles['script-doc'].add(hx(r['entry']))
            if LO<=hx(r['witness'])<END: roles['script-doc'].update(map(hx,(r['owner'],r['witness'])))
    need(len(roles['script'])==42,'script owner closure')
    roles['frames']=set(layout.frames)|{r[2] for r in layout.frames.values()}|{layout.calls[a][0] for a in layout.frames}
    roles['registration-helper']={0x694c8c,0x694bed}; roles['old-refusal']=OLD_STOPS|{0x6a3f3f,0x5a73e3,0x5a743e}
    for k,v in idx['source_snapshot'].items():
        if not k.startswith('tools/lift/whole/') or not k.endswith(('.hpp','.cpp')): continue
        src=check_src(k); code=re.sub(rb'//[^\r\n]*|/\*.*?\*/',b' ',src,flags=re.S)
        for token in re.findall(rb'\b0[xX]([\da-fA-F]{1,8})[uUlL]*\b',code):
            a=hx(token)
            if LO<=a<END and layout.owner(a): roles['old-guard'].add(a)
        if k.endswith('ctor_sources.hpp'):
            for wrap,caller in re.findall(rb'^    \{(0x[0-9a-f]+), (0x[0-9a-f]+), 0x[0-9a-f]+\},',src,re.M):
                w,r=map(hx,(wrap,caller)); need(r in roles['ctor'] and layout.calls[r+5]==(w,r+10) and layout.calls[w+70]==(0x68b550,w+75),'ctor-pair authority')
                roles['paired'].update((w,r))
    need(len(roles['paired'])==292 and {0x694da1,0x623e4f,0x68b59c,0x7b2495}<=roles['old-guard'],'existing paired/guard roles')
    for p,(svc,imp) in services.items():
        if svc in ('allocate_new','allocate_array','c_allocate','aligned_allocate','release_new','release_array','mutex_create','move_secure','period_begin','period_end','time_get','load_cursor','register_class'):
            roles['guard-service'].add(p)
    eh,installers=image.exceptions(layout.frames); roles['handler']=set.union(*eh.values()); roles['installer']=set(installers)
    need(len(roles['handler'])==23116 and len(installers)==6870,'EH roots')
    if baseline!='W30':
        for r in rows(pin(root/W31/'approved.tsv',MUTEX_PERMIT)):
            p=hx(r['pc']); need(services[p]==('mutex_create','KERNEL32.dll!CreateMutexA') and hx(r['owner']) in roles['ctor'] and hx(r['exit']) in roles['exit'],'prior dormant create authority')
            roles['dormant-create'].update(hx(r[field]) for field in ('pc','owner','save','registration','exit','close'))
    return {name:len(pcs) for name,pcs in eh.items()}


def classify_contact(x,src,dst,*,own=False,alias=False,embedded=False,internal=False):
    if alias: return 'veto'
    inside=x.start<=dst<x.end
    if embedded: return 'embedded' if inside else 'ordinary'
    if own and src==x.pc and dst==src+5: return 'own-return'
    if internal and dst==x.start: return 'packet-start'
    if internal: return 'veto' if inside else 'ordinary'
    return 'owner-entry' if dst==x.owner else 'veto'


def fip_tag(form,op,out,args,p):
    return form.startswith('F') and op=='COPY' and out==['register',0x10ac,4] and args==[['const',p,4]]


def ingress(image,layout,sites,graph,shape,root,inputs,roles):
    packets=defaultdict(set); byowner=defaultdict(list); counts=Counter(); events=[]; reported=set(); address_witness={}; materializations=set()
    for p,x in sites.items():
        if x.owner:
            byowner[x.owner].append(x)
            for a in range(x.start,x.end): packets[a].add(p)
    watch=bytearray(END-BASE)
    for lo,hi,w in layout.ranges:
        if w in byowner: watch[lo-BASE:hi-BASE]=b'\x01'*(hi-lo)
    def event(x,src,dst,kind,state):
        r=(x.pc,src,dst,kind,state)
        if r not in reported: events.append(r); reported.add(r)
        if state=='veto': x.holds.add('ingress:'+kind)
    def note(src,dst,kind,*,own=False,alias=False,embedded=False,internal=False):
        if not LO<=dst<END: return
        if alias and shape[dst-BASE]==1:
            label='address-taken' if dst in layout.entries else 'address-interior'
            roles[label].add(dst); address_witness.setdefault(dst,(src,kind,label))
        if not watch[dst-BASE]: return
        w=layout.owner(dst)
        for x in byowner[w]:
            state=classify_contact(x,src,dst,own=own,alias=alias,embedded=embedded,internal=internal)
            if alias: materializations.add((x.pc,src,dst,kind))
            if state!='ordinary': event(x,src,dst,kind,state)
    def relative(a,t,label,**kw):
        internal=LO<=a<END and shape[a-BASE]==1 and layout.owner(a)==layout.owner(t) and bool(layout.owner(t))
        note(a,t,label,internal=internal,**kw)
    for lo,hi,o in layout.ranges:
        if o in byowner: note(o,lo,'export.range',internal=True)
    for lo,hi,o in layout.parts:
        if o in byowner: note(o,lo,'dispatch.start',internal=True)
    for p,(t,z) in layout.calls.items():
        relative(p,t,'published.target'); relative(p,z,'published.resume')
    for m in re.finditer(rb'(?m)^(0x\w+)\t(\d+)\t\d+\t[^\t]*\t([^\t]+)\t\w+\t(0x\w+)?\t',inputs['ledger']):
        p=hx(m[1]); counts['ledger']+=1
        if m[4]: relative(p,hx(m[4]),'ledger.target')
        if m[3]==b'CALL': relative(p,p+int(m[2]),'ledger.resume',own=True)
    # PE unaligned absolute words across all file bytes, not just aligned tables.
    # Raw values which name code may be data or pointers: for negative evidence,
    # an ambiguous literal is held. Source is the file offset for file.* roles.
    for m in re.finditer(rb'[\x40-\x8a]\x00',image.b):
        i=m.start()-2
        if i>=0: note(i,word(image.b,i),'file.le32',alias=True)
    limit=4096+image.sections[b'.text'][3]
    for m in re.compile(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f(?=[\x80-\x8f])').finditer(image.b,4096,limit):
        i=m.start(); op=image.b[i]; n=6 if op==15 else 5 if op in (232,233) else 2
        if i+n>limit: continue
        p=BASE+i; d=struct.unpack_from('<b' if n==2 else '<i',image.b,i+(2 if op==15 else 1))[0]; dst=(p+n+d)&0xffffffff
        depth=shape[i] if i<len(shape) else 0; suffix='head' if depth==1 else 'unlisted' if not depth else 'embedded'
        if dst in FAMILIES and depth<=1: need(op==232 and p in sites,'foreign physical thunk ingress')
        relative(p,dst,'relative.'+suffix,embedded=depth>1)
        if op==232: relative(p,p+5,'relative.resume.'+suffix,own=True,embedded=depth>1)
        counts['relative']+=1
    # Whole typed listing. Parse only records with relevant code-sized operands,
    # plus candidate/thunk identities. CALL and own stored return are the only
    # local exceptions; an equal integer in any other operand is materialization.
    stem=W22+'/export/indexed/sho.text.jsonl.gz'; stream=pin(root/stem,inputs['listing']); bands=pin(root/(stem+'.tsv'),inputs['compiler'][stem+'.tsv']); widths=pin(root/(stem+'.widths'),inputs['compiler'][stem+'.widths'])
    typed=set(); thunks=set(); physical_slots={x[0] for x in FAMILIES.values()}; independent={}
    regmap=pin(root/(stem+'.registers.tsv'),'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489')
    need([r for r in rows(regmap) if r['name']=='FPUInstructionPointer']==[{'offset':'0x10ac','bytes':'4','name':'FPUInstructionPointer'}],'x87 tag register identity')
    pat=re.compile(rb'\["(?:const|ram)",([4-9]\d{6}),\d+\]')
    for r in rows(bands):
        off=int(r['file_offset']); data=gzip.decompress(stream[off:off+int(r['compressed_bytes'])]); counts['typed']+=data.count(b'\n')
        sel=int(r['widths_offset']); previous=-1; pos=0
        for p in (0x4f0ec6,0x4f0ecc,0x51a166,0x51a1fa,0x51a207):
            if p&~0xffff!=hx(r['band_va']): continue
            m=re.search(rb'(?m)^\['+str(p).encode()+rb',.*$',data); need(m,'missing independent local veto witness')
            independent[p]=json.loads(m[0])
        for m in pat.finditer(data):
            if m.start()<previous: continue
            a=int(m[1]); candidate=LO<=a<END and (watch[a-BASE] or shape[a-BASE]==1 or a in FAMILIES)
            if not candidate and a not in physical_slots: continue
            i=data.rfind(b'\n',0,m.start())+1; previous=data.index(b'\n',m.end()); sel+=data.count(b'["space",',pos,i); pos=i
            p,n,form,ops=json.loads(data[i:previous]); esp=['register',16,4]
            if p in sites:
                x=sites[p]; need((n,form)==(5,'CALL') and widths[sel:sel+1]==b'\x08' and ops==[
                    ['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['space','ram',0],esp,['const',p+5,4]]],['CALL',None,[['ram',x.target,4]]]],'typed E8 or target width'); typed.add(p)
            if p in FAMILIES:
                need((n,form)==(6,'JMP') and ops==[['BRANCHIND',None,[['ram',FAMILIES[p][0],4]]]],'typed FF25'); thunks.add(p)
            for op,out,args in ops:
                for k,v in enumerate([out,*args]):
                    if not v or v[0] not in ('ram','const'): continue
                    dest=v[1]
                    if dest in physical_slots: need(p in FAMILIES and dest==FAMILIES[p][0],'typed slot alias')
                    direct=(op in ('CBRANCH','BRANCH','CALL') and k==1 and v[0]=='ram')
                    own=(form=='CALL' and op=='STORE' and k==3 and v==['const',p+n,4] and args[1]==esp)
                    if dest in FAMILIES: need(direct and p in sites and sites[p].target==dest,'thunk materialized or indirect/direct alias')
                    if fip_tag(form,op,out,args,p):
                        # The FPU instruction pointer names this instruction itself,
                        # not a caller-supplied function value. Only this exact
                        # copy to this architectural register is excluded.
                        if k==1:
                            counts['typed.FIP']+=1
                            for pc in packets.get(dest,()): event(sites[pc],p,dest,'typed.FIP','self-tag')
                        continue
                    if direct or own: relative(p,dest,'typed.'+op,own=own)
                    else: note(p,dest,'typed.'+op,alias=True)
        nsel=data.count(b'["space",'); counts['selectors']+=nsel; need(nsel==int(r['widths_bytes']),'width sidecar alignment')
    need(counts['ledger']==counts['typed']==1422697 and counts['selectors']==len(widths) and typed=={p for p in sites if p not in (0x6600de,0x6601be)} and thunks==set(FAMILIES),'typed or ledger inventory')
    # Only corroborate the two additional exclusions outside the independently
    # computed role holds. No caller-proposal input is used to acquire a role.
    need(independent[0x4f0ec6][1:3]==[6,'MOV'] and independent[0x4f0ecc][1:]==[3,'XORPS',[
        ['INT_XOR',['register',q,4],[['register',q,4],['register',q,4]]] for q in range(0x1200,0x1210,4)]],'stale-XMM veto')
    need(independent[0x51a166][-1][-1][0]=='CALLIND' and independent[0x51a1fa][1:]==[6,'LEA',[
        ['INT_ADD',['unique',26624,4],[['register',20,4],['const',0xffffff70,4]]],['COPY',['register',4,4],[['unique',26624,4]]]]]
        and independent[0x51a207][1:3]==[1,'PUSH'] and b'0x51a166\t2\t4\t0x519fd0\tCALL\tstop\t\tnot-near-direct-call\n' in inputs['ledger'],'unproved caller frame veto')
    return sorted(events),counts,address_witness,sorted(materializations)


def exposures(sites,layout,graph,roles):
    # The overlay is deliberately a SUPERSET: every owned raw call with owned
    # continuation, even if its local evidence or another role is already vetoed.
    overlay={p for p,x in sites.items() if x.owner and x.end}
    profiles={k:(len(v),len({layout.owner(a) for a in v}-{0})) for k,v in roles.items()}
    root_names={'launch','review','ctor','handler','exit','address-taken','address-interior','denied','frames','script','script-doc','paired','registration-helper','policy','evidence','dormant-create'}&roles.keys()
    sink_names=(set(roles)-{'installer','address-taken','address-interior','review'})
    owner_names=(root_names|sink_names)-{'address-taken','address-interior','guard-service','registration'}
    protected={name:{layout.owner(a) for a in roles[name]}-{0} for name in owner_names}
    paths=[]; matches=[]
    def contact(x,direction,tree,names,phase,context=''):
        for name in sorted(names):
            both=roles[name].intersection(tree)
            if not both: continue
            end=min(both); seq=[]; a=end
            while a is not None: seq.append(a); a=tree[a]
            if direction!='from': seq.reverse()
            arcs=';'.join(f'{a:#x}>{b:#x}' for a,b in zip(seq,seq[1:]) if a in overlay or layout.owner(a)!=layout.owner(b))
            x.holds.add(direction+':'+name); paths.append((hex(x.pc),phase,direction,name,context,hex(seq[0]),hex(seq[-1]),len(seq),arcs))
    for p in sorted(overlay):
        x=sites[p]
        for name,owners in protected.items():
            if x.owner in owners: x.holds.add('owner:'+name)
        for name,points in roles.items():
            if any(a in points for a in range(x.start,x.end)): x.holds.add('overlap:'+name)
        for phase,mask in (('stopped',frozenset()),('projected',overlay)):
            contact(x,'from',graph.walk([p],reverse=True,overlay=mask),root_names,phase)
            contact(x,'to',graph.walk([p+5],overlay=mask),sink_names,phase)
        # Ordinary CALL targets and their own resumes are bound before any
        # matched outer continuation is inspected. A RET is never connected to
        # all callers; nested CALL target arcs are omitted on both local arms.
        # Repeat across enclosing records until the finite issuer set closes.
        seen=set(); todo=deque([(p,p+5,'')])
        while todo:
            site,resume,chain=todo.popleft()
            local=graph.walk([resume],overlay=overlay,omit=layout.calls)
            returns=graph.returns.intersection(local)
            if not returns: continue
            for t in sorted(graph.walk([site],reverse=True,overlay=overlay,omit=layout.calls)):
                for caller in graph.sources.get(t,()):
                    if caller not in layout.calls or caller in seen: continue
                    target,z=layout.calls[caller]; need(target==t,'published caller target')
                    seen.add(caller); path=chain+(';' if chain else '')+hex(caller); ret=min(returns)
                    matches.append((hex(p),path,hex(site),hex(ret),hex(target),hex(z)))
                    contact(x,'matched-to',graph.walk([z],overlay=overlay),sink_names,'projected',path)
                    todo.append((caller,z,path))
    return profiles,paths,matches


def delta(sites,services,edits):
    """Project only literal stop -> exact local effect substitutions."""
    if not edits: return sites,services
    wanted={}; new_services=[]
    for p,(owner,target,name,imp) in edits.items():
        lead=f'{p:#x}\t{5 if target else 6}\t{3 if target else 4}\t{owner:#x}\tCALL\t'.encode()
        tail=hex(target).encode() if target else b''; why=b'call-thunk' if target else ('import:'+imp).encode()
        before=lead+b'stop\t'+tail+b'\t'+why+b'\n'; after=lead+b'service\t'+tail+b'\t\n'
        wanted[p]=before,after; new_services.append(f'{p:#x}\t{name}\t{imp}\n'.encode())
    out=io.BytesIO(); prior=0
    for p,(old,new) in sorted(wanted.items()):
        i=sites.find(old,prior); need(i>0 and sites[i-1]==10 and sites.find(old,i+1)<0,'missing/duplicate original '+hex(p))
        out.write(memoryview(sites)[prior:i]); out.write(new); prior=i+len(old)
    out.write(memoryview(sites)[prior:]); old_services=services.splitlines(keepends=True)
    result=old_services[0]+b''.join(sorted(old_services[1:]+new_services)); return out.getvalue(),result


def frozen_tree(g,files,name): return pin(g/name,files[name])


def base_evidence(args):
    root=args.root; b=root/W30; g=b/'generated'; idx=json.loads(pin(b/'INDEX.json',INDEX)); first=json.loads(pin(g/'generated.json',CAT))
    files=first['files']; need(files['sites.tsv']==SITES,'W30 site pin'); ledger=pin(g/'sites.tsv',SITES); svcs=frozen_tree(g,files,'services.tsv')
    prog=frozen_tree(g,files,'program.cpp'); key=(args.baseline_sha,args.baseline_catalog_sha); directory=args.baseline
    data=pin(directory/'generated.json',args.baseline_catalog_sha); meta=json.loads(data)
    if key==(SITES,CAT):
        old=pin(directory/'sites.tsv',SITES); svc=frozen_tree(directory,meta['files'],'services.tsv'); label='W30'
    else:
        need(key==(MUTEX_SITES,MUTEX_CAT),'unsealed predecessor')
        idx31=json.loads(pin(root/W31/'INDEX.json',MUTEX_INDEX)); i=idx31['integrity']
        need((i['generated/sites.tsv'],i['generated/generated.json'],i['generated/services.tsv'])==(MUTEX_SITES,MUTEX_CAT,MUTEX_SVC) and idx31['program']['local_effects']==1953,'W31 authority/index')
        old=pin(directory/'sites.tsv',MUTEX_SITES); svc=pin(directory/'services.tsv',MUTEX_SVC); label='W31'
        create={hx(r['pc']):(hx(r['owner']),0,'mutex_create','KERNEL32.dll!CreateMutexA') for r in rows(pin(root/W31/'approved.tsv',MUTEX_PERMIT))}
        need(len(create)==17 and (old,svc)==delta(ledger,svcs,create),'not exact dormant-create-only predecessor')
        need(meta['inputs']['compiler'][W31+'/approved.tsv']==MUTEX_PERMIT,'unsealed predecessor grant')
    for k in ('client','functions','policy','listing'): need(meta['inputs'][k]==first['inputs'][k],'predecessor '+k)
    for k in files:
        if k.startswith('operations/') or k in ('program.cpp','unlisted.bin','gaps.tsv'):
            need(meta['files'][k]==files[k],'predecessor topology or kernels'); frozen_tree(directory,files,k)
    need(meta['files']['sites.tsv']==sha(old) and meta['files']['services.tsv']==sha(svc),'predecessor files')
    return idx,first,meta,label,old,svc,prog


def post_check(args,meta,base_sites,base_svc,selection):
    want={p:(x.owner,x.target,FAMILIES[x.target][1],FAMILIES[x.target][2]) for p,x in selection.items()}
    expected,svc=delta(base_sites,base_svc,want); g=args.post; cf=g/'generated.json'; raw=cf.read_bytes(); after=json.loads(raw)
    files=after['files']; before=meta['files']; need(files.keys()==before.keys() and after['space']==meta['space'],'post file set/space')
    members=set()
    for path in g.rglob('*'):
        need(not path.is_symlink() and path.resolve().is_relative_to(g.resolve()),'post path escape')
        if path.is_file(): members.add(path.relative_to(g).as_posix())
    need(members==before.keys()|{'generated.json'},'uncatalogued or missing post files')
    need(frozen_tree(g,files,'sites.tsv')==expected and frozen_tree(g,files,'services.tsv')==svc,'post changed an unselected row/stop')
    if sha(raw)==args.baseline_catalog_sha:
        need(not selection,'unchanged post with selected effects')
    else:
        a=after['inputs']; b=meta['inputs']; key='runs/sho-matrix-data-913311e/approved.tsv'; new='tools/lift/whole/matrix_calls.py'
        need(a.keys()==b.keys() and all(a[k]==v for k,v in b.items() if k!='compiler'),'post immutable evidence')
        need(set(a['compiler'])==set(b['compiler'])|{key,new} and a['compiler'][key]==args.approved_sha and all(a['compiler'][k]==v for k,v in b['compiler'].items() if k!='tools/lift/whole/generate.py'),'unexpected compiler input drift')
        for changed_key in (new,'tools/lift/whole/generate.py'): pin(args.root/changed_key,a['compiler'][changed_key])
    affected={f'bands/{p&~65535:08x}.cpp' for p in want}; modified={'sites.tsv','services.tsv','program.json','functions.tsv'}|affected
    for k in sorted(before.keys()-modified):
        need(before[k]==files[k],'old guard, dispatch, kernel or unrelated source changed: '+k); frozen_tree(g,files,k)
    for k in affected:
        text=frozen_tree(args.baseline,before,k); post=frozen_tree(g,files,k)
        for p,(owner,t,name,imp) in want.items():
            if k!=f'bands/{p&~65535:08x}.cpp': continue
            pc=hex(p).encode(); prefix=b'// guest '+pc+b' size=5 ops=3 kind='; mark=prefix+b'stop\nreturn stop('+pc+b',"CALL","call-thunk"); // '
            need(text.count(mark)==1,'missing physical stop'); i=text.index(mark); j=text.index(b'\n',i+len(mark))
            text=text[:i]+prefix+b'service\nlocal_call(m,'+pc+b',Service::'+name.encode()+b');'+text[j:]
        need(text==post,'unselected code changed within matrix band: '+k)
    old=json.loads(frozen_tree(args.baseline,before,'program.json')); report=json.loads(frozen_tree(g,files,'program.json'))
    old['kinds']['service']+=len(want); old['kinds']['stop']-=len(want); old['local_effects']+=len(want); old['stops']['call-thunk']-=len(want)
    homes=Counter(x.owner for x in selection.values()); prior={}; funcs=frozen_tree(args.baseline,before,'functions.tsv')
    def update(m):
        w=hx(m[1]); n=int(m[3]); count=homes.get(w)
        if not count: return m[0]
        need(w not in prior and n>=count,'missing/duplicate owner holds'); prior[w]=n
        return m[1]+m[2]+str(n-count).encode()+b'\n'
    changed=re.sub(rb'(?m)^([0-9a-f]{8})(\t[^\n]*\t)(\d+)\n',update,funcs)
    need(prior.keys()==homes.keys() and changed==frozen_tree(g,files,'functions.tsv'),'owner stop counts or unrelated owner metadata drift')
    old['functions_with_stops']-=sum(prior[w]==count for w,count in homes.items()); need(old==report,'program geometry/stats changed')
    guards=retained_guards(args,identity=(sha(raw)==args.baseline_catalog_sha))
    if selection: active_rule_table(args.root,selection)
    return {'catalog':sha(raw),'sites':sha(expected),'services':sha(svc),'selected':len(want),'prior_runtime_guards':guards}


def active_rule_table(root,selection):
    # POST-only rejection test; never adds a candidate or supplies a runtime PC.
    # The deltas below independently match the PE LEA/PUSH witnesses in the
    # companion physical review. Full token equality excludes injected aliases,
    # alternate dispatchers, extra declarations or macros in the active table.
    offsets={0x49facb:(32,0),0x502cb1:(32,0),0x528771:(32,0),0x528f2b:(160,0),0x528fbe:(96,0),0x5b42e6:(96,0),0x5e89e8:(88,88),0x60dd8b:(24,24)}
    text=b'#pragma once\n#include "service.hpp"\nnamespace whole::matrix_detail { struct Rule { u32 pc; Service service; u32 out_delta = 0, in_delta = 0; }; inline constexpr Rule rules[] = {\n'
    for p,x in selection.items():
        need(p in offsets and not x.holds and x.owner and p not in CALLER_STOPS,'unchecked source rule')
        out,inp=offsets[p]; text+=f'{{{p:#x}u,Service::{FAMILIES[x.target][1]},{out:#x}u,{inp:#x}u}},\n'.encode()
    src=(root/'tools/lift/whole/matrix_sites.hpp').read_bytes(); need(lex(src)==lex(text+b'}; }'),'active rule table differs from exact independently screened tuples')


def retained_guards(args,identity):
    # The generated role graph cannot attest source-only changes. Freeze all
    # prior runtime C++/headers; review the only two allowed old-file edits as
    # a pure enum extension and isolated direct-service clauses. The active
    # build/source linkage and actual linked rules are the separate binding check.
    base=args.root/(W30 if args.baseline_sha==SITES else W31)
    index=json.loads(pin(base/'INDEX.json',INDEX if args.baseline_sha==SITES else MUTEX_INDEX))
    snapshot=index['source_snapshot']; active=base/'source' if identity else args.root; checked=0
    for k,digest in snapshot.items():
        if not k.startswith('tools/lift/') or not k.endswith(('.hpp','.cpp')): continue
        old=pin(base/'source'/k,digest)
        if identity: checked+=1; continue
        now=(active/k).read_bytes()
        if k=='tools/lift/whole/service.hpp':
            now=re.sub(rb',\s*matrix_translation\s*,\s*matrix_scaling\s*,\s*matrix_transpose(?=\s*\})',b'',now)
        elif k=='tools/lift/whole/service.cpp':
            now=strip_matrix_clauses(now)
            directives=rb'(?m)^[ \t]*#[^\n]*$'
            need(re.findall(directives,old)==re.findall(directives,now) and b'\\\n' not in now.replace(b'\r\n',b'\n'),'changed service preprocessor boundary')
            old=lex(old); now=lex(now)
        need(old==now,'prior runtime guard drift '+k); checked+=1
    return checked


def lex(code):
    # Remove comments without touching quoted strings, then recognize paired
    # operators before single punctuation. Preserve all old executable tokens.
    tok=rb'"(?:\\.|[^"\\])*"|\'(?:(?:\\.)|[^\'\\])*\'|//[^\r\n]*|/\*.*?\*/|[a-zA-Z_0-9]+|<=>|>>=|<<=|->\*|::|\+\+|--|\|\||&&|->|==|!=|[<>]=|<<|>>|[+*/%&|^=-]=|\.\*|\S'
    return [m[0] for m in re.finditer(tok,code,re.S) if not m[0].startswith((b'//',b'/*'))]


def strip_matrix_clauses(src):
    src=re.sub(rb'(?m)^\s*#\s*include\s+"matrix_boundary.hpp"\s*$',b'',src)
    name=rb'matrix_(?:translation|scaling|transpose)'
    case=rb'case\s+Service::'+name+rb'\s*:\s*'
    # Strip only matrix-only case groups with canonical returns or the one
    # matrix-only boundary call (signature values separately policed by binding).
    group=rb'(?:'+case+rb')+(?:return\s*\{\s*[24]\s*,\s*false\s*,\s*true\s*\}\s*;|matrix_boundary\(\s*m\s*,\s*frame\s*,\s*service\s*\)\s*;\s*break\s*;)'
    def isolated(m):
        # Erasing a new arm inserted *inside* an old arm would conceal an
        # unconditional fallthrough into the new effect. Only complete old
        # nonfallthrough arms (or the beginning of the switch) can precede it.
        before=m.string[:m.start()]; after=m.string[m.end():]
        terminal=rb'(?:switch\s*\(service\)\s*\{\s*|(?:^|\n)[ \t]*(?:case\s+Service::\w+\s*:\s*)?(?:return\s*(?:\{[^{};]*\})?|break)\s*;\s*(?:\}\s*)?)$'
        need(re.search(terminal,before) and re.match(rb'\s*(?:case\s+Service::\w+\s*:|default\s*:|\})',after),'matrix clauses interrupt old guarded arm')
        return b''
    src=re.sub(group,isolated,src)
    # The width clause may only extend the exact disjunction in local_call.
    parts=src.split(b'void local_call(Client&'); need(len(parts)==2,'direct gateway')
    head,separator,body=parts[1].partition(b'? 5 : 6;'); need(separator,'direct instruction width')
    pattern=rb'service\s*==\s*Service::'+name
    head=re.sub(rb'\|\|\s*'+pattern,b'',head); head=re.sub(pattern+rb'\s*\|\|',b'',head)
    return parts[0]+b'void local_call(Client&'+head+separator+body


def controls():
    # Invented labels and tables only: no client, generated operation, or ABI model.
    a=Site(0x1a4,0x696cfa,0x160,0x190,0x1ad); b=Site(0x2b0,0x696d0c,0x260,0x2a0,0x2b9); sites={a.pc:a,b.pc:b}
    checks=[]
    def rejects(name,func,*args):
        try: func(*args)
        except ValueError: checks.append(name); return
        raise ValueError('accepted invalid synthetic input: '+name)
    one,two=a.row(),b.row(); valid=HEADER+one+two
    need(list(select(valid,sites))==list(sites) and list(select(HEADER+two,sites))==[b.pc],'literal and proper subset')
    for i in range(6):
        cols=two.rstrip(b'\n').split(b'\t'); cols[i]=b'0xcab'; rejects('column-'+str(i),select,HEADER+b'\t'.join(cols)+b'\n',sites)
    for name,data in [('unsorted',HEADER+two+one),('duplicate',HEADER+one+one),('CR',valid.replace(b'\n',b'\r\n')),('padding',valid.replace(b'0x1a4',b'0x01a4')),('wide',valid+b'\n'),('noLF',valid[:-1])]: rejects(name,select,data,sites)
    a.holds.add('alias'); rejects('evidence-veto',select,valid,sites); a.holds.clear(); a.owner=0; rejects('ownerless',select,valid,sites)
    # Coexisting published direct entry and data alias must not collapse to
    # ordinary entry; an own return is specific to the issuer, not just its PC.
    a.owner=0x160
    def disposition(src,dst,expected,**kw): need(classify_contact(a,src,dst,**kw)==expected,'synthetic ingress disposition')
    disposition(0xa8,0x160,'owner-entry'); disposition(0xb7,0x160,'veto',alias=True)
    disposition(a.pc,a.pc+5,'own-return',internal=True,own=True)
    disposition(a.pc-1,a.pc+5,'veto',internal=True,own=True)
    disposition(0xb7,0x191,'veto'); disposition(0xb7,0x191,'embedded',embedded=True)
    disposition(0x170,0x190,'packet-start',internal=True); disposition(0x170,0x190,'veto',internal=True,alias=True)
    tag=['register',0x10ac,4]; immediate=[['const',0x172,4]]
    need(fip_tag('FST','COPY',tag,immediate,0x172) and not fip_tag('FST','COPY',tag,immediate,0x173) and
         not fip_tag('FST','COPY',['register',0,4],immediate,0x172) and not fip_tag('MOV','COPY',tag,immediate,0x172),'only the exact typed self-FIP is metadata')
    # These logical graph lengths are arbitrary. A stopped label does not grow a
    # continuation through a nearby call; omitting nested targets preserves returns.
    g=Graph(120); g.fall(1,4); g.edge(4,30); g.fall(4,9); g.fall(30,35); g.fall(40,43); g.edge(43,55); g.fall(55,56)
    need(56 not in g.walk([1]) and 56 in g.walk([1],overlay={35}) and 56 not in g.walk([1],overlay={35},omit={4}),'cut/overlay/opaque nested call')
    labels=[1,4,9,30,35,40,43,55,56]
    for overlay in (set(),{35}):
        for q in labels:
            tree=g.walk([q],overlay=overlay)
            for z in labels: need((q in g.walk([z],reverse=True,overlay=overlay))==(z in tree),'transpose of label graph')
    prefix=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'; old=b'0x25\t5\t3\t0x20\tCALL\tstop\t0x52\tcall-thunk\n'; guard=b'0x32\t1\t1\t0x20\tX\tstop\t\tx\n'; svc=b'va\tservice\timport\n'; edits={0x25:(0x20,0x52,'invented','Example!Only')}
    need(delta(prefix+old+guard,svc,edits)==(prefix+old.replace(b'stop\t0x52\tcall-thunk',b'service\t0x52\t')+guard,svc+b'0x25\tinvented\tExample!Only\n'),'literal stop and independent guard')
    rejects('duplicate-source',delta,prefix+old+old,svc,edits); rejects('changed-original',delta,prefix+old.replace(b'0x52',b'0x53'),svc,edits)
    before=b'void local_call(Client& k) { int width = (service == Service::old) ? 5 : 6; guard(); }'
    src=b'#include "matrix_boundary.hpp"\n'+before.replace(b'Service::old)',b'Service::old || service == Service::matrix_scaling)')
    need(lex(before)==lex(strip_matrix_clauses(src)) and lex(before)!=lex(strip_matrix_clauses(src.replace(b'guard();',b''))),'unrelated runtime guard deletion')
    oldarm=b'switch (service) {\ncase Service::old: guard(); break;\ndefault: break;\n}\n'
    clause=b'case Service::matrix_transpose: matrix_boundary(m, frame, service); break;\n'
    need(lex(oldarm+before)==lex(strip_matrix_clauses(oldarm.replace(b'case Service::old:',clause+b'case Service::old:')+before)),'isolated service arm')
    rejects('interrupt-old-arm',strip_matrix_clauses,oldarm.replace(b'guard();',clause+b'guard();')+before)
    return {'synthetic_rejections':checks,'duals':len(labels)**2*2,'ingress_dispositions':8,'FIP_variants':4,'prior_guard_mutations':2}


def run(args):
    idx,first,meta,label,ledger,svcs,prog=base_evidence(args); root=args.root; inp=meta['inputs']; image=Image(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',inp['client']))
    layout=Layout(pin(root/W22/'export/functions.tsv',inp['functions']),prog); sites=physical(image); roles=defaultdict(set); policy={}
    for r in rows(pin(root/'tools/offline/checkpoints.tsv',inp['policy'])):
        if r['image']=='sho' and r['if_presented'] in ('unsupported','gated'):
            policy[hx(r['primary_va'])]=r['id']; roles['evidence'].update(hx(a) for a in r['additional_evidence_vas'].split() if a!='-')
    need(len(roles['evidence'])==120,'offline evidence roles')
    svc={hx(r['va']):(r['service'],r['import']) for r in rows(svcs)}; g,shape,counts=topology(ledger,layout,sites,image,policy,roles,svc)
    eh=static_roles(root,label,idx,inp['compiler'],layout,image,policy,roles,svc)
    ingress_rows,stats,address_witness,aliases=ingress(image,layout,sites,g,shape,root,dict(inp,ledger=ledger),roles)
    profiles,paths,matched=exposures(sites,layout,g,roles)
    report={'authority':'none; veto only','baseline':label,'catalog':args.baseline_catalog_sha,'sites':sha(ledger),'services':sha(svcs),'program':sha(prog),'files':{k:inp[k] for k in ('client','functions','listing','policy')},'roles':profiles,'EH':eh,'scans':dict(stats),'counts':{k.decode():v for k,v in counts.items()},'held':{hex(p):sorted(x.holds) for p,x in sites.items() if x.holds},'unvetoed_not_granted':[hex(p) for p,x in sites.items() if not x.holds]}
    if args.approved is not None:
        selected=select(pin(args.approved,args.approved_sha),sites); report['checked']=args.approved_sha
        if args.post: report['post']=post_check(args,meta,ledger,svcs,selected)
    products={'veto.tsv':table(('pc','owner','resume','target','slot','service','packet_begin','packet_end_exclusive','veto'),[(hex(p),hex(x.owner),hex(p+5),hex(x.target),hex(FAMILIES[x.target][0]),FAMILIES[x.target][1],hex(x.start),hex(x.end),';'.join(sorted(x.holds)) or 'none-observed-NOT-authority') for p,x in sorted(sites.items())]),
        'ingress.tsv':table(('pc','source','destination','kind','disposition'),[(hex(p),hex(src),hex(dst),kind,state) for p,src,dst,kind,state in ingress_rows]),
        'paths.tsv':table(('pc','phase','direction','role','issuer_chain','first','last','labels','crossings'),paths),
        'matched.tsv':table(('pc','issuer_chain','nested_site','return_witness','published_target','own_resume'),matched)}
    address_rows=[]
    for pc,phase,direction,role,chain,source,end,n,arcs in paths:
        if direction=='from' and role in ('address-taken','address-interior'):
            a=hx(source); src,kind,label=address_witness[a]
            callers=sorted(p for p in g.sources.get(a,()) if p in layout.calls)
            address_rows.append((pc,phase,source,hex(src),kind,label,';'.join(map(hex,callers))))
    products['address_roots.tsv']=table(('pc','phase','root','materialization','kind','role','published_callers'),address_rows)
    products['additional_veto.tsv']=table(('pc','reason'),[(hex(p),why) for p,why in sorted(CALLER_STOPS.items())])
    mixed=[]
    for p,s,t,kind in aliases:
        owner=sites[p].owner; direct=sorted(c for c in g.sources.get(owner,()) if c in layout.calls)
        if direct: mixed.append((hex(p),hex(owner),';'.join(map(hex,direct)),hex(s),hex(t),kind))
    products['mixed.tsv']=table(('pc','owner','published_callers','materialization','destination','kind'),mixed)
    report['after_additional_vetoes_not_granted']=[hex(p) for p,x in sites.items() if not x.holds and p not in CALLER_STOPS]
    report['products']={k:sha(v) for k,v in products.items()}
    if args.out:
        args.out.mkdir(parents=True,exist_ok=True)
        for k,v in products.items(): (args.out/k).write_bytes(v)
        (args.out/'receipt.json').write_bytes((json.dumps(report,indent=2,sort_keys=True)+'\n').encode())
    return {k:report[k] for k in ('authority','baseline','sites','products','after_additional_vetoes_not_granted')}|({'post':report['post']} if 'post' in report else {})


def main():
    ap=argparse.ArgumentParser(description=__doc__,allow_abbrev=False); ap.add_argument('--controls',action='store_true'); ap.add_argument('--root',type=Path,default=Path('.')); ap.add_argument('--baseline',type=Path); ap.add_argument('--baseline-sha'); ap.add_argument('--baseline-catalog-sha'); ap.add_argument('--approved',type=Path); ap.add_argument('--approved-sha'); ap.add_argument('--post',type=Path); ap.add_argument('--out',type=Path); a=ap.parse_args()
    if a.controls: print(json.dumps(controls())); return
    if not(a.baseline and a.baseline_sha and a.baseline_catalog_sha) or bool(a.approved)!=bool(a.approved_sha) or a.post and not a.approved: ap.error('require pinned predecessor and paired approval file/digest for post')
    print(json.dumps(run(a),sort_keys=True))


if __name__=='__main__':
    try: main()
    except (ValueError,KeyError,OSError,struct.error) as e: sys.exit(f'REFUSED: {e}')
