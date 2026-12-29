"""Static W32 transpose frame certificates. No import, instruction or caller execution.

The five locally shaped frames are an upper bound, not a permit list. In particular
three have independent scope vetoes. Only Main's sealed intersection can be used.
"""
import argparse
import csv
import gzip
import hashlib
import json
import re
import struct
from pathlib import Path


BASE, TARGET, SLOT = 0x400000, 0x696d0c, 0x8a49b4
EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
EXPORT = 'runs/sho-script-owners-913311e/export'
PE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
INDEX = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
REGS = 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
# Exact sites : catalog, run, sealed index. A caller-supplied pair is not authority.
PRE = {
    'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380': (
        'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11',
        'sho-aligned-storage-913311e', 'b925dbc665976284da6d7d22688fad11e0a07ff64a622443691a4fe81b3793fe'),
    'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1': (
        '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6',
        'sho-mutex-issuance-913311e', '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'),
}
SERVICES = {
    'matrix_translation': (0x696cfa, 0x8a49c0, 'D3DXMatrixTranslation'),
    'matrix_scaling': (0x696d18, 0x8a49ac, 'D3DXMatrixScaling'),
    'matrix_transpose': (TARGET, SLOT, 'D3DXMatrixTranspose'),
}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
DELTA_HEADER = b'pc\tout_delta\tin_delta\n'
# setup, owner, last inspected instruction, literal bytes up to (not including) E8
SITES = {
    0x4afa4a: (0x4afa3f, 0x4af2d0, 0x4afa64, '8d8424a4000000508bc851'),
    0x50cda1: (0x50cd99, 0x50cae0, 0x50cdc3, '8d442454508bc851'),
    0x510f8e: (0x510f86, 0x510ec0, 0x510fb0, '8d442410508bc851'),
    0x5c712b: (0x5c7120, 0x5c70d0, 0x5c7136, '8b0783c050508d4c241451'),
    0x5e89e8: (0x5e89e0, 0x5e89b0, 0x5e8a0d, '8d442450508bc851'),
    0x60dd8b: (0x60dd83, 0x60dd50, 0x60ddaa, '8d542410528bc250'),
    0x7f4d6e: (0x7f4d62, 0x7f4d30, 0x7f4d7f, '8b4d0c83c40c518d54241452'),
    0x7fa7bc: (0x7fa7ae, None, 0x7fa7d8, '8d8d60ffffff518d95e0feffff52'),
}
# Displacement before both pushes, reserved bytes, re-address PC, extra push depth,
# destination register of the re-address, retained preceding stop.
SELF = {
    0x4afa4a: (0xa4, 0x1b8, 0x4afa4f, 0, 8, 0x4afa3a),
    0x50cda1: (0x54, 0x148, 0x50cdbb, 4, 4, 0x50cd94),
    0x510f8e: (0x10, 0x44, 0x510fa8, 4, 4, 0x510f81),
    0x5e89e8: (0x50, 0x84, 0x5e8a01, 0, 8, 0x5e89db),
    0x60dd8b: (0x10, 0x44, 0x60dd9d, 0, 4, 0x60dd7a),
}
ROLE_HOLDS = {0x4afa4a, 0x50cda1, 0x510f8e}
# The preceding producer is still a stop. Its address argument witnesses only
# the local object's provenance, never completion or initialization of a word.
PRODUCER = {
    0x4afa4a: (0x4afa32, 8, 8), 0x50cda1: (0x50cd8c, 4, 4),
    0x510f8e: (0x510f79, 4, 4), 0x5e89e8: (0x5e89d6, 8, 8),
    0x60dd8b: (0x60dd75, 4, 8),
}
# Additional closed slices, for matched returns or direct nested continuation.
EXTRA = {
    TARGET: (TARGET, TARGET),
    0x5a6dd0: (0x5a6eef, 0x5a6dd0), 0x5a74f0: (0x5a7556, 0x5a74f0),
    0x5e8680: (0x5e8695, 0x5e8680), 0x5e8a2e: (0x5e8a34, 0x5e89b0),
    0x5edad1: (0x5edb1b, 0x5ed440), 0x817bf0: (0x817c31, 0x817bf0),
}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def sha(blob):
    return hashlib.sha256(blob).hexdigest()


