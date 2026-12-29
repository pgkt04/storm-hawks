"""W27 release-site delta: compare sealed files and literal publication records only."""
import argparse
import csv
import hashlib
import io
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path
from typing import NamedTuple

W25 = Path('runs/sho-allocation-sites-913311e')
W22 = Path('runs/sho-script-owners-913311e/export')
W18 = Path('runs/sho-lifetime-913311e')
NEW = 'runs/sho-release-sites-913311e/approved.tsv'
COMPILER = 'tools/lift/whole/storage_calls.py'
POLICY = 'tools/offline/checkpoints.tsv'
INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
OLD = '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'
ALLOC = 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2'
VETO = 'e2428326068808677e22e89569b4d76d4142ed02a02e330cf68d8df8186d5115'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
CHECKPOINTS = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
SITE_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
ROLE_HEADER = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
SV_HEADER = b'va\tservice\timport\n'
PROVIDER = {
    'release_new': (0x694fc6, 0x8a46a0, 'MSVCR80.dll!??3@YAXPAX@Z'),
    'release_array': (0x69501a, 0x8a4658, 'MSVCR80.dll!??_V@YAXPAX@Z'),
    'allocate_new': (0x694fd8, 0x8a4690, 'MSVCR80.dll!??2@YAPAXI@Z'),
    'allocate_array': (0x694b89, 0x8a4690, 'MSVCR80.dll!??2@YAPAXI@Z'),
}
# 6a3f3f is the XOR use, not the preceding array release at 6a3f34.
HELD = {0x62216d, 0x65a235, 0x62310a, 0x5a744b, 0x6a3f34, 0x621368}
STOPS = HELD | {0x694fc6, 0x69501a, 0x694fd8, 0x694b89, 0x68aa7c, 0x604d7e, 0x605e10,
                0x694bff, 0x694da1, 0x50aac3, 0x895424, 0x5df29f, 0x897a23, 0x586a95, 0x5c0b89, 0x5c6636}
GUARD = {0x401212: 'allocate_array', 0x7b2495: 'allocate_new', 0x68b59c: 'allocate_new',
         0x68b5d2: 'allocate_new', 0x62350f: 'allocate_new', 0x7b2822: 'move_secure',
         0x403739: 'canonicalize_path', 0x404204: 'resource_environment', 0x4014fb: 'load_cursor',
         0x401531: 'register_class', 0x4015e8: 'period_begin', 0x4016c4: 'period_end',
         0x42b3c5: 'period_begin', 0x42b3cb: 'time_get', 0x403b0a: 'release_new',
         0x605e7b: 'release_array', 0x62236c: 'release_new'}
FIXED = {0x41f14f: (0x31138, 'allocate_new'), 0x62317e: (0x200, 'allocate_new'),
         0x811b82: (0x30, 'allocate_new')}
DYNAMIC = {0x401212: 'allocate_array', 0x7b2495: 'allocate_new'}


def require(ok, why):
    if not ok:
        raise ValueError(why)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, pin):
    raw = path.read_bytes()
    require(sha(raw) == pin, f'digest mismatch: {path}')
    return raw


def file_sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def metadata(raw):
    def unique(pairs):
        result = dict(pairs)
        require(len(result) == len(pairs), 'duplicate JSON field')
        return result
    return json.loads(raw, object_pairs_hook=unique)


def formatted(data, *, sort=False):
    return (json.dumps(data, indent=2, sort_keys=sort) + '\n').encode('ascii')


def num(s):
    require(re.fullmatch(r'0x[1-9a-f][0-9a-f]{0,7}', s), f'noncanonical positive u32: {s!r}')
    return int(s, 16)


class Call(NamedTuple):
    owner: int
    service: str
    push: int
    size: int
    cleanup: int

    @property
    def target(self):
        return PROVIDER[self.service][0]


def ledger(raw, *, legacy=False):
    require(raw.startswith(HEADER) and raw.endswith(b'\n') and b'\r' not in raw, 'approval schema or LF')
    result = {}
    last = 0
    for line in raw[len(HEADER):].decode('ascii').split('\n')[:-1]:
        p, o, r, t, s, svc, a, size, c = line.split('\t')
        pc, owner, resume, target, slot, push, cleanup = map(num, (p, o, r, t, s, a, c))
        require(last < pc and svc in PROVIDER and PROVIDER[svc][:2] == (target, slot), 'order or provider: ' + p)
        require(push < pc and pc + 5 == resume <= cleanup and (not size) == svc.startswith('release_'), 'shape: ' + p)
        if not legacy:
            require(not size and push + 1 == pc and cleanup == resume and pc not in STOPS | {0x6a3f3f},
                    'not an unheld adjacent release: ' + p)
        result[pc] = Call(owner, svc, push, num(size) if size else 0, cleanup)
        last = pc
    return result


