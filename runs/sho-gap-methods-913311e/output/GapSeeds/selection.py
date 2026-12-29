"""Retain the selected-side preflight distinction between an outgoing field and prior calls."""
import json
import sys
from collections import Counter,defaultdict
from pathlib import Path

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
from sweep import digest,require,roster,rows,signed,subset

files,pins=signed(Path('.'),'W41')
report=json.loads((HERE/'summary.json').read_bytes())
require(report['inputs']=={k:list(v) for k,v in pins.items()},'receipt inputs')
for name,seal in report['outputs'].items():
    require(digest((HERE/name).read_bytes())==seal,'receipt '+name)
wire=(HERE/'proposed.tsv').read_bytes()
require(digest(wire)=='70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38','candidate ceiling')
bodies={int(k,0):r for k,r in json.loads(files['trial'].read_bytes())['bodies'].items()}
allowed={int(r['entry'],0) for r in rows(HERE/'proposed.tsv')}
held={int(r['entry'],0) for r in rows(HERE/'held.tsv')}
require((allowed|held)==set(bodies) and not allowed&held,'coverage')
checks=Counter()
for e in sorted(bodies):
    test=roster(bodies,[e])
    try:
        got=subset(test,digest(test),bodies,allowed)
    except ValueError:
        require(e in held,'wrong rejection')
        checks['held-singleton']+=1
    else:
        require(e in allowed and got==[e],'wrong acceptance')
        checks['allowed-singleton']+=1
for group in ([],sorted(allowed),sorted(allowed)[::2],sorted(allowed)[1::2]):
    raw=roster(bodies,group)
    require(subset(raw,digest(raw),bodies,allowed)==group,'ordered subset')
    checks['ordered']+=1
calls=defaultdict(list)
prior=Counter()
with files['program'].open('rb') as stream:
    for line in stream:
        if b'> edges{{' in line:
            break
    for line in stream:
        if line==b'}};\n':
            break
        target=int(line.split(b',',2)[1],16)
        prior[target]+=1
require(sum(prior.values())==61410,'prior call table')
new=Counter()
novel=set()
for r in rows(HERE/'calls.tsv'):
    e=int(r['entry'],0)
    if e not in allowed:
        continue
    require((r['op'],r['disposition'])==('CALL','ordinary-entry-shape'),'unsupported field')
    t=int(r['target'],0)
    new[t]+=1
    if not prior[t]:
        novel.add(e)
    calls[e].append((r['pc'],hex(t),prior[t]))
names=defaultdict(list)
for row in rows(files['labels']):
    e=int(row['target'],0)
    if e in allowed:
        names[e].append([row[k] for k in ('scope','name','role','witness')])
counts=Counter()
with files['packets'].open('rb') as packets:
    for line in packets:
        e,(_,n,_,ops),widths,_=json.loads(line)
        if e in allowed:
            counts.update(rows=1,bytes=n,ops=len(ops),widths=len(widths)//2)
extra=Counter()
for r in rows(HERE/'words.tsv'):
    if int(r['entry'],0) in allowed:
        extra[r['disposition']]+=1
print(json.dumps({'controls':checks,'wire_sha256':digest(wire),'eligible':len(allowed),'packets':counts,'contacts':extra,
    'ordinary_shapes':sum(new.values()),'old_targets':len(new),'zero_old_caller_targets':len(new.keys()-prior.keys()),
    'zero_old_caller_fields':sum(n for t,n in new.items() if not prior[t]),'affected_owners':len(novel),
    'entries':{hex(e):{'labels':names[e],'outgoing_pc_target_oldEdgeCount':calls[e]} for e in sorted(allowed)}},indent=2,sort_keys=True))
