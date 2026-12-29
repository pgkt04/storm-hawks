"""W25 static local extent review. Read pinned bytes and compare literal forms only.

No disassembly engine, interpreter, external code import or execution of guest code.
No authorities: closed arrivals, selected intersection and runtime checks are separate.
"""
import argparse
from bisect import bisect_left
from collections import Counter
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import struct

W18 = 'runs/sho-lifetime-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W23 = 'runs/sho-data-ops-913311e/'
INDEX = W22 + 'indexed/sho.text.jsonl.gz'
MANIFEST = W22 + 'indexed/index.json'
EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
GUARD = W18 + 'output/NewGuard/per_site.tsv'
WITNESS = W18 + 'output/NewWitness/witness.tsv'
OLD = W18 + 'approved.tsv'
SITES = W23 + 'generated/sites.tsv'
OWNERS = W22 + 'functions.tsv'
PINS = {
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    OLD: '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    GUARD: '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',
    WITNESS: 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',
    OWNERS: '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    MANIFEST: 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    INDEX: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    INDEX + '.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    INDEX + '.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    INDEX + '.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    SITES: '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
    W23 + 'INDEX.json': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
}
HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
BASE, TARGET, SLOT = 0x400000, 0x694fd8, 0x8a4690
NAMES = 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def pin(path, expected):
    h = sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    need(h.hexdigest() == expected, f'digest mismatch: {path}')


