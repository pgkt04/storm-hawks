"""Synthetic positives and mutations for check.py. No client, generated or built file is read."""
from collections import Counter
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import check_seals as C

TOKEN, MOVE = 0x8a46bc, 0x8a4590
A, B = 0x410000, 0x420100
OUTSIDE = 0x430000
LOAD = A + 1              # both owners start with one unrelated instruction
USE = LOAD + 8            # first strtok use


def program():
    """Two invented owners: a looping two-argument use and a three-argument use, each used twice."""
    rows = []

    def add(form, raw, ops):
        pc = rows[-1][0] + rows[-1][1] if rows and rows[-1][4] == owner else owner
        rows.append([pc, len(raw), form, ops(pc) if callable(ops) else ops, owner, raw])

    def push(reg):
        tmp = ['unique', 100, 4]
        add('PUSH', bytes((0x50 + reg,)), [['COPY', tmp, [['register', reg * 4, 4]]], ['INT_SUB', C.ESP, [C.ESP, C.FOUR]],
                                           ['STORE', None, [C.RAM, C.ESP, tmp]]])

    def use(reg, count):
        tmp = ['unique', 200, 4]
        for i in range(count):
            push(i)
        add('CALL', bytes((0xff, 0xd0 | reg)), lambda pc: [
            ['COPY', tmp, [['register', reg * 4, 4]]], ['INT_SUB', C.ESP, [C.ESP, C.FOUR]],
            ['STORE', None, [C.RAM, C.ESP, ['const', pc + 2, 4]]], ['CALLIND', None, [tmp]]])
        add('ADD', bytes((0x83, 0xc4, 4 * count)), [['INT_ADD', C.ESP, [C.ESP, ['const', 4 * count, 4]]]])

    def load(reg, slot):
        add('MOV', bytes((0x8b, 5 | reg << 3)) + struct.pack('<I', slot), [['COPY', ['register', reg * 4, 4], [['ram', slot, 4]]]])

    owner = A
    add('NOP', b'\x90', [])
    load(7, TOKEN)
    use(7, 2)
    add('JZ', b'\x74\xf7', [['CBRANCH', None, [['ram', LOAD + 6, 4], ['register', 518, 1]]]])
    use(7, 2)
    add('RET', b'\xc3', [['RETURN', None, [['const', 0, 4]]]])
    owner = B
    add('NOP', b'\x90', [])
    load(3, MOVE)
    use(3, 3)
    use(3, 3)
    add('RET', b'\xc3', [['RETURN', None, [['const', 0, 4]]]])
    owner = OUTSIDE
    add('MOV', b'\x8b\x2d' + struct.pack('<I', TOKEN), [['COPY', ['register', 20, 4], [['ram', TOKEN, 4]]]])
    add('CALL', b'\xff\xd5', [['CALLIND', None, [['register', 20, 4]]]])
    add('JMP', b'\xeb\x00', [['BRANCH', None, [['ram', OUTSIDE, 4]]]])
    return rows


RUNTIME = {'whole/text_calls.hpp': C.TEXT_CALLS} | {
    path: '#pragma once\n' + '\nvoid filler();\n'.join(fragments) for path, fragments in C.GUARDS.items()}


