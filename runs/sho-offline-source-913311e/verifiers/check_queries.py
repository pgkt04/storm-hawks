"""Compare a portable reader with the previously fixed independent oracle records."""
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import sys

root=Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path('tools/lift/whole').resolve()))
import query_source as query
prior=Path('runs/sho-readable-913311e')
tree=root/'project'
kit=query.Project(tree, '382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5')
assert Path(query.__file__).read_bytes()==kit.read('query.py')
specs=Path(sys.argv[1])
cmd=query.parser()


def load(path):
    return json.loads(path.read_bytes())


def run(*args):
    return kit.query(cmd.parse_args(['--sha256','checked',*args]))


def fingerprint(value):
    return sha256(json.dumps(value,sort_keys=True,separators=(',',':'),allow_nan=False).encode('ascii')).hexdigest()


s=load(prior/'output/SourceCuts/selectors.json')
seen={}
for selector, row in s['expected'].items():
    kind,key=selector.split(' ',1)
    out=run('--'+kind,key)
    seen[selector]=dict(sha256=fingerprint(out),cases=[c['va'] for c in out['cases']])
    assert seen[selector]==row,(selector,row,seen[selector])
assert fingerprint(seen)==s['ledger_sha256']
for selector in s['invalid']:
    kind,key=selector.split(' ',1)
    try:run('--'+kind,key)
    except ValueError:continue
    raise AssertionError(selector)
print('stages',len(seen),len(s['invalid']),fingerprint(seen),flush=True)
for f in load(prior/'output/NativeIndex/cli.json'):
    output=run(*f['argv'])
    assert all(output[k]==v for k,v in f['expected_fields'].items()) and all(k not in output for k in f['absent_fields']),f['argv']
for k,f in load(prior/'output/SymbolOrders/cli.json').items():
    output=run(*f['argv'])
    assert [[r.get(field) for field in f['fields']] for r in output['cases']]==f['ordered_cases'],k
print('prior 18 role and 8 ordered body checks OK',flush=True)
a=load(specs/'BodyReadback/physical.json');expect=load(specs/'BodyReadback/selectors.json');counts=Counter();total=0
from_graph=Path(sys.argv[2]).read_bytes()
assert sha256(from_graph).hexdigest()=='8105b8435b88743375897c4f9fa9c427b789829cef2fab853e4bfd551a3a2d88'
graph=json.loads(from_graph)['roots']
seen_roots=set()
remap_bytes=Path(sys.argv[3]).read_bytes()
assert sha256(remap_bytes).hexdigest()=='5571f8b9f208e70e364009ec00a79d897476a0a7990c2c3e0551b7bf548188dc'
remaps=list(query.rows(remap_bytes));shown=Counter()
for k,o in expect.items():
    mode,sel=k.split(':',1)
    result=run('--'+mode,sel,'--expand','--uses','--frontier')
    assert result['frontiers']=={v:graph[v] for v in o['roots'] if v in graph},k
    expected_status={t['target']:t['status'] for t in result['targets']}
    assert result['excluded']=={v:expected_status.get(v,'unnamed')for v in o['roots']if v not in graph},k
    cutsets={c['va'] for v in o['roots'] if v in graph for c in graph[v]['first_stops']}
    assert cutsets==result['frontier_sources'].keys(),k
    seen_roots.update(result['frontiers'])
    active={r['va'] for r in result['cases'] if r['domain']=='active'}
    tables=[r for r in remaps if r['pc'] in cutsets or any(r[x] in active for x in ('pc','load','ja','cmp'))]
    assert result.get('remaps',[])==tables and bool(tables)==('remaps' in result),k
    shown.update(r['pc'] for r in tables)
    uses=[a['uses'][n] for n in o['references']]
    assert len(uses)==result['references'] and [r for r in uses if r['export_line']]==result['uses'] and [r for r in uses if not r['export_line']]==result['unresolved'],k
    assert result['labels']==[a['labels'][n] for n in o['labels']] and result['targets']==[a['targets'][n] for n in o['targets']],k
    records=[[c[f] for f in a['fields']] for c in result['cases']]
    assert fingerprint(records)==o['case_sha256'] and dict(Counter(c[0] for c in records))==o['counts'],(k,counts,len(records),o['counts'])
    assert result['observed_gameplay'] is False and result['runtime_authority'] is False
    counts[mode]+=1;total+=len(records)
print('named expansions',dict(counts),total,flush=True)
assert seen_roots==graph.keys()
print('all graph roots and exclusions',len(seen_roots),flush=True)
print('remap appearances',dict(shown),flush=True)
fixtures=load(specs/'IncomingKeys/fixtures.json')
for k,f in fixtures.items():
    mode,sel=k.split(' ',1)
    result=run('--'+mode,sel,'--incoming')
    assert f['incoming']==result['incoming'],k
print('incoming reference selectors',len(fixtures),flush=True)
