"""Static W25 exposure ledger, not an issuer. Only compare source, site, byte and graph facts."""
from __future__ import annotations

import argparse
from array import array
from bisect import bisect_left
from collections import Counter, deque
from dataclasses import dataclass, field
import csv
from functools import cache
from hashlib import file_digest, sha256
import io
import json
from pathlib import Path
import re
import struct
from typing import NamedTuple

INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
W18 = '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'
W25 = 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
CHECKPOINTS = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
FAMILIES = {0x694fc6: (0x8a46a0, 'release_new', 'MSVCR80.dll!??3@YAXPAX@Z'),
            0x69501a: (0x8a4658, 'release_array', 'MSVCR80.dll!??_V@YAXPAX@Z')}
HELD = {0x62216d, 0x65a235, 0x62310a, 0x5a744b, 0x6a3f34, 0x6a3f3f, 0x621368}
HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup'
APPEND = (0x6237e6, 0x623572, 0x62212f)
WIN = (0x694e24,)
ABSOLUTE = {pc: WIN for pc in (0x4014fb, 0x401531, 0x4015e8, 0x4016c4)}
ABSOLUTE.update({pc: WIN + (0x401600,) for pc in (0x42b3c5, 0x42b3cb)})
SLASH = {0x623e3e, 0x623e4f}
SUFFIX = {0x403739: (0x404085, 0x404e56), 0x404204: (0x404880,), 0x7b2495: (0x622119,)}
NONEMPTY = {0x401212, 0x40349a}
GUARDS = ABSOLUTE.keys() | SLASH | SUFFIX.keys() | NONEMPTY | {0x7b2822, 0x68b5d2}
CALLERS = {
    0x404085: (0x403f70, 0x403570), 0x404e56: (0x404e00, 0x403570),
    0x404880: (0x4046d0, 0x404190), 0x622119: (0x622070, 0x7b2480),
    0x6237e6: (0x6236e0, 0x6234c0), 0x623572: (0x6234c0, 0x622070),
    0x62212f: (0x622070, 0x7b2800), 0x694e24: (0x694ce9, 0x4014b0),
    0x401600: (0x4014b0, 0x42b310), 0x401611: (0x4014b0, 0x42f170),
    0x88f112: (0x88f100, 0x623e00), 0x42f1a3: (0x42f170, 0x623e00),
}
C_CALL, C_FIRST, C_SECOND = 0x694d78, 0x694ec8, 0x6958aa
C_RET = {C_FIRST: 0x694fa9, C_SECOND: 0x6958b6}
CONDITIONAL = frozenset('''JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB
 JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE
 MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ'''.split())


def require(test, why):
    if not test:
        raise ValueError(why)


def pinned(path, digest):
    raw = path.read_bytes()
    require(sha256(raw).hexdigest() == digest, f'SHA-256 mismatch: {path}')
    return raw


