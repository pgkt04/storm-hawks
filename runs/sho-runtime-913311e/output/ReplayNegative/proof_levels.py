"""Check the reviewed W5 snapshot, never a launch. No target imports or subprocesses."""
import argparse
from collections import deque
import csv
from functools import lru_cache
import hashlib
import io
import json
from pathlib import Path
import re
import sys

RUN = 'runs/sho-bringup-913311e'
ENTRY = '0x694faa'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
IMPORTS = '10894932219123b08fb74004363698e0ea8e6c866ac3accbf3eabd6c3b9a48f4'
RULES = {'tools/profile_gate.py': 'cb215310fd04904ae5d14649acdb359ce796cf6884b45696a1a23082b2e9af6d',
         'tools/evidence_replay.py': '9c80d2af2aa61ecdb38f15518c2c131be1d81dc012a446db07eedba717d71d65',
         'tools/lift/whole/init_order.hpp': 'e4e804f2f328cdb83991cd45e73e385876fd834d09e9161bf96ea022a5a51a27'}
RECEIPTS = ('generated/generated.json', 'checks/audit.json', 'checks/link.json', 'checks/startup.json',
            'checks/linked-headers.txt', 'build/skyrace-offline.map', 'checks/ctest.log')
# Independent of any candidate. Hash of the sorted compact JSON {relative_name: sha256}.
PROFILE = '0565c787819b4eef82224316de068d5f467a561edd36d42e095e714faeb8304b'
STATIC = ('static_build', 'static_reachability')
DENIED = dict(postconditions='blocked', live_evidence='not_observed', loadable_package='not_established',
              full_gameplay='not_established')
NO_GRANTS = dict(launch_clearance=False, trusted_launch_observations=0, network_observation='not_run',
                 runtime='not_observed', profile_observation='not_run')


def need(ok, why):
    if not ok:
        raise ValueError(why)


def regular(path):
    need(path.absolute() == path.resolve(strict=True) and path.is_file(), 'not a plain file: ' + path.name)
    return path


def digest(path):
    with regular(path).open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def pinned(path, expected):
    data = regular(path).read_bytes()
    need(hashlib.sha256(data).hexdigest() == expected, 'policy drift: ' + path.name)
    return data


def indexed(stream):
    """Binary search the already pinned, ascending, single-line site table."""
    fields = stream.readline().decode('ascii').strip().split('\t')
    start, end = stream.tell(), stream.seek(0, 2)

    @lru_cache(maxsize=512)
    def site(va):
        lo, hi = start, end
        while lo < hi:
            middle = (lo + hi) // 2
            stream.seek(middle - 1)
            stream.readline()
            if stream.tell() < hi:
                line = stream.readline()
                addr = int(line.partition(b'\t')[0], 16)
                if addr == va:
                    return dict(zip(fields, line.decode('ascii').rstrip('\r\n').split('\t'), strict=True))
                if addr < va:
                    lo = stream.tell()
                    continue
            hi = middle
        raise ValueError(f'unlisted: {va:#x}')
    return site


def walk(site, guards):
    """Structural successors only. No branch predicates, stack memory or service results."""
    entry = int(ENTRY, 16)
    work = deque([(entry, (), 0)])
    seen, distance, stops, services = set(), {}, [], set()
    while work:
        pc, stack, depth = work.popleft()
        if (pc, stack) in seen:
            continue
        need(len(seen) < 50000 and len(stack) <= 32, 'entry walk cut off')
        seen.add((pc, stack))
        distance.setdefault(pc, depth)
        row = site(pc)
        kind, name = row['kind'], row['mnemonic']
        resume = pc + int(row['size'])
        need(row['owner'] and row['va'] == hex(pc), 'unowned or misindexed site')
        if pc in guards:
            need(kind == 'stop' and row['reason'] == 'offline:' + guards[pc]['id'], 'checkpoint bypass')
        if kind == 'stop':
            policy = guards.get(pc)
            cause = 'policy-' + policy['if_presented'] if policy else 'emitted-stop'
            stops.append(dict(row, cause=cause, steps=depth, destination=None,
                              checkpoint=policy['id'] if policy else None, pending_resumes=list(map(hex, stack))))
            continue
        if kind == 'ret':
            need(stack, 'unproven root return')
            work.append((stack[-1], stack[:-1], depth + 1))
            continue
        if kind in ('branch', 'call'):
            dest = int(row['target'], 16)
            owner = site(dest)['owner']
            if kind == 'call':
                need(owner == hex(dest) and site(resume)['owner'] == row['owner'], 'invalid direct call')
                work.append((dest, stack + (resume,), depth + 1))
                continue
            need(owner == row['owner'] or (name == 'JMP' and owner == hex(dest)), 'cross-owner branch')
            work.append((dest, stack, depth + 1))
            if name == 'JMP':
                continue
            need(name in ('JZ', 'JNZ', 'JC', 'JBE'), 'unreviewed branch')
        else:
            need(kind in ('native', 'service'), 'unknown site kind')
            if kind == 'service':
                services.add(pc)
        need(site(resume)['owner'] == row['owner'], 'cross-owner fallthrough')
        work.append((resume, stack, depth + 1))
    stops.sort(key=lambda r: (r['steps'], int(r['va'], 16), r['cause']))
    for rank, row in enumerate(stops, 1):
        row['rank'] = rank
    need(stops, 'no blocked postcondition witness')
    return distance, services, dict(states=len(seen), first_stops=stops, max_states=50000,
                                    max_depth=32, cut_edges={}, truncated=False)


