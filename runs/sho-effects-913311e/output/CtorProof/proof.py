"""Static witness over a pinned PE, W6 IR and a pinned sites ledger. No guest execution.

Only proven listing facts are joined. In particular a CALL's encoded return word
is NOT evidence that its destination, registration, or continuation can run.
"""
import argparse
import csv
import gzip
import hashlib
import json
import struct
from bisect import bisect_right
from collections import ChainMap, Counter
from dataclasses import dataclass, replace
from pathlib import Path

W6 = Path('runs/sho-init-913311e/export')
W9 = Path('runs/sho-precision-913311e/generated/sites.tsv')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS_SHA = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
INDEX_SHA = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
TABLE_SHA = '2366551a7e04c4201aa087eb37916c0cc9e9ab27ed8b026ac93d87e3752ca477'
W9_SHA = '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd'
BASE, BEGIN, END = 0x400000, 0x8a4a48, 0x8a68d0
START, DISPATCH, THUNK = 0x694ce9, 0x694da1, 0x69572e
ATEXIT, ONEXIT = 0x694c8c, 0x694bed
GATE = 'offline:crt.constructor_dispatch'
HELPERS = {ATEXIT, ONEXIT, 0x694c83, 0x69557c, 0x6955c1, THUNK,
           0x69556a, 0x695570, 0x695576, 0x6955f8}
PREFIX = (0x694c9e, 0x88e820, 0x88e840, 0x88e860, 0x88e8a0, 0x88e8d0, 0x88e910)
FIRST = (0x694bff, 0x88e82a, 0x88e845, 0x88e866, 0x88e8a6, 0x88e8d6, 0x88e91a)


class Refused(ValueError):
    pass


def need(ok, reason):
    if not ok:
        raise Refused(reason)


def pinned(path, digest):
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest() == digest, f'pin: {path.name}')
    return data


def u32(buf, off=0):
    return struct.unpack_from('<I', buf, off)[0]


def table(data, begin=BEGIN, end=END):
    need((begin, end) == (BEGIN, END) and len(data) == end - begin, 'table extent')
    need(hashlib.sha256(data).hexdigest() == TABLE_SHA, 'ordered table digest')
    words = [x for x, in struct.iter_unpack('<I', data)]
    slots = {a: i for i, a in enumerate(words) if a}
    need(len(words) == 1954 and words.count(0) == 653 and len(slots) == 1301, 'table shape')
    need(tuple(words[1:8]) == PREFIX, 'table prefix')
    return slots


def pe(raw):
    nt = u32(raw, 60)
    need(raw[nt:nt+6] == b'PE\0\0L\x01' and u32(raw, nt+52) == BASE, 'PE32 base')
    count, opt_size = struct.unpack_from('<H12xH', raw, nt+6)
    sec = {name.rstrip(b'\0'): (virt, rva, size, off, flags)
           for name, virt, rva, size, off, flags in struct.iter_unpack(
               '<8s4I12xI', raw[nt+24+opt_size:nt+24+opt_size+40*count])}
    # Only these file-backed sections are read with VA - ImageBase.
    for name, flags in ((b'.text', 0x60000020), (b'.rdata', 0x40000040)):
        _, rva, _, off, have = sec[name]
        need(off == rva and have == flags, 'section mapping')
    virt, rva, size, off, _ = sec[b'.rdata']
    need(BASE+rva <= BEGIN < END <= BASE+rva+min(virt, size), 'read-only table')
    data_rva, data_size = struct.unpack_from('<II', raw, nt+24+104)
    names = {}
    for pos in range(data_rva, data_rva+data_size, 20):
        lookup, _, _, dll, iat = struct.unpack_from('<5I', raw, pos)
        if not dll:
            break
        lib = raw[dll:raw.index(0, dll)].decode('ascii')
        j = 0
        while word := u32(raw, (lookup or iat)+j):
            if not word >> 31:
                names[BASE+iat+j] = lib+'!'+raw[word+2:raw.index(0, word+2)].decode('ascii')
            j += 4
    need(names.get(0x8a4538) == 'MSVCR80.dll!_initterm', 'dispatch IAT')
    return table(raw[BEGIN-BASE:END-BASE]), names, sec[b'.data'][:2]


