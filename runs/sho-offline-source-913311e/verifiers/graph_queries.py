"""Validate static named paths with an independently reconstructed full response matrix."""
import hashlib
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path('tools/lift/whole').resolve()))
import query_source as reader


pin='382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5'
root=Path(__file__).resolve().parents[1]
project=reader.Project(root/'project',pin)
assert project.read('query.py')==Path(reader.__file__).read_bytes()
cli=reader.parser()
prior=Path('runs/sho-offline-review-913311e/output/SceneLinks')
source=json.loads((prior/'selector_hashes.json').read_bytes())
focal=json.loads((prior/'fixtures.json').read_bytes())


def read(args):
    data=project.query(cli.parse_args(['--sha256',pin,*args]))
    hints=data.pop('remaps',[])
    assert hints==[r for r,_ in project.remaps if r['pc'] in data['frontier_sources'] or
                   any(c['domain']=='active' and c['va'] in (r['pc'],r['load'],r['ja'],r['cmp']) for c in data['cases'])]
    return data


for fixture in focal:
    args=fixture['argv'];actual=read(args);expect=fixture['expected']
    assert actual==expect,(args,actual.keys()^expect.keys(),[k for k in expect.keys()&actual.keys()if expect[k]!=actual[k]])
print('focal',len(focal),flush=True)
for mode,items in source.items():
    for value,digest in items.items():
        actual=read(['--'+mode,value,'--frontier'])
        raw=(json.dumps(actual,sort_keys=True,separators=(',',':'))+'\n').encode('ascii')
        assert hashlib.sha256(raw).hexdigest()==digest,(mode,value)
    print(mode,len(items),flush=True)
