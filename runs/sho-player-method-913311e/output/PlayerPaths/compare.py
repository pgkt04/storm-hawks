"""Compare independently produced, already static PlayerPaths and PlayerExposure receipts."""
import argparse,hashlib,json
from pathlib import Path

def read(p):
    b=p.read_bytes();return json.loads(b),hashlib.sha256(b).hexdigest()
def same(a,b,k):
    if a!=b:raise ValueError('mismatch: '+k+': '+str(a)[:200]+' vs '+str(b)[:200])

def main():
    p=argparse.ArgumentParser();p.add_argument('mine',type=Path);p.add_argument('peer',type=Path);a=p.parse_args();m,mh=read(a.mine);z,zh=read(a.peer);same((m['baseline'],m['catalog'],m['index'],m['approved']),(z['baseline'],z['baseline_catalog'],z['baseline_index'],z['approved']),'signed inputs');g=m['trial_independent_of_selection'];pl=z['methods']['0x43d430'];src=pl['identity'];rolemap={'PE-entry':'entry','C-callback':'C-callback','native-review':'review-only','raw-installer':'installer','installer-owner':'installer-owner','handler':'handler','exit-callback':'exit','exit-register':'registration','C++-root':'constructor','W22-preserved-held':'W22-hold','service-refusal':'not-service','frame':'typed-frame','policy':'denied','bind':'bind','invoke':'invoke','data':'data','initializer':'initializer','service':'service','sync-creator':'creator','sync-creator-owner':'creator-owner','method-creator-member-witness':'member-call','switch-identities':'switch-fields','W39-registration-witness':'helper-call-0x65a6a0-owner'}
    same(m['projected']['sites'],z['projection']['sites'],'sites');same(m['projected']['owners'],z['projection']['owners'],'owners');same(m['projected']['old_edges']+len(m['projected']['new_ordinary_calls_selected']),z['projection']['edges'],'exact ordinary call count');same(g['call_triples'],{p:[v['target'],v['resume']] for p,v in src['ordinary_records_if_owned'].items()},'all seven triples');same(g['held_cancel_indirect_stops'],z['methods']['0x44ff10']['indirect_refusals'],'held CALLIND sites');same(g['old_returnable'],z['labels_with_return_witness']['matched'],'baseline productivity');same(m['signed_old_startup_W38']['registration_row'],pl['constructor_slot'],'slot 296 full historical ledger');
    for name,e in [('player','0x43d430'),('cancelCallback','0x44ff10')]:same(sorted(m['annotation_only'][name]['source_line_ids']),sorted(z['methods'][e]['identity']['use_source_lines']),name+' source physical use labels');
    alias=m['signed_old_startup_W38']['retained_W40_words']; original=z['raw_observations_not_authority'];same(len(original),6,'six retained foreign words')
    for x in original:
        q=alias[x['cell']];same((q['bytes_le'],q['unaligned_word_as_VA']),(x['observed'],x['raw']),'raw '+x['cell']);same(x['W40_hold_retained'],True,x['cell']+' W40 observation retained')
        if 'record_va' in x:same(q['resolved_RVA_as_VA'],x['record_va'],'distinct base+RVA')
        else:same([x['cell'],q['signed_target'],q['signed_resume']],x['old_call'],'unrelated ordinary E8')
    root_pairs={}
    for left,right in rolemap.items():
        same(m['roles'][left],z['roles'][right],'role roster '+left)
        if left not in m['roots_unchanged_projected_by_no_foreign_predecessor']['matched']:continue
        for mode in ['matched','liberal']:
            old=m['roots_unchanged_projected_by_no_foreign_predecessor'][mode][left];oth=z['origins'][right][mode];same(old['owned_labels'],oth['labels'],mode+' prior owned origins '+left);same(old['candidate'],oth['method_labels'],mode+' no method '+left)
        root_pairs[left]=right
    eq={};per_target={}
    for key,peer in [('matched','matched'),('liberal','liberal'),('first_generated_effect','first-effect'),('first_protected_or_effect','first-protected')]:
        mine=g['cuts'][key];target=mine['hypothetical-player'];der=mine['trial_derivative_vs_qualified_old_callers'];other=pl['models'][peer];old=other['external'];same(target['labels'],other['whole_cut'],peer+' full cut');same(target['candidate'],other['local_labels'],peer+' local exact labels');same(target['local_possible_returns'],other['ret_labels'],peer+' reachable RET');same(target['stopped_sites'],old['terminal_sites'],peer+' stopped sites and reasons');same(target['service_rows'],{p:s.partition(':')[2] for p,s in old['effect_sites'].items() if s.startswith('service:')},peer+' actual service IDs');same(der['external_cut'],old['labels'],peer+' old external rows');same(der['candidate_local_nonreturn'] if key!='liberal' else [],other['blocked_local_calls'],peer+' locally nonreturning calls');same(mine['named-registration']['labels'],other['registrar']['labels'],peer+' named registration cut');same(mine['named-registration']['stopped_sites'],other['registrar']['terminal_sites'],peer+' named-registration stops');same(mine['named-registration']['candidate'],other['register_or_exit_method_hits'],peer+' registrar method contacts');
        same(target['missing_or_cross_owner_successor'],old['unmapped_or_cross_owner'],peer+' all terminal edges accounted');hc=mine['held_cancel_only'];ho=z['methods']['0x44ff10']['models'][peer];same((hc['local_labels'],hc['nonreturning_local_calls'],hc['retained_indirect_stop'],hc['local_RET'],hc['whole_cut']),(ho['local_labels'],ho['blocked_local_calls'],ho['retained_indirect_stops'],ho['ret_labels'],ho['whole_cut']),peer+' separate held-only cut');
        if 'prior_witnesses' in z:
            ww=z['prior_witnesses'][peer];same(der['external_cut'],ww['old_cone_union'],peer+' external union');same(der['external_already_in_PE_entry_cut'],ww['pe_intersection'],peer+' old PE intersection');same(set(der['trial_services_not_in_PE_cut']),set(ww['service_not_in_pe_cut']),peer+' services not PE-activated');
            for t,packet in der['target_packets'].items():
                wd=ww['by_target'][t];same((packet['old_callee_rows'],packet['old_eligible_ordinary_calls'],packet['old_witness_entry_call_target'][:2]),(wd['cone'],wd['eligible_sites'],wd['owner_call']),peer+' per-existing-callee cone/caller/owner '+t)
        if key in ('matched','liberal'):
            same(len(target['structurally_nonreturning_calls']),old['nonproductive'],peer+' old nonproductive calls');same(g['all_origins'][key]['entry_preimage'],other['local_preimages']['0x43d430'],peer+' true-entry preimage');same(g['all_origins'][key]['lower_preimage'],other['local_preimages']['0x43d3b0'],peer+' lower preimage')
        eq[peer]={'whole_cut':target['labels'],'external_cut':der['external_cut'],'identical_stopped_reasons':len(target['stopped_sites']),'identical_service_labels':len(target['service_rows']),'identical_named_registration_labels':mine['named-registration']['labels']['count']}
        for t,v in der['target_packets'].items():
            srcs=z['all_prior_records'][t]['all_target_column_sources'];pcs=sorted(int(x['site'],16) for x in srcs if x['kind']=='call' and peer in x['local_label_reached']);d=hashlib.sha256(b''.join(n.to_bytes(4,'little') for n in pcs)).hexdigest();same(v['old_eligible_ordinary_calls'],{'count':len(pcs),'sha256_le32':d},peer+' directly eligible caller set '+t);per_target[peer+':'+t]=len(pcs)
    print(json.dumps({'status':'CHECK PlayerExposure: OK','baseline':m['baseline'],'receipt_inputs_sha256':{'PlayerPaths':mh,'PlayerExposure':zh},'compared_exact_roles':rolemap,'compared_owned_root_cut_pairs':root_pairs,'four_exact_trial_comparisons':eq,'qualified_shared_ordinary_caller_sets':per_target,'cancelCallback':'two mandatory held unresolved sites identical','runtime_authority':False},sort_keys=True,indent=2))
if __name__=='__main__':main()