class Functions:
    def __init__(self):
        self.bodies = {}
        self.thunks = set()
        intervals = []
        for line in pinned(W6/'functions.tsv', FUNCTIONS_SHA).decode().splitlines()[1:]:
            start, _, thunk, _, size, ranges = line.split('\t')
            a = int(start, 16)
            parts = [tuple(int(x, 16) for x in r.split('-')) for r in ranges.split(';')]
            need(sum(hi-lo+1 for lo, hi in parts) == int(size), 'function span')
            self.bodies[a] = parts
            intervals.extend((lo, hi, a) for lo, hi in parts)
            if thunk == '1':
                self.thunks.add(a)
        self.intervals = sorted(intervals)
        self.starts = [lo for lo, _, _ in self.intervals]
        need(all(t[1] < u[0] for t, u in zip(self.intervals, self.intervals[1:])), 'ambiguous owner')

    def owner(self, a):
        i = bisect_right(self.starts, a)-1
        return self.intervals[i][2] if i >= 0 and a <= self.intervals[i][1] else 0


@dataclass(frozen=True)
class Insn:
    a: int
    owner: int
    op: str
    data: bytes
    ir: list

    @property
    def end(self):
        return self.a + len(self.data)


@dataclass(frozen=True)
class Site:
    owner: int
    kind: str
    target: int
    why: str
    service: str = ''


def listing(raw, fn, roots):
    path = W6/'indexed/sho.text.jsonl.gz'
    blob = pinned(path, LISTING_SHA)
    idx = pinned(Path(str(path)+'.tsv'), INDEX_SHA).splitlines()[1:]
    # Include all high registration arguments and each low fragment of a split root.
    bands = {0x410000, 0x620000, 0x690000, 0x880000, 0x890000, 0x8a0000}
    bands.update(lo & ~65535 for a in roots for lo, _ in fn.bodies[a])
    rows = {}
    for line in idx:
        band, pos, n = [int(x, 0) for x in line.split()[:3]]
        if band not in bands:
            continue
        for record in gzip.decompress(blob[pos:pos+n]).splitlines():
            a = int(record[1:record.index(b',')])
            owner = fn.owner(a)
            if not (a >= 0x88e820 or owner in roots or owner in HELPERS or owner == 0x695622
                    or owner in (0x41f120, 0x620fb0, 0x694fd8) or 0x694d8e <= a <= 0x694db2
                    or a in (0x621393, 0x626a39, 0x626b9c)):
                continue
            va, size, op, ir = json.loads(record)
            need(a == va and a not in rows and a & ~65535 == band, 'listing identity')
            need(fn.owner(a+size-1) == owner, 'cross-owner instruction')
            rows[a] = Insn(a, owner, op, raw[a-BASE:a-BASE+size], ir)
    return rows


def body(fn, rows, entry):
    need(entry in fn.bodies and fn.owner(entry) == entry, 'not an owner entry')
    out = []
    for lo, hi in fn.bodies[entry]:
        cursor = lo
        while cursor <= hi:
            ins = rows.get(cursor)
            need(ins is not None and ins.owner == entry and cursor < ins.end <= hi+1, 'incomplete owned body')
            out.append(ins)
            cursor = ins.end
    return out


def ledger(path, sha, rows, fn):
    sites = {}
    entries = set()
    digest = hashlib.sha256()
    with path.open('rb') as f:
        head = next(f)
        digest.update(head)
        need(head.rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'ledger columns')
        last = 0
        for count, line in enumerate(f, 1):
            digest.update(line)
            va, size, ops, who, form, kind, target, reason = line.rstrip(b'\r\n').split(b'\t')
            a = int(va, 16)
            need(a >= last, 'out-of-order rows')
            last = a + int(size)
            if a in fn.bodies:
                need(va == who, 'ledger entry owner')
                entries.add(a)
            if a not in rows:
                continue
            ins = rows[a]
            owner = int(who, 16) if who else 0
            need((int(size), int(ops), owner, form.decode()) ==
                 (len(ins.data), len(ins.ir), ins.owner, ins.op), f'IR/ledger join {a:#x}')
            need((kind == b'stop') == bool(reason), 'ledger stop reason')
            sites[a] = Site(owner, kind.decode(), int(target, 16) if target else 0, reason.decode())
    need(digest.hexdigest() == sha, 'ledger pin')
    need(count == 1422697 and len(entries) == len(fn.bodies) and len(sites) == len(rows), 'ledger coverage')
    return sites


