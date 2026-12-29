"""Static decision graph for the two first-party C initializers in the CRT table.

Reads the pinned PE as inert bytes and the W5 P-Code listing. Nothing is loaded, called or emulated:
a branch is settled only when its operand is a constant in the pinned file.
Static stop reasons come from the checkout's own whole-program compiler rules.
"""
import argparse
import csv
import hashlib
import json
import struct
import sys
from pathlib import Path

sys.dont_write_bytecode = True
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e'
LISTING = 'f4fc3f8677684677b810f5429f6ecc7bbb9df4ddbd8a5c81eb20b76786fcb98d'
BASE, PAGE = 0x400000, 4096
ROOTS = (0x694ec8, 0x6958aa)
LISTED = (0x694ec8, 0x6958aa, 0x69584a, 0x6957fa, 0x69557c, 0x6955c1)
SECTION_RIGHTS = {'.rdata', '.data', '.tls', '.rsrc'}

# Regions with no W5 instruction rows. Each row is (bytes, text, transfer); the joined bytes must equal
# the file, so an omitted, shifted or misread length fails. The text is a reading of those bytes.
UNLISTED = {
    0x6955fe: ('RTC-style function-pointer range walk', [
        ('56', 'PUSH ESI', None), ('57', 'PUSH EDI', None), ('b89c9b9900', 'MOV EAX,0x999b9c', None),
        ('bf9c9b9900', 'MOV EDI,0x999b9c', None), ('3bc7', 'CMP EAX,EDI', None), ('8bf0', 'MOV ESI,EAX', None),
        ('730f', 'JAE', ('jcc', 0x69561f)), ('8b06', 'MOV EAX,[ESI]', None), ('85c0', 'TEST EAX,EAX', None),
        ('7402', 'JZ', ('jcc', 0x695618)), ('ffd0', 'CALL EAX', ('indirect', None)), ('83c604', 'ADD ESI,4', None),
        ('3bf7', 'CMP ESI,EDI', None), ('72f1', 'JB', ('jcc', 0x695610)), ('5f', 'POP EDI', None),
        ('5e', 'POP ESI', None), ('c3', 'RET', ('ret', None))]),
    0x69573a: ('x87 precision setup', [
        ('56', 'PUSH ESI', None), ('6800000300', 'PUSH 0x30000', None), ('6800000100', 'PUSH 0x10000', None),
        ('33f6', 'XOR ESI,ESI', None), ('56', 'PUSH ESI', None), ('e889010000', 'CALL', ('call', 0x6958d6)),
        ('83c40c', 'ADD ESP,0xc', None), ('85c0', 'TEST EAX,EAX', None), ('740d', 'JZ', ('jcc', 0x695761)),
        ('56', 'PUSH ESI', None), ('56', 'PUSH ESI', None), ('56', 'PUSH ESI', None), ('56', 'PUSH ESI', None),
        ('56', 'PUSH ESI', None), ('e872010000', 'CALL', ('call', 0x6958d0)), ('83c414', 'ADD ESP,0x14', None),
        ('5e', 'POP ESI', None), ('c3', 'RET', ('ret', None))]),
    0x695763: ('returns zero; also the address passed to __setusermatherr', [
        ('33c0', 'XOR EAX,EAX', None), ('c3', 'RET', ('ret', None))]),
    0x695817: ('SEH filter of 0x6957fa', [
        ('8b45ec', 'MOV EAX,[EBP-0x14]', None), ('8b00', 'MOV EAX,[EAX]', None), ('8b00', 'MOV EAX,[EAX]', None),
        ('3d050000c0', 'CMP EAX,0xc0000005', None), ('740a', 'JZ', ('jcc', 0x69582f)),
        ('3d1d0000c0', 'CMP EAX,0xc000001d', None), ('7403', 'JZ', ('jcc', 0x69582f)), ('33c0', 'XOR EAX,EAX', None),
        ('c3', 'RET', ('ret', None)), ('33c0', 'XOR EAX,EAX', None), ('40', 'INC EAX', None), ('c3', 'RET', ('ret', None))]),
    0x695833: ('SEH handler of 0x6957fa; falls into its listed fragment', [
        ('8b65e8', 'MOV ESP,[EBP-0x18]', None), ('8365e400', 'AND dword [EBP-0x1c],0', ('fall', 0x69583a))]),
    0x6958d0: ('import thunk', [('ff2500458a00', 'JMP [0x8a4500]', ('tail-import', 0x8a4500))]),
    0x6958d6: ('import thunk', [('ff25fc448a00', 'JMP [0x8a44fc]', ('tail-import', 0x8a44fc))]),
}
NORETURN = {'MSVCR80.dll!_invoke_watson'}
CONTRACTS = {
    0x694f2f: 'cdecl(int app_type=2 /*GUI*/); caller pops. State only.',
    0x694f37: 'cdecl(void* =0xffffffff) -> EAX. decode(encode(x))==x is required: 0x694c0b compares the decoded '
              'value with -1 to select imported _onexit instead of __dllonexit.',
    0x694f49: 'cdecl() -> EAX = guest address of a writable 4-byte _fmode cell; written at 0x694f55.',
    0x694f57: 'cdecl() -> EAX = guest address of a writable 4-byte _commode cell; written at 0x694f63.',
    0x694f65: 'DATA import, not a call. EAX = guest address of a readable 4-byte cell, dereferenced at 0x694f6a.',
    0x694f89: 'cdecl(handler=0x695763). Off the pinned path.',
    0x694fa0: 'cdecl(int=-1). Off the pinned path.',
    0x694ec8: 'One read-only page at 0x400000 with the pinned first 0x1000 file bytes (SizeOfHeaders) covers all six reads.',
    0x694f71: 'Empty range on this file: no callback, no global effect; EAX, ESI and EDI are set then ESI/EDI restored.',
    0x694f76: 'EAX=0; no memory effect. Its address is also a data argument at 0x694f84.',
    0x694f90: 'Calls _controlfp_s; nonzero EAX goes to _invoke_watson.',
    0x69585d: 'Must expose guest EFLAGS including ID. AF is architecturally undefined after XOR at 0x695850, so a '
              'known-flags-only model needs an explicit rule for that bit.',
    0x695867: 'Loads EFLAGS with ID inverted. Whether ID holds the new value is a guest CPU profile choice.',
    0x695868: 'Re-reads EFLAGS; EDX-ECX==0 means the bit did not toggle and CPUID is skipped.',
    0x69586f: 'Restores the original EFLAGS word.',
    0x695872: 'Leaf 0. Results are stored but never tested here; clobbers EBX, restored at 0x69588d.',
    0x695885: 'Leaf 1. EDX bit 26 selects the SSE2 probe and hence the flag at 0xa74b08 (read at 0x695040).',
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def check(ok, why):
    if not ok:
        raise ValueError(why)


class File:
    def __init__(self, raw):
        self.raw = raw
        check(raw[:2] == b'MZ', 'not an MZ file')
        self.nt = self.u32(0x3c)
        check(raw[self.nt:self.nt + 4] == b'PE\0\0' and self.u32(self.nt + 0x34) == BASE, 'unexpected PE identity')
        first = self.nt + 0x18 + self.u16(self.nt + 0x14)
        self.sections = []
        for i in range(self.u16(self.nt + 6)):
            at = first + 40 * i
            size, rva, stored, offset = struct.unpack_from('<4I', raw, at + 8)
            self.sections.append((raw[at:at + 8].rstrip(b'\0').decode(), BASE + rva, size, stored, offset))
        self.headers = self.u32(self.nt + 0x54)

    def u16(self, at):
        return struct.unpack_from('<H', self.raw, at)[0]

    def u32(self, at):
        return struct.unpack_from('<I', self.raw, at)[0]

    def read(self, va, size):
        """File-initialized or zero-fill bytes of one section; headers use the mapped layout."""
        if BASE <= va and va + size <= BASE + self.headers:
            return self.raw[va - BASE:va - BASE + size], 'headers'
        for name, start, virtual, stored, offset in self.sections:
            if start <= va and va + size <= start + virtual:
                k = va - start
                return self.raw[offset + k:offset + min(k + size, stored)].ljust(size, b'\0') if k < stored \
                    else bytes(size), name
        raise ValueError(f'address outside the image: {va:#x}')


class Graph:
    def __init__(self, compiler, file, listing, mapped):
        self.compiler, self.file, self.mapped = compiler, file, mapped
        self.rows, self.owner, self.functions = {}, {}, []
        self.facts, self.data = {}, {}
        for entry in LISTED:
            row = compiler.layout.rows[entry]
            spans = [tuple(int(x, 16) for x in p.split('-')) for p in row['inclusive_ranges'].split(';')]
            count = 0
            for lo, hi in spans:
                for va, size, form, ops in listing.instructions(lo, hi + 1):
                    # Undo Listing's operand annotation only; the compiler expects the exported space token.
                    ops = [[o, d, [['space', 'ram', 0], *i[1:]] if o in ('LOAD', 'STORE') else i] for o, d, i in ops]
                    self.rows[va] = self.listed(entry, va, size, form, ops)
                    count += 1
            self.functions.append(dict(entry=hex(entry), name=row['name'], coverage='w5-listed', instructions=count,
                                       ranges=[[hex(a), hex(b + 1)] for a, b in spans]))
        for entry, (role, rows) in UNLISTED.items():
            va = entry
            for encoded, text, transfer in rows:
                data = bytes.fromhex(encoded)
                check(file.read(va, len(data))[0] == data, f'byte pin at {va:#x}')
                self.rows[va] = self.unlisted(entry, va, len(data), text, transfer)
                va += len(data)
            check(not compiler.layout.owner(entry), f'{entry:#x} gained a W5 owner; use the listing instead')
            self.functions.append(dict(entry=hex(entry), name=role, coverage='bytes-only', instructions=len(rows),
                                       ranges=[[hex(entry), hex(va)]], sha256=sha(file.read(entry, va - entry)[0])))
        self.decide()

    def listed(self, entry, va, size, form, ops):
        shape = json.dumps([size, form, ops], separators=(',', ':')).encode()
        target = self.direct(ops)
        kind, _, reason = self.compiler.instruction((va, size, form, ops), entry, target, shape)
        out = dict(owner=entry, size=size, text=form, generator=kind, reason=reason, next=[], reads=[], writes=[])
        nxt = va + size
        last = ops[-1][0] if ops else ''
        if last == 'RETURN':
            out['transfer'] = 'ret'
        elif last == 'CBRANCH' and form.startswith('J'):
            out.update(transfer='jcc', next=[target, nxt])
        elif last == 'BRANCH':
            out.update(transfer='jump', next=[target])
        elif last in ('CALL', 'CALLIND'):
            out.update(transfer='call', callee=target, next=[nxt])
            if reason.startswith('import:'):
                out['import'] = reason[7:]
        else:
            out['next'] = [nxt]
        if reason.startswith('import-value:'):
            out['import'] = reason[13:]
        # CPUID contains many internal pseudo-operations, but no guest memory operand.
        if form != 'CPUID':
            for _, dest, inputs in ops:
                if last in ('CALL', 'BRANCH', 'CBRANCH') and inputs and inputs[0][0] == 'ram':
                    continue
                out['reads'] += [(a, n) for s, a, n in inputs if s == 'ram' and [s, a, n] != ['space', 'ram', 0]]
                if dest and dest[0] == 'ram':
                    out['writes'].append((dest[1], dest[2]))
        if entry == ROOTS[0] and BASE < va < 0x694f28:
            out['reads'] += self.header_relative(ops)
        return out

    def header_relative(self, ops):
        """EAX holds e_lfanew from 0x694ed7 through the last header read; the displacement includes ImageBase."""
        found = []
        for i, (opcode, dest, inputs) in enumerate(ops[:-1]):
            if opcode == 'INT_ADD' and inputs[0] == ['register', 0, 4] and inputs[1][0] == 'const':
                following = ops[i + 1]
                if following[0] == 'LOAD' and following[2][1] == dest:
                    check(BASE <= inputs[1][1] < BASE + PAGE, 'unexpected header displacement')
                    found.append((self.file.nt + inputs[1][1], following[1][2]))
        return found

    def unlisted(self, entry, va, size, text, transfer):
        kind, target = transfer or (None, None)
        out = dict(owner=entry, size=size, text=text, generator='absent', reason='no W5 instruction row',
                   next=[va + size], reads=[], writes=[])
        if kind == 'jcc':
            out.update(transfer='jcc', next=[target, va + size])
        elif kind == 'call':
            out.update(transfer='call', callee=target)
        elif kind == 'indirect':
            out.update(transfer='call', callee=None)
        elif kind == 'ret':
            out.update(transfer='ret', next=[])
        elif kind == 'fall':
            check(target == va + size, 'handler does not meet its listed fragment')
        elif kind == 'tail-import':
            out.update(transfer='tail', next=[], **{'import': self.compiler.imports[target]})
        if kind in ('jcc', 'call') and target is not None:
            raw = self.file.read(va, size)[0]
            step = struct.unpack('<i', raw[1:])[0] if size == 5 else struct.unpack('<b', raw[1:])[0]
            check(va + size + step == target, f'branch displacement at {va:#x}')
        return out

    @staticmethod
    def direct(ops):
        if ops and ops[-1][0] in ('CALL', 'BRANCH', 'CBRANCH') and ops[-1][2][0][0] == 'ram':
            return ops[-1][2][0][1]
        return None

    def constant(self, va, size, meaning):
        raw, where = self.file.read(va, size)
        value = int.from_bytes(raw, 'little')
        page = va & -PAGE
        self.data[va] = dict(va=hex(va), bytes=size, meaning=meaning, file_value=hex(value), region=where,
                             guest_page=hex(page), mapped=page in self.mapped)
        return value

    def decide(self):
        nt = self.file.nt
        header = BASE + nt
        magic = self.constant(BASE, 2, 'e_magic')
        self.constant(BASE + 0x3c, 4, 'e_lfanew')
        signature = self.constant(header, 4, 'PE signature')
        optional = self.constant(header + 0x18, 2, 'optional-header magic')
        count32 = self.constant(header + 0x74, 4, 'NumberOfRvaAndSizes (PE32)')
        clr32 = self.constant(header + 0xe8, 4, 'CLR directory RVA (PE32 data directory 14)')
        matherr = self.constant(0xa141bc, 4, 'default-matherr flag')
        locale = self.constant(0xa141b8, 4, 'global-locale status')
        for va, name in ((0xa6b0e0, 'managed-app flag'), (0xa6b430, '_fmode source'), (0xa6b42c, '_commode source'),
                         (0xa74b0c, 'cached _adjust_fdiv'), (0xa74b1c, 'encoded onexit begin'),
                         (0xa74b20, 'encoded onexit end'), (0xa74b08, 'SSE2-available flag'),
                         (0xa14188, 'security cookie'), (0x9ef150, 'SEH scope enclosing level'),
                         (0x9ef154, 'SEH scope filter'), (0x9ef158, 'SEH scope handler')):
            self.constant(va, 4, name)
        check(self.file.read(0x9ef154, 8)[0] == struct.pack('<II', 0x695817, 0x695833), 'SEH scope record')
        table = 0x999b9c
        self.data[table] = dict(va=hex(table), bytes=0, meaning='RTC pointer range [begin,end): both bounds are this '
                                'address, so it is empty and never read', region='.rdata')

        def fact(va, condition, taken, basis):
            check(self.rows[va].get('transfer') == 'jcc', f'{va:#x} is not a decision')
            self.facts[va] = dict(condition=condition, pinned=taken, basis=basis)
        file, state = 'pinned file constant', 'file-initial .data; assumes no earlier guest write'
        fact(0x694ed1, 'u16[400000] == 0x5a4d', magic == 0x5a4d, file)
        fact(0x694ee6, 'u32[400000+e_lfanew] != 0x4550', signature != 0x4550, file)
        fact(0x694ef5, 'optional magic == 0x10b', optional == 0x10b, file)
        fact(0x694efd, 'optional magic != 0x20b', optional != 0x20b, file)
        fact(0x694f06, 'PE32+ NumberOfRvaAndSizes <= 14', None, 'PE32+ only; not on this PE32 file')
        fact(0x694f19, 'NumberOfRvaAndSizes <= 14', count32 <= 14, file)
        fact(0x694f82, 'u32[a141bc] != 0', matherr != 0, state)
        fact(0x694f9c, 'u32[a141b8] != 0xffffffff', locale != 0xffffffff, state)
        fact(0x69560e, 'begin >= end (0x999b9c, 0x999b9c)', True, 'immediate operands')
        fact(0x695614, 'slot is null', None, 'loop body; not reached for an empty range')
        fact(0x69561d, 'cursor < end', None, 'loop body; not reached for an empty range')
        fact(0x695752, '_controlfp_s returned 0', None, 'import result')
        fact(0x69586c, 'EFLAGS.ID did not toggle', None, 'guest CPU profile')
        fact(0x695895, 'CPUID.1:EDX bit 26 clear (or CPUID skipped)', None, 'guest CPU profile')
        fact(0x69589e, 'SSE2 probe returned 0', None, 'probe result')
        fact(0x695823, 'exception code == 0xc0000005', None, 'exception')
        fact(0x69582a, 'exception code == 0xc000001d', None, 'exception')
        missing = [hex(v) for v, r in self.rows.items() if r.get('transfer') == 'jcc' and v not in self.facts]
        check(not missing, f'unexplained decisions: {missing}')
        self.managed = clr32 != 0

    def barrier(self, va):
        """First reason the current checkout cannot retire this instruction, or None."""
        row = self.rows[va]
        common = dict(va=hex(va), instruction=row['text'], function=hex(row['owner']))
        if row['generator'] == 'stop':
            kind = 'import-call' if row['reason'].startswith('import:') else \
                   'import-data' if row['reason'].startswith('import-value:') else \
                   'undecoded-callee' if row['reason'] == 'call-unresolved-entry' else 'instruction'
            out = dict(common, kind=kind, reason=row['reason'], evidence='static generator rule')
            if row.get('callee'):
                out['target'] = hex(row['callee'])
            if CONTRACTS.get(va):
                out['contract'] = CONTRACTS[va]
            return out
        for address, size in row['reads'] + row['writes']:
            # Header reads are lowered as ordinary loads: sites.tsv will show no stop for them.
            pages = {p for p in range(address & -PAGE, address + size, PAGE)}
            if pages - self.mapped:
                return dict(common, kind='unmapped-memory', address=hex(address), bytes=size,
                            reason='lowered as native, but no guest page is supplied',
                            evidence='W4 image map and startup pages',
                            **({'contract': CONTRACTS[va]} if va in CONTRACTS else {}))
        if va in (0x694f55, 0x694f63, 0x694f6a):
            return dict(common, kind='import-owned-memory', reason='EAX is the address supplied by the preceding import',
                        evidence='P-Code operand')
        if va in (0x6955c0, 0x6955d4) and not {0x695801, 0x695844} <= set(self.compiler.frames):
            return dict(common, kind='relocated-return', reason='RET uses a different stack slot from the CALL; '
                        'current Step::ret requires the original', evidence='P-Code and call policy source')
        return None

    def bytes_only_barrier(self, va):
        row = self.rows[va]
        if row.get('import'):
            name = row['import']
            return dict(va=hex(va), instruction=row['text'], function=hex(row['owner']), kind='import-call',
                        reason='import:' + name, evidence='pinned bytes and import table',
                        contract={'MSVCR80.dll!_controlfp_s':
                                  'cdecl(NULL, 0x10000 /*PC_53*/, 0x30000 /*MCW_PC*/) -> EAX; must set the GUEST x87 '
                                  'precision control. Zero selects 0x695761.',
                                  'MSVCR80.dll!_invoke_watson':
                                  'cdecl(NULL,NULL,NULL,0,0); process-terminating failure path. Never resume.'}[name])
        return None

    def walk(self, root):
        """Order barriers as if each earlier one had satisfied its contract. Unknown decisions fork."""
        paths, budget = [], 2000

        def visit(va, stack, found, choices, seen):
            nonlocal budget
            while True:
                budget -= 1
                check(budget > 0, 'path budget exhausted')
                row = self.rows[va]
                check((va, stack) not in seen, 'loop on a selected path')
                seen = seen | {(va, stack)}
                item = self.bytes_only_barrier(va) if row['generator'] == 'absent' else self.barrier(va)
                if item:
                    found = found + [item]
                kind = row.get('transfer')
                if kind == 'tail':
                    if row['import'] in NORETURN:
                        paths.append(dict(choices=choices, end='noreturn:' + row['import'], barriers=found))
                        return
                    va, stack = stack[-1], stack[:-1]
                elif kind == 'ret':
                    if not stack:
                        paths.append(dict(choices=choices, end='initializer returns EAX=0', barriers=found))
                        return
                    va, stack = stack[-1], stack[:-1]
                elif kind == 'call' and row.get('callee'):
                    va, stack = row['callee'], (*stack, row['next'][0])
                elif kind == 'jcc':
                    fact = self.facts[va]
                    if fact['pinned'] is None:
                        # Correlated in the body: a skipped/clear probe leaves zero, a successful one returns one.
                        previous = {c['va']: c['taken'] for c in choices}
                        options = (True, False)
                        if va == 0x695895 and previous.get('0x69586c'):
                            options = (True,)
                        if va == 0x69589e:
                            options = (False,)
                        for taken in options:
                            visit(row['next'][0 if taken else 1], stack, found,
                                  choices + [dict(va=hex(va), condition=fact['condition'], taken=taken)], seen)
                        return
                    va = row['next'][0 if fact['pinned'] else 1]
                else:
                    va = row['next'][0]
        visit(root, (), [], [], frozenset())
        return paths

    def blocks(self):
        leaders = {int(f['entry'], 16) for f in self.functions}
        for va, row in self.rows.items():
            if row.get('transfer'):
                leaders |= {n for n in row['next'] if n in self.rows}
            if not any(p in self.rows and p + self.rows[p]['size'] == va for p in range(va - 15, va)):
                leaders.add(va)
        out, order = [], sorted(self.rows)
        for start in (v for v in order if v in leaders):
            va, effects = start, []
            while True:
                row = self.rows[va]
                item = self.bytes_only_barrier(va) if row['generator'] == 'absent' else self.barrier(va)
                if item:
                    effects.append(item)
                effects += [dict(va=hex(va), kind='global-write', address=hex(a), bytes=n) for a, n in row['writes']]
                effects += [dict(va=hex(va), kind='image-read', address=hex(a), bytes=n) for a, n in row['reads']
                            if a not in self.compiler.imports]
                end = va + row['size']
                if row.get('transfer') or end in leaders or end not in self.rows:
                    break
                va = end
            edges, kind = [], row.get('transfer')
            if kind == 'jcc':
                fact = self.facts[va]
                for i, taken in enumerate((True, False)):
                    selected = 'unknown' if fact['pinned'] is None else 'selected' if fact['pinned'] == taken else 'not-selected'
                    edges.append(dict(to=hex(row['next'][i]), when=taken, status=selected))
            elif kind == 'call':
                edges.append(dict(to=hex(row['callee']) if row.get('callee') else row.get('import', 'indirect'),
                                  kind='call', resume=hex(row['next'][0])))
            elif kind == 'tail':
                edges.append(dict(to=row['import'], kind='tail', returns=row['import'] not in NORETURN))
            elif kind == 'ret':
                edges.append(dict(kind='return'))
            else:
                edges.append(dict(to=hex(row['next'][0]), kind='jump' if kind else 'fall'))
            block = dict(id=hex(start), function=hex(row['owner']), end_exclusive=hex(end), effects=effects, edges=edges)
            if kind == 'jcc':
                block['decision'] = dict(va=hex(va), **self.facts[va])
            if row['generator'] == 'absent':
                block['coverage'] = 'bytes-only'
            out.append(block)
        return out


def build(repo):
    raw = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    check(sha(raw) == IMAGE, 'wrong client')
    return assemble(repo, raw)


def assemble(repo, raw):
    sys.path[:0] = [str(repo / 'tools'), str(repo / 'tools/lift/whole')]
    import generate
    from ghidra_listing import Listing
    import frame_rules
    export = repo / 'runs/sho-bringup-913311e/export'
    table = (export / 'functions.tsv').read_bytes()
    check(sha(table) == FUNCTIONS, 'wrong W5 function map')
    listing = Listing(export / 'indexed')
    check(listing.index['artifacts']['sho.text.jsonl.gz'] == LISTING, 'wrong W5 listing')
    layout = generate.Layout(csv.DictReader(table.decode().splitlines(), delimiter='\t'))
    policy = generate.security_stops(repo / 'tools/offline/checkpoints.tsv')
    compiler = generate.Compiler(layout, raw, policy, generate.import_names(raw),
                                 frames=frame_rules.collect(export, layout))
    data = json.loads((repo / 'runs/sho-whole-913311e/generated/image_data.json').read_bytes())
    check(data['image_sha256'] == IMAGE and {s['name'] for s in data['sections']} == SECTION_RIGHTS, 'wrong W4 image map')
    mapped = {page for s in data['sections'] for page in
              range(int(s['va'], 16), int(s['va'], 16) + s['virtual_size'], PAGE)}
    check(len(mapped) == data['pages'], 'incomplete W4 page expansion')
    graph = Graph(compiler, File(raw), listing, mapped)
    with (repo / 'tools/lift/whole/services.tsv').open() as f:
        services = {int(r['slot'], 16) for r in csv.DictReader(f, delimiter='\t')}
    names = {name: slot for slot, name in compiler.imports.items()}
    paths = {hex(r): graph.walk(r) for r in ROOTS}
    used = {b['reason'].split(':', 1)[1] for ps in paths.values() for p in ps for b in p['barriers'] if 'import:' in b['reason'] or 'import-value:' in b['reason']}
    imports = []
    for va, row in sorted(graph.rows.items()):
        if row.get('import'):
            name = row['import']
            imports.append(dict(name=name, slot=hex(names[name]), site=hex(va),
                                use='data' if row['reason'].startswith('import-value') else 'call',
                                on_a_considered_path=name in used, in_service_ledger=names[name] in services))
    sources = [repo / 'tools' / p for p in ('ghidra_listing.py', 'lift/whole/generate.py', 'lift/integer/emit.py',
               'lift/whole/frame_rules.py', 'lift/whole/services.tsv', 'lift/whole/program.cpp', 'lift/whole/main.cpp', 'offline/checkpoints.tsv')]
    first = {}
    for root, items in paths.items():
        heads = {json.dumps(p['barriers'][0], sort_keys=True) for p in items}
        check(len(heads) == 1, 'paths disagree about the first refusal')
        first[root] = json.loads(heads.pop())
    return dict(
        schema=1, scope='static only; conditional on the C initializer dispatch having already been authorized',
        inputs=dict(client=IMAGE, w5_functions=FUNCTIONS, w5_listing=LISTING,
                    checkout={p.relative_to(repo).as_posix(): sha(p.read_bytes()) for p in sources}),
        order=dict(helper='MSVCR80.dll!_initterm_e', call_site='0x694d78', slots=['0x8a68d8', '0x8a68dc'],
                   rule='0x6958aa follows only after 0x694ec8 returns zero',
                   nonzero_result='0x694eb6; neither initializer has a returning path with EAX != 0'),
        first_unsupported=first, paths=paths, functions=graph.functions, blocks=graph.blocks(),
        data=[graph.data[k] for k in sorted(graph.data)], imports=imports,
        exception_edge=dict(
            site='0x69580a', scope='0x9ef150', filter='0x695817', handler='0x695833', resume='0x69583a',
            accepts=['0xc0000005', '0xc000001d'], accepted_result='probe returns 0; 0xa74b08 = 0',
            otherwise='EXCEPTION_CONTINUE_SEARCH', support='no guest exception dispatch; not in paths'),
        derived=dict(managed_app=int(graph.managed), header_page='0x400000', header_page_mapped=BASE in mapped))


def compare(graph, path):
    """Join static stops with a generated sites.tsv. Bytes-only callees must have no row there."""
    ranges = {kind: [(int(a, 16), int(b, 16)) for f in graph['functions'] if f['coverage'] == kind for a, b in f['ranges']]
              for kind in ('w5-listed', 'bytes-only')}
    expected = {e['va']: e['reason'] for b in graph['blocks'] for e in b['effects']
                if e.get('evidence') == 'static generator rule'}
    actual = {}
    with path.open(encoding='ascii', newline='') as source:
        for row in csv.DictReader(source, delimiter='\t'):
            va = int(row['va'], 16)
            check(not any(a <= va < b for a, b in ranges['bytes-only']), f'{va:#x} is now decoded')
            if row['kind'] == 'stop' and any(a <= va < b for a, b in ranges['w5-listed']):
                actual[row['va']] = row['reason']
    check(actual == expected, f'stop sets differ: {sorted(actual.items() ^ expected.items())}')
    return len(actual)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--check', type=Path, help='compare with an existing graph instead of printing')
    parser.add_argument('--sites', type=Path, help='also compare stops with a generated sites.tsv')
    args = parser.parse_args()
    graph = build(args.repo.resolve())
    if args.sites:
        print(f'{compare(graph, args.sites)} generated stops match', file=sys.stderr)
    text = json.dumps(graph, indent=1) + '\n'
    if args.check:
        check(args.check.read_text(encoding='utf-8') == text, 'graph is not reproducible from these inputs')
        print('graph matches')
    else:
        sys.stdout.write(text)


if __name__ == '__main__':
    main()
