"""Bind each local service and typed call edge to client bytes, active C++ statements and linked values.

Static data check, Python 3.12 standard library only. It executes, compiles and imports none of its inputs.
The expected service at a site is derived from the client: FF 15 operand, or E8 to an FF 25 stub -> import
descriptor name -> ABI table below. generated/services.tsv, the source text and the linked image are then compared with that derivation.
"""
import argparse
from bisect import bisect_right
from collections import Counter
from dataclasses import dataclass, field
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
K32, CRT = 'KERNEL32.dll', 'MSVCR80.dll'
# service: module, import, argument words, cdecl, returns a value. From the documented prototypes.
ABI = {
    'system_filetime': (K32, 'GetSystemTimeAsFileTime', 1, False, False),
    'process_id': (K32, 'GetCurrentProcessId', 0, False, True),
    'thread_id': (K32, 'GetCurrentThreadId', 0, False, True),
    'tick_count': (K32, 'GetTickCount', 0, False, True),
    'performance_counter': (K32, 'QueryPerformanceCounter', 1, False, True),
    'performance_frequency': (K32, 'QueryPerformanceFrequency', 1, False, True),
    'startup_info': (K32, 'GetStartupInfoA', 1, False, False),
    'interlocked_compare_exchange': (K32, 'InterlockedCompareExchange', 3, False, True),
    'interlocked_exchange': (K32, 'InterlockedExchange', 2, False, True),
    'command_line': (K32, 'GetCommandLineA', 0, False, True),
    'string_token': (CRT, 'strtok', 2, True, True),
    'memory_move': (CRT, 'memmove', 3, True, True),
    'lead_byte': (CRT, '_ismbblead', 1, True, True),
    'memory_copy': (CRT, 'memcpy', 3, True, True),
    'memory_set': (CRT, 'memset', 3, True, True),
}
STUBBED = {'memory_copy', 'memory_set'}  # reached by E8 to an FF 25 import stub, the others by FF 15
RUNTIME = ['whole/main.cpp', 'whole/program.cpp', 'whole/image.cpp', 'whole/local_input.cpp', 'whole/service.cpp']
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
SOURCE = re.compile(r'  "\$\{CMAKE_CURRENT_LIST_DIR\}/(bands/[0-9a-f]{4}0000\.cpp|operations/[0-9a-f]\.cpp|program\.cpp|image_data\.cpp)"')
STATEMENT = re.compile(r'^case (0x[0-9a-f]+):\n// guest \1 size=(?P<size>5|6) ops=[34] kind=service\n'
                       r'local_call\(m,\1,Service::(?P<name>[a-z_]+)\);\n'
                       r'(?=case (?P<next>0x[0-9a-f]+):\n|return \{(?P<owner>0x[0-9a-f]+),(?P<resume>0x[0-9a-f]+)\};\n)', re.M)
FUNCTION = re.compile(r'Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n')
CALL = re.compile(r'^// guest (0x[0-9a-f]+) size=5 ops=\d+ kind=call\nreturn call\(m,(0x[0-9a-f]+),\1,(0x[0-9a-f]+),(0x[0-9a-f]+)\);$', re.M)
BLOCK = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},')
EDGE = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(open|close),(\d+),(0x[0-9a-f]+),(0x[0-9a-f]+))?\},')
RAW_STRING = re.compile(r'(?<![\w"])(?:u8|[uUL])?R"')
# Two adjacent SEH frame helpers, located by shape. Bytes between the register saves and the
# final chain write are not interpreted.
HELPERS = re.compile(rb'\x68.{4}\x64\xff\x35\0{4}\x8b\x44\x24\x10\x89\x6c\x24\x10\x8d\x6c\x24\x10\x2b\xe0\x53\x56\x57'
                     rb'.{0,40}?\x64\xa3\0{4}(\xc3)'
                     rb'(\x8b\x4d\xf0\x64\x89\x0d\0{4}\x59\x5f\x5f\x5e\x5b\x8b\xe5\x5d\x51(\xc3))', re.S)
ACTIONS = {None: 0, 'open': 1, 'close': 2}
EDGE_RECORD = struct.Struct('<QQQI4xQQQ')
BLOCK_RECORD = struct.Struct('<III4xQ')


class Reject(ValueError):
    def __init__(self, code, detail):
        super().__init__(f'{code}: {detail}')
        self.code = code


