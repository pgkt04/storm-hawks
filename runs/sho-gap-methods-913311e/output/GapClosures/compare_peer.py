"""Check GapIslands data against our independent calculations; never executes peer code."""
import argparse
from collections import Counter,defaultdict
import csv
import hashlib
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import verify as v


def rows(root,name): return list(v.tsv(root/name))

def check(mine,other,root):
    receipt=json.loads((mine/'receipt.json').read_bytes()); peer=json.loads((other/'receipt.json').read_bytes()); psrc=receipt['baseline'].removeprefix('sho-').removesuffix('-913311e'); v.need(peer['source']==psrc,'peer baseline mismatch')
    for r,p in ((receipt['artifact_sha256'],mine),(peer['artifacts'],other)):
        for n,h in r.items():v.pin(p/n,h)
    r=(mine/'proposed.tsv').read_bytes();v.need(r==(other/'proposed.tsv').read_bytes() and v.digest(r)==peer['proposed_sha256'],'different roster or bytes'); chosen={x['entry'] for x in rows(mine,'proposed.tsv')}; v.need(len(chosen)==peer['selected']==receipt['selected'],'expected maximal ceiling case')
    ours={a['entry']:a for a in rows(mine,'census.tsv')}; theirs={a['entry']:a for a in rows(other,'islands.tsv')};v.need(ours.keys()==theirs.keys(),'universe');sums=defaultdict(lambda:[hashlib.sha256(),hashlib.sha256()]); ls=hashlib.sha256();ws=hashlib.sha256(); ls124=hashlib.sha256();ws124=hashlib.sha256()
    pack=root/'runs'/v.W42/'trial/packets.jsonl';v.pin(pack,v.HASH['trial/packets.jsonl'])
    with pack.open('rb') as f:
        for wire in f:
            key,rest=wire[1:-2].split(b',',1);line,width,_=rest.rsplit(b',',2);width=bytes.fromhex(width[1:-1].decode());e=hex(int(key)); a,b=sums[e];line+=b'\n';a.update(line);b.update(width)
            if e in chosen:ls.update(line);ws.update(width)
            if 'incomplete-or-foreign-trial' not in ours[e]['reasons']:ls124.update(line);ws124.update(width)
    for e,a in ours.items():
        b=theirs[e]
        for x,y in [('trial_ranges','declared_ranges'),('packet_ranges','wire_ranges'),('gap','gap'),('seed_limit','cap'),('row_count','rows'),('byte_count','bytes'),('op_count','ops'),('selector_bytes','selectors')]:v.need(a[x]==b[y],f'row {e} {x}')
        v.need((a['geometry']=='ceiling')==(b['status']=='bounded') and [k.hexdigest() for k in sums[e]]==[b['normalized_sha256'],b['widths_sha256']],f'per-owner disposition or raw line hash {e}')
    for h,k in [(ls,'selected_listing_sha256'),(ws,'selected_widths_sha256'),(ls124,'complete_listing_sha256'),(ws124,'complete_widths_sha256')]:v.need(h.hexdigest()==peer[k],k)
    ours_edges=Counter(); theirs_edges=Counter(); calls=set(); mn={'call':'CALL','jump':'BRANCH','fork':'CBRANCH','ret':'RETURN','held-CALLIND':'CALLIND','held-BRANCHIND':'BRANCHIND'}
    targets={a['target']:a['role'] for a in rows(mine,'direct_destinations.tsv')}
    for x in rows(mine,'controls.tsv'):
        e=x['entry'];pc=x['pc'];t=x['target'] or '-';k=x['classification']
        if k=='repeat-pair':
            end=hex(max(int(y,16) for y in x['local_successors'].split(',')));ours_edges[e,pc,'BRANCH',pc]+=1;ours_edges[e,pc,'CBRANCH',end]+=1
        else:ours_edges[e,pc,mn[k],t]+=1
        if k=='call':calls.add((e,pc,t,x['local_successors'],{'ordinary':'old-entry','thunk':'old-thunk'}.get(targets[t],'unresolved-entry')))
    for x in rows(other,'controls.tsv'):theirs_edges[x['entry'],x['pc'],x['type'],x['target']]+=1
    v.need(ours_edges==theirs_edges,'typed control tuples differ'); v.need(calls=={(x['entry'],x['pc'],x['target'],x['continuation'],x['baseline_role']) for x in rows(other,'calls.tsv')},'ordinary or withdrawn call records differ')
    p=receipt['gap_projection']; q=peer['projection'];v.need([p[x] for x in ('remaining_gaps','remaining_bytes','gap_table_sha256','unlisted_bin_sha256')]==[q[x] for x in ('gaps','bytes','gaps_sha256','unlisted_sha256')],'full remnant digest/count disagreement')
    rem=defaultdict(list); selected_cuts=defaultdict(list)
    for row in rows(mine,'residual.tsv'):rem[row['old_gap']].append((int(row['residual_start'],16),int(row['residual_end_exclusive'],16),row['original_image_sha256']))
    for row in rows(mine,'components.tsv'):
        if row['entry'] in chosen:selected_cuts[ours[row['entry']]['gap']].append((int(row['start'],16),int(row['end_exclusive'],16)))
    theirs_rem=rows(other,'remnants.tsv');v.need(len(theirs_rem)==len(selected_cuts)==peer['affected_gaps'],'remnant count')
    for row in theirs_rem:
        key=row['old_gap']; spans=rem[key];v.need(row['cuts_inclusive']==v.fmt(selected_cuts[key]) and row['residual_inclusive']==v.fmt([(a,b) for a,b,_ in spans]) and row['residual_sha256']==';'.join(d for _,_,d in spans),'changed gap fragments or bytes')
    old_target=[(a['entry'],a['old_pc'],a['destination']) for a in rows(mine,'prior_contacts.tsv') if a['contact']=='old-explicit-target'];v.need(old_target==[(e,p,t) for e,items in peer['old_incoming'].items() for p,k,t in items],'prior direct contacts')
    return {'status':'OK','baseline':receipt['baseline'],'peer_source_sha256':v.digest((other/'islands.py').read_bytes()),'peer_receipt_sha256':v.digest((other/'receipt.json').read_bytes()),'proposal_sha256':v.digest(r),'entries_compared':len(ours),'ordered_selected':len(chosen),'held':len(ours)-len(chosen),'direct_call_records':len(calls),'all_control_records':sum(ours_edges.values()),'changed_gap_remnants':len(theirs_rem),'prior_target_tuples':old_target,'selected_listing':ls.hexdigest(),'selected_selectors':ws.hexdigest(),'remaining_gap_hash':p['gap_table_sha256'],'remaining_payload_hash':p['unlisted_bin_sha256']}

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--mine',type=Path,default=v.OUT);parser.add_argument('--peer',type=Path,default=v.OUT.parent/'GapIslands');parser.add_argument('--root',type=Path,default=v.ROOT);a=parser.parse_args();print(json.dumps(check(a.mine,a.peer,a.root),indent=2,sort_keys=True))
