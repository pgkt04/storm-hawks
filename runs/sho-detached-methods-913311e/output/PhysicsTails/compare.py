"""Compare independently produced data only. Does not import or run either verifier."""
import argparse
import csv
from hashlib import sha256
import io
import json
from pathlib import Path


def need(p, why):
    if not p: raise ValueError(why)


def get(p):return list(csv.DictReader(io.StringIO(p.read_bytes().decode('ascii')),delimiter='\t'))
def sha(p):return sha256(p.read_bytes()).hexdigest()
def key(row, names):return tuple(row[k] for k in names.split())


def compare(root, mine, peer):
    digest='6362de491b33fd14eba4f567108a19da140846eaf4c70eec1f93a09e2b47e9d1'
    need(digest==sha(mine/'seeds.tsv')==sha(peer/'seeds.tsv'),'seed digest')
    sealed=json.loads((mine/'component-only.json').read_bytes())['report_sha256']
    for name in ('physics','pushes','secondary','ranked'):
        need(sha(mine/(name+'.tsv'))==sealed[name],'local receipt seal')
    packets=root/'runs/sho-gap-methods-913311e/trial/packets.jsonl'
    need(sha(packets)=='6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed','packet digest')
    rows=packets.read_bytes().splitlines()
    labels=root/'runs/sho-source-labels-913311e/labels.tsv'
    need(sha(labels)=='18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27','role digest')
    labels=get(labels)
    minec,otherc=get(mine/'physics.tsv'),get(peer/'calls.tsv')
    minep,otherp=get(mine/'pushes.tsv'),get(peer/'pushes.tsv')
    mines,others=get(mine/'secondary.tsv'),get(peer/'secondary.tsv')
    rank={r['destination']:r for r in get(mine/'ranked.tsv')}
    def label(d):return d['source_scope']+'.'+d['source_name']+':'+d['source_role']
    def paired(a,b,ka,kb):
        need(len(a)==len(b),'row counts')
        keyed={x[kb]:x for x in b}; need(len(keyed)==len(a) and set(keyed)=={x[ka] for x in a},'non-unique or differing PC set')
        return ((x,keyed[x[ka]]) for x in a)
    for x,y in paired(minec,otherc,'origin_pc','pc'):
        need(key(x,'origin_entry packet_line origin_pc width raw_hex destination')==key(y,'entry packet_line pc size raw target'),'Physics call row')
        need(y['status']=={'W42-site':'export','W42-gap':'gap'}[x['destination_state']] and y['label']==label(x),'role and status')
        l=labels[int(x['label_line'])-2]
        need(l['target']==x['origin_entry'] and l['witness']==y['witness'] and l['line']==y['member_line'] and hex(int(y['witness'],16)+4)==y['cell'],'descriptor line and cell')
        prev=max((int(w['origin_pc'],16) for w in minec if w['origin_entry']==x['origin_entry'] and int(w['origin_pc'],16)<int(x['origin_pc'],16)),default=-1)
        pushes=sorted(int(w['push_pc'],16) for w in minep if w['origin_entry']==x['origin_entry'] and prev<int(w['push_pc'],16)<int(x['origin_pc'],16))
        need(','.join(map(hex,pushes))==y['preceding_push_pcs'],'physical PUSH interval')
    for x,y in paired(minep,otherp,'push_pc','pc'):
        need(key(x,'origin_entry packet_line push_pc width raw_hex')==key(y,'entry packet_line pc size raw') and y['label']==label(x),'PUSH row')
        e,ins,_,_=json.loads(rows[int(x['packet_line'])-1]);need(hex(e)==y['entry'] and hex(ins[0])==y['pc'] and ins[2]=='PUSH' and ins[3][0][2]==json.loads(y['first_inputs_json']),'PUSH source operand')
    for x,y in paired(mines,others,'origin_pc','pc'):
        need(key(x,'origin_entry packet_line origin_pc width raw_hex destination gap end')==key(y,'entry packet_line pc size raw target gap end') and y['label']==label(x),'secondary origin')
        r=rank[x['destination']];need(key(r,'rank distinct_source_entries e8_sites')==key(y,'rank origins sites'),'rank')
    return {'counterpart':'PhysicsCalls','disposition':'OK','seeds_sha256':digest,'physics_call_pcs':len(minec),'push_pcs':len(minep),
            'secondary_gap_pcs':len(mines),'ranked_targets':len(rank),'peer_sha256':{v:sha(peer/v) for v in ('seeds.tsv','calls.tsv','pushes.tsv','secondary.tsv')}}

if __name__=='__main__':
    p=argparse.ArgumentParser(allow_abbrev=False);p.add_argument('--root',type=Path,required=True);p.add_argument('--peer',type=Path,required=True)
    args=p.parse_args(); print(json.dumps(compare(args.root,Path(__file__).resolve().parent,args.peer),indent=2,sort_keys=True))