def fixture():
    rows = program()
    grants, load = [C.GRANT_FIELDS], None
    names = {A: (TOKEN, 28, 'MSVCR80.dll!strtok'), B: (MOVE, 12, 'MSVCR80.dll!memmove')}
    sites, bodies, kinds = [C.SITES], {}, Counter()
    for pc, size, form, ops, owner, raw in rows:
        kind, target, reason = 'native', '', ''
        if owner in names and raw[0] in (0x8b, 0xff):
            slot, reg, name = names[owner]
            kind = 'bind' if raw[0] == 0x8b else 'invoke'
            load = pc if kind == 'bind' else load
            grants.append(f'{pc:#x}\t{kind}\t{owner:#x}\t{load:#x}\t{slot:#x}\t{reg}\t{name}\t{size}\t{raw.hex()}')
        elif owner == OUTSIDE and form != 'JMP':
            kind, reason = 'stop', 'not-reviewed'
        elif form in ('JZ', 'JMP'):
            kind, target = 'branch', hex(ops[-1][2][0][1])
        elif form == 'RET':
            kind = 'ret'
        kinds[kind] += 1
        sites.append(f'{pc:#x}\t{size}\t{len(ops)}\t{owner:#x}\t{form}\t{kind}\t{target}\t{reason}')
        bodies.setdefault(owner, []).append((pc, size, kind))
    e = C.Evidence(code=None, imports={TOKEN: 'MSVCR80.dll!strtok', MOVE: 'MSVCR80.dll!memmove'}, grants='\n'.join(grants) + '\n',
                   functions='entry_va\tthunk\tinclusive_ranges\n' + ''.join(
                       f'{o:08x}\t0\t{o:08x}-{v[-1][0] + v[-1][1] - 1:08x}\n' for o, v in bodies.items()),
                   listing=None, denied=set(), sites='\n'.join(sites) + '\n', services='va\tservice\timport\n', kinds=dict(kinds),
                   cmake='set(WHOLE_SOURCES\n' + ''.join(f'  "${{CMAKE_CURRENT_LIST_DIR}}/{n}"\n' for n in
                         ('bands/00410000.cpp', 'bands/00420000.cpp', 'bands/00430000.cpp', 'program.cpp')) + ')\n',
                   source=None, runtime=None)
    e.pcode = [r[:4] for r in rows]
    e.image = {r[0]: r[5] for r in rows}
    e.code = lambda va, size: e.image[va][:size]
    e.listing = lambda spans: [r for r in e.pcode if any(a <= r[0] <= b for a, b in spans)]
    e.rows = C.table(e)
    e.files = {'program.cpp': 'static constinit const Block blocks[] = {\n' + ''.join(
        f'{{{o:#x},{v[-1][0] + v[-1][1]:#x},{o:#x},&fn_{o:08x}}},\n' for o, v in bodies.items()) + '};\n'}
    ops = {r[0]: len(r[3]) for r in rows}
    for o, v in bodies.items():
        text = '#include "service.hpp"\n#include "text_calls.hpp"\nnamespace whole {\n'
        text += f'Transfer fn_{o:08x}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'
        for pc, size, kind in v:
            line = e.rows[pc].statement if pc in e.rows else f'op(m,{pc:#x});'
            text += f'case {pc:#x}:\n// guest {pc:#x} size={size} ops={ops[pc]} kind={kind}\n{line}\n'
        e.files[f'bands/{o:08x}.cpp'[:10] + '0000.cpp'] = text + 'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n}\n'
    e.source = e.files.__getitem__
    e.headers = dict(RUNTIME)
    e.runtime = e.headers.__getitem__
    link(e)
    return e


BIND, INVOKE, TEXT = 0x9000, 0x9100, 0x1000


def link(e, patch=lambda row, parts: parts):
    """Encode the expected Win64 -O0 calls. `patch` may edit one row's argument pieces."""
    text, names = bytearray(b'\xcc' * 0x9000), []
    for index, owner in enumerate((A, B)):
        rva = TEXT + 0x1000 * index
        names.append((rva, f'whole::fn_{owner:08x}(whole::Client&, unsigned int)'))
        at = rva - TEXT
        body = bytearray(b'\x48\x81\xec\x58\x01\0\0\x48\x89\x8c\x24\x40\x01\0\0')
        for i, row in enumerate(r for r in e.rows.values() if r.owner == owner):
            base = 0x20 + 24 * i
            wide = base + 16 > 0x7f

            def slot(short, long, disp):
                return long + struct.pack('<I', disp) if wide else short + bytes((disp,))
            parts = [b'\x48\x8b\x8c\x24\x40\x01\0\0']
            parts += [slot(b'\xc7\x44\x24', b'\xc7\x84\x24', base + 4 * n) + struct.pack('<I', w) for n, w in enumerate(row.words)]
            parts += [b'\xba' + struct.pack('<I', row.owner), b'\x41\xb8' + struct.pack('<I', row.pc),
                      slot(b'\x4c\x8d\x4c\x24', b'\x4c\x8d\x8c\x24', base)]
            body += b''.join(patch(row, parts))
            goal = BIND if row.role == 'bind' else INVOKE
            body += b'\xe8' + struct.pack('<i', goal - (rva + len(body) + 5))
        text[at:at + len(body)] = body
    names += [(BIND, 'whole::text_calls::bind(whole::Client&, unsigned int, unsigned int, pcode::integer::ImportDefinition const&)'),
              (INVOKE, 'whole::text_calls::invoke(whole::Client&, unsigned int, unsigned int, whole::text_calls::Use const&)')]
    e.linked = TEXT, bytes(text), ''.join(f'{rva:08x} 00000000     0                 {name}\n' for rva, name in names)


