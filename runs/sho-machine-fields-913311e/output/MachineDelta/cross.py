"""Cross-check MachineLink's preflight data; do not import another checker."""
import argparse
import json
from pathlib import Path
import re
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
from machine_delta import INDEX, CATALOG, checked, sha, need


def cross(base, own, peer):
    run = base.parent
    index = json.loads(checked(run / 'INDEX.json', INDEX))
    cat = json.loads(checked(base / 'generated.json', CATALOG))
    integrity = index['integrity']
    old = json.loads(checked(run / 'checks/physical-link.json', integrity['checks/physical-link.json']))
    pages = json.loads(checked(run / 'checks/linked-pages.json', integrity['checks/linked-pages.json']))
    a, b = [json.loads(p.read_bytes()) for p in (own, peer)]
    need(not a['post_verified'] and not b['permission'] and b['mode'] == 'pre', 'mode drift')
    need(a['approved_sha'] == b['approved_sha256'] and INDEX == b['baseline_index'], 'roster/baseline mismatch')
    need(index['link']['sha256'] == b['baseline_exe'] and
         integrity['build/skyrace-offline.map'] == b['baseline_map'], 'map/image identities')
    need(sum(map(len, index['link']['imports'].values())) == b['host_imports'], 'import count')
    need(b['gate_sha256'] == old['gate_sha256'] and old['embedded_pages'] == b['guest_pages'] == {
        'pages': pages['records'], 'nonempty': pages['linked_literals'],
        'literal_bytes': pages['explicit_prefix_bytes'],
        'readonly_zero_iat_bytes': pages['explicit_readonly_zero_iat_bytes']}, 'pages or gate')
    need(b['edges'] == old['prior_edges'] + old['new_edges'] and
         b['frame_edges'] == index['program']['verified_frame_edges'], 'edge counts')
    for key in ('changed_files', 'kinds', 'functions_with_stops', 'held_thread_fields', 'blocks'):
        need(a[key] == b[key], 'independent projection: ' + key)
    calls = {pc: e['call'] for pc, e in a['cases'].items()}
    need(b['projected_calls'] == calls and a['new_kernels'] == b['new_operations'] and
         b['operations'] == a['retained_kernels'], 'operations or calls')
    program = checked(base / 'program.cpp', cat['files']['program.cpp'])
    blocks = re.findall(rb'^\{(0x[\da-f]+),(0x[\da-f]+),(0x[\da-f]+),&(\w+)\},$', program, re.M)
    need(len(blocks) == b['blocks'], 'block census')
    members = set()
    for pc, case in a['cases'].items():
        matching = [(owner, name) for lo, hi, owner, name in blocks if int(lo, 16) <= int(pc, 16) < int(hi, 16)]
        need(len(matching) == 1 and matching[0][0].decode() == (case['owner'] or '0x0'), 'PC owner')
        members.add(matching[0][1].decode())
    need(sorted(members) == b['changed_members'], 'member bind')
    mp = checked(run / 'build/skyrace-offline.map', b['baseline_map'])
    symbols = set(re.findall(rb'^[\da-f]+ 00000000 +0 +whole::((?:fn|part|orphan|op)_\w+)\(', mp, re.M))
    manifest = checked(base / 'link_symbols.txt', cat['files']['link_symbols.txt'])
    need(set(manifest.splitlines()) == symbols and len(symbols) == b['blocks'] + b['operations'], 'W42 symbols')
    return {'peer': sha(peer.read_bytes()), 'delta': sha(own.read_bytes()), 'matched_W42_symbols': len(symbols),
            'matched_files': len(a['changed_files']), 'matched_calls': len(calls), 'members': sorted(members),
            'host_imports': b['host_imports'], 'gate': b['gate_sha256'], 'pages': b['guest_pages'],
            'blocks': b['blocks'], 'edges': b['edges'], 'frame_edges': b['frame_edges'], 'post': False}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    for arg in ('baseline', 'own', 'peer'):
        p.add_argument('--' + arg, type=Path, required=True)
    args = p.parse_args()
    print(json.dumps(cross(args.baseline, args.own, args.peer), indent=2))
