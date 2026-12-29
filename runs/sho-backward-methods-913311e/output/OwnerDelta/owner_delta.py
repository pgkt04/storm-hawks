"""W40 independent static generated-tree equality and dormant-edge proof. No code input is run."""
import argparse
from array import array
from collections import Counter, defaultdict, deque
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

INDEX = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
CAT = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
SITES = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
PE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OLD = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W22 = 'runs/sho-script-owners-913311e/'
W40 = 'runs/sho-backward-methods-913311e/'
GEN = 'tools/lift/whole/generate.py'
NPOS = 'tools/lift/whole/npos_cells.py'
W1 = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
W39 = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
# Closed independent raw-word/ingress ceiling, NOT an approval. Upper limits exclusive.
CANDIDATES = {
    0x41fe40: (0x41fd70, 0x41fda7, 0x41fdb0, 0x41fe32),
    0x43d430: (0x43d3b0, 0x43d430),
    0x44ff10: (0x44fe20, 0x44ff10),
    0x652000: (0x651fb0, 0x651ff4),
    0x6521a0: (0x652150, 0x652194),
    0x815110: (0x8150c0, 0x815105),
}
HOLDS = {0x43d430: {0x994348: 0x43d3c9, 0x687338: 0x43d3e8, 0x99434c: 0x43d3f9, 0x994350: 0x43d429},
         0x44ff10: {0x9956a8: 0x44fe40, 0x9956ac: 0x44fe6b}}
BASE, END = 0x400000, 0x8a3800
INIT = (0x694d78, 0x695734, 0x694d7d)
C_ROOTS = (0x694ec8, 0x6958aa)
SEQUENTIAL = {b'native', b'service', b'bind', b'invoke', b'data'}


def require(ok, label):
    if not ok:
        raise ValueError(label)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def signed(path, expected):
    data = path.read_bytes()
    require(sha(data) == expected, f'pin: {path}')
    return data


def canonical(data, sort=False):
    return (json.dumps(data, sort_keys=sort, indent=2) + '\n').encode('ascii')