def service_labels(path, sha, rows, sites, raw, names):
    # Service means a distinct generated site kind, not admission of the thunk.
    manifest = json.loads((path.parent/'generated.json').read_bytes())['files']
    need(manifest['sites.tsv'] == sha, 'generation mismatch')
    data = pinned(path.parent/'services.tsv', manifest['services.tsv']).decode().splitlines()
    labels = {int(r['va'], 16): (r['service'], r['import']) for r in csv.DictReader(data, delimiter='\t')}
    need(len(labels) == len(data)-1, 'duplicate service')
    for a, site in sites.items():
        if site.kind != 'service':
            continue
        need(a in labels and labels[a][0], 'service without descriptor')
        ins = rows[a]
        if ins.data[:2] == b'\xff\x15':
            ptr = u32(ins.data, 2)
        else:
            need(ins.op == 'CALL' and ins.data[0] == 0xe8 and rel(ins) == site.target, 'service shape')
            off = site.target-BASE
            need(raw[off:off+2] == b'\xff\x25', 'service thunk')
            ptr = u32(raw, off+2)
        need(names.get(ptr) == labels[a][1], 'service IAT')
        sites[a] = replace(site, service=labels[a][0])


# P-code predicates, not an evaluator. Match complete control and stack signatures.
def reg(n): return ['register', n, 4]
def ram(n): return ['ram', n, 4]
def imm(n): return ['const', n, 4]
def tmp(n): return ['unique', n, 4]
ESP, EIP, MEM = reg(16), reg(644), ['space', 'ram', 0]
DOWN = ['INT_SUB', ESP, [ESP, imm(4)]]
UP = ['INT_ADD', ESP, [ESP, imm(4)]]


def store(value): return ['STORE', None, [MEM, ESP, value]]


def push(x, source):
    need(x.op == 'PUSH' and len(x.ir) == 3, 'push form')
    tmpval = x.ir[0][1]
    need(tmpval[0] == 'unique' and tmpval[2] == 4 and
         x.ir == [['COPY', tmpval, [source]], DOWN, store(tmpval)], 'push IR')


def pop(x):
    val = tmp(541440)
    need(x.op == 'POP' and x.data == b'\x59' and x.ir == [
        ['COPY', val, [imm(0)]], ['LOAD', val, [MEM, ESP]], UP, ['COPY', reg(4), [val]]], 'pop ECX')


def ret(x, site):
    need(x.data == b'\xc3' and site == Site(x.owner, 'ret', 0, '') and x.ir == [
        ['LOAD', EIP, [MEM, ESP]], UP, ['RETURN', None, [EIP]]], 'plain RET')


def rel(x):
    return x.end + int.from_bytes(x.data[1:], 'little', signed=True)


def call(x, sites, fn, names):
    site = sites[x.a]
    need(x.owner and x.owner == site.owner, 'call owner')
    need(x.end in sites and sites[x.end].owner == x.owner, 'resume not owned by caller')
    stack = [DOWN, store(imm(x.end))]
    if x.data[0] == 0xe8 and len(x.data) == 5:
        dest = rel(x)
        need(x.ir == [*stack, ['CALL', None, [ram(dest)]]], 'direct return/target IR')
        need(dest in fn.bodies and site.target == dest, 'direct target')
        if x.a == DISPATCH:
            need(site == Site(START, 'stop', THUNK, GATE), 'offline gate')
            return 'policy-stop'
        if dest in fn.thunks:
            if site.kind == 'service' and site.service and not site.why:
                return 'thunk-service'
            need(site.kind == 'stop' and site.why == 'call-thunk', 'thunk denial')
            return 'thunk-stop'
        need(site.kind == 'call' and not site.why, 'direct class')
        return 'direct'
    need(not site.target, 'spurious indirect target')
    if x.data[:2] == b'\xff\x15' and len(x.data) == 6:
        ptr = u32(x.data, 2)
        source = ram(ptr)
        need(ptr in names and ((site.kind == 'stop' and site.why == 'import:'+names[ptr]) or
                              (site.kind == 'service' and site.service and not site.why)), 'import classification')
        category = 'iat-'+site.kind
    else:
        need(len(x.data) == 2 and x.data[0] == 0xff and 0xd0 <= x.data[1] <= 0xd7, 'indirect form')
        source = reg((x.data[1]-0xd0)*4)
        need(site == Site(x.owner, 'stop', 0, 'not-near-direct-call'), 'indirect denial')
        category = 'register-stop'
    val = tmp(388864)
    need(x.ir == [['COPY', val, [source]], *stack, ['CALLIND', None, [val]]], 'indirect source/return IR')
    return category


