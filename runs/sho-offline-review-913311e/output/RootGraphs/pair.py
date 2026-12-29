"""Independently summarize our entire serialized payload and compare NamedCuts' preflight receipt."""
import argparse
from collections import Counter
import csv
from hashlib import sha256
from io import StringIO
import json
from pathlib import Path


def need(x, label):
    if not x:
        raise ValueError(label)


def pack(obj):
    return (json.dumps(obj, sort_keys=True, separators=(',', ':'))+'\n').encode('ascii')


def check(payload, targets, peer):
    expected_sha = 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a'
    need(sha256(targets).hexdigest()==expected_sha, 'W48 targets')
    domains = {r['target']:r['status'] for r in csv.DictReader(StringIO(targets.decode('utf-8-sig')), delimiter='\t')}
    obj = json.loads(payload)
    need(payload == pack(obj), 'noncanonical payload')
    reports = obj['roots']
    need(set(reports) == {k for k,v in domains.items() if v=='entry'}, 'entry selection')
    summary = dict(bytes=len(payload), sha256=sha256(payload).hexdigest(), domain=Counter(domains.values()),
                   states=0, cuts=0, causes=Counter(), limits=Counter(), post=False, truncated=0,
                   max_steps=0, max_stops=0, over_eight=0, empty=0, paths_with_repeats=0)
    exceptions, depth_limited, path_edges = [], [], 0
    for root, report in reports.items():
        stops, n = report['first_stops'], len(report['first_stops'])
        need(report['max_states'] == 2000 and report['max_depth'] == 32 and 1 <= report['states'] <= 2000 and
             report['truncated'] is bool(report['cut_edges']), 'state/depth bound: '+root)
        summary['states'] += report['states']
        summary['truncated'] += report['truncated']
        summary['limits'].update(report['cut_edges'])
        summary['max_stops'] = max(summary['max_stops'], n)
        summary['over_eight'] += n > 8
        summary['empty'] += not n
        summary['cuts'] += n
        if 'depth' in report['cut_edges']:
            depth_limited.append({'root':root,'states':report['states'],'cuts':n,'cut_edges':report['cut_edges']})
        rank_keys, cut_keys = [], set()
        for i,s in enumerate(stops,1):
            path = s['path']
            need(s['rank']==i and s['steps']==len(path)-1 and path[0]==root and path[-1]==s['va'] and
                 all(hex(int(p,16)) == p for p in path), 'path/rank identity: '+root)
            rank_keys.append((s['steps'],int(s['va'],16),s['cause']))
            cut_keys.add((s['va'],s['cause'],s['destination']))
            path_edges += s['steps']
            summary['max_steps'] = max(summary['max_steps'],s['steps'])
            summary['causes'][s['cause']] += 1
            summary['paths_with_repeats'] += len(path) != len(set(path))
            if s['cause'] != 'emitted-stop':
                exceptions.append(dict(root=root, **{k:s[k] for k in ('va','rank','cause','checkpoint','steps','pending_resumes','reason')}))
        need(rank_keys==sorted(rank_keys) and len(cut_keys)==n,'ordering/uniqueness: '+root)
    observed = json.loads(peer)
    for k,v in summary.items():
        need(k in observed and pack(observed[k]) == pack(v), 'different peer field: '+k)
    need(observed.keys()==summary.keys(),'unaccounted peer field')
    return dict(check='NamedCuts: OK',summary=summary,source='preflight evidence (not an actual candidate check)',
                peer_evidence_file_sha256=sha256(peer).hexdigest(), root_keys_sha256=sha256(pack(sorted(reports))).hexdigest(),
                path_edge_occurrences=path_edges,depth_limited=depth_limited,nonemitted=exceptions)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    for n in ('payload','targets','peer'):
        p.add_argument('--'+n,required=True,type=Path)
    a = p.parse_args()
    print(json.dumps(check(a.payload.read_bytes(),a.targets.read_bytes(),a.peer.read_bytes()),indent=2,sort_keys=True))
