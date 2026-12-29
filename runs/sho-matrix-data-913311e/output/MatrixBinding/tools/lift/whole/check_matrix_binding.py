"""Read only. Project sealed stop -> service edits; bind them to the active Win64 PE.

This checks physical identity, not eligibility. Never load a PE, run a generator,
import project code, evaluate an operation or infer permission from an import.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import struct
import sys


W30 = 'runs/sho-aligned-storage-913311e'
W31 = 'runs/sho-mutex-issuance-913311e'
W32 = 'runs/sho-matrix-data-913311e'
SEALED = {
    W31: ('0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10',
          'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1',
          '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'),
    W30: ('b925dbc665976284da6d7d22688fad11e0a07ff64a622443691a4fe81b3793fe',
          'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380',
          'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11'),
}
MUTEX = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
STORAGE = '63f7cd372627b1f16c22f697087d40e5ef926d46ab757ef6129c28125a3390c8'
PAIRS = '73c4d930b0f64e2160f5023fcbc098b1034bc4fe1fe9937a0b05d2dca6c398d7'
TARGETS = {'matrix_translation': (0x696cfa, 0x8a49c0, 'Translation'),
           'matrix_scaling': (0x696d18, 0x8a49ac, 'Scaling'),
           'matrix_transpose': (0x696d0c, 0x8a49b4, 'Transpose')}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
HEX = r'0x(?:0|[1-9a-f][0-9a-f]{0,7})'
U = struct.Struct('<I')
I = struct.Struct('<i')
BLOCK = struct.Struct('<III4xQ')
EDGE = struct.Struct('<QQQI4xQQQ')


class Refused(ValueError):
    pass


def require(value, message):
    if not value:
        raise Refused(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, digest):
    data = path.read_bytes()
    require(sha(data) == digest, f'pin mismatch: {path}')
    return data


def decode(data):
    def unique(pairs):
        d = dict(pairs)
        require(len(pairs) == len(d), 'duplicate JSON key')
        return d
    return json.loads(data, object_pairs_hook=unique)


def catalog(gen, digest=None):
    raw = (gen/'generated.json').read_bytes()
    require(digest is None or sha(raw) == digest, 'catalog pin')
    obj = decode(raw)
    files = obj['files']
    found = set()
    for path in gen.rglob('*'):
        require(not path.is_symlink() and path.resolve().is_relative_to(gen.resolve()), 'redirected member')
        if path.is_file() and path != gen/'generated.json':
            key = path.relative_to(gen).as_posix()
            with path.open('rb') as f:
                require(hashlib.file_digest(f, 'sha256').hexdigest() == files.get(key), 'catalog mismatch: '+key)
            found.add(key)
    require(found == files.keys() and set(obj) == {'space', 'inputs', 'files'}, 'catalog shape')
    return obj, sha(raw)


@dataclass(frozen=True)
class Site:
    pc: int
    owner: int
    resume: int
    target: int
    slot: int
    service: str

    @property
    def label(self):
        if self.service == 'mutex_create':
            return 'KERNEL32.dll!CreateMutexA'
        return 'd3dx9_36.dll!D3DXMatrix' + TARGETS[self.service][2]

    @property
    def width(self):
        return self.resume - self.pc

    @property
    def reason(self):
        return 'call-thunk' if self.target else 'import:' + self.label


def approved(data):
    require(data.startswith(HEADER) and data.endswith(b'\n'), 'invalid approval header')
    rows = {}
    prev = 0
    for line in data[len(HEADER):].decode('ascii').split('\n')[:-1]:
        *fields, name = line.split('\t')
        require(len(fields) == 5 and name in TARGETS and all(re.fullmatch(HEX, x) for x in fields), 'approval schema')
        site = Site(*(int(x, 16) for x in fields), name)
        require(site.pc > prev and site.owner and site.resume == site.pc+5 and
                (site.target, site.slot) == TARGETS[name][:2], 'ambiguous approval or wrong target')
        rows[site.pc] = site
        prev = site.pc
    return rows


# Static collars from the sealed image. In an affine collar ESP-based LEA precedes
# one PUSH; the self-transpose LEA precedes two. No machine state is evaluated.
EXTERNAL = {0x46a9f3: 0x53, 0x4c7fdb: 0x51, 0x4f0ec1: 0x51, 0x4f0fdd: 0x50,
            0x5023f7: 0x57, 0x6c3f7f: 0x52, 0x6c3fa4: 0x50}
LEA = re.compile(rb'\x8d([\x44\x4c\x54\x84\x8c\x94])\x24', re.S)
# Distance from the exact typed LEA boundary to the E8 opcode; never search for
# a coincidental byte sequence inside a displacement or another instruction.
DISTANCE = {
    0x47faec:18, 0x49f996:24, 0x49facb:24, 0x49fc10:21, 0x4a28c5:21, 0x4af60d:8,
    0x4afa4a:11, 0x4d05cb:15, 0x502cb1:17, 0x50cc7a:15, 0x50cda1:8, 0x510f8e:8,
    0x5181a9:14, 0x5182a2:20, 0x5226c1:26, 0x5226ee:12, 0x52861d:32, 0x528771:20,
    0x528f2b:15, 0x528fbe:8, 0x5686e7:40, 0x5b42e6:12, 0x5e89e8:8, 0x60dd8b:8,
    0x6bda07:24, 0x7cedc3:110, 0x7dd065:23, 0x81da54:36,
}


def deltas(site, prefix):
    if site.pc in EXTERNAL:
        require(prefix[-1] == EXTERNAL[site.pc] and site.service != 'matrix_transpose', 'external push')
        return 0, 0
    if site.pc in (0x5c712b, 0x7f4d6e):
        require(prefix.endswith((bytes.fromhex('50 8d 4c 24 14 51'), bytes.fromhex('51 8d 54 24 14 52'))), 'external input')
        return 0x18, 0
    m = LEA.match(prefix, len(prefix)-DISTANCE[site.pc])
    require(m, 'missing LEA at typed boundary')
    modrm = m[1][0]
    width = 4 if modrm & 128 else 1
    pos = m.end()+width
    displacement = int.from_bytes(prefix[m.end():pos], 'little', signed=True)
    reg = (modrm >> 3) & 7
    require(displacement >= 12 and not displacement % 4, 'invalid stack delta')
    if site.service == 'matrix_transpose':
        require((reg, prefix[pos:]) in ((0, b'\x50\x8b\xc8\x51'), (2, b'\x52\x8b\xc2\x50')), 'not a self pair')
        return displacement+8, displacement+8
    require(prefix[-1] == 0x50+reg, 'wrong output PUSH')
    return displacement+4, 0


def matrix_rows(root, client_hash, sites, names, sidecar):
    image = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', client_hash)
    result = []
    lines = ['pc\tout_delta\tin_delta\n']
    for s in sites.values():
        i, j = s.pc-0x400000, s.target-0x400000  # .text raw offset == RVA on this pinned image
        require(image[i:i+5] == b'\xe8'+I.pack(s.target-s.resume) and
                image[j:j+6] == b'\xff\x25'+U.pack(s.slot), 'wrong call/thunk pair')
        out, inp = deltas(s, image[i-112:i])
        result.append((s.pc, names.index(s.service), out, inp))
        lines.append(f'{s.pc:#x}\t{out:#x}\t{inp:#x}\n')
    raw = ''.join(lines).encode()
    if sidecar and sidecar.exists():
        require(sidecar.read_bytes() == raw, 'delta sidecar disagrees with caller bytes')
    return result, sha(raw)


def ledger(gen):
    services = {}
    data = (gen/'services.tsv').read_bytes()
    for line in data.decode('ascii').splitlines()[1:]:
        pc, name, label = line.split('\t')
        services[int(pc, 16)] = (name, label)
    require(data == service_text(services), 'noncanonical or duplicate service')
    return services


def service_text(services):
    return b'va\tservice\timport\n' + ''.join(f'{pc:#x}\t{name}\t{label}\n'
        for pc, (name, label) in sorted(services.items())).encode()


STOP = re.compile(rb'^(0x\w+)\t\d+\t\d+\t(\w*)\t(\S+)\tstop\t\w*\t([^\n]+)\n', re.M)
SERVICE = re.compile(rb'^(0x\w+)\t([56])\t([34])\t(0x\w+)\tCALL\tservice\t(\w*)\t\n', re.M)
CALL = re.compile(rb'^case (0x\w+):\n// guest \1 size=([56]) ops=([34]) kind=service\n'
                  rb'local_call\(m,\1,Service::(\w+)\);\n(?=case (0x\w+):\n|return \{(0x\w+),(0x\w+)\};\n)', re.M)


def edits(data, replacements):
    digest = hashlib.sha256()
    start = 0
    for i, j, new in sorted(replacements):
        require(start <= i < j <= len(data), 'overlapping edits')
        digest.update(memoryview(data)[start:i]); digest.update(new)
        start = j
    digest.update(memoryview(data)[start:])
    return digest.hexdigest()


def only(data, key):
    i = data.find(key)
    require(i >= 0 and data.find(key, i+1) < 0, f'missing/duplicate {key[:60]!r}')
    return i


def project(gen, files, rules, blocks, starts, inspect=True):
    projected = files.copy()
    services = ledger(gen)
    data = (gen/'sites.tsv').read_bytes()
    held = {int(m[1], 16): (int(m[2] or b'0', 16), m[3], m[4]) for m in STOP.finditer(data)}
    shapes = {int(m[1], 16): (int(m[4], 16), int(m[2])) for m in SERVICE.finditer(data)
              if int(m[2]) == int(m[3])+2 and bool(m[5]) == (m[2] == b'5')}
    require(len(held) == data.count(b'\tstop\t') and len(shapes) == data.count(b'\tservice\t') and
            shapes.keys() == services.keys(), 'incomplete service or stop ledger')
    changes = []
    by_band = defaultdict(list)
    for s in rules.values():
        target = hex(s.target) if s.target else ''
        prefix = f'{s.pc:#x}\t{s.width}\t{s.width-2}\t{s.owner:#x}\tCALL\t'
        old = f'{prefix}stop\t{target}\t{s.reason}\n'.encode()
        i = only(data, b'\n'+old)+1
        require(data.startswith(f'{s.resume:#x}\t'.encode(), i+len(old)) and
                block_at(blocks, starts, s.pc)[2] == block_at(blocks, starts, s.resume)[2] == s.owner and
                held.get(s.pc) == (s.owner, b'CALL', s.reason.encode()) and s.pc not in services, 'owner/resume')
        changes.append((i, i+len(old), f'{prefix}service\t{target}\t\n'.encode()))
        by_band[f'bands/{s.pc & ~65535:08x}.cpp'].append(s)
    projected['sites.tsv'] = edits(data, changes)
    after = services | {s.pc: (s.service, s.label) for s in rules.values()}
    projected['services.tsv'] = sha(service_text(after))
    funcs = (gen/'functions.tsv').read_bytes()
    changes = []; cleared = 0
    for owner, count in Counter(s.owner for s in rules.values()).items():
        i = only(funcs, f'\n{owner:08x}\t'.encode())+1
        end = funcs.index(b'\n', i); k = funcs.rindex(b'\t', i, end)+1
        n = int(funcs[k:end]); require(n >= count and funcs[i:end].split(b'\t')[2] == b'0', 'owner is thunk or count underflow')
        changes.append((k, end, str(n-count).encode())); cleared += n == count
    projected['functions.tsv'] = edits(funcs, changes)
    stats = decode((gen/'program.json').read_bytes())
    stats['local_effects'] += len(rules); stats['kinds']['service'] += len(rules)
    stats['kinds']['stop'] -= len(rules); stats['functions_with_stops'] -= cleared
    reasons = Counter(why.decode('ascii') for pc, (_, _, why) in held.items() if pc not in rules)
    stats['stops'] = dict(reasons.most_common())
    require(stats['local_effects'] == stats['kinds']['service'] == len(after) and
            stats['kinds']['stop'] == sum(reasons.values()), 'counter drift')
    projected['program.json'] = sha((json.dumps(stats, indent=2)+'\n').encode())
    seen = set()
    for key in files:
        if not key.startswith('bands/') or not (inspect or key in by_band):
            continue
        band = (gen/key).read_bytes(); changes = []
        for s in by_band.pop(key, []):
            header = f'case {s.pc:#x}:\n// guest {s.pc:#x} size={s.width} ops={s.width-2} kind='
            prefix = (header+f'stop\nreturn stop({s.pc:#x},"CALL","{s.reason}"); // ').encode()
            i = only(band, b'\n'+prefix)+1; j = band.index(b'\n', i+len(prefix))+1
            if s.target:
                ops = decode(band[i+len(prefix):j])
                require(ops == [['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
                                ['STORE',None,[['space','ram',0],['register',16,4],['const',s.resume,4]]],
                                ['CALL',None,[['ram',s.target,4]]]], 'wrong typed CALL')
            require(band.startswith((f'case {s.resume:#x}:\n'.encode(), f'return {{{s.owner:#x},{s.resume:#x}}};\n'.encode()), j), 'resume detached')
            new = (header+f'service\nlocal_call(m,{s.pc:#x},Service::{s.service});\n').encode()
            changes.append((i, j, new))
        if changes:
            projected[key] = edits(band, changes)
        if inspect:
            count = 0
            for m in CALL.finditer(band):
                pc = int(m[1], 16); width = int(m[2]); home, fn = block_at(blocks, starts, pc)[2:]
                i = band.rfind(b'\nTransfer ', 0, m.start())
                require(pc not in seen and shapes.get(pc) == (home, width) and int(m[3])+2 == width and
                        int(m[5] or m[7], 16) == pc+width and (not m[6] or int(m[6], 16) == home) and
                        band.startswith(b'\nTransfer '+fn+b'(', i) and services[pc][0] == m[4].decode(), 'inactive or ambiguous generated service')
                seen.add(pc); count += 1
            require(count == band.count(b'local_call(') == band.count(b' kind=service\n'), 'hidden service')
    require(not by_band and (not inspect or seen == services.keys()), 'missing band or service')
    return projected, services, after, held


def dispatch(data):
    raw = data.split(b'static constinit const Block blocks[] = {\n')[1].split(b'};\n')[0]
    blocks = []
    for line in raw.splitlines():
        m = re.fullmatch(rb'\{(0x\w+),(0x\w+),(0x\w+),&((?:fn|part|orphan)_\w{8})\},', line)
        require(m, 'block schema')
        blocks.append((int(m[1],16), int(m[2],16), int(m[3],16), m[4]))
    edges = bytearray()
    group = re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n(.*?)\}\};', data, re.S)
    for line in group[2].splitlines():
        m = re.fullmatch(rb'\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::(open|close),(\d+),(0x\w+),(0x\w+))?\},', line)
        require(m, 'edge schema')
        edges.extend(EDGE.pack(int(m[1],16), int(m[2],16), int(m[3],16), (None,b'open',b'close').index(m[4]),
                               int(m[5] or 0), int(m[6] or b'0',16), int(m[7] or b'0',16)))
    require(len(edges) == int(group[1])*EDGE.size and len(blocks) == 45790, 'dispatch extent')
    return blocks, [x[0] for x in blocks], edges


def block_at(blocks, starts, pc):
    i = bisect_right(starts, pc)-1
    require(i >= 0 and pc < blocks[i][1], f'missing block {pc:#x}')
    return blocks[i]


RUNTIME = ('main', 'program', 'image', 'loader', 'local_input', 'service')
FLAGS = '-O3 -DNDEBUG -std=gnu++20 -O0 -g0 -Wall -Wextra -Wpedantic -Werror -ffp-contract=off'


def graph(gen, lift, build):
    listing = (gen/'sources.cmake').read_bytes()
    members = re.findall(rb'^  "\$\{CMAKE_CURRENT_LIST_DIR\}/([a-z0-9_./]+\.cpp)"$', listing, re.M)
    require(len(set(members)) == len(members) == 93, 'source list')
    sources = {(gen/x.decode()).resolve().as_posix(): x.decode() for x in members}
    sources.update({(lift/f'whole/{x}.cpp').resolve().as_posix(): f'whole/{x}.cpp' for x in RUNTIME})
    raw = (build/'build.ninja').read_bytes()
    text = raw.decode().replace('\r\n','\n').replace('$:', ':').replace('$ ', ' ')
    objects = {}
    include = f'-I{lift.as_posix()}/whole -I{gen.as_posix()} -I{lift.as_posix()}'
    for obj, src, cfg in re.findall(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj): CXX_COMPILER__skyrace-offline\S+ (\S+) [^\n]*\n((?:  [^\n]*\n)*)', text, re.M):
        key = sources.get(src)
        require(key and key not in objects and '  DEFINES' not in cfg and
                re.findall('^  FLAGS = (.*)$',cfg,re.M) == [FLAGS] and
                re.findall('^  INCLUDES = (.*)$',cfg,re.M) == [include], 'inactive source, flag or include')
        objects[key] = obj.encode()
    link = re.findall(r'^build skyrace-offline\.exe: CXX_EXECUTABLE_LINKER__skyrace-offline\S+ ([^|\n]+)', text, re.M)
    require(len(link) == 1 and set(objects) == set(sources.values()) and
            Counter(link[0].encode().split()) == Counter(objects.values()), 'active link graph')
    return objects, sha(raw)


class Image:
    def __init__(self, raw):
        off = U.unpack_from(raw, 60)[0]
        sig, machine, count, opt = struct.unpack_from('<4sHH12xH', raw, off)
        require(raw[:2] == b'MZ' and (sig,machine,opt) == (b'PE\0\0',0x8664,240) and
                raw[off+24:off+26] == b'\x0b\x02', 'not x64 PE32+')
        self.base = struct.unpack_from('<Q', raw, off+48)[0]
        self.raw = raw; self.sections = {}
        end = 0; ranges = []
        for i in range(count):
            name, size, va, length, start, flags = struct.unpack_from('<8sIIII12xI',raw,off+24+opt+40*i)
            name = name.rstrip(b'\0')
            require(name not in self.sections and end <= va and start+length <= len(raw) and
                    (not flags & 0x20000000 or name == b'.text'), 'ambiguous section')
            self.sections[name] = (va,size,start,length,flags); end = va+max(size,length)
            if length:
                ranges.append((start,start+length))
        ranges.sort()
        require(all(a[1] <= b[0] for a,b in zip(ranges, ranges[1:])), 'overlapping physical sections')
        for name, flags in ((b'.text',0x60000020), (b'.rdata',0x40000040)):
            _, size, _, length, actual = self.sections[name]
            require(0 < size <= length and actual == flags, 'unbacked or writable section')

    def read(self, va, size, section=b'.text'):
        base, extent, start, _, _ = self.sections[section]
        require(0 <= va-base <= va+size-base <= extent, f'unbacked {section!r} {va:#x}')
        p = start+va-base
        return memoryview(self.raw)[p:p+size]

    def data(self, va, size):
        return self.read(va, size, b'.rdata')


FUNCTION = re.compile(rb'whole::((?:fn|part|orphan)_([a-f0-9]{8}))\(whole::Client&, unsigned int\)')
SPAN = re.compile(rb'std::__1::span<whole::(StorageRule|crt_reserve_detail::Rule|matrix_detail::Rule) const, 18446744073709551615ull>::span\[abi:\w+\]<([0-9]+)ull>\(whole::\1 const \(&\) \[\2ull\]\)')
PARAMS = b'(whole::Client&, whole::Frame&, whole::Service)'
COMMON = {
    'client': b'whole::client', 'blocks': b'whole::blocks', 'edges': b'whole::edges',
    'program': b'whole::program()', 'storage': b'whole::storage_rules()::rules',
    'getter': b'whole::storage_rules()', 'main': b'main',
    'step': b'pcode::integer::Step::Step(pcode::integer::Machine&, unsigned int, unsigned char)',
    'stop': b'whole::stop(unsigned int, char const*, char const*)',
    'local': b'whole::local_call(whole::Client&, unsigned int, whole::Service)',
    'body': b'whole::(anonymous namespace)::local_call_body(whole::Client&, pcode::integer::Step&, pcode::Site, whole::Service)',
    'sig': b'whole::(anonymous namespace)::signature(unsigned int, whole::Service)',
    'permit': b'whole::storage_permitted(whole::Client const&, unsigned int, whole::Service, unsigned int)',
    'release': b'whole::release_storage'+PARAMS,
    'reject': b'whole::Frame::reject(char const*) const',
    'crt': b'whole::crt_reserve_detail::rules', 'crt_wrapper': b'whole::crt_reserve'+PARAMS,
    'crt_inner': b'whole::crt_reserve_detail::reserve'+PARAMS[:-1]+b', std::__1::span<whole::crt_reserve_detail::Rule const, 18446744073709551615ull>)',
}
CREATE = {'mutex': b'whole::mutex_guest::rules', 'create': b'whole::mutex_create(whole::Client&, whole::Frame&)'}
MATRIX = {'matrix': b'whole::matrix_detail::rules', 'matrix_wrapper': b'whole::matrix_boundary'+PARAMS,
          'matrix_inner': b'whole::matrix_detail::apply'+PARAMS[:-1]+b', std::__1::span<whole::matrix_detail::Rule const, 18446744073709551615ull>)'}


def record(symbols, key, value):
    # LLD repeats identical definition references; a second address, extent,
    # contribution, object or spelling is not another reference to that definition.
    require(symbols.setdefault(key, value) == value, f'ambiguous map symbol: {key!r}')


def parse_map(raw, image, objects, mutex, count):
    labels = {v:k for k,v in (COMMON | CREATE | MATRIX).items()}
    want = set(COMMON) | {'storage_ctor', 'crt_ctor'}
    if mutex:
        want.update(CREATE)
    if count:
        want.update(MATRIX); want.add('matrix_ctor')
    symbols = {}; group = None; sections = set(); boundaries = defaultdict(set)
    ctor = {b'StorageRule': ('storage_ctor',1000), b'crt_reserve_detail::Rule': ('crt_ctor',20),
            b'matrix_detail::Rule': ('matrix_ctor',count)}
    for line in raw.splitlines():
        if not (b':(.' in line or b'whole::' in line or line.endswith((b' .text',b' .rdata',b' main',COMMON['step']))):
            continue
        addr, size, align, label = line.split(None, 3)
        va = int(addr,16); length = int(size,16)
        if b':(.' in label:
            obj, section = label.split(b':(',1)
            group = (obj,section[:-1],va,va+length)
            continue
        if label in (b'.text',b'.rdata'):
            require(label not in sections and image.sections[label][:2] == (va,length), 'map and PE sections disagree')
            sections.add(label); group = None
            continue
        if group and group[2] <= va < group[3] and not length:
            boundaries[group].add(va)
        key = labels.get(label); fn = FUNCTION.fullmatch(label); sp = SPAN.fullmatch(label)
        if sp:
            key, extent = ctor[sp[1]]
            require(int(sp[2]) == extent, 'wrong span constructor count')
        elif fn:
            key = fn[1]
        if not key:
            continue
        require(group and length == 0 and align == b'0' and group[2] <= va < group[3], 'misplaced symbol')
        obj, section, start, end = group
        src = 'whole/service.cpp'
        if fn:
            src = f'bands/{int(fn[2],16) & ~65535:08x}.cpp'
        elif key in ('client','blocks','edges','program','storage','getter','storage_ctor'):
            src = 'program.cpp'
        elif key in ('stop','step','main'):
            src = 'whole/'+('main' if key == 'main' else 'program')+'.cpp'
        seg = b'.rdata' if key in ('client','blocks','edges','storage','crt','mutex','matrix') else b'.text'
        require(obj == objects[src] and section.split(b'$',1)[0] == seg, f'wrong object or section: {key}')
        if key in ('crt','mutex','matrix'):
            require(start == va and end-va == {'crt':240,'mutex':204,'matrix':count*16}[key], 'permit extent')
        record(symbols, key, (va, group, label))
    require(len(sections) == 2 and {k for k in symbols if isinstance(k,str)} == want and
            len({item[0] for item in symbols.values()}) == len(symbols), 'missing or aliased symbols')
    limits = {}
    for group, addresses in boundaries.items():
        ordered = sorted(addresses)
        limits.update({(group, a):b for a,b in zip(ordered, ordered[1:]+[group[3]])})
    return {key: (va, limits[group,va]) for key, (va,group,_) in symbols.items()}


def relative(code, base, op, target):
    return [m.start() for m in re.finditer(re.escape(op), code)
            if m.end()+4 <= len(code) and base+m.end()+4+I.unpack_from(code,m.end())[0] == target]


def signature(code, words):
    prefix = bytes.fromhex('48 8b 44 24 20 c7 00') + U.pack(words) + bytes.fromhex('c6400400 c6400501 c6400600 c7400804000000')
    require(code.startswith(prefix), 'not stdcall with DWORD result')


# Clang Win64 -O0, incoming service spill, indexed relative case table and bounds.
SELECTOR = re.compile(rb'\x8b\x84\x24(.{4})\x83\xc0(.)\x89\xc1\x48\x89\x4c\x24(.)'
                      rb'\x83\xe8(.)\x0f\x87.{4}\x48\x8b\x4c\x24\3\x48\x8d\x05(.{4})'
                      rb'\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)
ABI = re.compile(rb'\x44\x89\x44\x24(.)\x8b\x44\x24\1\x48\x89\x44\x24(.)'
                 rb'\x48\x83\xe8(.)\x0f\x87.{4}\x48\x8b\x4c\x24\2\x48\x8d\x05(.{4})'
                 rb'\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0', re.S)


def switch(image, symbols, key, count):
    start, end = symbols[key]; body = key == 'body'
    code = bytes(image.read(start,end-start))
    hits = list((SELECTOR if body else ABI).finditer(code))
    require(len(hits) == 1, 'ambiguous dispatch')
    m = hits[0]; first = -int.from_bytes(m[2],'little',signed=True) if body else 0
    field = 5 if body else 4
    size = m[field-1][0]+1
    require(first >= 0 and first+size == count, 'switch enum extent')
    if body:
        require(code[:m.start()].count(b'\x44\x89\x8c\x24'+m[1]) == 1, 'selector not from incoming service')
    table = start+m.end(field)+I.unpack(m[field])[0]
    targets = {first+i:table+disp for i,(disp,) in enumerate(I.iter_unpack(image.data(table,4*size)))}
    require(all(start <= pos < end for pos in targets.values()), 'detached case')
    return targets


def span_ctor(image, va, n):
    prefix = bytes.fromhex('4883ec1048894c240848891424488b442408488b0c2448890848c74008')
    require(image.read(va,38) == prefix+U.pack(n)+bytes.fromhex('4883c410c3'), 'wrong span extent')


def wrapper(image, va, key, count):
    span_ctor(image, va[key+'_ctor'], count)
    start = va[key+'_wrapper']
    # This complete collar binds all three forwarded arguments and the local
    # span (RSP+40h), not just a reference to the rules somewhere in .text.
    prefix = bytes.fromhex('4883ec6848894c246048895424584489442454488b4424604889442428488b44245848894424308b4424548944243c488d4c2440488d15')
    args = bytes.fromhex('488b4c2428488b542430448b44243c4c8d4c2440e8')
    code = prefix + I.pack(va[key]-start-len(prefix)-4) + b'\xe8'
    code += I.pack(va[key+'_ctor']-start-len(code)-4)+args
    code += I.pack(va[key+'_inner']-start-len(code)-4)+bytes.fromhex('904883c468c3')
    require(image.read(start,len(code)) == code, 'detached span wrapper: '+key)


def tables(image, symbols, blocks, edges, expected):
    va = {key:entry[0] for key,entry in symbols.items()}
    require(image.read(va['program'],8) == b'\x48\x8d\x05'+I.pack(va['client']-va['program']-7)+b'\xc3', 'program pointer')
    require(struct.unpack('<I4xQQQQ',image.data(va['client'],40)) ==
            (0x694faa,image.base+va['blocks'],len(blocks),image.base+va['edges'],len(edges)//EDGE.size), 'client spans')
    require(image.data(va['edges'],len(edges)) == edges, 'call edges/frame guards')
    records = BLOCK.iter_unpack(image.data(va['blocks'],BLOCK.size*len(blocks)))
    for block, (lo,hi,owner,address) in zip(blocks,records,strict=True):
        require(block[:3] == (lo,hi,owner) and address == image.base+va[block[3]], 'linked block/function mismatch')
    require(sha(image.data(va['storage'],12000)) == STORAGE and va['client'] == va['storage']+12000, 'storage permits')
    span_ctor(image, va['storage_ctor'], 1000)
    getter = bytes.fromhex('4883ec384889c8488944242848894c2430488d15')
    getter += struct.pack('<iBi',va['storage']-va['getter']-24,0xe8,va['storage_ctor']-va['getter']-29)+bytes.fromhex('488b4424284883c438c3')
    require(image.read(va['getter'],len(getter)) == getter, 'detached storage getter')
    _, size, off, _, _ = image.sections[b'.rdata']
    marker = struct.pack('<III',0x439830,0x88f720,0xa55788)
    i = image.raw.find(marker,off,off+size)
    require(i >= off and i+1752 <= off+size and image.raw.find(marker,i+1,off+size) == -1 and
            sha(image.raw[i:i+1752]) == PAIRS, 'constructor table')
    for key, data in expected.items():
        require(image.data(va[key],len(data)) == data, 'wrong linked permit bytes: '+key)
        if key == 'mutex':
            code = image.read(va['create'],symbols['create'][1]-va['create'])
            for op in (b'\x48\x8d\x15', b'\x48\x8d\x0d'):
                require(len(relative(code,va['create'],op,va[key])) == 1, 'detached mutex permit')
        else:
            wrapper(image,va,key,len(data)//(16 if key == 'matrix' else 12))
    return va


def width_chain(code, start, short):
    # Each nonfinal equality stores true and branches directly to the common
    # load. Only the last fall-through may supply the default (via SETE).
    cmp_service = bytes.fromhex('83bc24a8000000')
    store = bytes.fromhex('8844242f')
    pos = start; destinations = []; ordinals = []
    for i in range(len(short)):
        last = i == len(short)-1
        prefix = (b'' if last else b'\xb0\x01') + cmp_service
        require(code.startswith(prefix,pos), 'wrong incoming service comparison')
        pos += len(prefix); ordinals.append(code[pos]); pos += 1
        suffix = (b'\x0f\x94\xc0' if last else b'')+store
        require(code.startswith(suffix,pos), 'wrong boolean width store')
        pos += len(suffix)
        if last:
            break
        if code.startswith(b'\x74',pos):
            pos += 2; displacement = struct.unpack_from('<b',code,pos-1)[0]
        else:
            require(code.startswith(b'\x0f\x84',pos), 'wrong equality polarity')
            pos += 6; displacement = I.unpack_from(code,pos-4)[0]
        destinations.append(pos+displacement)
    require(set(ordinals) == short and all(target == pos for target in destinations), 'wrong width set or branch target')
    select = bytes.fromhex('8a54242f b806000000 b905000000 f6c201 0f45c1 888424a7000000')
    require(code.startswith(select,pos), 'wrong direct call width selection')
    return pos+len(select)


def width_gateway(local, va, short):
    head = bytes.fromhex('4881ecb8000000 48898c24b0000000 899424ac000000 44898424a8000000')
    require(local.startswith(head), 'wrong direct gateway spill')
    pos = width_chain(local,len(head),short)
    for role, args in (('step','488b9424b0000000 448b8424ac000000 448a8c24a7000000 488d4c2438'),
                       ('body','488b8c24b0000000 8b8424ac000000 89442430 8a8424a7000000 88442434 66c7442436ffff 448b8c24a8000000 4c8b442430 488d542438')):
        prefix = bytes.fromhex(args)+b'\xe8'
        require(local.startswith(prefix,pos), 'wrong width forwarding: '+role)
        pos += len(prefix)+4
        require(va['local']+pos+I.unpack_from(local,pos-4)[0] == va[role], 'width consumer mismatch: '+role)
    require(local.startswith(bytes.fromhex('904881c4b8000000c3'),pos), 'direct gateway tail')


def selector_checks(image, syms, va, names, tables):
    idx = names.index
    body = switch(image,syms,'body',len(names)); sig = switch(image,syms,'sig',len(names))
    local = bytes(image.read(va['local'],syms['local'][1]-va['local']))
    require(len(relative(local,va['local'],b'\xe8',va['body'])) == 1, 'local_call detached')
    code = image.read(va['body'],syms['body'][1]-va['body'])
    require(len(relative(code,va['body'],b'\xe8',va['sig'])) == 1, 'signature detached')
    five = {'memory_copy','memory_set','allocate_new','allocate_array','release_new','release_array',
            'control_precision','floor_value'}
    if 'matrix' in tables:
        five.update(TARGETS)
    width_gateway(local, va, {idx(name) for name in five})
    def case(*group):
        pos = body[idx(group[0])]
        require({names[n] for n,addr in body.items() if addr == pos} == set(group), 'split or merged case')
        end = min((x for x in body.values() if x > pos), default=syms['body'][1])
        return pos, bytes(image.read(pos,end-pos))
    def call(pos, data, target):
        offsets = relative(data,pos,b'\xe8',va[target])
        require(len(offsets) == 1, 'detached service case: '+target)
        return offsets[0]
    start, release = case('release_new','release_array')
    p, q, r = (call(start,release,k) for k in ('permit','reject','release'))
    require(p < q < r and release[p-3:p] == b'\x45\x31\xc9' and release[p+5:p+8] == b'\xa8\x01\x75' and
            p+9+release[p+8] == q+5 and release[q-7:q-4] == b'\x48\x8d\x15' and
            image.data(start+q+I.unpack_from(release,q-4)[0],28) == b'unconfirmed storage release\0', 'release guard')
    start, crt = case('c_allocate','aligned_allocate')
    args = crt[:call(start,crt,'crt_wrapper')]
    require(re.fullmatch(rb'\x48\x8b\x8c\x24.{4}\x44\x8b\x84\x24.{4}\x48\x8d\x94\x24.{4}',args,re.S)
            and release[r-len(args):r] == args, 'wrong client/frame/service arguments')
    if 'mutex' in tables:
        start, create = case('mutex_create')
        require(create[:call(start,create,'create')] == args[:8]+args[16:], 'mutex arguments')
        signature(bytes(image.read(sig[idx('mutex_create')],30)),3)
    if 'matrix' in tables:
        start, matrix = case(*TARGETS)
        require(matrix[:call(start,matrix,'matrix_wrapper')] == args, 'matrix forwarding')
        for name in TARGETS:
            signature(bytes(image.read(sig[idx(name)],30)),2 if name == 'matrix_transpose' else 4)
    return {name:hex(body[idx(name)]) for name in names if name in TARGETS or name in ('mutex_create','c_allocate','release_new')}


def payload(code, i):
    if i >= 11 and code[i-11] == 0xba and code[i-6:i-4] == b'\x41\xb8':
        return U.unpack_from(code,i-10)[0], U.unpack_from(code,i-4)[0]
    if i >= 8 and code[i-8] == 0xba and code[i-3:i] == b'\x45\x31\xc0':
        return U.unpack_from(code,i-7)[0], 0
    raise Refused('unknown PC/ordinal encoding')


def calls(image, syms, va, blocks, starts, services, held, names, selected):
    functions = {addr:(key,end) for key,(addr,end) in syms.items() if isinstance(key,bytes)}
    hosts = sorted(functions)
    base,size = image.sections[b'.text'][:2]; text = image.read(base,size)
    ordinals = {name:i for i,name in enumerate(names)}
    bound = {}; stopped = {}; consumers = defaultdict(list)
    track = {va[k]: k for k in ('getter','crt_wrapper','matrix_wrapper','create') if k in va}
    for m in re.finditer(b'\xe8',text):
        i = m.start()
        if i+5 > len(text):
            continue
        addr = base+i; dest = addr+5+I.unpack_from(text,i+1)[0]
        if dest in track:
            consumers[track[dest]].append(addr)
        if dest == va['local']:
            pc, ordinal = payload(text,i)
            require(pc not in bound and pc in services and ordinal == ordinals[services[pc][0]], f'wrong linked service {pc:#x}/{ordinal}')
            bound[pc] = (ordinal,addr)
        elif dest == va['stop'] and i >= 19 and text[i-19] == 0xb9 and text[i-14:i-11] == b'\x48\x8d\x15' and text[i-7:i-4] == b'\x4c\x8d\x05':
            pc = U.unpack_from(text,i-18)[0]
            require(pc in held and pc not in stopped, f'unexpected linked stop {pc:#x}')
            owner, mnemonic, reason = held[pc]
            for offset, end, literal in ((i-11,addr-7,mnemonic),(i-4,addr,reason)):
                require(image.data(end+I.unpack_from(text,offset)[0],len(literal)+1) == literal+b'\0', f'stop literal {pc:#x}')
            stopped[pc] = addr
        else:
            continue
        index = bisect_right(hosts,addr)-1
        lo, hi, home, symbol = block_at(blocks,starts,pc)
        require(index >= 0 and functions[hosts[index]][0] == symbol and addr+5 <= functions[hosts[index]][1] and
                (pc not in held or held[pc][0] == home), f'linked wrong owner {pc:#x}')
    require(bound.keys() == services.keys() and stopped.keys() == held.keys(), 'missing linked service/stop')
    for key in track.values():
        caller = 'main' if key == 'getter' else 'body'
        require(len(consumers[key]) == 1 and va[caller] <= consumers[key][0] < syms[caller][1], 'nonunique active consumer: '+key)
    getter = consumers['getter'][0]
    match = re.fullmatch(rb'\x48\x8d\x8d(.{4})\xba\x00\x00\x10\x00\x41\xb8\x00\x00\x20\x00'
                         rb'\xe8.{4}\xeb\x00\x48\x8d\x4d(.)\xe8.{4}\x0f\x10\x45\2\x0f\x11\x85(.{4})',image.read(getter-29,45),re.S)
    require(match, 'storage table copy')
    field = I.unpack(match[3])[0]-I.unpack(match[1])[0]
    permit = image.read(va['permit'],syms['permit'][1]-va['permit'])
    require(re.findall(rb'\x48\x8b\x4c\x24.\x48\x81\xc1(.{4})\xe8',permit,re.S) == [I.pack(field)]*3, 'storage member detached')
    pairs = b''.join(struct.pack('<II',pc,bound[pc][0]) for pc in sorted(bound))
    return dict(services=len(bound), stops=len(stopped), pc_ordinal_sha256=sha(pairs),
                storage_member=hex(field), selected={hex(pc):hex(bound[pc][1] if pc in bound else stopped[pc]) for pc in selected})


def link(gen, lift, build, program, services, held, names, expected, selected, seal=None):
    objects, ninja = graph(gen,lift,build)
    pe = (build/'skyrace-offline.exe').read_bytes(); raw = (build/'skyrace-offline.map').read_bytes()
    pe_hash, map_hash = sha(pe), sha(raw)
    if seal:
        require(pe_hash == seal['link']['sha256'] and map_hash == seal['integrity']['build/skyrace-offline.map'], 'baseline PE/map pins')
    image = Image(pe)
    symbols = parse_map(raw,image,objects,'mutex' in expected,len(expected.get('matrix',b''))//16)
    blocks, starts, edges = program
    va = tables(image,symbols,blocks,edges,expected)
    cases = selector_checks(image,symbols,va,names,expected)
    result = calls(image,symbols,va,blocks,starts,services,held,names,selected)
    result.update(pe_sha256=pe_hash,map_sha256=map_hash,ninja_sha256=ninja,blocks=len(blocks),edges=len(edges)//EDGE.size,
                  cases=cases,storage_sha256=STORAGE,constructor_pairs_sha256=PAIRS,
                  permits={k:{'rva':hex(va[k]),'bytes':len(v),'sha256':sha(v)} for k,v in expected.items()})
    return result


def enum(header):
    found = re.findall(rb'enum class Service\s*\{([\w,\s]+)\};',header)
    require(len(found) == 1, 'nonliteral Service declaration')
    names = [x.strip().decode('ascii') for x in found[0].split(b',')]
    require(len(names) == len(set(names)) and all(re.fullmatch('[a-z][a-z0-9_]*',x) for x in names), 'ambiguous ordinal')
    return names


def snapshot(base, seal, file):
    key = 'tools/lift/whole/'+file
    return pinned(base/'source'/key, seal['source_snapshot'][key])


def matrix_header(data, names, expected):
    rows = re.findall(rb'inline\s+constexpr\s+Rule\s+rules\[\]\s*=\s*\{([^;]+)\};', data)
    require(len(rows) == 1, 'ambiguous matrix projection')
    text = re.sub(rb'\s+',b'',rows[0]).decode('ascii')
    want = ''.join(f'{{{pc:#x}u,Service::{names[n]},{out:#x}u,{inp:#x}u}},' for pc,n,out,inp in expected)
    require(text == want, 'wrong rule order, ordinal or delta')


def old_permits(root, has_mutex):
    raw = pinned(root/W30/'approved.tsv','5a3e48b7bc5e1a9508e312ceaef81362bbdba924db0b35febf93da2a8f165c84')
    rows = [line.split(b'\t') for line in raw.splitlines()[1:]]
    expected = {'crt': b''.join(struct.pack('<III',int(row[0],16),int(row[6],16),int(row[7] or b'0',16)) for row in rows)}
    changes = {}
    if has_mutex:
        raw = pinned(root/W31/'approved.tsv',MUTEX)
        rows = [line.split(b'\t') for line in raw.splitlines()[1:]]
        expected['mutex'] = b''.join(struct.pack('<III',*(int(row[n],16) for n in (0,5,6))) for row in rows)
        for row in rows:
            pc, owner, resume, slot = (int(x,16) for x in row[:4])
            changes[pc] = Site(pc,owner,resume,0,slot,'mutex_create')
        require(len(changes) == 17, 'wrong mutex count')
    return expected, changes


def provenance(base, post, lift, digest):
    old = base['inputs']['compiler']
    current = post['inputs']['compiler']
    generate = 'tools/lift/whole/generate.py'; matcher = 'tools/lift/whole/matrix_calls.py'
    require(post['space'] == base['space'] and post['inputs'] == base['inputs'] | {'compiler': current}, 'wrong input provenance')
    additions = {generate:sha((lift/'whole/generate.py').read_bytes()), matcher:sha((lift/'whole/matrix_calls.py').read_bytes()),
                 W32+'/approved.tsv':digest}
    require(current == old | additions, 'compiler, prior evidence or approval drift')


def compare_files(actual, projected):
    bad = [key for key in actual.keys() | projected.keys() if actual.get(key) != projected.get(key)]
    require(not bad, 'not exact projection: '+str(sorted(bad)[:6]))


def run(a):
    root = a.root.resolve(); lift = (a.lift or root/'tools/lift').resolve()
    base = a.baseline.resolve()
    key = next((k for k in SEALED if base == (root/k/'generated').resolve()),None)
    require(key, 'baseline is not a frozen predecessor')
    index_sha, sites_sha, cat_sha = SEALED[key]
    require((a.baseline_sha,a.baseline_catalog_sha) == (sites_sha,cat_sha), 'cannot repin predecessor')
    seal = decode(pinned(base.parent/'INDEX.json',index_sha))
    require(seal['integrity']['generated/sites.tsv'] == sites_sha and seal['integrity']['generated/generated.json'] == cat_sha, 'index pins')
    cat, _ = catalog(base,cat_sha)
    require(cat['files']['sites.tsv'] == sites_sha, 'sites pin')
    names = enum(snapshot(base.parent,seal,'service.hpp'))
    old_index = decode(pinned(root/W30/'INDEX.json',SEALED[W30][0])) if key == W31 else seal
    old_names = enum(snapshot(root/W30,old_index,'service.hpp'))
    require(names == old_names+(['mutex_create'] if key == W31 else []), 'prior ordinals changed')
    previous, mutex = old_permits(root,key == W31)
    program = dispatch((base/'program.cpp').read_bytes())
    if key == W31:
        old = root/W30/'generated'
        old_cat = decode(pinned(old/'generated.json',SEALED[W30][2]))
        for member in ('sites.tsv','services.tsv','program.json','functions.tsv','bands/00880000.cpp','bands/00890000.cpp'):
            pinned(old/member,old_cat['files'][member])
        exact, _, _, _ = project(old,old_cat['files'],mutex,*program[:2],inspect=False)
        compare_files(cat['files'],exact)
    raw = pinned(a.approved,a.approved_sha) if a.approved else HEADER
    rules = approved(raw)
    final_names = names+list(TARGETS) if rules else names
    rows, delta_hash = matrix_rows(root,cat['inputs']['client'],rules,final_names,
                                   a.approved.with_name('deltas.tsv') if a.approved and a.approved.name in ('approved.tsv','proposed.tsv') else None)
    packed = b''.join(struct.pack('<IIII',*row) for row in rows)
    projected, before, after, held = project(base,cat['files'],rules,*program[:2])
    changes = {k:v for k,v in projected.items() if cat['files'][k] != v}
    require(rules or not changes, 'identity changed a member')
    pre = link(base,lift,base.parent/'build',program,before,held,names,previous,rules,seal)
    result = dict(ok=True,mode='preflight',baseline=pre,baseline_index=index_sha,baseline_catalog=cat_sha,
                  baseline_sites=sites_sha,approved_sha256=sha(raw),projection_sha256=changes,
                  deltas_sha256=delta_hash,projected_permits_sha256=sha(packed),projected_services=len(after),
                  projected_stops=len(held)-len(rules),rules=[dict(pc=hex(pc),ordinal=n,service=final_names[n],
                  target=hex(rules[pc].target),owner=hex(rules[pc].owner),resume=hex(rules[pc].resume),
                  out_delta=hex(out),in_delta=hex(inp)) for pc,n,out,inp in rows])
    if a.post:
        gen = a.post.resolve(); build = (a.build or gen.parent/'build').resolve()
        post, digest = catalog(gen)
        compare_files(post['files'],projected)
        expected = previous.copy()
        if rules:
            provenance(cat,post,lift,sha(raw))
            require(enum((lift/'whole/service.hpp').read_bytes()) == final_names,'not exact matrix enum tail')
            matrix_header((lift/'whole/matrix_sites.hpp').read_bytes(),final_names,rows)
            expected['matrix'] = packed
        else:
            require(digest == cat_sha, 'identity catalog drift')
        remaining = {pc:v for pc,v in held.items() if pc not in rules}
        linked = link(gen,lift,build,program,after,remaining,final_names,expected,rules,seal if not rules else None)
        require(linked['storage_member'] == pre['storage_member'], 'storage guard member moved')
        result.update(mode='postflight',post_catalog=digest,linked=linked)
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,default=Path('.'))
    p.add_argument('--baseline',type=Path,required=True)
    p.add_argument('--baseline-sha',required=True)
    p.add_argument('--baseline-catalog-sha',required=True)
    p.add_argument('--approved',type=Path)
    p.add_argument('--approved-sha')
    p.add_argument('--post',type=Path)
    p.add_argument('--lift',type=Path)
    p.add_argument('--build',type=Path)
    a = p.parse_args()
    if bool(a.approved) != bool(a.approved_sha):
        p.error('--approved and --approved-sha must be supplied together')
    try:
        print(json.dumps(run(a),indent=2,sort_keys=True))
    except (ValueError,KeyError,IndexError,OSError,struct.error,TypeError) as exc:
        sys.exit(f'matrix binding refused: {exc}')


if __name__ == '__main__':
    main()
