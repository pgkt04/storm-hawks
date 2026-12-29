"""W37 negative screen. Read only sealed bytes and a static control graph; no execution grant."""
import argparse
import csv
import hashlib
import io
import json
import re
import struct
import sys
from collections import defaultdict
from pathlib import Path

W34 = 'runs/sho-switch-data-913311e'
W35 = 'runs/sho-matrix-product-913311e'
W36 = 'runs/sho-sync-roots-913311e'
W22 = 'runs/sho-script-owners-913311e'
INDEX = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
SEALS = {W34: INDEX, W35: 'a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4',
         W36: '56a1fa3836a4275a179de95297c1cb134abccd3dd10f1337778c2e5e0c9c9c70'}
CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
SITES = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
PRODUCT = '11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51'
SYNC = 'b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca'
PROFILES = {SITES: (W34, CATALOG), PRODUCT: (W35, '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95'),
            SYNC: (W36, '6c9d356ea94d056bbcd25f284c296b4ab91b3187f8d93c7441cd86be40993fec')}
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BASE, LO, END = 0x400000, 0x401000, 0x8a37f7
OWNER, PC, USE, HALT = 0x626a30, 0x626a39, 0x626a3f, 0x626a40
HEAD = b'pc\towner\tresume\tslot\tservice\n'
ONE = HEAD + b'0x626a39\t0x626a30\t0x626a3f\t0x8a4078\tcurrent_thread\n'
PARENTS = {0x626b33: (0x626b20, 0x626b38), 0x626b74: (0x626b50, 0x626b79)}
HELD = {0x74f4b6: (0x74f490, 0x74f4c6), 0x74f581: (0x74f570, 0x74f58f),
        0x74f640: (0x74f5e0, 0x74f64e), 0x74f781: (0x74f6f0, 0x74f78f),
        0x74f88e: (0x74f810, 0x74f89c)}
MATRIX = {p: (owner, 'matrix_product', 'd3dx9_36.dll!D3DXMatrixMultiply')
          for p, owner in ((0x50cd7f, 0x50cae0), (0x50cd94, 0x50cae0), (0x5693a1, 0x568ea0))}
DORMANT = {
    0x89725b: (0x897250, 'semaphore_create', 'KERNEL32.dll!CreateSemaphoreA'),
    0x89728b: (0x897280, 'semaphore_create', 'KERNEL32.dll!CreateSemaphoreA'),
    0x89a356: (0x89a350, 'mutex_create', 'KERNEL32.dll!CreateMutexA'),
    0x89a396: (0x89a390, 'mutex_create', 'KERNEL32.dll!CreateMutexA'),
}
APPROVALS = {W35: 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8',
             W36: '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2'}
CHANGE = {PC: (OWNER, 'current_thread', 'KERNEL32.dll!GetCurrentThread')}
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
SCRIPT_DOCS = {
    'PropertyRoots/anchors': 'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
    'PropertyRoots/refusals': 'd02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    'ProtocolRoots/anchors': 'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
    'ProtocolRoots/refusals': '261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
    'PropertyRoots/maps': '26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba',
    'ProtocolRoots/tables': '03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943',
}


def require(test, message):
    if not test:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    require(sha(raw) == expected, f'digest {path}')
    return raw


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def hx(value):
    return int(value, 16) if value else 0


def addresses(values):
    return list(map(hex, sorted(values)))


def selection(data, empty_control=False):
    require(data == (HEAD if empty_control else ONE), 'not the exact reviewed selection; all RMW roles held')
    return {} if empty_control else CHANGE