def swap(attr, old, new, count=1):
    def change(e):
        text = getattr(e, attr)
        assert old in text, old
        setattr(e, attr, text.replace(old, new, count))
    return change


def edit(store, key, old, new):
    def change(e):
        assert old in getattr(e, store)[key], old
        getattr(e, store)[key] = getattr(e, store)[key].replace(old, new, 1)
    return change


def pcode(pc, new):
    def change(e):
        row = next(r for r in e.pcode if r[0] == pc)
        row[3] = new(row[3])
    return change


def relink(role, position, new):
    def change(e):
        def patch(row, parts):
            if row.role == role and row.owner == A and row.pc in (LOAD, USE):
                parts[position] = new(parts[position])
            return parts
        link(e, patch)
    return change


BAND = 'bands/00410000.cpp'
TOUCH = ['COPY', ['unique', 1, 4], [['register', 28, 4]]]
ROW = f'{USE:#x}\t2\t4\t{A:#x}\tCALL\tinvoke\t\t'
STATEMENT = f'text_calls::invoke(m,{A:#x},{USE:#x},text_calls::Use{{text_calls::Definition{{{A:#x},{LOAD:#x},0x8a46bc,28}},{USE:#x}}});'
NEGATIVE = {
    # client identity
    'client bytes': ('bytes', lambda e: e.image.__setitem__(USE, b'\xff\xd6')),
    'import swapped': ('import', lambda e: e.imports.update({TOKEN: 'MSVCR80.dll!strchr'})),
    'denied site': ('policy', lambda e: e.denied.add(USE)),
    'grant without its load': ('grant', swap('grants', f'invoke\t{A:#x}\t{LOAD:#x}', f'invoke\t{A:#x}\t{LOAD + 6:#x}')),
    'grant row removed': ('grant', lambda e: setattr(e, 'grants', '\n'.join(e.grants.splitlines()[:-1]))),
    'volatile register': ('import', swap('grants', '\t28\t', '\t0\t')),
    'thunk owner': ('owner', swap('functions', f'{A:08x}\t0', f'{A:08x}\t1')),
    # local flow
    'register read before use': ('flow', pcode(LOAD + 7, lambda ops: [TOUCH] + ops)),
    'register overwritten before use': ('flow', pcode(LOAD + 6, lambda ops: [['COPY', ['register', 29, 1], [['const', 0, 1]]]] + ops)),
    'jump into the live range': ('flow', swap('sites', f'JMP\tbranch\t{OUTSIDE:#x}', f'JMP\tbranch\t{LOAD + 6:#x}')),
    'jump past the load': ('flow', pcode(B, lambda ops: [['CBRANCH', None, [['ram', B + 8, 4], ['register', 518, 1]]]] + ops)),
    'load p-code differs': ('pcode', pcode(LOAD, lambda ops: [['COPY', ['register', 28, 4], [['ram', MOVE, 4]]]])),
    'wrong saved return': ('pcode', pcode(USE, lambda ops: ops[:2] + [['STORE', None, [C.RAM, C.ESP, ['const', USE + 6, 4]]]] + ops[3:])),
    'argument slot overwritten': ('arguments', pcode(LOAD + 7, lambda ops: [['STORE', None, [C.RAM, C.ESP, ['const', 0, 4]]]])),
    'wrong cleanup': ('cleanup', lambda e: e.image.__setitem__(USE + 2, b'\x83\xc4\x0c')),
    # site ledger
    'use still stopped': ('site-row', swap('sites', ROW, ROW.replace('invoke\t\t', 'stop\t\tx'))),
    'use called a service': ('site-row', swap('sites', ROW, ROW.replace('invoke', 'service'))),
    'extra invoke': ('new-authority', swap('sites', 'CALL\tstop\t\tnot-reviewed', 'CALL\tinvoke\t\t')),
    'extra native register call': ('new-authority', swap('sites', 'CALL\tstop\t\tnot-reviewed', 'CALL\tcall\t\t')),
    'extra slot load': ('new-authority', swap('sites', 'MOV\tstop\t\tnot-reviewed', 'MOV\tnative\t\t')),
    'listed as service': ('services', swap('services', 'import\n', f'import\n{USE:#x}\tstring_token\tMSVCR80.dll!strtok\n')),
    'kind totals': ('kinds', lambda e: e.kinds.update(invoke=3, service=1)),
    # generated C++
    'wrong use pc': ('statement', edit('files', BAND, STATEMENT, STATEMENT.replace(f',{USE:#x}}}', f',{USE + 9:#x}}}'))),
    'wrong slot': ('statement', edit('files', BAND, STATEMENT, STATEMENT.replace('0x8a46bc', '0x8a4590'))),
    'commented statement': ('statement', edit('files', BAND, STATEMENT, '//' + STATEMENT)),
    'spliced comment': ('statement', edit('files', BAND, 'kind=invoke\n', 'kind=invoke\\\n')),
    'conditional text': ('statement', edit('files', BAND, STATEMENT, '#if 0\n' + STATEMENT + '\n#endif')),
    'return before resume': ('statement', edit('files', BAND, STATEMENT + '\n', STATEMENT + '\nreturn {};\n')),
    'repeated statement': ('new-authority', edit('files', BAND, 'default:', STATEMENT + '\ndefault:')),
    'binding in another source': ('new-authority', edit('files', 'bands/00430000.cpp', 'op(m,0x430006);', 'text_calls::invoke(m,0,0,{});')),
    'inactive band': ('statement', swap('cmake', '  "${CMAKE_CURRENT_LIST_DIR}/bands/00420000.cpp"\n', '')),
    'wrong dispatched block': ('statement', edit('files', 'program.cpp', f'{A:#x},&fn', f'{B:#x},&fn')),
    # runtime side
    'slot switch extended': ('runtime', edit('headers', 'whole/text_calls.hpp', 'default:', 'case 0x008a46b0: return Service::string_token;\n default:')),
    'unchecked App bind': ('runtime', edit('headers', 'whole/text_calls.hpp', 'check_app_strchr_bind(m, pc);', '(void)pc;')),
    'any App PC': ('runtime', edit('headers', 'whole/service.cpp', ' && pc == 0x623e4f', '')),
    'bypassed App frame': ('runtime', edit('headers', 'whole/service.cpp', 'app_strchr(m, frame);', 'frame.set_result(0);')),
    'definition check removed': ('runtime', edit('headers', 'whole/service.cpp', '||\n        !step.holds_import(def)', '')),
    'owner crossing allowed': ('runtime', edit('headers', 'whole/program.cpp', 'block.owner != sealed', 'false')),
    'sealed read allowed': ('runtime', edit('headers', 'integer/machine.hpp', '!clears_opaque && machine.opaque', 'false && machine.opaque')),
    'second seal writer': ('runtime', edit('headers', 'integer/machine.hpp', 'void filler();', 'void f() { machine.opaque = {}; }')),
    'guard disabled by macro': ('runtime', edit('headers', 'integer/machine.hpp', 'void filler();', '#define opaque other')),
    # linked image
    'linked pc': ('linked-call', relink('invoke', -2, lambda b: b[:2] + struct.pack('<I', USE + 9))),
    'linked owner': ('linked-call', relink('bind', -3, lambda b: b'\xba' + struct.pack('<I', B))),
    'linked slot word': ('linked-call', relink('bind', 3, lambda b: b[:-4] + struct.pack('<I', MOVE))),
    'linked word misplaced': ('linked-call', relink('bind', 3, lambda b: b[:3] + bytes((b[3] + 8,)) + b[4:])),
    'linked aggregate address': ('linked-call', relink('bind', -1, lambda b: b[:-1] + bytes((b[-1] + 4,)))),
    'linked client': ('linked-call', relink('bind', 0, lambda b: b[:4] + struct.pack('<I', 0x148))),
    'linked call missing': ('linked-call', lambda e: setattr(e, 'linked', (TEXT, e.linked[1].replace(b'\x41\xb8' + struct.pack('<I', USE), b'\x90' * 6)[:0x1000] + b'\xcc' * 0x8000, e.linked[2]))),
    'linked extra call': ('linked-call', lambda e: setattr(e, 'linked', (TEXT, e.linked[1][:0x3000] + b'\xe8' + struct.pack('<i', INVOKE - TEXT - 0x3005) + e.linked[1][0x3005:], e.linked[2]))),
    'linked jump': ('linked-call', lambda e: setattr(e, 'linked', (TEXT, e.linked[1][:0x3000] + b'\xe9' + struct.pack('<i', INVOKE - TEXT - 0x3005) + e.linked[1][0x3005:], e.linked[2]))),
    'linked symbol absent': ('link', lambda e: setattr(e, 'linked', (*e.linked[:2], e.linked[2].replace('text_calls::bind', 'text_calls::other')))),
}


