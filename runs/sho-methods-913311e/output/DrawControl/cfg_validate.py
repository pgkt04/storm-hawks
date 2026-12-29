"""Read-only CFG extent control. No instruction or P-Code evaluation, no dispatch permission."""
import argparse
import gzip
import hashlib
import json
import re
import struct
from collections import defaultdict
from pathlib import Path
from typing import NamedTuple


class Refused(ValueError):
    pass


def need(condition, reason):
    if not condition:
        raise Refused(reason)


BASE = Path('runs/sho-init-913311e/export')
LIST = BASE / 'indexed/sho.text.jsonl.gz'
IDX = LIST.with_suffix('.gz.tsv')
OLD = BASE / 'functions.tsv'
SITES = Path('runs/sho-libraries-913311e/generated/sites.tsv')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    OLD: 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    LIST: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    IDX: '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    SITES: '32451a8d864a04ca1f88928e0bc534ee89a7d9a5da7791c8e951fba9cc0f3547',
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
}
OWNER_HEADER = 'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
ROOT_HEADER = 'entry\tcell\trun_start\trun_end\tknown\treason'
JCC = 'JO JNO JC JNC JZ JNZ JBE JA JS JNS JP JNP JL JGE JLE JG'.split()


def fields(lines, header):
    need(lines and lines[0] == header, 'wrong header')
    count = len(header.split('\t'))
    for line in lines[1:]:
        parts = line.split('\t')
        need(len(parts) == count and all(parts), 'empty or excess field')
        yield parts


def owners(lines):
    entries, intervals = {}, []
    for row in fields(lines, OWNER_HEADER):
        entry, _, thunk, _, count, spans = row
        need(re.fullmatch('[0-9a-fA-F]{8}', entry) and thunk in ('0', '1') and count.isdecimal(), 'owner syntax')
        e = int(entry, 16)
        need(e not in entries, f'duplicate entry {e:#x}')
        ranges = []
        for part in spans.split(';'):
            need(re.fullmatch('[0-9a-fA-F]{8}-[0-9a-fA-F]{8}', part), 'range syntax')
            a, b = (int(s, 16) for s in part.split('-'))
            need(a <= b and (not ranges or ranges[-1][1] < a), 'reversed, overlapping or unmerged range')
            ranges.append((a, b + 1))
            intervals.append((a, b + 1, e))
        need(any(a <= e < z for a, z in ranges), f'entry outside ranges {entry}')
        need(sum(z - a for a, z in ranges) == int(count), f'byte count {entry}')
        entries[e] = (row, ranges)
    intervals.sort()
    need(all(a[1] <= b[0] for a, b in zip(intervals, intervals[1:])), 'shared bytes')
    return entries, intervals


class Node(NamedTuple):
    end: int
    mnemonic: str
    target: int | None
    reason: str
    ops: int
    previous: tuple


def transfer(pc, mnemonic, code):
    """Decode only literal near control encodings for the pinned x86 listing."""
    n, b = len(code), code[0]
    if mnemonic == 'RET':
        need(code in (b'\xc3', b'\xf3\xc3') or (n == 3 and b == 0xc2), f'RET at {pc:#x}')
    elif mnemonic in ('CALL', 'JMP') and b == 0xff:
        need(n >= 2 and ((code[1] >> 3) & 7) == (2 if mnemonic == 'CALL' else 4), f'FF at {pc:#x}')
    elif mnemonic in ('CALL', 'JMP'):
        need((b, n) in ([(0xe8, 5)] if mnemonic == 'CALL' else [(0xe9, 5), (0xeb, 2)]), f'near at {pc:#x}')
        return pc + n + int.from_bytes(code[1:], 'little', signed=True)
    elif mnemonic.startswith('J'):
        short = n == 2 and 0x70 <= b <= 0x7f
        need(short or (n == 6 and b == 15 and 0x80 <= code[1] <= 0x8f), f'Jcc at {pc:#x}')
        need(JCC[code[0 if short else 1] & 15] == mnemonic, f'Jcc name at {pc:#x}')
        return pc + n + int.from_bytes(code[1 if short else 2:], 'little', signed=True)
    return None


