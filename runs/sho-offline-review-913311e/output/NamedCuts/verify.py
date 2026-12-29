"""Independent static named-cut oracle. Never import snapshot/project code."""
import argparse
from array import array
from bisect import bisect_left
from collections import Counter, defaultdict
import csv
from functools import lru_cache
from hashlib import sha256
import io
import json
from pathlib import Path

SNAP = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
BASE = 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
START = '3cd4b5814f2fc99faf08216fca308a83910ca3cc790d77d04332f3a44818353f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
GEN = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
FIELDS = 'va size ops owner mnemonic kind target reason'.split()
TWO = set('''JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ'''.split())
# Inner-to-outer structural requirements: (call label, owner), exact stack length if marked.
WIN = (0x694e24, 0x694ce9)
RULES = {
    0x403739: (((0x404085, 0x403f70),), ((0x404e56, 0x404e00),)),
    0x404204: (((0x404880, 0x4046d0),),),
    0x7b2495: (((0x622119, 0x622070),),),
    0x7b2822: (((0x62212f, 0x622070), (0x623572, 0x6234c0), (0x6237e6, 0x6236e0)),),
    **dict.fromkeys((0x4014fb, 0x401531, 0x4015e8, 0x4016c4), ((WIN,),)),
    **dict.fromkeys((0x42b3c5, 0x42b3cb), (((0x401600, 0x4014b0), WIN),)),
    **dict.fromkeys((0x623e3e, 0x623e4f), (((0x88f112, 0x88f100),), ((0x42f1a3, 0x42f170), (0x401611, 0x4014b0), WIN))),
}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def pinned(path, digest):
    raw = path.read_bytes()
    require(sha256(raw).hexdigest() == digest, f'pin mismatch: {path}')
    return raw


