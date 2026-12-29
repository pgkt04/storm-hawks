"""Compare independent projections as inert data. Run from repo root after vacancy.py --emit."""
from collections import Counter, defaultdict
from hashlib import sha256
from pathlib import Path
import csv
import json

D = Path(__file__).resolve().parent
P = D.parent/'RoleSpans'
W22 = Path('runs/sho-script-owners-913311e/output')


def check(a, b, note):
    if a != b:
        raise ValueError(note)


def records(path):
    with path.open(encoding='ascii',newline='') as stream:
        return list(csv.DictReader(stream,delimiter='\t'))


def projection(record, names):
    return tuple(record[k] for k in names.split())


def main():
    peer = json.loads((P/'evidence.json').read_bytes())
    own = json.loads((D/'evidence.json').read_bytes())
    for name,pin in peer['file_sha256'].items():
        check(sha256((P/name).read_bytes()).hexdigest(),pin,name)
    orphan = (D/'orphans.tsv').read_bytes()
    check(orphan,(P/'orphans.tsv').read_bytes(),'projection')
    keys = 'source line scope name role target witness'
    roles = records(D/'roles.tsv')
    statuses = {'anchor':'anchor-only','outside':'outside-W22-role','veto':'role-hold'}
    anchors = {}
    for source in ('ProtocolRoots','PropertyRoots'):
        for r in records(W22/source/'anchors.tsv'):
            anchors[r['entry'],r['role'],r['witness']] = r['owner']
    vetoes = {projection(r,keys):projection(r,'prior_owner reason') for r in records(D/'role-vetoes.tsv')}
    expected = []
    for row in roles:
        k = projection(row,keys)
        val = (row['target'],row['role'].removesuffix('_diagnostic'),row['witness'])
        owner,reason = vetoes.get(k,(anchors.get(val,''),''))
        expected.append((*k,statuses[row['status']],owner,reason))
    check(Counter(expected),Counter(tuple(r.values()) for r in records(P/'roles.tsv')),'all role/owner/alias/hold tuples')
    fragments = records(D/'fragments.tsv')
    ledger = records(D/'cases.tsv')
    by_block = defaultdict(list)
    for r in ledger:
        by_block[r['entry'],r['physical_start']].append(r)
    cuts = []
    for r in fragments:
        entry,lo,hi,start,end = projection(r,'entry lo hi start end')
        block = by_block[entry,start]
        shape = {(True,True):'same',(True,False):'prefix',(False,True):'suffix',(False,False):'inside'}[lo==start,hi==end]
        cuts.append((entry,lo,hi,start,end,f'orphan_{int(start,16):08x}',shape,block[0]['pc'],block[-1]['pc'],block[0]['line'],block[-1]['line']))
    check(Counter(cuts),Counter(tuple(r.values()) for r in records(P/'cuts.tsv')),'all physical cuts and case lines')
    hist = {r['entry']:r for r in records(D/'historical.tsv')}
    previous = records(P/'previous.tsv')
    check(Counter(x['entry'] for x in previous),Counter(x['entry'] for x in records(D/'orphans.tsv')),'root universe')
    rejected = {r['entry']:r for r in records(W22/'BodyRanges/excluded.tsv')}
    held = {r['entry']:r for r in records(W22/'BodyProof/holds.tsv')}
    for record in previous:
        e = record['entry']
        if e not in hist:
            answer = (e,'not-reviewed','','','','','not-reviewed','','','','','','')
        else:
            a,b,c,end = projection(hist[e],'ranges proof exposure envelope')
            answer = (e,'hold' if a else 'geometry-only','' if a else end,a,rejected.get(e,{}).get('location',''),rejected.get(e,{}).get('related',''),
                      'hold' if b else 'geometry-only','' if b else end,b,held.get(e,{}).get('witness',''),end if c else '',c,end)
        check(tuple(record.values()),answer,'all W22 holds, ends and witnesses at '+e)
    for our,their in [('multiplicities','aliases_per_root'),('distinct_roots','role_distinct'),('fragments_per_block','named_roots_per_touched_physical_block'),('name_statuses','unowned_names_by_status_set'),('touched','physical_blocks'),('roots','roots'),('fragments','fragments'),('aliases','labels')]:
        check(own[our],peer[their],their)
    check({k.replace('/',' '):n for k,n in own['refusals'].items()},peer['stops'],'all refusals')
    check(Counter(r['kind'] for r in ledger),peer['case_kinds'],'kind totals')
    check(peer['owner_subdivision'],dict(entries=own['owners'],original_ranges=own['owner_ranges'],physical_owned_blocks=own['blocks']-own['physical_orphans'],same_owner_internal_cuts=own['adjacent_owner_subdivisions']),'owner cuts')
    earlier = Path('runs/sho-source-labels-913311e/checks/locations38.tsv')
    check(sha256(earlier.read_bytes()).hexdigest(),'185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a','old locations')
    targets = Path('runs/sho-readable-913311e/project/review/targets.tsv')
    check(sha256(targets.read_bytes()).hexdigest(),'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a','new targets')
    old = {r['target']:r['status'] for r in records(earlier)}
    current = {r['target']:r['status'] for r in records(targets)}
    check(old.keys(),current.keys(),'all prior labels')
    changes = {e:s+' to '+current[e] for e,s in old.items() if s!=current[e]}
    check(Counter(changes.values()),peer['w39_to_w47'],'prior status shifts')
    check(sorted(e for e in changes if old[e]=='unowned'),peer['w39_previously_unowned_not_w47'],'old vacancy exclusions')
    print(json.dumps(dict(peer='RoleSpans',result='OK',orphans_sha256=sha256(orphan).hexdigest(),orphan_bytes=len(orphan),
                          full_cut_records=len(cuts),role_tuples=len(expected),role_vetoes=len(vetoes),prior_records=len(previous),
                          prior_in_cohort=len(hist),prior_statuses=len(old),changes=Counter(changes.values())),sort_keys=True,indent=2))


if __name__ == '__main__':
    main()
