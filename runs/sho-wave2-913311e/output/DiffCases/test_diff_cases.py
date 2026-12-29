"""Black-box checks of the local JSON comparator, never of a guest or emitted function."""
import copy
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CHECKER = HERE / 'diff_cases.py'
CONTROLS = HERE / 'controls.json'


def call(args, stdin=b''):
    proc = subprocess.run([sys.executable, '-I', '-B', str(CHECKER), *args], input=stdin,
                          capture_output=True, timeout=10, check=False)
    return proc.returncode, json.loads(proc.stdout)


def need(ok, name):
    if not ok:
        raise AssertionError(name)


def parent_key(root, path):
    keys = [p.replace('~1', '/').replace('~0', '~') for p in path[1:].split('/')]
    node = root
    for k in keys[:-1]:
        node = node[int(k) if isinstance(node, list) else k]
    return node, int(keys[-1]) if isinstance(node, list) else keys[-1]


def patched(base, edits):
    root = copy.deepcopy(base)
    for e in edits:
        op = e['op']
        if op in ('copy', 'move'):
            source, key = parent_key(root, e['from'])
            v = source.pop(key) if op == 'move' else copy.deepcopy(source[key])
        elif op in ('add', 'replace'):
            v = e['value']
        elif op != 'remove':
            raise ValueError(f'unknown control operation {op!r}')
        dest, key = parent_key(root, e['path'])
        if op == 'remove':
            del dest[key]
        elif op == 'replace':
            need(isinstance(dest, list) or key in dest, e['path'])
            dest[key] = v
        elif isinstance(dest, list):
            dest.insert(key, v)
        else:
            dest[key] = v
    return root


def sort_diff(rows):
    return sorted(rows, key=lambda row: json.dumps(row, separators=(',', ':')))


def check(pilot):
    rc, spec = call(['spec', pilot])
    need((rc, spec['schema']) == (0, 'sho.diffcases.spec/1'), 'spec CLI')
    cases = spec['cases']
    # Independent fixed landmarks (no imported checker functions) protect against a
    # self-comparison passing after a field, width, case, event or checkpoint was lost.
    w1 = {
        'zero': (0x10304050, 0x206), 'unit': (0x10304154, 0x202),
        'same_low16': (0x10304154, 0x202), 'sign_bit_16': (0x10820000, 0x206),
        'max_index': (0x1103fefc, 0x206), 'wrap_to_zero': (0, 0x257),
        'signed_cross': (0x80000100, 0xa96), 'carry_only_vs_overflow': (0x3fefc, 0x207),
        'mixed_bytes': (0x13d99ce3, 0x212),
    }
    cuts = ['fault.mixed_bytes.' + str(i) for i in (1, 2, 3)]
    need(cases.keys() == set(w1) | set(cuts) | {'ram.partial_write_denied'}, 'suite membership')
    reads = [('0062ed90:1', 0x12fffc, 2), ('0062ed9b:1', 0xa5698c, 4), ('0062ed9e:0', 0x12fff8, 4)]
    for name, kat in w1.items():
        c = cases[name]
        need((c['final']['gpr']['eax'], c['final']['eflags']['bits']) == kat, name)
        need(c['final']['gpr']['esp'] == 0x130000 and c['final']['eflags']['defined_mask'] == 0xffffffff, name)
        need(c['final']['pc'] == c['exit']['target'] == 0x47edbf and c['exit']['site'] == '0062ed9e:3', name)
        need([(e['site'], e['address'], e['width']) for e in c['trace']] == reads, name)
        need(all((e['op'], e['status']) == ('read', 'ok') for e in c['trace']), name)
    need([r['le_hex'] for r in cases['mixed_bytes']['trace']] == ['0180', 'df9b5713', 'bfed4700'], 'mixed payloads')
    for i, name in enumerate(cuts):
        c = cases[name]
        site = reads[i][0]
        trace = c['trace']
        need([r['site'] for r in trace] == [r[0] for r in reads[:i + 1]], name)
        need([r['status'] for r in trace] == ['ok'] * i + ['denied'] and 'le_hex' not in trace[-1], name)
        need(c['exit'] == {'kind': 'stopped', 'status': 'denied', 'site': site}, name)
        need(c['final']['gpr']['eax'] == (0x12348001, 0x00820104, 0x13d99ce3)[i], name)
        need(c['final']['gpr']['esp'] == 0x12fff8 and c['final']['pc'] == int(site[:8], 16), name)
    need(cases[cuts[1]]['final']['eflags']['defined_mask'] == 0xffffff2b, 'IMUL undefined facets')
    need(cases['ram.partial_write_denied']['final']['ram']['0x00001000'] == '10aabb405060', 'atomic store')

    spec['schema'] = 'sho.diffcases.observations/1'
    results = []
    for control in json.loads(CONTROLS.read_bytes())['controls']:
        frame = patched(spec, control['patch'])
        code, report = call(['check', pilot, '-'], json.dumps(frame).encode('utf-8'))
        actual = [[d['code'], d.get('expected_path'), d.get('observed_path')] for d in report['differences']]
        wanted = control['diff']
        need((code, report['status'], report['difference_count']) ==
             (int(bool(wanted)), 'DIFFERENCE' if wanted else 'MATCH', len(wanted)), control['id'])
        need(sort_diff(actual) == sort_diff(wanted), f"{control['id']}: {actual!r}")
        results.append({'id': control['id'], 'exit': code, 'diff': actual})
    for name, raw, args in [
        ('bad_json', b'{', ['check', pilot, '-']),
        ('duplicate_case_name', b'{"cases":{"zero":null,"zero":{}}}', ['check', pilot, '-']),
        ('bad_utf8', b'\xff', ['check', pilot, '-']),
        ('non_integer', b'{"n":1.5}', ['check', pilot, '-']),
        ('nan', b'{"n":NaN}', ['check', pilot, '-']),
        ('wrong_reference_pin', b'{}', ['check', str(CONTROLS), '-']),
        ('bad_cli', b'', ['check', pilot]),
    ]:
        code, report = call(args, raw)
        need((code, report['status']) == (2, 'ERROR'), name)
        results.append({'id': name, 'exit': code, 'error': report['error']})
    code, report = call(['check', pilot, '-'], b'{}')
    missing = sorted((r['code'], r['expected_path']) for r in report['differences'])
    need(code == 1 and missing == [('missing', '/cases'), ('missing', '/pilot_sha256'), ('missing', '/schema')], 'empty object')
    results.append({'id': 'all_evidence_absent', 'exit': code, 'diff': [[k, p, None] for k, p in missing]})
    return {'schema': 'sho.diffcases.control-report/1', 'status': 'PASS',
            'pilot_sha256': spec['pilot_sha256'], 'cases': len(cases), 'controls': results,
            'cli_exit_counts': {str(k): sum(r['exit'] == k for r in results) for k in (0, 1, 2)},
            'scope': 'Only tests the comparator using synthetic JSON; no native, translated or guest execution.'}


if __name__ == '__main__':
    if len(sys.argv) != 2:
        raise SystemExit('usage: test_diff_cases.py W1/output/IntegerPilot/pilot.json')
    print(json.dumps(check(sys.argv[1]), sort_keys=True, separators=(',', ':')))
