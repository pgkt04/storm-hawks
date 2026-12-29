"""Independent W49 named-root frontier receipt verifier (data only, no package imports).

Paths below are external inputs. Optional --emit writes only the expected canonical
frontier to the supplied artifact path; it is not needed for a pre- or post-check.
"""
import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
from functools import lru_cache
from hashlib import sha256
from io import BytesIO, StringIO
import json
from pathlib import Path

H48 = 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
I45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
FIELDS = 'va size ops owner mnemonic kind target reason'.split()
BRANCHED = frozenset(('JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ').split())
# Original W45 static call-label and owner requirements. Dict order is refusal-reason order.
WM = {0x694e24: 0x694ce9}
CFG = {0x401600: 0x4014b0}
SL = {0x88f112: 0x88f100, 0x42f1a3: 0x42f170}
DIRECT = {0x403739: {0x404085: 0x403f70, 0x404e56: 0x404e00},
          0x404204: {0x404880: 0x4046d0}, 0x7b2495: {0x622119: 0x622070},
          0x7b2822: {0x62212f: 0x622070}, 0x4014fb: WM, 0x401531: WM,
          0x4015e8: WM, 0x4016c4: WM, 0x42b3c5: CFG, 0x42b3cb: CFG,
          0x623e3e: SL, 0x623e4f: SL}
# Inner to outer. True = exact depth; False = suffix only.
CONTEXT = {0x694e24: (True, ()), 0x401600: (True, (WM,)),
           0x42f1a3: (True, ({0x401611: 0x4014b0}, WM)),
           0x62212f: (False, ({0x623572: 0x6234c0}, {0x6237e6: 0x6236e0}))}


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def digest(b):
    return sha256(b).hexdigest()


def canon(obj):
    return (json.dumps(obj, sort_keys=True, separators=(',', ':'), ensure_ascii=True) + '\n').encode('ascii')


def sealed(path, expected):
    data = path.read_bytes()
    require(digest(data) == expected, 'receipt digest mismatch: ' + str(path))
    return data


def rows(data):
    return csv.DictReader(StringIO(data.decode('utf-8-sig'), newline=''), delimiter='\t')


def word(s):
    n = int(s, 16)
    require(hex(n) == s and 0 <= n < 2**32, 'noncanonical label: ' + s)
    return n


def index(data, tables):
    """Parse records on demand; index the authenticated physical TSV without enriching rows."""
    switches = {word(r['pc']): tuple(map(word, r['targets'].split(','))) for r in rows(tables)}
    starts, offsets = array('I'), array('Q')
    stream = BytesIO(data)
    header = stream.readline().decode('utf-8-sig').rstrip('\r\n').split('\t')
    require(header == FIELDS, 'sites.tsv field identity')
    offset, end, actual_switches = stream.tell(), 0, []
    for line in stream:
        label, size, _ = line.split(b'\t', 2)
        va, size = int(label, 16), int(size)
        require(va >= end and 1 <= size <= 15 and va + size <= 2**32, 'site geometry')
        if b'\tswitch\t' in line:
            actual_switches.append(va)
        starts.append(va)
        offsets.append(offset)
        offset += len(line)
        end = va + size
    require(actual_switches == list(switches), 'switch site coverage/order')
    offsets.append(offset)

    @lru_cache(maxsize=65536)
    def site(va):
        i = bisect_left(starts, va)
        if i == len(starts) or starts[i] != va:
            return None
        line = data[offsets[i]:offsets[i+1]].decode('utf-8')
        row = dict(zip(FIELDS, next(csv.reader([line], delimiter='\t')), strict=True))
        if va in switches:
            row['targets'] = switches[va]
        return row

    # Source table JA default is a separate owner-bound label before the case arms.
    for r in rows(tables):
        pc, cmp_, ja = (word(r[k]) for k in ('pc', 'cmp', 'ja'))
        require(ja == cmp_ + 3 and pc - ja in (2, 6), 'switch guard geometry')
        for addr, size, form, kind, target in ((cmp_, 3, 'CMP', 'native', ''),
                (ja, pc - ja, 'JA', 'branch', r['default']), (pc, 7, 'JMP', 'switch', '')):
            x = site(addr)
            require(x is not None and (int(x['size']), x['mnemonic'], x['kind'], x['target'], x['owner'], x['reason']) ==
                    (size, form, kind, target, r['owner'], ''), 'switch guard site')
        require(site(pc)['ops'] == '4' and all(site(v) and site(v)['owner'] == r['owner'] for v in (word(r['default']), *switches[pc])), 'switch owner or identity')
    return site


