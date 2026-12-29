"""Read-only W31 source/ledger/Win64 binding verifier. Never loads either image.

The approval file and both predecessor seals must come from independent review.
This veto is not a capability, a positive role proof, or evidence of execution.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import hashlib
import json
from pathlib import Path
import re
import struct
from typing import NamedTuple


W29 = 'runs/sho-numeric-abi-913311e'
W30 = 'runs/sho-aligned-storage-913311e'
CRT_APPROVED = '5a3e48b7bc5e1a9508e312ceaef81362bbdba924db0b35febf93da2a8f165c84'
CRT_SITES = 'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380'
CRT_CATALOG = 'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11'
CRT = {'c_allocate':'MSVCR80.dll!malloc','aligned_allocate':'MSVCR80.dll!_aligned_malloc'}
INDEX = 'c8b9a7b9984fb2e1610e018f74aec72a043f7b26f8507ef1e29850ab5771d109'
SITES = '399daf68fc1c7c8110b3120f9edf27bd8423d8f3d0a6bb98172dc4b9e2ae8bbb'
CATALOG = 'd489b379ce00546dae3168bddfa6fcdd0e27c126bc54d7993a03823d9332548d'
CTORS = 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W29_PE = '2d1d6353a55211854efe786d81c82f1b397ad799417bea1ac1281166feda1ac5'
W30_PE = '871702d84c903ac46f207489cd0bc41fca5ddca94c4b109f60c308bbffa2e42b'
W30_MAP = '1c1da7def6ad5d4f15f80e6b270949e571342bfe92b77b6156fe813db75ee430'
HEADER = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
SERVICES = b'va\tservice\timport\n'
IMPORT = 'KERNEL32.dll!CreateMutexA'
REASON = 'import:' + IMPORT
SLOT, CLOSE, ATEXIT = 0x8a40fc, 0x8a40f8, 0x694c8c
SLOTS = frozenset((4, 5, 6, 474, 846, 848, 850, 914, 1171, 1178, 1179, 1184, 1194, 1210, 1213, 1223, 1247))
BLOCKS = b'static constinit const Block blocks[] = {\n'
BLOCK = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},')
EDGE = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(open|close),(\d+),(0x[0-9a-f]+),(0x[0-9a-f]+))?\},')
BR, ER = struct.Struct('<III4xQ'), struct.Struct('<QQQI4xQQQ')
CALL = b'local_call(whole::Client&, unsigned int, whole::Service)'
STOP = b'stop(unsigned int, char const*, char const*)'
SAVE = b'op_MOV_89ffe8f6a817ff77(whole::Client&, unsigned int, unsigned long long)'
PUSH = b'op_PUSH_d0c2eb326264bb66(whole::Client&, unsigned int, unsigned long long, unsigned long long)'
FN_SIG = b'(whole::Client&, unsigned int)'
RULES = b'mutex_guest::rules'
CALLEE = b'mutex_create(whole::Client&, whole::Frame&)'
MOVE = b'vector_frame::move(whole::Client&, whole::Frame&)'
PRECISION = b'control_precision(whole::Client&, whole::Frame&)'
BODY = b'(anonymous namespace)::local_call_body(whole::Client&, pcode::integer::Step&, pcode::Site, whole::Service)'
NEAR = re.compile(rb'(?=\xe8(.{4}))', re.S)


def need(ok, msg):
    if not ok:
        raise ValueError(msg)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def pin(path, expected):
    raw = path.read_bytes()
    need(digest(raw) == expected, f'unsealed file: {path}')
    return raw


def obj(raw):
    def unique(pairs):
        value = dict(pairs)
        need(len(value) == len(pairs), 'duplicate JSON key')
        return value
    return json.loads(raw, object_pairs_hook=unique)


def dword(value):
    return struct.pack('<I', value)


def s32(raw, at=0):
    return struct.unpack_from('<i', raw, at)[0]


class Permit(NamedTuple):
    pc: int
    owner: int
    resume: int
    slot: int
    save: int
    cell: int
    registration: int
    exit: int
    close: int

    def line(self):
        words = list(map(hex, self))
        words.insert(4, 'mutex_create')
        return ('\t'.join(words) + '\n').encode()

    def site(self, active=False):
        return (f'{self.pc:#x}\t6\t4\t{self.owner:#x}\tCALL\t' +
                ('service\t\t\n' if active else 'stop\t\t' + REASON + '\n')).encode()

    def case(self, active=False):
        pc = hex(self.pc)
        prefix = f'case {pc}:\n// guest {pc} size=6 ops=4 kind='
        if active:
            return (prefix + f'service\nlocal_call(m,{pc},Service::mutex_create);\n').encode()
        # Exact serialized ff15 source marker in the sealed generator, not evaluated IR.
        sp, tmp = ['register', 16, 4], ['unique', 388864, 4]
        nodes = [['COPY', tmp, [['ram', self.slot, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                 ['STORE', None, [['space', 'ram', 0], sp, ['const', self.resume, 4]]], ['CALLIND', None, [tmp]]]
        return (prefix + f'stop\nreturn stop({pc},"CALL","{REASON}"); // ' +
                json.dumps(nodes, separators=(',', ':')) + '\n').encode()


def selection(raw):
    need(raw.startswith(HEADER), 'approval header or line endings')
    chosen = {}
    for line in raw[len(HEADER):].splitlines(keepends=True):
        fields = line.rstrip(b'\n').split(b'\t')
        need(len(fields) == 10 and fields.pop(4) == b'mutex_create' and
             all(re.fullmatch(rb'0x[1-9a-f][0-9a-f]{0,7}', f) for f in fields), 'unrecognized approval tuple')
        r = Permit(*(int(f, 16) for f in fields))
        need(line == r.line() and r.pc > next(reversed(chosen), 0), 'noncanonical, duplicate or unordered approval')
        need(r.resume == r.pc + 6 and r.owner + 6 == r.pc and r.slot == SLOT and r.save in (r.resume, r.resume+5)
             and r.cell % 4 == 0 and r.close == r.exit+6, f'{r.pc:#x}: wrong tuple shape')
        chosen[r.pc] = r
    need(len(chosen) <= 17 and len({r.cell for r in chosen.values()}) == len(chosen), 'nonunique or excessive permits')
    return chosen


class PE:
    def __init__(self, raw, wide):
        self.raw = raw
        head, = struct.unpack_from('<I', raw, 60)
        magic, machine, count, length = struct.unpack_from('<4sHH12xH', raw, head)
        opt = head+24
        need(raw[:2] == b'MZ' and magic == b'PE\0\0' and (machine, struct.unpack_from('<H', raw, opt)[0]) ==
             ((0x8664, 0x20b) if wide else (0x14c, 0x10b)), 'unexpected PE machine or format')
        self.base, = struct.unpack_from('<Q' if wide else '<I', raw, opt+(24 if wide else 28))
        self.dd = opt+(112 if wide else 96)
        need(opt+length >= self.dd+32 and struct.unpack_from('<I', raw, self.dd-4)[0] >= 4, 'missing PE directories')
        self.sections = {}
        for off in range(opt+length, opt+length+40*count, 40):
            name, vs, lo, size, pos, flags = struct.unpack_from('<8sIIII12xI', raw, off)
            name = name.rstrip(b'\0')
            end = lo+min(vs, size)
            need(name not in self.sections and pos+size <= len(raw) and
                 all(end <= a or lo >= b for a,b,_,_ in self.sections.values()), 'ambiguous PE mapping')
            need(not wide or (name == b'.text') == bool(flags & 0x20000000), 'unexpected executable section')
            if wide and name in (b'.text',b'.rdata',b'.pdata'):
                need(flags & 0xc0000000 == 0x40000000, 'writable or unreadable linked code/table section')
            self.sections[name] = lo, end, pos, flags

    def data(self, rva, n, section=None):
        for name, (lo, hi, pos, _) in self.sections.items():
            if (section is None or name == section) and lo <= rva <= rva+n <= hi:
                return self.raw[pos+rva-lo:pos+rva-lo+n]
        raise ValueError(f'unbacked RVA or wrong section at {rva:#x}+{n}')

    def string(self, rva):
        for lo, hi, pos, _ in self.sections.values():
            if lo <= rva < hi:
                start = pos+rva-lo
                return self.raw[start:self.raw.index(0, start, pos+hi-lo)].decode('ascii')
        raise ValueError('unbacked string')

    def guest(self, va, n):
        return self.data(va-self.base, n, b'.text')

    def imports(self):
        imports = defaultdict(list)
        at, size = struct.unpack_from('<II', self.raw, self.dd+8)
        for off in range(at, at+size-19, 20):
            lookup, stamp, _, module, table = struct.unpack('<5I', self.data(off,20))
            if not any((lookup,stamp,_,module,table)):
                return imports
            need(lookup and table and not stamp, 'bound or missing import table')
            dll = self.string(module)
            for index in range(0, 1 << 18, 4):
                value, = struct.unpack('<I', self.data(lookup+index,4))
                need(self.data(table+index,4) == dword(value), 'IAT differs from ILT')
                if not value:
                    break
                if not value >> 31:
                    imports[dll+'!'+self.string(value+2)].append(self.base+table+index)
            else:
                raise ValueError('unterminated import table')
        raise ValueError('unterminated import directory')


def check_permits(chosen, root, image, original_sites):
    rows = list(csv.DictReader(pin(root/W29/'checks/constructors.tsv', CTORS).decode('ascii').splitlines(), delimiter='\t'))
    hits = {int(row['slot_index']): row for row in rows if row['first_effect'] == REASON}
    need(len(rows) == 1301 and hits.keys() == SLOTS | {1641, 1643}, 'dormant constructor census')
    allowed = {int(hits[n]['first_site'], 16): hits[n] for n in SLOTS}
    imports = image.imports()
    need(image.base == 0x400000 and imports[IMPORT] == [SLOT] and imports['KERNEL32.dll!CloseHandle'] == [CLOSE], 'named import identity')
    policy = csv.DictReader(pin(root/'tools/offline/checkpoints.tsv', POLICY).decode().splitlines(), delimiter='\t')
    denied = {int(r['primary_va'],16) for r in policy if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    need(0x694da1 in denied and b'\n0x694da1\t' in original_sites, 'constructor dispatch hold missing')
    for pc, r in chosen.items():
        row = allowed.get(pc)
        need(row and int(row['root'],16) == r.owner == int(row['first_owner'],16) and
             row['class'] == 'blocked-certain' and row['first_mnemonic'] == 'CALL' and not row['call_path'], f'{pc:#x}: not a reviewed first site')
        need(image.data(int(row['slot_va'],16)-image.base,4) == dword(r.owner), 'original constructor pointer')
        need(not denied.intersection(range(r.owner,r.registration+5)) and not denied.intersection(range(r.exit,r.close+6)), 'policy veto')
        need(image.guest(r.owner,12) == b'\x6a\0'*3 + b'\xff\x15' + dword(SLOT) and
             image.guest(r.save,5) == b'\xa3'+dword(r.cell) and r.save < r.registration <= r.owner+64,
             f'{pc:#x}: anonymous call and full store')
        need(image.guest(r.exit,12) == b'\xa1'+dword(r.cell)+b'\x50\xff\x15'+dword(CLOSE), 'close is not a matching held use')
        call = image.guest(r.registration,7)
        need(call[0] == 0xe8 and r.registration+5+s32(call,1) == ATEXIT and call[5:] == b'\x59\xc3', 'registration edge')
        pushed = b'\x68' + dword(r.exit)
        need(image.guest(r.resume,r.registration-r.resume).count(pushed)==1 and
             (r.save==r.resume or image.guest(r.resume,5)==pushed), 'unbound exit argument or intervening instruction')
        for marker in (r.site(), f'{r.save:#x}\t5\t1\t{r.owner:#x}\tMOV\tnative\t\t\n'.encode(),
                       f'{r.registration:#x}\t5\t3\t{r.owner:#x}\tCALL\tcall\t0x694c8c\t\n'.encode(),
                       f'{r.close:#x}\t6\t4\t{r.exit:#x}\tCALL\tstop\t\timport:KERNEL32.dll!CloseHandle\n'.encode()):
            need(b'\n'+marker in original_sites, f'{pc:#x}: tuple not bound to listed instruction')


def manifest(directory, expected=None):
    path = directory/'generated.json'
    raw = pin(path, expected) if expected else path.read_bytes()
    m = obj(raw)
    need(set(m) == {'inputs','files','space'}, 'generated catalog format')
    for path, sha in m['files'].items():
        need(re.fullmatch(r'(?:bands/|operations/)?[a-zA-Z0-9_]+\.(?:cpp|hpp|tsv|txt|json|cmake|bin)',path) and
             re.fullmatch('[0-9a-f]{64}',sha), f'unsafe generated catalog entry: {path}')
    return m


def exact_hash(before, edits, label):
    h = hashlib.sha256()
    at, view = 0, memoryview(before)
    for old, new in edits:
        i = before.find(old, at)
        need(i >= 0, f'{label}: exact original row missing: {old[:70]!r}')
        h.update(view[at:i]); h.update(new)
        at = i+len(old)
    h.update(view[at:])
    return h.hexdigest()


def ledger(raw):
    need(raw.startswith(SERVICES), 'services.tsv header')
    services = {}
    for line in raw[len(SERVICES):].splitlines(keepends=True):
        m = re.fullmatch(rb'(0x[1-9a-f][0-9a-f]*)\t([a-z][a-z0-9_]*)\t([^\r\n\t]+)\n', line)
        need(m, 'noncanonical service row')
        pc = int(m[1],16)
        need(pc > next(reversed(services),0) and m[2] != b'mutex_create' and m[3] != IMPORT.encode(), 'unsorted or already admitted mutex')
        services[pc] = m[2].decode(), m[3].decode()
    return services


def tables(program):
    need(program.count(BLOCKS)==1, 'no unique block table')
    tail = program.split(BLOCKS)[1]
    blocks, edges = [], []
    for line in tail.split(b'};\n',1)[0].splitlines():
        m = BLOCK.fullmatch(line)
        need(m, 'malformed dispatch record')
        lo, hi, owner = (int(x,16) for x in m.groups()[:3])
        need(lo < hi and (not blocks or blocks[-1][1] <= lo), 'overlapping blocks')
        blocks.append((lo,hi,owner,m[4]+FN_SIG))
    m = re.search(rb'^static constinit const std::array<CallEdge,(\d+)> edges\{\{\n',tail,re.M)
    need(m, 'missing edge table')
    table, end = tail[m.end():].split(b'}};\n')
    need(end == b'static constinit const Program client{0x694faa,blocks,edges};\nconst Program& program() { return client; }\n}\n', 'inactive program')
    for line in table.splitlines():
        edge = EDGE.fullmatch(line)
        need(edge, 'malformed control edge')
        pc,target,resume = (int(x,16) for x in edge.groups()[:3])
        frame = ({b'open':1,b'close':2}[edge[4]], int(edge[5]), int(edge[6],16), int(edge[7],16)) if edge[4] else (0,0,0,0)
        need(not edges or edges[-1][0]<pc, 'overlapping control edges')
        edges.append((pc,target,resume,*frame))
    need(len(edges)==int(m[1])==61385 and len(blocks)==45790, 'changed control dimensions')
    return blocks, [b[0] for b in blocks], edges


def block_for(pc, blocks, starts):
    i = bisect_right(starts, pc)-1
    need(i>=0 and pc<blocks[i][1],f'{pc:#x}: outside dispatch table')
    return blocks[i]


def original_case(text, r, blocks, starts):
    old = r.case()
    at = text.find(old)
    need(at >= 0 and text.find(old,at+1)<0, f'{r.pc:#x}: original stop not unique')
    lo,hi,owner,symbol = block_for(r.pc,blocks,starts)
    fn = text.rfind(b'\nTransfer ',0,at)
    need(owner==r.owner==lo and r.registration+5 < hi and fn>=0 and
         text.startswith(b'\nTransfer '+symbol.split(b'(')[0]+b'([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n',fn) and
         text.find(b'\n}\n',fn,at)<0 and text.startswith(f'case {r.resume:#x}:\n'.encode(),at+len(old)), f'{r.pc:#x}: inactive source case')
    tail = text[at:text.index(b'\ndefault:',at)]
    need(f'case {r.save:#x}:\n// guest {r.save:#x} size=5 ops=1 kind=native\nop_MOV_89ffe8f6a817ff77(m,{r.save:#x},{r.cell:#x}u);\n'.encode() in tail and
         f'return call(m,{r.owner:#x},{r.registration:#x},0x694c8c,{r.registration+5:#x});'.encode() in tail and
         re.search(rb'(?m)^case (0x[0-9a-f]+):\n// guest \1 size=5 ops=3 kind=native\nop_PUSH_d0c2eb326264bb66\(m,\1,'+
                   hex(r.exit).encode()+rb'u,0x4u\);$',tail), 'inactive save/exit/registration')


def owner_changes(raw, chosen):
    changes = Counter(r.owner for r in chosen.values())
    edits, clean = [], 0
    for m in re.finditer(rb'(?m)^([0-9a-f]{8})\t[^\n]+\t(\d+)\n',raw):
        owner = int(m[1],16)
        if owner not in changes:
            continue
        n = int(m[2])-changes.pop(owner)
        need(n>=0, 'negative owner stop count')
        clean += n==0
        edits.append((m[0],m[0][:m.start(2)-m.start()] + str(n).encode()+b'\n'))
    need(not changes, 'missing owner row')
    return exact_hash(raw,edits,'functions.tsv'), clean


def source_gate(baseline, before, sites, services, selected, blocks, starts, post):
    files = before['files']
    def readbase(name): return pin(baseline/name,files[name])
    edits = defaultdict(list)
    for r in selected.values():
        edits[f'bands/{r.pc & ~65535:08x}.cpp'].append(r)
    for rel, rs in edits.items():
        src = readbase(rel)
        for r in rs:
            original_case(src,r,blocks,starts)
    listed = re.compile(rb'(?m)^(0x[0-9a-f]+)\t[56]\t[34]\t0x[0-9a-f]+\tCALL\tservice\t[^\n]*\n')
    need([int(m[1],16) for m in listed.finditer(sites)] == list(services), 'baseline services vs sites')
    for r in selected.values():
        need(b'\n'+r.site() in sites, 'nonrefused baseline site')
    if not post:
        return
    after = manifest(post)
    need(files.keys()==after['files'].keys() and before['space']==after['space'] and
         {k:v for k,v in before['inputs'].items() if k!='compiler'} == {k:v for k,v in after['inputs'].items() if k!='compiler'}, 'changed generated catalog scope or inputs')
    actual_files = {p.relative_to(post).as_posix() for p in post.rglob('*') if p.is_file()}
    need(actual_files==files.keys()|{'generated.json'}, 'unlisted candidate file or shadow header')
    expected = dict(files)
    expected['sites.tsv'] = exact_hash(sites,((r.site(),r.site(True)) for r in selected.values()),'sites.tsv')
    services.update((r.pc,('mutex_create',IMPORT)) for r in selected.values())
    expected['services.tsv'] = digest(SERVICES + b''.join(f'{pc:#x}\t{name}\t{label}\n'.encode() for pc,(name,label) in sorted(services.items())))
    for rel,rs in edits.items():
        expected[rel] = exact_hash(readbase(rel),((r.case(),r.case(True)) for r in rs),rel)
    expected['functions.tsv'],clean = owner_changes(readbase('functions.tsv'),selected)
    stats = obj(readbase('program.json'))
    n = len(selected)
    stats['functions_with_stops'] -= clean
    stats['kinds']['stop'] -= n
    stats['kinds']['service'] += n
    stats['local_effects'] += n
    stats['stops'][REASON] -= n
    candidate = pin(post/'program.json',after['files']['program.json'])
    need(obj(candidate)==stats, 'program metadata drift')
    expected['program.json'] = digest(candidate)
    # Every executable and control-bearing file is invariant unless its *entire*
    # expected output hash was just derived from exact replacements above.
    for rel,sha in expected.items():
        need(after['files'][rel]==sha,f'{rel}: unexpected candidate change')
        if rel!='program.json':
            pin(post/rel,sha)


def tokens(text):
    need('\\' not in text and '??' not in text and '%:' not in text and '/*' not in text and 'R"' not in text, 'ambiguous runtime source')
    return re.sub(r'//[^\n]*','',text)


def plain(text):
    body = tokens(text)
    for line in body.splitlines():
        if '#' in line:
            need(re.fullmatch(r'\s*#(?:pragma once|include (?:"[\w./]+"|<[\w./]+>))\s*',line), 'nonliteral preprocessing in binding')
    return body


def enum_names(text):
    forms = re.findall(r'(?m)^enum class Service\s*\{([^{}]*)\};',plain(text))
    need(len(forms)==1, 'missing or repeated enum')
    names = [x.strip() for x in forms[0].strip().removesuffix(',').split(',')]
    need(len(names)==len(set(names)) and all(re.fullmatch('[a-z][a-z0-9_]*',x) for x in names), 'bad or explicit Service ordinal')
    return {n:i for i,n in enumerate(names)}


def rule_header(text, selected):
    body = plain(text)
    head = r'\s*#pragma once\s+#include "pcode_runtime.hpp"\s+'
    decl = r'namespace\s+whole::mutex_guest\s*\{\s*using\s+pcode::u32\s*;\s*struct\s+Rule\s*\{\s*u32\s+pc\s*,\s*save\s*,\s*cell\s*;\s*\};\s*inline\s+constexpr\s+'
    if not selected:
        need(re.fullmatch(head+r'#include <array>\s+'+decl+r'std::array<Rule,\s*0>\s+rules\{\};\s*\}\s*',body),'empty standard rule table')
        return
    outer = re.fullmatch(head+decl+r'Rule\s+rules\[\]\s*=\s*\{([^;]*)\};\s*\}\s*',body)
    need(outer,'rule header is not the canonical plain table')
    packed = []
    row = re.compile(r'\s*\{\s*(0x[1-9a-f][0-9a-f]{0,7})u\s*,\s*(0x[1-9a-f][0-9a-f]{0,7})u\s*,\s*(0x[1-9a-f][0-9a-f]{0,7})u\s*\}\s*')
    tail = outer[1].strip()
    while tail:
        m = row.match(tail)
        need(m,'nonliteral rule entry')
        packed.append(tuple(int(x,16) for x in m.groups()))
        tail = tail[m.end():]
        if tail:
            need(tail[0]==',','missing rule separator')
            tail = tail[1:].strip()
    need(packed==[(r.pc,r.save,r.cell) for r in selected.values()], 'runtime rules differ from approvals')


def graph(text, lift, post, sources):
    paths = re.findall(rb'^  "\$\{CMAKE_CURRENT_LIST_DIR\}/([\w./]+\.cpp)"$',sources,re.M)
    expected = Counter((post/p.decode()).resolve().as_posix() for p in paths)
    for stem in ('main','program','image','loader','local_input','service'):
        expected[(lift/f'whole/{stem}.cpp').resolve().as_posix()] += 1
    rows = re.findall(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj?): \S+ (\S+)[^\n]*\n((?:  [^\n]*\n)*)',text,re.M)
    need(Counter(p.replace('$:',':') for _,p,_ in rows)==expected,'foreign source path or missing object')
    includes = {'-I'+p.resolve().as_posix() for p in (lift,lift/'whole',post)}
    for name,_,settings in rows:
        flags = re.findall(r'^  FLAGS = (.*)$',settings,re.M)
        inc = re.findall(r'^  INCLUDES = (.*)$',settings,re.M)
        need(len(flags)==len(inc)==1 and set(inc[0].split())==includes and '  DEFINES' not in settings and
             not re.search(r'(^| )(-D(?!NDEBUG( |$))|-include|-U|@)',flags[0]), f'{name}: preprocessing override')
    targets = re.findall(r'^build skyrace-offline\.exe: \S+ ([^|\n]*)',text,re.M)
    need(len(targets)==1 and Counter(targets[0].split())==Counter(n for n,_,_ in rows),'inactive or extra linked object')


def symbols(linkmap, wanted):
    """Repeated zero-sized LLD references are normal. Conflicting addresses are not."""
    found, owners, dimensions = {}, {}, {}
    for m in re.finditer(rb'(?m)^([0-9A-Fa-f]{8}) ([0-9A-Fa-f]{8}) +(\d+) +whole::([^\r\n]+)\r?$',linkmap):
        name = m[4]
        if name in wanted:
            rva = int(m[1],16)
            need(found.setdefault(name,rva)==rva,f'conflicting symbol rows: {name!r}')
            dim = int(m[2],16),int(m[3])
            need(dimensions.setdefault(name,dim)==dim,f'conflicting symbol dimensions: {name!r}')
            need(owners.setdefault(rva,name)==name,f'aliased map symbols at {rva:#x}')
    need(found.keys()==wanted,f'missing exact map symbol: {list(wanted-found.keys())[:2]!r}')
    return found


def rule_extent(linkmap,addr,n):
    # Public symbol rows have size 0; only the LLD input-section contribution
    # establishes the bounds. Reject an approved prefix of a longer stale table.
    entries = re.findall(rb'(?m)^([0-9a-fA-F]{8}) ([0-9a-fA-F]{8}) +\d+ +CMakeFiles/skyrace-offline\.dir/[^:\r\n]+\.obj:\(\.rdata\$_ZN5whole11mutex_guest5rulesE\)\r?$',linkmap)
    extents = {(int(a,16),int(size,16)) for a,size in entries}
    need(len(extents)==1,'wrong linked runtime rule extent')
    at,size = extents.pop()
    need(at==addr and (size==n if n else 0<size<=16),'wrong linked runtime rule extent')
    return size


def near(code, start, target):
    for m in NEAR.finditer(code):
        pc = start+m.start()
        if pc+5+int.from_bytes(m[1],'little',signed=True)==target:
            yield pc


def unwind(pe):
    rva,size = struct.unpack_from('<II',pe.raw,pe.dd+24)
    lo,hi,_,_ = pe.sections[b'.text']
    windows = {}
    previous = lo
    for start,end,_ in struct.iter_unpack('<III',pe.data(rva,size,b'.pdata')):
        need(previous<=start<end<=hi,'overlap or unbounded Win64 RUNTIME_FUNCTION')
        windows[start] = end
        previous = end
    return windows


def physical_calls(code,start,callee,expected,windows):
    found, previous = {}, {}
    for call in near(code,start,callee):
        off = call-start
        if off>=11 and code[off-11:off-10]==b'\xba' and code[off-6:off-4]==b'\x41\xb8':
            pc,ordinal = struct.unpack_from('<I2xI',code,off-10)
            setup = call-11
        elif off>=8 and code[off-8:off-7]==b'\xba' and code[off-3:off]==b'\x45\x31\xc0':
            pc, = struct.unpack_from('<I',code,off-7)
            ordinal,setup = 0,call-8
        else:
            raise ValueError(f'unknown local_call setup at RVA {call:#x}')
        need(pc in expected and pc not in found,f'{pc:#x}: extra physical local_call')
        want,home = expected[pc]
        need(want==ordinal and home<=setup<call+5<=windows[home],f'{pc:#x}: wrong linked ordinal or caller')
        need(pc>previous.get(home,0),f'{pc:#x}: local_call PC order changed within dispatched function')
        previous[home] = pc
        found[pc] = call
    need(found.keys()==expected.keys(),'missing physical local_call')
    return found


HOLD_SITE = re.compile(rb'(?m)^(0x[0-9a-f]+)\t\d+\t\d+\t(?:0x[0-9a-f]+)?\t(CALL|MOV)\tstop\t[^\t\n]*\t(import:KERNEL32\.dll!(?:CreateMutexA|CloseHandle|WaitForSingleObject|ReleaseMutex)|offline:crt\.constructor_dispatch|import-value:MSVCR80\.dll!_decode_pointer)\n')
HOLD_CODE = re.compile(rb'\xb9(.{4})\x48\x8d\x15(.{4})\x4c\x8d\x05(.{4})\xe8(.{4})',re.S)


def held_calls(code,start,pe,sy,windows,blocks,starts,held):
    seen = set()
    for m in HOLD_CODE.finditer(code):
        pc = int.from_bytes(m[1],'little')
        if pc not in held:
            continue
        home = sy[block_for(pc,blocks,starts)[3]]
        setup,end = start+m.start(),start+m.end()
        need(pc not in seen and home<=setup<end<=windows[home] and end+s32(m[4])==sy[STOP] and
             (pe.string(start+m.end(2)+s32(m[2])),pe.string(start+m.end(3)+s32(m[3])))==held[pc],
             f'{pc:#x}: conflicting held-site caller, operation or reason')
        seen.add(pc)
    need(seen==held.keys(),f'missing linked refusal: {sorted(held.keys()-seen)[:3]}')
    return len(seen)


# Clang -O0 Win64 switch used by the 17 short root blocks. This is a static
# encoding recognizer, not a disassembler, emulator, or guest operation model.
SWITCH = re.compile(rb'\x48\x83\xec.\x48\x89\x4c\x24(?P<client>.)\x89\x54\x24(?P<pc>.)\x8b\x44\x24(?P=pc)\x05(?P<neg>.{4})\x89\xc1\x48\x89\x4c\x24(?P<index>.)\x83\xe8(?P<max>.)\x0f\x87(?P<default>.{4})\x48\x8b\x4c\x24(?P=index)\x48\x8d\x05(?P<table>.{4})\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


def switch_cases(pe,start,end,owner,pcs):
    m = SWITCH.match(pe.data(start,min(80,end-start),b'.text'))
    need(m and s32(m['neg'])==-owner,'unrecognized active root switch')
    bound = m['max'][0]
    table = start+m.end('table')+s32(m['table'])
    default = start+m.end('default')+s32(m['default'])
    need(start<default<end and bound<128,'unbounded root switch')
    offsets = struct.unpack('<'+'i'*(bound+1),pe.data(table,4*(bound+1),b'.rdata'))
    destinations = [table+n for n in offsets]
    need(all(start+m.end()<=a<end for a in destinations),'switch target outside owner')
    cases = {}
    for pc in pcs:
        need(owner<=pc<=owner+bound,'case exceeds switch bound')
        address = destinations[pc-owner]
        need(address!=default and destinations.count(address)==1,'wrong or aliased case-table entry')
        cases[pc] = address
    return cases,b'\x48\x8b\x4c\x24'+m['client']


def target(pe,call):
    data = pe.data(call,5,b'.text')
    need(data[:1]==b'\xe8',f'missing direct call at {call:#x}')
    return call+5+s32(data,1)


def selected_case(pe,r,start,end,sym,service_ordinal,physical):
    pcs = {r.pc,r.resume,r.save}
    cases,load = switch_cases(pe,start,end,r.owner,pcs)
    a,b,c = cases[r.pc],cases[r.resume],cases[r.save]
    if service_ordinal is None:
        code = pe.data(a,24,b'.text')
        need(code[:5]==b'\xb9'+dword(r.pc) and code[5:8]==b'\x48\x8d\x15' and
             code[12:15]==b'\x4c\x8d\x05' and target(pe,a+19)==sym[STOP] and
             pe.string(a+12+s32(code,8))=='CALL' and pe.string(a+19+s32(code,15))==REASON,'reference root is not an active stop')
    else:
        prefix = load+b'\xba'+dword(r.pc)+b'\x41\xb8'+dword(service_ordinal)
        call = a+len(prefix)
        need(pe.data(a,len(prefix),b'.text')==prefix and target(pe,call)==sym[CALL] and
             physical[r.pc]==call and call+5==b,'mutex call is not the active switch case or exact fall-through')
    save = load+b'\xba'+dword(r.save)+b'\x41\xb8'+dword(r.cell)
    need(pe.data(c,len(save),b'.text')==save and target(pe,c+len(save))==sym[SAVE], 'wrong live full-store PC/cell/helper')
    if r.save!=r.resume:
        push = load+b'\xba'+dword(r.resume)+b'\x41\xb8'+dword(r.exit)+b'\x41\xb9'+dword(4)
        need(pe.data(b,len(push),b'.text')==push and target(pe,b+len(push))==sym[PUSH] and b+len(push)+5==c,
             'intervening exit push or ordinary save continuation changed')
    return {'case_rva':hex(a),'resume_rva':hex(b),'save_rva':hex(c)}


BODY_PROLOGUE = re.compile(rb'\x48\x81\xec.{4}\x4c\x89\x84\x24.{4}\x48\x89\x8c\x24(?P<client>.{4})\x48\x89\x94\x24.{4}\x44\x89\x8c\x24(?P<ordinal>.{4})',re.S)
BODY_SWITCH = re.compile(rb'\x8b\x84\x24(?P<ordinal>.{4})\x83\xc0(?P<neg>.)\x89\xc1\x48\x89\x4c\x24(?P<index>.)\x83\xe8(?P<max>.)\x0f\x87(?P<default>.{4})\x48\x8b\x4c\x24(?P=index)\x48\x8d\x05(?P<table>.{4})\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


def frame_dispatch(pe,sy,windows,enum,active):
    """Select the actual Win64 body switch with the spilled fourth ABI argument.

    Merely finding the helper somewhere in local_call_body does not bind it to
    the mutex ordinal. The older same-signature cases independently anchor the
    already live Frame and common finish continuation.
    """
    body = sy[BODY]
    end = windows[body]
    code = pe.data(body,end-body,b'.text')
    prologue = BODY_PROLOGUE.match(code)
    need(prologue,'unrecognized local_call_body prologue')
    switches = [m for m in BODY_SWITCH.finditer(code) if m['ordinal']==prologue['ordinal']]
    need(len(switches)==1,'ambiguous runtime Service switch')
    m = switches[0]
    first = -int.from_bytes(m['neg'],'little',signed=True)
    bound = m['max'][0]
    need(0<=first and bound<128,'unbounded or sign-extended runtime Service switch')
    last = first+bound
    table = body+m.end('table')+s32(m['table'])
    default = body+m.end('default')+s32(m['default'])
    cases = [table+off for off, in struct.iter_unpack('<i',pe.data(table,4*(bound+1),b'.rdata'))]
    need(all(body+m.end()<=a<end for a in [*cases,default]), 'runtime Service switch escapes body')
    frame = finish = None
    targets = [('move_secure',MOVE),('control_precision',PRECISION)]
    if active:
        targets.append(('mutex_create',CALLEE))
    for name,symbol in targets:
        i = enum[name]
        need(first<=i<=last,'runtime Service switch excludes ordinal')
        case = cases[i-first]
        need(case+26<=end,'runtime Service switch escapes body')
        if symbol==CALLEE:
            need(not case<=default<case+21 and all(j==i-first or not case<=a<case+21 for j,a in enumerate(cases)),
                 'another Service or default enters mutex helper setup')
        row = pe.data(case,26,b'.text')
        need(row[:8]==b'\x48\x8b\x8c\x24'+prologue['client'] and row[8:12]==b'\x48\x8d\x94\x24' and
             target(pe,case+16)==sy[symbol],f'{name}: wrong active body case, client or helper')
        after = case+21
        resume = after
        if row[21]==0xe9:
            resume += 5+s32(row,22)
        elif row[21]==0xeb:
            resume += 2+int.from_bytes(row[22:23],'little',signed=True)
        need(body<=resume<end and (frame is None or (row[12:16],resume)==(frame,finish)), f'{name}: wrong Frame or retirement')
        frame,finish = row[12:16],resume
    return hex(finish)


def linked(pe,linkmap,services,enum,blocks,starts,edges,selected,held,*,reference=False):
    active = 'mutex_create' in enum and not reference
    special = {CALL,STOP,SAVE,PUSH,BODY,MOVE,PRECISION,b'program()',b'client',b'blocks',b'edges'}
    if active:
        special.update((RULES,CALLEE))
    else:
        need(not any(re.search(rb' +whole::'+re.escape(name)+rb'\r?$',linkmap,re.M) for name in (RULES,CALLEE)),'unexpected mutex runtime in predecessor')
    sy = symbols(linkmap,special | {name for _,_,_,name in blocks})
    program,client,bt,et = (sy[k] for k in (b'program()',b'client',b'blocks',b'edges'))
    want = (0x694faa,pe.base+bt,len(blocks),pe.base+et,len(edges))
    need(pe.data(program,8,b'.text')==b'\x48\x8d\x05'+struct.pack('<i',client-program-7)+b'\xc3' and
         struct.unpack('<I4xQQQQ',pe.data(client,40,b'.rdata'))==want,'inactive linked program or changed spans')
    for b,actual in zip(blocks,BR.iter_unpack(pe.data(bt,len(blocks)*BR.size,b'.rdata')),strict=True):
        need(actual==(*b[:3],pe.base+sy[b[3]]),f'{b[0]:#x}: changed linked dispatch record')
    for row,actual in zip(edges,ER.iter_unpack(pe.data(et,len(edges)*ER.size,b'.rdata')),strict=True):
        need(row==actual,f'{row[0]:#x}: changed linked call edge')
    windows = unwind(pe)
    expected = {}
    for pc,(service,_) in services.items():
        _,_,owner,fn = block_for(pc,blocks,starts)
        need(owner and sy[fn] in windows and service in enum,'inactive local_call owner or service')
        expected[pc] = enum[service],sy[fn]
    start,end,_,_ = pe.sections[b'.text']
    need(sy[CALL] in windows,'unbounded local_call entry')
    code = pe.data(start,end-start,b'.text')
    physical = physical_calls(code,start,sy[CALL],expected,windows)
    stops = held_calls(code,start,pe,sy,windows,blocks,starts,held)
    checks = {}
    for pc,r in selected.items():
        lo = sy[block_for(pc,blocks,starts)[3]]
        checks[hex(pc)] = selected_case(pe,r,lo,windows[lo],sy,None if reference else enum['mutex_create'],physical)
    retirement = frame_dispatch(pe,sy,windows,enum,active)
    if active:
        # Link the actual inline-constexpr table, not a matching byte string
        # somewhere in the image. Bind the runtime helper to the real local body.
        packed = b''.join(struct.pack('<III',r.pc,r.save,r.cell) for r in selected.values())
        size = rule_extent(linkmap,sy[RULES],len(packed))
        # An empty std::array has ABI-dependent padding, but never a positive
        # record. Require the complete zero-initialized object in that case.
        need(pe.data(sy[RULES],size,b'.rdata')==(packed or bytes(size)),'linked rule words or order differ')
        h = sy[CALLEE]
        need(h in windows, 'unbounded mutex_create')
        guard = pe.data(h,windows[h]-h,b'.text')
        # Actual range/array operand, materialized by RIP-relative LEA inside
        # the guard. An unreferenced copy with the correct words is not enough.
        need(any(h+m.end()+s32(m[1])==sy[RULES] for m in
                 re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d](.{4})',guard,re.S)), 'rule table not referenced by the guard')
        for caller,callee in ((CALL,BODY),(BODY,CALLEE)):
            a = sy[caller]
            need(a in windows and sy[callee] in windows and
                 len(list(near(pe.data(a,windows[a]-a,b'.text'),a,sy[callee])))==1,'missing linked runtime service path')
    return {'service_calls':len(physical),'held_refusals':stops,'frame_finish_rva':retirement,'dispatch_blocks':len(blocks),'control_edges':len(edges),'selected':checks,
            'linked_sha':digest(pe.raw),'map_sha':digest(linkmap)}


def successor(refdir,ref,before,oldsites,sites,prior,current,approved):
    """The explicit predecessor seal identifies the revision, not extra W31 authority."""
    files,basefiles = ref['files'],before['files']
    for k in ('client','policy','functions','listing'):
        need(ref['inputs'][k]==before['inputs'][k], 'successor input drift')
    need(files.keys()==basefiles.keys() and all(current.get(pc)==row for pc,row in prior.items()),'replaced W29 file or prior service')
    need(before['inputs']['compiler'][W30+'/approved.tsv']==CRT_APPROVED, 'W30 catalog omits its approved projection')
    rows = csv.DictReader(approved.decode('ascii').splitlines(),delimiter='\t')
    frozen = {int(r['pc'],16):(int(r['owner'],16),r['service']) for r in rows}
    need(len(frozen)==20 and current.keys()-prior.keys()==frozen.keys(), 'changed W30 scope')
    edits = []
    bands = defaultdict(list)
    for pc,(name,label) in current.items():
        if pc in prior:
            continue
        home,service = frozen[pc]
        need(service==name and CRT[service]==label,'successor adds non-CRT or misnamed service')
        prefix = f'\n{pc:#x}\t'.encode()
        i = oldsites.index(prefix)+1
        old = oldsites[i:oldsites.index(b'\n',i)+1]
        address,size,ops,owner,mn,kind,dst,reason = old[:-1].split(b'\t')
        need((owner,mn,kind,size,ops,dst,reason)==(hex(home).encode(),b'CALL',b'stop',b'6',b'4',b'',('import:'+label).encode()), 'successor widened non-CRT site')
        new = b'\t'.join([address,size,ops,owner,mn,b'service',dst,b''])+b'\n'
        edits.append((old,new)); bands[f'bands/{pc & ~65535:08x}.cpp'].append((pc,name,int(owner,16),int(size),int(ops),reason))
    need(exact_hash(oldsites,edits,'successor sites')==digest(sites),'successor changes other W29 sites')
    for rel in files:
        if rel.startswith('bands/'):
            if rel not in bands:
                need(files[rel]==basefiles[rel],f'changed non-CRT band {rel}')
                continue
            src = pin(refdir/rel,files[rel]); changes = []
            for pc,name,owner,size,ops,reason in bands[rel]:
                head = f'case {pc:#x}:\n// guest {pc:#x} size={size} ops={ops} kind='.encode()
                i = src.index(head)
                end = src.index(b'\n',src.index(b'\n',i+len(head))+1)+1
                old = src[i:end]
                need(old.startswith(head+b'stop\n'+f'return stop({pc:#x},"CALL","'.encode()+reason+b'"); // '),'successor changes inactive stop')
                new = head+f'service\nlocal_call(m,{pc:#x},Service::{name});\n'.encode()
                if src.startswith(b'default:',end):
                    new += f'return {{{owner:#x},{pc+size:#x}}};\n'.encode()
                changes.append((old,new))
            need(exact_hash(src,changes,rel)==basefiles[rel],f'successor has collateral changes in {rel}')
        elif rel not in {'program.json','functions.tsv','services.tsv','sites.tsv'}:
            need(files[rel]==basefiles[rel],f'successor changed {rel}')


def runtime(lift,selected,prior_enum,base_main):
    whole = lift/'whole'
    enum = enum_names((whole/'service.hpp').read_text(encoding='utf8'))
    need(all(enum.get(n)==i for n,i in prior_enum.items()),'existing predecessor ordinal changed')
    if not selected and 'mutex_create' not in enum:
        need(not (whole/'mutex_sites.hpp').exists(), 'inactive mutex table')
        return enum
    impl = plain((whole/'service.cpp').read_text(encoding='utf8'))
    need('mutex_create' in enum and re.search(r'^#include "mutex_create.hpp"$',impl,re.M),'missing production mutex include/ordinal')
    need(len(re.findall(r'case Service::mutex_create\s*:',impl))==2 and
         re.search(r'case Service::mutex_create\s*:\s*return\s*\{\s*3\s*,\s*false\s*,\s*true\s*\}\s*;',impl) and
         re.search(r'case Service::mutex_create\s*:\s*(?:whole::)?mutex_create\(m,\s*frame\);\s*(?:break;|finish\(\);\s*return;)',impl),
         'missing exact stdcall signature/dispatch/retirement')
    rule_header((whole/'mutex_sites.hpp').read_text(encoding='utf8'),selected)
    # This is the actual target's trusted bootstrap, not a test Client.
    # Do not accept an issuer constructed only in one of the test fixtures.
    bootstrap = (whole/'main.cpp').read_text(encoding='utf8')
    setup = 'machine.mutexes.emplace(machine.ram);'
    loop = 'for (;;) next = dispatch(guest, machine, next);'
    lines = [line.strip() for line in bootstrap.splitlines()]
    need(lines.count(setup)==lines.count(loop)==1 and lines.index(setup)<lines.index(loop) and
         'Transfer next{guest.entry, guest.entry};' in lines,'issuer not configured on the production client')
    def main_tokens(lines):
        return [s.strip() for s in lines if s.strip() and not s.strip().startswith('//')]
    need([s for s in main_tokens(lines) if s not in (setup,'#include "mutex_guest.hpp"')]==main_tokens(base_main.splitlines()),
         'changed bootstrap control or disabled issuer setup')
    guard = plain((whole/'mutex_create.hpp').read_text(encoding='utf8'))
    need(re.search(r'^#include "mutex_sites.hpp"$',guard,re.M) and 'mutex_guest::rules' in guard,'guard does not consume the rule table')
    return enum


def verify(a):
    root = a.root.resolve()
    w29 = root/W29
    seal = obj(pin(w29/'INDEX.json',INDEX))
    index = seal['integrity']
    rd = w29/'generated'
    ref = manifest(rd,CATALOG)
    need(index['generated/generated.json']==CATALOG and ref['files']['sites.tsv']==SITES,'W29 catalog chain')
    raw = pin(a.approved,a.approved_sha)
    chosen = selection(raw)
    oldsites = pin(rd/'sites.tsv',SITES)
    check_permits(chosen,root,PE(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',CLIENT),False),oldsites)
    prior = ledger(pin(rd/'services.tsv',ref['files']['services.tsv']))
    need(len(prior)==1916 and obj(pin(rd/'program.json',ref['files']['program.json']))['kinds']['stop']==59349,'W29 base census')
    baseline = a.baseline.resolve() if a.baseline else rd
    if baseline==rd:
        need(a.baseline_sha in (None,SITES) and a.baseline_catalog_sha in (None,CATALOG),'incorrect frozen W29 pins')
        before,sites,services = ref,oldsites,dict(prior)
    else:
        need((a.baseline_sha,a.baseline_catalog_sha)==(CRT_SITES,CRT_CATALOG),'incorrect independently frozen W30 pins')
        before = manifest(baseline,a.baseline_catalog_sha)
        need(before['files']['sites.tsv']==a.baseline_sha,'baseline seals disagree')
        sites = pin(baseline/'sites.tsv',a.baseline_sha)
        services = ledger(pin(baseline/'services.tsv',before['files']['services.tsv']))
        successor(rd,ref,before,oldsites,sites,prior,services,pin(root/W30/'approved.tsv',CRT_APPROVED))
    program = pin(baseline/'program.cpp',before['files']['program.cpp'])
    blocks,starts,edges = tables(program)
    for marker in (b'\n0x694da1\t5\t3\t0x694ce9\tCALL\tstop\t0x69572e\toffline:crt.constructor_dispatch\n',
                   b'\n0x694bff\t6\t1\t0x694bed\tMOV\tstop\t\timport-value:MSVCR80.dll!_decode_pointer\n'):
        need(marker in sites,'earlier constructor or registration hold removed')
    count = len(services)
    predecessor = dict(services) if a.reference_link and a.post and baseline!=rd else services
    source_gate(baseline,before,sites,services,chosen,blocks,starts,a.post)
    report = {'ok':True,'mode':'preflight','authority':'none','baseline_sha':digest(sites),'baseline_catalog_sha':a.baseline_catalog_sha or CATALOG,
              'approved':len(chosen),'approved_sha':digest(raw),'prior_services':count,'held_first_slots':[1641,1643],
              'held_constructor_dispatch':'0x694da1','held_registration_dependency':'0x694bff'}
    if a.reference_link or a.post:
        hpp = 'tools/lift/whole/service.hpp'
        held = {int(m[1],16):(m[2].decode(),m[3].decode()) for m in HOLD_SITE.finditer(sites)}
        en = enum_names(pin(w29/'source'/hpp,seal['source_snapshot'][hpp]).decode())
    if a.reference_link:
        report['w29_reference'] = linked(PE(pin(w29/'build/skyrace-offline.exe',W29_PE),True),
            pin(w29/'build/skyrace-offline.map',index['build/skyrace-offline.map']),prior,en,blocks,starts,edges,chosen,held,reference=True)
    if (a.post or a.reference_link) and baseline!=rd:
        en = {**en, **{name:i for i,name in enumerate(CRT,len(en))}}
        if a.reference_link:
            build = root/W30/'build'
            report['w30_reference'] = linked(PE(pin(build/'skyrace-offline.exe',W30_PE),True),
                pin(build/'skyrace-offline.map',W30_MAP),predecessor,en,blocks,starts,edges,chosen,held,reference=True)
    if a.post:
        graph((a.build/'build.ninja').read_text(encoding='utf8'),a.lift,a.post,(a.post/'sources.cmake').read_bytes())
        for name in ('program.cpp','startup_c.hpp'):
            rel = 'tools/lift/whole/'+name
            raw = pin(w29/'source'/rel,seal['source_snapshot'][rel])
            live = (a.lift/'whole'/name).read_bytes()
            need(live==raw,f'changed production control or initializer: {name}')
        boot = 'tools/lift/whole/main.cpp'
        enum = runtime(a.lift,chosen,en,pin(w29/'source'/boot,seal['source_snapshot'][boot]).decode())
        report.update(mode='linked',mutex_ordinal=enum.get('mutex_create'),**linked(PE((a.build/'skyrace-offline.exe').read_bytes(),True),
            (a.build/'skyrace-offline.map').read_bytes(),services,enum,blocks,starts,edges,chosen,{p:v for p,v in held.items() if p not in chosen}))
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,default=Path.cwd())
    p.add_argument('--baseline',type=Path)
    p.add_argument('--baseline-sha')
    p.add_argument('--baseline-catalog-sha')
    p.add_argument('--approved',type=Path,required=True)
    p.add_argument('--approved-sha',required=True)
    for option in ('post','lift','build'):
        p.add_argument('--'+option,type=Path)
    p.add_argument('--reference-link',action='store_true',help='also check sealed W29 and, if selected, W30 maps and inert binaries (not a W31 postflight)')
    a = p.parse_args()
    if len({x is None for x in (a.baseline,a.baseline_sha,a.baseline_catalog_sha)})!=1:
        p.error('explicit baseline requires both independently sealed hashes')
    if len({x is None for x in (a.post,a.lift,a.build)})!=1:
        p.error('--post, --lift and --build go together; no source-only postflight')
    try:
        result = verify(a)
    except (OSError, ValueError, KeyError, IndexError, TypeError, struct.error) as e:
        result = {'ok':False,'error':str(e),'authority':'none'}
    print(json.dumps(result,sort_keys=True))
    return int(not result['ok'])


if __name__=='__main__':
    raise SystemExit(main())