def previous(root):
    a = ledger(pinned(root / W18 / 'approved.tsv', OLD), legacy=True)
    b = ledger(pinned(root / W25 / 'approved.tsv', ALLOC), legacy=True)
    require(len(a) == 39 and len(b) == 951 and len(a | b) == 990, 'prior ledger census')
    old = a | b
    rules = FIXED | {pc: (r.size, r.service) for pc, r in old.items()}
    require(len(rules) == 993 and not rules.keys() & DYNAMIC.keys(), 'prior storage collision')
    require(rules[0x68b59c] == rules[0x68b5d2] == (40, 'allocate_new') and rules[0x62350f] == (512, 'allocate_new'),
            'missing paired or append extent')
    return old, rules


class Guest:
    """Map literal guest PE32 file ranges; never follow a runtime address."""
    def __init__(self, raw):
        self.raw = raw
        nt, = struct.unpack_from('<I', raw, 60)
        sig, cpu, count, opt = struct.unpack_from('<4sHH12xH', raw, nt)
        require(sig == b'PE\0\0' and cpu == 0x14c and raw[nt+24:nt+26] == b'\x0b\x01', 'guest PE profile')
        self.base, = struct.unpack_from('<I', raw, nt + 52)
        self.sections = []
        for i in range(count):
            size, rva, length, offset = struct.unpack_from('<IIII', raw, nt + 24 + opt + 40*i + 8)
            self.sections.append((self.base + rva, self.base + rva + min(size, length), offset))
        directory, length = struct.unpack_from('<II', raw, nt + 128)
        wanted = {slot: symbol for _, slot, symbol in PROVIDER.values()}
        imports = {}
        for i in range(0, length - 19, 20):
            ilt, _, _, dll, iat = struct.unpack('<5I', self.read(self.base + directory + i, 20))
            if not iat:
                break
            for slot in wanted:
                delta = slot - self.base - iat
                if delta < 0 or delta % 4:
                    continue
                for j in range(0, delta + 1, 4):
                    value = self.read(self.base + ilt + j, 4)
                    if value == bytes(4):
                        break
                    if j == delta:
                        require(slot not in imports and value == self.read(slot, 4), 'bound or ambiguous storage slot')
                        name = self.base + int.from_bytes(value, 'little') + 2
                        imports[slot] = self.string(self.base + dll) + '!' + self.string(name)
        require(imports == wanted, 'storage import identities')
        for svc in ('release_new', 'release_array', 'allocate_new'):
            target, slot, _ = PROVIDER[svc]
            require(self.read(target, 6) == b'\xff\x25' + struct.pack('<I', slot), f'wrong thunk: {svc}')

    def read(self, pc, length):
        for lo, hi, offset in self.sections:
            if lo <= pc and pc + length <= hi:
                start = offset + pc - lo
                return self.raw[start:start+length]
        raise ValueError(f'non-file-backed address {pc:#x}')

    def string(self, pc):
        return self.read(pc, 128).split(b'\0', 1)[0].decode('ascii')


def call_bytes(pc, r, raw):
    require(len(raw) == 9 and 0x50 <= raw[0] <= 0x57 and raw[0] != 0x54 and
            raw[1:] == b'\xe8' + struct.pack('<i', r.target - pc - 5) + b'\x83\xc4\x04',
            f'raw register PUSH/E8/ADD at {pc:#x}')


def check_catalog(path, catalog, expected):
    found = set()
    for p in path.rglob('*'):
        require(not p.is_symlink() and p.resolve().is_relative_to(path.resolve()), f'generated link: {p}')
        if p.is_file():
            found.add(p.relative_to(path).as_posix())
    require(found == expected.keys() | {'generated.json'}, 'generated tree file inventory')
    files = catalog['files']
    require(files.keys() == expected.keys(), 'generated catalog inventory')
    for name, digest in expected.items():
        require(files[name] == digest and file_sha(path / name) == digest, 'unexpected generated file: ' + name)


def sources(root, index, compiler):
    def runtime(name):
        return name.startswith('tools/lift/') and (name.endswith(('.hpp', '.h', '.hh', '.hxx', '.inc', '.inl', '.c', '.cc', '.cpp', '.cxx', '.cmake')) or name.endswith('/CMakeLists.txt'))
    want = {n: h for n, h in index['source_snapshot'].items() if runtime(n)}
    got = {}
    for p in (root / 'tools/lift').rglob('*'):
        name = p.relative_to(root).as_posix()
        if runtime(name) and p.is_file():
            require(not p.is_symlink() and p.resolve().is_relative_to(root.resolve()), 'runtime link: ' + name)
            got[name] = file_sha(p)
    require(got == want, 'runtime or CMake drift: ' + str(sorted(n for n in got.keys() | want.keys() if got.get(n) != want.get(n))[:10]))
    for name, digest in compiler.items():
        if name.startswith('tools/lift/'):
            require(file_sha(root / name) == digest, 'compiler file differs from generation inputs: ' + name)
    pinned(root / POLICY, CHECKPOINTS)
    return got


