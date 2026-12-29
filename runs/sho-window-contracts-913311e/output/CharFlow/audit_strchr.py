"""One-shot evidence join, run from repo root with python -I -B. No code from inputs."""
import csv
import io
import json
import struct
import sys
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import strchr_flow as flow

EXPORT = Path('runs/sho-shutdown-913311e/export')
W18 = Path('runs/sho-lifetime-913311e')
PINS = {
    'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    EXPORT / 'functions.tsv': '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    EXPORT / 'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    EXPORT / 'indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    EXPORT / 'indexed/sho.text.jsonl.gz.tsv': flow.INDEX_SHA,
    W18 / 'INDEX.json': '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e',
    W18 / 'generated/sites.tsv': '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806',
}


def pinned(path):
    data = Path(path).read_bytes()
    flow.require(flow.digest(data) == PINS[path], f'input {path}')
    return data


def hits(image, needle):
    i = image.find(needle)
    while i >= 0:
        yield i
        i = image.find(needle, i + 1)


def slot_identity(image):
    # Pinned file. Check the section mapping used for each selected byte.
    u32 = lambda off: struct.unpack_from('<I', image, off)[0]
    pe = u32(0x3c)
    hdr = pe + 24
    flow.require(image[pe:pe + 4] == b'PE\0\0' and image[hdr:hdr + 2] == b'\x0b\x01'
                 and u32(hdr + 28) == flow.BASE, 'PE32 image')
    section = hdr + struct.unpack_from('<H', image, pe + 20)[0]
    for i, name in enumerate((b'.text', b'.rdata')):
        r = section + 40 * i
        flow.require(image[r:r + 8].rstrip(b'\0') == name and u32(r + 12) == u32(r + 20)
                     and u32(r + 8) <= u32(r + 16) and u32(r + 36) & 0xc0000000 == 0x40000000,
                     'section map or rights')
    lo, hi = u32(r + 12), u32(r + 12) + u32(r + 8)
    table, size = struct.unpack_from('<II', image, hdr + 104)
    cell = flow.SLOT - flow.BASE
    found = []
    for d in range(table, table + size, 20):
        ilt, _, _, dll, iat = struct.unpack_from('<5I', image, d)
        if not iat:
            break
        index = 0
        while u32(ilt + 4 * index):
            if iat + 4 * index == cell:
                lookup = ilt + 4 * index
                name = u32(lookup)
                flow.require(name == u32(cell) and all(lo <= a and a + n <= hi for a, n in
                             ((cell, 4), (lookup, 4), (dll, 12), (name, 9), (flow.LITERAL - flow.BASE, 11))),
                             'import cell map')
                label = (image[dll:image.index(0, dll)] + b'!' + image[name + 2:image.index(0, name + 2)]).decode('ascii')
                found.append(dict(descriptor=hex(d), ilt_cell=hex(lookup), index=index,
                                  iat=hex(flow.SLOT), name_rva=hex(name), label=label))
            index += 1
    flow.require(len(found) == 1 and found[0]['label'] == flow.IMPORT, 'unique import')
    return found[0]


def layout():
    ranges, thunks, by_home = [], set(), defaultdict(list)
    for row in csv.DictReader(io.StringIO(pinned(EXPORT / 'functions.tsv').decode('ascii')), delimiter='\t'):
        home = int(row['entry_va'], 16)
        if row['thunk'] == '1':
            thunks.add(home)
        for chunk in row['inclusive_ranges'].split(';'):
            lo, hi = [int(x, 16) for x in chunk.split('-')]
            ranges.append((lo, hi + 1, home))
            by_home[home].append((lo, hi + 1))
    ranges.sort()
    starts = [r[0] for r in ranges]

    def owner(pc):
        i = bisect_right(starts, pc) - 1
        return ranges[i][2] if i >= 0 and pc < ranges[i][1] else None

    return owner, thunks, by_home


def sites(owner):
    refs, arrivals, intra, stops = {}, [], [], {}
    data = pinned(W18 / 'generated/sites.tsv')
    for line in io.BytesIO(data):
        if not any(s in line for s in (b'!strchr', b'0x623', b'0x624', b'0x88f1')):
            continue
        addr, _, _, home, form, kind, dst, reason = line.decode('ascii').rstrip('\r\n').split('\t')
        pc = int(addr, 16)
        if '!strchr' in reason:
            flow.require(kind == 'stop' and int(home, 16) == owner(pc), 'import sites join')
            refs[pc] = form
        if flow.ENTRY <= pc < flow.END and kind == 'stop':
            stops[pc] = reason
        if not dst:
            continue
        target = int(dst, 16)
        if target == flow.ENTRY:
            flow.require(form == 'CALL' and kind == 'call', 'non-call arrival')
            arrivals.append(addr)
        if flow.ENTRY < target < flow.END or flow.PARENT < target < flow.PARENT + 37:
            flow.require(owner(pc) == owner(target) and form != 'CALL', 'external interior edge')
            intra.append((addr, dst))
    flow.require(len(arrivals) == 30 and len(refs) == 37 and len(set(arrivals)) == 30, 'global census')
    return refs, arrivals, intra, stops


def overlaps(node, reg):
    return node and node[0] == 'register' and node[1] < reg + 4 and node[1] + node[2] > reg


