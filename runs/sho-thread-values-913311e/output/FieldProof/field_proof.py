"""W37 counter exclusion certificate. Reads metadata and inert bytes only."""
import argparse
from collections import defaultdict
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import unpack_from


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
INDEX34 = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
INDEX35 = 'a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4'
SITES36 = 'b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca'
APPROVED36 = '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2'
CONSTRUCTORS34 = '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16'
CAT34 = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
CAT35 = '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95'
SITES35 = '11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
SITES34 = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
SERVICES34 = '97c550ea44dd7d19e682c2174114e22abff3f7d84d4d04a33786191015b2603a'
SWITCH = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
HEADER = b'pc\towner\tresume\tslot\tservice\n'
APPROVED = HEADER + b'0x626a39\t0x626a30\t0x626a3f\t0x8a4078\tcurrent_thread\n'
K = 'KERNEL32.dll!'
CRT = 'MSVCR80.dll!'
BASE = 0x400000
# Exact W34 stops that can differ in each subsequent layer, in order.
LAYERS = (
    {pc: ('matrix_product', 'd3dx9_36.dll!D3DXMatrixMultiply')
     for pc in (0x50cd7f, 0x50cd94, 0x5693a1)},
    {0x89725b: ('semaphore_create', K + 'CreateSemaphoreA'),
     0x89728b: ('semaphore_create', K + 'CreateSemaphoreA'),
     0x89a356: ('mutex_create', K + 'CreateMutexA'),
     0x89a396: ('mutex_create', K + 'CreateMutexA')},
    {0x626a39: ('current_thread', K + 'GetCurrentThread')},
)
# Owner to candidate. The first site is an increment; the other four decrement.
SITES = {0x74f490: 0x74f4b6, 0x74f570: 0x74f581, 0x74f5e0: 0x74f640,
         0x74f6f0: 0x74f781, 0x74f810: 0x74f88e}
OWNERS = SITES.keys() | {0x74f420, 0x74f510, 0x74f540, 0x74f6a0, 0x74f7a0}


def need(condition, reason):
    if not condition:
        raise ValueError(reason)


def digest(data):
    return sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    need(digest(data) == expected, f'pin: {path}')
    return data


def restore(data, patches, expected):
    """Hash all bytes after undoing a finite set of unique line replacements."""
    h = sha256()
    start = 0
    for new, old in sorted(patches):
        i = data.find(new, start)
        need(i > 0 and data[i-1] == 10, 'missing or out-of-order delta row')
        h.update(memoryview(data)[start:i])
        h.update(old)
        start = i + len(new)
    h.update(memoryview(data)[start:])
    need(h.hexdigest() == expected, 'unapproved table difference')


def changes(reference, layers):
    sites, services = [], []
    for layer in layers:
        for pc, (service, name) in layer.items():
            key = f'{pc:#x}\t'.encode()
            i = reference.index(b'\n' + key) + 1
            old = reference[i:reference.index(b'\n', i)+1]
            prefix, target = old.split(b'\tstop\t')
            target = target.split(b'\t')[0]
            sites.append((prefix + b'\tservice\t' + target + b'\t\n', old))
            services.append((key + f'{service}\t{name}\n'.encode(), b''))
    return sites, services


