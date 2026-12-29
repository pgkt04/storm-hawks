"""Physical binding for the sealed table_branch profile. Reads a linked host as bytes only.

verify() follows independent source/manifest authentication by switch_link.py. No
client-byte decoder, generated-code execution, or general indirect-call authority.
"""
from bisect import bisect_right
from collections import defaultdict
from dataclasses import dataclass
from importlib.util import module_from_spec, spec_from_file_location
from itertools import pairwise
from pathlib import Path
import hashlib
import re
import struct


class Refused(ValueError):
    pass


def need(test, message):
    if not test:
        raise Refused('switch-link: ' + message)


U32 = struct.Struct('<I')
I32 = struct.Struct('<i')
BLOCK = struct.Struct('<III4xQ')
CLIENT = struct.Struct('<I4xQQQQ')
MAP = re.compile(r'^([0-9a-fA-F]+)\s+([0-9a-fA-F]+)\s+(\d+)\s+(\S.*)$')
BLOCK_NAME = r'(?:fn|part|orphan)_[0-9a-f]{8}'
BLOCK_ROW = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(' + BLOCK_NAME + r')\},')
FORMALS = '(pcode::integer::Machine&, unsigned int, unsigned int, unsigned int)'
EXACT_FLAGS = {'-O0', '-O3', '-DNDEBUG', '-g0', '-Wall', '-Wextra', '-Wpedantic', '-Werror',
               '-ffp-contract=off', '-std=gnu++20', '-std=c++20'}


def word(text):
    need(re.fullmatch(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})', text), 'noncanonical dword: ' + repr(text))
    return int(text, 16)


@dataclass(frozen=True)
class Site:
    pc: int
    owner: int
    reg: int
    targets: tuple
    block: str
    unit: str


def block_symbol(name):
    return 'whole::' + name + '(whole::Client&, unsigned int)'


def spec(pack):
    return 'pcode::integer::Transfer whole::table_branch<' + ', '.join(f'{w}u' for w in pack) + '>' + FORMALS


def active_cpp(text, rows):
    """The prior verifier sealed these bytes. Extract the exact active table, not declarations."""
    head = 'static constinit const Block blocks[] = {\n'
    need(text.count(head) == 1, 'no unique source block table')
    inside, sep, _ = text.split(head)[1].partition('\n};\n')
    need(bool(sep), 'unterminated block table')
    blocks, names = [], set()
    for line in inside.splitlines():
        m = BLOCK_ROW.fullmatch(line)
        need(m is not None, 'invalid block record')
        lo, hi, owner = map(word, m.groups()[:3])
        need(lo < hi and (not blocks or blocks[-1][1] <= lo) and m[4] not in names, 'overlap or repeated block')
        blocks.append((lo, hi, owner, m[4]))
        names.add(m[4])
    end = re.search(r'\}\};\nstatic constinit const Program client\{(0x[0-9a-f]+),blocks,edges\};\n'
                    r'const Program& program\(\) \{ return client; \}\n\}\n\Z', text)
    edges = re.findall(r'^static constinit const std::array<CallEdge,(\d+)> edges\{\{$', text, re.M)
    need(end is not None and len(edges) == 1, 'source Program or edge span missing')
    starts = [b[0] for b in blocks]
    sites = []
    columns = 'pc owner cmp ja default reg table targets'.split()
    for row in rows:
        need(list(row) == columns, 'bad approved fields')
        pc, owner, _, _, default, reg, _ = (word(row[k]) for k in columns[:-1])
        pack = tuple(word(w) for w in row['targets'].split(','))
        need(2 <= len(pack) <= 128 and reg in (0, 4, 8, 12, 20, 24, 28) and
             (not sites or pc > sites[-1].pc), 'invalid selection count/order/register')
        def home(va, size):
            i = bisect_right(starts, va) - 1
            need(i >= 0 and va + size <= blocks[i][1] and owner and owner == blocks[i][2],
                 f'{va:#x} has no active same-owner block')
            return blocks[i][3]
        block = home(pc, 7)
        for va in (*pack, default):
            home(va, 1)
        sites.append(Site(pc, owner, reg, pack, block, f'bands/{pc & ~0xffff:08x}.cpp'))
    need(sites, 'empty selection is not a physical publication')
    return blocks, word(end[1]), int(edges[0]), sites


