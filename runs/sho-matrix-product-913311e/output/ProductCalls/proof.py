"""Structural diagnostics only: operand identity, address evidence and register-byte use/def."""
import csv,io,json,re,sys
from collections import Counter,defaultdict,deque
from functools import lru_cache
from pathlib import Path
from struct import iter_unpack
sys.path.insert(0,str(Path(__file__).resolve().parent))
from sources import BASE,HERE,Data,MAT,NORMAL,TARGET,canonical,HEADER,digest

ESP=['register',16,4]
RAM=['space','ram',0]
PUSH4=['INT_SUB',ESP,[ESP,['const',4,4]]]
REG=lambda x:['register',x,4]

def identity(d):
    files=json.loads((d.base/'generated.json').read_bytes())['files']
    assert digest(d.program)==files['program.cpp'] and digest(d.ledger)==files['sites.tsv']
    for t,(slot,name,_) in TARGET.items():
        assert d.func[t]['thunk']=='1' and d.func[t]['name']==name and d.func[t]['inclusive_ranges']==f'{t:08x}-{t+5:08x}'
        assert d.row(t)==(6,'JMP',[['BRANCHIND',None,[['ram',slot,4]]]],b'')
        assert d.site(t)[5]=='stop'
        assert d.image.count(slot.to_bytes(4,'little'))==1 and t.to_bytes(4,'little') not in d.image
    for p,t in d.calls.items():
        assert d.row(p)==(5,'CALL',[PUSH4,['STORE',None,[RAM,ESP,['const',p+5,4]]],['CALL',None,[['ram',t,4]]]],b'\x08')
        o=d.owner(p)
        if o:
            assert d.site(p)==(p,5,3,o,'CALL','stop',t,'call-thunk')
            assert d.func[o]['thunk']=='0' and all(d.owner(v)==o for v in range(p,p+5+d.site(p+5)[1]))
    assert Counter(t for p,t in d.raw.items())=={MAT:211,NORMAL:84}
    assert Counter(d.calls.values())=={MAT:210,NORMAL:83}

def stack_displacement(raw):
    m=re.fullmatch(rb'\x8d(.)(\x24)(.{1}|.{4})',raw,re.S)
    if not m or (m[1][0]&0xc7)!={1:0x44,4:0x84}[len(m[3])]:return None
    return int.from_bytes(m[3],'little',signed=True)

class Hold(Exception):pass

