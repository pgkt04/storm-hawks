"""Read-only second opinion on the two sho CRT callback tables and their W5 owners.

Everything is read as inert bytes: a local PE field reader and a raw relative/absolute operand decoder
are compared with the W5 listing. Nothing from the image, the listing helper or any wave script is
imported or run, and a matching row never authorises a call.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
from pathlib import Path
import struct
import sys

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e'
LISTING = 'sho.text.jsonl.gz'
BAND = 65536
# phase: (push end, push begin, call, thunk, IAT slot, import name, begin, end)
TABLES = {
    'C': (0x694d6e, 0x694d73, 0x694d78, 0x695734, 0x8a4534, '_initterm_e', 0x8a68d4, 0x8a68e0),
    'C++': (0x694d97, 0x694d9c, 0x694da1, 0x69572e, 0x8a4538, '_initterm', 0x8a4a48, 0x8a68d0),
}
C_ROOTS = (0x694ec8, 0x6958aa)
BOOT = (0x694faa, 0x694ce9)
WINMAIN = 0x4014b0
REGS = 'eax ecx edx ebx esp ebp esi edi'.split()
JCC = 'jo jno jb jae je jne jbe ja js jns jp jnp jl jge jle jg'.split()


def check(ok, why):
    if not ok:
        raise ValueError(why)


class PE:
    """Minimal PE32 view; a VA must fall in exactly one section's file-backed or zero-fill bytes."""

    def __init__(self, data):
        self.data = data
        check(data[:2] == b'MZ', 'no MZ')
        self.nt = self.at('<I', 60)
        check(data[self.nt:self.nt + 4] == b'PE\0\0', 'no PE signature')
        count, opt_size = self.at('<H', self.nt + 6), self.at('<H', self.nt + 20)
        self.opt = self.nt + 24
        check(self.at('<H', self.opt) == 0x10b, 'not PE32')
        self.entry, self.base = self.at('<I', self.opt + 16), self.at('<I', self.opt + 28)
        self.headers = self.at('<I', self.opt + 60)
        self.ndirs = self.at('<I', self.opt + 92)
        self.sections = []
        for i in range(count):
            p = self.opt + opt_size + 40 * i
            vsize, rva, rsize, raw = struct.unpack_from('<4I', data, p + 8)
            self.sections.append((data[p:p + 8].rstrip(b'\0').decode('ascii'), self.base + rva, vsize, raw,
                                  rsize, self.at('<I', p + 36)))

    def at(self, fmt, offset):
        return struct.unpack_from(fmt, self.data, offset)[0]

    def directory(self, i):
        check(i < self.ndirs, 'no such data directory')
        return struct.unpack_from('<2I', self.data, self.opt + 96 + 8 * i)

    def locate(self, va):
        """(section, file offset or None for zero fill)"""
        if self.base <= va < self.base + self.headers:
            return 'headers', va - self.base
        hits = [s for s in self.sections if s[1] <= va < s[1] + s[2]]
        check(len(hits) == 1, f'{va:#x} is in {len(hits)} sections')
        name, start, _, raw, rsize, _ = hits[0]
        return name, raw + va - start if va - start < rsize else None

    def read(self, va, size):
        name, offset = self.locate(va)
        if offset is None:
            return bytes(size)
        check(self.locate(va + size - 1) == (name, offset + size - 1), f'{va:#x} crosses a boundary')
        return self.data[offset:offset + size]

    def u32(self, va):
        return struct.unpack('<I', self.read(va, 4))[0]

    def rights(self, name):
        flags = next(s[5] for s in self.sections if s[0] == name)
        return ''.join(c for c, bit in (('r', 30), ('w', 31), ('x', 29)) if flags >> bit & 1)

    def imports(self):
        out, rva = {}, self.directory(1)[0]
        while True:
            lookup, _, _, name, slots = struct.unpack('<5I', self.read(self.base + rva, 20))
            if not (lookup or name or slots):
                return out
            check(lookup and slots, 'import descriptor lacks a lookup table')
            module = self.text(self.base + name)
            i = 0
            while hint := self.u32(self.base + lookup + 4 * i):
                label = f'#{hint & 0xffff}' if hint >> 31 else self.text(self.base + hint + 2)
                slot = self.base + slots + 4 * i
                check(slot not in out, 'import slot named twice')
                out[slot] = f'{module}!{label}'
                i += 1
            rva += 20

    def text(self, va):
        offset = self.locate(va)[1]
        return self.data[offset:self.data.index(b'\0', offset)].decode('ascii')