def project(sites, services, delta):
    """Exact ledger digest without making a second 50 MiB table."""
    if not delta:
        return sha(sites), services
    h = hashlib.sha256()
    view = memoryview(sites)
    first = 0
    header, *lines = services.splitlines(keepends=True)
    for p, (owner, name, imp) in sorted(delta.items()):
        size, ops, dest, why = (5, 3, '0x696cac', 'call-thunk') if p in MATRIX else (6, 4, '', 'import:' + imp)
        lead = f'{p:#x}\t{size}\t{ops}\t{owner:#x}\tCALL\t'
        old = f'{lead}stop\t{dest}\t{why}\n'.encode()
        i = sites.find(old, first)
        require(i > 0 and sites[i-1] == 10 and sites.find(old, i+1) == -1, f'original stopped row {p:#x}')
        h.update(view[first:i])
        h.update(f'{lead}service\t{dest}\t\n'.encode())
        first = i + len(old)
        lines.append(f'{p:#x}\t{name}\t{imp}\n'.encode())
    h.update(view[first:])
    return h.hexdigest(), header + b''.join(sorted(lines))


def project_band(band):
    # The adjacent PUSH and explicit STOP, including their operation bodies,
    # are not part of the replacement. No fallthrough from the denial.
    old = rb'(?m)^// guest 0x626a39 size=6 ops=4 kind=stop\nreturn stop\(0x626a39,"CALL","import:KERNEL32.dll!GetCurrentThread"\); // [^\n]+\n'
    new = b'// guest 0x626a39 size=6 ops=4 kind=service\nlocal_call(m,0x626a39,Service::current_thread);\n'
    result, count = re.subn(old, new, band)
    require(count == 1 and new + b'case 0x626a3f:\n' in result, 'unbound observer continuation')
    return result


def postflight(post, original, table_sha, services, delta):
    raw = (post/'generated.json').read_bytes()
    meta = json.loads(raw)
    require(raw == (json.dumps(meta, indent=2, sort_keys=True)+'\n').encode(), 'noncanonical post catalog')
    before, after = original['files'], meta['files']
    require(before.keys() == after.keys(), 'post catalog file set')
    for key in ('functions', 'listing', 'client', 'policy'):
        require(original['inputs'][key] == meta['inputs'][key], 'input ' + key)
    # Only one owner loses one explicit stop. Require the complete field, not
    # just global totals. Denied import, value and orphan rows are byte-fixed.
    g = original['root']
    expected = dict(before)
    if delta:
        band = 'bands/00620000.cpp'
        expected[band] = sha(project_band(pinned(g/band, before[band])))
        old = pinned(g/'functions.tsv', before['functions.tsv'])
        update, n = re.subn(rb'(?m)^(00626a30\t[^\n]+\t81\t304\t)14$', rb'\g<1>13', old)
        require(n == 1, 'owner stop count')
        expected['functions.tsv'] = sha(update)
    expected.update({'sites.tsv': table_sha, 'services.tsv': sha(services)})
    program = json.loads(pinned(g/'program.json', before['program.json']))
    if delta:
        program['local_effects'] += 1
        program['kinds']['service'] += 1
        program['kinds']['stop'] -= 1
        require(program['stops'].pop('import:KERNEL32.dll!GetCurrentThread') == 1, 'original current_thread count')
    require(pinned(post/'program.json', after['program.json']) == (json.dumps(program, indent=2)+'\n').encode(), 'program accounting')
    expected['program.json'] = after['program.json']
    require(after == expected, 'post catalog differs beyond the exact current_thread edit')
    for key, digest in expected.items():
        # Unchanged bands outside the cut are independently physically joined
        # by ThreadLink. Keep their exact catalog identities here as well.
        if not key.startswith('bands/') or key == 'bands/00620000.cpp':
            pinned(post/key, digest)
    return sha(raw)


