"""Compare independent sealed W40 data receipts. Does not load the other reviewer's code."""
import hashlib
import json
import struct
from pathlib import Path

D=Path(__file__).parent
SIB=D.parent/'PlayerPaths'
PAIRS={'C++-root':'constructor','C-call':'initializer','C-callback':'C-callback','PE-entry':'entry',
       'W22-getter-closure':'W22-all-clear','W22-preserved-held':'W22-hold','W22-script-witness':'W22-script-witness',
       'W39-all-annotation-witnesses':'label-witness','W39-registration-witness':'helper-call-0x65a6a0-owner',
       'W40-four-previous-owner':'prior-four','allocation':'allocation','bind':'bind','cancel-registration':'named-registration-0x44ff10',
       'checkpoint':'checkpoint','checkpoint-evidence':'checkpoint-reference','data':'data','descriptor-gap':'unlisted-descriptor-pair',
       'exit-callback':'exit','exit-register':'registration','exit-register-owner':'registration-owner','frame':'typed-frame',
       'gated-destination':'denied-target','handler':'handler','held-C++-dispatcher':'held-C++-dispatcher','initializer':'initializer',
       'installer-owner':'installer-owner','invoke':'invoke','listed-installer':'listed-installer','method-creator-member-witness':'member-call',
       'named-exit':'named-exit-0x43d430','named-registration':'named-registration-0x43d430','native-review':'review-only',
       'old-resume':'resume','owner':'old-entry','policy':'denied','previous-authority-evidence':'prior-approval-literal',
       'raw-installer':'installer','resolved-handler':'protected-record','service':'service','service-refusal':'not-service',
       'switch':'switch','switch-identities':'switch-fields','sync-creator':'creator','sync-creator-owner':'creator-owner',
       'thunk':'thunk','timestamp':'timestamp','window-procedure':'window-procedure'}
SEALS={}


def load(path):
    b=path.read_bytes(); SEALS[str(path.relative_to(D.parent))]=hashlib.sha256(b).hexdigest()
    return json.loads(b)


def seal(hex_values):
    numbers=sorted(int(v,16) for v in hex_values)
    return dict(count=len(numbers),sha256_le32=hashlib.sha256(struct.pack('<%dI'%len(numbers),*numbers)).hexdigest())


def eq(label,left,right):
    if left!=right: raise ValueError(f'{label}: {str(left)[:180]} vs {str(right)[:180]}')