def flow(raw, va):
    """Control transfer from raw bytes: (kind, target or slot or None, length), or None for other opcodes."""
    op = raw[0]
    if op in (0xe8, 0xe9):
        return 'call' if op == 0xe8 else 'jmp', (va + 5 + struct.unpack_from('<i', raw, 1)[0]) & 0xffffffff, 5
    if op == 0xeb or 0x70 <= op < 0x80 or 0xe0 <= op < 0xe4:
        return 'jmp' if op == 0xeb else 'jcc', va + 2 + struct.unpack_from('<b', raw, 1)[0], 2
    if op == 0x0f and 0x80 <= raw[1] < 0x90:
        return 'jcc', (va + 6 + struct.unpack_from('<i', raw, 2)[0]) & 0xffffffff, 6
    if op == 0xff and raw[1] >> 3 & 7 in (2, 4):
        kind = 'icall' if raw[1] >> 3 & 7 == 2 else 'ijmp'
        return kind, struct.unpack_from('<I', raw, 2)[0] if raw[1] & 0xc7 == 5 else None, None
    if op in (0xc3, 0xc2):
        return 'ret', None, 1 if op == 0xc3 else 3
    return None


def pcode_flow(ops):
    """The same facts as flow(), only from listing p-code."""
    out = None
    for op, _, args in ops:
        if op in ('CALL', 'BRANCH', 'CBRANCH') and args[0][0] == 'ram':
            out = {'CALL': 'call', 'BRANCH': 'jmp', 'CBRANCH': 'jcc'}[op], args[0][1]
        elif op in ('CALLIND', 'BRANCHIND'):
            node, slot = args[0], None
            for prior, dest, src in ops:
                if prior == 'COPY' and dest == node and src[0][0] == 'ram':
                    slot = src[0][1]
            out = 'icall' if op == 'CALLIND' else 'ijmp', node[1] if node[0] == 'ram' else slot
        elif op == 'RETURN':
            out = 'ret', None
    return out


def decode(raw, va):
    """Tiny whitelist decoder for bodies the listing does not cover: (length, text). Unknown bytes reject."""
    op = raw[0]
    f = flow(raw, va)
    if f:
        kind = JCC[(raw[1] if op == 0x0f else op) & 15] if f[0] == 'jcc' and op < 0xe0 else f[0]
        name = kind if f[1] is None else f'{kind} {f[1]:#x}'
        if f[2]:
            return f[2], name
        if f[1] is not None:
            return 6, name
        check(raw[1] >> 6 == 3, f'unsupported indirect form at {va:#x}')
        return 2, f'{f[0]} {REGS[raw[1] & 7]}'
    if 0x50 <= op < 0x60:
        return 1, ('push ' if op < 0x58 else 'pop ') + REGS[op & 7]
    if op == 0x68:
        return 5, f'push {struct.unpack_from("<I", raw, 1)[0]:#x}'
    if 0xb8 <= op < 0xc0:
        return 5, f'mov {REGS[op & 7]},{struct.unpack_from("<I", raw, 1)[0]:#x}'
    reg, rm = REGS[raw[1] >> 3 & 7], REGS[raw[1] & 7]
    if raw[1] >> 6 == 3 and op in (0x33, 0x3b, 0x8b, 0x85):
        return 2, f'{ {0x33: "xor", 0x3b: "cmp", 0x8b: "mov", 0x85: "test"}[op]} {reg},{rm}'
    if op == 0x8b and raw[1] >> 6 == 0 and raw[1] & 7 not in (4, 5):
        return 2, f'load {reg},[{rm}]'
    if op == 0x83 and raw[1] >> 6 == 3:
        return 3, f'{"add or adc sbb and sub xor cmp".split()[raw[1] >> 3 & 7]} {rm},{raw[2]:#x}'
    raise ValueError(f'unsupported bytes at {va:#x}')