class Graph:
    """Reverse graph with separate branch and CALL preconditions; no RET fanout."""
    def __init__(self, size):
        self.prev = bytearray(size)
        self.jumps = defaultdict(list)
        self.callers = defaultdict(list)
        self.calls = {}
        self.rets = []

    def call(self, p, dest, resume):
        self.calls[p] = dest, resume
        self.callers[dest].append(p)
        self.callers[resume].append(p)

    def switch(self, p, owner, targets, owners):
        require(owner and targets and all(owners.get(q) == owner for q in targets), 'switch leaves owner')
        for q in targets:
            self.jumps[q].append(p)

    def may_return(self):
        # Least fixed point. Both the callee and its own continuation must
        # return for the CALL to be returnable. Circular evidence is not a seed.
        yes = bytearray(len(self.prev))
        todo = list(self.rets)
        while todo:
            q = todo.pop()
            if yes[q]:
                continue
            yes[q] = 1
            if self.prev[q]:
                todo.append(q-self.prev[q])
            todo.extend(self.jumps.get(q, ()))
            for p in self.callers.get(q, ()):
                d, z = self.calls[p]
                if yes[d] and yes[z]:
                    todo.append(p)
        return yes

    def sources(self, sink, returns=None):
        # For a reachability question, reaching the callee needs no return;
        # a continuation needs a return from *that* call, unless stress-testing
        # all private resumes (returns=None). Neither is an independent root.
        todo, seen = [sink], set()
        while todo:
            q = todo.pop()
            if q in seen:
                continue
            seen.add(q)
            if self.prev[q]:
                todo.append(q-self.prev[q])
            todo.extend(self.jumps.get(q, ()))
            for p in self.callers.get(q, ()):
                d, z = self.calls[p]
                if q == d or returns is None or returns[d]:
                    todo.append(p)
        return seen

    def closed(self, source, use, halt, returns):
        cut = {source, use, halt}
        require(self.sources(use) == {use} and self.sources(halt) == {use, halt}, 'unsealed observer ingress')
        require(not any(returns[p] for p in cut), 'observer or terminal can return')
        require(self.prev[halt] == halt-use and not self.prev[use], 'observer is not a linear cut')
        require(cut.isdisjoint(self.calls) and all(cut.isdisjoint(preds) for preds in self.jumps.values()),
                'side transfer at a closed use')
        # Check all possible x86 instruction lengths, including a hidden
        # fallthrough out of a stopped row or into an instruction interior.
        fall = {(p,p+n) for p in cut for n in range(1,16) if p+n < len(self.prev) and self.prev[p+n] == n}
        require(fall == {(use,halt)}, 'unexpected fallthrough out of the closed use')


def dispatch(program, roles):
    blocks, calls, frames = [], {}, set()
    for line in io.BytesIO(program):
        if not line.startswith(b'{0x'):
            continue
        x, y, z, *tail = line[1:-3].split(b',')
        p, d, r = hx(x), hx(y), hx(z)
        if tail and tail[0].startswith(b'&'):
            blocks.append((p, d, r))
            if r:
                roles['partition'].add(p)
        else:
            calls[p] = d, r
            if tail:
                action, _, ret, partner = tail
                frames.add(p)
                roles['frame'].update((p, d, r, hx(ret), hx(partner)))
                if action == b'FrameAction::open':
                    roles['frame-open'].add(p)
    require((len(blocks), len(calls), len(frames)) == (45790, 61385, 16), 'program edge/partition geometry')
    return iter(blocks), calls


def words(image, p, n=1):
    return struct.unpack_from(f'<{n}I', image, p-BASE)


def exception_roles(image, roles):
    """Independent negative-only EH observations; no stack walk or dispatch."""
    pe = words(image, BASE+60)[0]
    opt = pe + 24
    config = BASE + struct.unpack_from('<I', image, opt+176)[0]
    seh, count = words(image, config+64, 2)
    handlers = {BASE+x for x in words(image, seh, count)}
    scopes = {words(image, p-4)[0] for p in roles['frame-open']}
    for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0', re.S).finditer(image, LO-BASE, END-BASE):
        p = m.start() + BASE
        handlers.add(words(image, p+1)[0])
        roles['installer'].add(p)
        if image[m.start()-7:m.start()-4] == b'\x6a\xfe\x68':
            scopes.add(words(image, p-4)[0])
    for p in scopes:
        i = 0
        while True:
            level, filt, body = words(image, p+16+12*i, 3)
            if not ((level == 0xfffffffe or level < i) and LO <= body < END and (not filt or LO <= filt < END)):
                break
            handlers.update((filt, body))
            i += 1
        require(i, 'scope metadata')
    for j in range(struct.unpack_from('<H', image, pe+6)[0]):
        name, length, rva, size, offset = struct.unpack_from('<8sIIII', image, opt+224+40*j)
        if name.rstrip(b'\0') != b'.rdata':
            continue
        require(offset == rva, 'literal VA layout')
        for m in re.compile(rb'[\x20-\x22]\x05\x93\x19').finditer(image, offset, offset+min(length, size)):
            if m.start() % 4:
                continue
            n, unwind, k, tries = words(image, BASE+m.start()+4, 4)
            for i in range(n):
                handlers.add(words(image, unwind+8*i+4)[0])
            for i in range(k):
                n_handlers, table = words(image, tries+20*i+12, 2)
                for t in range(n_handlers):
                    handlers.add(words(image, table+16*t+12)[0])
    roles['handler'] = {p for p in handlers if LO <= p < END}
    require((count, len(scopes), len(roles['installer']), len(roles['handler'])) == (6870, 9, 6870, 23116), 'EH roles')


