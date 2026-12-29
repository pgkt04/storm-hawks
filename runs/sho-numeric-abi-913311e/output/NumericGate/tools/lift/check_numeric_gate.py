"""Negative role screen and exact generated delta for W29. Site evidence is not a grant to any caller."""
import argparse
from array import array
from bisect import bisect_right
from collections import Counter, defaultdict, deque
import csv
import gzip
import io
import json
from pathlib import Path
import re
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from numeric_gate_records import (APP, FAMILIES, FH, IMAGE, INDEX, LISTING, OWNER, POLICY, SH, SITES, WIDTHS, Row,
    approval, digest, exact_band, exact_functions, exact_services, exact_sites, function_counts, lines, need, object_json, pinned, service_map, successor_site)
from numeric_gate_image import BASE, HI, LO, Image
import numeric_gate_successor

W25='runs/sho-allocation-sites-913311e'; W22='runs/sho-script-owners-913311e/export'; NAME='sho.text.jsonl.gz'
LIMIT_END={0x598b77:0x598b81,0x598b81:0x598b99,0x59ebba:0x59ebc4,0x82058a:0x82059c,
           0x824b75:0x824b87,0x898cb1:0x898cba,0x898cba:0x898cd1}
LIMIT_START={0x598b77:0x598b43,0x598b81:0x598b7d,0x59ebba:0x59ebb3,0x82058a:0x82057a,0x824b75:0x824b63,0x898cb1:0x898cb0,0x898cba:0x898cb7}
ROUND_END={0x4312f0:0x431303,0x4ad0de:0x4ad0f2,0x4d278b:0x4d27a6,0x508d5c:0x508d70,0x6c7a2f:0x6c7a43}
CEILINGS=((LIMIT_END,'e6054209f9a086ac7c5c305fa56916634f847cc9b0886e55d76be2b12d7d337f'),(ROUND_END,'2919cc941f6639f52f6bc1937f22fcf00871cf7cf83f0ac3c0aaecbfdf2b0e55'))
PRE='61868be70a77f7687bb118b5df7cd9331bb1f3599da33fb35725bda13667812b'
CTOR='edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
HELD='e2428326068808677e22e89569b4d76d4142ed02a02e330cf68d8df8186d5115'
BANDS='5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
REGISTERS='f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
HEXRET=re.compile(rb'\["(?:ram|const)",([4-9][0-9]{6}),[0-9]+\]')


def table(raw):return csv.DictReader(io.StringIO(raw.decode('ascii'),newline=''),delimiter='\t',quoting=csv.QUOTE_NONE)
def num(s):return int(s,16) if s else 0


class Layout:
    def __init__(self,raw,source):
        self.entries=set();self.thunks=set();self.ranges=[];self.named_eh=set();self.blocks=set();self.frames={};self.edges={}
        for r in table(raw):
            owner=num(r['entry_va']);self.entries.add(owner)
            if r['thunk']=='1':self.thunks.add(owner)
            if r['name'].startswith(('Catch@','Catch_All@','Unwind@')):self.named_eh.add(owner)
            for span in r['inclusive_ranges'].split(';'):
                l,h=map(num,span.split('-'));self.ranges.append((l,h+1,owner))
        self.ranges.sort();self.starts=[a for a,_,_ in self.ranges]
        need(len(self.entries)==34243 and len(self.thunks)==158 and all(a[1]<=b[0] for a,b in zip(self.ranges,self.ranges[1:])),'W22 owner identity')
        for line in source.splitlines():
            if not line.startswith(b'{0x'):continue
            f=line[1:-2].split(b',');pc,t,resume=map(num,f[:3]);need(len(f) in (3,4,7),'unknown program table field')
            if len(f)==4:self.blocks.add(pc);continue
            need(pc not in self.edges,'duplicate call edge');self.edges[pc]=(t,resume)
            if len(f)==7:self.frames[pc]=(f[3].split(b'::')[1].decode(),int(f[4]),num(f[5]),num(f[6]))
        need((len(self.blocks),len(self.edges),len(self.frames))==(45790,61385,16),'dispatch/edge/frame geometry')
        for pc,(action,extent,ret,pair) in self.frames.items():
            other,n,_,back=self.frames[pair];need(back==pc and n==extent and {action,other}=={'open','close'} and self.owner(pc)==self.owner(pair) and self.owner(ret)==self.edges[pc][0],'typed frame pair')
    def owner(self,addr):
        i=bisect_right(self.starts,addr)-1
        return self.ranges[i][2] if i>=0 and addr<self.ranges[i][1] else 0