def gap_body(read, start):
    """Reachable whitelist decode of one uncovered callee, checked to be contiguous."""
    out, todo = {}, [start]
    while todo:
        va = todo.pop()
        while va not in out:
            raw = read(va, 15)
            size, text = decode(raw, va)
            out[va] = size, text
            f = flow(raw, va)
            if f and f[0] == 'jcc':
                todo.append(f[1])
            if f and f[0] in ('ret', 'ijmp', 'jmp'):
                if f[0] == 'jmp':
                    todo.append(f[1])
                break
            va += size
    order = sorted(out)
    check(order[0] == start and all(a + out[a][0] == b for a, b in zip(order, order[1:])), 'split or overlapping body')
    return [(va, *out[va]) for va in order]


def empty_walk(rows):
    """Bounds of an ascending callback walk whose two immediate bounds are equal, else None.

    The JAE skipping the loop is then always taken, so the indirect call cannot be reached through this entry.
    """
    text = [r[2] for r in rows]
    for i in range(len(text) - 4):
        a, b, c = text[i:i + 3]
        if a.startswith('mov eax,') and b.startswith('mov edi,') and c == 'cmp eax,edi' and text[i + 4].startswith('jae '):
            return (a[8:], b[8:]) if a[8:] == b[8:] else None
    return None


class Listing:
    """Own reader: verified metadata, then one decompression per requested band."""

    def __init__(self, directory):
        self.file = directory / LISTING
        self.meta = json.loads((directory / 'index.json').read_bytes())
        check(self.meta['sha256'] == IMAGE, 'listing is for another image')
        table = (directory / (LISTING + '.tsv')).read_bytes()
        check(hashlib.sha256(table).hexdigest() == self.meta['artifacts'][LISTING + '.tsv'], 'band table digest')
        self.rows = {int(r['band_va'], 16): r for r in csv.DictReader(table.decode('ascii').splitlines(), delimiter='\t')}
        self.cache = {}

    def band(self, va):
        base = va // BAND * BAND
        if base not in self.cache:
            row = self.rows[base]
            with self.file.open('rb') as f:
                f.seek(int(row['file_offset']))
                blob = f.read(int(row['compressed_bytes']))
            check(hashlib.sha256(blob).hexdigest() == self.meta['bands'][row['band_va']], 'band digest')
            self.cache[base] = {int(x[1:x.index(b',')]): x for x in gzip.decompress(blob).splitlines()}
        return self.cache[base]

    def get(self, va):
        line = self.band(va).get(va)
        return line and json.loads(line)