def bind_band(data, wanted):
    """Tie each selected PC, guard, default and case key to its live source switch."""
    headers = re.compile(rb'^Transfer ('+BLOCK_NAME.encode()+rb')\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n|'
                         rb'^case (0x[0-9a-f]+):\n|^default: return stop\(pc,"dispatch","unaligned instruction"\);\n\}\n\}\n', re.M)
    seen, current = set(), None
    for m in headers.finditer(data):
        if m[1]:
            current = m[1].decode()
        elif m[2]:
            key = int(m[2],16)
            if key not in wanted:
                continue
            name, site = wanted[key]
            need(key not in seen and current == name and m[2] == hex(key).encode(),
                 f'{key:#x} is not an active unique case of {name}')
            seen.add(key)
            if site:
                pack = ','.join(map(hex,site.targets))
                suffix = (f'// guest {key:#x} size=7 ops=4 kind=switch\n'
                          f'return table_branch<{pack}>(m,{key:#x},{site.owner:#x},{site.reg:#x});\n').encode()
                need(data.startswith(suffix,m.end()), f'incorrect active return statement at {key:#x}')
        else:
            current = None
    need(seen == wanted.keys(), 'missing selected guard/source/destination case')


def active_cases(post, blocks, sites, rows):
    starts = [b[0] for b in blocks]
    grouped = defaultdict(dict)
    for site,row in zip(sites,rows,strict=True):
        for va, width in ((site.pc,7),(word(row['cmp']),3),(word(row['ja']),site.pc-word(row['ja'])),
                          (word(row['default']),1), *((t,1) for t in site.targets)):
            i = bisect_right(starts,va)-1
            need(i >= 0 and width > 0 and va+width <= blocks[i][1] and blocks[i][2] == site.owner,
                 f'source/guard/target {va:#x} outside active same-owner block')
            group = grouped[f'bands/{va & ~0xffff:08x}.cpp']
            name, marked = group.get(va,(blocks[i][3],None))
            need(name == blocks[i][3], 'conflicting active blocks')
            group[va] = name, site if va == site.pc else marked
    for unit, wanted in grouped.items():
        bind_band((post/unit).read_bytes(),wanted)