def main():
    a=load(D/'w40-player.json'); b=load(SIB/'w40-player.json')
    keep=load(D/'w40-empty.json'); alt=load(SIB/'w40-empty-post.json')
    for left,right in ((a,b),(keep,alt)):
        for here,there in (('baseline','baseline'),('baseline_catalog','catalog'),('baseline_index','index'),('approved','approved')):
            eq(here,left[here],right[there])
        for key in ('owners','sites'): eq(key,left['projection'][key],right['projected'][key])
        eq('scope',left['projection']['runtime_authority'],False)
        eq('no new arrival',right['projected']['new_privileged_entries_or_resumes_from_old_origins'],0)
        eq('ordered additions',{s:[t,r] for s,t,r in left['projection']['new_ordinary_edges']},right['projected']['new_ordinary_calls_selected'])
    eq('old identity checked',keep['projection']['post_checked'],True)
    eq('peer identity',alt['post']['static_rows_checked'],True)
    eq('unchanged identity evidence',a['methods'],keep['methods']);eq('peer invariant trial',b['trial_independent_of_selection'],alt['trial_independent_of_selection'])
    t=b['trial_independent_of_selection']; player=a['methods']['0x43d430']; held=a['methods']['0x44ff10']
    eq('root labels',a['labels_with_return_witness']['matched'],t['old_returnable'])
    eq('held indirect',held['indirect_refusals'],t['held_cancel_indirect_stops'])
    eq('ordinary triples',{k:[v['target'],v['resume']] for k,v in player['identity']['ordinary_records_if_owned'].items()},t['call_triples'])
    eq('new return labels',player['models']['matched']['local_may_return'],t['local_may_return'])
    eq('projected productivity',a['labels_with_return_witness']['matched']+len(t['local_may_return']),t['potential_returnable_after'])
    for r in a['raw_observations_not_authority']:
        x=b['signed_old_startup_W38']['retained_W40_words'][r['cell']]
        eq('retained collision '+r['cell'],[r['observed'],r['raw'],r['raw_as_VA_is_listed_start'],r.get('record_va'),True],
           [x['bytes_le'],x['unaligned_word_as_VA'],x['points_at_listed_start_if_read_as_VA'],x.get('resolved_RVA_as_VA'),x['no_edge']])
        if 'old_call' in r: eq('cross-field triple',r['old_call'],[r['cell'],x['signed_target'],x['signed_resume']])
    for rec in (player,held):
        label=rec['identity']['label']; peer=b['annotation_only'][label['name']]
        eq('use lines',rec['identity']['use_source_lines'],peer['source_line_ids']);eq('W39 line',label['line'],peer['W39_export_line']);eq('no native authority',peer['native_authority'],False)
    eq('signed registration',player['constructor_slot'],b['signed_old_startup_W38']['registration_row'])
    old_origins=[]
    for peer,own in PAIRS.items():
        eq('role '+peer,a['roles'][own],b['roles'][peer])
        for mode in ('matched','liberal'):
            ref=b['roots_unchanged_projected_by_no_foreign_predecessor'][mode].get(peer)
            if ref is not None and own in a['origins']:
                eq('previous group '+peer,a['origins'][own][mode]['labels'],ref['owned_labels'])
                eq('previous disjoint '+peer,ref['candidate'],[]); old_origins.append([peer,mode])
    counted=0
    for target,record in t['direct_callee_old_qualified_callers'].items():
        got=[]
        for row in a['all_prior_records'][target]['all_target_column_sources']:
            if row['kind']!='call':continue
            got.append([row['site'],row['owner'],'call',*[k in row['local_label_reached'] for k in ('matched','liberal')]])
        eq('old call and both eligibilities '+target,got,record['eligible_evidence']);counted+=len(got)
    matrices={}; vectors=0
    for tag,other in (('matched','matched'),('liberal','liberal'),('first-effect','first_generated_effect'),('first-protected','first_protected_or_effect')):
        x=player['models'][tag]; peer=t['cuts'][other]; pw=a['prior_witnesses'][tag]; dw=peer['trial_derivative_vs_qualified_old_callers']
        eq('external labels '+tag,pw['old_cone_union'],dw['external_cut']);eq('PE intersection '+tag,pw['pe_intersection'],dw['external_already_in_PE_entry_cut'])
        eq('effect difference '+tag,pw['service_not_in_pe_cut'],dw['trial_services_not_in_PE_cut'])
        eq('targets '+tag,pw['by_target'].keys(),dw['target_packets'].keys())
        for target,v in pw['by_target'].items():
            c=dw['target_packets'][target]; eq('caller '+target,v['eligible_sites'],c['old_eligible_ordinary_calls'])
            eq('caller sites '+target,v['eligible_sites'],seal(c['old_eligible_site_list']))
            eq('callee labels '+target,v['cone'],c['old_callee_rows']);eq('callee stops '+target,v['terminal_sites'],seal(c['old_stops']));vectors+=1
        for key,cut in [('hypothetical-player',x['external']),('named-registration',x['registrar']),('held-registration',held['models'][tag]['registrar'])]:
            r=peer[key];local=key=='hypothetical-player'
            eq('labels '+key+tag,x['whole_cut'] if local else cut['labels'],r['labels'])
            eq('stops '+key+tag,cut['terminal_sites'],r['stopped_sites'])
            eq('service '+key+tag,{k:v.split(':',1)[1] for k,v in cut['effect_sites'].items() if v.startswith('service:')},r['service_rows'])
            eq('no-return '+key+tag,set(cut['cut_relative_nonproductive_sites'])|set(x['blocked_local_calls'] if local else []),set(r['structurally_nonreturning_calls']))
        eq('player labels '+tag,x['local_labels'],peer['hypothetical-player']['candidate'])
        if tag in ('matched','liberal'):
            for key,role in [('PE-entry','entry'),('virtual-caller','virtual-caller')]: eq(key+tag,a['origins'][role][tag]['labels'],peer[key]['labels'])
            eq('preimage start',t['all_origins'][tag]['entry_preimage'],x['local_preimages']['0x43d430'])
            eq('preimage body',t['all_origins'][tag]['lower_preimage'],x['local_preimages']['0x43d3b0'])
        matrices[tag]=dict(labels=x['whole_cut'],external=pw['old_cone_union'],targets=len(pw['by_target']),intersection=pw['pe_intersection'])
    return {'peer':'PlayerPaths','status':'OK: W40 forecast and unchanged empty identity only','receipts':SEALS,
            'pairs':PAIRS,'role_sets':len(PAIRS),'owned_origin_cuts':old_origins,'eligible_vectors':vectors,'all_old_ordinary_records':counted,
            'cuts':matrices,'post_W41_checked':False,'native_authority':False}


if __name__=='__main__': print(json.dumps(main(),sort_keys=True,indent=1))
