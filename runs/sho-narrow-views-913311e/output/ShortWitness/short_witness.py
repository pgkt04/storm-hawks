"""Read-only W33 narrow getter observations. Never authorizes or invokes a service."""
import argparse
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct


PE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W22 = 'runs/sho-script-owners-913311e/export/'
W31 = 'runs/sho-mutex-issuance-913311e/generated/'
W32 = 'runs/sho-matrix-data-913311e/'
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'
PINS = {
    PE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W22+'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    W22+'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W31+'sites.tsv': 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1',
    W31+'generated.json': '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6',
}
BASE = 0x400000
SLOT = 0x8a4354
GETTER = bytes.fromhex('ff1554438a00')
TYPE = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
NAMES = {
    SLOT: 'MSVCP80.dll!?c_str@'+TYPE+'QBEPBDXZ',
    0x8a4334: 'MSVCP80.dll!??0'+TYPE+'QAE@PBD@Z',
    0x8a4338: 'MSVCP80.dll!??1'+TYPE+'QAE@XZ',
    0x8a433c: 'MSVCP80.dll!??0'+TYPE+'QAE@ABV01@@Z',
    0x8a43b0: 'MSVCP80.dll!??0'+TYPE+'QAE@XZ',
    0x8a42d4: 'MSVCP80.dll!?find@'+TYPE+'QBEIPBDII@Z',
    0x8a42dc: 'MSVCP80.dll!?rfind@'+TYPE+'QBEIPBDII@Z',
    0x8a46b0: 'MSVCR80.dll!strchr',
}

# In each row every token is one instruction. These are static evidence windows,
# not additional owners, reachable paths, or substitutes for the imported code.
WINDOWS = (
    # One balanced caller, with both kinds of immediate EAX observer.
    (0x401880, 0x401880, '''56 8b742408 6a3a 8bce ff1554438a00 50 ff15b0468a00
        83c408 85c0 753b 8bce ff1554438a00 80385c 742e 8bce ff1554438a00 80382f 7421
        8bce ff1554438a00 80382f 7414 8bce ff1554438a00 80385c 7407 b801000000 5e c3 33c0 5e c3'''),
    (0x404ff0, 0x405083, '8bce ff1554438a00 80385c 0f84cb020000 8bce ff1554438a00 80382f 0f84ba020000'),
    (0x652bd0, 0x652beb, 'a11822a100 c20400 8d4808 ff1554438a00 c20400'),
    # Two neighboring typed objects, with different destructor receivers.
    (0x402d20, 0x402e17, '''8d4c242c ff1554438a00 50 8d4c244c ff1534438a00
        8d442448 50 8bcf c644247402 ff153c438a00 8d4c2448 895c2414 885c2470
        ff1538438a00 8d4c242c c644247000 ff1538438a00'''),
    # Constructor iterator stride, including argument-order and frame evidence.
    (0x44c810, 0x44c87c, '8b0d38438a00 8b15b0438a00 51 52 55 8d7804 6a1c 57 8928 e898892400'),
    (0x695230, 0x695230, '''6a10 68e0f09e00 e840030000 33c0 8945e0 8945fc 8945e4 8b45e4
        3b4510 7d13 8b7508 8bce ff5514 03750c 897508 ff45e4 ebe5'''),
    (0x69557c, 0x69557c, '68d5556900 64ff3500000000 8b442410 896c2410 8d6c2410'),
    # Object-relative selection to EAX; independent type and end-index evidence.
    (0x813160, 0x813235, '''8b5618 83fa10 720c 8b4604 8d4e04 894c2420 eb09 8d4604 89442420 8bc8
        80382f 0f857f010000 6a01 6a01 8d4c241c 51 8bce c64424202f ff15d4428a00
        8b154c438a00 3b02 8d6801 0f95c1 84c9 7503 8b6e14 84c9 896c241c 7503 8b4614'''),
    (0x813700, 0x813731, '''8b742468 837e1403 8bf9 0f8694000000 a14c438a00 8b00 6a04 50
        68001d9900 8bce ff15dc428a00 8b4e14 83c1fc 3bc1 7573'''),
    (0x813700, 0x8137d5, '837e1810 7205 8b7604 eb03 83c604 8b0d400ca700 56'),
    # Exposed receiver before getter; delayed cleanup; later EAX overwrite.
    (0x404190, 0x404360, '''55 8d942490000000 52 c68424d800000005 ffd0 85c0 0f8474020000
        8d8c248c000000 ff1554438a00 50 68286c8a00 e8edc81100 8b4f0c 8b11 8b5210
        83c408 8d84248c000000 50 8d442418 50 ffd2'''),
    (0x520c80, 0x520c80, 'c3'),
)


