"""Cross-check the peer's saved raw data, not its verifier or a peer review."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from activation import Counter, hx, json, number, require, seal, sha, tab

names={'frame':'typed-frame','checkpoint_evidence':'all-evidence','prior_all_method':'old-method','prior_dormant_method':'recent-method',
       'method_creator':'method-creator-call','prior_script':'script','member_creator_reference':'member-method-creator-reference',
       'activation':'activation-without-call','historical_method_witness':'method-witness'}

def role(key):
    return names.get(key,key.replace('_','-'))


def compare(local, peer):
    left=json.loads((local/'summary.json').read_bytes())
    history=left['predecessor']
    records=json.loads((local/'bodies.json').read_bytes())
    cones=json.loads((local/'adjacency.json').read_bytes())
    raw={key:(peer/key).read_bytes() for key in ('summary.json','bodies.json','calls.tsv','rows.tsv','proposed.tsv')}
    other=json.loads(raw['summary.json'])
    entries=json.loads(raw['bodies.json'])
    require(not other['authority'] and not left['authorization'] and not other['post_checked'],'not preflight evidence')
    require(records.keys()==entries.keys() and raw['proposed.tsv']==(local/'proposed.tsv').read_bytes(),'peer roster')
    require((other['projection']['sites_sha256'],other['selected'])==(left['projection']['sites_sha256'],left['projection']['labels']),'projected labels')
    require(other['pins']=={'sites':history['baseline'],'catalog':history['catalog'],'index':history['index'],'owners':history['owners']},'baseline')
    require(other['kinds']==history['kinds'] and (other['returnable'],other['pre_effect_returnable'])==(history['returnable'],history['clean_returnable']),'old graph')
    require({r['site']:[r['target'],r['own_resume']] for r in other['old_handler_calls']}==history['prior_handler_calls'],'old handler calls')
    counts=Counter()
    for r,d in other['old_roots'].items():
        ours=history['roots'][role(r)]
        require(ours['seeds']=={'count':d['roots'],'sha256_le32':d['roots_sha256']},'seed set '+r)
        for m,n in (('matched','matched'),('loose','all_own_resumes')):
            require(ours[m]=={'count':d[n]['labels'],'sha256_le32':d[n]['sha256_ordered_le32'],'hits':d[n]['hits']},'seed reach '+r)
            counts['prior_root_sets']+=1
    for key,group in other['old_edge_role_contacts'].items():
        for k,(n,h,_) in group.items():
            require(history['old_edge_roles'][role(key)][k]=={'count':n,'sha256_le32':h},'edge roles '+key+'/'+k)
            counts['edge_role_digests']+=1
    require(cones.keys()==other['prior_callee_profiles'].keys(),'callee roster')
    for t,rec in other['prior_callee_profiles'].items():
        mine=cones[t]['first_effect']
        require((mine['count'],mine['sha256_le32'],mine['matched_returnable'])==(rec['first_effect_graph_size'],rec['graph_sha256'],rec['old_entry_matched_return']),'callee profile '+t)
        require(mine['terminals']=={k:{'count':v['count'],'sha256_le32':v['sha256']} for k,v in rec['cuts'].items()},'callee cuts '+t)
        counts['first_effect_callees']+=1
        counts['first_effect_terminal_sets']+=len(rec['cuts'])
    local_rows={r['va']:r for r in tab((local/'rows.tsv').read_bytes())}
    seen=set()
    for row in tab(raw['rows.tsv']):
        pc=row['pc'];k=local_rows[pc];m=k['mnemonic']
        require(pc not in seen and (k['size'],k['ops'],k['owner'],m)==(row['size'],row['ops'],row['entry'],row['mnemonic']),'row '+pc)
        seen.add(pc)
        kind=k['kind'];reason=k['reason']
        if kind=='branch':
            if m=='MOVSD.REP':expected='held-other-control'
            elif k['target'] not in local_rows or local_rows[k['target']]['owner']!=k['owner']:expected='external-tail'
            else:expected='local-jump' if m=='JMP' else 'local-conditional'
        elif kind=='stop':
            expected={'call-thunk':'withdrawn-thunk','call-unresolved-entry':'withdrawn-unresolved-entry','not-near-direct-call':'held-indirect',
                      'indirect-or-local-branch':'held-indirect-or-branch-shape','out-of-body-branch':'held-unowned-branch'}[reason]
        else:expected={'native':'noncontrol','call':'ordinary-triple','ret':'near-return'}[kind]
        require(row['disposition']==expected and row['target']==('' if m=='MOVSD.REP' else k['target']),'disposition '+pc)
        counts['rows']+=1
    require(seen==local_rows.keys(),'missing peer row')
    seen=set()
    for row in tab(raw['calls.tsv']):
        p=row['pc'];k=local_rows[p];rec=records[row['entry']]
        require(p not in seen and k['mnemonic']=='CALL' and row['entry']==k['owner'] and row['own_resume']==hex(number(p)+int(k['size'])) and row['target']==k['target'],'call record '+p)
        seen.add(p)
        if k['target']:
            require(rec['external'][p]['old_calls']==int(row['existing_ordinary_edges']),'old caller count '+p)
        if p in rec['ordinary']:
            require(rec['ordinary'][p]==[row['target'],row['own_resume']],'ordinary triple '+p)
            require((row['old_callee_return_proof']=='returns')==cones[row['target']]['first_effect']['matched_returnable'],'return proof '+p)
            counts['ordinary']+=1
        else:
            require(p in rec['withdrawn'],'uncategorized CALL '+p)
            counts['denied_or_withdrawn']+=1
    require(seen=={p for p,r in local_rows.items() if r['mnemonic']=='CALL'},'missing peer call')
    for e,r in entries.items():
        ours=records[e]
        require((r['candidate'],r['rows'],sorted(r['labels']))==(not ours['hold'],ours['rows'],sorted('/'.join(x[:3]) for x in ours['labels'])),'scope or labels '+e)
        for a,b in (('matched','matched_possible'),('loose','all_own_resumes'),('first_effect','before_effect')):
            mine=ours['models'][a];theirs=r[b]
            require(seal(map(number,mine['local']))=={'count':theirs['rows'],'sha256_le32':theirs['sha256_ordered_le32']},'local set '+e+'/'+a)
            require(mine['external']=={'count':theirs['external_rows'],'sha256_le32':theirs['external_sha256_ordered_le32']},'external set '+e+'/'+a)
            require(set(mine['cuts'])-set(mine['returns'])==set(theirs['cuts']),'cut labels '+e+'/'+a)
            for key in ('returnable','returns','resumes'):
                require(mine[key]==theirs[key],key+' '+e+'/'+a)
            require(set(mine['calls'])==set(theirs['call_sites'])-set(theirs['held_call_sites']),'reached calls '+e+'/'+a)
            counts['matched_body_models']+=1
        counts['bodies']+=1
    return dict(counts=counts,peer_sha256={k:sha(v) for k,v in raw.items()},sites=left['projection']['sites_sha256'],wire=left['proposal_sha256'])


if __name__=='__main__':
    directory=Path(__file__).resolve().parent
    print(json.dumps(compare(directory,directory.parent/'GapCensus'),sort_keys=True,indent=2))