def parent_ok(site, row, tags):
    rules = DIRECT[word(row['va'])]
    if not tags:
        return False
    immediate = tags[-1] - 5
    exact, outer = CONTEXT.get(immediate, (False, ()))
    if len(tags) < 1 + len(outer) or (exact and len(tags) != 1 + len(outer)):
        return False
    to_owner = row['owner']
    for tag, allowed in zip(reversed(tags), (rules, *outer)):
        addr = tag - 5
        if addr not in allowed:
            return False
        c = site(addr)
        if not c or (c['kind'], int(c['size']), c['owner'], c['target']) != ('call', 5, hex(allowed[addr]), to_owner):
            return False
        to_owner = c['owner']
    return True


def paired(site, tags):
    if len(tags) < 2:
        return False
    outer, inner = tags[-2] - 10, tags[-1] - 75
    for source, label, endpoint in ((outer, outer + 5, inner), (inner, inner + 70, 0x68b550)):
        r = site(label)
        if not r or (r['kind'], r['size'], r['owner'], r['target']) != ('call', '5', hex(source), hex(endpoint)):
            return False
    return True


def frontier(site, policy, root, max_states=2000, max_depth=32):
    """Label-only graph search. There is no operand/image state; tags are call-site evidence."""
    require(max_states > 0 and max_depth > 0, 'nonpositive search bound')
    initial = site(root)
    require(initial is not None and initial['owner'] == hex(root), 'not a root entry: ' + hex(root))
    # List insertion order is breadth-first discovery order. Parent indexes refer
    # to configurations, not just labels; stop keys intentionally do not include tags.
    nodes = [(root, (), -1, 0)]
    seen = {(root, ())}
    unique = {}
    cuts = Counter()
    for node_id, (va, tags, prev, steps) in enumerate(nodes):
        r = site(va)
        ck = policy.get(va)
        kind, m = r['kind'], r['mnemonic']
        following = va + int(r['size'])
        dest = int(r['target'], 16) if r['target'] else None

        def cut(cause, address=None, reason=None):
            key = va, cause, address
            if key not in unique:
                path = []
                i = node_id
                while i != -1:
                    path.append(hex(nodes[i][0]))
                    i = nodes[i][2]
                path.reverse()
                witness = dict(r, path=path, steps=steps, cause=cause, pending_resumes=list(map(hex, tags)),
                               destination=None if address is None else hex(address), checkpoint=ck['id'] if ck else None)
                if reason is not None:
                    witness['reason'] = reason
                unique[key] = witness

        def push(address, next_tags, form):
            there = site(address)
            if there is None:
                cut('unlisted-' + form, address)
                return
            if form == 'call' and there['owner'] != hex(address):
                cut('not-function-entry', address)
                return
            if form in ('branch', 'fallthrough') and there['owner'] != r['owner']:
                if not (form == 'branch' and m == 'JMP' and there['owner'] == hex(address)):
                    cut('cross-owner-' + form, address)
                    return
            key = (address, next_tags)
            if key not in seen:
                if len(next_tags) > max_depth:
                    cuts['depth'] += 1
                elif len(nodes) >= max_states:
                    cuts['states'] += 1
                else:
                    seen.add(key)
                    nodes.append((address, next_tags, node_id, steps + 1))

        if ck and ck['if_presented'] != 'reached':
            cut('policy-' + ck['if_presented'])
        elif kind == 'stop':
            cut('emitted-stop')
        elif kind == 'native' and m == 'RDTSC':
            cut('missing-cpu-feature', reason='guest timestamp counter absent')
        elif kind == 'initializer':
            if (va, dest, following) == (0x694d78, 0x695734, 0x694d7d):
                push(0x694ec8, tags + (following,), 'call')
            else:
                cut('unknown-table', dest)
        elif kind == 'ret':
            if tags:
                if va == 0x694fa9 and tags[-1] == 0x694d7d:
                    push(0x6958aa, tags, 'call')
                push(tags[-1], tags[:-1], 'resume')
        elif kind == 'service' and va == 0x68b5d2 and not paired(site, tags):
            cut('missing-parent' if len(tags) < 2 else 'wrong-parent', reason='requires paired constructor callers and retired first scalar')
        elif kind in ('service', 'bind', 'invoke') and va in DIRECT and not parent_ok(site, r, tags):
            cut('wrong-parent' if tags else 'missing-parent', reason='requires caller ' + ' or '.join(map(hex, DIRECT[va])))
        elif kind in ('native', 'service', 'data', 'bind', 'invoke'):
            push(following, tags, 'fallthrough')
        elif kind == 'switch':
            for address in r['targets']:
                push(address, tags, 'branch')
        elif kind in ('branch', 'call') and dest is None:
            cut('indirect-' + kind)
        elif kind == 'call':
            push(dest, tags + (following,), 'call')
        elif kind == 'branch':
            if m.upper() in BRANCHED:
                push(following, tags, 'fallthrough')
                push(dest, tags, 'branch')
            elif m.upper() == 'JMP':
                push(dest, tags, 'branch')
            else:
                cut('unknown-branch-form')
        else:
            raise ValueError('unknown emitted kind: ' + kind)

    ranked = sorted(unique.values(), key=lambda x: (x['steps'], int(x['va'], 16), x['cause']))
    for rank, x in enumerate(ranked, 1):
        x['rank'] = rank
    return dict(states=len(nodes), max_states=max_states, max_depth=max_depth, truncated=bool(cuts), cut_edges=dict(cuts), first_stops=ranked)


