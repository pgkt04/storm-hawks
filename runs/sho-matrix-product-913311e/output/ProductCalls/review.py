"""Whole-listing ingress and literal output references. No code execution or address evaluation."""
from collections import defaultdict,Counter
from pathlib import Path
import csv,gzip,io,json,re,sys
from struct import iter_unpack
sys.path.insert(0,str(Path(__file__).resolve().parent))
from proof import Data,TARGET,MAT,NORMAL,BASE,HERE,HEADER,RAM,ESP,identity,setup,liveness,Hold,digest,canonical

POLICY='9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'

def policy(root):
    data=(root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n');assert digest(data)==POLICY
    return {int(r['primary_va'],16) for r in csv.DictReader(io.StringIO(data.decode('utf8')),delimiter='\t') if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}

def ingress(d,frames):
    owners=defaultdict(set);excluded=defaultdict(set);legitimate=Counter();denied=policy(d.root)
    caller_pcs=defaultdict(set)
    for p in frames:caller_pcs[d.owner(p)].add(p)
    foreign=defaultdict(set)
    code={v:o for a,b,o in d.ranges if o in caller_pcs for v in range(a,b+1)}
    parts=[tuple(int(s,16) for s in m.groups()) for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+),&\w+\},$',d.program,re.M)]
    assert parts
    for p,x in frames.items():
        a=x['first'];end=p+5+d.site(p+5)[1];t=d.calls[p];o=d.owner(p)
        if not d.rev[o]:excluded[p].add('no published caller')
        if not any(l<=a<end<=h and k==o for l,h,k in parts):excluded[p].add('generated partition boundary')
        if any(v in denied for v in [*range(a,end),o,*range(t,t+6),*range(TARGET[t][0],TARGET[t][0]+4)]):excluded[p].add('offline policy')
        for v in range(a,end):
            assert d.owner(v)==o
            if v>a:owners[v].add(p)
    def check(q,v,kind):
        if v in code and kind in ('relative','ledger','file offset'):
            o=code[v]
            if kind=='file offset' or (d.owner(q)!=o and (v!=o or d.edges.get(q)!=(v,q+5))):foreign[o].add(f'{kind}:{q:#x}->{v:#x}')
        if v not in owners:return
        for p in owners[v]:
            if q==p and v==p+5 and kind in ('STORE','resume'):legitimate['return']+=1;continue
            if hex(q) in frames[p]['rep'] and v in (q,q+2) and kind in ('BRANCH','CBRANCH','ledger','relative'):legitimate['local-rep']+=1;continue
            excluded[p].add(f'{kind}:{q:#x}->{v:#x}')
    for v,h,o in d.ranges:check(o,v,'owner interval')
    for v,h,o in parts:check(o,v,'generated block')
    for q,(v,r) in d.edges.items():check(q,v,'call');check(q,r,'resume')
    for q,vs in d.switch.items():
        for v in vs:check(q,v,'switch')
    for m in re.finditer(rb'^(0x[0-9a-f]+)\t[^\n]*?\t(0x[0-9a-f]+)\t[^\n\t]*$',d.ledger,re.M):
        check(int(m[1],16),int(m[2],16),'ledger')
    for shift in range(4):
        stop=len(d.image)-((len(d.image)-shift)%4)
        for j,(word,) in enumerate(iter_unpack('<I',memoryview(d.image)[shift:stop])):
            if word in code:check(shift+4*j,word,'file offset')
    text0,text1=d.text
    # Overlapping raw rel8 / rel32 encodings, including unlisted instruction starts.
    # A hit entirely interior to an already listed instruction has no source boundary.
    image=d.image;near={}
    for m in re.finditer(rb'(?=([\x70-\x7f\xe0-\xe3\xe8\xe9\xeb]|\x0f[\x80-\x8f]))',memoryview(image)[text0-BASE:text1-BASE]):
        pos=text0-BASE+m.start();n=4 if len(m[1])==2 or m[1][0] in (232,233) else 1
        a=pos+len(m[1]);v=BASE+a+n+int.from_bytes(image[a:a+n],'little',signed=True)
        if v in code:near[pos+BASE]=v
        if m[1]==b'\xe8' and pos+BASE+5 in owners and not d.site(pos+BASE):
            q=pos+BASE
            if not any((s:=d.site(q-i)) and s[1]>i for i in range(1,15)):check(q,q+5,'unlisted return')
    references=re.compile(rb'\["(?:const|ram)",([0-9]{7}),')
    with d.gz.open('rb') as stream:
        for b,r in d.index.items():
            stream.seek(r['file_offset']);body=gzip.decompress(stream.read(r['compressed_bytes']))
            done=set()
            for match in references.finditer(body):
                if int(match[1]) not in owners:continue
                start=body.rfind(b'\n',0,match.start())+1
                if start in done:continue
                done.add(start);q,n,form,ops=json.loads(body[start:body.index(b'\n',start)])
                for op,out,args in ops:
                    for kind,v,w in [*args,*([out] if out else [])]:
                        if kind not in ('const','ram') or v not in owners:continue
                        if op=='COPY' and out==['register',0x10ac,4] and args==[['const',q,4]]:legitimate['x87-fip']+=1;continue
                        if op=='STORE' and args!=[RAM,ESP,['const',q+n,4]]:op='other store'
                        check(q,v,op)
    for q,v in near.items():
        if not d.site(q) and any((s:=d.site(q-i)) and s[1]>i for i in range(1,15)):legitimate['nonstart']+=1
        else:check(q,v,'relative')
    for o,entries in foreign.items():
        for p in caller_pcs[o]:excluded[p].add('foreign owner entry '+min(entries))
    return {p:sorted(v) for p,v in excluded.items()},dict(legitimate)

