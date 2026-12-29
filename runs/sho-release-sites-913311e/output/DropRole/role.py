"""W27 negative-only role screen of digest-pinned ranges on immutable W25. No executable inputs."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from bisect import bisect_right
from collections import Counter, defaultdict, deque
from dataclasses import dataclass
from pathlib import Path

HERE = Path(__file__).resolve().parent
BASE, LO, END = 0x400000, 0x401000, 0x8a37f7
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
W25 = 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2'
CTORS = 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
W25HOLDS = 'e2428326068808677e22e89569b4d76d4142ed02a02e330cf68d8df8186d5115'
RELEASE_PROOF = '9223a5dfc7de9b38930d6f5bd6feb542b0a50383d640f566c3036b8e44f0b9ef'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
TYPED = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
OLD = '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'
WITNESS = 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b'
ROOTS = '7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
WINDOWS_HEADER = b'pc\tsource\tend_exclusive\n'
FAMILY = {0x694fc6:('release_new',0x8a46a0),0x69501a:('release_array',0x8a4658)}
# All intervals are half-open. Some named guards additionally ban their owner.
PROVENANCE = {
    'vector': ((0x6237d4,0x6237eb),(0x623536,0x623577),(0x622070,0x622134),(0x7b2800,0x7b2831)),
    'scale': ((0x622116,0x622124),(0x7b2480,0x7b24db)),
    'period-tick-window': ((0x694e1b,0x694e29),(0x4014b0,0x40165a),(0x401660,0x4016e3),
        (0x42b310,0x42b3f2),(0x42b68d,0x42b6a5),(0x811b80,0x811bb7),(0x42a250,0x42a2f4),
        (0x42aff5,0x42aff8),(0x42f31e,0x42f344),(0x420510,0x420527)),
    'path': ((0x403420,0x40356b),(0x403570,0x4038db),(0x403f70,0x40418a),(0x404190,0x4044e9),
             (0x4044f0,0x4046c4),(0x4046d0,0x40472a),(0x404730,0x4048bd),(0x404e00,0x404f3c)),
    'seal-body': ((0x623e00,0x624125),),
    'app-seal-source': ((0x42f170,0x42f1a8),(0x6233b0,0x623417),(0x88f100,0x88f117)),
    'ctor-pair': ((0x68b550,0x68b5dc),),
}


def need(ok, message):
    if not ok:
        raise ValueError(message)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pin(path, expected, normalize=False):
    raw = path.read_bytes()
    if normalize:
        raw = raw.replace(b'\r\n', b'\n')
    need(sha(raw) == expected, f'digest: {path}')
    return raw


def tab(raw):
    return csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')


def num(s):
    return int(s, 16) if s else 0


@dataclass(frozen=True)
class Window:
    pc: int
    source: int
    end: int
    owner: int


def windows_from(raw, layout):
    need(raw.startswith(WINDOWS_HEADER) and raw.endswith(b'\n'), 'window header/LF')
    out={}; previous=0
    for line in raw[len(WINDOWS_HEADER):].splitlines(keepends=True):
        pc,source,end=(int(v,16) for v in line.split(b'\t'))
        need(line==f'{pc:#x}\t{source:#x}\t{end:#x}\n'.encode() and previous<pc and
             LO<=source<pc-1 and pc+8<=end<=END, 'noncanonical or invalid release interval')
        owner=layout.owner(pc)
        need(owner and owner not in layout.thunks,'unowned or thunk')
        idx=bisect_right(layout.starts,source)-1
        need(idx>=0 and layout.ranges[idx][1]>=end and layout.ranges[idx][2]==owner,
             'range is not wholly and uniquely owned')
        previous=pc; out[pc]=Window(pc,source,end,owner)
    return out


class Layout:
    def __init__(self, raw, program):
        self.entries={}; self.thunks=set(); ranges=[]
        for r in tab(raw):
            a=num(r['entry_va']); self.entries[a]=r['name']
            if r['thunk']=='1': self.thunks.add(a)
            for pair in r['inclusive_ranges'].split(';'):
                l,u=map(num,pair.split('-')); ranges.append((l,u+1,a))
        self.ranges=sorted(ranges); self.starts=[x[0] for x in self.ranges]
        need(len(self.entries)==34243 and self.owner(0x694fd8)==0x694fd8 and 0x694fd8 in self.thunks, 'owner set')
        need(all(t[1]<=s[0] for t,s in zip(self.ranges,self.ranges[1:])), 'overlap')
        # program.cpp is pinned in its entirety, not parsed as executable source.
        self.blocks=[]; self.edges={}; self.frames={}
        for row in program.splitlines():
            if not row.startswith(b'{0x'): continue
            f=row[1:-2].split(b','); a,b,c=map(num,f[:3])
            if len(f)==4:
                self.blocks.append((a,b,c))
                need(self.owner(a)==c==self.owner(b-1), 'dispatch ownership')
            else:
                need(len(f) in (3,7) and a not in self.edges, 'call table syntax')
                self.edges[a]=(b,c)
                if len(f)==7: self.frames[a]=(f[3].split(b'::')[-1].decode(),int(f[4]),num(f[5]),num(f[6]))
        need((len(self.blocks),len(self.edges),len(self.frames))==(45790,61385,16), 'W23 tables')
        for a,(action,size,ret,pair) in self.frames.items():
            other,n,_,back=self.frames[pair]
            need({action,other}=={'open','close'} and n==size and back==a and self.owner(pair)==self.owner(a)
                 and self.owner(ret)==self.edges[a][0], 'frame pair')

    def owner(self, pc):
        i=bisect_right(self.starts,pc)-1
        return self.ranges[i][2] if i>=0 and pc<self.ranges[i][1] else 0


def handlers(image, layout):
    # PE32 load configuration, C++ EH3 metadata, FS installers and all nine EH4 scopes.
    opt=struct.unpack_from('<I',image,60)[0]+24
    need(struct.unpack_from('<I',image,opt+28)[0]==BASE, 'PE base')
    sections={}; start=opt+struct.unpack_from('<H',image,opt-4)[0]
    for i in range(struct.unpack_from('<H',image,opt-18)[0]):
        name,vs,rva,size,offset=struct.unpack_from('<8sIIII',image,start+40*i)
        sections[name.rstrip(b'\0')]=(BASE+rva,min(vs,size),offset)
    def words(va,n=1):
        for a,size,p in sections.values():
            if a<=va and va+4*n<=a+size: return struct.unpack_from(f'<{n}I',image,p+va-a)
        raise ValueError('unbacked handler record')
    roles=defaultdict(set)
    def add(va,kind):
        if LO<=va<END: roles[va].add(kind)
    config=BASE+struct.unpack_from('<I',image,opt+176)[0]
    table,n=words(config+64,2)
    for rva in words(table,n): add(BASE+rva,'safe')
    a,size,pos=sections[b'.text']; need(a==LO and pos==LO-BASE and a+size==END, 'text')
    installers=set(); scopes=set()
    for m in re.compile(rb'\x68(....)\x64\xa1\0\0\0\0',re.S).finditer(image,pos,pos+size):
        add(int.from_bytes(m[1],'little'),'fs'); installers.add(BASE+m.start())
        if image[m.start()-7:m.start()-4]==b'\x6a\xfe\x68': scopes.add(words(BASE+m.start()-4)[0])
    for pc,(action,_,_,_) in layout.frames.items():
        if action=='open':
            need(image[pc-BASE-5]==104, 'scope push'); scopes.add(words(pc-4)[0])
    for scope in scopes:
        j=0
        while True:
            level,filt,dest=words(scope+16+12*j,3)
            if (level!=0xfffffffe and level>=j) or not LO<=dest<END or (filt and not LO<=filt<END): break
            add(filt,'scope'); add(dest,'scope'); j+=1
        need(j, 'empty scope')
    a,size,_=sections[b'.rdata']
    for i,tag in enumerate(words(a,size//4)):
        if not 0x19930520<=tag<=0x19930522: continue
        n,unwind,tries,blocks=words(a+i*4+4,4)
        for j in range(n): add(words(unwind+8*j+4)[0],'unwind')
        for j in range(tries):
            count,first=words(blocks+20*j+12,2)
            for k in range(count): add(words(first+16*k+12)[0],'catch')
    counts=Counter(s for row in roles.values() for s in row)
    need(len(roles)==23116 and len(scopes)==9 and counts==dict(safe=6870,fs=6870,catch=1457,scope=16,unwind=14773), 'EH census')
    return roles,installers,counts


class Screen:
    def __init__(self, windows):
        self.windows=windows; self.addr=defaultdict(list); self.holds=defaultdict(set); self.contacts=[]
        for pc,w in windows.items():
            for a in range(w.source,w.end): self.addr[a].append(pc)
        for pcs in self.addr.values():
            if len(pcs)>1:
                for pc in pcs: self.holds[pc].add('overlapping-submitted-windows')

    def contact(self, src, dest, kind):
        for pc in self.addr.get(dest,()):
            self.contacts.append((pc,src,dest,kind))

    def protect(self, sites, role):
        for a in sites:
            for pc in self.addr.get(a,()): self.holds[pc].add('overlap:'+role)


def absolute(image, screen):
    # Whole-file unaligned including all section phases, PE headers, resources and overlay.
    for m in re.finditer(rb'[\x40-\x8a]\x00',image):
        p=m.start()-2
        if p>=0:
            dest=struct.unpack_from('<I',image,p)[0]
            if dest in screen.addr: screen.contact(p,dest,'pe-absolute-offset')


def raw_edges(image, geom, screen):
    # Independent raw byte candidates, including unlisted bytes at the end of the raw
    # executable section. Embedded patterns are evidence coordinates, not edges.
    pe=struct.unpack_from('<I',image,60)[0]; first=pe+24+struct.unpack_from('<H',image,pe+20)[0]
    secs=[struct.unpack_from('<8sIIII',image,first+40*i) for i in range(struct.unpack_from('<H',image,pe+6)[0])]
    (text,)=((vs,rva,n,off) for name,vs,rva,n,off in secs if name.rstrip(b'\0')==b'.text')
    size,rva,n,off=text; need(rva==off==LO-BASE and LO+size==END,'text coordinates')
    pattern=re.compile(rb'[\x70-\x7f\xe0-\xe3\xe8\xe9\xeb]|\x0f(?=[\x80-\x8f])')
    for m in pattern.finditer(image,off,off+n):
        p=m.start(); pc=BASE+p; op=image[p]; width=5 if op in (232,233) else 6 if op==15 else 2
        if p+width>off+n: continue
        displacement=struct.unpack_from('<b',image,p+1)[0] if width==2 else struct.unpack_from('<i',image,p+width-4)[0]
        dest=(pc+width+displacement)&0xffffffff
        if dest not in screen.addr and not (op==232 and pc+5 in screen.addr): continue
        tag=geom[p] if p<len(geom) else 0
        tag=('unlisted','listed','embedded')[tag]
        if dest in screen.addr: screen.contact(pc,dest,'raw.'+tag+'-target')
        if op==232 and pc+5 in screen.addr:
            screen.contact(pc,pc+5,'raw.e8-resume' if tag=='listed' else 'raw.'+tag+'-resume')


class Graph:
    """Only literal adjacency. Ordinary calls include a separate conditional resume, not a callee summary."""
    def __init__(self, end=END):
        self.next=bytearray(end); self.direct={}; self.prior=bytearray(end); self.incoming=defaultdict(list)

    def closure(self, seeds, resume=(), reverse=False):
        # Fallthrough is explicitly tiled and owner-local. Direct calls have target AND
        # possible return edges; RET, denied calls, indirect branches, unowned rows stop.
        paths=dict.fromkeys(sorted(set(seeds))); queue=deque(paths)
        while queue:
            a=queue.popleft()
            if not 0<=a<len(self.next): continue
            if reverse:
                step=5 if a-5 in resume else self.prior[a]
                dest=a-step
                others=self.incoming.get(a,())
            else:
                step=5 if a in resume else self.next[a]
                dest=a+step
                direct=self.direct.get(a); others=(direct,) if direct else ()
            if step and dest not in paths: paths[dest]=a; queue.append(dest)
            for d in others:
                if d not in paths: paths[d]=a; queue.append(d)
        return paths


def trace(paths, dest):
    nodes=[]
    while dest is not None:
        nodes.append(hex(dest)); dest=paths[dest]
    return nodes[::-1]


def scan(raw,layout,image,screen,services,policy,script,expected_stops):
    rows=io.BytesIO(raw); need(rows.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','ledger header')
    geom=bytearray(END-BASE)
    graph=Graph(); transfers=defaultdict(dict); roles=defaultdict(set)
    blocks=iter(layout.blocks); block=next(blocks); cursor=block[0]; last=0; prior=0; lastpc=0
    counts=Counter(); seen=set(); calls=set(); grants=set(); script_edges={}; policy_seen=set(); confirmed=set()
    target_by={}; cursor_by={pc:w.source for pc,w in screen.windows.items()}; pending=0; registrations=defaultdict(list)
    for a,_,_ in layout.blocks: screen.contact(a,a,'dispatch-start')
    for a in layout.entries: screen.contact(a,a,'owner.entry')
    for a,_,_ in layout.ranges: screen.contact(a,a,'owner.range')
    for a,(t,z) in layout.edges.items(): screen.contact(a,t,'program.call'); screen.contact(a,z,'program.resume')
    for line in rows:
        v,n,_,o,m,k,t,why=line[:-1].decode('ascii').split('\t')
        a=num(v); n=int(n); w=num(o); t=num(t); b=a+n; p=a-BASE
        if not block or not (a==cursor and w==block[2] and last<=a<b<=block[1]):
            raise ValueError('dispatch tiling '+v)
        if b==block[1]: block=next(blocks,None); cursor=block[0] if block else 0
        else: cursor=b
        counts[k]+=1
        geom[p]=1
        if n>1: geom[p+1:p+n]=b'\x02'*(n-1)
        # Only admit physical next within the SAME owner; never invent an edge across a gap.
        if lastpc and graph.next[lastpc]:
            if last==a and prior==w: graph.prior[a]=a-lastpc
            else: graph.next[lastpc]=0
        if w and k not in ('stop','ret'):
            if m!='JMP': graph.next[a]=n
            if t and k in ('call','branch','initializer'):
                graph.direct[a]=t; graph.incoming[t].append(a); dst=layout.owner(t)
                need(dst,'unowned admitted destination')
                if w!=dst: transfers[w].setdefault(dst,(a,t))
        if t:
            screen.contact(a,t,'ledger-target')
            if not w: roles['orphan-target'].add(t)
        if m=='CALL': screen.contact(a,b,'ledger-resume')
        if k in ('call','initializer'):
            need(layout.edges.get(a)==(t,b),'call table mismatch'); calls.add(a)
            if w in script: script_edges[a]=t
        if k in ('data','service','initializer','bind','invoke'):
            roles[k].add(a)
            if k=='service': need(a in services,'missing service'); grants.add(a)
        if a in policy:
            need(k=='stop' and why=='offline:'+policy[a],'policy gate')
            policy_seen.add(a)
            if t: roles['denied-target'].add(t)
        if a in expected_stops:
            need(k=='stop','historical stop changed '+v); confirmed.add(a)
        if a in (0x6a3f3f,0x5a73e3):
            need((a,m,k,t) in ((0x6a3f3f,'XOR','native',0),(0x5a73e3,'JNZ','branch',0x5a743e)), 'named hold site')
        for pc in screen.addr.get(a,()):
            spec=screen.windows[pc]
            need(w==spec.owner and a==cursor_by[pc] and b<=spec.end,'incomplete tile '+v)
            if a==spec.source:
                op=image[pc-1-BASE]
                need((m,k,t)==('MOV','native',0) and
                     ((image[p]==0xa1 and n==5 and op==0x50) or
                      (image[p]==0x8b and n>=2 and image[p+1]<0xc0 and (image[p+1]>>3)&7==op-0x50)),
                     'not matched full-width memory source '+v)
            if a!=pc:
                need((k=='native' and not t) or (a<pc-1 and k=='branch' and layout.owner(t)==w),
                     'unexpected boundary inside submitted interval '+v)
            if a==pc:
                need(n==5 and m=='CALL' and k=='stop' and why=='call-thunk' and t in FAMILY and
                     image[p:p+5]==struct.pack('<Bi',232,t-b),'not exact ungranted release '+v)
                need(prior==w and last==a and lastpc==a-1 and lastform==('PUSH','native') and
                     image[p-1] in (80,81,82,83,85,86,87),'not adjacent register PUSH '+v)
                seen.add(pc); target_by[pc]=t
            if a==pc+5:
                need((n,m,k,t)==(3,'ADD','native',0) and image[p:p+3]==b'\x83\xc4\x04','not exact immediate cleanup')
            cursor_by[pc]=b
        if t==0x694c8c:
            need(m=='CALL' and k=='call' and pending and pending_owner==w and last==a,'registration literal')
            dest=struct.unpack_from('<I',image,pending-BASE+1)[0]
            need(LO<=dest<END,'registration range')
            roles['exit-root'].add(dest); roles['registration'].add(a); roles['exit-producer'].add(pending)
            registrations[dest].append((pending,a))
        if m=='PUSH': pending=a if n==5 and image[p]==104 else 0; pending_owner=w
        elif m not in ('MOV','MOVSS') or last!=a or w!=prior: pending=0
        if a in FAMILY:
            need((n,m,k,t,why)==(6,'JMP','stop',0,'indirect-or-local-branch') and
                 a in layout.thunks and image[p:p+6]==b'\xff\x25'+struct.pack('<I',FAMILY[a][1]),'changed provider')
        prior=w; lastpc=a; last=b; lastform=(m,k)
    graph.next[lastpc]=0
    need(block is None and seen==screen.windows.keys() and all(cursor_by[pc]==w.end for pc,w in screen.windows.items()),'incomplete release census')
    need(calls==layout.edges.keys() and grants==services.keys() and len(grants)==1902 and policy_seen==policy.keys() and confirmed==expected_stops,'metadata join')
    need(sum(counts.values())==1422697 and len(roles['denied-target'])==26 and len(roles['registration'])==1084 and len(roles['exit-root'])==1080,'role census')
    return graph,transfers,roles,counts,script_edges,target_by,geom,registrations


def script_roots(o, manifest, layout):
    def load(name): return pin(o/name,manifest['inputs']['compiler']['runs/sho-script-owners-913311e/'+name])
    roots={num(r['entry']):num(r['end_exclusive']) for r in tab(pin(o/'proposed.tsv',ROOTS))}
    receipt=json.loads(load('checks/verified-owners.json')); review=json.loads(load('checks/preflight.json'))
    need(len(roots)==37 and set(map(num,receipt['added_entries']))==roots.keys() and not receipt['skipped_entries']
         and review['proposal_sha256']==ROOTS,'script subset')
    edges={}; complete=set(roots)
    for a,b in roots.items():
        r=review['records'][hex(a)]
        need(num(r['end'])==b and all(layout.owner(v)==a for v in range(a,b)) and not r['protected'], 'script owner')
        for e in r['transfers']:
            if e['form']=='CALL': edges[num(e['site'])]=num(e['target'])
    for record in review['summary']['clear_destination_closures'].values(): complete.update(map(num,record['owners']))
    need(len(edges)==38 and len(complete)==42,'script adjacency')
    documented=set(); issuers=set()
    for name,digest in (
        ('PropertyRoots/anchors','a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab'),
        ('PropertyRoots/refusals','d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610'),
        ('ProtocolRoots/anchors','c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9'),
        ('ProtocolRoots/refusals','261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b')):
        for r in tab(pin(o/'output'/(name+'.tsv'),digest)):
            documented.add(num(r['entry']))
            a=num(r['witness']); parent=num(r['owner'])
            if LO<=a<END: issuers.update((a,parent))
    return set(roots),edges,complete,documented,issuers


def owner_closure(graph, entries):
    found=set(entries); queue=deque(found)
    while queue:
        for target in graph.get(queue.popleft(),()):
            if target not in found: found.add(target); queue.append(target)
    return found


# The caller projection never enables these historical stops. 6a3f3f is an XOR
# witness, not the array E8. The orphan 621368 does not give its neighbors an owner.
NAMED_STOPS = {0x62216d,0x65a235,0x62310a,0x5a744b,0x621368,0x6a3f21,0x6a3f34,0x68aa7c,0x604d7e,
               0x50aac3,0x895424,0x5df29f,0x897a23,0x623f00,0x420518,0x42f327,0x694da1}
NAMED_WITNESSES = {0x6a3f3f,0x5a73e3,0x5a743e,0x62214e,0x6221b1,0x6221f9,0x622204}


def history(b,h,layout,image,services):
    prior={}; spans=defaultdict(list)
    for label,path,digest,expected in (('W18',h/'approved.tsv',OLD,39),('W25',b/'approved.tsv',W25,951)):
        data=pin(path,digest); need(data.startswith(HEADER),'historical schema')
        batch={num(r['pc']):r for r in tab(data)}
        need(len(batch)==expected and not prior.keys() & batch.keys(),'overlapping historical rules')
        for pc,r in batch.items():
            need(services[pc]==r['service'] and layout.owner(pc)==num(r['owner']) and
                 num(r['resume'])==pc+5,'historical owner/service')
        prior.update(batch)
    witness={num(r['pc']):r for r in tab(pin(h/'output/NewWitness/witness.tsv',WITNESS))}
    previous_holds={num(r['pc']):r for r in tab(pin(b/'verifiers/AllocationRefs/holds.tsv',W25HOLDS))}
    need(len(previous_holds)==37 and not previous_holds.keys() & prior.keys(),'W25 retained exclusions')
    for pc,r in {**prior,**previous_holds}.items():
        if r['service'].startswith('release_'): continue
        w=witness[pc]; start=num(r['push']); end=num(w['end_exclusive'])
        if pc in (0x68b5d2,0x62350f): end={0x68b5d2:0x68b5dc,0x62350f:0x62351d}[pc]
        need(start<pc< num(r['cleanup'])<end and (pc in (0x68b5d2,0x62350f) or num(w['push'])==start), 'missing prior source to use')
        spans['prior-veto' if pc in previous_holds else 'prior-allocation'].append((start,end))
    for pc in (0x401212,0x41f14f,0x62317e,0x811b82):
        w=witness[pc]; start=num(w['window_start']); words=w['bytes'].split()
        # The W18 context around 811b82 includes a foreign call before the gap.
        # Its own caller starts at the size PUSH 811b80; never concatenate across owners.
        if pc==0x811b82:
            need(start==0x811b78 and words[:2]==['e84f34e8ff','6a30'],'legacy context before gap')
            start=0x811b80; words=words[1:]
        data=bytes.fromhex(''.join(words))
        need(services[pc].startswith('allocate_') and w['decision']=='prior-W10-service' and
             image[start-BASE:start-BASE+len(data)]==data,'pre-W18 allocation collar')
        spans['legacy-allocation'].append((start,start+len(data)))
    release=json.loads(pin(h/'output/DeleteGuard/proof.json',RELEASE_PROOF))['evidence']
    need({num(r['grant'][0]) for r in release}=={pc for pc,r in prior.items() if r['service'].startswith('release_')},'old release set')
    for r in release:
        pc=num(r['grant'][0]); origin=r['origin']; rows=r['rows']; start=num(origin.get('dword_load') or origin['conditional_new_array_call'])
        end=num(rows[-1][0])+len(bytes.fromhex(rows[-1][1])); need(start<pc<end,'release footprint')
        for a,encoded,_ in rows:
            d=bytes.fromhex(encoded); need(image[num(a)-BASE:num(a)-BASE+len(d)]==d,'prior release bytes')
        spans['prior-release'].append((start,end))
        if 'callee' in origin: spans['prior-release-gate'].append((num(origin['callee']),num(origin['mandatory_stop'])+6))
    for role,ranges in PROVENANCE.items(): spans[role].extend(ranges)
    return spans,set(previous_holds)


def frozen_markers(b,index,layout):
    # Conservative lexical supplement, NOT a claim that a constant is a control edge.
    # Only sealed W25 runtime-side C++ source, never generated code, tests, or guest execution.
    files={p:d for p,d in index['source_snapshot'].items() if p.startswith('tools/lift/whole/') and
           p.endswith(('.hpp','.cpp'))}
    need(len(files)==80,'frozen runtime file census')
    found=defaultdict(set)
    comments=re.compile(rb'//[^\r\n]*|/\*.*?\*/',re.S)
    word=re.compile(rb'\b0[xX]([0-9a-fA-F]{1,8})(?:[uUlL]*)\b')
    for path,digest in files.items():
        raw=pin(b/'source'/path,digest); stripped=comments.sub(b' ',raw)
        for token in word.findall(stripped):
            va=int(token,16)
            if LO<=va<END and layout.owner(va): found[va].add(path.rsplit('/',1)[-1])
    need({0x623e4f,0x401287,0x4012a1,0x4014e2,0x4014e7,0x694d78,0x694da1,0x694fa9,0x6958b6,
          0x7b2495,0x68b59c,0x68b5d2,0x42b3cb,0x7b2822,0x623572} <= found.keys(),'incomplete guard landmarks')
    return found


def typed_contacts(o,screen,targets):
    # Independent cross-check only. Preserve distinction between own return and other
    # literal operands from the very same row, including exact nested selector width.
    base=o/'export/indexed'; name='sho.text.jsonl.gz'
    listing=pin(base/name,TYPED); widths=pin(base/(name+'.widths'),WIDTHS)
    bands=tab(pin(base/(name+'.tsv'),BANDS)); seen=set(); count=0
    literal=re.compile(rb'\["(?:const|ram)",([4-9][0-9]{6}),[0-9]+\]')
    for band in bands:
        start=int(band['file_offset']); n=int(band['compressed_bytes']); data=gzip.decompress(listing[start:start+n])
        count+=data.count(b'\n'); selector=int(band['widths_offset']); cursor=0; last=-1
        for m in literal.finditer(data):
            if m.start()<last or int(m[1]) not in screen.addr: continue
            first=data.rfind(b'\n',0,m.start())+1; last=data.index(b'\n',m.end())
            src,size,form,ops=json.loads(data[first:last]); selector+=data.count(b'["space",',cursor,first); cursor=first
            exact=src in targets and size==5 and form=='CALL' and widths[selector:selector+1]==b'\x08' and ops==[
                ['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
                ['STORE',None,[['space','ram',0],['register',16,4],['const',src+5,4]]],
                ['CALL',None,[['ram',targets[src],4]]]]
            if exact: seen.add(src)
            for j,(op,dst,args) in enumerate(ops):
                for i,node in enumerate([dst,*args]):
                    if node and node[0] in ('const','ram') and node[1] in screen.addr:
                        screen.contact(src,node[1],'typed-own-return' if exact and (j,i)==(1,3) else f'typed-{op}-{node[0]}')
    need(seen==screen.windows.keys() and count==1422697,'typed listing or own return departure')


def expose(layout,screen,graph,transfers,roles,owners_veto,root_roles,sink_roles):
    report={}; paths=[]
    for role,sites in roles.items():
        if role!='orphan-target': screen.protect(sites,role)
        owners={layout.owner(a) for a in sites}-{0}
        same=[pc for pc,w in screen.windows.items() if w.owner in owners]
        if role in owners_veto:
            for pc in same: screen.holds[pc].add('owner:'+role)
        report[role]={'addresses':len(sites),'owners':len(owners),'same_owner':len(same)}
    # Forward closure from explicit roots and reverse closure from guarded sinks.
    # Report baseline and union projection separately and refuse either contact.
    for reverse,names in ((False,root_roles),(True,sink_roles)):
        direction='to' if reverse else 'from'
        for role in sorted(names):
            for stage,overlay in (('w25',()),('all-resumes',screen.windows)):
                tree=graph.closure(roles[role],overlay,reverse); hits=interior_only=0
                for pc,w in screen.windows.items():
                    endpoint=pc+5 if reverse else pc; path_direction=direction
                    if endpoint not in tree:
                        if reverse: continue
                        # Even a protected seed arriving only at the bypass join or one
                        # of the final definition bytes must not disappear from this veto.
                        endpoint=next((a for a in range(w.source,w.end) if a in tree),None)
                        if endpoint is None: continue
                        interior_only+=1; path_direction='from-window'
                    else: hits+=1
                    screen.holds[pc].add(f'{path_direction}:{role}:{stage}')
                    # Store a compact ordered witness of actual graph arcs: first and last,
                    # cross-owner transfers and projection dependencies; no guest stack inference.
                    seq=trace(tree,endpoint)
                    if reverse: seq.reverse()
                    raw=[num(v) for v in seq]; arcs=[f'{x:#x}>{y:#x}' for x,y in zip(raw,raw[1:]) if layout.owner(x)!=layout.owner(y) or x in overlay]
                    paths.append((pc,path_direction,role,stage,raw[0],raw[-1],len(raw),';'.join(arcs)))
                report[role][direction+'_'+stage]=[len(tree),hits]
                if not reverse: report[role]['interior_only_'+stage]=interior_only
    return report,paths


def inspect(repo,raw):
    runs=repo/'runs'; b=runs/'sho-allocation-sites-913311e'; h=runs/'sho-lifetime-913311e'; o=runs/'sho-script-owners-913311e'; g=b/'generated'
    index=json.loads(pin(b/'INDEX.json',INDEX)); integ=index['integrity']
    manifest=json.loads(pin(g/'generated.json',integ['generated/generated.json'])); files=manifest['files']
    need(files['sites.tsv']==SITES and manifest['inputs']['client']==IMAGE and manifest['inputs']['functions']==OWNERS and
         manifest['inputs']['listing']==TYPED and manifest['inputs']['policy']==POLICY,'W25 identity')
    image=pin(repo/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    layout=Layout(pin(o/'export/functions.tsv',OWNERS),pin(g/'program.cpp',files['program.cpp']))
    screen=Screen(windows_from(raw,layout))
    for pc,w in screen.windows.items():
        if not layout.entries[w.owner].startswith('FUN_'): screen.holds[pc].add('nonordinary-owner')
    bindings=json.loads(pin(b/'checks/service-bindings.json',integ['checks/service-bindings.json']))
    need(bindings['ok'] and bindings['services']==1902 and bindings['typed_edges']==16 and
         bindings['callbacks']==['0x694ec8','0x6958aa'] and bindings['cpp_stopped']=='0x694da1' and bindings['helper']=='0x695734','binding metadata')
    services={num(r['va']):r['service'] for r in tab(pin(g/'services.tsv',files['services.tsv']))}
    spans,held=history(b,h,layout,image,services)
    denied=[r for r in tab(pin(repo/'tools/offline/checkpoints.tsv',POLICY,normalize=True)) if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')]
    policy={num(r['primary_va']):r['id'] for r in denied}; evidence={num(v) for r in denied for v in r['additional_evidence_vas'].split() if v!='-'}
    need(len(policy)==39 and len(evidence)==120,'policy census')
    roots,edges,complete,documented,script_issuers=script_roots(o,manifest,layout)
    startup=json.loads(pin(b/'checks/startup.json',integ['checks/startup.json']))
    phases={num(r['entry']) for r in startup['native_review'] if r['review_only'] is True}
    need(len(phases)==9 and num(startup['entry_va'])==0x694faa,'native review phases')
    landmarks=frozen_markers(b,index,layout)
    ctors=set(); ctor_slots=defaultdict(list); ctor_review=json.loads(pin(b/'checks/constructors.json',integ['checks/constructors.json']))
    for r in tab(pin(b/'checks/constructors.tsv',CTORS)):
        root=num(r['root']); slot=num(r['slot_va']); need(struct.unpack_from('<I',image,slot-BASE)[0]==root,'constructor slot'); ctors.add(root)
        ctor_slots[root].append((r['slot_index'],hex(slot)))
    need(len(ctors)==ctor_review['roots']==1301 and ctor_review['authorized'] is False and ctor_review['sites_sha256']==SITES,'ctor census')
    graph,transfers,roles,counts,actual,targets,geom,registrations=scan(pin(g/'sites.tsv',SITES),layout,image,screen,services,policy,roots,NAMED_STOPS|held|{0x605e10})
    need(edges==actual and owner_closure(transfers,roots)==complete,'repaired getter closure')
    eh,installers,eh_counts=handlers(image,layout)
    src=pin(b/'source/tools/lift/whole/ctor_sources.hpp','39208b8846f0c9a62b7fd4712cf8e5179b3bca5bc984d0bfbefe2d3f7399f73f')
    ctor_pairs={(num(a),num(b)) for a,b in re.findall(rb'^    \{(0x[0-9a-f]+), (0x[0-9a-f]+), 0x[0-9a-f]+\},',src,re.M)}
    need(len(ctor_pairs)==146 and all(r in ctors and layout.edges[r+5]==(w,r+10) and layout.edges[w+70]==(0x68b550,w+75) for w,r in ctor_pairs),'ctor-pair sources')
    need(struct.unpack_from('<III',image,0x8a68d4-BASE)==(0,0x694ec8,0x6958aa) and
         all(image[a-BASE]==0xc3 for a in (0x694fa9,0x6958b6,0x401287,0x4012a1)),'C callbacks/receipted return PCs')
    for pc,name in {0x68b59c:'allocate_new',0x68b5d2:'allocate_new',0x62350f:'allocate_new',0x7b2495:'allocate_new',
                    0x7b2822:'move_secure',0x4015e8:'period_begin',0x4016c4:'period_end',0x42b3c5:'period_begin',
                    0x42b3cb:'time_get',0x4014fb:'load_cursor',0x401531:'register_class'}.items():
        need(services[pc]==name,'positive guard binding')
    roles.update({'script-accepted':roots,'script-closure':complete,'script-documented':documented,'script-source':script_issuers,
        'native-review':phases,'frozen-guard-literal':set(landmarks),'typed-frame-return':{x[2] for x in layout.frames.values()},
        'policy':set(policy),'policy-evidence':evidence,'handler':set(eh),'installer':installers,
        'typed-frame':set(layout.frames),'frame-target':{layout.edges[a][0] for a in layout.frames},
        'initializer-root':ctors,'c-callback':set(map(num,bindings['callbacks'])),'window-callback':{0x4012b0},
        'registration-helper':{0x694c8c,0x694bed},'c-init-helper':{0x695734},'entry':{0x694faa},
        'named-boundary':NAMED_STOPS|NAMED_WITNESSES,'ctor-pair-source':{v for pair in ctor_pairs for v in pair},
        'guard-service':{a for a,name in services.items() if name in ('period_begin','period_end','time_get','load_cursor','register_class','move_secure') or a in (0x7b2495,0x68b59c,0x68b5d2)}})
    for role,intervals in spans.items(): roles[role]={v for a,b in intervals for v in range(a,b)}
    owners_veto={'policy','policy-evidence','denied-target','handler','exit-root','script-closure','script-documented',
        'c-callback','window-callback','typed-frame','frame-target','bind','invoke','initializer','data','registration-helper',
        'c-init-helper','named-boundary','ctor-pair-source','initializer-root','entry','ctor-pair','script-source',
        'typed-frame-return','frozen-guard-literal'}
    root_roles={'entry','script-accepted','script-documented','c-callback','window-callback','handler','exit-root','denied-target',
        'initializer-root','frame-target','registration-helper','c-init-helper','ctor-pair-source','native-review','script-source'}
    sink_roles={'policy','policy-evidence','typed-frame','initializer-root','handler','registration-helper','registration','exit-root',
        'c-callback','window-callback','bind','invoke','initializer','data','script-closure','script-documented','guard-service',
        'named-boundary','ctor-pair-source','typed-frame-return','frozen-guard-literal','script-source',*spans}
    report,paths=expose(layout,screen,graph,transfers,roles,owners_veto,root_roles,sink_roles)
    absolute(image,screen); raw_edges(image,geom,screen); typed_contacts(o,screen,targets)
    origins={}
    for _,direction,role,_,first,last,_,_ in paths:
        if direction.startswith('from') and role=='exit-root':
            origins.setdefault(hex(first),{})['registration_push_then_call']=[[hex(p),hex(a)] for p,a in registrations[first]]
        elif direction.startswith('from') and role=='initializer-root': origins.setdefault(hex(first),{})['table_slot']=ctor_slots[first]
        elif role=='handler':
            root=first if direction.startswith('from') else last
            origins.setdefault(hex(root),{})['handler_roles']=sorted(eh[root])
    return screen,paths,dict(authorization='none',index=INDEX,sites=SITES,image=IMAGE,functions=OWNERS,policy=POLICY,
        w18=OLD,w25=W25,w25_exclusions=W25HOLDS,w18_release_proof=RELEASE_PROOF,ctors=CTORS,
        windows_sha256=sha(raw),counts=counts,roles=report,handlers=eh_counts,windows=len(screen.windows),holds=len(screen.holds),
        families=Counter(FAMILY[t][0] for t in targets.values()), footprints={k:len(v) for k,v in spans.items()},
        guard_source_files=dict(sorted(Counter(f for names in landmarks.values() for f in names).items())),path_origins=origins)


def table(header,lines):
    return (header+'\n'+''.join('\t'.join(map(str,row))+'\n' for row in lines)).encode('ascii')


PEER_KINDS={'ledger-target':'ledger.target','ledger-resume':'ledger.resume','pe-absolute-offset':'pe.le32-file-offset',
            'dispatch-start':'dispatch.partition','typed-own-return':'typed.own-store'}
DIRECT_TYPED={'typed-BRANCH-ram':'typed.BRANCH','typed-CBRANCH-ram':'typed.CBRANCH','typed-CALL-ram':'typed.CALL'}
FIXED={'owner.entry','owner.range','program.call','program.resume','raw.listed-target','raw.embedded-target','raw.unlisted-target',
       'raw.e8-resume','raw.embedded-resume','raw.unlisted-resume'}


def corroborate(screen,receipt,path,digest):
    peer=json.loads(pin(path,digest)); need(peer['windows_sha256']==receipt['windows_sha256'] and peer['scope']==len(screen.windows),
                                         'peer window digest or count')
    common=FIXED|set(PEER_KINDS.values())|set(DIRECT_TYPED.values())|{'typed.operand'}
    observed=Counter()
    for pc,s,d,k in screen.contacts:
        role=PEER_KINDS.get(k,DIRECT_TYPED.get(k,k if k in FIXED else 'typed.operand' if k.startswith('typed-') else None))
        need(role,'unknown corroboration kind '+k)
        verdict=('embedded-not-dispatchable' if role.startswith('raw.embedded-') else
                 'source-start' if d==screen.windows[pc].source else
                 'own-return' if role in ('ledger.resume','typed.own-store','raw.e8-resume') and s==pc and d==pc+5 else 'hold')
        observed[(pc,s,d,role,verdict)]+=1
    expected=Counter((num(r['pc']),num(r['source_or_file_offset']),num(r['destination']),r['kind'],r['verdict']) for r in
        tab(pin(path.parent/'contacts.tsv',peer['contacts_sha256'])) if r['kind'] in common)
    need(observed==expected,'peer contact mismatch: ours-only='+str(list((observed-expected).items())[:5])+
                          ', peer-only='+str(list((expected-observed).items())[:5]))
    blocked={pc for pc,_,_,_,v in observed if v=='hold'}
    peer_held={num(r['pc']) for r in tab(pin(path.parent/'holds.tsv',peer['holds_sha256']))}
    need(blocked<=peer_held<=screen.windows.keys() and len(peer_held)==peer['held'],'lost peer veto')
    return {'summary_sha256':digest,'contacts_sha256':peer['contacts_sha256'],'windows':len(screen.windows),'compared':sum(expected.values()),
            'by_kind':dict(sorted(Counter(k for _,_,_,k,_ in expected.elements()).items())), 'common_arrival_holds':len(blocked),
            'other_arrival_holds':sorted(map(hex,peer_held-blocked)),'veto_union':len(peer_held|screen.holds.keys()),
            'scope':'exact shared contact/strict-verdict multiset and aggregate veto; neither clear status nor a grant'}


def controls():
    # Only invented record/graph labels. Never guest bytes, guest IR, or program state.
    g=Graph(128)
    def arc(x,y): g.direct[x]=y; g.incoming[y].append(x)
    def step(x,n): g.next[x]=n; g.prior[x+n]=n
    arc(2,10); step(15,3); arc(18,29); step(34,2); arc(36,2)
    need(18 not in g.closure({2}) and 18 in g.closure({2},{10}) and 36 not in g.closure({2},{10}),'forward stop')
    need(2 not in g.closure({36},{29},True) and 2 in g.closure({36},{10,29},True),'reverse stop')
    need(trace(g.closure({2},{10,29}),36)==list(map(hex,(2,10,15,18,29,34,36))),'chained projection')
    for seeds in ({2},{18},{29},{36}):
        for overlay in (set(),{10},{29},{10,29}):
            for target in (2,10,15,18,29,34,36,127):
                need((target in g.closure(seeds,overlay))==bool(seeds & g.closure({target},overlay,True).keys()),'two-sided closure')
    # Owner join uses an actual range index. No same-owner jump over a hole or thunk.
    home=LO+0x100; other=home+0x80
    l=Layout.__new__(Layout); l.ranges=[(home,home+50,home),(other,other+50,other)]; l.starts=[home,other]; l.thunks={other}
    def line(pc,start,end): return f'{pc:#x}\t{start:#x}\t{end:#x}\n'.encode()
    row=line(home+7,home+3,home+21); row2=line(home+30,home+24,home+38); two=WINDOWS_HEADER+row+row2
    need(len(windows_from(two,l))==2 and not windows_from(WINDOWS_HEADER,l),'valid intervals')
    samples=[b'',b'\xef\xbb\xbf'+two,two[:-1],two.replace(b'\n',b'\r\n'),two+b'\n',two.replace(b'0x',b'0x0'),
             two.replace(b'0x',b'0X'),two.replace(b'\t',b' '),WINDOWS_HEADER+row*2,WINDOWS_HEADER+row2+row,
             WINDOWS_HEADER+line(home+8,home+7,home+20),WINDOWS_HEADER+line(home+8,home+4,home+15),
             WINDOWS_HEADER+line(home+8,home+4,other+1),WINDOWS_HEADER+line(other+8,other+4,other+16),
             WINDOWS_HEADER+line(home+65,home+61,home+76)]
    for i,data in enumerate(samples):
        try: windows_from(data,l)
        except ValueError: pass
        else: raise ValueError(f'malformed window {i} accepted')
    s=Screen({12:Window(12,8,22,1),24:Window(24,21,33,1)})
    s.protect({21},'A'); s.protect({33},'outside')
    need(set(s.holds)=={12,24} and all(v=={'overlapping-submitted-windows','overlap:A'} for v in s.holds.values()),'half-open holds')
    sx=Screen({10:Window(10,8,18,2),29:Window(29,26,37,2)})
    class Labels:
        def owner(self,p): return 2 if 8<=p<40 else 1
    report,paths=expose(Labels(),sx,g,{}, {'root':{2},'inside-only':{17},'sink':{36}},set(),{'root','inside-only'},{'sink'})
    need('from:root:w25' in sx.holds[10] and 'from:root:w25' not in sx.holds[29] and 'from:root:all-resumes' in sx.holds[29]
         and 'from-window:inside-only:w25' in sx.holds[10] and 'from-window:inside-only:w25' not in sx.holds[29]
         and 'to:sink:w25' not in sx.holds[10] and 'to:sink:all-resumes' in sx.holds[10] and
         any(row[0]==10 and row[1:4]==('to','sink','all-resumes') and row[4:7]==(15,36,5) for row in paths),'guard route visibility')
    print(f'fabricated controls OK: 128 directional duals, {len(samples)} malformed intervals, guard/projection/overlap witnesses')


def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--root',type=Path,default=Path.cwd()); p.add_argument('--windows',type=Path)
    p.add_argument('--windows-sha'); p.add_argument('--out',type=Path); p.add_argument('--controls',action='store_true')
    p.add_argument('--peer-summary',type=Path,help='optional DropArrival summary.json for the identical window input')
    p.add_argument('--peer-sha'); a=p.parse_args(); need(bool(a.peer_summary)==bool(a.peer_sha),'pin peer summary')
    if a.controls: controls()
    if not any((a.windows,a.windows_sha,a.out)) and a.controls: return
    need(a.windows and a.windows_sha and a.out,'--windows FILE --windows-sha SHA --out DIR required')
    raw=pin(a.windows,a.windows_sha); screen,paths,summary=inspect(a.root,raw); dest=a.out; dest.mkdir(parents=True,exist_ok=True)
    if a.peer_summary: summary['peer']=corroborate(screen,summary,a.peer_summary,a.peer_sha)
    # One PC per row, semicolon-separated fixed reason tokens (never permissions).
    out=table('pc\treason',((hex(pc),';'.join(sorted(reasons))) for pc,reasons in sorted(screen.holds.items())))
    contacts=table('pc\tsource\tdestination\tkind',((hex(pc),hex(src),hex(d),k) for pc,src,d,k in sorted(screen.contacts)))
    witness=table('pc\tdirection\trole\tstage\tfirst\tlast\tnodes\tcrossings_or_overlay',
        ((hex(pc),d,r,s,hex(f),hex(l),n,edges) for pc,d,r,s,f,l,n,edges in sorted(paths)))
    summary.update(holds_sha256=sha(out),paths_sha256=sha(witness),contacts_sha256=sha(contacts),contact_counts=Counter(x[-1] for x in screen.contacts))
    (dest/'screened.tsv').write_bytes(raw); (dest/'holds.tsv').write_bytes(out); (dest/'contacts.tsv').write_bytes(contacts); (dest/'paths.tsv').write_bytes(witness)
    (dest/'receipt.json').write_bytes((json.dumps(summary,sort_keys=True,indent=2)+'\n').encode('ascii'))
    print(json.dumps({k:summary[k] for k in ('authorization','windows','windows_sha256','holds','holds_sha256','families','contact_counts')}))


if __name__=='__main__':
    try: main()
    except (OSError,ValueError,KeyError,struct.error) as exc:
        print(f'REFUSED: {exc}',file=sys.stderr); sys.exit(2)