def owners(rows):
    """Entry map and disjoint half-open spans from functions.tsv rows."""
    entries, spans = {}, []
    for r in rows:
        va, size, inside = int(r['entry_va'], 16), 0, False
        check(va not in entries, 'duplicate entry')
        parts = []
        for part in r['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in part.split('-'))
            check(lo <= hi, 'reversed range')
            parts.append((lo, hi + 1))
            size += hi + 1 - lo
            inside |= lo <= va <= hi
        check(inside, f'{va:#x} does not contain its entry')
        check(size == int(r['body_byte_count']), f'{va:#x} body size')
        entries[va] = r, parts
        spans += ((lo, hi, va) for lo, hi in parts)
    spans.sort()
    check(all(a[1] <= b[0] for a, b in zip(spans, spans[1:])), 'overlapping owners')
    return entries, spans


def owner(spans, va):
    i = bisect_right(spans, (va, 1 << 33, 0)) - 1
    return spans[i][2] if i >= 0 and spans[i][0] <= va < spans[i][1] else None


def body(pe, listing, parts):
    """Gap-free instruction walk with every transfer decoded twice. Yields (va, length, mnemonic, ops, flow)."""
    for lo, hi in parts:
        va = lo
        while va < hi:
            row = listing.get(va)
            check(row is not None, f'no instruction header at {va:#x}')
            check(va + row[1] <= hi, f'{va:#x} crosses its range')
            raw = pe.read(va, row[1])
            a = flow(raw, va)
            b = pcode_flow(row[3])
            check((a and a[:2]) == b, f'{va:#x}: bytes say {a}, listing says {b}')
            check(not a or a[2] in (None, row[1]), f'{va:#x}: transfer length')
            yield va, row[1], row[2], row[3], b
            va += row[1]


def absolute(ops, lo, hi):
    """Distinct image addresses named by one instruction's p-code: (va, access)."""
    out = set()
    for op, dest, args in ops:
        if op in ('CALL', 'BRANCH', 'CBRANCH', 'BRANCHIND') and args[0][0] == 'ram':
            args = args[1:]
        if dest and dest[0] == 'ram':
            out.add((dest[1], f'write{dest[2]}'))
        for space, value, width in args:
            if space == 'ram':
                out.add((value, f'read{width}'))
            elif space == 'const' and width == 4 and lo <= value < hi:
                out.add((value, 'address'))
    return out


def managed_flag(pe):
    """Public PE field equivalent of the first C initializer's header test. Raw headers, no p-code."""
    if pe.data[:2] != b'MZ' or pe.at('<I', pe.nt) != 0x4550:
        return 0
    magic = pe.at('<H', pe.nt + 24)
    count, com = {0x10b: (0x74, 0xe8), 0x20b: (0x84, 0xf8)}.get(magic, (None, None))
    if count is None or pe.at('<I', pe.nt + count) <= 14:
        return 0
    return int(pe.at('<I', pe.nt + com) != 0)


def tsv(path):
    with path.open(encoding='ascii', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))


