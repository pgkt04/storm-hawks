"""Read-only W17/W18 WNDCLASSA certificate. Compare metadata, never run a guest operation."""
from __future__ import annotations

import csv
from dataclasses import dataclass, replace
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct
import sys

PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
W6 = Path('runs/sho-init-913311e/export/indexed')
W17 = Path('runs/sho-shutdown-913311e/export')
W18 = Path('runs/sho-lifetime-913311e')
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX17 = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
FUNCTIONS = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
INDEX18 = '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e'
LIST = 'sho.text.jsonl.gz'
BASE, MAIN, PROC, NAME, CRT = 0x400000, 0x4014b0, 0x4012b0, 0x8a694c, 0x694ce9
CUR, CREATE, REG, METRIC = 0x8a4844, 0x8a4848, 0x8a484c, 0x8a4850
SLOTS = {CUR: 'LoadCursorA', CREATE: 'CreateWindowExA', REG: 'RegisterClassA', METRIC: 'GetSystemMetrics'}
# Exclusive windows: raw bytes, unmodified decoded JSONL (including LF), first/end selector byte.
WINDOWS = {
    (0x694e1b, 0x694e29): ('d1d0b8c284e2233f92bba132816b96bce4db42decea03593b94cf66e1a347eb4',
                           '38297f91c0a9d62a5fb97e18fb3c9541ac4f8fc1c8457ce987dcdf47fb1eeb02', 555406, 555411),
    (MAIN, 0x40158b): ('10d6235060b80d7bb074142787dabc73517ebb762a17a0d62ca662b976c6380d',
                       'a13f4cd2e14782dd39fd6a8d5bf2758ecb11358c9246819af8a09b3b291ac3e3', 222, 271),
    (0x401630, 0x401646): ('192df34b883ef1e00aa9b8bf490f7564c579f37e72080d821dfa5b91587b36de',
                           '9d0d560999c85e176b2152aa37eec45a0ad9b4578b18e19cef24bea9b9abe3bd', 307, 315),
}


class Refused(ValueError):
    pass


def require(condition, why):
    if not condition:
        raise Refused(why)


def sealed(path, digest):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == digest, f'seal: {path}')
    return data


def tsv(blob):
    return csv.DictReader(io.StringIO(blob.decode('ascii')), delimiter='\t')


def u32(b, i):
    return struct.unpack_from('<I', b, i)[0]


def check_name(pointer, contents, rights):
    require(pointer == NAME and contents == b'App\0' and rights == 'read', 'class key')


def image_evidence(image, generated):
    pe = u32(image, 60)
    opt = pe + 24
    require(image[:2] == b'MZ' and image[pe:pe+6] == b'PE\0\0L\x01' and
            image[opt:opt+2] == b'\x0b\x01' and u32(image, opt+28) == BASE, 'PE32 identity')
    count = struct.unpack_from('<H', image, pe+6)[0]
    table = opt + struct.unpack_from('<H', image, pe+20)[0]
    sections = [struct.unpack_from('<8sIIII12xI', image, table+40*i) for i in range(count)]
    # Raw offsets equal RVA only for these reviewed original section spans.
    for i, (label, rights) in enumerate(((b'.text', 0x60000020), (b'.rdata', 0x40000040), (b'.data', 0xc0000040))):
        name, _, va, size, raw, flags = sections[i]
        require(name.rstrip(b'\0') == label and flags == rights and va == raw and raw+size <= len(image), 'section')
    _, size, rd, raw_size, _, _ = sections[1]
    imports, length = struct.unpack_from('<II', image, opt+104)
    iat, nbytes = struct.unpack_from('<II', image, opt+192)
    require((imports, length, iat, nbytes) == (0x606d08, 0x140, rd, 2632) and
            rd+nbytes <= NAME-BASE < NAME-BASE+4 <= rd+size <= rd+raw_size, 'RO spans')
    descriptors = [struct.unpack_from('<IIIII', image, p) for p in range(imports, imports+length, 20)]
    require(descriptors[-1] == (0,)*5, 'import termination')
    user = [d for d in descriptors[:-1] if image[d[3]:d[3]+11] == b'USER32.dll\0']
    require(user == [(0x60768c, 0, 0, 0x6079bc, CUR-BASE)], 'unique USER32 descriptor')
    for slot, symbol in SLOTS.items():
        pos = slot-BASE
        ref = u32(image, user[0][0] + slot-CUR)
        require(iat <= pos <= iat+nbytes-4 and ref == u32(image, pos) and rd <= ref < rd+size and
                image[ref+2:ref+3+len(symbol)] == symbol.encode()+b'\0', f'ILT/IAT: {symbol}')
    meta = json.loads(generated('image_data.json'))
    sec = next(s for s in meta['sections'] if s['name'] == '.rdata')
    h = sha256(bytes(nbytes))
    h.update(memoryview(image)[rd+nbytes:rd+size])
    require(meta['iat'] == {'bytes': nbytes, 'policy': 'zeroed, read-only', 'va': hex(BASE+rd)} and
            sec['va'] == hex(BASE+rd) and sec['initialized_bytes'] == size and
            h.hexdigest() == sec['initialized_sha256'], 'guest .rdata with neutralized IAT')
    src = generated('image_data.cpp')
    require(src.count(b'{0x8a6000, Rights::read, prefix(page_8a6000)}') == 1, 'guest page rights')
    start = src.index(b'page_8a6000[] =')
    literal = bytes.fromhex(b''.join(re.findall(rb'\\x([a-fA-F0-9]{2})', src[start:src.index(b';', start)])).decode())
    require(len(literal) <= 4096 and literal.ljust(4096, b'\0') == image[0x4a6000:0x4a7000], 'guest name page')
    name = literal[0x94c:0x950]
    check_name(NAME, name, sec['rights'])
    return {'pointer': hex(NAME), 'raw_offset': hex(NAME-BASE), 'sha256_including_nul': sha256(name).hexdigest(),
            'same_byte_sequences_in_file': image.count(name), 'guest_page_literal_bytes': len(literal)}