def setup(d,p):
    if not d.owner(p):raise Hold('ownerless')
    # Unresolved push arguments are backward definition requests on whole GPRs.
    # A MOV substitutes a source name, never a value. Only ESP-offset LEAs terminate a request.
    pushes=[];need={};found={};cursor=p;reps=[];stores=[]
    for q in reversed(d.around(p,24,0)[:-1]):
        _,n,_,o,op,k,t,_=d.site(q)
        if q+n!=cursor or o!=d.owner(p):raise Hold('setup boundary')
        cursor=q;raw=d.bytes(q,n);_,_,ops,w=d.row(q)
        if op=='PUSH':
            if len(pushes)==3 or n!=1 or not 0x50<=raw[0]<=0x57:raise Hold('nonlocal or nonregister argument')
            r=(raw[0]-0x50)*4;temp=ops[0][1]
            assert k=='native' and w==b'\x08' and temp[0]=='unique' and temp[2]==4
            assert ops==[['COPY',temp,[REG(r)]],PUSH4,['STORE',None,[RAM,ESP,temp]]]
            need[q]=(r,[]); pushes.append(q)
        else:
            if op=='MOVSD.REP' and raw==b'\xf3\xa5' and k=='branch' and t==q:
                if len(pushes)!=3:raise Hold('REP with outstanding arguments')
                assert w==b'\x04\x04' and [(c,a[0]) for c,r,a in ops if c in ('CBRANCH','BRANCH')]==[('CBRANCH',['ram',q+2,4]),('BRANCH',['ram',q,4])]
                assert {tuple(r) for c,r,a in ops if r and r[0]=='register'}=={tuple(REG(i)) for i in (4,24,28)}
                reps.append(q)
            elif op not in ('MOV','LEA','MOVSS','MULSS') or k!='native':raise Hold('setup barrier '+op)
            defs=set()
            for code,out,args in ops:
                if out and out[0]=='register':defs.update(range(out[1],out[1]+out[2]))
                if code=='STORE' and not reps and len(pushes)<3:
                    _,addr,val=args
                    if w!=b'\x04' or val[2]!=4 or not any(c=='INT_ADD' and a==addr and b[0][0]=='const' and b[1]==ESP and 12<=b[0][1]<=0x800 for c,a,b in ops):raise Hold('unproved outgoing stores')
                    stores.append(q)
            if not defs.isdisjoint(range(16,20)):raise Hold('non-PUSH ESP write')
            for push,(r,moves) in list(need.items()):
                if defs.isdisjoint(range(r,r+4)):continue
                disp=stack_displacement(raw)
                if op=='LEA' and disp is not None and disp>=0:
                    assert ((raw[1]>>3)&7)*4==r and not w
                    temp=ops[0][1];assert temp[0]=='unique' and temp[2]==4
                    assert ops==[['INT_ADD',temp,[['const',disp,4],ESP]],['COPY',REG(r),[temp]]]
                    found[push]=[disp+len(pushes)*4,q,*moves];del need[push]
                elif op=='MOV' and n==2 and raw[0]==0x8b and raw[1]>=0xc0:
                    src=(raw[1]&7)*4
                    assert not w and ops==[['COPY',REG(r),[REG(src)]]]
                    need[push]=(src,[q,*moves])
                else:raise Hold('non-ESP definition '+hex(q))
        if len(pushes)==3 and not need:break
    else:raise Hold('unresolved argument')
    delta=tuple(found[x][0] for x in pushes);sizes=(64,64,64) if d.calls[p]==MAT else (12,12,64)
    if any(v<12 or v%4 for v in delta):raise Hold('argument overlap or alignment')
    for i,a in enumerate(delta):
        for j,b in enumerate(delta[:i]):
            if max(a,b)<min(a+sizes[i],b+sizes[j]) and not (j==0 and a==b and sizes[i]==sizes[j]):raise Hold('operand overlap')
    first=cursor
    if reps:
        # For a REP edge require the local count and both address definitions,
        # not just the absence of EAX/ESP writes by MOVSD.REP itself.
        assert len(reps)==1
        names={4,24,28}
        for q in reversed(d.around(reps[0],8,0)[:-1]):
            if d.site(q)[5]!='native':break
            for op,reg,args in d.row(q)[2]:
                if reg and reg[0]=='register' and reg[2]==4 and reg[1] in names:
                    if reg[1]==4:assert op=='COPY' and args==[['const',16,4]]
                    names.remove(reg[1]);first=min(first,q)
            if not names:break
        assert not names
    return {'first':first,'address_start':cursor,'delta':delta,'pushes':{hex(push):[hex(x) for x in found[push]] for push in pushes},'rep':[hex(x) for x in reps],'stores':[hex(x) for x in stores]}

FLAGS={512,514,516,518,519,523};X87=set(range(0x1090,0x1094))
EXPOSED=set(range(4,12))|FLAGS|X87|{i+b for i in range(0x1200,0x1400,64) for b in range(16)}

def bits(cells):return sum(1<<v for v in set(cells))
DIRTY=bits(EXPOSED);EAX=15

def mask(node):
    if node and node[0]=='register':return ((1<<node[2])-1)<<node[1]
    return 0

@lru_cache(maxsize=65536)
def effect(d,p):
    reads=writes=0; graph=[]
    for op,out,args in d.row(p)[2]:
        inputs=0;temp=[]
        for arg in args:
            inputs|=mask(arg)
            if arg[0]=='unique':temp.append(tuple(arg))
            if arg[0]=='register' and arg[1]==0x280:inputs|=bits(FLAGS)
            if arg[0]=='register' and arg[1] in (0x10a2,0x10a3):inputs|=bits(X87)
        reads|=inputs&~writes;writes|=mask(out)
        graph.append((inputs,temp,mask(out),tuple(out) if out and out[0]=='unique' else None,op))
    return reads,writes,graph