def trace(root, orphan, old, inbound, refs):
    seen, pending, hazards, edges = set(), [root], set(), []
    while pending:
        pc = pending.pop()
        if pc in seen:
            continue
        need(pc in orphan, f'not decoded orphan start {pc:#x}')
        seen.add(pc)
        row = orphan[pc]
        end, m, t = row[:3]
        if m == 'RET':
            edges.append((pc, 'RETURN', None))
            continue
        if m == 'CALL':
            need(t is None or t in old, f'call not to established entry {pc:#x}')
            edges.append((pc, 'CALL' if t is not None else 'CALLIND', t))
        elif m.startswith('J'):
            if t is None:
                need(m == 'JMP', 'indirect conditional')
                hazards.add('unresolved indirect jump')
                edges.append((pc, 'BRANCHIND', None))
            elif t in old:
                edges.append((pc, 'owner-exit', t))
            else:
                edges.append((pc, 'BRANCH' if m == 'JMP' else 'CBRANCH', t))
                pending.append(t)
            if m == 'JMP':
                continue
        need(m not in ('INT', 'INT3', 'HLT', 'UD2') and not m.startswith('LOOP'), 'unknown transfer')
        pending.append(end)
    spans = []
    for pc in sorted(seen):
        row = orphan[pc]
        if spans and spans[-1][1] == pc:
            spans[-1] = spans[-1][0], row.end
        else:
            need(not spans or spans[-1][1] < pc, 'overlapping instructions')
            spans.append((pc, row.end))
        for v in range(pc, row.end):
            for src in inbound.get(v, ()):
                need(v == pc, f'incoming transfer to byte interior {v:#x}')
                if src not in seen:
                    hazards.add(f'external transfer {src:#x}->{v:#x}')
            if v != root and v in refs:
                hazards.add(f'aligned data word names interior {v:#x}')
    need(any(kind in ('RETURN', 'owner-exit', 'BRANCHIND') for _, kind, _ in edges), 'no observed exit')
    if len(spans) != 1 or spans[0][0] != root:
        hazards.add('detached or backward component; tail identity unproved')
    return seen, spans, sorted(edges), hazards


def source(pc, row, ops):
    xfers = [op for op in ops if op[0] in ('BRANCH', 'BRANCHIND', 'CBRANCH', 'CALL', 'CALLIND', 'RETURN')]
    m, t = row.mnemonic, row.target
    if m == 'RET':
        kind = 'RETURN'
    elif m == 'CALL':
        kind = 'CALLIND' if t is None else 'CALL'
    elif m == 'JMP':
        kind = 'BRANCHIND' if t is None else 'BRANCH'
    elif m.startswith('J'):
        kind = 'CBRANCH'
    else:
        need(not xfers, f'nonstandard local/other transfer at {pc:#x}')
        return
    need(len(xfers) == 1 and xfers[0] == ops[-1] and xfers[0][:2] == [kind, None], f'flow shape at {pc:#x}')
    if t is not None:
        need(xfers[0][2][0] == ['ram', t, 4], f'flow target at {pc:#x}')