def post_inputs(base, current, digest, source):
    ins = base['inputs']
    old = ins['compiler']
    compiler = old | {NEW: digest}
    changes = {}
    for path in (COMPILER, 'tools/lift/whole/generate.py'):
        actual = file_sha(source / path)
        if actual != old[path]:
            changes[path] = actual
            compiler[path] = actual
    require(COMPILER in changes, 'candidate compiler lacks release integration')
    provenance(base, current, compiler)
    return changes


def provenance(base, current, compiler):
    require(current['inputs'] == base['inputs'] | {'compiler': compiler} and current['space'] == base['space'] and current.keys() == base.keys(),
            'candidate compiler, evidence, approved digest or command profile changed')


def service_bytes(rows):
    return SV_HEADER + b''.join(f'{pc:#x}\t{name}\t{symbol}\n'.encode('ascii') for pc, (name, symbol) in sorted(rows.items()))


def services(raw, prior, new):
    result = {}
    for line in raw[len(SV_HEADER):].decode('ascii').splitlines():
        pc, name, symbol = line.split('\t')
        result[num(pc)] = (name, symbol)
    require(len(result) == 1902 and service_bytes(result) == raw, 'W25 service table')
    expected = {pc: name for pc, (_, name) in prior.items()} | DYNAMIC
    require({p: v for p, v in result.items() if v[0] in PROVIDER} == {p: (s, PROVIDER[s][2]) for p, s in expected.items()},
            'prior storage service set, family or import')
    require(all(result[pc][0] == name for pc, name in GUARD.items()), 'guarded service identity')
    require(not result.keys() & new.keys(), 'previously bound service')
    return result, result | {p: (r.service, PROVIDER[r.service][2]) for p, r in new.items()}


def role_table(raw, export, counts):
    old = raw.splitlines()
    roles = export.splitlines()
    require(old[0] == ROLE_HEADER + b'\tinstructions\tops\tstops' and roles[0] == ROLE_HEADER and len(old) == len(roles), 'role inventory')
    require(raw.endswith(b'\n') and b'\r' not in raw, 'generated role table encoding')
    spans, thunks, owners = [], set(), set()
    lost = 0
    for i in range(1, len(old)):
        fields = old[i].split(b'\t')
        require(len(fields) == 9 and b'\t'.join(fields[:6]) == roles[i], 'W22 identity, name, role or range')
        owner = int(fields[0], 16)
        require(owner not in owners, 'duplicate owner')
        owners.add(owner)
        if fields[2] == b'1':
            thunks.add(owner)
        for region in fields[5].split(b';'):
            lo, hi = (int(n, 16) for n in region.split(b'-'))
            spans.append((lo, hi + 1, owner))
        n = counts.get(owner, 0)
        if n:
            stops = int(fields[-1])
            require(n <= stops and fields[2] == b'0' and fields[1].startswith(b'FUN_'), f'nonordinary owner or stop underflow {owner:#x}')
            lost += stops == n
            old[i] = old[i][:old[i].rindex(b'\t')+1] + str(stops - n).encode('ascii')
    require(counts.keys() <= owners, 'unowned selected caller')
    spans.sort()
    require(all(spans[i-1][1] <= spans[i][0] for i in range(1, len(spans))), 'overlapping W22 ownership')
    return sha(b'\n'.join(old) + b'\n'), lost, spans, thunks


def rule_source(rules):
    return (b'#include "service.hpp"\nnamespace whole {\nstd::span<const StorageRule> storage_rules() noexcept {\n'
            b'    static constexpr StorageRule rules[] = {\n' +
            b''.join(f'        {{{p:#x}u,{s:#x}u,Service::{k}}},\n'.encode() for p, (s, k) in sorted(rules.items())) +
            b'    };\n    return rules;\n}\n')


def program(raw, rules, projected):
    prefix = rule_source(rules)
    require(raw.startswith(prefix), 'missing, stale, reordered or inactive W25 rule')
    tail = raw[len(prefix):]
    digest = hashlib.sha256(rule_source(projected))
    digest.update(tail)
    blocks = []
    block_text = tail.split(b'static constinit const Block blocks[] = {\n', 1)[1].split(b'};\n', 1)[0]
    for line in block_text.splitlines():
        a, b, c, _ = line[1:-2].split(b',')
        blocks.append((int(a, 16), int(b, 16), int(c, 16)))
    edges, frames = {}, {}
    edge_text = tail.split(b'static constinit const std::array<CallEdge,61385> edges{{\n', 1)[1].split(b'}};\n', 1)[0]
    for line in edge_text.splitlines():
        p, t, r, *action = line[1:-2].split(b',')
        pc = int(p, 16)
        require(pc not in edges, 'duplicate edge')
        edges[pc] = (int(t, 16), int(r, 16))
        if action:
            frames[pc] = b','.join(action).decode('ascii')
    require(len(blocks) == 45790 and len(edges) == 61385 and len(frames) == 16, 'dispatch/call/frame count')
    return digest.hexdigest(), sha(tail), blocks, edges, frames