def liveness(d,p):
    todo=deque([(p+5,(),False,DIRTY,EAX)]);seen={};ends=set();direct=set();outer=set();use=set();kills=set();veto=None
    while todo:
        q,ret,up,dirty,alias=todo.popleft();vertex=(q,ret,up)
        if vertex in seen:
            old,taint=seen[vertex]
            if dirty&~old==0 and alias&~taint==0:continue
            dirty|=old;alias|=taint
        seen[vertex]=(dirty,alias)
        if len(seen)>16384:veto='unclosed dataflow';break
        _,n,c,o,m,k,t,r=d.site(q)
        rd,wr,graph=effect(d,q)
        if k in ('call','ret','branch','native','switch') and dirty&rd:
            veto=f'stale {q:#x} {m} bytes '+','.join(hex(b) for b in sorted(EXPOSED) if (dirty&rd)>>b&1);break
        if alias:
            if alias&rd:use.add((q,m,k))
            if alias&wr:kills.add((q,m))
            tmp=set()
            for src,temps,dst,out,op in graph:
                contact=bool(alias&src or not tmp.isdisjoint(temps))
                if contact and op in ('BRANCHIND','CALLIND'):veto=f'indirect target {q:#x}'
                alias&=~dst
                if contact and op in ('COPY','LOAD','SUBPIECE','PIECE','CAST','INT_ADD','INT_SUB'):alias|=dst
                if out:
                    tmp.discard(out)
                    if contact:tmp.add(out)
        if veto:break
        dirty&=~wr
        if not (dirty or alias):ends.add((q,'fully overwritten'));continue
        nexts=[]
        if k in ('branch','native','switch'):
            targets=d.switch[q] if k=='switch' else ([t] if k=='branch' else [])+([q+n] if m!='JMP' else [])
            for v in targets:
                if d.owner(v)==o:nexts.append((v,ret,up))
                else:ends.add((q,'cross-owner'))
        elif k=='call':
            assert d.edges[q]==(t,q+n) and d.owner(t)==t and d.owner(q+n)==o
            if len(ret)>15:veto='unclosed direct-call depth';break
            direct.add(q);nexts.append((t,ret+(q+n,),up))
        elif k=='ret':
            if ret:nexts.append((ret[-1],ret[:-1],up))
            elif not up and d.rev[o]:
                for call,resume in d.rev[o]:
                    assert resume==call+5 and d.owner(call)==d.owner(resume) and d.site(call)[5]=='call'
                    outer.add(call);nexts.append((resume,(),True))
            else:ends.add((q,'outer return' if up else 'no published caller'))
        else:ends.add((q,k))
        todo.extend((*v,dirty,alias) for v in nexts)
    return {'hold':veto,'states':len(seen),'calls':sorted(map(hex,direct)),'parents':sorted(map(hex,outer)),
            'ends':[[hex(q),m] for q,m in sorted(ends)],'result_uses':[[hex(q),m,k] for q,m,k in sorted(use)],'result_defs':[[hex(q),m] for q,m in sorted(kills)]}

if __name__=='__main__':
    d=Data();identity(d);local={};holds={}
    for p,t in d.calls.items():
        if t!=MAT:continue
        try:local[p]=setup(d,p)
        except Hold as e:holds[p]=str(e)
    print(len(local),'local',Counter(v.split()[0] for v in holds.values()))
    for p,x in local.items():
        z=liveness(d,p)
        own=d.owner(p);print(f'{p:x} {own:x} {x["first"]:x}', '/'.join(f'{a:x}' for a in x['delta']),z['hold'] or (z['states'],z['ends'][:2],z['result_uses'][:1],z['result_defs'][:1]),' '.join(d.bytes(v,d.site(v)[1]).hex() for v in d.around(own,0,8)))
