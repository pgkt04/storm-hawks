"""Read-only W31 root/site survey. No DLLs or lifting. --emit replaces own evidence only."""
import argparse
from collections import Counter, defaultdict
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import pack, unpack_from
from typing import NamedTuple

PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'index': '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10',
    'catalog': '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6',
    'sites': 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1',
    'roots': '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16',
    'owners': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'typed': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
}
BASE = 0x400000
START, END = 0x8a4a48, 0x8a68d0
DATA, ZERO, LAST = 0xa0d000, 0xa54000, 0xa74b24
LITERAL, DEFAULT, DTOR, GET = 0x8a4334, 0x8a43b0, 0x8a4338, 0x8a4354
TYPE = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
CPP = 'MSVCP80.dll!'
IMPORTS = {
    LITERAL: CPP + '??0' + TYPE + 'QAE@PBD@Z', DEFAULT: CPP + '??0' + TYPE + 'QAE@XZ',
    DTOR: CPP + '??1' + TYPE + 'QAE@XZ', GET: CPP + '?c_str@' + TYPE + 'QBEPBDXZ',
    0x8a4538: 'MSVCR80.dll!_initterm', 0x8a4564: 'MSVCR80.dll!_decode_pointer',
    0x8a40f4: 'KERNEL32.dll!WaitForSingleObject',
}


def check(ok, label):
    if not ok:
        raise ValueError(label)


def inputs(root):
    b = root / 'runs/sho-mutex-issuance-913311e'
    e = root / 'runs/sho-script-owners-913311e/export'
    files = dict(image=root / 'Storm Hawks Sky Race/dev/game/sho.exe', index=b / 'INDEX.json',
                 catalog=b / 'generated/generated.json', sites=b / 'generated/sites.tsv',
                 roots=b / 'checks/constructors.tsv', owners=e / 'functions.tsv',
                 typed=e / 'indexed/sho.text.jsonl.gz')
    for key, path in files.items():
        h = sha256()
        with path.open('rb') as source:
            for chunk in iter(lambda: source.read(1048576), b''):
                h.update(chunk)
        check(h.hexdigest() == PINS[key], f'{key} digest')
    index = json.loads(files['index'].read_bytes())
    catalog = json.loads(files['catalog'].read_bytes())['files']
    check(index['input_sha256'] == PINS['image'] and
          index['integrity']['generated/generated.json'] == PINS['catalog'] and
          index['integrity']['generated/sites.tsv'] == catalog['sites.tsv'] == PINS['sites'], 'seal')
    return files


def storage(at, size=28):
    check(at % 4 == 0 and DATA <= at and at + size <= LAST, 'bad .data extent')
    if at >= ZERO:
        return 'virtual-zero'
    check(at + size <= ZERO, 'mixed backing')
    return 'raw-zero'


def literal(data, start, limit):
    check(0 <= start < limit <= len(data), 'source outside .rdata')
    end = data.find(b'\0', start, limit)
    check(end >= start, 'unterminated')
    return end - start


class Image:
    def __init__(self, image):
        self.raw = image
        pe = unpack_from('<I', image, 60)[0]
        check(image[pe:pe+6] == b'PE\0\0L\x01' and unpack_from('<H', image, pe+20)[0] == 224
              and unpack_from('<H', image, pe+24)[0] == 267 and
              unpack_from('<I', image, pe+52)[0] == BASE, 'PE32 i386')
        self.ranges = []
        for i, (name, rights) in enumerate([(b'.text', 0x60000020), (b'.rdata', 0x40000040),
                                              (b'.data', 0xc0000040)]):
            sec, n, va, raw, off, flags = unpack_from('<8s4I12xI', image, pe+248+40*i)
            check(sec.rstrip(b'\0') == name and flags == rights and va == off, 'PE section')
            self.ranges.append((BASE+va, BASE+va+min(raw, n)))
        check((BASE+va, BASE+va+raw, BASE+va+n) == (DATA, ZERO, LAST), '.data')
        self.lo, self.hi = self.ranges[1]
        desc, size = unpack_from('<II', image, pe+128)
        iat, span = unpack_from('<II', image, pe+216)
        self.imports = {}
        for pos in range(desc, desc+size, 20):
            lookup, _, _, name, slots = unpack_from('<5I', image, pos)
            if not name:
                break
            dll = self.ascii(BASE+name)
            while True:
                rva = self.u(BASE+lookup)
                if not rva:
                    break
                check(iat <= slots < iat+span and BASE+slots not in self.imports, 'IAT range')
                if rva < 0x80000000:
                    self.imports[BASE+slots] = dll + '!' + self.ascii(BASE+rva+2)
                slots += 4
                lookup += 4
        for slot, value in IMPORTS.items():
            check(self.imports[slot] == value, f'import {slot:x}')

    def ascii(self, p):
        n = literal(self.raw, p-BASE, self.hi-BASE)
        check(p >= self.lo, 'import name')
        return self.get(p, n).decode('ascii')

    def get(self, p, n):
        check(any(a <= p and p+n <= z for a, z in self.ranges), f'file extent {p:x}')
        return self.raw[p-BASE:p-BASE+n]

    def u(self, p):
        return unpack_from('<I', self.get(p, 4))[0]