def need(ok, code, detail):
    if not ok:
        raise Reject(code, detail)


class PE:
    def __init__(self, data):
        self.data = data
        need(data[:2] == b'MZ', 'image', 'no MZ header')
        head = struct.unpack_from('<I', data, 0x3c)[0]
        need(data[head:head + 4] == b'PE\0\0', 'image', 'no PE header')
        count, optional = struct.unpack_from('<H12xH', data, head + 6)
        magic = struct.unpack_from('<H', data, head + 24)[0]
        need(magic in (0x10b, 0x20b), 'image', 'unknown optional header')
        wide = magic == 0x20b
        self.base = struct.unpack_from('<Q' if wide else '<I', data, head + 24 + (24 if wide else 28))[0]
        self.imports_rva = struct.unpack_from('<I', data, head + 24 + (112 if wide else 96) + 8)[0]
        self.sections = {}
        for at in range(head + 24 + optional, head + 24 + optional + 40 * count, 40):
            name = data[at:at + 8].rstrip(b'\0').decode('ascii')
            self.sections[name] = struct.unpack_from('<4I', data, at + 8)

    def raw(self, rva, size):
        for virtual, start, stored, offset in self.sections.values():
            if start <= rva and rva + size <= start + min(virtual, stored):
                return self.data[offset + rva - start:offset + rva - start + size]
        raise Reject('image', f'RVA {rva:#x} is not backed by {size} file bytes')

    def text(self, name='.text'):
        virtual, start, stored, offset = self.sections[name]
        return start, self.data[offset:offset + min(virtual, stored)]

    def string(self, rva):
        out = bytearray()
        while (c := self.raw(rva + len(out), 1)) != b'\0':
            out += c
        return out.decode('ascii')

    def word(self, rva):
        return struct.unpack('<I', self.raw(rva, 4))[0]

    def imports(self):
        """IAT slot VA -> (module, name) for named imports of a 32-bit image."""
        slots, at = {}, self.imports_rva
        while any(entry := struct.unpack('<5I', self.raw(at, 20))):
            lookup, stamp, _, module, table = entry
            need(lookup and not stamp, 'import', 'bound descriptor or no lookup table')
            index = 0
            while thunk := self.word(lookup + index):
                need(self.word(table + index) == thunk, 'import', 'IAT differs from its lookup table')
                if not thunk >> 31:
                    slots[self.base + table + index] = self.string(module), self.string(thunk + 2)
                index += 4
            at += 20
        return slots


@dataclass
class Evidence:
    client: bytes
    sites: object            # iterable of lines
    functions: str
    effects: str
    sources: str             # sources.cmake
    cmake: str               # CMakeLists.txt
    source: object           # relative path -> C++ text
    service_hpp: str
    service_cpp: str
    denied: set = field(default_factory=set)
    headers: list = field(default_factory=list)  # headers found beside the generated sources
    ninja: str | None = None
    linked: bytes | None = None
    linkmap: str | None = None
    client_sha256: str = CLIENT


def plain(text):
    return re.sub(r'//[^\n]*|/\*.*?\*/', ' ', text, flags=re.S)


def declarations(header, implementation):
    """Service ordinals from the enum; argument, cleanup and result shape must match the ABI table."""
    header, implementation = plain(header), plain(implementation)
    found = re.findall(r'enum class Service\s*\{([^}]*)\}', header)
    need(len(found) == 1 and '=' not in found[0], 'declaration', 'ambiguous Service enum')
    names = [n.strip() for n in found[0].split(',') if n.strip()]
    need(len(set(names)) == len(names), 'declaration', 'repeated Service name')
    body = re.findall(r'Signature signature\(u32 pc, Service service\) \{\s*switch \(service\) \{(.*?)default:', implementation, re.S)
    need(len(body) == 1, 'declaration', 'no unique signature switch')
    shape = {}
    for labels, words, cdecl, returns in re.findall(
            r'((?:case Service::\w+:\s*)+)return \{(\d+), (true|false), (true|false)\};', body[0]):
        for name in re.findall(r'Service::(\w+)', labels):
            need(name not in shape, 'declaration', f'{name} declared twice')
            shape[name] = int(words), cdecl == 'true', returns == 'true'
    for name, form in shape.items():
        need(name in ABI and name in names and form == ABI[name][2:], 'declaration', f'{name} signature differs from its ABI')
    return {name: names.index(name) for name in shape}


