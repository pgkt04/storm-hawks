"""Read-only cross-model comparison. Uses evidence files, never imports peer code."""
import collections
import csv
import hashlib
import io
import json
import re
import struct
from pathlib import Path

HERE = Path(__file__).resolve().parent
PEER = HERE.parent/'BackExtent'


def need(ok,label):
    if not ok:
        raise ValueError(label)


def pin(path,sha):
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest()==sha,str(path))
    return data


def rows(raw):
    return list(csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t'))


def take(items,keys):
    return [tuple(x[k] for k in keys.split()) for x in items]


def fields(image,bodies,peer_windows):
    pe = struct.unpack_from('<I',image,60)[0]
    start = pe+24+struct.unpack_from('<H',image,pe+20)[0]
    name,size,rva,_,file_offset = struct.unpack_from('<8sIIII',image,start)
    need(name.rstrip(b'\0')==b'.text','PE first section')
    base = struct.unpack_from('<I',image,pe+52)[0]+rva
    envelope = {a:x['entry'] for x in bodies for a in range(int(x['fence_lo'],16),int(x['fence_hi'],16)+1)}
    patterns = {}
    # Opaque matching fields at every byte phase; not instruction discovery.
    rx = rb'(?=([\x70-\x7f\xe0-\xe3\xeb].|[\xe8\xe9].{4}|\x0f[\x80-\x8f].{4}))'
    for match in re.finditer(rx,memoryview(image)[file_offset:file_offset+size],re.S):
        raw = match.group(1)
        src = base+match.start()
        width = 1 if len(raw)==2 else 4
        target = src+len(raw)+int.from_bytes(raw[-width:],'little',signed=True)
        if target in envelope:
            patterns[src] = (envelope[target],raw.hex(),hex(target),str(width))
    need(len(patterns)==len(peer_windows) and patterns=={int(x['source'],16):(x['entry'],x['raw_pattern'],x['value'],x['displacement_width']) for x in peer_windows},'all-offset window census')
    ledger = pin(Path('runs/sho-string-sentinels-913311e/generated/sites.tsv'),'8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26')
    wanted = {s-i for s in patterns for i in range(15)}
    bounds = {}
    stream = io.BytesIO(ledger)
    next(stream)
    for line in stream:
        pc = int(line[:8],16)
        if pc in wanted:
            f = line.split(b'\t')
            bounds.update({a:(pc,f[4].decode()) for a in range(pc,pc+int(f[1]))})
    exterior = []
    for x in peer_windows:
        src = int(x['source'],16)
        pc,m = bounds[src]
        need(x['source_within_listed_tile']==f'{m}@{pc:#x}+{src-pc}','source offset')
        inside = envelope.get(src)==x['entry']
        need((x['source_region']=='inside')==inside,'source envelope')
        need(x['decision']==('internal-edge' if src==pc else 'nonboundary-byte-pattern'),'source verdict')
        if not inside:
            need(src!=pc,'external listed ingress')
            exterior.append(hex(src))
    return exterior


def compare():
    report = json.loads(pin(HERE/'evidence.json','a656f44e1510a43d98765f4ac48163fd6bddaeb14a3dd4c91e5fe3fea72bfdbb'))
    local = {k:pin(HERE/k,v) for k,v in report['files'].items()}
    need(local['proposed.tsv']==(PEER/'proposed.tsv').read_bytes(),'canonical proposal')
    bodies = rows(local['bodies.tsv'])
    census = rows((PEER/'census.tsv').read_bytes())
    keys = 'entry name registration slot destination ranges bytes '
    need(take(bodies,keys+'sites ops')==take(census,keys+'instructions ops'),'geometry')
    need([x['entry'] for x in bodies if x['status']=='hold']==[x['entry'] for x in census if x['disposition']=='hold'],'holds')
    ours = rows(local['instructions.tsv'])
    theirs = rows(pin(PEER/'tiles.tsv','ee90c80f1e032c8b5987328e9fbf050991e4603e36f180f403b1106079d5c121'))
    need(take(ours,'entry pc bytes mnemonic ops W22_line_sha256 W38_kind W38_reason operand structural_successors')==
         take(theirs,'entry pc pe_bytes mnemonic opaque_ops listing_line_sha256 prior_kind prior_reason target local_successors'),'site mismatch')
    for x in census:
        need(x['returns']==','.join(r['pc'] for r in ours if r['entry']==x['entry'] and r['flow']=='RETURN'),'return set')
    ours_gaps = rows(local['gaps.tsv'])
    peer_gaps = rows((PEER/'fences.tsv').read_bytes())
    need(sorted((x['entry'],x['first'],hex(int(x['last'],16)+1),x['bytes']) for x in ours_gaps)==
         sorted(take(peer_gaps,'entry low end_exclusive pe_bytes')),'fence mismatch')
    references = rows(local['references.tsv'])
    peer_refs = rows((PEER/'references.tsv').read_bytes())
    chan = {'conditional-resume-field':'typed-resume','FIP-current-PC-metadata':'typed-FIP-self',
            'registration-literal':'typed-registration','internal-direct':'typed-transfer'}
    theirs_refs = collections.Counter((r['entry'],r['source_kind'],r['source_pc_or_file_offset'],r['value']) for r in peer_refs if r['source_kind'].startswith(('typed-','LE32')))
    our_refs = collections.Counter((r['entry'],chan.get(r['role'],'LE32@file'),r['source'] if r['channel']=='typed' else r['file_offset'],r['value']) for r in references)
    need(theirs_refs==our_refs,'typed or raw references differ')
    arcs = sorted((r['entry'],r['pc'],r['operand']) for r in ours if r['flow'] in ('BRANCH','CBRANCH'))
    for kind in ('ledger-target','signed-transfer','typed-transfer'):
        need(arcs==sorted((r['entry'],r['source_pc_or_file_offset'],r['value']) for r in peer_refs if r['source_kind']==kind),kind)
    windows = rows((PEER/'relative_windows.tsv').read_bytes())
    image = pin(Path('Storm Hawks Sky Race/dev/game/sho.exe'),report['image'])
    exterior = fields(image,bodies,windows)
    return dict(peer='BackExtent',geometry=len(bodies),instructions=len(ours),gaps=len(ours_gaps),references=len(references),
                direct_per_channel=len(arcs),all_offset_fields=len(windows),exterior_offcuts=exterior,proposal=report['files']['proposed.tsv'])


if __name__=='__main__':
    print(json.dumps(compare(),sort_keys=True))