def jump(x, sites, fn, names):
    site = sites[x.a]
    if x.data[:2] == b'\xff\x25' and len(x.data) == 6:
        ptr = u32(x.data, 2)
        need(ptr in names and site == Site(x.owner, 'stop', 0, 'indirect-or-local-branch') and
             x.ir == [['BRANCHIND', None, [ram(ptr)]]], 'indirect tail')
        return 'iat-tail-stop'
    need((x.data[0], len(x.data)) in ((0xeb, 2), (0xe9, 5)), 'jump form')
    dest = rel(x)
    need(site == Site(x.owner, 'branch', dest, '') and
         x.ir == [['BRANCH', None, [ram(dest)]]], 'direct branch target')
    if fn.owner(dest) == x.owner:
        need(dest in sites and sites[dest].owner == x.owner, 'local branch boundary')
        return 'local-branch'
    need(dest in fn.bodies and dest not in fn.thunks, 'tail not owner entry')
    return 'other-owner-tail'


def registration(seq, i, data_extent):
    # Only contiguous absolute .data stores may separate the argument and call.
    j = i-1
    while j >= 0 and seq[j].op in ('MOV', 'MOVSS'):
        x = seq[j]
        size, rva = data_extent
        need(x.end == seq[j+1].a and len(x.ir) == 1 and x.ir[0][0] == 'COPY', 'argument gap')
        space, addr, width = x.ir[0][1]
        need(space == 'ram' and BASE+rva <= addr and addr+width <= BASE+rva+size, 'argument clobber')
        j -= 1
    need(j >= 0 and seq[j].end == seq[j+1].a and len(seq[j].data) == 5 and seq[j].data[0] == 0x68,
         'constant registration argument')
    arg = u32(seq[j].data, 1)
    push(seq[j], imm(arg))
    for x in seq:
        if x.a < seq[i].a:
            need(x.op != 'RET', 'early return')
        for op, _, inputs in x.ir:
            if op in ('BRANCH', 'CBRANCH'):
                target = inputs[0][1]
                need(inputs[0][0] == 'ram' and not (x.a < seq[i].a and target > seq[j].a), 'registration bypass')
    return seq[j].a, arg, i-j-1