class Site(NamedTuple):
    pc: int
    size: int
    owner: int
    op: str
    kind: str
    target: int
    reason: str


def table(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def typed(path):
    # Direct literal addresses and absolute RAM only. No indirect address inference.
    result = {}
    with gzip.open(path, 'rb') as f:
        for line in f:
            if b',108' not in line and b',109' not in line:
                continue
            pc, n, op, ops = json.loads(line)
            hits = set()
            for _, out, args in ops:
                for role, nodes in [('out', (out,)), ('in', args)]:
                    for node in nodes:
                        if node and node[0] in ('const', 'ram') and 0xa53e00 <= node[1] < LAST:
                            hits.add((node[1], node[0], node[2], role))
            if hits:
                result[pc] = (n, op, sorted(hits))
    return result


TRACE = {0x694ce9, 0x69572e, 0x694bed, 0x694c8c, 0x69557c, 0x4014b0, 0x42b310,
         0x7b2d10, 0x402a20, 0x406d20, 0x406c90, 0x405ce0, 0x7b22e0, 0x405370, 0x520c80}


def select(path, owners, refs):
    keep = {hex(x) for x in owners}
    keys = {hex(x) for x in refs}
    sites, bodies = {}, defaultdict(list)
    with path.open(encoding='ascii') as f:
        check(next(f).split() == 'va size ops owner mnemonic kind target reason'.split(), 'sites header')
        for line in f:
            pc, n, _, owner, op, kind, target, reason = line.rstrip('\n').split('\t')
            if owner not in keep and pc not in keys:
                continue
            row = Site(int(pc, 16), int(n), int(owner or '0', 16), op, kind, int(target or '0', 16), reason)
            sites[row.pc] = row
            bodies[row.owner].append(row)
    for pc, (n, op, _) in refs.items():
        check((sites[pc].size, sites[pc].op) == (n, op), f'listing {pc:x}')
    return sites, bodies


def whole(owner, rows, size, functions):
    check(functions[owner]['inclusive_ranges'] == f'{owner:08x}-{owner+size-1:08x}' and
          functions[owner]['thunk'] == '0', f'body bounds {owner:x}')
    cursor = owner
    for r in rows:
        check(r.owner == owner and cursor == r.pc, 'site owner or gap')
        cursor += r.size
    check(cursor == owner+size, 'body size')


def shape(rows, has_arg):
    expected = ([('PUSH', 5, 'native')] if has_arg else []) + [
        ('MOV', 5, 'native'), ('CALL', 6, 'stop'), ('PUSH', 5, 'native'),
        ('CALL', 5, 'call'), ('POP', 1, 'native'), ('RET', 1, 'ret')]
    return [(r.op, r.size, r.kind) for r in rows] == expected


def pair(im, rows, bodies, functions, record):
    arg = len(rows) == 7
    pc = rows[-5].pc
    owner = int(record['root'], 16)
    whole(owner, rows, 28 if arg else 23, functions)
    slot = LITERAL if arg else DEFAULT
    reason = 'import:' + IMPORTS[slot]
    check(rows[-5].reason == reason and rows[-3].target == 0x694c8c, 'ctor / registration')
    check(record['first_effect'] == reason and record['first_site'] == hex(pc) and
          record['class'] == 'blocked-certain' and record['first_owner'] == hex(owner) and
          record['depth'] == '0', 'W31 gate')
    obj, exit_pc, reg = im.u(pc-4), im.u(pc+7), pc+11
    addr = pack('<I', obj)
    check(im.get(pc-5, 23) == b'\xb9' + addr + b'\xff\x15' + pack('<I', slot) +
          b'\x68' + pack('<I', exit_pc) + b'\xe8' + pack('<i', 0x694c8c-reg-5) + b'\x59\xc3',
          'ctor sequence')
    exit_rows = bodies[exit_pc]
    whole(exit_pc, exit_rows, 11, functions)
    check([(r.op, r.size, r.kind, r.reason) for r in exit_rows] ==
          [('MOV', 5, 'native', ''), ('JMP', 6, 'stop', 'indirect-or-local-branch')] and
          im.get(exit_pc, 11) == b'\xb9' + addr + b'\xff\x25' + pack('<I', DTOR), 'same-object dtor')
    if storage(obj) == 'raw-zero':
        check(im.get(obj, 28) == bytes(28), 'nonzero .data')
    source, length = None, 0
    if arg:
        source = im.u(owner+1)
        check(im.get(owner, 1) == b'\x68' and im.lo <= source < im.hi, 'literal source')
        length = literal(im.raw, source-BASE, im.hi-BASE)
    return pc, owner, slot, obj, source, length, exit_pc, reg


def survey(im, files, refs):
    records = list(table(files['roots']))
    slots = [(i, va, im.u(va)) for i, va in enumerate(range(START, END, 4)) if im.u(va)]
    check(im.u(END) == 0 and len(slots) == len(records) == 1301, 'dispatch table')
    functions = {int(r['entry_va'], 16):r for r in table(files['owners'])}
    roots = {root for _, _, root in slots}
    exits = {o for o, f in functions.items() if f['body_byte_count'] == '11'}
    sites, bodies = select(files['sites'], TRACE | roots | exits, refs)
    matched, rejected, indices = [], [], {}
    prefix = 'import:' + CPP + '??0' + TYPE
    for (index, va, owner), r in zip(slots, records):
        check((str(index), hex(va), hex(owner)) == (r['slot_index'], r['slot_va'], r['root']), 'root order')
        rows = bodies[owner]
        check(sites[owner].owner == owner, 'missing root')
        calls = [x for x in rows if x.reason.startswith(prefix)]
        if shape(rows, True) or shape(rows, False):
            if rows[-5].reason in ('import:'+IMPORTS[LITERAL], 'import:'+IMPORTS[DEFAULT]):
                matched.append(pair(im, rows, bodies, functions, r))
                indices[owner] = index
                continue
        why = ('other-direct-ctor-shape' if calls else 'inner-ctor-first' if
               r['first_effect'].startswith(prefix) else 'no-direct-ctor')
        rejected.append((index, va, owner, why, ','.join(hex(x.pc) for x in calls),
                         r['class'], r['first_site'], r['first_effect']))
    check(len(matched) == len(indices) == len({x[6] for x in matched}) == 47, 'root and exit count')
    return sorted(matched), rejected, indices, sites


def spans(bases):
    area = {}
    for base in bases:
        for va in range(base, base+28):
            check(va not in area, 'overlapping nominal objects')
            area[va] = base
    return area


def references(im, refs, sites, matches):
    bases = [x[3] for x in matches]
    area = spans(bases)
    nearby = defaultdict(list)
    for base in bases:
        for va in range(base-27, base+55):
            nearby[va].append(base)
    direct, neighbors, seen, counts = [], [], set(), defaultdict(Counter)
    roles = {x[0]-5:'ctor-this' for x in matches} | {x[6]:'exit-this' for x in matches}
    for pc, (n, op, hits) in refs.items():
        for va, kind, width, role in hits:
            if va not in nearby:
                continue
            r = sites[pc]
            raw = im.get(pc, n)
            if kind == 'ram':
                check(area.get(va) == area.get(va+width-1), 'direct access straddles extent')
            for base in nearby[va]:
                if area.get(va) != base:
                    neighbors.append((base, va, str(va-base), pc, r.owner or None, op, kind, width, role, raw.hex()))
            if va not in area:
                continue
            base = area[va]
            check(width == 4 and role == 'in', 'unexpected direct effect')
            if kind == 'ram':
                check(op == 'CMP' and va-base == 20 and raw[:2] in (b'\x39\x2d', b'\x83\x3d'), 'field read')
                label = 'cmp+20'
            else:
                check(va == base and raw[0] in (0x68, 0xb8, 0xb9), 'address form')
                label = roles.get(pc, {0x68:'push', 0xb8:'eax-escape', 0xb9:'ecx'}[raw[0]])
                if label == 'eax-escape':
                    check(not r.owner and im.get(pc+5, 1) == b'\xc3', 'unowned address return')
            offset = raw.index(pack('<I', va))
            seen.add((pc+offset, va))
            counts[base][label] += 1
            direct.append((base, pc, r.owner or None, label, va, op, kind, width, role, raw.hex()))
    # All unaligned raw dwords inside the three mapped file ranges, including unsited bytes.
    raw_hits = set()
    for first, last in im.ranges:
        for m in re.compile(rb'[\xa5-\xa7]\x00').finditer(im.raw, first-BASE+2, last-BASE):
            pos = m.start()-2
            va = unpack_from('<I', im.raw, pos)[0]
            if va in area:
                raw_hits.add((pos+BASE, va))
    check(seen == raw_hits and len(direct) == len(raw_hits) == 218, 'unjoined absolute dwords')
    for base in bases:
        check(counts[base]['ctor-this'] == counts[base]['exit-this'] == 1, 'unmatched address pair')
    return direct, sorted(neighbors), counts


def reaches(sites, owner, goal, blocked):
    # Intraprocedural direct edges. Even stopped instructions may continue except the tested cut.
    todo, visited = [owner], set()
    while todo:
        pc = todo.pop()
        if pc == blocked or pc in visited:
            continue
        visited.add(pc)
        r = sites[pc]
        check(r.owner == owner, 'external direct edge')
        if pc == goal:
            return True
        if r.op == 'RET':
            continue
        if r.kind == 'branch':
            check(r.target, 'missing branch')
            todo.append(r.target)
            if r.op == 'JMP':
                continue
        check(r.op != 'JMP', 'unknown transfer')
        todo.append(pc+r.size)
    return False


def early(im, sites, matches, indices):
    by_index = {indices[r[1]]:r for r in matches}
    for index, obj, content in [(2, 0xa53ed4, b'bigworld.xml'), (27, 0xa540fc, b'resources.xml')]:
        _, _, _, base, src, n, _, _ = by_index[index]
        check(base == obj and n == len(content) and im.get(src, n+1) == content+b'\0', 'named literal')
    check(by_index[3][3:5] == (0xa53ef4, None), 'default sibling')
    check(im.u(START+4) == 0x694c9e and im.u(0x694d98) == END and im.u(0x694d9d) == START,
          'table arguments')
    check(sites[0x694da1].reason == 'offline:crt.constructor_dispatch' and
          sites[0x694da1].target == 0x69572e and im.get(0x69572e, 6) == b'\xff\x25\x38\x45\x8a\0',
          'dispatch hold')
    check(sites[0x694bff].reason == 'import-value:'+IMPORTS[0x8a4564] and
          sites[0x405d1a].reason == 'import:'+IMPORTS[0x8a40f4] and
          sites[0x401540].reason == 'import-value:USER32.dll!GetSystemMetrics', 'earlier holds')
    for pc in (0x7b230c, 0x42b6a7):
        check(sites[pc].reason == 'import:'+IMPORTS[GET], 'getter remains denied')
    for pc, obj in [(0x4015ee, 0xa53ed4), (0x4054ab, 0xa53ef4), (0x42b3f2, 0xa540fc)]:
        check(im.get(pc, 5) == b'\x68'+pack('<I', obj), 'argument address')
    for pc, target in [(0x694ca3, 0x694c8c), (0x694c90, 0x694bed), (0x401600, 0x42b310),
                       (0x42b3f7, 0x7b2d10), (0x7b2d43, 0x402a20), (0x402a58, 0x406d20),
                       (0x406d3b, 0x405ce0), (0x42b4e3, 0x7b22e0), (0x7b2318, 0x520c80)]:
        check(sites[pc].kind == 'call' and sites[pc].target == target and
              im.get(pc, 5) == b'\xe8' + pack('<i', target-pc-5), 'direct call')
    # Each listed prefix is straight-line, allowing calls/services to return, never skipping a stop.
    for entry, last in [(0x694c9e, 0x694ca3), (0x694c8c, 0x694c90), (0x694bed, 0x694bff),
                        (0x42b310, 0x42b3f7), (0x7b2d10, 0x7b2d43), (0x402a20, 0x402a58),
                        (0x406d20, 0x406d3b), (0x405ce0, 0x405d1a), (0x7b22e0, 0x7b230c)]:
        pc = entry
        while pc < last:
            r = sites[pc]
            check(r.owner == entry and r.kind in ('native', 'call', 'service'), 'nonlinear prefix')
            pc += r.size
        check(pc == last and sites[last].owner == entry, 'prefix end')
    for owner, goal, cut in [(0x4014b0, 0x4015ee, 0x401540), (0x405370, 0x4054ab, 0x4053c2),
                             (0x42b310, 0x42b4d4, 0x42b3f7), (0x42b310, 0x42b6a7, 0x42b4e3)]:
        check(reaches(sites, owner, goal, None) and not reaches(sites, owner, goal, cut), 'cut failed')
    windows = [
        (0x694d97, 0x694da1), (0x69572e, 0x69572e), (0x694c9e, 0x694ca3), (0x694c8c, 0x694c9d),
        (0x694bed, 0x694bff), (0x401540, 0x401540), (0x4015b4, 0x401600),
        (0x42b310, 0x42b401), (0x7b2d10, 0x7b2d53), (0x402a20, 0x402a5d),
        (0x406d20, 0x406d44), (0x406cd0, 0x406cd4), (0x405ce0, 0x405d35), (0x405db2, 0x405db2),
        (0x42b4ae, 0x42b532), (0x42b6a2, 0x42b6b8), (0x7b22e0, 0x7b2322), (0x7b241a, 0x7b241a),
        (0x520c80, 0x520c80), (0x4053c2, 0x4053c2), (0x4054a6, 0x4054d0)]
    result = []
    for first, last in windows:
        pc = first
        while pc <= last:
            r = sites[pc]
            check(r.owner == sites[first].owner, 'window owner')
            raw = im.get(pc, r.size)
            if raw[:2] in (b'\xff\x15', b'\xff\x25'):
                name = im.imports[im.u(pc+2)]
                if r.kind == 'stop' and r.op == 'CALL':
                    check(r.reason == 'import:'+name, 'import edge')
            else:
                name = ''
            result.append((pc, r.owner, raw.hex(), r.op, r.kind, r.target or None, r.reason, name))
            pc += r.size
        check(pc == last+sites[last].size, 'window end')
    return result


def tsv(header, data):
    def field(x):
        return '' if x is None else hex(x) if isinstance(x, int) else x
    return ('\t'.join(header.split())+'\n'+''.join('\t'.join(map(field, row))+'\n' for row in data)).encode('ascii')


def report(root):
    files = inputs(root)
    im = Image(files['image'].read_bytes())
    refs = typed(files['typed'])
    matches, rejected, indices, sites = survey(im, files, refs)
    direct, nearby, counts = references(im, refs, sites, matches)
    trace = early(im, sites, matches, indices)
    details = []
    for pc, owner, slot, obj, src, n, exit_pc, reg in matches:
        kind = 'default' if src is None else 'long-source' if n >= 16 else 'short-source'
        index = indices[owner]
        details.append((index, START+4*index, pc, obj, obj+28, storage(obj), kind,
                        counts[obj].total(), counts[obj]['eax-escape'], counts[obj]['cmp+20'],
                        im.get(owner, reg+7-owner).hex(), im.get(exit_pc, 11).hex(), 'HOLD'))
    tables = {
        'globals.tsv': tsv('pc owner slot object source length exit registration', matches),
        'rejects.tsv': tsv('index table root exclusion direct_calls w31_class first_site first_effect', rejected),
        'proofs.tsv': tsv('index table pc object end backing source_class refs escapes cmp20 root_bytes exit_bytes policy', details),
        'imports.tsv': tsv('slot decorated', sorted(IMPORTS.items())),
        'operands.tsv': tsv('object pc owner use va op space width role bytes', direct),
        'neighbors.tsv': tsv('object va delta pc owner op space width role bytes', nearby),
        'early.tsv': tsv('pc owner bytes op kind target reason direct_import', trace),
    }
    check(sha256(tables['globals.tsv']).hexdigest() ==
          '997e8f372f68f9c4d909e1803cf54fa4d2307c89b9fab8fc89da06a701c5c58a', 'paired census')
    summary = dict(pins=PINS, evidence_sha256={k:sha256(v).hexdigest() for k,v in tables.items()},
                   bodies=len(matches), rejects=Counter(x[3] for x in rejected),
                   sources=Counter(x[6] for x in details), backing=Counter(x[5] for x in details),
                   empty_literals=sum(x[4] is not None and not x[5] for x in matches),
                   direct=Counter(x[3] for x in direct), nearby_rows=len(nearby),
                   adjacent_pairs=sum(x[3]+28 in counts for x in matches), authorized=False)
    tables['evidence.json'] = (json.dumps(summary, indent=2, sort_keys=True)+'\n').encode('ascii')
    return tables


def controls():
    # Synthetic static descriptors only; no running or interpreting guest bytes.
    check(literal(b'x\0z', 1, 2) == 0 and literal(b'ab\0', 0, 3) == 2, 'NUL at boundary')
    check(storage(ZERO-28) == 'raw-zero' and storage(ZERO) == 'virtual-zero', 'backing boundary')
    check(len(spans([100,128])) == 56, 'adjacent extents')
    for fn, args in [(literal, (b'ab\0', 0, 2)), (literal, (b'a\0', -1, 2)),
                     (storage, (ZERO-4,)), (storage, (ZERO+1,)), (storage, (LAST-24,)),
                     (spans, ([104, 128],))]:
        try:
            fn(*args)
        except ValueError:
            continue
        raise ValueError('negative control accepted')
    body = [Site(11,5,11,'MOV','native',0,''), Site(16,6,11,'CALL','stop',0,'hold'),
            Site(22,5,11,'PUSH','native',0,''), Site(27,5,11,'CALL','call',73,''),
            Site(32,1,11,'POP','native',0,''), Site(33,1,11,'RET','ret',0,'')]
    check(shape(body, False) and not shape(body, True), 'overload confusion')
    check(not shape(body[:1]+[body[1]._replace(kind='service')]+body[2:], False), 'unexpected activation')
    check(not shape(body[:-2]+body[-1:], False), 'missing cleanup')
    check(not shape(body+[body[-1]], False), 'unexpected tail')
    graph = {1:Site(1,1,1,'JZ','branch',4,''), 2:Site(2,1,1,'CALL','stop',0,'hold'),
             3:Site(3,1,1,'RET','ret',0,''), 4:Site(4,1,1,'JMP','branch',2,'')}
    check(reaches(graph,1,3,None) and not reaches(graph,1,3,2), 'required edge')
    graph[4] = graph[4]._replace(target=3)
    check(reaches(graph,1,3,2), 'alternate entry')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--baseline', type=Path)
    parser.add_argument('--baseline-sha', default=PINS['sites'])
    parser.add_argument('--baseline-catalog-sha', default=PINS['catalog'])
    parser.add_argument('--emit', action='store_true')
    args = parser.parse_args()
    baseline = args.root / 'runs/sho-mutex-issuance-913311e/generated'
    check((args.baseline is None or args.baseline.resolve() == baseline.resolve()) and
          args.baseline_sha == PINS['sites'] and args.baseline_catalog_sha == PINS['catalog'], 'W31 only')
    controls()
    evidence = report(args.root)
    for name, contents in evidence.items():
        path = Path(__file__).with_name(name)
        if args.emit:
            path.write_bytes(contents)
        else:
            check(path.read_bytes() == contents, 'evidence mismatch: '+name)
    print(evidence['evidence.json'].decode('ascii'))
