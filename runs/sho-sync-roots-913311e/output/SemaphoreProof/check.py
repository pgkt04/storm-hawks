"""Independent W36 semaphore evidence check. Only pinned files and literal metadata.
No producer imports, guest execution, operation evaluation, reachability or dispatch.
"""
import argparse
import collections
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import pack, unpack_from


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W31 = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
W34_INDEX = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
SITES = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
PAGES = 'a7dbfbab21a64d6cd4de0adff8018f000f62f8f2d1dfc009ee5c4e35d4435c19'
DATA = 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8'
BASE = 0x400000
TABLE = 0x8a4a48
HEADER = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
SEM = 'semaphore_create'
MUT = 'mutex_create'
SYMBOL = {SEM: 'KERNEL32.dll!CreateSemaphoreA', MUT: 'KERNEL32.dll!CreateMutexA'}
PAIR = ((1224, 0x897250, 0xa67558, 0x8a1340), (1225, 0x897280, 0xa6755c, 0x8a1350))
# These two are allowed only as co-signed delta rows. Their proof is separate.
MUTEX = ((1641, 0x89a350, 0xa6ecd0, 0x8a2b40), (1643, 0x89a390, 0xa6ed38, 0x8a2b80))
HELD = (0x45cbc3, 0x45d256, 0x45d40a, 0x59a670, 0x624b13, 0x74f936)
MATRIX = {'matrix_product': (0x696cac, 'd3dx9_36.dll!D3DXMatrixMultiply'),
          'normal_product': (0x696cd6, 'd3dx9_36.dll!D3DXVec3TransformNormal')}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(b):
    return sha256(b).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    require(digest(data) == expected, f'unpinned {path.name}')
    return data


def unique(pairs):
    d = dict(pairs)
    require(len(d) == len(pairs), 'duplicate JSON key')
    return d


