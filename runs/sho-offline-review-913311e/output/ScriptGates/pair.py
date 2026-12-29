"""Compare inert ScriptGates and SceneLinks JSON; neither team's scripts are imported."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path

def read(dir,name):return json.loads((dir/name).read_bytes())
def pack(v):return (json.dumps(v,sort_keys=True,separators=(',',':'))+'\n').encode('ascii')
def same(a,b,label):
    if pack(a)!=pack(b):raise ValueError('peer disagreement: '+label)

def run(ours,peer):
    f=read(ours,'fixtures.json');e=read(ours,'evidence.json');pl=read(peer,'lineage.json');pf={tuple(q['argv']):q['expected'] for q in read(peer,'fixtures.json')};ph=read(peer,'selector_hashes.json');graphs=f['reports'];roles=e['cited_roles'];status={r['target']:r['status'] for r in roles};same(graphs,pl['reports'],'all cited reports');same({a:s for a,s in status.items() if s!='entry'},pl['excluded'],'held type/unowned set');same((pl['runtime_authority'],pl['observed_gameplay']),(False,False),'authority')
    scope=defaultdict(list);records=defaultdict(list)
    for u,ref in zip(e['uses'],e['refs'],strict=True):
        v={k:u[k] for k in ('script','qualified_scope','line','record_file_offset','spelling','member_offset','call_offset','candidate_phases')};v.update(source_line=int(ref['source_line']),export_line=ref['export_line']);scope[u['qualified_scope']].append(v);records[u['script'],u['record_file_offset']].append(v)
    def selection(uses):
        cited={u['export_line'] for u in uses if u['export_line']};labels=[{k:v for k,v in r.items() if k!='status'} for r in roles if r['line'] in cited];addresses={r['target'] for r in labels};return dict(uses=uses,roles=labels,frontier_keys=sorted(a for a in addresses if a in graphs),excluded={a:status[a] for a in addresses if a not in graphs})
    same({s:selection(uses) for s,uses in scope.items()},pl['scopes'],'all scope-use-role witnesses')
    originals={}
    for i,r in enumerate(e['route'],2):
        phases=r['candidate_phases'].split(';');p=min((v for v in phases if v[:2].isdigit()),default=None) or ('shared' if any(v.startswith('shared_') for v in phases) else 'alternative');key=(r['script'],r['record_file_offset']);entry=originals.setdefault(key,dict(script=key[0],record_file_offset=key[1],qualified_scope=r['qualified_scope'],review_phase=p,evidence=[]));entry['evidence'].append(dict(line=i,candidate_phases=phases,offset_target_pairs=r['offset_target_pairs'],review_context=r['review_context']))
    order=sorted(originals,key=lambda k:(originals[k]['review_phase']=='alternative',originals[k]['review_phase']));same([dict(originals[k],rank=i,**selection(records[k])) for i,k in enumerate(order,1)],pl['route'],'full script route seed/link records')
    for r in e['phases']:
        g=pl['startup'][r['name']];same({k:g[k] for k in ('entry','states','truncated')},{k:r[k] for k in ('entry','states','truncated')},'native stage');same([{k:v for k,v in s.items() if k!='path'} for s in g['first_stops'][:8]],r['first_stops'],'stage cuts');same(len(g['first_stops']),r['stop_count'],'stage total')
    pe=dict(pl['startup']['entry']);pe.pop('entry');pe['first_stops']=[{k:v for k,v in s.items() if k!='path'} for s in pe['first_stops']];same(pe,e['entry'],'PE report')
    source_points=set();combined={};standard=0
    for q in f['cases']:
        argv=tuple(q['argv']);out=dict(q['prior'],frontiers={a:graphs[a] for a in q['frontier_keys']},excluded=q['excluded'],frontier_sources=q['frontier_sources']);same(out,pf[argv],'complete CLI oracle '+' '.join(argv));pin=hashlib.sha256(pack(out)).hexdigest();combined[' '.join(argv)]=pin;source_points.update(out['frontier_sources'])
        if '--uses' not in argv:same(pin,ph[argv[0][2:]][argv[1]],'selector response SHA');standard+=('--uses' not in argv)
    return dict(verdict='OK',peer='SceneLinks',scope_records_compared=len(scope),ordered_uses_compared=sum(map(len,scope.values())),route_records=len(order),stages_plus_PE=len(e['phases'])+1,exact_frontier_reports=len(graphs),full_responses=len(combined),standard_response_pins=standard,distinct_fixture_cut_sources=len(source_points),full_response_digest_vector_sha256=hashlib.sha256(pack(combined)).hexdigest(),report_map_sha256=hashlib.sha256(pack(graphs)).hexdigest())

if __name__=='__main__':
    cli=argparse.ArgumentParser();cli.add_argument('--mine',required=True,type=Path);cli.add_argument('--peer',required=True,type=Path);args=cli.parse_args();print(json.dumps(run(args.mine,args.peer),sort_keys=True))
