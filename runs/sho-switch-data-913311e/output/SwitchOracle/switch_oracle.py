"""Static W32 -> switch-ledger noninterference witness. No guest instruction evaluation.

This is a consumer-side veto, not switch discovery, byte proof, or authorization.
Authority for the exact ordered vectors must come from an external approval seal.
"""
import argparse
from array import array
from bisect import bisect_left
from collections import Counter, defaultdict
import csv
from graphlib import TopologicalSorter
from hashlib import file_digest, sha256
import io
import json
from pathlib import Path
import struct
from typing import NamedTuple


SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
SCOPE_32 = 'Static direct-flow candidates only. Review seeds are independent; no runtime reachability or grants.'
SCOPE_34 = 'Static control-flow candidates only. Review seeds are independent; no runtime reachability or grants.'
EVIDENCE = {
    'constructors.json': 'b53997cf80b7612928b744ac7f1d84dad113d666c58d49247df223afcd06e5fd',
    'constructors.tsv': '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16',
    'startup.json': '4ffe841c5f2b258bc6028404b5172a1c1c3a4927f142f15cde7649188877a7f7',
}
HEADER = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets'
STOP = b'\tJMP\tstop\t\tindirect-or-local-branch\n'
SWITCH = b'\tJMP\tswitch\t\t\n'


def require(test, message):
    if not test:
        raise ValueError(message)


def pinned(path, digest):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == digest, f'unsealed input: {path}')
    return data


def unique(items):
    obj = dict(items)
    require(len(items) == len(obj), 'ambiguous JSON key')
    return obj


