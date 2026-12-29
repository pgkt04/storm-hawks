"""Direct comparison of independent W41 artifacts (not a review of another check)."""
from pathlib import Path
from collections import Counter,defaultdict
import argparse,csv,json,sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from prior import ok,sha,sig,n,tab

def review(ours,theirs):
    hashes={}
    def raw(p,k):
        b=(p/k).read_bytes();hashes[f'{p.name}/{k}']=sha(b);return b
    def record(p,k):return json.loads(raw(p,k))
    s=record(ours,'summary.json');b=record(ours,'bodies.json');r=list(tab(raw(ours,'rows.tsv')));cs=list(tab(raw(ours,'calls.tsv')));pb=record(theirs,'bodies.json');ps=record(theirs,'summary.json');base=record(theirs,'baseline.json');pt={v['va']:v for v in tab(raw(theirs,'rows.tsv'))}
    wire=raw(ours,'proposed.tsv');ok(wire==raw(theirs,'proposed.tsv') and sha(wire)==s['proposal_sha256']==ps['proposal_sha256'],'roster mismatch');ok(base['index']==s['pins']['index'] and base['baseline']==s['pins']['sites'] and base['kinds']==s['kinds'] and base['edges']==s['edges'],'W41 old graph');ok(base['returnable']==s['returnable'] and base['clean_returnable']==s['pre_effect_returnable'],'return fixed points');ok({h['site']:[h['target'],h['own_resume']] for h in s['old_handler_calls']}==base['prior_handler_calls'],'handler calls')
    ok(pb.keys()==b.keys() and set(pt)=={v['pc'] for v in r},'domain');selected=set(s['selected']);kind_count=Counter();calls=defaultdict(dict);withdrawn=defaultdict(dict);code={'held-indirect':'not-near-direct-call','withdrawn-unresolved-entry':'call-unresolved-entry','withdrawn-thunk':'call-thunk'}
    for v in cs:
        k=v['control'];a=v['pc'];e=v['entry']
        if k=='ordinary-triple':calls[e][a]=[v['target'],v['own_resume']]
        else:withdrawn[e][a]=code[k];ok(pt[a]['reason']==code[k] and pt[a]['kind']=='stop','withdrawal:'+a)
    for e,p in pb.items():ok(p['ordinary']==calls[e] and {a:w for a,w in p['withdrawn'].items() if pt[a]['mnemonic']=='CALL'}==withdrawn[e],'body calls or stops:'+e)
    ks={'noncontrol':'native','ordinary-triple':'call','near-return':'ret','local-jump':'branch','local-conditional':'branch','external-tail':'branch','held-unowned-branch':'stop','held-indirect':'stop','held-indirect-or-branch-shape':'stop','withdrawn-thunk':'stop','withdrawn-unresolved-entry':'stop'}
    for v in r:
        a=v['pc'];p=pt[a];k=v['disposition'];ok([v['entry'],v['size'],v['ops'],v['mnemonic']]==[p['owner'],p['size'],p['ops'],p['mnemonic']],'site identity:'+a)
        if k in ks:ok(p['kind']==ks[k] and p['target']==v['target'],'forecast status:'+a)
        else:ok(k=='held-other-control' and v['entry'] not in selected and p['owner']==v['entry'] and p['mnemonic']=='MOVSD.REP','unexpected held compound')
        if v['entry'] in selected:kind_count[p['kind']]+=1
    mismatch=[];fields=Counter();total=0
    for e,p in pb.items():
        for m,pk in (('matched_possible','matched'),('all_own_resumes','loose'),('before_effect','first_effect')):
            d=b[e][m];pp=p['models'][pk];compare={'local':d['sha256_ordered_le32']==sig(map(n,pp['local'])),'returns':d['returns']==pp['returns'],'returnable':d['returnable']==pp['returnable'],'calls':d['call_sites']==pp['calls'],'own_resumes':d['resumes']==pp['resumes'],'external':d['external_sha256_ordered_le32']==pp['external']['sha256_le32'] and d['external_rows']==pp['external']['count'],'cuts':set(d['cuts'])|set(d['returns'])==set(pp['cuts'])};total+=1
            for field,value in compare.items():
                if value:fields[field]+=1
                else:mismatch.append((e,pk,field))
    ok(not any(e in selected for e,_,_ in mismatch),'proposed body graph mismatch:'+str(mismatch[:5]));rootmap={'activation':'activation','allocation':'allocation','bind':'bind','checkpoint':'checkpoint','checkpoint_evidence':'all-evidence','constructor':'constructor','creator_owner':'creator-owner','data':'data','denied':'denied','denied_target':'denied-target','exit':'exit','frame':'typed-frame','handler':'handler','installer':'installer','installer_owner':'installer-owner','invoke':'invoke','member_creator_reference':'member-method-creator-reference','method_creator':'method-creator-call','method_creator_owner':'method-creator-owner','native_review':'native-review','prior_all_method':'old-method','prior_script':'script','registration':'registration','registration_owner':'registration-owner','service':'service','switch':'switch'}
    for k,pk in rootmap.items():
        for mode,pm in [('matched','matched'),('all_own_resumes','loose')]:
            ours0=s['old_roots'][k][mode];peer=base['roots'][pk][pm];ok((ours0['labels'],ours0['sha256_ordered_le32'],ours0['hits'])==(peer['count'],peer['sha256_le32'],peer['hits']),'root labels:'+k+'/'+mode)
    return dict(authority=False,proposal=sha(wire),old_roots_compared=2*len(rootmap),candidate_and_hold_rows=len(pb),all_sites=len(r),ordinary=sum(map(len,calls.values())),withdrawn_or_indirect_calls=sum(map(len,withdrawn.values())),selected_status=dict(kind_count),models=total,per_field_agreement=fields,held_model_differences=mismatch,inputs=hashes)

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('ours',type=Path);p.add_argument('theirs',type=Path);p.add_argument('--output',type=Path);a=p.parse_args();result=review(a.ours,a.theirs);raw=(json.dumps(result,indent=2,sort_keys=True)+'\n').encode('ascii');
    if a.output:a.output.write_bytes(raw)
    print(json.dumps({k:v for k,v in result.items() if k!='inputs'},sort_keys=True))