def anchored(rows, sites, names):
    def expect(a, data):
        need(rows[a].data == bytes.fromhex(data), f'stack/guard bytes {a:#x}')
    for a, data in ((0x694d8e, 'a1104ba700'), (0x694d93, '3bc6'), (0x694d95, '751b'),
                    (0x694da8, 'c705104ba70002000000'), (0x69572e, 'ff2538458a00'),
                    (0x694c8c, 'ff742404'), (0x694bed, '6a14'), (0x694bef, '6858f09e00'),
                    (0x694c10, 'ff7508'), (0x694c46, 'ff7508'), (0x694c66, '83c41c'),
                    (0x694ca8, 'a128b4a600'), (0x694cad, 'c70424e8b0a600'),
                    (0x694cba, 'a3e8b0a600'), (0x694cd4, '83c414'), (0x694cd7, '85c0'),
                    (0x694cd9, 'a3e4b0a600'), (0x694cde, '7d08'), (0x694ce0, '6a08'),
                    (0x695624, 'b8a49b9900'), (0x695629, 'bfa49b9900'), (0x69562e, '3bc7'),
                    (0x695630, '8bf0'), (0x695632, '730f'), (0x69563a, 'ffd0')):
        expect(a, data)
    for a, val in ((0x694d97, END), (0x694d9c, BEGIN), (0x694cbf, 0xa6b0d8),
                   (0x694cc4, 0xa6b0dc), (0x694cc9, 0xa6b0d4)):
        push(rows[a], imm(val))
        need(rows[a].data == b'\x68'+struct.pack('<I', val), 'pushed bounds/arguments')
    for a in (0x694da6, 0x694da7, 0x694c9b, 0x694c07, 0x694c19, 0x694ce7):
        pop(rows[a])
    push(rows[0x694cb4], ram(0xa6b424))
    push(rows[0x694bed], imm(20))
    need(rows[0x694cad].ir == [['COPY', tmp(41728), [imm(0xa6b0e8)]], store(tmp(41728))], 'argument reuse')
    need(rows[0x694c8c].ir == [['INT_ADD', tmp(30208), [imm(4), ESP]],
         ['LOAD', tmp(94720), [MEM, tmp(30208)]], ['COPY', tmp(267520), [tmp(94720)]],
         DOWN, store(tmp(267520))], 'forwarded argument')
    need(rows[0x694cd4].ir[2] == ['INT_ADD', ESP, [ESP, imm(20)]], 'cdecl cleanup')
    for a, dest in ((0x694d95, 0x694db2), (0x694cde, 0x694ce8), (0x695632, 0x695643)):
        need(sites[a].kind == 'branch' and sites[a].target == dest and
             rows[a].ir[-1][2][0] == ram(dest), 'conditional target')
    for a, dest in ((0x694ca3, ATEXIT), (0x694c90, ONEXIT), (0x694bf4, 0x69557c),
                    (0x694c7d, 0x6955c1), (0x694ce2, 0x6955f8)):
        need(sites[a].target == dest, 'nested target')
    for a in (0x694bff, 0x694c54):
        slot = u32(rows[a].data, 2)
        need(rows[a].ir == [['COPY', reg(24), [ram(slot)]]] and
             sites[a] == Site(ONEXIT, 'stop', 0, 'import-value:'+names[slot]), 'opaque import value')
    need(sites[0x694c97] in (Site(ATEXIT, 'stop', 0, 'instruction:SBB'),
                             Site(ATEXIT, 'native', 0, '')), 'SBB status')
    need(sites[0x694da6].owner == START and sites[0x69572e].owner == THUNK, 'outer resume')
    for a in (0x694d8e, 0x694d93, 0x694d97, 0x694d9c, 0x694da6, 0x694da7, 0x694da8):
        need(sites[a] == Site(START, 'native', 0, ''), 'dispatch argument/cleanup status')
    # The direct prologue and epilogue move their own return slots. Check anchors
    # for the size and the caller's forwarded argument, not just their plain RETs.
    for a, data in ((0x695588, '8b442410'), (0x69558c, '896c2410'), (0x695590, '8d6c2410'),
                    (0x695594, '2be0'), (0x6955a7, 'ff75f8'), (0x6955d0, '8be5'),
                    (0x6955d2, '5d'), (0x6955d3, '51')):
        expect(a, data)
    pop(rows[0x6955cb])
    need(rows[0x695590].ir == [['INT_ADD', tmp(30208), [imm(16), ESP]],
                               ['COPY', reg(20), [tmp(30208)]]] and
         rows[0x6955d0].ir == [['COPY', ESP, [reg(20)]]], 'frame base')
    for a in (0x694c10, 0x694c46):
        need(rows[a].ir == [['INT_ADD', tmp(26112), [reg(20), imm(8)]],
            ['LOAD', tmp(94720), [MEM, tmp(26112)]], ['COPY', tmp(267520), [tmp(94720)]],
            DOWN, store(tmp(267520))], 'onexit forwarding slot')
    # The branch over CALL EAX has equal constant bounds and no intervening flag write.
    need(rows[0x695624].ir == [['COPY', reg(0), [imm(0x999ba4)]]] and
         rows[0x695629].ir == [['COPY', reg(28), [imm(0x999ba4)]]] and
         rows[0x695630].ir == [['COPY', reg(24), [reg(0)]]], 'empty-range guard')
    # The three string forms pass this in ECX and only the two PBD forms push a string.
    for a, ptr in ((0x88e825, 0xa53ed4), (0x88e840, 0xa53ef4), (0x88e915, 0xa53f8c)):
        need(rows[a].ir == [['COPY', reg(4), [imm(ptr)]]], 'string this pointer')
    push(rows[0x88e820], imm(0x8a697c))
    push(rows[0x88e910], imm(0x8a7f8c))
    for a in (0x88e860, 0x88e8a0, 0x88e8d0):
        for p in (a, a+2, a+4):
            push(rows[p], imm(0))


def contrast(rows, sites, fn, names):
    # Two counterexamples to equating a local non-stop or a clean graph path with readiness.
    need(rows[0x41f141].ir == [['COPY', reg(0), [ram(0xa67c00)]]] and
         rows[0x41f146].data == b'\x85\xc0' and rows[0x41f148].data == b'\x75\x29' and
         sites[0x41f148] == Site(0x41f120, 'branch', 0x41f173, ''), 'slot 9 conditional')
    need(sites[0x88e955].target == 0x41f120 and sites[0x88e95c].target == 0x620fb0 and
         call(rows[0x41f14f], sites, fn, names) in ('thunk-stop', 'thunk-service') and
         sites[0x41f14f].target == 0x694fd8 and sites[0x41f14f].service in ('', 'allocate_new') and
         jump(rows[0x694fd8], sites, fn, names) == 'iat-tail-stop', 'slot 9 allocation edge')
    need(rows[0x620fb2].data == b'\xc2\x04\x00' and rows[0x620fb2].ir == [
         ['LOAD', EIP, [MEM, ESP]], UP, UP, ['RETURN', None, [EIP]]], 'slot 9 inner cleanup')
    seq = body(fn, rows, 0x88ea50)
    need([x.op for x in seq] == ['MOV'] + ['OR']*11 + ['MOV', 'RET'] and
         all(sites[x.a].kind == 'native' for x in seq[:-1]), 'slot 17 structural closure')


