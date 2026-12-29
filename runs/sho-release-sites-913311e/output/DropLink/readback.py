"""W27 static publication readback. Data comparisons only; no PE loading or guest evaluation."""
import argparse
import bisect
from collections import Counter
from dataclasses import dataclass
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

W25 = Path('runs/sho-allocation-sites-913311e')
W18 = Path('runs/sho-lifetime-913311e')
APPROVED = Path('runs/sho-allocation-sites-913311e/approved.tsv')
INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
ALLOC = 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2'
# 6a3f3f is the held tail XOR, 6a3f34 its actual array CALL.
NAMED = {0x62216d,0x65a235,0x62310a,0x5a744b,0x6a3f34,0x6a3f3f,0x621368}
BLOCKED = {0x5a744b:(0x5a6dd0,'release_new'), 0x621368:(0,'release_new'),
           0x62216d:(0x622070,'release_new'),0x62310a:(0x623010,'release_new'),
           0x65a235:(0x65a190,'release_new'),0x6a3f34:(0x6a3f00,'release_array')}
APPROVAL_KEY = 'runs/sho-release-sites-913311e/approved.tsv'
IMPORT = {'release_array':'MSVCR80.dll!??_V@YAXPAX@Z', 'release_new':'MSVCR80.dll!??3@YAXPAX@Z'}
# Verified W25 generated/operations one-byte PUSH templates by register opcode.
PUSH = ('577c44190275928e','8c8b9ac7ec8fb54c','90fe3d9afa1051a6','24b1b73aeb72c5ef',
        None,'56e440483f5dfd79','a7e08b55719694fe','345beaee86fc67fc')
PRIOR = '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'
PROGRAM_SUFFIX = '93ed20a700146a224f1e818d0181dd62137ee0be8e3b20cdc0c62efe0b03368b'
SOURCE_LIST = '7e909204b7d178551c08eddac816711cb1092423320815e88969a6ed7bff992a'
ENUM = '5a97e4d05b73fc5b6b5971a756e64ebe888a7d8175c507ed6a10cd22e7b2b6f8'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
PROVIDERS = {'allocate_new': (0x694fd8, 0x8a4690), 'allocate_array': (0x694b89, 0x8a4690),
             'release_new': (0x694fc6, 0x8a46a0), 'release_array': (0x69501a, 0x8a4658)}
ORDINAL = {'allocate_new': 22, 'allocate_array': 23, 'release_new': 27, 'release_array': 28}
DYNAMIC = {0x401212: 'allocate_array', 0x7b2495: 'allocate_new'}
PREVIOUS = {0x41f14f: (0x31138, 'allocate_new'), 0x62317e: (0x200, 'allocate_new'),
            0x811b82: (0x30, 'allocate_new')}
# Three standing vetoes plus the finalized 37-row W25 AllocationRefs hold set.
# This is a negative floor; the independent final reviewed digest remains mandatory.
HELD = {0x895424, 0x5df29f, 0x897a23,
        0x403e86, 0x406cd4, 0x42652c, 0x42703c, 0x427061, 0x42f910, 0x43ee18, 0x43eead, 0x4706b2,
        0x47d389, 0x4902cb, 0x490364, 0x497001, 0x497230, 0x4986c6, 0x4f298c, 0x52a677, 0x544c67,
        0x5495ca, 0x56b523, 0x56b555, 0x56bf3c, 0x56bf76, 0x586a95, 0x5b62e3, 0x5c0b89, 0x5c6636,
        0x623ea7, 0x62405c, 0x658095, 0x658115, 0x65a99f, 0x6bb08c, 0x7b81c3, 0x7c45d8, 0x8119c2, 0x81afbf}
PREFIX = (b'#include "service.hpp"\nnamespace whole {\nstd::span<const StorageRule> storage_rules() noexcept {\n'
          b'    static constexpr StorageRule rules[] = {\n')
END = b'    };\n    return rules;\n}\n'
RULE = struct.Struct('<III')
BLOCK = struct.Struct('<III4xQ')
RUNTIME = ['whole/' + f + '.cpp' for f in ('main', 'program', 'image', 'loader', 'local_input', 'service')]


class Refused(ValueError):
    pass


def require(ok, what):
    if not ok:
        raise Refused(what)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, pin):
    data = path.read_bytes()
    require(digest(data) == pin, f'sha256 differs: {path}')
    return data


def number(s):
    n = int(s, 16)
    require(0 < n <= 0xffffffff and s == hex(n), f'noncanonical field {s!r}')
    return n


@dataclass(frozen=True)
class Row:
    pc: int
    owner: int
    resume: int
    target: int
    slot: int
    service: str
    push: int
    size: int
    cleanup: int


def ledger(raw, prior=False):
    require(raw.startswith(HEADER) and raw.endswith(b'\n') and b'\r' not in raw, 'approval schema or LF')
    rows = {}
    last = 0
    for line in raw[len(HEADER):].decode('ascii').split('\n')[:-1]:
        pc, owner, resume, target, slot, name, push, size, cleanup = line.split('\t')
        r = Row(*map(number, (pc, owner, resume, target, slot)), name, number(push),
                number(size) if size else 0, number(cleanup))
        require(r.pc > last and r.pc not in HELD and r.pc not in DYNAMIC and r.pc not in PREVIOUS, f'held or unordered {pc}')
        require(PROVIDERS.get(name) == (r.target, r.slot) and (prior or name == 'allocate_new'), f'provider {pc}')
        require(r.push < r.pc and r.resume == r.pc + 5 <= r.cleanup and
                (r.size == 0) == name.startswith('release_') and r.size <= 16 << 20, f'argument {pc}')
        rows[r.pc] = r
        last = r.pc
    return rows