def catalog(folder, reference, layers, catalog_pin=None, site_pin=None):
    raw = (folder / 'generated.json').read_bytes()
    need(catalog_pin is None or digest(raw) == catalog_pin, 'baseline catalog pin')
    cat = json.loads(raw)
    for key, val in [('client', IMAGE), ('listing', LISTING), ('functions', FUNCTIONS)]:
        need(cat['inputs'][key] == val, f'catalog input {key}')
    files = cat['files']
    need((site_pin is None or files['sites.tsv'] == site_pin) and files['switches.tsv'] == SWITCH,
         'site/switch pin')
    switches = pinned(folder / 'switches.tsv', SWITCH)
    services = pinned(folder / 'services.tsv', files['services.tsv'])
    program = json.loads(pinned(folder / 'program.json', files['program.json']))
    if layers:
        site_changes, service_changes = changes(reference, layers)
        restore(pinned(folder / 'sites.tsv', files['sites.tsv']), site_changes, SITES34)
        restore(services, service_changes, SERVICES34)
    else:
        need(files['sites.tsv'] == SITES34 and digest(services) == SERVICES34, 'W34 tables')
    n = sum(map(len, layers))
    need((program['image'], program['listing'], program['instructions'], program['kinds']['switch'],
          program['kinds']['stop'], program['kinds']['service'], program['local_effects']) ==
         (IMAGE, LISTING, 1422697, 2, 59302-n, 1961+n, 1961+n), 'summary counts')
    return switches, services, {'catalog': digest(raw), 'sites': files['sites.tsv'], 'extra_services': n}


def exports(folder):
    fs = pinned(folder / 'functions.tsv', FUNCTIONS)
    spans = {}
    for row in fs.splitlines()[1:]:
        addr, _, thunk, _, size, ranges = row.split(b'\t')
        entry = int(addr, 16)
        if entry in OWNERS:
            lo, hi = (int(part, 16) for part in ranges.split(b'-'))
            need(lo == entry and hi+1-lo == int(size) and thunk == b'0', 'function span')
            spans[entry] = hi + 1
    need(spans.keys() == OWNERS, 'missing function')
    # Includes non-entry ranges of split owners, not just functions starting here.
    for row in fs.splitlines()[1:]:
        entry, *_, ranges = row.split(b'\t')
        if int(entry,16) in OWNERS:
            continue
        for interval in ranges.split(b';'):
            lo, hi = (int(x,16) for x in interval.split(b'-'))
            if hi >= 0x74f420 and lo < 0x74f8a5:
                need(not any(lo < end and o <= hi for o,end in spans.items()), 'overlapping owner')
    name = folder / 'indexed/sho.text.jsonl.gz'
    pinned(Path(str(name) + '.widths'), WIDTHS)
    data = pinned(name, LISTING)
    # One pinned gzip member only; no evaluation or interpretation of operations.
    band = gzip.decompress(memoryview(data)[26600698:26600698+388936])
    need(digest(band) == 'b31ba7fb3a55d33e5d90cb2d32a342e2e1ab11b4e998d4ab9a8bea0cdad0bed0', 'band')
    listing = {}
    first, last = f'[{min(spans)},'.encode(), f'[{max(spans.values())},'.encode()
    for line in band.splitlines():
        if first <= line < last:
            pc, size, mnemonic, ops = json.loads(line)
            listing[pc] = (size, mnemonic, ops)
    return spans, listing


def import_names(image):
    # Pinned PE32 .text/.rdata have identical raw offsets and RVAs here.
    pe = unpack_from('<I', image, 60)[0]
    need(unpack_from('<I', image, pe+52)[0] == BASE, 'image base')
    start, length = unpack_from('<II', image, pe+128)
    names = {}
    for offset in range(start, start+length, 20):
        ilt, _, _, dll, iat = unpack_from('<5I', image, offset)
        if not ilt:
            break
        lib = image[dll:image.index(b'\0', dll)].decode('ascii')
        while (rva := unpack_from('<I', image, ilt)[0]):
            if not rva & (1 << 31) and lib in ('KERNEL32.dll', 'MSVCR80.dll'):
                need(unpack_from('<I', image, iat)[0] == rva, 'ILT/IAT disagreement')
                names[BASE+iat] = lib + '!' + image[rva+2:image.index(b'\0', rva+2)].decode('ascii')
            ilt += 4
            iat += 4
    return names


def raw_near(image, spans):
    refs = {}
    lo, hi = min(spans), max(spans.values())
    for match in re.compile(b'[\xe8\xe9]').finditer(image, 0x1000, 0x4a37f7-4):
        i = match.start()
        to = BASE+i+5+unpack_from('<i', image, i+1)[0]
        if lo <= to < hi and any(o <= to < end for o, end in spans.items()):
            need(to in spans and image[i] == 0xe8, 'raw near transfer to interior or tail')
            refs[BASE+i] = to
    return refs


