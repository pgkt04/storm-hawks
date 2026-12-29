"""Independent narrow review of MatrixBinding's two *predecessor* projections.
Scans sealed host files as inert bytes. Emits a receipt, not an allowlist or an RVA grant.
"""
import argparse
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

W30='runs/sho-aligned-storage-913311e'; W31='runs/sho-mutex-issuance-913311e'
PINS={W30:'b925dbc665976284da6d7d22688fad11e0a07ff64a622443691a4fe81b3793fe', W31:'0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'}
EIGHT='77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'
SOURCE={0x49facb:(0x49fab3,bytes.fromhex('8d54241c'),0x20,0),0x502cb1:(0x502ca0,bytes.fromhex('8d4c241c'),0x20,0),
        0x528771:(0x52875d,bytes.fromhex('8d54241c'),0x20,0),0x528f2b:(0x528f1c,bytes.fromhex('8d8c249c000000'),0xa0,0),
        0x528fbe:(0x528fb6,bytes.fromhex('8d44245c'),0x60,0),0x5b42e6:(0x5b42da,bytes.fromhex('8d4c245c'),0x60,0),
        0x5e89e8:(0x5e89e0,bytes.fromhex('8d442450'),0x58,0x58),0x60dd8b:(0x60dd83,bytes.fromhex('8d542410'),0x18,0x18)}

def need(ok,why):
    if not ok: raise ValueError(why)

def sha(b): return hashlib.sha256(b).hexdigest()
def pin(p,d):
    b=p.read_bytes(); need(sha(b)==d,'seal: '+str(p)); return b

def review(root,approval,digest,version):
    w=root/version; idx=json.loads(pin(w/'INDEX.json',PINS[version])); seals=idx['integrity']; src=idx['source_snapshot']
    meta=json.loads(pin(w/'generated/generated.json',seals['generated/generated.json']));image=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',meta['inputs']['client'])
    def g(k): return pin(w/'generated'/k,meta['files'][k])
    sig=pin(w/'source/tools/lift/whole/service.hpp',src['tools/lift/whole/service.hpp']); names=[k.strip() for k in sig.split(b'enum class Service {')[1].split(b'};')[0].split(b',')]
    names += [b'matrix_translation',b'matrix_scaling',b'matrix_transpose']; permits=pin(approval,digest); need(digest==EIGHT,'review is for one signed projection only')
    rows=list(csv.DictReader(io.StringIO(permits.decode()),delimiter='\t')); sites=g('sites.tsv'); svc=g('services.tsv').splitlines(keepends=True); additions=[]; rules=bytearray()
    candidates={int(m[1],16) for m in re.finditer(rb'(?m)^(0x\w+)\t5\t3\t\w*\tCALL\tstop\t(?:0x696cfa|0x696d18|0x696d0c)\tcall-thunk$',sites)}
    keys={int(r['pc'],16) for r in rows}; need(len(candidates)==43 and keys==SOURCE.keys() and keys<=candidates,'scope of review')
    for r in rows:
        p=int(r['pc'],16); name=r['service'].encode(); t=int(r['target'],16); owner=r['owner'].encode(); q,lea,out,inp=SOURCE[p]
        raw=image[q-0x400000:p-0x400000]; need(raw.startswith(lea),'original producer bytes')
        ms=(lea[1]>>3)&7; disp=int.from_bytes(lea[3:],'little'); need(disp+(8 if inp else 4)==out,'displacement')
        if inp:
            need(raw[len(lea):] in (bytes.fromhex('508bc851'),bytes.fromhex('528bc250')) and inp==out,'two push self alias')
        else: need(raw[-1]==0x50+ms,'matching producer/push')
        rules.extend(struct.pack('<IIII',p,names.index(name),out,inp))
        old=f'{p:#x}\t5\t3\t'.encode()+owner+f'\tCALL\tstop\t{t:#x}\tcall-thunk\n'.encode()
        need(sites.count(b'\n'+old)==1,'exact old row'); sites=sites.replace(old,old.replace(b'\tstop\t',b'\tservice\t').replace(b'call-thunk\n',b'\n'))
        imp=b'd3dx9_36.dll!D3DXMatrix'+name.split(b'_')[1].title(); additions.append(r['pc'].encode()+b'\t'+name+b'\t'+imp+b'\n')
    service_digest=sha(svc[0]+b''.join(sorted(svc[1:]+additions)))
    host=pin(w/'build/skyrace-offline.exe',idx['link']['sha256']); symbols=pin(w/'build/skyrace-offline.map',seals['build/skyrace-offline.map']); pe=struct.unpack_from('<I',host,60)[0]; opt=pe+24
    need(struct.unpack_from('<H',host,pe+4)[0]==0x8664 and struct.unpack_from('<H',host,opt)[0]==0x20b,'host PE32+ x64')
    sec={}
    for i in range(struct.unpack_from('<H',host,pe+6)[0]):
        n,v,rva,size,off=struct.unpack_from('<8sIIII',host,opt+240+i*40); sec[n.rstrip(b'\0')]=(rva,off,min(v,size))
    target={int(m[1],16) for m in re.finditer(rb'(?m)^([0-9a-f]{8})\s+0{8}\s+0\s+whole::stop\(unsigned int, char const\*, char const\*\)\r?$',symbols)}; need(len(target)==1,'mapped stop address'); stop=target.pop()
    va,off,size=sec[b'.text']; data,do,dn=sec[b'.rdata']; need(va<=stop<va+size,'stop in text')
    def string_at(rva):
        need(data<=rva<data+dn,'readonly string address'); i=do+rva-data; end=host.index(b'\0',i,do+dn); return host[i:end]
    # Single fixed compiler collar, independent of peer-selected host offsets.
    rx=re.compile(rb'\xb9(.{4})\x48\x8d\x15(.{4})\x4c\x8d\x05(.{4})\xe8(.{4})',re.S); thunks={0x696cfa,0x696d18,0x696d0c}; body={}
    for m in rx.finditer(host,off,off+size):
        p=struct.unpack('<I',m[1])[0]
        if p not in candidates|thunks: continue
        a=va+m.start()-off; mnem=string_at(a+12+struct.unpack('<i',m[2])[0]); reason=string_at(a+19+struct.unpack('<i',m[3])[0]); dst=a+24+struct.unpack('<i',m[4])[0]
        need(dst==stop and (mnem,reason)==((b'JMP',b'indirect-or-local-branch') if p in thunks else (b'CALL',b'call-thunk')) and p not in body,'linked refusal alias')
        body[p]=a+19
    need(body.keys()==candidates|thunks,'missing/duplicate physical refusal')
    deltas=b'pc\tout_delta\tin_delta\n'+b''.join(f'{pc:#x}\t{out:#x}\t{inp:#x}\n'.encode() for pc,(_,_,out,inp) in SOURCE.items())
    return dict(baseline=version,index=PINS[version],catalog=seals['generated/generated.json'],sites=meta['files']['sites.tsv'],linked=sha(host),map=sha(symbols),stop_rva=hex(stop),physical_stops={hex(k):hex(v) for k,v in sorted(body.items())},approval=digest,rule_sha256=sha(rules),deltas_sha256=sha(deltas),projected_sites=sha(sites),projected_services=service_digest)


