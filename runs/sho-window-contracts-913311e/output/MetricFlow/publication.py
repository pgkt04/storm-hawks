"""Static WinMain argument receipt. Run from repo root with Python -I -B. No grants.

Reads only pinned data; no client modules imported, no lifted operations executed.
The two control inventories deliberately include data and undecoded bytes. Neither
inventory can authorize an indirect arrival, callback, return, or service.
"""
import csv
import gzip
import hashlib
import json
import re
import struct
from pathlib import Path

W6 = Path('runs/sho-init-913311e/export/indexed')
W17 = Path('runs/sho-shutdown-913311e/export/functions.tsv')
W18 = Path('runs/sho-lifetime-913311e')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
OWNER, END = 0x4014b0, 0x4016e3
BEGIN, CREATE, CONTINUE = 0x401540, 0x401585, 0x40158b
CLASS, TITLE, CELL = 0x8a694c, 0x8a6930, 0xa0d00c
LOAD, WINDOW, REGISTER, METRICS = 0x8a4844, 0x8a4848, 0x8a484c, 0x8a4850
MODULE = 'USER32.dll'
IMPORTS = {LOAD: 'LoadCursorA', WINDOW: 'CreateWindowExA', REGISTER: 'RegisterClassA',
           METRICS: 'GetSystemMetrics', 0x8a4854: 'ShowWindow', 0x8a4890: 'UpdateWindow'}


def need(condition, message):
    if not condition:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, digest, manifest):
    with path.open('rb') as stream:
        need(hashlib.file_digest(stream, 'sha256').hexdigest() == digest, f'hash: {path}')
    manifest[path.as_posix()] = digest
    return path


class PE:
    def __init__(self, data):
        self.data = data
        pe, = struct.unpack_from('<I', data, 60)
        machine, count = struct.unpack_from('<HH', data, pe+4)
        size, = struct.unpack_from('<H', data, pe+20)
        opt = pe+24
        need(data[pe:pe+4] == b'PE\0\0' and machine == 0x14c and data[opt:opt+2] == b'\x0b\x01', 'PE32')
        self.base, = struct.unpack_from('<I', data, opt+28)
        self.sections = []
        for index in range(count):
            name, extent, rva, length, offset, rights = struct.unpack_from('<8sIIII12xI', data, opt+size+40*index)
            self.sections.append((name.rstrip(b'\0').decode(), self.base+rva, min(extent, length), offset, length, rights))
        self.imports = struct.unpack_from('<II', data, opt+104)
        self.iat = struct.unpack_from('<II', data, opt+192)

    def locate(self, va, length):
        selected = [(offset+va-start, name, rights) for name, start, size, offset, _, rights in self.sections
                    if start <= va and va+length <= start+size]
        need(len(selected) == 1, f'file-backed interval: {va:#x}')
        return selected[0]

    def read(self, va, length):
        p = self.locate(va, length)[0]
        return self.data[p:p+length]

    def word(self, va):
        return int.from_bytes(self.read(va, 4), 'little')

    def string(self, va, bound):
        raw = self.read(va, bound)
        return raw[:raw.index(0)+1]

    def imports_receipt(self):
        rva, length = self.imports
        start, size = self.iat
        records = {}
        for descriptor in range(self.base+rva, self.base+rva+length-19, 20):
            ilt, _, _, module, iat = struct.unpack('<IIIII', self.read(descriptor, 20))
            if not module:
                break
            if self.string(self.base+module, 64) != MODULE.encode()+b'\0':
                continue
            for slot in IMPORTS:
                delta = slot - self.base - iat
                need(0 <= delta and delta % 4 == 0 and start <= iat+delta <= start+size-4, 'slot extent')
                need(ilt and hex(slot) not in records and self.locate(slot, 4)[2] == 0x40000040, 'ambiguous or writable IAT')
                name = self.word(self.base+ilt+delta)
                need(0 < name < 0x80000000 and self.word(slot) == name, 'IAT/ILT disagreement')
                need(self.string(self.base+name+2, 64) == IMPORTS[slot].encode()+b'\0', 'import name')
                records[hex(slot)] = dict(symbol=MODULE+'!'+IMPORTS[slot], descriptor=hex(descriptor),
                                          ilt=hex(self.base+ilt+delta), hint_name_rva=hex(name))
        need(len(records) == len(IMPORTS), 'missing imports')
        return records

    def words(self, intervals):
        # All alignments, all five sections including raw padding. Use only the
        # possible high halves to avoid interpreting unrelated bytes as words.
        halves = {struct.pack('<H', h) for a, b in intervals for h in range(a >> 16, ((b-1) >> 16)+1)}
        pattern = rb'(?s)(?=(..(?:' + b'|'.join(re.escape(b) for b in sorted(halves)) + rb')))'
        for _, va, _, p, size, _ in self.sections:
            for match in re.finditer(pattern, memoryview(self.data)[p:p+size]):
                value = int.from_bytes(match[1], 'little')
                if any(a <= value < b for a, b in intervals):
                    yield va+match.start(), value


