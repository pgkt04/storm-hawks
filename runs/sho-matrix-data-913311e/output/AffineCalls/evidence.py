"""W32 caller inventory: immutable byte decoding, record equality and register def-use only."""
from bisect import bisect_left
from collections import defaultdict, deque
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack
import argparse, gzip, json, re, sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from inspect_calls import Data, ROOT, BASE, PROVIDERS, digest, table

# Separately inventoried starts enclose actual reservations (SUB ESP,12 or three
# caller-popped memset arguments) and all four final argument writes.
# Deltas are relative to ESP immediately before E8, not the provider return slot.
SETUP = {
 0x46a9f3:(0x46a9dc,0), 0x47faec:(0x47fad0,0x20), 0x49f996:(0x49f92b,0x20),
 0x49facb:(0x49fa6b,0x20), 0x49fc10:(0x49fbe7,0x20), 0x4a28c5:(0x4a2888,0x80),
 0x4af60d:(0x4af5d9,0xb4), 0x4c7fdb:(0x4c7fc0,0), 0x4d05cb:(0x4d05a1,0x1d4),
 0x4f0ec1:(0x4f0e92,0), 0x4f0fdd:(0x4f0faf,0), 0x5023f7:(0x5023b8,0),
 0x502cb1:(0x502c8b,0x20), 0x50cc7a:(0x50cc15,0xe4), 0x5181a9:(0x518194,0x50),
 0x5182a2:(0x518287,0x50), 0x51a208:(0x51a1c5,None), 0x5226c1:(0x52269f,0x40),
 0x5226ee:(0x5226d7,0x80), 0x52861d:(0x528598,0x80), 0x528771:(0x52873b,0x20),
 0x528f2b:(0x528ee9,0xa0), 0x528fbe:(0x528f30,0x60), 0x5686e7:(0x5686ae,0xb0),
 0x5b42e6:(0x5b42c2,0x60), 0x6bda07:(0x6bd9d7,0x54), 0x6c3f7f:(0x6c3f37,0),
 0x6c3fa4:(0x6c3f8c,0), 0x7ce938:(0x7ce916,None), 0x7ce960:(0x7ce916,None),
 0x7cedc3:(0x7ced3f,0x30), 0x7dd065:(0x7dd043,0x50), 0x81da54:(0x81da25,0x30),
}
TRANSPOSE={0x4afa4a:0x4afa3f,0x50cda1:0x50cd99,0x510f8e:0x510f86,0x5e89e8:0x5e89e0,0x60dd8b:0x60dd83}
HEADER=b'pc\towner\tresume\ttarget\tslot\tservice\n'
DELTAS=b'pc\tout_delta\tin_delta\n'
SITES='e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380'
CATALOG='f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11'
FILES={'functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226','indexed/sho.text.jsonl.gz':'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','indexed/sho.text.jsonl.gz.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f','indexed/sho.text.jsonl.gz.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'}
ESP=['register',16,4]; RAM=['space','ram',0]; SUB=['INT_SUB',ESP,[ESP,['const',4,4]]]

def hashed(p):
    with p.open('rb') as f: return __import__('hashlib').file_digest(f,'sha256').hexdigest()

def ledger_row(d,pc):
    t=d.calls[pc];s,n=PROVIDERS[t];return f'{pc:#x}\t{d.owner(pc):#x}\t{pc+5:#x}\t{t:#x}\t{s:#x}\tmatrix_{n[10:].lower()}\n'.encode()

def window(d,pc,first,last):
    owner=d.owner(pc); end=last+d.rows[last][1]
    assert owner and d.owner(end-1)==owner and all(d.owner(v)==owner for v in range(first,end))
    nodes=d.bandmaps[owner]; rg=nodes[bisect_left(nodes,first):bisect_left(nodes,end)]
    assert rg[0]==first and rg[-1]==last and all(d.rows[v][1]+v==w for v,w in zip(rg,rg[1:]))
    return rg

def signature(d,rg):
    first,last=rg[0],rg[-1];return (first,last,len(rg),digest(b''.join(d.lines[v] for v in rg)),b''.join(d.width[v] for v in rg).hex(),d.bandsha[first&~65535])