def inspect_sites(reference, switches, spans, listing, near):
    """External entries plus intra-owner normal continuations, counting stopped E8 separately."""
    entries = defaultdict(list)
    rows = {}
    jumps = {}
    for row in switches.splitlines()[1:]:
        pc, own, _, _, default, _, _, targets = row.split(b'\t')
        jumps[int(pc, 16)] = (own, set(targets.split(b',')) | {default})
    # Check switch targets against their actual site owner; no linear successor.
    table_targets = {t: own for own, targets in jumps.values() for t in targets}
    raw_only = set(near)
    boundaries = set()
    previous_end = None
    for m in re.finditer(rb'^0x[0-9a-f]+\t[^\n]*', reference, re.M):
        line = m.group()
        va, width, count, owner, mnemonic, kind, target, reason = line.split(b'\t')
        if va in table_targets:
            need(owner == table_targets.pop(va), 'switch crossed owner')
        if kind == b'switch':
            need(jumps.pop(int(va, 16))[0] == owner and mnemonic == b'JMP', 'switch identity')
        if not (b'0x74f410' <= va < b'0x74f8a5' or b'0x74f420' <= target < b'0x74f8a5'):
            continue
        pc = int(va, 16)
        own = int(owner, 16) if owner else None
        if 0x74f410 <= pc < 0x74f8a5:
            if pc in spans:
                need(previous_end is not None and previous_end < pc, 'possible fallthrough into owner')
            previous_end = pc + int(width)
        to = int(target, 16) if target else None
        if own in spans:
            n, op, ops = listing[pc]
            need((n, op, len(ops)) == (int(width), mnemonic.decode(), int(count)), 'listing/graph mismatch')
            rows[pc] = (own, kind.decode(), to, reason.decode())
        if to and any(o <= to < end for o, end in spans.items()):
            if kind == b'branch' and own in spans and own <= to < spans[own]:
                boundaries.add(to)
            else:
                need(to in spans and near.get(pc) == to and mnemonic == b'CALL' and width == b'5',
                     'nonordinary or interior arrival')
                raw_only.remove(pc)
                if kind == b'call':
                    need(own is not None, 'unowned call')
                    entries[to].append(pc)
                else:
                    need(pc == 0x75fa36 and kind == b'stop' and reason == b'call-unowned-resume', 'unknown edge')
    need(not jumps and not table_targets and boundaries.issubset(rows), 'unaccounted target')
    need({o: len(entries[o]) for o in spans} == {
        0x74f420: 1, 0x74f490: 4, 0x74f510: 1, 0x74f540: 15, 0x74f570: 13,
        0x74f5e0: 1, 0x74f6a0: 5, 0x74f6f0: 2, 0x74f7a0: 1, 0x74f810: 2}, 'caller census')
    return rows, entries, raw_only


def walk(edges, entry, excluded=None):
    stack, seen = [entry], set()
    while stack:
        pc = stack.pop()
        if pc != excluded and pc not in seen:
            seen.add(pc)
            stack.extend(edges[pc])
    return seen


def mandatory(edges, root, destination, through):
    need(destination in walk(edges, root), 'no structural path')
    for pc in through:
        need(destination not in walk(edges, root, pc), 'bypass at ' + hex(pc))


def graph(owner, end, listing, rows, image):
    # Structural continuation of a stopped call is included for exclusion only.
    edges = {}
    pc = owner
    while pc < end:
        own, kind, to, _ = rows[pc]
        n, mnemonic, _ = listing[pc]
        need(owner == own, 'owner fragment')
        nxt = pc+n
        if kind == 'branch':
            need(n == 2 and to == nxt + unpack_from('<b', image, pc-BASE+1)[0], 'branch bytes')
            edges[pc] = (to,) if mnemonic == 'JMP' else (to, nxt)
        elif kind == 'ret':
            need(mnemonic == 'RET' and image[pc-BASE] == 0xc3, 'nonordinary return')
            edges[pc] = ()
        else:
            need(kind in ('native', 'service', 'call', 'stop'), 'unexpected control')
            edges[pc] = (nxt,)
        pc = nxt
    need(pc == end and walk(edges, owner) == edges.keys(), 'noncontiguous or disconnected owner')
    return edges


