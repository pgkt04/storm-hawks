"""Independent static evidence for W36's two deferred W31 roots. No guest evaluation."""
import argparse
import csv
import gzip
import io
import json
import re
import struct
from collections import Counter
from hashlib import sha256
from pathlib import Path
from typing import NamedTuple

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
PRIOR = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
W34 = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
W35 = '11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51'
PRODUCT_CATALOG = '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95'
PRODUCT_FILE = 'runs/sho-matrix-product-913311e/approved.tsv'
PRODUCT = 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8'
PRODUCT_SITES = {pc:('matrix_product','d3dx9_36.dll!D3DXMatrixMultiply') for pc in (0x50cd7f,0x50cd94,0x5693a1)}
HEADER = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
CREATE, CLOSE, WAIT, RELEASE = 0x8a40fc, 0x8a40f8, 0x8a40f4, 0x8a40f0
NAMES = {CREATE: 'KERNEL32.dll!CreateMutexA', CLOSE: 'KERNEL32.dll!CloseHandle',
         WAIT: 'KERNEL32.dll!WaitForSingleObject', RELEASE: 'KERNEL32.dll!ReleaseMutex',
         0x8a40b0: 'KERNEL32.dll!CreateSemaphoreA', 0x8a4658: 'MSVCR80.dll!??_V@YAXPAX@Z',
         0x8a4564: 'MSVCR80.dll!_decode_pointer', 0x8a4568: 'MSVCR80.dll!_onexit'}


class Root(NamedTuple):
    slot: int
    owner: int
    cell: int
    exit: int
    root_sha: str
    exit_sha: str
    # (direct cell load, stopped wait, direct cell reload, stopped release)
    readers: tuple

    def row(self):
        o, e = self.owner, self.exit
        return (f'{o+6:#x}\t{o:#x}\t{o+12:#x}\t{CREATE:#x}\tmutex_create\t{o+17:#x}\t'
                f'{self.cell:#x}\t{o+29:#x}\t{e:#x}\t{e+45:#x}\n').encode('ascii')


ROOTS = (
    Root(1641, 0x89a350, 0xa6ecd0, 0x8a2b40,
         '455f261b80353fc6ac4634087a63ecbdf6bae221b2f6ca864b46b3d17464b42e',
         '025f04e431f50fc333ff8f3342dadd18a1691897238678250f62997c0b2982cb',
         ((0x7b4920,0x7b4937,0x7b496a,0x7b4978), (0x7b4990,0x7b4998,0x7b49aa,0x7b49bd),
          (0x7bdda9,0x7bddbb,0x7bddee,0x7bddfb), (0x7bf6a3,0x7bf6bc,0x7bf6ee,0x7bf6fb),
          (0x7c2aff,0x7c2b07,0x7c2b15,0x7c2b29))),
    Root(1643, 0x89a390, 0xa6ed38, 0x8a2b80,
         '0ae771a694a8c61ec90edfd6241b733ddbfd1ba37db2cb88aae3af6afbbe8160',
         '809dbcbf9e80bd64c8db9353cad81402ced60e327e27100f7943e551df7b423b',
         ((0x7c51c0,0x7c51c9,0x7c5200,0x7c520d), (0x7c5220,0x7c5228,0x7c523a,0x7c524d),
          (0x7c5fec,0x7c5ff4,0x7c6002,0x7c6015))))
SPANS = {a: n for r in ROOTS for a, n in ((r.owner, 36), (r.exit, 52))}
HOT = {v: a for a, n in SPANS.items() for v in range(a, a+n)}
PROPOSAL = HEADER + b''.join(r.row() for r in ROOTS)
# Interoperability only. Require the other pair's exact projection for the combined diff;
# this proof does not qualify either semaphore.
SEMAPHORES = (
    b'0x89725b\t0x897250\t0x897261\t0x8a40b0\tsemaphore_create\t0x897266\t0xa67558\t0x89726b\t0x8a1340\t0x8a1346\n',
    b'0x89728b\t0x897280\t0x897291\t0x8a40b0\tsemaphore_create\t0x897296\t0xa6755c\t0x89729b\t0x8a1350\t0x8a1356\n')
UNIVERSE = SEMAPHORES + tuple(r.row() for r in ROOTS)


def check(ok, reason):
    if not ok:
        raise ValueError(reason)


def digest(data):
    return sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    check(digest(data) == expected, f'wrong pin: {path}')
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def selection(raw, expected):
    check(digest(raw) == expected, 'approval digest')
    chosen = [row for row in UNIVERSE if row in raw]
    check(raw == HEADER + b''.join(chosen), 'noncanonical or unqualified projection')
    return {int(r['pc'], 16): (r['service'], NAMES[int(r['slot'], 16)]) for r in table(raw)}


def le(value):
    return struct.pack('<I', value)