class Watch:
    def __init__(self,physical):
        self.physical=physical;self.rows={};self.spans={};self.at=defaultdict(list)
        self.holds=defaultdict(set);self.evidence=defaultdict(list);self.notes=defaultdict(set);self.prefix={};self.enter={};self.first_branches=defaultdict(set)
    def hold(self,pc,why,detail=None):
        self.holds[pc].add(why)
        if detail is not None:self.evidence[pc].append((why,detail))
    def span(self,pc,start,end):
        self.spans[pc]=(start,end)
        for addr in range(start,end):self.at[addr].append(pc)
    def arrival(self,src,dst,kind,own=False,inside=False):
        for pc in self.at.get(dst,()):
            if own and pc==src and dst==self.rows[pc].resume: continue
            if own and (src,dst) in self.enter.get(pc,()):continue # same-owner literal predecessor of the FIRST evidence instruction
            if pc in self.prefix:
                begin,end=self.prefix[pc]
                # The ordinary original entry isn't an interior entry. Any actual exposure from an
                # unapproved root is separately vetoed by the graph profiles. Do not ignore a jump
                # into the private frame even when the source is part of the approach sequence.
                if dst==begin and begin==self.rows[pc].owner:continue
                if kind in ('listed-relative','ledger-target','typed-BRANCH-ram','typed-CBRANCH-ram'):
                    if begin<=src<end and begin<=dst<end:continue
                    if (src,dst) in self.first_branches[pc]:
                        self.notes[pc].add(f'same-owner declared branch to first proof instruction {src:#x}->{dst:#x}');continue
            if inside:
                self.notes[pc].add('nondispatchable overlapping opcode byte');continue
            self.hold(pc,'arrival:'+kind,f'{src:#x}->{dst:#x}')


def envelopes(w,near,im,layout):
    # Infer (never take on faith) an inclusive SUB/write/call/cleanup span, regardless of operand meaning.
    # Only local proof authors can attest to argument/consumer semantics. They may select a subset.
    previous={a+t[0]:a for a,t in near.items()};native=b'native'
    for pc,fam in sorted(w.physical.items()):
        r=w.rows.get(pc)
        if not r:
            w.hold(pc,'not an owned stopped listing start');continue
        def bytes_at(a):return im.at(a,near[a][0])
        l,e=pc,r.resume
        if pc in LIMIT_END:e=LIMIT_END[pc]
        else:
            a=previous.get(pc); producer=False
            while a is not None and near[a][1]==r.owner and near[a][3]==native:
                if bytes_at(a)==b'\xdd\x1c\x24':producer=True
                if bytes_at(a)==b'\x83\xec\x08':break
                a=previous.get(a)
            if a is None or near[a][1]!=r.owner or near[a][3]!=native or bytes_at(a)!=b'\x83\xec\x08' or not producer:
                w.hold(pc,'no isolated SUB ESP,8 / FSTP [ESP] span')
            else:l=a
            a=r.resume
            while a in near and near[a][1]==r.owner and near[a][3]==native:
                if bytes_at(a)==b'\x83\xc4\x08':break
                a+=near[a][0]
            if a not in near or near[a][1]!=r.owner or near[a][3]!=native or bytes_at(a)!=b'\x83\xc4\x08':w.hold(pc,'no isolated ADD ESP,8 cleanup')
            else:e=a+near[a][0]
        if e==r.resume and e in near:e+=near[e][0]
        e=max(e,ROUND_END.get(pc,0));begin=LIMIT_START.get(pc,r.owner if pc in ROUND_END else l)
        if begin<l:
            w.prefix[pc]=(begin,l)
            for address in range(begin,l):w.at[address].append(pc)
            a=begin
            while a<l:
                if a not in near or near[a][1]!=r.owner or layout.owner(a)!=r.owner or near[a][3] not in (b'native',b'branch',b'ret'):
                    w.hold(pc,'unproven prefix owner/control');break
                a+=near[a][0]
            if a!=l:w.hold(pc,'prefix not fully tiled')
            pred=previous.get(begin)
            if pred in near and near[pred][1]==r.owner and near[pred][2]==b'CALL':w.enter[pc]={(pred,begin)}
        w.span(pc,l,e);a=l
        while a<e:
            if a not in near or near[a][1]!=r.owner or layout.owner(a)!=r.owner or layout.owner(a+near[a][0]-1)!=r.owner:
                w.hold(pc,'gap or owner drift in evidence span');break
            if a not in (pc,) and near[a][3]!=native and not (a+near[a][0]==e and near[a][3] in (b'branch',b'ret')):w.hold(pc,'non-native intermediate in evidence span',hex(a))
            a+=near[a][0]
        if a!=e or r.owner in layout.thunks:w.hold(pc,'span not tiled by non-thunk owner')
        if r.resume not in near or near[r.resume][1]!=r.owner:w.hold(pc,'missing same-owner continuation')


