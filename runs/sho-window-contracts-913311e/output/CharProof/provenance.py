"""Read inert PE metadata/bytes, typed operands & W18 selectors. No input imports or interpretation."""
import collections, csv, gzip, hashlib, io, json, re, struct
from pathlib import Path

R = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
W = Path('C:/Users/z/AppData/Local/Temp/sho-window-contracts-913311e')
P = W/'output/CharProof'
G = R/'runs/sho-lifetime-913311e/generated'
X = R/'runs/sho-shutdown-913311e/export'
L = X/'indexed/sho.text.jsonl.gz'
A, Z, B, U, V, K = 0x623e00, 0x624125, 0x623e3e, 0x623e4f, 0x623f00, 0x623f11
SH = lambda x: hashlib.sha256(x).hexdigest()

img = (R/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
functions = (X/'functions.tsv').read_bytes()
sites = (G/'sites.tsv').read_bytes()
lf = L.read_bytes()
assert SH(img) == '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
assert SH(functions) == '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
assert SH(lf) == 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
assert SH(sites) == '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806'
audit_index=(G.parent/'INDEX.json').read_bytes()
assert SH(audit_index)=='87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e'
pe=struct.unpack_from('<I',img,60)[0]; assert img[pe:pe+4]==b'PE\0\0'
_,ns,_,_,_,nopt,_=struct.unpack_from('<HH3IHH',img,pe+4)
opt=pe+24; assert struct.unpack_from('<H',img,opt)[0]==267
base=struct.unpack_from('<I',img,opt+28)[0]; assert base==0x400000
sections=[]
for h in range(opt+nopt,opt+nopt+40*ns,40):
    sz,rva,raw,off=struct.unpack_from('<4I',img,h+8)
    sections.append((img[h:h+8].split(b'\0')[0].decode(),base+rva,sz,raw,off,struct.unpack_from('<I',img,h+36)[0]))

def offset(va,n):
    home=[o+va-lo for _,lo,v,r,o,_ in sections if lo<=va and va+n<=lo+min(v,r)]
    assert len(home)==1
    return home[0]

def raw(va,n):
    k=offset(va,n); return img[k:k+n]

def string(rva):
    k=offset(base+rva,1); end=img.index(0,k); return raw(base+rva,end-k).decode('ascii')

imp,size=struct.unpack_from('<II',img,opt+104); slotrec=[]
for d in range(imp,imp+size,20):
    ilt,stamp,_,module,iat=struct.unpack('<5I',raw(base+d,20))
    if not ilt: break
    name=string(module); i=0
    while w:=int.from_bytes(raw(base+ilt+4*i,4),'little'):
        if not (w >> 31):
            sym=string(w+2)
            if sym=='strchr':
                slot=base+iat+4*i
                assert not stamp and raw(base+ilt+4*i,4)==raw(slot,4)
                slotrec.append((slot,name+'!'+sym,d,ilt+4*i,iat+4*i,w,raw(slot,4).hex(),i))
        i+=1
assert len(slotrec)==1
slot,name,*_ = slotrec[0]
assert raw(B,6) == b'\x8b\x1d'+struct.pack('<I',slot)
home=[s for s in sections if s[1]<=slot and slot+4<=s[1]+min(s[2:4])]; assert len(home)==1 and not home[0][-1] & 0x80000000
print('index/functions/listing/sites/client hashes:',*[SH(x) for x in (audit_index,functions,lf,sites,img)])
print('import (slot VA, symbol, descriptor RVA, ILT-word RVA, IAT-word RVA, hint-name RVA, IAT bytes, index):',tuple(hex(x) if type(x) is int else x for x in slotrec[0]),'section',home)
fn=list(csv.DictReader(io.StringIO(functions.decode()),delimiter='\t')); print('owner:',[f for f in fn if int(f['entry_va'],16)==A]);
local={}; sin=[]; strsites=[]
for line in io.BytesIO(sites):
    if line.startswith(b'va\t'): continue
    v,n,nops,owner,form,kind,target,reason=line.rstrip(b'\r\n').split(b'\t'); va=int(v,16)
    if A<=va<Z:
        assert int(owner,16)==A; local[va]=[n,nops,form,kind,target,reason]
    if target and A<=int(target,16)<Z and not A<=va<Z: sin.append((va,int(target,16),kind.decode()))
    if b'!strchr' in reason: strsites.append((hex(va),kind.decode(),reason.decode()))
print('sites external arrivals:',[(hex(a),hex(b),c) for a,b,c in sin]); print('global strcmp-free strchr sites',strsites)
text=next((lo,v,r) for name,lo,v,r,_,_ in sections if name=='.text'); textlo,textsize,_=text; texthi=textlo+textsize
rows={}; direct=[]; inner=[]; gap=[]; words=[]; refs=[]; slotrefs=[]; lowend=textlo; gapbytes=0

def capture_gap(lo,hi):
    global gapbytes
    gapbytes+=hi-lo
    for p in range(lo,hi):
        b=raw(p,min(6,texthi-p)); k=b[0]
        if k in (0xe8,0xe9) and len(b)>=5: d=int.from_bytes(b[1:5],'little',signed=True)+5
        elif k==0x0f and len(b)>=6 and b[1]&0xf0==0x80: d=int.from_bytes(b[2:6],'little',signed=True)+6
        elif (k==0xeb or k&0xf0==0x70 or 0xe0<=k<=0xe3) and len(b)>=2: d=int.from_bytes(b[1:2],'little',signed=True)+2
        else: continue
        t=(p+d)&0xffffffff
        if A<=t<Z: gap.append((p,t))

needle=(b'["ram",'+str(slot).encode()+b','); addr_re=re.compile(rb'\["(?:ram|const)",(\d+),[0-9]+\]')
# Sites and listing are separate pinned files. Parse every directly targeted transfer, including orphans and stopped transfers.
for l in gzip.GzipFile(fileobj=io.BytesIO(lf)):
    p,n=(int(k) for k in l[1:l.index(b',',l.index(b',')+1)].split(b',')); inside=A<=p<Z
    if p!=lowend: assert p>lowend; capture_gap(lowend,p)
    lowend=p+n
    if inside or b'"BRANCH"' in l or b'"CBRANCH"' in l or b'"CALL"' in l or needle in l:
        x=json.loads(l); _,_,f,ops=x
        if inside: rows[p]=x
        for op,_,ins in ops:
            if op in ('BRANCH','CBRANCH','CALL') and ins[0][0]=='ram' and A<=ins[0][1]<Z:
                (inner if inside else direct).append((p,ins[0][1],op))
        if needle in l: slotrefs.append((p,f,raw(p,n).hex()))
assert lowend<=texthi
if lowend<texthi: capture_gap(lowend,texthi)
for s,lo,v,r,o,flags in sections:
    block=img[o:o+r]; pat=re.compile(rb'(?=(.[\x3e-\x41]\x62\x00))',re.S)
    for m in pat.finditer(block):
        word=int.from_bytes(m[1],'little');
        if A<=word<Z: words.append((lo+m.start(), word,s))
    for m in re.finditer(re.escape(struct.pack('<I',slot)),block): refs.append((lo+m.start(),s))
print('direct arrivals',[(hex(a),hex(b),c) for a,b,c in direct]); print('gap bytes checked:',gapbytes,'gap arrivals:',[(hex(a),hex(b)) for a,b in gap]); print('absolute words, including overlaps:',[(hex(a),hex(b),s) for a,b,s in words]); print('literal IAT VAs in raw sections:',[(hex(a),s) for a,s in refs]); print('listing rows referring to slot:',[(hex(p),f,r) for p,f,r in slotrefs]); print('local edges:',[(hex(a),hex(b),s) for a,b,s in inner]);
assert rows.keys()==local.keys() and sum(x[1] for x in rows.values())==Z-A
print('owner instructions',len(rows),'owner bytes',Z-A,'contiguous raw sha',SH(raw(A,Z-A)))
# Complete relevant lifetime under the *architectural selector* and under W18 terminal-stop edges.
# This is symbolic graph reachability only; no evaluation of operands, memory, predicates or PC effects.
graph={}
for p,(_,n,f,ops) in rows.items():
    targets=[ins[0][1] for op,_,ins in ops if op in ('CBRANCH','BRANCH') and ins[0][0]=='ram']
    if ops[-1][0] not in ('RETURN','BRANCH','BRANCHIND'): targets.append(p+n)
    assert all(t in rows for t in targets); graph[p]=targets
assert not [p for p,x in rows.items() if any(o=='BRANCHIND' for o,_,_ in x[3])]

def walk(stops):
    seen=set(); todo=[B]; terminals=[]; events=[]
    while todo:
        p=todo.pop()
        if p in seen: continue
        seen.add(p); _,n,f,ops=rows[p]
        t=[(i,op,('out' if iout else 'in'),v[1],v[2]) for i,(op,out,ins) in enumerate(ops) for iout,v in [(True,out),*((False,y) for y in ins)] if v and v[0]=='register' and v[1]<16 and 12<v[1]+v[2]]
        if t or f=='CALL': events.append((hex(p),f,raw(p,n).hex(),local[p][-1].decode(),t))
        if stops and p not in (B,U) and local[p][3]==b'stop': terminals.append((hex(p),'W18-stop')); continue
        if p==K: assert raw(p,n)==b'3\xdb' and f=='XOR'; terminals.append((hex(p),'kill'));continue
        todo.extend(graph[p])
    print('scope after granting just first site' if stops else 'beyond stops, structural only',len(seen),'terminals',sorted(terminals),'overlap/call events',sorted(events)); return seen
u=walk(False); short=walk(True)
for p in sorted(rows):
    if p not in u: continue
    _,n,f,ops=rows[p]
    if p<=0x623e6a or p in (0x623eec,0x623ef7,0x623efd,0x623eff,V,0x623f02,0x623f04,0x623f07,0x623f09,K):
        print(f'{p:#x}',raw(p,n).hex(),f,local[p][3].decode(),'predecessors',[hex(k) for k,ps in graph.items() if p in ps]);
for p in (B,U,V,K): print('typed',hex(p),json.dumps(rows[p],separators=(',',':')))
print('hash W18 check_seals.py',SH((G.parent/'source/tools/lift/whole/check_seals.py').read_bytes()))
