"""Compare independently generated receipts, never a peer checker or its reviews."""
import csv
import json
import hashlib
import sys
from pathlib import Path

def read(p):return json.loads(p.read_bytes())
def rows(p):return list(csv.DictReader(p.open(encoding='ascii'),delimiter='\t'))
def check(a,b,why):
    if a!=b:raise ValueError(f'{why}: {a!r} != {b!r}')

MATCH={'PE':'PE','W42':'W42-packet-owner','activation':'activation','bind':'bind','callback':'C-callback','checkpoint':'checkpoint','constructor':'constructor','data':'data','denied':'policy-stop','denied-target':'beyond-policy-target','exit':'exit','handler':'handler','handler-owner':'handler-owner','initializer':'initializer','installer':'installer','installer-owner':'installer-owner','invoke':'invoke','native-review':'native-review','old-method':'prior-owned-method','owner':'owner-entry','registration':'registrar','registration-owner':'registrar-owner','script':'script','service':'service','window-procedure':'window-procedure'}

def compare(out,peer,n):
    src=peer/(n+'.json');raw=src.read_bytes();a=json.loads(raw);d=out/n;b=read(d/'summary.json');rr=read(d/'root-sets.json');delta=read(d/'deltas.json')
    check(a['approved'],b['decision'],'signed subset');check((a['before_returns'],a['after_returns']),(b['baseline_returnable'],b['projected_returnable']),'return classification');check(set(a['gained_returnable']),{x['pc'] for x in rows(d/'new-returns.tsv')},'all new return labels');check(a['new_resume_witness'],{r['call']:r['resume'] for r in rows(d/'new-call-resumes.tsv')},'all private resumes')
    tests=0;selected=set(b['decision'])
    for k,role in MATCH.items():
        if k not in a['roots']:continue
        r=a['roots'][k];check(r['seeds'],b['prior_roles'][role],'seed count '+k)
        for m in ('matched','liberal'):
            v=r[m];dx=delta['projected-'+m+':'+role];check(v['added'],dx['gain']['count'],'gain '+k+'/'+m)
            if v['count'] not in (dx['before'],dx['after']):raise ValueError('root cone count '+k+'/'+m)
            for stage,key in [('baseline','old_hits'),('projected','post_hits')]:check(set(v[key])&selected,set(rr[stage][stage+'-'+m+':'+role]['per_fs'])&selected,'selected contacts '+k+'/'+m)
            tests+=1
    windows={r['fs']:r for r in rows(d/'windows.tsv')};acc=rows(d/'access.tsv');reg=rows(d/'register-uses.tsv');mem=0;triples=0
    for fs,info in a['vectors'].items():
        r=windows[fs];check(info['triple'],[r[k] for k in ('fs','owner','index','slot','vector_reg','index_reg','block_reg')],'candidate roles '+fs);triples+=1
        for p,ev in info['live']['block']['reads'].items():
            seq=ev['role'];
            if not seq or set(seq)-{'L','S'}:continue
            matches=[z for z in acc if z['fs']==fs and z['pc']==p and z['evidence'] in ('read','write','read-write')]
            check(len(matches),1,'direct memory '+p);x=matches[0];actual=''.join('L' if o=='LOAD' else 'S' for o in x['detail'].split(';')[-1].split(','));check((actual,x['field_offset'],int(x['width']),x['bytes']),(seq,ev['offset'],ev['width'],ev['raw']),'field operand '+p);mem+=1
    s='0x5e9769';v=a['vectors'][s]
    for family in ('index','vector'):
        check({z['pc'] for z in reg if z['fs']==s and z['role']==family and z['kind'] in ('kill','prior-stop')},set(v['live'][family]['ends']),'singleton '+family+' endpoints')
    return dict(wire=b['wire_sha'],peer_sha256=hashlib.sha256(raw).hexdigest(),role_modes=tests,candidate_triples=triples,typed_field_observations=mem,new_return_labels=len(a['gained_returnable']),new_private_resumes=len(a['new_resume_witness']))

if __name__=='__main__':
    d=Path(__file__).resolve().parent;p=Path(sys.argv[1]);print(json.dumps({n:compare(d,p,n) for n in ('single','eight')},indent=2))