def active_sources(listing, cmake):
    lines = listing.splitlines()
    need(len(lines) > 2 and lines[0] == 'set(WHOLE_SOURCES' and lines[-1] == ')', 'cmake', 'unexpected sources.cmake form')
    found = [SOURCE.fullmatch(line) for line in lines[1:-1]]
    need(all(found), 'cmake', 'commented, foreign or malformed source entry')
    files = [m[1] for m in found]
    need(len(set(files)) == len(files), 'cmake', 'duplicate source')
    code = re.sub(r'#\[(=*)\[.*?\]\1\]|#[^\n]*', ' ', cmake, flags=re.S)
    target = re.findall(r'add_executable\(\s*skyrace-offline\s+([^)]*)\)', code)
    need(len(target) == 1 and target[0].split() == RUNTIME + ['${WHOLE_SOURCES}'], 'cmake', 'client source list differs')
    include = code.find('include("${CLIENT_SOURCE}/sources.cmake")')
    need(0 <= include < code.find('add_executable(skyrace-offline') and code.count('WHOLE_SOURCES') == 1,
         'cmake', 'generated source list is inactive or overridden')
    need(not re.search(r'(target_sources|target_compile_definitions|add_compile_definitions|add_definitions|'
                       r'set_source_files_properties|target_precompile_headers)\(\s*(skyrace-offline|[^)]*-D)', code),
         'cmake', 'extra client source or definition')
    return files


def ninja_sources(text, files):
    """The configured graph compiles and links exactly the active list."""
    rows = re.findall(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj?): \S+ (\S+)[^\n]*\n((?:  [^\n]*\n)*)', text, re.M)
    tails, roots, includes = Counter(), {}, set()
    for _, path, settings in rows:
        path = path.replace('$:', ':')
        tail = next((name for name in RUNTIME + files if path.endswith('/' + name)), None)
        need(tail is not None, 'ninja', f'foreign source {path}')
        root = path.removesuffix(tail)
        need(roots.setdefault('runtime' if tail in RUNTIME else 'generated', root) == root, 'ninja', f'second source root {root}')
        tails[tail] += 1
        flags = re.search(r'^  FLAGS = (.*)$', settings, re.M)
        need(flags and not re.search(r'(^| )(-D(?!NDEBUG( |$))|-include|-U)', flags[1]) and '  DEFINES' not in settings,
             'ninja', f'preprocessor flag on {tail}')
        include = re.search(r'^  INCLUDES = (.*)$', settings, re.M)
        need(include, 'ninja', f'no include path for {tail}')
        includes.update(include[1].split())
    need(tails == Counter(RUNTIME + files), 'ninja', 'compiled source list differs')
    lift = '-I' + roots['runtime'].rstrip('/')
    need(includes == {lift, lift + '/whole'}, 'ninja', 'foreign include directory')
    link = re.findall(r'^build skyrace-offline\.exe: \S+ ([^|\n]*)', text, re.M)
    need(len(link) == 1 and Counter(link[0].split()) == Counter(r[0] for r in rows), 'ninja', 'linked object list differs')
    return roots


def bodies(text):
    rows = {}
    for line in text.splitlines()[1:]:
        entry, _, thunk, _, _, ranges = line.split('\t')[:6]
        rows[int(entry, 16)] = thunk == '1', [tuple(int(x, 16) for x in r.split('-')) for r in ranges.split(';')]
    return rows


def helpers(pe, functions):
    start, text = pe.text()
    found = list(HELPERS.finditer(text))
    need(len(found) == 1, 'helper', f'{len(found)} frame helper pairs')
    m, base = found[0], pe.base + start
    opening, closing = base + m.start(), base + m.start(2)
    for entry, last in ((opening, base + m.start(1)), (closing, base + m.start(3))):
        need(functions.get(entry) == (False, [(entry, last)]), 'helper', f'{entry:#x} body is not its shape')
    return {opening: ('open', base + m.start(1)), closing: ('close', base + m.start(3))}