def ownership(spans, blocks):
    # Every dispatch byte has exactly its W22 owner (or is outside every exported body).
    j = total = last = 0
    for lo, hi, owner in blocks:
        require(last <= lo < hi, 'overlapping dispatch blocks')
        last = hi
        while j < len(spans) and spans[j][1] <= lo:
            j += 1
        if owner:
            require(j < len(spans) and spans[j][0] <= lo and hi <= spans[j][1] and owner == spans[j][2], 'dispatch ownership')
            total += hi - lo
        else:
            require(j == len(spans) or hi <= spans[j][0], 'orphan overlaps owner')
    require(total == sum(b-a for a, b, _ in spans), 'uncovered W22 ownership')


def diff_digest(raw, edits):
    # Hash the unique allowed result directly, retaining every unedited source byte.
    h = hashlib.sha256()
    view = memoryview(raw)
    start = 0
    for lo, hi, replacement in edits:
        require(start <= lo < hi <= len(raw), 'overlapping or out-of-range source edits')
        h.update(view[start:lo])
        h.update(replacement)
        start = hi
    h.update(view[start:])
    return h.hexdigest()


def call_line(pc, r, *, stopped):
    kind, reason = ('stop', 'call-thunk') if stopped else ('service', '')
    return f'{pc:#x}\t5\t3\t{r.owner:#x}\tCALL\t{kind}\t{r.target:#x}\t{reason}\n'.encode()


def band_hash(raw, additions):
    edits = []
    cursor = 0
    for pc, r in sorted(additions.items()):
        mark = f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind='.encode()
        begin = raw.index(mark, cursor) + len(mark)
        stop = f'stop\nreturn stop({pc:#x},"CALL","call-thunk"); // '.encode()
        require(raw.startswith(stop, begin), f'wrong stopped statement {pc:#x}')
        cursor = raw.index(b'\n', begin + len(stop)) + 1
        require(raw.startswith(f'case {pc+5:#x}:\n// guest {pc+5:#x} size=3 ops=9 kind=native\n'.encode(), cursor),
                f'not a same-block native resume {pc:#x}')
        edits.append((begin, cursor, f'service\nlocal_call(m,{pc:#x},Service::{r.service});\n'.encode()))
    return diff_digest(raw, edits)


def bands(gen, files, services, new, wanted):
    by_band = defaultdict(dict)
    for p, r in new.items():
        by_band[f'bands/{p & ~0xffff:08x}.cpp'][p] = r
    require(by_band.keys() <= files.keys(), 'unknown selected band')
    calls = {}
    pattern = re.compile(rb'local_call\(m,(0x[0-9a-f]+),Service::([a-z_]+)\);\n')
    for name, pin in files.items():
        if not name.startswith('bands/'):
            continue
        raw = pinned(gen / name, pin)
        before = len(calls)
        for m in pattern.finditer(raw):
            pc = int(m[1], 16)
            calls[pc] = m[2].decode('ascii')
        require(raw.count(b'local_call(') == len(calls) - before, 'unexpected or duplicate service statement')
        if name in by_band:
            wanted[name] = band_hash(raw, by_band[name])
    require(calls == {p: s for p, (s, _) in services.items()}, 'W25 statement/service mismatch')
    return len(by_band)


