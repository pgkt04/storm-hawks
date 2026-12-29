"""W25 static storage publication check. No imports from the generator, PE loading, or guest execution."""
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

W23 = Path('runs/sho-data-ops-913311e')
W18 = Path('runs/sho-lifetime-913311e')
APPROVED = Path('runs/sho-allocation-sites-913311e/approved.tsv')
INDEX = '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8'
SITES = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
PRIOR = '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'
SERVICES = '51e63c6f75f3d1b682541070ffeee385ed3f45eca55a18b723bc46e7d7d02f6e'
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
# Three standing vetoes plus AllocationRefs/holds.tsv 74e222c5…8314, corroborated
# by ArrivalAudit. This is a negative floor; the final approved SHA remains mandatory.
HELD = {0x895424, 0x5df29f, 0x897a23,
        0x403e86, 0x406cd4, 0x42652c, 0x42703c, 0x427061, 0x42f910, 0x43ee18, 0x43eead, 0x4706b2,
        0x47d389, 0x4902cb, 0x490364, 0x497001, 0x497230, 0x4986c6, 0x4f298c, 0x52a677, 0x544c67,
        0x5495ca, 0x56b523, 0x56b555, 0x56bf3c, 0x56bf76, 0x586a95, 0x5b62e3, 0x5c0b89, 0x5c6636,
        0x623ea7, 0x62405c, 0x658095, 0x658115, 0x65a99f, 0x6bb08c, 0x7b81c3, 0x7c45d8, 0x81afbf}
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
    # Match only the storage identities; StorageDelta independently checks the whole sites delta.
    require(raw.startswith(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n') and
            raw.count(b'\tservice\t') == 951 + (len(new) if after else 0), 'site census')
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
        b'whole::local_call(whole::Client&, unsigned int, whole::Service)': 'local_call'}
FUNC = re.compile(rb'whole::((?:fn|part|orphan)_[0-9a-f]{8})\(whole::Client&, unsigned int\)')
SPAN = re.compile(rb'std::__1::span<whole::StorageRule const, 18446744073709551615ull>::span\[abi:\w+\]<(\d+)ull>\(whole::StorageRule const \(&\) \[\1ull\]\)')


