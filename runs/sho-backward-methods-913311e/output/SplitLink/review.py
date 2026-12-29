"""Compare independent static receipts as inert JSON/TSV, never import a peer verifier."""
import argparse
import hashlib
import json
from pathlib import Path


def same(a,b,name):
    if a!=b:raise ValueError('independent discrepancy: '+name)


def main():
    p=argparse.ArgumentParser();p.add_argument('--mine',type=Path,required=True);p.add_argument('--peer',type=Path,required=True);p.add_argument('--root',type=Path,default=Path('.'));a=p.parse_args();mine=a.mine/'baseline.json';peer=a.peer/'projection.json'
    d=json.loads(mine.read_bytes());q=json.loads(peer.read_bytes());g=d['graph'];h=q['graph'];same(d['approved_sha256'],q['approved'],'authority digest');same(d['post_sites_sha256'],q['projected_sites'],'site projection');same(d['owners_sha256'],q['projected_owners'],'entire owner ledger');same(d['expected_edges'],q['program']['edges'],'active edge count');same(d['expected_blocks'],q['program']['blocks'],'active block count');same(set(d['refusals']),set(q['held']),'held roster')
    same((a.mine/'proposed.tsv').read_bytes(),(a.peer/'proposed.tsv').read_bytes(),'proposed rows'); same(q['authority'],False,'non-authorizing receipt');same([g['old_may_return'],g['projected_may_return']],[h['previous_returns'],h['post_returns']],'return fixed points');same(set(g['on_only_approved_labels']),set(h['new_may_return_labels']),'all changed labels');same({k:g['root_closures_unchanged'][k] for k in h['seed_closures_unchanged']},h['seed_closures_unchanged'],'four prior closure hashes')
    for e,r in q['held'].items():same(d['original'][e]['exterior_words'],r['unresolved_words'],'raw PE alias '+e)
    outgoing=set(tuple(row) for row in d['outgoing_delta']); seen=set();isolated=0;returned=0
    for e,v in h['new_entries'].items():
        observed={c['site']:c for c in g['isolated_outgoing_calls'][e]}
        for c in v['calls']:
            s,t,z=c['site'],c['callee'],c['resume'];o=observed.pop(s)
            same([o['callee'],o['resume'],o['source_reached'],o['callee_has_return']],[t,z,c['matched_source'],c['callee_may_return']],'call disposition '+s);same(c['matched_resume'],o['source_reached'] and o['callee_has_return'],'no speculative resume '+s)
            seen.add((s,t,z));isolated+=int(o['source_reached']);returned+=int(c['matched_resume'])
        same(observed,{},'entire isolated call set')
    same(outgoing,seen,'all new physical edge rows');roles=d['expected_roles'];k=q['program']['kinds'];same([roles[n] for n in ('branch','call','ret','initialize_c','local_call','stop','switch','text_calls::bind','text_calls::invoke')],[k[n] for n in ('branch','call','ret','initializer','service','stop','switch','bind','invoke')],'role census');same(roles['load_npos_cell']+roles['load_command_cell'],k['data'],'data holds')
    controls=json.loads((a.peer/'controls.json').read_bytes());expected={'stale identity producer tools/lift/whole/generate.py','stale identity producer tools/lift/whole/npos_cells.py','nonempty identity approval'};same(expected<=set(controls['denied_synthetic']),True,'identity producer controls')
    # The only later addition is independently tied to the already sealed W38
    # linked-page audit. Preserve exact bytes of the completed peer comparison.
    pg=d['baseline'].pop('guest_pages');other=json.loads((a.peer/'review.json').read_bytes());text=json.dumps(d,sort_keys=True,indent=2)+'\n';prior=other['peer_receipt_sha256'];same(prior in {hashlib.sha256(text.replace('\n',nl).encode()).hexdigest() for nl in ('\n','\r\n')},True,'unreviewed change outside supplemental pages')
    w38=a.root/'runs/sho-string-sentinels-913311e';idx=(w38/'INDEX.json').read_bytes();same(hashlib.sha256(idx).hexdigest(),'808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5','historical INDEX')
    raw=(w38/'checks/linked-pages.json').read_bytes();history=hashlib.sha256(raw).hexdigest();same(history,json.loads(idx)['integrity']['checks/linked-pages.json'],'independent W38 linked page audit');hist=json.loads(raw)
    same([pg['pages'],pg['prefixes'],pg['guest_iat_zero_readonly'],pg['sections']],[hist['records'],hist['linked_literals'],hist['explicit_readonly_zero_iat_bytes'],hist['initialized_sha256']],'all prior immutable image witnesses');same(pg['readonly_crt_words'],{r['slot_va']:r['root'] for r in d['registration_holds']},'six historical slot words')
    return {'verdict':'OK','peer_receipt':hashlib.sha256(peer.read_bytes()).hexdigest(),'peer_checked_dispatch_receipt':prior,'additional_signed_w38_page_control':history,'independent_receipt':hashlib.sha256(mine.read_bytes()).hexdigest(),'approved':d['approved_sha256'],'owners':d['owners_sha256'],'sites':d['post_sites_sha256'],'post_blocks':d['expected_blocks'],'post_edges':d['expected_edges'],'outgoing_triples':len(seen),'isolated_reachable_call_labels':isolated,'isolated_matched_resume':returned,'return_fixpoint':[h['previous_returns'],h['post_returns']],'exact_new_return_labels':len(h['new_may_return_labels']),'matched_prior_closure_hashes':4,'physical_post_checked':False,'peer_empty_producer_controls':sorted(expected)}


if __name__=='__main__':print(json.dumps(main(),indent=2))