def reviewed(rows):
    # This is only a ceiling on candidate membership, never an authorization.
    guard = pinned(W18/'output/NewGuard/per_site.tsv', '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2')
    witness = pinned(W18/'output/NewWitness/witness.tsv', 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b')
    available = set()
    for line in guard.decode('ascii').splitlines()[1:]:
        a = line.split('\t')
        if a[6] == 'proved' and a[5] == 'allocate_new':
            available.add(tuple(a[:4] + a[9:12]))
    agreed = set()
    for line in witness.decode('ascii').splitlines()[1:]:
        a = line.split('\t')
        key = tuple(a[:4] + a[5:8])
        if a[4] == 'outside-proposal-scope' and key in available:
            agreed.add(key)
    require(len(agreed) == 986, 'W18 joint census')
    agreed.update({('0x62350f','0x6234c0','0x623514','0x694fd8','0x623507','0x200','0x623516'),
                   ('0x68b5d2','0x68b550','0x68b5d7','0x694fd8','0x68b5cd','0x28','0x68b5d7')})
    for r in rows.values():
        require(tuple(map(hex, (r.pc, r.owner, r.resume, r.target, r.push, r.size, r.cleanup))) in agreed,
                f'not in reviewed scope {r.pc:#x}')
    require(0x68b5d2 not in rows or 0x68b59c in rows, 'second constructor site without first')


def program(raw, expected, suffix=PROGRAM_SUFFIX):
    start, sep, body = raw.partition(END)
    require(sep and start.startswith(PREFIX) and digest(body) == suffix, 'active program or dispatch suffix drift')
    got = []
    for line in start[len(PREFIX):].split(b'\n')[:-1]:
        m = re.fullmatch(rb'        \{(0x[0-9a-f]+)u,(0x[0-9a-f]+)u,Service::([a-z_]+)\},', line)
        require(m, f'nonliteral rule {line[:85]!r}')
        pc, size, service = int(m[1], 16), int(m[2], 16), m[3].decode('ascii')
        require(hex(pc).encode() == m[1] and hex(size).encode() == m[2], 'noncanonical rule')
        got.append((pc, size, service))
    require(start.endswith(b'\n') and got == expected, 'unsorted, missing, extra or changed active rule')
    return [(int(lo, 16), int(hi, 16), int(owner, 16), name) for lo, hi, owner, name in
            re.findall(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},', body)]


def bindings(raw):
    lines = raw.decode('ascii').split('\n')
    require(lines[0] == 'va\tservice\timport' and not lines[-1], 'services schema')
    result = {}
    last = 0
    for line in lines[1:-1]:
        addr, name, imp = line.split('\t')
        pc = number(addr)
        require(pc > last, f'service order {addr}')
        result[pc] = name, imp
        last = pc
    return result


def storage_sites(raw, rows, new, after):
    # Match the storage identities; DropDelta separately checks every byte of the sites delta.
    require(raw.startswith(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n') and
            raw.count(b'\tservice\t') == 1902 + (len(new) if after else 0), 'site census')
    owners = {}
    for m in re.finditer(rb'0x([0-9a-f]{6})\t5\t3\t0x([0-9a-f]{6})\tCALL\t(service|stop)\t0x(694fd8|694b89|694fc6|69501a)\t([^\n]*)\n', raw):
        pc = int(m[1], 16)
        if pc not in rows and pc not in HELD:
            require(m[3] != b'service', f'unreviewed storage site {pc:#x}')
            continue
        require(pc not in owners and raw[m.start()-1] == 10, f'duplicate storage site {pc:#x}')
        owner = int(m[2], 16)
        stopped = pc in HELD or (pc in new and not after)
        require((m[3], m[5]) == ((b'stop', b'call-thunk') if stopped else (b'service', b'')), f'kind {pc:#x}')
        wanted = rows[pc].target if pc in rows else 0x694fd8
        require(int(m[4], 16) == wanted and (pc not in rows or owner == rows[pc].owner), f'owner/target {pc:#x}')
        owners[pc] = owner
    require(owners.keys() == rows.keys() | HELD, 'missing storage or held site')
    return owners


def active_inputs(gen, build, source_list):
    files = [p.decode('ascii') for p in re.findall(rb'\$\{CMAKE_CURRENT_LIST_DIR\}/([\w/.]+\.cpp)"', source_list)]
    require(len(files) == len(set(files)) == 93, 'source list')
    lift = Path('tools/lift').resolve().as_posix()
    root = gen.resolve().as_posix()
    expected = {f'{root}/{p}': p for p in files} | {f'{lift}/{p}': p for p in RUNTIME}
    ninja = (build/'build.ninja').read_bytes()
    text = ninja.decode('utf-8').replace('\r\n', '\n').replace('$:', ':').replace('$ ', ' ')
    objects = {}
    compile_rule = (r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj): CXX_COMPILER__skyrace-offline\S+ '
                    r'(\S+) [^\n]*\n((?:  [^\n]*\n)*)')
    for obj, filename, settings in re.findall(compile_rule, text, re.M):
        key = expected.get(filename)
        require(key and key not in objects, f'inactive or duplicate source {filename}')
        flags = re.findall(r'^  FLAGS = (.*)$', settings, re.M)
        includes = re.findall(r'^  INCLUDES = (.*)$', settings, re.M)
        require(len(flags) == 1 and '  DEFINES' not in settings and
                flags[0].split() == '-O3 -DNDEBUG -std=gnu++20 -O0 -g0 -Wall -Wextra -Wpedantic -Werror -ffp-contract=off'.split() and
                includes == [f'-I{lift}/whole -I{root} -I{lift}'], f'foreign compile settings {key}')
        objects[key] = obj.encode('ascii')
    links = re.findall(r'^build skyrace-offline\.exe: CXX_EXECUTABLE_LINKER__skyrace-offline\S+ ([^|\n]+)', text, re.M)
    require(len(links) == 1 and objects.keys() == set(expected.values()) and
            Counter(links[0].encode('ascii').split()) == Counter(objects.values()), 'inactive or extra object')
    return files, objects, digest(ninja)


FUNCTION = re.compile(rb'Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n')
SERVICE = re.compile(rb'case (0x[0-9a-f]+):\n// guest \1 size=([56]) ops=([34]) kind=service\n'
                     rb'local_call\(m,\1,Service::([a-z_]+)\);\ncase (0x[0-9a-f]+):\n')


def literal_window(window, r):
    if r.size == 4:
        push = f'op_PUSH_31da19997186bf0e(m,{r.push:#x},0x4u);'
        length = 2
    else:
        length = 2 if r.size <= 127 else 5
        shape = '28a7df0b9706372b' if length == 2 else 'd0c2eb326264bb66'
        push = f'op_PUSH_{shape}(m,{r.push:#x},{r.size:#x}u,0x4u);'
    first = f'case {r.push:#x}:\n// guest {r.push:#x} size={length} ops=3 kind=native\n{push}\n'
    last = (f'case {r.cleanup:#x}:\n// guest {r.cleanup:#x} size=3 ops=9 kind=native\n'
            f'op_ADD_550b8d89abd783d6(m,{r.cleanup:#x},0x4u,0x0u,0xffu,0x1u);\n')
    require(window.startswith(first.encode()) and window.endswith(last.encode()), f'literal or cleanup {r.pc:#x}')


def active_calls(raw, path, blocks, starts, services, owners, new, where):
    prologue = re.match(rb'(?:#include "[a-z0-9_/]+\.hpp"\n)+namespace whole \{\n', raw)
    require(prologue and b'#include "service.hpp"\n' in prologue[0] and raw.find(b'#', prologue.end()) == -1 and
            b'/*' not in raw and b'*/' not in raw and b'\\\n' not in raw and b'\r' not in raw and
            (b'R"' not in raw or not re.search(rb'(?<![\w"])(?:u8|[uUL])?R"', raw)), f'preprocessing or hidden code {path}')
    count = 0
    for call in re.finditer(b'local_call', raw):
        i = raw.rfind(b'\ncase ', 0, call.start()) + 1
        statement = SERVICE.match(raw, i)
        require(statement and statement.start() < call.start() < statement.end(), f'nonactive service {path}')
        pc = int(statement[1], 16)
        size = int(statement[2])
        name = statement[4].decode('ascii')
        require(pc not in where and pc in services and services[pc][0] == name and int(statement[5], 16) == pc + size,
                f'service identity or continuation {pc:#x}')
        lo, hi, owner, function = blocks[bisect.bisect_right(starts, pc)-1]
        start = raw.rfind(b'\nTransfer ', 0, i) + 1
        declaration = FUNCTION.match(raw, start)
        require(declaration and declaration[1] == function and lo <= pc < hi and b'\n}' not in raw[start:i],
                f'wrong active function {pc:#x}')
        if pc in owners:
            require(owners[pc] == owner and (size, statement[3]) == (5, b'3'), f'storage frame {pc:#x}')
        if pc in new:
            r = new[pc]
            a = raw.rfind(f'\ncase {r.push:#x}:\n'.encode(), start, i) + 1
            b = raw.find(f'\ncase {r.cleanup:#x}:\n'.encode(), call.start())
            end = raw.find(b'\ncase ', b + 1)
            require(start < a < i < b < end and lo <= r.push and r.cleanup + 3 <= hi, f'nonlocal window {pc:#x}')
            literal_window(raw[a:end+1], r)
        where[pc] = function, path
        count += 1
    require(raw.count(b' kind=service\n') == count, f'missing call body {path}')


class Image:
    """Raw-file reads only. Require the sealed Win64 section profile, never follow imports."""
    def __init__(self, data):
        self.data = data
        nt, = struct.unpack_from('<I', data, 60)
        sig, machine, n, opt = struct.unpack_from('<4sHH12xH', data, nt)
        require(data[:2] == b'MZ' and sig == b'PE\0\0' and machine == 0x8664 and opt == 240 and
                data[nt+24:nt+26] == b'\x0b\x02', 'linked PE profile')
        self.base, = struct.unpack_from('<Q', data, nt+48)
        self.sections = {}
        last_va = last_off = 0
        for i in range(n):
            name, vsize, va, size, off, flags = struct.unpack_from('<8sIIII12xI', data, nt+24+opt+i*40)
            name = name.rstrip(b'\0')
            require(name not in self.sections and last_va <= va and last_off <= off and off + size <= len(data),
                    'ambiguous linked section')
            require(not flags & 0x20000000 or name == b'.text', 'foreign executable section')
            self.sections[name] = va, vsize, size, off, flags
            last_va, last_off = va + vsize, off + size
        for name, flags in ((b'.text', 0x60000020), (b'.rdata', 0x40000040)):
            _, vs, size, _, actual = self.sections[name]
            require(0 < vs <= size and actual == flags, 'section flags or raw extent')

    def read(self, name, address, count):
        va, size, _, off, _ = self.sections[name]
        index = address - va
        require(index >= 0 and index + count <= size, f'{name!r} out of bounds at {address:#x}')
        return memoryview(self.data)[off+index:off+index+count]


GETTER = b'\x48\x83\xec\x38\x48\x89\xc8\x48\x89\x44\x24\x28\x48\x89\x4c\x24\x30\x48\x8d\x15'
GETTER_END = bytes.fromhex('48 8b 44 24 28 48 83 c4 38 c3')
CTOR = bytes.fromhex('48 83 ec 10 48 89 4c 24 08 48 89 14 24 48 8b 44 24 08 48 8b 0c 24 48 89 08 48 c7 40 08')
CTOR_END = bytes.fromhex('48 83 c4 10 c3')


def span(getter, ctor, getter_va, ctor_va, array_va, count):
    expected = GETTER + struct.pack('<iBi', array_va-getter_va-24, 0xe8, ctor_va-getter_va-29) + GETTER_END
    require(getter == expected, 'getter is detached from mapped rule array or span constructor')
    require(ctor == CTOR + struct.pack('<I', count) + CTOR_END, 'span constructor count')


def linked_rules(actual, expected):
    require(len(actual) == len(expected)*RULE.size, 'linked rule count')
    for i, ((pc, size, service), got) in enumerate(zip(expected, RULE.iter_unpack(actual), strict=True)):
        require(got == (pc, size, ORDINAL[service]), f'wrong linked rule at {i}: {pc:#x}, got {got}')
    return digest(actual)


SYMS = {b'whole::storage_rules()': 'getter', b'whole::storage_rules()::rules': 'rules',
        b'whole::client': 'client', b'whole::blocks': 'blocks', b'whole::edges': 'edges',
        b'whole::program()': 'program', b'main': 'main',
        b'whole::initialize_thread(whole::Client&, unsigned int, unsigned int, unsigned int)': 'thread',
        b'whole::storage_permitted(whole::Client const&, unsigned int, whole::Service, unsigned int)': 'permit',
        b'whole::local_call(whole::Client&, unsigned int, whole::Service)': 'local_call',
        b'whole::stop(unsigned int, char const*, char const*)':'stop',
        b'whole::branch(unsigned int, unsigned int, unsigned int, bool)':'branch'}
AUTH = {
    b'whole::(anonymous namespace)::local_call_body(whole::Client&, pcode::integer::Step&, pcode::Site, whole::Service)':'body',
    b'pcode::integer::Step::Step(pcode::integer::Machine&, unsigned int, unsigned char)':'step',
    b'whole::Frame::reject(char const*) const':'reject', b'whole::Frame::arg(unsigned int) const':'arg',
    b'whole::release_storage(whole::Client&, whole::Frame&, whole::Service)':'release',
    b'pcode::GuestHeap::release_new_storage(pcode::GuestMemory&, pcode::Site, unsigned int)':'scalar',
    b'pcode::GuestHeap::release_new_array_storage(pcode::GuestMemory&, pcode::Site, unsigned int)':'array',
    b'pcode::GuestHeap::release_as(pcode::GuestMemory&, pcode::Site, unsigned int, pcode::GuestMemory::HeapFamily)':'release_as',
    b'pcode::GuestHeap::lookup(pcode::GuestMemory&, pcode::Site, unsigned int, pcode::GuestMemory::HeapFamily, unsigned long long&)':'lookup',
    b'pcode::GuestHeap::retire(pcode::GuestMemory&, unsigned long long)':'retire'}
# Sealed W25 host machine-code slices. Only enumerated signed rel32 operands vary.
# Every such operand must resolve to the exact active map symbol or literal checked below.
GATES = (
    ('local_call',0,271,'366990744d340008321fb901adc55f959f127718ea0196101acb332eecafbd3c',{198:'step',258:'body'}),
    ('body',0x382,47,'a55fc7e458a5b4271bf58909494df036cf37612e831c248be74b65854b405abf',{34:'service_switch'}),
    ('body',0x8a5,89,'91b74b7f4432ece896eb1075560363d90048521594148cc6b6aee47210c9315b',
     {27:'permit',46:'denial_literal',51:'reject',80:'release'}),
    ('release',0x2ce,133,'ffb0459c51ecd0bbf1bf1567e0649db0d1ae4ae2f89bc46ebc207dd0eb127908',
     {12:'arg',66:'scalar',112:'array'}),
    ('scalar',0,61,'086c6cc7a8742856e0e30fb7b6948d568a889d6b3b2a76204aa0ee873e015d63',{51:'release_as'}),
    ('array',0,61,'2b809733daba67f7890a15c477f2ab1b20aaafeafb3be74d22d951a26bc89ba2',{51:'release_as'}),
    ('release_as',0,139,'3ed7be8013a77c69d3d27b080aae9f544daed86908851af05868d01b21708f2f',{82:'lookup',118:'retire'}))
SERVICE_SWITCH = '9497bee5ba5f53b63b69bdbd6b357a9098b72b3df0fda057b9ab10fef4f33e5e'
ADD_SHAPE = '550b8d89abd783d6'
OPS = {('whole::op_PUSH_'+shape+'(whole::Client&, unsigned int, unsigned long long)').encode():shape
       for shape in PUSH if shape}
OPS[('whole::op_ADD_'+ADD_SHAPE+'(whole::Client&, unsigned int'+', unsigned long long'*4+')').encode()] = ADD_SHAPE
# Exact observed guarded [EBX+4] -> EAX collar. Other source forms get no such claim.
COLLAR = bytes.fromhex('8b 43 04 85 c0 74 09 50')
GUARD_OP = ('5877597efa12832e','c2261b5cf518534a','e0d8aa90cf1c04fd')
for mnemonic,shape,n in zip(('MOV','TEST','JZ'),GUARD_OP,(1,3,0),strict=True):
    OPS[('whole::op_'+mnemonic+'_'+shape+'(whole::Client&, unsigned int'+', unsigned long long'*n+')').encode()]=shape
FUNC = re.compile(rb'whole::((?:fn|part|orphan)_[0-9a-f]{8})\(whole::Client&, unsigned int\)')
SPAN = re.compile(rb'std::__1::span<whole::StorageRule const, 18446744073709551615ull>::span\[abi:\w+\]<(\d+)ull>\(whole::StorageRule const \(&\) \[\1ull\]\)')


def symbols(linkmap, objects, count, image):
    syms, funcs, owners = {}, {}, {}
    active = None
    mapped = set()
    for line in io.BytesIO(linkmap):
        if not (b'CMakeFiles/' in line or b'whole::' in line or b'pcode::' in line or b':(' in line or line.endswith((b' main\n', b' .text\n', b' .rdata\n'))):
            continue
        addr, size, _, label = line.rstrip().split(None, 3)
        if b':(.' in label:  # object:(.section), not C++ ::(anonymous namespace)
            obj, section = label.split(b':(', 1)
            active = obj, section[:-1], int(addr, 16), int(size, 16)
            continue
        if label in (b'.text', b'.rdata'):
            require(label not in mapped and image.sections[label][:2] == (int(addr, 16), int(size, 16)), 'map section')
            mapped.add(label)
            continue
        key, fn = SYMS.get(label) or OPS.get(label) or AUTH.get(label), FUNC.fullmatch(label)
        if not key and not fn:
            match = SPAN.fullmatch(label)
            if not match:
                continue
            require(int(match[1]) == count, 'map span extent')
            key = 'ctor'
        obj, section, begin, length = active
        va = int(addr, 16)
        require(int(size, 16) == 0 and begin <= va < begin + length, 'symbol outside its map contribution')
        if fn:
            name = fn[1]
            require(section == b'.text' and funcs.setdefault(va, name) == name and
                    owners.setdefault(name, (obj, va, begin+length)) == (obj, va, begin+length), 'ambiguous function')
            continue
        file = {'main':'whole/main.cpp', 'thread':'whole/program.cpp','stop':'whole/program.cpp','branch':'whole/program.cpp',
                'local_call':'whole/service.cpp', 'permit':'whole/service.cpp'}.get(key, 'program.cpp')
        if label in OPS: file=f'operations/{key[0]}.cpp'
        if label in AUTH: file='whole/program.cpp' if key=='step' else 'whole/service.cpp'
        sec = b'.rdata' if key in ('rules', 'client', 'blocks', 'edges') else b'.text'
        comdat=key in ('ctor','permit') or (label in AUTH and key!='body')
        require(obj == objects[file] and (section.startswith(b'.text$') if comdat else section == sec) and
                syms.setdefault(key, (va, begin+length)) == (va, begin+length), f'map {key} wrong object or duplicate')
    require(len(mapped) == 2 and syms.keys() == set(SYMS.values()) | set(OPS.values()) | set(AUTH.values()) | {'ctor'} and
            len({v for v, _ in syms.values()}) == len(syms), 'missing or aliased map symbol')
    return syms, funcs, owners


def payload(text, at):
    if at >= 11 and text[at-11] == 0xba and text[at-6:at-4] == b'\x41\xb8':
        return struct.unpack_from('<I2xI', text, at-10)
    if at >= 8 and text[at-8] == 0xba and text[at-3:at] == b'\x45\x31\xc0':
        return struct.unpack_from('<I', text, at-7)[0], 0
    raise Refused('nonliteral linked service arguments')


# Literal Win64 -O0 publication pattern. The stack-layout displacements can move;
# the destination relative to the Client must equal all three span member uses.
ASSIGN = re.compile(rb'\x48\x8d\x8d(.{4})\xba\x00\x00\x10\x00\x41\xb8\x00\x00\x20\x00'
                    rb'\xe8(.{4})\xeb\x00\x48\x8d\x4d(.)\xe8(.{4})\x0f\x10\x45\3\x0f\x11\x85(.{4})', re.S)
MEMBER = re.compile(rb'\x48\x8b\x4c\x24\x70\x48\x81\xc1(.{4})\xe8', re.S)


def assignment(raw, va, thread, get, permit):
    m = ASSIGN.fullmatch(raw)
    require(m, 'missing main span copy')
    machine, init_disp, get_disp, dest = (int.from_bytes(m[i], 'little', signed=True) for i in (1, 2, 4, 5))
    require(va - 6 + init_disp == thread and va + 5 + get_disp == get, 'disconnected main span copy')
    field = dest - machine
    require(field > 0 and field % 8 == 0 and MEMBER.findall(permit) == [struct.pack('<i', field)] * 3,
            'main copy and storage_permitted span fields disagree')
    return field


CLIENT_LOAD = re.compile(rb'(?:\x48\x8b\x4c\x24.|\x48\x8b\x8c\x24.{4}|\x48\x8b\x4d.|\x48\x8b\x8d.{4})',re.S)
CLEANUP_ARGS = bytes.fromhex('31 c0 41 89 c1 48 c7 44 24 20 ff 00 00 00 48 c7 44 24 28 01 00 00 00')


def linked_frame(text, base, i, r, targets, bounds, stop_args=None):
    # Literal clang Win64 profile: three consecutive E8s, same Client spill in RCX,
    # full PC/operation constants. Never decode or interpret any guest operation.
    def args(pc,index): return b'\xba'+struct.pack('<I',pc)+b'\x41\xb8'+struct.pack('<I',index)
    client=CLIENT_LOAD.match(text,i+5)
    require(client,f'missing linked cleanup receiver {r.pc:#x}')
    load=client[0]
    lhs=load+args(r.push,4); mid=load+args(r.pc,ORDINAL[r.service]) if stop_args is None else stop_args
    rhs=load+args(r.cleanup,4)+CLEANUP_ARGS
    a=i-len(mid)-5; lo=a-len(lhs); z=i+5+len(rhs)
    require(bounds[0]<=base+lo and base+z+5<=bounds[1] and text[lo:a]==lhs and text[a+5:i]==mid and
            text[i+5:z]==rhs,f'disconnected linked release frame {r.pc:#x}')
    for pos,target in zip((a,i,z),targets,strict=True):
        require(text[pos]==0xe8 and base+pos+5+struct.unpack_from('<i',text,pos+1)[0]==target,
                f'wrong linked PUSH/local_call/ADD target {r.pc:#x}')
    middle='release_call_rva' if stop_args is None else 'stop_call_rva'
    return {'push_call_rva':hex(base+a),middle:hex(base+i),'cleanup_call_rva':hex(base+z)}


SAVE_TRANSFER = re.compile(rb'(?:\x48\x89\x44\x24.|\x48\x89\x84\x24.{4}|\x48\x89\x45.|\x48\x89\x85.{4})',re.S)


def guarded_collar(text,base,push,receiver,r,addr,bounds):
    # Physical compiled statements only. The JZ condition is never evaluated.
    def pcarg(x): return b'\xba'+struct.pack('<I',x)
    four=b'\x41\xb8\x04\0\0\0'
    start=max(bounds[0]-base,push-256)
    before=bytes(text[start:push]); first=receiver+pcarg(r.pc-8)+four
    off=before.rfind(first); require(off>=0,f'linked pointer producer {r.pc:#x}')
    cur=start+off; calls=[]
    def exact(v):
        nonlocal cur
        require(text[cur:cur+len(v)]==v,f'changed linked guard at guest {r.pc:#x}')
        cur+=len(v)
    def call(args,to):
        exact(args); calls.append(base+cur)
        exact(b'\xe8'+struct.pack('<i',to-base-cur-5))
    call(first,addr[GUARD_OP[0]])
    test_args=bytes.fromhex('31 c0 41 89 c0 41 b9 ff 00 00 00 48 c7 44 24 20 01 00 00 00')
    call(receiver+pcarg(r.pc-5)+test_args,addr[GUARD_OP[1]])
    call(receiver+pcarg(r.pc-3),addr[GUARD_OP[2]])
    call(bytes.fromhex('41 88 c1 41 80 e1 01 b9')+struct.pack('<I',r.owner)+pcarg(r.cleanup+3)+
         b'\x41\xb8'+struct.pack('<I',r.push),addr['branch'])
    spill=SAVE_TRANSFER.match(text,cur)
    require(spill,f'missing branch Transfer spill {r.pc:#x}'); cur=spill.end()
    if text[cur]==0xe9: delta,=struct.unpack_from('<i',text,cur+1); cur+=5
    elif text[cur]==0xeb: delta,=struct.unpack_from('<b',text,cur+1); cur+=2
    else: raise Refused(f'missing branch return {r.pc:#x}')
    ep=cur+delta; reload=b'\x48\x8b'+spill[0][2:]
    require(bounds[0]<=base+ep and text[ep:ep+len(reload)]==reload,f'detached branch Transfer return {r.pc:#x}')
    end=re.match(rb'(?:\x48\x83\xc4.|\x48\x81\xc4.{4})\xc3',bytes(text[ep+len(reload):ep+len(reload)+8]),re.S)
    require(end and base+ep+len(reload)+end.end()<=bounds[1],f'nonreturning guard epilogue {r.pc:#x}')
    exact(receiver+pcarg(r.push)+four)
    require(cur==push,'guard disconnected from PUSH')
    return dict(zip(('load_call_rva','test_call_rva','jz_call_rva','branch_call_rva'),map(hex,calls),strict=True)) | {
        'taken':hex(r.cleanup+3),'fallthrough':hex(r.push),'transfer_return_rva':hex(base+ep)}


def gate_bytes(raw,va,fields,pin,expected):
    code=bytearray(raw); dest={}
    for offset,name in fields.items():
        disp,=struct.unpack_from('<i',code,offset)
        dest[name]=va+offset+4+disp
        if name in expected: require(expected[name]==dest[name],f'detached trusted gate -> {name}')
        struct.pack_into('<i',code,offset,0)
    require(digest(code)==pin,'trusted service gate bytes differ')
    return dest


def release_authority(image,syms):
    addrs={k:v[0] for k,v in syms.items()}; data={}
    for name,offset,size,fingerprint,fields in GATES:
        start,end=syms[name]; va=start+offset
        require(va+size<=end,'authority fragment outside mapped section')
        for key,target in gate_bytes(image.read(b'.text',va,size),va,fields,fingerprint,addrs).items():
            if key in ('service_switch','denial_literal'): data[key]=target
    reason=b'unconfirmed storage release\0'
    require(image.read(b'.rdata',data['denial_literal'],len(reason))==reason,'detached release denial')
    t=data['service_switch']; body=addrs['body']
    offsets=[t+disp-body for disp, in struct.iter_unpack('<i',image.read(b'.rdata',t,30*4))]
    # The immutable selector subtracts 6; entries 27 and 28 use one zero-size permit gate.
    require(offsets[27-6]==offsets[28-6]==0x8a5 and digest(struct.pack('<30i',*offsets))==SERVICE_SWITCH,
            'changed service switch or release case')
    return {k:hex(v) for k,v in addrs.items() if k in AUTH.values()} | {k:hex(v) for k,v in data.items()}


def linked(image, linkmap, objects, rules, blocks, where, services, ordinals, frames, stops, collars):
    syms, funcs, owners = symbols(linkmap, objects, len(rules), image)
    addr = {k: v for k, (v, _) in syms.items()}
    get, ctor, array = addr['getter'], addr['ctor'], addr['rules']
    span(image.read(b'.text', get, 39), image.read(b'.text', ctor, 38), get, ctor, array, len(rules))
    require(addr['client'] == (array + RULE.size*len(rules) + 7) & ~7 and array % 4 == 0, 'linked array extent')
    data = image.read(b'.rdata', array, RULE.size*len(rules))
    rules_sha = linked_rules(data, rules)
    _, size, _, offset, _ = image.sections[b'.rdata']
    require(image.data.count(data, offset, offset+size) == 1, 'ambiguous linked copy of rule table')
    require(image.read(b'.text', addr['program'], 8) == b'\x48\x8d\x05' +
            struct.pack('<i', addr['client']-addr['program']-7) + b'\xc3', 'detached program()')
    client = struct.unpack('<I4xQQQQ', image.read(b'.rdata', addr['client'], 40))
    require(client == (0x694faa, image.base+addr['blocks'], len(blocks), image.base+addr['edges'], 61385), 'client spans')
    table = image.read(b'.rdata', addr['blocks'], BLOCK.size*len(blocks))
    for (lo, hi, owner, fn), record in zip(blocks, BLOCK.iter_unpack(table), strict=True):
        require(record[:3] == (lo, hi, owner) and funcs.get(record[3]-image.base) == fn, f'dispatch block {lo:#x}')
    base, n, _, _, _ = image.sections[b'.text']
    text = image.read(b'.text', base, n)
    starts = sorted(funcs)
    consumers, found, frame_report, blocked_report, guard_report = [], {}, {}, {}, {}
    def attach_guard(r,frame,i,fn_va,end):
        if r.pc in collars:
            guard_report[hex(r.pc)]=guarded_collar(text,base,int(frame['push_call_rva'],16)-base,CLIENT_LOAD.match(text,i+5)[0],
                                                  r,addr,(fn_va,end))
    by_pc=[lo for lo,_,_,_ in blocks]
    for m in re.compile(b'\xe8').finditer(text, 0, n-4):
        i = m.start()
        va = base + i
        to = va + 5 + struct.unpack_from('<i', text, i+1)[0]
        if to == get:
            require(addr['main'] <= va-29 and va+16 <= syms['main'][1], 'getter outside main')
            permit = image.read(b'.text', addr['permit'], syms['permit'][1]-addr['permit'])
            field = assignment(text[i-29:i+16], va, addr['thread'], get, permit)
            consumers.append(va)
        if to==addr['stop'] and i>=19 and text[i-19]==0xb9:
            pc,=struct.unpack_from('<I',text,i-18)
            require(pc not in services,f'stale literal stop for active service {pc:#x}')
            if pc in stops:
                r,shape=stops[pc]
                require(pc not in services and hex(pc) not in blocked_report and text[i-14:i-11]==b'\x48\x8d\x15' and
                        text[i-7:i-4]==b'\x4c\x8d\x05',f'invalid or duplicate stop literal {pc:#x}')
                for pos,nxt,word in ((i-11,va-7,b'CALL\0'),(i-4,va,b'call-thunk\0')):
                    disp,=struct.unpack_from('<i',text,pos)
                    require(image.read(b'.rdata',nxt+disp,len(word))==word,f'wrong stop labels {pc:#x}')
                lo,hi,owner,fn=blocks[bisect.bisect_right(by_pc,pc)-1]
                obj,fn_va,end=owners[fn]; idx=bisect.bisect_right(starts,va)
                require(lo<=pc<hi and owner==r.owner and obj==objects[f'bands/{pc & ~0xffff:08x}.cpp'] and
                        starts[idx-1]==fn_va and fn_va<=va-19<va<end,f'stop in wrong block {pc:#x}')
                blocked_report[hex(pc)]=({'stop_call_rva':hex(va)} if shape is None else
                    linked_frame(text,base,i,r,(addr[shape],addr['stop'],addr[ADD_SHAPE]),
                                 (fn_va,min(end,starts[idx]) if idx<len(starts) else end),bytes(text[i-19:i])))
                attach_guard(r,blocked_report[hex(pc)],i,fn_va,min(end,starts[idx]) if idx<len(starts) else end)
        if to != addr['local_call']:
            continue
        pc, ordinal = payload(text, i)
        require(pc in where and pc not in found and ordinal == ordinals[services[pc][0]], f'linked service {pc:#x}/{ordinal}')
        fn, source = where[pc]
        obj, fn_va, end = owners[fn]
        require(obj == objects[source] and fn_va <= va < end and starts[bisect.bisect_right(starts, va)-1] == fn_va,
                f'linked call in wrong function {pc:#x}')
        if pc in frames:
            r,shape=frames[pc]
            idx=bisect.bisect_right(starts,va)
            frame_report[hex(pc)]=linked_frame(text,base,i,r,(addr[shape],addr['local_call'],addr[ADD_SHAPE]),
                                              (fn_va,min(end,starts[idx]) if idx<len(starts) else end))
            attach_guard(r,frame_report[hex(pc)],i,fn_va,min(end,starts[idx]) if idx<len(starts) else end)
        found[pc] = va
    require(len(consumers) == 1 and found.keys() == services.keys(), 'missing service or nonunique storage consumer')
    require(len(frame_report)==len(frames) and len(blocked_report)==len(stops),'missing linked release or stop frame')
    require(len(guard_report)==len(collars),'missing guarded collar evidence')
    return {'rvas': {k:hex(v) for k,v in addr.items() if k not in OPS.values() and k not in AUTH.values() and k not in ('stop','branch')} | {'consumer':hex(consumers[0])},
            'guarded_collars':guard_report,
            'release_authority':release_authority(image,syms),
            'linked_stop_rva':hex(addr['stop']),'blocked_frames':blocked_report,
            'operation_rvas':{k:hex(addr[k]) for k in OPS.values()},'release_frames':frame_report,'rule_sha256':rules_sha,
            'service_count':len(found), 'dispatch_count':len(blocks), 'storage_member_offset':hex(field),
            'dynamic_no_rule': {hex(pc):hex(found[pc]) for pc in DYNAMIC},
            'rules': [dict(pc=hex(pc), size=hex(size), ordinal=ORDINAL[name], service=name,
                           rule_rva=hex(array+i*RULE.size), call_rva=hex(found[pc]), block=where[pc][0].decode('ascii'))
                      for i, (pc, size, name) in enumerate(rules)]}


def parse_json(raw):
    def distinct(pairs):
        result = dict(pairs)
        require(len(result) == len(pairs), 'duplicate JSON field')
        return result
    return json.loads(raw, object_pairs_hook=distinct)


def control():
    """Invented tuples and compiler forms only; no actual operation is evaluated."""
    good = HEADER + b'0x210\t0x200\t0x215\t0x694fd8\t0x8a4690\tallocate_new\t0x20e\t0x40\t0x215\n'
    rows = [(0x210, 64, 'allocate_new'), (0x901, 0, 'release_array')]
    stmt1 = b'        {0x210u,0x40u,Service::allocate_new},\n'
    stmt2 = b'        {0x901u,0x0u,Service::release_array},\n'
    source = PREFIX + stmt1 + stmt2 + END
    table = RULE.pack(0x210, 64, 22) + RULE.pack(0x901, 0, 28)
    getter = GETTER + struct.pack('<iBi', 0x2000-24, 0xe8, 0x100-29) + GETTER_END
    ctor = CTOR + struct.pack('<I', 2) + CTOR_END
    span_args = 0x500, 0x600, 0x2500, 2
    call = b'\xba\x10\x02\0\0\x41\xb8\x16\0\0\0'
    require(not ledger(HEADER), 'header-only subset')
    valid = ledger(good)[0x210]
    window = (b'case 0x20e:\n// guest 0x20e size=2 ops=3 kind=native\nop_PUSH_28a7df0b9706372b(m,0x20e,0x40u,0x4u);\n'
              b'case 0x215:\n// guest 0x215 size=3 ops=9 kind=native\nop_ADD_550b8d89abd783d6(m,0x215,0x4u,0x0u,0xffu,0x1u);\n')
    literal_window(window, valid)
    program(source, rows, digest(b''))
    linked_rules(table, rows)
    span(getter, ctor, *span_args)
    require(payload(call, len(call)) == (0x210, 22), 'synthetic linked arguments')
    copy = bytes.fromhex('48 8d 8d 20 01 00 00 ba 00 00 10 00 41 b8 00 00 20 00 e8 06 01 00 00 eb 00 48 8d 4d 38 '
                         'e8 fb 01 00 00 0f 10 45 38 0f 11 85 30 02 00 00')
    member = bytes.fromhex('48 8b 4c 24 70 48 81 c1 10 01 00 00 e8')
    require(assignment(copy, 0x300, 0x400, 0x500, member*3) == 0x110, 'synthetic member')
    rejected = []
    def reject(name, fn, *args):
        try:
            fn(*args)
        except ValueError:
            rejected.append(name)
        else:
            raise Refused('control unexpectedly passed: ' + name)
    for key, old, new in [('noncanonical', b'0x210', b'0x0210'), ('wrong slot', b'0x8a4690', b'0x8a46a0'),
                          ('wrong resume', b'0x215', b'0x216'), ('zero request', b'0x40', b'0x0'),
                          ('array grant', b'allocate_new', b'allocate_array'), ('line ending', b'\n', b'\r\n')]:
        reject(key, ledger, good.replace(old, new))
    reject('duplicate approval', ledger, good + good[len(HEADER):])
    for name, bad in [('inactive array', b'#if 0\n'+source), ('extra row', source.replace(stmt1, stmt1*2)),
                      ('wrong order', PREFIX+stmt2+stmt1+END), ('stale prior', source.replace(b'array', b'new')),
                      ('detached return', source.replace(b'return rules', b'return {}'))]:
        reject(name, program, bad, rows, digest(b''))
    reject('push differs', literal_window, window.replace(b'0x40u', b'0x41u'), valid)
    reject('cleanup differs', literal_window, window.replace(b'0x215,0x4u', b'0x215,0x8u'), valid)
    reject('detached span pointer', span, getter, ctor, 0x500, 0x600, 0x2600, 2)
    reject('detached span constructor', span, getter, ctor, 0x500, 0x601, 0x2500, 2)
    reject('short span', span, getter, ctor, 0x500, 0x600, 0x2500, 1)
    reject('bad argument form', payload, b'\x00'+call[1:], len(call))
    reject('wrong destination member', assignment, copy[:-4]+struct.pack('<I',0x238), 0x300, 0x400, 0x500, member*3)
    reject('missing member use', assignment, copy, 0x300, 0x400, 0x500, member*2)
    reject('wrong caller', assignment, copy, 0x300, 0x410, 0x500, member*3)
    reject('stale span temporary', assignment, copy.replace(b'\x45\x38',b'\x45\x40'), 0x300, 0x400, 0x500, member*3)
    for name, bad in [('missing linked', table[:12]), ('extra linked', table+table[:12]),
                      ('reordered linked', table[12:]+table[:12]), ('linked PC', RULE.pack(0x211,64,22)+table[12:]),
                      ('linked size', RULE.pack(0x210,32,22)+table[12:]), ('linked ordinal', RULE.pack(0x210,64,23)+table[12:]),
                      ('linked release size', table[:12]+RULE.pack(0x901,1,28))]:
        reject(name, linked_rules, bad, rows)
    return rejected


def release_ledger(raw):
    rows = ledger(raw, prior=True)
    for pc, r in rows.items():
        require(r.service in IMPORT and not r.size and r.push + 1 == pc and r.cleanup == r.resume and pc not in NAMED,
                f'not an adjacent, unheld zero-size release tuple {pc:#x}')
    return rows


def guest_text(data):
    nt, = struct.unpack_from('<I',data,60)
    signature, machine, n, opt = struct.unpack_from('<4sHH12xH',data,nt)
    require(data[:2] == b'MZ' and signature == b'PE\0\0' and machine == 0x14c and data[nt+24:nt+26] == b'\x0b\x01','guest PE32')
    base, = struct.unpack_from('<I',data,nt+52)
    for at in range(nt+24+opt, nt+24+opt+40*n,40):
        if data[at:at+8] == b'.text\0\0\0':
            nbytes,rva,raw_size,offset = struct.unpack_from('<IIII',data,at+8)
            return base+rva,memoryview(data)[offset:offset+min(nbytes,raw_size)]
    raise Refused('absent guest text')


def owner_coverage(raw, rows):
    # Count overlapping exported covers at every physical PUSH/CALL/ADD byte, not only the CALL PC.
    points={p:r.owner for r in rows.values() for p in range(r.push,r.cleanup+3)}
    require(len(points)==9*len(rows),'overlapping release frames')
    ordered=sorted(points); hits=Counter()
    lines=raw.decode('ascii').splitlines()
    require(lines[0]=='entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges','owner export schema')
    for line in lines[1:]:
        entry,name,thunk,_,_,ranges=line.split('\t')
        for interval in ranges.split(';'):
            lo,hi=(int(x,16) for x in interval.split('-'))
            i=bisect.bisect_left(ordered,lo)
            while i<len(ordered) and ordered[i]<=hi:
                p=ordered[i]
                require(thunk=='0' and name.startswith('FUN_') and points[p]==int(entry,16),f'nonordinary or ambiguous body {p:#x}')
                hits[p]+=1; i+=1
    require(len(hits)==len(points) and all(n==1 for n in hits.values()),'incomplete or overlapping owner ranges')


def release_push(pc, target, window):
    require(len(window)==9 and 0x50<=window[0]<=0x57 and PUSH[window[0]-0x50] and window[1:]==
            b'\xe8'+struct.pack('<i',target-pc-5)+b'\x83\xc4\x04', f'raw PUSH/CALL/ADD {pc:#x}')
    return PUSH[window[0]-0x50]


def release_edit(raw, r, shape, blocks, starts):
    pc, push, resume = map(hex,(r.pc,r.push,r.resume))
    # Old call tail is sealed by the W25 band digest; keep every surrounding byte.
    old = (f'case {push}:\n// guest {push} size=1 ops=3 kind=native\nop_PUSH_{shape}(m,{push},0x4u);\n'
           f'case {pc}:\n// guest {pc} size=5 ops=3 kind=stop\nreturn stop({pc},"CALL","call-thunk"); // ').encode()
    i = raw.find(old)
    require(i>0 and raw[i-1]==10 and raw.find(old,i+1)==-1, f'missing or duplicate old release {pc}')
    j = raw.index(b'\n',i+len(old))
    add = (f'\ncase {resume}:\n// guest {resume} size=3 ops=9 kind=native\n'
           f'op_ADD_550b8d89abd783d6(m,{resume},0x4u,0x0u,0xffu,0x1u);\n').encode()
    require(raw.startswith(add,j),f'cleanup {pc}')
    lo,hi,owner,name=blocks[bisect.bisect_right(starts,r.pc)-1]
    fn=FUNCTION.match(raw,raw.rfind(b'\nTransfer ',0,i)+1)
    require(fn and fn[1]==name and lo<=r.push and r.resume+3<=hi and owner==r.owner,f'wrong frame {pc}')
    return i+old.index(b'kind=stop'),j,f'kind=service\nlocal_call(m,{pc},Service::{r.service});'.encode()


def edited_parts(baseline, edits):
    start=0; view=memoryview(baseline)
    for lo,hi,new in sorted(edits):
        require(start<=lo<hi<=len(view),'overlapping band edits')
        yield view[start:lo]
        yield new
        start=hi
    yield view[start:]


def check_edits(baseline, actual, edits):
    view=memoryview(actual); p=0
    for part in edited_parts(baseline,edits):
        require(view[p:p+len(part)]==part,'unapproved band delta')
        p+=len(part)
    require(p==len(view),'extra band tail')


def stream_hash(parts):
    h=hashlib.sha256()
    for part in parts: h.update(part)
    return h.hexdigest()


def release_controls():
    out=[]
    toy=HEADER+b'0x210\t0x200\t0x215\t0x694fc6\t0x8a46a0\trelease_new\t0x20f\t\t0x215\n'
    rows=release_ledger(toy); r=rows[0x210]
    toy_array=toy.replace(b'0x694fc6',b'0x69501a').replace(b'0x8a46a0',b'0x8a4658').replace(b'release_new',b'release_array')
    ar=release_ledger(toy_array)[0x210]
    header=b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n'
    cover=header+b'00000200\tFUN_00000200\t0\tDEFAULT\t32\t00000200-0000021f\n'
    owner_coverage(cover,rows)
    tail=(b'\ncase 0x215:\n// guest 0x215 size=3 ops=9 kind=native\n'
          b'op_ADD_550b8d89abd783d6(m,0x215,0x4u,0x0u,0xffu,0x1u);\n')
    src=(b'\nTransfer fn_00000200([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'
         b'case 0x20f:\n// guest 0x20f size=1 ops=3 kind=native\nop_PUSH_8c8b9ac7ec8fb54c(m,0x20f,0x4u);\n'
         b'case 0x210:\n// guest 0x210 size=5 ops=3 kind=stop\nreturn stop(0x210,"CALL","call-thunk"); // []')+tail
    block=[(0x200,0x220,0x200,b'fn_00000200')]; starts=[0x200]
    for candidate in (r,ar):
        edit=release_edit(src,candidate,PUSH[1],block,starts)
        to=(b'kind=service\nlocal_call(m,0x210,Service::'+candidate.service.encode()+b');')
        post=src.replace(b'kind=stop\nreturn stop(0x210,"CALL","call-thunk"); // []',to)
        check_edits(src,post,[edit])
    good=b'\x51\xe8'+struct.pack('<i',0x694fc6-0x215)+b'\x83\xc4\x04'
    require(release_push(0x210,0x694fc6,good)==PUSH[1],'positive PUSH register')
    # Invented adjacent host byte literals only, not a callable or loaded image.
    load=bytes.fromhex('48 8b 4c 24 58'); dest=(0x710,0x820,0x930); host=b''
    for guest_pc,arg,target in zip((ar.push,ar.pc,ar.cleanup),(4,28,4),dest,strict=True):
        host+=load+b'\xba'+struct.pack('<I',guest_pc)+b'\x41\xb8'+struct.pack('<I',arg)
        if guest_pc==ar.cleanup: host+=CLEANUP_ARGS
        if guest_pc==ar.pc: middle=len(host)
        host+=b'\xe8'+struct.pack('<i',target-len(host)-5)
    bound=(0,len(host)); linked_frame(host,0,middle,ar,dest,bound)
    # Inert synthetic host collar at invented addresses; explicit branch targets and epilogue.
    addr=dict(zip((*GUARD_OP,'branch'),(0x500,0x520,0x540,0x560),strict=True))
    g=bytearray(); u32=lambda v:struct.pack('<I',v)
    for raw,dst in ((load+b'\xba'+u32(r.pc-8)+b'\x41\xb8'+u32(4),addr[GUARD_OP[0]]),
                    (load+b'\xba'+u32(r.pc-5)+bytes.fromhex('31 c0 41 89 c0 41 b9 ff 00 00 00 48 c7 44 24 20 01 00 00 00'),addr[GUARD_OP[1]]),
                    (load+b'\xba'+u32(r.pc-3),addr[GUARD_OP[2]]),
                    (bytes.fromhex('41 88 c1 41 80 e1 01 b9')+u32(r.owner)+b'\xba'+u32(r.cleanup+3)+b'\x41\xb8'+u32(r.push),addr['branch'])):
        g.extend(raw); g.extend(b'\xe8'+struct.pack('<i',dst-len(g)-5))
    g.extend(bytes.fromhex('48 89 44 24 68 eb 15')+load+b'\xba'+u32(r.push)+b'\x41\xb8'+u32(4)); pi=len(g)
    g.extend(bytes.fromhex('e8 00 00 00 00 48 8b 44 24 68 48 83 c4 78 c3'))
    ga=(0,pi,load,r,addr,(0,len(g))); guarded_collar(g,*ga)
    toy_gate=b'\x75\x05\xe8'+struct.pack('<i',0x90-0x17); normalized=digest(toy_gate[:3]+bytes(4))
    gate_bytes(toy_gate,0x10,{3:'denial'},normalized,{'denial':0x90})
    for label,fn,args in [('allocation tuple',release_ledger,(toy.replace(b'release_new',b'allocate_new'),)),
                          ('release with size',release_ledger,(toy.replace(b'\t\t',b'\t0x4\t'),)),
                          ('release delayed cleanup',release_ledger,(toy[:-6]+b'0x219\n',)),
                          ('release separated push',release_ledger,(toy.replace(b'0x20f',b'0x20e'),)),
                          ('held release',release_ledger,(toy.replace(b'0x210',b'0x62216d').replace(b'0x215',b'0x622172').replace(b'0x20f',b'0x62216c'),)),
                          ('swapped register source',release_edit,(src,r,PUSH[2],block,starts)),
                          ('detached cleanup case',release_edit,(src.replace(b'\ncase 0x215:',b'\ncase 0x216:'),r,PUSH[1],block,starts)),
                          ('wrong source owner',release_edit,(src,r,PUSH[1],[(0x200,0x220,0x201,b'fn_00000200')],starts)),
                          ('split window',release_edit,(src,r,PUSH[1],[(0x200,0x214,0x200,b'fn_00000200')],starts)),
                          ('inserted apparent result',check_edits,(src,post.replace(b'local_call(',b'auto result=local_call('),[edit])),
                          ('rewritten branch neighbor',check_edits,(src,post+b'goto skip;\n',[edit])),
                          ('wrong family statement',check_edits,(src,post.replace(b'Service::release_array',b'Service::release_new'),[edit])),
                          ('owner gap',owner_coverage,(cover.replace(b'0000021f',b'00000216'),rows)),
                          ('thunk owner',owner_coverage,(cover.replace(b'\t0\tDEFAULT',b'\t1\tDEFAULT'),rows)),
                          ('handler owner',owner_coverage,(cover.replace(b'FUN_00000200',b'Catch_All'),rows)),
                          ('overlapping body',owner_coverage,(cover+b'0000020f\tg\t0\tDEFAULT\t1\t0000020f-0000020f\n',rows)),
                          ('wrong family slot',release_ledger,(toy_array.replace(b'0x8a4658',b'0x8a46a0'),)),
                          ('ESP push',release_push,(0x210,0x694fc6,b'\x54'+good[1:])),
                          ('wrong call bytes',release_push,(0x210,0x69501a,good)),
                          ('wrong cleanup bytes',release_push,(0x210,0x694fc6,good[:-1]+b'\x08')),
                          ('extra body edit',check_edits,(b'xyz',b'AbZ',[(1,2,b'b')])),
                          ('wrong release ordinal',linked_rules,(RULE.pack(0x210,0,28),[(0x210,0,'release_new')])),
                          ('linked PUSH switched',linked_frame,(host,0,middle,ar,(0x711,*dest[1:]),bound)),
                          ('linked ADD switched',linked_frame,(host,0,middle,ar,(*dest[:2],0x931),bound)),
                          ('changed Client spill',linked_frame,(host.replace(load,load[:-1]+b'\x68',1),0,middle,ar,dest,bound)),
                          ('linked cleanup amount',linked_frame,(host[:-6]+b'\x01'+host[-5:],0,middle,ar,dest,bound)),
                          ('nonadjacent linked release',linked_frame,(host[:middle+5]+b'\x90'+host[middle+5:],0,middle,ar,dest,bound)),
                          ('frame outside mapped function',linked_frame,(host,0,middle,ar,dest,(0,len(host)-1))),
                          ('guard target changed',guarded_collar,(g.replace(b'\xba'+u32(r.cleanup+3),b'\xba'+u32(r.cleanup)),*ga)),
                          ('guard fallthrough changed',guarded_collar,(g.replace(b'\x41\xb8'+u32(r.push),b'\x41\xb8'+u32(r.pc)),*ga)),
                          ('guard predicate removed',guarded_collar,(g.replace(bytes.fromhex('41 80 e1 01'),bytes(4)),*ga)),
                          ('guard transfer dropped',guarded_collar,(g.replace(bytes.fromhex('48 8b 44 24 68'),bytes.fromhex('48 8b 44 24 70')),*ga)),
                          ('guard memory displacement changed',guarded_collar,(g.replace(u32(r.pc-8)+b'\x41\xb8'+u32(4),u32(r.pc-8)+b'\x41\xb8'+u32(8)),*ga)),
                          ('reversed runtime gate',gate_bytes,(b'\x74'+toy_gate[1:],0x10,{3:'denial'},normalized,{'denial':0x90})),
                          ('redirected gate edge',gate_bytes,(toy_gate,0x10,{3:'denial'},normalized,{'denial':0x91}))]:
        try: fn(*args)
        except ValueError: out.append(label)
        else: raise Refused('accepted corruption '+label)
    return out


def run(args):
    ref=W25/'generated'
    index=parse_json(pinned(W25/'INDEX.json',INDEX))
    sealed=index['integrity']
    original=parse_json(pinned(ref/'generated.json',sealed['generated/generated.json']))
    base=original['files']
    hold_raw=pinned(W25/'verifiers/AllocationRefs/holds.tsv','e2428326068808677e22e89569b4d76d4142ed02a02e330cf68d8df8186d5115')
    require(HELD=={int(line.split(b'\t',1)[0],16) for line in hold_raw.splitlines()[1:]}|{0x895424,0x5df29f,0x897a23},
            'finalized historical allocation holds')
    prior=ledger(pinned(W18/'approved.tsv',PRIOR),prior=True)
    alloc=ledger(pinned(APPROVED,ALLOC)); reviewed(alloc)
    expected=PREVIOUS | {pc:(r.size,r.service) for pc,r in (prior|alloc).items()}
    old=sorted((pc,size,service) for pc,(size,service) in expected.items())
    require(len(prior)==39 and len(alloc)==951 and len(old)==993,'W25 ledger census')
    old_services=bindings(pinned(ref/'services.tsv',base['services.tsv']))
    require({pc:name for pc,(name,_) in old_services.items() if name in PROVIDERS}==
            {pc:name for pc,_,name in old}|DYNAMIC,'W25 service projection')
    for pc,owner in ((0x401212,0x401080),(0x7b2495,0x7b2480),(0x41f14f,0x41f120),(0x62317e,0x623130),(0x811b82,0x811b80)):
        name=old_services[pc][0]
        prior[pc]=Row(pc,owner,pc+5,*PROVIDERS[name],name,0,expected.get(pc,(0,))[0],0)
    if args.w25_control:
        require(not any((args.candidate,args.build,args.approved,args.approved_sha)),'W25 control takes no overrides')
        new={}
    else:
        require(args.approved and args.approved_sha,'independently reviewed --approved and --approved-sha required')
        new=release_ledger(pinned(args.approved,args.approved_sha))
        require(not new.keys() & old_services.keys(),'overlapping proposal')
    rows=prior|alloc|new
    owners=storage_sites(pinned(ref/'sites.tsv',SITES),rows,new,False)
    baseline_program=pinned(ref/'program.cpp',base['program.cpp'])
    blocks=program(baseline_program,old)
    starts=[lo for lo,_,_,_ in blocks]
    require(len(starts)==45790 and starts==sorted(set(starts)),'dispatch inventory')
    gen=args.candidate or ref
    proposal=not args.candidate and not args.w25_control
    if proposal: require(not args.build,'proposal has no build')
    rules=sorted(old+[(pc,0,r.service) for pc,r in new.items()])
    current=parse_json((gen/'generated.json').read_bytes()) if args.candidate else original
    pins=current['files']; compiler=current['inputs']['compiler']
    require(pins.keys()==base.keys() and pins['sources.cmake']==SOURCE_LIST and compiler[APPROVED.as_posix()]==ALLOC and
            compiler[(W18/'approved.tsv').as_posix()]==PRIOR,'file set or historical ledger changed')
    if args.candidate:
        require({f.relative_to(gen).as_posix() for f in gen.rglob('*') if f.is_file()}==pins.keys()|{'generated.json'},'foreign file')
        require(compiler.get(APPROVAL_KEY)==args.approved_sha,'new reviewed ledger absent from compiler inputs')
    def source(k): return pinned(gen/k,pins[k])
    build=args.build or gen.parent/'build'
    wanted=old_services|{pc:(r.service,IMPORT[r.service]) for pc,r in new.items()}
    if not proposal:
        require(bindings(source('services.tsv'))==wanted,'changed service bindings')
        require(storage_sites(source('sites.tsv'),rows,new,True)==owners,'changed postflight site')
        require(program(source('program.cpp'),rules)==blocks,'changed dispatch')
    files,objects,ninja_sha=active_inputs(gen,build,source('sources.cmake'))
    source_root=W25/'source' if not args.candidate else Path('.')
    runtime=source_root/'tools/lift/whole'
    for p,h in index['source_snapshot'].items():
        if p.startswith('tools/lift/') and p.endswith(('.hpp','.h','.cpp')):
            pinned(source_root/p,h)
    enum=pinned(runtime/'service.hpp',ENUM).split(b'enum class Service {',1)[1].split(b'};',1)[0]
    ordinals={k.strip():i for i,k in enumerate(enum.decode('ascii').split(','))}
    require(all(ordinals[k]==v for k,v in ORDINAL.items()),'ordinal drift')
    groups={}; where={}
    frames={0x403b0a:(prior[0x403b0a],PUSH[0]),0x62236c:(prior[0x62236c],PUSH[1])}
    base_va,text=guest_text(pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'),index['input_sha256']))
    for name in IMPORT:
        target,slot=PROVIDERS[name]; pos=target-base_va
        require(0<=pos and text[pos:pos+6]==b'\xff\x25'+struct.pack('<I',slot),f'provider thunk {name}')
    def push_shape(r):
        i=r.push-base_va
        require(0<=i and i+9<=len(text),'nonphysical release')
        return release_push(r.pc,r.target,text[i:i+9])
    stopped={}; collars=set()
    for pc,(owner,name) in BLOCKED.items():
        r=Row(pc,owner,pc+5,*PROVIDERS[name],name,pc-1,0,pc+5)
        stopped[pc]=r,push_shape(r) if owner else None
    if new:
        export=pinned(Path('runs/sho-script-owners-913311e/export/functions.tsv'),
                      '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
        owner_coverage(export,new)
        for r in new.values():
            shape=push_shape(r)
            if text[r.pc-8-base_va:r.pc-base_va]==COLLAR: collars.add(r.pc)
            (stopped if proposal else frames)[r.pc]=r,shape
            groups.setdefault(f'bands/{r.pc & ~0xffff:08x}.cpp',[]).append((r,shape))
    projected_files={}
    if new:
        start=baseline_program.index(END)
        def program_parts():
            yield PREFIX
            for pc,size,name in rules: yield f'        {{{pc:#x}u,{size:#x}u,Service::{name}}},\n'.encode()
            yield memoryview(baseline_program)[start:]
        def services_parts():
            yield b'va\tservice\timport\n'
            for pc,(name,symbol) in sorted(wanted.items()): yield f'{pc:#x}\t{name}\t{symbol}\n'.encode()
        projected_files={'program.cpp':stream_hash(program_parts()),'services.tsv':stream_hash(services_parts())}
    seen=0
    for path in pins:
        if path.endswith(('.h','.hpp')) or (path in files and path!='program.cpp' and not path.startswith('bands/')):
            require(pins[path]==base[path],f'changed compiled input {path}')
            source(path)
    for path in files:
        if not path.startswith('bands/'):
            continue
        before=pinned(ref/path,base[path]); entries=groups.get(path,[])
        edits=[release_edit(before,r,shape,blocks,starts) for r,shape in entries]; seen+=len(edits)
        if edits: projected_files[path]=stream_hash(edited_parts(before,edits))
        actual=source(path) if args.candidate else before
        if args.candidate: check_edits(before,actual,edits)
        active_calls(actual,path,blocks,starts,old_services if proposal else wanted,owners,alloc,where)
    require(seen==len(new),'missing source window')
    report={'mode':'proposal only' if proposal else ('W25 control' if args.w25_control else 'candidate linked'),
            'index_sha256':INDEX,'approved_sha256':args.approved_sha,'old_rules':len(old),'new_rules':len(new),
            'projected_publication_files':projected_files,
            'total_rules':len(rules),'ninja_sha256':ninja_sha,'expected_rules_sha256':digest(b''.join(
                RULE.pack(pc,size,ORDINAL[name]) for pc,size,name in rules))}
    published_services=old_services if proposal else wanted
    published_rules=old if proposal else rules
    require(where.keys()==published_services.keys(),'incomplete active service inventory')
    linkmap=(build/'skyrace-offline.map').read_bytes(); raw=(build/'skyrace-offline.exe').read_bytes()
    if not args.candidate:
        require(digest(linkmap)==sealed['build/skyrace-offline.map'] and digest(raw)==index['link']['sha256'],'unsealed link')
    report.update(linked(Image(raw),linkmap,objects,published_rules,blocks,where,published_services,ordinals,frames,stopped,collars),
                  published_rules=len(published_rules),map_sha256=digest(linkmap),image_sha256=digest(raw))
    if not args.candidate:
        receipt=parse_json(pinned(W25/'checks/storage-readback.log',sealed['checks/storage-readback.log']))
        for k in ('rules','rule_sha256','rvas','service_count','dispatch_count','dynamic_no_rule','storage_member_offset'):
            require(receipt[k]==report[k],f'baseline disagrees with sealed W25 publication receipt: {k}')
    return report


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--candidate',type=Path); ap.add_argument('--build',type=Path)
    ap.add_argument('--approved',type=Path); ap.add_argument('--approved-sha')
    mode=ap.add_mutually_exclusive_group(); mode.add_argument('--w25-control',action='store_true'); mode.add_argument('--self-test',action='store_true')
    args=ap.parse_args(); negative=control()+release_controls()
    if args.self_test:
        require(not any(v for k,v in vars(args).items() if k!='self_test'),'self-test takes no inputs')
        result={'mode':'synthetic only'}
    else: result=run(args)
    print(json.dumps({'ok':True,'synthetic_rejections':negative,**result},sort_keys=True,separators=(',',':')))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, IndexError, OSError, struct.error) as error:
        sys.exit(f'REFUSED: {error}')
