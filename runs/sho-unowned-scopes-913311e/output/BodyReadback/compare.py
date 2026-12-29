"""Compare externally supplied --expand JSON with sealed physical/source-coordinate expectations.
Never launch or import any reader. --candidate - reads a single report from stdin.
"""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import sys

PINS={'physical.json':'788d8060e0095bcb75220cc8e8dfd07a290daa88b919f8a8c881b3d1811b1a79',
      'selectors.json':'8dcdd0ac5f588d71e2c8380c9a6078851e67eb339668f505add448886e50c8d5'}
DOMAINS=('active','methods','helpers','mixed')


def need(ok,key):
    if not ok:
        raise ValueError(key)


def load_oracle(path,name):
    b=(path/name).read_bytes()
    need(sha256(b).hexdigest()==PINS[name],'oracle digest '+name)
    return json.loads(b)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    sel=p.add_mutually_exclusive_group(required=True)
    sel.add_argument('--va',type=lambda s:hex(int(s,0))); sel.add_argument('--name'); sel.add_argument('--scope')
    p.add_argument('--domain',choices=DOMAINS); p.add_argument('--uses',action='store_true')
    p.add_argument('--oracle',type=Path,default=Path(__file__).resolve().parent)
    p.add_argument('--candidate',required=True,help='JSON file from a separate trusted query run, or - for stdin')
    a=p.parse_args(); db=load_oracle(a.oracle,'physical.json'); selectors=load_oracle(a.oracle,'selectors.json')
    mode,val=next((mode,getattr(a,mode)) for mode in ('va','name','scope') if getattr(a,mode) is not None)
    key=mode+':'+val; need(key in selectors,'outside named/detached fixture universe: '+key)
    spec=selectors[key]
    candidate=json.loads(sys.stdin.buffer.read() if a.candidate=='-' else Path(a.candidate).read_bytes())
    sources=[db['uses'][i] for i in spec['references']]
    checks=dict(labels=[db['labels'][i] for i in spec['labels']], targets=[db['targets'][i] for i in spec['targets']],
                unresolved=[r for r in sources if not r['export_line']], scope='static source only', linked_index=db['linked_index'])
    if a.uses or mode=='scope':
        checks['uses']=[r for r in sources if r['export_line']]
    else:
        need('uses' not in candidate,'unexpected uses surface')
    for k,v in checks.items():
        need(candidate.get(k)==v,'different '+k)
    need(type(candidate.get('references')) is int and candidate['references']==len(sources),'reference count')
    need(candidate.get('runtime_authority') is False and candidate.get('observed_gameplay') is False,'authority flags')
    rr=sorted((r for root in spec['roots'] for r in db['cases'][root] if a.domain is None or r[0]==a.domain),key=lambda r:(DOMAINS.index(r[0]),int(r[1],16)))
    got=candidate['cases']; need(len(rr)==len(got),f'case count: expected {len(rr)}, got {len(got)}')
    for n,(r,row) in enumerate(zip(rr,got,strict=True)):
        for k,v in zip(db['fields'],r,strict=True):
            need(type(row.get(k)) is type(v) and row[k]==v,f'case {n} {r[0]}:{r[1]} {k}')
    print(json.dumps(dict(selector=key,domain=a.domain,exact_cases=len(rr),references=len(sources),runtime_authority=False)))

if __name__=='__main__':
    try:
        main()
    except (OSError,ValueError,KeyError,TypeError) as exc:
        sys.exit(str(exc))