def events(rows, start, reg, home, owner):
    """May-reach syntax only, allowing structural fallthrough even past STOPs.

    No assumption that any call returns or preserves this register. Classify
    unreviewed calls and reads separately; a nonvolatile ABI is not a proof.
    """
    todo = [start + rows[start][0][1]]
    seen, out = set(), defaultdict(list)
    while todo:
        pc = todo.pop()
        if pc in seen:
            continue
        seen.add(pc)
        if pc not in rows or owner(pc) != home:
            out['leaves_owner'].append(pc)
            continue
        row, code, widths, _ = rows[pc]
        _, n, form, ops = row
        if rows[pc][:3] == flow.call_record(pc, reg):
            out['calls'].append(pc)
        elif form == 'CALL':
            out['other_calls'].append(pc)
        killed = False
        if form != 'CALL' or pc not in out['calls']:
            for op, dest, args in ops:
                full = dest == ['register', reg, 4]
                self_xor = full and op == 'INT_XOR' and args == [dest, dest]
                if not self_xor and any(overlaps(src, reg) for src in args):
                    out['other_reads'].append(pc)
                if overlaps(dest, reg):
                    out['full_writes' if full else 'partial_writes'].append(pc)
                    killed = full
                    if full:
                        break
        if killed:
            continue
        if form == 'CALL' and reg in (0, 4, 8):
            out['volatile_boundary'].append(pc)
            continue
        fall = True
        for op, _, args in ops:
            if op in ('BRANCH', 'CBRANCH') and args[0][0] == 'ram':
                todo.append(args[0][1])
                fall = op != 'BRANCH'
            elif op in ('BRANCHIND', 'RETURN', 'CALLOTHER'):
                out['unresolved_exit'].append(pc)
                fall = False
        if fall:
            todo.append(pc + n)
    return {k: [hex(p) for p in sorted(set(v))] for k, v in sorted(out.items()) if v}


def record(item):
    row, code, widths, pos = item
    return dict(pc=hex(row[0]), code=code, mnemonic=row[2], ir=row[3], selectors=widths,
                selector_offset=pos if widths else None)


def audit():
    image = pinned(next(iter(PINS)))
    for suffix in ('', '.widths'):
        pinned(EXPORT / ('indexed/sho.text.jsonl.gz' + suffix))
    pinned(W18 / 'INDEX.json')
    identity = slot_identity(image)
    owner, thunks, by_home = layout()
    refs, arrivals, intra, stops = sites(owner)
    ptrs = list(hits(image, struct.pack('<I', flow.SLOT)))
    flow.require(ptrs == [pc - flow.BASE + 2 for pc in refs], 'raw slot pointer census')
    words = [off - 2 for off in hits(image, b'\x62\x00') if off >= 2 and
             flow.ENTRY <= int.from_bytes(image[off - 2:off + 2], 'little') < flow.END]
    flow.require(not words, 'raw owner pointer')
    rows = flow.review(EXPORT, image, owner, thunks, {flow.SLOT: identity['label']}, set())
    homes = {owner(pc) for pc, form in refs.items() if form == 'MOV'}
    spans = [span for home in homes for span in by_home[home]]
    spans.extend((pc, pc + 6) for pc, form in refs.items() if form == 'CALL')
    all_rows = flow.selected_rows(EXPORT, image, spans)
    loads, direct = [], []
    for pc, form in refs.items():
        row, code, widths, pos = all_rows[pc]
        if form == 'CALL':
            flow.require(code == 'ff15b0468a00' and widths == [8] and row[3][0][2] == [['ram', flow.SLOT, 4]],
                         'direct slot form')
            direct.append(hex(pc))
            continue
        reg = row[3][0][1][1]
        flow.require(row[3] == [['COPY', ['register', reg, 4], [['ram', flow.SLOT, 4]]]] and
                     code == bytes((0x8b, 5 | (reg // 4) << 3)).hex() + 'b0468a00' and not widths, 'load form')
        facts = events(all_rows, pc, reg, owner(pc), owner)
        loads.append(dict(pc=hex(pc), owner=hex(owner(pc)), reg=reg, code=code, events=facts))
    root = next(r for r in loads if r['pc'] == hex(flow.LOAD))['events']
    flow.require(root['calls'] == [hex(flow.FIRST), hex(flow.SECOND)] and root['full_writes'] == [hex(flow.KILL)]
                 and set(root) == {'calls', 'full_writes', 'other_calls'}, 'target register closure')
    flow.require(stops[flow.SECOND] == 'not-near-direct-call' and stops[0x623e6a].startswith('import:MSVCP80.dll!'),
                 'held loop boundary')
    return dict(input_sha256={str(p): d for p, d in PINS.items()}, import_cell=identity,
                owner_raw_sha256=flow.digest(image[flow.ENTRY - flow.BASE:flow.END - flow.BASE]),
                origin=dict(caller='0x88f112', resume='0x88f117', literal=hex(flow.LITERAL), bytes=11,
                            sha256=flow.LITERAL_SHA, mandatory_prior_call='0x88f10c'),
                candidate=['0x623e3e', '0x623e4f'], conditional_on='sealed identity, live matching direct frame, authenticated literal, normal checked service ABI',
                held_second=hex(flow.SECOND), w18_stops={hex(pc): v for pc, v in stops.items()},
                owner_pointer_hits=words, direct_arrivals=arrivals, internal_edges=intra,
                direct_slot_calls=direct, load_census=loads,
                census_scope='May-reach syntactic references only, including stopped fallthroughs. No return or preservation implied.',
                witnesses=[record(r) for pc, r in sorted(rows.items()) if pc <= flow.KILL or flow.PARENT <= pc <= 0x88f112])


if __name__ == '__main__':
    result = audit()
    raw = (json.dumps(result, separators=(',', ':'), sort_keys=True) + '\n').encode('ascii')
    Path(__file__).with_name('flow.json').write_bytes(raw)
    print('flow.json', len(raw), flow.digest(raw))
    print('direct', len(result['direct_slot_calls']), 'loads', len(result['load_census']))
    for row in result['load_census']:
        print(row['pc'], row['reg'], row['events'])