class RegisterCheck(unittest.TestCase):
    def test_accepts_exact_bindings(self):
        report = C.check(fixture())
        self.assertEqual(report['linked'].keys(), {b['pc'] for b in report['bindings']})
        self.assertEqual([len(u['arguments']) for u in report['uses'].values()], [2, 2, 3, 3])

    def test_function_label_is_not_a_binding(self):
        e = fixture()
        edit('files', 'bands/00430000.cpp', 'Transfer ', '// std::bind (entry 0x430000)\nTransfer ')(e)
        self.assertTrue(C.check(e)['ok'])

    def test_source_only_reports_no_link_proof(self):
        e = fixture()
        e.linked = None
        self.assertIsNone(C.check(e)['linked'])

    def test_app_pair_is_not_slot_authority(self):
        e = fixture()
        e.imports[C.APP_SLOT] = C.APP_NAME
        load = '0x623e3e\tbind\t0x623e00\t0x623e3e\t0x8a46b0\t12\tMSVCR80.dll!strchr\t6\t8b1db0468a00\n'
        call = '0x623e4f\tinvoke\t0x623e00\t0x623e3e\t0x8a46b0\t12\tMSVCR80.dll!strchr\t2\tffd3\n'
        e.image.update({C.APP_LOAD: bytes.fromhex('8b1db0468a00'), C.APP_USE: b'\xff\xd3', 0x623f00: b'\xff\xd3'})
        e.grants += load + call
        self.assertEqual(set(C.table(e)) - e.rows.keys(), {C.APP_LOAD, C.APP_USE})
        e.grants += call.replace('0x623e4f', '0x623f00')
        with self.assertRaisesRegex(C.Reject, 'unreviewed strchr'):
            C.table(e)

    def test_direct_app_call_cannot_become_a_service(self):
        e = fixture()
        va = OUTSIDE
        old = f'{va:#x}\t6\t1\t{va:#x}\tMOV\tstop\t\tnot-reviewed'
        self.assertIn(old, e.sites)
        e.sites = e.sites.replace(old, f'{va:#x}\t6\t4\t{va:#x}\tCALL\tservice\t\t')
        e.image[va] = bytes.fromhex('ff15b0468a00')
        with self.assertRaisesRegex(C.Reject, 'direct strchr'):
            C.check(e)

    def test_app_spills_cannot_replace_arguments(self):
        # Synthetic stack-tuples only; validate structure, never apply an operation.
        esp, ram = C.ESP, C.RAM
        addr, val = ['unique', 30208, 4], ['unique', 41728, 4]
        def spill(offset, source):
            return 4, 'MOV', [['INT_ADD', addr, [['const', offset, 4], esp]], ['COPY', val, [['register', source, 4]]],
                              ['STORE', None, [ram, addr, val]]]
        def push(n, source):
            return n, 'PUSH', [['COPY', val, [source]], ['INT_SUB', esp, [esp, C.FOUR]], ['STORE', None, [ram, esp, val]]]
        row = C.Row(C.APP_USE, 'invoke', C.APP_OWNER, C.APP_LOAD, C.APP_SLOT, 12, C.APP_NAME, 2, 'ffd3')
        code = {0x623e44: push(2, ['const', 47, 4]), 0x623e46: push(1, ['register', 20, 4]),
                0x623e47: spill(44, 28), 0x623e4b: spill(32, 0)}
        preds = {pc + size: {pc} for pc, (size, _, _) in code.items()}
        self.assertEqual(C.arguments(row, code, preds, set(), 2), ['0x623e46', '0x623e44'])
        for offset, source in [(4, 0), (32, 12), (0xfffffffc, 0)]:
            code[0x623e4b] = spill(offset, source)
            with self.subTest(offset=offset, source=source), self.assertRaisesRegex(C.Reject, 'unreviewed spill'):
                C.arguments(row, code, preds, set(), 2)
    def test_argument_setup_order_is_free(self):
        e = fixture()
        link(e, lambda row, parts: parts[::-1])
        self.assertEqual(len(C.check(e)['linked']), 6)

    def test_mutations_reject(self):
        for name, (code, change) in NEGATIVE.items():
            with self.subTest(name):
                e = fixture()
                change(e)
                with self.assertRaises(C.Reject) as caught:
                    C.check(e)
                self.assertEqual(caught.exception.code, code, str(caught.exception))


if __name__ == '__main__':
    unittest.main()