class Graph:
    """Conservative structural adjacency: both branch arms, ordinary calls with matched may-RET only.
    Never return from a stopped call, enter an import/initializer or bridge owner seams or gaps.
    """
    def __init__(self,lo=LO,hi=HI):
        self.lo=lo;self.next=bytearray(hi-lo);self.direct={};self.calls=set();self.rets=set()
    def returning(self,overlay):
        # Collapse linear runs, then solve finite may-return equations to their LEAST fixed point.
        # Index 0 is terminal/not-returning; 1 is a structural RET. Recursion alone cannot seed RET.
        lo=self.lo;idx=array('i',[0])*len(self.next);events=sorted(self.direct);ids={a:i for i,a in enumerate(events,2)}
        for a,i in ids.items():idx[a-lo]=i
        for a in self.rets:idx[a-lo]=1
        for i in range(len(idx)-1,-1,-1):
            if idx[i]:continue
            n=overlay.get(lo+i,self.next[i]);idx[i]=idx[i+n] if n and i+n<len(idx) else 0
        def at(a):return idx[a-lo] if lo<=a<lo+len(idx) else 0
        size=len(events)+2;out=bytearray(size);out[1]=1;deps=defaultdict(list);left=array('i',[0])*size;right=array('i',[0])*size;both=bytearray(size)
        for a,i in ids.items():
            x=left[i]=at(self.direct[a]);n=self.next[a-lo];y=right[i]=at(a+n) if n else 0;both[i]=a in self.calls
            if x:deps[x].append(i)
            if y and y!=x:deps[y].append(i)
        q=deque([1]);
        while q:
            for i in deps.get(q.popleft(),()):
                if not out[i] and (not both[i] or out[left[i]] and out[right[i]]):out[i]=1;q.append(i)
        return lambda a:bool(out[at(a)])
    def paths(self,seeds,overlay,returns):
        prev=dict.fromkeys(sorted(seeds));q=deque(prev)
        while q:
            a=q.popleft();i=a-self.lo
            if not 0<=i<len(self.next):continue
            n=overlay.get(a,self.next[i]);d=self.direct.get(a)
            if a in self.calls and not returns(d):n=0
            if n and a+n not in prev:prev[a+n]=a;q.append(a+n)
            if d and d not in prev:prev[d]=a;q.append(d)
        return prev