def peer_metadata(meta, sha):
    need(meta['sites_sha256'] == sha, 'wrong peer generation')
    need(meta['authorized'] is False and meta['dispatch_gate'] == {'site': hex(DISPATCH), 'reason': GATE},
         'peer dispatch policy')


def check_peer(path, roots, registrations, sites):
    with path.open(encoding='utf-8', newline='') as f:
        records = list(csv.DictReader(f, delimiter='\t'))
    need([(int(r['slot_index']), int(r['slot_va'], 16), int(r['root'], 16)) for r in records] ==
         [(i, BEGIN+4*i, a) for a, i in roots.items()], 'peer ordered table')
    for r, va in zip(records, FIRST):
        need((r['class'], r['first_site'], r['first_effect'], r['first_owner'], r['call_path']) ==
             ('blocked-certain', hex(va), sites[va].why, hex(sites[va].owner),
              '0x694ca3>0x694c90' if va == FIRST[0] else ''), 'peer prefix')
    ninth = records[8]
    need(ninth['class'] == 'open-path' and records[16]['class'] == 'closed', 'peer slot 9/17 contrast')
    service = sites[0x41f14f].service
    need(('41f14f:o' in ninth['candidates']) == (not service) and
         (not service or service in ninth['services'].split(';')), 'peer slot 9 allocation edge')
    for marker in (sites[0x694bff].why, 'instruction:SBB'):
        reported = {int(r['root'], 16) for r in records if marker in r['required_families'].split(';')}
        expected = set() if marker == 'instruction:SBB' and sites[0x694c97].kind != 'stop' else set(registrations)
        need(reported == expected, 'peer registration-required set')
    return 'ordered roots, seven first blockers, slot 9/17 contrast and registration-required sets only'