def gap_edges(pe, path):
    """Same rel8/rel32 opcode families as frozen import_flow; not a decoder."""
    edges = []
    count = 0
    with path.open() as f:
        for row in csv.DictReader(f, delimiter='\t'):
            first, end = (int(row[k], 16) for k in ('start', 'end_exclusive'))
            size = end-first
            need(size == int(row['bytes']) and sha(pe.read(first, size)) == row['sha256'], 'gap range')
            count += size
            offset = pe.locate(first, size)[0]
            for p in range(offset, offset+size):
                op = pe.data[p]
                if op in (0xe8, 0xe9):
                    n, displacement = 5, struct.unpack_from('<i', pe.data, p+1)[0]
                elif op == 0x0f and pe.data[p+1] & 0xf0 == 0x80:
                    n, displacement = 6, struct.unpack_from('<i', pe.data, p+2)[0]
                elif op == 0xeb or op & 0xf0 == 0x70 or 0xe0 <= op <= 0xe3:
                    n, displacement = 2, struct.unpack_from('<b', pe.data, p+1)[0]
                else:
                    continue
                pc = first+p-offset
                dest = (pc+n+displacement) & 0xffffffff
                if OWNER <= dest < END:
                    edges.append((pc, dest))
    need(count == 450402 and not edges, 'unlisted relative arrival')
    return dict(bytes=count, relative_arrivals=edges)