def word_store(d,v):
    _,n,op,ops=d.rows[v]; raw=d.bytes(v,n)
    if op not in ('FST','FSTP','MOVSS'):return None
    if not (raw in (bytes.fromhex('d91c24'),bytes.fromhex('d91424')) or len(raw)==4 and raw[:3] in (bytes.fromhex('d95424'),bytes.fromhex('d95c24')) or len(raw)==6 and raw[:3]==bytes.fromhex('f30f11') and raw[4]==0x24):return None
    offset=0 if n==3 else raw[-1]
    if offset not in (0,4,8):return None
    stores=[args for k,o,args in ops if k=='STORE'];assert len(stores)==1
    space,addr,value=stores[0];assert space==RAM and value[2]==4 and d.width[v]==b'\x04'
    assert addr==ESP if offset==0 else ['INT_ADD',addr,[['const',offset,4],ESP]] in ops
    if op in ('FST','FSTP'):
        assert ['FLOAT2FLOAT',value,[['register',0x1100,10]]] in ops
        assert sum(k=='COPY' and o==['register',0x1100,10] for k,o,_ in ops)==(op=='FSTP')
    else:
        assert any(k=='COPY' and o==value and len(args)==1 and args[0][0]=='register' and 0x1200<=args[0][1]<0x1400 and args[0][2]==4 for k,o,args in ops)
    return offset

def frame(d,pc,first):
    rg=window(d,pc,first,pc+5); t=d.calls[pc]; own=d.owner(pc)
    assert d.stops[pc]==[hex(pc),'5','3',hex(own),'CALL','stop',hex(t),'call-thunk']
    assert d.rows[pc]==[pc,5,'CALL',[SUB,['STORE',None,[RAM,ESP,['const',pc+5,4]]],['CALL',None,[['ram',t,4]]]]] and d.width[pc]==b'\x08'
    if pc in (0x7ce938,0x7ce960):
        prep=window(d,0x7ce916,0x7ce916,0x7ce936);push=0x7ce931;branch=0x7ce936
        stores={k:v for v in prep if (k:=word_store(d,v)) is not None};assert set(stores)=={0,4,8}
        assert d.bytes(0x7ce919,3)==b'\x83\xec\x0c' and ['INT_SUB',ESP,[ESP,['const',12,4]]] in d.rows[0x7ce919][3]
        assert d.bytes(push,5)==b'\x68\x30\xf7\xa6\x00' and d.rows[push][3][0][2]==[['const',0xa6f730,4]]
        assert d.rows[branch][3][-1][0]=='CBRANCH' and d.rows[branch][3][-1][2][0]==['ram',0x7ce960,4] and branch+d.rows[branch][1]==0x7ce938
        return [f'{i}:{v:x}:{d.rows[v][2]}' for i,v in sorted(stores.items())]+['fixed image output 0xa6f730','fresh-sub12; both alternatives']
    prep=rg[:-2]; last=prep[-1]; rb=d.bytes(last,d.rows[last][1]); ops=d.rows[last][3]
    assert len(rb)==1 and 0x50<=rb[0]<=0x57 and len(ops)==3
    reg=['register',(rb[0]-0x50)*4,4];temp=ops[0][1]
    assert ops==[['COPY',temp,[reg]],SUB,['STORE',None,[RAM,ESP,temp]]] and d.width[last]==b'\x08'
    calls=[v for v in prep if d.rows[v][2]=='CALL']; assert len(calls)<=1
    if calls:
        m=calls[0]; assert d.stops[m][5:7]==['service','0x695020'] and d.owners[0x695020]['name']=='memset'
        assert len([v for v in prep if v<m and d.rows[v][2]=='PUSH'])==3 and d.bytes(first,2)==b'\x6a\x40'
    else:
        reserve=[v for v in prep if d.bytes(v,d.rows[v][1])==b'\x83\xec\x0c'];assert len(reserve)==1
        assert ['INT_SUB',ESP,[ESP,['const',12,4]]] in d.rows[reserve[0]][3]
    scalar={}
    for v in prep:
        k=word_store(d,v)
        if k is not None and (not calls or v>m):
            assert k not in scalar
            scalar[k]=v
    assert set(scalar)=={0,4,8} and all(v<last for v in scalar.values()),hex(pc)
    if SETUP[pc][1]:
        defs=[v for v in prep if any(o==reg for _,o,_ in d.rows[v][3])];v=defs[-1]; ops=d.rows[v][3]
        assert d.rows[v][2]=='LEA' and ops[-1][1]==reg
        assert any(args==[['const',SETUP[pc][1]-4,4],ESP] for _,_,args in ops),hex(pc)
    return [f'{i}:{v:x}:{d.rows[v][2]}' for i,v in sorted(scalar.items())]+[f'out:{last:x}:{rb.hex()}', 'fresh-sub12' if not calls else f'reused-memset:{m:x}']