def scan(sites,old,layout,im,w,services,denied):
    graph=Graph();geom=bytearray(HI-LO);near={};area=set();roles=defaultdict(set);roots=set();edges={}; grants=set();stops=Counter();changed={}
    for pc in w.physical:area.update(range(pc-512,pc+513))
    previous=None;pending=0;prior_end=prior_own=0;target_cols=[];call_resumes=[];seen_policy=set();nreg=0
    prior=lines(old,SH) if old is not sites else None;nrows=0
    for line in lines(sites,SH):
        if prior:
            before=prior.readline();need(before,'extra successor site')
            if before!=line:successor_site(before,line);changed[num(before.partition(b'\t')[0])]=(before,line)
        p,n,_,o,m,k,t,reason=line[:-1].split(b'\t');pc=num(p);n=int(n);owner=num(o);t=num(t);end=pc+n;off=pc-LO
        need(0<=off<len(geom) and prior_end<=pc and end<=HI and 0<n<=15,'site tiling')
        nrows+=1;geom[off]=1;geom[off+1:off+n]=b'\2'*(n-1)
        if previous is not None and (prior_end!=pc or prior_own!=owner):graph.next[previous-LO]=0;pending=0
        if pc in area:near[pc]=(n,owner,m,k)
        if pc in w.physical:
            r=Row(pc,owner,w.physical[pc]);expected=r.site() if owner else r.site().replace(b'\t0x0\tCALL',b'\t\tCALL')
            need(line==expected,f'numeric raw/ledger tuple changed: {pc:#x}')
            if owner:w.rows[pc]=r
            else:w.hold(pc,'listed orphan: no function owner')
        if t:target_cols.append((pc,t));
        if m==b'CALL':call_resumes.append((pc,end))
        if owner and k in (b'call',b'branch'):
            need(t and layout.owner(t),f'unowned admitted transfer at {pc:#x}');graph.direct[pc]=t
        if owner and k not in (b'stop',b'ret',b'initializer') and m!=b'JMP':graph.next[off]=n
        if k in (b'call',b'initializer'):edges[pc]=(t,end)
        if k==b'call':graph.calls.add(pc)
        if k==b'ret' and owner:graph.rets.add(pc)
        if k==b'service':grants.add(pc)
        if k in (b'bind',b'invoke',b'initializer',b'data'):roles[k.decode()].add(pc)
        if k==b'stop':stops[owner]+=1
        if not owner and t:roles['orphan-target'].add(t)
        if pc in denied:
            need(k==b'stop' and reason==b'offline:'+denied[pc].encode(),'policy stop changed');seen_policy.add(pc)
            if t:roles['denied-target'].add(t)
        if t==0x694c8c:
            need(k==b'call' and m==b'CALL' and pending,'unexpected registration form');roots.add(im.words(pending+1,1)[0]);nreg+=1
        if m==b'PUSH':pending=pc if n==5 and im.at(pc,1)==b'\x68' else 0
        elif m not in (b'MOV',b'MOVSS'):pending=0
        prior_end=end;prior_own=owner;previous=pc
    need(not prior or not prior.readline(),'missing successor site');need(nrows==1422697 and edges==layout.edges and services.keys()==grants and len(roots)==1080 and nreg==1084 and seen_policy==denied.keys(),'site / edge / registry / service / policy census')
    need(len(w.rows)==126 and set(w.physical)-w.rows.keys()=={0x4637e8,0x463833,0x5824f3,0x582511,0x60fac3,0x61f9c0,0x733959},'numeric inventory')
    provider=b'0x69521e\t6\t1\t0x69521e\tJMP\tstop\t\tindirect-or-local-branch\n'
    need(b'\n'+provider in sites,'floor provider no longer held')
    roles['exit-callback']=roots;envelopes(w,near,im,layout)
    for a,t in target_cols:
        for pc in w.at.get(t,()):
            if pc in w.prefix and t==w.prefix[pc][0] and graph.direct.get(a)==t and a not in graph.calls and layout.owner(a)==w.rows[pc].owner:
                w.first_branches[pc].add((a,t))
        w.arrival(a,t,'ledger-target')
    for a,t in call_resumes:w.arrival(a,t,'ledger-resume',own=True)
    for a in layout.blocks:w.arrival(a,a,'dispatch-partition')
    for a in layout.entries:w.arrival(a,a,'owner-entry')
    return graph,geom,roles,stops,changed


def local_fip(src,form,op,dst,args):
    return form.startswith('F') and op=='COPY' and dst==['register',0x10ac,4] and args==[['const',src,4]]