@dataclass(frozen=True)
class Row:
    pc: int
    raw: bytes
    mnemonic: str
    ops: list
    first: int
    selectors: bytes


def match(row, encoding, mnemonic, ops, selectors):
    require(row.raw == encoding, f'encoding {row.pc:x}')
    require(row.mnemonic == mnemonic and row.ops == ops, f'typed operands {row.pc:x}')
    require(row.selectors == selectors, f'space selectors {row.pc:x}')


# Literal varnode and operation shapes only. No values, memory model or execution.
def r(off, size=4): return ['register', off, size]
def k(n, size=4): return ['const', n, size]
def u(off, size=4): return ['unique', off, size]
def ram(address): return ['ram', address, 4]
def op(name, out, *args): return [name, out, list(args)]
def cp(out, src): return op('COPY', out, src)
SPACE = ['space', 'ram', 0]
SP, BP = r(16), r(20)
SUB4 = op('INT_SUB', SP, SP, k(4))


def call_shape(row, form, target):
    if form == 'E8':
        raw = b'\xe8' + struct.pack('<i', target-row.pc-5)
        prefix, end = [], op('CALL', None, ram(target))
    elif form in ('FF15', 'FFD6'):
        if form == 'FF15':
            raw, src = b'\xff\x15'+struct.pack('<I', target), ram(target)
        else:
            require(target == 24, 'ESI selector')
            raw, src = b'\xff\xd6', r(24)
        prefix, end = [cp(u(388864), src)], op('CALLIND', None, u(388864))
    else:
        raise Refused('call form')
    ret = op('STORE', None, SPACE, SP, k(row.pc+len(raw)))
    match(row, raw, 'CALL', prefix+[SUB4, ret, end], b'\x08')


def push(row, encoding, source):
    raw = bytes.fromhex(encoding)
    temp = u({0x68: 544512, 0x6a: 543488}.get(raw[0], 267520))
    match(row, raw, 'PUSH', [cp(temp, source), SUB4, op('STORE', None, SPACE, SP, temp)], b'\x08')


def frame_move(row, encoding, displacement, value, action):
    addr = u(26112)
    ops = [op('INT_ADD', addr, BP, k(displacement & 0xffffffff))]
    if action == 'store':
        ops += [cp(u(41728), value), op('STORE', None, SPACE, addr, u(41728))]
    elif action == 'load':
        ops += [op('LOAD', u(94720), SPACE, addr), cp(value, u(94720))]
    else:
        require(action == 'lea', 'addressing form')
        ops += [cp(value, addr)]
    lea = action == 'lea'
    match(row, bytes.fromhex(encoding), 'LEA' if lea else 'MOV', ops, b'' if lea else b'\x04')