def need(ok, where):
    if not ok:
        raise ValueError(where)


def pe_evidence(b):
    # Only the pinned PE. Verify that the two sections used here have RVA == file offset.
    pe, = struct.unpack_from('<I', b, 60)
    opt = pe+24
    need(b[pe:pe+6] == b'PE\0\0L\x01' and b[opt:opt+2] == b'\x0b\x01', 'i386 PE32')
    need(struct.unpack_from('<I', b, opt+28)[0] == BASE, 'image base')
    table = opt + struct.unpack_from('<H', b, pe+20)[0]
    sections = []
    for i, expected in enumerate((b'.text', b'.rdata')):
        name, size, rva, raw_size, raw = struct.unpack_from('<8s4I', b, table+i*40)
        need(name.rstrip(b'\0') == expected and rva == raw and size <= raw_size, 'section mapping')
        sections.append((rva, rva+size))
    lo, hi = sections[1]

    def string(p):
        need(lo <= p < hi, 'import string')
        return b[p:b.index(0, p, hi)].decode('ascii')

    desc, extent = struct.unpack_from('<II', b, opt+104)
    need(lo <= desc < desc+extent <= hi, 'import directory')
    found = {}
    for d in range(desc, desc+extent, 20):
        ilt, _, _, dll, iat = struct.unpack_from('<5I', b, d)
        if not dll:
            break
        if string(dll) not in ('MSVCP80.dll', 'MSVCR80.dll'):
            continue
        for delta in range(0, hi-ilt, 4):
            hint, = struct.unpack_from('<I', b, ilt+delta)
            if not hint:
                break
            key = BASE+iat+delta
            if key in NAMES:
                need(key not in found and lo <= iat+delta <= hi-4, 'IAT overlap')
                need(struct.unpack_from('<I', b, iat+delta)[0] == hint, 'ILT/IAT mismatch')
                found[key] = string(dll)+'!'+string(hint+2)
    need(found == NAMES, 'exact decorated import set')
    start, end = sections[0]
    return {BASE+m.start() for m in re.compile(GETTER).finditer(b, start, end)}


def anchors():
    out = {}
    for owner, start, sequence in WINDOWS:
        pc = start
        for token in sequence.split():
            x = bytes.fromhex(token)
            need(pc not in out, 'duplicate anchor')
            out[pc] = owner, x
            pc += len(x)
    return out


def owner_ranges(path, wanted):
    selected = {}
    with path.open(encoding='ascii') as rows:
        next(rows)
        for line in rows:
            entry, *_, parts = line.rstrip().split('\t')
            owner = int(entry, 16)
            if owner in wanted:
                selected[owner] = [tuple(int(x, 16) for x in pair.split('-')) for pair in parts.split(';')]
    need(selected[0x520c80] == [(0x520c80, 0x520c80)], 'one-byte sink')
    return selected


def indexed(path, wanted):
    out = {}
    with gzip.open(path, 'rb') as lines:
        for line in lines:
            pc = int(line[1:line.index(b',')])
            if pc in wanted:
                need(pc not in out, 'multiple decodes')
                out[pc] = json.loads(line)[1:]
    return out


def reg(n, size=4):
    return ['register', n, size]


def val(n, size=4):
    return ['const', n, size]


RAM = ['space', 'ram', 0]
EAX, ECX, EDX, ESP, ESI, CF = reg(0), reg(4), reg(8), reg(16), reg(24), reg(512, 1)


def byte_observer(ops, literal):
    temp, copy = ops[0][1], ops[1][1]
    return (temp[:1] == ['unique'] and temp[2] == 1 and copy[:1] == ['unique'] and copy[2] == 1
            and ops[:3] == [['LOAD', temp, [RAM, EAX]], ['COPY', copy, [temp]],
                            ['INT_LESS', CF, [copy, val(literal, 1)]]])


