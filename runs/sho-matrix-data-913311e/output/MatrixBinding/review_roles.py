"""Verify peer role receipts with independent positive evidence, no imports from the peer."""
from array import array
from collections import deque
from pathlib import Path
import csv
import gzip
import hashlib
import json
import re
import struct
import sys

root = Path(sys.argv[1]); here = Path(__file__).resolve().parent
peer = here.parent/'MatrixRoles'
image = (root/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
U = struct.Struct('<I')

def need(cond, why):
    if not cond:
        raise ValueError(why)

def sha(data): return hashlib.sha256(data).hexdigest()
def hx(s): return int(s,16) if s else 0
def rows(path):
    with path.open(encoding='ascii',newline='') as f:
        return list(csv.DictReader(f,delimiter='\t'))

def site_rows(label, binding):
    gen = root/binding['baseline']/'generated'
    need(sha((gen/'sites.tsv').read_bytes()) == binding['sites'], 'sites pin')
    proof = json.loads((here/f'pre-{label}.json').read_bytes())
    need(proof['baseline_index'] == binding['index'] and proof['baseline_catalog'] == binding['catalog'] and
         proof['baseline']['pe_sha256'] == binding['linked'] and proof['baseline']['map_sha256'] == binding['map'] and
         proof['projection_sha256']['services.tsv'] == binding['projected_services'] and
         proof['projection_sha256']['sites.tsv'] == binding['projected_sites'] and proof['projected_permits_sha256'] == binding['rule_sha256'] and
         all(binding['physical_stops'][pc] == va for pc,va in proof['baseline']['selected'].items()), 'physical projections')
    size = 0x8a5000
    fall = bytearray(size); owner = array('I',[0])*size
    arcs = {}; ret = set(); inventory = {}; contacts = {}
    sources = {hx(r['source']) for r in ingress if r['kind'].startswith('ledger.')}
    with (gen/'sites.tsv').open('rb') as f:
        next(f)
        for line in f:
            pc,n,ops,home,form,k,t,why = line[:-1].split(b'\t'); p = hx(pc); n = int(n); w = hx(home)
            owner[p] = w
            if p in physical:
                inventory[p] = w
                need((n,k,hx(t),why) == (5,b'stop',physical[p],b'call-thunk'),'E8 row')
            if p in sources: contacts[p] = (hx(t),p+n,form)
            if not w: continue
            if k == b'ret': ret.add(p)
            if k in (b'call',b'initializer',b'branch') and t: arcs[p] = hx(t)
            if k not in (b'stop',b'ret') and form != b'JMP': fall[p] = n
    need(physical.keys()-inventory.keys() == {0x6600de,0x6601be}, 'gaps')
    need({p for p,w in inventory.items() if not w} == {0x6c2511,0x6c25de,0x7fa7bc},'orphans')
    for p,row in candidates.items():
        need(inventory.get(p,0) == hx(row['owner']) and physical[p] == hx(row['target']) and
             hx(row['resume']) == p+5 and image[physical[p]-0x400000:physical[p]-0x400000+6] == b'\xff\x25'+U.pack(hx(row['slot'])), 'tuple')
    published = {}
    for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::[^\n]+)?\},$',(gen/'program.cpp').read_bytes(),re.M):
        published[hx(m[1])] = (hx(m[2]),hx(m[3]))
    need(len(published) == 61385,'dispatch edges')
    for row in matched:
        issuer = hx(row['issuer_chain'].split(';')[-1]); witness = hx(row['return_witness'])
        need(published[issuer] == (hx(row['published_target']),hx(row['own_resume'])) and witness in ret, 'wrong matched issuer')
    for r in ingress:
        src,dst,k = hx(r['source']),hx(r['destination']),r['kind']
        if k.startswith('published.'): need(published[src][k=='published.resume'] == dst,k)
        if k == 'ledger.resume': need(contacts[src][1:] == (dst,b'CALL'),k)
        if k == 'ledger.target': need(contacts[src][0] == dst,k)
    # Shortest-path certificates over static labels only. Require every reported
    # owner crossing in order; not a model of stack contents, values or transfers.
    for r in paths:
        a,b = hx(r['first']),hx(r['last']); n = int(r['labels'])
        crossing = [tuple(map(hx,x.split('>'))) for x in r['crossings'].split(';') if x]
        overlay = physical if r['phase']=='projected' else {}
        todo = deque([(a,1,0)]); seen = {(a,0)}
        while todo:
            p,d,i = todo.popleft()
            if p == b and i == len(crossing): break
            if d >= n: continue
            z = p+(5 if p in overlay else fall[p]); q = arcs.get(p,0)
            for t in (z if z != p and owner[z] == owner[p] else 0,q):
                if not t: continue
                j = i
                if owner[p] != owner[t] or p in overlay:
                    if i == len(crossing) or crossing[i] != (p,t): continue
                    j += 1
                if (t,j) not in seen:
                    seen.add((t,j)); todo.append((t,d+1,j))
        else: raise ValueError(r)
        need(d == n, 'distance')
    print(label,'physical projection +',len(paths),'positive path lengths with ordered crossings;',len(matched),'matched issuer/RET identities')

