"""Compare a portable reader with the previously fixed independent oracle records."""
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path('tools/lift/whole').resolve()))
import query_source as query


root=Path(__file__).resolve().parents[1]
prior=Path('runs/sho-readable-913311e')
tree=root/'project'
kit=query.Project(tree, 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed')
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
for k,o in expect.items():
    mode,sel=k.split(':',1)
    result=run('--'+mode,sel,'--expand','--uses')
    uses=[a['uses'][n] for n in o['references']]
    assert len(uses)==result['references'] and [r for r in uses if r['export_line']]==result['uses'] and [r for r in uses if not r['export_line']]==result['unresolved'],k
    assert result['labels']==[a['labels'][n] for n in o['labels']] and result['targets']==[a['targets'][n] for n in o['targets']],k
    records=[[c[f] for f in a['fields']] for c in result['cases']]
    assert fingerprint(records)==o['case_sha256'] and dict(Counter(c[0] for c in records))==o['counts'],(k,counts,len(records),o['counts'])
    assert result['observed_gameplay'] is False and result['runtime_authority'] is False
    counts[mode]+=1;total+=len(records)
print('named expansions',dict(counts),total,flush=True)
fixtures=load(specs/'IncomingKeys/fixtures.json')
for k,f in fixtures.items():
    mode,sel=k.split(' ',1)
    result=run('--'+mode,sel,'--incoming')
    assert f['incoming']==result['incoming'],k
print('incoming reference selectors',len(fixtures),flush=True)
