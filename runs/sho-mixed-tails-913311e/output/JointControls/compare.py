"""Compare evidence as data. Never import or execute either projection/verifier."""
from collections import Counter,defaultdict
from pathlib import Path
import csv
import hashlib
import io
import json

A=Path(__file__).resolve().parent

def hash_(data):return hashlib.sha256(data).hexdigest()
def eq(a,b,name):
    if a!=b:raise ValueError('independent receipt discrepancy: '+name)

def run():
    own=(A/'pre.json').read_bytes(); peer=(A.parent/'MixedLedger'/'pre.json').read_bytes();a=json.loads(own); b=json.loads(peer); ledger=(A/'sites.tsv').read_bytes();sites={q['va']:q for q in csv.DictReader(io.StringIO(ledger.decode('ascii')),delimiter='\t')};reg=a['registrations_W42_W45'];g=b['graph'];meta=b['metadata']
    eq(a['expected'],b['expected'],'all three independent byte commitments');eq(hash_(ledger),b['expected']['sites.tsv'],'805 ordered site rows');eq(a['kinds'],meta['kinds'],'case kinds');eq(a['stops'],meta['stops'],'stop population');eq([a['runtime_authority'],a['linked'],a['entries'],a['rows']],[meta['runtime_authority'],meta['linked'],meta['entries'],meta['rows']],'authority and counts')
    eq(b['existing_orphans'],reg['old_orphans'],'five old descriptors');eq(b['listed'],reg['original_site_count'],'listed overlap');eq(b['dispatch_catalogs'],[a['source_pins'][k] for k in ('W42_catalog','W45_catalog')],'published dispatch identities');eq(b['overlap'],{k.split('-913311e')[0].removeprefix('sho-'):sum(v['overlap'].values()) for k,v in a['previous_detached'].items()},'prior overlap')
    spans={};sources={};counts=defaultdict(Counter);whys=defaultdict(Counter)
    for start,v in a['fragments'].items():
        for i in range(int(start,16),int(v['end'],16)):
            p=hex(i)
            if p in sites:spans[p]=v['entry'];sources[p]=v['source'];counts[v['entry']][v['source']]+=1
    for p,q in sites.items():
        if q['reason']:whys[spans[p]][q['reason']]+=1
    expected_entries={k:{'kinds':v,'rows':sum(v.values()),'sources':dict(counts[k]),'stops':dict(whys[k])} for k,v in a['per_entry'].items()}
    eq(expected_entries,b['per_entry'],'per-entry source, kind and hold partitions')
    seen_branches=sorted(([p,q['mnemonic'],q['target'],hex(int(p,16)+int(q['size']))] for p,q in sites.items() if q['kind']=='branch'),key=lambda v:int(v[0],16));eq(seen_branches,g['branch_target_and_encoded_next'],'every explicit branch and encoded next argument')
    calls=[]
    for d in a['stop_diagnostics']:
        if d['mnemonic']!='CALL':continue
        field=(d['typed'][-1] if d['target'] else d['typed'][0])[2][0];calls.append([d['pc'],d['bytes'],field[0],hex(field[1]),d['reason']])
    eq(calls,g['calls'],'all 51 literal CALL diagnostics with typed destination class');eq({v['pc']:v['targets'].split(',') for v in a['tables']},b['held_tables'],'all table arms including repeats');eq(a['signed_request_contacts'],g['seed_contacts'],'all request cells');
    matrix=Counter(); cross=[];adj=0
    for src,kind,dst in a['references']:
        if kind=='branch-target':role='branch'
        elif kind=='native-next' or (kind=='branch-next-literal' and sites[src]['mnemonic']!='JMP'):role='adjacent';adj+=1
        elif kind=='diagnostic-call-target' and dst in sites:role='held-call'
        else:continue
        t=sources[src],role,sources[dst];matrix[t]+=1
        if t[0]!=t[2]:cross.append([src,role,dst,t[0],t[2]])
    eq(adj,g['adjacent_count'],'695 adjacency references without JMP metadata');eq(sorted(cross),sorted(g['cross_source']),'13 exact source crossings');eq(sorted([*k,v] for k,v in matrix.items()),sorted(g['matrix']),'all 17 source-to-source reference classes')
    expected_alias={}
    for address,ls in a['labels'].items():
        first=ls[0]; group={'issued-ingress-owner':'listed','old-detached-wrapper':'detached','selected-richcompare':'mixed'}[first['category']];refs=[[v['pc'],v['target']] for v in a['wrappers'].values() if v['entry']==address]+[[q[0],q[6]] for q in reg['incoming_stops'] if q[3]==address];expected_alias[address]={'name':first['name'],'group':group,'refs':sorted(refs),'aliases':sorted([v['scope'],v['witness']] for v in ls)}
    eq(expected_alias,{k:{**v,'aliases':sorted(v['aliases']),'refs':sorted(v['refs'])} for k,v in b['prior_aliases'].items()},'all physical alias pairs and wrapper/stopped ingress contacts')
    return {'check':'MixedLedger: OK','peer_receipt_sha256':hash_(peer),'own_receipt_sha256':hash_(own),'ordered_sites':len(sites),'sites_sha256':hash_(ledger),'branches_both_fields':len(seen_branches),'adjacent':adj,'call_diagnostics':len(calls),'ff24_dwords':sum(len(x) for x in b['held_tables'].values()),'signed_origin_contacts':sum(map(len,a['signed_request_contacts'].values())),'cross_source_records':len(cross),'source_pair_classes':len(matrix),'all_aliases':sum(map(len,a['labels'].values())),'existing_orphan_blocks':len(reg['old_orphans'])}

if __name__=='__main__':print(json.dumps(run(),sort_keys=True,indent=2))