need(sha(image)=='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd','image pin')
physical = {}
for m in re.finditer(b'\xe8',image[4096:4096+4859895-4]):
    i = m.start()+4096; target = i+0x400005+struct.unpack_from('<i',image,i+1)[0]
    if target in (0x696cfa,0x696d18,0x696d0c): physical[i+0x400000] = target
for name in ('veto','ingress','paths','matched','additional_veto'):
    need((peer/f'w30/{name}.tsv').read_bytes() == (peer/f'w31/{name}.tsv').read_bytes(),name)
candidates = {hx(row['pc']):row for row in rows(peer/'w31/veto.tsv')}
need(len(physical)==45 and physical.keys()==candidates.keys(),'physical candidates')
paths = rows(peer/'w31/paths.tsv'); matched = rows(peer/'w31/matched.tsv'); ingress = rows(peer/'w31/ingress.tsv')
clean = {p for p,r in candidates.items() if r['veto']=='none-observed-NOT-authority'}
need(len(clean)==10 and clean-{hx(r['pc']) for r in rows(peer/'w31/additional_veto.tsv')} == {hx(r['pc']) for r in rows(here/'review.tsv')},'intersection')
typed = {}; typed_needed = {hx(r['source']) for r in ingress if r['kind'].startswith('typed.')}
stem = root/'runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz'
raw = stem.read_bytes(); need(sha(raw)=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','typed pin')
for r in rows(Path(str(stem)+'.tsv')):
    pcset = {p for p in typed_needed if p & ~65535 == hx(r['band_va'])}
    if not pcset: continue
    off = int(r['file_offset']); segment = gzip.decompress(raw[off:off+int(r['compressed_bytes'])])
    for line in segment.splitlines():
        p = int(line[1:line.index(b',')])
        if p in pcset: typed[p] = json.loads(line)
for r in ingress:
    p,s,t,k = hx(r['pc']),hx(r['source']),hx(r['destination']),r['kind']
    if k == 'file.le32': need(U.unpack_from(image,s)[0]==t and p not in clean,'literal')
    if k.startswith('relative.'):
        i = s-0x400000; op = image[i]; width = 6 if op==15 else 5 if op in (232,233) else 2
        delta = 0 if 'resume' in k else int.from_bytes(image[i+(2 if op==15 else 1):i+width],'little',signed=True)
        need((s+width+delta)&0xffffffff == t,k)
    if k.startswith('typed.'):
        form,ops = typed[s][2:]
        if k == 'typed.FIP': need(t==s and form.startswith('F') and ['COPY',['register',4268,4],[['const',s,4]]] in ops,k)
        else: need(any(op==k[6:] and any(v and v[0] in ('const','ram') and v[1]==t for v in args) for op,out,args in ops),k)
    if r['disposition']=='veto': need('ingress:'+k in candidates[p]['veto'], 'missing hold')
print('45 E8, 43 listed, 40 owned, 10 role-only, 8 intersection;',len(ingress),'ingress receipts;',len(typed),'typed sources')
for label,binding in zip(('w30','w31'),json.loads((peer/'binding_evidence.json').read_bytes()),strict=True):
    site_rows(label,binding)
