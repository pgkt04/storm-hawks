"""W34 switch veto only: pinned W32 ledger, entire edge envelope, exact subset delta.

Structural reachability, never instruction evaluation. An absence of findings is
not a grant. The literal IR/width proof, source and linked proofs remain separate.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct
import sys
from typing import NamedTuple

BASE, LOW, HIGH = 0x400000, 0x401000, 0x8a37f7
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'
SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
W32 = Path('runs/sho-matrix-data-913311e')
W22 = Path('runs/sho-script-owners-913311e')
W2 = Path('runs/sho-wave2-913311e/output/CoverageMap/data')
HEADER = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
OLD_STOPS = {0x62216d, 0x65a235, 0x62310a, 0x5a744b, 0x621368, 0x6a3f21, 0x6a3f34, 0x68aa7c,
             0x604d7e, 0x50aac3, 0x895424, 0x5df29f, 0x897a23, 0x623f00, 0x420518, 0x42f327,
             0x694da1, 0x605e10, 0x694bff, 0x694c05, 0x694c13, 0x8a30ed, 0x4012e2}
SCRIPT_INPUTS = {
    'PropertyRoots/anchors': 'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
    'PropertyRoots/refusals': 'd02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    'ProtocolRoots/anchors': 'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
    'ProtocolRoots/refusals': '261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(data):
    return sha256(data).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    need(digest(raw) == expected, f'digest: {path}')
    return raw


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def hx(x):
    return int(x, 16) if x else 0


def words(raw, addr, count=1):
    return struct.unpack_from(f'<{count}I', raw, addr - BASE)


def word(raw, addr):
    return words(raw, addr)[0]


class Switch(NamedTuple):
    pc: int
    owner: int
    cmp: int
    ja: int
    default: int
    reg: int
    table: int
    targets: tuple

    def line(self):
        return ('\t'.join(map(hex, self[:-1])) + '\t' + ','.join(map(hex, self.targets)) + '\n').encode()

    def guard(self):
        return range(self.cmp, self.pc + 7)


class Layout:
    def __init__(self, owners, program):
        self.entries, self.thunks = set(), set()
        ranges = []
        for r in rows(owners):
            entry = hx(r['entry_va'])
            self.entries.add(entry)
            if r['thunk'] == '1':
                self.thunks.add(entry)
            for span in r['inclusive_ranges'].split(';'):
                lo, hi = map(hx, span.split('-'))
                ranges.append((lo, hi + 1, entry))
        self.ranges = sorted(ranges)
        self.starts = [lo for lo, _, _ in self.ranges]
        self.blocks, self.calls, self.frames = [], {}, {}
        for line in program.splitlines():
            if not line.startswith(b'{0x'):
                continue
            first, second, third, *rest = line[1:-2].split(b',')
            a, b, c = hx(first), hx(second), hx(third)
            if rest and rest[0].startswith(b'&'):
                self.blocks.append((a, b, c))
            else:
                self.calls[a] = b, c
                if rest:
                    action, size, ret, pair = rest
                    self.frames[a] = action, int(size), hx(ret), hx(pair)
        need((len(self.entries), len(self.blocks), len(self.calls), len(self.frames)) ==
             (34243, 45790, 61385, 16), 'dispatch/call geometry')

    def owner(self, p):
        i = bisect_right(self.starts, p) - 1
        return self.ranges[i][2] if i >= 0 and p < self.ranges[i][1] else 0


class Graph:
    """One fallthrough per side; explicit transfers separate from the switch overlay."""
    def __init__(self, limit):
        self.step = bytearray(limit)
        self.back = bytearray(limit)
        self.out = defaultdict(list)
        self.inc = defaultdict(list)
        self.calls = {}
        self.returns = set()
        self.stops = {}
        self.references = defaultdict(list)
        self.orphan_stops = defaultdict(list)
        self.orphan_neighbors = {}
        self.literal = defaultdict(list)
        self.overlay = {}

    def project(self, switches):
        # Edges at earlier switches were appended after all ordinary arcs.
        # Remove them in reverse insertion order before switching profiles.
        for p in reversed(self.overlay):
            for q in self.out.pop(p):
                need(self.inc[q].pop() == p, 'projection arc order')
        for p, x in switches.items():
            need(p in self.stops and not self.step[p] and not self.out.get(p), 'source is not stopped')
            for q in sorted(set(x.targets)):
                self.edge(p, q)
        self.overlay = switches

    def successors(self, p):
        if self.step[p]:
            yield p + self.step[p]
        yield from self.out.get(p, ())

    def fall(self, a, b):
        self.step[a] = self.back[b] = b - a

    def edge(self, a, b):
        self.out[a].append(b)
        self.inc[b].append(a)

    def walk(self, seeds, *, reverse=False, local=False):
        # For local reachability omit only the callee edge. Its own possible
        # resume remains, never the resume of an unrelated caller.
        links, stride = (self.inc, self.back) if reverse else (self.out, self.step)
        seen = set(seeds)
        todo = list(seen)
        while todo:
            a = todo.pop()
            n = stride[a]
            if n:
                b = a - n if reverse else a + n
                if b not in seen:
                    seen.add(b)
                    todo.append(b)
            for b in links.get(a, ()):
                if local and (b if reverse else a) in self.calls:
                    continue
                if b not in seen:
                    seen.add(b)
                    todo.append(b)
        return seen

    def parents(self, pc, returning):
        """Matched outward continuation closure, including nested outer layers.

        Call-target edges are omitted in the local inverse graph. A new outer
        level requires a return from the preceding level's exact stated resume.
        The caller graph may cycle; each participating call is processed once.
        """
        found = {}
        todo = [pc]
        seen = {pc}
        while todo:
            a = todo.pop()
            for p in self.inc.get(a, ()):
                if p in self.calls:
                    _, resume = self.calls[p]
                    found[p] = resume
                    if resume not in returning:
                        continue
                if p not in seen:
                    seen.add(p)
                    todo.append(p)
            if self.back[a]:
                p = a - self.back[a]
                if p not in seen:
                    seen.add(p)
                    todo.append(p)
        return found


def shape(raw, cmp_row, ja_row, pc, owner):
    cmp, n, w, m, k, _ = cmp_row
    ja, j, v, op, kind, default = ja_row
    if not (n == 3 and m == b'CMP' and op == b'JA' and j in (2, 6) and cmp + 3 == ja and ja + j == pc):
        return None
    b = raw[cmp-BASE:pc+7-BASE]
    r = b[1] - 0xf8
    if not (b[0] == 0x83 and 0 <= r <= 7 and r != 4 and 0 < b[2] <= 127 and
            b[-7:-4] == bytes((0xff, 0x24, 0x85 + 8*r)) and b.startswith(b'\x77' if j == 2 else b'\x0f\x87', 3)):
        return None
    dest = pc + int.from_bytes(b[4:-7] if j == 2 else b[5:-7], 'little', signed=True)
    if owner:
        need((w, v, k, kind, default) == (owner, owner, b'native', b'branch', dest), 'guard ledger')
    ptr = int.from_bytes(b[-4:], 'little')
    need(LOW <= ptr and ptr % 4 == 0 and ptr + 4*(b[2]+1) <= HIGH, 'table extent')
    return Switch(pc, owner, cmp, ja, dest, r*4, ptr, words(raw, ptr, b[2]+1))


def census(raw, data, layout, roles, policy, services):
    graph = Graph(HIGH+1)
    starts = bytearray(HIGH+1)
    blocks = iter(layout.blocks)
    cursor, end, block_owner = next(blocks)
    old = prev = (0, 0, 0, b'', b'', 0)
    resumes, found, stops, seen_policy = set(), {}, set(), set()
    pending = 0
    counts = Counter()
    stream = io.BytesIO(data)
    need(stream.readline() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'ledger schema')
    for line in stream:
        addr, sz, _, home, m, k, dest, why = line[:-1].split(b'\t')
        p, n, w, t = hx(addr), int(sz), hx(home), hx(dest)
        z = p + n
        if p != cursor or w != block_owner or z > end:
            raise ValueError('bad dispatch tile ' + hex(p))
        starts[p] = n
        if z == end:
            cursor, end, block_owner = next(blocks, (0, 0, 0))
        else:
            cursor = z
        counts[k] += 1
        if t:
            graph.references[t].append(p)
            if layout.owner(t) != w:
                roles['foreign-reference'].add(t)
            if not w:
                if k == b'stop' and why == b'out-of-body-branch' and m.startswith(b'J'):
                    need(not layout.owner(p) and not graph.step[p] and p not in graph.calls, 'orphan dispatch')
                    graph.orphan_stops[t].append(line.decode().rstrip('\n'))
                    roles['orphan-denied'].add(t)
                else:
                    roles['orphan'].add(t)
        if z == cursor and block_owner and block_owner != w:
            # Adjacent owner cuts are not transfers. Keep the next label
            # anyway as an independent negative-only ingress seed.
            roles['exterior-next'].add(z)
            if not w:
                graph.orphan_neighbors[z] = (p, line.decode().removesuffix('\n'))
        if m in (b'PUSHFD', b'POPFD'):
            roles['flag-window'].add(p)
        if m == b'CALL':
            resumes.add(z)
            if not w:
                roles['orphan'].add(z)
        if w and k not in (b'stop', b'ret'):
            if z == cursor and block_owner == w and m != b'JMP':
                graph.fall(p, z)
            if k in (b'call', b'initializer', b'branch'):
                need(t, 'missing destination')
                graph.edge(p, t)
        if k in (b'call', b'initializer'):
            need(layout.calls.get(p) == (t, z), 'unmatched direct call')
            graph.calls[p] = t, z
        if w and k == b'ret':
            graph.returns.add(p)
        if k in (b'bind', b'invoke', b'data', b'initializer', b'service'):
            roles[k.decode()].add(p)
        if k == b'stop':
            graph.stops[p] = why.decode()
            if p in OLD_STOPS:
                stops.add(p)
            if p in policy:
                need(why == b'offline:' + policy[p].encode(), 'checkpoint drift')
                seen_policy.add(p)
                if t:
                    roles['denied'].add(t)
            if n == 7 and m == b'JMP' and not t and why == b'indirect-or-local-branch':
                x = shape(raw, old, prev, p, w)
                if x:
                    found[p] = x
        consecutive = prev[0] + prev[1] == p and prev[2] == w
        if t == 0x694c8c:
            need(pending and consecutive and k == b'call', 'registration literal')
            roles['registration'].update((pending, p))
            roles['exit'].add(word(raw, pending+1))
        if m == b'PUSH':
            pending = p if n == 5 and raw[p-BASE] == 0x68 else 0
        elif not consecutive or m not in (b'MOV', b'MOVSS'):
            pending = 0
        old, prev = prev, (p, n, w, m, k, t)
    need(not cursor and sum(counts.values()) == 1422697 and graph.calls == layout.calls, 'baseline coverage')
    need(roles['service'] == services.keys() and len(services) == 1961 and counts[b'stop'] == 59304, 'service or stop coverage')
    need(seen_policy == policy.keys() and len(roles['denied']) == 26 and stops == OLD_STOPS, 'denied frontier')
    need(len(roles['exit']) == 1080 and len(roles['registration']) == 2168, 'exit coverage')
    for z, (p, _) in graph.orphan_neighbors.items():
        need(not layout.owner(p) and layout.owner(z) and not graph.back[z] and not graph.step[p]
             and not graph.out.get(p) and p not in graph.calls, 'exterior adjacency is an edge')
    return graph, starts, resumes, found


def exception_roles(root, raw, layout, roles):
    # All addresses are literal image metadata. Do not infer code in a gap.
    pe = word(raw, BASE+0x3c)
    opt = pe+24
    need(word(raw, BASE+opt+28) == BASE, 'base')
    table = opt + struct.unpack_from('<H', raw, pe+20)[0]
    sections = {}
    for i in range(struct.unpack_from('<H', raw, pe+6)[0]):
        name, size, va, n, at = struct.unpack_from('<8sIIII', raw, table+40*i)
        sections[name.rstrip(b'\0')] = va, min(size, n), at
    for name in (b'.text', b'.rdata'):
        va, n, at = sections[name]
        need(at == va, 'address convention')
    config = BASE + word(raw, BASE+opt+96+80)
    seh, count = words(raw, config+64, 2)
    handlers = roles['handler']
    handlers.update(BASE + x for x in words(raw, seh, count))
    funclets = pinned(root/W2/'funclets.tsv', '9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6')
    handlers.update(hx(r['va']) for r in rows(funclets))
    stubs = pinned(root/W2/'eh_stubs.tsv', '1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8')
    for row in rows(stubs):
        roles['handler-stub'].add(hx(row['stub']))
        roles['handler-parent'].update(map(hx, re.findall(r'0x[\da-f]+', row['parent_entries'])))
    # Only the exact installer literal patterns already used by the sealed
    # exposure checks; no executable decoding and no inferred successors.
    fs = re.compile(rb'\x68(....)\x64\xa1\0\0\0\0', re.S)
    scopes = set()
    for match in fs.finditer(raw, LOW-BASE, HIGH-BASE):
        p = match.start() + BASE
        dest = int.from_bytes(match[1], 'little')
        if LOW <= dest < HIGH:
            handlers.add(dest)
            roles['installer'].add(p)
        if raw[p-BASE-7:p-BASE-4] == b'\x6a\xfe\x68':
            scopes.add(word(raw, p-4))
    for pc, (action, _, ret, pair) in layout.frames.items():
        roles['frame'].update((pc, ret, pair, layout.calls[pc][0]))
        if action == b'FrameAction::open':
            scopes.add(word(raw, pc-4))
    scope_targets = set()
    for addr in scopes:
        i = 0
        while True:
            level, filt, body = words(raw, addr+16+12*i, 3)
            if not ((level == 0xfffffffe or level < i) and LOW <= body < HIGH and (not filt or LOW <= filt < HIGH)):
                break
            scope_targets.add(body)
            if filt:
                scope_targets.add(filt)
            i += 1
        need(i, 'invalid scope table')
    handlers.update(scope_targets)
    need((count, len(scopes), len(scope_targets), len(handlers)) == (6870, 9, 16, 23116),
         f'exception coverage {count}/{len(scopes)}/{len(scope_targets)}/{len(handlers)}')


def load_roles(root, raw, layout, idx, inputs, services):
    roles = defaultdict(set)
    def check(name):
        rel = 'checks/' + name
        return json.loads(pinned(root/W32/rel, idx['integrity'][rel]))
    def source(rel):
        return pinned(root/rel, inputs['compiler'][rel.as_posix()])
    roles['activation'].update((0x694faa, 0x695734, 0x4012b0, 0x694ec8, 0x6958aa))
    roles['review'].update(hx(r['entry']) for r in check('startup.json')['native_review'] if r['review_only'])
    roles['service-refusal'].update(map(hx, check('service-bindings.json')['not_services']))
    roles['thunk'].update(layout.thunks)
    roles['entry'].update(layout.entries)
    roles['partition'].update(p for p, _, w in layout.blocks if w)
    roles['refusal'].update(OLD_STOPS | {0x6a3f3f, 0x5a73e3, 0x5a743e})
    roles['registration-helper'].update((0x694c8c, 0x694bed))
    need(words(raw, 0x8a68d4, 3) == (0, 0x694ec8, 0x6958aa), 'C slots')
    table = words(raw, 0x8a4a48, 1954)
    ctors = pinned(root/W32/'checks/constructors.tsv', '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16')
    need([(i, 0x8a4a48+4*i, t) for i, t in enumerate(table) if t] ==
         [(int(r['slot_index']), hx(r['slot_va']), hx(r['root'])) for r in rows(ctors)], 'constructor binding')
    roles['ctor'].update(set(table) - {0})
    policy = {}
    for r in rows(pinned(root/'tools/offline/checkpoints.tsv', inputs['policy'])):
        if r['image'] != 'sho':
            continue
        if r['if_presented'] in ('gated', 'unsupported'):
            policy[hx(r['primary_va'])] = r['id']
            roles['evidence'].update(hx(v) for v in r['additional_evidence_vas'].split() if v != '-')
        else:
            roles['milestone'].add(hx(r['primary_va']))
            roles['milestone'].update(hx(v) for v in r['additional_evidence_vas'].split() if v != '-')
    roles['policy'].update(policy)
    need(len(policy) == 39 and len(roles['evidence']) == 120 and len(roles['ctor']) == 1301, 'protected roots')
    for r in rows(pinned(root/W2/'seeds.tsv', '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17')):
        roles['callback' if 'callback' in r['sources'] else 'lifetime'].add(hx(r['va']))
        if r['redirect']:
            roles['callback'].add(hx(r['redirect']))
    roles['method'].update(hx(r['entry']) for r in rows(source(Path('runs/sho-methods-913311e/approved/proposed.tsv'))))
    prior = json.loads(source(W22/'checks/preflight.json'))
    roles['script'].update(map(hx, prior['records']))
    for record in prior['summary']['clear_destination_closures'].values():
        roles['script'].update(map(hx, record['owners']))
    need(len(roles['script']) == 42, 'script closure')
    for name, pin in SCRIPT_INPUTS.items():
        for r in rows(pinned(root/W22/'output'/(name+'.tsv'), pin)):
            roles['script-witness'].update(q for q in map(hx, (r['entry'], r['witness'], r['owner'])) if LOW <= q < HIGH)
    for path, pin in (('PropertyRoots/maps.tsv', '26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba'),
                      ('ProtocolRoots/tables.tsv', '03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943')):
        for r in rows(pinned(root/W22/'output'/path, pin)):
            for q in map(hx, re.findall(r'0x[0-9a-f]+', ' '.join(r.values()))):
                if LOW <= q < HIGH:
                    roles['script-witness'].add(q)
    for r in rows(source(Path('runs/sho-window-contracts-913311e/output/CharFlow/grants.tsv'))):
        roles['sealed-window'].update(hx(r[k]) for k in ('pc', 'owner', 'load'))
    exception_roles(root, raw, layout, roles)
    # Treat every reviewed service owner as private, not just PCs at the CALL.
    # This includes argument producers, joins, cleanup and consumer suffixes.
    for run in ('allocation-sites', 'release-sites', 'numeric-abi', 'aligned-storage', 'mutex-issuance', 'matrix-data'):
        for r in rows(source(Path(f'runs/sho-{run}-913311e/approved.tsv'))):
            pc = hx(r['pc'])
            need(services[pc] == r['service'] and layout.owner(pc) == hx(r['owner']), 'prior binding')
            for field in ('pc', 'owner', 'resume', 'push', 'cleanup', 'save', 'registration', 'exit', 'close', 'target'):
                if r.get(field):
                    roles['sealed-window'].add(hx(r[field]))
            if run == 'release-sites':
                roles['cleanup'].update(range(pc-8, pc+23))
    # Use the sealed baseline source, not the mutable working tree or a list of
    # chosen anchors. Runtime address literals only add vetoes.
    for rel, pin in idx['source_snapshot'].items():
        if rel.startswith(('tools/lift/whole/', 'tools/lift/integer/')) and rel.endswith(('.cpp', '.hpp', '.py')):
            src = pinned(root/W32/'source'/rel, pin)
            if not rel.endswith('.py'):
                src = re.sub(rb'//[^\n]*|/\*.*?\*/', b' ', src, flags=re.S)
            for token in re.findall(rb'\b0[xX]([a-fA-F0-9]{1,8})[uUlL]*\b', src):
                p = hx(token)
                if LOW <= p < HIGH and layout.owner(p):
                    roles['producer' if rel.endswith('.py') else 'guard'].add(p)
    need({0x623e4f, 0x7b2495, 0x694da1, 0x68b59c} <= roles['guard'], 'guard anchors')
    return roles, policy


def literal_roles(raw, layout, starts, overlay, roles, graph):
    # Check all overlapping little-endian image words, including unaligned
    # observations and text-origin interior aliases. Exempt only the actual
    # cell -> destination relation of a fully bounded same-owner table.
    expected = {(x.table+4*i, q) for x in overlay.values() for i,q in enumerate(x.targets)}
    for m in re.finditer(rb'(?=(..[\x40-\x8a]\x00))', raw, re.S):
        q = int.from_bytes(m[1], 'little')
        if not LOW <= q < HIGH:
            continue
        at = BASE + m.start()
        graph.literal[q].append(at)
        if q in layout.entries:
            roles['address'].add(q)
        elif starts[q] and (at, q) not in expected:
            roles['interior-address'].add(q)


def local_checks(candidates, layout, starts, gaps, direct, resumes):
    veto = defaultdict(set)
    all_guards = {q for x in candidates.values() for q in x.guard()}
    overlay = {}
    for pc, x in candidates.items():
        if not x.owner or x.owner in layout.thunks:
            veto[pc].add('not-ordinary')
            continue
        if not all(starts[q] and layout.owner(q) == x.owner for q in (*x.targets, x.default)):
            veto[pc].add('foreign-or-nonsite')
            continue
        gi = bisect_right(gaps, (x.table, HIGH+1)) - 1
        if gi < 0 or gaps[gi][1] < x.table+4*len(x.targets):
            veto[pc].add('not-gap')
            continue
        overlay[pc] = x
        for name, points in (('direct', direct), ('resume', resumes), ('entry', layout.entries)):
            if not points.isdisjoint(x.guard()):
                veto[pc].add('guard-'+name)
        if not all_guards.isdisjoint((*x.targets, x.default)):
            veto[pc].add('guard-target')
        if x.owner in x.targets or x.default == x.owner:
            veto[pc].add('owner-reentry')
    destinations = {q for x in overlay.values() for q in x.targets}
    for x in overlay.values():
        if not destinations.isdisjoint(x.guard()):
            veto[x.pc].add('guard-overlay')
    return veto, overlay


def case_cut(graph, x, owner, starts, guards, resumes):
    """All paths must end at an existing explicit stop, not merely have a path to one."""
    bad, region, ends = set(), set(), set()
    todo = list(set((*x.targets, x.default)))
    while todo:
        a = todo.pop()
        if a in region:
            continue
        if owner(a) != x.owner or not starts[a]:
            bad.add('case-escape')
            continue
        if a in guards:
            bad.add('case-guard')
            continue
        region.add(a)
        if a <= x.pc:
            bad.add('case-preguard')
        if a in graph.calls or a in graph.returns:
            bad.add('case-frame')
        successors = tuple(graph.successors(a))
        if not successors:
            if a not in graph.stops:
                bad.add('case-not-denied')
            else:
                ends.add(a)
        todo.extend(successors)
    # Eliminate only nodes whose *every* successor is proved terminating.
    # A cycle with a possible exit is still a cycle, and remains unproved.
    pending = {p: len(tuple(graph.successors(p))) for p in region}
    queue = list(ends)
    while queue:
        a = queue.pop()
        del pending[a]
        pred = list(graph.inc.get(a, ()))
        if graph.back[a]:
            pred.append(a-graph.back[a])
        for p in pred:
            if p in pending:
                pending[p] -= 1
                if not pending[p]:
                    queue.append(p)
    if pending and not bad:
        bad.add('case-cycle')
    if ends != {x.default} or graph.stops.get(x.default) != 'indirect-or-local-branch':
        bad.add('not-default-denial')
    allowed_words = {(x.table+4*i, q) for i,q in enumerate(x.targets)} | {(x.pc+3, x.table)}
    watch = set(x.guard())
    watch.update(range(x.table, x.table+4*len(x.targets)))
    for p in region:
        watch.update(range(p, p+starts[p]))
        if graph.back[p] and p-graph.back[p] not in region:
            bad.add('foreign-fallthrough')
    if graph.back[x.ja] != x.ja-x.cmp or graph.back[x.pc] != x.pc-x.ja:
        bad.add('guard-fallthrough')
    if not graph.back[x.cmp] or owner(x.cmp-graph.back[x.cmp]) != x.owner:
        bad.add('guard-entry')
    for q in watch:
        if q in resumes:
            bad.add('alternate-resume')
        if any((at, q) not in allowed_words for at in graph.literal.get(q, ())):
            bad.add('alternate-word')
        for p in (*graph.references.get(q, ()), *graph.inc.get(q, ())):
            if q in region and (p in region or (p == x.ja and q == x.default) or (p == x.pc and q in x.targets)):
                continue
            bad.add('alternate-transfer')
    return region, ends, bad


def expose(graph, links, roles, owners, veto, layout, starts, resumes, guards):
    # Compare roots reaching a guard to sinks on any newly exposed case arm.
    # Pre-existing JA keeps its original default; no JMP fallthrough.
    # Guard/CMP ownership, handler parents and earlier service collars are
    # checked even if unreachable. Unresolved address words and orphan targets
    # are ingress evidence, not effects to which a branch grants authority.
    graph.project(links)
    roots = set(roles)
    # A denied orphan is not a dispatchable entry. Exact arrival from any
    # such target is still a veto, as is contact anywhere inside a case cut.
    exact_only = {'orphan-denied', 'interior-address', 'service-refusal', 'foreign-reference',
                  'entry', 'partition', 'exterior-next'}
    sinks = roots - {'address'}
    owned_roles = defaultdict(set)
    for name in roots - exact_only:
        for owner in owners[name]:
            owned_roles[owner].add(name)
    returning = graph.walk(graph.returns, reverse=True, local=True)
    facts = {}
    for pc, x in links.items():
        witness = {}
        def hits(kind, reached, groups):
            for name in groups:
                overlap = reached.intersection(roles[name])
                if overlap:
                    witness[kind+':'+name] = hex(min(overlap))
        for name in owned_roles[x.owner]:
            witness['owner:'+name] = hex(x.owner)
        for caller in graph.inc.get(x.owner, ()):
            w = layout.owner(caller)
            if w != x.owner:
                for name in owned_roles.get(w, ()):
                    witness['caller:'+name] = hex(caller)
        region, ends, rejected = case_cut(graph, x, layout.owner, starts, guards, resumes)
        if rejected:
            veto[pc].update(rejected)
        before = graph.walk(region | {pc, x.ja, x.cmp}, reverse=True)
        hits('from', before, roots)
        after = graph.walk((*x.targets, x.default))
        hits('to', after, sinks)
        denied_orphans = {hex(t): rows for t,rows in graph.orphan_stops.items() if layout.owner(t) == x.owner}
        parents = {}
        if any(q in returning for q in x.targets):
            parents = graph.parents(pc, returning)
            if parents:
                hits('matched', graph.walk(parents.values()), sinks)
        if witness:
            veto[pc].update(witness)
        facts[hex(pc)] = dict(witness=witness, before=len(before), after=len(after),
                              region=sorted(map(hex,region)), terminals={hex(q):graph.stops[q] for q in sorted(ends)},
                              denied_orphans=denied_orphans, orphan_reaches_cut=sorted(map(hex, before.intersection(graph.orphan_stops))),
                              caller_resumes={hex(a):hex(b) for a,b in sorted(parents.items())})
    return facts


def perimeter(graph, x, layout, incoming, roles):
    """Distinguish an orphan boundary from a stopped target or live transfer.

    Preserve the exact original evidence for the owner and every direct caller.
    Neither an unattached adjacent label nor a stopped target receives an arc.
    Both must be absent from the complete reverse closure of the guarded cut.
    """
    owners = {x.owner}
    callers = {}
    for p in graph.inc.get(x.owner, ()):
        w = layout.owner(p)
        if w != x.owner:
            owners.add(w)
            callers[hex(p)] = dict(owner=hex(w), target=hex(x.owner),
                                   resume=hex(graph.calls[p][1]) if p in graph.calls else None)
    contacts = {}
    for q in graph.orphan_stops.keys() | graph.orphan_neighbors.keys() | roles.get('orphan', set()):
        w = layout.owner(q)
        if w not in owners:
            continue
        need(q not in incoming, 'orphan contact reaches protected region '+hex(q))
        need(q not in roles.get('orphan', set()), 'unresolved orphan transfer '+hex(q))
        note = dict(owner=hex(w), stopped_rows=graph.orphan_stops.get(q, []), reaches_cut=False)
        if q in graph.orphan_neighbors:
            p, row = graph.orphan_neighbors[q]
            need(q in roles['exterior-next'] and not graph.step[p] and not graph.out.get(p)
                 and not graph.back[q] and p not in graph.calls, 'boundary lost disjointness')
            note.update(adjacent_orphan_row=row, adjacent_successors=list(graph.successors(p)))
        contacts[hex(q)] = note
    return dict(callers=callers, contacts=contacts)


def replay(graph, selected, layout, starts, guards, roles, resumes):
    """Independently reclose the narrow cut before and after the exact subset."""
    if not selected:
        return {}
    origins = set().union(*roles.values())
    report = {}
    baseline = {}
    for name, projection in (('baseline', {}), ('selected', selected)):
        graph.project(projection)
        for pc, x in selected.items():
            region, ends, bad = case_cut(graph, x, layout.owner, starts, guards, resumes)
            need(not bad, f'{name}: case isolation at {pc:#x}')
            watch = region | {x.cmp, x.ja, pc}
            incoming = graph.walk(watch, reverse=True)
            need(incoming.isdisjoint(origins), f'{name}: protected arrival at {pc:#x}')
            local_roots = {q for q in origins if layout.owner(q) == x.owner and starts[q]}
            local = set(local_roots)
            todo = list(local)
            while todo:
                a = todo.pop()
                for b in graph.successors(a):
                    if layout.owner(b) == x.owner and b not in local:
                        local.add(b)
                        todo.append(b)
            need(local.isdisjoint(watch), f'{name}: local route at {pc:#x}')
            record = dict(owner=hex(x.owner), origin_labels=sorted(map(hex,local_roots)),
                          owner_reached=sorted(map(hex,local)), reverse_labels=sorted(map(hex,incoming)),
                          cut={hex(p):list(map(hex, graph.successors(p))) for p in sorted(region)},
                          denials={hex(q): graph.stops[q] for q in ends},
                          ingress=perimeter(graph, x, layout, incoming, roles))
            if name == 'baseline':
                baseline[pc] = record
            else:
                need(baseline[pc] == record, 'selected projection changed protected closure')
                report[hex(pc)] = record
    return report


def manifest(raw, overlay, veto, empty_control=False):
    lines = raw.splitlines(keepends=True)
    need(lines and lines[0] == HEADER, 'approval header')
    need((len(lines) == 1) == empty_control, 'empty approval requires --empty-control only')
    selected = {}
    prev = 0
    for line in lines[1:]:
        pc = hx(line.partition(b'\t')[0])
        need(pc > prev and pc in overlay and overlay[pc].line() == line, 'approval tuple/order '+hex(pc))
        need(not veto.get(pc), f'veto {pc:#x}: '+','.join(sorted(veto.get(pc, ()))))
        selected[pc] = overlay[pc]
        prev = pc
    return selected


def expected_sites(sites, selected):
    # Preserve every unrelated byte. All substitutions are stop -> switch,
    # including an empty target and an empty reason; no other row may differ.
    result = sha256()
    at = 0
    for pc in selected:
        pos = sites.index(b'\n'+hex(pc).encode()+b'\t', at)+1
        end = sites.index(b'\n', pos)
        suffix = b'\tstop\t\tindirect-or-local-branch'
        need(sites.endswith(suffix, pos, end), 'source kind')
        result.update(memoryview(sites)[at:end-len(suffix)])
        result.update(b'\tswitch\t\t')
        at = end
    result.update(memoryview(sites)[at:])
    return result.hexdigest()


def postflight(post, baseline, approved, selected, expected, functions):
    catalog_raw = (post/'generated.json').read_bytes()
    def unique(pairs):
        mapping = dict(pairs)
        need(len(mapping) == len(pairs), 'duplicate post catalog key')
        return mapping
    cat = json.loads(catalog_raw, object_pairs_hook=unique)
    files = cat['files']
    original = baseline['files']
    for name in ('client', 'listing', 'functions', 'policy'):
        need(cat['inputs'][name] == baseline['inputs'][name], 'post input '+name)
    for name in ('program.cpp', 'services.tsv', 'gaps.tsv', 'unlisted.bin', 'link_symbols.txt',
                 *(p for p in original if p.startswith('operations/'))):
        need(files[name] == original[name], 'post protected artifact '+name)
        pinned(post/name, files[name])
    need(files['sites.tsv'] == expected, 'post site catalog')
    pinned(post/'sites.tsv', expected)
    if selected or 'switches.tsv' in files:
        need(pinned(post/'switches.tsv', files['switches.tsv']) == approved, 'post exact switches')
        need(cat['inputs']['compiler']['runs/sho-switch-data-913311e/approved.tsv'] == digest(approved), 'approval not bound')
    else:
        need(not (post/'switches.tsv').exists(), 'unbound switch sidecar')
    deltas = Counter(x.owner for x in selected.values())
    before, after = io.BytesIO(functions), io.BytesIO(pinned(post/'functions.tsv',files['functions.tsv']))
    need(before.readline() == after.readline(), 'post owner header')
    for line in before:
        w = hx(line.partition(b'\t')[0])
        if w in deltas:
            old, count = line.rsplit(b'\t', 1)
            line = old+b'\t'+str(int(count)-deltas.pop(w)).encode()+b'\n'
        need(after.readline() == line, 'post owner '+hex(w))
    need(not deltas and not after.readline(), 'post owner rows')
    return digest(catalog_raw)


def run(a):
    need((a.baseline_sha, a.baseline_catalog_sha) == (SITES, CATALOG), 'only sealed W32 baseline')
    idx = json.loads(pinned(a.root/W32/'INDEX.json', INDEX))
    catalog = json.loads(pinned(a.baseline/'generated.json', CATALOG))
    need(idx['input_sha256'] == IMAGE and catalog['files']['sites.tsv'] == SITES, 'W32 identity')
    raw = pinned(a.root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    def base(name):
        return pinned(a.baseline/name, catalog['files'][name])
    functions = base('functions.tsv')
    owners = pinned(a.root/W22/'export/functions.tsv', catalog['inputs']['functions'])
    layout = Layout(owners, base('program.cpp'))
    services = {hx(r['va']): r['service'] for r in rows(base('services.tsv'))}
    roles, policy = load_roles(a.root, raw, layout, idx, catalog['inputs'], services)
    sites = base('sites.tsv')
    graph, starts, resumes, candidates = census(raw, sites, layout, roles, policy, services)
    gaps = [(hx(r['start']), hx(r['end_exclusive'])) for r in rows(base('gaps.tsv'))]
    veto, overlay = local_checks(candidates, layout, starts, gaps, set(graph.references), resumes)
    literal_roles(raw, layout, starts, overlay, roles, graph)
    need(len(roles['address']) == 21892, 'address-root coverage')
    need(len(candidates) == 90 and len(overlay) == 84, f'candidate coverage {len(candidates)}/{len(overlay)}')
    owners_by_role = {k: {layout.owner(q) for q in pts} - {0} for k,pts in roles.items()}
    guards = {q for x in candidates.values() for q in x.guard()}
    facts = expose(graph, overlay, roles, owners_by_role, veto, layout, starts, resumes, guards)
    product = ('pc\treasons\n'+''.join(hex(pc)+'\t'+','.join(sorted(veto[pc]))+'\n' for pc in sorted(veto))).encode()
    approved = pinned(a.approved, a.approved_sha)
    selected = manifest(approved, overlay, veto, a.empty_control)
    projection = replay(graph, selected, layout, starts, guards, roles, resumes)
    need(selected or not a.post or a.post.resolve() == a.baseline.resolve(), 'header-only is not a publication')
    expected = expected_sites(sites, selected)
    after = postflight(a.post, catalog, approved, selected, expected, functions) if a.post else None
    summary = dict(authority='none; veto only', baseline=SITES, index=INDEX, approved=a.approved_sha,
                   selected=len(selected), projected_sites=expected, post_catalog=after, replay_sha=digest(
                       json.dumps(projection,sort_keys=True).encode()),
                   roles={k:len(v) for k,v in roles.items()}, candidates=len(candidates),
                   structural=len(overlay), overlay_sha=digest(HEADER+b''.join(x.line() for x in overlay.values())),
                   vetoed=len(veto), veto_sha=digest(product),
                   not_vetoed=[hex(pc) for pc in overlay if pc not in veto])
    if a.out:
        a.out.mkdir(exist_ok=True, parents=True)
        (a.out/'veto.tsv').write_bytes(product)
        (a.out/'witness.json').write_bytes((json.dumps(dict(summary=summary, facts=facts, replay=projection), sort_keys=True,indent=2)+'\n').encode())
    print(json.dumps(summary, sort_keys=True))


def main():
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    for key in ('root', 'baseline', 'approved', 'post', 'out'):
        parser.add_argument('--'+key, type=Path, required=key not in {'post','out'})
    for key in ('baseline-sha','baseline-catalog-sha','approved-sha'):
        parser.add_argument('--'+key, required=True)
    parser.add_argument('--empty-control', action='store_true', help='header-only baseline negative control, never publication')
    run(parser.parse_args())


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, OSError, struct.error) as error:
        sys.exit('REFUSED: '+str(error))
