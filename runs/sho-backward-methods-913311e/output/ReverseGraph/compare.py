"""Compare static reports as inert data; never import the other model."""
from pathlib import Path
import json
from hashlib import sha256

here=Path(__file__).resolve().parent
peer=here.parent/'BackCalls'

def same(a,b,key):
    if a!=b:
        raise ValueError(str(key)+': '+str(a)[:240]+' != '+str(b)[:240])

left=(here/'pre.json').read_bytes(); right=(peer/'pre.json').read_bytes()
a=json.loads(left); b=json.loads(right)
same((here/'proposed.tsv').read_bytes(),(peer/'proposed.tsv').read_bytes(),'proposal')
for k in ('baseline','catalog','index','eligible','selected'):
    same(a[k],b[k],k)
p=a['projection']; q=b['selected_projection']
same(p['files']['sites.tsv'],q['site_sha256'],'sites')
same(p['returns'],q['returnable_labels'],'return count')
same(p['added_edges'],q['new_ordinary_calls'],'new triples')
roles={'denied':'policy','typed-frame':'frame','script':'prior-script-owner','native-review':'review','exit':'exit-callback','previous-authority':'prior-authority-witness','registration':'atexit-registration','installer':'raw-installer','allocation':'allocation-site','denied-target':'gated-callee','all-evidence':'checkpoint-evidence','not-service':'service-refusal'}
modes={'matched':'matched','loose':'loose_own_resume','first_effect':'first_effect'}
matched_roles=[]
for k,v in a['roles'].items():
    if k in ('checkpoint-evidence','activation'): continue
    key=roles.get(k,k)
    if key in b['roles']:
        same(v,b['roles'][key],k); matched_roles.append(k)
seeds=b['old_graph']['prior_seed_reachability']
same({roles.get(k,k) for k in a['prior_seeds']},set(seeds),'prior seed classes')
for k,vs in a['prior_seeds'].items():
    for mode,d in vs.items():
        same(dict(d,candidate_labels=[]),seeds[roles.get(k,k)][modes[mode]],(k,mode))
for dest,info in a['owner_adjacency'].items():
    same(info['owners'],b['W22_ownerwide_routes'][dest]['owner_count'],dest)
same(a['methods'].keys(),b['methods'].keys(),'entries')
site_count=call_count=raw_count=model_count=0
for entry,r in a['methods'].items():
    s=b['methods'][entry]
    row='\t'.join([entry,s['name'],s['registration'],s['slot'],s['lower_destination'],s['ranges']]); same(r['row'],row,'identity')
    same((r['instruction_count'],r['byte_count'],bool(r['hold'])),(s['rows'],s['bytes'],bool(s['held'])),entry)
    site_count+=s['rows']
    same(r['role_hits'],s['protected_local'],'protected')
    same({k:'not-near-direct-call' for k in r['indirect_stops']},s['existing_indirect_stops'],'indirect')
    same([[x['source'],x['target']] for x in r['words']],s['ingress']['absolute'],'raw LE32')
    raw_count+=len(r['words'])
    same(r['models']['matched']['returnable'],s['trial_returnable_local'],'all-start returns')
    other=s['outgoing_calls'];same(r['calls'].keys(),other.keys(),'callers')
    for pc,call in r['calls'].items():
        z=other[pc];call_count+=1
        same((entry,call['target'],call['resume'],call['callee_may_return']),(call['owner'],z['target'],z['own_resume'],z['old_callee_may_return']),pc)
    for mode,rec in r['models'].items():
        z=s['models'][modes[mode]]; model_count+=1
        for x,y in [('labels','local_labels'),('returns','local_returns'),('calls','local_call_sites'),('resumes','local_call_resumes_possible'),('all_labels','all_labels'),('terminals','terminals')]:
            same(rec[x],z[y],(entry,mode,x))
        same(set(rec['external_roles'].get('service',[])),set(z['old_service_labels']),'service contacts')
        c=s['isolated_constructor'][modes[mode]]
        same(rec['creator_labels'],c['local_labels'],'constructor labels')
        same(rec['creator_contacts'],c['creator_contacts'],'constructor contacts')
        same([],c['method_contacts'],'constructor activation')
        for k in ('handler','creator','refused-creator','refused-thread-creator','typed-frame','bind','invoke','registration','exit','installer-owner','member-method-creator-helper','method-creator-helper','descriptor-helper','script','allocation'):
            same(rec['external_roles'].get(k,[]),z['role_contacts'].get(roles.get(k,k),[]),(entry,mode,k))
print(json.dumps(dict(result='OK',ours=sha256(left).hexdigest(),peer=sha256(right).hexdigest(),roles=matched_roles,origin_sets=2*len(seeds),models=model_count,sites=site_count,direct=call_count,raw_le32=raw_count,adjacency=len(a['owner_adjacency']),projected=len(p['added_edges'])),indent=2))