# In WNDCLASSA declaration order, not emission order. No host ABI packing.
FIELDS = (
    ('style',         0x401516, 'c745c803000000', k(3)),
    ('lpfnWndProc',   0x40151d, 'c745ccb0124000', k(PROC)),
    ('cbClsExtra',    0x401503, '894dd0', r(4)),
    ('cbWndExtra',    0x401506, '894dd4', r(4)),
    ('hInstance',     0x401524, '895dd8', r(12)),
    ('hIcon',         0x401509, '894ddc', r(4)),
    ('hCursor',       0x401527, '8945e0', r(0)),
    ('hbrBackground', 0x40150c, '894de4', r(4)),
    ('lpszMenuName',  0x40150f, '894de8', r(4)),
    ('lpszClassName', 0x40152a, 'c745ec4c698a00', k(NAME)),
)


def check_setup(rows):
    for pc, raw, src in (
        (0x694e1b, '50', r(0)), (0x694e1c, '56', r(24)), (0x694e1d, '6a00', k(0)),
        (0x694e1f, '6800004000', k(BASE)), (MAIN, '55', BP), (0x4014b3, '6aff', k(0xffffffff)),
        (0x4014b5, '684bae8200', k(0x82ae4b)), (0x4014c0, '50', r(0)), (0x4014c7, '53', r(12)),
        (0x4014c8, '56', r(24)), (0x4014c9, '57', r(28)), (0x4014d1, '50', r(0)),
        (0x4014e1, '50', r(0)), (0x4014f5, '68ea030000', k(1002)), (0x4014fa, '53', r(12)),
        (0x401515, '51', r(4)), (0x401556, '53', r(12)), (0x40157d, '50', r(0)),
        (0x40157e, '684c698a00', k(NAME)), (0x401583, '6a00', k(0))):
        push(rows[pc], raw, src)
    match(rows[0x4014b1], b'\x8b\xec', 'MOV', [cp(BP, SP)], b'')
    require(rows[0x4014c1].ops[2] == op('INT_SUB', SP, SP, k(0x59c)) and
            rows[0x4014e7].ops[2] == op('INT_ADD', SP, SP, k(4)), 'local size / parser cleanup')
    frame_move(rows[0x4014d2], '8d45f4', -12, r(0), 'lea')
    frame_move(rows[0x4014db], '8965f0', -16, SP, 'store')
    frame_move(rows[0x4014de], '8b4510', 16, r(0), 'load')
    frame_move(rows[0x4014f2], '8b5d08', 8, r(12), 'load')
    frame_move(rows[0x401512], '8d4dc8', -0x38, r(4), 'lea')
    for i, (_, pc, raw, source) in enumerate(FIELDS):
        frame_move(rows[pc], raw, -0x38+i*4, source, 'store')
    for pc, form, target in ((0x694e24, 'E8', MAIN), (0x4014e2, 'E8', 0x401080),
                             (0x4014fb, 'FF15', CUR), (0x401531, 'FF15', REG), (0x401585, 'FF15', CREATE),
                             (0x401548, 'FFD6', 24), (0x40154e, 'FFD6', 24), (0x401552, 'FFD6', 24)):
        call_shape(rows[pc], form, target)
    for pc, off in ((0x401501, 4), (0x401630, 0)):
        require(rows[pc].ops[2] == op('INT_XOR', r(off), r(off), r(off)), 'self XOR')
    for pc, branch, width, temp in ((0x4014ea, 0x4014ec, 4, 673280), (0x401537, 0x40153a, 2, 672768)):
        source, result = r(0, width), u(temp, width)
        require(rows[pc].ops[2] == op('INT_AND', result, source, source) and
                rows[pc].ops[4] == op('INT_EQUAL', r(518, 1), result, k(0, width)) and
                rows[branch].ops == [op('CBRANCH', None, ram(0x401630), r(518, 1))], 'return-width/ZF gate')
    match(rows[0x401540], bytes.fromhex('8b3550488a00'), 'MOV', [cp(r(24), ram(METRIC))], b'')
    match(rows[0x401561], bytes.fromhex('a10cd0a000'), 'MOV', [cp(r(0), ram(0xa0d00c))], b'')
    require(rows[0x401643].raw == b'\xc2\x10\0' and
            rows[0x401643].ops[2] == op('INT_ADD', SP, SP, k(16)), 'WinMain RET 16')