def canonical(value):
    return json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False).encode('ascii')


def startup(report, policy, site):
    guards = {int(r['primary_va'], 16): r for r in policy if r['image'] == 'sho' and r['if_presented'] != 'reached'}
    distance, services, frontier = walk(site, guards)
    need(report['entry_va'] == ENTRY and canonical(frontier) == canonical(report['frontier']), 'frontier mismatch')
    seeds = []
    for rank, row in enumerate(sorted(policy, key=lambda r: r['phase'] != 'startup'), 1):
        seed = dict(row, rank=rank, mapping='other-image')
        if row['image'] == 'sho':
            pc = int(row['primary_va'], 16)
            seed.update(mapping='listed', site=site(pc))
            if pc in guards:
                need(seed['site']['kind'] == 'stop' and seed['site']['reason'] == 'offline:' + row['id'],
                     'missing policy stop: ' + row['id'])
            if pc in distance:
                seed['entry_walk_steps'] = distance[pc]
        seeds.append(seed)
    need(canonical(seeds) == canonical(report['checkpoint_review']), 'checkpoint or entry-distance mismatch')
    need(all(r['review_only'] is True for r in report['native_review']), 'independent review promoted')
    return dict(states=frontier['states'], static_service_sites=len(services), guarded_sho_checkpoints=len(guards),
                independent_native_roots=len(report['native_review']), script_review_records=len(report['script_review']),
                entry_candidates={r['id']: r['entry_walk_steps'] for r in seeds if 'entry_walk_steps' in r},
                stop_candidates=[{k: r[k] for k in ('va', 'steps', 'reason', 'cause')} for r in frontier['first_stops']])


def build(program, audit, link, approved):
    need(audit['ok'] is True and audit['gaps']['sha256_checked'] is True, 'incomplete coverage receipt')
    need(program['image'] == CLIENT and program['entry'] == link['entry'] == ENTRY, 'guest identity')
    need(program['functions'] == audit['functions'] == link['functions'] and
         program['blocks'] == link['blocks'] and program['instruction_bodies'] == link['operation_bodies'], 'link counts')
    need(program['kinds'] == audit['kinds'] and sum(program['kinds'].values()) == program['instructions'] and
         all(program[k] == audit['export'][k] for k in ('instructions', 'ops', 'decoded_bytes')), 'coverage counts')
    need(not program['offline_unlisted'] and sum(program['stops'].values()) == audit['stops'] == program['kinds']['stop']
         and audit['stops'] > 0 and program['stops'].get('offline:crt.constructor_dispatch') == 1, 'lost stops')
    imports = link['imports']
    need(imports and all(names and len(names) == len(set(names)) and set(names) <= set(approved.get(dll, ()))
                         for dll, names in imports.items()), 'unapproved host imports')
    return dict(guest_entry=ENTRY, linked_guest_symbol_rva=link['entry_symbol_rva'], linked_sha256=link['sha256'],
                functions=program['functions'], instructions=program['instructions'], explicit_stops=audit['stops'],
                orphan_stops=audit['orphans']['stops'], functions_with_stops=program['functions_with_stops'],
                host_imports=sum(map(len, imports.values())))