def rows(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')


def line(owner, cell, exit_pc, service):
    delta, slot, reg, close = (11, 0x8a40b0, 27, 6) if service == SEM else (6, 0x8a40fc, 29, 45)
    pc = owner + delta
    return (f'{pc:#x}\t{owner:#x}\t{pc+6:#x}\t{slot:#x}\t{service}\t{owner+delta+11:#x}\t'
            f'{cell:#x}\t{owner+reg:#x}\t{exit_pc:#x}\t{exit_pc+close:#x}\n').encode('ascii')


def approval(raw):
    # Evidence is paired; permission may be any externally pinned subset,
    # including none. Never infer a missing row from its companion.
    known = [line(o, c, e, SEM) for _, o, c, e in PAIR]
    known.extend(line(o, c, e, MUT) for _, o, c, e in MUTEX)
    supplied = set(raw.splitlines(True))
    require(raw == HEADER + b''.join(x for x in known if x in supplied), 'unconfirmed or unsorted approval')
    return {int(r['pc'], 0): r['service'] for r in rows(raw)}


def distinct(old_cells, new_cells, begin, end):
    addresses = sorted((*old_cells, *new_cells))
    require(all(a % 4 == 0 and begin <= a <= end - 4 for a in new_cells), 'not virtual zero fill')
    require(all(y >= x + 4 for x, y in zip(addresses, addresses[1:])), 'overlapping cells')


def pe_proof(image, data, old):
    # PE32 headers and raw data only. Resolve names via OriginalFirstThunk, not a loaded IAT.
    pe, = unpack_from('<I', image, 60)
    opt = pe + 24
    sections, opt_size = unpack_from('<H12xH', image, pe + 6)
    require(unpack_from('<I', image, opt + 28) == (BASE,), 'image base')
    parts = {}
    for idx in range(sections):
        name, virtual, rva, size, raw, flags = unpack_from('<8s4I12xI', image, opt + opt_size + idx*40)
        parts[name.rstrip(b'\0')] = virtual, rva, size, raw, flags
    for name in (b'.text', b'.rdata', b'.data'):
        require(parts[name][1] == parts[name][3], 'not direct RVA prefix')
    virtual, rva, size, raw, flags = parts[b'.data']
    zero, end = BASE + rva + size, BASE + rva + virtual
    require((zero, end, flags) == (0xa54000, 0xa74b24, 0xc0000040), 'data section bounds')
    section, = [r for r in data['sections'] if r['name'] == '.data']
    require(section['rights'] == 'read_write' and section['va'] == hex(BASE+rva) and
            section['initialized_bytes'] == size and section['zero_fill_bytes'] == virtual-size and
            section['initialized_sha256'] == digest(memoryview(image)[raw:raw+size]), 'zero source')
    prior = [int(r['cell'], 0) for r in rows(old)]
    require(len(prior) == 17, 'prior receipt count')
    distinct(prior, [c for _, _, c, _ in PAIR + MUTEX], zero, end)

    def string(at):
        return image[at:image.index(b'\0', at)].decode('ascii')

    start, count = unpack_from('<II', image, opt + 104)
    symbols = collections.defaultdict(list)
    for pos in range(start, start + count, 20):
        names, _, _, lib, iat = unpack_from('<5I', image, pos)
        if not lib:
            break
        dll = string(lib)
        if dll not in ('KERNEL32.dll', 'MSVCR80.dll'):
            continue
        i = 0
        while (ptr := unpack_from('<I', image, names + i)[0]):
            if not ptr & 0x80000000:
                symbols[dll + '!' + string(ptr+2)].append(BASE + iat + i)
            i += 4
    for sym, slot in ((SYMBOL[SEM], 0x8a40b0), (SYMBOL[MUT], 0x8a40fc),
                      ('KERNEL32.dll!CloseHandle', 0x8a40f8), ('KERNEL32.dll!WaitForSingleObject', 0x8a40f4),
                      ('KERNEL32.dll!ReleaseSemaphore', 0x8a40ac), ('MSVCR80.dll!_decode_pointer', 0x8a4564),
                      ('MSVCR80.dll!_onexit', 0x8a4568)):
        require(symbols[sym] == [slot], 'wrong import: ' + sym)
    require(image.startswith(bytes.fromhex('68d0688a00 68484a8a00 e888090000'), 0x694d97-BASE), 'CRT span')
    table = unpack_from('<1955I', image, TABLE-BASE)
    require(table[0] == table[-1] == 0 and sum(bool(x) for x in table) == 1301, 'constructor table')
    require(image.startswith(bytes.fromhex('a35075a600 c6055475a60000'), 0x897231-BASE), 'adjacent fields')
    require(image.startswith(bytes.fromhex('ff742404 e858ffffff f7d8 1bc0 f7d8 59 48 c3'), 0x694c8c-BASE),
            'registration wrapper')
    require(image.startswith(bytes.fromhex('8b3564458a00 ffd6'), 0x694bff-BASE), 'decode hold')
    require(image.startswith(bytes.fromhex('ff1568458a00'), 0x694c13-BASE), 'onexit hold')
    require(image.count(pack('<I', 0x8a40b0)) == len(HELD)+2, 'semaphore slot literal census')
    for pc in (*HELD, *(o+11 for _, o, _, _ in PAIR)):
        require(image.startswith(bytes.fromhex('ff15b0408a00'), pc-BASE), 'unexpected create call form')
    for addr in range(0xa67555, 0xa67560):
        count = len(READS.get(addr, ())) + len(WRITES.get(addr, ()))
        require(image.count(pack('<I', addr)) == count, 'unaccounted cell/interior literal')
    for idx, owner, cell, exit_pc in PAIR:
        require(table[idx] == owner, 'incorrect CRT owner')
        body = (bytes.fromhex('6a00 68ff7f0000 6a00 6a00 ff15b0408a00 68') + pack('<I', exit_pc)
                + b'\xa3' + pack('<I', cell) + b'\xe8' + pack('<i', 0x694c8c - (owner+32)) + b'\x59\xc3')
        close = b'\xa1' + pack('<I', cell) + bytes.fromhex('50 ff15f8408a00 c3')
        require(image.startswith(body, owner-BASE) and image.startswith(close, exit_pc-BASE), 'whole bodies')
        for addr, size in ((owner, len(body)), (exit_pc, len(close))):
            require(image.count(pack('<I', addr)) == 1, 'unaccounted entry literal')
            for interior in range(addr+1, addr+size):
                require(pack('<I', interior) not in image, 'interior address literal')
    print('PE .data zero fill', hex(zero), hex(end), 'page 0xa67000 +0x558/+0x55c; 17+2+2 disjoint')
    return table


# End exclusive, literal raw row SHA, optional complete selector tape.
WINDOWS = {
    0x897250: (0x897272, '9bf0cfa4abc4b8961f81da47ee73a093aef72bd4a14eff782c26bd6c9e5ef6ff', b'\x08'*9),
    0x897280: (0x8972a2, '6a61464245f32453515f1c1b7b89d340aac50ff6ef0f93c569e8a96923b42f97', b'\x08'*9),
    0x8a1340: (0x8a134d, 'b968976b120874580e426781e1a28a8188ebed947e6b214d0a5fec25512ac26e', b'\x08'*3),
    0x8a1350: (0x8a135d, '9c48f66b3be13eb3b65944d633ada3cbae981cc6d8638af7ec395f1139389b04', b'\x08'*3),
    0x694c8c: (0x694c9e, 'b9b6049eaf91265cf1c6c46d69a8f20cc5760ed502775b550d260463ce0efd99', bytes.fromhex('0408080808')),
    0x694bed: (0x694c83, '77a6d245668f1eddee3d5bb8a90c52b19ad01dbfbcf7639a3ae502e4d891bca7', None),
    0x69557c: (0x6955c1, '864a14c93655e378d14c7cae7808e53c7fd8f2505be7d93213980ea1a7879c8d', None),
    0x6955c1: (0x6955d5, 'b157fe94e389748d85d7090454dc08442f1d69db6911b0e0c5edd1220b0160df', None),
    0x694c83: (0x694c8c, 'fa83e5511890a7eb30fffd0e8aa8fb3f1f4dbc19859667251446ee2bffa646a5', b'\x08'*4),
    0x897220: (0x897244, 'e1ec067e9e7b3a08d82ddd5581c8df8a13e3a22d485955b4758f9dbbda3cf072', b'\x08'*8),
    0x604960: (0x6049b8, '131cf2f15fdd513310ab367008511135b29ea8073c9fd879d9051a60e028b91c', None),
    0x6049c0: (0x604ae3, '8ac2e25905e6511ed14fa41e567563d889a98493555cc94623287387957df480', None),
}
PROTECTED = {pc for _, o, _, e in PAIR for start in (o, e) for pc in range(start, WINDOWS[start][0])}
READS = {0xa67558: (0x604960, 0x6049d0, 0x604ace, 0x8a1340),
         0xa6755c: (0x6049a4, 0x6049f0, 0x8a1350)}
WRITES = {0xa67548: (0x60499e,), 0xa6754c: (0x604a1a,), 0xa67550: (0x897231,),
          0xa67554: (0x604a2e, 0x604ac6, 0x604b09, 0x604b18, 0x604cf7, 0x604d06, 0x604d2b,
                     0x604d3a, 0x604d97, 0x604da6, 0x604dcb, 0x604dda, 0x897236),
          0xa67558: (0x897266,), 0xa6755c: (0x897296,)}


def owners(export):
    found = set()
    for row in rows(pinned(export/'functions.tsv', FUNCTIONS)):
        owner = int(row['entry_va'], 16)
        for span in row['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in span.split('-'))
            for start, (end, _, _) in WINDOWS.items():
                if hi < start or lo >= end:
                    continue
                require(owner == start and row['thunk'] == '0', 'overlap, alias or thunk')
                if start != 0x6049c0:
                    require((lo, hi+1) == (start, end) and int(row['body_byte_count']) == end-start, 'body')
                else:
                    require(row['inclusive_ranges'] == '006049c0-006049cc;006049d0-00604ae2', 'reader span')
                if start in (0x694c8c, 0x694bed):
                    require(row['name'] == ('_atexit' if start == 0x694c8c else '__onexit'), 'registration name')
                found.add(owner)
    require(found == WINDOWS.keys(), 'missing owner')


def literal_census(records, writes, reads, refs):
    # Search the whole checked export, not just the two bands. These byte prefixes
    # cover every decimal address in the protected ranges and neighborhood.
    for prefix in (b',109090', b',90076', b',90077', b',90488', b',90489'):
        pos = records.find(prefix)
        while pos >= 0:
            if records[pos-1:pos] == b'"':
                value = int(records[pos+1:records.index(b',', pos+1)])
                if 0xa67548 <= value < 0xa67560 or value in PROTECTED:
                    lo = records.rfind(b'\n', 0, pos) + 1
                    pc, _, _, graph = json.loads(records[lo:records.index(b'\n', pos)])
                    if value in PROTECTED:
                        require(f'["const",{value},4]'.encode() in records[lo:records.index(b'\n', pos)], 'interior literal')
                        refs.add((pc, value))
                    else:
                        require(value in WRITES and len(graph) == 1 and graph[0][0] == 'COPY', 'cell exposure')
                        node = ['ram', value, 1 if value == 0xa67554 else 4]
                        _, out, inputs = graph[0]
                        if out == node:
                            if value in READS:
                                require(inputs == [['register', 0, 4]], 'non-EAX cell store')
                            writes[value].append(pc)
                        else:
                            require(inputs == [node] and out[0] == 'register', 'unaccounted data literal')
                            reads[value].append(pc)
            pos = records.find(prefix, pos+1)


def listing_proof(export):
    owners(export)
    folder = export/'indexed'
    reg_file = pinned(folder/'sho.text.jsonl.gz.registers.tsv',
                      'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489')
    regs = {int(r['offset'], 0): r['name'] for r in rows(reg_file) if r['bytes'] == '4'}
    require([regs[k] for k in (0, 4, 8, 16, 644)] == ['EAX', 'ECX', 'EDX', 'ESP', 'EIP'], 'register labels')
    listing = pinned(folder/'sho.text.jsonl.gz', LISTING)
    widths = pinned(folder/'sho.text.jsonl.gz.widths', WIDTHS)
    index = pinned(folder/'sho.text.jsonl.gz.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    writes, reads, refs, selected = collections.defaultdict(list), collections.defaultdict(list), set(), {}
    for band in rows(index):
        at = int(band['file_offset'])
        records = gzip.decompress(memoryview(listing)[at:at+int(band['compressed_bytes'])])
        literal_census(records, writes, reads, refs)
        for owner, (end, expected, tape) in WINDOWS.items():
            if owner & ~65535 != int(band['band_va'], 0):
                continue
            start = records.index(f'\n[{owner},'.encode())+1
            pos, pc = start, owner
            while pc < end:
                stop = records.index(b'\n', pos)+1
                addr, size, name, graph = json.loads(records[pos:stop])
                require(addr == pc, 'listing discontinuity')
                selected[pc] = (size, len(graph), owner, name)
                pos, pc = stop, pc+size
                if pc == 0x6049cd:
                    pc = 0x6049d0  # gap between the two known owner spans
            require(pc == end and digest(memoryview(records)[start:pos]) == expected, f'window {owner:#x}')
            if tape is not None:
                first = int(band['widths_offset']) + records.count(b'["space",', 0, start)
                count = records.count(b'["space",', start, pos)
                require(widths[first:first+count] == tape, 'selector provenance')
    require({k: tuple(v) for k, v in writes.items()} == WRITES, 'new or partial neighboring writer')
    require(all(tuple(reads[c]) == pcs for c, pcs in READS.items()), 'unexpected cell reader')
    require(refs == {pair for _, o, _, e in PAIR for pair in
                     ((o+11, o+17), (o+17, e), (o+27, o+32), (e+6, e+12))}, 'interior reference')
    print('W22 literal census: 2 A3 dword writers, 7 readers, 13 adjacent byte writes, 8 internal literals')
    return selected


def site(data, pc, cursor=0):
    begin = data.index(f'\n{pc:#x}\t'.encode(), cursor)+1
    end = data.index(b'\n', begin)+1
    return begin, end, data[begin:end].decode('ascii').rstrip('\n').split('\t')


def no_ingress(targets):
    require(PROTECTED.isdisjoint(targets), 'external/alternate target')


def site_proof(sites, switches, graph):
    # Even stopped explicit targets are counted. No root/exit begins at a
    # predecessor's end. A switch has exactly its table edges, never a next edge.
    for raw in re.finditer(rb'\t0x(?:8972|8a13)[0-9a-f]{2}\t', sites):
        start = sites.rfind(b'\n', 0, raw.start())+1
        fields = sites[start:sites.index(b'\n', raw.end())].split(b'\t')
        if fields[6]:
            no_ingress((int(fields[6], 0),))
    for r in rows(switches):
        require(site(sites, int(r['pc'], 0))[2][5] == 'switch', 'switch row')
        no_ingress(int(a, 0) for a in [r['default'], *r['targets'].split(',')])
    for _, o, _, e in PAIR:
        for start in (o, e):
            idx, _, _ = site(sites, start)
            prev = sites[sites.rfind(b'\n', 0, idx-1)+1:idx-1].split(b'\t')
            require(int(prev[0], 0)+int(prev[1]) < start, 'touching predecessor')
    cursor = 0
    registration = {0x694c90: 0x694bed, 0x694bf4: 0x69557c, 0x694c75: 0x694c83, 0x694c7d: 0x6955c1}
    for pc in sorted(graph):
        size, count, owner, name = graph[pc]
        cursor, _, row = site(sites, pc, cursor)
        require(row[1:5] == [str(size), str(count), hex(owner), name], 'W22/W34 mismatch')
        if pc in registration:
            require(row[5:] == ['call', hex(registration[pc]), ''], 'registration edge')
        elif owner in (0x694c8c, 0x69557c, 0x6955c1) or 0x694bed <= pc < 0x694bff:
            require(row[5] == ('ret' if name == 'RET' else 'native'), 'registration prefix')
        if pc in PROTECTED:
            kind = {'CALL': 'stop', 'RET': 'ret'}.get(name, 'native')
            target = reason = ''
            if pc in (0x89726b, 0x89729b):
                kind, target = 'call', '0x694c8c'
            elif name == 'CALL':
                reason = 'import:' + (SYMBOL[SEM] if owner < 0x8a0000 else 'KERNEL32.dll!CloseHandle')
            require(row[5:] == [kind, target, reason], f'wrong root/exit effect {pc:#x}')
    for pc, target, reason in [
        (0x694da1, '0x69572e', 'offline:crt.constructor_dispatch'),
        (0x694bff, '', 'import-value:MSVCR80.dll!_decode_pointer'),
        (0x694c05, '', 'not-near-direct-call'), (0x694c13, '', 'import:MSVCR80.dll!_onexit'),
        (0x604969, '', 'import:KERNEL32.dll!WaitForSingleObject'),
        (0x6049e4, '', 'import-value:KERNEL32.dll!WaitForSingleObject'),
        (0x6049f9, '', 'not-near-direct-call'),
        *((pc, '', 'import:KERNEL32.dll!ReleaseSemaphore') for pc in (0x6049b0, 0x6049d9, 0x604ad8)),
        *((pc, '', 'import:'+SYMBOL[SEM]) for pc in HELD)]:
        require(site(sites, pc)[2][5:] == ['stop', target, reason], f'lost hold {pc:#x}')
    require(site(sites, 0x897236)[2][5:] == ['native', '', ''], 'neighbor')
    print('W34 ingress cut: no external explicit target, no adjacent predecessor, both switches closed')


def service_rows(data):
    parsed = {int(r['va'], 0): (r['service'], r['import']) for r in rows(data)}
    canonical = b'va\tservice\timport\n' + b''.join(f'{pc:#x}\t{s}\t{sym}\n'.encode()
                                                      for pc, (s, sym) in sorted(parsed.items()))
    require(data == canonical, 'noncanonical service inventory')
    return parsed


def overlay(anchor, changes):
    # Hash the complete expected ledger without writing/duplicating it. Only
    # named CALL stop rows may change; target, owner and graph counts survive.
    h = sha256()
    pos = 0
    for pc, service in sorted(changes.items()):
        start, end, fields = site(anchor, pc, max(0, pos-1))
        if service in MATRIX:
            expected = ['5', '3', fields[3], 'CALL', 'stop', hex(MATRIX[service][0]), 'call-thunk']
        else:
            expected = ['6', '4', fields[3], 'CALL', 'stop', '', 'import:'+SYMBOL[service]]
        require(fields[3] and fields[1:] == expected, 'overlay outside held CALL')
        h.update(memoryview(anchor)[pos:start])
        fields[5], fields[7] = 'service', ''
        h.update(('\t'.join(fields)+'\n').encode())
        pos = end
    h.update(memoryview(anchor)[pos:])
    return h.hexdigest()


def inventory(folder, catalog_pin, sites_pin):
    cat = (folder/'generated.json').read_bytes()
    if catalog_pin:
        require(digest(cat) == catalog_pin, 'baseline catalog')
    j = json.loads(cat, object_pairs_hook=unique)
    files, inputs = j['files'], j['inputs']
    require((inputs['client'], inputs['listing'], inputs['functions'], inputs['policy']) ==
            (IMAGE, LISTING, FUNCTIONS, POLICY), 'upstream input drift')
    require(inputs['compiler']['runs/sho-mutex-issuance-913311e/approved.tsv'] == W31, 'prior manifest')
    for name, expected in (('image_data.cpp', PAGES), ('image_data.json', DATA),
                           ('switches.tsv', SWITCHES), ('sites.tsv', sites_pin)):
        require(files[name] == expected, f'unapproved {name}')
    pages = pinned(folder/'image_data.cpp', PAGES)
    require(pages.count(b'{0xa67000, Rights::read_write, {}},') == 1, 'guest zero page')
    pinned(folder/'switches.tsv', SWITCHES)
    pinned(folder/'image_data.json', DATA)
    services = service_rows(pinned(folder/'services.tsv', files['services.tsv']))
    program = json.loads(pinned(folder/'program.json', files['program.json']), object_pairs_hook=unique)
    print(folder.name, 'catalog', digest(cat), 'sites', sites_pin, 'services', files['services.tsv'])
    return services, program


def counters(prior, current, changes):
    reasons = collections.Counter(prior['stops'])
    for s in changes.values():
        reasons['call-thunk' if s in MATRIX else 'import:'+SYMBOL[s]] -= 1
    kinds = prior['kinds'].copy()
    kinds['stop'] -= len(changes)
    kinds['service'] += len(changes)
    require(current['kinds'] == kinds and current['stops'] == dict(reasons) and
            current['local_effects'] == kinds['service'], 'effects drift')
    print('effects', kinds['service'], 'stops', kinds['stop'], 'held CreateSemaphoreA', reasons['import:'+SYMBOL[SEM]])


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument('--root', type=Path, default=Path('.'))
    cli.add_argument('--baseline', type=Path, required=True)
    cli.add_argument('--baseline-sha', required=True)
    cli.add_argument('--baseline-catalog-sha', required=True)
    cli.add_argument('--approved', type=Path, required=True)
    cli.add_argument('--approved-sha', required=True)
    cli.add_argument('--post', type=Path)
    args = cli.parse_args()
    root = args.root
    chosen = approval(pinned(args.approved, args.approved_sha))
    runs = root/'runs'
    anchor = runs/'sho-switch-data-913311e'
    pinned(anchor/'INDEX.json', W34_INDEX)
    old = pinned(runs/'sho-mutex-issuance-913311e/approved.tsv', W31)
    policy = list(rows(pinned(root/'tools/offline/checkpoints.tsv', POLICY)))
    denied = {int(r['primary_va'], 16) for r in policy
              if r['image'] == 'sho' and r['if_presented'] in ('unsupported', 'gated')}
    require(0x694da1 in denied and not denied.intersection(PROTECTED), 'dispatch policy')
    w34 = anchor/'generated'
    services, program = inventory(w34, CATALOG, SITES)
    require(len(services) == 1961 and program['kinds']['stop'] == 59302, 'anchor counts')
    require({pc for pc, (name, _) in services.items() if name == MUT} == {int(r['pc'], 0) for r in rows(old)}, 'W31')
    image = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    table = pe_proof(image, json.loads((w34/'image_data.json').read_bytes()), old)
    ctr = pinned(anchor/'checks/constructors.tsv', '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16')
    require([(int(r['slot_index']), int(r['slot_va'], 0), int(r['root'], 0)) for r in rows(ctr)] ==
            [(i, TABLE+4*i, ptr) for i, ptr in enumerate(table) if ptr], 'table inventory')
    graph = listing_proof(runs/'sho-script-owners-913311e/export')
    ledger = pinned(w34/'sites.tsv', SITES)
    site_proof(ledger, (w34/'switches.tsv').read_bytes(), graph)
    if args.baseline.resolve() == w34.resolve():
        require((args.baseline_sha, args.baseline_catalog_sha) == (SITES, CATALOG), 'wrong W34 pins')
        base, before = services, program
    else:
        base, before = inventory(args.baseline, args.baseline_catalog_sha, args.baseline_sha)
        pinned(args.baseline/'sites.tsv', args.baseline_sha)
    require(services.items() <= base.items(), 'removed or changed prior service')
    products = {pc: name for pc, (name, sym) in base.items() if pc not in services and
                name in MATRIX and sym == MATRIX[name][1]}
    require(len(base) == len(services)+len(products), 'non-product baseline addition')
    require(overlay(ledger, products) == args.baseline_sha, 'unapproved baseline delta')
    counters(program, before, products)
    expected = overlay(ledger, products | chosen)
    print('projection', expected, 'selected', ','.join(map(hex, chosen)) or 'none')
    if args.post:
        actual, after = inventory(args.post, None, expected)
        pinned(args.post/'sites.tsv', expected)
        require(actual == base | {pc: (name, SYMBOL[name]) for pc, name in chosen.items()}, 'post service delta')
        counters(before, after, chosen)
    print('PASS', 'post' if args.post else 'pre', 'approval', args.approved_sha, 'no activation')


if __name__ == '__main__':
    main()
