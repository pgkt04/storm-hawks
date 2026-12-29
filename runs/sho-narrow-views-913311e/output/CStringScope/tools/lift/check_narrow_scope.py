"""W33 negative-only static screen. Nothing here is a generator, issuer or runner."""
import argparse
import collections
import gzip
import hashlib
import io
import json
import re
import struct
from pathlib import Path

W31 = 'runs/sho-mutex-issuance-913311e'
W32 = 'runs/sho-matrix-data-913311e'
MATRIX_GRANTS = '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'
MATRIX_SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
MATRIX_CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
MATRIX_OFFSETS = '2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860'
MATRIX_INDEX = '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'
W22 = 'runs/sho-script-owners-913311e/export'
INDEX = '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'
SITES = 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'
CAT = '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'
CTORS = '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'
GETTER = b'MSVCP80.dll!?c_str@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ'
FF = bytes.fromhex('ff1554438a00')
MOVS = bytes.fromhex('8b4f0c8b118b5210')
ADD = bytes.fromhex('83c408')
SINK = 0x520c80
BASE = 0x400000
MATRIX = {0x696cfa: (0x8a49c0, b'Translation'), 0x696d18: (0x8a49ac, b'Scaling'),
          0x696d0c: (0x8a49b4, b'Transpose')}
Row = collections.namedtuple('Row', 'pc size ops owner mnemonic kind target reason')
Window = collections.namedtuple('Window', 'pc lea delta sink cleanup')


