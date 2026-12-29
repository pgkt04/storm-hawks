"""Static veto, not a service grant. Run from the checkout with python -I -B.

The proof uses a cut rather than a list of interesting possible callers: reject
*every* external target, resume, fallthrough or typed pointer into a protected
body. Check the only admitted source (a dormant slot) independently. A straight
line mandatory stop certificate needs no path feasibility or operand evaluation.
"""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from itertools import zip_longest
from pathlib import Path
from typing import NamedTuple

W29 = Path('runs/sho-numeric-abi-913311e')
W30 = Path('runs/sho-aligned-storage-913311e')
CRT_SITES = 'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380'
CRT_CATALOG = 'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11'
CRT_APPROVAL = '5a3e48b7bc5e1a9508e312ceaef81362bbdba924db0b35febf93da2a8f165c84'
CRT = {'c_allocate':'MSVCR80.dll!malloc', 'aligned_allocate':'MSVCR80.dll!_aligned_malloc'}
W22 = Path('runs/sho-script-owners-913311e/export')
INDEX = 'c8b9a7b9984fb2e1610e018f74aec72a043f7b26f8507ef1e29850ab5771d109'
CATALOG = 'd489b379ce00546dae3168bddfa6fcdd0e27c126bc54d7993a03823d9332548d'
SITES = '399daf68fc1c7c8110b3120f9edf27bd8423d8f3d0a6bb98172dc4b9e2ae8bbb'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
CONSTRUCTORS = 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
HEADER = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
CREATE = 'import:KERNEL32.dll!CreateMutexA'
CLOSE = 'import:KERNEL32.dll!CloseHandle'
DECODE = 'import-value:MSVCR80.dll!_decode_pointer'
DISPATCH = 'offline:crt.constructor_dispatch'
REJECTED = {1641, 1643}
BASE = 0x400000
TABLE = 0x8a4a48
END = 0x8a68d0


