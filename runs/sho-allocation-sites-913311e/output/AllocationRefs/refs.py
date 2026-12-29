"""W25 static veto screen. A clear local window is neither approval nor an execution claim."""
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
INDEX = '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8'
SITES = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
TYPED = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
OLD = '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'
GUARD = '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2'
WITNESS = 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b'
ROOTS = '7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
# W23 immutable generator provenance windows (exclusive ends). These are not whole-owner bans.
PROVENANCE = {
    'vector': ((0x6237d4,0x6237eb),(0x623536,0x623577),(0x622070,0x622134),(0x7b2800,0x7b2831)),
    'scale': ((0x622116,0x622124),(0x7b2480,0x7b24db)),
    'period-tick-window': ((0x694e1b,0x694e29),(0x4014b0,0x40165a),(0x401660,0x4016e3),
        (0x42b310,0x42b3f2),(0x42b68d,0x42b6a5),(0x811b80,0x811bb7),(0x42a250,0x42a2f4),
        (0x42aff5,0x42aff8),(0x42f31e,0x42f344),(0x420510,0x420527)),
    'path': ((0x403420,0x40356b),(0x403570,0x4038db),(0x403f70,0x40418a),(0x404190,0x4044e9),
             (0x4044f0,0x4046c4),(0x4046d0,0x40472a),(0x404730,0x4048bd),(0x404e00,0x404f3c)),
    'seal-body': ((0x623e00,0x624125),),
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
    owner: int
    push: int
    size: int
    cleanup: int
    end: int

    def line(self):
        return (f'{self.pc:#x}\t{self.owner:#x}\t{self.pc+5:#x}\t0x694fd8\t0x8a4690\tallocate_new\t'
                f'{self.push:#x}\t{self.size:#x}\t{self.cleanup:#x}\n').encode('ascii')


def cohort(h, image):
    prior = {num(r['pc']) for r in tab(pin(h/'approved.tsv', OLD))}
    guards = {num(r['pc']):r for r in tab(pin(h/'output/NewGuard/per_site.tsv', GUARD))}
    out = {}
    for r in tab(pin(h/'output/NewWitness/witness.tsv', WITNESS)):
        if r['decision'] != 'outside-proposal-scope':
            continue
        w = Window(*(num(r[key]) for key in ('pc','owner','push','size','cleanup','end_exclusive')))
        g = guards[w.pc]
        need(g['verdict']=='proved' and g['service']=='allocate_new' and g['slot']=='0x8a4690' and
             r['push']==g['size_pc'] and all(r[key]==g[key] for key in
             ('pc','owner','resume','target','size','cleanup','first','use')), 'joint evidence')
        need(r['target']=='0x694fd8' and num(r['resume'])==w.pc+5 and w.pc not in out, 'joint target')
        out[w.pc] = w
    need(len(out)==986 and len(prior)==39, 'scope')
    for w in [Window(0x62350f,0x6234c0,0x623507,512,0x623516,0x62351b),
              Window(0x68b5d2,0x68b550,0x68b5cd,40,0x68b5d7,0x68b5dc)]:
        need(guards[w.pc]['verdict']=='held' and w.pc not in out, 'separate-review boundary')
        out[w.pc]=w
    need(not (prior | {0x895424,0x5df29f,0x897a23,0x7b2495}) & out.keys(), 'previous or held')
    for w in out.values():
        raw = image[w.push-BASE:w.end-BASE]
        size = 2 if raw[0]==106 else 5
        need(raw[0] in (104,106) and int.from_bytes(raw[1:size],'little',signed=True)==w.size>0 and
             raw[w.pc-w.push:w.pc-w.push+5]==struct.pack('<Bi',232,0x694fd8-w.pc-5) and
             raw[w.cleanup-w.push:w.cleanup-w.push+3]==b'\x83\xc4\x04', 'literal join')
    return dict(sorted(out.items()))


def approved(raw, windows, holds):
    need(raw.startswith(HEADER) and raw.endswith(b'\n'), 'canonical LF schema')
    selected = set(); last = 0
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc = num(line.partition(b'\t')[0]); w = windows.get(pc)
        need(w and pc>last and line==w.line(), f'unknown, altered or unordered row {pc:#x}')
        need(not holds.get(pc), f'held {pc:#x}: {sorted(holds.get(pc,()))}')
        selected.add(pc); last=pc
    need(0x68b5d2 not in selected or 0x68b59c in selected, 'missing first allocation')
    return selected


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
        self.windows=windows; self.addr={}; self.holds=defaultdict(set); self.notes=defaultdict(set)
        self.events=defaultdict(list)
        for w in windows.values():
            for a in range(w.push,w.end):
                need(a not in self.addr, 'cohort overlap'); self.addr[a]=w.pc

    def arrival(self, src, dest, kind, possible=False):
        pc=self.addr.get(dest)
        if pc is None: return
        w=self.windows[pc]
        if src==pc and dest==pc+5 and kind in ('own-typed-return','own-resume'): return
        level='push' if dest==w.push else 'possible' if possible else 'hold'
        table=self.holds if level=='hold' else self.notes
        table[pc].add(level+':'+kind)
        self.events[pc].append([level,kind,hex(src),hex(dest)])

    def protect(self, sites, role):
        for a in sites:
            if a in self.addr: self.holds[self.addr[a]].add(f'{role}@{a:#x}')


def typed(o, screen):
    base=o/'export/indexed'; name='sho.text.jsonl.gz'
    listing=pin(base/name,TYPED); widths=pin(base/(name+'.widths'),WIDTHS)
    bands=tab(pin(base/(name+'.tsv'),BANDS)); seen=set(); records=0; operands=0
    literal=re.compile(rb'\["(?:const|ram)",([4-9][0-9]{6}),[0-9]+\]')
    for band in bands:
        start=int(band['file_offset']); length=int(band['compressed_bytes'])
        data=gzip.decompress(listing[start:start+length]); records+=data.count(b'\n')
        cursor=0; selector=int(band['widths_offset']); last=-1
        for m in literal.finditer(data):
            value=int(m[1])
            if value not in screen.addr or m.start()<last: continue
            first=data.rfind(b'\n',0,m.start())+1; last=data.index(b'\n',m.end())
            src,n,form,ops=json.loads(data[first:last]); selector+=data.count(b'["space",',cursor,first); cursor=first
            exact=(src in screen.windows and n==5 and form=='CALL' and widths[selector:selector+1]==b'\x08' and ops==[
                ['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
                ['STORE',None,[['space','ram',0],['register',16,4],['const',src+5,4]]],
                ['CALL',None,[['ram',0x694fd8,4]]]])
            if exact: seen.add(src)
            for j,(op,dst,args) in enumerate(ops):
                for i,node in enumerate([dst,*args]):
                    if not node or node[0] not in ('ram','const') or node[1] not in screen.addr: continue
                    operands+=1
                    role='own-typed-return' if exact and (j,i)==(1,3) else 'typed-'+op+'-'+node[0]
                    screen.arrival(src,node[1],role)
    need(seen==screen.windows.keys() and records==1422697, 'missing exact typed return')
    return dict(listed=records,window_operands=operands,own_return_words=len(seen))


def raw_refs(image, tags, screen):
    # Every file phase. An unlisted or mid-instruction rel8 byte pair is not a listed transfer.
    counts=Counter()
    for m in re.finditer(rb'[\x40-\x8a]\x00',image):
        p=m.start()-2
        if p<0: continue
        v=struct.unpack_from('<I',image,p)[0]
        if v in screen.addr:
            counts['absolute']+=1; screen.arrival(p,v,'LE32-file-offset')
    for m in re.compile(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f(?=[\x80-\x8f])').finditer(image,LO-BASE,END-BASE):
        p=m.start(); op=image[p]; n=6 if op==15 else 5 if op in (232,233) else 2
        if p+n>END-BASE: continue
        d=struct.unpack_from('<b' if n==2 else '<i',image,p+n-(1 if n==2 else 4))[0]
        a=BASE+p; v=a+n+d
        if op==232 and a+n in screen.addr and tags[p]!=1:
            role=('gap' if tags[p]==0 else 'inside')+'-E8-resume'
            counts[role]+=1; screen.arrival(a,a+n,role,possible=(tags[p]==2))
        if v not in screen.addr: continue
        role=('gap','listed','inside')[tags[p]]+'-rel'+('8' if n==2 else '32')
        counts[role]+=1; screen.arrival(a,v,role,possible=(tags[p]==2))
    return counts


class Graph:
    """Only literal adjacency. Ordinary calls include a separate conditional resume, not a callee summary."""
    def __init__(self, end=END):
        self.next=bytearray(end); self.direct={}

    def closure(self, seeds, resume=()):
        # A node at an unlisted/non-owned address has no outgoing adjacency.
        paths=dict.fromkeys(sorted(set(seeds))); queue=deque(paths)
        while queue:
            a=queue.popleft()
            if not 0<=a<len(self.next): continue
            step=5 if a in resume else self.next[a]
            if step and a+step not in paths:
                paths[a+step]=a; queue.append(a+step)
            t=self.direct.get(a)
            if t and t not in paths: paths[t]=a; queue.append(t)
        return paths


def trace(paths, dest):
    nodes=[]
    while dest is not None:
        nodes.append(hex(dest)); dest=paths[dest]
    return nodes[::-1]


def check_change(old,new):
    a=old.split(b'\t'); b=new.split(b'\t')
    need(len(b)==8 and a[:5]==b[:5] and a[6]==b[6]==b'' and a[5]==b'stop' and b[5]==b'native' and
         b[7]==b'\n' and not a[4].startswith((b'J',b'CALL',b'RET')) and
         a[7].partition(b':')[0] in (b'instruction',b'register-class',b'sse-packed-memory'),
         'unexpected successor delta: '+a[0].decode())


def scan(raw, old, layout, image, screen, services, policy, script):
    header=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
    rows=io.BytesIO(raw); need(rows.readline()==header,'sites header')
    before=io.BytesIO(old) if old is not raw else None
    if before: need(before.readline()==header,'original header')
    graph=Graph(); tags=bytearray(END-BASE); transfers=defaultdict(dict); roles=defaultdict(set)
    blocks=iter(layout.blocks); block=next(blocks); cursor=block[0]; last=0; prior=0
    counts=Counter(); seen=set(); calls=set(); grants=set(); reg=[]; script_edges={}; policy_seen=set()
    known=screen.addr; touched=0; nrows=0; changed=0; pending=0; cursor_by={pc:w.push for pc,w in screen.windows.items()}
    for a,_,_ in layout.blocks:
        screen.arrival(a,a,'dispatch-start')
    for line in rows:
        if before:
            orig=before.readline()
            if orig!=line: check_change(orig,line); changed+=1
        v,n,ops,o,m,k,t,why=line[:-1].decode('ascii').split('\t')
        a=int(v,16); n=int(n); w=num(o); t=num(t); b=a+n; nrows+=1
        if not block or not (a==cursor and w==block[2] and last<=a<b<=block[1]):
            raise ValueError('dispatch tiling '+v)
        if b==block[1]:
            block=next(blocks,None); cursor=block[0] if block else 0
        else: cursor=b
        p=a-BASE; tags[p]=1
        if n>1: tags[p+1:p+n]=b'\x02'*(n-1)
        if prior and last==a and prior!=w: graph.next[prior_pc]=0
        if w and k not in ('stop','ret'):
            if m!='JMP': graph.next[a]=n
            if t and k in ('call','branch','initializer'):
                graph.direct[a]=t; dst=layout.owner(t)
                need(dst,'unowned admitted destination')
                if w!=dst: transfers[w].setdefault(dst,(a,t))
        if t:
            counts['target-column']+=1
            if t in known: screen.arrival(a,t,'target-'+k if w else 'unowned-target')
            if not w: roles['orphan-target'].add(t)
        if m=='CALL':
            if b in known: screen.arrival(a,b,'own-resume' if a in screen.windows else 'foreign-resume')
            counts['resumes']+=1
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
        if a in known:
            pc=known[a]; spec=screen.windows[pc]; touched+=1
            need(w==spec.owner and a==cursor_by[pc] and b<=spec.end and w not in layout.thunks,'owner/window '+v)
            if a==pc:
                need((n,m,k,t,why)==(5,'CALL','stop',0x694fd8,'call-thunk'),'not a stopped E8')
                seen.add(pc)
            else: need(k=='native' and not t,'non-native neighbor '+v)
            cursor_by[pc]=b
        if t==0x694c8c:
            need(m=='CALL' and k=='call' and pending and pending_owner==w,'registration literal')
            dest=struct.unpack_from('<I',image,pending-BASE+1)[0]
            need(LO<=dest<END,'registration range')
            reg.append((pending,a,dest)); roles['exit-root'].add(dest); roles['registration'].add(a)
        if m=='PUSH':
            pending=a if n==5 and image[p]==104 else 0; pending_owner=w
        elif m not in ('MOV','MOVSS') or last!=a or w!=prior: pending=0
        if a==0x694fd8: need((n,m,k,t,why)==(6,'JMP','stop',0,'indirect-or-local-branch'),'provider changed')
        if a==0x623f00: need(k=='stop' and why=='not-near-direct-call','second EBX use')
        if a in (0x50aac3,0x62216d): need(k=='stop','vector boundary')
        last=b; prior=w; prior_pc=a
    need(not before or not before.readline(),'successor missing rows')
    need(block is None and nrows==1422697 and seen==screen.windows.keys() and
         all(cursor_by[pc]==w.end for pc,w in screen.windows.items()),'incomplete ledger')
    need(calls==layout.edges.keys() and grants==services.keys() and len(grants)==951 and policy_seen==policy.keys(), 'metadata join')
    need(len(roles['denied-target'])==26 and len(reg)==1084 and len(roles['exit-root'])==1080,'root census')
    counts.update(dict(listed=nrows,window_records=touched,successor_changes=changed,edges=len(calls),
                       services=len(grants),registrations=len(reg),frames=len(layout.frames),blocks=len(layout.blocks)))
    return graph,tags,transfers,roles,counts,script_edges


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
    documented=set()
    for name,digest in (
        ('PropertyRoots/anchors','a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab'),
        ('PropertyRoots/refusals','d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610'),
        ('ProtocolRoots/anchors','c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9'),
        ('ProtocolRoots/refusals','261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b')):
        documented.update(num(r['entry']) for r in tab(pin(o/'output'/(name+'.tsv'),digest)))
    return set(roots),edges,complete,documented


def owner_closure(graph, entries):
    found=set(entries); queue=deque(found)
    while queue:
        for target in graph.get(queue.popleft(),()):
            if target not in found: found.add(target); queue.append(target)
    return found


def expose(layout, screen, graph, transfers, roles, policy, evidence, eh, installers, roots, complete, documented, ctors):
    need(owner_closure(transfers,roots)==complete,'W22 accepted exits differ')
    roles.update({'script-accepted':roots,'script-closure':complete,'script-documented':documented,
                  'policy':set(policy),'policy-evidence':evidence,'handler':set(eh),'installer':installers,
                  'typed-frame':set(layout.frames),'frame-target':{layout.edges[a][0] for a in layout.frames},
                  'initializer-root':ctors,'c-callback':{0x694ec8,0x6958aa},'window-callback':{0x4012b0},
                  'registration-helper':{0x694c8c,0x694bed},'entry':{0x694faa}})
    owner_veto={'policy','policy-evidence','denied-target','handler','exit-root','script-closure','script-documented',
                'c-callback','window-callback','typed-frame','frame-target','bind','invoke','initializer','data','registration-helper'}
    report={}; graph_hits={}
    for role,sites in roles.items():
        owners={layout.owner(a) for a in sites}-{0}
        if role!='orphan-target': screen.protect(sites,role)
        same=0
        for pc,w in screen.windows.items():
            if w.owner in owners:
                same+=1; target=screen.holds if role in owner_veto else screen.notes
                target[pc].add('owner:'+role)
        report[role]=dict(addresses=len(sites),owners=len(owners),same_owner_windows=same)
    for name,spans in PROVENANCE.items():
        for start,limit in spans:
            screen.protect(range(start,limit),'provenance:'+name)
    # No unowned row has an outgoing edge. Compare direct adjacency twice: the sealed
    # stops and a conservative superset in which every examined E8 has a resume arc.
    for role in ('entry','script-accepted','script-documented','c-callback','window-callback','handler',
                 'exit-root','denied-target','initializer-root','frame-target','registration-helper'):
        sites=roles[role]
        for name,resume in [('stopped',()),('conditional',screen.windows)]:
            paths=graph.closure(sites,resume)
            hits=sorted(paths.keys() & screen.windows.keys())
            report[role][name]=dict(nodes=len(paths),windows=len(hits))
            if hits:
                graph_hits[role+'-'+name]={hex(pc):trace(paths,pc) for pc in hits}
                for pc in hits:
                    target=screen.notes if role=='initializer-root' else screen.holds
                    target[pc].add('route:'+role+':'+name)
        broad=owner_closure(transfers,{layout.owner(a) for a in sites}-{0})
        report[role]['owner_adjacency_only']=sum(w.owner in broad for w in screen.windows.values())
        for pc,w in screen.windows.items():
            if w.owner in broad: screen.notes[pc].add('owner-graph:'+role)
    return report,graph_hits


def contact_profiles(layout, graph, roles, screen, selected):
    # These independent review seeds include non-entry evidence PCs, NOT transfers
    # to those addresses. Keep separate from the negative decision and from EH roots.
    def parents(name):
        return {layout.owner(a) for a in roles[name]}-{0}
    groups={'policy-parent':parents('policy'),'evidence-parent':parents('policy-evidence'),
            'evidence-pc':roles['policy-evidence'],'sealed-parent':parents('bind'),
            'frame-parent':parents('typed-frame'),'orphan-target-column':roles['orphan-target']}
    out={}
    for name,seeds in groups.items():
        item={'independent_seeds':len(seeds)}
        for key,overlay in [('baseline',()),('conditional',selected)]:
            paths=graph.closure(seeds,overlay); hits={}
            for pc in sorted(selected & paths.keys()):
                proof=trace(paths,pc)
                hits[hex(pc)]={'seed':proof[0],'nodes':len(proof),
                    'owner_crossings':[[a,b] for a,b in zip(proof,proof[1:]) if layout.owner(num(a))!=layout.owner(num(b))]}
            item[key]=hits
        item['added_contacts']=sorted(item['conditional'].keys()-item['baseline'].keys())
        out[name]=item
    return dict(scope='Advisory only. No seed or resume grants; no guard outcome, shadow-stack or call-return feasibility.',
                projected_count=len(selected),projected_sha=sha(HEADER+b''.join(screen.windows[x].line() for x in sorted(selected))),
                profiles=out)


def inspect(repo,baseline=None,digest=None):
    runs=repo/'runs'; b=runs/'sho-data-ops-913311e'; g=b/'generated'; o=runs/'sho-script-owners-913311e'
    h=runs/'sho-lifetime-913311e'
    image=pin(repo/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    integrity=json.loads(pin(b/'INDEX.json',INDEX))['integrity']
    manifest=json.loads(pin(g/'generated.json',integrity['generated/generated.json']))
    files=manifest['files']; need(files['sites.tsv']==SITES,'W23 sites')
    old=pin(g/'sites.tsv',SITES); sites=old
    owner_data=pin(o/'export/functions.tsv',OWNERS)
    layout=Layout(owner_data,pin(g/'program.cpp',files['program.cpp']))
    bindings=json.loads(pin(b/'checks/service-bindings.json',integrity['checks/service-bindings.json']))
    need(bindings['ok'] and bindings['services']==951 and bindings['typed_edges']==16 and
         bindings['callbacks']==['0x694ec8','0x6958aa'] and bindings['cpp_stopped']=='0x694da1', 'binding seal')
    services={num(r['va']):r['service'] for r in tab(pin(g/'services.tsv',files['services.tsv']))}
    need(services[0x7b2495]=='allocate_new' and services[0x7b2822]=='move_secure','existing service windows')
    need(bool(baseline)==bool(digest),'pair --baseline with --baseline-sha')
    if baseline:
        alt=json.loads((baseline/'generated.json').read_bytes()); sites=pin(baseline/'sites.tsv',digest)
        need(alt['files']['sites.tsv']==digest,'successor manifest')
        for key in ('program.cpp','services.tsv','gaps.tsv','unlisted.bin'):
            need(alt['files'][key]==files[key],'successor changed '+key); pin(baseline/key,files[key])
        for key,val in (('policy',POLICY),('functions',OWNERS),('listing',TYPED),('client',IMAGE)):
            need(alt['inputs'][key]==val,'successor '+key)
    sealed=pin(repo/'tools/offline/checkpoints.tsv',POLICY,normalize=True)
    denied=[r for r in tab(sealed) if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')]
    policy={num(r['primary_va']):r['id'] for r in denied}
    evidence={num(v) for r in denied for v in r['additional_evidence_vas'].split() if v!='-'}
    need(len(policy)==39 and len(evidence)==120,'denial profile')
    roots,edges,complete,documented=script_roots(o,manifest,layout)
    ctor_sha='feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500'
    ctor_review=json.loads(pin(b/'checks/constructors.json',integrity['checks/constructors.json']))
    ctors=set()
    for r in tab(pin(b/'checks/constructors.tsv',ctor_sha)):
        root=num(r['root']); slot=num(r['slot_va'])
        need(struct.unpack_from('<I',image,slot-BASE)[0]==root,'initializer address')
        ctors.add(root)
    need(len(ctors)==ctor_review['roots']==1301 and ctor_review['authorized'] is False and
         ctor_review['sites_sha256']==SITES,'initializer root census')
    windows=cohort(h,image); screen=Screen(windows)
    need(all(layout.owner(a)==windows[pc].owner for a,pc in screen.addr.items()),'island coverage')
    graph,tags,transfers,roles,counts,actual=scan(sites,old,layout,image,screen,services,policy,roots)
    need(edges==actual,'W22 direct-call exits')
    eh,installers,eh_counts=handlers(image,layout)
    exposures,paths=expose(layout,screen,graph,transfers,roles,policy,evidence,eh,installers,roots,complete,documented,ctors)
    counts['window_bytes']=len(screen.addr); counts['window_owners']=len({w.owner for w in windows.values()})
    counts['script_exits']=len(actual)
    raw_counts=raw_refs(image,tags,screen)
    listing=typed(o,screen)
    summary=dict(authorization='none',scope='negative-only static screen; no execution or activation',
                 baseline=digest or SITES,index=INDEX,image=IMAGE,owners=OWNERS,policy=POLICY,listing=TYPED,widths=WIDTHS,
                 historical=[OLD,GUARD,WITNESS],scripts=ROOTS,constructors=ctor_sha,counts=counts,raw=raw_counts,typed=listing,handlers=eh_counts,
                 exposures=exposures,windows=len(windows),holds=len(screen.holds),
                 reasons=Counter(reason for aset in screen.holds.values() for reason in aset))
    details={hex(pc):dict(owner=hex(w.owner),push=hex(w.push),end=hex(w.end),holds=sorted(screen.holds.get(pc,())),
                          context=sorted(screen.notes.get(pc,())),references=screen.events.get(pc,[])) for pc,w in windows.items()}
    return screen,summary,dict(windows=details,paths=paths),(layout,graph,roles)


def corroborate(screen, directory):
    """Optional, never a source of positive evidence for this screen."""
    peer_data=pin(directory/'audit.json','7d4c2adb844383fc6cbd01c83d5cea87685f68dcb353ddecb09ae2e458308613')
    peer=json.loads(peer_data); counts=Counter()
    conv={'LE32-file-offset':'pe.absolute-word','dispatch-start':'program.block-start','foreign-resume':'ledger.resume',
          'inside-E8-resume':'raw.e8-return','inside-rel8':'raw.relative','inside-rel32':'raw.relative',
          'listed-rel32':'raw.relative','listed-rel8':'raw.relative','target-branch':'ledger.target',
          'target-call':'ledger.target','typed-BRANCH-ram':'typed.BRANCH','typed-CALL-ram':'typed.CALL',
          'typed-CBRANCH-ram':'typed.CBRANCH','typed-STORE-const':'typed.operand'}
    need(len(peer['windows'])==len(screen.windows),'peer cohort')
    for pc,w in screen.windows.items():
        rec=peer['windows'][hex(pc)]
        need(w.line()==('\t'.join(rec['row'])+'\n').encode() and w.end==num(rec['end_exclusive']),'peer window')
        observed=Counter((conv[role],src,dst) for _,role,src,dst in screen.events.get(pc,()))
        expected=Counter((role,src,dst) for role,src,dst,level,_ in rec['references']
                         if role in conv.values() and level!='own-return' and
                         not (role=='raw.e8-return' and level=='push-start'))
        need(observed==expected,f'peer reference disagreement: {pc:#x}')
        counts.update(x[0] for x in observed.elements())
    direct=sorted(pc for pc,values in screen.holds.items() if 'hold:dispatch-start' in values)
    negative=HEADER+b''.join(screen.windows[pc].line() for pc in direct)
    need(pin(directory/'holds.tsv',peer['holds_tsv_sha256'])==negative,'peer partition holds')
    return dict(audit_sha=sha(peer_data),common=len(screen.windows),matches=counts,total=counts.total(),
                partition_holds=[hex(k) for k in direct],negative_only_sha=sha(negative))


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--repo',type=Path,default=Path.cwd()); cli.add_argument('--baseline',type=Path); cli.add_argument('--baseline-sha')
    cli.add_argument('--approved','--check-subset',type=Path); cli.add_argument('--approved-sha'); cli.add_argument('--emit', action='store_true')
    cli.add_argument('--peer',type=Path,help='optional sealed W23 ArrivalAudit directory')
    cli.add_argument('--contexts',action='store_true',help='independent advisory seed projections on subset, or all non-vetoed PCs')
    args=cli.parse_args(); need(not args.approved_sha or args.approved,'approved path required')
    need(not args.emit or not any((args.peer,args.baseline,args.approved,args.contexts)), 'emit only sealed W23 inventory')
    screen,summary,details,graph_inputs=inspect(args.repo,args.baseline,args.baseline_sha)
    if args.peer:
        need(summary['baseline']==SITES,'peer baseline must be W23')
        summary['peer']=corroborate(screen,args.peer)
    if args.approved:
        raw=args.approved.read_bytes()
        need(not args.approved_sha or sha(raw)==args.approved_sha,'approved digest')
        selected=approved(raw,screen.windows,screen.holds)
        summary.update(subset=len(selected),subset_sha=sha(raw))
    if args.contexts:
        if not args.approved: selected=screen.windows.keys()-screen.holds.keys()
        summary['independent_contexts']=contact_profiles(*graph_inputs,screen,selected)
    negative=HEADER+b''.join(screen.windows[pc].line() for pc in sorted(screen.holds))
    summary['negative_only_sha']=sha(negative)
    if args.emit:
        (HERE/'holds.tsv').write_bytes(negative)
        data=(json.dumps(details,sort_keys=True,separators=(',',':'))+'\n').encode('ascii')
        (HERE/'references.json').write_bytes(data); summary['references_sha']=sha(data)
        (HERE/'receipt.json').write_bytes((json.dumps(summary,indent=2,sort_keys=True)+'\n').encode('ascii'))
    print(json.dumps(summary,indent=2,sort_keys=True))


if __name__=='__main__':
    try: main()
    except (OSError,KeyError,ValueError) as exc:
        print(f'REFUSED: {exc}',file=sys.stderr); sys.exit(2)