def compare_peer(result,file,seal):
    p=json.loads(pin(file,seal)); b=p['baseline']; coords={hex(k):result['physical_stops'][hex(k)] for k in SOURCE}
    need((p['ok'],p['mode'],p['approved_sha256'],p['baseline_index'],p['baseline_catalog'],p['baseline_sites'])==
         (True,'preflight',result['approval'],result['index'],result['catalog'],result['sites']),'peer scope/input identity')
    need((p['projection_sha256']['sites.tsv'],p['projection_sha256']['services.tsv'],p['deltas_sha256'],p['projected_permits_sha256'])==
         (result['projected_sites'],result['projected_services'],result['deltas_sha256'],result['rule_sha256']),'peer guest site/effect/rule projection')
    need((b['pe_sha256'],b['map_sha256'],b['selected'],b['blocks'],b['edges'])==(result['linked'],result['map'],coords,45790,61385),'peer physical readback')
    n=1936 if result['baseline']==W30 else 1953; stops=59329 if n==1936 else 59312
    need((b['services'],b['stops'],p['projected_services'],p['projected_stops'])==(n,stops,n+8,stops-8),'peer stops/service counts')
    result['compared_peer_sha256']=seal

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('--root',type=Path,required=True); ap.add_argument('--review-only',type=Path,required=True); ap.add_argument('--sha',required=True); ap.add_argument('--out',type=Path); ap.add_argument('--peer30',type=Path); ap.add_argument('--peer30-sha'); ap.add_argument('--peer31',type=Path); ap.add_argument('--peer31-sha'); a=ap.parse_args()
    try:
        answer=[review(a.root,a.review_only,a.sha,w) for w in (W30,W31)]
        for rec,file,digest in zip(answer,(a.peer30,a.peer31),(a.peer30_sha,a.peer31_sha),strict=True):
            need(bool(file)==bool(digest),'peer file/digest pair')
            if file: compare_peer(rec,file,digest)
        b=(json.dumps(answer,indent=2,sort_keys=True)+'\n').encode()
        if a.out: a.out.write_bytes(b)
        print(json.dumps([dict(version=r['baseline'],rules=r['rule_sha256'],physical=len(r['physical_stops']),sites=r['projected_sites'],services=r['projected_services']) for r in answer],sort_keys=True))
    except (ValueError,OSError,KeyError,struct.error) as e: sys.exit('REFUSED: '+str(e))
