"""Read-only W30 _aligned_malloc collar witness. No dispatch, execution, or IR interpretation."""
import argparse
from collections import Counter
import csv
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct

BASE = 0x400000
SLOT = 0x8a4624
NAME = 'MSVCR80.dll!_aligned_malloc'
SERVICE = 'aligned_allocate'
HEADER = 'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup'
PINS = dict(client='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
            functions='42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
            listing='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
            widths='dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
            index='5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
            run='69af891e205bd663a8fb76f0f3d777b22e8b849d3bfa74ea6b9f20834d7edff4',
            sites='f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93',
            catalog='23fe5dcd456c40df6f88bffbb32dca73e116ee47e6954952d8350aefec7b8de1')
DIRECT = bytes.fromhex('ff1524468a00')
ROOT = 0x89b560
# Independent negative floor only: CrtScope/holds.tsv, SHA-256
# 6138e0439649b506495bcd9429d1a2c5dcfb96024f17fe5f226b6c90dc944299.
# Never turn its complement into permission. Current role evidence is also required.
KNOWN_HOLDS = frozenset((
    0x441cba, 0x492335, 0x4a038f, 0x4d839f, 0x4d9dd1, 0x504113, 0x52b0b2,
    0x52d084, 0x5304cd, 0x535c8d, 0x55d400, 0x5741be, 0x5ed30c, 0x6038f2,
    0x6082f7, 0x668b83, 0x69f77c, 0x6b8707, 0x6d2bd8, 0x6d2c74, 0x6ff015,
    0x705055, 0x71f8ee, 0x753dc3, 0x7e60f5, 0x7f9295, 0x822cca,
))
GATE = {0x694d78, 0x694da1, 0x69572e, 0x695734, 0x694bff, 0x694c90,
        0x89b5a3, 0x89b5b9, 0x89b5be, 0x8a30d0}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(b):
    return sha256(b).hexdigest()


def pinned(path, expected):
    b = path.read_bytes()
    need(digest(b) == expected, f'pin mismatch: {path}')
    return b


