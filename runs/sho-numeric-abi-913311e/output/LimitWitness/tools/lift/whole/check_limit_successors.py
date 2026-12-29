"""Read-only x86 float-return witnesses. No IR evaluation, dispatch or admission."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from bisect import bisect_left
from collections import deque
from dataclasses import dataclass
from pathlib import Path

BASE = 0x400000
W25 = Path('runs/sho-allocation-sites-913311e')
W22 = Path('runs/sho-script-owners-913311e/export')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX_SHA = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
GENERATED_SHA = '02c9356181ad9506ddf2bf921d24245d79d853f557b603e53d5e94164b87fb08'
SITES_SHA = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
FUNCTIONS_SHA = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS_SHA = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
OFFSETS_SHA = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
CTORS_SHA = 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
MAX, EPS = 0x8a4284, 0x8a42c8
SLOTS = {MAX: 'max', EPS: 'epsilon'}
IMPORTS = {s: 'MSVCP80.dll!?' + n + '@?$numeric_limits@M@std@@SAMXZ' for s, n in SLOTS.items()}
SERVICES = {s: 'limits_' + n for s, n in SLOTS.items()}
# Identity comes from the physical and decoded census, never from slot alone.
SCOPE = {0x598b77: (0x598680, MAX), 0x598b81: (0x598680, MAX),
         0x59ebba: (0x59eba0, MAX), 0x82058a: (0x81fe60, EPS),
         0x824b75: (0x824900, EPS), 0x898cb1: (0x898cb0, MAX), 0x898cba: (0x898cb0, MAX)}
# Exact instruction boundaries incl. result disposal / first integer redefinitions.
WINDOWS = {
    0x598b77: 'ff1584428a00 d95c2424 ff1584428a00 8b442424 d9e0 8b4c242c d95c2430 8b542430',
    0x59ebba: 'ff1584428a00 d95c2408 8b7638 8b0e 33d2 33ff 3bce 0f84c4000000',
    0x82058a: 'ff15c8428a00 d9442418 d9c9 dff1 ddd8 7702',
    0x824b75: 'ff15c8428a00 d9442430 d9c9 dff1 ddd8 7735',
    0x898cb0: '51 ff1584428a00 d91c24 ff1584428a00 d90424 d91da0b5a600 d91da4b5a600 59 c3',
}
WINDOW_BYTES = frozenset(p for first, words in WINDOWS.items()
                         for p in range(first, first + len(bytes.fromhex(words))))
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
SITE_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
FLAGS = {512, 514, 516, 518, 519, 523}
CLOBBERS = frozenset(range(12)) | FLAGS | {0x1200+64*i+j for i in range(8) for j in range(16)}


class Failure(ValueError):
    pass


def need(ok, msg):
    if not ok:
        raise Failure(msg)


def pin(path, expected):
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest() == expected, f'{path}: digest mismatch')
    return data


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def number(s):
    need(re.fullmatch(rb'0x[1-9a-f][0-9a-f]{0,7}', s) is not None, 'noncanonical address')
    return int(s, 16)


def select(data):
    need(data.startswith(HEADER) and data.endswith(b'\n') and b'\r' not in data, 'approved schema')
    found, last = set(), -1
    for ln in data[len(HEADER):].splitlines():
        cols = ln.split(b'\t'); need(len(cols) == 6, 'approved row width')
        p, owner, resume, target, slot, service = cols
        pc, owner, resume, slot = map(number, (p, owner, resume, slot))
        target = number(target) if target else None
        need(pc > last, 'duplicate or unsorted approved PC'); last = pc
        if pc in SCOPE or slot in SLOTS or service.startswith(b'limits_'):
            need(pc in SCOPE and (owner, slot) == SCOPE[pc] and resume == pc+6 and
                 target is None and service == SERVICES[slot].encode(), f'unproved limits tuple {pc:#x}')
            found.add(pc)
        else:  # Sibling family is separately attested, never interpreted as a limits grant.
            need((service,target,slot,resume-pc) in ((b'floor_value',0x69521e,0x8a45f8,5),
                 (b'ceil_value',None,0x8a45ac,6)), 'unknown or malformed sibling family')
            need(WINDOW_BYTES.isdisjoint(range(pc,resume)) and owner != 0x898cb0,
                 'foreign approval overlaps limits witness')
    return found


def inspect_image(image):
    def u32(p): return struct.unpack_from('<I', image, p)[0]
    def cstr(p): return image[p:image.index(0, p)].decode('ascii')
    pe = u32(60); opt = pe + 24
    need(image[pe:pe+4] == b'PE\0\0' and u32(opt+28) == BASE, 'unexpected PE')
    sec = opt + struct.unpack_from('<H', image, pe+20)[0]
    sections = {}
    for i in range(struct.unpack_from('<H', image, pe+6)[0]):
        off = sec+40*i
        sections[image[off:off+8].rstrip(b'\0')] = struct.unpack_from('<IIII', image, off+8)
    for key in (b'.text', b'.rdata'):
        n, va, rawsize, off = sections[key]
        need(off == va and n <= rawsize, 'sealed RVA mapping changed')
    text_size, text_va, _, text_off = sections[b'.text']
    text = image[text_off:text_off+text_size]
    for slot in SLOTS:
        needle = struct.pack('<I', slot); found = set(); i = text.find(needle)
        while i >= 0:
            need(text[i-2:i] == b'\xff\x15', f'slot literal non-FF15 {slot:#x}')
            found.add(BASE+text_va+i-2); i = text.find(needle, i+1)
        need(found == {p for p, (_, s) in SCOPE.items() if s == slot}, 'physical slot census changed')
    imp, n = struct.unpack_from('<II', image, opt+104); bindings = {}
    for pos in range(imp, imp+n, 20):
        ilt, _, _, lib, iat = struct.unpack_from('<5I', image, pos)
        if not iat: break
        for j in range(0, len(image)-ilt, 4):
            v = u32(ilt+j)
            if not v: break
            slot = BASE+iat+j
            if slot not in SLOTS: continue
            need(not v & 0x80000000 and u32(iat+j) == v and slot not in bindings, 'ambiguous import')
            bindings[slot] = cstr(lib)+'!'+cstr(v+2)
    need(bindings == IMPORTS, 'IAT / named ILT identity mismatch')
    # A coincident little-endian literal (even unaligned) is reason to review,
    # not evidence of an executable edge. Only the one physical root pointer exists.
    for target in WINDOW_BYTES:
        le = struct.pack('<I', target); off = image.find(le)
        if target == 0x898cb0:
            need(off == 0x8a6288-BASE and image.find(le,off+1) < 0, 'paired root pointer missing/aliased')
        else:
            need(off < 0, f'absolute interior pointer to {target:#x}')
    dvsize, dva, _, _ = sections[b'.data']
    need(dva <= 0xa6b5a0-BASE < 0xa6b5a8-BASE <= dva+dvsize, 'initializer cells not in guest data')


@dataclass(frozen=True)
class Insn:
    pc: int
    size: int
    form: str
    ops: list
    widths: bytes
    raw: bytes
    owner: int


def read_listing(root, image):
    export = root / W22
    areas = []
    for r in rows(pin(export/'functions.tsv', FUNCTIONS_SHA)):
        owner = int(r['entry_va'], 16)
        for span in r['inclusive_ranges'].split(';'):
            if not span: continue
            lo, hi = (int(x, 16) for x in span.split('-'))
            areas.append((lo, hi+1, owner))
    owners = {o for o, _ in SCOPE.values()} | {0x694ce9}  # blocked constructor dispatcher
    use = [(a, b, o) for a, b, o in areas if o in owners]
    for lo, end, o in use:
        need(not any(o != other and lo < b and a < end for a,b,other in areas), 'overlapping owner')
    name = 'sho.text.jsonl.gz'; idx = export/'indexed'
    packed = pin(idx/name, LISTING_SHA); widths = pin(idx/(name+'.widths'), WIDTHS_SHA)
    bands = {x & -65536 for a,b,_ in use for x in (a,b-1)}
    result = {}
    for r in rows(pin(idx/(name+'.tsv'), OFFSETS_SHA)):
        if int(r['band_va'], 16) not in bands: continue
        pos, n, cursor = (int(r[k]) for k in ('file_offset','compressed_bytes','widths_offset'))
        wend = cursor + int(r['widths_bytes'])
        for line in gzip.decompress(packed[pos:pos+n]).splitlines():
            pc = int(line[1:line.index(b',')]); end = cursor+line.count(b'["space",')
            for a,b,o in use:
                if a <= pc < b:
                    _, size, form, ops = json.loads(line)
                    need(pc not in result and pc+size <= b, 'listing overlap or truncated owner')
                    result[pc] = Insn(pc, size, form, ops, widths[cursor:end], image[pc-BASE:pc-BASE+size], o)
                    break
            cursor = end
        need(cursor == wend, 'width slice overrun')
    return result


def expect_call(row, slot):
    esp = ['register', 16, 4]; offset = ['const', 4, 4]
    # Sidecar is the serialized *space selector* width, not the stored value width.
    need(row.form == 'CALL' and row.raw == b'\xff\x15'+struct.pack('<I',slot) and row.widths == b'\x08'
         and len(row.ops) == 4, 'untyped or indirect alias call')
    tmp = row.ops[0][1]; need(tmp and tmp[0] == 'unique' and tmp[2] == 4, 'bad call pointer temporary')
    need(row.ops == [['COPY',tmp,[['ram',slot,4]]], ['INT_SUB',esp,[esp,offset]],
                     ['STORE',None,[['space','ram',0],esp,['const',row.pc+6,4]]],
                     ['CALLIND',None,[tmp]]], 'call resume/slot/use disagreement')


ST = [['register', 0x1100+16*i, 10] for i in range(8)]
POP = [['COPY',ST[i],[ST[i+1]]] for i in range(7)]
SPACE, ESP = ['space','ram',0], ['register',16,4]


def expect_x87(row):
    """Operand / result byte routes. Compare records, never evaluate a guest operation."""
    raw, ops = row.raw, row.ops
    ops = list(ops)
    ptr = ESP
    if len(raw) == 4:  # D9 44/5C 24 disp8; audited positive displacement
        kind, ptr, source = ops.pop(0)
        need(kind == 'INT_ADD' and ptr[:1] == ['unique'] and ptr[2] == 4 and
             source == [['const',raw[-1],4],ESP], 'stack-relative source alias')
    need(ops and ops.pop(0) == ['COPY',['register',4268,4],[['const',row.pc,4]]], 'stale FIP evidence')
    if raw == b'\xd9\xe0':
        need(row.form == 'FCHS' and ops == [['FLOAT_NEG',ST[0],[ST[0]]]], 'wrong signed ST0 use')
    elif raw == b'\xd9\xc9':
        tmp = ops[0][1]
        need(row.form == 'FXCH' and tmp[:1] == ['unique'] and tmp[2] == 10 and
             ops == [['COPY',tmp,[ST[0]]],['COPY',ST[0],[ST[1]]],['COPY',ST[1],[tmp]]], 'incorrect ST pair swap')
    elif raw == b'\xdf\xf1':
        need(row.form == 'FCOMIP' and [src for k,t,src in ops if k in ('FLOAT_LESS','FLOAT_EQUAL')] ==
             [[ST[0],ST[1]],[ST[0],ST[1]]] and ops[-7:] == POP and
             {t[1] for _,t,_ in ops if t and t[0]=='register'} >= FLAGS, 'wrong typed compare/pop/flags')
    elif raw == b'\xdd\xd8':
        need(row.form == 'FSTP' and ops == [['COPY',ST[0],[ST[0]]],*POP], 'wrong compare cleanup')
    elif raw[1] in (0x1d,0x1c,0x5c):
        need(row.form == 'FSTP' and ops[-7:] == POP, 'missing ST pop')
        if raw[1] == 0x1d:
            dest = ['ram',int.from_bytes(raw[2:],'little'),4]
            need(ops[:-7] == [['FLOAT2FLOAT',dest,[ST[0]]]] and not row.widths, 'absolute store alias')
        else:
            tmp = ops[0][1]
            need(tmp[:1] == ['unique'] and tmp[2] == 4 and ops[:-7] == [
                ['FLOAT2FLOAT',tmp,[ST[0]]],['STORE',None,[SPACE,ptr,tmp]]] and row.widths == b'\4', 'stack store alias or width')
    else:
        need(raw[1] in (0x04,0x44) and row.form == 'FLD' and row.widths == b'\4', 'not FLD binary32')
        saved, scalar = ops[0][1], ops[-2][1]
        need(saved[:1] == ['unique'] and saved[2] == 10 and scalar[:1] == ['unique'] and scalar[2] == 4 and
             ops == [['COPY',saved,[ST[7]]], *[['COPY',ST[i],[ST[i-1]]] for i in range(7,0,-1)],
                     ['COPY',ST[0],[saved]], ['LOAD',scalar,[SPACE,ptr]], ['FLOAT2FLOAT',ST[0],[scalar]]],
             'wrong typed push/load/previous ST0 route')


def typed_windows(insns):
    pcs = set()
    for first, words in WINDOWS.items():
        pc = first
        for word in words.split():
            row = insns.get(pc); raw = bytes.fromhex(word)
            need(row and row.raw == raw and row.size == len(raw) and row.owner == insns[first].owner,
                 f'missing or changed instruction {pc:#x}')
            if pc in SCOPE:
                need(row.owner == SCOPE[pc][0], 'wrong call owner'); expect_call(row, SCOPE[pc][1])
            elif raw[0] in (0xd9,0xdf,0xdd):
                expect_x87(row)
            pcs.add(pc); pc += row.size
    return pcs


@dataclass(frozen=True)
class Site:
    size: int
    count: int
    owner: int
    mnemonic: str
    kind: str
    target: int | None
    reason: str


def site_table(data, wanted, windows):
    # Scan every row, not just PC-keyed matches: overlap, duplicate, or control
    # transfer into the middle of a typed witness is not corroboration.
    f = io.BytesIO(data); need(f.readline() == SITE_HEADER, 'sites header')
    sites, addressed = {}, set()
    owners = {r.owner for r in wanted.values()}
    internals = {i for pc in windows for i in range(pc, pc+wanted[pc].size)}
    prior_end = 0
    for ln in f:
        left, size, count, owner, mnemonic, kind, target, reason = ln.rstrip(b'\r\n').split(b'\t')
        pc, size = int(left,16), int(size)
        need(pc >= prior_end and size > 0, f'overlapping or duplicate sites at {pc:#x}'); prior_end = pc+size
        if target and int(target,16) in internals:
            raise Failure(f'inbound control transfer {pc:#x} -> {target!r} inside typed witness')
        if b'numeric_limits@M@std' in reason:
            addressed.add(pc)
        if pc not in wanted:
            need(not owner or int(owner,16) not in owners, 'extra site using reviewed owner identity')
            continue
        row = wanted[pc]
        s = Site(size,int(count),int(owner,16),mnemonic.decode(),kind.decode(),int(target,16) if target else None,reason.decode())
        need((s.size,s.count,s.owner,s.mnemonic) == (row.size,len(row.ops),row.owner,row.form), f'unjoined site {pc:#x}')
        sites[pc] = s
    need(sites.keys() == wanted.keys(), 'missing decoded PC in reviewed owner')
    need(addressed <= SCOPE.keys(), 'limits alias outside candidate scope')
    return sites


def check_roles(sites, services, selected):
    expected = {pc:(SERVICES[SCOPE[pc][1]],IMPORTS[SCOPE[pc][1]]) for pc in selected}
    effects = {}
    need(services.startswith(b'va\tservice\timport\n'), 'missing effect ledger/header')
    for row in rows(services):
        pc = int(row['va'],16); name, imp = row['service'], row['import']
        if pc in SCOPE or name.startswith('limits_') or imp in IMPORTS.values():
            need(pc not in effects, 'duplicate effect'); effects[pc] = (name, imp)
    need(effects == expected, 'missing, aliased or stale limits effect')
    for pc, (_,slot) in SCOPE.items():
        s = sites[pc]; need(s.target is None, 'direct import with target')
        want = ('service','') if pc in selected else ('stop','import:'+IMPORTS[slot])
        need((s.kind,s.reason) == want, f'incorrect activation at {pc:#x}')


def reg_bytes(node):
    if not node or node[0] != 'register': return ()
    return range(node[1],node[1]+node[2])


def def_use(row):
    # Syntactic storage edges only. No opcode or path condition is evaluated.
    reads, writes = set(), set()
    for k, out, src in row.ops:
        # W25's audited 33 d2 / 33 ff zero idiom defines the register without
        # consulting it. Never equate widths, offsets, temporaries or opcodes.
        zero = (row.form == 'XOR' and row.raw in (b'\x33\xd2', b'\x33\xff') and k == 'INT_XOR' and
                out == ['register', 8 if row.raw == b'\x33\xd2' else 28, 4] and src == [out,out])
        if not zero:
            reads.update(b for v in src for b in reg_bytes(v) if b in CLOBBERS and b not in writes)
        writes.update(b for b in reg_bytes(out) if b in CLOBBERS)
    return reads, writes


def dependency_frontier(start, owner, insns, sites):
    # A graph walk on register-byte def/use sets: union at joins, monotone to
    # convergence on back edges. No assumption about taken conditional edges.
    q = deque([(start,CLOBBERS)]); visited = {}; ends = set()
    while q:
        pc, pending = q.popleft()
        if pc in visited and pending <= visited[pc]: continue
        pending = pending | visited.get(pc,frozenset()); visited[pc] = pending
        row, site = insns.get(pc), sites.get(pc)
        need(row and site and row.owner == owner, f'missing / foreign successor {pc:#x}')
        reads,writes = def_use(row)
        need(not reads & pending, f'volatile read before independent write at {pc:#x}: {sorted(reads & pending)}')
        pending = pending - writes
        if site.kind in ('call','service','stop','ret'):
            ends.add(pc); continue
        if site.kind == 'native':
            q.append((pc+row.size,pending)); continue
        need(site.kind == 'branch' and site.target is not None, f'unresolved successor {pc:#x}')
        q.append((site.target,pending))
        if row.form != 'JMP': q.append((pc+row.size,pending))
    need(ends, 'no bounded frontier')
    return set(visited), ends


def cases(data, wanted):
    chunks = {}; owner = None; pc = None
    for ln in data.splitlines():
        if ln.startswith(b'Transfer '):
            owner = ln[9:].partition(b'(')[0]; pc = None
        elif ln.startswith(b'case '):
            pc = int(ln[5:-1],16)
            if pc in wanted:
                need(pc not in chunks, 'duplicate dispatch case'); chunks[pc] = (owner,[])
        elif ln.startswith(b'default:'):
            pc = None
        elif pc in wanted:
            chunks[pc][1].append(ln)
    return chunks


def check_edges(program, forbidden):
    start = re.search(rb'^static constinit const std::array<CallEdge,(\d+)> edges\{\{\n',program,re.M)
    need(start, 'missing linked call edge table'); end = program.find(b'\n}};',start.end())
    need(end >= 0, 'unterminated call edge table'); n = 0
    for line in program[start.end():end].splitlines():
        m = re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)'
                         rb'(?:,FrameAction::(?:open|close),[0-9]+,(0x[0-9a-f]+),(0x[0-9a-f]+))?\},',line)
        need(m and all(int(v,16) not in forbidden for v in m.groups() if v), 'foreign linked call/target/resume at witness')
        n += 1
    need(n == int(start[1]), 'incomplete call edge table')


def check_bands(gen, files, ref, insns, window, selected):
    proof = {}; routed = {}; ordered = sorted(window)
    program = pin(gen/'program.cpp', files['program.cpp']) if files else (gen/'program.cpp').read_bytes()
    check_edges(program, WINDOW_BYTES | {0x694da1})
    table = program.split(b'static constinit const Block blocks[] = {\n', 1)
    need(len(table) == 2, 'missing linked block table')
    prior_end = 0
    for ln in table[1].partition(b'\n};')[0].splitlines():
        m = re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&([a-z_0-9]+)\},',ln)
        need(m, 'unexpected linked block row'); lo, hi, own = (int(m[i],16) for i in (1,2,3))
        need(prior_end <= lo < hi, 'linked block overlap, unsorted, or empty'); prior_end = hi
        for pc in ordered[bisect_left(ordered,lo):bisect_left(ordered,hi)]:
            need(pc not in routed and own == insns[pc].owner and pc+insns[pc].size <= hi, f'wrong linked extent at {pc:#x}')
            routed[pc] = m[4]
    for band in sorted({pc & -65536 for pc in window}):
        key = f'bands/{band:08x}.cpp'; pcs = {pc for pc in window if pc & -65536 == band}
        source = pin(gen/key, files[key]) if files else (gen/key).read_bytes()
        proof.update(cases(source, pcs))
    need(proof.keys() == window, 'missing generated witness case')
    for pc, (owner,lines) in proof.items():
        need(owner == routed.get(pc), f'wrong dispatch owner {pc:#x}')
        if pc in selected:
            need(lines == [f'// guest {pc:#x} size=6 ops=4 kind=service'.encode(),
                           f'local_call(m,{pc:#x},Service::{SERVICES[SCOPE[pc][1]]});'.encode()],
                 f'inexact generated service {pc:#x}')
        elif ref:
            need((owner,lines) == ref[pc], f'stale or changed generated witness {pc:#x}')
    return proof


OP_NAME = rb'op_\w+_[0-9a-f]{16}'


def operation_bodies(gen, proof, files=None):
    # Comparing switch labels alone would accept a stale or substituted body
    # behind an unchanged op_ name. Fingerprint each locally referenced definition.
    names = {name for _,lines in proof.values() for line in lines if not line.startswith(b'//')
             for name in re.findall(rb'\b('+OP_NAME+rb')\(',line)}
    bodies = {}
    for digit in '0123456789abcdef':
        fn = f'operations/{digit}.cpp'
        blob = pin(gen/fn,files[fn]) if files else (gen/fn).read_bytes()
        for m in re.finditer(rb'^(?:void|bool) ('+OP_NAME+rb')\([^\n;]*\) \{\n', blob, re.M):
            name = m[1]
            if name not in names: continue
            end = blob.find(b'\n}',m.end()); need(end >= 0 and name not in bodies, 'duplicate/truncated helper')
            bodies[name] = blob[m.start():end+2]
    need(bodies.keys() == names, 'missing referenced operation body')
    return bodies


def run(args):
    root = args.root; sealed = root/W25/'generated'
    pin(root/W25/'INDEX.json', INDEX_SHA)
    files = json.loads(pin(sealed/'generated.json',GENERATED_SHA))['files']
    image = pin(root/IMAGE, IMAGE_SHA); inspect_image(image)
    ctors = list(rows(pin(root/W25/'checks/constructors.tsv',CTORS_SHA)))
    owners = {o for o,_ in SCOPE.values()}
    c = [r for r in ctors if int(r['root'],16) in owners]
    need(len(c)==1 and tuple(c[0][k] for k in ('slot_index','slot_va','class','first_site','required_sites')) ==
         ('1552','0x8a6288','blocked-certain','0x898cb1','2'), 'wrong paired initializer evidence')
    insns = read_listing(root, image); window = typed_windows(insns)
    selected = set(SCOPE) if args.approved is None else select(pin(args.approved,args.approved_sha))
    base = args.baseline or sealed; base_sha = args.baseline_sha or SITES_SHA
    sites = site_table(pin(sealed/'sites.tsv',SITES_SHA), insns, window)
    check_roles(sites, pin(sealed/'services.tsv',files['services.tsv']), set())
    frontiers = {}; audited = window.copy()
    for pc,(owner,_) in SCOPE.items():
        seen,ends = dependency_frontier(pc+6,owner,insns,sites)
        audited.update(seen); frontiers[hex(pc)] = {'nodes':len(seen), 'until':[hex(p) for p in sorted(ends)]}
    # The earlier OS wait is not part of a float-return contract.
    audited.update((0x59ebad,0x694da1))
    gate = sites[0x694da1]
    need((gate.kind,gate.target,gate.reason) == ('stop',0x69572e,'offline:crt.constructor_dispatch'), 'constructor gate reopened')
    need((sites[0x59ebad].kind,sites[0x59ebad].reason) == ('stop','import:KERNEL32.dll!WaitForSingleObject'), 'wait hold changed')
    ref = check_bands(sealed,files,None,insns,audited,set()); defs = operation_bodies(sealed,ref,files)
    sym = b'op_XOR_39df21abadd93fd7'; ref_body = defs[sym]
    need(ref[0x59ebc9][1][-1].startswith(sym+b'(') and ref_body.index(b's.put(8,4,Word{0})') < ref_body.index(b's.reg(8,4)'), 'false XOR kill')
    for gen,sha,active in ((base,base_sha,set()),(args.post,None,selected)):
        if gen is None: continue
        if gen.resolve() == sealed.resolve() and not active:
            need(sha in (None,SITES_SHA), 'wrong sealed baseline pin'); continue
        manifest = json.loads((gen/'generated.json').read_bytes())['files']
        if sha: need(manifest['sites.tsv'] == sha, 'baseline manifest mismatch')
        later = site_table(pin(gen/'sites.tsv',manifest['sites.tsv']),insns,window)
        check_roles(later,pin(gen/'services.tsv',manifest['services.tsv']),active)
        for pc in audited-active:
            need(later[pc] == sites[pc], f'changed successor role {pc:#x}')
        later_cases = check_bands(gen,manifest,ref,insns,audited,active)
        need(operation_bodies(gen,later_cases,manifest) == defs, 'changed linked successor operation body')
    return {'eligible_conditional':[hex(p) for p in SCOPE], 'selected':[hex(p) for p in sorted(selected)],
            'scope':'conditional local calls only; no caller admission proved',
            'initializer_hold':'1552@0x8a6288 -> 0x898cb0; no arrival, activation or completion permission',
            'pair_would_remove_both_local_stops': {0x898cb1,0x898cba} <= selected,
            'switch_helpers':len(defs),
            'typed_window_instructions':len(window), 'inspected_instructions':len(audited),
            'frontiers':frontiers, 'baseline_sha':base_sha, 'post_checked':args.post is not None}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('root','baseline','approved','post'):
        parser.add_argument('--'+key, type=Path, required=key=='root')
    for key in ('baseline','approved'):
        parser.add_argument('--'+key+'-sha')
    a = parser.parse_args()
    for name in ('baseline','approved'):
        if bool(getattr(a,name)) != bool(getattr(a,name+'_sha')): parser.error('--'+name+' and its SHA must be paired')
    if a.post and not a.approved: parser.error('--post requires a pinned explicit selection')
    try:
        print(json.dumps(run(a),sort_keys=True))
    except (ValueError, OSError, KeyError, struct.error) as e:
        parser.exit(1, f'limits witness refused: {e}\n')


if __name__ == '__main__':
    main()
