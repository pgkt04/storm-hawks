"""Compare inert, complete synthetic case projections. No CPU, P-Code or memory executor."""
import argparse
import hashlib
import json
import sys
from pathlib import Path

PILOT_SHA = '2b8b4f21f157a680bcdd3e9a9866ad79fe2feb9c10c8510f0538ec3755429d13'
SPEC = 'sho.diffcases.spec/1'
OBS = 'sho.diffcases.observations/1'
RESULT = 'sho.diffcases.report/1'
FULL = 0xffffffff
LIMIT = 2 * 1024 * 1024


class InputError(ValueError):
    pass


class Parser(argparse.ArgumentParser):
    def error(self, message):
        raise InputError(message)


def unique_pairs(pairs):
    out = {}
    for key, value in pairs:
        if key in out:
            raise InputError(f'duplicate JSON member {key!r}')
        out[key] = value
    return out


def invalid_number(token):
    raise InputError(f'non-integer JSON number {token!r}')


def load(path, pinned=False):
    if path == '-':
        raw = sys.stdin.buffer.read(LIMIT + 1)
    else:
        with Path(path).open('rb') as f:
            raw = f.read(LIMIT + 1)
    if len(raw) > LIMIT:
        raise InputError(f'artifact larger than {LIMIT} bytes')
    if pinned and hashlib.sha256(raw).hexdigest() != PILOT_SHA:
        raise InputError('W1 IntegerPilot/pilot.json SHA-256 mismatch')
    return json.loads(raw.decode('utf-8'), object_pairs_hook=unique_pairs,
                      parse_float=invalid_number, parse_constant=invalid_number)


def flags(bits, mask=FULL):
    return {'defined_mask': mask, 'bits': bits & mask}


def event(site, op, address, width, status, le_hex=None):
    e = {'site': site, 'op': op, 'address': address, 'width': width, 'status': status}
    if le_hex is not None:
        e['le_hex'] = le_hex
    return e


def state(pc, gprs, eflags, ram):
    return {'pc': pc, 'gpr': gprs, 'eflags': eflags, 'ram': ram}