def rows(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8-sig'), newline=''), delimiter='\t')


def index(raw, tables):
    starts, positions = array('I'), array('I')
    stream = io.BytesIO(raw)
    header = stream.readline()
    require(header.decode().split() == FIELDS, 'site header')
    offset, end = len(header), 0
    switches = {}
    for line in stream:
        address, length, _ = line.split(b'\t', 2)
        pc, size = int(address, 16), int(length)
        require(pc >= end and 1 <= size <= 15 and pc + size <= 2**32, 'site interval')
        starts.append(pc)
        positions.append(offset)
        offset += len(line)
        end = pc + size
        if b'\tswitch\t' in line:
            switches[pc] = None
    positions.append(offset)
    for record in rows(tables):
        pc = int(record['pc'], 16)
        require(switches[pc] is None, 'duplicate switch')
        switches[pc] = [int(a, 16) for a in record['targets'].split(',')]
    require(all(switches.values()), 'missing switch')

    @lru_cache(maxsize=65536)
    def lookup(pc):
        n = bisect_left(starts, pc)
        if n < len(starts) and starts[n] == pc:
            line = raw[positions[n]:positions[n+1]].decode()
            r = dict(zip(FIELDS, next(csv.reader([line], delimiter='\t')), strict=True))
            if pc in switches:
                r['targets'] = switches[pc]
            return r
    return lookup


def eligible(labels, targets, get, functions, gaps):
    entries = {int(r['entry_va'], 16) for r in functions}
    spans = [(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in gaps]
    names = defaultdict(set)
    for r in labels:
        names[r['target']].add(r['role'])
    observed = {}
    for r in targets:
        addr = r['target']
        require(addr in names and addr not in observed and hex(int(addr, 16)) == addr, 'named address domain')
        site = get(int(addr, 16))
        owner = site['owner'] if site else ''
        require(owner == r['owner'] and owner in ('', addr) and bool(site) == bool(r['active']), 'owner or presence')
        pc = int(addr, 16)
        require((pc in entries) == bool(owner), 'original function start')
        if 'type' in names[addr]:
            require(not site and names[addr] == {'type'}, 'type is not a starting label')
            status = 'data'
        elif site:
            status = 'entry' if owner else 'unowned'
        else:
            n = bisect_left(spans, (pc+1,)) - 1
            require(n >= 0 and pc < spans[n][1], 'missing gap interval')
            status = 'gap'
        require(status == r['status'], 'eligibility mismatch')
        observed[addr] = status
    require(names.keys() == observed.keys(), 'label coverage')
    return observed


def matches(get, target, stack, chain):
    if len(stack) < len(chain) or (chain[-1] == WIN and len(stack) != len(chain)):
        return False
    for (call, origin), resume in zip(chain, reversed(stack)):
        if resume != call + 5:
            return False
        row = get(call)
        if not row or (row['kind'], row['size'], row['owner'], row['target']) != ('call', '5', hex(origin), target):
            return False
        target = hex(origin)
    return True


def transitions(pc, stack, row, gate, get):
    # Returns (cut cause, destination, reason override) or ordered labelled edges.
    kind, name = row['kind'], row['mnemonic']
    target = int(row['target'], 16) if row['target'] else None
    after = pc + int(row['size'])
    if gate and gate['if_presented'] != 'reached':
        return 'policy-' + gate['if_presented'], None, None
    if kind == 'stop':
        return 'emitted-stop', None, None
    if kind == 'native' and name == 'RDTSC':
        return 'missing-cpu-feature', None, 'guest timestamp counter absent'
    if kind == 'initializer':
        if (pc, target, after) != (0x694d78, 0x695734, 0x694d7d):
            return 'unknown-table', target, None
        return [('call', 0x694ec8, stack + (after,))]
    if kind == 'ret':
        if not stack:
            return []
        edges = [('resume', stack[-1], stack[:-1])]
        if pc == 0x694fa9 and stack[-1] == 0x694d7d:
            edges.insert(0, ('call', 0x6958aa, stack))
        return edges
    if kind == 'service' and pc == 0x68b5d2:
        reason = 'requires paired constructor callers and retired first scalar'
        if len(stack) < 2:
            return 'missing-parent', None, reason
        pair = ((stack[-1]-5, stack[-1]-75), (stack[-2]-5, stack[-2]-10))
        if not matches(get, '0x68b550', stack, pair):
            return 'wrong-parent', None, reason
    if kind in ('service', 'bind', 'invoke') and pc in RULES:
        chains = RULES[pc]
        if not any(matches(get, row['owner'], stack, c) for c in chains):
            reason = 'requires caller ' + ' or '.join(hex(c[0][0]) for c in chains)
            return 'wrong-parent' if stack else 'missing-parent', None, reason
    if kind in ('native', 'service', 'data', 'bind', 'invoke'):
        return [('fallthrough', after, stack)]
    if kind == 'switch':
        return [('branch', label, stack) for label in row['targets']]
    require(kind in ('call', 'branch'), 'unexpected site kind')
    if target is None:
        return 'indirect-' + kind, None, None
    if kind == 'call':
        return [('call', target, stack + (after,))]
    if name.upper() in TWO:
        return [('fallthrough', after, stack), ('branch', target, stack)]
    if name.upper() == 'JMP':
        return [('branch', target, stack)]
    return 'unknown-branch-form', None, None


def walk(root, get, policy, bound=2000, depth=32):
    require(bound > 0 and depth > 0, 'positive graph limits required')
    require(get(root) and get(root)['owner'] == hex(root), 'not an entry')
    # List iteration extends in FIFO order. Store only the first parent index.
    order = [(root, (), -1)]
    known = {(root, ())}
    cuts, limits = {}, Counter()
    for i, (pc, stack, parent) in enumerate(order):
        row, gate = get(pc), policy.get(pc)
        result = transitions(pc, stack, row, gate, get)
        if isinstance(result, tuple):
            cause, dest, reason = result
            cuts.setdefault((pc, cause, dest), (i, reason))
            continue
        for transfer, dest, context in result:
            child = get(dest)
            if not child:
                cause = 'unlisted-' + transfer
            elif transfer == 'call' and child['owner'] != hex(dest):
                cause = 'not-function-entry'
            elif transfer in ('fallthrough', 'branch') and child['owner'] != row['owner'] and not (
                    transfer == 'branch' and row['mnemonic'] == 'JMP' and child['owner'] == hex(dest)):
                cause = 'cross-owner-' + transfer
            else:
                state = (dest, context)
                if state not in known:
                    if len(context) > depth:
                        limits['depth'] += 1
                    elif len(order) >= bound:
                        limits['states'] += 1
                    else:
                        known.add(state)
                        order.append((dest, context, i))
                continue
            cuts.setdefault((pc, cause, dest), (i, None))
    stops = []
    for (pc, cause, dest), (idx, reason) in cuts.items():
        path = []
        stack = order[idx][1]
        while idx != -1:
            label, _, idx = order[idx]
            path.append(hex(label))
        path.reverse()
        stop = dict(get(pc), path=path, steps=len(path)-1, pending_resumes=list(map(hex, stack)),
                    checkpoint=policy.get(pc, {}).get('id'), cause=cause,
                    destination=None if dest is None else hex(dest))
        if reason is not None:
            stop['reason'] = reason
        stops.append(stop)
    stops.sort(key=lambda r: (r['steps'], int(r['va'], 16), r['cause']))
    for n, stop in enumerate(stops, 1):
        stop['rank'] = n
    return dict(first_stops=stops, states=len(order), max_states=bound, max_depth=depth,
                truncated=bool(limits), cut_edges=dict(limits))


def encode(obj):
    return (json.dumps(obj, sort_keys=True, separators=(',', ':'))+'\n').encode('ascii')


def compare(expected, raw):
    if expected != raw:
        offset = next((i for i, (a,b) in enumerate(zip(expected, raw)) if a != b), min(len(expected), len(raw)))
        raise ValueError(f'frontiers byte mismatch at {offset}; expected {sha256(expected).hexdigest()}')


def main():
    p = argparse.ArgumentParser()
    for key in ('root','baseline','snapshot','post'):
        p.add_argument('--'+key, type=Path, required=key!='post')
        if key != 'root':
            p.add_argument('--'+key+'-sha', required=key!='post')
    a = p.parse_args()
    require((a.post is None) == (a.post_sha is None), 'post and post-sha required together')
    require((a.baseline_sha, a.snapshot_sha) == (BASE, SNAP), 'wrong provenance')
    base = a.root/a.baseline/'review'
    snap = a.root/a.snapshot
    catalog = json.loads(pinned(base/'catalog.json', BASE))
    require(catalog['linked_index'] == SNAP, 'baseline linkage')
    idx = json.loads(pinned(snap/'INDEX.json', SNAP))
    require(idx['integrity']['generated/generated.json'] == GEN, 'generated pin')
    gen = snap/'generated'
    files = json.loads(pinned(gen/'generated.json', GEN))['files']
    tools = snap/'source/tools'
    pinned(tools/'lift/startup.py', START)
    policy = {}
    for r in rows(pinned(tools/'offline/checkpoints.tsv', POLICY)):
        if r['image'] == 'sho':
            key = int(r['primary_va'], 16)
            require(key not in policy and r['if_presented'] in ('gated','unsupported','reached'), 'checkpoint')
            policy[key] = r
    get = index(*(pinned(gen/name, files[name]) for name in ('sites.tsv','switches.tsv')))
    def source(name):
        return rows(pinned(base/name, catalog['files'][name]))
    for name in ('functions.tsv', 'gaps.tsv'):
        require(files[name] == catalog['files'][name], 'detached ' + name)
    status = eligible(source('labels.tsv'), source('targets.tsv'), get, source('functions.tsv'), source('gaps.tsv'))
    require(Counter(status.values()) == {'entry':997,'gap':96,'data':97,'unowned':653}, 'domains')
    roots = {addr:walk(int(addr,16), get, policy) for addr,s in status.items() if s=='entry'}
    raw = encode(dict(schema=1, scope='named-static-frontiers', linked_index=SNAP,
                      runtime_authority=False, observed_gameplay=False, roots=roots))
    if a.post:
        review = a.root/a.post/'review'
        actual = json.loads(pinned(review/'catalog.json', a.post_sha))
        receipts = actual['files']
        require(receipts['query.py'] != catalog['files']['query.py'], 'unchanged reader')
        expected = dict(catalog, files={**catalog['files'], 'query.py':receipts['query.py'],
                                        'frontiers.json':sha256(raw).hexdigest()})
        require(encode(actual) == encode(expected), 'post catalog mismatch')
        for name in ('targets.tsv','labels.tsv','functions.tsv','gaps.tsv','query.py'):
            pinned(review/name, receipts[name])
        compare(raw, (review/'frontiers.json').read_bytes())
    reports = roots.values()
    stops = [st for r in reports for st in r['first_stops']]
    limits = Counter()
    for r in reports:
        limits.update(r['cut_edges'])
    summary = dict(post=bool(a.post), domain=Counter(status.values()), sha256=sha256(raw).hexdigest(), bytes=len(raw),
                   states=sum(r['states'] for r in reports), limits=limits, truncated=sum(r['truncated'] for r in reports),
                   cuts=len(stops), causes=Counter(st['cause'] for st in stops), max_steps=max(st['steps'] for st in stops),
                   max_stops=max(len(r['first_stops']) for r in reports), over_eight=sum(len(r['first_stops'])>8 for r in reports),
                   empty=sum(not r['first_stops'] for r in reports), paths_with_repeats=sum(len(set(st['path'])) < len(st['path']) for st in stops))
    print(json.dumps(summary, sort_keys=True))


if __name__ == '__main__':
    main()