def require(ok, why):
    if not ok:
        raise ValueError(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def locked(path, expected):
    data = path.read_bytes()
    require(digest(data) == expected, f'unsealed {path}')
    return data


def unique(items):
    result = dict(items)
    require(len(result) == len(items), 'duplicate JSON key')
    return result


def tsv(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')


def word(data, offset):
    return struct.unpack_from('<I', data, offset)[0]


class Root(NamedTuple):
    index: int
    entry: int
    push: int
    save: int
    cell: int
    registration: int
    exit: int
    close: int

    @property
    def pc(self):
        return self.entry + 6

    def record(self):
        return (f'{self.pc:#x}\t{self.entry:#x}\t{self.pc+6:#x}\t0x8a40fc\tmutex_create\t'
                f'{self.save:#x}\t{self.cell:#x}\t{self.registration:#x}\t{self.exit:#x}\t{self.close:#x}\n').encode('ascii')


def selection(raw, candidates):
    require(raw.startswith(HEADER), 'schema')
    allowed = {x.record(): x.pc for x in candidates if x.index not in REJECTED}
    chosen = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        require(line in allowed, f'unproved or wrong role: {line!r}')
        pc = allowed[line]
        require(not chosen or chosen[-1] < pc, 'duplicate or unordered pc')
        chosen.append(pc)
    return set(chosen)


def roots(image, owners, reference):
    # The pinned PE has matching raw offsets/RVAs in .text/.rdata/.data.
    require(word(image, word(image, 60) + 40) == 0x294faa, 'entry')
    require(image[0x294d97:0x294da1] == b'\x68' + struct.pack('<I', END) + b'\x68' + struct.pack('<I', TABLE), 'constructor bounds')
    require(struct.unpack_from('<3I', image, END+4-BASE) == (0, 0x694ec8, 0x6958aa), 'C callbacks')
    slots = {i: a for i, (a,) in enumerate(struct.iter_unpack('<I', image[TABLE-BASE:END-BASE])) if a}
    require(len(slots) == len(set(slots.values())) == 1301, 'dormant root cardinality')
    known = list(tsv(reference))
    require([(int(r['slot_index']), int(r['slot_va'],16), int(r['root'],16)) for r in known] ==
            [(i, TABLE+4*i, a) for i,a in slots.items()], 'dormant table changed')
    require([slots[i] for i in (1,2,3)] == [0x694c9e,0x88e820,0x88e840], 'earlier roots')
    found, protected = [], {}
    for index, entry in slots.items():
        off = entry-BASE
        if image[off:off+12] != bytes.fromhex('6a006a006a00ff15fc408a00'):
            continue
        end = entry + int(owners[entry]['body_byte_count'])
        save = entry + (12 if image[off+12] == 0xa3 else 17)
        push = entry + (22 if save == entry+12 else 12)
        cell, exit_pc = (word(image, pc-BASE+1) for pc in (save, push))
        require(image[save-BASE] == 0xa3 and image[push-BASE] == 0x68 and not cell % 4, 'save/exit roles')
        reg = end - 7
        require(image[reg-BASE:end-BASE] == b'\xe8' + struct.pack('<i', 0x694c8c-reg-5) + b'\x59\xc3', 'registration suffix')
        prefix = b'\xa1' + struct.pack('<I', cell) + b'\x50\xff\x15\xf8\x40\x8a\x00'
        p = exit_pc-BASE
        simple = image[p:p+12] == prefix
        require(simple == (index not in REJECTED), 'wrong exit role')
        if not simple:
            require(image[p:p+9] == b'\xa1'+struct.pack('<I',cell-8)+b'\x85\xc0\x74\x1e' and
                    image[p+39:p+51] == prefix, 'unclassified exit')
        found.append(Root(index, entry, push, save, cell, reg, exit_pc, exit_pc+(6 if simple else 45)))
        for a in (entry, exit_pc):
            data = owners[a]
            b = a + int(data['body_byte_count'])
            require(data['thunk'] == '0' and data['inclusive_ranges'] == f'{a:08x}-{b-1:08x}', 'split/thunk role')
            for v in range(a,b):
                require(v not in protected, 'overlapping role')
                protected[v] = a
    require(len(found) == len({x.cell for x in found}) == 19 and REJECTED <= {x.index for x in found}, 'root/cell set')
    require([(int(r['slot_index']),int(r['first_site'],16),r['class']) for r in known if r['first_effect']==CREATE] ==
            [(x.index,x.pc,'blocked-certain') for x in found], 'first contact differs from constructor proof')
    return found, protected


def arrival(pc, size, owner, kind, target, protected, exits):
    """Include stopped, orphan and interior targets. A RET has no fallthrough."""
    if target in protected:
        require(kind == 'branch' and owner in exits and protected.get(pc) == owner == protected[target],
                f'foreign or wrong-role target {pc:#x}->{target:#x}')
    if pc+size in protected and protected.get(pc) != protected[pc+size]:
        require(kind == 'ret', f'foreign fallthrough/resume {pc:#x}')
    if pc in protected:
        require(protected[pc] == owner == protected.get(pc+size-1), f'owner cut {pc:#x}')


def literals(image, candidates, protected):
    # Unaligned LE32 windows include headers, gaps and all non-resource sections.
    slots = {TABLE + 4*x.index + j for x in candidates for j in range(4)}
    wanted = {TABLE+4*x.index:x.entry for x in candidates} | {x.push+1:x.exit for x in candidates}
    extra, table_words = {}, {}
    for m in re.compile(rb'(?=..[\x88-\x8a]\0)', re.S).finditer(image,0,0x655000):
        offset = m.start()
        a = word(image,offset)
        pc = BASE + offset + (0x21000 if offset >= 0x654000 else 0)
        if TABLE <= a <= END:
            table_words[pc] = a
        if a not in protected and a not in slots:
            continue
        if pc in wanted:
            require(wanted.pop(pc) == a, 'wrong absolute pointer role')
        else:
            extra[pc] = a
    require(not wanted, 'missing slot or exit literal')
    # Two argument immediates, two unlisted windows, two spurious opcode
    # windows and two unaligned .rdata windows. None names a protected slot.
    require(table_words == {0x694d98:END, 0x694d9d:TABLE, 0x6d8566:0x8a55e8, 0x6d8b7a:0x8a51e8,
                            0x7251fd:0x8a6817, 0x7bc6fa:0x8a51e8, 0x928713:0x8a5200, 0x9443f6:0x8a4e5a},
            'new raw constructor-table reference')
    # Search *overlapping* relative opcode windows. Short opcodes within a listed
    # instruction cannot be dispatched. No near CALL/JMP/Jcc candidate may enter.
    near = re.compile(rb'(?=(\xe8|\xe9|\x0f[\x80-\x8f]))')
    for m in near.finditer(image,0x1000,0x4a37f7):
        p = m.end(1)
        require((BASE+p+4+word(image,p)) & 0xffffffff not in protected, f'near entry {BASE+m.start():#x}')
    short = {}
    for m in re.compile(rb'[\x70-\x7f\xe0-\xe3\xeb]').finditer(image,min(protected)-BASE-130,max(protected)-BASE+129):
        pc = m.start()+BASE
        a = pc + 2 + struct.unpack_from('b',image,m.end())[0]
        if a in protected:
            short[pc] = a
    return extra, short, {hex(k):hex(v) for k,v in table_words.items()}


class Site(NamedTuple):
    pc: int
    size: int
    owner: int
    name: str
    kind: str
    target: int
    reason: str


def inspect_sites(lines, candidates, protected, extra, short):
    exits = {x.exit for x in candidates}
    windows = set(extra) | set(short)
    min_window, max_window = min(windows), max(windows)
    crossing, inside, neighbors, branches, rows = {}, {}, [], {}, {}
    held = Counter()
    # The W29 ledger is separately sealed. Examine target and next address for
    # every row, not just admitted calls and not just nonzero owners.
    for line in lines:
        p, n, _, own, name, kind, dest, reason = line[:-1].split(b'\t')
        pc, size = int(p,16), int(n)
        target = int(dest,16) if dest else 0
        if reason and any(key in reason for key in (b'!CreateMutexA',b'!CloseHandle',b'!WaitForSingleObject',b'!ReleaseMutex')):
            require(kind == b'stop', 'unheld import')
            held[reason.decode()] += 1
        if target in protected or pc in protected or pc+size in protected:
            owner = int(own,16) if own else 0
            arrival(pc,size,owner,kind.decode(),target,protected,exits)
            if pc not in protected:
                neighbors.append(pc)
            if target in protected:
                branches[pc] = target
        if 0x690000 <= pc < 0x6a0000 or 0x88e820 <= pc < 0x88e860 or pc in protected:
            rows[pc] = Site(pc,size,int(own,16) if own else 0,name.decode(),kind.decode(),target,reason.decode())
        if windows and pc <= max_window and pc+size > min_window:
            for v in range(pc, pc+size):
                if v not in windows:
                    continue
                windows.remove(v)
                if v in extra:
                    require(v+4 > pc+size, f'contained absolute at {v:#x}')
                    crossing[hex(v)] = [hex(extra[v]),hex(pc),hex(pc+size)]
                if v in short and v != pc:
                    inside[hex(v)] = [hex(short[v]),hex(pc)]
    require(windows == {0x696542} and extra[0x696542] == 0x8a008c, 'additional gap alias')
    require({k:v for k,v in short.items() if hex(k) not in inside} == branches and len(branches)==6, 'short entry')
    require(neighbors == [0x892f5f,0x8967ef,0x89a34f], 'adjacency')
    require(sum(s.size for s in rows.values() if s.pc in protected) == len(protected), 'missing role site')
    evidence = {'baseline_held':dict(held), 'adjacent_ret':list(map(hex,neighbors)), 'raw_cross_instruction':crossing,
                'short_inside_instruction':inside, 'exit_local_branches':{hex(k):hex(v) for k,v in branches.items()},
                'gap_data_window':{'0x696542':'0x8a008c'}, 'external_direct_targets':0, 'raw_near_rel32':0}
    return rows,evidence


def typed(export, candidates, protected, rows):
    """Every W22 operand into a protected interval must have a specific role."""
    path = export/'indexed/sho.text.jsonl.gz'
    bands = tsv(locked(Path(str(path)+'.tsv'),BANDS))
    blob = locked(path,LISTING)
    require(8900000 <= min(protected) < max(protected) < TABLE < END < 9100000,'operand filter')
    pattern = re.compile(rb',(?:89|90)\d{5},')
    expected = {(x.push,x.exit):'exit' for x in candidates}
    expected.update({(0x694d97,END):'table',(0x694d9c,TABLE):'table'})
    for s in rows.values():
        if s.pc in protected:
            if s.name == 'CALL':
                expected[s.pc,s.pc+s.size] = 'resume'
            elif s.kind == 'branch':
                expected[s.pc,s.target] = 'branch'
    matched = defaultdict(list)
    for band in bands:
        off, count = int(band['file_offset']), int(band['compressed_bytes'])
        raw = gzip.decompress(memoryview(blob)[off:off+count])
        for m in pattern.finditer(raw):
            a = int(m[0][1:-1])
            if a not in protected and not TABLE <= a <= END:
                continue
            start, end = raw.rfind(b'\n',0,m.start())+1, raw.find(b'\n',m.end())
            pc, n, mnemonic, ops = json.loads(raw[start:end])
            role = expected.pop((pc,a),None)
            require(role and rows[pc].name == mnemonic and rows[pc].size == n, f'foreign operand {pc:#x}->{a:#x}')
            if role == 'resume':
                ok = ops[-2] == ['STORE',None,[['space','ram',0],['register',16,4],['const',a,4]]] and ops[-1][0] in ('CALL','CALLIND')
            elif role in ('exit','table'):
                ok = mnemonic == 'PUSH' and ops[0][0] == 'COPY' and ops[0][2] == [['const',a,4]]
            else:
                ok = ops[-1][0] == 'CBRANCH' and ops[-1][2][0] == ['ram',a,4]
            require(ok, f'wrong operand role {pc:#x}')
            matched[role].append([hex(pc),hex(a)])
    require(not expected, 'missing typed operands')
    return matched


def straight(rows, owner, start, end, allowed):
    """A contiguous owner interval with no branch, return or implicit escape."""
    pc = start
    while pc < end:
        s = rows[pc]
        require(s.size > 0 and s.owner == owner and s.kind == 'native' and
                s.name in allowed and not s.target and not s.reason, f'nonlinear prefix {pc:#x}')
        pc += s.size
    require(pc == end, 'split instruction')


def boundary(rows, pc, owner, name, kind, size, target=0, reason=''):
    require(rows[pc] == Site(pc,size,owner,name,kind,target,reason), f'wrong boundary {pc:#x}')


def certificate(rows, candidates, selected, edges):
    # The mandatory stop sits in the nested registration call, AFTER an open
    # helper's one plain RET. A syntactic root RET is not a return witness.
    for pc, owner, target in [(0x694ca3,0x694c9e,0x694c8c), (0x694c90,0x694c8c,0x694bed),
                              (0x694bf4,0x694bed,0x69557c)]:
        straight(rows,owner,owner,pc,{'PUSH'})
        boundary(rows,pc,owner,'CALL','call',5,target)
    straight(rows,0x69557c,0x69557c,0x6955c0,{'PUSH','MOV','LEA','SUB','XOR'})
    boundary(rows,0x6955c0,0x69557c,'RET','ret',1)
    boundary(rows,0x694bf9,0x694bed,'PUSH','native',6)
    boundary(rows,0x694bff,0x694bed,'MOV','stop',6,reason=DECODE)
    boundary(rows,0x694c05,0x694bed,'CALL','stop',2,reason='not-near-direct-call')
    boundary(rows,0x694c13,0x694bed,'CALL','stop',6,reason='import:MSVCR80.dll!_onexit')
    boundary(rows,0x694d97,0x694ce9,'PUSH','native',5)
    boundary(rows,0x694d9c,0x694ce9,'PUSH','native',5)
    boundary(rows,0x694da1,0x694ce9,'CALL','stop',5,0x69572e,DISPATCH)
    boundary(rows,0x694d78,0x694ce9,'CALL','initializer',5,0x695734)
    for owner, pc, arg in [(0x88e820,0x88e82a,'PBD@Z'), (0x88e840,0x88e845,'XZ')]:
        straight(rows,owner,owner,pc,{'PUSH','MOV'})
        boundary(rows,pc,owner,'CALL','stop',6,reason='import:MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@'+arg)
    required = {'{0x694ca3,0x694c8c,0x694ca8},','{0x694c90,0x694bed,0x694c95},',
                '{0x694bf4,0x69557c,0x694bf9,FrameAction::open,20,0x6955c0,0x694c7d},',
                '{0x694c7d,0x6955c1,0x694c82,FrameAction::close,20,0x6955d4,0x694bf4},'}
    result = []
    for x in candidates:
        a, pc, reg = x.entry, x.pc, x.registration
        for v in range(a,pc,2):
            boundary(rows,v,a,'PUSH','native',2)
        boundary(rows,pc,a,'CALL','stop',6,reason=CREATE)
        straight(rows,a,pc+6,reg,{'PUSH','MOV'})
        boundary(rows,x.push,a,'PUSH','native',5)
        boundary(rows,x.save,a,'MOV','native',5)
        boundary(rows,reg,a,'CALL','call',5,0x694c8c)
        boundary(rows,reg+5,a,'POP','native',1)
        boundary(rows,reg+6,a,'RET','ret',1)
        boundary(rows,x.close,x.exit,'CALL','stop',6,reason=CLOSE)
        required.add(f'{{{reg:#x},0x694c8c,{reg+5:#x}}},')
        rejected = x.index in REJECTED
        if rejected:
            boundary(rows,x.exit+7,x.exit,'JZ','branch',2,x.exit+39)
        else:
            boundary(rows,x.exit,x.exit,'MOV','native',5)
            boundary(rows,x.exit+5,x.exit,'PUSH','native',1)
        require(not (rejected and pc in selected), 'selected conditional exit')
        result.append({'slot_index':x.index,'slot_va':hex(TABLE+x.index*4),'root':hex(a),'create':hex(pc),
                       'save':hex(x.save),'cell':hex(x.cell),'push':hex(x.push),'exit':hex(x.exit),'close':hex(x.close),
                       'role':'veto: cell-8 TEST/JZ before CloseHandle' if rejected else 'dormant direct-exit',
                       'selected':pc in selected,'baseline_stop':hex(pc),
                       'projected_stop':hex(0x694bff if pc in selected else pc),
                       'projected_registration':hex(reg) if pc in selected else None,
                       'root_ret_beyond_stop':hex(reg+6),'structural_return':False})
    require(required <= edges, 'missing matched registration/helper edge')
    return result


def services(data):
    result = {}
    header = b'va\tservice\timport\n'
    require(data.startswith(header), 'service header')
    for line in data[len(header):].splitlines(keepends=True):
        match = re.fullmatch(rb'(0x[1-9a-f][0-9a-f]{0,7})\t([a-z][a-z_0-9]*)\t([^\r\n\t]+)\n',line)
        require(match, 'service schema')
        pc = int(match[1],16)
        require(pc > next(reversed(result),0), 'duplicate or unordered service')
        result[pc] = (match[2].decode('ascii'), match[3].decode('ascii'))
    return result


class Ledger:
    def __init__(self, folder, sites_pin=None, catalog_pin=None):
        raw = (folder/'generated.json').read_bytes()
        self.catalog_sha = digest(raw)
        require(catalog_pin is None or self.catalog_sha == catalog_pin, 'catalog pin')
        cat = json.loads(raw,object_pairs_hook=unique)
        for key,value in [('client',IMAGE),('listing',LISTING),('functions',FUNCS),('policy',POLICY)]:
            require(cat['inputs'][key] == value, f'catalog {key}')
        self.folder = folder
        self.hashes = cat['files']
        require(sites_pin is None or self.hashes['sites.tsv'] == sites_pin, 'sites pin')
        self.sites = self.read('sites.tsv')
        self.program = self.read('program.cpp')
        self.services = services(self.read('services.tsv'))

    def lines(self):
        it = io.BytesIO(self.sites)
        require(next(it) == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites schema')
        return it

    def read(self, name):
        return locked(self.folder/name, self.hashes[name])

    def pins(self):
        return {'generated.json':self.catalog_sha,'sites.tsv':self.hashes['sites.tsv']}


def service_change(before, after, bindings, crt):
    a, b = before[:-1].split(b'\t'), after[:-1].split(b'\t')
    require(len(a) == len(b) == 8 and a[:5] == b[:5] and a[1:3] == [b'6',b'4'] and a[3]
            and a[4:7] == [b'CALL',b'stop',b''] and b[5:] == [b'service',b'',b''] and after.endswith(b'\n'),
            f'nonlocal delta {a[0]!r}')
    pc, owner = int(a[0],16), int(a[3],16)
    service, symbol = bindings[pc]
    require(a[-1] == ('import:'+symbol).encode(), 'wrong import')
    if crt:
        require(CRT.get(service) == symbol, 'wrong CRT service/import pair')
    else:
        require(service == 'mutex_create' and 'import:'+symbol == CREATE,'wrong mutex binding')
    return pc, owner


def delta(old, new, selected=None):
    require(old.program == new.program, 'changed dispatch graph')
    require(old.hashes['gaps.tsv'] == new.hashes['gaps.tsv'] and old.read('gaps.tsv') == new.read('gaps.tsv'), 'gap drift')
    require(all(new.services.get(pc) == row for pc,row in old.services.items()),'prior service drift')
    changes, dec = set(), Counter()
    if old.sites != new.sites:
        for a,b in zip_longest(old.lines(),new.lines()):
            if a != b:
                require(a and b,'ledger length')
                pc, owner = service_change(a,b,new.services,selected is None)
                changes.add(pc)
                dec[owner] += 1
    require(changes == new.services.keys()-old.services.keys(), 'service set drift')
    require(selected is None or changes == selected, 'missing or extra mutex promotion')
    left, right = old.read('functions.tsv'), new.read('functions.tsv')
    if left != right or changes:
        for a,b in zip_longest(left.splitlines(),right.splitlines()):
            require(a and b,'owner length')
            if a != b:
                body, old_count = a.rsplit(b'\t',1)
                key = int(body.split(b'\t',1)[0],16)
                require(key in dec and b == body+b'\t'+str(int(old_count)-dec.pop(key)).encode(), 'owner/stop drift')
        require(not dec, 'owner stop delta missing')
    return changes


def bootstrap(original, live, required):
    # The active driver may set up the issuer, never substitute an entry,
    # invoke an initializer or insert an alternate transfer before dispatch.
    def lines(text):
        require(not re.search(rb'\\[ \t]*\r?\n|\?\?/',text), 'continued driver source')
        return [line for raw in text.splitlines() if (line := raw.split(b'//',1)[0].strip())]
    setup = b'machine.mutexes.emplace(machine.ram);'
    candidate = lines(live)
    count = candidate.count(setup)
    require(count == 1 or (not required and not count), 'issuer setup count')
    if count:
        require(candidate.index(b'try {') < candidate.index(setup) < candidate.index(b'for (;;) next = dispatch(guest, machine, next);'),
                'issuer outside trusted setup')
        candidate.remove(setup)
    require(candidate == lines(original), 'changed bootstrap or alternate entry')
    return bool(count)


def guards(root, protected):
    policy = locked(root/'tools/offline/checkpoints.tsv',POLICY)
    refs = set()
    for item in tsv(policy):
        refs.update(int(v,16) for v in (item['primary_va']+' '+item['additional_evidence_vas']).split() if v != '-')
    require(0x694da1 in refs and not refs.intersection(protected), 'policy collision')
    for file,pin in [('program.cpp','54c6507209715197c719228d9cbd8d97f15e5d2f93698cc8f9b84a326f7112d2'),
                     ('startup_c.hpp','831d4cf52c17d8c37e9e4dfea0fc5115f3984fadf808335b0772a31cb882ad45'),
                     ('init_order.hpp','e4e804f2f328cdb83991cd45e73e385876fd834d09e9161bf96ea022a5a51a27')]:
        locked(root/'tools/lift/whole'/file,pin)
    return len(refs)


def audit(args):
    base = args.root/W29
    export = args.root/W22
    idx = json.loads(locked(base/'INDEX.json',INDEX))
    require(idx['integrity']['generated/generated.json'] == CATALOG and idx['integrity']['generated/sites.tsv'] == SITES,'W29 identity')
    sealed = Ledger(base/'generated',SITES,CATALOG)
    image = locked(args.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    owners = {int(r['entry_va'],16):r for r in tsv(locked(export/'functions.tsv',FUNCS))}
    candidates, protected = roots(image,owners,locked(base/'checks/constructors.tsv',CONSTRUCTORS))
    chosen = selection(locked(args.approved,args.approved_sha),candidates)
    contacts = guards(args.root,protected)
    driver = Path('tools/lift/whole/main.cpp')
    old_driver = locked(base/'source'/driver,'6ceaa042946fe4706699f41127c9afd8c4fa50220e0c4ca9810a97c83bb4cae7')
    setup = bootstrap(old_driver,(args.root/driver).read_bytes(),bool(args.post and chosen))
    extra, short, table_words = literals(image,candidates,protected)
    rows, aliases = inspect_sites(sealed.lines(),candidates,protected,extra,short)
    aliases['raw_table_addresses'] = table_words
    require(b'0x695930\t0x696969\t4153\t' in sealed.read('gaps.tsv') and
            struct.unpack_from('<II',image,0x296540) == (0x8c9d74,0x8a), 'unexplained raw gap')
    aliases['typed'] = typed(export,candidates,protected,rows)
    body = sealed.program.split(b' edges{{\n',1)[1].split(b'}};',1)[0]
    edges = set(body.decode('ascii').splitlines())
    require(len(edges)==61385 and len(sealed.services)==1916, 'W29 edge/service count')
    for edge in edges:
        src,target,resume = (int(v,16) for v in edge[1:-2].split(',')[:3])
        require(target not in protected and (resume not in protected or protected.get(src)==protected[resume]),'alternate arrival')
    report = {'mode':'post' if args.post else 'pre','approved_sha256':args.approved_sha,'selected':sorted(map(hex,chosen)),
              'roots':certificate(rows,candidates,chosen,edges),'aliases':aliases,'policy_addresses':contacts,
              'dormant_roots':1301,'activation_grants':[], 'root_returns':[], 'issuer_setup_present':setup,
              'dispatch':{'0x694da1':DISPATCH},'earlier_stops':{hex(pc):rows[pc].reason for pc in (0x694bff,0x88e82a,0x88e845)},
              'nested':{'calls':['registration -> 0x694c8c','0x694c90 -> 0x694bed','0x694bf4 -> 0x69557c'],
                        'only_matched_return':'0x6955c0 -> 0x694bf9','mandatory_stop':{'0x694bff':DECODE},
                        'beyond_stop':['0x694c05','0x694c13','0x694c7d','0x694c82','0x694c95','0x694c9d']}}
    pins = args.baseline_sha, args.baseline_catalog_sha
    require(pins in ((SITES,CATALOG),(CRT_SITES,CRT_CATALOG)), 'not sealed W29 or W30')
    if args.baseline.resolve() == sealed.folder.resolve():
        require(pins == (SITES,CATALOG),'W29 pins')
        baseline = sealed
    else:
        baseline = Ledger(args.baseline,*pins)
    report['crt_delta'] = []
    if pins == (CRT_SITES,CRT_CATALOG):
        approved = tsv(locked(args.root/W30/'approved.tsv',CRT_APPROVAL))
        allowed = {int(r['pc'],16): r['service'] for r in approved}
        changes = delta(sealed,baseline)
        require(changes == allowed.keys() and len(changes)==20 and
                all(baseline.services[k] == (s,CRT[s]) for k,s in allowed.items()), 'not the exact W30 set')
        report['crt_delta'] = sorted(map(hex,changes))
    report['baseline'] = baseline.pins()
    if args.post:
        post = Ledger(args.post)
        report['post_delta'] = sorted(map(hex,delta(baseline,post,chosen)))
        report['post'] = post.pins()
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    for name in ('baseline','approved'):
        parser.add_argument('--'+name,type=Path,required=True)
        parser.add_argument('--'+name+'-sha',required=True)
    parser.add_argument('--baseline-catalog-sha',required=True)
    parser.add_argument('--post',type=Path)
    args = parser.parse_args()
    try:
        report = audit(args)
    except (ValueError, OSError, KeyError, IndexError, TypeError, struct.error) as exc:
        sys.exit(f'mutex scope refused: {exc}')
    print(json.dumps(report,indent=2,sort_keys=True))


if __name__ == '__main__':
    main()