def frame(r, root, shutdown):
    # Entire owner ranges, including the adjacent byte write and alignment LEA.
    c, e = r.cell, r.exit
    before = bytes.fromhex('6a00 6a00 6a00 ff15fc408a00 68') + le(e) + b'\xa3' + le(c)
    after = bytes.fromhex('c605') + le(c+4) + bytes.fromhex('00 e8')
    check(root == before + after + struct.pack('<i', 0x694c8c-r.owner-34) + b'\x59\xc3', 'root bytes')
    head = b'\xa1' + le(c-8) + bytes.fromhex('85c0 741e 56 8d9b00000000 8b30 50 e8')
    loop = struct.pack('<i', 0x69501a-e-24) + bytes.fromhex('83c404 85f6 8bc6 a3') + le(c-8)
    tail = bytes.fromhex('75ea 5e a1') + le(c) + bytes.fromhex('50 ff15f8408a00 c3')
    check(shutdown == head + loop + tail, 'extended shutdown bytes')


def image_proof(b, ledger):
    u32 = lambda pos: struct.unpack_from('<I', b, pos)[0]
    opt = u32(60)+24
    check(b[opt-24:opt-18] == b'PE\0\0L\x01' and b[opt:opt+2] == b'\x0b\x01' and
          u32(opt+28) == 0x400000 and u32(opt+16) == 0x294faa, 'PE32 base/entry')
    sections = {}
    for pos in range(opt+224, opt+224+5*40, 40):
        name = b[pos:pos+8].rstrip(b'\0')
        sections[name] = tuple(u32(pos+i) for i in (12,8,20,16,36))
    check(sections[b'.data'] == (0x60d000,0x67b24,0x60d000,0x47000,0xc0000040), 'RW zero-fill')
    for name in (b'.text', b'.rdata', b'.data'):
        va, _, off, _, _ = sections[name]
        check(va == off, 'PE raw mapping')
    names = {}
    string = lambda pos: b[pos:b.index(b'\0', pos)].decode('ascii')
    for pos in range(u32(opt+104), u32(opt+104)+u32(opt+108), 20):
        ilt, _, _, dll, iat = struct.unpack_from('<IIIII', b, pos)
        if not dll:
            break
        for i in range(0, 4096, 4):
            ref = u32(ilt+i)
            if not ref:
                break
            if ref < 0x80000000:
                symbol = string(dll)+'!'+string(ref+2)
                if symbol in NAMES.values():
                    check(u32(iat+i) == ref and symbol not in names, 'ILT/IAT join')
                    names[symbol] = 0x400000+iat+i
    check(names == {v:k for k,v in NAMES.items()}, 'provider identities')
    check(b[0x294d97:0x294da8] == bytes.fromhex('68d0688a00 68484a8a00 e888090000 5959'), 'table setup')
    check(b[0x294c8c:0x294c9e] == bytes.fromhex('ff742404 e858ffffff f7d8 1bc0 f7d8 59 48 c3'), 'registration')
    check(b[0x29501a:0x295020] == bytes.fromhex('ff2558468a00'), 'array deletion thunk')
    slots = {i: v for i,(v,) in enumerate(struct.iter_unpack('<I', b[0x4a4a48:0x4a68d0])) if v}
    rows = list(table(ledger))
    check(len(rows) == len(slots) == len(set(slots.values())) == 1301 and
          [(int(x['slot_index']), int(x['slot_va'],16), int(x['root'],16)) for x in rows] ==
          [(i, 0x8a4a48+4*i, v) for i,v in slots.items()], 'constructor ledger')
    expected_literals = {}
    for r in ROOTS:
        o, e, c = r.owner, r.exit, r.cell
        item = next(row for row in rows if row['root'] == hex(o))
        check(slots[r.slot] == o and item['class'] == 'blocked-certain' and item['first_owner'] == hex(o) and
              item['first_site'] == hex(o+6) and item['first_effect'] == 'import:'+NAMES[CREATE] and
              item['call_path'] == '' and item['earlier_optional'] == item['earlier_never_return'] == '0', 'first effect')
        check(c % 4 == 0 and 0xa54000 <= c-8 and c+5 <= 0xa74b24, 'global extent')
        frame(r, b[o-0x400000:o-0x400000+36], b[e-0x400000:e-0x400000+52])
        expected_literals.update({o:[0x8a4a48+4*r.slot], e:[o+13]})
        refs = [o+18, e+40]
        for load, wait, reload, release in r.readers:
            for va, call, iat in ((load, wait, WAIT), (reload, release, RELEASE)):
                off = va-0x400000
                refs.append(va + (1 if b[off] == 0xa1 else 2))
                check(b.startswith(b'\xff\x15'+le(iat), call-0x400000), 'reader import')
        expected_literals[c] = sorted(refs)
    found = {}
    for name in (b'.text',b'.rdata',b'.data',b'.tls'):
        va, vs, off, size, _ = sections[name]
        for v in (*HOT, *(r.cell+i for r in ROOTS for i in range(4))):
            key = le(v)
            p = b.find(key, off, off+min(vs,size))
            while p != -1:
                found.setdefault(v, []).append(0x400000+va+p-off)
                p = b.find(key, p+1, off+min(vs,size))
    check(found == expected_literals, 'unaligned initialized code/data pointers')