class Evidence:
    def __init__(self):
        for path, pin in PINS.items():
            with path.open('rb') as f:
                need(hashlib.file_digest(f, 'sha256').hexdigest() == pin, f'wrong input {path}')
        self.image = raw = IMAGE.read_bytes()
        pe = struct.unpack_from('<I', raw, 60)[0]
        self.base = struct.unpack_from('<I', raw, pe + 52)[0]
        start = pe + 24 + struct.unpack_from('<H', raw, pe + 20)[0]
        sections = {}
        for i in range(struct.unpack_from('<H', raw, pe + 6)[0]):
            p = start + i * 40
            name, vs, va, size, off = struct.unpack_from('<8s4I', raw, p)
            if name.rstrip(b'\0') in (b'.text', b'.rdata', b'.data'):
                need(va == off, 'expected identical RVA and file offsets')
                sections[name.rstrip(b'\0')] = (self.base + va, self.base + va + min(vs, size))
        self.rdata = sections[b'.rdata']
        self.text = begin, limit = sections[b'.text']
        self.refs = defaultdict(list)
        for name in (b'.rdata', b'.data'):
            lo, hi = sections[name]
            for a in range(lo, hi - 3, 4):
                t = self.word(a)
                if begin <= t < limit:
                    self.refs[t].append(a)
        self.old, ranges = owners(OLD.read_text(encoding='ascii').splitlines())
        self.orphan, self.inbound, self.stores = {}, defaultdict(list), defaultdict(list)
        cursor, previous = 0, (begin, begin, '')
        with SITES.open('rb') as f:
            next(f)
            for line in f:
                v, n, ops, owner, mnemonic, _, target, reason = line.rstrip(b'\r\n').split(b'\t')
                pc = int(v, 16)
                end = pc + int(n)
                need(previous[1] <= pc < end <= limit, 'overlapping or out-of-section listing')
                while cursor < len(ranges) and ranges[cursor][1] <= pc:
                    cursor += 1
                if cursor < len(ranges) and ranges[cursor][0] < end:
                    lo, hi, entry = ranges[cursor]
                    need(lo <= pc and end <= hi and owner and int(owner, 16) == entry, 'owner mismatch')
                else:
                    need(not owner, 'unexpected owner')
                t = None
                if mnemonic.startswith(b'J') or mnemonic in (b'CALL', b'RET'):
                    t = transfer(pc, mnemonic.decode(), self.code(pc, end))
                    need(t == (int(target, 16) if target else None), f'ledger edge {v!r}')
                    if t is not None:
                        self.inbound[t].append(pc)
                if owner and mnemonic == b'MOV' and end - pc >= 6 and raw[pc-self.base] == 0xc7:
                    modrm = raw[pc-self.base+1]
                    if modrm < 0xc0 and not modrm & 0x38:
                        self.stores[self.word(end - 4)].append(pc)
                if not owner:
                    self.orphan[pc] = Node(end, mnemonic.decode(), t, reason.decode(), int(ops), previous)
                previous = (pc, end, mnemonic)

    def code(self, a, z):
        return self.image[a-self.base:z-self.base]

    def word(self, addr):
        return struct.unpack_from('<I', self.image, addr - self.base)[0]

    def table(self, a, z):
        need(self.rdata[0] <= a < z <= self.rdata[1] and not (a | z) & 3, 'unaligned or out-of-bounds run')
        entries = [self.word(v) for v in range(a, z, 4)]
        need(all(self.text[0] <= t < self.text[1] for t in entries), 'non-text cell')
        return entries

    def corroborated(self, a, z, known):
        # Extent evidence is distinct from evidence for a table boundary.
        return (known and a in self.stores and not any(c in self.stores for c in range(a + 4, z, 4))
                and (z + 4 > self.rdata[1] or z in self.stores or not self.text[0] <= self.word(z) < self.text[1]))

    def verify_listing(self, selected):
        remaining = set(selected)
        bands = {v & ~65535 for v in selected}
        with LIST.open('rb') as f:
            for line in IDX.read_text().splitlines()[1:]:
                va, off, length, *_ = line.split('\t')
                if int(va, 16) not in bands:
                    continue
                f.seek(int(off))
                for raw in gzip.decompress(f.read(int(length))).splitlines():
                    pc = int(raw[1:raw.index(b',')])
                    if pc not in remaining:
                        continue
                    remaining.remove(pc)
                    _, n, m, ops = json.loads(raw)
                    row = self.orphan[pc]
                    need((pc + n, m, len(ops)) == (row.end, row.mnemonic, row.ops), f'listing mismatch {pc:#x}')
                    source(pc, row, ops)
        need(not remaining, 'missing W6 listing row')

    def record(self, e):
        seen, spans, edges, hazards = trace(e, self.orphan, self.old, self.inbound, self.refs)
        components = []
        for a, z in spans:
            prev, end, m = self.orphan[a].previous
            if m not in (b'RET', b'JMP') or self.code(end, a) != b'\xcc' * (a - end):
                hazards.add(f'no independent start boundary at {a:#x}')
            components.append(dict(start=hex(a), end_exclusive=hex(z), previous=hex(prev), padding=a-end,
                                   previous_mnemonic=m.decode(), inbound=[hex(s) for s in self.inbound.get(a, ())]))
        details = []
        for pc, kind, t in edges:
            row = self.orphan[pc]
            code = self.code(pc, row.end)
            item = dict(pc=hex(pc), kind=kind, encoding=code.hex())
            if t is not None:
                item['target'] = hex(t)
            if kind == 'RETURN':
                item['pop'] = int.from_bytes(code[1:], 'little') if code[0] == 0xc2 else 0
            if row.reason:
                item['stop'] = row.reason
            details.append(item)
        return seen, spans, dict(sites=len(seen), bytes=sum(z-a for a, z in spans), components=components,
                                 transfers=details, hold=sorted(hazards), data_words=[hex(c) for c in self.refs[e]])