def derive(pe, sites, functions, denied, declared):
    """Expected services and call edges from client bytes plus instruction boundaries."""
    names = {ABI[s][:2]: s for s in declared}
    slots = {va: (names[key], '!'.join(key)) for va, key in pe.imports().items() if key in names}
    need(len(slots) == len(names) == len({s for s, _ in slots.values()}), 'import', 'service import absent or duplicated')
    special = helpers(pe, functions)
    start, text = pe.text()
    base = pe.base + start
    stubs = {}
    for va, (thunk, spans) in functions.items():
        code = text[va - base:va - base + 6]
        slot = int.from_bytes(code[2:], 'little')
        if code[:2] == b'\xff\x25' and slots.get(slot, ('',))[0] in STUBBED:
            need(thunk and spans == [(va, va + 5)], 'import', f'{va:#x} is not a plain import stub')
            stubs[va] = slots[slot]
    need({s for s, _ in stubs.values()} == STUBBED & set(declared), 'import', 'declared service has no import stub')
    slots = {va: s for va, s in slots.items() if s[0] not in STUBBED}
    services, edges, frames, pending = {}, [], {}, None
    lines = iter(sites)
    need(next(lines).rstrip('\n') == SITES, 'sites', 'unexpected header')
    last, end = [None, None], base
    direct, framed = set(), set()

    def within(va, home):
        return home and any(a <= va <= b for a, b in functions[int(home, 16)][1])

    def settle(following, owner):
        va, size, kind, reason, home, service = pending
        eligible = bool(home) and home == owner and following == va + size and not functions[int(home, 16)][0]
        if va in denied or not eligible:
            need(kind != 'service', 'service-scope', f'{va:#x} is denied, orphan, thunk or crosses its owner')
        elif not (kind == 'stop' and reason.startswith('offline:')):
            need(kind == 'service', 'service-missing', f'{va:#x} should be {service[0]}')
            need(within(va, home), 'service-scope', f'{va:#x} is outside {home}')
            services[va] = *service, int(home, 16), size

    for line in lines:
        address, size, ops, owner, form, kind, target, reason = line.rstrip('\n').split('\t')
        va, size = int(address, 16), int(size)
        need(end <= va, 'sites', f'{address} overlaps or repeats')
        end = va + size
        if pending:
            settle(va, owner)
            pending = None
        code = text[va - base:end - base]
        service = None
        if form == 'CALL' and code[:2] == b'\xff\x15' and size == 6:
            service = slots.get(int.from_bytes(code[2:], 'little'))
        elif form == 'CALL' and code[:1] == b'\xe8' and size == 5:
            service = stubs.get((end + int.from_bytes(code[1:], 'little', signed=True)) & 0xffffffff)
        if service:
            need(int(ops) == size - 2, 'sites', f'{address} operation count')
            direct.add(va)
            pending = va, size, kind, reason, owner, service
        need(kind != 'service' or pending, 'service-forged', f'{address} is not a direct service import call')
        goal = int(target, 16) if target else None
        if kind == 'call':
            need(form == 'CALL' and size == 5 and code[:1] == b'\xe8' and owner and
                 (end + int.from_bytes(code[1:], 'little', signed=True)) & 0xffffffff == goal,
                 'edge-target', f'{address} does not call {target}')
            need(within(va, owner), 'edge-target', f'{address} is outside {owner}')
            edges.append((va, goal, end, owner))
        if goal in special:
            need(kind == 'call', 'edge-missing', f'{address} reaches a frame helper as {kind}')
            framed.add(va)
            action = special[goal][0]
            size_word = None
            if action == 'open':
                need(None not in last and [r[2] for r in last] == ['PUSH', 'PUSH'] and last[0][3] == last[1][3] == owner
                     and last[0][1] == last[1][0] and last[1][1] == va and code_at(text, base, last[1])[:1] == b'\x68',
                     'edge-type', f'{address} has no constant frame operands')
                raw = code_at(text, base, last[0])
                need(raw[:1] == b'\x6a' and len(raw) == 2 or raw[:1] == b'\x68' and len(raw) == 5,
                     'edge-type', f'{address} frame size is not constant')
                size_word = int.from_bytes(raw[1:], 'little', signed=True)
            pair = frames.setdefault(owner, {})
            need(action not in pair, 'edge-type', f'{owner} has two {action} calls')
            pair[action] = va, size_word
        last = [last[1], (va, end, form, owner)]
    if pending:
        settle(None, '')
    # The site list is itself a claim. A raw encoding it omits may only lie outside every function body,
    # where dispatch has no block; those are reported, not accepted as services.
    raw = {base + m.start() for slot in slots for m in re.finditer(re.escape(b'\xff\x15' + struct.pack('<I', slot)), text)}
    near = {base + m.start(): (base + m.start() + 5 + int.from_bytes(m[1], 'little', signed=True)) & 0xffffffff
            for m in re.finditer(rb'(?=\xe8(.{4}))', text, re.S)}
    raw |= {va for va, target in near.items() if target in stubs}
    unlisted = sorted(raw - direct)
    for va in unlisted:
        need(not any(a <= va <= b for _, spans in functions.values() for a, b in spans),
             'service-missing', f'{va:#x} calls a service import inside a body but is not a listed site')
    raw = {va for va, target in near.items() if target in special}
    need(raw == framed, 'edge-missing', f'unlisted helper calls {[hex(v) for v in sorted(raw ^ framed)][:4]}')
    typed = {}
    for owner, pair in frames.items():
        need(pair.keys() == {'open', 'close'}, 'edge-missing', f'{owner} frame pair is incomplete')
        (a, locals_), (b, _) = pair['open'], pair['close']
        need(locals_ >= 8 and locals_ % 4 == 0, 'edge-type', f'{owner} frame size')
        returns = {name: ret for name, ret in special.values()}
        typed[a] = 'open', locals_, returns['open'], b
        typed[b] = 'close', locals_, returns['close'], a
    unhandled = {hex(va): 'orphan or policy stop' for va in sorted(direct - services.keys())}
    unhandled.update((hex(va), 'undecoded bytes') for va in unlisted)
    return services, edges, typed, unhandled