def unsigned_split(cmp_ops, jump_ops, inline):
    temp = cmp_ops[0][1]
    return (temp[0] == 'unique' and temp[2] == 4 and
            cmp_ops[:2] == [['COPY', temp, [EDX]], ['INT_LESS', CF, [temp, val(16)]]] and
            jump_ops == [['CBRANCH', None, [['ram', inline, 4], CF]]])


def field(ops, offset, dest, load):
    addr = ops[0][1]
    expected = [['INT_ADD', addr, [ESI, val(offset)]]]
    src = addr
    if load:
        src = ops[1][1]
        expected.append(['LOAD', src, [RAM, addr]])
    return (all(x[0] == 'unique' and x[2] == 4 for x in (src, addr)) and
            ops == expected + [['COPY', dest, [src]]])


def getter_ops(ops, resume):
    ptr = ops[0][1]
    return (ptr[0] == 'unique' and ptr[2] == 4 and ops == [
        ['COPY', ptr, [['ram', SLOT, 4]]], ['INT_SUB', ESP, [ESP, val(4)]],
        ['STORE', None, [RAM, ESP, val(resume)]], ['CALLIND', None, [ptr]]])


def selector(code):
    def ops(pc):
        return code[pc][2]
    need(field(ops(0x813235), 24, EDX, True), 'selector read')
    need(unsigned_split(ops(0x813238), ops(0x81323b), 0x813249), 'selector fork')
    need(field(ops(0x81323d), 4, EAX, True), 'large arm pointer')
    need(field(ops(0x813249), 4, EAX, False), 'small arm address')
    need(ops(0x813247) == [['BRANCH', None, [['ram', 0x813252, 4]]]], 'join')
    need(byte_observer(ops(0x813252), 47), 'joined EAX consumer')
    need(ops(0x813264) == [['COPY', ECX, [ESI]]], 'find this')
    for pc in (0x40188f, 0x402e21, 0x404388):
        need(ops(pc)[0][0] == 'COPY' and ops(pc)[0][2] == [EAX] and
             ops(pc)[2] == ['STORE', None, [RAM, ESP, ops(pc)[0][1]]], 'PUSH EAX')
    lea = ops(0x40437b)
    need(lea == [['INT_ADD', lea[0][1], [val(140), ESP]], ['COPY', ECX, [lea[0][1]]]], 'stack this')


def rows(path, b, raw, windows, code, ranges):
    calls, pushed, lea, compared, ownerless = set(), set(), set(), {}, set()
    seen = set()
    prior = None
    with path.open('rb') as stream:
        next(stream)
        for row in stream:
            pc = int(row[:row.index(b'\t')], 16)
            if pc not in raw and pc not in windows and pc-6 not in raw:
                prior = row
                continue
            _, n, count, entry, mnemonic, kind, target, reason = row.rstrip(b'\r\n').split(b'\t')
            size, owner = int(n), int(entry or b'0', 16)
            data = b[pc-BASE:pc-BASE+size]
            if pc in windows or pc in raw:
                need(pc in code and code[pc][:2] == [size, mnemonic.decode()] and
                     len(code[pc][2]) == int(count), f'index mismatch {pc:x}')
            if pc in windows:
                need((owner, data) == windows[pc] and pc not in seen and
                     any(a <= pc <= pc+size-1 <= z for a, z in ranges[owner]), f'anchor {pc:x}')
                seen.add(pc)
                if data[:2] in (b'\xff\x15', b'\x8b\x0d', b'\x8b\x15'):
                    slot = int.from_bytes(data[2:], 'little')
                    if slot in NAMES:
                        prefix = b'import:' if data[0] == 255 else b'import-value:'
                        need(kind == b'stop' and reason == prefix+NAMES[slot].encode(), f'import {pc:x}')
                if data[0] == 0xe8:
                    dest = pc+5+int.from_bytes(data[1:], 'little', signed=True)
                    need(kind == b'call' and int(target, 16) == dest, f'E8 {pc:x}')
                if data in (b'\xff\xd0', b'\xff\xd2', b'\xff\x55\x14'):
                    need(kind == b'stop' and reason == b'not-near-direct-call', f'indirect {pc:x}')
            if pc in raw:
                need(data == GETTER and mnemonic == b'CALL' and kind == b'stop' and not target and
                     reason == b'import:'+NAMES[SLOT].encode() and getter_ops(code[pc][2], pc+6), f'getter {pc:x}')
                calls.add(pc)
                if not owner:
                    ownerless.add(pc)
                p, w, _, o, m, *_ = prior.split(b'\t')
                start = int(p, 16)
                op = b[start-BASE:pc-BASE]
                if (entry and o == entry and start+int(w) == pc and m == b'LEA' and
                        (op[:3], len(op)) in ((b'\x8dL$', 4), (b'\x8d\x8c$', 7))):
                    lea.add(pc)
            if pc-6 in calls:
                need(prior.split(b'\t')[3] == entry, 'resume owner')
                if data == b'\x50':
                    pushed.add(pc-6)
                if data.startswith(b'\x80\x38'):
                    need(owner and kind == b'native' and size == 3 and byte_observer(code[pc][2], data[2]),
                         'direct EAX dereference')
                    need(code[pc-8][2] == [['COPY', ECX, [ESI]]], 'ECX source')
                    compared[hex(pc-6)] = hex(data[2])
            prior = row
    need(seen == windows.keys(), 'missing anchor')
    need(raw & code.keys() == calls, 'W22 starts and W31 sites disagree')
    need((len(raw), len(calls), len(ownerless), len(lea), len(pushed), len(compared)) ==
         (809, 801, 7, 144, 655, 6), 'population drift')
    return {'raw_text_matches': len(raw), 'indexed_import_stops': len(calls),
            'not_indexed': list(map(hex, sorted(raw-calls))), 'unowned': list(map(hex, sorted(ownerless))),
            'adjacent_owned_stack_lea': len(lea), 'next_push_eax': len(pushed),
            'owned_next_push_eax': len(pushed-ownerless), 'direct_byte_cmp_by_getter': compared,
            'anchor_instructions': len(seen), 'permits': []}