def owners_proof(raw):
    required = {**SPANS, 0x694c8c:18, 0x694bed:150, 0x69501a:6, 0x69557c:69, 0x6955c1:20, 0x69572e:6}
    names = {0x694c8c:'_atexit', 0x694bed:'__onexit', 0x69501a:'operator_delete[]',
             0x69557c:'__SEH_prolog4', 0x6955c1:'__SEH_epilog4', 0x69572e:'initterm'}
    counts = Counter()
    for row in table(raw):
        for item in row['inclusive_ranges'].split(';'):
            lo, hi = (int(x,16) for x in item.split('-'))
            for va, size in required.items():
                if lo < va+size and hi >= va:
                    check(int(row['entry_va'],16) == lo == va and hi == va+size-1 and
                          int(row['body_byte_count']) == size and row['inclusive_ranges'] == item and
                          row['thunk'] == str(int(va in (0x69501a,0x69572e))) and
                          row['name'] == names.get(va,f'FUN_{va:08x}'), 'foreign owner or wrong role')
                    counts[va] += 1
    check(counts == Counter(required.keys()), 'missing owner')


def windows():
    for r in ROOTS:
        yield r.owner, 36, 10, r.root_sha, '08'*8
        yield r.exit, 52, 18, r.exit_sha, '0804080808080808'
    yield 0x69501a,6,1,'f42f272207470873e347efee7b2324142c3d691f7756781870dd06f089f5ea94',''
    yield 0x694c8c,18,8,'b9b6049eaf91265cf1c6c46d69a8f20cc5760ed502775b550d260463ce0efd99','0408080808'
    yield 0x694bed,150,44,'77a6d245668f1eddee3d5bb8a90c52b19ad01dbfbcf7639a3ae502e4d891bca7','080808080808040408080808080804040404040808040808040808040808040408080408080408040808'
    yield 0x694d97,17,5,'aaf063825990550a770b7fe3ea04ae5168e94842f221e3f87c1e44bdd23bded1','08'*5
    yield 0x69557c,69,21,'864a14c93655e378d14c7cae7808e53c7fd8f2505be7d93213980ea1a7879c8d','08040804040808080404040404080404080404040408'
    yield 0x6955c1,20,11,'b157fe94e389748d85d7090454dc08442f1d69db6911b0e0c5edd1220b0160df','04040808080808080808'
    yield 0x69572e,6,1,'df168d3d24fa37740757277c5387c8a6f5d09e5f5295c9397bc66e971e540058',''


def window(spec, lines, selectors):
    start, length, count, pin, widths = spec
    check(digest(lines) == pin and selectors == bytes.fromhex(widths), f'typed graph/selector {start:#x}')
    rows = [json.loads(x) for x in lines.splitlines()]
    pc = start
    for va,n,_,_ in rows:
        check(va == pc, 'noncontiguous graph')
        pc += n
    check(len(rows) == count and pc == start+length, 'full graph extent')
    return rows


def consumer(data, cell, start, call, slot):
    # This is a static def/use join. The imported call remains a stop; neither
    # the register contents nor any computed address is inferred here.
    lo = data.index(f'[{start},'.encode())
    hi = data.index(b'\n',data.index(f'[{call},'.encode(),lo))
    rows = [json.loads(line) for line in data[lo:hi].splitlines()]
    first, *middle, last = rows
    reg = first[3][0][1]
    check(reg[0] == 'register' and reg[2] == 4 and first[3] == [['COPY',reg,[['ram',cell,4]]]],'reader origin')
    push = ['COPY',['unique',267520,4],[reg]]
    pushes = [i for i,(_,_,mn,ops) in enumerate(middle) if mn == 'PUSH' and ops[0] == push]
    check(len(pushes) == 1 and all(mn in ('PUSH','MOV','LEA','ADD') for _,_,mn,_ in middle), 'reader push')
    j = pushes[0]
    for _,_,_,ops in middle[:j]:
        for _,out,_ in ops:
            if out and out[0] == 'register':
                check(out[1]+out[2] <= reg[1] or out[1] >= reg[1]+4, 'reader clobber')
    check(not any(mn == 'PUSH' for _,_,mn,_ in middle[j+1:]) and last[:3] == [call,6,'CALL'] and
          last[3][0] == ['COPY',['unique',388864,4],[['ram',slot,4]]] and
          last[3][-1] == ['CALLIND',None,[['unique',388864,4]]], 'held use')