def code_at(text, base, row):
    return text[row[0] - base:row[1] - base]


def program_tables(text, edges, typed):
    declared = re.findall(r'^static constinit const std::array<CallEdge,(\d+)> edges\{\{$', text, re.M)
    need(len(declared) == 1, 'program', 'no unique edge table')
    head, tail = text.split(f'std::array<CallEdge,{declared[0]}> edges{{{{\n')
    rows = tail.split('}};\n')[0].splitlines()
    have = {}
    for row in rows:
        m = EDGE.fullmatch(row)
        need(m, 'program', f'malformed edge {row[:80]}')
        site = int(m[1], 16)
        need(site not in have, 'edge-forged', f'{m[1]} listed twice')
        have[site] = (int(m[2], 16), int(m[3], 16), (m[4], int(m[5]), int(m[6], 16), int(m[7], 16)) if m[4] else None)
    want = {site: (target, resume, typed.get(site)) for site, target, resume, _ in edges}
    if have != want:
        site = min(s for s in have.keys() | want.keys() if have.get(s) != want.get(s))
        code = ('edge-missing' if site not in have else 'edge-forged' if site not in want or have[site][:2] != want[site][:2]
                else 'edge-missing' if have[site][2] is None else 'edge-type')
        raise Reject(code, f'{site:#x} have {have.get(site)} want {want.get(site)}')
    need(int(declared[0]) == len(rows) and list(have) == sorted(have), 'program', 'edge count or order')
    section = head.split('static constinit const Block blocks[] = {\n')
    need(len(section) == 2, 'program', 'no unique block table')
    blocks = []
    for row in section[1].split('};\n')[0].splitlines():
        m = BLOCK.fullmatch(row)
        need(m, 'program', f'malformed block {row[:80]}')
        blocks.append((int(m[1], 16), int(m[2], 16), int(m[3], 16), m[4]))
    need(all(a[0] < a[1] <= b[0] for a, b in zip(blocks, blocks[1:])), 'program', 'unsorted or overlapping blocks')
    return blocks, have


