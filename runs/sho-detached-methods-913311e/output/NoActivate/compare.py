"""Compare independent evidence at field/record granularity; never load the peer as code."""
from collections import Counter
import json
from pathlib import Path
import re
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify as v

here=Path(__file__).resolve().parent
root=Path.cwd()
base=root/'runs/sho-gap-methods-913311e'
new=root/'runs/sho-detached-methods-913311e'
ours=json.loads((here/'post.json').read_bytes())
before=json.loads((here/'pre.json').read_bytes())
raw=(here.parent/'DetachedCode/post.json').read_bytes()
peer=json.loads(raw,object_pairs_hook=v.unique_pairs)
post=peer['post']
ours_post=ours.pop('post')
v.need(ours==before,'pre/post changed')
v.need((ours['index'],ours['sites'],ours['catalog'],ours['roster'],ours['trial']) ==
       (peer['baseline_index_sha256'],peer['baseline_sites_sha256'],peer['baseline_catalog_sha256'],
        peer['roster_sha256'],peer['packets_sha256']),'predecessor pins')
v.need(ours_post['files']==peer['post_digests'] and ours_post['files']['manifest.json']==v.MANIFEST,'post pins')
v.need((ours['entries'],ours['bytes'],ours['rows'],ours['ops'])==
       (peer['inspection_entries'],peer['bytes'],peer['rows'],peer['ops']),'selection')
v.need(ours_post['block_starts']==peer['block_starts'] and ours_post['bands']==peer['bands'] and
       ours_post['blocks']==peer['blocks'],'orphan cuts')
v.need(ours['call_holds']==peer['call_stops_required']==post['call_stop_reasons'] and
       ours['kinds']==post['kinds'] and ours['stops']==post['stop_reasons'],'kinds or stops')
v.need(ours['zero_owner_branch_targets_outside_view']==post['outside_scope_orphan_branches'],'outbound branches')
v.need(ours['baseline']['held_contacts']==[s.split('\t') for s in peer['active']['existing_contacts_tsv']], 'incoming contacts')
for local,other in [('blocks','active_blocks'),('edges','active_edges'),('sources','cmake_listed_cpp'),('sealed_generated_files','sealed_outputs')]:
    v.need(ours['baseline'][local]==peer['active'][other],local)
v.need(ours['baseline']['generator_sha256']==peer['generator_sha256'] and
       ours['baseline']['emitter_sha256']==peer['emitter_contract']['source_sha256'],'generator contract')
v.need(ours_post['exact_W42']==post['W42_exact_kernel_bodies'] and ours_post['kernel_sites']==post['ordinary_step_kernel_call_sites']
       and ours_post['kernels']==post['distinct_kernels'],'helper counts')
comparands={k:{'sites':[w['pc'] for w in cases],'prototype_family_witness':cases[0]['template']} for k,cases in ours_post['new'].items()}
v.need(comparands==post['new_kernel_instances_of_W42_family'],'novel helper IDs, W42 witnesses, or typed PCs')
policy_pin=json.loads(v.read(base/'generated/generated.json',v.CATALOG))['inputs']['policy']
policy={int(r['primary_va'],16):'offline:'+r['id'] for r in v.table(v.read(root/'tools/offline/checkpoints.tsv',policy_pin))
        if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
rows,selected=v.select(base,new/'inspection.tsv',policy)
ledger=(v.SITE_HEAD+'\n'+''.join(row.record()+'\n' for row in rows)).encode()
v.need(v.sha(ledger)==peer['post_digests']['sites.tsv'],'whole signed selection ledger')
calls=[]
branches=[]
by_form=Counter()
widths=Counter()
for row in rows:
    widths.update(bytes.fromhex(row.selectors))
    if row.kind!='stop':
        continue
    by_form[row.form+'/'+row.why]+=1
    info={'pc':hex(row.pc),'target':None if row.target is None else hex(row.target),'reason':row.why}
    if row.form=='CALL':
        calls.append(dict(info,entry=hex(row.entry)))
    else:
        branches.append(info)
v.need(calls==peer['retained_calls'] and branches==peer['required_branch_denials'] and by_form==post['stops_by_form'], 'exact denied records')
v.need({str(k):n for k,n in widths.items()}==peer['selector_value_counts'] and sum(widths.values())==peer['per_row_selector_bytes'], 'selectors')
v.need(len(selected)==peer['active']['absent_site_bytes'] and peer['incomplete_wholly_omitted']==['0x721040'] and
       not any(row.entry==0x721040 for row in rows), 'withheld records')
source=v.read(new/'sources/review.cpp',peer['post_digests']['review.cpp']).decode('ascii').splitlines()
locations=v.table(v.read(new/'sources/locations.tsv',peer['post_digests']['locations.tsv']))
word_counts=Counter()
for row,loc in zip(rows,locations,strict=True):
    offset=int(loc['line'])-1
    v.need((loc['pc'],loc['entry'],loc['end'])==(hex(row.pc),hex(row.entry),hex(row.end)) and source[offset]=='case '+hex(row.pc)+':','PC coordinate')
    signed={n for _,_,ins in row.ops for t,n,w in ins if t in ('const','ram')}
    for value in re.findall(r',(0x[0-9a-f]+)u(?:ll)?',source[offset+2]):
        literal=int(value,16)
        v.need(not literal or literal in signed,'foreign literal')
        word_counts['argument_words']+=1
        word_counts['signed_typed_source_literals' if literal in signed else 'other_generated_zero']+=1
v.need(word_counts==post['kernel_literal_witness'],'typed argument correspondence')
print(json.dumps(dict(peer_post_sha256=v.sha(raw),status='OK',ledger_sha256=v.sha(ledger),cases=len(rows),
                      cuts=len(peer['block_starts']),call_holds=len(calls),branch_holds=len(branches),
                      comparison_templates=comparands,selectors=sum(widths.values()),arguments=word_counts),indent=2))