def typed(export,w):
    base=export/'indexed';raw=pinned(base/NAME,LISTING);widths=pinned(base/(NAME+'.widths'),WIDTHS);bands=table(pinned(base/(NAME+'.tsv'),BANDS));found=set();records=0;total=0;fips=0;esp=['register',16,4]
    need(b'0x10ac\t4\tFPUInstructionPointer' in pinned(base/(NAME+'.registers.tsv'),REGISTERS).splitlines(),'FIP register table identity')
    for b in bands:
        p=int(b['file_offset']);n=int(b['compressed_bytes']);data=gzip.decompress(raw[p:p+n]);records+=data.count(b'\n');cursor=0;selector=int(b['widths_offset']);end=-1
        for m in HEXRET.finditer(data):
            if m.start()<end or int(m[1]) not in w.at:continue
            start=data.rfind(b'\n',0,m.start())+1;end=data.index(b'\n',m.end());src,size,form,nodes=json.loads(data[start:end]);selector+=data.count(b'["space",',cursor,start);cursor=start
            r=w.rows.get(src);exact=False
            if r:
                target,slot,_,n,k=r.spec
                common=[['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['space','ram',0],esp,['const',r.resume,4]]]]
                if target:expected=[*common,['CALL',None,[['ram',target,4]]]]
                else:
                    temp=['unique',388864,4];expected=[['COPY',temp,[['ram',slot,4]]],*common,['CALLIND',None,[temp]]]
                exact=(form=='CALL' and n==size and k==len(nodes) and nodes==expected and widths[selector:selector+1]==b'\x08')
                if exact:found.add(src)
            # Sole noncandidate exception: literal push of its own exact return address into
            # the first proof instruction from its immediately preceding listed same-owner call.
            return_store=['STORE',None,[['space','ram',0],esp,['const',src+size,4]]]
            edge_store=(form=='CALL' and size in (5,6) and widths[selector:selector+1]==b'\x08' and
                        any((src,src+size) in w.enter.get(pc,()) for pc in w.at.get(src+size,())) and len(nodes)==size-2 and
                        nodes[-3:-1]==[['INT_SUB',esp,[esp,['const',4,4]]],return_store] and nodes[-1][0] in ('CALL','CALLIND'))
            for j,(op,dst,args) in enumerate(nodes):
                # This exact self-PC annotation cannot be an alternate entry. It says nothing about
                # whether this instruction executes or which FIP a real CRT would return.
                if local_fip(src,form,op,dst,args):fips+=1;continue
                for i,v in enumerate([dst,*args]):
                    if not v or v[0] not in ('ram','const') or v[1] not in w.at:continue
                    own=(exact or edge_store) and j==len(nodes)-2 and i==3
                    w.arrival(src,v[1],'typed-'+op+'-'+v[0],own=own);total+=1
        need(data.count(b'["space",')==int(b['widths_bytes']),'selector span changed')
    for pc in w.rows.keys()-found:w.hold(pc,'missing exact typed call and stored resume')
    need(records==1422697,'typed listing census');return {'records':records,'matching_call_frames':len(found),'window_operands':total,'local_FIP_annotations':fips}


def exposure(groups,graph,w,layout,selected):
    out={};overlay={pc:w.rows[pc].spec[3] for pc in selected if pc in w.rows}
    profiles=[('baseline',{},graph.returning({})),('broad-baseline',{},lambda _:True)]
    if overlay:profiles.extend((('combined',overlay,graph.returning(overlay)),('broad-combined',overlay,lambda _:True)))
    for name,roots in sorted(groups.items()):
        owners={layout.owner(x) for x in roots}-{0}; info={'roots':len(roots),'owners':len(owners)}
        for pc,r in w.rows.items():
            if r.owner in owners and name not in ('address-taken-entry','orphan-target'):
                w.hold(pc,'owner:'+name,hex(r.owner))
        for key,project,returns in profiles:
            paths=graph.paths(roots,project,returns);hits={}
            for pc in sorted(w.rows.keys() & paths.keys()):
                a=pc;p=[pc]
                while paths[a] is not None:a=paths[a];p.append(a)
                why='route:'+name+':'+key
                # Include the precise chain in the receipt; these are structural labels, not execution.
                w.hold(pc,why,{'seed':hex(a),'edge_count':len(p)-1,'trace':[hex(x) for x in reversed(p)]});hits[hex(pc)]=hex(a)
            info[key]={'nodes':len(paths),'hits':hits,'new_structural_returns':[hex(a) for a in sorted(roots) if key=='combined' and returns(a) and not profiles[0][2](a)]}
        out[name]=info
    return out


def catalog(path,pin=None):
    data=pinned(path/'generated.json',pin) if pin else (path/'generated.json').read_bytes();cat=object_json(data)
    need(set(cat)=={'space','inputs','files'},'catalog schema')
    ins=cat['inputs'];need((ins['client'],ins['functions'],ins['listing'],ins['policy'])==(IMAGE,OWNER,LISTING,POLICY),'catalog controls drift')
    need(ins['compiler'].get(W22+'/indexed/'+NAME+'.widths')==WIDTHS,'catalog selector pin changed')
    return cat,digest(data)


def program_tables(source):
    start=b'#include "service.hpp"\nnamespace whole {\nstd::span<const StorageRule> storage_rules() noexcept {\n    static constexpr StorageRule rules[] = {\n'
    marker=b'    };\n    return rules;\n}\n';need(source.startswith(start) and source.count(marker)==1,'missing canonical storage-rule table')
    body,tail=source[len(start):].split(marker);rules={};last=0
    for line in body.splitlines(keepends=True):
        match=re.fullmatch(rb'        \{(0x[0-9a-f]+)u,(0x[0-9a-f]+)u,Service::(allocate_new|allocate_array|release_new|release_array)\},\n',line)
        need(match,'nonliteral successor storage rule');pc,n=map(num,match.groups()[:2]);k=match[3].decode()
        need(pc>last and (n>0 if k.startswith('allocate_') else n==0),'unsorted/malformed storage rule');rules[pc]=(n,k);last=pc
    return rules,tail


def successor_program(before,after,services):
    # Later release rules may extend only the literal inventory. They cannot insert source,
    # replace an older size/role, or change a single declaration, block or frame edge.
    prior,tail=program_tables(before);new,after_tail=program_tables(after)
    need(tail==after_tail and all(new.get(k)==v for k,v in prior.items()),'successor replaced storage/control circuitry')
    for pc in new.keys()-prior.keys():
        need(pc in services and new[pc][1].encode()==services[pc].split(b'\t')[1], 'successor rule not bound at its exact site')
    return prior,new


def select(rows,w):
    for pc,r in rows.items():
        need(w.rows.get(pc)==r,f'noncanonical or outside scoped population: {pc:#x}')
        need(not w.holds[pc],f'held {pc:#x}: '+', '.join(sorted(w.holds[pc])))


def paired(rows,inputs):
    # Positive argument/volatile/first-use proofs are supplied by their respective independent authors.
    need(not rows or inputs,'nonempty selection requires independently reviewed paired proposal files')
    seen=set();ceiling={};hashes={}
    for pa,sa,pb,sb in inputs:
        left,right=Path(pa),Path(pb); names=frozenset((left.parent.name,right.parent.name))
        allowed={frozenset(('NumericLimits','LimitWitness')):('limits_max','limits_epsilon'),frozenset(('FloorFrames','FloorProof')):('ceil_value','floor_value')}
        need(names in allowed and names not in seen and not left.samefile(right),'invalid or repeated proof-pair identity');seen.add(names)
        aa=approval(pinned(left,sa));bb=approval(pinned(right,sb));need(all(r.family in allowed[names] for r in (*aa.values(),*bb.values())),'pair crossed service domains')
        ceiling.update((pc,r) for pc,r in aa.items() if bb.get(pc)==r);hashes.update({left.parent.name:sa,right.parent.name:sb})
    need(all(ceiling.get(pc)==r for pc,r in rows.items()),'selected tuple missing from an independent proof');return hashes


def post(old_dir,cat,post_dir,rows,sites,sv,functions):
    after,sha=catalog(post_dir);names=set(cat['files']);need(names==set(after['files']) and after['space']==cat['space'],'generated catalog membership or namespace drift')
    physical={p.relative_to(post_dir).as_posix() for p in post_dir.rglob('*') if p.is_file()};need(physical==names|{'generated.json'},'missing or undeclared generated file')
    def get(k):return pinned(post_dir/k,after['files'][k])
    exact_sites(sites,get('sites.tsv'),rows);exact_services(sv,get('services.tsv'),rows)
    closed=exact_functions(functions,get('functions.tsv'),rows);report=object_json(pinned(old_dir/'program.json',cat['files']['program.json']))
    if rows:
        report['kinds']['service']+=len(rows);report['local_effects']+=len(rows);report['kinds']['stop']-=len(rows);report['functions_with_stops']-=closed
        for r in rows.values():
            report['stops'][r.reason]-=1
            if not report['stops'][r.reason]:del report['stops'][r.reason]
    need(object_json(get('program.json'))==report,'inexact program summary delta')
    bands=defaultdict(list)
    for r in rows.values():bands[f'bands/{r.pc & ~65535:08x}.cpp'].append(r)
    allowed={'sites.tsv','services.tsv','functions.tsv','program.json'}|bands.keys();changed=[]
    for k in sorted(names):
        if cat['files'][k]!=after['files'][k]:changed.append(k)
        if k in bands:exact_band(pinned(old_dir/k,cat['files'][k]),get(k),bands[k])
        elif k not in allowed:
            need(cat['files'][k]==after['files'][k],'unrelated generated change: '+k);pinned(post_dir/k,cat['files'][k])
    return {'catalog':sha,'changed_files':changed,'sources_and_tables':'exact relative to sealed baseline','closed_owners':closed}


def run(args):
    repo=args.repo;base=repo/W25;gen=base/'generated';exp=repo/W22
    integrity=object_json(pinned(base/'INDEX.json',INDEX))['integrity'];sealed,sha=catalog(gen,integrity['generated/generated.json'])
    old=pinned(gen/'sites.tsv',SITES);need(sealed['files']['sites.tsv']==SITES,'W25 catalog mismatch')
    need(bool(args.baseline)==bool(args.baseline_sha),'pair --baseline and --baseline-sha');need(bool(args.approved)==bool(args.approved_sha),'pair --approved and --approved-sha')
    need(not args.post or args.approved is not None,'postflight requires explicit pinned approval (empty allowed)')
    current=args.baseline or gen;cat=sealed;sites=old;old_svc=pinned(gen/'services.tsv',sealed['files']['services.tsv']);sv=old_svc
    program=pinned(gen/'program.cpp',sealed['files']['program.cpp']);oldprogram=program;site_sha=SITES
    if args.baseline:
        cat,sha=catalog(current,args.baseline_catalog_sha);site_sha=args.baseline_sha;sites=pinned(current/'sites.tsv',site_sha)
        need(cat['files']['sites.tsv']==site_sha,'explicit baseline does not match its catalog');sv=pinned(current/'services.tsv',cat['files']['services.tsv']);program=pinned(current/'program.cpp',cat['files']['program.cpp'])
        if sha!=integrity['generated/generated.json']:
            # Sites alone pin layout and all role columns, but cannot pin unrelated service identities or source bodies.
            need(args.baseline_catalog_sha,'changed successor authority/source requires --baseline-catalog-sha from independent seal')
        old_rules,new_rules=successor_program(oldprogram,program,service_map(sv))
    else:need(not args.baseline_catalog_sha,'unexpected baseline catalog pin')
    service=service_map(sv);prev=service_map(old_svc);need(all(service.get(k)==v for k,v in prev.items()),'successor replaced existing bindings')
    need(all(line.split(b'\t')[1].decode() not in FAMILIES and line.decode().split('\t')[-1].strip() not in {spec[2] for spec in FAMILIES.values()} for line in service.values()),'numeric authority preexists; not a preflight baseline')
    funcs=pinned(current/'functions.tsv',cat['files']['functions.tsv']);owners=pinned(exp/'functions.tsv',OWNER);layout=Layout(owners,program)
    if args.baseline:
        home=pinned(gen/'functions.tsv',sealed['files']['functions.tsv']);need([l.rpartition(b'\t')[0] for l in io.BytesIO(home)]==[l.rpartition(b'\t')[0] for l in io.BytesIO(funcs)],'successor changed owner name/geometry/instruction/operation counts')
    image=Image(pinned(repo/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE));imports=image.imports();watch=Watch(image.physical());rows=approval(pinned(args.approved,args.approved_sha)) if args.approved else {}
    pol=(repo/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n');need(digest(pol)==POLICY,'current policy digest mismatch')
    profile=[r for r in table(pol) if r['image']=='sho' and r['if_presented'] in ('unsupported','gated')];deny={num(r['primary_va']):r['id'] for r in profile};evidence={num(x) for r in profile for x in r['additional_evidence_vas'].split() if x!='-'}
    need(len(deny)==39 and len(evidence)==120,'current gate inventory')
    g,geom,groups,stops,changes=scan(sites,old,layout,image,watch,service,deny);function_counts(funcs,owners,stops)
    successor=numeric_gate_successor.verify(repo,gen,current,sealed,cat,changes,service,old_rules,new_rules,image,imports) if args.baseline else None
    groups.update(image.danger_roots(layout.frames));groups['named-handler']=layout.named_eh
    groups['typed-frame']={v for a,(_,_,ret,pair) in layout.frames.items() for v in (a,*layout.edges[a],ret,pair)}
    groups['policy-site']=set(deny);groups['policy-evidence']=evidence;groups['policy-owner']={layout.owner(a) for a in set(deny)|evidence}-{0}
    groups['c-callback']={0x694ec8,0x6958aa};groups['window-callback']={0x4012b0};groups['registration-helper']={0x694c8c,0x694bed};groups['crt-entry']={0x694faa}
    ctor={};slots=set()
    for r in table(pinned(base/'checks/constructors.tsv',CTOR)):
        root=num(r['root']);slot=num(r['slot_va']);need(root not in ctor and slot not in slots and image.words(slot,1)==(root,),'constructor slot mismatch');ctor[root]=slot;slots.add(slot)
    need(len(ctor)==1301,'constructor census');groups['dormant-constructor']=set(ctor)
    for pc,r in watch.rows.items():
        if r.owner in ctor:watch.notes[pc].add(f'dormant constructor PE slot {ctor[r.owner]:#x} -> {r.owner:#x}; NOT an activation edge')
    seed_rows=object_json(pinned(base/'checks/preflight.log',PRE))['exposure']['seeds'][1301:];need(len(seed_rows)==87,'W25 guard/phase census');groups['W25-guard-phase']={num(r.split('\t')[0]) for r in seed_rows}
    held=list(table(pinned(base/'verifiers/AllocationRefs/holds.tsv',HELD)));groups['W25-held-parent']={num(r['owner']) for r in held};groups['W25-held-site']={num(r['pc']) for r in held}|{0x895424,0x5df29f,0x897a23,0x68b5d2,0x694da1,0x623f00,0x50aac3,0x62216d}
    groups['guarded-parent']={0x623e00,0x68b550,0x7b2480,0x417800,0x41fe50}
    groups['address-taken-entry']=image.aliases(watch,geom,layout.entries)
    slots_used=image.slot_uses(watch.physical)
    for alias,size in ((0x7a3560,5),(0x7a3600,5),(0x5824f3,5),(0x582511,5)):
        need(not any(geom[alias-LO:alias-LO+size]) and not layout.owner(alias),'unlisted numeric alias became listed or owned')
    typed_info=typed(exp,watch);projection=rows.keys() if args.approved else (watch.rows.keys()-{pc for pc in watch.holds if watch.holds[pc]})
    routes=exposure(groups,g,watch,layout,projection)
    details={}
    for pc,family in sorted(watch.physical.items()):
        d={'family':family,'owner':hex(layout.owner(pc)),'prefix':[hex(a) for a in watch.prefix.get(pc,())],'span':[hex(a) for a in watch.spans.get(pc,())],'holds':sorted(watch.holds[pc]),'notes':sorted(watch.notes[pc])}
        if watch.evidence[pc]:d['evidence']=watch.evidence[pc]
        details[hex(pc)]=d
    receipt={'authorization':'none','execution':False,'pins':{'W25_INDEX':INDEX,'W25_sites':SITES,'sites':site_sha,'catalog':sha,'services':digest(sv),'program_cpp':digest(program),'owner_layout':OWNER,'image':IMAGE,'listing':LISTING,'widths':WIDTHS,'policy':POLICY,'selected':args.approved_sha},
             'physical':dict(Counter(watch.physical.values())),'slot_uses':slots_used,'listed_owned':len(watch.rows),'clear_negative_only':[hex(x) for x in sorted(watch.rows) if not watch.holds[x]],'baseline_changes':len(changes),'successor':successor,'typed':typed_info,'routes':routes,'per_pc':details,'selected':list(map(hex,rows))}
    try:
        ceiling={}
        for pcs,pin in CEILINGS:
            tuples={pc:watch.rows[pc] for pc in sorted(pcs)};need(digest(APP+b''.join(r.manifest() for r in tuples.values()))==pin,'historical paired ceiling drift');ceiling.update(tuples)
        select(rows,watch);need(all(ceiling.get(pc)==r for pc,r in rows.items()),'outside original paired proof domain');receipt['paired']=paired(rows,args.pair)
        if args.post:receipt['post']=post(current,cat,args.post,rows,sites,sv,funcs)
    except ValueError as problem:
        receipt['refused']=str(problem);return receipt,1
    return receipt,0


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--repo',type=Path,default=Path.cwd());p.add_argument('--baseline',type=Path);p.add_argument('--baseline-sha');p.add_argument('--baseline-catalog-sha');p.add_argument('--approved',type=Path);p.add_argument('--approved-sha');p.add_argument('--post',type=Path)
    p.add_argument('--pair',action='append',nargs=4,default=[],metavar=('PROPOSAL_A','SHA_A','PROPOSAL_B','SHA_B'));args=p.parse_args()
    try:receipt,status=run(args)
    except (ValueError,KeyError,IndexError,OSError,struct.error) as err:receipt,status={'refused':str(err),'authorization':'none'},1
    sys.stdout.buffer.write(json.dumps(receipt,sort_keys=True,separators=(',',':')).encode('ascii')+b'\n');return status


if __name__=='__main__':raise SystemExit(main())