def empty_approval(data, expected):
    return data == HEADER and hashlib.sha256(data).hexdigest() == expected


def catalog(folder, sites_sha, catalog_sha=None):
    data = (folder/'generated.json').read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    need(catalog_sha is None or digest == catalog_sha, 'catalog pin')
    obj = json.loads(data)
    need(obj['files']['sites.tsv'] == sites_sha, 'catalog/sites mismatch')
    for key, name in [('client', PE), ('functions', W22+'functions.tsv'),
                      ('listing', W22+'indexed/sho.text.jsonl.gz')]:
        need(obj['inputs'][key] == PINS[name], 'different input '+key)
    return digest


def projection(folder, sites_sha, pcs):
    # Only the layout slice is compared across baselines. Global matrix-only
    # deltas and dispatch/linkage are the responsibility of the scope verifier.
    h = hashlib.sha256()
    kept = []
    with (folder/'sites.tsv').open('rb') as f:
        for line in f:
            h.update(line)
            if line.partition(b'\t')[0] in pcs or b'?c_str@?$basic_string@D' in line:
                kept.append(line)
    need(h.hexdigest() == sites_sha, 'sites pin')
    return kept


def baseline(args, raw, windows):
    root = args.root
    need(empty_approval(args.approved.read_bytes(), args.approved_sha), 'requires sealed header-only approval')
    canonical = root/W31
    ref = PINS[W31+'sites.tsv']
    refcat = catalog(canonical, ref, PINS[W31+'generated.json'])
    if args.baseline.resolve() == canonical.resolve():
        need((args.baseline_sha, args.baseline_catalog_sha) == (ref, refcat), 'W31 pin mismatch')
    else:
        w32 = root/W32
        need(args.baseline.resolve() == (w32/'generated').resolve(), 'unknown baseline')
        need(args.baseline_catalog_sha == '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1' and
             args.baseline_sha == '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e', 'frozen W32 pins')
        for name, sha in [('INDEX.json', '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'),
                          ('approved.tsv', '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'),
                          ('deltas.tsv', '2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860')]:
            need(hashlib.sha256((w32/name).read_bytes()).hexdigest() == sha, 'frozen W32 '+name)
        catalog(args.baseline, args.baseline_sha, args.baseline_catalog_sha)
        pcs = {hex(x).encode() for x in raw | windows.keys() | {a+6 for a in raw}}
        need(projection(canonical, ref, pcs) == projection(args.baseline, args.baseline_sha, pcs),
             'layout slice drift')
    if args.post:
        catalog(args.post, args.baseline_sha)
        with (args.post/'sites.tsv').open('rb') as f:
            need(hashlib.file_digest(f, 'sha256').hexdigest() == args.baseline_sha, 'nonempty post delta')


