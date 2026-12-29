"""Static x86 MSVCP80 call/operand and closed-lifetime evidence, never a service grant."""
from dataclasses import dataclass
from pathlib import Path
import sys

sys.path.insert(0, str(Path.cwd() / 'tools/lift/whole'))
import generate as gen
from acmdln_import import section_flags, READ, WRITE, EXECUTE
from emit import BASE, ESP, RAM, FOUR, Refuse, require, bounds, transfer

# The release x86 narrow specialization only. Do not shorten decorated names.
S = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
PAIR = 'DU?$char_traits@D@std@@V?$allocator@D@1@@std@@'
ARG = 'ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@'
MEMBERS = {
    'ctor_z': '??0' + S + 'QAE@PBD@Z',
    'ctor_empty': '??0' + S + 'QAE@XZ',
    'ctor_copy': '??0' + S + 'QAE@ABV01@@Z',
    'dtor': '??1' + S + 'QAE@XZ',
    'plus_eq_z': '??Y' + S + 'QAEAAV01@PBD@Z',
    'assign_ref': '??4' + S + 'QAEAAV01@ABV01@@Z',
    'assign_z': '??4' + S + 'QAEAAV01@PBD@Z',
    'c_str': '?c_str@' + S + 'QBEPBDXZ',
    'size': '?size@' + S + 'QBEIXZ',
    'length': '?length@' + S + 'QBEIXZ',
}
# Identity evidence on the boundary; not member functions and not in the lifetime language.
OTHER = {
    'eq_z': '??$?8' + PAIR + 'YA_N' + ARG + 'PBD@Z',
    'eq_ref': '??$?8' + PAIR + 'YA_N' + ARG + '0@Z',
    'ne_z': '??$?9' + PAIR + 'YA_N' + ARG + 'PBD@Z',
    'ne_ref': '??$?9' + PAIR + 'YA_N' + ARG + '0@Z',
    'plus_z': '??$?H' + PAIR + 'YA?AV' + ARG[3:] + 'ABV10@PBD@Z',
}
NAMES = {k: 'MSVCP80.dll!' + v for k, v in (MEMBERS | OTHER).items()}
NAMES.update({s: 'MSVCR80.dll!' + s for s in ('_putenv', 'strtok', 'getenv')})
CTOR_REASON = 'import:' + NAMES['ctor_z']
EXTENT = 28  # x86 stride, not a description of any field
MAX_SOURCE = 256  # diagnostic scan bound including the NUL, not an SSO threshold
ECX = ['register', 4, 4]


def bindings(pe, records):
    first, size = pe.dirs[12]
    result = {}
    for key, full in NAMES.items():
        module, name = full.split('!')
        matches = [r for r in records if r['symbol'] == name]
        require(len(matches) == 1, 'ambiguous-or-missing-symbol:' + key)
        item = matches[0]
        require((item['module'], item['kind'], item['table'], item['bound']) ==
                (module, 'name', 'import', False), 'wrong-provider-or-table')
        rva = item['iat_rva']
        require(not rva % 4 and first <= rva and rva + 4 <= first + size and
                sum(r['iat_rva'] == rva for r in records) == 1, 'ambiguous-or-misaligned-slot')
        require(section_flags(pe, rva) & (READ | WRITE | EXECUTE) == READ, 'iat-rights')
        result[pe.base + rva] = key
    return result


def literal_size(pe, va):
    """Bounded NUL in initialized immutable image bytes, excluding the zeroed guest IAT."""
    rva = va - pe.base
    sections = [s for s in pe.sections if s['name'] == '.rdata' and
                s['rva'] <= rva < s['rva'] + min(s['raw_size'], s['virtual_size'])]
    require(len(sections) == 1, 'not-immutable-literal')
    s = sections[0]
    require(section_flags(pe, s['rva']) & (READ | WRITE | EXECUTE) == READ, 'rdata-rights')
    end = s['rva'] + min(s['raw_size'], s['virtual_size'])
    iat, size = pe.dirs[12]
    require(rva < iat or rva >= iat + size, 'iat-not-literal')
    if rva < iat:
        end = min(end, iat)
    count = min(MAX_SOURCE, end - rva)
    at = pe.offset(rva, count)
    nul = pe.data.find(b'\0', at, at + count)
    require(nul >= at, 'unbounded-source')
    return nul - at


def c(n, width=4):
    return ['const', n, width]


def tmp(n, width=4):
    return ['unique', n, width]


