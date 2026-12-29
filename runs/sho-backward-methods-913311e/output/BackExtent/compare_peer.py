"""Compare independent W40 result data only. Do not import the peer or authorize an owner."""
import argparse
from collections import Counter
import csv
import hashlib
import io
import json
from pathlib import Path


def check(local,peer):
    def need(ok,why):
        if not ok: raise ValueError(why)
    def rows(p):return list(csv.DictReader(io.StringIO(p.read_bytes().decode('ascii')),delimiter='\t'))
    def sha(b):return hashlib.sha256(b).hexdigest()
    pe=json.loads((peer/'evidence.json').read_bytes());le=json.loads((local/'receipt.json').read_bytes())['survey']
    for n,d in pe['files'].items():
        need(n in ('bodies.tsv','gaps.tsv','instructions.tsv','references.tsv','proposed.tsv'),'peer file outside comparison');need(sha((peer/n).read_bytes())==d,'stale peer evidence')
    need((local/'proposed.tsv').read_bytes()==(peer/'proposed.tsv').read_bytes(),'proposed metadata/ranges')
    for a,b in (('all_tile_va_size_bytes_sha256','tile_sha256'),('sites','instructions'),('decoded_bytes','decoded_bytes'),('opaque_ops','ops'),('raw_le32_windows','le32_windows'),('raw_transfers','raw_direct_fields')):need(le[a]==pe[b],a)
    loc=rows(local/'tiles.tsv'); rem=rows(peer/'instructions.tsv');need(len(loc)==len(rem)==len({r['pc'] for r in loc})==len({r['pc'] for r in rem}),'duplicate or missing sites')
    flows={'return':'RETURN','jump':'BRANCH','two-way':'CBRANCH','if-call-returns':'CALL','if-indirect-returns/HELD':'CALLIND','fallthrough':'next'}
    def normal(items):return sorted(items,key=lambda r:int(r['pc'],16))
    for a,b in zip(normal(loc),normal(rem)):
        for x,y in (('entry','entry'),('pc','pc'),('pe_bytes','bytes'),('mnemonic','mnemonic'),('opaque_ops','ops'),('target','operand'),('prior_kind','W38_kind'),('prior_reason','W38_reason'),('local_successors','structural_successors'),('listing_line_sha256','W22_line_sha256')): need(a[x]==b[y],f'tile {a["pc"]} {x}')
        need(flows[a['boundary']]==b['flow'],'edge type')
    rem=rows(peer/'bodies.tsv');loc_body=rows(local/'census.tsv'); need(len(rem)==len(loc_body),'body count')
    for a,b in zip(loc_body,rem):
        for k in ('entry','name','registration','slot','destination','ranges','bytes','ops'):need(a[k]==b[k],k)
        need(a['instructions']==b['sites'] and ((a['disposition']=='hold')==(b['status']=='hold')),'body census/disposition')
        tiles=[r for r in loc if r['entry']==a['entry']];kinds=Counter(r['boundary'] for r in tiles);need(sha(b''.join(bytes.fromhex(r['pe_bytes']) for r in normal(tiles)))==b['body_sha256'],'body byte hash')
        for x,y in (('return','ret'),('jump','jmp'),('two-way','jcc'),('if-call-returns','call'),('if-indirect-returns/HELD','callind'),('fallthrough','next')):need(kinds[x]==int(b[y]),'body transfer count')
    f=rows(local/'fences.tsv');g=rows(peer/'gaps.tsv');need(Counter((r['entry'],int(r['low'],16),int(r['end_exclusive'],16),r['pe_bytes']) for r in f)==Counter((r['entry'],int(r['first'],16),int(r['last'],16)+1,r['bytes']) for r in g),'gap bytes/extents')
    f=rows(local/'references.tsv');g=rows(peer/'references.tsv');local_classes={'typed-transfer':'internal-direct','typed-resume':'conditional-resume-field','typed-registration':'registration-literal','typed-FIP-self':'FIP-current-PC-metadata'}
    lf=Counter((r['entry'],r['source_pc_or_file_offset'],r['value'],local_classes[r['source_kind']]) for r in f if r['source_kind'] in local_classes)
    pg=Counter((r['entry'],r['source'],r['value'],r['role']) for r in g if r['channel']=='typed');need(lf==pg,'typed references/classes')
    lr=Counter((r['entry'],r['source_pc_or_file_offset'],r['value'],r['decision']=='registration-imm32') for r in f if r['source_kind']=='LE32@file')
    pr=Counter((r['entry'],r['file_offset'],r['value'],r['role']=='registration-word') for r in g if r['channel']=='LE32');need(lr==pr,'raw aliases')
    needs=[r for r in f if r['decision']=='reject-interior']; need(len(needs)==len([r for r in g if r['role'] in ('offcut-word','interior-word')]),'alias classifications')
    return dict(peer='BackEntries',result='OK',method_rows=len(rem),site_rows=len(loc),gap_rows=len(rows(peer/'gaps.tsv')),typed_ref_rows=sum(pg.values()),raw_ref_rows=sum(pr.values()),raw_alias_refusals=len(needs),peer_evidence_sha256=sha((peer/'evidence.json').read_bytes()),proposed_sha256=sha((local/'proposed.tsv').read_bytes()),authorization=False)


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--mine',type=Path,default=Path(__file__).resolve().parent);p.add_argument('--peer',type=Path,required=True);a=p.parse_args()
    print(json.dumps(check(a.mine,a.peer),sort_keys=True))
