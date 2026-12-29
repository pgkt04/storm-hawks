"""Read-only x86 scalar call binding and Win64 linked-immediate check.

No selection = inventory only. A pinned selection is a preflight, not permission
or proof of reachability. --post requires the active build and source roots.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct
from typing import NamedTuple


W25 = 'runs/sho-allocation-sites-913311e'
EXPORT = 'runs/sho-script-owners-913311e/export'
INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
FUNCTIONS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
BASE, THUNK = 0x400000, 0x69521e
IMPORTS = {
    'limits_max': (0x8a4284, 'MSVCP80.dll!?max@?$numeric_limits@M@std@@SAMXZ'),
    'limits_epsilon': (0x8a42c8, 'MSVCP80.dll!?epsilon@?$numeric_limits@M@std@@SAMXZ'),
    'ceil_value': (0x8a45ac, 'MSVCR80.dll!ceil'),
    'floor_value': (0x8a45f8, 'MSVCR80.dll!floor'),
}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
IMPORT_LABELS = frozenset(key for _, key in IMPORTS.values())
# Independent matching proposals, not authority. NumericGate's negative screen
# and the externally sealed strict subset remain separate obligations.
PROPOSALS = {
    (0x4312f0, 0x4ad0de, 0x4d278b, 0x508d5c, 0x6c7a2f):
        '2919cc941f6639f52f6bc1937f22fcf00871cf7cf83f0ac3c0aaecbfdf2b0e55',
    (0x598b77, 0x598b81, 0x59ebba, 0x82058a, 0x824b75, 0x898cb1, 0x898cba):
        'e6054209f9a086ac7c5c305fa56916634f847cc9b0886e55d76be2b12d7d337f',
}
# NumericGate's W25 intersection. A successor can only narrow the selection.
REVIEWED = (0x4ad0de, 0x508d5c, 0x598b77, 0x598b81, 0x59ebba, 0x82058a, 0x824b75)
REVIEWED_SHA = 'a12a3568a4d15535e82b725ae31365e1ca1b9a4f34c2281505e0462b017d2ab1'
BLOCKS = b'static constinit const Block blocks[] = {\n'
BLOCK = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},')
NEAR = re.compile(rb'(?=\xe8(.{4}))', re.S)
GAPS = {(0x5823e8, 0x582c60): (0x5824f3, 0x582511), (0x7a34db, 0x7a3720): (0x7a3560, 0x7a3600)}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    require(digest(raw) == expected, f'unsealed input: {path}')
    return raw


def compact(value):
    return json.dumps(value, separators=(',', ':')).encode('ascii')


class Call(NamedTuple):
    pc: int
    owner: int
    resume: int
    target: str
    slot: int
    service: str

    @property
    def size(self):
        return self.resume - self.pc

    @property
    def reason(self):
        return 'call-thunk' if self.target else 'import:' + IMPORTS[self.service][1]

    def row(self):
        return f'{self.pc:#x}\t{self.owner:#x}\t{self.resume:#x}\t{self.target}\t{self.slot:#x}\t{self.service}\n'.encode()

    def site(self, active=False):
        kind, reason = ('service', '') if active else ('stop', self.reason)
        home = hex(self.owner) if self.owner else ''
        return (f'{self.pc:#x}\t{self.size}\t{self.size-2}\t{home}\tCALL\t{kind}\t{self.target}\t{reason}\n').encode()

    def operands(self):
        # Compare serialized nodes only. Never evaluate any guest operation.
        sp, temp = ['register', 16, 4], ['unique', 388864, 4]
        push = [['INT_SUB', sp, [sp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], sp, ['const', self.resume, 4]]]]
        if self.target:
            return [*push, ['CALL', None, [['ram', THUNK, 4]]]]
        return [['COPY', temp, [['ram', self.slot, 4]]], *push, ['CALLIND', None, [temp]]]

    def source(self, active=False):
        prefix = f'case {self.pc:#x}:\n// guest {self.pc:#x} size={self.size} ops={self.size-2} kind='
        if active:
            return (prefix + f'service\nlocal_call(m,{self.pc:#x},Service::{self.service});\n').encode()
        return (prefix + f'stop\nreturn stop({self.pc:#x},"CALL","{self.reason}"); // ').encode() + compact(self.operands()) + b'\n'


def proof_ceiling(calls):
    candidates = {}
    for pcs, pin in PROPOSALS.items():
        require(digest(HEADER + b''.join(calls[pc].row() for pc in pcs)) == pin, 'paired proposal mismatch')
        candidates.update((pc, calls[pc]) for pc in pcs)
    reviewed = {pc: candidates[pc] for pc in REVIEWED}
    require(digest(HEADER + b''.join(c.row() for c in reviewed.values())) == REVIEWED_SHA, 'role ceiling mismatch')
    return reviewed


def selection(raw, calls, denied):
    require(raw.startswith(HEADER), 'approval header')
    exact = {call.row(): call for call in calls.values() if call.owner}
    chosen = {}
    previous = 0
    for row in raw[len(HEADER):].splitlines(keepends=True):
        require(row in exact, f'unbound or noncanonical approval: {row[:100]!r}')
        call = exact[row]
        require(call.pc > previous, 'duplicate or unsorted approval')
        require(not denied.intersection(range(call.pc, call.resume + 1)), f'{call.pc:#x}: policy veto')
        previous = call.pc
        chosen[call.pc] = call
    return chosen


class Image:
    """Only file-backed bytes, with PE32 client and PE32+ linked image kept distinct."""
    def __init__(self, raw, wide):
        head, = struct.unpack_from('<I', raw, 60)
        machine, count, length, magic = struct.unpack_from('<HH12xH2xH', raw, head + 4)
        require(raw[:2] == b'MZ' and raw[head:head+4] == b'PE\0\0' and
                (machine, magic) == ((0x8664, 0x20b) if wide else (0x14c, 0x10b)), 'unexpected PE format')
        opt = head + 24
        self.base, = struct.unpack_from('<Q' if wide else '<I', raw, opt + (24 if wide else 28))
        self.directory = opt + (112 if wide else 96)
        self.raw = raw
        self.sections = {}
        for off in range(opt + length, opt + length + 40 * count, 40):
            name, size, start, stored, pos, flags = struct.unpack_from('<8sIIII12xI', raw, off)
            name = name.rstrip(b'\0')
            end = start + min(size, stored)
            require(name not in self.sections and pos + stored <= len(raw) and
                    all(start >= hi or end <= lo for lo, hi, _ in self.sections.values()), 'ambiguous PE mapping')
            require(not wide or (name == b'.text') == bool(flags & 0x20000000), 'unexpected executable section')
            self.sections[name] = start, end, pos

    def data(self, rva, length):
        for lo, hi, off in self.sections.values():
            if lo <= rva <= rva + length <= hi:
                pos = off + rva - lo
                return self.raw[pos:pos + length]
        raise ValueError(f'unbacked RVA {rva:#x}')

    def text(self):
        lo, hi, _ = self.sections[b'.text']
        return lo, self.data(lo, hi-lo)

    def check_imports(self):
        def string(rva):
            for lo, hi, off in self.sections.values():
                if lo <= rva < hi:
                    start = off + rva - lo
                    end = self.raw.index(0, start, off + hi - lo)
                    return self.raw[start:end].decode('ascii')
            raise ValueError(f'unbacked import name {rva:#x}')

        at, = struct.unpack_from('<I', self.raw, self.directory + 8)
        names = defaultdict(list)
        while any(desc := struct.unpack('<5I', self.data(at, 20))):
            lookup, stamp, _, module, table = desc
            require(lookup and not stamp, 'bound import')
            dll = string(module)
            index = 0
            while value := int.from_bytes(self.data(lookup + index, 4), 'little'):
                require(self.data(table + index, 4) == struct.pack('<I', value), 'IAT differs from ILT')
                if not value >> 31:
                    names[dll + '!' + string(value+2)].append(self.base + table + index)
                index += 4
            at += 20
        for slot, symbol in IMPORTS.values():
            require(names[symbol] == [slot], f'wrong named import {symbol}')


def near_destinations(code, base, target):
    for m in NEAR.finditer(code):
        pc = base + m.start()
        if pc + 5 + int.from_bytes(m[1], 'little', signed=True) == target:
            yield pc


def inventory(image, sites, functions):
    image.check_imports()
    start, code = image.text()
    base = image.base + start
    require(image.base == BASE and base == 0x401000 and base + len(code) == 0x8a37f7, 'client text span')
    raw = dict.fromkeys(near_destinations(code, base, THUNK), 'floor_value')
    require(len(raw) == 106, 'floor E8 census')
    for pc in GAPS[0x5823e8, 0x582c60]:
        del raw[pc]
    for name, (slot, _) in IMPORTS.items():
        word = struct.pack('<I', slot)
        for m in re.finditer(re.escape(word), code):
            addr = base + m.start()
            if (name, addr) in {('ceil_value', 0x7a3561), ('floor_value', 0x7a3601)}:
                require(code[m.start()-1] == 0xa1, 'changed unlisted slot load')
            elif name == 'floor_value':
                require(addr == THUNK + 2 and code[m.start()-2:m.start()] == b'\xff\x25', 'floor FF25')
            else:
                require(code[m.start()-2:m.start()] == b'\xff\x15', f'non-FF15 {name}')
                raw[addr-2] = name
    require(Counter(raw.values()) == dict(floor_value=104, ceil_value=20, limits_max=5, limits_epsilon=2), 'call census')
    require(b'0069521e\tfloor\t1\tDEFAULT\t6\t0069521e-00695223\n' in functions, 'floor thunk export')
    calls = {}
    spans = {int(fields[0], 16): fields[5] for line in functions.splitlines()[1:]
             if (fields := line.split(b'\t'))[2] == b'0'}
    for match in re.finditer(rb'(?m)^(0x[0-9a-f]+)\t[56]\t[34]\t([^\t\n]*)\tCALL\tstop\t', sites):
        pc = int(match[1], 16)
        if pc not in raw:
            continue
        name = raw[pc]
        target = hex(THUNK) if name == 'floor_value' else ''
        owner = int(match[2], 16) if match[2] else 0
        call = Call(pc, owner, pc + (5 if target else 6), target, IMPORTS[name][0], name)
        require(sites.startswith(call.site(), match.start()), f'{pc:#x}: unexpected W25 stop')
        if owner:
            ranges = [tuple(int(n, 16) for n in r.split(b'-')) for r in spans[owner].split(b';')]
            require(any(a <= pc and call.resume <= b for a, b in ranges), f'{pc:#x}: crosses owned range')
        calls[pc] = call
    require(calls.keys() == raw.keys(), 'a raw call is missing from W25')
    return calls


def check_listing(export, calls):
    path = export / 'indexed/sho.text.jsonl.gz'
    listing = pinned(path, LISTING)
    index = pinned(path.with_suffix('.gz.tsv'), BANDS)
    widths = pinned(path.with_suffix('.gz.widths'), WIDTHS)
    rows = defaultdict(list)
    for c in calls.values():
        rows[c.pc & ~0xffff].append([c.pc, c.size, 'CALL', c.operands()])
    rows[THUNK & ~0xffff].append([THUNK, 6, 'JMP', [['BRANCHIND', None, [['ram', IMPORTS['floor_value'][0], 4]]]]])
    for line in index.splitlines()[1:]:
        band, offset, length, *_, first_width, count = line.split(b'\t')
        wanted = rows.pop(int(band, 16), ())
        if not wanted:
            continue
        at = int(offset)
        data = gzip.decompress(listing[at:at+int(length)])
        require(data.count(b'["space",') == int(count), 'selector count')
        for record in wanted:
            serialized = compact(record) + b'\n'
            pos = data.find(serialized)
            require(pos >= 0 and (not pos or data[pos-1] == 10), f'{record[0]:#x}: export operand mismatch')
            if record[2] == 'CALL':
                selector = int(first_width) + data.count(b'["space",', 0, pos)
                require(widths[selector] == 8, f'{record[0]:#x}: wrong stack store selector')
    require(not rows, 'incomplete listing index')


def dispatch(program):
    body = program.split(BLOCKS)[1].split(b'};\n', 1)[0]
    blocks = []
    for row in body.splitlines():
        m = BLOCK.fullmatch(row)
        require(m, 'malformed block table')
        lo, hi, owner = (int(n, 16) for n in m.groups()[:3])
        require(lo < hi and (not blocks or blocks[-1][1] <= lo), 'block overlap')
        blocks.append((lo, hi, owner, m[4].decode()))
    starts = [r[0] for r in blocks]
    for lo, hi in GAPS:
        i = bisect_right(starts, hi - 1) - 1
        require(i >= 0 and blocks[i][1] <= lo, 'dispatch overlaps a raw operand gap')
    return blocks, starts


def service_names(data):
    lines = data.splitlines(keepends=True)
    require(lines and lines[0] == b'va\tservice\timport\n', 'service ledger header')
    names = {}
    last = 0
    for line in lines[1:]:
        address, name, symbol = line.decode('ascii').split('\t')
        pc = int(address, 16)
        require(pc > last and address == hex(pc) and name not in IMPORTS and line.endswith(b'\n') and
                b'\r' not in line and symbol.rstrip() not in IMPORT_LABELS, 'malformed or numeric baseline service')
        names[pc] = name, symbol
        last = pc
    return names


def exact_changes(before, edits, after, label):
    """Require the whole candidate stream, not just an occurrence of the changed rows."""
    offset = 0
    expected = hashlib.sha256()
    view = memoryview(before)
    for old, new in edits:
        at = before.find(old, offset)
        require(at >= 0, f'{label}: missing original {old[:64]!r}')
        expected.update(view[offset:at])
        expected.update(new)
        offset = at + len(old)
    expected.update(view[offset:])
    require(expected.hexdigest() == digest(after), f'{label}: unapproved difference')


def sites_and_sources(baseline, post, files, sites, calls, selected, blocks, starts):
    def original(rel):
        return pinned(baseline / rel, files[rel])

    effects = service_names(original('services.tsv'))
    require([int(m[1], 16) for m in re.finditer(rb'(?m)^(0x[0-9a-f]+)\t[56]\t[34]\t0x[0-9a-f]+\tCALL\tservice\t', sites)] == list(effects),
            'baseline services do not match active sites')
    grouped = defaultdict(list)
    position = 0
    for pc, call in calls.items():
        at = sites.find(call.site(), position)
        require(at >= 0, f'{pc:#x}: scalar refusal changed')
        position = at + len(call.site())
        lo, hi, home, _ = blocks[bisect_right(starts, pc) - 1]
        require(lo <= pc < call.resume <= hi and home == call.owner, f'{pc:#x}: wrong dispatch owner')
        if pc in selected:
            following = sites[position:sites.index(b'\n', position)].split(b'\t')
            require(following[0] == hex(call.resume).encode() and following[3] == hex(home).encode() and
                    following[5] == b'native', f'{pc:#x}: not an immediate native same-owner resume')
            effects[pc] = call.service, IMPORTS[call.service][1] + '\n'
        grouped[f'bands/{pc & ~0xffff:08x}.cpp'].append(call)
    require(b'\n0x69521e\t6\t1\t0x69521e\tJMP\tstop\t\tindirect-or-local-branch\n' in sites, 'floor thunk not stopped')
    if post:
        exact_changes(sites, ((c.site(), c.site(True)) for c in selected.values()),
                      (post / 'sites.tsv').read_bytes(), 'sites')
        ledger = 'va\tservice\timport\n' + ''.join(f'{pc:#x}\t{name}\t{label}' for pc, (name, label) in sorted(effects.items()))
        require((post / 'services.tsv').read_bytes() == ledger.encode(), 'candidate service ledger')
    for rel in files:
        if not rel.startswith('bands/') or not (post or rel in grouped):
            continue
        require(re.fullmatch(r'bands/[0-9a-f]{4}0000\.cpp', rel), 'band name')
        text = original(rel)
        edits = []
        for c in grouped.pop(rel, ()):
            old = c.source()
            at = text.find(old)
            require(at >= 0 and text.count(old) == 1, f'{c.pc:#x}: missing or repeated scalar stop')
            if c.pc not in selected:
                continue
            _, end, _, symbol = blocks[bisect_right(starts, c.pc) - 1]
            fn = text.rfind(b'\nTransfer ', 0, at)
            start = f'\nTransfer {symbol}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'.encode()
            require(fn >= 0 and text.startswith(start, fn) and text.find(b'\n}\n', fn, at) < 0,
                    f'{c.pc:#x}: inactive case')
            if c.resume == end:
                following = b'default: return stop(pc,"dispatch","unaligned instruction");\n'
                continuation = f'return {{{c.owner:#x},{c.resume:#x}}};\n'.encode()
            else:
                following = f'case {c.resume:#x}:\n'.encode()
                continuation = b''
            require(text.startswith(following, at + len(old)), f'{c.pc:#x}: bad resume')
            edits.append((old, c.source(True) + continuation))
        if post:
            exact_changes(text, edits, (post / rel).read_bytes(), rel)
    require(not grouped, 'missing scalar band')
    return effects


def ordinals(header):
    require('/*' not in header and '\\' not in header and '??/' not in header and '%:' not in header,
            'ambiguous enum source')
    plain = re.sub(r'//[^\n]*', '', header)
    for line in plain.splitlines():
        if '#' in line:
            require(re.fullmatch(r'#(?:pragma once|include ["<][\w./]+[">])', line.strip()), 'conditional enum')
    forms = re.findall(r'(?m)^enum class Service\s*\{([^{}]*)\};', plain)
    require(len(forms) == 1 and 'R"' not in plain, 'need one plain Service enum')
    names = [n.strip() for n in forms[0].strip().removesuffix(',').split(',')]
    require(all(re.fullmatch('[a-z_][a-z0-9_]*', n) for n in names) and len(names) == len(set(names)),
            'explicit, repeated or malformed service ordinal')
    return {name: i for i, name in enumerate(names)}


def graph(text, lift, post, sources):
    paths = re.findall(r'^  "\$\{CMAKE_CURRENT_LIST_DIR\}/([\w./]+\.cpp)"$', sources.decode(), re.M)
    expected = Counter((post / f).resolve().as_posix() for f in paths)
    for stem in ('main', 'program', 'image', 'loader', 'local_input', 'service'):
        expected[(lift / f'whole/{stem}.cpp').resolve().as_posix()] += 1
    rows = re.findall(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj?): \S+ (\S+)[^\n]*\n((?:  [^\n]*\n)*)', text, re.M)
    require(Counter(path.replace('$:', ':') for _, path, _ in rows) == expected, 'inactive or foreign source root')
    includes = {'-I' + p.resolve().as_posix() for p in (lift, lift / 'whole', post)}
    for obj, _, settings in rows:
        flags = re.findall(r'^  FLAGS = (.*)$', settings, re.M)
        inc = re.findall(r'^  INCLUDES = (.*)$', settings, re.M)
        require(len(inc) == len(flags) == 1 and set(inc[0].split()) == includes and '  DEFINES' not in settings and
                not re.search(r'(^| )(-D(?!NDEBUG( |$))|-include|-U)', flags[0]), f'{obj}: preprocessing overrides')
    links = re.findall(r'^build skyrace-offline\.exe: \S+ ([^|\n]*)', text, re.M)
    require(len(links) == 1 and Counter(links[0].split()) == Counter(row[0] for row in rows), 'inactive object')


def linked_calls(code, start, callee, windows, expected, scalar_callers):
    """Clang -O0 Win64 EDX=guest PC, R8D=enum. Require a bounded caller, not nearest label."""
    seen, previous = {}, {}
    for address in near_destinations(code, start, callee):
        at = address - start
        if at >= 11 and code[at-11] == 0xba and code[at-6:at-4] == b'\x41\xb8':
            pc, ordinal = struct.unpack_from('<I2xI', code, at-10)
            setup = address - 11
        elif at >= 8 and code[at-8] == 0xba and code[at-3:at] == b'\x45\x31\xc0':
            pc, = struct.unpack_from('<I', code, at-7)
            ordinal, setup = 0, address - 8
        else:
            raise ValueError(f'unknown local_call operands at RVA {address:#x}')
        require(pc in expected and pc not in seen, f'{pc:#x}: extra physical call')
        wanted, caller = expected[pc]
        require(wanted == ordinal, f'{pc:#x}: wrong Service ordinal {ordinal}')
        require(caller <= setup and address + 5 <= windows[caller], f'{pc:#x}: call outside dispatch function')
        if caller in scalar_callers:
            require(pc > previous.get(caller, 0), f'{pc:#x}: local_call order differs from scalar block')
            previous[caller] = pc
        seen[pc] = address
    require(seen.keys() == expected.keys(), 'missing physical call')
    return seen


def linked(pe, linkmap, effects, enum, blocks, starts):
    symbols = {}
    pattern = (r'^([0-9a-f]{8}) [0-9a-f]{8} +\d+ +whole::('
               r'(?:fn|part|orphan)_[0-9a-f]{8}(?=\()|blocks$|edges$|client$|program\(\)$|'
               r'local_call\(whole::Client&, unsigned int, whole::Service\)$)')
    # LLD repeats identical rows for references from different translation
    # units. Require one address per symbol and one symbol per address.
    for rva, name in re.findall(pattern, linkmap, re.M):
        address = int(rva, 16)
        require(symbols.setdefault(name, address) == address, f'conflicting map symbol {name}')
    require(len(set(symbols.values())) == len(symbols), 'map symbol alias')
    callee = symbols['local_call(whole::Client&, unsigned int, whole::Service)']
    program, client, table = symbols['program()'], symbols['client'], symbols['blocks']
    require(pe.data(program, 8) == b'\x48\x8d\x05' + struct.pack('<i', client - program - 7) + b'\xc3' and
            struct.unpack('<I4xQQQQ', pe.data(client, 40)) ==
            (0x694faa, pe.base + table, len(blocks), pe.base + symbols['edges'], 61385), 'inactive program spans')
    record = struct.Struct('<III4xQ')
    packed = pe.data(table, len(blocks)*record.size)
    for (lo, hi, owner, name), actual in zip(blocks, record.iter_unpack(packed), strict=True):
        require(actual == (lo, hi, owner, pe.base + symbols[name]), f'{lo:#x}: wrong linked dispatch record')
    start, code = pe.text()
    require(all(start <= pc < start + len(code) for pc in (callee, program)), 'callee outside .text')
    # IMAGE_DIRECTORY_ENTRY_EXCEPTION, array of Win64 RUNTIME_FUNCTION records.
    location, size = struct.unpack_from('<II', pe.raw, pe.directory + 24)
    windows = {}
    previous = 0
    for lo, hi, _ in struct.iter_unpack('<III', pe.data(location, size)):
        require(previous <= lo < hi, 'ambiguous Win64 function bounds')
        windows[lo] = hi
        previous = hi
    require(callee in windows, 'unbounded local_call entry')
    expected, scalar_callers = {}, set()
    for pc, (name, _) in effects.items():
        lo, hi, owner, function = blocks[bisect_right(starts, pc) - 1]
        require(lo <= pc < hi and owner, f'{pc:#x}: no owned block')
        expected[pc] = enum[name], symbols[function]
        if name in IMPORTS:
            scalar_callers.add(symbols[function])
    return linked_calls(code, start, callee, windows, expected, scalar_callers)


def verify(a):
    reference = a.root / W25
    export = a.root / EXPORT
    sealed = json.loads(pinned(reference / 'INDEX.json', INDEX))['integrity']
    generated = reference / 'generated'
    manifest_sha = sealed['generated/generated.json']
    reference_files = json.loads(pinned(generated / 'generated.json', manifest_sha))['files']
    image = Image(pinned(a.root / 'Storm Hawks Sky Race/dev/game/sho.exe', CLIENT), False)
    functions = pinned(export / 'functions.tsv', FUNCTIONS)
    policy = pinned(a.root / 'tools/offline/checkpoints.tsv', POLICY)
    denied = {int(r['primary_va'], 16) for r in csv.DictReader(policy.decode().splitlines(), delimiter='\t')
              if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
    original = pinned(generated / 'sites.tsv', SITES)
    calls = inventory(image, original, functions)
    check_listing(export, calls)
    candidates = proof_ceiling(calls)
    approved = selection(pinned(a.approved, a.approved_sha), candidates, denied) if a.approved else {}
    baseline = a.baseline or generated
    if a.baseline:
        sites = pinned(baseline / 'sites.tsv', a.baseline_sha)
        # A sites hash cannot independently bind a changed source catalog.
        manifest = (baseline / 'generated.json').read_bytes()
        require(digest(manifest) == (a.baseline_catalog_sha or manifest_sha),
                'changed successor needs its independent --baseline-catalog-sha seal')
        files = json.loads(manifest)['files']
        require(files['sites.tsv'] == a.baseline_sha, 'successor sites seal')
        require(all(files.get(k) for k in reference_files if k.startswith('bands/')), 'missing baseline band')
        manifest_sha = digest(manifest)
    else:
        files, sites = reference_files, original
    for key in ('sources.cmake', 'gaps.tsv'):
        require(files[key] == reference_files[key], f'changed {key}')
        pinned(baseline / key, files[key])
    program = pinned(generated / 'program.cpp', reference_files['program.cpp'])
    blocks, starts = dispatch(program)
    suffix = program[program.index(b'    return rules;\n}\n'):]
    baseline_program = pinned(baseline / 'program.cpp', files['program.cpp']) if a.baseline else program
    require(baseline_program.endswith(suffix) and baseline_program.count(BLOCKS) == 1, 'changed dispatch or edges')
    effects = sites_and_sources(baseline, a.post, files, sites, calls, approved, blocks, starts)
    if files['services.tsv'] != reference_files['services.tsv']:
        prior = service_names(pinned(generated / 'services.tsv', reference_files['services.tsv']))
        require(all(effects.get(pc) == row for pc, row in prior.items()), 'replaced W25 service')
    report = dict(ok=True, authority='none', mode='preflight' if a.approved else 'inventory', baseline_sha=digest(sites),
                  ceiling_sha=REVIEWED_SHA,
                  generated_sha=manifest_sha, approved_sha=a.approved_sha, approved=len(approved),
                  listed=Counter(c.service for c in calls.values()), orphan=[hex(c.pc) for c in calls.values() if not c.owner],
                  unlisted=[hex(pc) for pcs in GAPS.values() for pc in pcs])
    if a.post:
        sources = pinned(a.post / 'sources.cmake', files['sources.cmake'])
        pinned(a.post / 'gaps.tsv', files['gaps.tsv'])
        pinned(a.post / 'program.cpp', files['program.cpp'])
        for rel in re.findall(r'^  "\$\{CMAKE_CURRENT_LIST_DIR\}/(operations/[a-f0-9]\.cpp|image_data\.cpp)"$', sources.decode(), re.M):
            pinned(a.post / rel, files[rel])
        headers = {'guest_command.hpp', 'observed_header_fields.hpp', 'vfs_bootstrap_catalog.hpp'}
        require({p.relative_to(a.post).as_posix() for p in a.post.rglob('*.h*')} == headers, 'shadow header')
        for name in headers:
            pinned(a.post / name, reference_files[name])
        graph((a.build / 'build.ninja').read_text(encoding='utf-8'), a.lift, a.post, sources)
        enum = ordinals((a.lift / 'whole/service.hpp').read_text(encoding='utf-8'))
        offline = (a.build / 'skyrace-offline.exe').read_bytes()
        linkmap = (a.build / 'skyrace-offline.map').read_bytes()
        physical = linked(Image(offline, True), linkmap.decode('utf-8').replace('\r\n', '\n'), effects, enum, blocks, starts)
        report.update(mode='linked', service_calls=len(physical), linked_sha=digest(offline), map_sha=digest(linkmap),
                      selected={hex(pc): dict(service=c.service, ordinal=enum[c.service], call_rva=hex(physical[pc]),
                                              owner=hex(c.owner), resume=hex(c.resume), slot=hex(c.slot), target=c.target)
                                for pc, c in approved.items()})
    return report


def main(argv=None):
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root', type=Path, default=Path.cwd())
    cli.add_argument('--baseline-catalog-sha', help='independent generated.json SHA-256 required for changed successors')
    for key in ('baseline', 'approved'):
        cli.add_argument('--' + key, type=Path)
        cli.add_argument('--' + key + '-sha')
    for key in ('post', 'lift', 'build'):
        cli.add_argument('--' + key, type=Path)
    a = cli.parse_args(argv)
    if (a.baseline is None) != (a.baseline_sha is None) or (a.approved is None) != (a.approved_sha is None):
        cli.error('paths and external SHA-256 pins must be paired')
    if a.baseline_catalog_sha and not a.baseline:
        cli.error('--baseline-catalog-sha requires --baseline')
    if any((a.post, a.lift, a.build)) and not all((a.post, a.lift, a.build, a.approved)):
        cli.error('linked check needs --post, --lift, --build and pinned --approved')
    try:
        report = verify(a)
    except (OSError, ValueError, KeyError, IndexError, TypeError, struct.error, EOFError) as error:
        report = dict(ok=False, error=str(error))
    print(json.dumps(report, sort_keys=True))
    return 0 if report['ok'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