class Image:
    """Require unambiguous initialized RVA and file ranges, including actual section rights."""
    def __init__(self, data):
        self.data = data
        need(len(data) >= 64 and data[:2] == b'MZ', 'not PE')
        p = U32.unpack_from(data, 60)[0]
        need(64 <= p <= len(data)-24 and data[p:p+6] == b'PE\0\0\x64\x86', 'not AMD64 PE')
        n = int.from_bytes(data[p+6:p+8], 'little')
        opt = int.from_bytes(data[p+20:p+22], 'little')
        p += 24
        need(0 < n <= 96 and opt >= 112 and p+opt+40*n <= len(data) and data[p:p+2] == b'\x0b\x02', 'bad PE32+ headers')
        self.base, = struct.unpack_from('<Q', data, p+24)
        size, headers = struct.unpack_from('<II', data, p+56)
        ndir, = U32.unpack_from(data, p+108)
        need(p+opt+40*n <= headers <= len(data) and 4 <= ndir <= (opt-112)//8, 'invalid PE directories')
        self.dirs = list(struct.iter_unpack('<II', data[p+112:p+112+8*ndir]))
        self.secs = {}
        vspans, fspans = [], []
        for j in range(n):
            rawname, vs, va, rs, off, flags = struct.unpack_from('<8sIIII12xI', data, p+opt+40*j)
            name = rawname.rstrip(b'\0').decode('ascii')
            need(name not in self.secs and va >= headers and va+max(vs,rs) <= size and
                 (not rs or headers <= off <= off+rs <= len(data)), 'invalid section: ' + name)
            self.secs[name] = va, min(vs, rs), off, flags
            if max(vs, rs):
                vspans.append((va, va+max(vs,rs)))
            if rs:
                fspans.append((off, off+rs))
            need(not flags & 0x20000000 or name == '.text', 'extra executable section')
        for spans in (vspans, fspans):
            spans.sort()
            need(all(x[1] <= y[0] for x,y in pairwise(spans)), 'overlapping PE sections')
        for name, flags in (('.text', 0x60000020), ('.rdata', 0x40000040), ('.pdata', 0x40000040)):
            need(name in self.secs and self.secs[name][3] & 0xe0000060 == flags, 'missing section or wrong rights: ' + name)
        exception, length = self.dirs[3]
        need(length and length % 12 == 0, 'missing or partial AMD64 runtime-function table')
        self.unwind = {}
        hi = 0
        text, text_size = self.secs['.text'][:2]
        for lo, end, info in struct.iter_unpack('<III', self.at('.pdata', exception, length)):
            need(hi <= lo < end and text <= lo and end <= text+text_size and info,
                 'invalid/overlapping runtime-function extent')
            self.unwind[lo] = end
            hi = end
        self.starts = list(self.unwind)

    def at(self, section, va, n):
        lo, span, off, _ = self.secs[section]
        need(n >= 0 and lo <= va <= va+n <= lo+span, f'{va:#x}+{n:#x} outside backed {section}')
        return memoryview(self.data)[off+va-lo:off+va-lo+n]

    def backed(self, va, n):
        for start, span, off, _ in self.secs.values():
            if start <= va and va+n <= start+span:
                return memoryview(self.data)[off+va-start:off+va-start+n]
        raise Refused(f'switch-link: directory target {va:#x}+{n} is unbacked')

    def immutable(self, spans):
        """Section rights alone are insufficient if the loader relocates an element."""
        if not spans:
            return
        spans.sort()
        need(all(x[1] <= y[0] for x, y in pairwise(spans)), 'alias/overlap in sealed host evidence')
        ends = [b for _, b in spans]
        def disjoint(va, n):
            i = bisect_right(ends, va)
            need(i == len(spans) or va+n <= spans[i][0], f'loader-owned/relocated target array at {va:#x}')
        for j, (va, n) in enumerate(self.dirs):
            if n and j != 4:  # security directory uses file offsets
                disjoint(va, n)
        # Directory extents are not the complete write set: imports designate
        # IAT slots, and TLS designates a separate dword for its assigned index.
        for j in (11, 13, 14):  # bound/delay imports, managed image
            need(len(self.dirs) <= j or self.dirs[j] == (0,0), 'unreviewed loader write profile')
        if len(self.dirs) > 10 and self.dirs[10] != (0,0):
            va, n = self.dirs[10]
            need(n == 312, 'unreviewed host load-config size')
            config = bytearray(self.backed(va,n))
            for field in (0x70,0x78):
                pointer, = struct.unpack_from('<Q',config,field)
                need(pointer >= self.base, 'invalid host load-config slot')
                disjoint(pointer-self.base,8)
                config[field:field+8] = bytes(8)
            empty = bytearray(312)
            U32.pack_into(empty,0,312)
            U32.pack_into(empty,0x90,0x100)
            need(config == empty, 'unreviewed host load-config fields')
        if len(self.dirs) > 9 and self.dirs[9] != (0,0):
            va, n = self.dirs[9]
            need(n >= 40, 'truncated AMD64 TLS directory')
            index, = struct.unpack_from('<Q',self.backed(va,40),16)
            need(index >= self.base, 'invalid TLS index VA')
            disjoint(index-self.base,4)
        if self.dirs[1] != (0,0):
            va, n = self.dirs[1]
            need(n <= 20*1025, 'unreviewed import descriptor count')
            raw = self.backed(va,n)
            for pos in range(0,n-19,20):
                lookup, stamp, forwarder, dll, first = struct.unpack_from('<IIIII',raw,pos)
                if not any((lookup,stamp,forwarder,dll,first)):
                    break
                need(not stamp and dll and first, 'unreviewed bound import')
                table, count = lookup or first, 0
                while any(self.backed(table+count*8,8)):
                    count += 1
                    need(count <= 65535, 'unterminated or excessive import thunk table')
                disjoint(first,8*(count+1))
            else:
                raise Refused('switch-link: no terminator in import directory')
        if len(self.dirs) <= 5 or self.dirs[5] == (0,0):
            return
        va, size = self.dirs[5]
        need('.reloc' in self.secs and size > 0, 'missing base-relocation bytes')
        raw = self.at('.reloc', va, size)
        pos = 0
        while pos < size:
            need(pos+8 <= size, 'truncated relocation header')
            page, n = struct.unpack_from('<II', raw, pos)
            need(not page % 4096 and n >= 8 and not n % 4 and pos+n <= size, 'malformed relocation block')
            for (r,) in struct.iter_unpack('<H', raw[pos+8:pos+n]):
                if r >> 12:
                    need(r >> 12 == 10, 'unexpected AMD64 relocation type')
                    disjoint(page + (r & 4095), 8)
            pos += n


@dataclass(frozen=True)
class Label:
    rva: int
    unit: str
    start: int
    end: int


# Fixed displacement *fields* within the reviewed 362-byte Clang 23.1.8 -O0
# helper, reproduced at three distinct arities by an independently built,
# invented TU. Normalize exactly these four-byte fields, and separately bind
# every field to the required linked symbol. No wildcard branch/body matching.
NORMAL_HELPER = '7e6d555a1b2bf216ceb3a9487dd7720f3ffaf20df924446c89760e03e5878ebe'
ACCESSOR = bytes.fromhex('4883ec1048894c240848891424488b442408488b0c2448c1e1024801c84883c410c3')
STEP = 'pcode::integer::Step::'
FIXED = {0x42:STEP+'Step(pcode::integer::Machine&, unsigned int, unsigned char)',
         0x6f:'__cxa_allocate_exception', 0x97:'typeinfo for pcode::integer::Fault', 0xa1:'__cxa_throw',
         0xb8:STEP+'reg(unsigned int, unsigned int) const', 0xea:'__cxa_allocate_exception',
         0x112:'typeinfo for pcode::integer::Fault', 0x11c:'__cxa_throw', 0x13d:STEP+'retire()'}


def members(pack):
    base = f'std::__1::array<unsigned int, {len(pack)}ull>::'
    return base+'size[abi:nqe230108]() const', base+'operator[][abi:nqe230108](unsigned long long) const'


def contributions(pack):
    # Exact Itanium spelling emitted by the audited Win64 Clang/LLD profile.
    name = '_ZN5whole12table_branchIJ'+''.join(f'Lj{word}E' for word in pack)+'EEEN5pcode7integer8TransferERNS2_7MachineEjjj'
    return '.text$'+name, '.rdata$_ZZ'+name[2:]+'E7targets', '.pdata$'+name, '.xdata$'+name


def map_labels(lines, image, expected, sites, objects, build_root=None):
    """All relevant LLD symbols must be in their own section/object contribution."""
    labels, sections, first_name, aliased = {}, {}, {}, set()
    pack_units = defaultdict(set)
    for site in sites:
        pack_units[site.targets].add(objects[site.unit])
    table_symbols = {name: (sec, pack_units[p]) for p in pack_units
                     for name, sec in ((spec(p), '.text'), (spec(p)+'::targets', '.rdata'))}
    expected.update(table_symbols)
    by_label, subs, found_subs, ranges = {}, {}, {}, defaultdict(list)
    for p in pack_units:
        code, data, pdata, xdata = contributions(p)
        by_label[spec(p)], by_label[spec(p)+'::targets'] = code, data
        for key in (code,data,pdata,xdata):
            subs[key] = pack_units[p]
        for name in members(p):
            expected[name] = '.text', None
    for name in FIXED.values():
        expected[name] = ('.rdata' if name.startswith('typeinfo ') else '.text'), None
    section, obj, subsection, lo, hi = '', '', '', 0, 0
    prefix = str(build_root).replace('\\','/').rstrip('/')+'/' if build_root else None
    for line in lines:
        line = line.rstrip('\r\n')
        m = MAP.fullmatch(line)
        if not m:
            need('table_branch' not in line, 'unparsed switch map record')
            continue
        va, n, align, name = int(m[1], 16), int(m[2], 16), int(m[3]), m[4]
        if align and re.fullmatch(r'\.[\w$.-]+', name):
            section, obj = name, ''
            if section in ('.text', '.rdata', '.pdata'):
                need(section not in sections and (va, n) == image.secs[section][:2], 'map and PE section coverage differ')
                sections[section] = (va, n)
            continue
        if align:
            # Input contributions are the only authority for a symbol's object.
            obj, subsection, lo, hi = '', '', va, va+n
            om = re.fullmatch(r'(.+):\((\.[^()]*)\)', name)
            if om:
                if section in sections and n:
                    start, size = sections[section]
                    need(start <= va <= va+n <= start+size, 'map object outside output section')
                    ranges[section].append((va,va+n))
                unit = om[1].replace('\\','/')
                if prefix and unit.startswith(prefix):
                    unit = unit[len(prefix):]
                subsection = om[2]
                if subsection.split('$',1)[0] == section:
                    obj = unit
                if 'table_branch' in subsection:
                    need(subsection in subs and unit in subs[subsection] and subsection not in found_subs,
                         'unapproved or repeated switch object contribution: '+subsection)
                    found_subs[subsection] = section, va, n
            else:
                need('table_branch' not in name, 'unrecognized switch contribution record')
            continue
        wanted = expected.get(name)
        if section in ('.text', '.rdata') and first_name.setdefault(va, name) != name:
            aliased.add(va)
        if wanted is None:
            need('table_branch' not in name, 'unknown switch specialization/symbol: ' + name)
            continue
        need(n == 0 and obj and lo <= va < hi and section in sections, 'symbol outside active contribution: ' + name)
        sec, units = wanted
        need(section == sec and (units is None or obj in units) and (name not in by_label or by_label[name] == subsection),
             'wrong linked object/contribution: ' + name)
        record = Label(va, obj, lo, hi)
        need(labels.setdefault(name, record) == record, 'conflicting linked symbol/contribution: ' + name)
    need(expected.keys() == labels.keys(), 'missing linked symbol: ' + str(next(iter(expected.keys()-labels.keys()), '')))
    need(not any(lab.rva in aliased for lab in labels.values()), 'aliased linked symbol')
    for spans in ranges.values():
        spans.sort()
        need(all(x[1] <= y[0] for x,y in pairwise(spans)), 'overlapping input contributions in map')
    need(found_subs.keys() == subs.keys(), 'missing specialization contribution')
    for pack in pack_units:
        _,_,pdata,xdata = contributions(pack)
        psec,pva,pn = found_subs[pdata]
        xsec,xva,xn = found_subs[xdata]
        func = labels[spec(pack)].rva
        elo,elen = image.dirs[3]
        need(psec == '.pdata' and pn == 12 and elo <= pva <= elo+elen-12 and (pva-elo)%12 == 0 and
             xsec == '.rdata' and xn == 8 and image.at(xsec,xva,xn) == bytes.fromhex('01 07 02 00 07 01 19 00') and
             struct.unpack('<III',image.at(psec,pva,pn)) == (func,func+362,xva),
             'inactive or mismatched linked runtime-function metadata')
    return labels


def machine_slot(body):
    # Plain Clang Win64 block prologue: save incoming RCX; optional preceding EDX save.
    m = re.match(rb'(?:\x48\x83\xec(.)|\x48\x81\xec(.{4}))(?:\x89(?:\x54\x24.|\x94\x24.{4}))?'
                 rb'\x48\x89(?:\x4c\x24(.)|\x8c\x24(.{4}))', body, re.S)
    need(m, 'no plain saved machine argument in selected host block')
    frame = int.from_bytes(m[1] or m[2], 'little', signed=True)
    disp = int.from_bytes(m[3] or m[4], 'little', signed=True)
    need(32 <= disp and disp+8 <= frame, 'machine spill outside private stack frame')
    return disp, frame


def setup(text, at, lower, slot, site):
    # Four contiguous, independent writes. No wildcard instruction between them.
    forms = [(b'\xba' + U32.pack(site.pc),), (b'\x41\xb8' + U32.pack(site.owner),),
             (b'\x41\xb9' + U32.pack(site.reg),) + ((b'\x45\x31\xc9', b'\x45\x33\xc9') if site.reg == 0 else ()),
             (b'\x48\x8b\x8c\x24' + U32.pack(slot),) +
             ((b'\x48\x8b\x4c\x24' + bytes([slot]),) if slot < 128 else ())]
    # Backtrack only across the four exact encodings: one immediate can end with
    # the bytes of another instruction, so a greedy suffix match is insufficient.
    def consume(end, remaining):
        if not remaining:
            return True
        for i in remaining:
            for s in forms[i]:
                if end-len(s) >= lower and text[end-len(s):end] == s and consume(end-len(s), remaining-{i}):
                    return True
        return False
    if consume(at, frozenset(range(4))):
        return True
    # Equal PC and owner may be materialized just once by Clang. The only
    # alternative observed is a final MOV EDX,R8D after the proved R8D literal.
    return site.pc == site.owner and at >= lower+3 and text[at-3:at] == b'\x44\x89\xc2' and consume(at-3,{1,2,3})


def return_arm(body, after, machine, frame):
    """Only the compiler's store of returned RAX and jump/fallthrough to the
    same-slot reload and terminal stack-restoring RET are accepted."""
    store = re.match(rb'\x48\x89(?:\x44\x24(.)|\x84\x24(.{4}))',body[after:],re.S)
    need(store, 'switch result not stored by active arm')
    offset = int.from_bytes(store[1] or store[2],'little',signed=True)
    need(32 <= offset <= frame-8 and (offset+8 <= machine or machine+8 <= offset), 'invalid result spill')
    pos = after+store.end()
    if body[pos:pos+1] == b'\xe9':
        need(pos+5 <= len(body), 'truncated switch arm exit')
        pos += 5 + I32.unpack_from(body,pos+1)[0]
    elif body[pos:pos+1] == b'\xeb':
        need(pos+2 <= len(body), 'truncated short arm exit')
        pos += 2 + int.from_bytes(body[pos+1:pos+2],'little',signed=True)
    restore = ((b'\x48\x83\xc4'+bytes([frame]),) if frame < 128 else ()) + (b'\x48\x81\xc4'+U32.pack(frame),)
    loads = ((b'\x48\x8b\x44\x24'+bytes([offset]),) if offset < 128 else ()) + (b'\x48\x8b\x84\x24'+U32.pack(offset),)
    need(after < pos < len(body) and any(body[pos:] == load+add+b'\xc3' for load in loads for add in restore),
         'switch return not delivered through native block epilogue')


def arrays(image, labels, packs, immutable_spans=()):
    spans, member_spans, result = list(immutable_spans), set(), {}
    for pack in packs:
        name = spec(pack)
        label, array = labels[name], labels[name+'::targets']
        va, dest = label.rva, array.rva
        need(va == label.start and va+362 == label.end == image.unwind.get(va),
             'specialization does not fill its exact runtime function/contribution')
        data = struct.pack('<'+'I'*len(pack), *pack)
        need(not dest % 4 and dest == array.start and dest+len(data) == array.end and
             image.at('.rdata',dest,len(data)) == data, 'wrong linked target array/order/extent')
        spans.extend(((dest,dest+len(data)),(va,va+362)))
        size_name, idx_name = members(pack)
        fields = FIXED | {0xce:name+'::targets', 0xd3:size_name, 0x128:name+'::targets', 0x12d:idx_name}
        body = bytearray(image.at('.text',va,362))
        for offset, target in fields.items():
            need(va+offset+4+I32.unpack_from(body,offset)[0] == labels[target].rva,
                 'unbound specialization operand at ' + hex(va+offset) + ': ' + target)
            body[offset:offset+4] = b'\0\0\0\0'
        need(hashlib.sha256(body).hexdigest() == NORMAL_HELPER, 'unrecognized linked specialization body/guards')
        size_code = b'\x50\x48\x89\x0c\x24\xb8'+U32.pack(len(pack))+b'\x59\xc3'
        for member, code in ((size_name,size_code),(idx_name,ACCESSOR)):
            lab = labels[member]
            need(lab.rva+len(code) == image.unwind.get(lab.rva) and lab.rva+len(code) <= lab.end and
                 image.at('.text',lab.rva,len(code)) == code, 'linked element accessor or count differs: ' + member)
            member_spans.add((lab.rva,lab.rva+len(code)))
        result[pack] = (va, dest)
    spans.extend(member_spans)
    image.immutable(spans)
    return result


def physical(image, lines, blocks, entry, edge_count, sites, objects, build_root=None):
    def obj(unit):
        need(unit in objects, 'active linked source missing from build graph: ' + unit)
        return {objects[unit]}
    expected = {symbol: (sec, obj('program.cpp')) for symbol, sec in
                [('whole::program()', '.text'), ('whole::blocks', '.rdata'), ('whole::edges', '.rdata'), ('whole::client', '.rdata')]}
    for lo, _, _, name in blocks:
        expected[block_symbol(name)] = '.text', obj(f'bands/{lo & ~0xffff:08x}.cpp')
    labels = map_labels(lines, image, expected, sites, objects, build_root)
    get = lambda name: labels['whole::'+name].rva
    prog, client, table, edges = map(get, ['program()', 'client', 'blocks', 'edges'])
    need(image.at('.text',prog,8) == b'\x48\x8d\x05'+I32.pack(client-prog-7)+b'\xc3', 'program() does not select client')
    need(CLIENT.unpack(image.at('.rdata',client,CLIENT.size)) ==
         (entry,image.base+table,len(blocks),image.base+edges,edge_count), 'active Program spans differ')
    need(table+BLOCK.size*len(blocks) <= labels['whole::blocks'].end, 'block table leaves object')
    for (lo,hi,owner,name), record in zip(blocks, BLOCK.iter_unpack(image.at('.rdata', table,BLOCK.size*len(blocks)))):
        need(record == (lo,hi,owner,image.base+labels[block_symbol(name)].rva), f'wrong physical block {lo:#x}')
    packs = set(s.targets for s in sites)
    edge_size = 56 * edge_count
    need(edges+edge_size <= labels['whole::edges'].end, 'ordinary edges leave linked contribution')
    edge_sha = hashlib.sha256(image.at('.rdata',edges,edge_size)).hexdigest()
    host_spans = {(prog,prog+8)}
    for site in sites:
        host = labels[block_symbol(site.block)].rva
        need(host in image.unwind, 'selected block has no runtime-function extent')
        host_spans.add((host,image.unwind[host]))
    if edge_size:
        host_spans.add((edges,edges+edge_size))
    bound = arrays(image,labels,packs, host_spans)
    seen = linked_calls(image,labels,bound,sites)
    array_pins = {pack:hashlib.sha256(image.at('.rdata',rva,4*len(pack))).hexdigest() for pack,(_,rva) in bound.items()}
    return {'calls': {hex(s.pc): {'call_rva':hex(seen[s.pc]), 'block':s.block, 'owner':hex(s.owner), 'reg':hex(s.reg),
            'specialization_rva':hex(bound[s.targets][0]), 'targets_rva':hex(bound[s.targets][1]),
            'words':len(s.targets), 'targets_sha256':array_pins[s.targets]} for s in sites},
            'blocks':len(blocks), 'specializations':len(bound), 'helper_normalized_sha256':NORMAL_HELPER,
            'edges_rva':hex(edges), 'edges_sha':edge_sha, 'edges':edge_count}


def linked_calls(image, labels, bound, sites):
    callees = {va:pack for pack,(va,_) in bound.items()}
    homes = defaultdict(list)
    for site in sites:
        home = labels[block_symbol(site.block)]
        end = image.unwind.get(home.rva, 0)
        need(home.rva < end <= home.end, 'selected block lacks exact runtime-function extent')
        homes[home.rva].append(site)
    seen, slots = {}, {}
    start, size = image.secs['.text'][:2]
    text = image.at('.text',start,size)
    special = sorted(callees)
    for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',text):
        i, field = m.start(), m.end()
        if field+4 > size:
            continue
        dst = start+field+4+I32.unpack_from(text,field)[0]
        if dst not in callees:
            k = bisect_right(special,dst)-1
            if k >= 0 and dst < special[k]+362:
                need(special[k] <= start+i < special[k]+362, f'foreign rel32 transfer into specialization interior at {start+i:#x}')
            continue
        idx = bisect_right(image.starts,start+i)-1
        home = image.starts[idx] if idx >= 0 else None
        need(text[i] == 0xe8 and home in homes and start+i+5 <= image.unwind[home],
             f'foreign, out-of-function, or jump transfer to table_branch at {start+i:#x}')
        if home not in slots:
            slots[home] = machine_slot(text[home-start:image.unwind[home]-start])
        slot, frame = slots[home]
        hits = [s for s in homes[home] if s.targets == callees[dst] and setup(text,i,home-start,slot,s)]
        need(len(hits) == 1 and hits[0].pc not in seen, f'unbound/repeated switch argument setup at {start+i:#x}')
        return_arm(text[home-start:image.unwind[home]-start],start+i+5-home,slot,frame)
        seen[hits[0].pc] = start+i
    need(seen.keys() == {s.pc for s in sites}, 'missing approved physical call')
    return seen


def build_objects(build, lift, post):
    # Use the existing strict source/link graph checker from this verifier's own
    # installation; never import Python from candidate --post, --lift or --build.
    path = Path(__file__).with_name('check_local_services.py')
    sp = spec_from_file_location('_table_link_active_graph',path)
    graph = module_from_spec(sp)
    sp.loader.exec_module(graph)
    files = graph.active_sources((post/'sources.cmake').read_text('ascii'), (lift/'CMakeLists.txt').read_text('utf-8'))
    ninja = (build/'build.ninja').read_text('utf-8')
    roots = graph.ninja_sources(ninja, files)
    need(roots == {'runtime':lift.resolve().as_posix()+'/', 'generated':post.resolve().as_posix()+'/'}, 'stale Ninja source root')
    prefix = roots['generated']
    objects = {}
    for m in re.finditer(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj): \S+ (\S+)[^\n]*\n((?:  [^\n]*\n)*)',ninja,re.M):
        src = m[2].replace('$:',':')
        flags = re.findall(r'^  FLAGS = (.*)$',m[3],re.M)
        need(len(flags) == 1 and set(flags[0].split()) <= EXACT_FLAGS and
             [s for s in flags[0].split() if s.startswith('-O')][-1:] == ['-O0'], 'unrecognized Clang -O0 profile')
        if src.startswith(prefix):
            objects[src[len(prefix):]] = m[1]
    need(set(objects) == set(files), 'missing generated object')
    return objects


def verify(build, lift, post, rows):
    """Link-only; callers must pin the W32 baseline, post publication and grant independently."""
    build, lift, post = map(Path,(build,lift,post))
    objects = build_objects(build,lift,post)
    evidence = active_cpp((post/'program.cpp').read_text('ascii'),rows)
    active_cases(post,evidence[0],evidence[3],rows)
    image = Image((build/'skyrace-offline.exe').read_bytes())
    with (build/'skyrace-offline.map').open(encoding='utf-8') as link_map:
        return physical(image,link_map,*evidence,objects,build.resolve().as_posix())