def tsv(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def history(repo):
    guards = {int(r['pc'], 16): r for r in tsv(repo / GUARD)}
    witnesses = {int(r['pc'], 16): r for r in tsv(repo / WITNESS)}
    sealed = {int(r['pc'], 16) for r in tsv(repo / OLD)}
    need(len(guards) == 1373 and len(witnesses) == 1374 and len(sealed) == 39, 'historical scope')
    joint, excluded = {}, {}
    for pc, g in guards.items():
        w = witnesses[pc]
        if g['verdict'] == 'proved' and w['decision'] == 'outside-proposal-scope':
            need(pc not in sealed and not any((g['initializer_slot'], g['call_refs'], g['arg_defs'], w['root'], w['phase']))
                 and w['constructor_first_count'] == '0', 'sealed, rooted or nonlocal candidate')
            joint[pc] = g, w
        elif pc not in sealed and g['verdict'] != 'prior':
            excluded[hex(pc)] = [g['reason'], w['decision']]
    need(len(joint) == 986 and len(excluded) == 347, 'inventory partition')
    return joint, excluded


def provider(image):
    # The pinned PE maps .text and .rdata at RVA == file offset; verify before use.
    def u32(i):
        return struct.unpack_from('<I', image, i)[0]
    pe = u32(60)
    need(image[:2] == b'MZ' and image[pe:pe+6] == b'PE\0\0L\x01' and image[pe+24:pe+26] == b'\x0b\x01'
         and u32(pe+52) == BASE, 'PE32/i386')
    sec = pe + 24 + struct.unpack_from('<H', image, pe+20)[0]
    spans = []
    for name, flags in ((b'.text', 0x60000020), (b'.rdata', 0x40000040)):
        size, va, raw, offset = struct.unpack_from('<4I', image, sec+8)
        need(image[sec:sec+8].rstrip(b'\0') == name and va == offset and raw >= size
             and u32(sec+36) == flags, 'section identity')
        spans.append((va, va+size))
        sec += 40
    (text, end), (lo, hi) = spans
    rva = SLOT - BASE
    need(text <= TARGET-BASE <= end-6 and image[TARGET-BASE:TARGET-BASE+6] == b'\xff\x25'+struct.pack('<I', SLOT), 'provider thunk')
    start, size = struct.unpack_from('<II', image, pe+128)
    need(lo <= start < start+size <= hi and size % 20 == 0 and lo <= rva <= hi-4, 'read-only descriptor and slot')
    matches = []
    for offset in range(start, start+size, 20):
        ilt, timestamp, forwarder, dll, iat = struct.unpack_from('<5I', image, offset)
        if not any((ilt, timestamp, forwarder, dll, iat)):
            break
        index = rva - iat
        if index < 0 or index % 4 or not all(u32(i) for i in range(iat, rva, 4)):
            continue
        need(not timestamp and not forwarder and lo <= ilt <= ilt+index <= hi-4 and lo <= iat
             and lo <= dll <= hi-12 and image.startswith(b'MSVCR80.dll\0', dll), 'unbound MSVCR80 import')
        need(all(u32(ilt+i) and u32(ilt+i) == u32(iat+i) for i in range(0, index+4, 4)), 'IAT/ILT divergence')
        name = u32(rva)
        need(lo <= name <= hi-15 and image.startswith(b'??2@YAPAXI@Z\0', name+2), 'scalar operator new name')
        matches.append(dict(descriptor=hex(BASE+offset), lookup_word=hex(BASE+ilt+index), hint_name=hex(BASE+name),
                            target=hex(TARGET), slot=hex(SLOT), symbol='MSVCR80.dll!??2@YAPAXI@Z'))
    else:
        raise ValueError('unterminated descriptor directory')
    need(len(matches) == 1, 'exactly one provider')
    return (BASE+text, BASE+end), matches[0]


LEDGER_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'


def collect(stream, interest, expected):
    header = next(stream)
    need(header == LEDGER_HEADER, 'ledger columns')
    h = sha256(header)
    last = 0
    data, ends = {}, {}
    for line in stream:
        h.update(line)
        va, size, rest = line.split(b'\t', 2)
        x, n = int(va, 16), int(size)
        # Enforce globally, including starts before a PUSH or inside the final operand.
        need(x >= last and 0 < n <= 15, 'overlapping, unsorted or invalid instruction')
        last = x+n
        if x in interest:
            ops, owner, op, kind, target, reason = rest.decode('ascii').rstrip('\n').split('\t')
            need(va == hex(x).encode('ascii') and size == str(n).encode('ascii') and ops == str(int(ops)), 'noncanonical ledger')
            ends[last] = x
            data[x] = n, int(ops), owner, op, kind, target, reason
    need(h.hexdigest() == expected, 'ledger digest mismatch')
    return data, ends


def ledger(path, joint, digest):
    # Max lengths: push 5 + gap 11, call 5 + copy 2 + cleanup 3 + store 7.
    interest = {TARGET}
    for pc in joint:
        interest.update(range(pc-16, pc+17))
    with path.open('rb') as f:
        data, ends = collect(f, interest, digest)
    need(data[TARGET] == (6, 1, hex(TARGET), 'JMP', 'stop', '', 'indirect-or-local-branch'), 'provider stop')
    windows, sites = {}, {TARGET: data[TARGET]}
    for pc in joint:
        try:
            c = data[pc]
            need(c == (5, 3, c[2], 'CALL', 'stop', hex(TARGET), 'call-thunk'), 'provider call stop')
            a = ends[pc]
            pre = [ends[a], a] if data[a][3] == 'MOV' else [a]
            first = pc+5
            clean = first if data[first][3] == 'ADD' else first+data[first][0]
            seq = pre + [pc] + ([first] if clean != first else []) + [clean, clean+3]
            for va in seq:
                row = data[va]
                if va != pc:
                    need(row[2] == c[2] and row[4:] == ('native', '', ''), f'non-native or foreign neighbor {va:#x}')
                need(va not in sites, 'overlapping witnesses')
                sites[va] = row
            windows[pc] = seq
        except (KeyError, ValueError) as err:
            raise ValueError(f'{pc:#x}: ledger window: {err}') from err
    return windows, sites


def check_owners(repo, sites, windows, text):
    owner = {}
    interiors = set()
    for seq in windows.values():
        interiors.update(range(seq[0]+1, seq[-1]+sites[seq[-1]][0]))
    for va, (n, _, entry, *_) in sites.items():
        need(text[0] <= va < va+n <= text[1], 'non-text window')
        for i in range(va, va+n):
            need(i not in owner, 'shared bytes')
            owner[i] = int(entry, 16)
    keys = sorted(owner)
    for row in tsv(repo / OWNERS):
        entry = int(row['entry_va'], 16)
        need(entry not in interiors, f'entry inside window {entry:#x}')
        for bounds in row['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in bounds.split('-'))
            i = bisect_left(keys, lo)
            while i < len(keys) and keys[i] <= hi:
                addr = keys[i]
                need(owner.pop(addr, None) == entry and row['thunk'] == str(int(entry == TARGET)), f'owner mismatch {addr:#x}')
                i += 1
    need(not owner, 'unowned window bytes')
    return len(keys)-6


def typed_records(repo, sites):
    # The sidecar is one byte per space operand, NOT the width of its STORE value.
    manifest = json.loads((repo / MANIFEST).read_bytes())
    need(manifest['sha256'] == PINS[EXE] and manifest['language'] == 'x86:LE:32:default' and manifest['ram_id'] == 417,
         'typed export identity')
    for suffix in ('', '.widths', '.tsv', '.registers.tsv'):
        key = INDEX + suffix
        need(manifest['artifacts'][Path(key).name] == PINS[key], 'typed artifact identity')
    selectors = {(int(r['offset'], 16), int(r['bytes'])): r['name'] for r in tsv(repo / (INDEX+'.registers.tsv'))}
    need(all(selectors[4*i, 4] == n for i, n in enumerate(NAMES)), 'GPR identity')
    need(all(selectors[4*i, 1] == n for i, n in enumerate(('AL', 'CL', 'DL', 'BL'))), 'low-byte register identity')
    need(all(selectors[x[1], x[2]] == n for x, n in zip((CF, OF, SF, ZF, PF), ('CF', 'OF', 'SF', 'ZF', 'PF'))), 'flag identity')
    interiors = {i for x, row in sites.items() for i in range(x+1, x+row[0])}
    widths = (repo / (INDEX+'.widths')).read_bytes()
    got = {}
    off = 0
    with (repo / INDEX).open('rb') as f:
        for band in tsv(repo / (INDEX+'.tsv')):
            need(f.tell() == int(band['file_offset']) and off == int(band['widths_offset']), 'band offset')
            lines = gzip.decompress(f.read(int(band['compressed_bytes']))).splitlines()
            need(len(lines) == int(band['instructions']), 'band instructions')
            for line in lines:
                va = int(line[1:line.index(b',')])
                count = line.count(b'["space",')
                if va in interiors:
                    raise ValueError(f'interior typed instruction {va:#x}')
                if va in sites:
                    addr, n, name, ops = json.loads(line)
                    row = sites[va]
                    need(va not in got and (addr, n, len(ops), name) == (va, row[0], row[1], row[3]), f'typed ledger drift {va:#x}')
                    got[va] = name, ops, widths[off:off+count]
                off += count
            need(off == int(band['widths_offset'])+int(band['widths_bytes']), 'band widths')
        need(not f.read(1) and off == len(widths) and got.keys() == sites.keys(), 'typed extent')
    return got


# Exact W22 x86:LE:32 schema constructors. They construct records, never values of operations.
def reg(n, size=4):
    return ['register', 4*n, size]


def con(n, size=4):
    return ['const', n, size]


def tmp(n, size=4):
    return ['unique', n, size]


def op(name, out, *inputs):
    return [name, out, list(inputs)]


RAM = ['space', 'ram', 0]
ESP = reg(4)
CF, OF, SF, ZF, PF = (['register', n, 1] for n in (512, 523, 519, 518, 514))
DOWN = op('INT_SUB', ESP, ESP, con(4))
THUNK = ('JMP', [op('BRANCHIND', None, ['ram', SLOT, 4])], b'')


def flags(x):
    low, pop, bit = tmp(301056), tmp(301312, 1), tmp(301568, 1)
    return [op('INT_SLESS', SF, x, con(0)), op('INT_EQUAL', ZF, x, con(0)),
            op('INT_AND', low, x, con(255)), op('POPCOUNT', pop, low),
            op('INT_AND', bit, pop, con(1, 1)), op('INT_EQUAL', PF, bit, con(0, 1))]


CLEAN = ('ADD', [op('INT_CARRY', CF, ESP, con(4)), op('INT_SCARRY', OF, ESP, con(4)),
                 op('INT_ADD', ESP, ESP, con(4)), *flags(ESP)], b'')


def literal(raw):
    need((raw[0], len(raw)) in ((0x6a, 2), (0x68, 5)), 'not literal PUSH')
    size = int.from_bytes(raw[1:], 'little', signed=True)
    need(0 < size <= (16 << 20), 'not a positive bounded extent after extension')
    arg = tmp(543488 if len(raw) == 2 else 544512)
    return size, ('PUSH', [op('COPY', arg, con(size)), DOWN, op('STORE', None, RAM, ESP, arg)], b'\x08')


def direct(pc, raw):
    need(len(raw) == 5 and raw[0] == 0xe8 and pc+5+int.from_bytes(raw[1:], 'little', signed=True) == TARGET, 'not exact E8')
    return 'CALL', [DOWN, op('STORE', None, RAM, ESP, con(pc+5)), op('CALL', None, ['ram', TARGET, 4])], b'\x08'


def store(raw, pointer=None):
    need(len(raw) >= 3 and raw[0] in (0x88, 0x89, 0xc6, 0xc7), 'store opcode')
    mod, src, base = raw[1] >> 6, raw[1] >> 3 & 7, raw[1] & 7
    need(mod in (1, 2) and base in (4, 5), 'not fixed ESP/EBP store')
    if base == 4:
        need(raw[2] == 0x24, 'indexed or non-ESP address')
    start = 3 if base == 4 else 2
    end = start + (1 if mod == 1 else 4)
    width, imm = (4 if raw[0] & 1 else 1), raw[0] >= 0xc6
    need(len(raw) == end + (width if imm else 0), 'store length')
    disp = int.from_bytes(raw[start:end], 'little', signed=True)
    if pointer is None:
        need(base == 4 and 4 <= disp <= 0x7fffffff-width, 'argument or return overlap / unknown base or extent')
    else:
        need(raw[0] == 0x89 and src == pointer and base != pointer, 'not full separate pointer store')
    if imm:
        need(src == 0, 'nonzero group extension')
        value = con(int.from_bytes(raw[end:], 'little'), width)
    else:
        need(width == 4 or src < 4, 'high-byte source')
        value = reg(src, width)
    offset = con(disp & 0xffffffff)
    addr = tmp(({4: (30208, 32512), 5: (26112, 26624)}[base])[mod-1])
    terms = (offset, ESP) if base == 4 else (reg(5), offset)
    data = tmp(41728 if width == 4 else 41216, width)
    label = f'[{NAMES[base]}{disp:+#x}]:{width}B'
    return label, ('MOV', [op('INT_ADD', addr, *terms), op('COPY', data, value), op('STORE', None, RAM, addr, data)], b'\x04')


def copy_pointer(raw):
    need(len(raw) == 2 and raw[0] == 0x8b and raw[1] & 0xc7 == 0xc0, 'not full EAX copy')
    dst = raw[1] >> 3 & 7
    need(dst not in (0, 4), 'self-copy or stack clobber')
    return dst, ('MOV', [op('COPY', reg(dst), reg(0))], b'')


def consume(raw, ptr):
    if raw[0] == 0x89:
        label, expected = store(raw, ptr)
        return 'pointer-word-store', label+' <- '+NAMES[ptr], expected
    need(len(raw) == 2 and raw[1] >> 3 == 24+ptr, 'not full pointer register compare')
    rhs = raw[1] & 7
    if raw[0] == 0x85:
        need(rhs == ptr, 'not self-test')
        x = tmp(673280)
        ops = [op('COPY', CF, con(0, 1)), op('COPY', OF, con(0, 1)), op('INT_AND', x, reg(ptr), reg(ptr)), *flags(x)]
        code, kind = 'TEST', 'full-self-test'
    else:
        need(raw[0] == 0x3b and rhs in (3, 5, 6, 7) and rhs != ptr, 'stale or unknown comparison operand')
        y, x = tmp(404736), tmp(405248)
        ops = [op('COPY', y, reg(rhs)), op('INT_LESS', CF, reg(ptr), y), op('INT_SBORROW', OF, reg(ptr), y),
               op('INT_SUB', x, reg(ptr), y), *flags(x)]
        code, kind = 'CMP', 'full-compare'
    return kind, f'{code} {NAMES[ptr]},{NAMES[rhs]}', (code, ops, b'')


def graph(actual, expected, live_copy=None):
    # A typed old volatile input cannot be masked by a partial definition or a zero idiom.
    if live_copy is not None:
        for _, _, inputs in actual[1]:
            for space, off, size in inputs:
                if space == 'register' and off < 12 and off+size > 4:
                    need(['register', off, size] == reg(live_copy), 'stale volatile read')
    need(actual == expected, 'typed graph or sidecar mismatch')


def prove(pc, seq, owner, raw, typed, g, w):
    cut = seq.index(pc)
    push, cleanup, use = seq[0], seq[-2], seq[-1]
    first = pc+5 if pc+5 != cleanup else use
    stop = use + len(raw[use])
    need(cut in (1, 2) and len(seq)-cut in (3, 4) and all(a+len(raw[a]) == b for a, b in zip(seq, seq[1:])), 'discontinuous roles')
    size, schema = literal(raw[push])
    graph(typed[push], schema)
    gap = None
    if cut == 2:
        gap, schema = store(raw[seq[1]])
        graph(typed[seq[1]], schema)
    graph(typed[pc], direct(pc, raw[pc]))
    ptr = 0
    if first != use:
        ptr, schema = copy_pointer(raw[first])
        graph(typed[first], schema, 0)
    need(raw[cleanup] == b'\x83\xc4\x04', 'not exact caller cleanup')
    graph(typed[cleanup], CLEAN, ptr)
    kind, operands, schema = consume(raw[use], ptr)
    graph(typed[use], schema, ptr)
    fields = [hex(pc), owner, hex(pc+5), hex(TARGET), hex(SLOT), 'allocate_new', hex(push), hex(size), hex(cleanup)]
    common = dict(zip(HEADER.split(), fields))
    common.update(first=hex(first), use=hex(use))
    def raw_seq(part):
        return ' '.join(f'{i:#x}:{raw[i].hex()}' for i in part)
    first_kind = 'copy' if ptr else ('store' if kind == 'pointer-word-store' else kind)
    guard = dict(common, size_pc=common['push'], first_kind=first_kind, first_operands=NAMES[ptr]+' <- EAX' if ptr else operands,
                 use_kind=kind, use_operands=operands, pre=raw_seq(seq[:cut]), post=raw_seq(seq[cut+1:]))
    del guard['push']
    witness = dict(common, window_start=hex(push), end_exclusive=hex(stop), first_form=typed[first][0], use_form=typed[use][0],
                   bytes=' '.join(raw[i].hex() for i in seq), space_widths=' '.join(typed[i][2].hex() or '-' for i in seq))
    del witness['slot'], witness['service']
    for name, actual, expected in (('NewGuard', g, guard), ('NewWitness', w, witness)):
        for k, v in expected.items():
            need(actual[k] == v, f'{name} {k}: {actual[k]} != {v}')
    return '\t'.join(fields), dict(end_exclusive=hex(stop), first=hex(first), use=hex(use), consumer=operands,
                                    gap=gap, alias=NAMES[ptr], form=kind, bytes=witness['bytes'], widths=witness['space_widths'])


def serialize(rows):
    return (HEADER + ''.join(rows[pc]+'\n' for pc in sorted(rows))).encode('ascii')


def validate(table, rows, *, complete=False):
    # Compare entire rendered rows, not just PCs or an owner-level match.
    need(table.startswith(HEADER.encode('ascii')) and table.endswith(b'\n'), 'schema/LF')
    subset = {}
    for line in table.decode('ascii').split('\n')[1:-1]:
        pc = int(line.split('\t', 1)[0], 16)
        need(pc not in subset and rows.get(pc) == line, f'unproved, repeated or divergent row {pc:#x}')
        subset[pc] = line
    need(table == serialize(subset), 'unsorted or noncanonical subset')
    if complete and subset != rows:
        raise ValueError('peer omissions: '+','.join(hex(x) for x in sorted(rows.keys()-subset.keys())))
    return {'rows': len(subset), 'sha256': sha256(table).hexdigest()}


def controls():
    # Invented byte strings, structural records and tables, never altered guest windows.
    failures = []
    def reject(label, fn, *args, **kwargs):
        try:
            fn(*args, **kwargs)
        except ValueError:
            failures.append(label)
        else:
            raise AssertionError('false acceptance: '+label)
    def hx(s):
        return bytes.fromhex(s)
    need(literal(hx('6a7d'))[0] == 125 and literal(hx('6811020000'))[0] == 529, 'PUSH controls')
    for value in ('6a80', '6aff', '6a00', '68ffffffff', '6801000001', '68230400', '666a40', '51'):
        reject('literal:'+value, literal, hx(value))
    here = 0x311122
    target = hx('e8') + struct.pack('<i', TARGET-here-5)
    good = direct(here, target)
    reject('rel32 drift', direct, here+1, target)
    reject('jump', direct, here, b'\xe9'+target[1:])
    reject('truncated E8', direct, here, target[:-1])
    reject('foreign pending return', graph, ('CALL', [DOWN, op('STORE', None, RAM, ESP, con(here+6)), good[1][2]], b'\x08'), good)
    reject('word pending return', graph, ('CALL', [DOWN, op('STORE', None, RAM, ESP, con(here+5, 2)), good[1][2]], b'\x08'), good)
    reject('wrong space encoding', graph, ('CALL', good[1], b'\x04'), good)
    need(store(hx('c644240409'))[0] == '[ESP+0x4]:1B' and store(hx('896c2424'))[0] == '[ESP+0x24]:4B', 'disjoint stores')
    for value in ('89542400', '89542403', '895424ff', 'c644240201', 'c744240116000000', 'c64c24120c',
                  '895524', '89544c0c', '8954240200', '889424fdffffff', '89561c', 'c6050010100012', '899424ffffff7f'):
        reject('gap:'+value, store, hx(value))
    need(copy_pointer(hx('8bd0'))[0] == 2, 'complete copy')
    for value in ('8bc0', '8be0', '8bcc', '668bf0', '8ac8', '8b10', '33c9'):
        reject('copy:'+value, copy_pointer, hx(value))
    for value in ('3bc1', '3bc2', '3bc4', '85c3', '84c0', '88542414', '890424', '89742410', '6689442410', '8bf8'):
        reject('use:'+value, consume, hx(value), 0)
    reject('result used as destination address', consume, hx('896d18'), 5)
    test = consume(hx('85d2'), 2)[2]
    graph(test, test, 2)
    reject('stale EDX', graph, test, test, 0)
    zero_idiom = ('XOR', [op('INT_XOR', reg(1), reg(1), reg(1))], b'')
    reject('zero idiom reads old ECX', graph, zero_idiom, zero_idiom, 0)
    for off, size in ((4, 1), (5, 1), (4, 2), (9, 1), (8, 2), (4, 4)):
        stale = ('MOV', [op('COPY', tmp(21, size), ['register', off, size])], b'')
        reject(f'stale or partial {off}/{size}', graph, stale, stale, 2)
    reject('oversized cleanup', graph, ('ADD', [op('INT_ADD', ESP, ESP, con(12))], b''), CLEAN, 0)
    reject('cleanup flag drift', graph, ('ADD', CLEAN[1][:-1], b''), CLEAN, 0)
    reject('extra operation', graph, ('ADD', CLEAN[1]+[DOWN], b''), CLEAN, 0)
    rows = {n: f'{n:#x}\t0x110\t{n+5:#x}\t0x1234\t0x1212\tallocate_new\t{n-2:#x}\t0x1f\t{n+5:#x}' for n in (0x123, 0x147)}
    one = serialize({0x147: rows[0x147]})
    validate(one, rows)
    validate(serialize(rows), rows, complete=True)
    reject('incomplete peer', validate, one, rows, complete=True)
    head = HEADER.encode('ascii')
    need(validate(head, rows)['rows'] == 0, 'empty projection')
    reject('empty peer', validate, head, rows, complete=True)
    for i, bad in enumerate((b'', one[:-1], one+b'\n', one.replace(b'\n', b'\r\n'), one+one[len(head):],
                             one+serialize({0x123: rows[0x123]})[len(head):], one.replace(b'0x147', b'0x0147'),
                             one.replace(b'0x147', b'0x167'), one.replace(b'0x1f', b'0x20'),
                             one.replace(b'allocate_new', b'allocate_array'), one.replace(b'0x145', b'0x146'))):
        reject(f'selected:{i}', validate, bad, rows)
    sample = LEDGER_HEADER + b'0x21a\t7\t3\t0x200\tMOV\tnative\t\t\n'
    interest = {0x21a}
    collect(iter(sample.splitlines(True)), interest, sha256(sample).hexdigest())
    for addr in (0x21d, 0x220, 0x21a):
        broken = sample + f'{addr:#x}\t1\t1\t0x200\tNOP\tnative\t\t\n'.encode('ascii')
        reject(f'overlap:{addr:#x}', collect, iter(broken.splitlines(True)), interest, sha256(broken).hexdigest())
    return failures


def review(repo, baseline=None, baseline_sha=None):
    for key, digest in PINS.items():
        if key != SITES:
            pin(repo / key, digest)
    sealed = json.loads((repo / (W23+'INDEX.json')).read_bytes())
    need(sealed['export']+'/' == W22 and sealed['input_sha256'] == PINS[EXE]
         and sealed['integrity']['generated/sites.tsv'] == PINS[SITES], 'sealed input chain')
    joint, excluded = history(repo)
    image = (repo / EXE).read_bytes()
    text, proof = provider(image)
    windows, sites = ledger(repo / SITES, joint, PINS[SITES])
    need((baseline is None) == (baseline_sha is None), 'use --baseline and --baseline-sha together')
    if baseline is not None:
        path = baseline / 'sites.tsv'
        need(ledger(path, joint, baseline_sha) == (windows, sites), 'successor local ledger differs from W23')
    total = check_owners(repo, sites, windows, text)
    typed = typed_records(repo, sites)
    graph(typed[TARGET], THUNK)
    raw = {va: image[va-BASE:va-BASE+row[0]] for va, row in sites.items()}
    rows, details, held = {}, {}, {}
    for pc, seq in windows.items():
        try:
            rows[pc], details[hex(pc)] = prove(pc, seq, sites[pc][2], raw, typed, *joint[pc])
        except ValueError as exc:
            held[hex(pc)] = str(exc)
    report = dict(scope='local scalar call identities only; no arrival, activation or runtime authority',
                  inputs=PINS, baseline_sha256=baseline_sha or PINS[SITES], provider=proof,
                  summary=dict(inventory=len(joint), rows=len(rows), owners=len({sites[pc][2] for pc in rows}),
                               instructions=len(sites)-1, window_bytes=total, excluded=len(excluded),
                               interposed_stores=sum(r['gap'] is not None for r in details.values()),
                               consumers=Counter(r['form'] for r in details.values()), aliases=Counter(r['alias'] for r in details.values()),
                               proposal_sha256=sha256(serialize(rows)).hexdigest()),
                  holds=held, outside_joint=excluded, windows=details)
    return rows, report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path('.'))
    parser.add_argument('--baseline', type=Path, help='additional generated directory; W23 always checked')
    parser.add_argument('--baseline-sha', help='required SHA-256 of additional sites.tsv')
    parser.add_argument('--peer', type=Path, help='require exact independent local census')
    parser.add_argument('--selected', type=Path, help='require canonical subset (local rows only, header alone selects zero)')
    parser.add_argument('--out', type=Path, help='emit local proposal and receipt')
    parser.add_argument('--self-test', action='store_true', help='run invented structural controls only')
    args = parser.parse_args()
    rejected = controls()
    if args.self_test:
        need(not any((args.selected, args.peer, args.out, args.baseline, args.baseline_sha)), 'controls only')
        print(json.dumps({'rejected_controls': len(rejected)}))
        return
    rows, report = review(args.repo, args.baseline, args.baseline_sha)
    report['rejected_controls'] = rejected
    summary = report['summary']
    summary['rejected_controls'] = len(rejected)
    if report['holds']:
        print(json.dumps(report['holds'], sort_keys=True))
    if args.peer:
        summary['peer'] = validate(args.peer.read_bytes(), rows, complete=True)
    if args.selected:
        summary['selected'] = validate(args.selected.read_bytes(), rows)
    if args.out:
        args.out.mkdir(parents=True, exist_ok=True)
        (args.out/'proposed.tsv').write_bytes(serialize(rows))
        (args.out/'receipt.json').write_bytes((json.dumps(report, sort_keys=True, indent=2)+'\n').encode('ascii'))
    print(json.dumps(summary, sort_keys=True))


if __name__ == '__main__':
    main()