def evidence(root, image, index, catalog, roles):
    def check(key):
        return pinned(root/W34/key, index['integrity'][key])
    roles['activation'] = {0x694faa, 0x695734, 0x694ec8, 0x6958aa, 0x4012b0}
    require(words(image, 0x8a68d4, 3) == (0, 0x694ec8, 0x6958aa), 'C init callback words')
    roles['review'] = {hx(r['entry']) for r in json.loads(check('checks/startup.json'))['native_review'] if r['review_only']}
    roles['service-refusal'] = set(map(hx, json.loads(check('checks/service-bindings.json'))['not_services']))
    owners = pinned(root/W22/'export/functions.tsv', catalog['inputs']['functions'])
    for r in rows(owners):
        roles['entry'].add(hx(r['entry_va']))
        if r['thunk'] == '1':
            roles['thunk'].add(hx(r['entry_va']))
    constructors = {t: i for i, t in enumerate(words(image, 0x8a4a48, 1954)) if t}
    listed = pinned(root/W34/'checks/constructors.tsv', '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16')
    require(constructors == {hx(r['root']): int(r['slot_index']) for r in rows(listed)}, 'constructor bindings')
    roles['constructor'] = set(constructors)
    policy = {}
    for r in rows(pinned(root/'tools/offline/checkpoints.tsv', catalog['inputs']['policy'])):
        if r['image'] != 'sho':
            continue
        p = hx(r['primary_va'])
        if r['if_presented'] in ('gated', 'unsupported'):
            policy[p] = ('offline:' + r['id']).encode()
            roles['policy'].add(p)
        else:
            roles['milestone'].add(p)
        roles['evidence' if p in policy else 'milestone'].update(hx(a) for a in r['additional_evidence_vas'].split() if a != '-')
    prior = W22+'/checks/preflight.json'
    scripts = json.loads(pinned(root/prior, catalog['inputs']['compiler'][prior]))
    roles['script'].update(map(hx, scripts['records']))
    for closure in scripts['summary']['clear_destination_closures'].values():
        roles['script'].update(map(hx, closure['owners']))
    for name, digest in SCRIPT_DOCS.items():
        raw = pinned(root/W22/'output'/(name+'.tsv'), digest)
        roles['script-witness'].update(v for v in map(hx, re.findall(rb'0x[\da-fA-F]+', raw)) if LO <= v < END)
    for name, digest in index['source_snapshot'].items():
        if name.startswith(('tools/lift/whole/', 'tools/lift/integer/')) and name.endswith(('.cpp', '.hpp', '.py')):
            raw = pinned(root/W34/'source'/name, digest)
            # W22's timing audit names the calibration owner and its full extent
            # as HOLD evidence, not a runtime guard. Keep it as a distinct root.
            role = 'timing-review' if name == 'tools/lift/whole/stamp_paths.py' else 'frozen-literal'
            roles[role].update(v for v in map(hx, re.findall(rb'\b0[xX]([a-fA-F0-9]{1,8})[uUlL]*\b', raw)) if LO <= v < END)
    require([len(roles[k]) for k in ('entry','constructor','review','service-refusal','script','policy','evidence')] ==
            [34243, 1301, 9, 5301, 42, 39, 120], 'root coverage')
    return constructors, policy