def tsv(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


class Vector(NamedTuple):
    owner: int
    cmp: int
    ja: int
    default: int
    reg: int
    table: int
    targets: tuple


def dword(token):
    require(3 <= len(token) <= 10, 'switch dword length')
    n = int(token, 16)
    require(n >= 0 and hex(n).encode() == token, 'noncanonical switch dword')
    return n


def vectors(data):
    lines = data.split(b'\n')
    require(lines[0] == HEADER and not lines[-1] and len(lines) > 2, 'empty or malformed switch grant')
    result = {}
    last = -1
    for line in lines[1:-1]:
        fields = line.split(b'\t')
        require(len(fields) == 8, 'switch record width')
        pc, owner, cmp, ja, default, reg, table = map(dword, fields[:-1])
        targets = tuple(map(dword, fields[-1].split(b',')))
        require(pc > last and owner and pc != 0x4012e2, 'duplicate, unsorted, orphan or protected switch')
        require(ja == cmp + 3 and pc - ja in (2, 6) and reg in (0, 4, 8, 12, 20, 24, 28), 'switch guard')
        require(2 <= len(targets) <= 128 and table and not table % 4 and table + 4 * len(targets) <= 2**32,
                'switch table extent')
        result[pc] = Vector(owner, cmp, ja, default, reg, table, targets)
        last = pc
    return result


def check_tables(vs, gaps, binary):
    # W32 unlisted.bin concatenates immutable gap bytes. Only compare literal dwords;
    # never decode, map or add sites from the gap bytes.
    spans = sorted((s.table, s.targets) for s in vs.values())
    cursor = n = 0
    for rec in tsv(gaps):
        start, end = int(rec['start'], 16), int(rec['end_exclusive'], 16)
        while n < len(spans) and spans[n][0] < end:
            table, targets = spans[n]
            require(start <= table and table + 4 * len(targets) <= end, 'table outside one W32 gap')
            require(struct.unpack_from(f'<{len(targets)}I', binary, cursor + table - start) == targets,
                    'stale or reordered target vector')
            n += 1
        if n == len(spans):
            return
        cursor += end - start
    raise ValueError('unbound table')


# Unlisted data never becomes a graph node: Index.position accepts only W32 exact starts.
class Index:
    """Index only externally pinned W32 rows, recording a conservative owner-call graph."""
    def __init__(self, sites):
        self.data = sites
        self.starts, self.offsets = array('I'), array('I')
        self.named = defaultdict(set)
        self.indexed = {}
        cursor = sites.index(b'\n') + 1
        source = io.BytesIO(sites)
        source.seek(cursor)
        for line in source:
            pc = int(line.partition(b'\t')[0], 16)
            self.starts.append(pc)
            self.offsets.append(cursor)
            cursor += len(line)
            if b'\tCALL\t' in line or b'\tJMP\t' in line or b'\tcall\t' in line:
                _, size, _, owner, mnemonic, kind, target, _ = line.split(b'\t')
                if mnemonic == b'JMP' and size == b'7':
                    self.indexed[pc] = int(owner or b'0', 16)
                if owner and target and kind in (b'call', b'branch', b'stop'):
                    self.named[int(owner, 16)].add(int(target, 16))
        self.offsets.append(cursor)

    def position(self, pc):
        i = bisect_left(self.starts, pc)
        require(i < len(self.starts) and self.starts[i] == pc, f'not a listed start {pc:#x}')
        return self.offsets[i], self.offsets[i + 1]

    def row(self, pc):
        start, end = self.position(pc)
        return self.data[start:end-1].decode('ascii').split('\t')


def projection(index, functions, vs):
    """Exact expected ledger digests; no projected generated files are written."""
    counts = Counter(s.owner for s in vs.values())
    guards = {v for pc, s in vs.items() for v in (s.cmp, s.ja, pc)}
    data, cursor, sites_hash = memoryview(index.data), 0, sha256()
    for pc, s in vs.items():
        owner = hex(s.owner)
        require(index.row(s.cmp)[1:] == ['3', '10', owner, 'CMP', 'native', '', ''], 'changed CMP')
        require(index.row(s.ja)[1:] == [str(pc - s.ja), '3', owner, 'JA', 'branch', hex(s.default), ''],
                'changed JA')
        start, end = index.position(pc)
        require(data[start:end] == f'{pc:#x}\t7\t4\t{owner}'.encode() + STOP, 'not a W32 indexed stop')
        for target in (s.default, *s.targets):
            require(target not in guards and index.row(target)[3] == owner, 'guard ingress or foreign target')
        sites_hash.update(data[cursor:end-len(STOP)])
        sites_hash.update(SWITCH)
        cursor = end
    sites_hash.update(data[cursor:])
    owner_hash, entries = sha256(), set()
    rows = io.BytesIO(functions)
    owner_hash.update(next(rows))
    for line in rows:
        entry, _, thunk, _ = line.split(b'\t', 3)
        va = int(entry, 16)
        entries.add(va)
        if va in counts:
            head, _, stops = line.rpartition(b'\t')
            remaining = int(stops) - counts[va]
            require(thunk == b'0' and remaining >= 0 and index.row(va)[3] == hex(va), 'incorrect owner ledger')
            line = head + f'\t{remaining}\n'.encode()
        owner_hash.update(line)
    require(counts.keys() <= entries, 'unknown switch owner')
    return entries, {'sites.tsv': sites_hash.hexdigest(), 'functions.tsv': owner_hash.hexdigest()}


def closure(seeds, edges):
    visited = set()
    stack = list(seeds)
    while stack:
        pc = stack.pop()
        if pc not in visited:
            visited.add(pc)
            stack.extend(edges(pc))
    return visited


def startup_bound(row, root, blocked, vs):
    """Overapproximate startup.py, including unmatched calls' continuations.

    Any matched return resumes a statically reachable call continuation already added.
    Include both initializer callback review roots, never the C++ constructor dispatcher.
    """
    def edges(pc):
        _, size, _, _, mnemonic, kind, target, _ = row(pc)
        if pc in blocked:
            return ()
        if pc in vs:
            return vs[pc].targets
        if kind in ('stop', 'ret'):
            return ()
        following = pc + int(size)
        if kind == 'initializer':
            require((pc, target, following) == (0x694d78, '0x695734', 0x694d7d), 'unrecognized initializer')
            return 0x694ec8, 0x6958aa, following
        if kind in ('call', 'branch'):
            dest = int(target, 16)
            return (dest,) if mnemonic == 'JMP' else (dest, following)
        require(kind in ('native', 'service', 'bind', 'invoke', 'data'), 'unrecognized startup edge')
        return (following,)
    return closure([root], edges)


def denial_cut(row, pc, vs):
    """A stricter publication proof than the generic W12 graph classifier.

    In this wave, local arms may contain only native rows or direct branches.
    Show that the only sink is the unchanged, unselected JA-default STOP. A
    cycle with an exit would also fail this universal finite-path proof.
    """
    s = vs[pc]
    terminal = row(s.default)
    require(terminal[1:] == ['7', '4', hex(s.owner), 'JMP', 'stop', '', 'indirect-or-local-branch'],
            f'{pc:#x}: default is not the retained denial')
    barriers = {v for key, vector in vs.items() for v in (key, vector.cmp, vector.ja)}
    arcs = {}

    def edges(va):
        _, size, _, owner, form, kind, target, _ = row(va)
        require(va not in barriers and owner == hex(s.owner), f'{pc:#x}: guard reentry or foreign arm')
        if va == s.default:
            after = ()
        elif kind == 'branch':
            dest = int(target, 16)
            after = (dest,) if form == 'JMP' else (dest, va + int(size))
        else:
            require(kind == 'native', f'{pc:#x}: nonlocal or alternative endpoint at {va:#x}')
            after = (va + int(size),)
        arcs[va] = after
        return after

    seen = closure((*s.targets, s.default), edges)
    TopologicalSorter(arcs).prepare()  # rejects any cycle, even with another route to the stop
    return dict(owner=hex(s.owner), cmp=hex(s.cmp), ja=hex(s.ja), unchanged_stop=hex(s.default),
                slots=list(map(hex, s.targets)), sites=len(seen),
                edges={hex(k): list(map(hex, arcs[k])) for k in sorted(arcs)})


def fingerprint(values):
    return sha256(b''.join(struct.pack('<I', x) for x in sorted(values))).hexdigest()


def consumers(index, entries, vs, checks, policy):
    summary = json.loads(checks['constructors.json'])
    startup = json.loads(checks['startup.json'])
    slots = list(tsv(checks['constructors.tsv']))
    roots = {int(row['root'], 16) for row in slots}
    require(len(slots) == len(roots) == summary['roots'] == 1301 and roots <= entries, 'constructor roots')
    require(summary['sites_sha256'] == SITES and summary['authorized'] is False and
            Counter(row['class'] for row in slots) == Counter(summary['classes']), 'constructor receipt')
    # W12 never enters another body except by a named entry call or JMP. Include even
    # dead rows and stopped direct calls/tails; assume every callee may return.
    owners = closure(roots, lambda va: index.named[va] & entries if va in index.named else ())
    require(not owners.intersection(index.indexed.values()), 'indexed JMP within constructor upper bound')
    require(not any(s.owner in owners for s in vs.values()), 'switch owner in constructor upper bound')
    require(index.row(0x694da1)[5:] == ['stop', '0x69572e', 'offline:crt.constructor_dispatch'] and
            index.row(0x4012e2)[5] == 'stop', 'protected stop changed')
    sho = {int(r['primary_va'], 16): r['if_presented'] for r in tsv(policy) if r['image'] == 'sho'}
    blocked = {pc for pc, p in sho.items() if p != 'reached'}
    require(0x694da1 in blocked and not sho.keys() & vs.keys(), 'changed policy site')
    reviews = [(startup['entry_va'], startup['frontier'])] + [(r['entry'], r) for r in startup['native_review']]
    bounds, union = {}, set()
    for entry, review in reviews:
        root = int(entry, 16)
        before = startup_bound(index.row, root, blocked, {})
        union.update(before)
        require(not before.intersection(index.indexed), f'indexed JMP within review bound {entry}')
        require(before == startup_bound(index.row, root, blocked, vs), f'review closure delta {entry}')
        require(not review['truncated'] and all(int(s['va'], 16) in before for s in review['first_stops']),
                f'incomplete review closure {entry}')
        bounds[entry] = {'upper_bound_sites': len(before), 'set_sha256': fingerprint(before),
                         'W32_context_states': review['states'],
                         'W32_stops': review.get('stop_count', len(review['first_stops']))}
    return dict(authorized=False, constructor_roots=len(roots), constructor_owner_bound=len(owners),
                constructor_owner_set_sha256=fingerprint(owners), constructor_classes=summary['classes'],
                dispatch_gate=summary['dispatch_gate'], first_blocked_slot=summary['first_blocked_slot'],
                startup_bounds=bounds, startup_union_sites=len(union), startup_set_sha256=fingerprint(union),
                W32_indexed_jmps=len(index.indexed), indexed_intersection=0)


def check_post(post, expected):
    files = json.loads((post / 'generated.json').read_bytes(), object_pairs_hook=unique)['files']
    for name, digest in expected.items():
        require(files.get(name) == digest, f'wrong post catalog: {name}')
        with (post / name).open('rb') as stream:
            require(file_digest(stream, 'sha256').hexdigest() == digest, f'wrong post ledger: {name}')


def check_reports(post_checks, checks, expected):
    pinned(post_checks / 'constructors.tsv', EVIDENCE['constructors.tsv'])
    compare_reports(checks, expected, post_checks)


def compare_reports(checks, expected, post_checks):
    # Equality must preserve JSON types (False != 0 here), scope and every field,
    # but not arbitrary tied-map serialization order in W12's summary.
    for name in ('constructors.json', 'startup.json'):
        prior = json.loads(checks[name])
        if name == 'constructors.json':
            prior.update(sites_sha256=expected['sites.tsv'], switches_sha256=expected['switches.tsv'])
        else:
            require(prior.get('scope') == SCOPE_32, 'unexpected prior startup scope')
            prior['scope'] = SCOPE_34
        actual = json.loads((post_checks / name).read_bytes(), object_pairs_hook=unique)
        require(json.dumps(actual, sort_keys=True) == json.dumps(prior, sort_keys=True), f'changed {name}')


def certify(args):
    require(args.baseline_sha == SITES and args.baseline_catalog_sha == CATALOG, 'not the sealed W32 baseline')
    base = args.baseline
    files = json.loads(pinned(base / 'generated.json', CATALOG))['files']
    require(files['sites.tsv'] == SITES and 'switches.tsv' not in files and not (base / 'switches.tsv').exists(),
            'unexpected baseline ledger')
    checks = {name: pinned(base.parent / 'checks' / name, digest) for name, digest in EVIDENCE.items()}
    policy = pinned(args.root / 'tools/offline/checkpoints.tsv', POLICY)
    vs = vectors(pinned(args.approved, args.approved_sha))
    check_tables(vs, pinned(base / 'gaps.tsv', files['gaps.tsv']), pinned(base / 'unlisted.bin', files['unlisted.bin']))
    index = Index(pinned(base / 'sites.tsv', SITES))
    entries, expected = projection(index, pinned(base / 'functions.tsv', files['functions.tsv']), vs)
    for name in ('services.tsv', 'unlisted.bin', 'gaps.tsv'):
        expected[name] = files[name]
    pinned(base / 'services.tsv', files['services.tsv'])
    expected['switches.tsv'] = args.approved_sha
    result = consumers(index, entries, vs, checks, policy)
    result['denial_cuts'] = {hex(pc): denial_cut(index.row, pc, vs) for pc in vs}
    if args.post:
        check_post(args.post, expected)
    if args.post_checks:
        require(args.post is not None, '--post-checks requires --post')
        check_reports(args.post_checks, checks, expected)
    return dict(result, mode='post' if args.post else 'pre', reports_compared=bool(args.post_checks),
                scope='static ledger noninterference only; external byte, role and publication proofs required',
                switches=len(vs), slots=sum(len(s.targets) for s in vs.values()),
                distinct_arcs=sum(len(set(s.targets)) for s in vs.values()),
                baseline_sites=SITES, baseline_catalog=CATALOG, baseline_reports=EVIDENCE, expected=expected)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for arg in ('root', 'baseline', 'approved', 'post', 'post-checks'):
        p.add_argument('--' + arg, type=Path, required=not arg.startswith('post'))
    for arg in ('baseline-sha', 'baseline-catalog-sha', 'approved-sha'):
        p.add_argument('--' + arg, required=True)
    try:
        report = certify(p.parse_args())
    except (ValueError, KeyError, TypeError, OSError, struct.error) as exc:
        p.exit(1, f'REJECT: {exc}\n')
    print(json.dumps(report, indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