# Typed inputs AND destinations. Interior ram spans count, not just exact word starts.
PROTECTED = ((MAIN, 0x4016e3), (PROC, PROC+1), (CUR, METRIC+4), (NAME, NAME+8))


def aliases(body):
    # Sealed compact JSONL has decimal offsets. Include the preceding 16 bytes for overlap.
    prefixes = {str(n).encode() for lo, hi in PROTECTED for n in range((lo-16)//1000, (hi-1)//1000+1)}
    pattern = rb',(?:'+b'|'.join(sorted(prefixes))+rb')\d{3},'
    last = -1
    for m in re.finditer(pattern, body):
        if m.start() < last:
            continue
        start = body.rfind(b'\n', 0, m.start())+1
        last = body.index(b'\n', m.start())
        pc, _, _, ops = json.loads(body[start:last])
        for kind, dst, src in ops:
            for part, node in enumerate([dst, *src]):
                if not node or node[0] not in ('const', 'ram'):
                    continue
                space, va, width = node
                end = va+(width if space == 'ram' else 1)
                if not any(va < hi and end > lo for lo, hi in PROTECTED):
                    continue
                if MAIN <= pc < 0x4016e3 and 0x40158b <= va < 0x4016e3:
                    continue  # Local continuations after the protected prefix.
                yield pc, kind, part, space, va, width


def validate_aliases(found):
    expected = [(0x694e24, 'CALL', 1, 'ram', MAIN, 4), (0x4016ed, 'COPY', 1, 'const', 0x401630, 4)]
    expected += [(pc, 'COPY', 1, 'ram', slot, 4) for pc, slot in
                 ((0x4014fb, CUR), (0x401531, REG), (0x401540, METRIC), (0x401585, CREATE))]
    expected += [(pc, 'COPY', 1, 'const', addr, 4) for pc, addr in
                 ((0x40151d, PROC), (0x40152a, NAME), (0x40157e, NAME))]
    expected += [(pc, 'STORE', 3, 'const', pc+length, 4) for pc, length in
                 ((0x4014e2, 5), (0x4014fb, 6), (0x401531, 6), (0x401548, 2), (0x40154e, 2), (0x401552, 2))]
    require(sorted(found) == sorted(expected), 'unexpected typed alias or ingress')


def read_listing(image):
    base = W17/'indexed'
    index = json.loads(sealed(base/'index.json', INDEX17))
    sealed(W6/'index.json', INDEX17)
    require(index['sha256'] == IMAGE and index['language'] == 'x86:LE:32:default', 'listing identity')
    artifacts = index['artifacts']
    for file, digest in artifacts.items():
        sealed(W6/file, digest)
    reg = {x['name']: (int(x['offset'], 0), int(x['bytes'])) for x in
           tsv(sealed(base/(LIST+'.registers.tsv'), artifacts[LIST+'.registers.tsv']))}
    require([reg[n] for n in 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()] == [(i, 4) for i in range(0, 32, 4)]
            and reg['AX'] == (0, 2) and reg['ZF'] == (518, 1), 'register map')
    widths = sealed(base/(LIST+'.widths'), artifacts[LIST+'.widths'])
    compressed = sealed(base/LIST, artifacts[LIST])
    rows, found, windows = {}, [], []
    pos = wi = count = 0
    for B in tsv(sealed(base/(LIST+'.tsv'), artifacts[LIST+'.tsv'])):
        require((int(B['file_offset']), int(B['widths_offset'])) == (pos, wi), 'band selectors')
        part = memoryview(compressed)[pos:pos+int(B['compressed_bytes'])]
        require(sha256(part).hexdigest() == index['bands'][B['band_va']], 'band seal')
        body = gzip.decompress(part)
        n, w = body.count(b'\n'), body.count(b'["space","ram",0]')
        require(n == int(B['instructions']) and w == int(B['widths_bytes']), 'band rows/widths')
        found.extend(aliases(body))
        for (lo, hi), (raw_hash, ir_hash, first, end) in WINDOWS.items():
            if lo & ~0xffff != int(B['band_va'], 0):
                continue
            a = body.index(f'[{lo},'.encode())
            b = body.index(f'[{hi},'.encode(), a)
            chunk = body[a:b]
            require(sha256(chunk).hexdigest() == ir_hash and sha256(image[lo-BASE:hi-BASE]).hexdigest() == raw_hash,
                    'raw/typed window seal')
            selector = wi + body.count(b'["space","ram",0]', 0, a)
            require(selector == first, 'selector start')
            pc, ops_count = lo, 0
            for line in chunk.splitlines():
                va, size, name, ops = json.loads(line)
                require(va == pc and va not in rows, 'contiguous unique rows')
                num = line.count(b'["space","ram",0]')
                rows[va] = Row(va, image[va-BASE:va-BASE+size], name, ops, selector, widths[selector:selector+num])
                selector += num
                pc += size
                ops_count += len(ops)
            require((pc, selector) == (hi, end), 'window end')
            windows.append({'start': hex(lo), 'end_exclusive': hex(hi), 'rows': chunk.count(b'\n'), 'ops': ops_count,
                            'raw_sha256': raw_hash, 'jsonl_sha256': ir_hash, 'selectors': [first, end]})
        pos += len(part)
        wi += w
        count += n
    require((pos, wi, count) == (len(compressed), len(widths), 1422697), 'listing totals')
    validate_aliases(found)
    require(rows[0x4014fb].first == 239 and rows[0x401531].first == 251 and
            widths[239:252] == b'\x08'+b'\x04'*5+b'\x08'+b'\x04'*5+b'\x08', 'focus sidecar')
    return rows, windows, found


def relative_hit(text, offset, bias, lo, hi):
    code = text[offset]
    if code in (0xe8, 0xe9):
        size, displacement = 5, struct.unpack_from('<i', text, offset+1)[0]
    elif code == 0x0f and 0x80 <= text[offset+1] <= 0x8f:
        size, displacement = 6, struct.unpack_from('<i', text, offset+2)[0]
    elif code == 0xeb or 0x70 <= code <= 0x7f or 0xe0 <= code <= 0xe3:
        size, displacement = 2, struct.unpack_from('<b', text, offset+1)[0]
    else:
        return False
    return lo <= bias+offset+size+displacement < hi


def raw_aliases(image, gaps):
    # Include unaligned little-endian dwords everywhere, even inside other objects.
    high = {struct.pack('<H', lo >> 16) for lo, _ in PROTECTED}
    words = []
    for suffix in high:
        p = image.find(suffix, 2)
        while p != -1:
            value = u32(image, p-2)
            if any(lo <= value < hi for lo, hi in PROTECTED):
                words.append((p-2, value))
            p = image.find(suffix, p+1)
    require(sorted(words) == [(0x14fd, CUR), (0x1520, PROC), (0x152d, NAME), (0x1533, REG),
                              (0x1542, METRIC), (0x157f, NAME), (0x1587, CREATE), (0x16ee, 0x401630),
                              (0x4a6950, NAME), (0x4df57d, 0x401600)], 'unaligned word alias')
    rel = [BASE+m.start() for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]', image, 0)
           if 0x1000 <= m.start() < 0x4a37f7 and relative_hit(image, m.start(), BASE, MAIN, 0x40158b)]
    require(rel == [0x694e24], 'raw rel32 arrival')
    total = 0
    for g in tsv(gaps):
        a, b = int(g['start'], 0)-BASE, int(g['end_exclusive'], 0)-BASE
        require(b-a == int(g['bytes']) and sha256(image[a:b]).hexdigest() == g['sha256'], 'gap seal')
        require(not any(relative_hit(image, i, BASE, MAIN, 0x40158b) for i in range(a, b)), 'gap arrival')
        total += b-a
    require(total == 450402, 'gap total')
    return [[hex(i), hex(v)] for i, v in sorted(words)]


def owners():
    expected = {MAIN: '004014b0-00401659;00401660-004016e2', PROC: '004012b0-00401496',
                CRT: '00694ce9-00694e62;00694e92-00694eae;00694eb6-00694ec7'}
    seen = set()
    for f in tsv(sealed(W17/'functions.tsv', FUNCTIONS)):
        entry = int(f['entry_va'], 16)
        if entry in expected:
            require(entry not in seen and f['thunk'] == '0' and f['inclusive_ranges'] == expected[entry], 'function owner')
            seen.add(entry)
        for pair in f['inclusive_ranges'].split(';'):
            if pair:
                lo, hi = (int(s, 16) for s in pair.split('-'))
                if lo < 0x40158b and hi >= MAIN:
                    require(entry == MAIN, 'overlapping owner')
    require(seen == set(expected), 'owner completeness')


def check_sites(rows, generated):
    expected = {p: ('native', '', '') for p in rows}
    for p, target in ((0x694e24, MAIN), (0x4014e2, 0x401080), (0x401262, 0x4046d0),
                      (0x401600, 0x42b310), (0x401611, 0x42f170)):
        expected[p] = 'call', hex(target), ''
    for p in (0x4014ec, 0x40153a):
        expected[p] = 'branch', '0x401630', ''
    expected[0x401643] = 'ret', '', ''
    expected[0x694d78] = 'initializer', '0x695734', ''
    expected[0x694da1] = 'stop', '0x69572e', 'offline:crt.constructor_dispatch'
    for p in (0x694ddc, 0x401486, 0x401548, 0x40154e, 0x401552):
        expected[p] = 'stop', '', 'not-near-direct-call'
    for p, name in ((0x4014fb, SLOTS[CUR]), (0x401531, SLOTS[REG]), (0x401585, SLOTS[CREATE]),
                    (0x40144d, 'DefWindowProcA'), (0x401595, 'ShowWindow'), (0x40159c, 'UpdateWindow'),
                    (0x4015ce, 'DispatchMessageA'), (0x4016e7, 'DestroyWindow')):
        expected[p] = 'stop', '', 'import:USER32.dll!'+name
    expected[0x401540] = 'stop', '', 'import-value:USER32.dll!GetSystemMetrics'
    expected[0x694f37] = 'stop', '', 'import:MSVCR80.dll!_encode_pointer'
    expected[0x695491] = 'stop', '', 'register-class'
    for p in (0x404760, 0x4047ff, 0x40485d):
        expected[p] = 'stop', '', 'import:MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z'
    sites = generated('sites.tsv')
    seen = set()
    for m in re.finditer(rb'(?m)^0x(?:401|404|694|695)[0-9a-f]{3}\t[^\n]*', sites):
        va, size, n, owner, form, kind, target, reason = m[0].decode().rstrip('\r').split('\t')
        pc = int(va, 0)
        if pc not in expected:
            continue
        require(pc not in seen and (kind, target, reason) == expected[pc], f'site gate {pc:x}')
        seen.add(pc)
        if pc in rows:
            row = rows[pc]
            require((int(size), int(n), int(owner, 0), form) ==
                    (len(row.raw), len(row.ops), CRT if pc >= 0x694e1b else MAIN, row.mnemonic), 'site join')
    require(seen == set(expected), 'site completeness')
    require(not any(int(s['va'], 0) in rows for s in tsv(generated('services.tsv'))), 'service grant')
    return {hex(pc): reason for pc, (kind, _, reason) in expected.items() if kind == 'stop'}


def generated_uses(generated):
    # Source metadata only: immutable operation selectors, not translated execution.
    band = generated('bands/00400000.cpp')
    for pc, opcode, tag, reg in ((0x401501, 'XOR', '988346022badd88f', 4),
                                 (0x401537, 'TEST', 'af1fa38505347fa6', None),
                                 (0x401630, 'XOR', '0614199b9892816d', 0)):
        key = f'op_{opcode}_{tag}'.encode()
        require(band.count(key+f'(m,{pc:#x},'.encode()) == 1, 'operation selector')
        text = generated(f'operations/{tag[0]}.cpp')
        start = text.index(key+b'(Client&')
        part = text[start:text.index(b'\n}', start)]
        if reg is None:
            require(re.findall(rb's\.reg\(([^)]*)\)', part) == [b'0,2', b'0,2'], 'only AX consumed')
        else:
            require(part.index(f's.put({reg},4,Word{{0}});'.encode()) < part.index(b's.reg('), 'independent definition')


def evidence():
    image = sealed(PE, IMAGE)
    idx = json.loads(sealed(W18/'INDEX.json', INDEX18))
    require(idx['input_sha256'] == IMAGE and idx['export'] == W17.as_posix(), 'W18 source')
    gen = W18/'generated'
    files = json.loads(sealed(gen/'generated.json', idx['integrity']['generated/generated.json']))['files']
    def generated(name):
        return sealed(gen/name, files[name])
    owners()
    name = image_evidence(image, generated)
    rows, windows, refs = read_listing(image)
    check_setup(rows)
    words = raw_aliases(image, generated('gaps.tsv'))
    gates = check_sites(rows, generated)
    generated_uses(generated)
    return {'decision': 'HOLD', 'scope': 'static only; no service, registration, returned atom, path or callback granted',
            'pe': IMAGE, 'w17_index': INDEX17, 'w17_owners': FUNCTIONS, 'w18_index': INDEX18,
            'sites': files['sites.tsv'], 'name': name, 'windows': windows,
            'fields': [{'field': label, 'offset': 4*i, 'ebp_displacement': -0x38+i*4, 'writer': hex(pc),
                        'source': source, 'selector_index': rows[pc].first} for i, (label, pc, _, source) in enumerate(FIELDS)],
            'typed_aliases': [[hex(p), op, pos, kind, hex(addr), width] for p, op, pos, kind, addr, width in refs],
            'raw_offset_and_pointer': words, 'stop_selectors': gates}


def negatives():
    # Independent synthetic metadata only. No machine state, loader or input file needed.
    rejected = []
    def deny(label, fn, *args):
        try:
            fn(*args)
        except Refused:
            rejected.append(label)
            return
        raise AssertionError(label)
    pc, slot = 0x100, 0x200
    indirect = Row(pc, b'\xff\x15\0\x02\0\0', 'CALL', [cp(u(388864), ram(slot)), SUB4,
                   op('STORE', None, SPACE, SP, k(0x106)), op('CALLIND', None, u(388864))], 5, b'\x08')
    call_shape(indirect, 'FF15', slot)
    for label, change in [('E8 substituted', dict(raw=b'\xe8\xfb\0\0\0')), ('wrong slot', dict(raw=b'\xff\x15\x04\x02\0\0')),
                          ('short selector', dict(selectors=b'')), ('selector/data confusion', dict(selectors=b'\x04')),
                          ('duplicate selector', dict(selectors=b'\x08\x08')), ('lost resume', dict(ops=indirect.ops[:2]+indirect.ops[3:]))]:
        deny(label, call_shape, replace(indirect, **change), 'FF15', slot)
    for label, i, operand in [('immediate not slot', 0, cp(u(388864), k(slot))), ('wrong stack', 1, op('INT_SUB', BP, BP, k(4))),
                              ('wrong resume', 2, op('STORE', None, SPACE, SP, k(0x105))),
                              ('unrelated temporary', 3, op('CALLIND', None, u(388865))), ('direct IR', 3, op('CALL', None, ram(slot)))]:
        bad = list(indirect.ops)
        bad[i] = operand
        deny(label, call_shape, replace(indirect, ops=bad), 'FF15', slot)
    store = Row(pc, b'\x89\x45\xf8', 'MOV', [op('INT_ADD', u(26112), BP, k(0xfffffff8)), cp(u(41728), r(0)),
                op('STORE', None, SPACE, u(26112), u(41728))], 6, b'\x04')
    frame_move(store, '8945f8', -8, r(0), 'store')
    for label, offset, source in [('overlap', -7, r(0)), ('wrong register', -8, r(4)), ('AX truncation', -8, r(0, 2)),
                                  ('constant cursor', -8, k(0))]:
        deny(label, frame_move, store, '8945f8', offset, source, 'store')
    for label, address, content, rights in [('wrong address', NAME+4, b'App\0', 'read'), ('case', NAME, b'app\0', 'read'),
                                            ('missing NUL', NAME, b'App', 'read'), ('writable', NAME, b'App\0', 'read_write')]:
        deny(label, check_name, address, content, rights)
    middle = [pc, 5, 'CALL', [op('CALL', None, ram(MAIN+1))]]
    overlap = [pc+5, 5, 'MOV', [cp(['ram', REG-2, 4], r(0))]]
    found = list(aliases(b''.join(json.dumps(x, separators=(',', ':')).encode()+b'\n' for x in (middle, overlap))))
    require(found == [(pc, 'CALL', 1, 'ram', MAIN+1, 4), (pc+5, 'COPY', 0, 'ram', REG-2, 4)], 'synthetic alias coverage')
    require(relative_hit(b'\xeb\xfe', 0, 0x100, 0x100, 0x101) and
            relative_hit(b'\x0f\x84\0\0\0\0', 0, 0x100, 0x106, 0x107), 'synthetic gap coverage')
    return {'rejected': rejected, 'detected': ['interior CALL', 'overlapping RAM destination', 'short relative', 'near relative']}


if __name__ == '__main__':
    if sys.argv[1:] not in ([], ['--fixtures']):
        raise SystemExit('usage: python -I -B check_class.py [--fixtures]')
    print(json.dumps(negatives() if sys.argv[1:] else evidence(), indent=2))