def listing_proof(directory):
    path = directory / 'indexed/sho.text.jsonl.gz'
    index = pinned(path.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    widths = pinned(path.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    pinned(path.with_suffix('.gz.registers.tsv'),'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489')
    packed = pinned(path, LISTING)
    # Every absolute RAM node has width <=8. Filter only complete operand records
    # near the protected spans, including the seven bytes before each cell.
    candidate = re.compile(rb'\["(?:ram|const)",(?:10939\d{3}|9020\d{3}|9055\d{3}),\d+\]')
    ram = re.compile(rb'\["ram",\d+,([1248])\]')
    accesses, windows_seen, rows = Counter(), {}, {}
    for item in table(index):
        base, start, n = int(item['band_va'],16), int(item['file_offset']), int(item['compressed_bytes'])
        data = gzip.decompress(packed[start:start+n])
        check(data.count(b'["ram",') == len(ram.findall(data)), 'unaccounted explicit RAM width')
        for r in ROOTS:
            for load,wait,reload,release in r.readers:
                if load & ~65535 == base:
                    consumer(data,r.cell,load,wait,WAIT)
                    consumer(data,r.cell,reload,release,RELEASE)
        for spec in windows():
            first, _, count, _, _ = spec
            if first & ~65535 != base:
                continue
            begin = data.index(f'[{first},'.encode())
            end = begin
            for _ in range(count):
                end = data.index(b'\n', end)+1
            lo = int(item['widths_offset']) + data.count(b'["space",',0,begin)
            hi = lo + data.count(b'["space",',begin,end)
            lines, selectors = data[begin:end], widths[lo:hi]
            for row in window(spec,lines,selectors):
                rows[row[0]] = row
            windows_seen[first] = (spec,lines,selectors)
        last = -1
        for match in candidate.finditer(data):
            begin = data.rfind(b'\n',0,match.start())+1
            if begin == last:
                continue
            last = begin
            pc,_,mn,ops = json.loads(data[begin:data.index(b'\n', begin)])
            for op,out,args in ops:
                for i,node in enumerate([out,*args]):
                    if not node or node[0] not in ('ram','const'):
                        continue
                    space,addr,size = node
                    if addr in HOT:
                        check(pc in HOT and (HOT[addr] == HOT[pc] or any(
                            pc == r.owner+12 and addr == r.exit for r in ROOTS)), 'outside graph ingress')
                    for r in ROOTS:
                        if addr < r.cell+4 and addr + (size if space == 'ram' else 1) > r.cell:
                            check(space == 'ram' and addr == r.cell and size == 4 and op == 'COPY' and mn == 'MOV',
                                  'interior alias, width or address-taken')
                            accesses[pc, r.cell, i == 0] += 1
    expected = Counter()
    for r in ROOTS:
        expected[r.owner+17,r.cell,True] += 1
        expected[r.exit+39,r.cell,False] += 1
        for a,_,b,_ in r.readers:
            expected[a,r.cell,False] += 1
            expected[b,r.cell,False] += 1
    check(accesses == expected and set(windows_seen) == {s[0] for s in windows()}, 'absolute access census or missing window')
    return rows, windows_seen


def roles(rows):
    result = {}
    for pc, size, mn, ops in rows.values():
        owner = HOT.get(pc)
        if owner is None:
            # The only setup before the first _decode_pointer hold is linear
            # register forwarding, a paired SEH helper and the argument PUSH.
            if pc in (0x694c8c,0x694c90):
                owner = 0x694c8c
            elif 0x694bed <= pc <= 0x694bf9:
                owner = 0x694bed
            elif 0x69557c <= pc <= 0x6955c0:
                owner = 0x69557c
            else:
                continue
        kind, target, why = 'native', '', ''
        if mn == 'RET':
            kind = 'ret'
        elif mn == 'CALL':
            if size == 6:
                kind, why = 'stop', 'import:'+NAMES[CREATE if pc == owner+6 else CLOSE]
            elif pc == owner+19:
                kind, target, why = 'stop', '0x69501a', 'call-thunk'
            else:
                kind = 'call'
                target = {0x694c90:'0x694bed', 0x694bf4:'0x69557c'}.get(pc,'0x694c8c')
        elif mn in ('JZ','JNZ'):
            kind, target = 'branch', hex(owner+(39 if mn == 'JZ' else 16))
        result[pc] = f'{pc:#x}\t{size}\t{len(ops)}\t{owner:#x}\t{mn}\t{kind}\t{target}\t{why}\n'.encode()
    check(len(result) == 56+2+4+21, 'scope count')
    return result


def ingress(sites, expected, switch_rows):
    wanted = dict(expected)
    stops = {0x694da1:'offline:crt.constructor_dispatch', 0x69572e:'indirect-or-local-branch',
             0x694bff:'import-value:'+NAMES[0x8a4564],
             0x694c05:'not-near-direct-call',0x694c13:'import:'+NAMES[0x8a4568],0x69501a:'indirect-or-local-branch',
             0x88e82a:'import:MSVCP80.dll!',0x88e845:'import:MSVCP80.dll!'}
    for pc in (0x5b631f,0x5bf50a):
        stops[pc] = 'import-value:'+NAMES[CREATE]
    for pc in (0x5b6331,0x5b6391,0x5bf513,0x5bf564):
        stops[pc] = 'not-near-direct-call'
    for r in ROOTS:
        for _, w, _, rel in r.readers:
            stops[w], stops[rel] = 'import:'+NAMES[WAIT], 'import:'+NAMES[RELEASE]
    switches = {int(r['pc'],16): [int(v,16) for v in r['targets'].split(',')]+[int(r['default'],16)]
                for r in table(switch_rows)}
    check(set(switches) == {0x72a846,0x72aad2}, 'switch identities')
    for line in sites:
        va,n,_,_,mn,kind,dst,reason = line.rstrip(b'\n').split(b'\t')
        pc = int(va,16)
        if pc in HOT or pc in expected:
            check(line == wanted.pop(pc,None), f'wrong role {pc:#x}')
        if pc in stops:
            check(kind == b'stop' and reason.startswith(stops.pop(pc).encode()), f'held effect {pc:#x}')
        if kind == b'switch':
            check(pc in switches and not any(t in HOT for t in switches.pop(pc)), 'switch ingress')
        if dst and int(dst,16) in HOT:
            check(pc in HOT and HOT[pc] == HOT[int(dst,16)], 'direct ingress')
        end = pc+int(n)
        if end in HOT and not (kind in (b'ret',b'switch') or mn == b'JMP'):
            check(pc in HOT and HOT[pc] == HOT[end], 'fallthrough or resume ingress')
    check(not wanted and not stops and not switches, 'missing role or denial')


class Artifact:
    def __init__(self, directory, manifest_sha=None, sites_sha=None):
        self.path = directory
        raw = (directory/'generated.json').read_bytes()
        check(manifest_sha is None or digest(raw) == manifest_sha, 'catalog')
        meta = json.loads(raw)
        inputs = meta['inputs']
        check((inputs['client'],inputs['functions'],inputs['listing'],inputs['policy']) ==
              (IMAGE, OWNERS, LISTING, POLICY), 'input provenance')
        check(inputs['compiler']['runs/sho-mutex-issuance-913311e/approved.tsv'] == PRIOR and
              inputs['compiler']['tools/lift/whole/mutex_calls.py'] == '14f53740d00ab920660aaf9cb3023bcafd10c46fea7bb060a84e38f86632b36f', 'changed W31')
        self.product = inputs['compiler'].get(PRODUCT_FILE)
        self.pins = meta['files']
        check(sites_sha is None or self.pins['sites.tsv'] == sites_sha, 'baseline sites pin')
        self.switches = self.get('switches.tsv')
        check(digest(self.switches) == SWITCHES, 'switch sidecar')
        image = self.get('image_data.json')
        check(digest(image) == 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8' and
              digest(self.get('image_data.cpp')) == json.loads(image)['source_sha256'], 'guest image')
        self.services = self.get('services.tsv')
        self.functions = self.get('functions.tsv')
        self.program = json.loads(self.get('program.json'))
        check(self.program['entry'] == '0x694faa' and self.program['verified_frame_edges'] == 16 and
              digest(self.get('program.cpp')) == '7a077c0a28426c49264cb9425807ccbc4afee5ad7c718559e3be13a3f2db41de',
              'changed call/return edges, SEH frame or entry roles')
        self.check_saves()

    def get(self, name):
        return pinned(self.path/name, self.pins[name])

    def check_saves(self):
        band = self.get('bands/00890000.cpp')
        for r in ROOTS:
            pc = r.owner+12
            fragment = (f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind=native\n'
                        f'op_PUSH_d0c2eb326264bb66(m,{pc:#x},{r.exit:#x}u,0x4u);\n'
                        f'case {pc+5:#x}:\n// guest {pc+5:#x} size=5 ops=1 kind=native\n'
                        f'op_MOV_89ffe8f6a817ff77(m,{pc+5:#x},{r.cell:#x}u);\n').encode()
            check(band.count(fragment) == 1, 'literal push and actual save visibility')
        for name, pin in (('operations/8.cpp','cad78bd32d974591b886fb4f9c4b1f03aa6abab8c48832acee7b3e2354f044d6'),
                          ('operations/d.cpp','c05b16712d1d0e0011263275a35f38b37d1d90e7a5353f676c145021f24654d6')):
            check(digest(self.get(name)) == pin, 'changed ordinary push/save operations')


def service_table(data):
    check(data.startswith(b'va\tservice\timport\n'), 'services header')
    mapping = {int(r['va'],16):(r['service'],r['import']) for r in table(data)}
    check(data == b'va\tservice\timport\n'+b''.join(f'{v:#x}\t{s}\t{i}\n'.encode()
          for v,(s,i) in sorted(mapping.items())), 'malformed services')
    return mapping


def verify_projection(new, expected):
    check(expected == (new.pins['sites.tsv'],digest(new.services),digest(new.functions),new.program), 'scope delta')
    new.get('sites.tsv')  # require physical content, not just the claimed catalog digest


def compare_band(old, new, chosen):
    # Both inputs are bytes of existing generated source. Only the exact CALL
    # statement and its metadata line may differ. No source is generated here.
    p, q = 0, 0
    for pc, (service, provider) in sorted(chosen.items()):
        prefix = f'case {pc:#x}:\n// guest {pc:#x} size=6 ops=4 kind='.encode()
        a, b = old.index(prefix,p)+len(prefix), new.index(prefix,q)+len(prefix)
        check(old[p:a] == new[q:b] and old.startswith(f'stop\nreturn stop({pc:#x},"CALL","import:{provider}"); // '.encode(),a),
              'caller context or stop')
        effect = f'service\nlocal_call(m,{pc:#x},Service::{service});\n'.encode()
        check(new.startswith(effect,b), 'unexpected service statement')
        p, q = old.index(b'\n',a+5)+1, b+len(effect)
    check(old[p:] == new[q:], 'unapproved caller code change')


def post_proof(old, post, selected, projected):
    verify_projection(post,projected)
    caller = 'bands/00890000.cpp'
    mutable = {caller, 'program.json','sites.tsv','services.tsv','functions.tsv'}
    check(old.product == post.product and old.pins.keys() == post.pins.keys() and
          all(old.pins[k] == post.pins[k] for k in old.pins.keys()-mutable), 'unrelated generated delta')
    compare_band(old.get(caller),post.get(caller),selected)
    for n in (0x5b,0x69,0x72,0x7b,0x7c,0x8a):
        post.get(f'bands/00{n:02x}0000.cpp')


def site_projection(sites, changes, product):
    if product:
        check(changes == PRODUCT_SITES, 'not the W35 delta')
    stat, owners = sha256(), Counter()
    view = memoryview(sites)
    offset = 0
    for pc, name in sorted(changes.items()):
        pos = sites.index(f'\n{pc:#x}\t'.encode(),offset)+1
        end = sites.index(b'\n',pos)
        fields = sites[pos:end].split(b'\t')
        if product:
            shape = [b'5',b'3',b'CALL',b'stop',b'0x696cac',b'call-thunk']
        else:
            shape = [b'6',b'4',b'CALL',b'stop',b'',b'import:'+name[1].encode()]
        check(fields[1:3]+fields[4:] == shape, 'change origin')
        owners[int(fields[3],16)] += 1
        stat.update(view[offset:pos])
        stat.update(b'\t'.join(fields[:5] + [b'service',fields[6],b'']))
        offset = end
    stat.update(view[offset:])
    return stat.hexdigest(),owners


def projection(old, changes, product=False):
    before = service_table(old.services)
    check(not changes.keys() & before.keys(), 'already a service')
    services = b'va\tservice\timport\n'+b''.join(f'{v:#x}\t{s}\t{i}\n'.encode()
                for v,(s,i) in sorted((before|changes).items()))
    sites, owners = site_projection(old.get('sites.tsv'),changes,product)
    expected = sha256()
    cleared = 0
    for line in io.BytesIO(old.functions):
        if line[:1] == b'0' and int(line[:8],16) in owners:
            head, prior = line.rsplit(b'\t',1)
            count = int(prior)-owners.pop(int(line[:8],16))
            check(count >= 0, 'owner stop underflow')
            cleared += count == 0
            line = head + b'\t' + str(count).encode() + b'\n'
        expected.update(line)
    check(not owners, 'missing effect owner')
    kinds = old.program['kinds'].copy()
    kinds['stop'] -= len(changes)
    kinds['service'] += len(changes)
    stops = old.program['stops'].copy()
    for _, provider in changes.values():
        stops['call-thunk' if product else 'import:'+provider] -= 1
    program = dict(old.program,kinds=kinds,stops=stops,functions_with_stops=old.program['functions_with_stops']-cleared,
                   local_effects=len(before)+len(changes))
    return sites,digest(services),expected.hexdigest(),program


def controls(img, frames, expected, switches):
    failures = 0
    def reject(fn, *args):
        nonlocal failures
        try:
            fn(*args)
        except ValueError:
            failures += 1
        else:
            raise AssertionError(f'accepted negative: {fn.__name__}')

    for mask in range(16):
        good = HEADER + b''.join(row for i,row in enumerate(UNIVERSE) if mask & (1<<i))
        check(len(selection(good,digest(good))) == mask.bit_count(), 'incorrect subset')
    for bad in (b'',HEADER[:-1],PROPOSAL[:-1],PROPOSAL.replace(b'\n',b'\r\n'),PROPOSAL+b'\n',
                PROPOSAL+UNIVERSE[3],HEADER+UNIVERSE[3]+UNIVERSE[2],HEADER+UNIVERSE[2].upper()):
        reject(selection,bad,digest(bad))
    reject(selection, PROPOSAL, '0'*64)
    for i in range(10):
        parts = UNIVERSE[2].split(b'\t')
        parts[i] = b'0x1' if i != 4 else b'semaphore_create'
        bad = HEADER+b'\t'.join(parts).rstrip(b'\n')+b'\n'
        reject(selection,bad,digest(bad))
    # Byte and operand negatives are compared as data only.
    for r in ROOTS:
        lo, hi = r.owner-0x400000, r.exit-0x400000
        body, exit_body = img[lo:lo+36],img[hi:hi+52]
        for original, other, is_exit in ((body,exit_body,False),(exit_body,body,True)):
            for i in range(len(original)):
                bad = original[:i]+bytes([original[i]^1])+original[i+1:]
                reject(frame,r,other if is_exit else bad,bad if is_exit else other)
    for spec, lines, selectors in frames.values():
        for i in range(len(selectors)):
            changed = selectors[:i]+bytes([selectors[i]^12])+selectors[i+1:]
            reject(window,spec,lines,changed)
        for line in lines.splitlines():
            row = json.loads(line)
            # Change one input's address or register identity while preserving
            # PC, length, mnemonic, operator count and operand widths.
            operand = row[3][-1][2][-1]
            check(type(operand[1]) is int, 'unexpected negative fixture')
            operand[1] ^= 1
            changed = json.dumps(row,separators=(',',':')).encode('ascii')
            reject(window,spec,lines.replace(line,changed,1),selectors)
    # Demand a specific early rejection, not the expected missing rows at EOF.
    def bad_edge(line, sidecar=switches):
        try:
            ingress([line],expected,sidecar)
        except ValueError as err:
            if str(err) == 'missing role or denial':
                raise AssertionError('forged edge was tolerated') from err
            raise
    for r in ROOTS:
        for pc in (r.owner+6,r.exit+19,r.exit+45):
            reject(bad_edge,expected[pc].replace(b'\tstop\t',b'\tservice\t'))
        for pc in (r.exit+7,r.exit+36):
            reject(bad_edge,expected[pc].replace(b'\tbranch\t',b'\tnative\t'))
        for dst in (r.owner,r.owner+7,r.owner+17,r.exit+39,r.exit+45):
            reject(bad_edge,f'0x401000\t5\t3\t0x401000\tCALL\tcall\t{dst:#x}\t\n'.encode())
        reject(bad_edge,f'{r.owner-1:#x}\t1\t1\t0x401000\tMOV\tnative\t\t\n'.encode())
    switch = b'0x72a846\t7\t4\t0x72a740\tJMP\tswitch\t\t\n'
    for original in (b'0x72a891',b'0x72a86f'):
        reject(bad_edge,switch,switches.replace(original,b'0x89a35d'))
    for pc in (0x694bff,0x694da1,0x69501a,0x7b4937,0x7c6015,0x5b631f,0x5bf513):
        reject(bad_edge,f'{pc:#x}\t6\t4\t0x401000\tCALL\tservice\t\t\n'.encode())
    entry = b'0x1200\t6\t4\t0x1100\tCALL\tstop\t\timport:KERNEL32.dll!CreateMutexA\n'
    hold = b'0x1300\t6\t4\t0x1280\tCALL\tstop\t\timport:KERNEL32.dll!CloseHandle\n'
    inputs = b'header\n'+entry+hold
    changes = {0x1200: ('mutex_create',NAMES[CREATE])}
    check(site_projection(inputs, changes, False) ==
          (digest(b'header\n0x1200\t6\t4\t0x1100\tCALL\tservice\t\t\n'+hold),Counter([0x1100])), 'synthetic post extent')
    for bad in (inputs.replace(b'CreateMutexA',b'CloseHandle'),inputs.replace(b'stop',b'service'),
                inputs.replace(b'\t6\t4\t',b'\t5\t3\t')):
        reject(site_projection,bad,changes,False)
    reject(site_projection,inputs,changes,True)
    prefix = b'case 0x1200:\n// guest 0x1200 size=6 ops=4 kind='
    old = prefix+b'stop\nreturn stop(0x1200,"CALL","import:KERNEL32.dll!CreateMutexA"); // test\nrest\n'
    new = prefix+b'service\nlocal_call(m,0x1200,Service::mutex_create);\nrest\n'
    compare_band(old,new,changes)
    for bad in (old,new.replace(b'mutex_create',b'semaphore_create'),new[:-1],b'changed\n'+new):
        reject(compare_band,old,bad,changes)
    return failures


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for opt in ('root','baseline','approved','post','propose'):
        parser.add_argument('--'+opt,type=Path, required=opt in ('root','baseline'))
    for opt in ('baseline-sha','baseline-catalog-sha','approved-sha'):
        parser.add_argument('--'+opt,required=opt.startswith('baseline'))
    parser.add_argument('--controls',action='store_true')
    a = parser.parse_args()
    check(bool(a.approved) == bool(a.approved_sha) and (not a.post or a.approved), 'approval path and external pin required together')
    root = a.root
    w34 = root/'runs/sho-switch-data-913311e'
    export = root/'runs/sho-script-owners-913311e/export'
    idx = json.loads(pinned(w34/'INDEX.json','66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'))
    check(idx['integrity']['generated/sites.tsv'] == W34 and idx['integrity']['generated/generated.json'] == CATALOG,'anchor')
    report = json.loads(pinned(w34/'checks/constructors.json',idx['integrity']['checks/constructors.json']))
    check(report['authorized'] is False and report['roots'] == 1301 and report['sites_sha256'] == W34 and
          report['switches_sha256'] == SWITCHES and report['dispatch_gate'] ==
          {'site':'0x694da1','reason':'offline:crt.constructor_dispatch'} and report['first_blocked_slot'] ==
          {'index':1,'root':'0x694c9e','effect':'import-value:'+NAMES[0x8a4564],'site':'0x694bff'}, 'dormancy')
    ledger = pinned(w34/'checks/constructors.tsv','6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16')
    img = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    image_proof(img,ledger)
    owners_proof(pinned(export/'functions.tsv', OWNERS))
    policy = table(pinned(root/'tools/offline/checkpoints.tsv', POLICY))
    denied = {int(x,16) for row in policy if row['image']=='sho' for field in ('primary_va','additional_evidence_vas')
              for x in re.findall(r'\b(?:0x)?[0-9a-fA-F]{6,8}\b',row[field])}
    check(len(denied) == 177 and 0x694da1 in denied and not denied.intersection(HOT), 'checkpoint overlap')
    rows, frames = listing_proof(export)
    anchor = Artifact(w34/'generated',CATALOG,W34)
    expected = roles(rows)
    sites = anchor.get('sites.tsv')
    stream = io.BytesIO(sites)
    next(stream)
    ingress(stream, expected, anchor.switches)
    stream.close()
    del sites
    prior = pinned(root/'runs/sho-mutex-issuance-913311e/approved.tsv', PRIOR)
    known = {int(r['pc'],16):('mutex_create',NAMES[CREATE]) for r in table(prior)}
    services = service_table(anchor.services)
    check(len(known) == 17 and len(services) == 1961 and {k:v for k,v in services.items() if v[0] in
          ('mutex_create','semaphore_create')} == known and not services.keys() & HOT.keys(), 'prior grant')
    receipts = list(table(prior+b''.join(UNIVERSE)))
    for field in ('pc','cell','save'):
        check(len({r[field] for r in receipts}) == 21, 'prior alias')
    check((a.baseline_sha,a.baseline_catalog_sha) in ((W34,CATALOG),(W35,PRODUCT_CATALOG)), 'unreviewed baseline')
    if a.baseline.resolve() == anchor.path.resolve():
        check(a.baseline_sha == W34,'W34 digest')
        baseline = anchor
    else:
        baseline = Artifact(a.baseline,a.baseline_catalog_sha,a.baseline_sha)
    if a.baseline_sha == W35:
        pinned(root/PRODUCT_FILE,PRODUCT)
        check(baseline.product == PRODUCT, 'W35 approval')
        verify_projection(baseline, projection(anchor,PRODUCT_SITES,product=True))
    chosen = selection(a.approved.read_bytes(),a.approved_sha) if a.approved else {}
    projected = projection(baseline,chosen)
    if a.post:
        post_proof(baseline,Artifact(a.post),chosen,projected)
    n = controls(img, frames, expected, anchor.switches) if a.controls else 0
    if a.propose:
        a.propose.write_bytes(PROPOSAL)
    print(json.dumps(dict(proposal=digest(PROPOSAL),baseline=a.baseline_sha,slots=[r.slot for r in ROOTS],
                          typed_windows=len(frames),protected=len(expected),earlier_mutex=len(known),
                          expected_sites=projected[0], expected_services=projected[1], expected_functions=projected[2],
                          candidate_pcs=list(map(hex,chosen)),post=bool(a.post),negative_controls=n,
                          expected_effects=projected[3]['local_effects'],expected_stops=projected[3]['kinds']['stop'],
                          activated=False),sort_keys=True))


if __name__ == '__main__':
    main()