def review(args):
    raw = pinned(IMAGE, IMAGE_SHA)
    roots, names, extent = pe(raw)
    fn = Functions()
    need(not fn.thunks.intersection(roots), 'table thunk')
    rows = listing(raw, fn, roots)
    sites = ledger(args.sites, args.sha256, rows, fn)
    service_labels(args.sites, args.sha256, rows, sites, raw, names)
    seqs = {a: body(fn, rows, a) for a in roots}
    regs = {}
    for a, seq in seqs.items():
        for i, x in enumerate(seq):
            if x.op == 'CALL' and x.data[0] == 0xe8 and rel(x) == ATEXIT:
                need(a not in regs and len(fn.bodies[a]) == 1, 'registration layout')
                p, arg, gap = registration(seq, i, extent)
                regs[a] = (p, arg, gap, x.a, x.end)
    need(len(regs) == len({r[1] for r in regs.values()}) == 855, 'registration count')
    for a in HELPERS | {arg for _, arg, *_ in regs.values() if arg in fn.bodies}:
        seqs[a] = body(fn, rows, a)
    seqs[START] = [x for x in rows.values() if x.owner == START]
    kinds = Counter()
    for seq in seqs.values():
        for x in seq:
            if x.op == 'CALL':
                kinds[call(x, sites, fn, names)] += 1
            elif x.op == 'JMP':
                kinds[jump(x, sites, fn, names)] += 1
            elif x.op == 'RET':
                ret(x, sites[x.a])
                kinds['ret'] += 1
    anchored(rows, sites, names)
    contrast(rows, sites, fn, names)
    records, terminals, resumes = [], Counter(), Counter()
    for a, (p, arg, gap, at, resume) in regs.items():
        if arg not in fn.bodies:
            need(arg in rows and not rows[arg].owner and not sites[arg].owner, 'orphan argument')
            terminal, end, dest = 'orphan-entry', '', ''
        else:
            need(arg not in fn.thunks and len(fn.bodies[arg]) == 1, 'argument owner range')
            last = seqs[arg][-1]
            need(last.op in ('JMP', 'RET'), 'terminal form')
            terminal = 'ret' if last.op == 'RET' else jump(last, sites, fn, names)
            end = hex(last.a)
            dest = hex(sites[last.a].target) if sites[last.a].target else ''
        terminals[terminal] += 1
        x = rows[resume]
        need(sites[resume].kind == 'native', 'registration resume status')
        if x.op == 'POP':
            pop(x)
            cleanup = 4
        elif x.op == 'ADD':
            need(x.data[:2] == b'\x83\xc4' and x.data[2] in (4, 8, 20) and
                 x.ir[2] == ['INT_ADD', ESP, [ESP, imm(x.data[2])]], 'registration cleanup')
            cleanup = x.data[2]
        else:
            need(x.a == 0x694ca8 and x.op == 'MOV', 'unrecognized registration resume')
            cleanup = 0
        resumes[f'{x.op}:{cleanup}'] += 1
        records.append(dict(index=roots[a], slot=hex(BEGIN+4*roots[a]), root=hex(a), push=hex(p),
                            argument=hex(arg), intervening_stores=gap, registration_call=hex(at),
                            encoded_resume=hex(resume), resume_op=x.op, immediate_cleanup_bytes=cleanup,
                            argument_last_va=end, argument_last_class=terminal, other_owner=dest))
    need(len(records) == 855 and terminals == {'orphan-entry': 127, 'ret': 216,
         'other-owner-tail': 443, 'iat-tail-stop': 69}, 'registration terminal census')
    for a, first in zip(PREFIX, FIRST):
        seq = seqs[a]
        need(seq[-1].op == 'RET' and sum(x.op == 'RET' for x in seq) == 1, 'initializer terminal')
        if a != PREFIX[0]:
            need(next(x.a for x in seq if x.op == 'CALL') == first and first < regs[a][0] and
                 all(sites[x.a].kind == 'native' for x in seq if x.a < first), 'registration order')
        need(sites[first].kind == 'stop', 'prefix status changed: review required')
    for a, stop in ((PREFIX[0], 0x694ca3), (ATEXIT, 0x694c90), (ONEXIT, FIRST[0]), (0x69557c, 0x6955c0)):
        need(all(sites[x.a].kind == ('call' if x.a == 0x694bf4 else 'native')
                 for x in seqs[a] if x.a < stop), 'nested prefix changed')
    result = dict(scope='Static transfer and registration shapes, not execution, completion, or authorization.',
                  authorized=False, ledger_sha256=args.sha256, table_sha256=TABLE_SHA, table_words=1954,
                  table_nonzero=len(roots), split_roots=[hex(a) for a in roots if len(fn.bodies[a]) > 1],
                  entry_status=Counter(sites[a].kind for a in roots), transfer_shapes=kinds,
                  registration_sites=len(regs), argument_last_class=terminals, registration_resume=resumes,
                  intervening_stores=Counter(x[2] for x in regs.values()),
                  first_seven=[dict(**r, first_stop=hex(a), reason=sites[a].why) for r, a in zip(records, FIRST)],
                  watch=[dict(va=hex(a), owner=hex(sites[a].owner), kind=sites[a].kind,
                              reason=sites[a].why, service=sites[a].service,
                              encoded_resume=hex(rows[a].end) if rows[a].op == 'CALL' else None)
                         for a in (DISPATCH, THUNK, 0x694ca3, 0x694c90, 0x694bf4, 0x694bff,
                                   0x694c05, 0x694c13, 0x694c97, 0x694cce, 0x694ce2, 0x69563a,
                                   0x41f14f, 0x694fd8, 0x621393, 0x626a39, 0x626b9c)])
    if args.peer:
        peer_metadata(json.loads(args.peer[0].read_bytes()), args.sha256)
        result['peer_check'] = check_peer(args.peer[1], roots, regs, sites)
    if args.controls:
        result['negative_controls'] = controls(raw, rows, sites, fn, names, seqs, extent)
    if args.tsv:
        with args.tsv.open('w', encoding='ascii', newline='') as out:
            writer = csv.DictWriter(out, list(records[0]), delimiter='\t', lineterminator='\n')
            writer.writeheader()
            writer.writerows(records)
    return result