def site_delta(raw, new, old, services, policy, blocks, edges, frames, stops, guest):
    stream = io.BytesIO(raw)
    require(stream.readline() == SITE_HEADER, 'site schema')
    pins = set(stops) | GUARD.keys() | policy.keys() | frames.keys() | {0x6a3f3f, 0x605e31, 0x605e65}
    contacts = {}
    protected = set()
    for row in old.values():
        protected.update(range(row.push, row.cleanup + 3))
    direct = Counter()
    edits, counts, seen = [], Counter(), set()
    probes = {}
    for pc, r in new.items():
        require(not protected.intersection(range(r.push, r.cleanup + 3)), f'prior storage footprint {pc:#x}')
        call_bytes(pc, r, guest.read(r.push, 9))
        probes[r.push] = f'{r.push:#x}\t1\t3\t{r.owner:#x}\tPUSH\tnative\t\t\n'.encode()
        probes[pc] = call_line(pc, r, stopped=True)
        probes[r.cleanup] = f'{r.cleanup:#x}\t3\t9\t{r.owner:#x}\tADD\tnative\t\t\n'.encode()
    require(len(probes) == 3 * len(new), 'overlapping release rows')
    transfers = hashlib.sha256()
    block = -1
    next_pc = hi = 0
    for line in stream:
        p, n, ops, o, m, k, t, why = line[:-1].split(b'\t')
        pc, size = int(p, 16), int(n)
        if next_pc == hi:
            block += 1
            next_pc, hi, owner = blocks[block]
            owner_text = hex(owner).encode() if owner else b''
        if pc != next_pc or pc + size > hi or o != owner_text:
            raise ValueError('site outside dispatch role: ' + p.decode())
        next_pc = pc + size
        counts[k] += 1
        if pc in probes:
            require(line == probes.pop(pc), f'prior window mismatch {pc:#x}')
            if pc in new:
                r = new[pc]
                require(blocks[block][0] < r.push and r.cleanup + 3 <= hi, 'interior dispatch partition')
                end = stream.tell()
                edits.append((end-len(line), end, call_line(pc, r, stopped=False)))
        if k in (b'branch', b'call', b'initializer', b'ret'):
            transfers.update(line)
        if k in (b'call', b'initializer'):
            require(edges.pop(pc) == (int(t, 16), pc + size), 'call/return edge drift')
        if k == b'service':
            seen.add(pc)
            if pc in old:
                require(line == call_line(pc, old[pc], stopped=False), f'prior storage call drift {pc:#x}')
        if t in (b'0x694fc6', b'0x69501a') and m == b'CALL' and k == b'stop':
            require(n == b'5' and ops == b'3' and why == b'call-thunk', 'unexpected prior delete form')
            direct[t.decode()] += 1
            if owner:
                direct['owned'] += 1
        if pc in policy or why.startswith(b'offline:'):
            require(k == b'stop' and pc in policy and why.decode() == 'offline:' + policy[pc], 'policy stop drift')
        if pc in pins or k in (b'bind', b'invoke', b'initializer', b'data'):
            require(pc not in new, 'guard or control contact selected')
            if pc in stops:
                require(k == b'stop', f'historical stop lost {pc:#x}')
            if pc == 0x6a3f3f:
                require(m == b'XOR' and k == b'native', 'held volatile tail')
            contacts[pc] = line[:-1] + b'\t' + services.get(pc, ('', ''))[0].encode() + b'\t' + frames.get(pc, '').encode() + b'\n'
    require(not probes and not edges and len(edits) == len(new) and pins <= contacts.keys() and seen == services.keys(), 'missing role/site')
    require(block + 1 == len(blocks) and next_pc == hi and sum(counts.values()) == 1422697, 'site coverage')
    require(direct == {'0x694fc6': 4229, '0x69501a': 151, 'owned': 4243}, 'prior ungranted census')
    roles = SITE_HEADER[:-1] + b'\tservice\tframe\n' + b''.join(contacts[p] for p in sorted(contacts))
    return diff_digest(raw, edits), transfers.hexdigest(), roles, {k.decode(): v for k, v in counts.items()}


def summary(raw, counts, n, lost):
    s = metadata(raw)
    require(s['kinds'] == counts and s['blocks'] == 45790 and s['verified_frame_edges'] == 16 and not s['offline_unlisted'], 'W25 summary')
    s['kinds']['service'] += n
    s['kinds']['stop'] -= n
    s['stops']['call-thunk'] -= n
    s['stops'] = dict(sorted(s['stops'].items(), key=lambda pair: -pair[1]))
    s['local_effects'] += n
    s['functions_with_stops'] -= lost
    return sha(formatted(s))


def rule_digest(rules, header):
    text = header.split(b'enum class Service {', 1)[1].split(b'};', 1)[0]
    ids = {s.strip().decode(): i for i, s in enumerate(text.split(b','))}
    require([ids[k] for k in ('allocate_new', 'allocate_array', 'release_new', 'release_array')] == [22, 23, 27, 28], 'service ordinal')
    return sha(b''.join(struct.pack('<III', p, n, ids[k]) for p, (n, k) in sorted(rules.items())))


