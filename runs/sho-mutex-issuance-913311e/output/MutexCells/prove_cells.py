"""Static PE, W22 IR and selected baseline ledger joins only. No guest evaluation."""
import argparse
from bisect import bisect_right
from collections import Counter
import csv
import gzip
from hashlib import file_digest, sha256
import json
from pathlib import Path
import re
import struct
import sys

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W29 = 'runs/sho-numeric-abi-913311e'
W22 = 'runs/sho-script-owners-913311e/export'
SITES = '399daf68fc1c7c8110b3120f9edf27bd8423d8f3d0a6bb98172dc4b9e2ae8bbb'
CATALOG = 'd489b379ce00546dae3168bddfa6fcdd0e27c126bc54d7993a03823d9332548d'
W30_SITES = 'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380'
W30_CATALOG = 'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11'
# These non-root register-value roles stay blocked; they never become callers.
ALIASES = ((0x5b62a0,0x5b631f,0x5b6331,0x5b6391), (0x5bf4a0,0x5bf50a,0x5bf513,0x5bf564))
PINS = {'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
        'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        'indexed/sho.text.jsonl.gz.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
        'indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'}
CREATE, CLOSE, REGISTER = 0x8a40fc, 0x8a40f8, 0x694c8c
SERVICE = 'mutex_create'
CREATE_NAME, CLOSE_NAME = 'KERNEL32.dll!CreateMutexA', 'KERNEL32.dll!CloseHandle'
HEADER = 'pc owner resume slot service save cell registration exit close'.split()