FLAGS={512,514,516,518,519,523}; X87=set(range(0x1090,0x1094)); EXPOSED=set(range(4,12))|FLAGS|X87|{p+i for p in range(0x1200,0x1400,64) for i in range(16)}

def read_kill(ops):
    dirty=set(); needed=set()
    for _,o,inputs in ops:
        for kind,r,w in inputs:
            if kind!='register': continue
            b=set(range(r,r+w))
            if b&set(range(0x280,0x284)):b|=FLAGS
            if b&{0x10a2,0x10a3}:b|=X87
            needed.update((b&EXPOSED)-dirty)
        if o and o[0]=='register':dirty.update(set(range(o[1],o[1]+o[2]))&EXPOSED)
    return needed,dirty

def edges(d,base,pcs):
    # Structural dataflow over both outgoing branch labels, through zero or one
    # exact direct-caller return. No guest row or condition is interpreted.
    program=(base/'program.cpp').read_bytes(); assert digest(program)==json.loads((base/'generated.json').read_bytes())['files']['program.cpp']
    owners={d.owner(pc) for pc in pcs}; calls=defaultdict(set); labels={}; parts=[]
    for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::[^}]*)?\},$',program,re.M):
        pc,t,r=(int(s,16) for s in m.groups());
        if t in owners:
            assert pc+5==r and d.bytes(pc,5)==b'\xe8'+(t-r).to_bytes(4,'little',signed=True) and d.owner(pc)==d.owner(r)!=None
            calls[t].add(r)
    for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+),&\w+\},$',program,re.M): parts.append(tuple(int(s,16) for s in m.groups()))
    focus={hex(o).encode() for o in owners|{d.owner(r) for group in calls.values() for r in group}}
    with (base/'sites.tsv').open('rb') as f:
        next(f)
        for line in f:
            va,n,_,o,op,k,t,_=line.rstrip(b'\n').split(b'\t')
            if o in focus: labels[int(va,16)]=(int(o,16),op.decode(),k.decode(),int(n),int(t,16) if t else None)
    states={(v+5,False) for v in pcs}; reached=set();todo=list(states);succ={}
    while todo:
        node=todo.pop();
        if node in reached:continue
        reached.add(node);p,outer=node;own,op,k,n,t=labels[p]; dest=[]
        if k=='ret' and not outer: dest=[(r,True) for r in sorted(calls[own])]
        if k in ('native','branch'):
            for v in ([p+n] if op!='JMP' else [])+([t] if k=='branch' else []):
                if v in labels and labels[v][0]==own: dest.append((v,outer))
        succ[node]=dest;todo.extend(dest)
    desired={p for p,_ in reached if labels[p][2] in ('native','branch')}; graphs={p:d.rows[p][3] for p in desired&d.rows.keys()}
    f=d.export/'indexed/sho.text.jsonl.gz'; missing=desired-graphs.keys(); bands={p&~65535 for p in missing}
    with f.open('rb') as s:
        for row in table(f.with_suffix('.gz.tsv')):
            if int(row['band_va'],16) not in bands:continue
            s.seek(int(row['file_offset']))
            for line in gzip.decompress(s.read(int(row['compressed_bytes']))).splitlines():
                p=int(line[1:line.index(b',')]);
                if p in missing:graphs[p]=json.loads(line)[3]
    assert graphs.keys()==desired
    use={p:read_kill(o) for p,o in graphs.items()}; holds={}
    for pc in pcs:
        start=(pc+5,False); todo=deque([(start,EXPOSED,(pc+5,))]);seen=defaultdict(set)
        while todo:
            node,dirty,path=todo.popleft(); new=dirty-seen[node]
            if not new:continue
            seen[node].update(new); read,kill=use.get(node[0],(set(),set()))
            if old:=new&read: holds[pc]=dict(read=hex(node[0]),bytes=sorted(old),outer=node[1],path=[hex(x) for x in path]);break
            for nxt in succ[node]: todo.append((nxt,new-kill,path+(nxt[0],)))
    return holds,parts,dict(vertices=len(reached),records=len(graphs),caller_returns=sum(map(len,calls.values())))