REVIEW_INPUTS = ('labels.tsv', 'targets.tsv', 'gaps.tsv', 'functions.tsv')


def eligibility(inputs, site):
    roles = defaultdict(set)
    for r in rows(inputs['labels.tsv']):
        roles[word(r['target'])].add(r['role'])
    entries = {int(r['entry_va'], 16) for r in rows(inputs['functions.tsv'])}
    gaps = [(word(r['start']), word(r['end_exclusive'])) for r in rows(inputs['gaps.tsv'])]
    gap_starts = [pair[0] for pair in gaps]
    statuses = {}
    for r in rows(inputs['targets.tsv']):
        a = word(r['target'])
        require(a in roles and a not in statuses, 'missing/duplicate literal target')
        s = site(a)
        i = bisect_right(gap_starts, a) - 1
        if 'type' in roles[a]:
            require(roles[a] == {'type'} and s is None and a not in entries, 'type identity collision')
            expected = 'data'
        elif s is not None and s['owner'] == hex(a) and a in entries:
            expected = 'entry'
        elif s is not None and not s['owner'] and a not in entries:
            expected = 'unowned'
        else:
            require(s is None and a not in entries and i >= 0 and a < gaps[i][1], 'neither entry, unowned start, nor gap: ' + hex(a))
            expected = 'gap'
        require((r['status'], r['owner']) == (expected, s['owner'] if s is not None else ''), 'target status or owner mismatch: ' + hex(a))
        require(bool(r['active']) == (s is not None), 'target claims wrong active row presence: ' + hex(a))
        statuses[a] = expected
    require(roles.keys() == statuses.keys(), 'literal name coverage')
    return statuses


def policies(data):
    ck = {}
    for r in rows(data):
        a = int(r['primary_va'], 16)
        require(r['if_presented'] in ('reached', 'gated', 'unsupported'), 'bad checkpoint disposition')
        if r['id'] == 'crt.entry':
            require((r['image'], a) == ('sho', 0x694faa), 'wrong entry checkpoint')
        if r['image'] == 'sho':
            require(a not in ck, 'duplicate same-image checkpoint')
            ck[a] = r
    return ck


def compare(expected, actual):
    if expected == actual:
        return
    # Explain the first differing root without treating JSON value equality
    # (e.g. True == 1) or a re-serialization as proof of byte identity.
    e, a = json.loads(expected), json.loads(actual)
    for key in sorted(set(e['roots']) | set(a['roots'])):
        require(key in e['roots'] and key in a['roots'] and canon(e['roots'][key]) == canon(a['roots'][key]), 'different frontier at ' + key)
    raise ValueError('different top-level fields, byte encoding or serialization')


