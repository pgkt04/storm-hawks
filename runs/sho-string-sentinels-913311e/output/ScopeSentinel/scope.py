"""Negative-only W38 structural screen. All inputs are inert. No generated or project module imports."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from array import array
from collections import Counter, defaultdict
from pathlib import Path

BASE=0x400000
END=0x8a37f7
IMG='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUN='42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LIST='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WID='dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
SW='f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
INDEX='56a1fa3836a4275a179de95297c1cb134abccd3dd10f1337778c2e5e0c9c9c70'
CAT='6c9d356ea94d056bbcd25f284c296b4ab91b3187f8d93c7441cd86be40993fec'
W36='b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca'
W37='8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f'
SCRIPTS={'PropertyRoots/anchors':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
'PropertyRoots/maps':'26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba',
'PropertyRoots/refusals':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
'ProtocolRoots/anchors':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
'ProtocolRoots/tables':'03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943',
'ProtocolRoots/refusals':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b'}
APP={0x401750:0x40176e,0x4017c0:0x4017de,0x401820:0x40183d}
CTOR=0x8974b0
POS={o+1:o for o in APP}|{CTOR:CTOR}
ALIAS=(0x8974c0,0x8974d0,0x8974f0)
SLOT=0x8a5dac
CELL=0xa67b80
BYTE=CELL+4
FAN=0xa11698
HEADER=b'pc\towner\tresume\tslot\treg\n'


def check(v,why):
    if not v: raise ValueError(why)


def sha(raw): return hashlib.sha256(raw).hexdigest()
def read(p,h):
    b=p.read_bytes()
    check(sha(b)==h,'pin '+str(p))
    return b


def rows(b): return csv.DictReader(io.StringIO(b.decode('utf-8-sig')),delimiter='\t')
def u32(b,o): return struct.unpack_from('<I',b,o)[0]
def hx(v): return [hex(x) for x in sorted(v)]
def literals(b): return {int(x[1],16) for x in re.finditer(rb'0[xX]([0-9a-fA-F]+)',b)}


def select(raw):
    table={pc:f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t0x8a434c\t0x0\n'.encode() for pc,owner in POS.items()}
    subset={p for p,line in table.items() if line in raw}
    check(raw==HEADER+b''.join(table[p] for p in sorted(subset)),'unreviewed or noncanonical selection')
    return subset


def ranges(data):
    owners={}; entries=set(); named=set(); spans=[]
    for r in rows(data):
        entry=int(r['entry_va'],16);entries.add(entry)
        if re.search('catch|unwind',r['name'],re.I):named.add(entry)
        for z in r['inclusive_ranges'].split(';'):
            a,b=[int(x,16) for x in z.split('-')]
            spans.append((a,b,entry))
            if entry in POS.values() or entry in ALIAS:
                check(a==entry and r['thunk']=='0' and r['name_source']=='DEFAULT' and r['name']==f'FUN_{entry:08x}' and int(r['body_byte_count'])==b-a+1,'owner '+hex(entry))
                owners.update(dict.fromkeys(range(a,b+1),entry))
    for a,b,o in spans:
        if (a<0x401876 and b>=0x401750) or (a<0x8978b6 and b>=CTOR):
            check(all(owners.get(i,o)==o for i in range(a,b+1)),'overlapping body')
    check(set(owners.values())==set(POS.values())|set(ALIAS),'missing owner')
    return owners,entries,named


def raw_roles(img,owned,fan):
    # Full image including unaligned and cross-boundary words; offsets before .tls equal RVAs.
    slots=set(range(SLOT,SLOT+16));cells={v+j for v in fan|{CELL} for j in range(4)}|{BYTE}
    dst=set(owned)|slots|cells
    words={}; near={};short={}
    for m in re.finditer(rb'(?=..[\x40\x89\x8a\xa1\xa6]\x00)',img,re.S):
        o=m.start(); v=u32(img,o)
        if v in dst:words[o+BASE+(0x21000 if o>=0x654000 else 0)]=v
    for m in re.compile(rb'(?=(\xe8|\xe9|\x0f[\x80-\x8f]))').finditer(img,4096,END-BASE):
        i=m.end(1); dest=i+4+BASE+struct.unpack_from('<i',img,i)[0]
        if dest in owned:near[BASE+m.start()]=dest
    for lo,hi in ((0x401750,0x401876),(CTOR,0x8978b6)):
        for m in re.compile(rb'[\x70-\x7f\xe0-\xe3\xeb]').finditer(img,lo-BASE-130,hi-BASE+129):
            v=m.end()+BASE+1+struct.unpack_from('b',img,m.end())[0]
            if v in owned:short[m.start()+BASE]=v
    expected={SLOT+4*i:o for i,o in enumerate((CTOR,*ALIAS))}
    # Non-key byte positions AFTER the first retained CALL, not callable entrances.
    expected.update({0x73f004:0x4017e8,0x8df40d:0x401800,0xa765fc:0x897790})
    expected.update({0x8974b9:CELL,0x8974c1:CELL,0x8974f1:CELL,0x8974c6:BYTE})
    expected.update({p+1:u32(img,p-BASE+1) for p in range(0x8974f5,0x8978b5,5)})
    expected.update(dict.fromkeys((0x6201f9,0x620223,0x62027a,0x6202c7),BYTE))
    expected.update(dict.fromkeys((0x620097,0x6200b5,0x620105,0x620159,0x6201f3,0x62021d,0x620274,0x6202c1),FAN))
    check(words==expected,'unreviewed raw windows '+str(list(words.items()-expected.items())[:10]))
    return near,short,words


class Reverse:
    """Return least fixed point by reverse Horn-clause saturation; no dynamic states."""
    def __init__(self):
        self.linear=bytearray(END+16);self.jumps=defaultdict(list);self.calls={};self.rets=[]

    def incoming(self,p):
        n=self.linear[p]
        if n:yield p-n
        yield from self.jumps.get(p,())

    def returning(self,roots):
        done=bytearray(END+16);queue=list(roots)
        while queue:
            pc=queue.pop()
            if done[pc]:continue
            done[pc]=1
            for src in self.incoming(pc):
                if done[src]:continue
                if src in self.calls:
                    target,resume=self.calls[src]
                    if not (done[target] and done[resume]):continue
                queue.append(src)
        return done

    def basin(self,seeds,ret):
        seen=set();todo=list(seeds)
        while todo:
            pc=todo.pop()
            if pc in seen:continue
            seen.add(pc)
            if pc==0x6958aa and (ret is None or ret[0x694ec8]):todo.append(0x694d78)
            for src in self.incoming(pc):
                if ret is not None and src in self.calls:
                    target,resume=self.calls[src]
                    if pc==resume and target!=resume and not ret[target]:continue
                todo.append(src)
        return seen


def corpus(raw,img,owned,near,short,switches,program):
    edges={};frames=set();scopes=set()
    for line in program.split(b'> edges{{\n',1)[1].split(b'}};\n',1)[0].splitlines():
        a,t,r,*extra=line[1:-2].split(b',');a,t,r=map(lambda x:int(x,16),(a,t,r));edges[a]=(t,r)
        if extra:
            frames.update((a,t,r,int(extra[-1],16),int(extra[-2],16)))
            if extra[0]==b'FrameAction::open':scopes.add(u32(img,a-BASE-4))
    check(len(edges)==61385,'call edge count')
    for o,n in Counter(owned.values()).items():
        check(program.count(f'{{{o:#x},{o+n:#x},{o:#x},&fn_{o:08x}}},'.encode())==1,'dispatch block')
    roles=defaultdict(set);roles['typed_frame']=frames
    sites={};entries=Counter();shadows={};g=Reverse();installers={};cand={};registrations={};active=None
    candidates={int(r.split(b'\t')[3] or '0',16) for r in raw.splitlines() if b'?npos@' in r}
    check(len(candidates)==49 and 0 in candidates,'candidate buckets')
    interest=(candidates-{0})|set(ALIAS)|{0x620050,0x620180}
    starts=array('I',[0])*(END+16);targets=[];pending=None;last_owner=0
    stream=io.BytesIO(raw);next(stream);prev=older=None
    for line in stream:
        pc,n,_,owner,m,k,t,why=line[:-1].split(b'\t');pc=int(pc,16);n=int(n);o=int(owner or '0',16);q=pc+n;t=int(t or '0',16);offset=pc-BASE
        starts[pc]=o
        if o and pending and pending[0]==pc and last_owner==o:g.linear[pc]=pending[1]
        if not prev or prev[0]+prev[1]!=pc or last_owner!=o:active=None
        last_owner=o;pending=None
        if b'?npos@' in why:
            check(m==b'MOV' and k==b'stop' and not t,'npos classification')
            cand[pc]=o
        if o in interest or 0x5d3931<=pc<=0x5d3940 or pc in (0x694da1,0x694bff,0x73f004,0x694d78):
            sites[pc]=(q,o,m,k,t,why)
        if o in owned or pc in owned:
            check(owned.get(pc)==owned.get(q-1)==o,'site extent')
        if q in owned and owned.get(pc)!=owned[q]:check(k==b'ret','adjacent source')
        if t in owned:
            if o==owned[t]:check(k==b'branch','nonbranch internal transfer')
            else:
                check(k==b'call' and t==owned[t] and t in APP and n==5 and img[offset]==0xe8,'foreign ingress')
                entries[t]+=1
            if n>=5:check(near.pop(pc,None)==t,'near transfer')
            else:check(short.pop(pc,None)==t,'short transfer')
        if short:
            for a in range(pc+1,q):
                if a in short:shadows[a]=(pc,short.pop(a))
        if k in (b'call',b'initializer'):
            check(edges.pop(pc)==(t,q) and (q not in owned or (pc,o,t,q)==(0x8974e5,0x8974d0,0x694c8c,0x8974ea)),'call edge or resume')
            if k==b'initializer':
                check((pc,t,q)==(0x694d78,0x695734,0x694d7d),'initializer');t=0x694ec8
            check(o,'unowned admitted call');g.calls[pc]=(t,q);g.jumps[t].append(pc)
        elif k==b'branch':
            if o:targets.append((pc,t,m==b'JMP'))
        elif k==b'switch':
            check(pc in switches,'switch source')
            for target in switches[pc]:
                check(target not in owned,'case ingress');g.jumps[target].append(pc)
        elif k==b'ret':
            if o:g.rets.append(pc)
        elif k in (b'service',b'bind',b'invoke',b'data'):roles[k.decode()].add(pc)
        elif k==b'stop':
            if why in (b'not-near-direct-call',b'indirect-or-local-branch'):roles['unresolved'].add(pc)
        else:check(k==b'native','unknown site kind')
        if o and k not in (b'ret',b'stop',b'switch') and not (k==b'branch' and m==b'JMP'):pending=(q,n)
        if t==0x694c8c:
            check(k==b'call' and active,'registration pattern');registrations[pc]=active
        if m==b'PUSH':active=(pc,u32(img,offset+1)) if n==5 and img[offset]==0x68 else None
        elif m not in (b'MOV',b'MOVSS'):active=None
        if n==6 and img[offset:offset+6]==b'\x64\xa1\0\0\0\0' and prev==(pc-5,5) and img[offset-5]==0x68:
            target=u32(img,offset-4)
            if 0x401000<=target<END:
                installers[pc-5]=o;roles['handler'].add(target)
                if older==(pc-10,5) and img[offset-12:offset-9]==b'\x6a\xfe\x68':scopes.add(u32(img,offset-9))
        older,prev=prev,(pc,n)
    for a,t,jmp in targets:
        if starts[t] and (starts[t]==starts[a] or (jmp and starts[t]==t)):g.jumps[t].append(a)
    check(all(starts[t]==t and starts[r]==starts[a] and g.linear[r]==r-a for a,(t,r) in g.calls.items()),'call source/target/resume')
    check(all(starts[t]==starts[p]!=0 for p,arms in switches.items() for t in arms),'switch owners')
    check(not starts[0x897790] and sites[0x89778e][0]==0x897793,'resource nonkey')
    check(not edges and not near and not short and entries=={0x401750:4,0x4017c0:11,0x401820:13},'raw or emitted arrival')
    check(sites[0x73f004][2:5]==(b'CALL',b'call',0x743020) and not {0x4017e8,0x401800}&sites.keys(),'non-label windows')
    check(len(installers)==6869 and len(scopes)==9 and len(registrations)==1084,'role census')
    roles['installer']=set(installers);roles['registration']=set(registrations)
    for src,target in registrations.values():roles['registration'].add(src);roles['exit'].add(target)
    check(len(roles['exit'])==1080,'exit roster')
    for s in scopes:
        for j in range(128):
            parent,filt,body=struct.unpack_from('<III',img,s-BASE+16+12*j)
            if not ((parent==0xfffffffe or parent<j) and (not filt or 0x401000<=filt<END) and 0x401000<=body<END):break
            roles['scope'].add(body)
            if filt:roles['scope'].add(filt)
    check(len(roles['scope'])==16,'scopes')
    pe=u32(img,60);conf=u32(img,pe+24+96+80);table,n=struct.unpack_from('<II',img,conf+64)
    check(n==6870,'SEH count')
    roles['SafeSEH']={BASE+v for v, in struct.iter_unpack('<I',img[table-BASE:table-BASE+n*4])}
    installer_owners=set(installers.values())-{0}
    check(len(cand)==84 and len(installer_owners)==6866 and (candidates-installer_owners)==set(POS.values())|{0},'unexpected installer overlap')
    check(sites[0x694da1][3:]==(b'stop',0x69572e,b'offline:crt.constructor_dispatch') and sites[0x694bff][-1]==b'import-value:MSVCR80.dll!_decode_pointer','dispatch/decode gates')
    return g,roles,cand,sites,installer_owners,shadows


def typed(listing,widths,sites,owned,fan):
    # Numeric prefilter is exact for this pinned decimal format. Check all RAM/constant operands,
    # including non-flow operands at unowned and denied sites. No value is evaluated.
    tracked=set(owned)|set(range(SLOT,SLOT+16))|set(range(CELL,BYTE+1))|{v+i for v in fan for i in range(4)}
    prefilter=re.compile(b'"(?:const|ram)",(?:'+b'|'.join(sorted({str(v).encode()[:-3] for v in tracked}))+b')')
    found=defaultdict(list); ops={};cursor=0
    for line in gzip.GzipFile(fileobj=io.BytesIO(listing)):
        pc=int(line[1:line.index(b',')]);start=cursor;cursor+=line.count(b'["LOAD",')+line.count(b'["STORE",')
        if pc not in sites and not prefilter.search(line):continue
        _,n,m,body=json.loads(line)
        if pc in sites:
            q,o,name,*_=sites[pc];check((pc+n,m.encode())==(q,name),'listing join');ops[pc]=(body,widths[start:cursor])
        for k,d,args in body:
            for node in [d,*args]:
                if not node or node[0] not in ('const','ram') or node[1] not in tracked:continue
                space,v,w=node
                if v in owned:
                    branch=pc in sites and sites[pc][3:5]==(b'branch',v) and owned.get(pc)==owned[v] and k=='CBRANCH'
                    resume=k=='STORE' and space=='const' and m=='CALL' and pc+n==v and owned.get(pc)==owned[v]
                    check(w==4 and (branch or resume or (v in APP and k=='CALL')),'unexpected typed ingress '+hex(pc))
                found[v].append((pc,k,space,w))
    check(cursor==len(widths) and ops.keys()==sites.keys(),'selector alignment')
    check(Counter(k for t in owned for _,k,_,_ in found[t])=={'CALL':28,'CBRANCH':3,'STORE':12},'typed direct arrivals')
    check([v for v in range(SLOT,SLOT+16) if found[v]]==[],'typed slot reference')
    check(found[CELL]==[(0x8974b7,'COPY','ram',4),(0x8974c0,'COPY','ram',1),(0x8974f0,'COPY','ram',4)],'typed alias')
    check(found[BYTE]==[(p,'COPY','ram',1) for p in (0x6201f7,0x620221,0x620278,0x6202c5,0x8974c5)],'byte readers')
    check(not any(found[CELL+i] for i in (1,2,3)),'interior alias')
    check(found[FAN][:-1]==[(p,'INT_ADD','const',4) for p in (0x620094,0x6200b2,0x620102,0x620156,0x6201f0,0x62021a,0x620271,0x6202be)],'alias consumers')
    check(sum(len(found[v+i]) for v in fan for i in range(4))==200,'extra alias reference')
    return ops


def local_cut(sites,start,reg=None,ops=None):
    # Structural def/use screen stops at the first non-native effect on every branch.
    todo=[(start,reg is not None)]; seen=set();term=set();uses=set();loads=set();kills=set();owner=sites[start][1]
    while todo:
        pc,live=todo.pop()
        if (pc,live) in seen:continue
        seen.add((pc,live))
        if pc not in sites or sites[pc][1]!=owner:term.add((pc,'foreign'));continue
        q,o,m,k,t,why=sites[pc]
        if k not in (b'native',b'branch'):
            term.add((pc,k.decode()));continue
        if live:
            body,width=ops[pc]
            for code,d,args in body:
                for node in args:
                    s,v,w=node
                    if s=='register' and v<reg+4 and reg<v+w:
                        if code=='LOAD' and args==[['space','ram',0],['register',reg,4]] and width==b'\x04' and d[-1]==4:loads.add(pc)
                        else:uses.add((pc,code))
                if d and d[0]=='register' and d[1]<reg+4 and reg<d[1]+d[2]:
                    if d[1:]==[reg,4]:kills.add(pc);live=False;break
                    uses.add((pc,'partial-write'))
        if k==b'branch':todo.append((t,live))
        if m!=b'JMP':todo.append((q,live))
    return {'terminals':[f'{p:#x}:{k}' for p,k in sorted(term)],'loads':hx(loads),'ptr_other':[f'{p:#x}:{k}' for p,k in sorted(uses)],'full_defs':hx(kills),'nodes':len(seen)}


def consumers(img,ops,sites,cand,installers,fan):
    findings={};count=Counter()
    for p,o in cand.items():
        q=sites[p][0];body,w=ops[p];reg=body[0][1][1];slot=u32(img,q-BASE-4)
        check(slot in (0x8a434c,0x8a4258) and body==[['COPY',['register',reg,4],[['ram',slot,4]]]] and not w,'producer shape')
        cut=local_cut(sites,q,reg,ops);tag='unowned' if not o else 'installer' if o in installers else 'behind-denied-call' if p not in POS else 'probe'
        if tag=='behind-denied-call':check(p==APP[o]+6,'prior gate')
        count[tag]+=1; findings[hex(p)]=dict(role=tag,owner=hex(o),slot=hex(slot),**cut)
        if p not in POS:continue
        check(img[p-BASE:q-BASE+2]==bytes.fromhex('a14c438a008b08') and reg==0 and slot==0x8a434c and o==POS[p],'unexpected form')
        check(ops[q]==([['LOAD',['unique',94720,4],[['space','ram',0],['register',0,4]]],['COPY',['register',4,4],[['unique',94720,4]]]],b'\x04'),'consumer')
        check(cut['loads']==[hex(q)] and not cut['ptr_other'] and not cut['full_defs'],'pointer alias')
        if o in APP:
            end=APP[o];use=end-16
            check(sites[o][:4]==(p,o,b'PUSH',b'native') and sites[end][3]==b'stop' and sites[end][-1]==b'import:MSVCP80.dll!?find_last_of@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDI@Z','first app terminal')
            check(cut['terminals']==[f'{end:#x}:stop'] and img[end-BASE:end-BASE+6]==bytes.fromhex('ff1548438a00'),'app barrier')
            for a in sorted(x for x in sites if q<x<use):
                check(all(not d or d[0]!='register' or d[1]>=8 or d[1]+d[2]<=4 for _,d,_ in ops[a][0]),'value overwritten')
            push,width=ops[use]
            check(width==b'\x08' and push[0][0]=='COPY' and push[0][2]==[['register',4,4]] and push[-1]==['STORE',None,[['space','ram',0],['register',16,4],push[0][1]]],'app value receipt')
        else:check(cut['terminals']==['0x8974bd:ret'],'dormant cut')
    check(count=={'unowned':1,'installer':76,'behind-denied-call':3,'probe':4},'negative split')
    for pc,a,b,n in ((0x8974b7,CELL,4,4),(0x8974c5,BYTE,0,1)):
        check(ops[pc]==([['COPY',['ram',a,n],[['register',b,n]]]],b''),'global copy')
    check(ops[0x8974c0]==([['COPY',['register',0,1],[['ram',CELL,1]]]],b'') and ops[0x8974f0]==([['COPY',['register',0,4],[['ram',CELL,4]]]],b''),'downstream value')
    for p in range(0x8974f5,0x8978b5,5):
        cell=u32(img,p+1-BASE)
        check(img[p-BASE]==0xa3 and cell in fan and ops[p]==([['COPY',['ram',cell,4],[['register',0,4]]]],b''),'fan store')
    alias={hex(p):local_cut(sites,p)['terminals'] for p in (*ALIAS,0x620050,0x620180,0x620094,0x6200b2,0x620102,0x620156,0x6201f7,0x620221,0x620278,0x6202c5)}
    check([alias[hex(p)] for p in ALIAS]==[['0x8974ca:ret'],['0x8974da:stop'],['0x8978b5:ret']],'neighboring dormant cut')
    return findings,alias


def context(root,base,idx,cat,export,img,roles,fan,start):
    # Negative evidence only. Owner-local screens and the wider incoming basin are distinct.
    roles['review']={int(x['entry'],16) for x in start['native_review']}
    roles['review'].add(0x4012b0)
    roles['entry']={int(start['entry_va'],16)}
    roles['crt']={0x694d78,0x694da1,0x694d7d,0x695734,0x69572e,0x694ec8,0x6958aa}
    check(len(roles['review'])==10 and roles['entry']=={0x694faa} and all(r['review_only'] for r in start['native_review']),'startup review')
    check(struct.unpack_from('<3I',img,0x8a68d4-BASE)==(0,0x694ec8,0x6958aa),'C schedule')
    for name,pin in SCRIPTS.items():
        roles['script'].update(literals(read(export.parent/'output'/(name+'.tsv'),pin)))
    policy=read(root/'tools/offline/checkpoints.tsv',cat['inputs']['policy'])
    roles['policy'].update(literals(policy))
    for r in rows(policy):
        if r['image']=='sho':roles['policy'].update(int(s,16) for s in (r['primary_va'],*r['additional_evidence_vas'].split()) if s!='-')
    for rel,pin in idx['source_snapshot'].items():
        if rel.startswith(('tools/lift/whole/','tools/lift/integer/')) and rel.endswith(('.py','.hpp','.cpp')) and not Path(rel).name.startswith(('check_','audit_')):
            roles['runtime'].update(literals(read(base.parent/'source'/rel,pin)))
    for rel,pin in cat['inputs']['compiler'].items():
        if rel.startswith('runs/sho-') and rel.endswith(('approved.tsv','proposed.tsv','preflight.json','grants.tsv')):
            roles['ledger'].update(literals(read(root/rel,pin)))
    check(0x694da1 in roles['policy'],'constructor dispatch checkpoint')
    roles['roots']={u32(img,i-BASE) for i in range(0x8a4a48,0x8a68d0,4)}-{0}
    check(sum(bool(u32(img,i-BASE)) for i in range(0x8a4a48,0x8a68d0,4))==1301,'C++ table')
    check(SLOT==0x8a4a48+4*1241 and struct.unpack_from('<4I',img,SLOT-BASE)==(CTOR,*ALIAS),'startup identity')
    protected={v+i for v in fan|{CELL} for i in range(4)}|{BYTE}|set(range(SLOT,SLOT+16))
    for name in ('policy','script','ledger','runtime'):
        check(not protected&roles[name],f'{name} data overlap {hx(protected&roles[name])}')


def effects(g,roles,owned,selected):
    packet={p for p,o in owned.items() if o in POS.values()}
    for name,addresses in roles.items():
        check(packet&addresses==({CTOR} if name=='roots' else set()),f'{name} role collision {hx(packet&addresses)}')
    ret=g.returning(g.rets)
    # Projections only *add* fallthroughs from stopped MOVs. A new may-return must
    # have a first derivation with a selected predecessor of an existing return.
    for p in selected:
        check(not ret[p] and not g.linear[p+5],'nonstop producer')
        g.linear[p+5]=5
    check(ret.count(1)==796242 and not ret[0x694ec8] and ret[0x6958aa],'baseline return relation')
    # Re-evaluate from original RET seeds, including all conjunctive call dependencies.
    after=g.returning(g.rets)
    check(after.count(1)-ret.count(1)==int(CTOR in selected) and (CTOR not in selected or after[CTOR]),'new return outside dormant root')
    report={'before_returns':ret.count(1),'after_returns':after.count(1)}
    for key,gate in (('matched',after),('liberal',None)):
        reach=g.basin(selected,gate)
        hit={name:hx(reach&values) for name,values in roles.items() if reach&values}
        for name in ('review','entry','crt','script','policy','exit','registration','handler','scope','SafeSEH','named','typed_frame','unresolved','bind','invoke','data'):
            check(name not in hit,f'{key} {name} origin '+str(hit.get(name)))
        check(roles['roots']&reach==({CTOR}&selected),'startup origin')
        report[key]={'nodes':len(reach),'sha256':sha(b''.join(struct.pack('<I',p) for p in sorted(reach))),'source_intersections':hit,
                     'individual':{hex(p):len(g.basin([p],gate)) for p in sorted(selected)}}
    return report,after


def main(a):
    root=a.root;base=a.baseline;export=root/'runs/sho-script-owners-913311e/export';ver=a.baseline_sha
    seals={W36:(INDEX,CAT),W37:('1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f','ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899')}
    check(ver in seals and (a.baseline_index_sha or seals[ver][0],a.baseline_catalog_sha)==seals[ver],'baseline signature')
    selected=select(read(a.approved,a.approved_sha))
    idx=json.loads(read(base.parent/'INDEX.json',seals[ver][0]));cat=json.loads(read(base/'generated.json',a.baseline_catalog_sha))
    check(idx['integrity']['generated/generated.json']==a.baseline_catalog_sha and idx['input_sha256']==IMG and cat['files']['sites.tsv']==ver,'index bindings')
    ctor=json.loads(read(base.parent/'checks/constructors.json',idx['integrity']['checks/constructors.json']))
    start=json.loads(read(base.parent/'checks/startup.json',idx['integrity']['checks/startup.json']))
    check(ctor['authorized'] is False and ctor['sites_sha256']==ver and ctor['roots']==1301 and ctor['first_blocked_slot']['site']=='0x694bff' and ctor['classes']['closed']==311,'dormancy')
    raw=read(base/'sites.tsv',ver);proj=raw
    for pc in sorted(selected):
        start_row=raw.index(f'\n{pc:#x}\t'.encode())+1;end=raw.index(b'\n',start_row)
        row=raw[start_row:end]
        check(row.split(b'\t')[5]==b'stop','predecessor denial')
        proj=proj.replace(row,b'\t'.join(row.split(b'\t')[:5])+b'\tdata\t\t',1)
    projected=sha(proj);del proj
    switches={}
    for r in rows(read(base/'switches.tsv',SW)):
        pc=int(r['pc'],16);switches[pc]=tuple(int(x,16) for x in r['targets'].split(','))
    check(set(switches)=={0x72a846,0x72aad2} and all(len(x)==5 for x in switches.values()),'switch table')
    if a.post:
        read(a.post/'sites.tsv',projected)
        for k in ('program.cpp','services.tsv','switches.tsv','gaps.tsv','unlisted.bin'):read(a.post/k,cat['files'][k])
    img=read(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG)
    owned,entries,named=ranges(read(export/'functions.tsv',FUN))
    fan={u32(img,p+1-BASE) for p in range(0x8974f5,0x8978b5,5)}
    check(len(fan)==192 and min(fan)==FAN and max(fan)==0xa11a94 and all(v%4==0 for v in fan),'fan')
    near,short,words=raw_roles(img,owned,fan)
    g,roles,cand,sites,installers,shadows=corpus(raw,img,owned,near,short,switches,read(base/'program.cpp',cat['files']['program.cpp']))
    roles['named']=named
    context(root,base,idx,cat,export,img,roles,fan,start)
    graph,returns=effects(g,roles,owned,selected)
    for mode in ('matched','liberal'):
        basin=g.basin(selected,returns if mode=='matched' else None)
        graph[mode]['entries']=hx(basin&entries)
    listing=export/'indexed/sho.text.jsonl.gz'
    ops=typed(read(listing,LIST),read(Path(str(listing)+'.widths'),WID),sites,owned,fan)
    findings,alias=consumers(img,ops,sites,cand,installers,fan)
    print(json.dumps({'authority':False,'approval_sha':a.approved_sha,'baseline':ver,'projected':projected,'post_checked':bool(a.post),
          'selected':hx(selected),'raw_words':len(words),'nonkey_short':{hex(k):hx(v) for k,v in shadows.items()},
          'roles':{k:len(v) for k,v in roles.items()},'cuts':graph,'alias_cuts':alias,'candidates':findings},indent=2,sort_keys=True))


if __name__=='__main__':
    parser=argparse.ArgumentParser()
    for key in ('root','baseline','approved','post'):parser.add_argument('--'+key,type=Path,required=key!='post')
    for key in ('baseline-sha','baseline-index-sha','baseline-catalog-sha','approved-sha'):parser.add_argument('--'+key,required=key!='baseline-index-sha')
    main(parser.parse_args())
