"""Static W5 control plus in-memory negative mutations. No build, target or guest imports."""
import csv
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import proof_levels as proof


def run(repo):
    root = repo / proof.RUN
    actual = proof.inspect(repo, root)
    canonical = Path(__file__).with_name('receipt.json').read_bytes()
    outcomes = {}
    for requirement, expected in [('static_build', 0), ('static_reachability', 0), ('postconditions', 3),
                                  ('live_evidence', 3), ('loadable_package', 3), ('full_gameplay', 3)]:
        _, result = proof.decide(actual, requirement, canonical)
        if result != expected:
            raise AssertionError((requirement, result))
        outcomes[requirement] = result

    rejected = {}

    def negative(label, check, *args):
        try:
            check(*args)
        except ValueError as e:
            rejected[label] = str(e)
        else:
            raise AssertionError('false accept: ' + label)

    for label, patch in {
        'synthetic trial as live': {'runtime': 'observed', 'trusted_launch_observations': 1},
        'static as launch': {'launch_clearance': True},
        'identity as load': {'profile_observation': 'loaded'},
        'no imports as isolation': {'network_observation': 'zero_attempts'},
        'constructor as admitted': {'restrictions': {**actual['restrictions'], 'constructor_dispatch': 'trace_only'}},
        'boolean as count': {'trusted_launch_observations': False},
        'W4 totals in W5': {'build': {**actual['build'], 'functions': 32173}},
        'loadable package claim': {'levels': {**actual['levels'], 'loadable_package': 'confirmed'}},
        'full gameplay claim': {'levels': {**actual['levels'], 'full_gameplay': 'confirmed'}},
        'forged postconditions': {'levels': {**actual['levels'], 'postconditions': 'satisfied'}},
        'added trial approval': {'trial': {'status': 'consistent', 'kind': 'synthetic'}},
    }.items():
        negative(label, proof.decide, actual, 'static_build', proof.canonical({**actual, **patch}) + b'\n')
    negative('duplicate clearance key', proof.decide, actual, 'static_build', b'{"launch_clearance":true,' + canonical[1:])
    negative('missing report', proof.decide, actual, 'static_build', b'')

    program = json.loads((root / 'generated/program.json').read_bytes())
    audit = json.loads((root / 'checks/audit.json').read_bytes())
    link = json.loads((root / 'checks/link.json').read_bytes())
    approved = json.loads((repo / 'tools/lift/whole/host_imports.json').read_bytes())
    for label, changes in [('unreviewed import', {'KERNEL32.dll': ['unreviewed']}),
                           ('unreviewed module', {'another.dll': ['Sleep']}),
                           ('double count', {'KERNEL32.dll': ['Sleep', 'Sleep']})]:
        changed = dict(link, imports={**link['imports'], **changes})
        negative(label, proof.build, program, audit, changed, approved)
    negative('link count drift', proof.build, program, audit, dict(link, blocks=0), approved)
    negative('boolean audit required', proof.build, program, dict(audit, ok=1), link, approved)
    negative('lost stop histogram', proof.build, dict(program, stops={}), audit, link, approved)
    headers = (root / 'checks/linked-headers.txt').read_text()
    for label, before, after in [('delay directory', 'DelayImportDescriptorSize: 0x0', 'DelayImportDescriptorSize: 0x1'),
                                 ('writable text', 'IMAGE_SCN_MEM_EXECUTE', 'IMAGE_SCN_MEM_EXECUTE IMAGE_SCN_MEM_WRITE'),
                                 ('changed symbol', 'Symbol: Sleep (0)', 'Symbol: Other (0)')]:
        negative(label, proof.host_metadata, headers.replace(before, after, 1), link)

    start = json.loads((root / 'checks/startup.json').read_bytes())
    with (repo / 'tools/offline/checkpoints.tsv').open() as stream:
        policy = list(csv.DictReader(stream, delimiter='\t'))
    with (root / 'generated/sites.tsv').open('rb') as stream:
        site = proof.indexed(stream)
        frontier = start['frontier']
        for label, patch in [('empty stops', {'first_stops': []}), ('truncated search', {'truncated': True}),
                             ('state count drift', {'states': 57}), ('lost constructor barrier',
                             {'first_stops': [r for r in frontier['first_stops'] if r['va'] != '0x694da1']})]:
            negative(label, proof.startup, dict(start, frontier={**frontier, **patch}), policy, site)
        promoted = [dict(r, review_only=False) for r in start['native_review']]
        negative('independent seed as entry', proof.startup, dict(start, native_review=promoted), policy, site)
        claims = [dict(r, entry_walk_steps=0) if r['id'] == 'app.init' else r for r in start['checkpoint_review']]
        negative('false app entry', proof.startup, dict(start, checkpoint_review=claims), policy, site)
        for va in (0x694da1, 0x477bca):
            def altered(pc):
                return dict(site(pc), kind='native', reason='') if pc == va else site(pc)
            negative(f'policy bypass {va:#x}', proof.startup, start, policy, altered)
    return {'requirements_exit': outcomes, 'rejected': rejected, 'negative_controls': len(rejected)}


if __name__ == '__main__':
    print(json.dumps(run(Path.cwd()), indent=2))