def catalog_change(b, cat):
    require(canon({k:v for k,v in b.items() if k!='files'}) == canon({k:v for k,v in cat.items() if k!='files'}), 'post metadata')
    require(cat['files'].keys() == set(b['files']) | {'frontiers.json'}, 'post review catalog key set')
    for n, h in b['files'].items():
        if n != 'query.py':
            require(cat['files'][n] == h, 'changed catalog receipt: ' + n)
    require(cat['files']['query.py'] != b['files']['query.py'], 'post reader unchanged')


def verify(args):
    require((args.post is None) == (args.post_sha is None), 'use --post and --post-sha together')
    require((args.baseline_sha, args.snapshot_sha) == (H48, I45), 'original W48/W45 pins required')
    base, snap = args.root / args.baseline / 'review', args.root / args.snapshot
    b = json.loads(sealed(base / 'catalog.json', H48))
    index45 = json.loads(sealed(snap / 'INDEX.json', I45))
    require(b['linked_index'] == I45 and b['runtime_authority'] is False and b['observed_gameplay'] is False, 'baseline scope')
    require(index45['live_clearance'] is False and index45['observed_gameplay'] is False, 'snapshot scope')
    manifest = json.loads(sealed(snap / 'generated/generated.json', index45['integrity']['generated/generated.json']))
    inputs = {n: sealed(base / n, b['files'][n]) for n in REVIEW_INPUTS}
    for n in ('functions.tsv', 'gaps.tsv'):
        require(digest(inputs[n]) == manifest['files'][n], 'detached W48/W45 receipt: ' + n)
    def gen(n):
        require(index45['integrity']['generated/' + n] == manifest['files'][n], 'W45 double link: ' + n)
        return sealed(snap / 'generated' / n, manifest['files'][n])
    site = index(gen('sites.tsv'), gen('switches.tsv'))
    # Source identity check only. Never import the archived Python or run the original walker.
    sealed(snap / 'source/tools/lift/startup.py', index45['source_snapshot']['tools/lift/startup.py'])
    policy = policies(sealed(snap / 'source/tools/offline/checkpoints.tsv', index45['source_snapshot']['tools/offline/checkpoints.tsv']))
    statuses = eligibility(inputs, site)
    dist = Counter(statuses.values())
    require(dist == {'entry':997, 'gap':96, 'data':97, 'unowned':653}, 'eligible root/status census')
    reports = {hex(a): frontier(site, policy, a) for a, st in statuses.items() if st == 'entry'}
    obj = dict(schema=1, scope='named-static-frontiers', linked_index=I45, runtime_authority=False, observed_gameplay=False, roots=reports)
    raw = canon(obj)
    total_cuts, causes, edge_cuts = 0, Counter(), Counter()
    for r in reports.values():
        total_cuts += len(r['first_stops'])
        causes.update(s['cause'] for s in r['first_stops'])
        edge_cuts.update(r['cut_edges'])
    result = dict(mode='pre', frontier_sha256=digest(raw), frontier_bytes=len(raw), root_statuses=dict(dist),
                  states=sum(r['states'] for r in reports.values()), truncated=sum(r['truncated'] for r in reports.values()),
                  empty=sum(not r['first_stops'] for r in reports.values()), cut_edges=dict(edge_cuts),
                  cuts=total_cuts, causes=dict(causes), maximum_cuts=max(len(r['first_stops']) for r in reports.values()),
                  beyond_eight=sum(len(r['first_stops']) > 8 for r in reports.values()))
    if args.post is not None:
        post = args.root / args.post / 'review'
        cat = json.loads(sealed(post / 'catalog.json', args.post_sha))
        catalog_change(b, cat)
        for n in REVIEW_INPUTS:
            sealed(post / n, cat['files'][n])
        sealed(post / 'query.py', cat['files']['query.py'])
        compare(raw, sealed(post / 'frontiers.json', cat['files']['frontiers.json']))
        result.update(mode='post', post_catalog=args.post_sha)
    if args.emit:
        args.emit.write_bytes(raw)
    return result


def cli():
    ap = argparse.ArgumentParser(description=__doc__)
    for n in ('root', 'baseline', 'snapshot'):
        ap.add_argument('--'+n, type=Path, required=True)
    for n in ('baseline-sha', 'snapshot-sha'):
        ap.add_argument('--'+n, required=True)
    ap.add_argument('--post', type=Path)
    ap.add_argument('--post-sha')
    ap.add_argument('--emit', type=Path)
    print(json.dumps(verify(ap.parse_args()), sort_keys=True))


if __name__ == '__main__':
    cli()
