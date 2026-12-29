"""Validate the sealed string-import register bindings of a generated client.

Static data check, Python 3.12 standard library only; it imports, compiles and runs none of its inputs.
The reviewed rows are re-derived from client bytes and listing P-Code, then compared with
sites.tsv, the emitted C++ statements, the runtime guards and, unless --source-only, the linked image.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
GRANTS = 'f6f424a0fd259d54928d6966b61d792d5e57944814e31818f8ebac72dae1c5cb'
WINDOW_GRANTS = '0248174e09b6efc488ee1da0fdde7c4aff9d6b7cd415d00e30f9d0cdb972bf55'
WINDOW_PATH = 'runs/sho-window-contracts-913311e/output/CharFlow/grants.tsv'
APP_NAME = 'MSVCR80.dll!strchr'
APP_OWNER, APP_LOAD, APP_USE, APP_SLOT = 0x623e00, 0x623e3e, 0x623e4f, 0x8a46b0
# Inclusive ranges. Pin every typed operand and every original byte independently
# from the generator-side joined selector witness. No attach, helper, or callback
# authority: these are origins of existing App bind/use rows, not new rows.
ALT_EVIDENCE = (
    (0x4015f3, 0x401615, 0x4014b0, '1380f739d14f8c2cfb33b2052f642a33a5f6710af300db4dbf31d84b2b57bae6',
     '18f9c1b2444278c88695d035d90036f0337a7791876f7dc38e0e53a0dc7ea858'),
    (0x42f170, 0x42f1aa, 0x42f170, '0998db1e98f51bc66ec6dd0e187a27aa21379fe6e07abe36cc39828c95d42049',
     'd108a0c614db57379e8f43dfd5be1c80c316e36353644a460565c6e558dca9fe'),
    (0x6233b0, 0x623416, 0x6233b0, 'a85b5d02aa9410e2099a72b30e1b7cc04f75e54f850a409e93ac068dc97490ec',
     'ae6a8686105f3fcbcee83693ae08850f954743e937da91c2aa5af367037df166'),
)
GRANT_FIELDS = 'pc\trole\towner\tload\tslot\treg_offset\timport\tsize\tbytes'
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
CDECL = {'MSVCR80.dll!strtok': ('string_token', 2), 'MSVCR80.dll!memmove': ('memory_move', 3),
         APP_NAME: ('string_search', 2)}
NONVOLATILE = {12, 20, 24, 28}
ESP, FOUR, RAM = ['register', 16, 4], ['const', 4, 4], ['space', 'ram', 0]
CONTROL = {'BRANCH', 'CBRANCH', 'BRANCHIND', 'CALL', 'CALLIND', 'CALLOTHER', 'RETURN'}
BLOCK = re.compile(r'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},$', re.M)
FUNCTION = re.compile(r'Transfer (\w+)\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n')
SOURCE = re.compile(r'  "\$\{CMAKE_CURRENT_LIST_DIR\}/([\w/.]+)"')
TOKENS = re.compile(r'\btext_calls\b|\bImportDefinition\b|\bretire_import\b|\bholds_import\b|\b(?:clears_)?opaque\b|'
                    r'\b(?:approved_service|app_strchr|bounded_strchr|string_search|check_app_strchr_bind)\b|\b(?:bind|invoke)\s*\(')
INCLUDE = '#include "text_calls.hpp"\n'

# Comment- and whitespace-insensitive text of the reviewed runtime side. Each fragment occurs once.
TEXT_CALLS = '''#pragma once
#include "app_strchr.hpp"
namespace whole::text_calls {
using Definition = pcode::integer::ImportDefinition;
inline constexpr Definition slash{0x623e00, 0x623e3e, 0x8a46b0, 12};
struct Use { Definition definition; u32 call_pc; };
inline Service approved_service(u32 slot, u32 pc) {
    switch (slot) {
    case 0x008a46bc: return Service::string_token;
    case 0x008a4590: return Service::memory_move;
    default: throw Blocked{pc, "import", "not an approved string import slot"};
    }
}
inline void bind(Client& m, u32 owner, u32 pc, const Definition& def) {
    if (!owner || owner != def.owner || pc != def.load_pc ||
        ((owner == slash.owner || pc == slash.load_pc) && def != slash))
        throw Blocked{pc, "MOV", "mismatched string import definition"};
    if (def == slash) check_app_strchr_bind(m, pc);
    else (void)approved_service(def.slot, pc);
    Step step(m, pc, 6);
    step.retire_import(def);
}
void invoke(Client& m, u32 owner, u32 pc, const Use& use);
}'''
GUARDS = {
    'whole/service.cpp': ['''void text_calls::invoke(Client& m, u32 owner, u32 pc, const Use& use) {
    constexpr u8 length = 2;
    const auto& def = use.definition;
    Step step(m, pc, length);
    if (!pc || pc > UINT32_MAX - length || pc != use.call_pc || owner != def.owner ||
        (pc >= 0x623e00 && pc < 0x624125 && !(def == slash && pc == 0x623e4f)) ||
        !step.holds_import(def))
        throw Blocked{pc, "CALL", "missing or mismatched string import definition"};
    const auto service = def == slash && pc == 0x623e4f ? Service::string_search : approved_service(def.slot, pc);
    local_call_body(m, step, {pc, length, Site::whole_instruction}, service);
}''', '''case Service::string_search:
        app_strchr(m, frame);
        break;'''],
    'whole/program.cpp': ['''if (const auto sealed = machine.opaque_owner(); sealed && block.owner != sealed)
        return stop(request.pc, "dispatch", "opaque register crossed its defining owner");
    return block.execute(machine, request.pc);'''],
    'integer/machine.hpp': [
        '''struct ImportDefinition {
    u32 owner{}, load_pc{}, slot{};
    unsigned reg_offset{};''',
        '''return owner && load_pc && load_pc <= UINT32_MAX - 6 && slot && slot % 4 == 0 &&
               (reg_offset == 12 || reg_offset == 20 || reg_offset == 24 || reg_offset == 28);''',
        'return owner && off < reg_offset + 4 && reg_offset < off + size;',
        'if (!clears_opaque && machine.opaque.overlaps(off, size)) throw Fault{Stop::unsupported, site.va};',
        '''if (!clears_opaque && machine.opaque.overlaps(off, size)) {
            if (size != 4 || off != machine.opaque.reg_offset) throw Fault{Stop::unsupported, site.va};
            clears_opaque = true;''',
        '''void retire_import(ImportDefinition def) {
        if (!def.valid() || site.va != def.load_pc || site.length != 6 ||
            (machine.opaque.owner && (machine.opaque.owner != def.owner || machine.opaque.reg_offset != def.reg_offset)))
            throw Fault{Stop::unsupported, site.va};
        put(def.reg_offset, 4, 0);
        retire();
        machine.opaque = def;
    }''',
        '''bool holds_import(const ImportDefinition& def) const noexcept {
        if (clears_opaque || !def.valid() || machine.opaque != def) return false;
        for (unsigned i = 0; i < 4; ++i) if (next.gpr[def.reg_offset + i] != 0) return false;
        return true;
    }''',
        'if (clears_opaque) machine.opaque = {};',
        '''Transfer call(u32 owner, u32 target, u32 resume) {
        if (machine.opaque.owner) throw Fault{Stop::unsupported, site.va};''',
        '''Transfer ret(unsigned cleanup, CallPolicy<shadow_depth>::ReturnHold release = {}) {
        if (machine.opaque.owner) throw Fault{Stop::unsupported, site.va};'''],
}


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
        head = struct.unpack_from('<I', data, 0x3c)[0]
        need(data[:2] == b'MZ' and data[head:head + 4] == b'PE\0\0', 'image', 'not a PE file')
        count, optional = struct.unpack_from('<H12xH', data, head + 6)
        magic = struct.unpack_from('<H', data, head + 24)[0]
        need(magic in (0x10b, 0x20b), 'image', 'unknown optional header')
        wide = magic == 0x20b
        self.base = struct.unpack_from('<Q' if wide else '<I', data, head + 24 + (24 if wide else 28))[0]
        self.directory = struct.unpack_from('<I', data, head + 24 + (112 if wide else 96) + 8)[0]
        self.sections = [(data[at:at + 8].rstrip(b'\0'), *struct.unpack_from('<4I', data, at + 8))
                         for at in range(head + 24 + optional, head + 24 + optional + 40 * count, 40)]

    def raw(self, rva, size):
        for _, virtual, start, stored, offset in self.sections:
            if start <= rva and rva + size <= start + min(virtual, stored):
                return self.data[offset + rva - start:offset + rva - start + size]
        raise Reject('image', f'RVA {rva:#x} is not backed by {size} file bytes')

    def text(self):
        found = [s for s in self.sections if s[0] == b'.text']
        need(len(found) == 1, 'image', 'no unique .text')
        _, virtual, start, stored, offset = found[0]
        return start, self.data[offset:offset + min(virtual, stored)]

    def string(self, rva):
        out = bytearray()
        while (c := self.raw(rva + len(out), 1)) != b'\0':
            out += c
        return out.decode('ascii')

    def imports(self):
        """IAT slot VA -> 'module!name' for the named imports of a 32-bit image."""
        slots, at = {}, self.directory
        while any(entry := struct.unpack('<5I', self.raw(at, 20))):
            lookup, stamp, _, module, table = entry
            need(lookup and not stamp, 'image', 'bound import descriptor')
            index = 0
            while value := int.from_bytes(self.raw(lookup + index, 4), 'little'):
                need(int.from_bytes(self.raw(table + index, 4), 'little') == value, 'image', 'IAT differs from its lookup table')
                if not value >> 31:
                    slots[self.base + table + index] = self.string(module) + '!' + self.string(value + 2)
                index += 4
            at += 20
        return slots


@dataclass
class Evidence:
    code: object              # (va, size) -> client bytes
    imports: dict             # slot VA -> 'module!name'
    grants: str
    functions: str
    listing: object           # list of (lo, hi inclusive) -> rows [pc, size, form, ops]
    denied: set
    sites: str
    services: str
    kinds: dict               # program.json "kinds"
    cmake: str                # generated sources.cmake
    source: object            # generated relative path -> C++ text
    runtime: object           # path relative to tools/lift -> C++ text
    linked: tuple | None = None    # (.text RVA, .text bytes, map text)


@dataclass(frozen=True)
class Row:
    pc: int
    role: str
    owner: int
    load: int
    slot: int
    reg: int
    name: str
    size: int
    code: str

    @property
    def definition(self):
        return f'text_calls::Definition{{{self.owner:#x},{self.load:#x},{self.slot:#x},{self.reg}}}'

    @property
    def statement(self):
        head = f'text_calls::{self.role}(m,{self.owner:#x},{self.pc:#x},'
        return head + (self.definition if self.role == 'bind' else f'text_calls::Use{{{self.definition},{self.pc:#x}}}') + ');'

    @property
    def words(self):
        """Aggregate argument in memory order."""
        words = [self.owner, self.load, self.slot, self.reg]
        return words if self.role == 'bind' else words + [self.pc]


def overlaps(node, reg):
    return node is not None and node[0] == 'register' and node[1] < reg + 4 and node[1] + node[2] > reg


def table(e):
    lines = e.grants.splitlines()
    need(lines and lines[0] == GRANT_FIELDS, 'grant', 'unexpected header')
    rows = {}
    for line in lines[1:]:
        pc, role, owner, load, slot, reg, name, size, code = line.split('\t')
        row = Row(int(pc, 16), role, int(owner, 16), int(load, 16), int(slot, 16), int(reg), name, int(size), code)
        need(row.pc not in rows, 'grant', f'{pc} repeated')
        rows[row.pc] = row
    for row in rows.values():
        raw = bytes.fromhex(row.code)
        need(len(raw) == row.size and e.code(row.pc, row.size) == raw, 'bytes', f'{row.pc:#x} differs from the client')
        need(row.reg in NONVOLATILE and row.name in CDECL and e.imports.get(row.slot) == row.name,
             'import', f'{row.pc:#x} slot {row.slot:#x} is not {row.name}')
        need(row.pc not in e.denied, 'policy', f'{row.pc:#x} is an offline checkpoint')
        if row.role == 'bind':
            need(row.pc == row.load and raw == bytes((0x8b, 5 | row.reg // 4 << 3)) + struct.pack('<I', row.slot),
                 'encoding', f'{row.pc:#x} is not MOV r32,[slot]')
        else:
            need(row.role == 'invoke' and raw == bytes((0xff, 0xd0 | row.reg // 4)), 'encoding', f'{row.pc:#x} is not CALL r32')
            home = rows.get(row.load)
            need(home and home.role == 'bind' and (home.owner, home.slot, home.reg, home.name) ==
                 (row.owner, row.slot, row.reg, row.name), 'grant', f'{row.pc:#x} has no matching definition')
    window = [r for r in rows.values() if r.name == APP_NAME]
    if window:
        need({(r.pc, r.role, r.owner, r.load, r.slot, r.reg) for r in window} ==
             {(APP_LOAD, 'bind', APP_OWNER, APP_LOAD, APP_SLOT, 12), (APP_USE, 'invoke', APP_OWNER, APP_LOAD, APP_SLOT, 12)},
             'grant', 'unreviewed strchr binding or use')
    need(Counter(r.role for r in rows.values() if r.name != APP_NAME) == {'bind': 2, 'invoke': 4} and
         {r.load for r in rows.values() if r.role == 'invoke'} == {r.pc for r in rows.values() if r.role == 'bind'},
         'grant', 'unexpected definition/use set')
    return rows


def ranges(text):
    bodies = {}
    for r in csv.DictReader(io.StringIO(text), delimiter='\t'):
        spans = [tuple(int(v, 16) for v in part.split('-')) for part in r['inclusive_ranges'].split(';')]
        bodies[int(r['entry_va'], 16)] = r['thunk'] == '1', spans
    return bodies


def site_rows(e, rows, bodies):
    """All bind/invoke rows are the reviewed ones; every other computed string use still stops."""
    lines = e.sites.splitlines()
    need(lines and lines[0] == SITES, 'sites', 'unexpected header')
    seen, kinds, incoming = {}, Counter(), defaultdict(set)
    owners = {r.owner for r in rows.values()}
    local = {owner: {} for owner in owners}
    interior = [(a, b, owner) for owner in owners for a, b in bodies[owner][1]]
    # Both arms, the loop and its kill, and the original permitted parent. Pin the
    # generated kinds as well as operands: a stopped constructor is not a return.
    window = hashlib.sha256() if APP_USE in rows else None
    alternate = hashlib.sha256() if window is not None else None
    ancestors = []
    end = 0
    for line in lines[1:]:
        address, size, ops, owner, form, kind, target, reason = line.split('\t')
        va, size = int(address, 16), int(size)
        need(va >= end, 'sites', f'{address} overlaps or repeats')
        end = va + size
        if window is not None and (APP_OWNER <= va <= 0x623f11 or 0x88f100 <= va <= 0x88f124):
            window.update((line + '\n').encode('ascii'))
        if alternate is not None and (0x42f170 <= va < 0x42f1ab or 0x6233b0 <= va < 0x623417):
            alternate.update((line + '\n').encode('ascii'))
        kinds[kind] += 1
        home = int(owner, 16) if owner else 0
        if home in owners:
            local[home][va] = size, kind
        if target:
            goal = int(target, 16)
            if alternate is not None and goal in (0x4014b0, 0x42f170):
                ancestors.append((va, home, goal, size, form, kind))
            if alternate is not None and (0x42f170 < goal < 0x42f1ab or 0x6233b0 < goal < 0x623417 or
                                          APP_OWNER < goal < 0x623e56):
                need((va, home, goal, kind) == (0x6233db, 0x6233b0, 0x623402, 'branch'),
                     'app-window', 'transfer bypasses an alternate producer or helper tail')
            for a, b, inside in interior:
                if a <= goal <= b and home != inside:
                    incoming[inside].add(goal)
        row = rows.get(va)
        if row:
            want = [row.size, '1' if row.role == 'bind' else '4', hex(row.owner), 'MOV' if row.role == 'bind' else 'CALL',
                    row.role, '', '']
            need([size, ops, owner, form, kind, target, reason] == want, 'site-row', f'{address}: {line!r}')
            seen[va] = kind
            continue
        need(kind not in ('bind', 'invoke'), 'new-authority', f'{address} is {kind} without a grant')
        if form == 'CALL' and size == 2:
            need(kind == 'stop' and reason, 'new-authority', f'register or short memory call {address} is {kind}')
        elif form == 'CALL' and size == 6 and kind != 'stop':
            need(e.code(va, size) != b'\xff\x15' + struct.pack('<I', APP_SLOT), 'new-authority',
                 f'direct strchr call {address} is {kind}')
        elif form == 'MOV' and size in (5, 6) and kind != 'stop':
            raw = e.code(va, size)
            if (raw[0] == 0xa1 and size == 5 or raw[0] == 0x8b and raw[1] & 0xc7 == 5) and \
                    e.imports.get(int.from_bytes(raw[-4:], 'little')) in CDECL:
                raise Reject('new-authority', f'string slot load {address} is {kind}')
    need(seen.keys() == rows.keys(), 'site-row', f'missing {[hex(v) for v in sorted(rows.keys() - seen.keys())]}')
    if alternate is not None:
        need(ancestors == [(0x401611, 0x4014b0, 0x42f170, 5, 'CALL', 'call'),
                           (0x694e24, 0x694ce9, 0x4014b0, 5, 'CALL', 'call')],
             'app-window', 'alternate ordinary ancestor edges differ')
        need(alternate.hexdigest() == '6584851f71bbcbe5dfbd8c59693a1b6a4e35fe65e54227165957e0424056d4f3',
             'app-window', 'alternate caller/helper kinds, targets or resumes differ')
    if window is not None:
        need(window.hexdigest() == 'c12c55ec503ca0ab56065437e30d9d43316836a5fd87d12be0c37c145fc97206',
             'app-window', 'caller or live interval differs from its reviewed kinds/targets/stops')
    need({k: v for k, v in e.kinds.items() if v} == dict(kinds), 'kinds', 'program.json kind totals differ from sites.tsv')
    services = e.services.splitlines()
    need(services and services[0] == 'va\tservice\timport', 'services', 'unexpected header')
    listed = {int(line.split('\t')[0], 16) for line in services[1:]}
    need(not listed & rows.keys(), 'services', 'a register binding is listed as a direct service')
    need(len(listed) == len(services) - 1 == kinds['service'], 'services', 'service ledger differs from kind=service')
    return local, incoming


def flow(e, rows, bodies, local, incoming):
    """Backward proof: every path into a use starts at its load, in terms of the emitted transfers."""
    proof = {}
    for owner in sorted({r.owner for r in rows.values()}):
        thunk, spans = bodies[owner]
        need(not thunk, 'owner', f'{owner:#x} is a thunk')
        code = {pc: (size, form, ops) for pc, size, form, ops in e.listing(spans)}
        need({pc: v[0] for pc, v in code.items()} == {pc: v[0] for pc, v in local[owner].items()},
             'listing', f'{owner:#x} listing and sites differ')
        need(sum(v[0] for v in code.values()) == sum(b - a + 1 for a, b in spans), 'listing', f'{owner:#x} is incomplete')
        preds = defaultdict(set)
        for pc, (size, _, ops) in code.items():
            falls = True
            for op, _, inputs in ops:
                need(op != 'BRANCHIND', 'flow', f'indirect jump at {pc:#x}')
                if op in ('BRANCH', 'CBRANCH') and inputs[0][0] == 'ram':
                    preds[inputs[0][1]].add(pc)
            if ops and ops[-1][0] in ('BRANCH', 'RETURN'):
                falls = False
            if falls:
                preds[pc + size].add(pc)
        entries = {owner, *incoming[owner]}
        for row in (r for r in rows.values() if r.owner == owner):
            size, form, ops = code.get(row.pc, (0, '', []))
            whole = ['register', row.reg, 4]
            need(row.pc + size in code, 'owner', f'{row.pc:#x} has no same-owner resume')
            if row.role == 'bind':
                need(form == 'MOV' and ops == [['COPY', whole, [['ram', row.slot, 4]]]], 'pcode', f'{row.pc:#x} load')
                continue
            tmp = ops[0][1] if ops else None
            need(form == 'CALL' and tmp and tmp[0] == 'unique' and tmp[2] == 4 and ops == [
                ['COPY', tmp, [whole]], ['INT_SUB', ESP, [ESP, FOUR]],
                ['STORE', None, [RAM, ESP, ['const', row.pc + 2, 4]]], ['CALLIND', None, [tmp]]], 'pcode', f'{row.pc:#x} call')
            reached, todo, seen = False, [row.pc], {row.pc}
            while todo:
                at = todo.pop()
                need(at not in entries and preds[at], 'flow', f'{row.pc:#x} is reachable from {at:#x} without its load')
                for prev in preds[at]:
                    if prev == row.load:
                        reached = True
                        continue
                    other = rows.get(prev)
                    if not (other and other.role == 'invoke' and other.load == row.load):
                        need(not any(overlaps(v, row.reg) for _, out, inputs in code[prev][2] for v in [out, *inputs]),
                             'flow', f'{prev:#x} touches the bound register before {row.pc:#x}')
                        if code[prev][2] and any(op[0] in ('CALL', 'CALLIND', 'CALLOTHER') for op in code[prev][2]):
                            need(local[owner][prev][1] == 'service', 'flow', f'{prev:#x} is an unreviewed call before {row.pc:#x}')
                    if prev not in seen:
                        seen.add(prev)
                        todo.append(prev)
            need(reached, 'flow', f'{row.pc:#x} never sees its load')
            if row.name == APP_NAME:
                # The checked tuple selects only the reviewed parents. The hash includes
                # each instruction boundary, opcode and every typed input/output.
                def serial(seq):
                    return digest(json.dumps(seq, separators=(',', ':')).encode('ascii'))
                parent = bodies.get(0x88f100)
                # One listing scan, including the retained W20 parent.
                witnesses = e.listing([(0x88f100, 0x88f124), *((lo, hi) for lo, hi, *_ in ALT_EVIDENCE)])
                for lo, hi, who, ir_hash, byte_hash in ALT_EVIDENCE:
                    homes = [(owner_va, thunk, a, b) for owner_va, (thunk, ranges_) in bodies.items()
                             for a, b in ranges_ if a <= hi and lo <= b]
                    need(len(homes) == 1 and homes[0][:2] == (who, False) and homes[0][2] <= lo <= hi <= homes[0][3] and
                         serial([r for r in witnesses if lo <= r[0] <= hi]) == ir_hash and
                         digest(e.code(lo, hi + 1 - lo)) == byte_hash, 'app-flow', f'changed alternate witness {lo:#x}')
                need(e.code(0x8ab010, 7) == b'Device\0', 'app-flow', 'alternate literal or terminator differs')
                need(parent == (False, [(0x88f100, 0x88f124)]) and spans == [(APP_OWNER, 0x624124)] and
                     serial([r for r in witnesses if 0x88f100 <= r[0] <= 0x88f124]) == '78383b7174993ce489ca38b936f092a8f91dc7b07292b7078bc0a0aafa2e29ae' and
                     serial([[p, *v] for p, v in sorted(code.items())]) == '2eb83c91afb8da15eb4dd257d76dff4c7f6d9c74e6ed95fb0cc8acde861763aa' and
                     e.code(0x8a86a8, 11) == b'Device/App\0' and e.code(0x623f00, 2) == b'\xff\xd3' and
                     e.code(0x623f11, 2) == b'\x33\xdb', 'app-flow', 'wrong register, caller, literal, loop or kill')
            count = CDECL[row.name][1]
            proof[hex(row.pc)] = {'path_instructions': len(seen), 'arguments': arguments(row, code, preds, entries, count),
                                  'cleanup': cleanup(row, code, preds, entries, count, e.code)}
    return proof


def arguments(row, code, preds, entries, count):
    found, at = [], row.pc
    while len(found) < count:
        need(at not in entries and len(preds[at]) == 1, 'arguments', f'{row.pc:#x} argument setup joins at {at:#x}')
        prev, = preds[at]
        size, form, ops = code[prev]
        need(prev + size == at and not any(o[0] in CONTROL for o in ops), 'arguments', f'control before {row.pc:#x}')
        if form == 'PUSH':
            need(len(ops) == 3 and ops[0][0] == 'COPY' and ops[1] == ['INT_SUB', ESP, [ESP, FOUR]] and
                 ops[2] == ['STORE', None, [RAM, ESP, ops[0][1]]] and ops[0][1][2] == 4, 'arguments', f'push at {prev:#x}')
            found.append(hex(prev))
        elif row.name == APP_NAME and row.pc == APP_USE and prev in (0x623e47, 0x623e4b):
            # Only these exact disjoint dword spills, after both pushes.
            offset, reg = (0x2c, 28) if prev == 0x623e47 else (0x20, 0)
            addr, value = ['unique', 30208, 4], ['unique', 41728, 4]
            need(not found and (size, form) == (4, 'MOV') and ops == [
                ['INT_ADD', addr, [['const', offset, 4], ESP]], ['COPY', value, [['register', reg, 4]]],
                ['STORE', None, [RAM, addr, value]]], 'arguments', f'unreviewed spill at {prev:#x}')
        else:
            need(not any(overlaps(out, 16) or op == 'STORE' or (out and out[0] == 'ram') for op, out, _ in ops),
                 'arguments', f'stack or memory write at {prev:#x}')
        at = prev
    return found


def cleanup(row, code, preds, entries, count, read):
    at = row.pc + row.size
    while True:
        need(at in code and at not in entries and len(preds[at]) == 1, 'cleanup', f'{row.pc:#x} cleanup joins at {at:#x}')
        size, _, ops = code[at]
        if any(overlaps(out, 16) for _, out, _ in ops):
            need(read(at, size) == bytes((0x83, 0xc4, 4 * count)), 'cleanup', f'{at:#x} does not remove {count} words')
            return hex(at)
        need(not any(o[0] in CONTROL for o in ops), 'cleanup', f'control at {at:#x}')
        at += size


def hidden(text):
    """Constructs that could disable or replace a statement matched as text."""
    return ('/*' in text or '\\\n' in text or '??/' in text or re.search(r'(?<![\w"])(?:u8|[uUL])?R"', text) or
            any(not re.fullmatch(r'#include "[\w.]+"', d.strip()) for d in re.findall(r'^[ \t]*(?:#|%:).*$', text, re.M)))


def statements(e, rows):
    lines = e.cmake.splitlines()
    need(len(lines) > 2 and lines[0] == 'set(WHOLE_SOURCES' and lines[-1] == ')', 'cmake', 'unexpected sources.cmake form')
    found = [SOURCE.fullmatch(line) for line in lines[1:-1]]
    need(all(found), 'cmake', 'malformed source entry')
    files = [m[1] for m in found]
    need(len(set(files)) == len(files) and 'program.cpp' in files, 'cmake', 'duplicate source or no program.cpp')
    blocks = [(int(a, 16), int(b, 16), int(c, 16), name) for a, b, c, name in BLOCK.findall(e.source('program.cpp'))]
    need(blocks and all(a[0] < a[1] <= b[0] for a, b in zip(blocks, blocks[1:])), 'program', 'missing or unsorted blocks')
    starts, where = [b[0] for b in blocks], {}
    for rel in files:
        text = e.source(rel)
        need(not hidden(text), 'statement', f'{rel} can hide or replace statements')
        rest, mine = text, []
        for row in rows.values():
            if rel != f'bands/{row.pc & ~0xffff:08x}.cpp':
                continue
            head = (f'case {row.pc:#x}:\n// guest {row.pc:#x} size={row.size} ops={1 if row.role == "bind" else 4} '
                    f'kind={row.role}\n{row.statement}\n')
            at = text.find('\n' + head) + 1
            need(at and text.count(f'case {row.pc:#x}:') == 1, 'statement', f'{row.pc:#x} lacks its one exact statement')
            after = text[at + len(head):at + len(head) + 80]
            resume = row.pc + row.size
            need(after.startswith((f'case {resume:#x}:\n', f'return {{{row.owner:#x},{resume:#x}}};\n')),
                 'statement', f'{row.pc:#x} does not continue at {resume:#x}')
            start = text.rfind('\nTransfer ', 0, at) + 1
            function = FUNCTION.match(text, start)
            lo, hi, owner, symbol = blocks[bisect_right(starts, row.pc) - 1]
            need(start and function and text.find('\n}\n', start, at) < 0 and lo <= row.pc < hi and
                 (owner, symbol) == (row.owner, function[1]), 'statement', f'{row.pc:#x} is not in its dispatched block')
            where[row.pc] = symbol
            mine.append(head)
        for head in mine:
            rest = rest.replace(head, '', 1)
        if mine:
            need(rest.count(INCLUDE) == 1, 'statement', f'{rel} does not include text_calls.hpp once')
        # Whole-line comments carry recovered function labels, which may contain any of these words.
        extra = TOKENS.search(re.sub(r'^//[^\n]*$', '', rest.replace(INCLUDE, ''), flags=re.M))
        need(not extra, 'new-authority', f'{rel} has an unreviewed {extra and extra[0]!r}')
    need(where.keys() == rows.keys(), 'statement', 'a binding is not in an active source')
    return where


def squeeze(text):
    text = re.sub(r'//[^\n]*|/\*.*?\*/', ' ', text, flags=re.S)
    return re.sub(r'\s*([^\w\s])\s*', r'\1', re.sub(r'\s+', ' ', text)).strip()


def runtime(e, rows):
    header = e.runtime('whole/text_calls.hpp')
    need(squeeze(header) == squeeze(TEXT_CALLS), 'runtime', 'text_calls.hpp differs from the reviewed interface')
    have = {int(slot, 16): service for slot, service in re.findall(r'case (0x\w+): return Service::(\w+);', header)}
    need(have == {r.slot: CDECL[r.name][0] for r in rows.values() if r.name != APP_NAME},
         'runtime', 'slot switch differs from the client imports')
    if APP_USE in rows:
        for path, expected in {
            'integer/call_policy.hpp': '830a7083f9341b0d300b36b56ed0433d51ca0a8cbccf5eee059eb299e954fcf7',
            'whole/app_strchr.hpp': '89d42c76d0c569a926c37cf6b1225e46d377ccbcaeadabcea1d2f46f71cd143b',
            'whole/path_profile.hpp': '7857b0bd1036c7f881ffa3165d9737df3f7bc4d18abd35f9ce5cbca5d3d91372',
            'whole/command_guard.hpp': '0ce9f5d3f72fab2c606153e41ea1049d6e4095343bf9e2f4714cc92d80bd0e02',
            'whole/bounded_strchr.hpp': 'dad9d70aae4762d850c8459058c00a019de2d2ef9f8c92da1670e336ccc21630',
        }.items():
            need(digest(e.runtime(path).encode('utf-8')) == expected, 'runtime', f'changed string contract: {path}')
    for path, fragments in GUARDS.items():
        text = e.runtime(path)
        directives = re.findall(r'^[ \t]*(?:#|%:).*$', text, re.M)
        need('\\\n' not in text and all(re.match(r'#(pragma once|include ["<][\w./]+[">])', d.strip()) for d in directives),
             'runtime', f'{path} has conditional or macro text')
        body = squeeze(text)
        for fragment in fragments:
            need(body.count(squeeze(fragment)) == 1, 'runtime', f'{path} lacks the reviewed guard {fragment.splitlines()[0]!r}')
    need(squeeze(e.runtime('integer/machine.hpp')).count('machine.opaque=') == 2, 'runtime', 'a second writer of the register seal')


def linked(e, rows, where):
    """Decode every bind/invoke from Clang -O0 Win64 code. Any other argument sequence is refused."""
    start, text, linkmap = e.linked

    def symbol(name):
        found = set(re.findall(rf'^([0-9a-f]{{8}}) [0-9a-f]{{8}} +\d+ +{name}$', linkmap, re.M))
        need(len(found) == 1, 'link', f'no unique {name}')
        return int(found.pop(), 16)

    callee = {symbol(r'whole::text_calls::bind\(whole::Client&, unsigned int, unsigned int, pcode::integer::ImportDefinition const&\)'): 'bind',
              symbol(r'whole::text_calls::invoke\(whole::Client&, unsigned int, unsigned int, whole::text_calls::Use const&\)'): 'invoke'}
    need(len(callee) == 2, 'link', 'bind and invoke are folded')
    functions = {int(rva, 16): name for rva, name in
                 re.findall(r'^([0-9a-f]{8}) [0-9a-f]{8} +\d+ +whole::((?:fn|part|orphan)_[0-9a-f]{8})\(', linkmap, re.M)}
    addresses, homes = sorted(functions), {name: rva for rva, name in functions.items()}
    calls = []
    for m in re.finditer(rb'(?=[\xe8\xe9](.{4}))', text, re.S):
        role = callee.get(start + m.start() + 5 + int.from_bytes(m[1], 'little', signed=True))
        if role:
            need(text[m.start()] == 0xe8, 'linked-call', f'jump to {role} at RVA {start + m.start():#x}')
            calls.append((m.start(), role))
    seen = {}
    for at, role in calls:
        index = bisect_right(addresses, start + at) - 1
        need(index >= 0, 'linked-call', f'{role} called outside a block')
        name = functions[addresses[index]]
        prologue = re.match(rb'(?:\x48\x83\xec.|\x48\x81\xec.{4})\x48\x89(?:\x4c\x24(.)|\x8c\x24(.{4}))',
                            text[homes[name] - start:homes[name] - start + 24], re.S)
        need(prologue, 'linked-call', f'{name} has no plain client argument save')
        client = int.from_bytes(prologue[1] or prologue[2], 'little')
        hits = [row for row in rows.values() if row.role == role and where[row.pc] == name and
                setup(text, at, row, client)]
        need(len(hits) == 1 and hits[0].pc not in seen, 'linked-call', f'undecoded, foreign or repeated {role} at RVA {start + at:#x}')
        seen[hits[0].pc] = hex(start + at)
    need(seen.keys() == rows.keys(), 'linked-call', f'absent from the image: {[hex(v) for v in sorted(rows.keys() - seen.keys())]}')
    return {hex(pc): rva for pc, rva in sorted(seen.items())}


def setup(text, end, row, client):
    """Whether the bytes ending at `end` are exactly the argument setup for `row`, in any order."""
    def stack(opcode, short, long, tail=b''):
        """An [rsp+disp8] or [rsp+disp32] operand followed by `tail`."""
        return [(re.compile(re.escape(opcode + mode + b'\x24') + rb'(.{%d})' % size + re.escape(tail), re.S),
                 len(opcode) + 2 + size + len(tail)) for mode, size in ((short, 1), (long, 4))]

    todo = {'owner': [(re.compile(re.escape(b'\xba' + struct.pack('<I', row.owner)) + b'()'), 5)],
            'pc': [(re.compile(re.escape(b'\x41\xb8' + struct.pack('<I', row.pc)) + b'()'), 6)],
            'client': stack(b'\x48\x8b', b'\x4c', b'\x8c'), 'aggregate': stack(b'\x4c\x8d', b'\x4c', b'\x8c')}
    todo |= {i: stack(b'\xc7', b'\x44', b'\x84', struct.pack('<I', word)) for i, word in enumerate(row.words)}
    bases = set()
    while todo:
        found = next(((key, m, size) for key, forms in todo.items() for pattern, size in forms
                      if end >= size and (m := pattern.fullmatch(text, end - size, end))), None)
        if not found:
            return False
        key, m, size = found
        place = int.from_bytes(m[1], 'little')
        if key == 'client' and place != client:
            return False
        if key == 'aggregate' or isinstance(key, int):
            bases.add(place - 4 * (key if isinstance(key, int) else 0))
        del todo[key]
        end -= size
    return len(bases) == 1


def check(e):
    rows, bodies = table(e), ranges(e.functions)
    for row in rows.values():
        spans = bodies.get(row.owner, (True, []))
        need(not spans[0] and any(a <= row.pc and row.pc + row.size - 1 <= b for a, b in spans[1]),
             'owner', f'{row.pc:#x} is outside {row.owner:#x}')
    local, incoming = site_rows(e, rows, bodies)
    proof = flow(e, rows, bodies, local, incoming)
    where = statements(e, rows)
    runtime(e, rows)
    return dict(ok=True, bindings=[dict(pc=hex(r.pc), kind=r.role, owner=hex(r.owner), load=hex(r.load), slot=hex(r.slot),
                                        reg_offset=r.reg, symbol=r.name, block=where[r.pc]) for r in rows.values()],
                uses=proof, linked=linked(e, rows, where) if e.linked else None)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    need(digest(data) == expected, 'pin', f'unreviewed input {path}')
    return data


def listing(path, spans):
    """Rows of the pinned text listing inside the given inclusive spans."""
    rows, last = [], max(b for _, b in spans)
    with gzip.open(path) as lines:
        for line in lines:
            pc = int(line[1:line.index(b',')])
            if pc > last:
                break
            if any(a <= pc <= b for a, b in spans):
                rows.append(json.loads(line))
    return rows


def receipt(generated, grants, lift):
    """generated.json must describe these exact files, grants and recognizer."""
    data = json.loads((generated / 'generated.json').read_bytes())
    compiler = data['inputs']['compiler']
    ours = [v for k, v in compiler.items() if k.endswith('output/StringSlots/grants.tsv')]
    need(ours == [digest(grants)], 'receipt', 'generator did not read the reviewed grants')
    need(compiler.get(WINDOW_PATH) == WINDOW_GRANTS, 'receipt', 'generator did not read the reviewed App grants')
    need(compiler.get('tools/lift/whole/strchr_flow.py') ==
         '74561853a2f45eb782e4b8d9e1942e587991bd70e145a32cbe101bd3b36c7c23' == digest((lift / 'whole/strchr_flow.py').read_bytes()),
         'receipt', 'App flow recognizer differs from generated.json')
    tool = [v for k, v in compiler.items() if k.endswith('tools/lift/whole/import_flow.py')]
    need(tool == [digest((lift / 'whole/import_flow.py').read_bytes())], 'receipt', 'import_flow.py changed since generation')
    need(data['inputs']['client'] == CLIENT and data['inputs']['listing'] == LISTING and data['inputs']['functions'] == FUNCTIONS,
         'receipt', 'generated from other inputs')
    return data['files']


def main():
    cli = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    cli.add_argument('--client', type=Path, required=True)
    cli.add_argument('--generated', type=Path, required=True)
    cli.add_argument('--lift', type=Path, required=True, help='tools/lift used for the build')
    cli.add_argument('--policy', type=Path, required=True, help='tools/offline/checkpoints.tsv')
    cli.add_argument('--evidence', type=Path, required=True, help='reviewed method root with export/')
    cli.add_argument('--grants', type=Path, required=True)
    cli.add_argument('--window-grants', type=Path, required=True, help='separately pinned App register grants')
    where = cli.add_mutually_exclusive_group(required=True)
    where.add_argument('--build', type=Path, help='build directory with skyrace-offline.exe and .map')
    where.add_argument('--source-only', action='store_true', help='skip the linked image; the report says so')
    a = cli.parse_args()
    try:
        image = PE(pinned(a.client, CLIENT))
        grants = pinned(a.grants, GRANTS)
        window = pinned(a.window_grants, WINDOW_GRANTS)
        files = receipt(a.generated, grants, a.lift)
        heading, extra = window.decode('ascii').split('\n', 1)
        need(heading == GRANT_FIELDS and grants.endswith(b'\n'), 'grant', 'incompatible App grant table')
        combined = grants.decode('ascii') + extra

        def generated(rel):
            data = (a.generated / rel).read_bytes()
            need(files.get(rel) == digest(data), 'receipt', f'{rel} differs from generated.json')
            return data.decode('utf-8')

        denied = {int(r['primary_va'], 16) for r in csv.DictReader(io.StringIO(
            pinned(a.policy, POLICY).decode('utf-8')), delimiter='\t')
            if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
        source = a.evidence / 'export/indexed/sho.text.jsonl.gz'
        pinned(source, LISTING)
        pinned(source.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
        built = None
        if a.build:
            exe = (a.build / 'skyrace-offline.exe').read_bytes()
            built = *PE(exe).text(), (a.build / 'skyrace-offline.map').read_text(encoding='utf-8')
        report = check(Evidence(
            code=lambda va, size: image.raw(va - image.base, size), imports=image.imports(), grants=combined,
            functions=pinned(a.evidence / 'export/functions.tsv', FUNCTIONS).decode('utf-8'),
            listing=lambda spans: listing(source, spans), denied=denied, sites=generated('sites.tsv'), services=generated('services.tsv'),
            kinds=json.loads(generated('program.json'))['kinds'], cmake=generated('sources.cmake'), source=generated,
            runtime=lambda rel: (a.lift / rel).read_text(encoding='utf-8'), linked=built))
        if a.build:
            report['image_sha256'] = digest(exe)
    except (Reject, OSError, ValueError, KeyError, IndexError, TypeError, struct.error) as why:
        report = dict(ok=False, error=f'{type(why).__name__}: {why}')
    report['scope'] = ('Static identity, local flow and binding only; not runtime behavior.' +
                       (' Linked image NOT checked.' if a.source_only else ''))
    print(json.dumps(report, indent=2))
    return 0 if report['ok'] else 1


if __name__ == '__main__':
    sys.exit(main())