def symbols(linkmap, objects, count, image):
    syms, funcs, owners = {}, {}, {}
    active = None
    mapped = set()
    for line in io.BytesIO(linkmap):
        if not (b'CMakeFiles/' in line or b'whole::' in line or b':(' in line or line.endswith((b' main\n', b' .text\n', b' .rdata\n'))):
            continue
        addr, size, _, label = line.rstrip().split(None, 3)
        if b':(' in label:
            obj, section = label.split(b':(', 1)
            active = obj, section[:-1], int(addr, 16), int(size, 16)
            continue
        if label in (b'.text', b'.rdata'):
            require(label not in mapped and image.sections[label][:2] == (int(addr, 16), int(size, 16)), 'map section')
            mapped.add(label)
            continue
        key, fn = SYMS.get(label), FUNC.fullmatch(label)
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
        file = {'main':'whole/main.cpp', 'thread':'whole/program.cpp',
                'local_call':'whole/service.cpp', 'permit':'whole/service.cpp'}.get(key, 'program.cpp')
        sec = b'.rdata' if key in ('rules', 'client', 'blocks', 'edges') else b'.text'
        require(obj == objects[file] and (section.startswith(b'.text$') if key in ('ctor', 'permit') else section == sec) and
                syms.setdefault(key, (va, begin+length)) == (va, begin+length), f'map {key} wrong object or duplicate')
    require(len(mapped) == 2 and syms.keys() == set(SYMS.values()) | {'ctor'} and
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


def linked(image, linkmap, objects, rules, blocks, where, services, ordinals):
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
    consumers, found = [], {}
    for m in re.compile(b'\xe8').finditer(text, 0, n-4):
        i = m.start()
        va = base + i
        to = va + 5 + struct.unpack_from('<i', text, i+1)[0]
        if to == get:
            require(addr['main'] <= va-29 and va+16 <= syms['main'][1], 'getter outside main')
            permit = image.read(b'.text', addr['permit'], syms['permit'][1]-addr['permit'])
            field = assignment(text[i-29:i+16], va, addr['thread'], get, permit)
            consumers.append(va)
        if to != addr['local_call']:
            continue
        pc, ordinal = payload(text, i)
        require(pc in where and pc not in found and ordinal == ordinals[services[pc][0]], f'linked service {pc:#x}/{ordinal}')
        fn, source = where[pc]
        obj, fn_va, end = owners[fn]
        require(obj == objects[source] and fn_va <= va < end and starts[bisect.bisect_right(starts, va)-1] == fn_va,
                f'linked call in wrong function {pc:#x}')
        found[pc] = va
    require(len(consumers) == 1 and found.keys() == services.keys(), 'missing service or nonunique storage consumer')
    return {'rvas': {k:hex(v) for k,v in addr.items()} | {'consumer':hex(consumers[0])}, 'rule_sha256':rules_sha,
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


def run(args):
    ref = W23/'generated'
    baseline = args.baseline or ref
    prior = ledger(pinned(W18/'approved.tsv', PRIOR), prior=True)
    expected = PREVIOUS | {pc:(r.size, r.service) for pc, r in prior.items()}
    require(len(expected) == 42, 'prior census')
    old = sorted((pc, size, service) for pc, (size, service) in expected.items())
    index = parse_json(pinned(W23/'INDEX.json', INDEX))
    files = parse_json(pinned(ref/'generated.json', index['integrity']['generated/generated.json']))['files']
    program(pinned(ref/'program.cpp', files['program.cpp']), old)
    old_services = bindings(pinned(ref/'services.tsv', SERVICES))
    require({pc:name for pc,(name,_) in old_services.items() if name in PROVIDERS} ==
            {pc:name for pc,_,name in old} | DYNAMIC, 'prior service identity')
    for pc, owner in ((0x401212,0x401080), (0x7b2495,0x7b2480), (0x41f14f,0x41f120),
                      (0x62317e,0x623130), (0x811b82,0x811b80)):
        name = old_services[pc][0]
        prior[pc] = Row(pc, owner, pc+5, *PROVIDERS[name], name, 0, expected.get(pc,(0,))[0], 0)
    if args.w23_control:
        require(not any((args.candidate, args.build, args.approved, args.approved_sha, args.baseline,
                         args.baseline_sha, args.baseline_index_sha)), 'W23 control takes no overrides')
        gen, new = ref, {}
    else:
        require(args.candidate and args.approved_sha, 'postflight requires --candidate and --approved-sha')
        gen = args.candidate
        new = ledger(pinned(args.approved or APPROVED, args.approved_sha))
        require(not new.keys() & prior.keys(), 'overlapping approval')
        reviewed(new)
    build = args.build or gen.parent/'build'
    all_storage = prior | new
    owners = storage_sites(pinned(ref/'sites.tsv', SITES), all_storage, new, False)
    if baseline.resolve() != ref.resolve():
        require(args.baseline_sha, '--baseline-sha required for successor')
        if args.baseline_index_sha:
            sealed = parse_json(pinned(baseline.parent/'INDEX.json', args.baseline_index_sha))
            pins = sealed['integrity']
            require(pins['generated/sites.tsv'] == args.baseline_sha and pins['generated/services.tsv'] == SERVICES,
                    'successor seal mismatch')
            generated = parse_json(pinned(baseline/'generated.json', pins['generated/generated.json']))
            require(generated['files']['program.cpp'] == files['program.cpp'], 'successor program seal')
        pinned(baseline/'program.cpp', files['program.cpp'])
        pinned(baseline/'services.tsv', SERVICES)
        require(storage_sites(pinned(baseline/'sites.tsv', args.baseline_sha), all_storage, new, False) == owners,
                'successor storage sites differ')
    else:
        require(args.baseline_sha in (None, SITES) and args.baseline_index_sha in (None, INDEX), 'W23 baseline pins')
    expected.update({pc:(r.size, r.service) for pc,r in new.items()})
    rules = sorted((pc,size,name) for pc,(size,name) in expected.items())
    manifest_raw = (gen/'generated.json').read_bytes()
    manifest = parse_json(manifest_raw)
    if args.w23_control:
        require(digest(manifest_raw) == index['integrity']['generated/generated.json'], 'W23 manifest')
    else:
        require(manifest['inputs']['compiler'][APPROVED.as_posix()] == args.approved_sha, 'approval absent from inputs')
    require(manifest['inputs']['compiler'][(W18/'approved.tsv').as_posix()] == PRIOR, 'prior approval pin')
    pins = manifest['files']
    actual = {f.relative_to(gen).as_posix() for f in gen.rglob('*') if f.is_file()}
    require(pins.keys() == files.keys() and actual == pins.keys() | {'generated.json'} and
            pins['sources.cmake'] == SOURCE_LIST, 'active source set drift or foreign include')
    def source(key):
        return pinned(gen/key, pins[key])
    require(storage_sites(source('sites.tsv'), all_storage, new, True) == owners, 'postflight storage sites differ')
    services = bindings(source('services.tsv'))
    wanted = old_services | {pc:('allocate_new','MSVCR80.dll!??2@YAPAXI@Z') for pc in new}
    require(services == wanted, 'wrong import, missing or added service')
    files, objects, ninja_sha = active_inputs(gen, build, source('sources.cmake'))
    runtime = (W23/'source' if args.w23_control else Path('.'))/'tools/lift/whole'
    pinned(runtime/'main.cpp', index['source_snapshot']['tools/lift/whole/main.cpp'])
    enum = pinned(runtime/'service.hpp', ENUM).split(b'enum class Service {', 1)[1].split(b'};', 1)[0]
    ordinals = {key.strip():i for i,key in enumerate(enum.decode('ascii').split(','))}
    require(all(ordinals[key] == value for key, value in ORDINAL.items()), 'storage ordinal drift')
    blocks = program(source('program.cpp'), rules)
    starts = [lo for lo, _, _, _ in blocks]
    require(len(starts) == 45790 and starts == sorted(set(starts)), 'dispatch inventory')
    where = {}
    for path in files:
        if path.startswith('bands/'):
            active_calls(source(path), path, blocks, starts, services, owners, new, where)
    require(where.keys() == services.keys(), 'incomplete active service bindings')
    linkmap = (build/'skyrace-offline.map').read_bytes()
    raw = (build/'skyrace-offline.exe').read_bytes()
    map_sha, image_sha = digest(linkmap), digest(raw)
    if args.w23_control:
        require(map_sha == index['integrity']['build/skyrace-offline.map'] and image_sha == index['link']['sha256'], 'W23 link')
    report = linked(Image(raw), linkmap, objects, rules, blocks, where, services, ordinals)
    return {'mode':'W23 sealed control' if args.w23_control else 'static postflight', 'w23_index_sha256':INDEX,
            'baseline_sha256':args.baseline_sha or SITES, 'baseline_index_sha256':args.baseline_index_sha or (INDEX if not args.baseline else None),
            'prior_sha256':PRIOR, 'approved_sha256':args.approved_sha, 'generated_sha256':digest(manifest_raw),
            'program_sha256':pins['program.cpp'], 'services_sha256':pins['services.tsv'], 'sites_sha256':pins['sites.tsv'],
            'enum_sha256':ENUM, 'ninja_sha256':ninja_sha, 'map_sha256':map_sha, 'image_sha256':image_sha,
            'prior_rules':len(old), 'new_rules':len(new), 'total_rules':len(rules), 'held':sorted(map(hex,HELD)),
            'limits':'Literal static publication only. No authorization, reachability, execution, success, null or lifetime inference.',
            **report}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--candidate', type=Path, help='active generated directory; build defaults to sibling build/')
    ap.add_argument('--build', type=Path)
    ap.add_argument('--approved', type=Path)
    ap.add_argument('--approved-sha')
    ap.add_argument('--baseline', type=Path)
    ap.add_argument('--baseline-sha')
    ap.add_argument('--baseline-index-sha')
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument('--w23-control', action='store_true')
    mode.add_argument('--self-test', action='store_true')
    args = ap.parse_args()
    negative = control()
    if args.self_test:
        require(not any(v for k,v in vars(args).items() if k != 'self_test'), 'synthetic controls take no inputs')
        result = {'mode':'synthetic only'}
    else:
        result = run(args)
    print(json.dumps({'ok':True, 'synthetic_rejections':negative, **result}, sort_keys=True, separators=(',',':')))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, IndexError, OSError, struct.error) as error:
        sys.exit(f'REFUSED: {error}')
