"""Compare independently computed W39 role, address and location data row by row."""
import collections
import csv
import hashlib
from pathlib import Path
import sys


def read(path):
    raw = path.read_bytes()
    print(path.name, hashlib.sha256(raw).hexdigest())
    return list(csv.DictReader(raw.decode('ascii').splitlines(),delimiter='\t'))


ours, peer = map(read,map(Path,sys.argv[1:3]))
counts = collections.Counter(r['target'] for r in ours)
if len(ours)!=2735 or len(counts)!=1843:
    raise ValueError('incomplete evidence')
statuses = collections.Counter()
for a,b in zip(ours,peer,strict=True):
    t,s = a['target'],a['W42_or_review']
    active = {'issued':'entry','held-incomplete':'gap','candidate':'gap','inspection-only':'gap'}.get(s,s)
    review = {'issued':'already-W42-not-detached','held-incomplete':'incomplete-wholly-omitted',
              'candidate':'selected-pending-source','inspection-only':'inspection-start'}.get(s,'outside-view')
    ref = a['file']+':'+a['case_line'] if a['file'] else ''
    cell = hex(int(a['witness'],16)+(4 if a['role']=='method' else 0)) if a['signed_ranges'] else ''
    selected = s in ('candidate','inspection-only')
    end = hex(int(a['signed_ranges'].split('-')[-1],16)+1) if selected else ''
    checks = dict(list(a.items())[:7],aliases_at_target=str(counts[t]),seed_cell=cell,w42_owner=a['owner'],
                  w42_mapping='start' if active in ('unowned','entry') else 'unlisted',w42_status=active,
                  w42_case=ref if active!='gap' else '',w43_case=ref if selected else '',w43_status=review,
                  w43_entry=t if selected else '',w43_end=end)
    for k,v in checks.items():
        if b[k]!=v:
            raise ValueError((t,k,v,b[k]))
    statuses[s]+=1
print(dict(statuses))
if len(sys.argv)>3:
    ledger, bodies, sites, gaps = map(read,map(Path,sys.argv[3:]))
    selected = [r for r in ours if r['W42_or_review']=='inspection-only']
    groups = collections.defaultdict(list)
    for row in ledger:
        if row['status']=='inspection-only':
            groups[row['trial_entry']].append(row)
    kind = {r['va']:r['kind'] for r in sites}
    if len(kind)!=3318 or len(groups)!=95:
        raise ValueError('unexpected inspection partition')
    gap_iter = iter(gaps)
    gap = next(gap_iter)
    for label,b in zip(sorted(selected,key=lambda r:r['target']),bodies,strict=True):
        e = label['target']
        g = groups[e]
        end = hex(int(label['signed_ranges'].split('-')[-1],16)+1)
        while gap['end_exclusive'] <= e:
            gap = next(gap_iter)
        if not gap['start']<=e<end<=gap['end_exclusive']:
            raise ValueError('gap outside coverage')
        want = dict(list(label.items())[:7],ranges=label['signed_ranges'],end=end,cases=str(len(g)),
                    bytes=str(sum(int(r['size']) for r in g)),stops=str(sum(kind[r['pc']]=='stop' for r in g)),
                    first_pc=g[0]['pc'],last_pc=g[-1]['pc'],first_line=g[0]['case_line'],last_line=g[-1]['case_line'],
                    W42_gap=gap['start']+'..'+gap['end_exclusive'])
        if b!=want:
            raise ValueError((b,want))
    print('matched',len(bodies),'complete named bodies')
