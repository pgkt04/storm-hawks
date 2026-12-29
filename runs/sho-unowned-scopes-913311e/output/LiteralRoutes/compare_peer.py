"""Cross-check published IncomingKeys evidence as inert data, not code."""
import csv
import hashlib
import io
import json
import sys
from collections import defaultdict
from pathlib import Path


def require(value, note):
    if not value:
        raise ValueError(note)


def digest(b):
    return hashlib.sha256(b).hexdigest()


here = Path(__file__).resolve().parent
base = Path(sys.argv[1]) / 'review'
peer = Path(sys.argv[2])
catalog = (base / 'catalog.json').read_bytes()
require(digest(catalog) == '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290','baseline')
files = json.loads(catalog)['files']


def table(name):
    data = (base/name).read_bytes()
    require(digest(data) == files[name], name)
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


mine = json.loads((here/'summary.json').read_bytes())
theirs = json.loads((peer/'evidence.json').read_bytes())
raw = (here/'contacts.tsv').read_bytes()
require(raw == (peer/'contacts.tsv').read_bytes(), 'ordered bytes')
require(digest(raw) == mine['sha256'] == theirs['contacts_sha256'], 'digest')
require(raw.count(b'\n')-1 == mine['records'] == theirs['contact_rows'], 'rows')
require(mine['orphan_extents_touched'] == theirs['orphan_extents_with_nonentry_landing'], 'orphan touches')
for d in ('active', 'methods', 'helpers', 'mixed'):
    require(sum(n for k,n in mine['contacts'].items() if k.startswith(d+'/')) == theirs['counts']['contacts/'+d], d)
    require(mine['site_cells'][d+'/stop/empty'] == theirs['counts']['blank-stop/'+d], d)
for k,n in mine['withheld'].items():
    require(n == theirs['counts']['recorded-stop/'+k], k)
for k,n in mine['shared_literal'].items():
    require(n == theirs['overlap'][k.replace('/','+')]['contact_source_pcs'],k)
for k,n in mine['named_coverage'].items():
    require(n == theirs['counts']['named-roots/'+k.replace('/none','/no-literal-incoming')],k)

roots = defaultdict(set)
for row in table('labels.tsv'):
    roots['name '+row['scope']+'.'+row['name']].add(row['target'])
for row in table('uses.tsv'):
    roots['scope '+row['qualified_scope']].update(x for x in (row['extended_target_va'],row['tp_new']) if x)
fixtures = json.loads((peer/'fixtures.json').read_bytes())
queries = defaultdict(list)
projected = defaultdict(list)
for key, fixture in fixtures.items():
    if key.startswith('va '):
        roots[key].add(key[3:])
    require(sorted(roots[key],key=lambda x:int(x,16)) == fixture['roots'], ('roots',key))
    for t in roots[key]:
        queries[t].append(key)
for row in csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t'):
    for q in queries.get(row['target'], ()):
        projected[q].append(row)
for key,fixture in fixtures.items():
    require(projected[key] == fixture['incoming'], ('incoming',key))
print('Matched bytes',len(raw),digest(raw))
print('Matched selector roots + ordered rows',len(fixtures),sum(map(len,projected.values())))
print('Matched withheld classes',len(mine['withheld']), 'overlap',mine['shared_literal'])
