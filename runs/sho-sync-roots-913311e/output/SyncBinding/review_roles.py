"""Independent static cross-check of SyncRoles' cut, with hostile invented role metadata."""
from pathlib import Path
from types import SimpleNamespace
from collections import Counter
import csv
import hashlib
import io
import json
import runpy
import struct
import sys

HERE=Path(__file__).resolve().parent
S=SimpleNamespace(**runpy.run_path(str(HERE/'tools/lift/whole/sync_link.py')))
V=HERE.parent/'SyncRoles/tools/lift/check_sync_roles.py'
if len(sys.argv)!=2: raise SystemExit('usage: review_roles.py REVIEWED_PEER_SHA256')
R=S.trusted(V,sys.argv[1])
root=Path.cwd(); base=root/S.W34; gen=base/'generated'; h=S.trusted(root/S.MHELP,S.M_SHA)
cat=h.obj(S.pin(gen/'generated.json',S.CATALOG)); idx=h.obj(S.pin(base/'INDEX.json',S.INDEX))
image=S.pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',h.CLIENT)
exe=h.PE(image,False)
functions={int(r['entry_va'],16):r for r in csv.DictReader(io.StringIO(S.pin(root/R.W22/'export/functions.tsv',R.EXPORT).decode('utf8')),delimiter='\t')}
ledger=list(csv.DictReader(io.StringIO(S.pin(base/'checks/constructors.tsv',S.CTORS).decode('ascii')),delimiter='\t'))
roles,cut=R.roots(image,ledger,functions)
assert S.selection(R.HEADER+b''.join(r.record() for r in roles))==list(S.CEILING)
services=S.ledger(S.pin(gen/'services.tsv',cat['files']['services.tsv']))
assert len(R.history(root,roles,services))==17
# Search each exact four-byte value (not a byte-prefix regex) at all raw
# alignments and convert its file offset through the actual section mapping.
pe=struct.unpack_from('<I',image,60)[0]; sec=pe+24+struct.unpack_from('<H',image,pe+20)[0]
segments=[(0,0,struct.unpack_from('<I',image,pe+84)[0])]
for i in range(struct.unpack_from('<H',image,pe+6)[0]):
    va,n,off=struct.unpack_from('<III',image,sec+40*i+12);segments.append((off,va,n))
slots={R.TABLE+4*r.index+j for r in roles for j in range(4)}
cells={r.cell+j for r in roles for j in range(4)}
links={}; data={}
for value in set(cut)|slots|cells:
    literal=struct.pack('<I',value)
    for off,va,n in segments:
        pos=image.find(literal,off,off+n)
        while pos>=0:
            source=exe.base+va+pos-off
            (data if value in cells else links)[source]=value
            pos=image.find(literal,pos+1,off+n)
assert links=={R.TABLE+4*r.index:r.owner for r in roles}|{r.pc+7:r.exit for r in roles}
peer_data,short=R.addresses(image,roles,cut)
assert data==peer_data and len(data)==29
sites=S.pin(gen/'sites.tsv',S.SITES); rows={}; incoming=[]; returns=[]; branches={}
for raw in io.BytesIO(sites):
    if raw.startswith(b'va\t'):continue
    p,n,_,o,m,k,t,why=raw[:-1].split(b'\t');pc=int(p,16);size=int(n);owner=int(o,16) if o else 0;target=int(t,16) if t else 0
    if target in cut: incoming.append((pc,target,k));branches[pc]=target
    if pc+size in cut and cut.get(pc)!=cut[pc+size]:returns.append((pc,m,k))
    if pc in cut or 0x694bed<=pc<=0x695800 or 0x88e820<=pc<0x88e860 or 0x72a740<=pc<0x72ac10:
        rows[pc]=R.Site(size,owner,m.decode(),k.decode(),target,why.decode())
expected={x.exit+j:x.exit+k for x in roles if x.service==S.MUTEX for j,k in ((7,39),(36,16))}
assert branches==expected and all(k==b'branch' for _,_,k in incoming) and returns==[(0x89a34f,b'RET',b'ret')]
for pc,target in expected.items(): assert short[pc]==target
R.mandatory(rows)
side=S.pin(gen/'switches.tsv',S.SWITCHES); cases=R.switches(side); islands=R.islands(rows,side,cases,image)
for r in roles:
    assert set(R.closure(image,rows,r))=={hex(r.close)}|({hex(r.exit+19)} if r.service==S.MUTEX else set())

def denied(op):
    try: op()
    except (ValueError,KeyError):return
    raise AssertionError('invented bypass accepted')

Site=R.Site
invent={10:Site(2,10,'JMP','switch'),12:Site(2,10,'CALL','service'),14:Site(2,10,'MOV','stop',0,'held')}
assert R.cut(invent,10,[10],{10:(14,)},{14:'held'})=={10,14}
denied(lambda:R.cut(invent,10,[10],{10:(12,14)},{14:'held'}))
denied(lambda:R.cut(invent,10,[10],{10:(10,14)},{14:'held'}))
denied(lambda:R.arrival(30,2,30,b'call',10,{10:10},{}))
denied(lambda:R.arrival(8,2,8,b'native',0,{10:10},{}))
denied(lambda:R.arrival(12,2,10,b'branch',10,{12:10,10:10},{}))
print(json.dumps({'reviewed':S.digest(V),'roles':len(roles),'protected_bytes':len(cut),'raw_code_references':{hex(a):hex(v) for a,v in sorted(links.items())},'cell_operands':len(data),'incoming':{hex(a):hex(v) for a,v in sorted(branches.items())},'adjacent_ret':hex(returns[0][0]),'islands':islands,'synthetic_negative_controls':5,'authority':'none'},indent=2))