def controls(raw, rows, sites, fn, names, seqs, extent):
    failures = {}
    def reject(label, expected, check, *inputs):
        try:
            check(*inputs)
        except Refused as err:
            need(str(err) == expected, f'{label}: unexpected failure {err}')
            failures[label] = str(err)
        else:
            raise Refused(f'false positive: {label}')

    def overlay(records, key, **fields):
        return ChainMap({key: replace(records[key], **fields)}, records)

    meta = {'sites_sha256': W9_SHA, 'authorized': False, 'dispatch_gate': {'site': hex(DISPATCH), 'reason': GATE}}
    reject('stale ledger', 'wrong peer generation', peer_metadata, meta, '0'*64)
    reject('peer grants callbacks', 'peer dispatch policy', peer_metadata, dict(meta, authorized=True), W9_SHA)
    data = raw[BEGIN-BASE:END-BASE]
    reject('include end sentinel', 'table extent', table, data+b'\0'*4, BEGIN, END+4)
    reject('drop null', 'table extent', table, data[4:], BEGIN+4, END)
    reject('swap roots', 'ordered table digest', table, data[:4]+data[8:12]+data[4:8]+data[12:])
    reject('mutate final slot', 'ordered table digest', table, data[:-1]+b'\xff')
    for label, at, field, changed, expected in (
        ('permit constructor dispatch', DISPATCH, 'kind', 'call', 'offline gate'),
        ('unowned caller', 0x694ca3, 'owner', 0, 'call owner'),
        ('interior direct destination', 0x694ca3, 'target', ATEXIT+4, 'direct target'),
        ('assign CALLIND a target', 0x694c05, 'target', ONEXIT, 'spurious indirect target'),
        ('grant opaque call', 0x694c05, 'kind', 'call', 'indirect denial'),
        ('grant import thunk', 0x694ce2, 'kind', 'call', 'thunk denial'),
        ('wrong IAT name', 0x88e82a, 'why', 'import:MSVCR80.dll!_onexit', 'import classification')):
        reject(label, expected, call, rows[at], overlay(sites, at, **{field:changed}), fn, names)
    for at in (0x694ca3, 0x694c05, 0x694cce, 0x69563a):
        x = rows[at]
        reject(f'cross-owner resume {at:x}', 'resume not owned by caller', call, x,
               overlay(sites, x.end, owner=START), fn, names)
        bad = replace(x, ir=[*x.ir[:-2], store(imm(0x694da6)), x.ir[-1]])
        reject(f'outer word as nested resume {at:x}', 'direct return/target IR' if at == 0x694ca3
               else 'indirect source/return IR', call, bad, sites, fn, names)
    reject('unbound service on thunk', 'thunk denial', call, rows[0x41f14f],
           overlay(sites, 0x41f14f, kind='service', service='', why=''), fn, names)
    reject('ordinary call to import thunk', 'thunk denial', call, rows[0x41f14f],
           overlay(sites, 0x41f14f, kind='call', service='', why=''), fn, names)
    x = rows[0x694c05]
    reject('wrong source register', 'indirect source/return IR', call,
           replace(x, data=b'\xff\xd0'), sites, fn, names)
    reject('nested RET 4 used as initializer RET', 'plain RET', ret, rows[0x620fb2], sites[0x620fb2])
    reject('tail as return', 'indirect tail', jump, rows[0x89cba5],
           ChainMap({0x89cba5: Site(0x89cba0, 'ret', 0, '')}, sites), fn, names)
    reject('orphan argument', 'not an owner entry', body, fn, rows, 0x89cd10)
    seq = list(seqs[0x88e860])
    i = next(i for i, x in enumerate(seq) if x.a == 0x88e891)
    seq[i-1] = replace(seq[i-1], ir=[['COPY', ESP, [imm(0)]]])
    reject('interleaving ESP writes', 'argument clobber', registration, seq, i, extent)
    for at, label, why in ((0x694cad, 'lost reused argument', 'argument reuse'),
                           (0x694c8c, 'wrong forwarding slot', 'forwarded argument'),
                           (0x694c46, 'wrong branch forwarding slot', 'onexit forwarding slot'),
                           (0x695590, 'lost shifted frame base', 'frame base'),
                           (0x695630, 'clobbered empty-range guard', 'empty-range guard'),
                           (0x88e840, 'lost ECX argument', 'string this pointer')):
        reject(label, why, anchored, overlay(rows, at, ir=[]), sites, names)
    return failures


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sites', type=Path, default=W9)
    parser.add_argument('--sha256', default=W9_SHA)
    parser.add_argument('--peer', type=Path, nargs=2, metavar=('JSON', 'TSV'), help='CtorFrontier receipts, data only')
    parser.add_argument('--controls', action='store_true')
    parser.add_argument('--tsv', type=Path, help='write argument-site evidence')
    print(json.dumps(review(parser.parse_args()), indent=2))
