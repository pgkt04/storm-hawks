"""Read inert GapClosures evidence, not its checker. Cross-join raw trial slices, controls, gaps."""
import csv
import hashlib
import io
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
PEER = HERE.parent/'GapClosures'
ROOT = Path(sys.argv[1]) if len(sys.argv) > 1 else Path('.')
BASE = ROOT/'runs/sho-gap-methods-913311e'


def sha(blob):
    return hashlib.sha256(blob).hexdigest()


def need(ok, name):
    if not ok:
        raise ValueError(name)


def read(folder,name):
    return (folder/name).read_bytes()


def lines(folder,name):
    return csv.DictReader(io.StringIO(read(folder,name).decode('ascii')), delimiter='\t')


def keyed(folder,name):
    return {r['entry']:r for r in lines(folder,name)}


peer = json.loads(read(PEER,'receipt.json'))
ours = json.loads(read(HERE,'receipt.json'))
need(peer['baseline']=='sho-'+ours['source']+'-913311e','baseline difference')
need([peer['predecessor_sha256'][k] for k in ('INDEX','generated.json','functions.tsv','sites.tsv')]==ours['baseline_pins'],'predecessor mismatch')
need(peer['selection_sha256']==ours['selected_sha256']==ours['proposed_sha256'],'compare complete ceiling receipts only')
for folder,identities in [(PEER,peer['artifact_sha256']),(HERE,ours['artifacts'])]:
    for name,pin in identities.items():
        need(sha(read(folder,name)) == pin,name)
need(read(PEER,'proposed.tsv') == read(HERE,'proposed.tsv'),'different proposals')
old = peer['gap_projection']
new = ours['projection']
for a,b in [('remaining_gaps','gaps'),('remaining_bytes','bytes'),('gap_table_sha256','gaps_sha256'),('unlisted_bin_sha256','unlisted_sha256')]:
    need(old[a] == new[b],a)
need(peer['selected_counts'] == {k:ours['selected_totals'][k] for k in ('rows','bytes','ops','selectors')},'projection totals')
p = keyed(PEER,'census.tsv')
o = keyed(HERE,'islands.tsv')
need(p.keys()==o.keys() and len(p)==125,'entry keys')
for e,row in p.items():
    here = o[e]
    need((row['geometry']=='ceiling')==(here['status']=='bounded'),e)
    for k,f in [('trial_ranges','declared_ranges'),('packet_ranges','wire_ranges'),('gap','gap'),('seed_limit','cap'),('row_count','rows'),('byte_count','bytes'),('op_count','ops'),('selector_bytes','selectors')]:
        need(row[k]==here[f],e+' '+k)
    if row['geometry']=='ceiling':
        need(row['structurally_seen']==row['can_reach_own_ret']==row['row_count'],e+' reachability')
raw = read(BASE,'trial/packets.jsonl')
need(sha(raw)=='6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed','packet seal')
parts = []
typed = hashlib.sha256()
widths = hashlib.sha256()
for l in io.BytesIO(raw):
    prefix,tail=l[1:-2].split(b',',1)
    row,w,b=tail.rsplit(b',',2)
    nrow=json.loads(row)
    row+=b'\n'
    sel=bytes.fromhex(json.loads(w))
    block=bytes.fromhex(json.loads(b))
    e,pc=hex(int(prefix)),nrow[0]
    if not parts or (e,pc)!=(parts[-1][0],parts[-1][2]):
        parts.append([e,pc,pc,0,0,0,hashlib.sha256(),hashlib.sha256(),hashlib.sha256()])
    a=parts[-1]
    a[2]+=len(block);a[3]+=1;a[4]+=len(nrow[3]);a[5]+=len(sel)
    for h,x in zip(a[6:],(block,row,sel)):
        h.update(x)
    typed.update(row);widths.update(sel)
need(peer['combined_projected_listing_lines_sha256']==typed.hexdigest() and peer['combined_projected_selectors_sha256']==widths.hexdigest(),'full raw wire projections')
for (e,lo,hi,n,m,w,a,b,c),r in zip(parts,lines(PEER,'components.tsv'),strict=True):
    expect=(e,hex(lo),hex(hi),hi-lo,n,m,w,a.hexdigest(),b.hexdigest(),c.hexdigest(),p[e]['geometry'])
    need(tuple(r.values())==tuple(map(str,expect)),e+' component')
controls={}
for r in lines(HERE,'controls.tsv'):
    controls.setdefault((r['entry'],r['pc']),[]).append(r)
classes={'BRANCH':'jump','CBRANCH':'fork','CALL':'call','RETURN':'ret','CALLIND':'held-CALLIND','BRANCHIND':'held-BRANCHIND'}
count=0
for row in lines(PEER,'controls.tsv'):
    e,pc=row['entry'],row['pc']
    hits=controls.pop((e,pc))
    count+=1
    if len(hits)>1:
        need(row['classification']=='repeat-pair' and row['target']==pc,pc)
        continue
    hit=hits[0]
    need(classes[hit['type']]==row['classification'] and (row['target'] or '-')==hit['target'],pc+' control')
    if hit['type']=='CALL':
        need({'old-entry':'ordinary','old-thunk':'thunk','unresolved-entry':'not-old-entry'}[hit['target_role']]==row['target_class'],pc+' role')
    if p[e]['geometry']=='ceiling':
        outgoing={hit['continuation']} if hit['continuation']!='-' else set()
        if hit['type'] in ('BRANCH','CBRANCH'):
            outgoing.add(hit['target'])
        need(outgoing==set(filter(None,row['local_successors'].split(','))),pc+' successors')
need(not controls,'missing control rows')
remnants={}
for row in lines(HERE,'remnants.tsv'):
    spans=filter(None,row['residual_inclusive'].split(';'))
    seals=filter(None,row['residual_sha256'].split(';'))
    for s,h in zip(spans,seals,strict=True):
        a,b=[int(x,16) for x in s.split('-')]
        remnants[row['old_gap'],hex(a),hex(b+1)]=h
fragments=0
for r in lines(PEER,'residual.tsv'):
    if r['residual_start']!=r['old_gap'] or r['residual_end_exclusive']!=r['old_end_exclusive']:
        fragments+=1
        key=(r['old_gap'],r['residual_start'],r['residual_end_exclusive'])
        need(remnants.pop(key)==r['original_image_sha256'],'residual '+str(key))
need(not remnants,'partial residuals')
print(json.dumps(dict(peer=peer['baseline'],peer_receipt=sha(read(PEER,'receipt.json')),our_receipt=sha(read(HERE,'receipt.json')),roster=ours['proposed_sha256'],entries=len(o),components=len(parts),control_sites=count,affected_fragments=fragments,full_wire=typed.hexdigest(),full_widths=widths.hexdigest(),projection=new),indent=2))
