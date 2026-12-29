"""Static W22/W31 caller ledger. Never executes p-code, services or target instructions."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
from hashlib import sha256
import json
import re
from pathlib import Path
import struct
import sys

HERE = Path(__file__).resolve().parent
W31 = 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'
CATALOG = '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'
W32 = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
MATRIX_CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
MATRIX_LEDGER = '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'
MATRIX_DELTAS = '2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860'
GRAPH = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
BASE, SLOT, SINK = 0x400000, 0x8a4354, 0x520c80
CALL = bytes.fromhex('ff1554438a00')
SYMBOL = 'MSVCP80.dll!?c_str@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ'
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'


def require(ok, label):
    if not ok:
        raise ValueError(label)


def digest(data):
    return sha256(data).hexdigest()


def pinned(path, pin):
    data = path.read_bytes()
    require(digest(data) == pin, path)
    return data


class Layout:
    def __init__(self, data):
        self.rows, self.thunks, spans = {}, set(), []
        for row in csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t'):
            owner = int(row['entry_va'], 16)
            self.rows[owner] = row
            if row['thunk'] != '0':
                self.thunks.add(owner)
            for r in row['inclusive_ranges'].split(';'):
                a, b = map(lambda x: int(x, 16), r.split('-'))
                spans.append((a, b, owner))
        self.spans = sorted(spans)
        self.starts = [a for a, b, owner in self.spans]

    def owner(self, addr):
        a, b, owner = self.spans[bisect_right(self.starts, addr)-1]
        return owner if a <= addr <= b else 0


def imports(image):
    def u32(addr):
        return struct.unpack_from('<I', image, addr)[0]

    def string(addr):
        return image[addr:image.index(b'\0', addr)].decode('ascii')

    # In this pinned PE the .text and .rdata RVAs coincide with file offsets.
    opt = u32(60) + 24
    require(u32(opt+28) == BASE and struct.unpack_from('<H', image, opt)[0] == 267, 'not PE32')
    directory, size = struct.unpack_from('<II', image, opt+104)
    result = {}
    for d in range(directory, directory+size, 20):
        src, stamp, _, dll, iat = struct.unpack_from('<IIIII', image, d)
        if not dll:
            break
        if string(dll) != 'MSVCP80.dll':
            continue
        require(stamp == 0 and src != 0, 'bound import')
        while u32(src):
            require(u32(src) == u32(iat) and not u32(src) >> 31, 'non-named or bound IAT')
            result[BASE+iat] = string(dll) + '!' + string(u32(src)+2)
            src += 4
            iat += 4
    require([v for v, name in result.items() if name == SYMBOL] == [SLOT], 'wrong getter import')
    return result


def candidates(sites, image):
    selected, starts, targets = {}, {}, defaultdict(list)
    n = 0
    with sites.open('rb') as stream:
        next(stream)
        for line in stream:
            fields = line.split(b'\t')
            if fields[6]:
                targets[int(fields[6], 16)].append(int(fields[0], 16))
            if b'!?c_str@?$basic_string@D' not in line:
                continue
            pc, size, ops, owner, mnemonic, kind, target, reason = line.decode('ascii').rstrip('\n').split('\t')
            va = int(pc, 16)
            at = va - BASE
            require((size, ops, mnemonic, kind, target, reason) ==
                    ('6', '4', 'CALL', 'stop', '', 'import:'+SYMBOL) and image.startswith(CALL, at), pc)
            n += 1
            starts[va] = int(owner, 16) if owner else 0
            if image.startswith(b'\x8d\x8c\x24', at-7):
                lea, delta = va-7, int.from_bytes(image[at-4:at], 'little', signed=True)
            elif image.startswith(b'\x8d\x4c\x24', at-4):
                lea, delta = va-4, int.from_bytes(image[at-1:at], 'little', signed=True)
            else:
                continue
            if (image[at+6:at+8] != b'\x50\x68' or image[at+12] != 232 or
                    va+17+struct.unpack_from('<i', image, at+13)[0] != SINK):
                continue
            literal = struct.unpack_from('<I', image, at+8)[0]
            require(delta >= 0 and not delta % 4, 'receiver alignment')
            selected[va] = (lea, delta, literal)
    require(n == len(starts) == 801 and len(selected) == 60, 'W31 candidate census')
    return selected, starts, targets


def typed_listing(export, widths, pcs, ranges):
    path = export / 'indexed/sho.text.jsonl.gz'
    pinned(path, GRAPH)
    # Read each required listing band once. The independent band-index pin fixes
    # selector positioning even for the first instruction of a requested band.
    index = pinned(path.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    bands = defaultdict(set)
    for pc in pcs:
        bands[pc >> 16].add(pc)
    for a, b in ranges:
        for pc in range(a, b):
            bands[pc >> 16].add(pc)
    rows, selectors = {}, {}
    with path.open('rb') as f:
        for m in csv.DictReader(index.decode('ascii').splitlines(), delimiter='\t'):
            wanted = bands[int(m['band_va'], 16) >> 16]
            if not wanted:
                continue
            f.seek(int(m['file_offset']))
            offset = int(m['widths_offset'])
            for line in gzip.decompress(f.read(int(m['compressed_bytes']))).splitlines():
                pc = int(line[1:line.index(b',')])
                end = offset + line.count(b'["space",')
                if pc in wanted:
                    rows[pc] = json.loads(line)
                    selectors[pc] = widths[offset:end]
                offset = end
            require(offset == int(m['widths_offset'])+int(m['widths_bytes']), 'selector drift')
    return rows, selectors


ESP, EAX, ECX, EDX, EDI = (['register', n, 4] for n in (16, 0, 4, 8, 28))
RAM = ['space', 'ram', 0]


def c(n):
    return ['const', n, 4]


def temp(n):
    return ['unique', n, 4]


def push(val):
    return [['INT_SUB', ESP, [ESP, c(4)]], ['STORE', None, [RAM, ESP, val]]]


def import_call(pc, slot):
    dest = temp(388864)
    return [['COPY', dest, [['ram', slot, 4]]], *push(c(pc+6)), ['CALLIND', None, [dest]]]


def member_lea(size, delta):
    tmp = temp(30208 if size == 4 else 32512)
    return [['INT_ADD', tmp, [c(delta), ESP]], ['COPY', ECX, [tmp]]]


def immediate_cleanup(ops, count):
    parity = ['unique', 301312, 1]
    masked = ['unique', 301568, 1]
    return ops == [
        ['INT_CARRY', ['register', 512, 1], [ESP, c(count)]],
        ['INT_SCARRY', ['register', 523, 1], [ESP, c(count)]],
        ['INT_ADD', ESP, [ESP, c(count)]],
        ['INT_SLESS', ['register', 519, 1], [ESP, c(0)]],
        ['INT_EQUAL', ['register', 518, 1], [ESP, c(0)]],
        ['INT_AND', temp(301056), [ESP, c(255)]],
        ['POPCOUNT', parity, [temp(301056)]],
        ['INT_AND', masked, [parity, ['const', 1, 1]]],
        ['INT_EQUAL', ['register', 514, 1], [masked, ['const', 0, 1]]],
    ]


def local_window(pc, lea, delta, literal, rows, selectors, image, layout, targets):
    owner = layout.owner(pc)
    i = pc - BASE
    require(0x8a4000 <= literal < 0xa0cd02, hex(literal))
    text = image[literal-BASE:image.index(b'\0', literal-BASE, 0x60cd02)]
    sink = pc+12
    stack = [
        (lea, pc-lea, 'LEA', member_lea(pc-lea, delta), b''),
        (pc, 6, 'CALL', import_call(pc, SLOT), b'\x08'),
        (pc+6, 1, 'PUSH', [['COPY', temp(267520), [EAX]], *push(temp(267520))], b'\x08'),
        (pc+7, 5, 'PUSH', [['COPY', temp(544512), [c(literal)]], *push(temp(544512))], b'\x08'),
        (sink, 5, 'CALL', [*push(c(sink+5)), ['CALL', None, [['ram', SINK, 4]]]], b'\x08'),
    ]
    cleanup = sink+5
    if pc == 0x404382:
        require(image[i+17:i+25] == bytes.fromhex('8b4f0c 8b11 8b5210'), 'delayed cleanup bytes')
        for addr, size, out, base, offset in ((0x404393, 3, ECX, EDI, 12),
                                               (0x404396, 2, EDX, ECX, 0),
                                               (0x404398, 3, EDX, EDX, 16)):
            addition = [['INT_ADD', temp(26112), [base, c(offset)]]] if offset else []
            ops = addition + [['LOAD', temp(94720), [RAM, temp(26112) if offset else base]],
                              ['COPY', out, [temp(94720)]]]
            stack.append((addr, size, 'MOV', ops, b'\x04'))
        cleanup += 8
    count = None
    if image.startswith(b'\x83\xc4', cleanup-BASE):
        count = image[cleanup-BASE+2]
        require(immediate_cleanup(rows[cleanup][3], count), f'cleanup {pc:x}')
        stack.append((cleanup, 3, 'ADD', rows[cleanup][3], b''))
    for addr, size, mnemonic, ops, widths in stack:
        require(rows[addr] == [addr, size, mnemonic, ops] and selectors[addr] == widths,
                f'typed row {addr:x}: {selectors[addr].hex()}')
    end = stack[-1][0]+stack[-1][1]
    if pc == 0x404382:
        tmp = temp(388864)
        require(rows[0x40434f][3] == import_call(0x40434f, 0x8a43d4) and
                immediate_cleanup(rows[0x404355][3], 12) and rows[0x404360][2] == 'PUSH' and
                rows[0x404361][3] == [['INT_ADD', temp(32512), [c(delta+4), ESP]], ['COPY', EDX, [temp(32512)]]] and
                rows[0x404368][3] == [['COPY', temp(267520), [EDX]], *push(temp(267520))] and
                rows[0x404371][3] == [['COPY', tmp, [EAX]], *push(c(0x404373)), ['CALLIND', None, [tmp]]] and
                rows[0x40439e][3] == [['INT_ADD', temp(32512), [c(delta), ESP]], ['COPY', EAX, [temp(32512)]]] and
                rows[0x4045ef][3] == member_lea(7, delta) and rows[0x4045fe][3] == import_call(0x4045fe, 0x8a4338),
                'unresolved indirect cleanup and receiver escape')
    if pc == 0x404100:
        require(rows[0x4040fb][3] == [['COPY', temp(267520), [EDX]], *push(temp(267520))] and
                rows[0x404114][3] == member_lea(4, delta-4) and count == 12 and text.count(b'%s') == 2,
                'three-argument receipt')
    require(owner and owner not in layout.thunks and all(layout.owner(a) == owner for a in range(lea, end)),
            f'frame owner {pc:x}')
    ingress = {hex(a): list(map(hex, targets[a])) for a in range(lea+1, end) if a in targets}
    if count == 8:
        require(text.count(b'%') == text.count(b'%s') == 1, f'format {pc:x}')
    return {'pc': hex(pc), 'owner': hex(owner), 'lea': hex(lea), 'delta': hex(delta),
            'resume': hex(pc+6), 'sink': hex(sink), 'literal': hex(literal), 'format_length': len(text),
            'cleanup': hex(cleanup) if count is not None else None, 'add_bytes': count,
            'ingress_after_lea': ingress, 'bytes': image[lea-BASE:end-BASE].hex(),
            'widths': b''.join(selectors[a] for a, *_ in stack).hex()}


# Disqualifying witness or open obligation for every other ADD 8 shape. These
# are not assertions that the named callees actually modify a particular byte.
REASONS = {
    0x404382: '404371 FFD0: receiver passed out, unknown cleanup before getter',
    0x404ee0: '404ed7 passes slot to 403ca0; no isolated named initializer-to-consumer slice',
    0x470fed: '470ff9 sink also enters from 471102 and 47132b',
    0x47d7d7: '47d797 prior view forwarded at 47d7a2; 47d7ce indirect path; .rdata 998838 names sink PC',
    0x4c5859: '4c5815 forms address for separate call after 4c57d6',
    0x4c5a66: '4c59e1 forms address for separate call after 4c599a',
    0x521c75: '521bc5 forms address for separate call after 521b14 output setup',
    0x523390: '5232e8 indirect output and 5232f9 address handoff',
    0x525d7c: '525ce7 indirect output path',
    0x588c47: '588bc4 assignment path crosses 588c03 indirect; 588c22 alternate assignment',
    0x5aff14: '5aff25 cleanup also enters from 5aff0b',
    0x5be186: 'assignment 5be156 and 5be1a5 later address consumer before destruction',
    0x5c0d02: '5c0687 address handoff and 5c06a9 prior getter; no isolated origin',
    0x62af2c: 'composite member: 62adff -> 6320b0, address used by 62ae29',
    0x62afa0: 'composite member: 62adff -> 6320b0, 62afc0 -> 632120',
    0x62b751: '62b668 indirect output; prior 62b71c getter',
    0x6308c0: '630896 indirect output and 6308b3 address handoff',
    0x7c15b8: 'entry ESP+4 by-value argument, not local; 7c15ee RET 1c',
    0x7d19e2: '7d17a0 indirect output and 7d17b2 address handoff',
    **dict.fromkeys((0x4714af, 0x4714ef, 0x471533, 0x471570), '470b85 result reused across calls; 470ddb/470de3 address handoff'),
    **dict.fromkeys((0x5a7f21, 0x5a7fc0), 'same-slot earlier getter result passed to thunk at 5a7f14 or 5a7fb3'),
    **dict.fromkeys((0x62e347, 0x62e407), '62e29c indirect output'),
    **dict.fromkeys((0x6b019b, 0x6b01c3), '6b0176 earlier getter result passed at 6b017d'),
}


CORRIDORS = (
    (0x581f52, 0x581f76), (0x581f85, 0x581faf), (0x586195, 0x5861b7),
    (0x586308, 0x586338), (0x5863d1, 0x586446), (0x586462, 0x586489),
)


def contacts(image, targets):
    protected = {a for first, stop in CORRIDORS for a in range(first, stop)}
    explicit = {(src, dst) for dst in protected for src in targets.get(dst, ())}
    require(explicit == {(0x581f74, 0x581f85), (0x581f83, 0x581f9d), (0x5861b1, 0x586308),
                         (0x586306, 0x586323), (0x586444, 0x586462), (0x58645d, 0x58632a),
                         (0x586484, 0x58632a)}, 'unexpected direct control entry')
    # Check even unaligned raw dwords in .text/.rdata and file-backed .data.
    # The two byte coincidences end in ASCII X and NUL, not aligned slots.
    raw = set()
    for hit in re.compile(rb'\x58\x00').finditer(image, 0x1002, 0x654000):
        pos = hit.start()-2
        ptr = struct.unpack_from('<I', image, pos)[0]
        if ptr in protected:
            raw.add((pos+BASE, ptr))
    require(raw == {(0x8b8cf3, 0x58646e), (0x8beb65, 0x586465)} and
            image.startswith(b'windX\0', 0x8b8cf1-BASE) and image.startswith(b'scrollSpeedX\0', 0x8beb5c-BASE),
            'new absolute address coincidence')
    require(struct.unpack_from('<I', image, 0x998838-BASE)[0] == 0x47d7e3, 'alternate sink reference')
    return {'direct': sorted((hex(a), hex(b)) for a, b in explicit),
            'unaligned_text_suffixes': sorted((hex(a), hex(b)) for a, b in raw)}


def approve(raw, expected):
    require(digest(raw) == expected and raw == HEADER, 'no issuer approved')
    return raw


def extent(delta, state):
    return 20 <= delta and delta % 4 == 0 and delta+28 <= state-12


# Producer path and normal destruction are static edges, not executed calls.
# PS: caller start, call, prefix length, JZ, destination LEA, dtor, EH state.
ORIGINS = {
    0x581f89: (0x581f52, 0x581f61, 29, 0x581f74, 0x581f9d, 0x581fa9, 0x94),
    0x58630f: (0x586195, 0x5861a1, 35, 0x5861b1, 0x586323, 0x586332, 0x108),
    0x586469: (0x5863ed, 0x586403, 34, 0x586444, 0x58647d, 0x586332, 0x108),
}


def origin(pc, local, rows, selectors, image, layout, targets):
    start, init, length, branch, release, dtor, state = ORIGINS[pc]
    delta, lea, owner = (int(local[x], 16) for x in ('delta', 'lea', 'owner'))
    require(not local['ingress_after_lea'] and targets[lea] == [branch] and
            not any(a in targets for a in range(start+1, branch+rows[branch][1])), f'bypass at {pc:x}')
    require(rows[branch][2:] == ['JZ', [['CBRANCH', None, [['ram', lea, 4], ['register', 518, 1]]]]], 'branch')
    require(release == pc+20 and rows[release][3] == member_lea(rows[release][1], delta), 'release base')
    require(extent(delta, state), 'SEH/local extent')
    require(rows[dtor][3] == import_call(dtor, 0x8a4338) and selectors[dtor] == b'\x08', 'dtor graph')
    require(rows[dtor-8][3][0] == ['INT_ADD', temp(32512), [c(state), ESP]] and
            rows[dtor-8][3][-1] == ['STORE', None, [RAM, temp(32512), ['unique', 41216, 1]]],
            'state store above object')
    if pc == 0x581f89:
        require(rows[start][3] == [['INT_ADD', temp(30208), [c(0x6c), ESP]], ['COPY', EAX, [temp(30208)]]] and
                rows[start+4][3] == [['COPY', temp(267520), [EAX]], *push(temp(267520))] and delta+28 == 0x6c,
                'adjacent right operand')
    if init == 0x5861a1:
        require(rows[init-7][3] == member_lea(7, delta+4), 'PBD base')
        slot, push_addr = 0x8a4334, start
    else:
        slot, push_addr = 0x8a4470, start+(9 if pc == 0x581f89 else 8)
        require(immediate_cleanup(rows[init+6][3], 12), 'free operator cleanup')
        addr = start+(5 if pc == 0x581f89 else 1)
        out = ECX if pc == 0x581f89 else EDX
        ops = member_lea(rows[addr][1], delta+4)
        ops[1][1] = out
        require(rows[addr][3] == ops and rows[push_addr+5][3][0] == ['COPY', temp(267520), [out]], 'hidden result')
    require(rows[init][3] == import_call(init, slot) and selectors[init] == b'\x08', 'origin graph')
    literal = struct.unpack_from('<I', image, push_addr+1-BASE)[0]
    require(rows[push_addr][3] == [['COPY', temp(544512), [c(literal)]], *push(temp(544512))] and
            0x8a4000 <= literal and image.index(b'\0', literal-BASE, 0x60cd02) == literal-BASE+length, 'prefix')
    if pc == 0x586469:
        ebp = ['register', 20, 4]
        require(rows[0x5863d9][3] == member_lea(4, 0x38+12) and
                rows[0x5863dd][3] == [['COPY', temp(267520), [ECX]], *push(temp(267520))] and
                rows[0x5863e8][3] == [*push(c(start)), ['CALL', None, [['ram', 0x40f140, 4]]]] and
                rows[0x40f182][3] == [['INT_ADD', temp(30208), [c(32), ESP]],
                                      ['LOAD', temp(94720), [RAM, temp(30208)]], ['COPY', ebp, [temp(94720)]]] and
                rows[0x40f1dc][3] == [['COPY', EAX, [ebp]]] and
                rows[0x40f1ef][3][2] == ['INT_ADD', ESP, [ESP, c(16)]] and
                rows[start][3] == [['COPY', temp(267520), [EAX]], *push(temp(267520))], 'right operand return')
        require(rows[0x586484][3] == [['BRANCH', None, [['ram', 0x58632a, 4]]]], 'shared release branch')
        for at, other in ((0x58640c, 0x38), (0x58641e, 0x54), (0x586430, 0x1c)):
            require(rows[at][3] == member_lea(4, other) and other+28 <= delta and
                    rows[at+12][3] == import_call(at+12, 0x8a4338), 'temporary destruction')
    require(all(layout.owner(x) == owner for x in (start, init, branch, release, dtor)), 'owner')
    local.update(issuer=hex(init), issuer_slot=hex(slot), prefix=hex(literal), minimum_normal_length=length,
                 to_lea=hex(branch), release_lea=hex(release), dtor=hex(dtor), state_offset=hex(state),
                 decision='structural only: issuer denied, normal prefix exceeds inline bound')
    return (f'{pc:#x}\t{owner:#x}\t{pc+6:#x}\t{SLOT:#x}\tnarrow_view\t{lea:#x}\t{delta:#x}\t'
            f'{pc+12:#x}\t{pc+17:#x}\n').encode('ascii')


def main(args):
    root = args.root.resolve()
    sys.path[:0] = [str(HERE / 'tools/lift/whole'), str(root / 'tools/lift/whole')]
    import narrow_calls as producer
    export = root / 'runs/sho-script-owners-913311e/export'
    baseline = args.baseline or root / 'runs/sho-mutex-issuance-913311e/generated'
    sites = baseline / 'sites.tsv'
    require((args.baseline_sha, args.baseline_catalog_sha) in ((W31, CATALOG), (W32, MATRIX_CATALOG)),
            'unpublished predecessor')
    pinned(root / 'runs/sho-mutex-issuance-913311e/INDEX.json',
           '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10')
    catalog = json.loads(pinned(baseline / 'generated.json', args.baseline_catalog_sha))
    files = catalog['files']
    require(files['sites.tsv'] == args.baseline_sha, 'catalog conflict')
    for name, pin in files.items():
        pinned(baseline / name, pin)
    if args.baseline_sha == W32:
        matrix = root / 'runs/sho-matrix-data-913311e'
        pinned(matrix / 'INDEX.json', '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd')
        approval = pinned(matrix / 'approved.tsv', MATRIX_LEDGER)
        pinned(matrix / 'deltas.tsv', MATRIX_DELTAS)
        projection = {r['pc'].encode(): r['target'].encode() for r in
                      csv.DictReader(approval.decode('ascii').splitlines(), delimiter='\t')}
        original = root / 'runs/sho-mutex-issuance-913311e/generated/sites.tsv'
        pinned(original, W31)
        with original.open('rb') as f, sites.open('rb') as g:
            for old, new in zip(f, g, strict=True):
                if old == new:
                    continue
                target = projection.pop(old.split(b'\t', 1)[0])
                require(old.endswith(b'\tCALL\tstop\t'+target+b'\tcall-thunk\n') and
                        new == old.split(b'\tstop\t')[0]+b'\tservice\t'+target+b'\t\n', 'non-matrix change')
        require(not projection, 'incomplete matrix projection')
    if args.post:
        require(json.loads((args.post / 'generated.json').read_bytes())['files'] == files, 'post catalog delta')
        if args.post.resolve() != baseline.resolve():
            for name, pin in files.items():
                pinned(args.post / name, pin)
    approved = approve(args.approved.read_bytes(), args.approved_sha)
    image = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', producer.IMAGE)
    mapping = imports(image)
    layout = Layout(pinned(export / 'functions.tsv', producer.FUNCTIONS))
    widths = pinned(export / 'indexed/sho.text.jsonl.gz.widths', producer.WIDTHS)
    denied = {int(r['primary_va'], 16) for r in csv.DictReader(
        pinned(root / 'tools/offline/checkpoints.tsv', POLICY).decode().splitlines(), delimiter='\t')
        if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
    selected, starts, targets = candidates(sites, image)
    ingress = contacts(image, targets)
    ranges = [(lea, pc+28) for pc, (lea, delta, lit) in selected.items()]
    ranges.extend([(0x4040f7, 0x404125), (0x40433d, 0x4043ad), (0x4045ef, 0x404604),
                   (0x581df0, 0x58204b), (0x5860a0, 0x5864d9), (0x40f140, 0x40f1f2)])
    rows, selectors = typed_listing(export, widths, set(starts) | {SINK}, ranges)
    for pc, owner in starts.items():
        require(layout.owner(pc) == owner and rows[pc] == [pc, 6, 'CALL', import_call(pc, SLOT)] and
                selectors[pc] == b'\x08', f'getter join {pc:x}')
    ip = ['register', 644, 4]
    require(rows[SINK] == [SINK, 1, 'RET', [['LOAD', ip, [RAM, ESP]], ['INT_ADD', ESP, [ESP, c(4)]],
                                           ['RETURN', None, [ip]]]] and selectors[SINK] == b'\x08', 'sink')
    locals_ = []
    raw = HEADER
    for pc, triple in selected.items():
        local = local_window(pc, *triple, rows, selectors, image, layout, targets)
        require(starts[pc] == int(local['owner'], 16), 'owner mismatch')
        if local['add_bytes'] != 8:
            local['decision'] = '4040fb third argument and ADD 12' if pc == 0x404100 else 'not exact ADD 8 cleanup'
        elif pc in REASONS:
            local['decision'] = REASONS[pc]
        else:
            raw += origin(pc, local, rows, selectors, image, layout, targets)
        locals_.append(local)
    require({int(r['pc'], 16) for r in locals_ if r['add_bytes'] == 8} == REASONS.keys() | ORIGINS.keys(), 'census mismatch')
    require(raw == (HERE / 'proposed.tsv').read_bytes(), 'noncanonical proposal')
    proposal = producer.collect(export, image, layout, mapping, denied, raw, digest(raw))
    require(producer.collect(export, image, layout, mapping, denied, approved, args.approved_sha) == {}, 'empty ledger')
    for pc, owner in starts.items():
        actual = producer.match(proposal, rows[pc], owner, image, layout, selectors[pc])
        require(actual == ('narrow_view' if pc in ORIGINS else None), 'producer mismatch')
    return {'baseline_sha': args.baseline_sha, 'catalog_sha': args.baseline_catalog_sha,
            'corridor_contacts': ingress, 'checked_files': len(files), 'post_checked': args.post is not None,
            'image_sha': digest(image), 'graph_sha': GRAPH, 'functions_sha': producer.FUNCTIONS,
            'selector_sha': digest(widths), 'approval_sha': digest(HEADER), 'proposed_sha': digest(raw),
            'import': mapping[SLOT], 'typed_getters': len(starts), 'ownerless': sum(not o for o in starts.values()),
            'candidate_count': len(locals_), 'cleanup_counts': dict(Counter(str(r['add_bytes']) for r in locals_)),
            'structural_only': list(map(hex, proposal)), 'approved': [], 'candidates': locals_}


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--baseline', type=Path)
    p.add_argument('--baseline-sha', default=W31)
    p.add_argument('--baseline-catalog-sha', default=CATALOG)
    p.add_argument('--approved', type=Path, default=HERE / 'empty.tsv')
    p.add_argument('--approved-sha', default='0530918b48002c11317d2624b2eec3a9da27300a258aa2fa81e2c37467ea9b97')
    p.add_argument('--post', type=Path)
    print(json.dumps(main(p.parse_args()), indent=2, sort_keys=True))