def observer(image, starts, protected, refs):
    # Every raw near transfer counts, not just published ones. A putative
    # short conditional at 6269ee is strictly inside the 6269ec stopped CALL.
    require(image[OWNER-BASE:HALT+6-BASE] == bytes.fromhex('83 ec 28 53 55 56 57 6a 01 ff 15 78 40 8a 00 50 ff 15 7c 40 8a 00'), 'cut bytes')
    cut = range(OWNER, HALT+6)
    require(not protected.intersection(cut), 'protected role in prefix/observer cut')
    require(refs == {(p, OWNER) for p in PARENTS}, 'foreign target into prefix/use')
    near = []
    for m in re.compile(rb'(?=(\xe8|\xe9|\x0f[\x80-\x8f])(....))', re.S).finditer(image, LO-BASE, END-BASE):
        a = BASE+m.start()
        d = a+len(m[1])+4+int.from_bytes(m[2], 'little', signed=True)
        if d in cut:
            near.append((a, m[1], d))
    require(near == [(p, b'\xe8', OWNER) for p in PARENTS], 'raw rel32 ingress')
    shorts = []
    for p in range(OWNER-129, HALT+6+126):
        op, distance = struct.unpack_from('<Bb', image, p-BASE)
        if (0x70 <= op <= 0x7f or 0xe0 <= op <= 0xe3 or op == 0xeb) and p+2+distance in cut:
            shorts.append((p, p+2+distance))
    require(shorts == [(0x6269ee, OWNER)] and starts[0x6269ec] == 6 and not starts[0x6269ee], 'unbound short ingress')
    slots = defaultdict(list)
    for m in re.finditer(rb'(?=([\x78\x7c]\x40\x8a\0|[\x3c\x44]\x41\x8a\0))', image):
        slots[int.from_bytes(m[1], 'little')].append(m.start()+BASE)
    require(slots == {0x8a4078:[0x6269e3,PC+2], 0x8a407c:[0x6269ee,HALT+2], 0x8a413c:[0x74f4b8],
                      0x8a4144:[0x74f583,0x74f642,0x74f783,0x74f890]}, 'absolute slot multiplicity')