def run(args):
    root = args.root.resolve()
    base = root / W25
    gen = base / 'generated'
    frozen = base / 'source'
    index = metadata(pinned(base / 'INDEX.json', INDEX))
    require(index['input_sha256'] == IMAGE and index['live_clearance'] is False and index['observed_gameplay'] is False, 'W25 scope')
    integrity = index['integrity']
    catalog_pin = integrity['generated/generated.json']
    catalog = metadata(pinned(gen / 'generated.json', catalog_pin))
    files = catalog['files']
    ins = catalog['inputs']
    require((ins['client'], ins['functions'], ins['listing'], ins['policy'], files['sites.tsv']) == (IMAGE, OWNERS, LISTING, CHECKPOINTS, SITES), 'W25 source pins')
    compiler = ins['compiler']
    for name, pin in (((W25/'approved.tsv').as_posix(), ALLOC), ((W18/'approved.tsv').as_posix(), OLD),
                      ((W22/'indexed/sho.text.jsonl.gz.widths').as_posix(), WIDTHS)):
        require(compiler[name] == pin, 'historical input drift: ' + name)
    check_catalog(gen, catalog, files)
    runtime = sources(frozen, index, compiler)
    policy_raw = pinned(root / POLICY, CHECKPOINTS)
    policy = {int(r['primary_va'], 16): r['id'] for r in csv.DictReader(io.StringIO(policy_raw.decode('ascii')), delimiter='\t')
              if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
    require(len(policy) == 39, 'policy inventory')
    old, rules = previous(root)
    new = {} if args.w25_control else ledger(pinned(args.approved, args.approved_sha))
    receipt = metadata(pinned(base / 'checks/storage-readback.log', integrity['checks/storage-readback.log']))
    # The final W25 veto set also contains 8119c2, absent from the older PE receipt floor.
    veto = ledger(pinned(base / 'verifiers/AllocationRefs/holds.tsv', VETO), legacy=True)
    require(len(veto) == 37 and 0x8119c2 in veto and not veto.keys() & old.keys(), 'W25 retained exclusions')
    stops = STOPS | {num(p) for p in receipt['held']} | veto.keys()
    require(not new.keys() & stops, 'held allocation selected')
    def before(name):
        return pinned(gen / name, files[name])
    svc, after = services(before('services.tsv'), rules, new)
    wanted = files.copy()
    wanted['services.tsv'] = sha(service_bytes(after))
    export = pinned(root / W22 / 'functions.tsv', OWNERS)
    counts = Counter(r.owner for r in new.values())
    wanted['functions.tsv'], lost, spans, thunks = role_table(before('functions.tsv'), export, counts)
    require(len(thunks) == 158 and {0x694fc6, 0x69501a} <= thunks, 'provider roles')
    projected = rules | {pc: (0, r.service) for pc, r in new.items()}
    wanted['program.cpp'], suffix, blocks, edges, frames = program(before('program.cpp'), rules, projected)
    ownership(spans, blocks)
    guest = Guest(pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    wanted['sites.tsv'], transfers, roles, kinds = site_delta(before('sites.tsv'), new, old, svc, policy, blocks, edges, frames, stops, guest)
    wanted['program.json'] = summary(before('program.json'), kinds, len(new), lost)
    n_bands = bands(gen, files, svc, new, wanted)
    header_name = 'tools/lift/whole/service.hpp'
    header = pinned(frozen / header_name, runtime[header_name])
    old_hash, rule_hash = rule_digest(rules, header), rule_digest(projected, header)
    require(old_hash == receipt['rule_sha256'] and len(blocks) == receipt['dispatch_count'] and len(svc) == receipt['service_count'], 'W25 sealed publication mismatch')
    require({num(p) for p in receipt['dynamic_no_rule']} == DYNAMIC.keys(), 'dynamic issuer identity')
    changes = sorted(n for n in files if wanted[n] != files[n])
    require(len(changes) == (n_bands + 5 if new else 0), 'unexpected changed-file count')
    result = {'mode': 'W25 control' if args.w25_control else 'projection only', 'w25_index_sha256': INDEX,
              'w25_generated_sha256': catalog_pin, 'w25_sites_sha256': SITES, 'approved_sha256': args.approved_sha,
              'new': dict(Counter(r.service for r in new.values())), 'owners_changed': len(counts), 'owners_losing_last_stop': lost,
              'sites': sum(kinds.values()), 'w25_kinds': kinds, 'services': len(after), 'projected_stops': kinds['stop'] - len(new),
              'rules': len(projected), 'rules_sha256': rule_hash, 'w25_rules_sha256': old_hash,
              'blocks': len(blocks), 'frames': len(frames), 'call_edges': kinds['call'] + kinds['initializer'],
              'control_suffix_sha256': suffix, 'transfer_rows_sha256': transfers, 'runtime_files': len(runtime),
              'policy_stops': len(policy), 'retained_exclusions': len(veto), 'guard_records_sha256': sha(roles), 'generated_files': len(files),
              'projected_files': {n: wanted[n] for n in changes}, 'projected_sites_sha256': wanted['sites.tsv']}
    if args.candidate:
        candidate = args.candidate.resolve()
        require(candidate != gen.resolve(), 'candidate must be distinct from W25')
        source = (args.source_root or root).resolve()
        raw = (candidate / 'generated.json').read_bytes()
        current = metadata(raw)
        require(formatted(current, sort=True) == raw, 'noncanonical generated manifest')
        changed = post_inputs(catalog, current, args.approved_sha, source)
        sources(source, index, current['inputs']['compiler'])
        check_catalog(candidate, current, wanted)
        result.update(mode='exact source postflight', candidate_generated_sha256=sha(raw), compiler_changes=changed)
    if args.peer:
        peer = metadata(pinned(args.peer, args.peer_sha))
        linked = bool(args.candidate)
        active = projected if linked else rules
        require(peer['ok'] is True and peer['index_sha256'] == INDEX and peer['approved_sha256'] == args.approved_sha,
                'linked receipt identity')
        require(peer['mode'] == ('candidate linked' if linked else 'W25 control' if args.w25_control else 'proposal only'),
                'linked receipt mode')
        require(peer['expected_rules_sha256'] == rule_hash and peer['rule_sha256'] == (rule_hash if linked else old_hash) and
                peer['published_rules'] == len(active) and peer['total_rules'] == len(projected) and
                peer['service_count'] == (len(after) if linked else len(svc)) and peer['dispatch_count'] == len(blocks),
                'projected and published storage tables or service counts differ')
        require([(num(row['pc']), int(row['size'], 16), row['service']) for row in peer['rules']] ==
                [(p, n, s) for p, (n, s) in sorted(active.items())], 'linked PC, size, family or order')
        require({num(p) for p in peer['dynamic_no_rule']} == DYNAMIC.keys(), 'linked dynamic issuer set')
        require({num(p) for p in peer['release_frames']} == {0x403b0a, 0x62236c} | (new.keys() if linked else set()),
                'linked adjacent release frames')
        require({num(p) for p in peer['blocked_frames']} == HELD | (set() if linked else new.keys()), 'linked stopped frames')
        if not linked:
            require(peer['image_sha256'] == index['link']['sha256'] and peer['map_sha256'] == integrity['build/skyrace-offline.map'] and
                    peer['rules'] == receipt['rules'] and peer['rvas'] == receipt['rvas'], 'peer disagrees with sealed W25 publication')
        result['peer_receipt_sha256'] = args.peer_sha
    if args.out:
        args.out.mkdir(parents=True, exist_ok=True)
        (args.out / 'guards.tsv').write_bytes(roles)
        rows = ['file\tw25_sha256\texpected_sha256']
        rows.extend(f'{name}\t{files[name]}\t{wanted[name]}' for name in sorted(files))
        (args.out / 'inventory.tsv').write_bytes(('\n'.join(rows) + '\n').encode('ascii'))
    return result


def controls():
    """Inert invented records; never invoke a translated operation or a compiler."""
    rejected = []
    def reject(label, fn, *args):
        try:
            fn(*args)
        except ValueError:
            rejected.append(label)
        else:
            raise ValueError('accepted invalid fixture: ' + label)
    pc = 0x3120
    a = b'0x3120\t0x3100\t0x3125\t0x694fc6\t0x8a46a0\trelease_new\t0x311f\t\t0x3125\n'
    b = b'0x4120\t0x4100\t0x4125\t0x69501a\t0x8a4658\trelease_array\t0x411f\t\t0x4125\n'
    pair = ledger(HEADER + a + b)
    require(len(pair) == 2 and ledger(HEADER) == {}, 'canonical input')
    for label, wrong in {'duplicate': a+a, 'reordered': b+a, 'CRLF': a[:-1]+b'\r\n', 'missing LF': a[:-1],
                         'noncanonical': a.replace(b'0x3100', b'0x03100'), 'missing owner': a.replace(b'0x3100', b''),
                         'nonempty size': a.replace(b'\t\t', b'\t0x4\t'), 'explicit zero': b.replace(b'\t\t', b'\t0x0\t'),
                         'foreign slot': a.replace(b'8a46a0', b'8a4658'), 'wrong family': b.replace(b'release_array', b'release_new'),
                         'delayed cleanup': a[:-7]+b'0x3128\n', 'separated push': b.replace(b'411f', b'411e'),
                         'wrong target': b.replace(b'69501a', b'694fc6'), 'foreign resume': a.replace(b'3125', b'3126'),
                         'held XOR predecessor': b.replace(b'4120', b'6a3f34').replace(b'4125', b'6a3f39').replace(b'411f', b'6a3f33')}.items():
        reject(label, ledger, HEADER+wrong)
    r = pair[pc]
    raw = b'\x51\xe8' + struct.pack('<i', r.target-pc-5) + b'\x83\xc4\x04'
    call_bytes(pc, r, raw)
    for label, i, value in [('ESP', 0, 0x54), ('memory PUSH', 0, 0xff), ('tail JMP', 1, 0xe9), ('retarget', 2, 1), ('wrong cleanup', 8, 8)]:
        reject(label, call_bytes, pc, r, raw[:i]+bytes([value])+raw[i+1:])
    home = b'unchanged guard\ncase 0x3120:\n// guest 0x3120 size=5 ops=3 kind='
    stop = b'stop\nreturn stop(0x3120,"CALL","call-thunk"); // fixture\n'
    local = b'service\nlocal_call(m,0x3120,Service::release_new);\n'
    post = b'case 0x3125:\n// guest 0x3125 size=3 ops=9 kind=native\nunchanged continuation\n'
    want = band_hash(home+stop+post, {pc: r})
    require(want == sha(home+local+post), 'exact change')
    reject('unowned block exit', band_hash, home+stop+b'default:\n', {pc:r})
    reject('already bound', band_hash, home+local+post, {pc:r})
    reject('overlap', diff_digest, b'abcdef', [(1, 3, b'x'), (2, 4, b'y')])
    def compare(raw, expected):
        require(sha(raw) == expected, 'unexpected bytes')
    for label, bad in {'old stop': home+stop+post, 'extra local': home+local*2+post, 'deleted guard': local+post,
                       'altered continuation': home+local+post.replace(b'3125', b'3126'), 'hidden branch': home+local+b'#if 0\n'+post,
                       'changed family': home+local.replace(b'_new', b'_array')+post}.items():
        reject(label, compare, bad, want)
    rules = {4:(32,'allocate_new'), 12:(0,'release_array'), pc:(0,'release_new')}
    suffix = b'guard; frames; dispatch; entry\n'
    published = sha(rule_source(rules)+suffix)
    for label, delta in {'old extent': {4:(64,'allocate_new')}, 'old family': {12:(0,'release_new')},
                         'extra rule': {20:(0,'release_array')}, 'nonzero release': {pc:(1,'release_new')}}.items():
        reject(label, compare, rule_source(rules|delta)+suffix, published)
    reject('changed frame table', compare, rule_source(rules)+suffix.replace(b'frames', b'frame2'), published)
    role = b'00003100\tFUN_00003100\t0\tDEFAULT\t64\t00003100-0000313f'
    src = ROLE_HEADER+b'\n'+role+b'\n'
    generated = ROLE_HEADER+b'\tinstructions\tops\tstops\n'+role+b'\t25\t55\t1\n'
    expected, lost, spans, _ = role_table(generated, src, {0x3100:1})
    require(lost == 1 and expected == sha(generated[:-2]+b'0\n'), 'wrong stop adjustment')
    reject('handler', role_table, generated.replace(b'FUN_', b'Catch@'), src.replace(b'FUN_', b'Catch@'), {0x3100:1})
    reject('thunk', role_table, generated.replace(b'\t0\t', b'\t1\t'), src.replace(b'\t0\t', b'\t1\t'), {0x3100:1})
    reject('owner underflow', role_table, generated, src, {0x3100:2})
    reject('owner drift', role_table, generated.replace(b'313f', b'313e'), src, {0x3100:1})
    reject('orphan overlaps owner', ownership, spans, [(0x3100, 0x3140, 0)])
    reject('dispatch gap', ownership, spans, [(0x3101, 0x3140, 0x3100)])
    reject('duplicate JSON field', metadata, b'{"files":{},"files":{}}')
    manifest = {'space':'offline', 'files':{}, 'inputs':{'policy':'locked', 'compiler':{'old.tsv':'trusted'}}}
    expected_compiler = {'old.tsv':'trusted', NEW:'new', COMPILER:'integration'}
    candidate = manifest | {'inputs':manifest['inputs'] | {'compiler':expected_compiler}}
    provenance(manifest, candidate, expected_compiler)
    for label, changed in [('missing approval', manifest), ('wrong profile', candidate | {'space':'other'}),
                           ('untracked catalog field', candidate | {'extension':{}}),
                           ('changed checkpoint', candidate | {'inputs':candidate['inputs'] | {'policy':'other'}})]:
        reject(label, provenance, manifest, changed, expected_compiler)
    for label, changed in [('stale approval', {NEW:'stale'}), ('issuer replacement', {'old.tsv':'other'}), ('new input', {'issuer.tsv':'x'})]:
        bad = candidate | {'inputs':candidate['inputs'] | {'compiler':expected_compiler | changed}}
        reject(label, provenance, manifest, bad, expected_compiler)
    bind = {pc:(r.service, PROVIDER[r.service][2])}
    expected_bind = sha(service_bytes(bind))
    for label, bad in [('missing service', {}), ('extra service', bind | {pc+1:bind[pc]}),
                       ('wrong symbol', {pc:(r.service, PROVIDER['release_array'][2])})]:
        reject(label, compare, service_bytes(bad), expected_bind)
    row = call_line(pc, r, stopped=False)
    for label, bad in [('wrong owner site', row.replace(b'3100', b'3101')), ('changed width', row.replace(b'\t5\t', b'\t6\t')),
                       ('residual stop reason', row[:-1]+b'call-thunk\n'), ('retargeted site', row.replace(b'694fc6', b'69501a'))]:
        reject(label, compare, bad, sha(row))
    return {'mode':'synthetic only', 'rejected':rejected, 'count':len(rejected)}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    mode = ap.add_mutually_exclusive_group(required=True)
    mode.add_argument('--w25-control', action='store_true')
    mode.add_argument('--self-test', action='store_true')
    mode.add_argument('--approved', type=Path)
    ap.add_argument('--approved-sha')
    ap.add_argument('--root', type=Path, default=Path.cwd())
    ap.add_argument('--candidate', type=Path)
    ap.add_argument('--source-root', type=Path)
    ap.add_argument('--peer', type=Path, help='optional matching DropLink JSON receipt')
    ap.add_argument('--peer-sha')
    ap.add_argument('--out', type=Path)
    a = ap.parse_args()
    require(bool(a.approved) == bool(a.approved_sha), 'supply the approval and its independently reviewed SHA-256 together')
    require(not a.candidate or a.approved, 'candidate needs an approval')
    require(not a.source_root or a.candidate, '--source-root is for postflight only')
    require(bool(a.peer) == bool(a.peer_sha), 'supply --peer and --peer-sha together')
    require(not a.self_test or not (a.out or a.peer), '--self-test uses no files')
    result = controls() if a.self_test else run(a)
    print(json.dumps(result, sort_keys=True, separators=(',', ':')))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, IndexError, KeyError, OSError, TypeError, struct.error) as exc:
        sys.exit('REFUSED: ' + str(exc))