def proposals(lines, ev):
    roots = {}
    for *numbers, count, reason in fields(lines, ROOT_HEADER):
        need(all(re.fullmatch('0x[0-9a-fA-F]{1,8}', n) for n in numbers) and count.isdecimal(), 'root syntax')
        e, c, a, z = (int(n, 16) for n in numbers)
        need(not roots or e > next(reversed(roots)), 'duplicate or unsorted root')
        entries = ev.table(a, z)
        need(a <= c < z and not c & 3 and ev.word(c) == e, 'wrong cell')
        need(sum(t in ev.old for t in entries) == int(count), 'wrong known count')
        need(ev.corroborated(a, z, int(count)), f'no owned C7 window and existing peer at {a:#x}')
        need(e in ev.orphan, f'not a decoded orphan {e:#x}')
        roots[e] = [hex(c)]
    need(roots, 'no proposed roots')
    return roots


def validate(lines, old, expected):
    current, _ = owners(lines)
    if current.keys() & old.keys():
        need(all(current.get(e) == val for e, val in old.items()), 'old rows changed or absent')
    delta = current.keys() - old.keys()
    need(delta, 'empty delta')
    for e in sorted(delta):
        row, ranges = current[e]
        need(e in expected, f'unverified or held root {e:#x}')
        need(row[2] == '0' and ranges == expected[e], f'thunk or nonexact CFG ranges {e:#x}')
    return len(delta)


def audit(args):
    ev = Evidence()
    scope, tables, supported = defaultdict(list), [], set()
    if args.roots:
        scope = proposals(args.roots.read_text().splitlines(), ev)
        supported.update(scope)
    else:
        for address, words, context in fields(args.windows.read_text().splitlines(), 'base\twords\tcontext'):
            a = int(address, 16)
            z = a + 4 * int(words)
            entries = ev.table(a, z)
            known = sum(e in ev.old for e in entries)
            anchored = bool(ev.corroborated(a, z, known))
            if anchored:
                supported.update(entries)
            tables.append(dict(base=address, context=context, stores=list(map(hex, ev.stores.get(a, ()))),
                               entries=list(map(hex, entries)), old=known, corroborated=anchored))
            for index, e in enumerate(entries):
                if e not in ev.old:
                    scope[e].append(hex(a + 4 * index))
    records, accepted, used = {}, {}, {}
    for e in sorted(scope):
        if e not in ev.orphan:
            records[hex(e)] = dict(cells=scope[e], hold=['not a W10 decoded orphan start'])
            continue
        seen, spans, record = ev.record(e)
        if e not in supported:
            record['hold'].append('no corroborated window with existing peer')
        records[hex(e)] = dict(cells=scope[e], **record)
        for pc in seen:
            need(pc not in used, f'shared body at {pc:#x}')
            used[pc] = e
        if not record['hold']:
            accepted[e] = spans
    ev.verify_listing(used)
    if args.witness:
        check_witness(records, json.loads(args.witness.read_text())['entries'])
    if args.functions:
        count = validate(args.functions.read_text().splitlines(), ev.old, accepted)
    else:
        count = None
    return dict(pins={str(p): pin for p, pin in PINS.items()}, windows=tables, records=records,
                checked_sites=len(used), single_extent_candidates=list(map(hex, accepted)), checked_functions=count)


def check_witness(records, witness):
    need(witness, 'empty witness')
    for key, other in witness.items():
        need(key in records, f'unknown witness {key}')
        row = records[key]
        need(row['cells'] == other['cells'], f'cells {key}')
        need(('components' in row) == ('components' in other), f'listing status {key}')
        if 'components' not in row:
            continue
        parts = row['components']
        need(all(parts[0][k] == other[k] for k in ('previous', 'padding')), f'boundary {key}')
        need([[p['start'], p['end_exclusive']] for p in parts] == other['components'], f'components {key}')
        edges = row['transfers']
        exits = [[x['pc'], x['kind']] for x in edges if x['kind'] in ('RETURN', 'BRANCHIND')]
        tails = [[x['pc'], x['target']] for x in edges if x['kind'] == 'owner-exit']
        need(exits == other['exits'] and tails == other['owned_tail_targets'], f'exits {key}')