def bind_statements(files, source, services, edges, blocks):
    """Every expected effect is one live statement in the block that dispatch selects for its PC."""
    starts = [b[0] for b in blocks]
    found, calls, where = {}, {}, {}
    for rel in files:
        text = source(rel)
        need('/*' not in text and '\\\n' not in text and '??/' not in text and not RAW_STRING.search(text)
             and all(re.fullmatch(r'#include "[\w.]+"', d.strip()) for d in re.findall(r'^\s*(?:#|%:).*$', text, re.M)),
             'statement', f'{rel} can hide or replace statements')
        matches = list(STATEMENT.finditer(text)) if rel.startswith('bands/') else []
        need(text.count('local_call') == len(matches), 'statement', f'{rel} has a local_call outside a service site')
        for m in matches:
            va, name = int(m[1], 16), m['name']
            need(va in services and va not in found, 'service-forged', f'{rel} {m[1]} is not an expected service')
            need(name == services[va][0], 'service-identity', f'{m[1]} calls {name}, import is {services[va][1]}')
            at = text.rfind('\nTransfer ', 0, m.start()) + 1
            function = FUNCTION.match(text, at)
            need(function and '\n}\n' not in text[at:m.start()], 'statement', f'{m[1]} is outside a block')
            lo, hi, owner, symbol = blocks[bisect_right(starts, va) - 1]
            need(lo <= va < hi and owner == services[va][2] and symbol == function[1] and int(rel[6:14], 16) == va & ~0xffff,
                 'statement', f'{m[1]} is not in its dispatched block')
            need(int(m['size']) == services[va][3] and int(m['next'] or m['resume'], 16) == va + int(m['size'])
                 and (not m['owner'] or int(m['owner'], 16) == owner),
                 'statement', f'{m[1]} does not continue at its resume address')
            found[va] = name
            where[va] = rel, symbol
        if rel.startswith('bands/'):
            statements = CALL.findall(text)
            need(text.count('\nreturn call(') == len(statements), 'statement', f'{rel} has an unlisted guest call')
            for site, owner, target, resume in statements:
                need(site not in calls, 'edge-forged', f'{site} called twice')
                calls[site] = int(target, 16), int(resume, 16), owner
    lost = services.keys() - found.keys()
    need(not lost, 'service-missing', f'no active statement at {[hex(v) for v in sorted(lost)][:4]}')
    want = {hex(site): (target, resume, owner) for site, target, resume, owner in edges}
    need(calls == want, 'edge-missing', 'active guest calls differ from the edge table')
    return where


def linked_values(image, linkmap, services, ordinals, where, edges, blocks):
    """Decode call immediates, edge records and block pointers from the linked file."""
    pe = PE(image)

    def symbol(name):
        rows = set(re.findall(rf'^([0-9a-f]{{8}}) [0-9a-f]{{8}} +\d+ +whole::{name}$', linkmap, re.M))
        need(len(rows) == 1, 'link', f'no unique whole::{name}')
        return int(rows.pop(), 16)

    callee = symbol(r'local_call\([^\n]*\)')
    functions = {int(rva, 16): name for rva, name in
                 re.findall(r'^([0-9a-f]{8}) [0-9a-f]{8} +\d+ +whole::((?:fn|part|orphan)_[0-9a-f]{8})\(', linkmap, re.M)}
    addresses = sorted(functions)
    start, text = pe.text()
    seen = {}
    for m in re.finditer(rb'(?=\xe8(.{4}))', text, re.S):
        at = m.start()
        if start + at + 5 + int.from_bytes(m[1], 'little', signed=True) != callee:
            continue
        # Clang -O0, Win64: MOV EDX,pc; MOV R8D,service (or XOR R8D,R8D); CALL local_call.
        if text[at - 6:at - 4] == b'\x41\xb8' and text[at - 11:at - 10] == b'\xba':
            pc, service = int.from_bytes(text[at - 10:at - 6], 'little'), int.from_bytes(text[at - 4:at], 'little')
        elif text[at - 3:at] == b'\x45\x31\xc0' and text[at - 8:at - 7] == b'\xba':
            pc, service = int.from_bytes(text[at - 7:at - 3], 'little'), 0
        else:
            raise Reject('linked-service', f'undecoded local_call at RVA {start + at:#x}')
        index = bisect_right(addresses, start + at) - 1
        need(pc in services and pc not in seen, 'linked-service', f'unexpected service call for {pc:#x}')
        need(service == ordinals[services[pc][0]], 'linked-service', f'{pc:#x} passes service {service}')
        need(index >= 0 and functions[addresses[index]] == where[pc][1], 'linked-service', f'{pc:#x} is in another block')
        seen[pc] = service
    need(seen.keys() == services.keys(), 'linked-service', 'a service call is absent from the linked file')
    data = pe.raw(symbol('edges'), EDGE_RECORD.size * len(edges))
    for (site, (target, resume, frame)), record in zip(edges.items(), EDGE_RECORD.iter_unpack(data)):
        action, locals_, back, partner = frame or (None, 0, 0, 0)
        need(record == (site, target, resume, ACTIONS[action], locals_, back, partner), 'linked-edge', f'{site:#x} {record}')
    data = pe.raw(symbol('blocks'), BLOCK_RECORD.size * len(blocks))
    for (lo, hi, owner, name), record in zip(blocks, BLOCK_RECORD.iter_unpack(data)):
        need(record[:3] == (lo, hi, owner) and functions.get(record[3] - pe.base) == name, 'linked-block', f'{lo:#x}')
    return dict(service_calls=len(seen), edges=len(edges), typed_edges=sum(e[2] is not None for e in edges.values()),
                blocks=len(blocks), sha256=hashlib.sha256(image).hexdigest())


