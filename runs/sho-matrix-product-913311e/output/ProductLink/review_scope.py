"""Independent positive readback of W35 negative-role receipts. Reads peer files as data only."""
from array import array
from collections import Counter,deque
import csv
from functools import lru_cache
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

ROOT=Path(sys.argv[1]); OUT=Path(__file__).resolve().parent.parent/'ProductScope'
W32='runs/sho-matrix-data-913311e'; W34='runs/sho-switch-data-913311e'; W22='runs/sho-script-owners-913311e'
BASE=0x400000; LO=0x401000; END=0x8a37f7; U=struct.Struct('<I'); I=struct.Struct('<i')

def need(t,msg):
    if not t: raise ValueError(msg)
def sha(raw): return hashlib.sha256(raw).hexdigest()
def sealed(path, pin):
    data=path.read_bytes(); need(sha(data)==pin,str(path)); return data
def rows(data): return list(csv.DictReader(io.StringIO(data.decode('ascii')),delimiter='\t'))
def hx(s): return int(s,16) if s else 0

image=sealed(ROOT/'Storm Hawks Sky Race/dev/game/sho.exe','9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
targets={0x696cac:(0x8a495c,'matrix_product'),0x696cd6:(0x8a49d8,'normal_product')}
physical={}
for match in re.finditer(b'\xe8',memoryview(image)[LO-BASE:END-BASE-4]):
    src=LO+match.start(); dst=src+5+I.unpack_from(image,src-BASE+1)[0]
    if dst in targets: physical[src]=dst
need(Counter(physical.values())=={0x696cac:211,0x696cd6:84},'raw E8 inventory')
keys=('veto','paths','matched','ingress','mixed','address_roots','return_gaps')
records={}; witness={}; pins={}
for k in keys:
    a=(OUT/f'w32/{k}.tsv').read_bytes(); b=(OUT/f'w34/{k}.tsv').read_bytes()
    need(a==b, f'{k}: unexplained W34 receipt difference');records[k]=rows(a);pins[k]=sha(a)
candidates={hx(r['pc']):r for r in records['veto']}
need(len(candidates)==len(records['veto']) and candidates.keys()==physical.keys(),'physical completeness')
clean={pc for pc,v in candidates.items() if v['veto']=='none-observed-NOT-authority'}
need(clean=={0x50cd7f,0x50cd94,0x510f81,0x5693a1,0x58a414,0x58a564,0x59dfaa,0x5e86c0,0x5e86f9,0x5e8726,0x5f3e84},'scope residual identities')
# Mixed materialization sources may be owned constants that are not packet contacts.
typed_needed={hx(r['source']) for r in records['ingress'] if r['kind'].startswith('typed.')} | {hx(r['materialization']) for r in records['mixed'] if r['kind'].startswith('typed.')}
stem='export/indexed/sho.text.jsonl.gz'; raw=sealed(ROOT/W22/stem,'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
for band in rows(sealed(ROOT/W22/(stem+'.tsv'),'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')):
    needed={p for p in typed_needed if (p&~65535)==hx(band['band_va'])}
    if needed:
        lo=int(band['file_offset']);n=int(band['compressed_bytes'])
        for line in gzip.decompress(raw[lo:lo+n]).splitlines():
            p=int(line[1:line.index(b',')]);
            if p in needed: witness[p]=json.loads(line)
need(witness.keys()==typed_needed,'typed evidence absent')
def material(src,dst,kind):
    if kind=='file.le32': need(U.unpack_from(image,src)[0]==dst,'LE32'); return
    form,ops=witness[src][2:]
    if kind=='typed.FIP': need(src==dst and form.startswith('F') and ['COPY',['register',0x10ac,4],[['const',src,4]]] in ops,'FIP');return
    need(any(tag==kind[6:] and any(arg and arg[0] in ('const','ram') and arg[1]==dst for arg in ins) for tag,out,ins in ops),f'{kind}: {src:#x}->{dst:#x}')

def verify(label,base,site_sha,cat_sha):
    gen=ROOT/base/'generated'; cat=json.loads(sealed(gen/'generated.json',cat_sha)); ledger=sealed(gen/'sites.tsv',site_sha)
    home=array('I',[0])*(END+1); step=bytearray(END+1); target={};ret=set(); call={}; seen=set(); found={}; shaped={}; starts=set(); ranges=set()
    tracked={hx(r['source']) for r in records['ingress'] if r['kind'].startswith('ledger.')}
    blocks=sealed(gen/'program.cpp',cat['files']['program.cpp'])
    for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::[^\n]+)?\},$',blocks,re.M):
        call[hx(m[1])]=hx(m[2]),hx(m[3])
    need(len(call)==61385,'call edge count')
    for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+),&\w+\},$',blocks,re.M): starts.add(hx(m[1]))
    for row in rows(sealed(gen/'functions.tsv',cat['files']['functions.tsv'])):
        for rng in row['inclusive_ranges'].split(';'): ranges.add(hx(rng.split('-')[0]))
    cases={}; sw=records.get('switch',[])
    if label=='w34':
        sw=rows(sealed(gen/'switches.tsv','f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'))
        observed=rows((OUT/'w34/switch.tsv').read_bytes());need(len(sw)==len(observed)==2,'switch count')
        for x,r in zip(sw,observed,strict=True):
            cases[hx(x['pc'])]=list(map(hx,x['targets'].split(',')))
            need(r=={'pc':x['pc'],'owner':x['owner'],'default':x['default'],'arms':x['targets'].replace(',',';'),'fallthrough':'False'},'unqualified W34 arm')
    else: need(not rows((OUT/'w32/switch.tsv').read_bytes()),'switch on W32')
    lines=io.BytesIO(ledger);next(lines)
    for line in lines:
        addr,n,ops,owner,form,kind,edge,why=line[:-1].split(b'\t'); p=hx(addr); width=int(n); w=hx(owner); t=hx(edge);home[p]=w
        if p in tracked: shaped[p]=t,p+width,form
        if p in physical:
            need((width,form,kind,t,why)==(5,b'CALL',b'stop',physical[p],b'call-thunk'),'eligible form');found[p]=w
        if not w: continue
        if kind==b'ret': ret.add(p)
        if kind not in (b'stop',b'ret') and form!=b'JMP':step[p]=width
        if kind in (b'call',b'initializer',b'branch') and t: target[p]=t
        if kind==b'switch':need(p in cases and kind==b'switch' and not t and form==b'JMP','switch form'); seen.add(p)
    need(seen==cases.keys() and physical.keys()-found.keys()=={0x81f6f7,0x65bbee},'orphan/gap or switch mismatch')
    need(Counter(physical[p] for p,w in found.items() if not w)=={0x696cac:4},'unowned set')
    for p,r in candidates.items():
        t=physical[p];s,name=targets[t];need((hx(r['owner']),hx(r['resume']),hx(r['target']),hx(r['slot']),r['service'])==(found.get(p,0),p+5,t,s,name),'veto identity')
        need(image[t-BASE:t-BASE+6]==b'\xff\x25'+U.pack(s),'thunk')
    for r in records['ingress']:
        p,src,dst=map(hx,(r['pc'],r['source'],r['destination']));kind=r['kind']
        if kind=='file.le32' or kind.startswith('typed.'): material(src,dst,kind)
        elif kind.startswith('relative.'):
            i=src-BASE;op=image[i];n=6 if op==15 else 5 if op in (232,233) else 2
            d=0 if 'resume' in kind else int.from_bytes(image[i+(2 if op==15 else 1):i+n],'little',signed=True)
            need((src+n+d)&0xffffffff==dst,'relative edge')
        elif kind.startswith('published.'):need(call[src][kind=='published.resume']==dst,'call edge')
        elif kind=='ledger.resume':need(shaped[src][1:]==(dst,b'CALL'),'resume')
        elif kind=='ledger.target':need(shaped[src][0]==dst,'target')
        elif kind=='dispatch.start':need(dst in starts,'block boundary')
        elif kind=='export.range':need(dst in ranges,'export range start')
        else:raise ValueError(kind)
        if r['disposition']=='veto':need('ingress:'+kind in candidates[p]['veto'],'lost ingress veto')
        if r['disposition'].startswith('REP-'):
            need(image[src-BASE:src-BASE+2]==b'\xf3\xa5' and target[src]==src and step[src]==2 and
                 dst==src+(2 if r['disposition']=='REP-own-exit' else 0),'unbound REP-self/exit')
    for r in records['mixed']:
        p,w,src,dst=map(hx,(r['pc'],r['owner'],r['materialization'],r['destination']));material(src,dst,r['kind'])
        need(w==home[p] and all(call[hx(c)][0]==w for c in r['published_callers'].split(';') if c),'foreign mixed caller')
    for r in records['address_roots']:material(hx(r['materialization']),hx(r['root']),r['kind'])
    overlay={p for p in physical if home[p] and home[p+5]==home[p]}
    def outgoing(p,projected,match=False):
        t=target.get(p)
        if t and not (match and p in call):yield t
        if p in cases:yield from cases[p]
        n=5 if projected and p in overlay else step[p]
        if n and home[p+n]==home[p]:yield p+n
    def crossing(p,t):return p in overlay or p in cases or home[p]!=home[t]
    @lru_cache(maxsize=256)
    def local_dist(a,proj,match):
        q=deque([a]);d={a:0}
        while q:
            p=q.popleft()
            for t in outgoing(p,proj,match):
                if not match and crossing(p,t): continue
                if t not in d:d[t]=d[p]+1;q.append(t)
        return d
    for row in records['paths']:
        proj=row['phase']=='projected';a,b=hx(row['first']),hx(row['last']); dist=1;at=a
        for item in filter(None,row['crossings'].split(';')):
            s,t=map(hx,item.split('>'));need(crossing(s,t) and t in outgoing(s,proj),'invented crossing '+item)
            dist+=local_dist(at,proj,False)[s]+1;at=t
        dist+=local_dist(at,proj,False)[b];need(dist==int(row['labels']),'unattested graph distance: '+str(row))
        need(row['direction']+':'+row['role'] in candidates[hx(row['pc'])]['veto'],'path missing from veto')
    for row in records['matched']:
        chain=list(map(hx,row['issuer_chain'].split(';')));site=hx(row['nested_site']);end=hx(row['return_witness']);t,z=call[chain[-1]]
        need((t,z)==(hx(row['published_target']),hx(row['own_resume'])) and site==(chain[-2] if len(chain)>1 else hx(row['pc'])),'issuer sequence')
        need(site in local_dist(t,True,True) and end in ret and end in local_dist((call[site][1] if site in call else site+5),True,True),'issuer/RET identity')
    # Independent opposite-direction test: start at *all* ordinary published
    # targets and take the local closure (no nested call-target arcs). None
    # may reach a claimed unanchored site's instruction. No guessed RET edge.
    by_target={}
    for c,(t,z) in call.items(): by_target.setdefault(t,set()).add(c)
    anchored=bytearray(END+1); queue=deque(by_target)
    for p in queue: anchored[p]=1
    while queue:
        p=queue.popleft()
        for t in outgoing(p,True,True):
            if not anchored[t]:anchored[t]=1;queue.append(t)
    for r in records['return_gaps']:
        p,site,w=map(hx,(r['pc'],r['nested_site'],r['owner']));chain=list(map(hx,filter(None,r['issuer_chain'].split(';'))))
        need(site==(chain[-1] if chain else p) and home[site]==w and not anchored[site],'actually anchored return')
        start=call[site][1] if site in call else site+5
        rs=set(map(hx,r['unanchored_returns'].split(';'))); parents=set(map(hx,filter(None,r['entry_callers_NOT_matches'].split(';'))))
        need(rs and rs==ret.intersection(local_dist(start,True,True)) and parents==by_target.get(w,set()),'unwitnessed return gap')
        need(('return:cut-before-site' if parents else 'return:no-published-parent') in candidates[p]['veto'],'unanchored RET did not veto')
    return dict(label=label,physical=len(physical),listed=len(found),owned=len(overlay),retained_clean=len(clean),
                files=pins,typed_sources=len(typed_needed),counts={k:len(v) for k,v in records.items()},switch_edges=sum(map(len,cases.values())))

profiles=[('w32',W32,'0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e','4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'),
          ('w34',W34,'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc','0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190')]
print(json.dumps([verify(*profile) for profile in profiles],indent=2,sort_keys=True))