def self_test():
    # Purely synthetic intervals, control labels and malformed proposals. No guest data.
    passed = 0

    def reject(fn, *args):
        nonlocal passed
        try:
            fn(*args)
        except Refused:
            passed += 1
        else:
            raise AssertionError(f'{fn.__name__}: expected refusal')

    def node(end, mnemonic, target=None):
        return Node(end, mnemonic, target, '', 1, ())

    rows = {10: node(12, 'JZ', 14), 12: node(14, 'JMP', 10), 14: node(15, 'RET')}
    seen, runs, edges, hold = trace(10, rows, {}, {14: [10], 10: [12]}, {})
    need(seen == {10, 12, 14} and runs == [(10, 15)] and not hold and edges[-1] == (14, 'RETURN', None), 'synthetic loop')
    reject(trace, 11, rows, {}, {}, {})                       # mid-instruction root
    reject(trace, 10, rows, {}, {13: [88]}, {})              # transfer into opcode operand
    reject(trace, 10, rows | {10: node(12, 'JZ', 13)}, {}, {}, {})
    reject(trace, 10, rows | {12: node(14, 'JMP', 21)}, {20}, {}, {})  # owner interior
    reject(trace, 10, rows | {12: node(14, 'CALL', 21)}, {20}, {}, {})
    reject(trace, 10, {10: node(12, 'MOV')}, {12}, {}, {})   # fallthrough into old entry
    reject(trace, 10, {10: node(12, 'JMP', 10)}, {}, {}, {})
    need(trace(10, rows, {}, {14: [88]}, {})[-1], 'missed shared tail')
    need(trace(10, rows, {}, {}, {12: [80]})[-1], 'missed interior data pointer')
    need(trace(10, {10: node(12, 'JMP')}, {}, {}, {})[-1], 'missed unknown jump')
    remote = {10: node(12, 'JMP', 40), 40: node(41, 'RET')}
    split = trace(10, remote, {}, {}, {})
    need(split[1] == [(10, 12), (40, 41)] and split[-1], 'absorbed detached island')
    need(trace(10, {10: remote[10]}, {40}, {}, {})[2] == [(10, 'owner-exit', 40)], 'lost old-entry tail')
    reject(source, 10, rows[10], [['CBRANCH', None, [['ram', 13, 4]]]])
    reject(transfer, 10, 'JNZ', b'\x74\x02')
    reject(transfer, 10, 'CALL', b'\xff\xe1')
    reject(transfer, 10, 'JMP', b'\xe9\x00')
    good = '0000000a\tnew\t0\tDEFAULT\t5\t0000000a-0000000e'
    prior = '00000020\told\t0\tDEFAULT\t1\t00000020-00000020'
    old = owners([OWNER_HEADER, prior])[0]
    expected = {10: runs}
    need(validate([OWNER_HEADER, prior, good], old, expected) == 1, 'valid owner extension')
    for bad in (good[:-1] + 'd', good.replace('5\t', '4\t')[:-1] + 'd', good.replace('5\t', '6\t')[:-1] + 'f',
                good.replace('0\tDEFAULT', '1\tDEFAULT'), good.replace('0a\tnew', '0c\tnew'),
                good.replace('0a-0000000e', '0a-0000000b;0000000c-0000000e'),
                good.replace('0a-0000000e', '0b-0000000f'), good + '\textra'):
        reject(validate, [OWNER_HEADER, bad], old, expected)
    reject(validate, [OWNER_HEADER, good, good], old, expected)
    reject(validate, [OWNER_HEADER, prior.replace('old', 'changed'), good], old, expected)
    reject(validate, [OWNER_HEADER, good], {}, {})
    reject(validate, [OWNER_HEADER], {}, expected)
    print(f'{passed} synthetic refusals; loop, shared-tail, data-pointer, indirect-jump, detached, owner-exit and extension controls passed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    inputs = parser.add_mutually_exclusive_group()
    inputs.add_argument('--windows', type=Path, default=Path(__file__).with_name('windows.tsv'))
    inputs.add_argument('--roots', type=Path, help='check board-format witnessed roots instead of local windows')
    parser.add_argument('--functions', type=Path, help='check nonempty W6-format additions, with all old rows or none')
    parser.add_argument('--witness', type=Path, help='compare independent observations to a DrawWitness receipt')
    parser.add_argument('--self-test', action='store_true', help='synthetic controls only; read no evidence')
    args = parser.parse_args()
    try:
        if args.self_test:
            self_test()
        else:
            print(json.dumps(audit(args), indent=2))
    except Refused as exc:
        raise SystemExit(f'refused: {exc}')