def require(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(path, digest):
    blob = path.read_bytes()
    require(hashlib.sha256(blob).hexdigest() == digest, f'pin: {path}')
    return blob


def role_files(folder, digest, sites):
    cat = json.loads(pinned(folder / 'generated.json', digest))
    pins = cat['inputs']
    require((pins['client'], pins['functions'], pins['listing'], pins['policy']) ==
            (IMAGE, OWNERS, LIST, POLICY), 'active image/owner map/listing/policy')
    require(cat['files']['sites.tsv'] == sites, 'catalog sites digest')
    return cat, {name: pinned(folder / name, cat['files'][name]) for name in
                 ('sites.tsv', 'functions.tsv', 'services.tsv', 'gaps.tsv', 'program.cpp', 'unlisted.bin')}


def matrix_delta(before, after, image, grants):
    """Two external pins are mandatory for W32. Only matrix E8 roles can differ."""
    for name in ('gaps.tsv', 'unlisted.bin', 'program.cpp'):
        require(before[name] == after[name], name)
    changed = {}
    projection = bytearray(b'pc\towner\tresume\ttarget\tslot\tservice\n')
    owner_counts = collections.Counter()
    for a, b in zip(io.BytesIO(before['sites.tsv']), io.BytesIO(after['sites.tsv']), strict=True):
        if a == b:
            continue
        pc, n, ops, owner, mnemonic, kind, target, reason = a.rstrip(b'\n').split(b'\t')
        require(owner and (n, ops, mnemonic, kind, reason) == (b'5', b'3', b'CALL', b'stop', b'call-thunk')
                and target and int(target, 16) in MATRIX, f'non-matrix role: {pc}')
        addr, stub = int(pc, 16), int(target, 16)
        i = addr - BASE
        slot, name = MATRIX[stub]
        require(image[i] == 0xe8 and addr + 5 + struct.unpack_from('<i', image, i+1)[0] == stub
                and image[stub-BASE:stub-BASE+6] == b'\xff\x25' + struct.pack('<I', slot), 'matrix byte role')
        expect = b'\t'.join((pc, n, ops, owner, mnemonic, b'service', target, b'\n'))
        require(b == expect, f'matrix row: {pc}')
        changed[addr] = name
        projection.extend(b'\t'.join((pc,owner,hex(addr+5).encode(),target,hex(slot).encode(),
                                       b'matrix_' + name.lower())) + b'\n')
        owner_counts[int(owner, 16)] += 1
    require(projection == grants, 'unapproved W32 projection')
    for a, b in zip(io.BytesIO(before['functions.tsv']), io.BytesIO(after['functions.tsv']), strict=True):
        if a.startswith(b'entry_va'):
            require(a == b, 'owner schema')
            continue
        fields, stops = a.rsplit(b'\t', 1)
        owner = int(fields.split(b'\t', 1)[0], 16)
        require(b == fields + b'\t%d\n' % (int(stops) - owner_counts.pop(owner, 0)), 'matrix owner roles')
    require(not owner_counts, 'unknown matrix owner')
    expected = {int(r.split(b'\t', 1)[0], 16): r for r in before['services.tsv'].splitlines()[1:]}
    for addr, name in changed.items():
        expected[addr] = (hex(addr).encode() + b'\tmatrix_' + name.lower() + b'\td3dx9_36.dll!D3DXMatrix' + name)
    require(after['services.tsv'] == b'va\tservice\timport\n' + b''.join(expected[p]+b'\n' for p in sorted(expected)),
            'matrix service identity or order')
    return [hex(p) for p in sorted(changed)]


def bank(args, image):
    w31 = args.root / W31
    index = json.loads(pinned(w31 / 'INDEX.json', INDEX))
    require(index['integrity']['generated/generated.json'] == CAT, 'W31 catalog binding')
    catalog, base = role_files(w31 / 'generated', CAT, SITES)
    changes = []
    if args.baseline.resolve() == (w31 / 'generated').resolve():
        require((args.baseline_sha, args.baseline_catalog_sha) == (SITES, CAT), 'W31 pair')
    else:
        require(args.baseline.resolve() == (args.root / W32 / 'generated').resolve(), 'unrecognized predecessor')
        require((args.baseline_sha, args.baseline_catalog_sha) == (MATRIX_SITES, MATRIX_CATALOG), 'W32 pair')
        index = json.loads(pinned(args.root / W32 / 'INDEX.json', MATRIX_INDEX))
        require(index['integrity']['generated/generated.json'] == MATRIX_CATALOG and
                index['integrity']['generated/sites.tsv'] == MATRIX_SITES, 'W32 catalog binding')
        pinned(args.root / W32 / 'checks/constructors.tsv', CTORS)
        pinned(args.root / W32 / 'deltas.tsv', MATRIX_OFFSETS)
        catalog, newer = role_files(args.baseline, MATRIX_CATALOG, MATRIX_SITES)
        compiler = catalog['inputs']['compiler']
        require(compiler[W32 + '/approved.tsv'] == MATRIX_GRANTS, 'matrix compiler input')
        changes = matrix_delta(base, newer, image, pinned(args.root / W32 / 'approved.tsv', MATRIX_GRANTS))
        base = newer
    if args.post:
        # No lifetime authority in this evidence set; not even an additive role is interchangeable.
        pinned(args.post / 'generated.json', args.baseline_catalog_sha)
        actual = {f.relative_to(args.post).as_posix() for f in args.post.rglob('*') if f.is_file()}
        require(actual == catalog['files'].keys() | {'generated.json'}, 'missing or extraneous generated file')
        for name, digest in catalog['files'].items():
            pinned(args.post / name, digest)
    return base, changes


def leading_lea(left):
    for head, n in ((b'\x8d\x8c\x24', 4), (b'\x8d\x4c\x24', 1), (b'\x8d\x0c\x24', 0)):
        if left[-3-n:][:3] == head:
            return 3+n, int.from_bytes(left[len(left)-n:], 'little', signed=True)
    return None


def shape(pc, left, right):
    """Scan bytes only. No success or role is implied until separately joined to the graph."""
    lea = leading_lea(left)
    if not lea or len(right) < 17 or right[:8] != FF + b'\x50\x68' or right[12:13] != b'\xe8':
        return None
    if pc + 17 + struct.unpack_from('<i', right, 13)[0] != SINK:
        return None
    delay = len(MOVS) if pc == 0x404382 and right[17:].startswith(MOVS) else 0
    add = pc + 17 + delay if right[17+delay:20+delay] == ADD else None
    return Window(pc, pc-lea[0], lea[1], pc+12, add)


def roles(w):
    pc = w.pc
    basic = [(w.lea, pc-w.lea, 2, 'LEA', 'native'), (pc, 6, 4, 'CALL', 'stop'),
             (pc+6, 1, 3, 'PUSH', 'native'), (pc+7, 5, 3, 'PUSH', 'native'),
             (w.sink, 5, 3, 'CALL', 'call')]
    if w.cleanup is not None:
        if w.cleanup != w.sink + 5:
            basic += [(pc+17, 3, 3, 'MOV', 'native'), (pc+20, 2, 2, 'MOV', 'native'),
                      (pc+22, 3, 3, 'MOV', 'native')]
        basic.append((w.cleanup, 3, 9, 'ADD', 'native'))
    return basic


def parse_row(line):
    p, n, ops, owner, m, k, t, why = line.rstrip(b'\n').split(b'\t')
    return Row(int(p, 16), int(n), int(ops), int(owner, 16) if owner else None,
               m.decode(), k.decode(), int(t, 16) if t else None, why.decode())


def select(image, raw):
    found = {BASE+m.start() for m in re.finditer(re.escape(FF), image)}
    windows = {}
    for p in sorted(found):
        i = p-BASE
        w = shape(p, image[i-7:i], image[i:i+32])
        if w:
            windows[p] = w
    direct = {row.pc: row for line in io.BytesIO(raw) if GETTER in line and
              (row := parse_row(line)).reason == 'import:' + GETTER.decode()}
    require(len(found) == 809 and len(direct) == 801 and direct.keys() <= found and
            all((r.size, r.ops, r.mnemonic, r.kind, r.target) == (6, 4, 'CALL', 'stop', None)
                for r in direct.values()), 'direct FF15 scope')
    require(len(windows) == 60 and windows.keys() <= direct.keys(), 'logging population')
    exact = {pc:w for pc,w in windows.items() if w.cleanup}
    require(len(exact) == 32 and exact[0x404382].cleanup == 0x40439b, 'cleanup population')
    require(windows[0x404100].cleanup is None and image[0x40fb:0x4100] == bytes.fromhex('528d4c2444')
            and image[0x4111:0x4114] == bytes.fromhex('83c40c'), 'third argument or cleanup')
    for w in windows.values():
        literal = struct.unpack_from('<I', image, w.pc-BASE+8)[0]
        require(0x8a4000 <= literal < 0xa0cd02 and image.find(b'\0',literal-BASE,0x60cd02) >= 0,
                'unmapped immediate')
    return windows, exact, direct, sorted(found-direct.keys())


def read_owners(raw, generated, wanted):
    spans = {}
    for line, new in zip(io.BytesIO(raw), io.BytesIO(generated), strict=True):
        require(line.rstrip(b'\n') == new.rsplit(b'\t', 3)[0], 'W22 owner ranges changed')
        if line.startswith(b'entry_va'):
            continue
        addr, _, thunk, _, _, spec = line.split(b'\t')
        owner = int(addr, 16)
        if owner in wanted:
            require(thunk == b'0', 'thunk caller')
            for pair in spec.strip().split(b';'):
                lo, hi = (int(x, 16) for x in pair.split(b'-'))
                for p in range(lo, hi+1):
                    require(p not in spans, 'overlap')
                    spans[p] = owner
    return spans


def collect(raw, spans, focus, unsited):
    # Retain every potential direct target, including held and ownerless transfers.
    rows, external, edges, adjacency = {}, [], [], collections.defaultdict(set)
    starts = bytearray(0x4a4000)
    prev = None
    for line in io.BytesIO(raw):
        if line.startswith(b'va\t'):
            continue
        p, n, _, owner, m, k, t, _ = line.split(b'\t')
        pc = int(p, 16)
        starts[pc-BASE] = int(n)
        if t:
            target = int(t, 16)
            if target in spans:
                r = parse_row(line)
                if r.owner != spans[target]:
                    external.append((pc, target, r.kind, r.owner))
                if target in focus:
                    edges.append((pc, target, r.kind))
            if k == b'call' and owner:
                adjacency[int(owner, 16)].add(target)
        if pc in spans:
            r = parse_row(line)
            require(r.owner == spans[pc] == spans[pc+r.size-1], f'owner at {pc:#x}')
            rows[pc] = r
            if prev and prev[0] == pc and prev[1] != owner and prev[2] not in (b'RET', b'JMP'):
                external.append((prev[3], pc, 'foreign adjacency', int(prev[1],16) if prev[1] else None))
        prev = pc+starts[pc-BASE], owner, m, pc
    require(not any(starts[x-BASE] for x in unsited), 'raw non-site became role')
    require(sum(r.size for r in rows.values()) == len(spans), 'caller coverage')
    return rows, external, edges, starts, adjacency


def verify_roles(rows, windows, direct):
    require(rows[SINK] == Row(SINK,1,3,SINK,'RET','ret',None,''), 'sink role')
    for p, w in windows.items():
        for addr, size, ops, op, kind in roles(w):
            target = SINK if addr == w.sink else None
            why = 'import:' + GETTER.decode() if addr == p else ''
            require(rows[addr] == Row(addr,size,ops,direct[p].owner,op,kind,target,why), f'role {addr:#x}')


def closure(roots, adjacency):
    seen = set(roots)
    work = list(seen)
    while work:
        for nxt in adjacency.get(work.pop(), ()):
            if nxt not in seen:
                seen.add(nxt)
                work.append(nxt)
    return seen


def successors(r, held):
    # Direct calls may return in this upper bound, not evidence that they do.
    if r.kind == 'ret' or r.pc in held or r.kind == 'stop':
        return ()
    if r.kind == 'branch':
        return (r.target,) if r.mnemonic == 'JMP' else (r.target, r.pc+r.size)
    return (r.pc+r.size,)


def reachable(rows, owner, held=()):
    work, seen = [owner], set()
    while work:
        p = work.pop()
        if p not in seen:
            seen.add(p)
            r = rows[p]
            require(r.owner == owner, 'unexpected cross-owner fallthrough')
            work.extend(successors(r, held))
    return seen


def root_closure(raw, image, exact_owners, adjacency, focus):
    slots = [(i, 0x8a4a48+4*i, addr) for i, (addr,) in enumerate(struct.iter_unpack(
        '<I', image[0x8a4a48-BASE:0x8a68d0-BASE])) if addr]
    ledger = [line.split(b'\t') for line in raw.splitlines()[1:]]
    require(len(slots) == 1301 and slots == [(int(r[0]), int(r[1],16), int(r[2],16)) for r in ledger], 'root roles')
    require(not any(int(r[6],16) in focus for r in ledger if r[6]), 'constructor first obstruction changed')
    roots = {r for _,_,r in slots}
    closed = closure(roots, adjacency)
    return {'roots':len(roots), 'call_only_possible_owners':len(closed),
            'direct_root_overlaps':list(map(hex, sorted(exact_owners & roots))),
            'transitive_owner_overlaps':list(map(hex, sorted(exact_owners & closed))),
            'first_three':[r[6].decode() for r in ledger[:3]], 'first_effect_overlap':False}


def unwind(image, owner, starts):
    """Read the fixed MSVC prologue and FuncInfo/UnwindMap as data, not a handler.

    The EBP displacement match below is conditional on a *balanced* prologue-relative
    stack and on the handler frame convention. It must not promote a type or lifetime.
    """
    def at(addr, n):
        require(BASE <= addr <= 0xa0cd02-n, 'outside static text/rdata')
        return image[addr-BASE:addr-BASE+n]
    def dword(addr):
        return struct.unpack('<I', at(addr, 4))[0]
    prolog = at(owner, 80)
    require(prolog.startswith(b'\x6a\xff\x68') and prolog[7:14] == b'\x64\xa1\x00\x00\x00\x00\x50', 'FS link')
    link = re.search(rb'\x50\x8d(?:\x44\x24(.)|\x84\x24(....))\x64\xa3\0\0\0\0', prolog, re.S)
    require(link and starts[owner+link.end()-6-BASE] == 6, 'FS store')
    depth = int.from_bytes(link[1] or link[2], 'little', signed=True) + 12
    handler = dword(owner + 3)
    found = re.search(rb'\xb8(....)\xe9(....)', at(handler, 64), re.S)
    require(found and starts[handler-BASE] and starts[handler+found.start()-BASE] == 5, 'handler head')
    tail = handler + found.end() + int.from_bytes(found[2], 'little', signed=True)
    require(tail == 0x694b9e and at(tail, 6) == bytes.fromhex('ff25b8468a00'), 'CxxFrameHandler3 tail')
    info = int.from_bytes(found[1], 'little')
    magic, count, table, tries = struct.unpack('<4I', at(info,16))
    require(magic == 0x19930522 and 0 < count <= 100 and not tries, 'unrecognized EH table')
    actions = []
    for state in range(count):
        prev, action = struct.unpack('<iI', at(table + 8*state, 8))
        entry = {'state':state, 'prev':prev, 'action':hex(action)}
        if action:
            code = at(action, 12)
            lea = re.match(rb'\x8d(?:\x4d(.)|\x8d(....))', code, re.S)
            if lea:
                entry['ebp_disp'] = int.from_bytes(lea[1] or lea[2], 'little', signed=True)
                jmp = code[lea.end():]
                if jmp[:6] == bytes.fromhex('ff2538438a00'):
                    entry['narrow_dtor_slot'] = '0x8a4338'
                elif jmp[:1] == b'\xe9':
                    entry['tail'] = hex(action + lea.end() + 5 + struct.unpack_from('<i', jmp, 1)[0])
            entry['listed'] = bool(starts[action-BASE])
        actions.append(entry)
    return {'handler':hex(handler), 'info':hex(info), 'unwind_map':hex(table),
            'fs_store':hex(owner + link.end()-6), 'nominal_depth':depth, 'actions':actions}


def byte_aliases(image, focus, starts):
    refs, rel = [], []
    # Overlapping dwords, even in gaps and across instruction boundaries. Omit resources.
    for m in re.compile(rb'[\x40-\x8a]\x00').finditer(image, 2, 0x655000):
        off = m.start()-2
        value = struct.unpack_from('<I', image, off)[0]
        if value in focus:
            refs.append([hex(off + (BASE if off < 0x654000 else 0x421000)), hex(value)])
    pattern = re.compile(rb'(?=([\xe8\xe9]|\x0f[\x80-\x8f]|[\x70-\x7f\xe0-\xe3\xeb]))')
    for m in pattern.finditer(image, 0x1000, 0x4a37f7):
        off = m.start()
        n = len(m[1])
        width = 4 if m[1][0] in (0xe8,0xe9,0x0f) else 1
        target = BASE + off + n + width + int.from_bytes(image[off+n:off+n+width], 'little', signed=True)
        if target in focus:
            kind = 'start' if starts[off] else ('interior' if any(starts[off-i] > i for i in range(1,15)) else 'gap')
            rel.append([hex(BASE+off), hex(target), kind])
    return refs, rel


def ir_aliases(blob, focus, windows):
    # Enumerate every literal/address reference to a protected byte, not just site targets.
    # Indexed IR is newline-delimited; process a band at a time rather than materialize 6M operations.
    alias = re.compile(rb'\["(?:ram|const)",([4-9]\d{6}),(\d+)\]')
    records = []
    required = {a for w in windows.values() for a, *_ in roles(w)}
    parsed = {}
    with gzip.GzipFile(fileobj=io.BytesIO(blob)) as src:
        while data := src.read(4 << 20):
            data += src.readline()
            first = int(data[1:data.index(b',')])
            end = data.rfind(b'\n', 0, -1) + 2
            last = int(data[end:data.index(b',', end)])
            for m in alias.finditer(data):
                value = int(m[1])
                if value not in focus:
                    continue
                start = data.rfind(b'\n',0,m.start())+1
                addr = int(data[start+1:data.index(b',',start)])
                end = data.index(b'\n',m.end())
                for op, dst, args in json.loads(data[start:end])[3]:
                    if any(arg and arg[0] in ('const','ram') and arg[1] == value for arg in [dst,*args]):
                        records.append((addr,value,op))
            for pc in tuple(required):
                if not first <= pc <= last:
                    continue
                i = data.find(b'\n[%d,' % pc)
                if i != -1 or data.startswith(b'[%d,' % pc):
                    parsed[pc] = json.loads(data[i+1:data.index(b'\n',i+1)])
                    required.remove(pc)
    require(not required, 'missing typed window instruction')
    for w in windows.values():
        for pc, size, n, mn, _ in roles(w):
            a, width, op, ir = parsed[pc]
            require((a, width, op, len(ir)) == (pc, size, mn, n), 'typed role')
        require(parsed[w.pc][3][0][2] == [['ram',0x8a4354,4]] and
                parsed[w.pc+6][3][0][2] == [['register',0,4]] and
                parsed[w.sink][3][-1] == ['CALL',None,[['ram',SINK,4]]], 'getter, observer, sink IR')
    return sorted(set(records))


def alias_role(source, dest, op, w, edges):
    if op == 'STORE' and (source,dest) in ((w.pc,w.pc+6), (w.sink,w.sink+5)):
        return 'own resume'
    if op in ('BRANCH','CBRANCH') and (source,dest) in edges and dest == w.lea:
        return 'to LEA'
    return 'other'


# site -> (state-store, extra pushes at store, associated held producer, literal push)
# This independent EH cross-check applies only to the three proposed structures
# and to the expressly requested delayed variant; never a lifetime conclusion.
STATE_MARKS = {0x404382:(0x404369,8,0x40434f,None), 0x581f89:(0x581f6c,0,0x581f61,0x581f5b),
               0x58630f:(0x5861a9,0,0x5861a1,0x586195), 0x586469:(0x586434,0,0x586403,0x5863f5)}


def state_link(rows, image, handler, evidence, offset):
    store, extra, producer, push = evidence
    state = image[store-BASE+7]
    action = handler['actions'][state]
    require(rows[store].mnemonic == 'MOV' and rows[store].size == 8 and
            image[store-BASE:store-BASE+3] == bytes.fromhex('c68424') and
            struct.unpack_from('<I', image, store-BASE+3)[0] == handler['nominal_depth']-4+extra and
            action.get('ebp_disp') == offset and action.get('narrow_dtor_slot') == '0x8a4338', 'state/receiver mismatch')
    r = rows[producer]
    require(r.owner == rows[store].owner and r.kind == 'stop' and 'basic_string@D' in r.reason, 'producer role')
    result = {'store':hex(store), 'state':state, 'action':action['action'], 'held_producer':hex(producer)}
    if push is not None:
        require(rows[push].mnemonic == 'PUSH' and image[push-BASE] == 0x68, 'literal operand')
        literal = struct.unpack_from('<I', image, push-BASE+1)[0]
        require(0x8a4000 <= literal < 0xa0cd02, 'literal address')
        result.update(literal_push=hex(push), literal=hex(literal),
                      literal_bytes_before_nul=image.index(b'\0',literal-BASE,0x60cd02)-(literal-BASE))
    return result


def check_approved(raw, expected, holds):
    require(raw.startswith(HEADER), 'wrong approval schema')
    prior = 0
    vetoes = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        address = int(line.split(b'\t',1)[0], 16)
        require(address > prior and expected.get(address) == line, f'noncanonical/unsupported: {address:#x}')
        if holds[address]:
            vetoes.append(f'{address:#x} veto: ' + '; '.join(holds[address]))
        prior = address
    require(not vetoes, ' | '.join(vetoes))


def main(args):
    root = args.root
    image = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    require(image[SINK-BASE:SINK-BASE+1] == b'\xc3', 'sink byte')
    files, changes = bank(args, image)
    export = root / W22
    raw = files['sites.tsv']
    windows, exact, direct, unused = select(image, raw)
    owners = {direct[p].owner for p in exact}
    wanted = {direct[p].owner for p in windows} | {SINK,0x6320b0}
    spans = read_owners(pinned(export/'functions.tsv', OWNERS), files['functions.tsv'], wanted)
    focus = {byte:w for w in exact.values() for byte in range(w.lea, w.cleanup+3)}
    rows, external, ingress, starts, adjacency = collect(raw, spans, focus, unused)
    verify_roles(rows, windows, direct)
    require(b'basic_string@D' not in files['services.tsv'], 'narrow issuer changed')
    roots = root_closure(pinned(root/W31/'checks/constructors.tsv', CTORS), image, owners, adjacency, focus)
    policy = pinned(root/'tools/offline/checkpoints.tsv', POLICY)
    checkpoints = {int(x,16) for line in policy.splitlines()[1:] for parts in [line.split(b'\t')]
                   for x in [parts[3], *parts[5].split()] if x != b'-'}
    eh = {o:unwind(image, o, starts) for o in sorted(owners)}
    literals, relative = byte_aliases(image, focus, starts)
    indexed = export/'indexed'
    pinned(indexed/'sho.text.jsonl.gz.widths', WIDTHS)
    refs = ir_aliases(pinned(indexed/'sho.text.jsonl.gz', LIST), focus.keys() | owners, exact)
    edge_pairs = {(p,t) for p,t,_ in ingress}
    aliases = collections.defaultdict(list)
    owner_values = []
    for p,t,op in refs:
        if t in owners:
            if op != 'CALL':
                owner_values.append([hex(p),hex(t),op])
            continue
        w = focus[t]
        role = alias_role(p,t,op,w,edge_pairs)
        if op == 'STORE' and t == w.lea and p in rows:
            prev = rows[p]
            if prev.mnemonic == 'CALL' and p + prev.size == t and prev.owner == rows[t].owner:
                role = 'preceding CALL resume at LEA'
        aliases[w.pc].append([hex(p), hex(t), op, role])
    require(['0x7c2366','0x7c1550','COPY'] in owner_values and image[0x3c2366:0x3c236c] == bytes.fromhex('b850157c0050'),
            'caller-owned receiver escape')
    require({(int(p,16),int(t,16)) for p,t,k in relative if k == 'start'} == edge_pairs,
            'raw direct branch role mismatch')
    # Additional cut: the straight-line entry of 6320b0 cannot return without its held default constructor.
    callee = reachable(rows, 0x6320b0)
    require(rows[0x62adff].target == 0x6320b0 and rows[0x6320d4].reason.startswith('import:MSVCP80.dll!??0?$basic_string@D')
            and 0x6320d4 in callee and all(rows[p].kind not in ('ret','branch','call') for p in callee), 'constructor cut')
    local = {o:reachable(rows,o) for o in owners}
    cut = reachable(rows,0x62ad30,{0x62adff})
    expected, holds, ledger = {}, {}, {}
    for p,w in exact.items():
        o = direct[p].owner
        expected[p] = (f'{p:#x}\t{o:#x}\t{p+6:#x}\t0x8a4354\tnarrow_view\t{w.lea:#x}\t{w.delta:#x}\t'
                       f'{w.sink:#x}\t{w.cleanup:#x}\n').encode()
        offset = w.delta - eh[o]['nominal_depth']
        related = [a for a in eh[o]['actions'] if a.get('ebp_disp') == offset]
        issues = []
        if p not in local[o]:
            issues.append('cut before getter even admitting all direct call resumes')
        elif o == 0x62ad30 and p not in cut:
            issues.append('mandatory nested constructor stop 0x62adff -> 0x6320b0 -> 0x6320d4')
        if offset + 28 > 0 or w.delta < 0 or w.delta % 4:
            issues.append('nominal receiver not local and aligned')
        if any(t != w.lea and focus[t] == w for _,t,_ in ingress):
            issues.append('direct ingress after LEA')
        if any(t == hex(o) for _,t,_ in owner_values):
            issues.append('owner address used outside a direct call')
        if any(focus[int(t,16)] == w and int(src,16)%4 == 0 for src,t in literals):
            issues.append('aligned address-valued dword names window')
        if any(focus[t] == w for t in checkpoints & focus.keys()):
            issues.append('checkpoint overlap')
        if any(focus[int(t,16)] == w and k == 'gap' for _,t,k in relative):
            issues.append('unlisted relative alias')
        if any(a[-1]=='other' for a in aliases[p]):
            issues.append('unresolved typed reference')
        if not any('narrow_dtor_slot' in a for a in related):
            issues.append('no exact nominal narrow unwind match')
        if p == 0x404382:
            require(image[0x4360:0x4373] == bytes.fromhex('558d94249000000052c68424d800000005ffd0')
                    and image[0x439e:0x43ad] == bytes.fromhex('8d84248c000000508d44241850ffd2')
                    and all(rows[q].reason == 'not-near-direct-call' for q in (0x404371,0x4043ab)), 'delayed indirections')
            issues.append('unknown receiver escape and ESP cleanup at 0x404371, later 0x4043ab')
        if hex(o) in roots['transitive_owner_overlaps']:
            issues.append('constructor call-graph overlap')
        if p in STATE_MARKS:
            state = state_link(rows, image, eh[o], STATE_MARKS[p], offset)
            if state.get('literal_bytes_before_nul', 0) >= 16:
                issues.append('prior held producer literal already exceeds inline bound')
        else:
            state = None
        issues.append('no admitted narrow lifetime issuer; unwind alias is not a live object')
        holds[p] = issues
        ledger[hex(p)] = {'owner':hex(o), 'lea':hex(w.lea), 'delta':hex(w.delta), 'sink':hex(w.sink),
            'cleanup':hex(w.cleanup), 'window':image[w.lea-BASE:w.cleanup-BASE+3].hex(),
            'nominal_entry_offset':offset, 'conditional_unwind_states':[a['state'] for a in related],
            'typed_aliases':aliases[p], 'conditional_state_link':state, 'veto':issues}
    require(all(sum(a[3]=='own resume' for a in aliases[p]) == 2 for p in exact), 'typed resume census')
    approved = pinned(args.approved, args.approved_sha)
    check_approved(approved, expected, holds)
    return {'authority':'none; static veto only', 'baseline_sites':args.baseline_sha,
        'catalog':args.baseline_catalog_sha, 'matrix_changes':changes, 'post':bool(args.post),
        'approved_sha256':args.approved_sha, 'approved':0, 'all_direct':len(direct),
        'raw_non_sites':list(map(hex, unused)), 'orphan_getters':[hex(p) for p,r in direct.items() if not r.owner],
        'not_two_argument_cleanup':{hex(p):image[p+17-BASE:p+29-BASE].hex() for p,w in windows.items() if not w.cleanup},
        'constructor_screen':roots, 'checkpoints':list(map(hex,sorted(checkpoints & focus.keys()))),
        'owner_non_call_references':owner_values,
        'external_into_owner':[[hex(p),hex(t),k,hex(o) if o else None] for p,t,k,o in external if spans[t] in owners],
        'window_direct_targets':[[hex(p),hex(t),k] for p,t,k in ingress], 'absolute_windows':literals,
        'relative_windows':relative, 'owners':{hex(o):{'handler_map':eh[o],
            'entry_frontier':[hex(q) for q in sorted(local[o]) if rows[q].kind == 'stop'],
            'indirect_holds':[hex(q) for q,r in rows.items() if r.owner == o and
                              r.reason in ('not-near-direct-call','indirect-or-local-branch')]}
                              for o in sorted(owners)}, 'review':ledger}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','approved','post'):
        parser.add_argument('--'+name, type=Path, required=name!='post')
    for name in ('baseline-sha','baseline-catalog-sha','approved-sha'):
        parser.add_argument('--'+name, required=True)
    try:
        receipt = main(parser.parse_args())
    except (OSError, ValueError, KeyError, IndexError, struct.error) as error:
        parser.exit(1, f'VETO: {error}\n')
    print(json.dumps(receipt, sort_keys=True, indent=2))
