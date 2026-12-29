"""Reverse def/use matching (addresses of instructions and storage extents only)."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from model import *
from itertools import combinations
ESP=['register',16,4];C4=['const',4,4];RAM=['space','ram',0];SUB=['INT_SUB',ESP,[ESP,C4]]
WIDTH=(12,12,64);HEADER=b'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'
class Hold(ValueError):pass
def requires(value,s):
    if not value:raise Hold(s)
def overlaps(a,na,b,nb):return a<b+nb and b<a+na
def alias_ok(ds):return all(not overlaps(ds[i],WIDTH[i],ds[j],WIDTH[j]) or i==0 and j==1 and ds[i]==ds[j] for i,j in combinations(range(3),2))
def regnode(n):return isinstance(n,list) and len(n)==3 and n[0]=='register' and n[2]==4 and n[1] in (0,4,8,12,20,24,28)
def defs(ops,r):return any(out and out[0]=='register' and overlaps(r,4,out[1],out[2]) for _,out,_ in ops)
def regname(r):return 'eax ecx edx ebx esp ebp esi edi'.split()[r//4]
def pushreg(d,p):
    raw=d.bytes(p);_,n,op,g=d.typed[p]
    requires(len(raw)==1 and 0x50<=raw[0]<=0x57 and op=='PUSH','nonregister argument '+hex(p))
    reg=['register',(raw[0]-80)*4,4];tmp=g[0][1];requires(regnode(reg) and tmp[0]=='unique' and tmp[2]==4 and g==[['COPY',tmp,[reg]],SUB,['STORE',None,[RAM,ESP,tmp]]] and d.width[p]==b'\x08','noncanonical PUSH '+hex(p));return reg[1]
def local_def(d,p,r):
    b=d.bytes(p);_,_,op,g=d.typed[p];reg=['register',r,4]
    if op=='LEA' and len(g)==2 and len(b) in (4,7) and b[0]==0x8d and b[1] in (0x44+2*r,0x84+2*r) and b[2]==0x24:
        v=int.from_bytes(b[3:],'little',signed=True);tmp=g[0][1];requires(tmp[0]=='unique' and tmp[2]==4 and g==[['INT_ADD',tmp,[['const',v&0xffffffff,4],ESP]],['COPY',reg,[tmp]]] and not d.width[p],'LEA operands');return 'stack',v
    if op=='MOV' and len(g)==1 and len(b)==2 and g[0][0]=='COPY' and g[0][1]==reg and len(g[0][2])==1 and regnode(g[0][2][0]):
        src=g[0][2][0][1];requires(b==bytes([0x8b,0xc0+2*r+src//4]) or b==bytes([0x89,0xc0+2*src+r//4]),'MOV direction');return 'copy',src
    return 'other',op+' '+b.hex()
def check_call(d,p):
    o=d.owner(p);need(o and d.functions[o]['thunk']=='0' and all(d.owner(i)==o for i in range(p,p+5+d.typed[p+5][1])),'owner or resume coverage');need(d.bytes(p)==b'\xe8'+(T-p-5).to_bytes(4,'little',signed=True) and d.typed[p]==[p,5,'CALL',[SUB,['STORE',None,[RAM,ESP,['const',p+5,4]]],['CALL',None,[['ram',T,4]]]]] and d.width[p]==b'\x08','CALL signature');need(d.label[p]==[hex(p),'5','3',hex(o),'CALL','stop',hex(T),'call-thunk'],'source label')
def setup(d,pc):
    check_call(d,pc);seq=d.byown[d.owner(pc)];j=seq.index(pc);pending=[];args=[];pushes=[];definitions=[];first=pc;depth=0;vstores=[];external=[];next_pc=pc
    for p in reversed(seq[:j]):
        _,n,op,g=d.typed[p];lab=d.label[p];
        if p+n!=next_pc or lab[5]!='native':break
        next_pc=p;first=p
        if op=='PUSH':
            if len(args)==3:break
            i=len(args);args.append(None);pushes.append(p)
            try:r=pushreg(d,p)
            except Hold as h:external.append(str(h));args[i]='non-register'
            else:pending.append((i,r))
            depth+=4
        else:
            if defs(g,16):break
            for i,r in pending.copy():
                if not defs(g,r):continue
                k,v=local_def(d,p,r);definitions.append((i,p,regname(r),k,v));pending.remove((i,r))
                if k=='stack':args[i]=v+depth
                elif k=='copy':pending.append((i,v))
                else:args[i]='nonlocal';external.append(f'arg{i} {regname(r)} from {p:#x} {v}')
            # Explicit writes after the first push may not alias *any* argument.
            # Match the concrete ESP+disp STORE address; unresolved stores held.
            for k,o,ins in g:
                if k=='STORE' and depth<12:
                    a=ins[1];dis=None
                    if a==ESP:dis=0
                    for form,out,inputs in g:
                        if form=='INT_ADD' and out==a and len(inputs)==2 and inputs[0][0]=='const' and inputs[1]==ESP:dis=inputs[0][1]
                    vstores.append((p,None if dis is None else depth+dis,ins[2][2]))
        if len(args)==3 and not pending:break
    if pending:external.extend(f'arg{i} {regname(r)} unresolved before {first:#x}' for i,r in pending)
    if len(args)!=3:external.append(f'{len(args)} literal pushes before boundary at {first:#x}')
    if any(dis is None or overlaps(dis,n,0,12) for p,dis,n in vstores):external.append('interleaved STORE not proved disjoint from arg words')
    if all(type(v)==int for v in args) and len(args)==3:
        if min(args)<12 or any(v%4 for v in args) or not alias_ok(args):external.append('range collision, unaligned or wrong-width alias')
    # Do not include the unneeded row that crosses a barrier when unresolved.
    return dict(pc=pc,owner=d.owner(pc),first=first,resume=pc+5,args=args,definitions=definitions,pushes=pushes,stores=vstores,hold=external)
def thunk(d):
    f=d.functions[T];need(f['thunk']=='1' and f['name']=='D3DXVec3TransformNormal' and f['inclusive_ranges']==f'{T:08x}-{T+5:08x}' and all(d.owner(v)==T for v in range(T,T+6)),'thunk coverage');need(d.bytes(T)==b'\xff\x25'+SLOT.to_bytes(4,'little') and d.width[T]==b'' and d.typed[T]==[T,6,'JMP',[['BRANCHIND',None,[['ram',SLOT,4]]]]] and d.label[T][5]=='stop','thunk signature');cell=SLOT.to_bytes(4,'little');need(d.img.find(cell)==d.img.rfind(cell)==T+2-IMAGEBASE and T.to_bytes(4,'little') not in d.img,'unexpected absolute cell/thunk contact')
def frame_line(v):return ('\t'.join([hex(v['pc']),hex(v['owner']),hex(v['resume']),hex(T),hex(SLOT),'normal_product',*map(hex,v['args'])])+'\n').encode('ascii')
if __name__=='__main__':
    import argparse
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True);a=p.parse_args();d=Evidence(a.root,a.baseline);thunk(d)
    for pc in d.calls:
        o=setup(d,pc);print(hex(pc),hex(o['first']),o['args'],o['hold'])