def incoming(flow, target):
    return {source for source, successors in flow.items() if target in successors}


def first_cut(start, flow, rows):
    # Only the straight-line suffixes after TEST/Jcc are claimed here.
    pc, seen, roles = start, set(), []
    while pc not in seen:
        seen.add(pc)
        kind = rows[pc][1]
        if kind in ('stop','ret'):
            return pc, roles
        need(kind in ('native','service') and len(flow[pc]) == 1, 'unresolved continuation')
        if kind == 'service':
            roles.append(pc)
        pc, = flow[pc]
    raise ValueError('post-use cycle')


def saved_alias(copy, source, base, add):
    need(copy == [['COPY', ['register',4*base,4], [['register',4*source,4]]]], 'saved base')
    need(add[0] == 'INT_ADD' and add[2] == [['register',4*base,4], ['const',8,4]], 'wrong event field')


def fields(size, offsets):
    # Structural dword partition only. It grants no address, byte state or liveness.
    end = 0
    for start, n in offsets:
        need(n == 4 and start == end and start + n <= size, 'overlapping, partial or out-of-bounds field')
        end = start+n
    need(end == 12, 'field extent')


def proof(image, rows, listing, edges, services, near, entries):
    names = import_names(image)
    def exact(pc, encoded):
        need(image.startswith(bytes.fromhex(encoded), pc-BASE), 'bytes at ' + hex(pc))

    def imported(pc, name, service=None):
        exact(pc, 'ff15')
        slot = unpack_from('<I', image, pc-BASE+2)[0]
        need(names[slot] == name, 'import mismatch')
        expected = ('service', None, '') if service else ('stop', None, 'import:' + name)
        need(rows[pc][1:] == expected, 'role drift')
        if service:
            need(f'{pc:#x}\t{service}\t{name}\n'.encode() in services, 'wrong prior service')
        return slot

    # Constructor-shaped bytes. No result, OS object or allocation inferred.
    factory = edges[0x74f6a0]
    mandatory(factory, 0x74f6a0, 0x74f6e0, (0x74f6b4, 0x74f6b6, 0x74f6c6, 0x74f6d0))
    exact(0x74f6b4, '6a0c')
    imported(0x74f6b6, CRT+'malloc')
    exact(0x74f6bc, '8bf083c40485f6741d56')
    need(entries[0x74f420] == [0x74f6c6], 'init caller')
    exact(0x74f6cb, '83c40485c0750e56')
    imported(0x74f6d3, CRT+'free')
    exact(0x74f6e0, '8bc65ec3')
    init = edges[0x74f420]
    mandatory(init, 0x74f420, 0x74f484, (0x74f458, 0x74f464, 0x74f46a, 0x74f471, 0x74f47e))
    exact(0x74f458, '8b7424086a006a006a006a00c706ffffffffc7460400000000')
    imported(0x74f471, K+'CreateEventA')
    exact(0x74f477, '33c985c00f95c1894608')
    fields(image[0x74f6b5-BASE], [(0,4), (image[0x74f46c-BASE],4), (image[0x74f480-BASE],4)])
    exact(0x74f519, '8b460850')
    imported(0x74f51d, K+'CloseHandle')
    exact(0x74f523, '56c7460800000000')
    imported(0x74f52b, CRT+'free')
    # Outer pointer loads are distinct, not proof of an alias or stable receipt.
    exact(0x78da55, '8b46086a0050')
    exact(0x78da60, '8b4e0851')
    exact(0x78da69, '8b560852')
    exact(0x74f540, '8b44240485c0741c8b4c2408f7d91bc95150')
    need(near[0x74f552] == 0x74f490, 'wrapper')
    publications = {0x6f5c76: (0x6f5c7d,0xa6cb90), 0x706b69: (0x706b71,0xa6d260),
                    0x7155de: (0x7155e5,0xa6d66c), 0x74f7a9: (0x74f7ae,0xa6e48c),
                    0x7558f2: (0x7558f7,0xa6e548), 0x75fa36: (0x75fa3b,0xa6e5c8)}
    for call, (store, address) in publications.items():
        need(near[call] == 0x74f6a0 and image[call+5-BASE:store-BASE].hex() in ('','85c0','6a0150','3bc7'),
             'publication prelude')
        exact(store, 'a3' + address.to_bytes(4,'little').hex())
    need(near[0x78e2e6] == 0x74f6a0, 'unlisted factory-like transfer')
    exact(0x78e2eb, '85c0894608')
    # Internal source: argument load for first two owners, conditional global reloads for others.
    exact(0x74f490, '837c24080056578b7c240c7518')
    exact(0x74f570, '568b74240885f6741c')
    exact(0x74f5e2, '8b3d8ce4a60085ff74116aff57')
    exact(0x74f5f4, '8b3d8ce4a600')
    exact(0x74f632, '85ff8bf7741c')
    exact(0x74f711, 'a18ce4a60085c075035f5dc3566aff50')
    exact(0x74f76e, 'a18ce4a60085c08bf8741c')
    exact(0x74f82b, '8b358ce4a60085f68bf874116aff56')
    exact(0x74f83f, '8b358ce4a600')
    exact(0x74f882, '85f6741c')
    need(entries[0x74f490] == [0x74f552,0x74f5ef,0x74f721,0x74f83a], 'increment callers')
    # An epilogue reached via the null/cmpxchg bypass does not witness an RMW.
    other_join = {0x74f490:0x74f4ab, 0x74f570:0x74f577, 0x74f5e0:0x74f636,
                  0x74f6f0:0x74f777, 0x74f810:0x74f884}
    guards = {0x74f490:(0x74f497,0x74f49b), 0x74f570:(0x74f571,0x74f577),
              0x74f5e0:(0x74f5e2,0x74f634,0x74f636), 0x74f6f0:(0x74f721,0x74f76e,0x74f777),
              0x74f810:(0x74f82b,0x74f884)}
    cases = {}
    # Working and saved base registers differ at two of the decrement sites.
    redirects = {0x74f640: (0x74f634, 6), 0x74f781: (0x74f775, 7)}
    for owner, pc in SITES.items():
        inc = owner == 0x74f490
        push = pc - (1 if inc else 8)
        flow = edges[owner]
        mandatory(flow, owner, pc, (*guards[owner], push))
        slot = imported(pc, K+('InterlockedIncrement' if inc else 'InterlockedDecrement'))
        encoded = image[pc-BASE:pc+6-BASE]
        need(image.count(encoded) == (1 if inc else 4), 'FF15 census')
        # Static operand records, not evaluations. CALLIND must use this slot and next PC.
        ops = listing[pc][2]
        need(ops[0][2] == [['ram', slot, 4]] and ops[-1] == ['CALLIND', None, [ops[0][1]]]
             and ops[2][2][-1] == ['const',pc+6,4], 'slot/resume')
        reg = image[push-BASE] - 0x50
        need(listing[push][2][0][2] == [['register',reg*4,4]], 'argument register')
        exact(pc+6, '85c0')
        branch = pc+8
        taken, other = flow[branch]
        need(other == pc+10 and flow[pc] == (pc+6,) and flow[pc+6] == (branch,), 'resume graph')
        for src, dest_pc in zip((push, pc, pc+6, branch), (pc if inc else push+1, pc+6, branch, other)):
            need(incoming(flow, dest_pc) == {src}, 'alternate inner arrival')
        if not inc:
            need(incoming(flow, pc) == {push+1}, 'bypassed sibling zero store')
        if inc:
            exact(push, '57')
            exact(branch, '741c8b47086aff50')
            exact(taken, '33f6')
            imported(taken+2, K+'GetCurrentThreadId', 'thread_id')
            exact(taken+8, '8947045f8bc65ec3')
            cut = other+6
            imported(cut, K+'WaitForSingleObject')
        else:
            need(reg in (0,6,7), 'unexpected source register')
            exact(push+1, f'c7{0x40+reg:02x}0400000000')
            mandatory(flow, owner, pc, (push+1,))
            exact(branch, '7c0a')
            base = reg
            if pc in redirects:
                copy, base = redirects[pc]
                mandatory(flow, owner, push, (copy,))
                saved_alias(listing[copy][2], reg, base, listing[other][2][0])
            dest = image[other-BASE+3] - 0x50
            need(0 <= dest <= 2, 'event argument')
            exact(other, f'8b{0x40+8*dest+base:02x}08')
            cut = other+4
            imported(cut, K+'SetEvent')
            need(taken == cut+6, 'signed skip target')
            exact(taken, {0x74f570:'5ec3', 0x74f5e0:'5f5ec3',
                          0x74f6f0:'8bc65e5f5dc3', 0x74f810:'5f5ec3'}[owner])
        bypass = other_join[owner]
        # For dec, an additional structural edge is the (blocked) SetEvent resume.
        need(incoming(flow, taken) == {branch,bypass} | (set() if inc else {cut}), 'epilogue join')
        need(first_cut(other, flow, rows) == (cut, []), 'unexpected fallthrough contact')
        ret = max(flow)
        need(first_cut(taken, flow, rows) == (ret, [0x74f4de] if inc else []) and rows[ret][1]=='ret',
             'unexpected taken contact')
        cases[hex(pc)] = dict(owner=hex(owner), push=hex(push), slot=hex(slot), resume=hex(pc+6),
                              branch='JZ' if inc else 'JL', taken=hex(taken), fallthrough=hex(other),
                              stopped_consumer=hex(cut), bypass=hex(bypass), conditional_ret=hex(ret), status='HOLD')
    return cases