def table(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def signature(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def inventory(path, files, catalog_sha):
    # Never follow a catalog-supplied filename. Keys here come only from the pinned baseline.
    expected = {**files, 'generated.json': catalog_sha}
    found = set()
    require(not path.is_symlink() and not path.is_junction(), 'redirected tree')
    for item in path.rglob('*'):
        name = item.relative_to(path).as_posix()
        require(not item.is_symlink() and not item.is_junction(), 'redirected output ' + name)
        if item.is_dir():
            require(name in ('bands', 'operations'), 'unknown directory ' + name)
            continue
        require(item.is_file() and name in expected, 'unexpected output ' + name)
        require(signature(item) == expected[name], 'output delta ' + name)
        found.add(name)
    require(found == set(expected), 'missing outputs ' + repr(sorted(expected.keys() - found)))


def baseline(args):
    root, b = args.root, args.baseline
    require((args.baseline_sha, args.baseline_catalog_sha, args.baseline_index_sha) == (SITES, CAT, INDEX), 'W38 pins')
    idx = json.loads(signed(b.parent / 'INDEX.json', INDEX))
    meta = json.loads(signed(b / 'generated.json', CAT))
    f, inp = meta['files'], meta['inputs']
    require(idx['input_sha256'] == inp['client'] == PE and idx['integrity']['generated/generated.json'] == CAT and
            inp['functions'] == OLD and f['sites.tsv'] == SITES and len(f) == 106, 'baseline catalog')
    for name, pin in idx['integrity'].items():
        if name.startswith('generated/') and name != 'generated/generated.json':
            require(f[name[10:]] == pin, 'index ' + name)
    inventory(b, f, CAT)
    ctor = json.loads(signed(b.parent / 'checks/constructors.json', idx['integrity']['checks/constructors.json']))
    require(ctor['authorized'] is False and ctor['image'] == PE and ctor['sites_sha256'] == SITES and
            ctor['roots'] == 1301 and ctor['dispatch_gate'] == {'site': '0x694da1', 'reason': 'offline:crt.constructor_dispatch'} and
            ctor['first_blocked_slot'] == {'index': 1, 'root': '0x694c9e', 'effect': 'import-value:MSVCR80.dll!_decode_pointer',
                                           'site':'0x694bff'}, 'constructor hold')
    startup = json.loads(signed(b.parent / 'checks/startup.json', idx['integrity']['checks/startup.json']))
    reviews = {int(r['entry'], 16) for r in startup['native_review'] if r['review_only']}
    require(len(reviews) == 9 and startup['entry_va'] == '0x694faa', 'startup roots')
    reviews.update((0x694faa, 0x4012b0, *C_ROOTS))
    old = signed(root / W22 / 'export/functions.tsv', OLD)
    require(signature(root / W22 / 'export/indexed/sho.text.jsonl.gz') == inp['listing'], 'listing')
    require(signature(root / 'tools/offline/checkpoints.tsv') == inp['policy'], 'policy')
    for path, pin in inp['compiler'].items():
        if path not in (GEN, NPOS):
            require(signature(root / path) == pin, 'changed prior input ' + path)
    return meta, reviews, old


def unchanged_producer(compiler, active, approval):
    require(approval == sha(HEADER) and active == {k:compiler[k] for k in (GEN, NPOS)},
            'empty post must use the unchanged W38 producer and empty approval')


def post_inputs(args, inp, owner_sha):
    root = args.root
    if owner_sha == OLD and args.generator_sha in (None, inp['compiler'][GEN]):
        unchanged_producer(inp['compiler'], {k:signature(root/k) for k in (GEN,NPOS)}, args.approved_sha)
        return inp
    require(args.generator_sha is not None, 'need independent --generator-sha in post mode')
    generator = signed(root / GEN, args.generator_sha)
    compiler = inp['compiler'].copy()
    compiler[GEN] = args.generator_sha
    # The *only* npos input edit permitted is the reviewed functions.tsv digest.
    npos = (root / NPOS).read_bytes()
    require(npos.count(owner_sha.encode()) == 1 and
            sha(npos.replace(owner_sha.encode(), OLD.encode())) == compiler[NPOS], 'npos changed beyond one pin')
    compiler[NPOS] = sha(npos)
    relocate = [k for k in compiler if k.startswith((W22 + 'export/indexed/', W22 + 'output/'))]
    require(len(relocate) == 6, 'sidecar roster')
    for key in relocate:
        name = W40 + key[len(W22):]
        pin = compiler.pop(key)
        require(signature(root / name) == pin, 'sidecar ' + name)
        compiler[name] = pin
    require(signature(root / W40 / 'export/indexed/sho.text.jsonl.gz') == inp['listing'], 'post listing')
    require(signature(root / W40 / 'export/functions.tsv') == owner_sha, 'active owners')
    for name in ('proposed.tsv', 'checks/preflight.json', 'checks/verified-owners.json'):
        key = W40 + name
        digest = signature(root / key)
        if name == 'proposed.tsv':
            require(digest == args.approved_sha, 'approved != active proposal')
        require(digest.encode() in generator, 'owner evidence not pinned in generator ' + key)
        compiler[key] = digest
    require(owner_sha.encode() in generator, 'owner map not pinned in generator')
    return {**inp, 'compiler': compiler, 'functions': owner_sha}


def spans(e):
    points = CANDIDATES[e]
    return [*zip(points[::2], points[1::2]), (e, e + 9)]


def ranges(e):
    s = spans(e)
    if s[-2][1] == e:
        s[-2:] = [(s[-2][0], e + 9)]
    return ';'.join(f'{x:08x}-{y-1:08x}' for x, y in s)


def va32(image, pc):
    return struct.unpack_from('<I', image, pc - BASE)[0]


def direct(image, pc, opcode, target):
    require(image[pc-BASE] == opcode and (va32(image, pc+1) + pc + 5) & 0xffffffff == target,
            f'raw transfer {pc:#x}')


def roster(root, image):
    bindings = list(table(signed(root / 'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv', W1)))
    labels = list(table(signed(root / 'runs/sho-source-labels-913311e/labels.tsv', W39)))
    # Positive lookahead checks overlapping little-endian words, including offcuts and gaps.
    high = {pc >> 16 for pc in CANDIDATES}
    pattern = re.compile(b'(?=..[' + bytes(sorted(high)) + b']\x00)', re.DOTALL)
    words = defaultdict(dict)
    for match in pattern.finditer(image):
        pos = match.start()
        v = struct.unpack_from('<I', image, pos)[0]
        for e, coords in CANDIDATES.items():
            if coords[0] <= v < e+9:
                words[e][BASE+pos] = v
    rows, roots, refusal = {}, {}, {}
    for e, coords in CANDIDATES.items():
        [row] = [r for r in bindings if r['module'] == 'BigWorld' and r['kind'] == 'method' and r['target_va'] == hex(e)]
        name = row['member']
        reg, slot = int(row['registration_va'], 16), int(row['crt_slot_va'], 16)
        [label] = [r for r in labels if r['source'] == 'exports' and r['scope'] == 'BigWorld' and
                   r['role'] == 'method' and r['target'] == hex(e)]
        require((label['name'], label['witness']) == (name, hex(reg)), 'W39 registration')
        require(va32(image, slot) == reg and image[reg-BASE] == 0x68 and va32(image, reg+1) == e, 'slot/root')
        direct(image, reg+20, 0xe8, 0x65a6a0)
        direct(image, reg+30, 0xe8, 0x694c8c)
        prefix = image[e-BASE:e-BASE+4]
        require(prefix[0]==0x8b and prefix[1]&0xc7==0x44 and prefix[2:]==b'\x24\x08', 'wrapper MOV field')
        direct(image, e+4, 0xe9, coords[0])
        require(words[e].pop(reg+1) == e and words[e] == HOLDS.get(e, {}), 'unexpected literal alias')
        roots[e] = reg
        if words[e]:
            refusal[hex(e)] = {'name': name, 'unresolved_words': {hex(p): hex(t) for p, t in words[e].items()}}
        else:
            rows[e] = f'{e:#x}\t{name}\t{reg:#x}\t{slot:#x}\t{coords[0]:#x}\t{ranges(e)}\n'.encode('ascii')
    return rows, roots, refusal


def select(data, rows):
    selected = [e for e, row in rows.items() if row in data]
    require(data == HEADER + b''.join(rows[e] for e in selected), 'approval is not a canonical subset')
    return selected


class Graph:
    """Return clauses on signed labels only. A call has two conjuncts, never a free resume."""
    def __init__(self, bound):
        self.step = bytearray(bound)
        self.prev = bytearray(bound)
        self.out = defaultdict(list)
        self.inc = defaultdict(list)
        self.calls = {}
        self.returns = []

    def linear(self, pc, resume):
        self.step[pc] = self.prev[resume] = resume-pc

    def jump(self, pc, dest):
        self.out[pc].append(dest)
        self.inc[dest].append(pc)

    def call(self, pc, target, resume):
        self.calls[pc] = (target, resume)
        self.jump(pc, target)
        self.linear(pc, resume)

    def returns_set(self):
        done = bytearray(len(self.step))
        q = self.returns.copy()
        while q:
            pc = q.pop()
            if done[pc]:
                continue
            done[pc] = 1
            if n := self.prev[pc]:
                src = pc - n
                if src not in self.calls or done[self.calls[src][0]]:
                    q.append(src)
            for src in self.inc.get(pc, ()):
                if src not in self.calls or done[self.calls[src][1]]:
                    q.append(src)
        return done

    def closure(self, roots, matched):
        q, seen = list(roots), set()
        while q:
            p = q.pop()
            if p in seen:
                continue
            seen.add(p)
            q.extend(self.out.get(p, ()))
            if self.step[p] and (matched is None or p not in self.calls or matched[self.calls[p][0]]):
                q.append(p+self.step[p])
            # The second C initializer is another possible origin, never an unconditional edge.
            if p == INIT[0] and (matched is None or matched[C_ROOTS[0]]):
                q.append(C_ROOTS[1])
        return seen

    def sealed(self, body):
        for pc in body:
            require(not self.prev[pc] or pc-self.prev[pc] in body, f'foreign fallthrough {pc:#x}')
            require(all(p in body for p in self.inc.get(pc, ())), f'foreign transfer {pc:#x}')


def proof_digest(values):
    return {'n': len(values), 'sha256': sha(''.join(f'{p:#x}\n' for p in sorted(values)).encode())}


def walk_sets(graph, ret, roots):
    return {kind: proof_digest(graph.closure(roots, gate)) for kind, gate in [('return_gated', ret), ('liberal', None)]}


def switches(base):
    result = {}
    for item in table((base/'switches.tsv').read_bytes()):
        pc, owner, ja, default = (int(item[k], 16) for k in ('pc','owner','ja','default'))
        arms = tuple(int(x,16) for x in item['targets'].split(','))
        require(len(arms) == len(set(arms)) == 5 and default not in arms and pc not in result, 'switch vector')
        result[pc] = (owner, ja, default, arms)
    require(len(result) == 2, 'switch count')
    return result


def owner_exposure(edges, roles, start):
    # W22-style owner-wide diagnostic: intentionally blind to order/feasibility.
    queue, paths, evidence = deque([start]), {start: []}, {}
    while queue:
        o = queue.popleft()
        for k, (p, reason) in roles.get(o, {}).items():
            if k not in evidence:
                evidence[k] = {'path': paths[o], 'site': hex(p), 'owner': hex(o), 'reason': reason}
        for pc, target in edges.get(o, ()):
            if target not in paths:
                paths[target] = paths[o] + [[hex(pc), hex(target)]]
                queue.append(target)
    return {'owner_count': len(paths), 'witnesses': evidence}


def projected_sites(base, selected, image, roots, reviews, thunks):
    # Store only non-linear edges, the narrow changed slice and one-byte sequential steps.
    graph = Graph(END)
    own = array('I', [0]) * END
    sw = switches(base)
    roles, adj = defaultdict(dict), defaultdict(list)
    calls, branches, new = {}, [], {}
    bodies = {e: {} for e in CANDIDATES}
    candidate = {p:e for e in bodies for a,z in spans(e) for p in range(a,z)}
    intervals = {p:e for e in bodies for p in range(CANDIDATES[e][0],e+9)}
    alarms = {}
    changed = {pc:e for pc,e in candidate.items() if e in selected}
    digest = hashlib.sha256()
    data = (base/'sites.tsv').read_bytes()
    text = io.BytesIO(data)
    prev_end, prior, linear = 0, 0, False
    cursor, gap = 0, 0
    touched_switches = set()
    text.readline()
    for line in text:
        va, size, ops, owner, form, k, t, why = line[:-1].split(b'\t')
        p, n, o = int(va,16), int(size), int(owner,16) if owner else 0
        target = int(t,16) if t else 0
        q = p+n
        own[p] = o
        if target in intervals:
            require(candidate.get(p) == intervals[target] and candidate.get(target) == intervals[target] and k == b'branch',
                    f'foreign ledger arrival {p:#x}')
        if p in intervals:
            require(not o and p in candidate, 'occupied candidate or decoded padding')
            e = candidate[p]
            bodies[e][p] = (n,int(ops),form,k,target,why)
            if p in changed:
                new_kind = b'call' if k == b'stop' else k
                new[p] = (e,n,int(ops),form,new_kind,target)
                position = text.tell()
                digest.update(memoryview(data)[cursor:position-len(line)])
                digest.update(b'\t'.join([va,size,ops,hex(e).encode(),form,new_kind,t,b'\n']))
                cursor = position
        if linear and p == prev_end and o and o == prior:
            graph.linear(p-linear, p)
        elif linear:
            gap += 1
        linear = 0
        prev_end, prior = q, o
        if not o:
            continue
        if k in (b'call', b'initializer'):
            require(n == 5 and form == b'CALL', 'old call identity')
            direct(image, p, 0xe8, target)
            calls[p] = (target,q)
            require((k == b'initializer') == ((p,target,q) == INIT), 'initializer shape')
            graph.call(p, C_ROOTS[0] if k == b'initializer' else target, q)
            adj[o].append((p,target))
        elif k == b'branch':
            branches.append((p,target,form))
            if form != b'JMP':
                linear = n
        elif k == b'switch':
            so, ja, default, arms = sw[p]
            require(o == so and form == b'JMP' and not target, 'switch site')
            for arm in arms:
                graph.jump(p, arm)
            touched_switches.add(p)
        elif k == b'ret':
            graph.returns.append(p)
        elif k in SEQUENTIAL:
            linear = n
        else:
            require(k == b'stop', 'unexpected site kind')
        if k in (b'stop',b'service',b'bind',b'invoke',b'initializer',b'data',b'switch'):
            role = k.decode()
            roles[o].setdefault(role, (p, why.decode()))
            alarms[p] = role
            if why in (b'not-near-direct-call', b'indirect-or-local-branch'):
                roles[o].setdefault('unresolved', (p,why.decode()))
        if n == 6 and image[p-BASE:p-BASE+6] == b'\x64\xa1\0\0\0\0' and image[p-BASE-5] == 0x68:
            roles[o].setdefault('possible_fs_installer', (p,'preceded by PUSH-shaped literal'))
        if target == 0x694c8c:
            roles[o].setdefault('registration', (p,'atexit'))
    digest.update(memoryview(data)[cursor:])
    del data, text
    require(len(calls) == 61385 and touched_switches == sw.keys(), 'baseline signed roster')
    for p,(target,q) in calls.items():
        require(own[q] == own[p] and own[target] == target != 0, 'call/resume ownership')
    unresolved = 0
    for p,target,m in branches:
        if own[target] and (own[target] == own[p] or (m == b'JMP' and own[target] == target)):
            graph.jump(p,target)
            if own[p] != own[target]:
                adj[own[p]].append((p,target))
        else:
            unresolved += 1
    for pc,(o,ja,dest,arms) in sw.items():
        require((ja,dest,b'JA') in branches and own[ja] == own[dest] == o and
                all(own[t] == o for t in arms) and not graph.step[pc], 'switch ownership/default')
    del branches
    require(INIT[0] in calls and own[0x694da1] == 0x694ce9 and alarms[0x694da1] == 'stop', 'constructor denial')
    ctor = {va32(image, s) for s in range(0x8a4a48, 0x8a68d0, 4)} - {0}
    require(len(ctor) == 1301 and set(roots.values()) <= ctor and not (ctor | reviews) & intervals.keys(), 'seed alias')
    for r in roots.values():
        require(own[r] == r and calls[r+20] == (0x65a6a0,r+25) and calls[r+30] == (0x694c8c,r+35), 'registration contract')
    for e, source in bodies.items():
        require(sorted(p+i for p, row in source.items() for i in range(row[0])) ==
                [p for a,z in spans(e) for p in range(a,z)], 'component tiling')
        require(source[e][0:4:2] == (4,b'MOV') and source[e+4][2:5] == (b'JMP',b'branch',CANDIDATES[e][0]), 'entry tail')
        graph.sealed(source)
        require(not any(graph.step[p] or graph.out.get(p) for p in source), 'prior admitted ownerless edge')
    original = graph.returns_set()
    require(original.count(1) == 796243, 'W38 return census')
    groups = {'review':reviews, 'constructors':ctor, 'six_registrations':set(roots.values())}
    before = {key:walk_sets(graph,original,seeds) for key,seeds in groups.items()}
    additional = {}
    for p,(e,n,ops,form,k,target) in new.items():
        q, body = p+n, bodies[e]
        own[p] = e
        if k == b'call':
            require((n,form,body[p][-1]) == (5,b'CALL',b'call-unowned-resume') and q in body and
                    target not in intervals and own[target] == target != 0 and target not in thunks, 'inadmissible call')
            direct(image,p,0xe8,target)
            graph.call(p,target,q)
            additional[p] = (target,q)
            adj[e].append((p,target))
        elif k == b'ret':
            graph.returns.append(p)
        else:
            require(k in (b'native', b'branch'), 'new role')
            if k == b'branch':
                require(target in body, f'foreign branch {p:#x}')
                graph.jump(p,target)
            if form != b'JMP':
                require(q in body, f'invalid fallthrough {p:#x}')
                graph.linear(p,q)
    current = graph.returns_set() if new else original
    gained = {pc for pc in new if current[pc]}
    require(current.count(1) == original.count(1)+len(gained), 'foreign return change')
    for p in gained:
        current[p] = 0
    require(original == current, 'changed previous return bit')
    for p in gained:
        current[p] = 1
    if new:
        require(before == {key:walk_sets(graph,current,seeds) for key,seeds in groups.items()}, 'activation delta')
    by_entry = {}
    for e in selected:
        body = bodies[e]
        graph.sealed(body)
        liberal = graph.closure([e], None)
        matched = graph.closure([e], current)
        require(body.keys() <= liberal and not (liberal & intervals.keys()) - body.keys(), 'disconnected/foreign candidate')
        exposure = owner_exposure(adj,roles,e)
        evidence = []
        for p in body.keys() & additional.keys():
            t,q = additional[p]
            evidence.append({'site': hex(p), 'callee': hex(t), 'resume': hex(q), 'callee_may_return': bool(current[t]),
                             'matched_source': p in matched, 'matched_resume': p in matched and bool(current[t])})
        by_entry[hex(e)] = dict(ranges=ranges(e), sites=len(body), matched_sites=len(body.keys() & matched),
            returns_from_entry=bool(current[e]), calls=sorted(evidence,key=lambda x:x['site']),
            matched=proof_digest(matched), liberal=proof_digest(liberal),
            matched_roles=dict(Counter(alarms[p] for p in matched & alarms.keys())),
            owner_wide_diagnostic_not_permission=exposure)
    indirect = [hex(p) for p,r in bodies[0x44ff10].items() if r[-1]==b'not-near-direct-call']
    require(indirect == ['0x44fe97','0x44feb1'], 'indirect refusals')
    exact = {}
    for e,body in bodies.items():
        changes = []
        for pc,(n,ops,m,k,target,why) in body.items():
            fields = [hex(pc),str(n),str(ops),'',m.decode(),k.decode(),hex(target) if target else '',why.decode()]
            old_row = '\t'.join(fields)
            if pc in new:
                fields[3],fields[5],fields[7] = hex(e), new[pc][4].decode(), ''
            changes.append([old_row, '\t'.join(fields)])
        exact[hex(e)] = {'registration':hex(roots[e]), 'ranges':ranges(e), 'before_after_tsv':changes}
    graph_result = {'previous_returns': original.count(1), 'post_returns': current.count(1),
        'new_may_return_labels': sorted(map(hex,gained)), 'seed_closures_unchanged': before,
        'cut_unaligned_branches': unresolved, 'cut_linear_boundaries': gap, 'signed_switches': len(sw),
        'held_indirect_calls': indirect, 'new_entries': by_entry, 'candidate_ledger': exact,
        'initializer_callback_may_return': {hex(c):bool(original[c]) for c in C_ROOTS}}
    return digest.hexdigest(), new, calls, additional, graph_result


def owner_projection(base, old, selected, changed):
    functions = (base/'functions.tsv').read_bytes().splitlines(keepends=True)
    owners = old.splitlines(keepends=True)
    require([s.rsplit(b'\t',3)[0] + b'\n' for s in functions] == owners and len(owners) == 34244, 'old owner join')
    for e in selected:
        entries = [v for v in changed.values() if v[0] == e]
        nbytes = sum(v[1] for v in entries)
        require(nbytes == sum(z-a for a,z in spans(e)), 'incomplete owner')
        row = f'{e:08x}\tFUN_{e:08x}\t0\tDEFAULT\t{nbytes}\t{ranges(e)}'
        owners.append((row+'\n').encode())
        functions.append(f'{row}\t{len(entries)}\t{sum(v[2] for v in entries)}\t0\n'.encode())
    return tuple(data[0]+b''.join(sorted(data[1:])) for data in (owners, functions))


def remap_band(raw, blocks, changed):
    # Copy every other byte verbatim. Only case headers for CALLs, specific branch owner
    # fields, CALLs and the exact new function comments/identifiers can differ.
    out, seen, heads = [], set(), set()
    lines = iter(raw.splitlines(keepends=True))
    for line in lines:
        if line.startswith(b'Transfer orphan_'):
            start = int(line[16:24],16)
            if start in blocks:
                end, owner, old, new = blocks[start]
                require(start not in heads and old in line, 'orphan head')
                heads.add(start)
                out.append(f'// FUN_{owner:08x} (entry {owner:#x})\n'.encode())
                line = line.replace(old, new)
        elif line.startswith(b'case 0x'):
            pc = int(line[5:-2],16)
            if pc in changed:
                require(pc not in seen, 'duplicate changed case')
                seen.add(pc)
                e,n,ops,form,kind,t = changed[pc]
                tag, statement = next(lines), next(lines)
                old_kind = 'stop' if kind == b'call' else kind.decode()
                require(tag == f'// guest {pc:#x} size={n} ops={ops} kind={old_kind}\n'.encode(), 'case descriptor')
                if kind == b'call':
                    require(statement.startswith(f'return stop({pc:#x},"CALL","call-unowned-resume"); // '.encode()), 'call refusal')
                    tag = tag.replace(b'kind=stop', b'kind=call')
                    statement = f'return call(m,{e:#x},{pc:#x},{t:#x},{pc+n:#x});\n'.encode()
                elif kind == b'branch':
                    require(statement.startswith(f'return branch(0x0,{t:#x},{pc+n:#x},op_'.encode()), 'branch field')
                    statement = statement.replace(b'branch(0x0,', f'branch({e:#x},'.encode(), 1)
                out.extend((line,tag,statement))
                continue
        out.append(line)
    require(seen == changed.keys() and heads == blocks.keys(), 'missing band cases')
    return b''.join(out)


def edge_rows(raw, expected, added):
    rows, handlers = {}, set()
    frames = []
    for line in raw.splitlines(keepends=True):
        require(line.startswith(b'{') and line.endswith(b'},\n'), 'edge shape')
        fields = line[1:-3].split(b',')
        pc,target,resume = [int(n,16) for n in fields[:3]]
        require(pc not in rows and expected.get(pc) == (target,resume), 'prior edge triple')
        if len(fields) > 3:
            require(len(fields) == 7 and fields[3] in (b'FrameAction::open', b'FrameAction::close'), 'frame')
            handlers.add(target)
            frames.append(line)
        rows[pc] = line
    require(list(rows) == sorted(expected) and len(frames) == 16, 'prior edge order/coverage')
    for pc,(t,q) in added.items():
        require(pc not in rows and t not in handlers and q == pc+5, 'frame or edge conflict')
        rows[pc] = f'{{{pc:#x},{t:#x},{q:#x}}},\n'.encode()
    return b''.join(rows[p] for p in sorted(rows)), sha(b''.join(frames))


def project_program(base, files, selected, changed, calls, added):
    raw = (base/'program.cpp').read_bytes()
    symbols = (base/'link_symbols.txt').read_bytes()
    blocks = {}
    for e in selected:
        for a,z in spans(e):
            old = f'orphan_{a:08x}'.encode()
            new = f'{"fn" if a == e else "part"}_{a:08x}'.encode()
            blocks[a] = z,e,old,new
            original = f'{{{a:#x},{z:#x},0x0,&'.encode() + old + b'},\n'
            projected = f'{{{a:#x},{z:#x},{e:#x},&'.encode() + new + b'},\n'
            require(raw.count(old) == 2 and raw.count(original) == 1 and symbols.count(old) == 1 and
                    new not in raw and new not in symbols, 'block identity')
            raw = raw.replace(original, projected).replace(old, new)
            symbols = symbols.replace(old, new)
    prefix, tail = raw.split(f'static constinit const std::array<CallEdge,{len(calls)}> edges{{{{\n'.encode())
    old, suffix = tail.split(b'}};\n',1)
    edges, frame_sha = edge_rows(old, calls, added)
    cpp = prefix + f'static constinit const std::array<CallEdge,{len(calls)+len(added)}> edges{{{{\n'.encode() + edges + b'}};\n' + suffix
    files['link_symbols.txt'] = sha(symbols)
    files['program.cpp'] = sha(cpp)
    for band in sorted({pc & ~65535 for pc in blocks}):
        path = f'bands/{band:08x}.cpp'
        source = (base/path).read_bytes()
        relevant = lambda values: {pc:v for pc,v in values.items() if pc & ~65535 == band}
        files[path] = sha(remap_band(source, relevant(blocks), relevant(changed)))
    program = json.loads((base/'program.json').read_bytes())
    program['functions'] += len(selected)
    program['orphan_instructions'] -= len(changed)
    program['kinds']['call'] += len(added)
    program['kinds']['stop'] -= len(added)
    program['stops']['call-unowned-resume'] -= len(added)
    files['program.json'] = sha(canonical(program))
    return {'frames_sha256': frame_sha, 'edges': len(added)+len(calls), 'blocks': program['blocks'],
            'orphan_sites': program['orphan_instructions'], 'functions': program['functions'], 'kinds': program['kinds'],
            'block_renames': {old.decode(): new.decode() for z,e,old,new in blocks.values()}}


def verify(a):
    meta, reviews, old = baseline(a)
    image = signed(a.root/'Storm Hawks Sky Race/dev/game/sho.exe', PE)
    allowed, roots, refusals = roster(a.root,image)
    approved = signed(a.approved,a.approved_sha)
    selected = select(approved,allowed)
    thunks = {int(row['entry_va'],16) for row in table(old) if row['thunk']=='1'}
    digest, changed, prior, added, graph = projected_sites(a.baseline,selected,image,roots,reviews,thunks)
    owners, functions = owner_projection(a.baseline,old,selected,changed)
    owner_sha = sha(owners)
    files = meta['files'].copy()
    files['sites.tsv'], files['functions.tsv'] = digest, sha(functions)
    program = project_program(a.baseline,files,selected,changed,prior,added)
    delta = {n:h for n,h in files.items() if meta['files'][n] != h}
    require(bool(delta) == bool(selected), 'empty delta mismatch')
    receipt = {'baseline_index': INDEX, 'baseline_catalog': CAT, 'baseline_sites': SITES, 'authority': False,
               'mode': 'static prediction', 'approved': a.approved_sha, 'projected_sites': digest,
               'projected_owners': owner_sha, 'projected_functions': sha(functions),
               'catalog_outputs': len(files), 'unchanged_outputs': len(files)-len(delta), 'changed_outputs': delta,
               'held': refusals, 'not_selected': [hex(e) for e in allowed if e not in selected],
               'changed_sites': len(changed), 'added_calls': len(added), 'graph': graph, 'program': program}
    if a.post is not None:
        require(a.owners_sha == owner_sha and signed(a.owners,owner_sha) == owners, 'post owners')
        inp = post_inputs(a,meta['inputs'],owner_sha)
        # Reconstruct the expected receipt rather than accepting the candidate's own hash table.
        catalog = canonical({**meta,'inputs':inp,'files':files},sort=True)
        inventory(a.post,files,sha(catalog))
        receipt.update(mode='verified static post',post_catalog=sha(catalog),compiler_inputs=len(inp['compiler']))
    return receipt


def controls():
    # Entirely invented labels, text and digests. Never evaluate any input-language instruction.
    denials = []
    def reject(label, function, *args):
        try:
            function(*args)
        except ValueError:
            denials.append(label)
        else:
            raise ValueError('negative control passed: ' + label)
    a, b = b'one\n', b'two\n'
    rows = {10:a, 20:b}
    require(select(HEADER,rows)==[] and select(HEADER+b,rows)==[20], 'subset controls')
    for label, suffix in [('duplicate',a+a), ('reordered',b+a), ('held',b'other\n'), ('CRLF',a.replace(b'\n',b'\r\n'))]:
        reject(label,select,HEADER+suffix,rows)
    producer = {GEN:sha(b'g'), NPOS:sha(b'n')}
    unchanged_producer(producer,producer,sha(HEADER))
    for key in producer:
        reject('stale identity producer ' + key, unchanged_producer, producer, {**producer,key:sha(b'other')}, sha(HEADER))
    reject('nonempty identity approval', unchanged_producer, producer, producer, sha(HEADER+a))
    g = Graph(100)
    g.call(10,30,15)
    g.linear(15,16)
    g.returns.extend([16,60])
    g.jump(30,35)
    g.jump(35,30)
    g.jump(40,60)
    g.jump(40,30)
    bits = g.returns_set()
    require(not bits[10] and bits[15] and bits[40] and 15 not in g.closure([10],bits) and 15 in g.closure([10],None), 'return cut')
    require(g.closure([40],bits) == {40,60,30,35}, 'switch no extra arm or fallthrough')
    reject('foreign arm',g.sealed,{60})
    reject('foreign resume',g.sealed,{15,16})
    g.jump(35,60)
    require(g.returns_set()[10], 'cyclic alternative RET')
    fake = b'case 0x10:\n// guest 0x10 size=5 ops=2 kind=stop\nreturn stop(0x10,"CALL","call-thunk"); // xyz\n'
    reject('other refusal',remap_band,fake,{}, {16:(12,5,2,b'CALL',b'call',20)})
    frames = {p:(600,p+5) for p in range(10,170,10)}
    raw = b''.join(f'{{{p:#x},{t:#x},{q:#x},FrameAction::open,4,0xc,0xd}},\n'.encode() for p,(t,q) in frames.items())
    reject('new frame target',edge_rows,raw,frames,{200:(600,205)})
    reject('resume offcut',edge_rows,raw,frames,{200:(610,204)})
    reject('replaced existing call',edge_rows,raw,frames,{10:(610,15)})
    reject('edge ordering',edge_rows,b''.join(reversed(raw.splitlines(keepends=True))),frames,{})
    reject('off-body branch',remap_band,b'case 0x10:\n// guest 0x10 size=2 ops=1 kind=branch\nreturn branch(0x4,0x12,0x12,op_test());\n',{},
           {16:(12,2,1,b'JMP',b'branch',18)})
    return {'accepted_synthetic': ['empty', 'proper subset','return cut','switch vector','cyclic return'], 'denied_synthetic': denials}


def cli():
    parser = argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    for name in ('root','baseline','approved','post','owners'):
        parser.add_argument('--'+name,type=Path,required=name not in ('post','owners'))
    for name in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha','generator-sha'):
        parser.add_argument('--'+name,required=name not in ('owners-sha','generator-sha'))
    a = parser.parse_args()
    require((a.post is not None) == (a.owners is not None) == (a.owners_sha is not None) and
            (a.generator_sha is None or a.post is not None), 'post flag bundle')
    return verify(a)


if __name__ == '__main__':
    try:
        result = controls() if sys.argv[1:] == ['--controls'] else cli()
    except (ValueError, KeyError, OSError, IndexError, StopIteration, struct.error) as exc:
        sys.exit('REFUSED: ' + str(exc))
    print(json.dumps(result, sort_keys=True, indent=2))