def records(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8-sig')), delimiter='\t')


def literal_image(data):
    """Only the pinned image's .text and .rdata are addressable, not mapped or invoked."""
    nt, = struct.unpack_from('<I', data, 60)
    count, = struct.unpack_from('<H', data, nt + 6)
    opt, = struct.unpack_from('<H', data, nt + 20)
    base, = struct.unpack_from('<I', data, nt + 52)
    entry, = struct.unpack_from('<I', data, nt + 40)
    require(data[nt:nt+4] == b'PE\0\0' and base + entry == 0x694faa, 'PE entry')
    spans = []
    for i in range(count):
        name, extent, rva, size, offset = struct.unpack_from('<8sIIII', data, nt + 24 + opt + 40*i)
        if name.rstrip(b'\0') in (b'.text', b'.rdata'):
            spans.append((base+rva, base+rva+min(extent, size), offset))

    def raw(pc, n):
        for lo, hi, off in spans:
            if lo <= pc and pc+n <= hi:
                return data[off+pc-lo:off+pc-lo+n]
        raise ValueError(f'no raw span {pc:#x}+{n}')
    return raw


class Site(NamedTuple):
    size: int
    owner: int
    name: str
    kind: str
    target: int = 0
    reason: str = ''


class Sites:
    def __init__(self, data):
        self.data = data
        self.offset = array('I', [0]) * (0x8a4000 - 0x401000)
        for item in re.finditer(rb'(?m)^0x([a-f0-9]{6})\t', data):
            self.offset[int(item[1], 16)-0x401000] = item.start()

    @cache
    def get(self, pc):
        if not 0x401000 <= pc < 0x8a4000:
            return None
        start = self.offset[pc-0x401000]
        if not start:
            return None
        row = self.data[start:self.data.index(b'\n', start)].decode('ascii').split('\t')
        va, size, _, owner, name, kind, target, reason = row
        require(int(va, 16) == pc, 'site offset')
        return Site(int(size), int(owner or '0', 16), name, kind, int(target or '0', 16), reason)


def manifest(data, sites, raw, denied, prior):
    require(data.endswith(b'\n') and b'\r' not in data, 'manifest not LF')
    header, *lines = data[:-1].decode('ascii').split('\n')
    require(header == HEADER, 'manifest header')
    additions = {}
    previous = 0
    for line in lines:
        fields = line.split('\t')
        require(len(fields) == 9, 'manifest column count')
        pc, owner, resume, target, slot, push, cleanup = (int(fields[i], 16) for i in (0, 1, 2, 3, 4, 6, 8))
        require(pc > previous and pc not in HELD and pc not in prior and target in FAMILIES, f'held, prior, unsorted or wrong family {pc:#x}')
        previous = pc
        s, name, symbol = FAMILIES[target]
        require(fields == [hex(pc), hex(owner), hex(pc+5), hex(target), hex(s), name, hex(pc-1), '', hex(pc+5)], f'noncanonical tuple {pc:#x}')
        require(owner and not (denied & set(range(push, cleanup+3))), f'owner or policy {pc:#x}')
        require(sites.get(pc) == Site(5, owner, 'CALL', 'stop', target, 'call-thunk') and
                sites.get(push) == Site(1, owner, 'PUSH', 'native') and sites.get(resume) == Site(3, owner, 'ADD', 'native'), f'window {pc:#x}')
        require(raw(push, 1)[0] in (80, 81, 82, 83, 85, 86, 87) and
                raw(pc, 8) == b'\xe8' + struct.pack('<i', target-resume) + b'\x83\xc4\x04' and
                raw(target, 6) == b'\xff\x25' + struct.pack('<I', slot), f'call bytes {pc:#x}')
        additions[pc] = (name, symbol)
    return additions


def check_owners(raw, sites, selected):
    expected = {x: sites.get(pc).owner for pc in selected for x in range(pc-1, pc+8)}
    addresses = sorted(expected)
    claimed = set()
    for row in records(raw):
        owner = int(row['entry_va'], 16)
        for span in row['inclusive_ranges'].split(';'):
            start, end = (int(x, 16) for x in span.split('-'))
            i = bisect_left(addresses, start)
            while i < len(addresses) and addresses[i] <= end:
                x = addresses[i]
                require(x not in claimed and row['name'] == f'FUN_{owner:08x}' and row['thunk'] == '0', f'overlap, special or thunk {x:#x}')
                require(expected[x] == owner, f'owner {x:#x}')
                claimed.add(x)
                i += 1
    require(len(claimed) == len(addresses), 'unclaimed release bytes')


def compare_candidate(path, sites, services, selected):
    """Changing only CALL kind/reason and inserting the exact services must suffice."""
    digest = sha256()
    source = memoryview(sites.data)
    pos = 0
    for pc in selected:
        start = sites.offset[pc-0x401000]
        end = sites.data.index(b'\n', start)
        digest.update(source[pos:start])
        before = sites.data[start:end]
        digest.update(before.replace(b'\tstop\t', b'\tservice\t').removesuffix(b'call-thunk'))
        pos = end
    digest.update(source[pos:])
    with (path / 'sites.tsv').open('rb') as stream:
        require(digest.digest() == file_digest(stream, 'sha256').digest(), 'candidate site delta')
    merged = services | selected
    expected = 'va\tservice\timport\n' + ''.join(f'{pc:#x}\t{name}\t{imp}\n' for pc, (name, imp) in sorted(merged.items()))
    require((path / 'services.tsv').read_bytes() == expected.encode('ascii'), 'candidate service delta')
    return digest.hexdigest()


def context(chain, call):
    # A leading zero marks a longer prefix, never a caller. A further
    # call retains exactly the final three edges. Absolute-depth tests still work.
    return chain + (call,) if len(chain) < 3 else (0, *chain[-2:], call)


def guarded(pc, chain, pairs):
    if pc in ABSOLUTE:
        return chain == ABSOLUTE[pc]
    if pc in SLASH:
        return chain == WIN + (0x401611, 0x42f1a3) or chain[-1:] == (0x88f112,)
    if pc in SUFFIX:
        return bool(chain) and chain[-1] in SUFFIX[pc]
    if pc in NONEMPTY:
        return bool(chain)
    if pc == 0x7b2822:
        return chain[-3:] == APPEND
    if pc == 0x68b5d2:
        return chain[-2:] in pairs
    raise ValueError(f'unrecognized guard {pc:#x}')


@dataclass(eq=False, slots=True)
class Frame:
    entry: int
    chain: tuple
    seen: set = field(default_factory=set)
    blockers: dict = field(default_factory=dict)
    children: set = field(default_factory=set)
    waiting: list = field(default_factory=list)
    returns: bool = False


def solve(get, roots, denied, pairs, selected):
    """Least fixed point over matched CALL/RET summaries, not a step or value model.

    Only the predicates above observe ancestry. Calls share a summary when entry
    and these final edges coincide. Resumption always uses the dependent frame,
    not the summary's shortened suffix. Recursive cycles require a real RET path.
    """
    frames = {}
    work = deque()

    def schedule(frame, pc):
        if pc not in frame.seen:
            frame.seen.add(pc)
            work.append((frame, pc))

    def enter(entry, suffix):
        key = entry, suffix
        if key not in frames:
            require(get(entry) and get(entry).owner == entry, f'bad entry {entry:#x}')
            frames[key] = Frame(*key)
            schedule(frames[key], entry)
        return frames[key]

    def forward(parent, pc, dest, tail=False):
        row = get(dest)
        if not row:
            parent.blockers[pc] = 'unlisted'
        elif row.owner != get(pc).owner and not (tail and row.owner == dest):
            parent.blockers[pc] = 'cross-owner'
        else:
            schedule(parent, dest)

    def resume(parent, call):
        forward(parent, call, call + get(call).size)
        if call == C_CALL:
            # First C return can finish or expose the second callback under
            # the same helper frame. No result or entry branch is selected.
            second = enter(C_SECOND, context(parent.chain, C_CALL))
            parent.children.add(second)

    initial = {root: enter(root, ()) for root in roots}
    while work:
        frame, pc = work.popleft()
        r = get(pc)
        chain = frame.chain
        if pc in denied:
            frame.blockers[pc] = 'policy-' + denied[pc]
        elif r.kind == 'stop' and pc not in selected:
            frame.blockers[pc] = 'emitted-stop'
        elif r.kind == 'native' and r.name == 'RDTSC':
            frame.blockers[pc] = 'missing-cpu-feature'
        elif pc in GUARDS and not guarded(pc, chain, pairs):
            frame.blockers[pc] = 'missing-parent' if len(chain) < (2 if pc == 0x68b5d2 else 1) else 'wrong-parent'
        elif pc in selected or r.kind in ('service', 'native', 'bind', 'invoke', 'data'):
            forward(frame, pc, pc+r.size)
        elif r.kind == 'branch':
            require(r.target and (r.name in CONDITIONAL or r.name == 'JMP'), f'unknown branch {pc:#x}')
            forward(frame, pc, r.target, r.name == 'JMP')
            if r.name != 'JMP':
                forward(frame, pc, pc+r.size)
        elif r.kind in ('call', 'initializer'):
            if r.kind == 'initializer':
                require(pc == C_CALL and r.target == 0x695734 and r.size == 5, 'unreviewed initializer')
                target = C_FIRST
            else:
                target = r.target
            if not target or not get(target) or get(target).owner != target:
                frame.blockers[pc] = 'not-function-entry'
                continue
            child = enter(target, context(chain, pc))
            frame.children.add(child)
            if child.returns:
                resume(frame, pc)
            else:
                child.waiting.append((frame, pc))
        elif r.kind == 'ret':
            if chain[-1:] == (C_CALL,):
                require(C_RET.get(frame.entry) == pc and r.size == 1, 'wrong C callback return')
            if not frame.returns:
                frame.returns = True
                for parent, call in frame.waiting:
                    resume(parent, call)
                frame.waiting.clear()
        else:
            raise ValueError(f'unknown kind at {pc:#x}')
    return initial


def closure(first):
    visited = {first}
    pending = [first]
    while pending:
        current = pending.pop()
        for child in current.children:
            if child not in visited:
                pending.append(child)
                visited.add(child)
    return visited


def join(values):
    return ';'.join(hex(pc) if pc else '*' for pc in values)


def write_table(path, fields, rows):
    with path.open('w', encoding='ascii', newline='') as stream:
        writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
        writer.writerow(fields.split())
        writer.writerows(rows)


def native_audit(initial, archive, get, peer, out):
    # Expand frame summaries for the ten acyclic native control cases only.
    # Compare the published site AND the saved resume sequence, not just counts.
    active = []
    for root, sample in sorted(archive.items()):
        todo = [(initial[root], (), frozenset())]
        states = 0
        stops = set()
        while todo:
            frame, calls, ancestors = todo.pop()
            require(frame not in ancestors, 'recursive native control')
            states += len(frame.seen)
            for pc, why in frame.blockers.items():
                resumes = tuple(c+get(c).size for c in calls)
                stops.add((pc, why, resumes))
                if root in (0x4014b0, 0x42b310, 0x42f170):
                    cause = get(pc).reason if why == 'emitted-stop' else why
                    active.append((root, pc, cause, calls, resumes))
            for child in frame.children:
                todo.append((child, calls+(child.chain[-1],), ancestors | {frame}))
        archived = {(int(event['va'], 16), event['cause'], tuple(int(x, 16) for x in event['pending_resumes'])) for event in sample['first_stops']}
        require(not sample['truncated'] and states == sample['states'] and archived <= stops and
                len({(p, why) for p, why, _ in stops}) == sample.get('stop_count', len(archived)), f'native control drift {root:#x}: {states} states; missing {archived-stops}')
    rows = [(hex(r), hex(p), why, join(c), join(s)) for r,p,why,c,s in sorted(active)]
    write_table(out/'active.tsv', 'root pc cause active_calls active_resumes', rows)
    if peer:
        counterpart = pinned(peer/'active.tsv', '4bb43eab3cb498177dd992ae03aea7b32928c19a45ab28b879a06706ac86dd8f')
        require((out/'active.tsv').read_bytes() == counterpart, 'CleanupFront active witness drift')
    return len(active)


def metadata(args):
    base = args.root / 'runs/sho-allocation-sites-913311e'
    index = json.loads(pinned(base/'INDEX.json', INDEX))
    def artifact(name):
        return pinned(base/name, index['integrity'][name])
    def src(name):
        rel = 'tools/lift/' + name
        return pinned(base/'source'/rel, index['source_snapshot'][rel])
    src('startup.py')
    for name in ('program.cpp service.cpp storage_calls.py ctor_storage.hpp scale_storage.hpp vector_frame.hpp '
                 'startup_c.hpp release_storage.hpp app_strchr.hpp period_services.hpp path_rules.hpp '
                 'window_caller.hpp getenv_res_path.hpp allocation.hpp win_paths.hpp').split():
        src('whole/'+name)
    raw = literal_image(pinned(args.root/'Storm Hawks Sky Race/dev/game/sho.exe', index['input_sha256']))
    sites = Sites(artifact('generated/sites.tsv'))
    get = sites.get
    services = {int(r['va'], 16): (r['service'], r['import']) for r in records(artifact('generated/services.tsv'))}
    prior = {int(r['pc'], 16): r['service'] for data in (pinned(base/'approved.tsv', W25),
             pinned(args.root/'runs/sho-lifetime-913311e/approved.tsv', W18)) for r in records(data)}
    require(len(prior) == 990 and len(services) == 1902 and all(services[pc][0] == s for pc,s in prior.items()), 'prior service ledger')
    require({p for p,(s,_) in services.items() if s.startswith('release_')} == {0x403b0a, 0x605e7b, 0x62236c}, 'prior releases')
    for pc in HELD-{0x6a3f3f}:
        require(get(pc).kind == 'stop' and get(pc).target in FAMILIES and get(pc).reason == 'call-thunk', f'not held {pc:#x}')
    require(get(0x6a3f3f).name == 'XOR' and get(0x694da1).reason == 'offline:crt.constructor_dispatch', 'guard hold drift')
    denied = {int(r['primary_va'], 16): r['if_presented'] for r in records(pinned(args.root/'tools/offline/checkpoints.tsv', CHECKPOINTS))
              if r['image'] == 'sho' and r['if_presented'] != 'reached'}
    require(denied[0x694da1] == 'unsupported', 'constructor checkpoint')
    startup = json.loads(artifact('checks/startup.json'))
    archive = {int(r['entry'],16): r for r in startup['native_review']}
    archive[int(startup['entry_va'],16)] = startup['frontier']
    roster = pinned(base/'checks/constructors.tsv', 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe')
    slots = {int(r['slot_va'],16): int(r['root'],16) for r in records(roster)}
    pe_slots = {pc: int.from_bytes(raw(pc,4),'little') for pc in range(0x8a4a48, 0x8a68d4, 4)}
    require(slots == {pc:r for pc,r in pe_slots.items() if r} and len(slots)==1301 and len(set(slots.values()))==1301, 'C++ table')
    require(raw(0x8a68d4,12) == struct.pack('<III', 0, C_FIRST, C_SECOND), 'C table')
    seeds = json.loads(artifact('checks/postflight.log'))['exposure']['seeds']
    roots = {int(s.split('\t')[0],16): s.split('\t')[1] for s in seeds}
    require(len(roots) == 1388 and len(archive)==10 and archive.keys() <= roots.keys() and
            all(roots[r] == f'cxx-slot:{(pc-0x8a4a48)//4}' for pc,r in slots.items()), 'root roster')
    roots.update({C_FIRST:'c-callback:1', C_SECOND:'c-callback:2', 0x68b550:'independent-negative:paired-caller'})
    edges = dict(CALLERS)
    pairs = set()
    rows = re.findall(rb'\{(0x[0-9a-f]+), (0x[0-9a-f]+), (0x[0-9a-f]+)\}', src('whole/ctor_sources.hpp'))
    for row in rows:
        wrapper, root, literal = (int(x,16) for x in row)
        require(root in roots and roots[root].startswith('cxx-slot:') and raw(root,5) == b'\xb9'+struct.pack('<I',literal), 'paired object table')
        pairs.add((root+5, wrapper+70))
        edges[root+5] = root, wrapper
        edges[wrapper+70] = wrapper, 0x68b550
    require(len(pairs) == 146 and len(edges) == len(CALLERS)+292, 'constructor source pairs')
    for pc,(owner,target) in edges.items():
        require(get(pc) == Site(5, owner, 'CALL', 'call', target) and get(pc+5).owner == owner and
                raw(pc,5) == b'\xe8'+struct.pack('<i',target-pc-5), f'caller, owner or resume {pc:#x}')
    require(all(get(p).kind in ('service','bind','invoke') for p in GUARDS), 'named gates')
    program = pinned(base/'generated/program.cpp', '5e5bdd59bda81c10abdcd0c8515f669f8996318fa0291b6e8fd19fab75fa0d62')
    frames = {int(p,16) for p in re.findall(rb'^\{(0x[0-9a-f]+),[^\n]*FrameAction::', program, re.M)}
    require(len(frames) == 16, 'frame guards')
    held = pinned(base/'verifiers/AllocationRefs/holds.tsv', 'e2428326068808677e22e89569b4d76d4142ed02a02e330cf68d8df8186d5115')
    old_holds = {int(r['pc'],16): int(r['owner'],16) for r in records(held)}
    require(len(old_holds) == 37 and 0x8119c2 in old_holds and all(
        get(pc) == Site(5, owner, 'CALL', 'stop', 0x694fd8, 'call-thunk')
        for pc,owner in old_holds.items()), 'prior allocation stop drift')
    watched = frames | GUARDS | HELD | denied.keys() | old_holds.keys() | {0x694c8c,0x68b59c,0x6262c2,0x62646f,0x62350f}
    additions = {}
    if args.approved:
        additions = manifest(pinned(args.approved, args.approved_sha), sites, raw, denied.keys(), set(prior))
        check_owners(pinned(args.root/'runs/sho-script-owners-913311e/export/functions.tsv', OWNERS), sites, additions)
    candidate_sha = compare_candidate(args.candidate, sites, services, additions) if args.candidate else None
    return sites, roots, denied, pairs, archive, watched, additions, candidate_sha


def cut_controls(get, graph, denied, pairs, additions, peer, out):
    """Remove just one node per query. Never turn a historical stop into an edge."""
    def contacts(roots, target):
        return {root for root, initial in roots.items() if any(
            target in frame.seen and (target not in GUARDS or target not in frame.blockers)
            for frame in closure(initial))}
    targets = {p: contacts(graph, p) for p in (0x62216d, 0x6262c2, 0x68b5d2, 0x7b2822)}
    require(targets[0x68b5d2] == {c-5 for c,_ in pairs}, 'constructor callers')
    require(targets[0x7b2822] == {0x88f100}, 'prefix caller')
    require(len(targets[0x62216d]) == 15 and 0x42f170 in targets[0x62216d] and 0x623e00 not in targets[0x62216d], 'held release scope')
    require(len(targets[0x6262c2]) == 23 and 0x422e70 in targets[0x6262c2], 'allocator scope')
    if peer:
        companion = pinned(peer/'contacts.tsv', 'b2b99637f863c79fa41082f5b6251537849e131327ec5daa40fdb7531f82a7c7')
        for target, label in ((0x62216d, 'unchanged'), (0x6262c2, 'new')):
            expected = {int(row['root'],16) for row in records(companion)
                        if row['pc'] == hex(target) and row['w25_change'] == label}
            require(targets[target] == expected, f'CleanupFront contacts differ at {target:#x}')
    controls = []
    for target, cut, scope, expected in (
        (0x62216d, 0x62212f, 'app', 0), (0x62216d, 0x62214e, 'app', 0),
        (0x62216d, 0x7b2495, 'all', 0), (0x62216d, 0x7b2822, 'app', 1),
        (0x6262c2, 0x62646f, 'all', 0), (0x68b5d2, 0x68b59c, 'all', 0),
        (0x7b2822, 0x7b2495, 'all', 0)):
        seeds = {0x42f170} if scope == 'app' else targets[target]
        restricted = solve(get, seeds, denied | {cut:'cut'}, pairs, additions)
        survivors = contacts(restricted, target)
        require(len(survivors) == expected, f'cut {cut:#x} -> {target:#x}: {len(survivors)} surviving roots')
        controls.append((hex(target),hex(cut),scope,len(seeds),len(survivors),join(sorted(survivors))))
    write_table(out/'cuts.tsv', 'target cut scope roots_before roots_after survivors', controls)


def report(args):
    sites, roots, denied, pairs, archive, watched, additions, candidate_sha = metadata(args)
    get = sites.get
    before = solve(get, roots, denied, pairs, {})
    # A first changed edge must start at a selected PC already in the baseline.
    # An unreachable union cannot bootstrap itself by assuming its own returns.
    touches = bool(additions) and any(not additions.keys().isdisjoint(f.seen)
                                   for first in before.values() for f in closure(first))
    after = solve(get, roots, denied, pairs, additions) if touches else before
    out = args.out
    out.mkdir(parents=True, exist_ok=True)
    active = native_audit(before, archive, get, args.peer, out)
    summaries, contacts, guards, delta = [], [], [], []
    hits = Counter()
    decisions = Counter()
    flags = set()
    def inspect(node, selection):
        reach = {}
        for f in closure(node):
            for pc in f.seen:
                code = 'projected-release' if pc in selection else get(pc).kind
                reach[(pc, f.entry, f.chain)] = f.blockers.get(pc, code)
        return reach
    for root,label in sorted(roots.items()):
        old = inspect(before[root], {})
        new = inspect(after[root], additions) if touches else old
        require(old.keys() <= new.keys() and (not before[root].returns or after[root].returns), 'nonmonotonic projection')
        changed = 0
        for key, value in sorted(new.items()):
            pc, entry, chain = key
            previous = old.get(key, '')
            site = get(pc)
            row = (hex(root),hex(pc),hex(entry),join(chain),previous,value)
            if previous != value:
                changed += 1
                delta.append((*row,site.name,site.reason))
                if pc in watched or site.kind in ('bind','invoke','initializer','data'):
                    flags.add((root,pc))
            if pc in watched or site.kind in ('bind','invoke','initializer','data'):
                guards.append(row)
                if pc in GUARDS:
                    decisions[hex(pc)+'/'+value] += 1
            if site.target in FAMILIES and site.name == 'CALL':
                contacts.append((*row,FAMILIES[site.target][1]))
                if pc in additions:
                    hits[pc] += 1
        summaries.append((hex(root),label,len(old),len(new),changed,int(before[root].returns),int(after[root].returns)))
    fields = 'root pc entry call_suffix before projected'
    write_table(out/'roots.tsv', 'root role before projected changed before_ret projected_ret', summaries)
    write_table(out/'exposures.tsv', fields+' service', contacts)
    write_table(out/'guards.tsv', fields, guards)
    write_table(out/'delta.tsv', fields+' mnemonic reason', delta)
    write_table(out/'guard_deltas.tsv', 'root pc', ((hex(r),hex(p)) for r,p in sorted(flags)))
    write_table(out/'selected.tsv', 'pc service root_contexts', ((hex(pc),s,hits[pc]) for pc,(s,_) in additions.items()))
    summary = dict(authorization='none', index=INDEX, approved=args.approved_sha, candidate_sites=candidate_sha,
                   roots=len(roots), native_controls=len(archive), active_control_tuples=active, constructor_pairs=len(pairs),
                   selected=len(additions), selected_contacts=sum(hits.values()), touched_roots=sum(bool(r[4]) for r in summaries),
                   changes=len(delta), guards_changed=len(flags), new_structural_returns=sum(r[-1]-r[-2] for r in summaries),
                   release_roots=len({r[0] for r in contacts}),
                   guard_contexts=decisions, release_contexts=len(contacts), release_pcs=sorted({x[1] for x in contacts},key=lambda v:int(v,16)))
    text = json.dumps(summary, sort_keys=True, indent=2)
    (out/'summary.json').write_bytes((text+'\n').encode('ascii'))
    cut_controls(get, after, denied, pairs, additions, args.peer, out)
    require(not flags, 'new guarded role exposure; see guard_deltas.tsv (not permission)')
    print(text)


def controls():
    # Only graph labels, no machine operands, guest state, arithmetic or branch evaluation.
    pairs = {(1,2), (3,4)}
    for pc, good, bad in ((0x7b2822, [(9,*APPEND),APPEND], [(0x62212f,),APPEND[1:],(8,*APPEND[1:])]),
                          (0x7b2495, [(0x622119,),(8,0x622119)], [(),(0x62212f,)]),
                          (0x68b5d2, [(1,2),(9,3,4)], [(),(1,4),(3,2),(4,)]),
                          (0x4014fb, [WIN], [(),(9,*WIN)]),
                          (0x42b3cb, [(*WIN,0x401600)], [(0x401600,), (9,*WIN,0x401600)]),
                          (0x623e3e, [(*WIN,0x401611,0x42f1a3),(2,0x88f112)], [(0x42f1a3,), (0,*WIN,0x401611,0x42f1a3)])):
        require(all(guarded(pc,c,pairs) for c in good) and not any(guarded(pc,c,pairs) for c in bad), f'guard control {pc:#x}')
    require(context((1,2,3),4) == (0,2,3,4) and context((0,2,3,4),5) == (0,3,4,5), 'suffix')
    g = {1:Site(1,1,'CALL','call',5), 2:Site(1,1,'RET','ret'), 5:Site(1,5,'CALL','call',5), 6:Site(1,5,'RET','ret')}
    blocked = solve(g.get,[1],{},pairs,{})[1]
    require(not blocked.returns and 2 not in blocked.seen, 'recursive cycle fabricated return')
    g[5] = Site(1,5,'JZ','branch',7)
    g[6] = Site(1,5,'CALL','call',5)
    g[7] = Site(1,5,'RET','ret')
    require(solve(g.get,[1],{},pairs,{})[1].returns, 'recursive base lost')
    g[7] = Site(1,5,'CALL','stop')
    g[8] = Site(1,5,'RET','ret')
    require(not solve(g.get,[1],{},pairs,{})[1].returns and solve(g.get,[1],{},pairs,{7})[1].returns and
            not solve(g.get,[1],{7:'unsupported'},pairs,{7})[1].returns, 'call stop, projection or policy')
    g[5] = Site(1,5,'JMP','branch',8)
    g[8] = Site(1,9,'RET','ret')
    require(not solve(g.get,[1],{},pairs,{})[1].returns, 'cross-owner nonentry')
    print('synthetic matched-return, recursion, suffix, pairing, policy, owner controls passed')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=Path('.'))
    ap.add_argument('--out', type=Path)
    ap.add_argument('--peer', type=Path, help='CleanupFront directory, active.tsv and contacts.tsv controls')
    op = ap.add_mutually_exclusive_group(required=True)
    op.add_argument('--controls', action='store_true')
    op.add_argument('--baseline', action='store_true')
    op.add_argument('--approved', type=Path)
    ap.add_argument('--approved-sha')
    ap.add_argument('--candidate', type=Path)
    args = ap.parse_args()
    if bool(args.approved) != bool(args.approved_sha) or (args.candidate and not args.approved):
        ap.error('pass --approved FILE --approved-sha SHA together, optionally --candidate GENERATED_DIR')
    if args.controls:
        controls()
    elif not args.out:
        ap.error('need --out DIR')
    else:
        report(args)


if __name__ == '__main__':
    main()
