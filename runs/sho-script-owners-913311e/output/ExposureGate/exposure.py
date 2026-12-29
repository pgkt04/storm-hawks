"""Read-only W22 owner exposure comparison; never admission, execution or a body proof.

Census uses maximal contiguous unowned envelopes cut at other W1 starts. --proposed
uses only the independently reviewed intervals. In postflight only receipt-accepted
owners can change the generated tables. Also run the independent W13 method_gate.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict, deque
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

RUN = Path('runs')
W1 = RUN / 'sho-wave1-913311e/output/EngineTypes'
W17 = RUN / 'sho-shutdown-913311e/export/functions.tsv'
W20 = RUN / 'sho-window-contracts-913311e'
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
INDEX = '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e'
OWNER = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
SITES = '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7'
LAYOUT = 'af35c9a983f55519ae2cfa4eaad50f94ad2fd9c78b0c6ee70eb993f705e3ba43'
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
TABLES = {
    'members': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    'protocols': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
    'types': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    'slots': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
}
FIXED = ('gaps.tsv', 'unlisted.bin', 'image_data.cpp', 'image_data.json',
         'guest_command.hpp', 'observed_header_fields.hpp', 'vfs_bootstrap_catalog.hpp')
SITE_HEADER = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
ROOT_HEADER = 'entry\tend_exclusive\trole\twitness\towner\n'
FUNCTIONS = 'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
SPECIAL = {'service', 'initializer', 'bind', 'invoke', 'data'}
BASE, LOW, HIGH = 0x400000, 0x401000, 0x8a37f7
H = r'0x[0-9a-f]+'
BLOCK = re.compile(r'\{('+H+'),('+H+'),('+H+r'),&((?:fn|part|orphan)_([0-9a-f]{8}))\},')
EDGE = re.compile(r'\{('+H+'),('+H+'),('+H+r')((?:,FrameAction::(?:open|close),\d+,'+H+','+H+r')?)\},')


def need(ok, why):
    if not ok:
        raise ValueError(why)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, digest):
    raw = path.read_bytes()
    need(sha(raw) == digest, 'digest mismatch: '+str(path))
    return raw


def tab(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8'), newline=''), delimiter='\t')


def num(s):
    return int(s, 16) if s else 0


def canon(s):
    n = num(s)
    need(n > 0 and s == hex(n), 'noncanonical address: '+s)
    return n


def functions(raw, generated=False):
    lines = raw.decode('utf-8').splitlines()
    need(lines[0] == FUNCTIONS + ('\tinstructions\tops\tstops' if generated else ''), 'functions header')
    out, counts = {}, {}
    for line in lines[1:]:
        row = line.split('\t'); a = num(row[0])
        need(len(row) == (9 if generated else 6) and row[2] in ('0', '1') and a not in out, 'bad owner row')
        out[a] = tuple(row[:6])
        if generated:
            counts[a] = tuple(map(int, row[6:]))
    return out, counts


def source_tuples():
    data = {k: pinned(W1/(k+'.tsv'), v) for k, v in TABLES.items()}
    out = defaultdict(set)
    for row in tab(data['members']):
        for role in ('getter', 'setter'):
            out[num(row[role+'_va'])].add((num(row[role+'_literal_va']), num(row['writer_va']), role))
    for row in tab(data['protocols']):
        out[num(row['target_va'])].add((num(row['cell_va']), num(row['type_va']), 'protocol'))
    return dict(out)


def proposal(raw, sources):
    text = raw.decode('ascii')
    need(text.startswith(ROOT_HEADER) and text.endswith('\n') and '\r' not in text, 'proposal header or LF')
    spans = {}; prev = LOW
    for line in text[len(ROOT_HEADER):-1].split('\n') if text != ROOT_HEADER else ():
        start, end, role, witness, origin = line.split('\t')
        a, z = canon(start), canon(end)
        need(prev <= a < z <= HIGH, 'proposal order, duplicate or overlap at '+start)
        need((canon(witness), canon(origin), role) in sources.get(a, ()), 'non-W1 witness at '+start)
        spans[a] = z; prev = z
    return spans


def lookup(spans):
    starts = sorted(spans)
    def home(pc):
        i = bisect_right(starts, pc)-1
        return starts[i] if i >= 0 and pc < spans[starts[i]] else 0
    return home


class PE:
    # Same inert address surveys as W17 ExitEdges; no code interpretation.
    def __init__(self, raw):
        self.raw = raw
        hdr = self.unpack(60, 'I')[0]; opt = hdr+24
        self.config = BASE+self.unpack(opt+96+8*10, 'I')[0]
        secs = opt+self.unpack(hdr+20, 'H')[0]
        self.sections = {}
        for i in range(self.unpack(hdr+6, 'H')[0]):
            name, vs, rva, size, pos = self.unpack(secs+40*i, '8sIIII')
            self.sections[name.rstrip(b'\0').decode('ascii')] = BASE+rva, min(vs, size), pos

    def unpack(self, pos, fmt):
        return struct.unpack_from('<'+fmt, self.raw, pos)

    def words(self, va, n):
        for lo, size, offset in self.sections.values():
            if lo <= va and va+4*n <= lo+size:
                return self.unpack(offset+va-lo, str(n)+'I')
        raise ValueError(f'{va:#x}: outside initialized image')

    def handlers(self, edges):
        out = defaultdict(set)
        def record(va, kind):
            if LOW <= va < HIGH:
                out[va].add(kind)
        need(self.words(self.config, 1)[0] >= 72, 'short load config')
        table, count = self.words(self.config+64, 2)
        for rva in self.words(table, count):
            record(BASE+rva, 'SafeSEH')
        lo, size, pos = self.sections['.text']
        self.installers = {}
        pattern = re.compile(rb'\x68(....)\x64\xa1\0\0\0\0', re.S)
        for m in pattern.finditer(self.raw, pos, pos+size):
            handler = int.from_bytes(m[1], 'little')
            record(handler, 'FS-install')
            if LOW <= handler < HIGH:
                self.installers[lo+m.start()-pos] = handler
        start, length, _ = self.sections['.rdata']
        for i, magic in enumerate(self.words(start, length//4)):
            if 0x19930520 <= magic <= 0x19930522:
                n, unwind, tries, blocks = self.words(start+4*i+4, 4)
                for j in range(n):
                    record(self.words(unwind+8*j+4, 1)[0], 'unwind')
                for j in range(tries):
                    catches, first = self.words(blocks+20*j+12, 2)
                    for k in range(catches):
                        record(self.words(first+16*k+12, 1)[0], 'catch')
        # An inline EH4 installer has no call to the frame-opening helper.
        inline = re.compile(rb'\x6a\xfe\x68(....)\x68....\x64\xa1\0\0\0\0', re.S)
        scopes = {int.from_bytes(m[1], 'little') for m in inline.finditer(self.raw, pos, pos+size)}
        for pc, (_, _, frame) in edges.items():
            if frame.startswith(',FrameAction::open,'):
                need(lo+5 <= pc < lo+size and self.raw[pos+pc-5-lo] == 0x68, 'scope push')
                scopes.add(self.words(pc-4, 1)[0])
        need(len(scopes) == 9, 'scope table coverage')
        self.scope_count = len(scopes)
        for scope in sorted(scopes):
            first = scope+16; j = 0
            while True:
                level, filt, body = self.words(first+12*j, 3)
                if not ((level == 0xfffffffe or level < j) and LOW <= body < HIGH and (not filt or LOW <= filt < HIGH)):
                    break
                record(filt, 'scope'); record(body, 'scope'); j += 1
            need(j, 'empty scope table')
        need(len(out) == 23116 and sum('scope' in roles for roles in out.values()) == 16, 'handler census')
        return out

    def aliases(self, spans, sources, home):
        # Look at overlapping *unaligned* words too. W1 literals are aliases only at
        # their exact operand/cell; an equal word elsewhere is not a free pass.
        extra = defaultdict(list)
        if not spans:
            return extra
        expected = {(w if role == 'protocol' else w+1, a) for a in spans for w, _, role in sources[a]}
        halves = {h.to_bytes(2, 'little') for a, z in spans.items() for h in range(a >> 16, ((z-1) >> 16)+1)}
        pattern = re.compile(rb'(?=(..(?:'+b'|'.join(re.escape(h) for h in sorted(halves))+rb')))', re.S)
        for name, (lo, size, pos) in self.sections.items():
            for m in pattern.finditer(self.raw, pos, pos+size):
                target = int.from_bytes(m[1], 'little'); a = home(target)
                if not a:
                    continue
                at = lo+m.start()-pos
                if (at, target) in expected:
                    expected.remove((at, target))
                else:
                    extra[a].append([name, hex(at), hex(target)])
        need(not expected, 'missing W1 literal/cell in PE')
        return extra


class Program:
    def __init__(self, raw):
        text = raw.decode('ascii')
        marker = 'static constinit const Block blocks[] = {\n'
        prefix, rest = text.split(marker)
        self.storage, sep, declarations = prefix.partition('Transfer ')
        need(sep, 'missing dispatch declarations')
        decl = iter((sep+declarations).splitlines())
        body, tail = rest.split('};\nstatic constinit const std::array<CallEdge,')
        self.blocks = []; self.starts = []; end = 0
        for line in body.splitlines():
            m = BLOCK.fullmatch(line); need(m, 'dispatch block syntax')
            a, z, owner = map(num, m.groups()[:3])
            tag = 'orphan' if not owner else 'fn' if a == owner else 'part'
            need(end <= a < z and m[4] == f'{tag}_{a:08x}' and next(decl, '') == f'Transfer {m[4]}(Client&,u32);', 'dispatch order, symbol or declaration')
            self.blocks.append((a, z, owner)); self.starts.append(a); end = z
        need(next(decl, None) is None, 'extra declaration')
        count, tail = tail.split('> edges{{\n')
        body, self.suffix = tail.split('}};\n')
        self.edges = {}; last = 0
        for line in body.splitlines():
            m = EDGE.fullmatch(line); need(m, 'call edge syntax')
            pc, target, resume = map(num, m.groups()[:3])
            need(pc > last, 'duplicate or unsorted call edges')
            self.edges[pc] = (target, resume, m[4]); last = pc
        need(str(len(self.edges)) == count, 'call edge count')

    def owner(self, pc):
        i = bisect_right(self.starts, pc)-1
        return self.blocks[i][2] if i >= 0 and pc < self.blocks[i][1] else 0


class Ledger:
    def __init__(self, path, owner_sha, manifest_sha=None):
        raw = (path/'generated.json').read_bytes()
        if manifest_sha:
            need(sha(raw) == manifest_sha, 'W20 generated manifest')
        manifest = json.loads(raw); refs = manifest['inputs']
        for k, h in [('client', IMAGE_SHA), ('functions', owner_sha), ('policy', POLICY), ('listing', LISTING)]:
            need(refs[k] == h, 'manifest input: '+k)
        self.pins = manifest['files']
        def load(name):
            return pinned(path/name, self.pins[name])
        self.sites = load('sites.tsv')
        self.func, self.counts = functions(load('functions.tsv'), True)
        self.program = Program(load('program.cpp'))
        self.services = {}
        for row in tab(load('services.tsv')):
            pc = canon(row['va'])
            need(pc not in self.services and row['service'] and '!' in row['import'], 'duplicate or malformed service')
            self.services[pc] = row['service'], row['import']
        for name in FIXED:
            with (path/name).open('rb') as f:
                need(hashlib.file_digest(f, 'sha256').hexdigest() == self.pins[name], 'invariant digest: '+name)

    def lines(self):
        stream = io.BytesIO(self.sites)
        need(stream.readline() == SITE_HEADER.encode('ascii'), 'site header')
        return stream


def check_later(base, later, expected):
    need(later.pins['sites.tsv'] == expected, 'explicit baseline SHA')
    need(base.func == later.func and base.program.blocks == later.program.blocks, 'later baseline owner map')
    need(base.program.suffix == later.program.suffix, 'later baseline entry')
    for name in FIXED:
        need(later.pins[name] == base.pins[name], 'later baseline invariant: '+name)
    other = later.lines()
    for line in base.lines():
        new = other.readline()
        if line != new:
            a, b = line.split(b'\t'), new.split(b'\t')
            need(len(b) == 8 and a[:5] == b[:5] and a[6] == b[6], 'later baseline changed listing, owner or target: '+a[0].decode())
    need(not other.readline(), 'later baseline surplus sites')


def closures(reverse, seeds):
    # One shortest owner-level witness per endpoint class, not feasible paths.
    result = {}
    for role, terminals in seeds.items():
        routes = {w: [end] for w, end in terminals.items() if w}
        queue = deque(sorted(routes))
        while queue:
            dst = queue.popleft()
            for src, (pc, t) in reverse.get(dst, {}).items():
                if src not in routes:
                    routes[src] = [[hex(pc), hex(t)], *routes[dst]]; queue.append(src)
        result[role] = routes
    return result


def scan(base, sources, policy, evidence, handlers, installers):
    program = base.program
    rows = {}; envelopes = {}; witnesses = {}; prior = {}; targets = []; imports = {}
    watched = {w for items in sources.values() for w, _, role in items if role != 'protocol'}
    reverse = defaultdict(dict); seeds = defaultdict(dict); gated = set(); checkpoints = set()
    kinds = Counter(); previous = None; last = LOW; root = 0
    blocks = iter(program.blocks); block = next(blocks, None); cursor = 0
    for line in base.lines():
        v, n, ops, o, m, k, t, why = line.decode('ascii').removesuffix('\n').split('\t')
        pc, size, owner, target = num(v), int(n), num(o), num(t); end = pc+size
        if not block or (cursor or block[0]) != pc or block[2] != owner or end > block[1] or size <= 0:
            raise ValueError('baseline dispatch mismatch at '+v)
        cursor = end
        if end == block[1]:
            block = next(blocks, None); cursor = 0
        kinds[k] += 1
        if pc != last or owner:
            root = 0
        if pc in sources and not owner:
            root = pc
            if previous and last == pc and previous[1] not in ('RET', 'JMP'):
                prior[root] = previous
        if root:
            envelopes[root] = end
            rows[pc] = (size, int(ops), m, k, target, why)
        if pc in watched:
            witnesses[pc] = (owner, m, size, k)
        if target:
            targets.append((pc, owner, target, m, k))
        if k in ('call', 'initializer'):
            need(pc in program.edges and program.edges[pc][:2] == (target, end), 'call edge mismatch: '+v)
            if program.edges[pc][2]:
                seeds['typed-frame'].setdefault(owner, [v, program.edges[pc][2]])
        if k == 'stop' and (m == 'CALL' or m.startswith('J')):
            seeds['stopped-transfer'].setdefault(owner, [v, m, why])
        if k == 'stop' and why.startswith('import:'):
            imports[pc] = why[7:]
        if pc in policy:
            need(k == 'stop' and why == 'offline:'+policy[pc], 'policy stop mismatch: '+v)
            checkpoints.add(pc); seeds['checkpoint'].setdefault(owner, [v, why])
            if target:
                gated.add(target)
        if k in SPECIAL:
            if k == 'service':
                need(pc in base.services, 'missing service: '+v)
            seeds[k].setdefault(owner, [v, k, *base.services.get(pc, ())])
        if owner and target and k in ('branch', 'call', 'initializer'):
            dst = program.owner(target)
            need(dst in base.func, 'owned transfer to non-owner: '+v)
            if dst != owner:
                reverse[dst].setdefault(owner, (pc, target))
        previous = [v, m, k]; last = end
    need(block is None and not cursor, 'surplus baseline dispatch block')
    need(len(envelopes) == 688 and sum(map(len, (sources[a] for a in envelopes))) == 966, 'W1 ownerless cohort')
    need(checkpoints == policy.keys() and len(program.edges) == kinds['call']+kinds['initializer'] and len(base.services) == kinds['service'], 'checkpoint, edge or service count')
    for a in envelopes:
        for w, origin, role in sources[a]:
            if role != 'protocol':
                need(witnesses.get(w) == (origin, 'MOV', 5, 'native'), f'property witness {w:#x} at wrong instruction or owner')
    for pc, labels in handlers.items():
        seeds['handler'].setdefault(program.owner(pc), [hex(pc), *sorted(labels)])
    for pc, destination in installers.items():
        seeds['installer'].setdefault(program.owner(pc), [hex(pc), 'FS-install', hex(destination)])
    for pc in sorted(evidence):
        seeds['checkpoint-evidence'].setdefault(program.owner(pc), [hex(pc), 'denied-site evidence'])
    for pc in sorted(gated):
        seeds['checkpoint-callee'].setdefault(program.owner(pc), [hex(pc), 'denied site target'])
    seeds['registration'][0x694c8c] = ['0x694c8c', 'CRT registration']
    routes = closures(reverse, seeds)
    summary = dict(kinds=kinds, ownerless_W1=len(envelopes), handlers=len(handlers),
                   installer_owners=len(seeds['installer'].keys()-{0}), checkpoint_evidence=len(evidence),
                   handler_roles=Counter(r for roles in handlers.values() for r in roles),
                   checkpoints=len(policy), checkpoint_callees=len(gated),
                   existing_owners_reaching={k: len(v) for k, v in routes.items()})
    return rows, envelopes, prior, targets, imports, gated, routes, summary, reverse


def clear_closures(destinations, reverse):
    # Give Main the entire owner set behind each unflagged destination. Retain
    # one witness per owner adjacency; this graph says nothing about feasibility.
    out = {}; forward = defaultdict(dict)
    if destinations:
        for dst, refs in reverse.items():
            for src, edge in refs.items():
                forward[src][dst] = edge
    for first in sorted(destinations):
        visited = {first}; queue = [first]; edges = []
        while queue:
            src = queue.pop()
            for dst, (pc, target) in forward.get(src, {}).items():
                edges.append([hex(pc), hex(target)])
                if dst not in visited:
                    visited.add(dst); queue.append(dst)
        out[hex(first)] = dict(owners=list(map(hex, sorted(visited))), links=edges)
    return out


def inspect(base, pe, sources, policy, evidence, proposed):
    handlers = pe.handlers(base.program.edges)
    rows, envelopes, prior, targets, imports, gated, routes, summary, reverse = scan(
        base, sources, policy, evidence, handlers, pe.installers)
    summary['scope_tables'] = pe.scope_count
    spans = envelopes if proposed is None else proposed
    for a, z in spans.items():
        need(a in envelopes and z <= envelopes[a], f'{a:#x}: not a contiguous unowned interval, or overlaps another W1 root')
    home = lookup(spans); literals = pe.aliases(spans, sources, home)
    arrivals = defaultdict(list); protected = defaultdict(list)
    for pc, owner, target, m, k in targets:
        a = home(target)
        if a and home(pc) != a:
            arrivals[a].append([hex(pc), hex(owner), m, k, hex(target)])
    for pc in sorted(handlers.keys() | pe.installers.keys() | policy.keys() | evidence | gated):
        if a := home(pc):
            protected[a].append(dict(address=hex(pc), roles=sorted(handlers.get(pc, ())),
                                     installer=pc in pe.installers, checkpoint=policy.get(pc),
                                     checkpoint_callee=pc in gated, evidence=pc in evidence))
    bound = {name for _, name in base.services.values()}
    records = {}; findings = {}; clear = set()
    for a, z in spans.items():
        issues = set(); exits = []; blocked = []; pc = a; count = 0
        for present, why in [(literals[a], 'extra-address-word'), (arrivals[a], 'external-arrival'),
                             (prior.get(a), 'adjacent-fallthrough'), (protected[a], 'protected-address')]:
            if present:
                issues.add(why)
        while pc < z:
            size, _, m, k, target, why = rows[pc]; nxt = pc+size; count += 1
            need(nxt <= z, f'{pc:#x}: partial instruction')
            if k in SPECIAL:
                issues.add('sensitive-kind:'+k)
            if k == 'stop' and why.startswith('import:'):
                name = why[7:]
            else:
                name = imports.get(target) if why == 'call-thunk' else None
            if name in bound:
                issues.add('bound-import-stop')
            if target and (home(target) != a or m == 'CALL'):
                owner = base.program.owner(target)
                hits = {role: r[owner] for role, r in routes.items() if owner in r}
                if target in handlers or target in gated or target in policy:
                    issues.add('protected-destination')
                issues.update('existing-owner-route:'+role for role in hits)
                eligible = owner == target and target in base.func and base.func[target][2] == '0'
                shape = m == 'CALL' and why == 'call-unowned-resume' and nxt < z
                if k != 'stop' or not eligible or not shape:
                    issues.add('unreviewed-transfer')
                exits.append(dict(site=hex(pc), form=m, target=hex(target), kind=k, reason=why,
                                  owner=hex(owner), routes=hits, import_name=name))
            elif k == 'branch' and m.startswith('J') and target in rows and home(target) == a:
                pass
            elif k not in ('native', 'ret') or target or m in ('CALL', 'JMP'):
                blocked.append([hex(pc), m, k, why]); issues.add('residual-stop-or-transfer')
            if nxt == z and (m, k) != ('RET', 'ret'):
                issues.add('open-boundary')
            pc = nxt
        records[hex(a)] = dict(end=hex(z), rows=count, witnesses=len(sources[a]),
                               extra_words=literals[a], arrivals=arrivals[a], previous=prior.get(a),
                               protected=protected[a], blocked=blocked, transfers=exits)
        if issues:
            findings[hex(a)] = sorted(issues)
        else:
            clear.update(num(edge['owner']) for edge in exits)
    summary['clear_destination_closures'] = clear_closures(clear, reverse)
    summary.update(screened=len(spans), rows=sum(r['rows'] for r in records.values()),
                   bytes=sum(z-a for a, z in spans.items()), held=len(findings),
                   by_rule=Counter(rule for rules in findings.values() for rule in rules))
    return records, findings, summary, rows


def accepted_plan(base, exported, proposed, rows):
    # Reconstruct the sole allowed map and site differences from the actual export,
    # not from receipt assertions or the full proposal. No fresh-to-fresh links.
    for a, old in base.func.items():
        if exported.get(a) != old:
            raise ValueError(f'changed/removed existing owner {a:#x}')
    fresh = exported.keys() - base.func.keys()
    need(fresh <= proposed.keys(), 'unproposed new owner')
    spans = {a: proposed[a] for a in sorted(fresh)}
    delta = hashlib.sha256(b'va\tsize\towner\n')
    changes = {}; calls = {}; counts = {}; kinds = Counter(); stops = Counter()
    for a, z in spans.items():
        _, name, thunk, source, size, body = exported[a]
        need(name.strip() and source.strip() and thunk == '0' and int(size) == z-a and
             body == f'{a:08x}-{z-1:08x}', f'{a:#x}: fresh thunk, range or size')
        pc = a; n = op_count = stop_count = 0
        while pc < z:
            width, ops, form, k, target, why = rows[pc]
            nxt = pc+width; n += 1; op_count += ops; kinds[k] += 1
            delta.update(f'{pc:#x}\t{width}\t{a:#x}\n'.encode('ascii'))
            if k == 'stop':
                stops[why.partition(':')[0]] += 1
            if (form == 'CALL' and k == 'stop' and why == 'call-unowned-resume' and nxt < z
                    and target in base.func and base.func[target][2] == '0'):
                calls[pc] = (target, nxt, '')
                k, why = 'call', ''
            changes[pc] = (a, k, why)
            stop_count += k == 'stop'; pc = nxt
        counts[a] = (n, op_count, stop_count)
    facts = dict(old_owners=len(base.func), old_thunks=sum(r[2]=='1' for r in base.func.values()),
                 proposed_entries=len(proposed), added_owners=len(spans),
                 added_entries=[hex(a) for a in spans],
                 skipped_entries=[hex(a) for a in sorted(proposed.keys()-fresh)],
                 added_bounds_exclusive={hex(a): hex(z) for a, z in spans.items()},
                 added_sites=len(changes), added_body_bytes=sum(z-a for a, z in spans.items()),
                 added_baseline_kinds=dict(kinds), added_baseline_stop_classes=dict(stops),
                 expected_owner_delta_sha256=delta.hexdigest())
    return facts, changes, calls, counts


def verify_receipt(receipt, facts, pins, listed):
    required = dict(status='PASS_OWNER_METADATA_ONLY', authorization='none', sha256=pins,
                    baseline_layout_sha256=LAYOUT, listed_sites=listed, **facts)
    for field, value in required.items():
        need(receipt.get(field) == value, 'MetadataJoin receipt mismatch: '+field)


def compare_tables(base, new, calls):
    before, after = base.program, new.program
    need(before.suffix == after.suffix, 'client entry or program suffix changed')
    need(before.storage == after.storage, 'storage service rules changed')
    for pc, binding in base.services.items():
        if new.services.get(pc) != binding:
            raise ValueError(f'removed/changed service at {pc:#x}')
    extra = new.services.keys() - base.services.keys()
    if extra:
        raise ValueError(f'new service at {min(extra):#x}')
    need(new.pins['services.tsv'] == base.pins['services.tsv'], 'service ledger bytes changed')
    for pc, edge in before.edges.items():
        if after.edges.get(pc) != edge:
            raise ValueError(f'removed/changed call or typed frame at {pc:#x}')
    added = after.edges.keys() - before.edges.keys()
    if added != calls.keys():
        raise ValueError(f'unexpected/missing call at {min(added ^ calls.keys()):#x}')
    for pc, edge in calls.items():
        if after.edges[pc] != edge:
            raise ValueError(f'wrong target, resume or new frame at {pc:#x}')
    return dict(service_rows=len(new.services), service_diff=[], old_calls=len(before.edges),
                new_calls=len(after.edges), frames=sum(bool(e[2]) for e in before.edges.values()),
                removed_calls=[], changed_calls=[],
                added_calls=[[hex(pc), hex(t), hex(resume)] for pc, (t, resume, _) in calls.items()])


def compare_sites(base, new, changes):
    # Require complete block tiling (not merely containment of every row).
    blocks = iter(new.program.blocks); block = next(blocks, None); cursor = seen = 0
    candidate = new.lines()
    for line in base.lines():
        new_line = candidate.readline()
        parts = line.split(b'\t'); pc = num(parts[0]); end = pc+int(parts[1])
        if pc in changes:
            owner, k, why = changes[pc]; seen += 1
            parts[3] = hex(owner).encode('ascii'); parts[5] = k.encode('ascii')
            parts[7] = why.encode('ascii')+b'\n'
            line = b'\t'.join(parts)
        else:
            owner = num(parts[3])
        if line != new_line:
            raise ValueError(f'{pc:#x}: site delta outside the accepted plan')
        if not block or (cursor or block[0]) != pc or block[2] != owner or end > block[1]:
            raise ValueError(f'{pc:#x}: dispatch hole, overlap or wrong owner')
        cursor = end
        if end == block[1]:
            block = next(blocks, None); cursor = 0
    need(not candidate.readline() and block is None and not cursor and seen == len(changes), 'surplus blocks/sites or missed owner changes')


def postflight(args, base, proposed, rows, findings):
    raw = args.owners.read_bytes(); owner_sha = sha(raw)
    exported, _ = functions(raw)
    facts, changes, calls, counts = accepted_plan(base, exported, proposed, rows)
    pins = dict(old=OWNER, new=owner_sha, proposed=args.proposal_sha256, sites=base.pins['sites.tsv'], **TABLES)
    verify_receipt(json.loads(args.owner_receipt.read_bytes()), facts, pins, base.sites.count(b'\n')-1)
    candidate = Ledger(args.candidate, owner_sha)
    need(exported == candidate.func, 'candidate function table differs from new export')
    for a, actual in candidate.counts.items():
        if actual != (counts[a] if a in counts else base.counts[a]):
            raise ValueError(f'{a:#x}: function instruction/op/stop totals changed')
    for name in FIXED:
        need(candidate.pins[name] == base.pins[name], 'changed invariant: '+name)
    table_diff = compare_tables(base, candidate, calls)
    compare_sites(base, candidate, changes)
    return dict(owners_sha256=owner_sha, sites_sha256=candidate.pins['sites.tsv'],
                accepted=facts['added_entries'], skipped=facts['skipped_entries'],
                newly_owned_rows=len(changes), owner_delta_sha256=facts['expected_owner_delta_sha256'],
                tables=table_diff, findings={a: findings[a] for a in facts['added_entries'] if a in findings})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('baseline', 'proposed', 'candidate', 'owners', 'owner-receipt'):
        parser.add_argument('--'+key, type=Path)
    parser.add_argument('--proposal-sha256'); parser.add_argument('--baseline-sha')
    args = parser.parse_args()
    need(bool(args.baseline) == bool(args.baseline_sha), '--baseline and --baseline-sha must be paired')
    need(bool(args.proposed) == bool(args.proposal_sha256), '--proposed and --proposal-sha256 must be paired')
    post = (args.candidate, args.owners, args.owner_receipt)
    need(not any(post) or all(post) and args.proposed, 'postflight requires --proposed, --candidate, --owners and --owner-receipt')
    sources = source_tuples()
    proposed = proposal(pinned(args.proposed, args.proposal_sha256), sources) if args.proposed else None
    index = json.loads(pinned(W20/'INDEX.json', INDEX))
    baseline = Ledger(W20/'generated', OWNER, index['integrity']['generated/generated.json'])
    need(baseline.pins['sites.tsv'] == SITES and baseline.func == functions(pinned(W17, OWNER))[0], 'W17/W20 owner join')
    if args.baseline:
        later = Ledger(args.baseline, OWNER)
        check_later(baseline, later, args.baseline_sha)
        baseline = later
    raw = (W20/'source/tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n', b'\n')
    need(sha(raw) == POLICY, 'checkpoint digest')
    denied = [r for r in tab(raw) if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')]
    policy = {num(r['primary_va']): r['id'] for r in denied}
    evidence = {num(v) for r in denied for v in r['additional_evidence_vas'].split() if v != '-'}
    pe = PE(pinned(IMAGE, IMAGE_SHA))
    records, findings, summary, rows = inspect(baseline, pe, sources, policy, evidence, proposed)
    out = dict(approval=False, authorization='none', mode='preflight' if args.proposed else 'census-not-extents',
               sites_sha256=baseline.pins['sites.tsv'], proposal_sha256=args.proposal_sha256,
               summary=summary, records=records, findings=findings)
    if args.candidate:
        out['mode'] = 'postflight'
        out['candidate'] = postflight(args, baseline, proposed, rows, findings)
        out['proposal_findings'] = findings
        out['findings'] = findings = out['candidate']['findings']
    out['status'] = 'inventory' if proposed is None else 'hazards' if findings else 'no-listed-hazard'
    print(json.dumps(out, indent=1, sort_keys=True))
    return int(proposed is not None and bool(findings))


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (ValueError, OSError, KeyError, IndexError, struct.error, TypeError, AttributeError) as exc:
        print(json.dumps({'status': 'refused', 'error': str(exc), 'approval': False, 'authorization': 'none'}))
        sys.exit(2)