def controls():
    # Invented graphs and strings. Requiring a predecessor must also work with a loop.
    g = {1:(2,), 2:(3,4), 3:(2,), 4:()}
    mandatory(g, 1, 4, [2])
    fields(12, [(0,4), (4,4), (8,4)])
    restore(b'h\nedit\nkeep\n', [(b'edit\n',b'old\n')], digest(b'h\nold\nkeep\n'))
    copy = [['COPY', ['register',8,4], [['register',12,4]]]]
    address = ['INT_ADD', ['unique',48,4], [['register',8,4], ['const',8,4]]]
    saved_alias(copy, 3, 2, address)
    suffix = {1:(2,), 2:(3,), 3:()}
    roles = {1:(1,'native'), 2:(1,'stop'), 3:(1,'ret')}
    need(first_cut(1, suffix, roles) == (2, []), 'advanced through a stop')
    refused = []
    for label, fn, args in [
        ('alternate-entry',mandatory,(g | {1:(2,4)},1,4,[2])),
        ('disconnected',mandatory,({1:(), 2:()},1,2,[1])),
        ('wrong-copy-source',saved_alias,(copy, 1, 2, address)),
        ('wrong-field-base',saved_alias,(copy, 3, 2, ['INT_ADD',address[1],[['register',12,4],['const',8,4]]])),
        ('post-cycle',first_cut,(1,{1:(1,)},roles)),
        ('unknown-post-call',first_cut,(1,suffix,{**roles,1:(1,'call')})),
        ('overlap',fields,(12,[(0,4),(3,4),(8,4)])),
        ('partial-word',fields,(12,[(0,3),(4,4),(8,4)])),
        ('truncated-window',fields,(11,[(0,4),(4,4),(8,4)])),
        ('extra-service',restore,(b'h\nedit\nextra\n',[(b'edit\n',b'old\n')],digest(b'h\nold\n'))),
        ('duplicate-service',restore,(b'h\nedit\nedit\n',[(b'edit\n',b'old\n')],digest(b'h\nold\n'))),
        ('missing-stop',restore,(b'h\nother\n',[(b'edit\n',b'old\n')],digest(b'h\nold\n'))),
    ]:
        try:
            fn(*args)
        except ValueError:
            refused.append(label)
        else:
            raise ValueError('accepted control: ' + label)
    return refused


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ('root', 'baseline', 'approved', 'post'):
        p.add_argument('--'+name, required=name!='post', type=Path)
    for name in ('baseline-sha','baseline-catalog-sha','approved-sha'):
        p.add_argument('--'+name, required=True)
    args = p.parse_args()
    refused = controls()
    need(pinned(args.approved, args.approved_sha) == APPROVED, 'W37 scope')
    need(Path(__file__).with_name('proposed.tsv').read_bytes() == HEADER, 'counter approval must be empty')
    runs = args.root / 'runs'
    w34 = runs / 'sho-switch-data-913311e'
    pinned(w34 / 'INDEX.json', INDEX34)
    reference = pinned(w34 / 'generated/sites.tsv', SITES34)
    version = {'sho-switch-data-913311e':0, 'sho-matrix-product-913311e':1,
               'sho-sync-roots-913311e':2}[args.baseline.parent.name]
    need(args.baseline.resolve() == (runs / args.baseline.parent.name / 'generated').resolve(), 'baseline path')
    layers = LAYERS[:version]
    if version < 2:
        need((args.baseline_catalog_sha, args.baseline_sha) == ((CAT34,SITES34),(CAT35,SITES35))[version],
             'baseline pin pair')
    if version:
        pinned(runs / 'sho-matrix-product-913311e/INDEX.json', INDEX35)
    if version == 2:
        # Only after publication, separately pinned by Main. This is not a guessed catalog.
        need(args.baseline_sha == SITES36, 'W36 delta')
        index = json.loads((args.baseline.parent / 'INDEX.json').read_bytes())['integrity']
        need(index['generated/sites.tsv'] == SITES36 and
             index['generated/generated.json'] == args.baseline_catalog_sha, 'W36 published pair')
        pinned(args.baseline.parent / 'approved.tsv', APPROVED36)
    switches, services, summary = catalog(args.baseline, reference, layers, args.baseline_catalog_sha, args.baseline_sha)
    image = pinned(args.root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    spans, listing = exports(runs / 'sho-script-owners-913311e/export')
    starts = {int(r.split(b'\t',3)[2],16) for r in pinned(w34 / 'checks/constructors.tsv', CONSTRUCTORS34).splitlines()[1:]}
    starts.add(0x694faa)
    need(not any(o <= pc < end for pc in starts for o,end in spans.items()), 'alternate startup root')
    near = raw_near(image, spans)
    rows, entries, raw_only = inspect_sites(reference, switches, spans, listing, near)
    unaccounted = set(raw_only)
    for row in pinned(w34 / 'generated/gaps.tsv', GAPS).splitlines()[1:]:
        if unaccounted:
            start, end = (int(field,16) for field in row.split(b'\t')[:2])
            unaccounted -= {pc for pc in unaccounted if start <= pc and pc+5 <= end}
    need(not unaccounted, 'raw transfer not in gap')
    edges = {o:graph(o, end, listing, rows, image) for o, end in spans.items()}
    cases = proof(image, rows, listing, edges, services, near, entries)
    result = dict(baseline=summary, held=cases, counter_grants=[], refused_controls=refused,
                  ordinary_callers={hex(o):list(map(hex,v)) for o,v in entries.items()},
                  unmatched_near_shapes={hex(pc):hex(near[pc]) for pc in sorted(raw_only)},
                  stopped_unowned='0x75fa36', issuer_stops=['0x74f6b6','0x74f471'],
                  scope='Static owner graphs; stopped-call continuations structural only. No provenance or outcome inferred.')
    if args.post:
        _, _, result['post'] = catalog(args.post, reference, layers + (LAYERS[-1],))
    print(json.dumps(result, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
