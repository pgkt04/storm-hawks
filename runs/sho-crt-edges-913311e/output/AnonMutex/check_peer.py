"""Compare JSON data only. This does not run a peer script or authorize a site."""
import argparse
import json
from pathlib import Path


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def compare(mine, peer):
    need(set(mine['pins'].values()) <= set(peer['pins'].values()), 'different input pins')
    own = {x['slot']: x for x in mine['create_prefixes_and_saves']}
    matched = []
    for x in peer['roots']:
        a = own.get(x['slot'])
        if a is None:
            continue
        for left, right in [('root', 'root'), ('call', 'create'), ('save', 'save'), ('cell', 'handle'),
                            ('exit_argument', 'exit'), ('close_stop', 'close')]:
            if left in a:
                need(int(a[left], 16) == x[right], f"slot {x['slot']} {left}")
        matched.append(x['slot'])
    need({4, 5, 6} <= set(matched), 'missing earliest constructor rows')
    expected = {int(a, 16): name for key, name in [('wait_call_forms', 'WaitForSingleObject'),
                                                     ('release_call_forms', 'ReleaseMutex')]
                for a in mine[key]}
    uses = peer['consumers']
    need(len(uses) == len(expected) and {x['site'] for x in uses} == set(expected), 'different consumer sites')
    for x in uses:
        name = expected[x['site']]
        need(x['import'] == 'KERNEL32.dll!'+name, 'consumer import name')
        need(x['args'][1:] == (['ffffffff'] if name == 'WaitForSingleObject' else []), 'consumer arguments')
    need(peer['w13_same_ranges'], 'changed owner ranges')
    return {'matched_root_slots': sorted(matched), 'matched_wait_release': len(uses),
            'refused_controls_reported_by_peer': len(peer['controls']),
            'site_authorizations': 0}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('own', type=Path)
    p.add_argument('peer', type=Path)
    args = p.parse_args()
    print(json.dumps(compare(json.loads(args.own.read_bytes()), json.loads(args.peer.read_bytes())), indent=2))