def assemble_cases(pilot):
    # Consume pinned W1 *literals*. In particular, never calculate the leaf's result.
    kat = pilot['known_answers']
    entry = kat['entry']
    want = kat['expected']
    read_rows = kat['architectural_data_reads_va_bits']
    raw_loads = pilot['static']['raw_ir']['loads']
    # The stable RAM architecture projection retains the first P-Code site per instruction.
    first_site = {}
    for r in raw_loads:
        first_site.setdefault(r['va'], r['op_index'])
    sites = [f'{int(va,16):08x}:{op}' for va, op in first_site.items()]
    ret_va = sites[-1].split(':')[0]
    ret_op = pilot['static']['raw_ir']['ops_per_instruction'][-1] - 1
    ret_site = f'{ret_va}:{ret_op}'
    gpr_literals = {r: int(s, 16) for r, s in entry.items() if r not in ('eax', 'eip', 'eflags')}
    flags0 = int(entry['eflags'], 16)
    add_mask = int(want['eflags_mask'], 16)
    cases = {}
    for c in kat['cases']:
        slot, base, eax, add_bits = (int(c[k], 16) for k in ('slot32', 'base32', 'eax', 'eflags_masked'))
        params = {'slot32': slot, 'base32': base}
        ram = {addr: (params[s] if s in params else int(s, 16)).to_bytes(4, 'little').hex()
               for addr, s in kat['memory_u32le'].items()}
        begin = state(int(entry['eip'], 16), {**gpr_literals, 'eax': slot}, flags(flags0), ram)
        end = state(int(want['eip'], 16), {**gpr_literals, 'esp': int(want['esp'], 16), 'eax': eax},
                    flags((flags0 & ~add_mask) | add_bits), ram)
        trace = [event(site, 'read', int(addr, 16), bits // 8, 'ok', ram[addr][:bits // 4])
                 for site, (addr, bits) in zip(sites, read_rows, strict=True)]
        cases[c['id']] = {
            'input': {'state': begin, 'deny_attempt': None}, 'final': end, 'trace': trace,
            'exit': {'kind': 'ret', 'site': ret_site, 'target': end['pc'], 'status': 'ok'},
        }

    # Three declarative synthetic denial cuts, NOT observations of a guest page fault.
    # The middle checkpoint literal is the fitting signed product (final minus base).
    # IMUL leaves PF, AF, ZF and SF undefined here, not equal to their incoming values.
    mixed = cases['mixed_bytes']
    begin, end = mixed['input']['state'], mixed['final']
    snapshots = [
        (begin['gpr']['eax'], begin['eflags']),
        (0x00820104, flags(flags0, 0xffffff2b)),
        (end['gpr']['eax'], end['eflags']),
    ]
    for i, ((eax, ef), read) in enumerate(zip(snapshots, mixed['trace'], strict=True)):
        site = read['site']
        fault = {k: v for k, v in read.items() if k != 'le_hex'} | {'status': 'denied'}
        cases[f'fault.mixed_bytes.{i + 1}'] = {
            'input': {'state': begin, 'deny_attempt': i + 1},
            'final': state(int(site.split(':')[0], 16), {**begin['gpr'], 'eax': eax}, ef, begin['ram']),
            'trace': [*mixed['trace'][:i], fault],
            'exit': {'kind': 'stopped', 'site': site, 'status': 'denied'},
        }

    # A generic synthetic RAM fixture, unrelated to any game address or instruction.
    # A permitted store retires; the next range straddles the end. No prefix bytes
    # from that failing store commit and the subsequent read must not be attempted.
    cases['ram.partial_write_denied'] = {
        'input': {
            'state': {'ram': {'0x00001000': '102030405060'}},
            'plan': [
                {'site': 'ram:0', 'op': 'write', 'address': 4097, 'width': 2, 'le_hex': 'aabb'},
                {'site': 'ram:1', 'op': 'write', 'address': 4100, 'width': 4, 'le_hex': 'decafbad'},
                {'site': 'ram:2', 'op': 'read', 'address': 4097, 'width': 2},
            ],
        },
        'final': {'ram': {'0x00001000': '10aabb405060'}},
        'trace': [event('ram:0', 'write', 4097, 2, 'ok', 'aabb'),
                  event('ram:1', 'write', 4100, 4, 'unmapped', 'decafbad')],
        'exit': {'kind': 'stopped', 'site': 'ram:1', 'status': 'unmapped'},
    }
    return cases


def ptr(base, word):
    return base + '/' + str(word).replace('~', '~0').replace('/', '~1')


def compare(want, got):
    differences = []

    def missing(path, value, code='missing'):
        differences.append({'code': code, 'expected_path': path, 'expected': value})

    def extra(path, value, code='extra'):
        differences.append({'code': code, 'observed_path': path, 'observed': value})

    def walk(w, g, wp, gp, trace=False):
        if type(w) is not type(g):
            differences.append({'code': 'type', 'expected_path': wp, 'observed_path': gp,
                                'expected': w, 'observed': g})
        elif isinstance(w, dict):
            for k in w:
                if k not in g:
                    missing(ptr(wp, k), w[k])
                elif k == 'bits' and wp.endswith('/eflags') and type(g[k]) is int:
                    # Apply the PINNED definition mask, never the candidate's claimed mask.
                    mask = w['defined_mask']
                    if not 0 <= g[k] <= FULL or (g[k] & mask) != w[k]:
                        differences.append({'code': 'masked_bits', 'expected_path': ptr(wp, k),
                                            'observed_path': ptr(gp, k), 'mask': mask,
                                            'expected': w[k], 'observed': g[k]})
                else:
                    walk(w[k], g[k], ptr(wp, k), ptr(gp, k), k == 'trace')
            for k in sorted(g.keys() - w.keys()):
                extra(ptr(gp, k), g[k])
        elif isinstance(w, list) and trace:
            # Each expected attempt has a unique static site in this bounded suite.
            # Key by site before checking order: a middle omission never shifts blame
            # to later accesses. Keep one occurrence, prefer an exact payload match.
            used = set()
            assigned = []
            for i, row in enumerate(w):
                candidates = [j for j, r in enumerate(g) if isinstance(r, dict) and r.get('site') == row['site']]
                if not candidates:
                    missing(ptr(wp, i), row, 'missing_event')
                    continue
                pick = candidates[0]
                if len(candidates) > 1:
                    canonical = json.dumps(row, sort_keys=True)
                    pick = next((j for j in candidates if json.dumps(g[j], sort_keys=True) == canonical), pick)
                used.add(pick)
                assigned.append((pick, row['site']))
                walk(row, g[pick], ptr(wp, i), ptr(gp, pick))
            for j, r in enumerate(g):
                if j not in used:
                    extra(ptr(gp, j), r, 'extra_event')
            if assigned != sorted(assigned):
                differences.append({'code': 'event_order', 'expected_path': wp, 'observed_path': gp,
                                    'expected': [s for _, s in assigned],
                                    'observed': [s for _, s in sorted(assigned)]})
        elif isinstance(w, list):
            for i, (a, b) in enumerate(zip(w, g)):
                walk(a, b, ptr(wp, i), ptr(gp, i))
            for i in range(len(g), len(w)):
                missing(ptr(wp, i), w[i])
            for j in range(len(w), len(g)):
                extra(ptr(gp, j), g[j])
        elif w != g:
            differences.append({'code': 'value', 'expected_path': wp, 'observed_path': gp,
                                'expected': w, 'observed': g})

    walk(want, got, '', '')
    return differences


def run(args):
    p = Parser(description=__doc__)
    subs = p.add_subparsers(dest='mode', required=True)
    for name in ('spec', 'check'):
        q = subs.add_parser(name)
        q.add_argument('pilot', help='pinned W1 output/IntegerPilot/pilot.json')
        if name == 'check':
            q.add_argument('observations', help='complete UTF-8 observation JSON or - for stdin')
    opts = p.parse_args(args)
    if opts.pilot == '-':
        raise InputError('pilot must be a file path')
    cases = assemble_cases(load(opts.pilot, pinned=True))
    common = {'pilot_sha256': PILOT_SHA, 'cases': cases}
    if opts.mode == 'spec':
        return 0, {'schema': SPEC, **common}
    observations = load(opts.observations)
    diffs = compare({'schema': OBS, **common}, observations)
    observed_cases = observations.get('cases') if isinstance(observations, dict) else None
    return int(bool(diffs)), {
        'schema': RESULT, 'status': 'DIFFERENCE' if diffs else 'MATCH',
        'scope': 'synthetic projection only; no execution or native parity evidence',
        'pilot_sha256': PILOT_SHA, 'expected_cases': len(cases),
        'observed_cases': len(observed_cases) if isinstance(observed_cases, dict) else None,
        'difference_count': len(diffs), 'differences': diffs,
    }


def main():
    try:
        code, report = run(sys.argv[1:])
    except (ValueError, OSError, RecursionError) as exc:
        code, report = 2, {'schema': RESULT, 'status': 'ERROR', 'error': str(exc)}
    print(json.dumps(report, sort_keys=True, separators=(',', ':'), ensure_ascii=True))
    return code


if __name__ == '__main__':
    raise SystemExit(main())