def check(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(path, expected):
    data = path.read_bytes()
    check(sha256(data).hexdigest() == expected, f'wrong input: {path}')
    return data


def verify_file(path, expected):
    with path.open('rb') as source:
        check(file_digest(source, 'sha256').hexdigest() == expected, f'wrong input: {path}')


def word(value):
    return struct.pack('<I', value)


class PE:
    def __init__(self, data):
        self.data = data
        self.sections = {}
        hdr, = struct.unpack_from('<I', data, 60)
        n, opt_size = struct.unpack_from('<H12xH', data, hdr+6)
        opt = hdr+24
        check(data[hdr:hdr+4] == b'PE\0\0' and struct.unpack_from('<H', data, opt) == (0x10b,)
              and struct.unpack_from('<I', data, opt+28) == (BASE,), 'PE32')
        for i in range(n):
            name, length, rva, raw_size, off, flags = struct.unpack_from('<8sIIII12xI', data, opt+opt_size+i*40)
            self.sections[name.rstrip(b'\0')] = BASE+rva, length, raw_size, off, flags
        imports, size = struct.unpack_from('<II', data, opt+104)
        self.imports = {}
        for pos in range(BASE+imports, BASE+imports+size-19, 20):
            oft, _, _, module, iat = struct.unpack('<5I', self.read(pos, 20))
            if not (oft or module or iat):
                break
            name = self.string(BASE+module)
            index = 0
            while True:
                ent, = struct.unpack('<I', self.read(BASE+(oft or iat)+4*index, 4))
                if not ent:
                    break
                if not ent & 0x80000000:
                    self.imports[BASE+iat+4*index] = name + '!' + self.string(BASE+ent+2)
                index += 1

    def read(self, va, count):
        for base, length, raw_size, off, _ in self.sections.values():
            delta = va-base
            if 0 <= delta and delta+count <= min(length, raw_size):
                return self.data[off+delta:off+delta+count]
        raise ValueError(f'not a disk-backed VA: {va:#x}')

    def string(self, va):
        for base, size, raw_size, off, _ in self.sections.values():
            delta = va-base
            if 0 <= delta < min(size, raw_size):
                start = off+delta
                return self.data[start:self.data.index(b'\0', start, off+min(size, raw_size))].decode('ascii')
        raise ValueError('invalid PE string address')


class Layout:
    def __init__(self, data):
        self.rows, self.thunks = {}, set()
        intervals = []
        for r in csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t'):
            owner = int(r['entry_va'], 16)
            self.rows[owner] = r
            if r['thunk'] == '1':
                self.thunks.add(owner)
            for interval in r['inclusive_ranges'].split(';'):
                first, last = (int(v, 16) for v in interval.split('-'))
                intervals.append((first, last+1, owner))
        self.intervals = sorted(intervals)
        self.starts = [s for s, _, _ in self.intervals]
        check(all(left[1] <= right[0] for left, right in zip(self.intervals, self.intervals[1:])), 'overlapping layout')

    def owner(self, va):
        i = bisect_right(self.starts, va)-1
        return self.intervals[i][2] if i >= 0 and va < self.intervals[i][1] else 0

    def end(self, va):
        check(va not in self.thunks and va in self.rows and self.owner(va) == va, 'nonordinary owner')
        lo, hi = (int(s, 16) for s in self.rows[va]['inclusive_ranges'].split('-'))
        check(lo == va and hi+1-lo == int(self.rows[va]['body_byte_count']), 'noncontiguous witness')
        return hi+1


class Listing:
    def __init__(self, export):
        self.source = export / 'indexed/sho.text.jsonl.gz'
        self.members = {int(r['band_va'], 16): r for r in csv.DictReader(
            self.source.with_suffix('.gz.tsv').read_text('ascii').splitlines(), delimiter='\t')}
        self.widths = self.source.with_suffix('.gz.widths').read_bytes()
        self.cache = {}

    def band(self, va):
        band = va & ~65535
        if band not in self.cache:
            meta = self.members[band]
            with self.source.open('rb') as f:
                f.seek(int(meta['file_offset']))
                self.cache[band] = gzip.decompress(f.read(int(meta['compressed_bytes'])))
        return self.cache[band]

    def body(self, va, end):
        d = self.band(va)
        first = b'['+str(va).encode()+b','
        start = 0 if d.startswith(first) else d.index(b'\n'+first)+1
        w = int(self.members[va & ~65535]['widths_offset']) + d.count(b'["space",', 0, start)
        pc = va
        rows = []
        while pc < end:
            stop = d.index(b'\n', start)+1
            row = json.loads(d[start:stop])
            check(row[0] == pc and row[1] > 0, 'wrong instruction boundary')
            width = d.count(b'["space",', start, stop)
            rows.append((row, self.widths[w:w+width]))
            start, w, pc = stop, w+width, pc+row[1]
        check(pc == end, 'row crosses owner')
        return rows


ESP, EAX = ['register', 16, 4], ['register', 0, 4]
RAM = ['space', 'ram', 0]
DOWN = ['INT_SUB', ESP, [ESP, ['const', 4, 4]]]


def push(record, size, src, tmp_id):
    row, widths = record
    t = ['unique', tmp_id, 4]
    return (row[1:] == [size, 'PUSH', [['COPY', t, [src]], DOWN, ['STORE', None, [RAM, ESP, t]]]] and
            widths == b'\x08')


def call_shape(record, dest, indirect):
    row, widths = record
    tmp = ['unique', 388864, 4]
    size = 6 if indirect else 5
    ret = ['STORE', None, [RAM, ESP, ['const', row[0]+size, 4]]]
    ops = ([['COPY', tmp, [['ram', dest, 4]]], DOWN, ret, ['CALLIND', None, [tmp]]] if indirect else
           [DOWN, ret, ['CALL', None, [['ram', dest, 4]]]])
    return row[1:] == [size, 'CALL', ops] and widths == b'\x08'


def register_aliases(pe, layout, listing):
    reg, tmp = ['register',20,4], ['unique',388864,4]
    for owner, load, *calls in ALIASES:
        check(pe.read(load,6) == b'\x8b\x2d'+word(CREATE) and all(layout.owner(v)==owner for v in range(load,load+6)),
              'non-root import load')
        check(listing.body(load,load+6) == [([load,6,'MOV',[['COPY',reg,[['ram',CREATE,4]]]]],b'')],
              'non-root import operand')
        for pc in calls:
            check(pe.read(pc,2)==b'\xff\xd5' and all(layout.owner(v)==owner for v in range(pc,pc+2)), 'CALL EBP')
            graph = [['COPY',tmp,[reg]],DOWN,['STORE',None,[RAM,ESP,['const',pc+2,4]]],['CALLIND',None,[tmp]]]
            check(listing.body(pc,pc+2) == [([pc,2,'CALL',graph],b'\x08')], 'non-root indirect call operand')


def tsv(records):
    lines = ['\t'.join(HEADER)]
    lines.extend('\t'.join(hex(v) if isinstance(v, int) else v for v in r) for r in records)
    return ('\n'.join(lines)+'\n').encode('ascii')


def discover(pe, layout, listing, constructors):
    dispatch = pe.read(0x694d97, 15)
    check(dispatch[::5] == b'\x68\x68\xe8', 'dispatch setup')
    end, start = struct.unpack_from('<I', dispatch, 1)[0], struct.unpack_from('<I', dispatch, 6)[0]
    check((start, end) == (0x8a4a48, 0x8a68d0), 'constructor bounds')
    table = {i: v for i, (v,) in enumerate(struct.iter_unpack('<I', pe.read(start, end-start))) if v}
    check(len(set(table.values())) == len(table) == 1301, 'slots')
    check({int(r['slot_index']): int(r['root'], 16) for r in constructors} == table, 'W29 table mismatch')
    check(pe.imports[CREATE] == CREATE_NAME and pe.imports[CLOSE] == CLOSE_NAME, 'IAT identities')
    prefix = b'\x6a\x00'*3 + b'\xff\x15' + word(CREATE)
    possible = {i: a for i, a in table.items() if pe.read(a, 12) == prefix}
    first = {int(r['slot_index']): int(r['first_site'], 16)-6 for r in constructors
             if r['first_effect'] == 'import:'+CREATE_NAME and r['class'] == 'blocked-certain' and
             r['depth'] == '0' and not r['call_path'] and r['first_owner'] == r['root']}
    check(possible == first and len(possible) == 19, 'create prefix versus first effect')
    records, vetoes, storage, local = [], {}, {}, {}
    db, virtual, disk, _, flags = pe.sections[b'.data']
    check(flags == 0xc0000040 and disk < virtual, 'mutable nonexecutable global region')
    for index, owner in possible.items():
        end = layout.end(owner)
        rows = listing.body(owner, end)
        ops = {r[0]: (r, w) for r, w in rows}
        raw = pe.read(owner, end-owner)
        pc = owner+6
        check(all(push(ops[a], 2, ['const', 0, 4], 543488) for a in (owner,owner+2,owner+4)) and
              call_shape(ops[pc], CREATE, True), 'literal zero/current call')
        after = pc+6
        candidates = [(r, w) for r,w in rows if r[0] >= after and r[2] == 'PUSH']
        check(len(candidates) == 1, 'one exit literal')
        pr, widths = candidates[0]
        check(pe.read(pr[0], 1) == b'\x68', 'not push imm32')
        exit_, = struct.unpack('<I', pe.read(pr[0]+1, 4))
        check(push((pr, widths), 5, ['const', exit_, 4], 544512), 'exit literal IR')
        save = after+5 if after == pr[0] else after
        check(pe.read(save, 1) == b'\xa3', 'not A3 after optional exit literal')
        cell, = struct.unpack('<I', pe.read(save+1, 4))
        check(ops[save] == ([save, 5, 'MOV', [['COPY', ['ram', cell, 4], [EAX]]]], b''), 'not full EAX save')
        check(not cell & 3 and db <= cell and cell+4 <= db+virtual, 'not a writable aligned guest global')
        if cell+4 <= db+disk:
            check(pe.read(cell, 4) == bytes(4), 'file-backed cell not zero')
            tag = 'RW .data, file-backed 00000000'
        else:
            check(cell >= db+disk, 'partial file backing')
            tag = 'RW .data, virtual zero fill'
        registration = end-7
        check(pe.read(registration, 7) == b'\xe8'+struct.pack('<i', REGISTER-registration-5)+b'\x59\xc3' and
              call_shape(ops[registration], REGISTER, False) and rows[-2][0][2] == 'POP' and rows[-1][0][2] == 'RET',
              'registration edge and cdecl cleanup')
        check(all(r[2] in ('PUSH', 'MOV') for r, w in rows if after <= r[0] < registration), 'intervening effects')
        exit_end = layout.end(exit_)
        close = exit_+6
        exrows = listing.body(exit_, exit_end)
        if pe.read(exit_, 12) != b'\xa1'+word(cell)+b'\x50\xff\x15'+word(CLOSE):
            check(exrows[0][0][2] == 'MOV' and pe.read(exit_, 7) == b'\xa1'+word(cell-8)+b'\x85\xc0',
                  'unexpected refused exit shape')
            vetoes[str(index)] = [hex(pc),hex(exit_), 'preceding load from cell-8 and TEST; no entry close']
            continue
        check(exrows[0] == ([exit_, 5, 'MOV', [['COPY', EAX, [['ram', cell, 4]]]]], b'') and
              push(exrows[1], 1, EAX, 267520) and exrows[2][0][0] == close and call_shape(exrows[2], CLOSE, True),
              'exit cell identity and direct import')
        check(pr[0] < registration and save < registration and len(raw) == end-owner, 'order')
        local[pc] = ops[pc]
        records.append((pc, owner, pc+6, CREATE, SERVICE, save, cell, registration, exit_, close))
        storage[hex(cell)] = {'slot_index':index, 'slot_va':hex(start+4*index), 'initial':tag}
    check(set(vetoes) == {'1641','1643'} and len(records) == len(storage) == 17, 'deduplicated cell join')
    return sorted(records), storage, vetoes, local


def scan_aliases(listing, cells):
    # Search every explicit absolute RAM node, including operands starting BELOW
    # the cell, and every constant in/at its dword. No reachability or alias kill
    # is inferred for computed guest pointers, partial stores or heap objects.
    result = {hex(c): {'reads': [], 'writes': [], 'constants': []} for c in cells}
    lengths = {}
    lo, hi = min(cells), max(cells)+4
    # Constants elsewhere in the image cannot be literal interior addresses.
    # RAM nodes have no size cap. Match them all, then check actual node width.
    prefix = b'|'.join(str(n).encode() for n in sorted({c//1000 for cell in cells for c in range(cell,cell+4)}))
    nodes = re.compile(rb'\["ram",(\d+),(\d+)\]|\["const",((?:'+prefix+rb')\d{3}),\d+\]')
    with listing.source.open('rb') as f:
        for m in listing.members.values():
            f.seek(int(m['file_offset']))
            data = gzip.decompress(f.read(int(m['compressed_bytes'])))
            seen = -1
            for h in nodes.finditer(data):
                if h.start() < seen:
                    continue
                absolute = h[1] is not None
                addr = int(h[1] if absolute else h[3]); size = int(h[2]) if absolute else 1
                if addr >= hi or addr+size <= lo:
                    continue
                i = bisect_right(cells, addr-4)
                if i == len(cells) or cells[i] >= addr+size:
                    continue
                start = data.rfind(b'\n', 0, h.start())+1
                seen = data.index(b'\n', h.end())+1
                pc, length, _, ops = json.loads(data[start:seen])
                lengths[pc] = length
                for opcode, out, ins in ops:
                    for node, output in [(out, True), *((v, False) for v in ins)]:
                        if not node or node[0] not in ('ram','const'):
                            continue
                        tag, address, width = node
                        for cell in cells:
                            if (cell <= address < cell+4 if tag == 'const' else address < cell+4 and address+width > cell):
                                kind = 'constants' if tag == 'const' else ('writes' if output else 'reads')
                                result[hex(cell)][kind].append([hex(pc), opcode, hex(address), width])
    return result, lengths


def literal_aliases(pe, layout, aliases, lengths, sealed):
    # Independent of row boundaries. Include all unaligned positions in the
    # initialized .text/.rdata/.data/.tls, not the resource section. A hit in
    # an unlisted byte gap is evidence, never a guest instruction or grant.
    span = {}
    for item in aliases.values():
        for uses in item.values():
            for pc, _, value, _ in uses:
                a = int(pc,16)
                span.setdefault(int(value,16), set()).add((a, a+lengths[a]))
    gap_hits, counts = [], {}
    for name in (b'.text', b'.rdata', b'.data', b'.tls'):
        va, size, raw_size, first, _ = pe.sections[name]
        limit = first + min(size, raw_size)
        count = 0
        for cell in aliases:
            c = int(cell,16)
            for address in range(c, c+4):
                needle = word(address)
                pos = first-1
                while (pos := pe.data.find(needle, pos+1, limit)) >= 0:
                    count += 1
                    at = va+pos-first
                    check(name == b'.text', f'additional file-backed {name!r} pointer')
                    if not any(a <= at and at+4 <= b for a,b in span.get(address, ())):
                        check(not any(layout.owner(v) for v in range(at,at+4)), 'raw alias in unexplained owner')
                        gap_hits.append((at,address))
        counts[name.decode()] = count
    gaps = pinned(sealed/'gaps.tsv','2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87')
    unlisted = []
    for gap in csv.DictReader(gaps.decode('ascii').splitlines(),delimiter='\t'):
        lo,hi = int(gap['start'],16),int(gap['end_exclusive'],16)
        for at,address in gap_hits:
            if lo <= at and at+4 <= hi:
                check(sha256(pe.read(lo,hi-lo)).hexdigest() == gap['sha256'], 'unlisted extent mismatch')
                unlisted.append([hex(at),hex(address),hex(lo),hex(hi),gap['sha256']])
    check(len(unlisted) == len(gap_hits), 'unlisted alias outside a sealed gap')
    return {'by_section':counts, 'gaps':unlisted}


def sites_view(path, records):
    """Check earlier effects, direct arrival, and scoped operation roles only."""
    owners = {r[1] for r in records} | {r[8] for r in records}
    spans = sorted([(r[1],r[7]+7,r[1]) for r in records] +
                   [(r[8],r[8]+(61 if r[8] in (0x89cbe0,0x89cc70) else 13),r[8]) for r in records])
    starts = [lo for lo, _, _ in spans]
    watch = {hex(a) for a in owners}
    held = {hex(a) for a in (0x694da1,0x694bff,0x88e82a,0x88e845,0x694c90,0x89a356,0x89a396)}
    held.update(hex(pc) for _, *sites in ALIASES for pc in sites)
    reasons = ('import:'+CREATE_NAME, 'import:'+CLOSE_NAME, 'import:KERNEL32.dll!WaitForSingleObject',
               'import:KERNEL32.dll!ReleaseMutex', 'import-value:'+CREATE_NAME)
    selected, blocked, inbound, adjacent = {}, {}, [], []
    prev = None
    with path.open('rb') as f:
        check(f.readline() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'sites schema')
        for line in f:
            va,size,nops,owner,op,kind,target,why = line.rstrip(b'\n').split(b'\t')
            a, o, t = va.decode(), owner.decode(), target.decode()
            if t:
                dest = int(t, 16); i = bisect_right(starts, dest)-1
                if i >= 0 and dest < spans[i][1] and o != hex(spans[i][2]):
                    inbound.append([a,o,t,kind.decode()])
            if a in watch and prev is not None:
                prev_va, prev_size, prev_owner, prev_op, prev_kind = prev
                if prev_owner != owner and int(prev_va,16)+int(prev_size) == int(a,16):
                    check(prev_kind == b'ret' and prev_op == b'RET', 'possible fallthrough into protected owner')
                    adjacent.append([prev_va.decode(),a])
            prev = va,size,owner,op,kind
            reason = why.decode()
            if reason in reasons:
                check(kind == b'stop', 'non-stopping held import')
                blocked[a] = reason
            if a in held or o in watch:
                selected[int(a,16)] = (int(size),int(nops),int(o,16),op.decode(),kind.decode(),t,reason)
    return selected, blocked, inbound, adjacent


def verify_sites(rows, blocked, inbound, records, allowed):
    check(not inbound, 'outside direct ledger target enters approved root/exit')
    check(rows[0x694da1][4:] == ('stop','0x69572e','offline:crt.constructor_dispatch') and
          rows[0x694bff][4:] == ('stop','','import-value:MSVCR80.dll!_decode_pointer') and
          rows[0x694c90][4:6] == ('call','0x694bed'), 'dispatch or registration traversal hold')
    check(all(rows[pc][4]=='stop' and rows[pc][6].startswith('import:MSVCP80.dll!')
              for pc in (0x88e82a,0x88e845)), 'earlier slot effect')
    check(all(blocked[hex(pc)]=='import:'+CREATE_NAME for pc in (0x89a356,0x89a396)), 'excluded root')
    for owner, load, *calls in ALIASES:
        check(rows[load] == (6,1,owner,'MOV','stop','','import-value:'+CREATE_NAME) and
              all(rows[pc] == (2,4,owner,'CALL','stop','','not-near-direct-call') for pc in calls),
              'register-loaded import role became active')
    for pc, owner, _, _, _, save, _, reg, exit_, close in records:
        kind, why = ('service','') if pc in allowed else ('stop','import:'+CREATE_NAME)
        check(rows[pc] == (6,4,owner,'CALL',kind,'',why) and
              rows[save] == (5,1,owner,'MOV','native','','') and
              rows[reg] == (5,3,owner,'CALL','call',hex(REGISTER),'') and
              rows[close] == (6,4,exit_,'CALL','stop','','import:'+CLOSE_NAME), 'scope or dormant statement drift')


def generated(folder, catalog, pe, records, allowed):
    files = catalog['files']
    verify_file(folder/'sites.tsv',files['sites.tsv'])
    check(files['image_data.json'] == 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8'
          and files['gaps.tsv'] == '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
          'wrong guest image/gap catalog')
    verify_file(folder/'gaps.tsv',files['gaps.tsv'])
    metadata = json.loads(pinned(folder/'image_data.json',files['image_data.json']))
    db, size, disk, _, _ = pe.sections[b'.data']
    data, = [s for s in metadata['sections'] if s['name'] == '.data']
    check(metadata['image_sha256'] == IMAGE and data['rights'] == 'read_write' and int(data['va'],16) == db
          and data['virtual_size'] == size and data['initialized_bytes'] == disk and data['zero_fill_bytes'] == size-disk
          and data['initialized_sha256'] == sha256(pe.read(db,disk)).hexdigest(), 'guest page storage')
    services = pinned(folder/'services.tsv',files['services.tsv'])
    sites = {r[0] for r in records}
    protected = {CREATE_NAME,CLOSE_NAME,'KERNEL32.dll!WaitForSingleObject','KERNEL32.dll!ReleaseMutex'}
    witnessed = set()
    for r in csv.DictReader(services.decode('ascii').splitlines(),delimiter='\t'):
        pc = int(r['va'],16)
        if pc in sites or r['import'] in protected or r['service'] == SERVICE:
            check(pc in allowed and pc not in witnessed and r['service'] == SERVICE and r['import'] == CREATE_NAME,
                  'incorrect service identity or extra grant')
            witnessed.add(pc)
    check(witnessed == set(allowed), 'scoped service rows missing')
    view = sites_view(folder/'sites.tsv', records)
    verify_sites(*view[:3], records, allowed)
    return view


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--baseline', type=Path, required=True)
    parser.add_argument('--baseline-sha', required=True)
    parser.add_argument('--baseline-catalog-sha', required=True)
    parser.add_argument('--approved', type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--propose', type=Path)
    parser.add_argument('--evidence', type=Path)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--controls', action='store_true')
    args = parser.parse_args()
    root = args.root.resolve(); export = root / W22
    pinned(root/W29/'INDEX.json','c8b9a7b9984fb2e1610e018f74aec72a043f7b26f8507ef1e29850ab5771d109')
    for rel, expected in PINS.items():
        verify_file(export / rel, expected)
    layout = Layout((export/'functions.tsv').read_bytes())
    listing = Listing(export)
    pe = PE(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    ctor = pinned(root/W29/'checks/constructors.tsv','edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe')
    constructors = list(csv.DictReader(ctor.decode('ascii').splitlines(), delimiter='\t'))
    records, storage, veto, local = discover(pe, layout, listing, constructors)
    register_aliases(pe,layout,listing)
    proposed = tsv(records)
    listing.cache.clear()
    aliases, lengths = scan_aliases(listing, sorted(r[6] for r in records))
    frozen = root/W29/'generated'
    raw_aliases = literal_aliases(pe,layout,aliases,lengths,frozen)
    for _, _, _, _, _, save, cell, _, ex, _ in records:
        a = aliases[hex(cell)]
        check(a['writes'] == [[hex(save),'COPY',hex(cell),4]], 'unexpected overlapping literal write')
        check([hex(ex),'COPY',hex(cell),4] in a['reads'], 'missing same-cell read')
    base = args.baseline if args.baseline.is_absolute() else root/args.baseline
    check((args.baseline_sha,args.baseline_catalog_sha) in ((SITES,CATALOG),(W30_SITES,W30_CATALOG)),
          'not the sealed W29 or reviewed W30 sites/catalog pair')
    cat = json.loads(pinned(base/'generated.json', args.baseline_catalog_sha))
    check(cat['files']['sites.tsv'] == args.baseline_sha, 'catalog/ledger mismatch')
    before = generated(base,cat,pe,records,{})
    if base.resolve() == frozen.resolve():
        check((args.baseline_sha,args.baseline_catalog_sha) == (SITES,CATALOG), 'sealed W29 authority')
    else:
        original = json.loads(pinned(frozen/'generated.json',CATALOG))
        check(original['files']['sites.tsv'] == SITES and generated(frozen,original,pe,records,{}) == before,
              'baseline successor changed dormant/held neighborhoods')
    selected, held, inbound, adjacent = before
    policy = pinned(root/'tools/offline/checkpoints.tsv','9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc')
    denied = {int(r['primary_va'],16): 'offline:'+r['id'] for r in csv.DictReader(policy.decode('ascii').splitlines(),delimiter='\t')
              if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    check(denied[0x694da1] == 'offline:crt.constructor_dispatch','absolute checkpoint')
    # Import only this new checker and the frozen stdlib-only typed-window verifier.
    here = Path(__file__).resolve().parent
    sys.path[:0] = [str(here/'tools/lift/whole'),str(root/W29/'source/tools/lift/whole'),str(here)]
    import mutex_calls
    full = mutex_calls.collect(export, pe.data, layout, pe.imports, denied, proposed, sha256(proposed).hexdigest())
    check(full == {r[0]:(r[1],r[5],r[6]) for r in records}, 'producer versus independent discovery')
    check(bool(args.approved) == bool(args.approved_sha), 'need approval and separate pin')
    if args.post:
        check(args.approved, 'post requires reviewed approval and pin')
    allowed = {}
    if args.approved:
        raw = pinned(args.approved, args.approved_sha)
        allowed = full if raw == proposed else mutex_calls.collect(export,pe.data,layout,pe.imports,denied,raw,args.approved_sha)
    for r in records:
        row, widths = local[r[0]]
        check(mutex_calls.match(full,row,r[1],pe.data,layout,widths) == SERVICE and
              mutex_calls.match(allowed,row,r[1],pe.data,layout,widths) == (SERVICE if r[0] in allowed else None),
              'current-call match versus independent reader')
    if args.post:
        post = args.post if args.post.is_absolute() else root/args.post
        rows, blocked, _, adjacency = generated(post,json.loads((post/'generated.json').read_bytes()),pe,records,allowed)
        check(adjacency == adjacent,'new fallthrough boundary')
        check({pc:r for pc,r in rows.items() if pc not in allowed} ==
              {pc:r for pc,r in selected.items() if pc not in allowed}, 'non-granted neighborhood changed')
        check(blocked == {k:v for k,v in held.items() if int(k,16) not in allowed}, 'held import identities changed')
    evidence = {'proposal_sha256':sha256(proposed).hexdigest(), 'approved_sha256':args.approved_sha,
                'baseline_sha256':args.baseline_sha,'baseline_catalog_sha256':args.baseline_catalog_sha,
                'image_sha256':IMAGE,'W22_sha256':PINS, 'cells':storage,'aliases':aliases,'excluded':veto,
                'dormant_slots':1301,'table_dwords':1954,'first_create_roots':19,'candidates':len(records),
                'selected':len(allowed),'outside_direct_ledger_targets':inbound,'adjacent_RET_sources':adjacent,
                'held_register_alias_roles':[[hex(v) for v in role] for role in ALIASES],
                'unaligned_raw_alias_census':raw_aliases,
                'pre_held_imports':dict(sorted(Counter(held.values()).items())),
                'scope':'Direct literal RAM/interior constants and ledger transfers only; computed aliases and indirect transfers not ruled out. No guest call or path evaluated.'}
    if args.controls:
        from cell_controls import check_controls
        evidence['controls'] = check_controls(mutex_calls, export, pe, layout, denied, records, proposed, local)
    if args.propose:
        args.propose.write_bytes(proposed)
    text = json.dumps(evidence, sort_keys=True, indent=2)+'\n'
    if args.evidence:
        args.evidence.write_bytes(text.encode('ascii'))
    print(json.dumps({k:v for k,v in evidence.items() if k not in ('cells','aliases','W22_sha256','scope')}, sort_keys=True))


if __name__ == '__main__':
    main()