def listing(paths, index, intervals):
    """Global typed alias census; retain only the small owner and named sources."""
    widths = paths['.widths'].read_bytes()
    # Coarse decimal buckets on the pinned compact JSONL. Include starts of
    # overlapping RAM operands even if the operand starts below the interval.
    buckets = {str(h).encode() for a, b in intervals for h in range((a-16)//1000, (b-1)//1000+1)}
    pattern = re.compile(rb'\["(?:const|ram)",(?:' + b'|'.join(sorted(buckets)) + rb')\d{3},')
    rows, aliases, selectors = {}, [], {}
    records = 0
    with paths['.tsv'].open() as table, paths[''].open('rb') as source:
        for band in csv.DictReader(table, delimiter='\t'):
            need(source.tell() == int(band['file_offset']), 'band offset')
            compressed = source.read(int(band['compressed_bytes']))
            need(sha(compressed) == index['bands'][band['band_va']], 'band')
            pos = int(band['widths_offset'])
            limit = pos + int(band['widths_bytes'])
            for line in gzip.decompress(compressed).splitlines():
                records += 1
                pc = int(line[1:line.index(b',')])
                selected = OWNER <= pc < END or 0x694e0c <= pc <= 0x694e24
                if not selected and not pattern.search(line):
                    pos += line.count(b'["space",')
                    continue
                row = json.loads(line)
                for op, out, args in row[3]:
                    for node in (out, *args):
                        if not node or node[0] not in ('const', 'ram'):
                            continue
                        space, address, width = node
                        span = width if space == 'ram' else 1
                        if any(address < b and address+span > a for a, b in intervals):
                            aliases.append((pc, op, 'output' if node is out else 'input', space, address, width))
                    if op in ('LOAD', 'STORE'):
                        need(pos < limit and args[0] == ['space', 'ram', 0], 'missing selector')
                        args[0] = ['const', index['ram_id'], widths[pos]]
                        if selected:
                            selectors.setdefault(pc, []).append((pos, widths[pos]))
                        pos += 1
                if selected:
                    need(pc not in rows, 'duplicate VA')
                    rows[pc] = row
            need(pos == limit, 'band selector coverage')
    need(records == index['export']['instructions'], 'listing count')
    return rows, aliases, selectors


def verify_sites(path, functions, rows):
    with functions.open() as f:
        owners = [r for r in csv.DictReader(f, delimiter='\t') if int(r['entry_va'],16) == OWNER]
    need(len(owners) == 1 and owners[0]['thunk'] == '0', 'owner')
    need(owners[0]['inclusive_ranges'] == '004014b0-00401659;00401660-004016e2', 'body')
    sites = {}
    with path.open('rb') as f:
        for line in f:
            if not line.startswith((b'0x401', b'0x694e')):
                continue
            va, n, ops, owner, mnemonic, kind, target, reason = line.decode().rstrip('\r\n').split('\t')
            pc = int(va, 16)
            if pc not in rows:
                continue
            row = rows[pc]
            need(int(n) == row[1] and int(ops) == len(row[3]) and mnemonic == row[2], f'site {va}')
            need(int(owner, 16) == (OWNER if pc < END else 0x694ce9), 'owner disagreement')
            sites[pc] = (kind, target, reason)
    need(sites.keys() == rows.keys(), 'site coverage')
    need(sites[0x694e24] == ('call', hex(OWNER), ''), 'startup edge')
    for addr in (0x4014ec, 0x40153a):
        need(sites[addr] == ('branch', '0x401630', ''), 'guard edge')
    return sites


RAM = ['const', 417, 8]
ESP = ['register', 16, 4]
DOWN = ['INT_SUB', ESP, [ESP, ['const', 4, 4]]]


def check_push(row, code):
    pc, size, form, ops = row
    need(form == 'PUSH' and len(ops) == 3 and size == len(code), f'push form {pc:#x}')
    copy, tmp, sources = ops[0]
    need(copy == 'COPY' and tmp[0] == 'unique' and tmp[2] == 4 and len(sources) == 1, 'push copy')
    need(ops[1:] == [DOWN, ['STORE', None, [RAM, ESP, tmp]]], f'push shape {pc:#x}')
    if size == 1 and 0x50 <= code[0] <= 0x57:
        expected = ['register', (code[0]-0x50)*4, 4]
    elif size in (2, 5) and code[0] == (0x6a if size == 2 else 0x68):
        expected = ['const', int.from_bytes(code[1:], 'little', signed=True) & 0xffffffff, 4]
    else:
        raise ValueError('unknown push encoding')
    need(sources == [expected], 'push operand')
    return expected


def check_call(row, code, slot=None):
    pc, size, form, ops = row
    need(form == 'CALL' and len(ops) == 4 and size == len(code), 'call form')
    tmp = ops[0][1]
    expected = b'\xff\xd6' if slot is None else b'\xff\x15'+struct.pack('<I', slot)
    src = ['register', 24, 4] if slot is None else ['ram', slot, 4]
    need(code == expected and tmp[0] == 'unique' and tmp[2] == 4, 'call bytes')
    need(ops == [['COPY', tmp, [src]], DOWN, ['STORE', None, [RAM, ESP, ['const', pc+size, 4]]],
                 ['CALLIND', None, [tmp]]], 'sealed call operands')


def publication(pe, rows, sites, selectors):
    def code(pc):
        return pe.read(pc, rows[pc][1])

    def copy(pc, dest, source):
        need(rows[pc][3] == [['COPY', ['register', dest, 4], [source]]], f'copy {pc:#x}')

    digest = sha(pe.read(BEGIN, CONTINUE-BEGIN))
    need(digest == '6322ed0144cecfebecf14fdcdf5b80430ed864560861f439528c82d4ede43be0', 'publication bytes')
    need(code(0x401537) == b'\x66\x85\xc0' and rows[0x401537][3][2][2] == [['register', 0, 2]]*2, 'AX guard')
    need(rows[0x40153a][3] == [['CBRANCH', None, [['ram', 0x401630, 4], ['register', 518, 1]]]], 'JZ guard')
    need(code(0x4014f2) == bytes.fromhex('8b5d08') and code(0x401524) == bytes.fromhex('895dd8'), 'instance')
    need(check_push(rows[0x694e1f], code(0x694e1f)) == ['const', pe.base, 4], 'PE base argument')
    copy(BEGIN, 24, ['ram', METRICS, 4])
    copy(0x40154c, 28, ['register', 0, 4])
    copy(0x401561, 0, ['ram', CELL, 4])
    copy(0x40158e, 24, ['register', 0, 4])
    need(rows[0x40155b][3][2] == ['INT_ADD', ['register', 0, 4], [['register', 0, 4], ['const', 480, 4]]], 'height')
    lea = rows[0x401566][3]
    a, b, c = [op[1] for op in lea[:3]]
    edi = ['register', 28, 4]
    need(lea == [['INT_ADD', a, [['const', 640, 4], edi]], ['INT_MULT', b, [edi, ['const', 1, 4]]],
                 ['INT_ADD', c, [a,b]], ['COPY', ['register', 8, 4], [c]]], 'width')
    need(sites[BEGIN] == ('stop', '', 'import-value:USER32.dll!GetSystemMetrics'), 'unsealed metric load')
    for pc, slot in ((0x4014fb, LOAD), (0x401531, REGISTER), (CREATE, WINDOW), (0x401595, 0x8a4854), (0x40159c, 0x8a4890)):
        check_call(rows[pc], code(pc), slot)
        need(sites[pc] == ('stop', '', 'import:'+MODULE+'!'+IMPORTS[slot]), 'unexpected IAT grant')
    queries = []
    for push, pc, index, meaning in ((0x401546, 0x401548, 32, 'SM_CXFRAME'),
                                     (0x40154a, 0x40154e, 33, 'SM_CYFRAME'),
                                     (0x401550, 0x401552, 4, 'SM_CYCAPTION')):
        check_call(rows[pc], code(pc))
        need(sites[pc] == ('stop', '', 'not-near-direct-call'), 'unexpected indirect grant')
        need(check_push(rows[push], code(push)) == ['const', index, 4], 'query operand')
        queries.append(dict(push=hex(push), site=hex(pc), index=index, label=meaning, return_word=hex(pc+2)))
    pcs = [pc for pc in rows if BEGIN <= pc < CONTINUE]
    need(all(pc + rows[pc][1] == nxt for pc, nxt in zip(pcs, pcs[1:]+[CONTINUE])), 'slice gap')
    slots = [(hex(pc), pos, width) for pc in pcs for pos, width in selectors.get(pc, ())]
    need([(pos, width) for _, pos, width in slots] == [(i, 8) for i in range(252, 271)], 'width selectors')
    args = [(pc, check_push(rows[pc], code(pc))) for pc in reversed(pcs) if 0x401554 <= pc < CREATE and rows[pc][2] == 'PUSH']
    fields = ('dwExStyle', 'lpClassName', 'lpWindowName', 'dwStyle', 'X', 'Y', 'nWidth', 'nHeight',
              'hWndParent', 'hMenu', 'hInstance', 'lpParam')
    expected = (0, CLASS, 'EAX', 0xcf0000, 0x80000000, 0x80000000, 'EDX', 'EAX', 0, 0, 'EBX', 0)
    registers = {'EAX': 0, 'EDX': 8, 'EBX': 12}
    frame = []
    for i, ((pc, src), field, value) in enumerate(zip(args, fields, expected, strict=True)):
        need(src == (['register', registers[value], 4] if isinstance(value,str) else ['const', value, 4]), field)
        frame.append(dict(argument=field, esp_offset=i*4, push=hex(pc), source=value if isinstance(value,str) else hex(value)))
    # Static labels for matched shapes, never instructions or computed values.
    flow = {'nWidth': '0x401548:EAX -> 0x40154c:EDI -> 0x401566:EDX = 640 + 2*frame_x (dword)',
            'nHeight': '0x401552:EAX -> 0x40155b:EAX = 480 + caption (dword)',
            'unused_result': '0x40154e:EAX has no read before 0x401552; query still required',
            'lpWindowName': '0x401561:EAX <- dword at writable 0xa0d00c, not a pinned string',
            'hInstance': '0x4014f2:EBX <- [EBP+8] from real WinMain frame; preserved through five calls',
            'lpClassName': 'same literal as 0x40152a, not the atom',
            'ESI': '0x401540 nonnumeric import live through 0x401585; overwrite at 0x40158e only after real return'}
    return dict(start=hex(BEGIN), end_exclusive=hex(CONTINUE), bytes=CONTINUE-BEGIN, sha256=digest,
                owner=hex(OWNER), selector_offsets=slots, query_order=queries, create_pre_call=frame, flow=flow,
                stop_sites={hex(pc): reason for pc,(kind,_,reason) in sites.items() if kind=='stop' and OWNER<=pc<0x4015a2})


def report():
    manifest = {}
    idx = json.loads(pinned(W6/'index.json', 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db', manifest).read_bytes())
    paths = {}
    for suffix in ('', '.tsv', '.widths', '.registers.tsv'):
        filename = 'sho.text.jsonl.gz'+suffix
        paths[suffix] = pinned(W6/filename, idx['artifacts'][filename], manifest)
    pe = PE(pinned(IMAGE, idx['sha256'], manifest).read_bytes())
    functions = pinned(W17, '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc', manifest)
    w18 = json.loads(pinned(W18/'INDEX.json', '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e', manifest).read_bytes())
    def sealed(name):
        return pinned(W18/name, w18['integrity'][name], manifest)
    services = sealed('generated/services.tsv').read_bytes()
    need(all(name.encode() not in services for name in IMPORTS.values()), 'service change')
    pages = json.loads(pinned(W18/'generated/image_data.json', 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8', manifest).read_bytes())
    need(pages['iat'] == dict(va=hex(pe.base+pe.iat[0]), bytes=pe.iat[1], policy='zeroed, read-only'), 'guest IAT')
    need(pe.word(CELL) == TITLE and pe.locate(CELL, 4)[2] == 0xc0000040, 'title cell')
    strings = {}
    for va in (TITLE, CLASS):
        data = pe.string(va, 64)
        need(pe.locate(va, len(data))[2] == 0x40000040, 'string rights')
        strings[hex(va)] = dict(bytes_including_nul=len(data), sha256=sha(data))
    intervals = ((OWNER, END), (LOAD, METRICS+4), (TITLE, CLASS+8), (CELL, CELL+4))
    words = list(pe.words(intervals))
    need(not any(OWNER <= dest < 0x401590 for _, dest in words), 'absolute arrival before ESI overwrite')
    gap_path = pinned(W18/'generated/gaps.tsv', '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87', manifest)
    gaps = gap_edges(pe, gap_path)
    rows, aliases, selectors = listing(paths, idx, intervals)
    incoming = [r for r in aliases if not OWNER <= r[0] < END]
    need(incoming == [(0x4016ed, 'COPY', 'input', 'const', 0x401630, 4),
                      (0x4299ba, 'COPY', 'input', 'ram', CELL, 4),
                      (0x694e24, 'CALL', 'input', 'ram', OWNER, 4)], 'external alias inventory')
    need(not any(op in ('BRANCH', 'CBRANCH', 'CALL') and OWNER < addr < 0x401590
                 for _,op,_,_,addr,_ in aliases), 'branch into guard or publication')
    sites = verify_sites(sealed('generated/sites.tsv'), functions, rows)
    block = publication(pe, rows, sites, selectors)
    return dict(status='HOLD', activation=False, permits=[], inputs=manifest, imports=pe.imports_receipt(),
                profile=dict(present=False, authority=False, schema_only='metric_contract.hpp',
                             policy='Complete ordered signed 32-bit pixel declarations, positive and within signed output bounds; not a guest test or a grant.',
                             missing='Stop before binding ESI at 0x401540. Do not publish a number or partial results.'),
                window=dict(held_at=hex(CREATE), proposed_continuation=hex(CONTINUE),
                            activation='Unresolved: WS_VISIBLE absent, no WS_EX_NOACTIVATE request, ShowWindow independently stopped.'),
                guest_iat=pages['iat'], block=block, gaps=gaps,
                outside_owner_operands=[[hex(pc), op, role, space, hex(addr), width] for pc,op,role,space,addr,width in incoming],
                section_absolute_dwords=[[hex(pc),hex(dest)] for pc,dest in words],
                title_pointer=dict(va=hex(CELL), initial=hex(TITLE), rights='read_write', immutable=False), strings=strings,
                constraints=['No supplied client metric profile; no grant at the import load or any indirect call.',
                             'No bypass of CRT, constructors, startup check, cursor, class registration or AX gate.',
                             'Only an explicit per-client immutable snapshot could source all three ordered queries.',
                             'No direct/indirect transfer or callback while the nonnumeric ESI import is live.',
                             'CreateWindowExA remains stopped before any return-store, HWND, callback or activation.'])


if __name__ == '__main__':
    print(json.dumps(report(), indent=2, sort_keys=True))