def review(repo, prior):
    data = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    check(hashlib.sha256(data).hexdigest() == IMAGE, 'not the pinned client')
    pe = PE(data)
    export = repo / 'runs/sho-bringup-913311e/export'
    raw = (export / 'functions.tsv').read_bytes()
    check(hashlib.sha256(raw).hexdigest() == FUNCTIONS, 'functions.tsv digest')
    entries, spans = owners(csv.DictReader(raw.decode('utf-8').splitlines(), delimiter='\t'))
    listing = Listing(export / 'indexed')
    # W4 guest .rdata must be these bytes with only its import directory cleared.
    guest = json.loads((repo / 'runs/sho-whole-913311e/generated/image_data.json').read_bytes())
    _, start, vsize, offset, rsize, _ = next(s for s in pe.sections if s[0] == '.rdata')
    block, (iat, size) = bytearray(data[offset:offset + min(vsize, rsize)]), pe.directory(12)
    check(pe.base + iat + size == TABLES['C++'][6], 'C++ table does not start at the IAT end')
    block[pe.base + iat - start:pe.base + iat - start + size] = bytes(size)
    check(hashlib.sha256(block).hexdigest() in json.dumps(guest), 'W4 .rdata digest')
    imports = pe.imports()
    recovered = {int(r['va'], 16): (r['kind'], r['disposition']) for r in tsv(export / 'recovered.tsv')}
    text = next(s for s in pe.sections if s[0] == '.text')
    report = {'image': IMAGE, 'functions': FUNCTIONS, 'entries': len(entries), 'tables': {}}

    # The other two witnesses keep their own slot order, including nulls.
    ledger = [(r['phase'], int(r['slot_va'], 16), int(r['target_va'], 16)) for r in tsv(prior)]
    wave1 = [(int(r['slot_va'], 16), int(r['target_va'], 16))
             for r in tsv(repo / 'runs/sho-wave1-913311e/output/CrtRoots/table.tsv')]
    slots, roots = [], {}
    for phase, (p_end, p_begin, call, thunk, iat, name, begin, end) in TABLES.items():
        for va, value in ((p_end, end), (p_begin, begin)):
            check(pe.read(va, 5) == b'\x68' + struct.pack('<I', value), f'{va:#x} is not the bound push')
        check(flow(pe.read(call, 5), call)[:2] == ('call', thunk), 'table call')
        check(flow(pe.read(thunk, 6), thunk)[:2] == ('ijmp', iat), 'table thunk')
        check(imports[iat] == f'MSVCR80.dll!{name}', 'table helper')
        check(entries[thunk][0]['thunk'] == '1', 'helper thunk owner')
        words = [(phase, va, pe.u32(va)) for va in range(begin, end, 4)]
        check(words == [r for r in ledger if r[0] == phase], f'{phase} differs from prior slots')
        if phase == 'C++':
            check([w[1:] for w in words] == wave1, 'C++ differs from Wave 1')
        live = [w[2] for w in words if w[2]]
        check(len(live) == len(set(live)), 'repeated callback')
        section = {pe.locate(w[1])[0] for w in words}
        check(section == {'.rdata'} and 'w' not in pe.rights('.rdata'), 'table is not in read-only data')
        check(not any(w[1] in imports for w in words), 'table overlaps the IAT')
        roots.update((va, phase) for va in live)
        slots += words
        report['tables'][phase] = {
            'begin': hex(begin), 'end_exclusive': hex(end), 'slots': len(words), 'null': len(words) - len(live),
            'nonnull': len(live), 'first_nonnull': hex(live[0]), 'last_nonnull': hex(live[-1]),
            'word_at_end': hex(pe.u32(end)),
            'null_runs': len([1 for a, b in zip([(0, 0, 1)] + words, words) if a[2] and not b[2]])}
    check(len(ledger) == len(slots), 'extra prior slots')
    check({va for va, k in recovered.items() if k[0] == 'initializer'} == set(roots), 'recovered roots')
    report['disposition'] = dict(Counter(recovered[v][1] for v in roots))

    def target_status(va):
        own = owner(spans, va)
        if own == va:
            return 'thunk-entry' if entries[va][0]['thunk'] == '1' else 'entry'
        if own is not None:
            return 'interior'
        return 'unowned-decoded' if listing.get(va) else 'unowned-undecoded'

    def transfer(va, f, root):
        kind, where = f
        if kind == 'icall' or kind == 'ijmp':
            if where is None:
                return 'computed', ''
            if where in imports:
                return 'import', imports[where]
            section, offset = pe.locate(where)
            return ('cell-zero' if pe.u32(where) == 0 else 'cell-nonzero'), section
        return target_status(where), entries[where][0]['name'] if where in entries else ''

    edges, ends, names, kinds = [], Counter(), Counter(), Counter()
    missing, insns = defaultdict(set), 0
    for root in (*BOOT, *sorted(roots)):
        row, parts = entries[root]
        phase = roots.get(root, 'boot')
        if phase != 'boot':
            check(row['thunk'] == '0', 'root is an import thunk')
            names[row['name_source']] += 1
        own = {}
        for va, size, mnemonic, ops, f in body(pe, listing, parts):
            own[va] = size, f
        insns += len(own)
        for va, (size, f) in own.items():
            falls = not f or f[0] not in ('jmp', 'ijmp', 'ret')
            if falls and va + size not in own:
                ends['falls-out-after-' + (f[0] if f else 'plain')] += 1
                missing['fallthrough'].add(va)
            if f and f[0] == 'ret':
                ends['ret'] += 1
            if not f or f[0] == 'ret' or f[0] in ('jmp', 'jcc') and f[1] in own:
                continue
            status, label = transfer(va, f, root)
            if f[0] in ('jmp', 'jcc'):
                ends['leaves-by-' + f[0]] += 1
            kinds[phase, f[0], status] += 1
            edges.append((phase, root, va, f[0], '' if f[1] is None else hex(f[1]), status, label))
            if status in ('interior', 'unowned-decoded', 'unowned-undecoded'):
                missing[status].add(f[1])
    report['root_name_source'] = dict(names)
    report['instructions_checked'] = insns
    report['exits'] = dict(ends)
    report['outgoing'] = {'/'.join(k): v for k, v in sorted(kinds.items())}
    report['missing'] = {k: sorted(map(hex, v)) for k, v in missing.items()}

    # Startup direct-call closure without WinMain: which callees does W5 still not own?
    todo, seen, gaps = [*BOOT, *C_ROOTS, 0x694c9e], set(), {}
    while todo:
        va = todo.pop()
        if va in seen or va == WINMAIN:
            continue
        seen.add(va)
        if va in entries:
            rows = [f for *_, f in body(pe, listing, entries[va][1])]
            todo += [f[1] for f in rows if f and f[0] in ('call', 'jmp') and owner(spans, f[1]) != va]
            continue
        check(owner(spans, va) is None, f'{va:#x} is an interior target')
        rows = gap_body(pe.read, va)
        callees = [int(t.split()[1], 16) for _, _, t in rows if t.startswith('call ')]
        todo += callees
        slot = next((int(t.split()[1], 16) for _, _, t in rows if t.startswith('ijmp 0x')), None)
        gaps[hex(va)] = {'bytes': sum(r[1] for r in rows), 'instructions': len(rows), 'listing_header': bool(listing.get(va)),
                         'calls': list(map(hex, callees)), 'import': imports.get(slot, ''),
                         'empty_callback_walk': empty_walk(rows), 'decode': [r[2] for r in rows]}
    report['startup_closure'] = {'bodies': len(seen), 'uncovered': gaps}
    # 0x695622 is registered with atexit by the first C++ callback; decode its bytes with the same reader.
    report['exit_walk_695622'] = empty_walk(gap_body(pe.read, 0x695622))
    check(pe.read(0x694c9e, 5) == b'\x68' + struct.pack('<I', 0x695622), 'exit walk registration')

    # First two C callbacks: every absolute operand has to be spelled in the instruction bytes as well.
    cells = []
    for root in C_ROOTS:
        for va, size, mnemonic, ops, f in body(pe, listing, entries[root][1]):
            blob = pe.read(va, size)
            for cell, access in sorted(absolute(ops, pe.base, pe.sections[-1][1] + 0x10000)):
                if f and f[0] == 'call':
                    continue  # its constants are the pushed return VA; the target was checked above
                if f and f[0] == 'icall' and cell == va + size:
                    continue
                check(struct.pack('<I', cell) in blob, f'{va:#x}: {cell:#x} is not an encoded operand')
                section, offset = pe.locate(cell)
                if cell in imports:
                    origin = 'public-import:' + imports[cell]
                    initial = 'loader-bound'
                elif section == 'headers':
                    origin, initial = 'public-format:PE header', 'file'
                elif section == '.text':
                    origin, initial = 'code-address:' + target_status(cell), '-'
                else:
                    origin = 'private-cell:' + pe.rights(section)
                    initial = f'{pe.u32(cell):#x}' + (' (zero-fill)' if offset is None else ' (file)')
                cells.append((root, va, mnemonic, hex(cell), access, section, origin, initial))
    report['managed_flag'] = managed_flag(pe)
    report['c_returns'] = {}
    for root in C_ROOTS:
        rows = list(body(pe, listing, entries[root][1]))
        rets = [i for i, r in enumerate(rows) if r[4] and r[4][0] == 'ret']
        # xor eax,eax immediately before each return: 33 C0
        report['c_returns'][hex(root)] = {
            'rets': len(rets), 'zero': all(pe.read(rows[i - 1][0], rows[i - 1][1]) == b'\x33\xc0' for i in rets)}

    # Absence claims need every encoded reference, so look for these few constants in .text bytes only.
    code = pe.read(text[1], min(text[2], text[4]))
    tails = {lo: root for root in roots for lo, _ in entries[root][1] if lo != root}
    direct = defaultdict(list)
    for i in range(len(code) - 4):
        if code[i] in b'\xe8\xe9':
            where = text[1] + i + 5 + struct.unpack_from('<i', code, i + 1)[0]
            if where in tails or hex(where) in gaps:
                direct[where].append(text[1] + i)
    literal = [pe.data[s[3]:s[3] + min(s[2], s[4])] for s in pe.sections if s[0] in ('.text', '.rdata', '.data')]
    report['tail_bodies'] = {hex(va): {
        'root': hex(root), 'encoded_direct_sites': list(map(hex, direct[va])),
        'encoded_pointers': sum(block.count(struct.pack('<I', va)) for block in literal)} for va, root in sorted(tails.items())}
    for va in gaps:
        gaps[va]['encoded_direct_sites'] = list(map(hex, direct[int(va, 16)]))
    refs = []
    wanted = {0x8a68d4, 0x8a68e0, 0x8a4a48, 0x8a68d0, 0xa74b18} | {
        int(c[3], 16) for c in cells if c[6].startswith('private-cell')}
    for value in sorted(wanted):
        at = code.find(struct.pack('<I', value))
        while at >= 0:
            va = text[1] + at
            # Containing listing instruction, at most 14 bytes back.
            site = next((v for v in range(va, va - 15, -1) if (r := listing.get(v)) and v + r[1] >= va + 4), None)
            row = site and listing.get(site)
            named = dict(absolute(row[3], pe.base, pe.sections[-1][1] + 0x10000)).get(value) if row else None
            refs.append((hex(value), hex(va), hex(site) if site else '', row[2] if row else '', named or ('no-operand' if row else 'undecoded'),
                         hex(owner(spans, va)) if owner(spans, va) else 'unowned'))
            at = code.find(struct.pack('<I', value), at + 1)
    report['bands_read'] = len(listing.cache)
    slot_rows = []
    for phase, va, target in slots:
        r = entries.get(target)
        slot_rows.append((phase, hex(va), hex(target), 'null' if not target else recovered[target][1],
                          r[0]['name'] if r else '', r[0]['name_source'] if r else '', r[0]['body_byte_count'] if r else ''))
    return report, slot_rows, edges, cells, refs


