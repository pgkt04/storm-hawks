"""Join two independently computed plain JSON receipts. Read only; no trust in either as approval."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path


def ck(t,msg):
    if not t:raise ValueError(msg)

def pin(p,h):
    b=p.read_bytes();ck(hashlib.sha256(b).hexdigest()==h,'digest '+str(p));return b

def same(name,a,b):
    ck(a==b,name+' differs: '+str(a)[:220]+' vs '+str(b)[:220]);return a


def compare(a,b):
    check=Counter(); extra=[]
    for k in ('baseline','catalog','index','selected','eligible'):same(k,a[k],b[k])
    same('approval',a['approved_sha256'],b['approval_sha']);ck(b['authority'] is False,'peer claims authority');
    same('source edges',a['old_graph']['calls_and_initializer'],b['edges']);same('baseline returns',a['old_graph']['returnable_labels'],b['returns']);p=a['selected_projection'];q=b['projection'];same('projected returns',p['returnable_labels'],q['returns']);same('projected calls',p['new_ordinary_calls'],q['added_edges']);same('all-row projected sites',p['site_sha256'],q['files']['sites.tsv']);ck(q['post_checked'] is False and p['host_checked'] is False,'this is a projection, not host evidence');
    roles={'registration':'atexit-registration','all-evidence':'checkpoint-evidence','allocation':'allocation-site','denied':'policy','denied-target':'gated-callee','exit':'exit-callback','installer':'raw-installer','native-review':'review','not-service':'service-refusal','previous-authority':'prior-authority-witness','script':'prior-script-owner','switch-cut':'switch-identity','typed-frame':'frame'}
    for k,count in b['roles'].items():
        if k in ('activation','checkpoint-evidence'):continue # different seed definitions, not evidence of path differences
        n=roles.get(k,k)
        if n in a['roles']:same('role census '+n,a['roles'][n],count);check['role_census']+=1
    for k,old in b['prior_seeds'].items():
        n=roles.get(k,k);obs=a['old_graph']['prior_seed_reachability'][n]
        for mode,own in [('matched','matched'),('loose','loose_own_resume')]:
            same(k+'/'+mode,{key:obs[own][key] for key in ('sha256_le32','count')},old[mode]);ck(obs[own]['candidate_labels']==[],'seed reached method');check['old_seed_reach_digests']+=1
    same('method set',set(a['methods']),set(b['methods']))
    for entry,m in a['methods'].items():
        peer=b['methods'][entry];row='\t'.join([entry,m['name'],m['registration'],m['slot'],m['lower_destination'],m['ranges']]);same('identity and complete components '+entry,row,peer['row']);same('hold '+entry,bool(m['held']),bool(peer['hold']));ck(not m['protected_local'] and not peer['role_hits'] and not peer['exterior'],'protected role or foreign ingress '+entry);same('extent size',(m['rows'],m['bytes']),(peer['instruction_count'],peer['byte_count']));check['joined_instruction_rows']+=m['rows']
        literal=sorted(m['ingress']['absolute']);same('all absolute windows '+entry,literal,sorted([[w['source'],w['target']] for w in peer['words']]));check['absolute_words']+=len(literal)
        area=set()
        for part in m['ranges'].split(';'):
            lo,hi=[int(v,16) for v in part.split('-')];area.update(range(lo,hi+1))
        windows={(v[1],v[2],v[3]) for v in m['ingress']['relative'] if v[-1]=='embedded-source'};observed=set()
        for w in peer['raw_nonedge_windows']:
            if int(w['target'],16) in area:observed.add((w['pc'],w['target'],w['embedded_in']))
            else:extra.append([entry,w['pc'],w['target'],w['embedded_in']])
        same('embedded relative windows into actual owned bytes '+entry,windows,observed);check['embedded_body_windows']+=len(windows)
        cc=peer['creator'];same('creator identity',(m['registration'],m['slot'],m['isolated_constructor']['prior_ledger']['first_site']),(cc['registration'],cc['slot'],cc['ctor_first_site']));same('creator teardown',m['exit_registration'][cc['exit_call']][1],cc['teardown']);same('registrar callee',m['registration_calls'][cc['registrar_call']][0],'0x65a6a0');
        same('all ordinary call PCs',set(m['outgoing_calls']),set(peer['calls']));same('indirect denials',set(m['existing_indirect_stops']),set(peer['indirect_stops']));ck(bool(peer['getter_exposure_veto']),'missing inherited W22 getter exposure refusal')
        for pc,call in m['outgoing_calls'].items():
            c=peer['calls'][pc];same('ordinary edge '+pc,(entry,call['target'],call['own_resume'],call['old_callee_may_return']),(c['owner'],c['target'],c['resume'],c['callee_may_return']));check['ordinary_call_sites']+=1
        for mode,own in [('matched','matched'),('loose','loose_own_resume'),('first_effect','first_effect')]:
            first=m['models'][own];second=peer['models'][mode]
            for x,y in [('all_labels','all_labels'),('local_labels','labels'),('local_call_sites','calls'),('local_call_resumes_possible','resumes'),('local_returns','returns'),('terminals','terminals')]:same(entry+' '+mode+' '+x,first[x],second[y])
            same('external labels',first['all_labels']['count']-len(first['local_labels']),second['external_count']);same('creator-labels',m['isolated_constructor'][own]['local_labels'],second['creator_labels']);same('creator contacts',m['isolated_constructor'][own]['creator_contacts'],second['creator_contacts']);ck(not m['isolated_constructor'][own]['method_contacts'],'registration became ingress');check['cut_models']+=1
            if mode=='matched':same('normal-returnable local starts',m['trial_returnable_local'],second['returnable'])
            sr=second['external_roles'];fr=first['role_contacts']
            for name in ('allocation','creator','service','bind','invoke','data','handler','typed-frame','method-creator-call','method-creator-owner','descriptor-helper','method-creator-helper','member-method-creator-helper','member-method-creator-reference','registration','installer-owner','refused-creator','refused-thread-creator'):
                own_role=roles.get(name,name);same(entry+' '+mode+' '+name,fr.get(own_role,[]),sr.get(name,[]));check['precise_role_sets']+=1
    ck(extra==[['0x41fe40','0x41fe20','0x41fda9','0x41fe1f']],'unexpected hull-only relative contact')
    same('outbound destination set',set(a['W22_ownerwide_routes']),set(b['owner_adjacency']))
    for t,route in a['W22_ownerwide_routes'].items():same(t+' old owner-wide closure size',route['owner_count'],b['owner_adjacency'][t]['owners']);check['ownerwide_destinations']+=1
    return {'ok':True,'independent_comparisons':dict(check),'envelope_only_extra_window':extra,'eligible':a['eligible'],'selected_site_digest':p['site_sha256'],'projection_only':True}


def main():
    p=argparse.ArgumentParser();p.add_argument('--ours',type=Path,required=True);p.add_argument('--ours-sha',required=True);p.add_argument('--peer',type=Path,required=True);p.add_argument('--peer-sha',required=True);v=p.parse_args()
    try:result=compare(json.loads(pin(v.ours,v.ours_sha)),json.loads(pin(v.peer,v.peer_sha)))
    except (ValueError,KeyError) as e:p.exit(2,'mismatch: '+str(e)+'\n')
    print(json.dumps(dict(result,ours=v.ours_sha,peer=v.peer_sha),sort_keys=True,indent=2))

if __name__=='__main__':main()