def check(e):
    need(hashlib.sha256(e.client).hexdigest() == e.client_sha256, 'image', 'client differs from its pin')
    pe, functions = PE(e.client), bodies(e.functions)
    ordinals = declarations(e.service_hpp, e.service_cpp)
    files = active_sources(e.sources, e.cmake)
    need(not e.headers, 'cmake', f'{e.headers[:2]} can shadow a runtime header')
    services, edges, typed, unhandled = derive(pe, e.sites, functions, e.denied, ordinals)
    rows = ['va\tservice\timport'] + [f'{va:#x}\t{s}\t{name}' for va, (s, name, *_) in services.items()]
    listed = e.effects.splitlines()
    if listed != rows:
        extra = sorted(set(listed) ^ set(rows))
        raise Reject('service-ledger', f'services.tsv differs: {extra[:2]}')
    need('program.cpp' in files, 'cmake', 'edge table is not compiled')
    blocks, table = program_tables(e.source('program.cpp'), edges, typed)
    where = bind_statements(files, e.source, services, edges, blocks)
    roots = ninja_sources(e.ninja, files) if e.ninja is not None else None
    report = dict(ok=True, services=len(services), by_service=dict(sorted(Counter(s for s, *_ in services.values()).items())),
                  not_services=unhandled, active_sources=len(files), service_sources=len({r for r, _ in where.values()}), edges=len(table),
                  typed_edges=len(typed), build_roots=roots, linked=None)
    if e.linked is not None:
        report['linked'] = linked_values(e.linked, e.linkmap, services, ordinals, where, table, blocks)
    return report


def main():
    cli = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    cli.add_argument('--client', type=Path, required=True, help='pinned client image, read as data')
    cli.add_argument('--generated', type=Path, required=True)
    cli.add_argument('--lift', type=Path, required=True, help='directory holding CMakeLists.txt and whole/')
    cli.add_argument('--policy', type=Path, help='checkpoints.tsv; its gated sites may never become services')
    cli.add_argument('--build', type=Path, help='also check build.ninja, the linked file and its map')
    a = cli.parse_args()

    def text(path):
        return path.read_text(encoding='utf-8')

    try:
        denied = set()
        if a.policy:
            head, *rows = (line.split('\t') for line in text(a.policy).splitlines())
            rows = [dict(zip(head, r)) for r in rows]
            denied = {int(r['primary_va'], 16) for r in rows
                      if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
        build = a.build and dict(ninja=text(a.build / 'build.ninja'), linked=(a.build / 'skyrace-offline.exe').read_bytes(),
                                 linkmap=text(a.build / 'skyrace-offline.map'))
        with (a.generated / 'sites.tsv').open(encoding='ascii') as sites:
            report = check(Evidence(
                a.client.read_bytes(), sites, text(a.generated / 'functions.tsv'), text(a.generated / 'services.tsv'),
                text(a.generated / 'sources.cmake'), text(a.lift / 'CMakeLists.txt'), lambda rel: text(a.generated / rel),
                text(a.lift / 'whole/service.hpp'), text(a.lift / 'whole/service.cpp'), denied,
                [str(p) for p in a.generated.rglob('*.h*')], **(build or {})))
    except (Reject, OSError, ValueError, KeyError, IndexError, struct.error) as why:
        report = dict(ok=False, error=f'{type(why).__name__}: {why}')
    report['scope'] = 'Static identity and binding only; not runtime behavior or service semantics.'
    print(json.dumps(report, indent=2))
    return 0 if report['ok'] else 1


if __name__ == '__main__':
    sys.exit(main())