def graph_of(data, program, switches, image, services, roles, policy):
    graph = Graph(END+1)
    blocks, edges = dispatch(program, roles)
    cursor, end, home = next(blocks)
    starts = bytearray(END+1)
    cases, expected, case_owners = {}, {}, {}
    for r in rows(switches):
        p, w, tab = map(hx, (r['pc'], r['owner'], r['table']))
        targets = tuple(map(hx, r['targets'].split(',')))
        require(words(image, tab, 5) == targets, 'ordered switch words')
        cases[p] = (w, targets)
        expected.update(dict.fromkeys(targets, w))
        roles['switch-cut'].update((p, hx(r['cmp']), hx(r['ja']), hx(r['default']), *targets))
    refs, stops, special = set(), {}, {}
    stream = io.BytesIO(data)
    require(stream.readline() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'site schema')
    pending = count = 0
    for line in stream:
        addr, size, _, own, op, kind, dest, reason = line[:-1].split(b'\t')
        p, n, w, t = hx(addr), int(size), hx(own), hx(dest)
        z = p+n
        if p != cursor or w != home or z > end:
            raise ValueError(f'dispatch partition {p:#x}')
        starts[p] = n
        count += 1
        if z == end:
            cursor, end, home = next(blocks, (0, 0, 0))
        else:
            cursor = z
        fall = bool(w and w == home and cursor == z)
        if z == cursor and home and home != w:
            roles['exterior-next'].add(z)
        if OWNER <= t < HALT+6:
            refs.add((p, t))
        if not w:
            if t:
                roles['orphan-reference'].add(t)
            if op == b'CALL':
                roles['orphan-reference'].add(z)
        if kind == b'stop':
            stops[p] = reason
            if p in policy and t:
                roles['denied-target'].add(t)
        elif w:
            if kind in (b'call', b'initializer'):
                require(fall and edges.get(p) == (t, z), f'edge {p:#x}')
                graph.call(p, t, z)
                roles['resume'].add(z)
            elif kind == b'ret':
                graph.rets.append(p)
            elif kind != b'switch':
                if kind == b'branch':
                    graph.jumps[t].append(p)
                if fall and op != b'JMP':
                    graph.prev[z] = n
        if kind in (b'bind', b'invoke', b'data', b'initializer', b'service', b'switch'):
            roles[kind.decode()].add(p)
        if p in expected:
            case_owners[p] = w
        if t == 0x694c8c:
            require(pending and kind == b'call', 'registration edge')
            roles['registration'].update((pending, p))
            roles['exit'].add(words(image, pending+1)[0])
        if op == b'PUSH':
            pending = p if n == 5 and image[p-BASE] == 0x68 else 0
        elif op not in (b'MOV', b'MOVSS'):
            pending = 0
        if not fall:
            pending = 0
        if OWNER <= p <= HALT or p in PARENTS or p in HELD or p in cases:
            special[p] = w, n, op, kind, t
    require(count == 1422697 and not cursor and graph.calls == edges, 'dispatch graph coverage')
    require(roles['service'] == services.keys() and roles['switch'] == cases.keys(), 'effect keys')
    require(all(stops.get(p) == why for p, why in policy.items()) and len(roles['denied-target']) == 26, 'mandatory policy')
    require((len(roles['exit']), len(roles['registration'])) == (1080, 2168), 'exit roles')
    for p, (w, targets) in cases.items():
        require(special[p] == (w, 7, b'JMP', b'switch', 0) and not graph.prev[p+7], 'switch fallthrough')
        graph.switch(p, w, targets, case_owners)
    for p, (parent, resume) in PARENTS.items():
        require(special[p] == (parent, 5, b'CALL', b'call', OWNER) and edges[p] == (OWNER, resume) and p not in roles['frame'], 'ordinary parent')
    require(special[PC] == (OWNER, 6, b'CALL', b'stop', 0) and special[USE] == (OWNER, 1, b'PUSH', b'native', 0)
            and special[HALT] == (OWNER, 6, b'CALL', b'stop', 0), 'observer role')
    for p, (owner, barrier) in HELD.items():
        sign = 'Increment' if p == 0x74f4b6 else 'Decrement'
        api = 'WaitForSingleObject' if p == 0x74f4b6 else 'SetEvent'
        require(special[p] == (owner, 6, b'CALL', b'stop', 0) and stops[p] == ('import:KERNEL32.dll!Interlocked'+sign).encode()
                and stops[barrier] == ('import:KERNEL32.dll!'+api).encode(), 'counter/observer held')
    for p, name in {PC:'GetCurrentThread', HALT:'SetThreadAffinityMask', 0x6269ec:'SetThreadAffinityMask',
                    0x626a67:'CreateThread', 0x626ae9:'CloseHandle', 0x74f471:'CreateEventA'}.items():
        require(stops.get(p) == ('import:KERNEL32.dll!'+name).encode(), 'mandatory denied boundary')
    require(stops[0x6269e1] == b'import-value:KERNEL32.dll!GetCurrentThread' and stops[0x6269e9] == b'not-near-direct-call'
            and stops[0x626a6d] == b'import-value:KERNEL32.dll!Sleep' and stops[0x626a7b] == b'import-value:KERNEL32.dll!QueryPerformanceCounter'
            and stops[0x74f6b6] == b'import:MSVCR80.dll!malloc' and stops[0x74f6d3] == b'import:MSVCR80.dll!free', 'indirect/issuer denial')
    require(services[0x626ad7] == 'performance_frequency' and services[0x621386] == 'thread_id', 'old distinct services')
    for p, reason in ((0x451e1f, b'call-unowned-resume'), (0x4bab3e, b'call-unowned-resume'),
                      (0x477bca, b'offline:updater.script_install'), (0x4903c6, b'offline:discovery.probe'),
                      (0x72a891, b'indirect-or-local-branch'), (0x72ab20, b'indirect-or-local-branch')):
        require(stops.get(p) == reason and p not in graph.calls, 'held entry or terminal')
    exception_roles(image, roles)
    for m in re.finditer(rb'(?=(..[\x40-\x8a]\0))', image, re.S):
        value = int.from_bytes(m[1], 'little')
        if OWNER <= value < HALT+6:
            raise ValueError('unaligned image word naming cut')
        if value < END and starts[value]:
            roles['absolute-word'].add(value)
    owner_roles = ('entry','partition','timing-review')
    for key in owner_roles:
        require(roles[key].intersection(range(OWNER, HALT+6)) == {OWNER}, 'wrong owner role: '+key)
    protected = set().union(*(v for k,v in roles.items() if k not in owner_roles))
    observer(image, starts, protected, refs)
    return graph, stops