def host_metadata(headers, link):
    # Join the pinned readobj transcript, not an OS loader or a runtime import resolver.
    sections = re.findall(r'^  Section \{\n(.*?)^  \}', headers, re.M | re.S)
    executable = [s for s in sections if 'IMAGE_SCN_MEM_EXECUTE' in s]
    need(len(executable) == 1 and 'Name: .text ' in executable[0] and 'IMAGE_SCN_MEM_WRITE' not in executable[0]
         and 'IMAGE_SCN_MEM_READ' in executable[0], 'executable section policy')
    need('Format: COFF-x86-64\n' in headers and all(f'    {k}{s}: 0x0\n' in headers
         for k in ('BoundImport', 'DelayImportDescriptor') for s in ('RVA', 'Size')), 'host image profile')
    blocks = re.findall(r'^Import \{\n(.*?)^\}', headers, re.M | re.S)
    names = {re.search(r'  Name: (\S+)', b)[1]: re.findall(r'  Symbol: (\S+) ', b) for b in blocks}
    need(len(blocks) == len(names) and names == link['imports'], 'host header/import disagreement')
    return re.search(r'  AddressOfEntryPoint: (\S+)', headers)[1]


def inspect(repo, root):
    # Stable snapshot required. Check before parsing; no report can supply the expected pin or reviewed imports.
    hashes = {name: digest(root / name) for name in RECEIPTS}
    need(hashlib.sha256(canonical(hashes)).hexdigest() == PROFILE, 'not the reviewed W5 bundle')
    for name, expected in RULES.items():
        need(digest(repo / name) == expected, 'reviewed rule drift: ' + name)
    approved = json.loads(pinned(repo / 'tools/lift/whole/host_imports.json', IMPORTS))
    policy = list(csv.DictReader(io.StringIO(pinned(repo / 'tools/offline/checkpoints.tsv', POLICY).decode()), delimiter='\t'))
    manifest, audit, link, report = (json.loads((root / name).read_bytes()) for name in RECEIPTS[:4])
    generated = root / 'generated'
    for name, expected in manifest['files'].items():
        need(digest(generated / name) == expected, 'generated file drift: ' + name)
    exe = root / 'build/skyrace-offline.exe'
    need(exe.stat().st_size == link['bytes'] and digest(exe) == link['sha256'], 'linked artifact drift')
    program = json.loads((generated / 'program.json').read_bytes())
    need(manifest['inputs']['client'] == CLIENT and manifest['inputs']['policy'] == POLICY and
         manifest['inputs']['listing'] == program['listing'], 'generator identity')
    evidence = build(program, audit, link, approved)
    evidence['host_pe_entry_rva'] = host_metadata((root / 'checks/linked-headers.txt').read_text(), link)
    with (generated / 'sites.tsv').open('rb') as stream:
        reach = startup(report, policy, indexed(stream))
    return dict(schema='static-evidence/1', reviewed_bundle_sha256=PROFILE, build=evidence, entry_walk=reach,
                levels=dict(static_build='linked_snapshot', static_reachability='candidates_only', **DENIED),
                restrictions=dict(profile='identity_only', replay='synthetic_only', init_order='trace_only',
                                  constructor_dispatch='unsupported'),
                scope='Static W5 agreement only. No package load, callback, guest execution or isolation evidence.',
                **NO_GRANTS)


def decide(measured, requirement, claim=None):
    """Only inspect() supplies measured; external evidence is inert bytes, never a policy."""
    encoded = canonical(measured) + b'\n'
    if claim is not None:
        need(claim == encoded, 'receipt differs')
    return encoded, 0 if requirement in STATIC else 3


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--repo', type=Path, default=Path.cwd())
    cli.add_argument('--run', type=Path, default=Path(RUN), help='W5 snapshot, relative to repo')
    cli.add_argument('--require', choices=(*STATIC, *DENIED), default='static_reachability')
    cli.add_argument('--check', type=Path, help='compare an exact, canonical emitted receipt')
    args = cli.parse_args()
    try:
        report = inspect(args.repo, args.repo / args.run)
        claim = None
        if args.check:
            with regular(args.check).open('rb') as stream:
                claim = stream.read(65536)
        data, code = decide(report, args.require, claim)
    except (ValueError, OSError) as error:
        print(json.dumps(dict(status='invalid', reason=str(error), **NO_GRANTS)))
        return 2
    sys.stdout.buffer.write(data)
    if code:
        print(f'{args.require}: {DENIED[args.require]}', file=sys.stderr)
    return code


if __name__ == '__main__':
    sys.exit(main())
