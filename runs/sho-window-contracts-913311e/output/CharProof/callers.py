"""Static call-window / literal extent join against the pinned W17 indexed listing, W18 and inert PE.
No guest operation or embedded code is run. Emit only addresses, sizes, selector identities and SHA256s.
"""
import csv,gzip,hashlib,io,json,struct
from bisect import bisect_right
from collections import defaultdict,Counter
from pathlib import Path
R=Path('C:/Users/z/fun/Storm-Hawks-Skyrace'); W=Path('C:/Users/z/AppData/Local/Temp/sho-window-contracts-913311e'); P=W/'output/CharProof'; X=R/'runs/sho-shutdown-913311e/export'; G=R/'runs/sho-lifetime-913311e/generated'
H=lambda b:hashlib.sha256(b).hexdigest(); x=hex
img=(R/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes(); lpath=X/'indexed/sho.text.jsonl.gz'; assert H(img)=='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'; assert H(lpath.read_bytes())=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'; sit=(G/'sites.tsv').read_bytes(); assert H(sit)=='3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806'
base=0x400000; owner=0x623e00; mod=(G/'image_data.json').read_bytes(); assert H(mod)==json.loads((G/'generated.json').read_bytes())['files']['image_data.json']; ro=next(s for s in json.loads(mod)['sections'] if s['name']=='.rdata'); begin=int(ro['va'],16); end=begin+ro['initialized_bytes']; assert ro['rights']=='read'; pe=struct.unpack_from('<I',img,60)[0]; n=struct.unpack_from('<H',img,pe+6)[0]; st=pe+24+struct.unpack_from('<H',img,pe+20)[0]; section={}
for k in range(n):
    p=st+40*k; v,rva,r,o=struct.unpack_from('<4I',img,p+8); section[img[p:p+8].split(b'\0')[0].decode()] = (base+rva,v,r,o)
assert section['.rdata'][:2]==(begin,end-begin)
slines=sit.splitlines(); calls={}; labels={}
# Save only candidate near-call windows and the no-immediate RET helper body.
for l in slines[1:]:
    if b'\t0x623e00\t' in l and b'\tcall\t0x623e00\t' in l:
        v,n,ops,own,f,kind,t,rea=l.split(b'\t'); calls[int(v,16)]=int(own,16)
for l in slines[1:]:
    if b'\t0x6233b0\t' in l and l.split(b'\t')[3]==b'0x6233b0':
        v,n,ops,own,f,kind,t,rea=l.split(b'\t'); labels[int(v,16)]=l.decode()
stib=defaultdict(list); pcsets=defaultdict(set); external=set()
for u,own in calls.items(): pcsets[u&~65535].update(range(max(own,u-2048),u+6))
pcsets[0x620000].update(labels)
for l in slines[1:]:
    v,n,ops,own,f,kind,t,reason=l.split(b'\t');
    if t:
        tv=int(t,16)
        if tv in pcsets.get(tv&~65535,()): external.add((int(v,16),tv,kind.decode()))
del slines
rows={}; idx=list(csv.DictReader(lpath.with_suffix('.gz.tsv').open(),delimiter='\t'))
with lpath.open('rb') as fl:
    for band in idx:
        b=int(band['band_va'],16); pcs=pcsets.get(b)
        if not pcs: continue
        fl.seek(int(band['file_offset']))
        for l in gzip.decompress(fl.read(int(band['compressed_bytes']))).splitlines():
            p=int(l[1:l.index(b',')]);
            if p in pcs:rows[p]=json.loads(l)
loc=sorted(rows); pos={q:i for i,q in enumerate(loc)}
def raw(q,n):
    start,_,_,off=section['.text']; k=q-start+off; return img[k:k+n]

def push_source(row):
    p,n,f,ops=row; assert f=='PUSH' and len(ops)==3
    c,t,inp=ops[0]; s=inp[0]; assert c=='COPY' and t[0]=='unique' and s[2]==t[2]==4 and len(inp)==1 and ops[1]==['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]] and ops[2]==['STORE',None,[['space','ram',0],['register',16,4],t]]
    return s

def direct(row,goal):
    p,n,f,ops=row
    return f=='CALL' and n==5 and raw(p,n) == b'\xe8'+struct.pack('<i',goal-(p+5)) and ops[-1]==['CALL',None,[['ram',goal,4]]]

items=[]
for u,own in sorted(calls.items()):
    i=pos[u]; assert direct(rows[u],owner); item={'source_owner':x(own),'call':x(u),'resume':x(u+5)}
    if own==owner:
        item.update(status='held: recursive c_str() result from stopped call',push=x(0x623ed6));items.append(item);continue
    saved=rows[u-1]; helper=rows[u-6]; assert direct(helper,0x6233b0); assert raw(u-1,1)==b'\x50' and push_source(saved)==['register',0,4]
    pushes=[]; w=[]
    for q in reversed(loc[:i-2]):
        if q<own:break
        row=rows[q]; _,n,f,ops=row
        if w and q+n!=w[-1]:break
        if f in ('PUSH',): pushes.append((q, push_source(row)))
        w.append(q)
        if len(pushes)==2:break
    assert len(pushes)==2; (obj,src1),(lit,src2)=pushes; assert lit>=own
    extent=None
    if src2[0]=='const' and begin<=src2[1]<end and raw(lit,5)==b'\x68'+struct.pack('<I',src2[1]):
        va=src2[1]; k=section['.rdata'][3]+va-begin; nul=img.index(0,k,section['.rdata'][3]+ro['initialized_bytes']); extent=nul-k+1; assert extent>0
        item.update(literal=x(va),size=extent,raw_offset=x(k),literal_sha256=H(img[k:nul+1]),slash_count=img[k:nul].count(b'/'))
    before=[(x(q), rows[q][2]) for q in w if rows[q][2] in ('CALL','RET') or rows[q][2].startswith('J')]
    arriving=[(x(a),x(b),c) for a,b,c in sorted(external) if lit<b<=u and (a<lit or a>u)]
    item.update(helper_call=x(u-6),arg0_push=x(u-1),arg1_push=x(obj),arg2_push=x(lit),window_sha256=H(raw(lit,u+5-lit)),pre_helper_controls=before,arrivals_past_push=arriving,window_size=u+5-lit)
    # List stores/redefinitions only; not a proof of absence of overwrites.
    item['pre_helper_writes']=[(x(q),raw(q,rows[q][1]).hex(),[y[0] for y in rows[q][3] if y[0]=='STORE' or y[1] and y[1][0]=='ram']) for q in reversed(w) if rows[q][2]!='PUSH' and any(y[0]=='STORE' or y[1] and y[1][0]=='ram' for y in rows[q][3])]
    item['status']='candidate: actual caller/argument/RO extent/return provenance required' if extent is not None else 'held: nonliteral or unbacked'; items.append(item)
print('external',len(items)-1,'distinct literals',len({j['literal'] for j in items if 'literal' in j}),'recursions',sum('recursive' in j['status'] for j in items)); print('helper 6233b0 signatures/calls:',[r for r in labels.values() if '\tret\t' in r or '\tcall\t' in r]); print('aliases',dict(Counter(j.get('literal','--') for j in items))); print('window issues:',[(j['call'],j['pre_helper_controls'],j['arrivals_past_push']) for j in items if j.get('pre_helper_controls') or j.get('arrivals_past_push')]); print('range',[(j['call'],j.get('arg2_push'),j.get('literal'),j.get('size'),j.get('slash_count')) for j in items]);
out={'sha256':{'client':H(img),'functions':H((X/'functions.tsv').read_bytes()),'listing':H(lpath.read_bytes()),'sites':H(sit),'image_data':H(mod)},'arg':'entry_esp+0xc; pointer arg2, not first stack argument to the outer routine','calls':items}
(P/'callers.json').write_text(json.dumps(out,indent=2)+'\n',encoding='utf-8',newline='\n')