def verify(args):
    root = args.root
    for name, digest in PINS.items():
        with (root/name).open('rb') as f:
            need(hashlib.file_digest(f, 'sha256').hexdigest() == digest, name)
    b = (root/PE).read_bytes()
    raw = pe_evidence(b)
    windows = anchors()
    baseline(args, raw, windows)
    ranges = owner_ranges(root/W22/'functions.tsv', {x[0] for x in windows.values()})
    code = indexed(root/W22/'indexed/sho.text.jsonl.gz', raw | windows.keys())
    selector(code)
    return rows(root/W31/'sites.tsv', b, raw, windows, code, ranges)


def controls():
    # Synthetic graph fragments only; no PE, caller execution, or guest state.
    u = ['unique', 700, 4]
    v = ['unique', 712, 4]
    t = ['unique', 719, 1]
    s = ['unique', 720, 1]
    pointer = [['INT_ADD', u, [ESI, val(4)]], ['LOAD', v, [RAM, u]], ['COPY', EAX, [v]]]
    address = [['INT_ADD', u, [ESI, val(4)]], ['COPY', EAX, [u]]]
    need(field(pointer, 4, EAX, True) and field(address, 4, EAX, False), 'field controls')
    need(not field(pointer, 4, EAX, False) and not field(address, 4, EAX, True), 'arm swap')
    need(not field(pointer, 0, EAX, True) and not field(pointer, 4, ECX, True), 'head or wrong result')
    cmp_ops = [['COPY', u, [EDX]], ['INT_LESS', CF, [u, val(16)]]]
    jump = [['CBRANCH', None, [['ram', 123, 4], CF]]]
    need(unsigned_split(cmp_ops, jump, 123) and not unsigned_split(cmp_ops, jump, 124), 'fork target')
    for op, limit in [('INT_SLESS', 16), ('INT_LESSEQUAL', 16), ('INT_LESS', 4), ('INT_LESS', 15)]:
        need(not unsigned_split([cmp_ops[0], [op, CF, [u, val(limit)]]], jump, 123), 'condition')
    use = [['LOAD', t, [RAM, EAX]], ['COPY', s, [t]], ['INT_LESS', CF, [s, val(92, 1)]]]
    need(byte_observer(use, 92) and not byte_observer(use, 47), 'comparison value')
    need(not byte_observer([['LOAD', t, [RAM, ECX]], *use[1:]], 92), 'ECX not EAX')
    need(not byte_observer([['LOAD', u, [RAM, EAX]], *use[1:]], 92), 'width mismatch')
    ind = [['COPY', u, [['ram', SLOT, 4]]], ['INT_SUB', ESP, [ESP, val(4)]],
           ['STORE', None, [RAM, ESP, val(789)]], ['CALLIND', None, [u]]]
    need(getter_ops(ind, 789) and not getter_ops(ind, 790), 'resume')
    need(not getter_ops([['COPY', u, [['ram', 0x8a4338, 4]]], *ind[1:]], 789), 'destructor confusion')
    need(not getter_ops([*ind[:-1], ['CALLIND', None, [v]]], 789), 'wrong indirect source')
    pin = hashlib.sha256(HEADER).hexdigest()
    need(empty_approval(HEADER, pin) and not empty_approval(HEADER, '0'*64), 'approval pin')
    for bad in (b'', HEADER+HEADER, HEADER+b'0x1\n', HEADER.replace(b'\n', b'\r\n')):
        need(not empty_approval(bad, hashlib.sha256(bad).hexdigest()), 'approval shape')
    return {'static_graph_controls': 'pass'}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--controls', action='store_true')
    parser.add_argument('--baseline', type=Path)
    parser.add_argument('--baseline-sha')
    parser.add_argument('--baseline-catalog-sha')
    parser.add_argument('--approved', type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--post', type=Path)
    args = parser.parse_args()
    if not args.controls and not all((args.baseline, args.baseline_sha, args.baseline_catalog_sha,
                                      args.approved, args.approved_sha)):
        parser.error('baseline, both baseline pins, approval file and approval pin required')
    try:
        print(json.dumps(controls() if args.controls else verify(args), indent=2, sort_keys=True))
    except (ValueError, OSError, KeyError) as e:
        parser.exit(1, f'ShortWitness refused: {e}\n')
