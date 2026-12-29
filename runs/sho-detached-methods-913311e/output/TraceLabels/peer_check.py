"""Compare ViewTrace's projection to TraceLabels evidence without importing either producer."""
import argparse
from collections import Counter
import csv
import hashlib
import json
from pathlib import Path


LABEL = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
TRIAL = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
NAMES = 'source line scope name role target witness'.split()


def need(ok, detail):
    if not ok:
        raise ValueError(detail)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def tsv(raw):
    return list(csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t'))


def projected(r):
    s = r['w43_status']
    if s == 'selected-pending-source':
        return ['candidate','','','']
    if s == 'incomplete-wholly-omitted':
        return ['held-incomplete','','','']
    if s == 'inspection-start':
        return ['inspection-only','',*r['w43_case'].split(':')]
    mode = 'issued' if s == 'already-W42-not-detached' else r['w42_status']
    return [mode,r['w42_owner'],*(r['w42_case'].split(':') if r['w42_case'] else ['',''])]


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for key in ('root','ours','peer'):
        p.add_argument('--'+key, type=Path, required=True)
    p.add_argument('--ours-cases', type=Path)
    p.add_argument('--peer-cases', type=Path)
    a = p.parse_args()
    labels_raw = (a.root/'runs/sho-source-labels-913311e/labels.tsv').read_bytes()
    trial_raw = (a.root/'runs/sho-gap-methods-913311e/trial/index.json').read_bytes()
    need(digest(labels_raw)==LABEL and digest(trial_raw)==TRIAL, 'primary witness seals')
    bodies = json.loads(trial_raw)['bodies']
    canonical = tsv(labels_raw)
    ours, peer = a.ours.read_bytes(), a.peer.read_bytes()
    states = Counter()
    for l, o, q in zip(canonical, tsv(ours), tsv(peer), strict=True):
        need(all(l[c]==o[c]==q[c] for c in NAMES), 'peer lost, reordered or substituted a W39 row')
        wanted = projected(o)
        got = [q[c] for c in ['W42_or_review','owner','file','case_line']]
        need(wanted==got, f'{l}: peer navigation {got} vs primary {wanted}')
        ent = l['target']
        body = bodies.get(ent)
        ranges = ';'.join(f'{x:08x}-{y-1:08x}' for x,y in body['ranges']) if body else ''
        need(q['signed_ranges']==ranges, 'peer function key or split ranges differ')
        states[got[0]]+=1
    report = dict(own_sha=digest(ours),peer_sha=digest(peer),labels=len(canonical),targets=len({l['target'] for l in canonical}),states=states, result='match across every W39 label cell, lookup and signed span')
    if a.ours_cases or a.peer_cases:
        need(a.ours_cases and a.peer_cases,'supply both case projections')
        raw = (a.root/'runs/sho-gap-methods-913311e/trial/packets.jsonl').read_bytes()
        need(digest(raw)==PACKETS,'physical packet input seal')
        rows = {}
        for l in raw.splitlines():
            e,(pc,n,f,ops),_,_ = json.loads(l)
            rows[pc] = [hex(e),';'.join(f'{x:08x}-{y-1:08x}' for x,y in bodies[hex(e)]['ranges']),hex(pc),str(n),str(len(ops)),f]
        ours_pc, peer_pc = a.ours_cases.read_bytes(), a.peer_cases.read_bytes()
        counter = Counter()
        for pc, o, q in zip(sorted(rows),tsv(ours_pc),tsv(peer_pc),strict=True):
            keys='trial_entry signed_ranges pc size ops mnemonic'.split()
            need([o[k] for k in keys] == rows[pc] == [q[k] for k in keys], f'packet/peer/independent lookups disagree at {pc:#x}')
            expected, actual = projected(o), [q[k] for k in ['status','owner','file','case_line']]
            need(expected == actual, f'PC {pc:#x} peer {actual} != primary {expected}')
            counter[actual[0]]+=1
        report.update(case_ours_sha=digest(ours_pc),case_peer_sha=digest(peer_pc),cases=counter)
    print(json.dumps(report,sort_keys=True))


if __name__=='__main__':
    main()