def stack_ops(op, n):
    """Exact ADD/SUB esp,imm8 lifting, including all flag effects."""
    carry, overflow = ('INT_LESS', 'INT_SBORROW') if op == 'SUB' else ('INT_CARRY', 'INT_SCARRY')
    def flag(offset):
        return ['register', offset, 1]
    a, b, d = tmp(301056), tmp(301312, 1), tmp(301568, 1)
    return [[carry, flag(512), [ESP, c(n)]], [overflow, flag(523), [ESP, c(n)]],
            ['INT_' + op, ESP, [ESP, c(n)]], ['INT_SLESS', flag(519), [ESP, c(0)]],
            ['INT_EQUAL', flag(518), [ESP, c(0)]], ['INT_AND', a, [ESP, c(255)]],
            ['POPCOUNT', b, [a]], ['INT_AND', d, [b, c(1, 1)]], ['INT_EQUAL', flag(514), [d, c(0, 1)]]]


@dataclass(frozen=True)
class View:
    pe: object
    image: bytes
    layout: object
    slots: dict
    targets: set

    def raw(self, row):
        pc, width = row[:2]
        i = pc - BASE
        require(0 <= i and 1 <= width <= 15 and i + width <= len(self.image), 'instruction-range')
        return self.image[i:i + width]

    def identity(self, row):
        pc, n, kind, ops = row
        slot = int.from_bytes(self.raw(row)[2:], 'little')
        require(kind == 'CALL' and n == 6 and len(ops) == 4 and
                ops[0] == ['COPY', tmp(388864), [['ram', slot, 4]]], 'not-absolute-call')
        owner = self.layout.owner(pc)
        require(all(self.layout.owner(x) == owner for x in range(pc + 1, pc + n)), 'split-call')
        key = gen.abi.match(self.image, row, self.layout, self.slots)
        require(key is not None, 'unproved-iat-call-or-resume')
        return key

    def straight(self, rows):
        start = pc = rows[0][0]
        owner = self.layout.owner(start)
        require(owner and owner not in self.layout.thunks, 'owner')
        for va, n, _, _ in rows:
            require(va == pc and 1 <= n <= 15 and all(owner == self.layout.owner(x) for x in range(va, va+n)),
                    'gap-or-owner')
            require(not (va <= owner < va + n) or owner == start, 'entry-in-middle')
            require(not any(x in self.targets for x in range(max(start+1, va), va+n)), 'incoming-edge')
            pc += n
        return owner, pc

    def push_literal(self, row):
        raw = self.raw(row)
        require(row[2] == 'PUSH' and len(raw) == 5 and raw[0] == 0x68, 'no-immediate-push')
        addr = int.from_bytes(raw[1:], 'little')
        t = tmp(544512)
        require(row[3] == [['COPY', t, [c(addr)]], ['INT_SUB', ESP, [ESP, FOUR]],
                           ['STORE', None, [RAM, ESP, t]]], 'push-ir')
        return addr, literal_size(self.pe, addr)

    def lea_stack(self, row, reg=ECX):
        raw = self.raw(row)
        mod = reg[1] * 2
        require(row[2] == 'LEA' and (len(raw), raw[:3]) in
                ((4, bytes((0x8d, 0x44+mod, 0x24))), (7, bytes((0x8d, 0x84+mod, 0x24)))), 'no-esp-relative-this')
        delta = int.from_bytes(raw[3:], 'little', signed=True)
        t = tmp(30208 if len(raw) == 4 else 32512)
        require(delta >= 0 and delta % 4 == 0 and delta + EXTENT <= 0xffffffff, 'invalid-this-displacement')
        require(row[3] == [['INT_ADD', t, [c(delta), ESP]], ['COPY', reg, [t]]], 'lea-ir')
        return delta

    def adjust(self, row, op):
        b = self.raw(row)
        require(row[2] == op and len(b) == 3 and b[:2] == (b'\x83\xec' if op == 'SUB' else b'\x83\xc4')
                and 0 < b[2] < 128 and not b[2] % 4 and row[3] == stack_ops(op, b[2]), 'stack-adjust')
        return b[2]

    def setup(self, rows):
        """Prefix evidence only. Never infer that the frame or use is safe from a prefix."""
        require(len(rows) in (3, 5), 'setup-length')
        self.straight(rows)
        require(self.identity(rows[-1]) == 'ctor_z', 'wrong-overload')
        if len(rows) == 3:
            push, lea, _ = rows
            delta = self.lea_stack(lea)
            require(delta >= 4, 'this-overlaps-argument')
            style = 'esp-relative'
        else:
            reserve, move, spill, push, _ = rows
            require(self.adjust(reserve, 'SUB') == EXTENT, 'by-value-extent')
            require(self.raw(move) == b'\x8b\xcc' and move[2:] == ['MOV', [['COPY', ECX, [ESP]]]], 'mov-this')
            raw = self.raw(spill)
            require(spill[2] == 'MOV' and len(raw) == 4 and raw[:3] == b'\x89\x64\x24'
                    and EXTENT <= raw[3] < 128 and not raw[3] % 4, 'escape-or-overlap')
            a, v = tmp(30208), tmp(41728)
            require(spill[3] == [['INT_ADD', a, [c(raw[3]), ESP]], ['COPY', v, [ESP]],
                                 ['STORE', None, [RAM, a, v]]], 'spill-ir')
            style, delta = 'outgoing-spilled', 4
        addr, length = self.push_literal(push)
        return dict(form=style, literal=hex(addr), length=length, this_from_precall_esp=delta)

    def reference_use(self, rows):
        """Negative boundary: ctor EAX becomes a const string& at an exact cdecl call.

        This proves the register use, not that the external implementation returns
        a particular numeric value. Never turn it into an opaque-object permission.
        """
        require(len(rows) in (6, 8), 'reference-window')
        self.straight(rows)
        consumer = self.identity(rows[-2])
        amount = 8 if len(rows) == 6 else 12
        require(self.identity(rows[0]) == 'ctor_z' and consumer == ('eq_ref' if amount == 8 else 'plus_z')
                and self.adjust(rows[-1], 'ADD') == amount, 'reference-signature')
        def pushed(row):
            b = self.raw(row)
            require(row[2] == 'PUSH' and len(b) == 1 and 0x50 <= b[0] <= 0x57 and b[0] != 0x54, 'push-register')
            reg, t = ['register', (b[0]-0x50)*4, 4], tmp(267520)
            require(row[3] == [['COPY', t, [reg]], ['INT_SUB', ESP, [ESP, FOUR]],
                               ['STORE', None, [RAM, ESP, t]]], 'push-register-ir')
            return reg
        require(pushed(rows[1])[1] in (12, 20, 24, 28) and pushed(rows[2])[1] == 0, 'eax-not-first-reference')
        if amount == 12:
            require(self.lea_stack(rows[3], pushed(rows[4])) >= 8, 'aliased-result')
        # A compiler state write between the reference and call must miss the argument words.
        store = rows[-3]
        raw = self.raw(store)
        require(store[2] == 'MOV' and (len(raw), raw[:3]) in
                ((5, b'\xc6\x44\x24'), (11, b'\xc7\x84\x24')), 'stack-marker')
        n = 1 if len(raw) == 5 else 4
        off, imm = int.from_bytes(raw[3:3+n], 'little', signed=True), int.from_bytes(raw[3+n:], 'little')
        a, v = (tmp(30208), tmp(41216, 1)) if n == 1 else (tmp(32512), tmp(41728))
        require(off >= amount and store[3] == [['INT_ADD', a, [c(off), ESP]], ['COPY', v, [c(imm, n)]],
                                               ['STORE', None, [RAM, a, v]]], 'argument-overwrite')
        return {'ctor': hex(rows[0][0]), 'push_eax': hex(rows[2][0]), 'consumer': hex(rows[-2][0]),
                'id': consumer, 'caller_cleanup': amount}

    def closed(self, rows):
        """Review-only: entire straight owner; no external consumer or inline member access.

        The only allowed pair is one bounded literal construction and same-address
        destruction, with no pointer copied out and EAX overwritten before RET.
        No assumptions on field values, heap, unwind, destructed bytes or allocator.
        """
        require(len(rows) == 9, 'not-closed-owner')
        owner, end = self.straight(rows)
        require(bounds(self.layout.rows[owner]) == [(owner, end)] and rows[0][0] == owner, 'not-complete-owner')
        space = self.adjust(rows[0], 'SUB')
        setup = self.setup(rows[1:4])
        obj = setup['this_from_precall_esp'] - 4  # __thiscall pops the explicit char pointer
        require(obj + EXTENT <= space and self.lea_stack(rows[4]) == obj, 'wrong-object-or-size')
        require(self.identity(rows[5]) == 'dtor', 'not-destructor')
        require(space == self.adjust(rows[6], 'ADD'), 'unbalanced-stack')
        raw = self.raw(rows[7])
        require(len(raw) == 5 and raw[0] == 0xb8 and rows[7][2:] ==
                ['MOV', [['COPY', ['register', 0, 4], [c(int.from_bytes(raw[1:], 'little'))]]]], 'return-value-leak')
        require(rows[8][2] == 'RET' and self.raw(rows[8]) == b'\xc3', 'return-form')
        transfer(*rows[8], owner, self.image)
        return {'owner': hex(owner), 'ctor': hex(rows[3][0]), 'dtor': hex(rows[5][0]), **setup}