def save(path, header, rows):
    with path.open('w', encoding='ascii', newline='') as f:
        out = csv.writer(f, delimiter='\t', lineterminator='\n')
        out.writerow(header.split())
        out.writerows([hex(x) if isinstance(x, int) else x for x in r] for r in rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--repo', type=Path, required=True)
    ap.add_argument('--prior', type=Path, required=True, help='InitTables/ordered_slots.tsv')
    ap.add_argument('--out', type=Path, required=True)
    args = ap.parse_args()
    try:
        report, slots, edges, cells, refs = review(args.repo, args.prior)
    except (ValueError, KeyError, struct.error) as error:
        print(f'rejected: {error}', file=sys.stderr)
        return 1
    save(args.out / 'slots.tsv', 'phase slot_va target_va disposition name name_source body_bytes', slots)
    save(args.out / 'edges.tsv', 'phase root_va site_va kind target_or_slot status label', edges)
    save(args.out / 'c_cells.tsv', 'root_va site_va mnemonic cell_va access section origin initial', cells)
    save(args.out / 'references.tsv', 'value operand_va instruction_va mnemonic access owner_va', refs)
    (args.out / 'report.json').write_text(json.dumps(report, indent=1) + '\n', encoding='ascii')
    print(json.dumps(report, indent=1))
    return 0


if __name__ == '__main__':
    sys.exit(main())