def ingress(d,base,pcs,parts):
    """Both endpoints and *every offset* inside establishing windows; no appeal to reachability."""
    inside=defaultdict(list);returns=defaultdict(list); excluded=defaultdict(list)
    for pc,first in pcs.items():
        rg=window(d,pc,first,pc+5);end=pc+5+d.rows[pc+5][1]
        for v in range(first+1,end):inside[v].append(pc)
        for p in rg:
            if d.rows[p][2]=='CALL':returns[p].append(p+d.rows[p][1])
        if not any(a<=first<end<=b and o==d.owner(pc) for a,b,o in parts):excluded[pc].append('partition boundary')
    def note(addr,kind,p):
        for pc in inside.get(addr,()):
            excluded[pc].append(f'{kind}:{p:#x}->{addr:#x}')
    for lo,hi,own in d.spans:note(lo,'body-range',own)
    image=d.image
    for shift in range(4):
        stop=shift+(len(image)-shift)//4*4
        for j,(v,) in enumerate(iter_unpack('<I',memoryview(image)[shift:stop])):
            if v in inside:note(v,'absolute-word-file-offset',4*j+shift)
    # Relative byte contacts: discard coincidences whose *source* is inside
    # another listed instruction, not arbitrary unknown/unlisted origins.
    near={};im=memoryview(image); lo=0x1000; hi=0x4a37f7
    for m in re.finditer(b'[\xe8\xe9\xeb\x70-\x7f]|\x0f[\x80-\x8f]',image[lo:hi]):
        at=m.start()+lo; opcode=image[at];short=opcode==0xeb or 0x70<=opcode<=0x7f
        off=at+(2 if opcode==15 else 1);n=1 if short else 4; dest=BASE+off+n+int.from_bytes(im[off:off+n],'little',signed=True)
        if dest in inside:near[at+BASE]=dest
    # Whole W22 typed graph. Only parse lines carrying a candidate-range term;
    # distinguish FPUInstructionPointer self metadata, saved return STOREs and
    # true independent address operands. No control/data node is invoked.
    prefixes='|'.join(sorted({str(p)[:-2] for p in inside})); needle=re.compile(rb'\["(?:const|ram)",('+prefixes.encode()+rb')\d\d,')
    near_pc=sorted(near);carried=set();legit=defaultdict(int); f=d.export/'indexed/sho.text.jsonl.gz'
    with f.open('rb') as s:
        for idx in table(f.with_suffix('.gz.tsv')):
            band=int(idx['band_va'],16);s.seek(int(idx['file_offset']));data=gzip.decompress(s.read(int(idx['compressed_bytes'])))
            starts=near_pc[bisect_left(near_pc,band):bisect_left(near_pc,band+65536)]
            if starts:
                j=0
                for line in data.splitlines():
                    p,n,rest=line[1:].split(b',',2);p=int(p);n=int(n)
                    while j<len(starts) and starts[j]<p:j+=1
                    while j<len(starts) and starts[j]<p+n:
                        if starts[j]>p:carried.add(starts[j])
                        j+=1
                    if j==len(starts):break
            examined=set()
            for match in needle.finditer(data):
                a=data.rfind(b'\n',0,match.start())+1
                if a in examined:continue
                examined.add(a);p,n,op,ops=json.loads(data[a:data.index(b'\n',a)])
                for k,o,ins in ops:
                    for kind,v,w in ins:
                        if kind not in ('const','ram') or v not in inside:continue
                        if k=='COPY' and o==['register',0x10ac,4] and ins==[['const',p,4]]:
                            legit['x87_instruction_metadata']+=1
                        elif k=='STORE' and ins==[RAM,ESP,['const',p+n,4]] and p+n in returns.get(p,()):legit['saved_returns']+=1
                        else:note(v,'typed-'+k,p)
    for p,v in near.items():
        if p not in carried:note(v,'raw-relative',p)
    return dict(excluded),dict(coincidences=len(carried),legitimate_operands=dict(legit))