def entries(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def u32(data, pos):
    return struct.unpack_from('<I', data, pos)[0]


def pe(b):
    head = u32(b, 60)
    opt = head + 24
    need(b[:2] == b'MZ' and b[head:head+8] == b'PE\0\0L\x01\x05\x00' and
         b[opt:opt+2] == b'\x0b\x01' and u32(b, opt+28) == BASE and
         u32(b, opt+92) == 16, 'PE32 i386')
    sections = [struct.unpack_from('<8s4I', b, opt+224+40*i) for i in range(5)]
    need(all(va == off and off+length <= len(b) for _, _, va, length, off in sections[:3]), 'identity mapped file prefix')
    need(sections[0][:3] == (b'.text\0\0\0', 4859895, 4096), 'text extent')
    def directory(i):
        return struct.unpack_from('<II', b, opt+96+8*i)
    def rdata(off, size):
        _, vs, va, raw, _ = sections[1]
        need(va <= off < off+size <= va+min(vs, raw), 'non-rdata import or load table')
        return off
    def name(off):
        end = b.index(b'\0', off)
        return b[rdata(off, end-off+1):end].decode('ascii')
    need(all(directory(i) == (0, 0) for i in (0, 3, 5, 11, 13)), 'unexpected secondary PE directory')
    start, length = directory(1)
    rdata(start, length)
    iat, span = directory(12)
    rdata(iat, span)
    imports = {}
    for d in range(start, start+length, 20):
        lookup, stamp, chain, dll, addr = struct.unpack_from('<5I', b, d)
        if not lookup:
            need(not (stamp or chain or dll or addr) and d+20 == start+length, 'descriptor terminator')
            break
        library = name(dll)
        need(not stamp and not chain and iat <= addr < iat+span and addr % 4 == 0, 'bound or invalid thunk')
        while True:
            thunk = u32(b, rdata(lookup, 4))
            need(addr+4 <= iat+span and u32(b, addr) == thunk, 'IAT differs from INT')
            if not thunk:
                break
            symbol = '#' + str(thunk & 65535) if thunk >> 31 else name(thunk+2)
            need(BASE+addr not in imports, 'IAT alias')
            imports[BASE+addr] = (library+'!'+symbol, hex(BASE+d), hex(BASE+lookup), hex(BASE+thunk))
            addr += 4
            lookup += 4
    else:
        raise ValueError('unterminated import directory')
    need([k for k, v in imports.items() if v[0] == NAME] == [SLOT] and
         imports[0x8a4538][0] == 'MSVCR80.dll!_initterm' and imports[0x8a4534][0] == 'MSVCR80.dll!_initterm_e', 'wrong named import')
    ld = rdata(directory(10)[0], 72)
    tab, n = struct.unpack_from('<II', b, ld+64)
    need(u32(b, ld) >= 72 and n == 6870, 'unrecognized load config')
    p = rdata(tab-BASE, 4*n)
    roots = {BASE+u32(b, p+4*i) for i in range(n)} | {BASE+u32(b, opt+16)}
    tls = rdata(directory(9)[0], 24)
    need(u32(b, rdata(u32(b, tls+12)-BASE, 4)) == 0, 'nonempty TLS callbacks')
    return roots, dict(slot=hex(SLOT), symbol=NAME, descriptor=imports[SLOT][1], lookup=imports[SLOT][2],
                        hint_name=imports[SLOT][3], safe_seh=n, tls_callbacks=0)


def size_push(raw):
    need((len(raw), raw[0]) in ((2, 0x6a), (5, 0x68)), 'not full immediate PUSH')
    value = int.from_bytes(raw[1:], 'little', signed=True)
    need(0 < value <= 16 << 20, 'nonpositive or oversized request')
    return value


def use(raw):
    if raw[:3] == b'\x89\x44\x24' and 4 <= raw[3] < 128 and raw[3] % 4 == 0:
        return 'MOV', 4, 'esp'
    if raw[:3] == b'\x89\x45\xd4':
        return 'MOV', 3, 'ebp'
    if raw[:2] == b'\x85\xc0':
        return 'TEST', 2, 'self'
    if raw[:2] == b'\x3b\xc3':
        return 'CMP', 2, 'ebx'
    raise ValueError('non-whitelisted EAX consumer')


def collar(before, after):
    if before[-7:-4] == b'\x6a\x10\x68':
        width = 5
    elif before[-4:-1] == b'\x6a\x10\x6a':
        width = 2
    else:
        return 'no-adjacent-literal-pair'
    size = size_push(before[-width:])
    if after[:3] != b'\x83\xc4\x08':
        return 'not-immediate-add-esp-8'
    return width, size, *use(after[3:])


def census(b):
    windows, holds, contacts = {}, {}, {}
    for m in re.finditer(re.escape(DIRECT[2:]), b):
        at = m.start()-2
        pc = BASE+at
        raw = b[at:at+6]
        need(4096 <= at <= 4096+4859895-6 and raw in (DIRECT, b'\x8b\x2d'+DIRECT[2:], b'\x8b\x3d'+DIRECT[2:]), 'unclassified IAT field')
        contacts[pc] = raw.hex()
        if pc == 0x5ba910:
            holds[pc] = 'unlisted-gap'
        elif raw != DIRECT:
            holds[pc] = 'import-value'
        else:
            result = collar(b[at-7:at], b[at+6:at+13])
            if isinstance(result, str):
                holds[pc] = result
                continue
            width, size, op, length, role = result
            windows[pc] = dict(first=pc-width-2, push=pc-width, size=size, role=role, end=pc+9+length,
                               tiles=[(pc-width-2, 2, 'PUSH'), (pc-width, width, 'PUSH'), (pc, 6, 'CALL'),
                                      (pc+6, 3, 'ADD'), (pc+9, length, op)])
    need(len(contacts) == 100 and len(windows) == 42 and len(holds) == 58, 'physical census drift')
    return windows, holds, contacts


# Construct only operand descriptors. No instruction or expression is evaluated.
def reg(i, n=4): return ['register', i, n]
def const(i, n=4): return ['const', i, n]
def temp(i, n=4): return ['unique', i, n]
def op(kind, out, *args): return [kind, out, list(args)]
ESP, EAX, RAM = reg(16), reg(0), ['space', 'ram', 0]


def graph(va, raw, mnemonic):
    sub = op('INT_SUB', ESP, ESP, const(4))
    if mnemonic == 'PUSH':
        t = temp(543488 if len(raw) == 2 else 544512)
        return [op('COPY', t, const(size_push(raw))), sub, op('STORE', None, RAM, ESP, t)], b'\x08'
    if mnemonic == 'CALL':
        need(raw == DIRECT, 'indirect FF15 shape')
        t = temp(388864)
        return [op('COPY', t, ['ram', SLOT, 4]), sub, op('STORE', None, RAM, ESP, const(va+6)), op('CALLIND', None, t)], b'\x08'
    if mnemonic == 'MOV':
        role = use(raw)[2]
        if role == 'esp':
            ptr, args = temp(30208), (const(raw[3]), ESP)
        else:
            need(role == 'ebp', 'invalid MOV')
            ptr, args = temp(26112), (reg(20), const(0xffffffd4))
        return [op('INT_ADD', ptr, *args), op('COPY', temp(41728), EAX), op('STORE', None, RAM, ptr, temp(41728))], b'\x04'
    cf, of = reg(512, 1), reg(523, 1)
    if mnemonic == 'ADD':
        need(raw == b'\x83\xc4\x08', 'cleanup')
        value = ESP
        ops = [op('INT_CARRY', cf, ESP, const(8)), op('INT_SCARRY', of, ESP, const(8)), op('INT_ADD', ESP, ESP, const(8))]
    elif mnemonic == 'TEST':
        need(raw == b'\x85\xc0', 'test')
        value = temp(673280)
        ops = [op('COPY', cf, const(0, 1)), op('COPY', of, const(0, 1)), op('INT_AND', value, EAX, EAX)]
    else:
        need(mnemonic == 'CMP' and raw == b'\x3b\xc3', 'compare')
        rhs, value = temp(404736), temp(405248)
        ops = [op('COPY', rhs, reg(12)), op('INT_LESS', cf, EAX, rhs), op('INT_SBORROW', of, EAX, rhs), op('INT_SUB', value, EAX, rhs)]
    return ops + [op('INT_SLESS', reg(519, 1), value, const(0)), op('INT_EQUAL', reg(518, 1), value, const(0)),
                  op('INT_AND', temp(301056), value, const(255)), op('POPCOUNT', temp(301312, 1), temp(301056)),
                  op('INT_AND', temp(301568, 1), temp(301312, 1), const(1, 1)), op('INT_EQUAL', reg(514, 1), temp(301568, 1), const(0, 1))], b''


def owned(functions, windows, interior):
    wanted = {v: pc for pc, w in windows.items() for v in range(w['first'], w['end'])}
    assigned = {}
    for row in entries(functions):
        owner = int(row['entry_va'], 16)
        need(owner not in interior, 'foreign function entry')
        for bounds in row['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in bounds.split('-'))
            for v in range(lo, hi+1):
                if v not in wanted:
                    continue
                w = windows[wanted[v]]
                need(v not in assigned and row['thunk'] == '0' and lo <= w['first'] < w['end'] <= hi+1, 'owner alias/thunk/split')
                assigned[v] = owner
    need(assigned.keys() == wanted.keys(), 'unowned byte')
    for pc, w in windows.items():
        w['owner'] = assigned[pc]


def typed(export, b, windows, interior):
    stem = export/'indexed/sho.text.jsonl.gz'
    packed = pinned(stem, PINS['listing'])
    selectors = pinned(stem.with_suffix('.gz.widths'), PINS['widths'])
    index = pinned(stem.with_suffix('.gz.tsv'), PINS['index'])
    tiles = {v: (n, m) for w in windows.values() for v, n, m in w['tiles']}
    facts = {}
    # Every candidate address is a seven-digit decimal. Inspect every const/ram
    # occurrence, including non-control inputs and outputs, across all members.
    literal = re.compile(rb'\["(?:const|ram)",([4-9][0-9]{6}),')
    resumes = Counter()
    total = offset = ws = 0
    for row in entries(index):
        n = int(row['compressed_bytes'])
        need(offset == int(row['file_offset']) and ws == int(row['widths_offset']), 'noncontiguous listing member')
        data = gzip.decompress(packed[offset:offset+n])
        offset += n
        total += data.count(b'\n')
        for match in literal.finditer(data):
            x = int(match[1])
            if x not in interior and x != ROOT:
                continue
            p = data.rfind(b'\n', 0, match.start())+1
            src = int(data[p+1:data.index(b',', p)])
            need(src in windows and x == src+6, f'foreign typed address {src:#x}->{x:#x}')
            resumes[src] += 1
        band = int(row['band_va'], 16)
        for va, (size, mnemonic) in tiles.items():
            if va & ~65535 != band:
                continue
            p = data.index(f'[{va},'.encode())
            need(p == 0 or data[p-1] == 10, 'typed row anchor')
            line = data[p:data.index(b'\n', p)]
            raw = b[va-BASE:va-BASE+size]
            ops, width = graph(va, raw, mnemonic)
            pos = ws + data.count(b'["space",', 0, p)
            need(json.loads(line) == [va, size, mnemonic, ops] and line.count(b'["space",') == len(width) and
                 selectors[pos:pos+len(width)] == width, f'typed shape or selector {va:#x}')
            facts[va] = (size, mnemonic, len(ops), raw.hex(), width.hex(), digest(line))
        count = data.count(b'["space",')
        need(count == int(row['widths_bytes']), 'selector count')
        ws += count
    need(total == 1422697 and offset == len(packed) and ws == len(selectors) and tiles.keys() == facts.keys() and
         resumes == Counter({pc: 1 for pc in windows}), 'incomplete typed join')
    return facts


def admission(pc, w):
    return '\t'.join((hex(pc), hex(w['owner']), hex(pc+6), hex(SLOT), SERVICE, hex(w['push']),
                      hex(w['size']), '0x10', hex(pc+6)))


def approve(blob, proposal, b, rows):
    lines = blob.decode('ascii').split('\n')
    need(lines[0] == HEADER and lines[-1] == '' and len(lines) >= 2, 'approval format')
    selected = {}
    last = 0
    for line in lines[1:-1]:
        fields = line.split('\t')
        need(len(fields) == 9, 'column count')
        pc, owner, resume, slot, family, push, size, align, clean = fields
        vals = (pc, owner, resume, slot, push, size, clean)
        need(all(re.fullmatch('0x[1-9a-f][0-9a-f]{0,7}', v) for v in vals), 'noncanonical word')
        pc, owner, resume, slot, push, extent, clean = (int(v, 16) for v in vals)
        need(last < pc and resume == pc+6 == clean, 'order, duplicate or continuation')
        need(pc not in KNOWN_HOLDS, 'selection includes a cross-review veto')
        if family == SERVICE:
            need(proposal.get(pc) == line, 'nonmember or mutated tuple')
        else:
            # Plain approvals are cross-checked here for inventory deltas only.
            # Their eligibility requires the separate plain proof.
            need(family == 'c_allocate' and not align and slot == 0x8a45bc and
                 pc-push in (2, 5) and size_push(b[push-BASE:pc-BASE]) == extent and
                 b[pc-BASE:pc-BASE+9] == bytes.fromhex('ff15bc458a0083c404') and
                 rows.get(pc) == (6, 4, owner, 'CALL', 'stop', 0, 'import:MSVCR80.dll!malloc'), 'plain inventory')
        last = pc
        selected[pc] = family
    return selected


def root_evidence(b, rows):
    def code(pc, raw):
        val = bytes.fromhex(raw)
        need(b[pc-BASE:pc-BASE+len(val)] == val, f'root code {pc:#x}')
    code(0x694d97, '68d0688a0068484a8a00e888090000')
    code(0x69572e, 'ff2538458a00ff2534458a00')
    code(0x89b562, '681b8a8800')
    code(0x89b57b, '64a300000000')
    code(0x89b5b9, '68d0308a00e8c996dfff')
    code(0x8a68d4, '00000000c84e6900aa586900')
    roots = [x for x, in struct.iter_unpack('<I', b[0x4a4a48:0x4a68d0])]
    need(sum(bool(x) for x in roots) == 1301 and roots.count(ROOT) == 1 and roots[1798] == ROOT, 'constructor root')
    need(rows[0x694da1][3:] == ('CALL', 'stop', 0x69572e, 'offline:crt.constructor_dispatch') and
         rows[0x694d78][3:] == ('CALL', 'initializer', 0x695734, ''), 'initializer dispatch changed')
    for pc in (0x69572e, 0x695734):
        need(rows[pc][3:] == ('JMP', 'stop', 0, 'indirect-or-local-branch'), 'thunk unexpectedly available')
    for pc, target in ((0x89b5a3, 0x7f7330), (0x89b5be, 0x694c8c), (0x694c90, 0x694bed), (0x694bf4, 0x69557c)):
        need(rows[pc][3:] == ('CALL', 'call', target, ''), 'downstream call changed')
    for pc, reason in ((0x694bff, 'import-value:MSVCR80.dll!_decode_pointer'), (0x694c05, 'not-near-direct-call'),
                       (0x694c13, 'import:MSVCR80.dll!_onexit'), (0x694c54, 'import-value:MSVCR80.dll!_encode_pointer'),
                       (0x8a30ed, 'not-near-direct-call')):
        need(rows[pc][4:] == ('stop', 0, reason), 'registration or exit hold changed')
    need(rows[0x8a30d0][2] == 0 and rows[0x89b5b9][2:5] == (ROOT, 'PUSH', 'native'), 'lexical exit promoted')
    return dict(slot='0x8a6660', index=1798, table=['0x8a4a48', '0x8a68d0'], nonzero=1301,
                gate='0x694da1', owner=hex(ROOT), site='0x89b588', lexical_exit='0x8a30d0',
                registration_stop='0x694bff', exit_indirect_stop='0x8a30ed')


def physical(b, starts, interior):
    # Unaligned absolute words in the entire file, including non-code bytes.
    absolute = []
    for m in re.finditer(rb'(?=..[\x40-\x8a]\x00)', b, re.S):
        x = u32(b, m.start())
        need(x not in interior, f'LE32 alias {m.start():#x}->{x:#x}')
        if x == ROOT:
            absolute.append(BASE+m.start())
    need(absolute == [0x8a6660], 'additional absolute constructor reference')
    # Byte coincidences starting strictly inside a listed instruction are not
    # dispatch cases. Treat all other relative witnesses as disqualifying.
    noise = []
    for m in re.finditer(rb'(?=([\x70-\x7f\xe0-\xe3\xeb\xe8\xe9]|\x0f[\x80-\x8f]))', b[4096:4096+4859895]):
        i = m.start()+4096
        n = 4 if len(m[1]) == 2 or b[i] in (232, 233) else 1
        end = i+len(m[1])+n
        dest = BASE+end+int.from_bytes(b[end-n:end], 'little', signed=True)
        if dest not in interior and dest != ROOT and not (b[i] == 232 and BASE+end in interior):
            continue
        need(not starts[i] and any(starts[i-j] > j for j in range(1, 15)), f'unaccounted relative source {BASE+i:#x}')
        noise.append([hex(BASE+i), b[i:end].hex(), hex(dest) if dest in interior or dest == ROOT else None,
                      hex(BASE+end) if b[i] == 232 and BASE+end in interior else None])
    return noise


def catalog(g, pin=None):
    raw = pinned(g/'generated.json', pin) if pin else (g/'generated.json').read_bytes()
    cat = json.loads(raw)
    need(all(cat['inputs'][k] == PINS[k] for k in ('client', 'listing', 'functions')), 'foreign generated inputs')
    return cat['files'], digest(raw)


def ledger(data, contacts, windows, facts, interior, holds):
    rows = {}
    kept = set(contacts) | set(facts) | GATE | {0x694bf4, 0x694c05, 0x694c13, 0x694c54, 0x8a30ed}
    starts = bytearray(0x4a4000)
    last = count = init = 0
    stream = io.BytesIO(data)
    need(next(stream) == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'site header')
    owners = {w['owner'] for w in windows.values()}
    callers = {owner: [] for owner in owners}
    named = set()
    for line in stream:
        addr, size, ops, owner, mnemonic, kind, target, reason = line[:-1].split(b'\t')
        va, length, home = int(addr, 16), int(size), int(owner or b'0', 16)
        dest = int(target or b'0', 16)
        need(last <= va and 1 <= length <= 15 and va+length <= BASE+len(starts), 'overlapping ledger')
        last = va+length
        starts[va-BASE] = length
        count += 1
        init += kind == b'initializer'
        need(dest not in interior and dest != ROOT, 'foreign target')
        if mnemonic == b'CALL' and (last in interior or last == ROOT):
            need(va in windows and last == va+6, 'foreign CALL resume')
        if kind == b'call' and dest in callers and home:
            callers[dest].append((va, last, home))
        if b'_aligned_malloc' in reason:
            named.add(va)
        if va in kept or home in owners or reason == b'import:MSVCR80.dll!malloc':
            rows[va] = length, int(ops), home, mnemonic.decode(), kind.decode(), dest, reason.decode()
    need(count == 1422697 and init == 1 and named == set(contacts)-{0x5ba910} and 0x5ba910 not in rows, 'ledger census')
    for pc in named:
        is_mov = holds.get(pc) == 'import-value'
        need(rows[pc] == (6, 1 if is_mov else 4, rows[pc][2], 'MOV' if is_mov else 'CALL', 'stop', 0,
                          ('import-value:' if is_mov else 'import:')+NAME), 'changed import boundary')
    for pc, w in windows.items():
        for va, n, op_name in w['tiles']:
            need(rows[va] == (n, facts[va][2], w['owner'], op_name, 'stop' if va == pc else 'native', 0,
                              'import:'+NAME if va == pc else ''), f'collar tile {va:#x}')
    return rows, starts, callers


def emitted(g, files, windows, facts, interior, selected):
    program = pinned(g/'program.cpp', files['program.cpp'])
    block = re.compile(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(?:fn|part|orphan)_[0-9a-f]+\},$', re.M)
    covered = set()
    prev = 0
    for match in block.finditer(program):
        lo, end, owner = (int(x, 16) for x in match.groups())
        need(prev <= lo < end and lo not in interior, 'partition entry or overlap')
        prev = end
        for pc, w in windows.items():
            if lo <= pc < end:
                need(lo <= w['first'] < w['end'] <= end and owner == w['owner'], 'cross-partition collar')
                covered.add(pc)
    need(covered == windows.keys(), 'missing dispatch partition')
    for frame in (b'{0x694bf4,0x69557c,0x694bf9,FrameAction::open,20,0x6955c0,0x694c7d},\n',
                  b'{0x694c7d,0x6955c1,0x694c82,FrameAction::close,20,0x6955d4,0x694bf4},\n'):
        need(program.count(frame) == 1, 'registration frame pair changed')
    seen = set()
    for band in range(BASE, 0x8b0000, 65536):
        key = f'bands/{band:08x}.cpp'
        source = pinned(g/key, files[key])
        # Check both explicit branch arms, call target/resume, and part exits.
        for m in re.finditer(rb'return (?:branch\(|call\(m,|initialize_c\(m,|\{)([0-9a-fx,]+)', source):
            vals = [int(v, 16) for v in m[1].strip(b',').split(b',')]
            need(not any(v in interior or v == ROOT for v in vals[1:]), 'emitted transfer enters collar or root')
        if band == 0x690000:
            need(b'return stop(0x694da1,"CALL","offline:crt.constructor_dispatch");' in source and
                 b'return initialize_c(m,0x694ce9,0x694d78,0x695734,0x694d7d);' in source and
                 b'return stop(0x694bff,"MOV","import-value:MSVCR80.dll!_decode_pointer");' in source,
                 'constructor/registration boundary absent from output')
        for pc, w in windows.items():
            if pc & ~65535 != band:
                continue
            pos = source.index(f"case {w['first']:#x}:\n".encode())
            for v, n, mnemonic in w['tiles']:
                kind = 'native' if v != pc else 'service' if pc in selected else 'stop'
                marker = f'case {v:#x}:\n// guest {v:#x} size={n} ops={facts[v][2]} kind={kind}\n'.encode()
                need(source.startswith(marker, pos), f'noncontiguous generated cases {v:#x}')
                pos += len(marker)
                statement = source[pos:source.index(b'\n', pos)].decode()
                pos += len(statement)+1
                raw = bytes.fromhex(facts[v][3])
                if kind == 'stop':
                    expected = f'return stop({v:#x},"CALL","import:{NAME}"); // ' + json.dumps(graph(v, raw, mnemonic)[0], separators=(',', ':'))
                elif kind == 'service':
                    expected = f'local_call(m,{v:#x},Service::{SERVICE});'
                elif mnemonic == 'PUSH':
                    tag = '28a7df0b9706372b' if n == 2 else 'd0c2eb326264bb66'
                    expected = f'op_PUSH_{tag}(m,{v:#x},{size_push(raw):#x}u,0x4u);'
                elif mnemonic == 'ADD':
                    expected = f'op_ADD_550b8d89abd783d6(m,{v:#x},0x8u,0x0u,0xffu,0x1u);'
                elif mnemonic == 'MOV':
                    tag = 'd1c8161cfba4e4ff' if n == 4 else '834776b916396762'
                    disp = raw[3] if n == 4 else 0xffffffd4
                    expected = f'op_MOV_{tag}(m,{v:#x},{disp:#x}u);'
                else:
                    tag = 'c2261b5cf518534a' if mnemonic == 'TEST' else '999f6b5df60e36f7'
                    expected = f'op_{mnemonic}_{tag}(m,{v:#x},0x0u,0xffu,0x1u);'
                need(statement == expected, f'generated binding {v:#x}')
                seen.add(v)
    need(seen == facts.keys(), 'generated tile omission')
    return program


def successor_map(rows, owner, first):
    # Enumerate local static edges, not paths through callees. Never extend a
    # stopped arm or read an operand as a computed destination.
    pending, edges = [first], {}
    while pending:
        pc = pending.pop()
        if pc in edges or pc not in rows or rows[pc][2] != owner:
            continue
        length, _, _, mnemonic, kind, target, _ = rows[pc]
        if kind == 'native':
            nxt = (pc+length,)
        elif kind == 'branch':
            need(target, 'unresolved local branch')
            nxt = (target,) if mnemonic == 'JMP' else (target, pc+length)
        else:
            need(kind in ('call', 'service', 'ret', 'stop'), 'unknown continuation cut')
            nxt = ()
        need(len(edges) < 8192, 'local graph budget exceeded')
        edges[pc] = nxt
        pending.extend(nxt)
    return edges


VOLATILE = {**{k: 'ecx' for k in range(4, 8)}, **{k: 'edx' for k in range(8, 12)},
            **{k: 'xmm'+str((k-0x1200)//16) for k in range(0x1200, 0x1280)},
            **{k: 'condition' for k in range(0x1090, 0x1094)},
            512: 'cf', 514: 'pf', 516: 'af', 518: 'zf', 519: 'sf', 523: 'of'}


def byte_contacts(ops):
    # Syntactic inputs before outputs. An internal conditional transfer cannot
    # establish a mandatory definition, nor may a partial register kill a dword.
    uses, defs = set(), set()
    internal = any(k in ('BRANCH', 'CBRANCH') and args[0][0] == 'const' for k, _, args in ops)
    for _, output, args in ops:
        for space, pos, width in args:
            if space == 'register':
                uses.update(k for k in range(pos, pos+width) if k in VOLATILE and k not in defs)
        if not internal and output and output[0] == 'register':
            defs.update(k for k in range(output[1], output[1]+output[2]) if k in VOLATILE)
    return uses, defs


def stale(reverse, roles, first):
    # Search BACKWARD from each syntactic read to the post-service entry. Stop
    # at a covering definition or an earlier read of the same byte. The first
    # component of each node is the matched caller PC (None in the local body).
    hits = []
    for node in sorted(reverse, key=lambda x: (x[0] or 0, x[1])):
        uses, _ = roles[node[1]]
        for byte in sorted(uses):
            toward = {node: None}
            candidates = [node]
            while candidates:
                cur = candidates.pop()
                if cur == first:
                    path = []
                    while cur is not None:
                        path.append(hex(cur[1]))
                        cur = toward[cur]
                    hits.append(dict(byte=byte, register=VOLATILE[byte], path=path,
                                     matched_call=hex(node[0]) if node[0] else None))
                    break
                for pred in reverse[cur]:
                    read, written = roles[pred[1]]
                    if pred not in toward and byte not in written and byte not in read:
                        toward[pred] = cur
                        candidates.append(pred)
    return hits


def operands(export, rows, wanted):
    ops = {}
    stem = export/'indexed/sho.text.jsonl.gz'
    packed = pinned(stem, PINS['listing'])
    index = pinned(stem.with_suffix('.gz.tsv'), PINS['index'])
    for row in entries(index):
        band = int(row['band_va'], 16)
        keys = [v for v in wanted if v & ~65535 == band]
        if not keys:
            continue
        at = int(row['file_offset'])
        data = gzip.decompress(packed[at:at+int(row['compressed_bytes'])])
        p = 0
        for v in sorted(keys):
            p = data.index(f'[{v},'.encode(), p)
            va, length, mnemonic, operations = json.loads(data[p:data.index(b'\n', p)])
            need((va, length, mnemonic, len(operations)) == (v, rows[v][0], rows[v][3], rows[v][1]), 'suffix mismatch')
            ops[v] = operations if rows[v][4] in ('native', 'branch', 'ret') else []
            need(not any(k in ('CALLIND', 'BRANCHIND') for k, _, _ in ops[v]), 'unresolved operand as indirect control')
    need(ops.keys() == wanted, 'unmatched continuation operands')
    return ops


def suffix(export, rows, windows, callers, program, data):
    graphs = {pc: successor_map(rows, w['owner'], pc+6) for pc, w in windows.items()}
    requests = set()
    for pc, edges in graphs.items():
        owner = windows[pc]['owner']
        if any(rows[v][4] == 'ret' for v in edges):
            for call, resume, parent in callers[owner]:
                need(program.count(f'{{{call:#x},{owner:#x},{resume:#x}}},\n'.encode()) == 1, 'unpublished caller or special frame')
                requests.add((call, resume, parent))
    parent_owners = {hex(parent).encode() for _, _, parent in requests}
    if requests:
        for line in io.BytesIO(data):
            if line.split(b'\t', 4)[3] in parent_owners:
                va, n, count, owner, op_name, kind, target, why = line[:-1].split(b'\t')
                rows[int(va, 16)] = int(n), int(count), int(owner, 16), op_name.decode(), kind.decode(), int(target or b'0', 16), why.decode()
    parents = {call: successor_map(rows, parent, resume) for call, resume, parent in requests}
    wanted = {v for table in (graphs, parents) for edges in table.values() for v in edges}
    roles = {v: byte_contacts(ops) for v, ops in operands(export, rows, wanted).items()}
    result = {}
    for pc, edges in graphs.items():
        owner = windows[pc]['owner']
        reverse = {}
        def add(context, graph):
            for v, nxt in graph.items():
                reverse.setdefault((context, v), [])
                for dest in nxt:
                    if dest in graph:
                        reverse.setdefault((context, dest), []).append((context, v))
        add(None, edges)
        rets = [v for v in edges if rows[v][4] == 'ret']
        matched = []
        if rets:
            for call, resume, parent in callers[owner]:
                need(resume in parents[call], 'matched resume outside caller')
                add(call, parents[call])
                reverse[call, resume].extend((None, v) for v in rets)
                matched.append([hex(call), hex(resume), hex(parent)])
        result[hex(pc)] = dict(nodes=len(reverse), published_callers=len(callers[owner]), matched=matched,
                               cuts={hex(v): rows[v][4] for v, nxt in edges.items() if not nxt},
                               reads=stale(reverse, roles, (None, pc+6)))
    return result


def stale_holds(tails):
    return {int(pc, 16): sorted({(r['register'], r['path'][-1]) for r in info['reads']})
            for pc, info in tails.items() if info['reads']}


def emitted_holds(g, files, veto):
    # The static typed screen is intentionally stricter than the generated
    # zero-vector specialization. Distinguish the two in the receipt.
    body = pinned(g/'operations/8.cpp', files['operations/8.cpp'])
    ecx = b'void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0) {\n    Step s(m,pc,1);\n    [[maybe_unused]] const Word t0=s.reg(4,4);'
    xmm = b'void op_XORPS_8b948ec4388f172c(Client& m,u32 pc) {\n    Step s(m,pc,3);\n    s.retire();\n    m.xmm[0]=xmm_zero;\n}'
    need(body.count(ecx) == body.count(xmm) == 1, 'changed generated clobber evidence')
    evidence = {}
    for pc, hits in veto.items():
        need(len(hits) == 1 and hits[0][0] in ('ecx', 'xmm0'), 'unclassified additional clobber')
        name, v = hits[0]
        key = f'bands/{int(v, 16) & ~65535:08x}.cpp'
        band = pinned(g/key, files[key])
        if name == 'ecx':
            stmt = f'op_PUSH_8c8b9ac7ec8fb54c(m,{v},0x4u);'
            evidence[hex(pc)] = [v, 'typed and emitted ECX read']
        else:
            stmt = f'op_XORPS_8b948ec4388f172c(m,{v});'
            evidence[hex(pc)] = [v, 'typed XMM0 read; generated whole-vector zero, no lane input']
        need(band.count((stmt+'\n').encode()) == 1, 'changed generated contact')
    return evidence


def service_delta(old, selected):
    header = b'va\tservice\timport\n'
    need(old.startswith(header), 'services header')
    lines = old[len(header):].splitlines(keepends=True)
    entries_by_pc = {int(line.split(b'\t', 1)[0], 16): line for line in lines}
    need(len(entries_by_pc) == len(lines) and not entries_by_pc.keys() & selected.keys(), 'duplicate service')
    for pc, service in selected.items():
        symbol = NAME if service == SERVICE else 'MSVCR80.dll!malloc'
        entries_by_pc[pc] = f'{pc:#x}\t{service}\t{symbol}\n'.encode()
    return header+b''.join(entries_by_pc[pc] for pc in sorted(entries_by_pc))


def postcheck(post, baseline, services, selected, approved_sha, windows, facts, interior, before_sha):
    files, cat_sha = catalog(post)
    cat = json.loads(pinned(post/'generated.json', cat_sha))
    if selected:
        need(cat['inputs']['compiler'].get('runs/sho-aligned-storage-913311e/approved.tsv') == approved_sha, 'post approval seal')
    else:
        need(cat_sha == before_sha, 'empty diagnostic changed catalog')
    data = pinned(post/'sites.tsv', files['sites.tsv'])
    expected = sha256()
    found = set()
    for line in io.BytesIO(baseline):
        addr = line.partition(b'\t')[0]
        if addr != b'va' and (pc := int(addr, 16)) in selected:
            symbol = NAME if selected[pc] == SERVICE else 'MSVCR80.dll!malloc'
            ending = f'\tCALL\tstop\t\timport:{symbol}\n'.encode()
            need(line.endswith(ending), 'post selection not previously stopped')
            line = line[:-len(ending)] + b'\tCALL\tservice\t\t\n'
            found.add(pc)
        expected.update(line)
    need(found == selected.keys() and expected.hexdigest() == digest(data), 'unexpected sites delta')
    need(pinned(post/'services.tsv', files['services.tsv']) == service_delta(services, selected), 'unexpected services delta')
    emitted(post, files, windows, facts, interior, selected)
    return dict(catalog=cat_sha, sites=files['sites.tsv'], services=files['services.tsv'])


def review(directory, proposal, windows, holds, facts, tails, b, noise):
    need((directory/'proposed.tsv').read_bytes() == proposal, 'peer projection disagreement')
    receipt = (directory/'receipt.json').read_bytes()
    report = json.loads(receipt)
    need({int(v, 16) for v in report['holds']} | {int(v, 16) for v in report['extra_ff15']} == holds.keys(), 'peer holds')
    need({int(v[1], 16) for v in report['raw_only_relative_patterns_inside_listed_instructions']} ==
         {int(v[0], 16) for v in noise}, 'peer unlisted relative disagreement')
    veto = stale_holds(tails)
    for pc, w in windows.items():
        claim = report['collars'][hex(pc)]
        suffix_claim = report['continuations'][hex(pc)]
        need(suffix_claim['published_callers'] == tails[hex(pc)]['published_callers'], 'peer caller discrepancy')
        need({hit['pc'] for hit in suffix_claim['unsafe_input']} == {v for _, v in veto.get(pc, [])}, 'peer stale-use discrepancy')
        need(not claim['veto'] and claim['align'] == 16 and claim['size'] == w['size'] and int(claim['end'], 16) == w['end'], 'peer collar')
        for item, (va, n, mnemonic) in zip(claim['items'], w['tiles'], strict=True):
            raw = b[va-BASE:va-BASE+n]
            need((item['pc'], item['owner'], item['bytes'], item['mnemonic'], item['width_selectors'], item['graph']) ==
                 (hex(va), hex(w['owner']), raw.hex(), mnemonic, facts[va][4], graph(va, raw, mnemonic)[0]), 'peer typed row')
    init = report['initializer']
    root = init['w28_constructor_entry']
    need(init['traversal_assumed'] is False and root['slot_va'] == '0x8a6660' and root['slot_index'] == '1798' and
         root['root'] == hex(ROOT) and root['first_site'] == '0x89b588' and root['class'] == 'blocked-certain', 'peer root')
    return dict(receipt_sha=digest(receipt), matched_tiles=len(facts), matched_physical_holds=len(holds), matched_proposal=digest(proposal))


def run(a):
    run28 = a.repo/'runs/sho-transcendentals-913311e'
    idx = json.loads(pinned(run28/'INDEX.json', PINS['run']))
    need(idx['integrity']['generated/sites.tsv'] == PINS['sites'] and idx['integrity']['generated/generated.json'] == PINS['catalog'], 'run identity')
    export = a.repo/'runs/sho-script-owners-913311e/export'
    b = pinned(a.repo/'Storm Hawks Sky Race/dev/game/sho.exe', PINS['client'])
    roots, provider = pe(b)
    windows, holds, contacts = census(b)
    interior = {v for w in windows.values() for v in range(w['first']+1, w['end'])}
    need(len(interior) == sum(w['end']-w['first']-1 for w in windows.values()) and
         not roots & (interior | {ROOT}), 'overlapping collars or PE entry')
    owned(pinned(export/'functions.tsv', PINS['functions']), windows, interior)
    facts = typed(export, b, windows, interior)
    g = a.baseline or run28/'generated'
    files, catalog_sha = catalog(g, a.baseline_catalog_sha or PINS['catalog'])
    need(files['sites.tsv'] == (a.baseline_sha or PINS['sites']), 'sites pin inconsistent with catalog')
    data = pinned(g/'sites.tsv', files['sites.tsv'])
    services = pinned(g/'services.tsv', files['services.tsv'])
    need(services == service_delta(services, {}) and not any(tag in services for tag in
         (b'\taligned_allocate\t', b'\tc_allocate\t', NAME.encode())), 'baseline services')
    gaps = pinned(g/'gaps.tsv', files['gaps.tsv'])
    need(b'0x5ba8c0\t0x5bab80\t704\t'+digest(b[0x1ba8c0:0x1bab80]).encode()+b'\n' in gaps, 'gap changed')
    rows, starts, callers = ledger(data, contacts, windows, facts, interior, holds)
    noise = physical(b, starts, interior)
    init = root_evidence(b, rows)
    program = emitted(g, files, windows, facts, interior, {})
    tails = suffix(export, rows, windows, callers, program, data)
    pool = {pc: admission(pc, w) for pc, w in windows.items()}
    proposal = ('\n'.join([HEADER, *pool.values(), ''])).encode('ascii')
    veto = stale_holds(tails)
    excluded = ('\n'.join([HEADER, *(pool[pc] for pc in sorted(veto)), ''])).encode('ascii')
    veto_table = ('pc\tregister\tread\n'+''.join(f'{pc:#x}\t{name}\t{v}\n' for pc, reads in veto.items() for name, v in reads)).encode('ascii')
    denied = ('pc\towner\tbytes\treason\n'+''.join(f'{pc:#x}\t{hex(rows[pc][2]) if pc in rows else ""}\t{contacts[pc]}\t{why}\n' for pc, why in holds.items())).encode('ascii')
    summary = dict(baseline_sites=files['sites.tsv'], baseline_catalog=catalog_sha, proposals=len(pool),
                   proposal_sha=digest(proposal), holds_sha=digest(denied), holds=Counter(holds.values()),
                   suffix_holds={hex(pc): reads for pc, reads in veto.items()}, suffix_sha=digest(veto_table),
                   continuation_holds_sha=digest(excluded), matched_return_queries=sum(len(t['matched']) for t in tails.values()),
                   consumers=Counter(w['role'] for w in windows.values()), interior_bytes=len(interior),
                   instructions=len(facts), relative_noise=len(noise), suffix_cases=sum(t['nodes'] for t in tails.values()))
    receipt = dict(summary=summary, pins=PINS, provider=provider, constructor=init, relative_noise=noise, tails=tails,
                   emitted_holds=emitted_holds(g, files, veto),
                   windows={hex(pc): dict(first=hex(w['first']), end=hex(w['end']), role=w['role'],
                                         tiles={hex(v): facts[v] for v, _, _ in w['tiles']}) for pc, w in windows.items()})
    if a.emit:
        for name, blob in [('proposed.tsv', proposal), ('holds.tsv', denied), ('suffix_holds.tsv', veto_table),
                           ('continuation_holds.tsv', excluded), ('receipt.json', (json.dumps(receipt, sort_keys=True, indent=2)+'\n').encode('ascii'))]:
            Path(__file__).with_name(name).write_bytes(blob)
    if a.peer:
        need((a.peer/'continuation_holds.tsv').read_bytes() == excluded, 'peer continuation veto disagreement')
        summary['peer'] = review(a.peer, proposal, windows, holds, facts, tails, b, noise)
    if a.approved:
        need(a.approved.name.lower() not in ('proposed.tsv', 'holds.tsv', 'continuation_holds.tsv', 'suffix_holds.tsv') and
             a.approved.resolve() != Path(__file__).with_name('proposed.tsv').resolve(), 'separate approval file required')
        selected = approve(pinned(a.approved, a.approved_sha), pool, b, rows)
        need(not selected.keys() & veto.keys(), 'selection includes stale-register hold')
        summary['selected'] = Counter(selected.values())
        if a.post:
            summary['post'] = postcheck(a.post, data, services, selected, a.approved_sha, windows, facts, interior, catalog_sha)
    return summary


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--repo', type=Path, default=Path.cwd())
    ap.add_argument('--emit', action='store_true')
    ap.add_argument('--baseline', type=Path)
    ap.add_argument('--baseline-sha')
    ap.add_argument('--baseline-catalog-sha')
    ap.add_argument('--approved', type=Path)
    ap.add_argument('--approved-sha')
    ap.add_argument('--post', type=Path)
    ap.add_argument('--peer', type=Path, help='AlignGuard output directory')
    a = ap.parse_args()
    need(bool(a.baseline) == bool(a.baseline_sha) == bool(a.baseline_catalog_sha) and
         bool(a.approved) == bool(a.approved_sha) and (not a.post or a.approved) and
         (not a.emit or not any((a.baseline, a.approved, a.peer, a.post))), 'incomplete pins or read-only mode')
    print(json.dumps(run(a), sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, OSError, IndexError, struct.error) as error:
        raise SystemExit(f'REFUSED: {error}')