def root_changes(graph, roles, constructors, apply):
    yes = graph.may_return()
    graph.closed(PC, USE, HALT, yes)
    require(not any(yes[p] for p in (OWNER, *PARENTS)), 'private return from stopped path')
    report = {}
    for key, returns in (('matched', yes), ('own-resume-stress', None)):
        before = graph.sources(PC, returns)
        require(before.isdisjoint((USE, HALT)), 'cycle into producer')
        # This is the *only* edited arc. The sole successor of USE is the
        # terminal HALT. It cannot witness a new return, so the pre-computed
        # least return fixed point is still closed for the edited graph.
        if apply:
            graph.prev[USE] = USE-PC
            require(graph.sources(USE, returns) == before | {USE} and graph.sources(HALT, returns) == before | {USE, HALT}, 'root delta')
            graph.prev[USE] = 0
        hit = {k: addresses(v & before) for k, v in sorted(roles.items()) if v & before}
        for name in ('activation', 'switch-cut', 'policy', 'bind', 'invoke', 'initializer', 'data', 'exit'):
            require(name not in hit, 'protected ingress ' + name)
        require(hit['review'] == ['0x42acf0'], 'review ingress')
        require(hit['denied-target'] == ['0x476550', '0x7be380'] and hit['handler'] == ['0x457555','0x834da4','0x834e84'],
                'detached contacts changed')
        require(before.isdisjoint((0x451e1f,0x4bab3e,0x477bca,0x4903c6,0x6269e1,0x6269ec,0x626ad7,*HELD)),
                'unapproved root edge')
        slots = sorted(constructors[p] for p in roles['constructor'] & before)
        require(slots == [9,10,11,12,47,56,59,60,61,67,727,787,788,1220,1221,1222], 'detached root exposure')
        report[key] = {'possible_starts': len(before), 'starts_sha': sha(''.join(f'{x:#x}\n' for x in sorted(before)).encode()),
                       'contacts_not_permissions': hit, 'constructor_slots': slots,
                       'new_labels_from_each': addresses((USE,HALT)) if apply else [],
                       'counter_stop_preimages': {hex(p): len(graph.sources(p, returns)) for p in HELD}}
    return {'returnable_starts': yes.count(1), 'new_returnable': [], 'roles': {k:len(v) for k,v in sorted(roles.items())}, **report}