def pinned(path, digest):
    data = path.read_bytes()
    require(sha(data) == digest, f'wrong SHA256 {path}')
    return data


def tsv(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')


def pe_check(image, watch):
    # In this pinned PE32 the first three sections' file-backed RVA == offset.
    pe = struct.unpack_from('<I', image, 60)[0]
    require(image[pe:pe+6] == b'PE\0\0L\x01' and struct.unpack_from('<I', image, pe+52)[0] == BASE,
            'not the reviewed PE32 base')
    section = pe + 24 + struct.unpack_from('<H', image, pe+20)[0]
    name, size, start, raw, off = struct.unpack_from('<8sIIII', image, section)
    require(name.rstrip(b'\0') == b'.text' and start == off == 4096 and raw >= size, 'text map')
    imports, length = struct.unpack_from('<II', image, pe+128)
    found = []
    for pos in range(imports, imports+length, 20):
        ilt, _, _, dll, iat = struct.unpack_from('<5I', image, pos)
        if not iat:
            break
        for j in range(0, len(image)-ilt, 4):
            entry = struct.unpack_from('<I', image, ilt+j)[0]
            if not entry:
                break
            if entry & 0x80000000:
                continue
            if image.startswith(b'd3dx9_36.dll\0', dll) and image.startswith(b'D3DXMatrixTranspose\0', entry+2):
                require(image[iat+j:iat+j+4] == image[ilt+j:ilt+j+4], 'bound IAT')
                found.append((pos, ilt+j, entry, BASE+iat+j))
    require(found == [(0x606d94, 0x6077fc, 0x60b404, SLOT)], 'import identity')
    text = image[start:start+size]
    require(image.startswith(b'\xff\x25' + struct.pack('<I', SLOT), TARGET-BASE)
            and text.count(struct.pack('<I', SLOT)) == 1, 'thunk or slot references')
    direct, incoming, parents = [], [], []
    for hit in re.finditer(rb'(?=([\xe8\xe9]|\x0f[\x80-\x8f]))', text):
        j = hit.start() + len(hit[1])
        if j + 4 > size:
            continue
        src = BASE + start + hit.start()
        dst = BASE + start + j + 4 + struct.unpack_from('<i', text, j)[0]
        if dst == TARGET and hit[1] == b'\xe8':
            direct.append(src)
        if dst in watch:
            incoming.append((src, dst))
        if dst == 0x5e89b0:
            parents.append(src)
    require(direct == list(SITES) and parents == [0x5edad1], 'raw direct census')
    require(incoming == [(0x5c71ac, 0x5c7120)], 'near control ingress')
    # Unaligned absolute addresses anywhere in the file, not just relocations.
    require(not any(struct.pack('<I', va) in image for va in watch), 'address-taken setup or resume')
    for pc, (lo, _, _, prefix) in SITES.items():
        require(image[lo-BASE:pc-BASE] == bytes.fromhex(prefix), f'raw setup {pc:#x}')


def windows(export):
    filename = export/'indexed/sho.text.jsonl.gz'
    listing = pinned(filename, LISTING)
    widths = pinned(filename.with_suffix('.gz.widths'), WIDTHS)
    pinned(filename.with_suffix('.gz.registers.tsv'), REGS)
    index = tsv(pinned(filename.with_suffix('.gz.tsv'), INDEX))
    spans = {first: (last, owner) for first, owner, last, _ in SITES.values()} | EXTRA
    for pc, (start, _, _) in PRODUCER.items():
        spans[start] = (0x60dd81 if pc == 0x60dd8b else SELF[pc][-1], SITES[pc][1])
    typed, owners, hashes = {}, {}, {}
    for row in index:
        local = [lo for lo in spans if lo & ~65535 == int(row['band_va'], 16)]
        if not local:
            continue
        offset = int(row['file_offset'])
        data = gzip.decompress(listing[offset:offset+int(row['compressed_bytes'])])
        for lo in local:
            high, owner = spans[lo]
            i = data.index(f'\n[{lo},'.encode())+1
            j = data.index(b'\n', data.index(f'\n[{high},'.encode())+1)+1
            s = int(row['widths_offset']) + data.count(b'["space",', 0, i)
            start = s
            cursor = lo
            for line in data[i:j].splitlines():
                a, n, form, graph = json.loads(line)
                require(a == cursor and a not in typed and 0 < n <= 15, 'noncontiguous graph')
                count = line.count(b'["space",')
                selectors = widths[s:s+count]
                require(len(selectors) == count and all(k in (4, 8) for k in selectors), 'selector slice')
                typed[a] = (n, form, graph, selectors)
                owners[a] = owner
                cursor += n
                s += count
            hashes[hex(lo)] = {'through': hex(high), 'typed': sha(data[i:j]), 'widths': widths[start:s].hex()}
    require(len(hashes) == len(spans), 'missing window')
    return typed, owners, hashes


def ownership(root, export, typed, owners):
    # Independently join every byte, including the complete resume instruction.
    ranges = sorted((a, a+n, owners[a]) for a, (n, *_) in typed.items())
    watch = {a: [] for first, end, _ in ranges for a in range(first, end)}
    for row in tsv(pinned(export/'functions.tsv', OWNERS)):
        owner = int(row['entry_va'], 16)
        for extent in row['inclusive_ranges'].split(';'):
            first, last = (int(q, 16) for q in extent.split('-'))
            if last < ranges[0][0] or first >= ranges[-1][1]:
                continue
            for addr in range(first, last+1):
                if addr in watch:
                    watch[addr].append((owner, row['thunk']))
    for first, end, owner in ranges:
        expected = [(owner, '1' if owner == TARGET else '0')] if owner else []
        require(all(watch[a] == expected for a in range(first, end)), f'body overlap {first:#x}')
    for row in tsv(pinned(root/'tools/offline/checkpoints.tsv', POLICY)):
        if row['image'] == 'sho':
            vas = (row['primary_va']+' '+row['additional_evidence_vas']).split()
            require(not any(int(v, 16) in watch for v in vas if v != '-'), 'checkpoint overlap')


# Structural witnesses only. Selector widths belong to the exporter space token;
# the stored value and guest address are both four bytes, not eight.
def reg(i):
    return ['register', i, 4]


def const(i):
    return ['const', i, 4]


SPACE, SP = ['space', 'ram', 0], reg(16)
DOWN = ['INT_SUB', SP, [SP, const(4)]]


def push(src):
    temp = ['unique', 267520, 4]
    return 1, 'PUSH', [['COPY', temp, [reg(src)]], DOWN, ['STORE', None, [SPACE, SP, temp]]], b'\x08'


def lea(dst, displacement):
    large = displacement > 127
    temp = ['unique', 32512 if large else 30208, 4]
    return (7 if large else 4, 'LEA', [['INT_ADD', temp, [const(displacement), SP]],
                                      ['COPY', reg(dst), [temp]]], b'')


def direct(pc, target):
    return (5, 'CALL', [DOWN, ['STORE', None, [SPACE, SP, const(pc+5)]],
                        ['CALL', None, [['ram', target, 4]]]], b'\x08')


def check_identity(actual, expected, pc):
    # No bool/int or float/int coercion, even for nested offsets and widths.
    require(actual[3] == expected[3] and json.dumps(actual[:3]) == json.dumps(expected[:3]),
            f'typed witness {pc:#x}')


def check_local(offset, reserve, saved):
    require(offset % 4 == 0 and saved <= offset and offset+64 <= saved+reserve, 'not a full local')
    return offset+8


def frames(image, typed):
    check_identity(typed[TARGET], (6, 'JMP', [['BRANCHIND', None, [['ram', SLOT, 4]]]], b''), TARGET)
    deltas = {}
    for pc, (first, owner, _, _) in SITES.items():
        check_identity(typed[pc], direct(pc, TARGET), pc)
        if pc not in SELF:
            continue
        disp, reserve, use, extra, dest, stop = SELF[pc]
        producer, base, depth = PRODUCER[pc]
        setup = [lea(base, disp+depth), push(base)]
        if depth == 4:
            setup.extend(((2, 'MOV', [['COPY', reg(8), [reg(base)]]], b''), push(8)))
        cursor = producer
        for expected in setup:
            check_identity(typed[cursor], expected, cursor)
            cursor += expected[0]
        require(cursor == stop, 'prior matrix address setup')
        check_identity(typed[stop], direct(stop, 0x696cac if depth == 4 else 0x696ca6), stop)
        if pc == 0x60dd8b:
            require(image[stop+5-BASE:first-BASE] == bytes.fromhex('85c0740f'), 'producer success split')
            check_identity(typed[0x60dd81], (2, 'JZ', [['CBRANCH', None,
                           [['ram', 0x60dd92, 4], ['register', 518, 1]]]], b''), 0x60dd81)
        else:
            require(stop+5 == first, 'preceding resume')
        prologue = image[owner-BASE:owner-BASE+37]
        require(prologue.startswith(bytes.fromhex('558bec83e4f0')), 'frame alignment')
        seh = reserve > 0x100
        if seh:
            require(prologue[6:9] == b'\x6a\xff\x68' and prologue[13:20] == bytes.fromhex('64a10000000050')
                    and prologue[29:37] == bytes.fromhex('a18841a10033c450'), 'SEH and cookie')
        alloc = b'\x81\xec'+struct.pack('<I', reserve) if reserve > 127 else b'\x83\xec'+bytes([reserve])
        require(prologue.startswith(alloc+b'\x53\x56\x57', 20 if seh else 6), 'local reservation')
        delta = check_local(disp, reserve, 16 if seh else 12)
        src, dst = (8, 0) if pc == 0x60dd8b else (0, 4)
        cursor = first
        for expected in (lea(src, disp), push(src), (2, 'MOV', [['COPY', reg(dst), [reg(src)]]], b''), push(dst)):
            check_identity(typed[cursor], expected, cursor)
            cursor += expected[0]
        require(cursor == pc, 'unexpected gap or cleanup')
        # The consumer addresses the identical stack object under stdcall(pop=8).
        check_identity(typed[use], lea(dest, disp+extra), use)
        cursor = use + typed[use][0]
        if pc == 0x60dd8b:
            # The intervening LEA addresses an unrelated EBX field in ESI;
            # neither the ECX use nor its relative ESP base can be redefined.
            temp = ['unique', 26112, 4]
            other = (3, 'LEA', [['INT_ADD', temp, [reg(12), const(20)]],
                                ['COPY', reg(24), [temp]]], b'')
            check_identity(typed[cursor], other, cursor)
            cursor += other[0]
        check_identity(typed[cursor], push(dest), cursor)
        deltas[pc] = delta
    return deltas


FLAGS = {512, 514, 516, 518, 519, 523}
FP_STATUS = set(range(0x1090, 0x1094))
VOLATILE = (set(range(12)) | FLAGS | FP_STATUS |
            {i+j for i in range(0x1200, 0x1400, 64) for j in range(16)})


def first_read(graph, stale):
    # Initially include EAX to detect any dependency even on the defined result.
    # Byte sets are structural read/write metadata only, never register values.
    bad = set()
    for _, out, inputs in graph:
        for space, index, width in inputs:
            if space != 'register':
                continue
            touched = set(range(index, index+width))
            if touched.intersection(range(0x280, 0x284)):
                touched.update(FLAGS)
            if touched.intersection((0x10a2, 0x10a3)):
                touched.update(FP_STATUS)
            bad.update(stale & touched)
        if out and out[0] == 'register':
            stale.difference_update(range(out[1], out[1]+out[2]))
    return bad


def continuation(typed, detail):
    # Explicit blocks, both outcomes of each split, with matched direct returns.
    # The REP self-edge has no first-iteration-dependent incoming definition.
    paths = {
        0x4afa4a: [[(0x4afa4f, 0x4afa64)]],
        0x5c712b: [[(0x5c7130, 0x5c7136)]],
        0x7f4d6e: [[(0x7f4d73, 0x7f4d7f)]],
        0x5e89e8: [[(0x5e89ed, 0x5e8a0d), (0x5e8680, 0x5e8695)],
                   [(0x5e89ed, 0x5e89f2), (0x5e8a2e, 0x5e8a34), (0x5edad6, 0x5edb1b), (0x817bf0, 0x817c31)]],
        0x60dd8b: [[(0x60dd90, 0x60dd90), (0x60dd9d, 0x60ddaa)]],
    }
    for pc, last in ((0x50cda1, 0x50cdc3), (0x510f8e, 0x510fb0)):
        paths[pc] = [[(pc+5, pc+5), (0x5a74f0, 0x5a751b), (0x5a7542, 0x5a7556), (pc+10, last)],
                     [(pc+5, pc+5), (0x5a74f0, 0x5a7530), (0x5a6dd0, 0x5a6eef)]]
    for pc, target in ((0x5edad1, 0x5e89b0), (0x5a7530, 0x5a6dd0), (0x5edb1b, 0x817bf0),
                       (0x5e8a0d, 0x5e8680), (0x50cda6, 0x5a74f0), (0x510f93, 0x5a74f0)):
        require(detail[pc] == ('call', target), 'nested call join')
        check_identity(typed[pc], direct(pc, target), pc)
    for pc, target in ((0x5a751b, 0x5a7542), (0x5e89f2, 0x5e8a2e), (0x60dd90, 0x60dd9d), (0x5edb03, 0x5edb03)):
        require(detail[pc] == ('branch', target), 'branch evidence')
    for ret in (0x5a7556, 0x5e8a34):
        require(detail[ret] == ('ret', None) and typed[ret][0:2] == (1, 'RET'), 'return join')
    evidence = {}
    for pc, alternatives in paths.items():
        sinks = []
        for path in alternatives:
            stale = VOLATILE.copy()
            for lo, high in path:
                va = lo
                while va <= high:
                    n, _, graph, _ = typed[va]
                    bad = first_read(graph, stale)
                    if pc in SELF:
                        require(not bad, f'volatile or result dependency {pc:#x} at {va:#x}')
                    elif bad:
                        require(va == SITES[pc][2] and bad == FLAGS - {516}, 'different held read')
                    if va == high:
                        break
                    va += n
                require(va == high, 'block endpoint')
            if pc in SELF:
                require(detail[va][0] == ('service' if va == 0x5a6eef else 'stop'), 'changed sink')
            else:
                require(bad == FLAGS - {516}, 'lost prior-flag witness')
            sinks.append(hex(va))
        evidence[hex(pc)] = sinks
    return evidence


def inventory_pins(deltas):
    # Reconstruct the two local evidence files independently of any approval.
    tuples, offsets = hashlib.sha256(HEADER), hashlib.sha256(DELTA_HEADER)
    for pc, delta in sorted(deltas.items()):
        owner = SITES[pc][1]
        tuples.update(f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t{TARGET:#x}\t{SLOT:#x}\tmatrix_transpose\n'.encode())
        offsets.update(f'{pc:#x}\t{delta:#x}\t{delta:#x}\n'.encode())
    return {'proposed.tsv': tuples.hexdigest(), 'deltas.tsv': offsets.hexdigest()}


def select(raw, digest, deltas):
    require(sha(raw) == digest and raw.startswith(HEADER), 'approval pin or header')
    result = {}
    last_pc = 0
    for line in raw[len(HEADER):].splitlines(keepends=True):
        fields = line.rstrip(b'\n').decode('ascii').split('\t')
        require(len(fields) == 6 and fields[5] in SERVICES, 'unknown service or field count')
        service = fields[5]
        pc, owner, resume, target, slot = [int(x, 16) for x in fields[:5]]
        canonical = f'{pc:#x}\t{owner:#x}\t{resume:#x}\t{target:#x}\t{slot:#x}\t{service}\n'
        require(line == canonical.encode() and last_pc < pc <= 0xfffffffa and 0 < owner <= pc
                and resume == pc+5 and (target, slot) == SERVICES[service][:2], 'noncanonical or changed tuple')
        if pc in SITES or target == TARGET:
            require(target == TARGET and pc in deltas and SITES[pc][1] == owner, 'unconfirmed transpose tuple')
            require(pc not in ROLE_HOLDS, 'independent transpose veto')
        result[pc] = owner, target, service
        last_pc = pc
    return result


def check_deltas(raw, selected, deltas):
    require(raw.startswith(DELTA_HEADER), 'delta header')
    lines = raw[len(DELTA_HEADER):].splitlines(keepends=True)
    require(len(lines) == len(selected), 'delta cardinality')
    for pc, line in zip(selected, lines):
        va, out, src = (int(q, 16) for q in line.split(b'\t'))
        require(line == f'{pc:#x}\t{out:#x}\t{src:#x}\n'.encode() and va == pc, 'unordered delta')
        if pc in deltas:
            require(src == out == deltas[pc], 'not exact self local')
        else:
            require(src == 0 and 0 <= out <= 0xffffffff and not out % 4, 'affine delta shape')


def call_line(pc, owner, target, after):
    kind, why = ('service', '') if after else ('stop', 'call-thunk')
    return f'{pc:#x}\t5\t3\t{owner:#x}\tCALL\t{kind}\t{target:#x}\t{why}\n'.encode()


def project_services(base, selected):
    header = b'va\tservice\timport\n'
    require(base.startswith(header), 'services header')
    table = {int(line.partition(b'\t')[0], 16): line for line in base[len(header):].splitlines(keepends=True)}
    for va, (_, _, service) in selected.items():
        require(va not in table, 'overwrites a service')
        table[va] = f'{va:#x}\t{service}\td3dx9_36.dll!{SERVICES[service][2]}\n'.encode()
    return header + b''.join(table[k] for k in sorted(table))


def dispatch(program, watch):
    # Read published address triples only. The conditional return to 5edad6 is
    # not a reachability assertion; the immediately prior inverse remains held.
    edges = set()
    for match in re.finditer(rb'^\{(0x[\da-f]+),(0x[\da-f]+),(0x[\da-f]+)(?:,FrameAction::[^}]+)?\},$', program, re.M):
        a, b, c = (int(k, 16) for k in match.groups())
        require(b not in watch and c not in watch and a not in SELF, 'published entry into collar')
        edges.add((a, b, c))
    require(len(edges) == 61385, 'edge count')
    for owner, parent in ((0x5e89b0, 0x5edad1), (0x60dd50, 0x58a169)):
        require({e for e in edges if e[1] == owner} == {(parent, owner, parent+5)}, 'caller census')
    for pc, target in ((0x5a7530, 0x5a6dd0), (0x5edb1b, 0x817bf0), (0x5e8a0d, 0x5e8680),
                       (0x50cda6, 0x5a74f0), (0x510f93, 0x5a74f0)):
        require((pc, target, pc+5) in edges, 'unpublished matched edge')


def ledger(directory, files, selected, typed, owners, watch):
    # Single scan, hash only the exact stop->service substitution. No write into
    # either predecessor or any post tree; no body or operation interpretation.
    before, projected = hashlib.sha256(), hashlib.sha256()
    detail, arrivals, parents = {}, [], []
    prior = {v[-1] for v in SELF.values()}
    interest = typed.keys() | selected.keys() | {pc+5 for pc in selected}
    with (directory/'sites.tsv').open('rb') as stream:
        for line in stream:
            before.update(line)
            if line.startswith(b'0x'):
                address, size, count, body, form, kind, dst, reason = line.rstrip(b'\n').split(b'\t')
                pc = int(address, 16)
                target = int(dst, 16) if dst else None
                if target in watch:
                    arrivals.append((pc, target))
                if target == 0x5e89b0:
                    parents.append(pc)
                if pc in interest:
                    owner = int(body, 16) if body else None
                    detail[pc] = kind.decode(), target
                    if pc in typed:
                        n, name, graph, _ = typed[pc]
                        require((int(size), int(count), owner, form.decode()) == (n, len(graph), owners[pc], name),
                                f'typed ledger join {pc:#x}')
                    if pc in SITES:
                        require((kind, target, reason) == (b'stop', TARGET, b'call-thunk'), 'changed transpose stop')
                    if pc in selected:
                        expected_owner, to, _ = selected[pc]
                        require(line == call_line(pc, expected_owner, to, False), 'not a reviewed near stop')
                        line = call_line(pc, expected_owner, to, True)
                    if pc-5 in selected:
                        require(owner == selected[pc-5][0], 'ownerless or split resume')
            projected.update(line)
    require(before.hexdigest() == files['sites.tsv'] and detail.keys() == interest, 'baseline census')
    require(arrivals == [(0x5c71ac, 0x5c7120)] and parents == [0x5edad1], 'unexpected ledger ingress')
    require(detail[TARGET] == ('stop', None) and all(detail[p][0] == 'stop' for p in prior), 'lost surrounding stop')
    return detail, projected.hexdigest()


def post_check(directory, base, expected_sites, expected_services, approval):
    catalog = json.loads((directory/'generated.json').read_bytes())
    files = catalog['files']
    require(files['sites.tsv'] == expected_sites and files['services.tsv'] == sha(expected_services),
            'post ledger projection')
    with (directory/'sites.tsv').open('rb') as stream:
        require(hashlib.file_digest(stream, 'sha256').hexdigest() == expected_sites, 'post sites')
    require((directory/'services.tsv').read_bytes() == expected_services, 'post services')
    for key in ('client', 'policy', 'listing', 'functions'):
        require(catalog['inputs'][key] == base['inputs'][key], 'post input drift')
    approval_name = 'runs/sho-matrix-data-913311e/approved.tsv'
    if approval == sha(HEADER) and catalog == base:
        require(expected_sites == base['files']['sites.tsv'], 'nonempty identity')
    else:
        require(catalog['inputs']['compiler'].get(approval_name) == approval, 'post approval not sealed')
    for name in ('program.cpp', 'unlisted.bin', 'gaps.tsv'):
        require(files[name] == base['files'][name], f'post {name} drift')
        pinned(directory/name, files[name])
    kernels = lambda table: {k:v for k,v in table.items() if k.startswith('operations/')}
    require(kernels(files) == kernels(base['files']), 'operation catalog drift')


def run(args):
    root = args.root
    catsha, run_name, index_sha = PRE[args.baseline_sha]
    require(catsha == args.baseline_catalog_sha, 'wrong predecessor pair')
    index = json.loads(pinned(root/'runs'/run_name/'INDEX.json', index_sha))['integrity']
    require(index['generated/generated.json'] == catsha and index['generated/sites.tsv'] == args.baseline_sha,
            'predecessor seal')
    catalog = json.loads(pinned(args.baseline/'generated.json', catsha))
    files = catalog['files']
    require(files['sites.tsv'] == args.baseline_sha, 'catalog disagreement')
    export = root/EXPORT
    image = pinned(root/EXE, PE_SHA)
    typed, owners, hashes = windows(export)
    watch = {a for pc, (lo, _, _, _) in SITES.items() for a in range(lo, pc+5+typed[pc+5][0])}
    pe_check(image, watch)
    # A resume instruction may itself CALL (50cda6, 510f93), but its own
    # resume must be beyond the watched interval, not inside another setup.
    dispatch(pinned(args.baseline/'program.cpp', files['program.cpp']), watch)
    ownership(root, export, typed, owners)
    deltas = frames(image, typed)
    selected = {}
    if args.approved:
        selected = select(args.approved.read_bytes(), args.approved_sha, deltas)
        sibling = args.approved.with_name('deltas.tsv')
        if sibling.is_file():
            check_deltas(sibling.read_bytes(), selected, deltas)
    detail, projection = ledger(args.baseline, files, selected, typed, owners, watch)
    sinks = continuation(typed, detail)
    prior_services = pinned(args.baseline/'services.tsv', files['services.tsv'])
    require(b'0x5a6eef\tmemory_set\tMSVCR80.dll!memset\n' in prior_services, 'changed nested boundary')
    services = project_services(prior_services, selected)
    if args.post:
        post_check(args.post, catalog, projection, services, args.approved_sha)
    return {'baseline': args.baseline_sha, 'catalog': catsha, 'input': args.approved_sha,
            'local_only': inventory_pins(deltas),
            'projection_only': {'sites.tsv': projection, 'services.tsv': sha(services)} if args.approved else None,
            'post_sites': projection if args.post else None, 'self_frame_deltas': {hex(p):hex(v) for p,v in deltas.items()},
            'local_holds': {'0x5c712b':'prior flags 0x5c7136', '0x7f4d6e':'prior flags 0x7f4d7f',
                            '0x7fa7bc':'listed unowned setup, call and resume'},
            'external_holds': list(map(hex, sorted(ROLE_HOLDS))),
            'selected_transpose': [hex(pc) for pc in selected if pc in deltas],
            'continuation_terminals': sinks, 'witnesses': hashes}


def controls():
    # Original synthetic interval and metadata controls only. No operation
    # evaluation; register facts below are fictitious graph annotations.
    refused = []
    def deny(label, fn, *args):
        try:
            fn(*args)
        except ValueError:
            refused.append(label)
        else:
            raise AssertionError('accepted '+label)
    require(check_local(36, 88, 12) == 44, 'end-inclusive local')
    deny('saved word', check_local, 8, 88, 12)
    deny('one byte beyond local', check_local, 36, 87, 12)
    deny('misaligned local', check_local, 33, 88, 12)
    rows = {0x120: (0x100, 0x180, 'matrix_transpose')}
    plans = {0x120: 44}
    good = DELTA_HEADER + b'0x120\t0x2c\t0x2c\n'
    check_deltas(good, rows, plans)
    for name, record in (('partial source', b'0x120\t0x2c\t0x30\n'), ('wrong identical location', b'0x120\t0x28\t0x28\n'),
                         ('heap substitution', b'0x120\t0x0\t0x0\n'), ('wrong PC', b'0x121\t0x2c\t0x2c\n')):
        deny(name, check_deltas, DELTA_HEADER+record, rows, plans)
    ref = (3, 'sample', [['annotation', None, [['payload', 2, 1]]]], b'\x04')
    deny('selector width', check_identity, (*ref[:3], b'\x08'), ref, 0x122)
    deny('width type', check_identity, (3, 'sample', [['annotation', None, [['payload', 2, True]]]], b'\x04'), ref, 0x122)
    stale = {4, 5, 6, 7, 512, 0x1093}
    graph = [['output annotation', ['register', 4, 2], []],
             ['input annotation', None, [reg(4), reg(0x280), ['register', 0x10a2, 2]]]]
    require(first_read(graph, stale) == {6, 7, 512, 0x1093}, 'partial kill/aggregate flag aliases')
    deny('wrong pin', select, HEADER, '0'*64, {})
    record = b'0x120\t0x100\t0x125\t0x696d0c\t0x8a49b4\tmatrix_transpose\n'
    for label, bad in (('same import wrong PC', record), ('wrong resume', record.replace(b'125', b'124')),
                       ('alias label', record.replace(b'transpose', b'scaling')), ('CRLF', record[:-1]+b'\r\n')):
        blob = HEADER+bad
        deny(label, select, blob, sha(blob), {})
    services = b'va\tservice\timport\n0x120\tfictitious\tunused\n'
    deny('replace unrelated service', project_services, services, rows)
    # Exact placement, existing entries and service spelling are all significant.
    prior = b'va\tservice\timport\n0x100\tfictitious\tearlier\n0x130\tfictitious\tlater\n'
    expected = (b'va\tservice\timport\n0x100\tfictitious\tearlier\n'
                b'0x120\tmatrix_transpose\td3dx9_36.dll!D3DXMatrixTranspose\n0x130\tfictitious\tlater\n')
    require(project_services(prior, rows) == expected, 'service publication order and scope')
    return {'rejections': refused, 'additional_checks': ['exact upper edge', 'self alias',
                                                         'partial kill/packed flags', 'ordered insertion']}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--baseline', type=Path)
    parser.add_argument('--baseline-sha')
    parser.add_argument('--baseline-catalog-sha')
    parser.add_argument('--approved', type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--post', type=Path)
    parser.add_argument('--controls', action='store_true')
    args = parser.parse_args()
    if args.controls:
        require(not any((args.baseline, args.baseline_sha, args.baseline_catalog_sha, args.approved,
                         args.approved_sha, args.post)), 'controls are separate')
        report = controls()
    else:
        if not all((args.baseline, args.baseline_sha, args.baseline_catalog_sha)):
            parser.error('baseline and both SHA pins are required')
        if bool(args.approved) != bool(args.approved_sha) or (args.post and not args.approved):
            parser.error('supply both approval arguments for pre/post, neither for inventory only')
        report = run(args)
    print(json.dumps(report, indent=2, sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError, KeyError, struct.error) as error:
        raise SystemExit(f'refused: {error}') from error