def reserve(d,p,x):
    own=d.owner(p);sub=None;regs=[]
    for q in d.around(own,0,40):
        _,n,_,o,m,k,_,_=d.site(q);b=d.bytes(q,n)
        if k!='native' or o!=own:break
        if b.startswith(b'\x81\xec'):
            sub=q;size=int.from_bytes(b[2:],'little',signed=True);assert size>=0
            assert ['INT_SUB',ESP,[ESP,['const',size,4]]] in d.row(q)[2]
        elif sub and b in (b'\x53',b'\x56',b'\x57') and b not in [r for v,r in regs]:regs.append((q,b))
        elif sub and b==b'\x50' and d.bytes(q-2,2)==b'\x33\xc4':regs.append((q,b))
        elif sub and m=='PUSH':break
    if not sub:return {'hold':'no fixed reserve'}
    # Array extents are measured from the end of the triad, not any return slot.
    span=tuple(64 if d.calls[p]==MAT or i==2 else 12 for i in range(3))
    first=min(x['delta'])-12;end=max(a+s for a,s in zip(x['delta'],span))-12;pad=4*len(regs)
    return {'sub':hex(sub),'reserved':size,'saved':[hex(q) for q,_ in regs],'first':first,'end':end,
            'hold':None if pad<=first and end<=size+pad else 'verify reservation'}

def output(d,p,x):
    # Straight-line references relative to the stdcall continuation ESP only.
    # No inference through calls or branches; LEA is a reference, not a read.
    lo=x['delta'][0]-12;hi=lo+(64 if d.calls[p]==MAT else 12);bias=0;rows=[];first={}
    for q in d.around(p,0,128)[1:]:
        _,n,_,o,m,k,_,_=d.site(q)
        if o!=d.owner(p):break
        ops=d.row(q)[2];raw=d.bytes(q,n)
        for op,out,args in ops:
            if op!='INT_ADD' or len(args)!=2 or args[1]!=ESP or args[0][0]!='const':continue
            addr=args[0][1]-bias
            if not lo<=addr<hi:continue
            effect='address' if m=='LEA' else 'load' if any(code=='LOAD' and temp[1]==out for code,_,temp in ops) else 'store' if any(code=='STORE' and temp[1]==out for code,_,temp in ops) else 'offset'
            rows.append([hex(q),m,effect,hex(addr-lo)])
        for name,bottom in [('eax',0),('ecx',4),('edx',8)]:
            if name in first:continue
            for op,out,args in ops:
                if any(node[0]=='register' and node[1] in range(bottom,bottom+4) for node in args):first[name]=[hex(q),m,'read'];break
                if out and out[0]=='register' and out[1] in range(bottom,bottom+4):first[name]=[hex(q),m,'def'];break
        if m=='PUSH':bias+=4
        elif m=='POP':bias-=4
        elif k!='native' or any(out==ESP for op,out,args in ops):break
    return {'first':first,'refs':rows,'boundary':hex(q)}

def derive(d):
    identity(d);frames={};holds={}
    for p,t in d.calls.items():
        if t!=MAT:continue
        try:frames[p]=setup(d,p)
        except Hold as e:holds[p]=[str(e)]
    veto,ignored=ingress(d,frames)
    for p,x in frames.items():
        x.update(reserve=reserve(d,p,x),post=output(d,p,x),flow=liveness(d,p))
        reasons=[why for why in [*veto.get(p,()),x['reserve']['hold'],x['flow']['hold']] if why]
        if not x['post']['refs']:reasons.append('no output reference on straight continuation')
        if not x['flow']['ends'] or any(name not in ('stop','fully overwritten') for q,name in x['flow']['ends']):reasons.append('unclosed suffix or prior service')
        if reasons:holds[p]=reasons
    return frames,holds,ignored

if __name__=='__main__':
    d=Data();frames,holds,ignored=derive(d)
    print(ignored,'matrix survivors',len(frames.keys()-holds.keys()))
    for p,x in frames.items():
        print(f'{p:x}', '; '.join(holds.get(p,())) or 'PASS', x['reserve'] if x['reserve']['hold'] else '',x['post']['refs'][:1] or ['until',x['post']['boundary']],x['post']['first'].get('eax','-'))