def run(a):
    selected = selection(pinned(a.approved, a.approved_sha), a.empty_control)
    profile, expected = PROFILES[a.baseline_sha]
    require(a.baseline.resolve() == (a.root/profile/'generated').resolve(), 'canonical sealed baseline required')
    require(a.baseline_catalog_sha == expected, 'incorrect predecessor catalog')
    require(a.w36_index_sha is None or (profile == W36 and a.w36_index_sha == SEALS[W36]), 'unexpected W36 seal')
    root = a.root
    g = root/W34/'generated'
    index = json.loads(pinned(root/W34/'INDEX.json', INDEX))
    origin = json.loads(pinned(g/'generated.json', CATALOG))
    image = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    raw = pinned(a.baseline/'generated.json', a.baseline_catalog_sha)
    meta = json.loads(raw)
    meta['root'] = a.baseline
    for key in ('client','functions','listing','policy'):
        require(meta['inputs'][key] == origin['inputs'][key], 'predecessor ' + key)
    old, files = origin['files'], meta['files']
    require(files.keys() == old.keys(), 'predecessor file set')
    prior = {} if profile == W34 else MATRIX if profile == W35 else MATRIX | DORMANT
    changed = {'services.tsv', 'sites.tsv', 'program.json', 'functions.tsv'} | {f'bands/{p>>16:04x}0000.cpp' for p in prior}
    require(all(files[k] == old[k] for k in old if k not in changed), 'unrelated predecessor delta')
    table = pinned(g/'sites.tsv', SITES)
    ledger_sha, svc = project(table, pinned(g/'services.tsv', old['services.tsv']), prior)
    require(ledger_sha == a.baseline_sha == files['sites.tsv'] and sha(svc) == files['services.tsv'], 'prior site/service delta')
    if prior:
        del table
        table = pinned(a.baseline/'sites.tsv', ledger_sha)
        pinned(a.baseline/'services.tsv', sha(svc))
        compiler = meta['inputs']['compiler']
        for wave in ([W35,W36] if profile == W36 else [W35]):
            key = wave+'/approved.tsv'
            require(compiler[key] == APPROVALS[wave], 'earlier selection: '+wave)
            pinned(root/key, APPROVALS[wave])
            seal = json.loads(pinned(root/wave/'INDEX.json', SEALS[wave]))
            require(seal['input_sha256'] == IMAGE and seal['live_clearance'] is False and seal['observed_gameplay'] is False,
                    'predecessor is not an offline publication')
            require(seal['integrity']['generated/generated.json'] == (PROFILES[PRODUCT][1] if wave == W35 else a.baseline_catalog_sha)
                    and seal['integrity']['generated/sites.tsv'] == (PRODUCT if wave == W35 else SYNC), 'predecessor seal')
    program = pinned(a.baseline/'program.cpp', old['program.cpp'])
    switches = pinned(a.baseline/'switches.tsv', SWITCHES)
    pinned(a.baseline/'operations/5.cpp', old['operations/5.cpp'])
    band = pinned(a.baseline/'bands/00620000.cpp', old['bands/00620000.cpp'])
    require(b'op_PUSH_577c44190275928e(m,0x626a3f,0x4u);\ncase 0x626a40:' in band, 'observer operation')
    roles = defaultdict(set)
    constructors, policy = evidence(root, image, index, origin, roles)
    services = {hx(r['va']):r['service'] for r in rows(svc)}
    graph, stops = graph_of(table, program, switches, image, services, roles, policy)
    report = root_changes(graph, roles, constructors, bool(selected))
    out_sha, out_svc = project(table, svc, selected)
    report.update(authority='none; static negative evidence only', baseline=ledger_sha, catalog=a.baseline_catalog_sha,
                  cut={'new_edge': [hex(PC),hex(USE)] if selected else [], 'only_observer':hex(USE),
                       'terminal':hex(HALT), 'permitted_parent_calls':addresses(PARENTS)},
                  approved=a.approved_sha, sites=out_sha, services_sha=sha(out_svc), services=len(services)+len(selected),
                  stops=len(stops)-len(selected), switches=SWITCHES, held=addresses(HELD),
                  held_observers={hex(p): [hex(t), stops[t].decode()] for p,(_,t) in HELD.items()},
                  prior_index=SEALS[profile],
                  post=postflight(a.post, meta, out_sha, out_svc, selected) if a.post else None)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    for name in ('root','baseline','approved','post'):
        parser.add_argument('--'+name, type=Path, required=name!='post')
    for name in ('approved-sha','baseline-sha','baseline-catalog-sha'):
        parser.add_argument('--'+name, required=True)
    parser.add_argument('--w36-index-sha', help='optional second check against the mandatory fixed W36 seal')
    parser.add_argument('--empty-control', action='store_true')
    print(json.dumps(run(parser.parse_args()), sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except (KeyError, ValueError, OSError, TypeError, IndexError, struct.error) as error:
        sys.exit('REFUSED: '+str(error))
