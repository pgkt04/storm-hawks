"""Prove the one direct MSVCR80.dll!_controlfp_s call and the stop behind its failure branch.

Inert PE, listing and owner bytes only; nothing is loaded or executed. Addresses are found from the
import slots, never supplied. Bytes are decoded by a decoder for only these eleven encodings, its P-Code
must equal the exported listing exactly, and a two-path stack walk over that P-Code derives the
arguments, the cleanup and the return. _invoke_watson ends a path: it is given no resume.
"""
import argparse
import csv
import gzip
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

MODULE, CONTROL, WATSON = 'MSVCR80.dll', '_controlfp_s', '_invoke_watson'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FUNCTIONS_SHA = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
CONTROL_ARGS = [0, 0x10000, 0x30000]    # currentControl = NULL, _PC_53, _MCW_PC
WATSON_ARGS = [0] * 5
CALL_AT, BODY = 14, 41                  # the CALL's offset in its body, and the body size
READ, WRITE, EXECUTE = 0x40000000, 0x80000000, 0x20000000
EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI = (['register', n, 4] for n in range(0, 32, 4))
CF, PF, ZF, SF, OF = (['register', n, 1] for n in (512, 514, 518, 519, 523))


class Refuse(Exception):
    pass


def require(ok, why):
    if not ok:
        raise Refuse(why)


def const(value, size=4):
    return ['const', value, size]


def unique(offset, size=4):
    return ['unique', offset, size]


def exact(value):
    # Python equality would accept true or 1.0 for 1.
    return json.dumps(value)


# --- bytes to P-Code -------------------------------------------------------------------------------

def decode(code, va, ram_id):
    """Rows for a complete run of the admitted encodings. Anything else is refused."""
    ram, rows, at = ['const', ram_id, 8], [], 0

    def push(value):
        return [['INT_SUB', ESP, [ESP, const(4)]], ['STORE', None, [ram, ESP, value]]]

    def signs(value):
        masked, count, odd = unique(301056), unique(301312, 1), unique(301568, 1)
        return [['INT_SLESS', SF, [value, const(0)]], ['INT_EQUAL', ZF, [value, const(0)]],
                ['INT_AND', masked, [value, const(255)]], ['POPCOUNT', count, [masked]],
                ['INT_AND', odd, [count, const(1, 1)]], ['INT_EQUAL', PF, [odd, const(0, 1)]]]

    clear = [['COPY', CF, [const(0, 1)]], ['COPY', OF, [const(0, 1)]]]
    while at < len(code):
        pc, rest = va + at, code[at:]
        one, two = rest[:1], rest[:2]
        if one == b'\x56':
            size, form, ops = 1, 'PUSH', [['COPY', unique(267520), [ESI]], *push(unique(267520))]
        elif one == b'\x68' and len(rest) >= 5:
            size, form = 5, 'PUSH'
            ops = [['COPY', unique(544512), [const(struct.unpack_from('<I', rest, 1)[0])]], *push(unique(544512))]
        elif two == b'\x33\xf6':
            size, form, ops = 2, 'XOR', [*clear, ['INT_XOR', ESI, [ESI, ESI]], *signs(ESI)]
        elif one == b'\xe8' and len(rest) >= 5:
            size, form = 5, 'CALL'
            target = pc + 5 + struct.unpack_from('<i', rest, 1)[0] & 0xffffffff
            ops = [*push(const(pc + 5)), ['CALL', None, [['ram', target, 4]]]]
        elif two == b'\x83\xc4' and len(rest) >= 3 and rest[2] < 128:
            size, form, amount = 3, 'ADD', const(rest[2])
            ops = [['INT_CARRY', CF, [ESP, amount]], ['INT_SCARRY', OF, [ESP, amount]],
                   ['INT_ADD', ESP, [ESP, amount]], *signs(ESP)]
        elif two == b'\x85\xc0':
            size, form = 2, 'TEST'
            ops = [*clear, ['INT_AND', unique(673280), [EAX, EAX]], *signs(unique(673280))]
        elif one == b'\x74' and len(rest) >= 2:
            size, form = 2, 'JZ'
            ops = [['CBRANCH', None, [['ram', pc + 2 + struct.unpack_from('<b', rest, 1)[0], 4], ZF]]]
        elif one == b'\x5e':
            size, form = 1, 'POP'
            ops = [['COPY', unique(541440), [const(0)]], ['LOAD', unique(541440), [ram, ESP]],
                   ['INT_ADD', ESP, [ESP, const(4)]], ['COPY', ESI, [unique(541440)]]]
        elif one == b'\xc3':
            size, form, target = 1, 'RET', ['register', 644, 4]
            ops = [['LOAD', target, [ram, ESP]], ['INT_ADD', ESP, [ESP, const(4)]], ['RETURN', None, [target]]]
        elif two == b'\xff\x25' and len(rest) >= 6:
            size, form = 6, 'JMP'
            ops = [['BRANCHIND', None, [['ram', struct.unpack_from('<I', rest, 2)[0], 4]]]]
        else:
            raise Refuse(f'encoding:+{at}')
        rows.append([pc, size, form, ops])
        at += size
    return rows


# --- P-Code to stack contract ----------------------------------------------------------------------

class State:
    """Known values are (base, offset): base None is a number, 'esp' the entry ESP, others opaque."""

    def __init__(self):
        self.nodes = {tuple(r): (f'r{r[1]}', 0) for r in (EAX, ECX, EDX, EBX, EBP, ESI, EDI)}
        self.nodes[tuple(ESP)] = ('esp', 0)
        self.stack, self.trace, self.lowest = {}, [], 0

    def fork(self):
        other = State()
        other.nodes, other.stack = dict(self.nodes), dict(self.stack)
        other.trace, other.lowest = list(self.trace), self.lowest
        return other

    def read(self, node):
        if node[0] == 'const':
            return None, node[1]
        require(tuple(node) in self.nodes, 'unknown-value')
        return self.nodes[tuple(node)]

    def slot(self, node):
        base, offset = self.read(node)
        require(base == 'esp' and offset % 4 == 0, 'not-stack-address')
        return offset

    def load(self, offset):
        # Only the return word is caller data here. Popped or callee-owned words are unknown.
        if offset == 0 and offset not in self.stack:
            return 'return', 0
        require(offset in self.stack, 'unknown-stack-word')
        return self.stack[offset]

    def op(self, code, out, inputs):
        if code == 'STORE':
            offset = self.slot(inputs[1])
            require(offset < 0, 'store-above-frame')
            self.stack[offset] = self.read(inputs[2])
            self.lowest = min(self.lowest, offset)
            return
        value = None
        if code == 'COPY':
            value = self.read(inputs[0])
        elif code == 'LOAD':
            value = self.load(self.slot(inputs[1]))
        elif code in ('INT_ADD', 'INT_SUB'):
            (base, a), (other, b) = map(self.read, inputs)
            require(other is None, 'pointer-arithmetic')
            value = base, a + b if code == 'INT_ADD' else a - b
        elif code == 'INT_XOR' and inputs[0] == inputs[1]:
            value = None, 0
        elif code == 'INT_AND' and inputs[0] == inputs[1]:
            value = self.read(inputs[0])
        elif code == 'INT_EQUAL' and out == ZF and inputs[1] == const(0):
            value = 'zero', self.read(inputs[0])
        self.nodes.pop(tuple(out), None)
        if value is not None:
            self.nodes[tuple(out)] = value

    def words(self, count, resume):
        """The outgoing argument words of a CALL that has already pushed its return address."""
        top = self.slot(ESP)
        require(self.load(top) == (None, resume), 'return-word')
        out = []
        for i in range(1, count + 1):
            require(top + 4 * i < 0, 'argument-above-frame')
            base, value = self.load(top + 4 * i)
            require(base is None, 'argument-not-constant')
            out.append(value)
        return out


def walk(rows, control, watson):
    """All paths from entry. One must return balanced after a zero result, one must stop in watson."""
    index = {row[0]: row for row in rows}
    entry, end = rows[0][0], rows[-1][0] + rows[-1][1]
    pending, called, returned, stopped = [(entry, State())], [], [], []
    while pending:
        pc, path = pending.pop()
        while True:
            require(pc in index, 'control-leaves-body')
            _, size, form, ops = index[pc]
            path.trace.append(pc)
            resume = pc + size
            body = ops if form not in ('CALL', 'JZ', 'RET') else ops[:-1]
            for op in body:
                path.op(*op)
            if form == 'CALL':
                target = ops[-1][2][0][1]
                if target == watson:
                    require(called and path.nodes[tuple(EAX)] == ('nonzero', 0), 'watson-without-failure')
                    stopped.append({'pc': pc, 'arguments': path.words(5, resume), 'path': path})
                    break       # No resume, no register effects and no cleanup are attributed to it.
                require(target == control and not called, 'unexpected-call')
                called.append({'pc': pc, 'resume': resume, 'arguments': path.words(3, resume)})
                top = path.slot(ESP)
                # cdecl: the callee owns its return and argument words, EAX/ECX/EDX and the flags.
                for offset in range(top, top + 16, 4):
                    del path.stack[offset]
                for node in (ECX, EDX, CF, PF, ZF, SF, OF):
                    path.nodes.pop(tuple(node), None)
                path.nodes[tuple(EAX)] = 'result', 0
                path.nodes[tuple(ESP)] = 'esp', top + 4
            elif form == 'JZ':
                target, flag = ops[-1][2]
                require(path.read(flag) == ('zero', ('result', 0)), 'branch-not-on-result')
                require(resume <= target[1] < end, 'branch-target')
                taken = path.fork()
                taken.nodes[tuple(EAX)] = None, 0
                path.nodes[tuple(EAX)] = 'nonzero', 0
                pending.append((target[1], taken))
            elif form == 'RET':
                require(path.read(ops[-1][2][0]) == ('return', 0) and path.read(ESP) == ('esp', 4), 'unbalanced-return')
                require(path.read(EAX) == (None, 0), 'return-without-success')
                for node in (EBX, EBP, ESI, EDI):
                    require(path.read(node) == (f'r{node[1]}', 0), 'saved-register')
                returned.append(path)
                break
            pc = resume
    require(len(called) == len(returned) == len(stopped) == 1, 'path-count')
    return called[0], returned[0], stopped[0]


# --- image facts -----------------------------------------------------------------------------------

def section_flags(pe, rva):
    header = struct.unpack_from('<I', pe.data, 60)[0]
    table = header + 24 + struct.unpack_from('<H', pe.data, header + 20)[0]
    flags = [struct.unpack_from('<I', pe.data, table + i * 40 + 36)[0] for i, s in enumerate(pe.sections)
             if s['rva'] <= rva and rva + 4 <= s['rva'] + s['virtual_size']]
    require(len(flags) == 1, 'slot-section')
    return flags[0]


def import_slot(pe, records, symbol):
    named = [r for r in records if r['symbol'] == symbol]
    require(len(named) == 1, 'import-count')
    item = named[0]
    require((item['module'], item['table'], item['kind'], item['bound']) == (MODULE, 'import', 'name', False),
            'import-identity')
    rva = item['iat_rva']
    require(sum(r['iat_rva'] == rva for r in records) == 1, 'shared-slot')
    start, size = pe.dirs[12]
    require(rva % 4 == 0 and start <= rva and rva + 4 <= start + size, 'slot-outside-iat')
    require(section_flags(pe, rva) & (READ | WRITE | EXECUTE) == READ, 'slot-not-read-only')
    return pe.base + rva


def text_section(pe):
    found = [s for s in pe.sections if s['name'] == '.text']
    require(len(found) == 1, 'text-section')
    return found[0]


def thunk(pe, slot):
    """The slot's only literal in the file must be the operand of one FF25."""
    word = slot.to_bytes(4, 'little')
    found = [m.start() for m in re.finditer(b'(?s)(?=' + re.escape(word) + b')', pe.data)]
    require(len(found) == 1, 'slot-references')
    text = text_section(pe)
    at = found[0] - 2
    require(text['raw'] <= at and at + 6 <= text['raw'] + text['virtual_size']
            and pe.data[at:at + 2] == b'\xff\x25', 'not-import-thunk')
    return pe.base + text['rva'] + at - text['raw']


def transfers(pe, spans):
    """Every byte position in .text that would encode a relative transfer into spans, aligned or not."""
    text = text_section(pe)
    code = pe.data[text['raw']:text['raw'] + text['virtual_size']]
    base, out = pe.base + text['rva'], set()

    def add(at, size, target):
        if any(a <= target < b for a, b in spans):
            kind = 'CALL' if code[at] == 0xe8 else 'BRANCH' if code[at] in (0xe9, 0xeb) else 'CBRANCH'
            out.add((base + at, kind, target))

    for hit in re.finditer(rb'(?s)(?=(?:[\xe8\xe9]|\x0f[\x80-\x8f])(....))', code):
        size = 6 if code[hit.start()] == 0x0f else 5
        add(hit.start(), size, base + hit.start() + size + struct.unpack('<i', hit[1])[0] & 0xffffffff)
    for a, b in spans:
        for at in range(max(0, a - base - 130), min(len(code) - 1, b - base + 127)):
            if 0x70 <= code[at] < 0x80 or code[at] == 0xeb or 0xe0 <= code[at] <= 0xe3:
                add(at, 2, base + at + 2 + struct.unpack_from('<b', code, at + 1)[0])
    return out


def at_rows(edges, spans, decoded):
    """Drop hits that start inside a decoded instruction of these spans; keep every hit elsewhere."""
    starts = {row[0] for part in decoded for row in part}
    return {e for e in edges if e[0] in starts or not any(a <= e[0] < b for a, b in spans)}


def pointers(pe, spans):
    """Whole-file 32-bit literals inside spans: a possible address-taken entry."""
    return [m.start() for a, b in spans for va in range(a, b)
            for m in re.finditer(b'(?s)(?=' + re.escape(va.to_bytes(4, 'little')) + b')', pe.data)]


def match(pe, rows, body, listed, ram_id):
    """rows(start,end), body(entry) spans and listed(spans) transfers come from the decoded program."""
    records = pe.imports() + pe.delay_imports()
    slot, stop_slot = (import_slot(pe, records, name) for name in (CONTROL, WATSON))
    gate, stop = thunk(pe, slot), thunk(pe, stop_slot)
    callers = transfers(pe, [(gate, gate + 6)])
    require(len(callers) == 1, 'control-callers')
    pc, kind, target = callers.pop()
    require((kind, target) == ('CALL', gate), 'control-caller')
    entry = pc - CALL_AT
    spans = [(entry, entry + BODY), (gate, gate + 6), (stop, stop + 6)]
    decoded = []
    for a, b in spans:
        require(body(a) == [(a, b)], 'owner')
        at = pe.offset(a - pe.base, b - a)
        decoded.append(decode(pe.data[at:at + b - a], a, ram_id))
        require(exact(decoded[-1]) == exact(rows(a, b)), 'listing')
    code = decoded[0]
    called, returned, stopped = walk(code, gate, stop)
    require(called['pc'] == pc, 'control-caller')
    require(called['arguments'] == CONTROL_ARGS, 'control-arguments')
    require(stopped['arguments'] == WATSON_ARGS, 'watson-arguments')
    # Closed world: the entry has one direct caller, and nothing can enter between a push and its CALL.
    edges = at_rows(transfers(pe, spans), spans, decoded)
    require(edges == set(listed(spans)), 'transfer-disagreement')
    inside = {(p, k, t) for p, k, t in edges if spans[0][0] <= p < spans[0][1]}
    outer = edges - inside
    require({(k, t) for _, k, t in inside if k == 'CALL'} == {('CALL', gate), ('CALL', stop)}
            and len(inside) == 3 and len(outer) == 1, 'entry-edges')
    outer_pc, kind, target = outer.pop()
    require((kind, target) == ('CALL', entry), 'entry-edges')
    at = pe.offset(outer_pc - pe.base, 5)
    require(exact(decode(pe.data[at:at + 5], outer_pc, ram_id)) == exact(rows(outer_pc, outer_pc + 5)), 'listing')
    require(not pointers(pe, spans), 'address-taken')
    cleanup = next(row for row in code if row[0] == called['resume'])
    require(cleanup[2] == 'ADD' and pe.data[pe.offset(cleanup[0] - pe.base, 3) + 2] == 12, 'cleanup')
    reached = {*returned.trace, *stopped['path'].trace}
    return {'caller': {'pc': outer_pc, 'resume': outer_pc + 5},
            'body': {'entry': entry, 'end': entry + BODY},
            'control': {'pc': pc, 'length': 5, 'resume': called['resume'], 'thunk': gate, 'slot': slot,
                        'arguments': called['arguments'], 'convention': 'cdecl', 'cleanup_bytes': 12},
            'success': {'condition': 'EAX == 0', 'trace': returned.trace},
            'failure': {'condition': 'EAX != 0', 'pc': stopped['pc'], 'thunk': stop, 'slot': stop_slot,
                        'arguments': stopped['arguments'], 'disposition': 'stop', 'resume': None,
                        'trace': stopped['path'].trace},
            'unreached': [row[0] for row in code if row[0] not in reached],
            'lowest_stack_byte': {'success': returned.lowest, 'failure': stopped['path'].lowest}}


def bindings(result):
    """generate.Compiler inputs: a stubs entry for the service, and a denied entry for the failure call."""
    control, failure = result['control'], result['failure']
    return ({control['pc']: (control['thunk'], 'control_precision', f'{MODULE}!{CONTROL}')},
            {failure['pc']: f'import-noreturn:{MODULE}!{WATSON}'})


# --- hostile controls ------------------------------------------------------------------------------

def controls(image, data, good, rows, body, listed, ram_id):
    """Each edit must be refused for its stated reason. 'code' edits re-derive the listing from the new
    bytes, so byte/listing disagreement cannot hide a missing semantic check."""
    entry, call = good['body']['entry'], good['control']['pc']
    gate, stop, fail = good['control']['thunk'], good['failure']['thunk'], good['failure']['pc']
    slot, stop_slot = good['control']['slot'], good['failure']['slot']
    pe = image(data)
    file = lambda va: pe.offset(va - pe.base, 1)
    rel = lambda opcode, at, target: opcode + struct.pack('<i', target - at - len(opcode) - 4)
    word = lambda value: struct.pack('<I', value)
    text = text_section(pe)
    padding = data.index(b'\xcc' * 12, text['raw'])
    spare = pe.base + text['rva'] + padding - text['raw'] + 2
    zero = data.index(bytes(16), next(s for s in pe.sections if s['name'] == '.data')['raw'])
    hint = next(r['hint'] for r in pe.imports() if r['symbol'] == CONTROL)
    name = data.index(struct.pack('<H', hint) + CONTROL.encode() + b'\0') + 2
    accepted, refused = [], []

    def run(label, want, edits=(), coherent=True, row=None, own=None, edge=None):
        changed = bytearray(data)
        for at, value in edits:
            changed[at:at + len(value)] = value
        new = image(bytes(changed))

        def get(a, b):
            at = new.offset(a - new.base, b - a)
            out = decode(new.data[at:at + b - a], a, ram_id) if coherent and edits else rows(a, b)
            out = json.loads(json.dumps(out))
            if row:
                row(out)
            return out

        def seen(spans):
            if coherent and edits:
                out = at_rows(transfers(new, spans), spans, [get(a, b) for a, b in spans])
            else:
                out = set(listed(spans))
            return out | {edge} if edge else out

        try:
            result = match(new, get, own or body, seen, ram_id)
        except Refuse as why:
            require(want == str(why), f'control {label}: wanted {want}, got {why}')
            refused.append({'control': label, 'reason': want})
            return
        require(want is None, f'control {label}: accepted')
        accepted.append({'control': label, 'control_thunk': result['control']['thunk'],
                         'stop_thunk': result['failure']['thunk']})

    code = lambda offset, value: [(file(entry) + offset, value)]
    run('unmodified', None)
    # Same semantics at exchanged thunk addresses: discovery is not pinned to an address.
    run('thunks exchanged, calls retargeted', None,
        [(file(gate) + 2, word(stop_slot)), (file(stop) + 2, word(slot)),
         (file(call), rel(b'\xe8', call, stop)), (file(fail), rel(b'\xe8', fail, gate))])

    # Arguments and stack, with bytes and listing in agreement.
    run('precision 24 bits', 'control-arguments', code(6, b'\x68' + word(0x20000)))
    run('precision 64 bits', 'control-arguments', code(6, b'\x68' + word(0)))
    run('mask also covers exceptions', 'control-arguments', code(1, b'\x68' + word(0x8031f)))
    run('mask and value exchanged', 'control-arguments', code(1, b'\x68' + word(0x10000) + b'\x68' + word(0x30000)))
    run('currentControl not zeroed', 'argument-not-constant', code(11, b'\x56\x5e'))
    run('cleanup 8', 'unknown-stack-word', code(19, b'\x83\xc4\x08'))
    run('cleanup 16', 'unknown-stack-word', code(19, b'\x83\xc4\x10'))
    run('no cleanup', 'encoding:+19', code(19, b'\x90\x90\x90'))
    run('cleanup via EBP', 'encoding:+19', code(19, b'\x83\xc5\x0c'))
    run('missing final POP', 'encoding:+39', code(39, b'\x90'))
    run('RET 4', 'encoding:+40', code(40, b'\xc2'))

    # Result test and failure path.
    run('result ignored', 'branch-not-on-result', code(22, b'\x33\xf6'))
    run('inverted branch', 'encoding:+24', code(24, b'\x75\x0d'))
    run('AL-only test', 'encoding:+22', code(22, b'\x84\xc0'))
    run('success enters watson cleanup', 'unknown-stack-word', code(25, b'\x0a'))
    run('success enters watson pushes', 'watson-without-failure', code(25, b'\x00'))
    run('success branch leaves body', 'branch-target', code(25, b'\x0f'))
    run('backward branch', 'branch-target', code(25, b'\xf9'))
    run('branch into an instruction', 'control-leaves-body', code(25, b'\x0b'))
    run('failure calls control again', 'control-callers', code(31, rel(b'\xe8', fail, gate)))
    run('failure calls elsewhere', 'unexpected-call', code(31, rel(b'\xe8', fail, spare)))
    run('failure falls through', 'encoding:+31', code(31, b'\x90' * 5))
    run('four watson arguments', 'argument-not-constant', code(26, b'\x56\x5e\x56\x56\x56'))
    run('nonzero watson argument', 'encoding:+26', code(26, b'\x50'))
    run('first call is watson', 'control-callers', code(14, rel(b'\xe8', call, stop)))

    # Imports and thunks.
    run('import renamed', 'import-count', [(name, b'_controlfp_x')])
    run('slots exchanged only', 'owner', [(file(gate) + 2, word(stop_slot)), (file(stop) + 2, word(slot))])
    run('both thunks use the watson slot', 'slot-references', [(file(gate) + 2, word(stop_slot))])
    run('CALL through the slot', 'not-import-thunk', [(file(gate), b'\xff\x15')])
    run('second slot reference', 'slot-references', [(zero, word(slot))])

    # Closed world.
    run('second control caller', 'control-callers', [(file(spare), rel(b'\xe8', spare, gate))])
    run('second watson caller', 'entry-edges', [(file(spare), rel(b'\xe8', spare, stop))])
    run('second entry caller', 'entry-edges', [(file(spare), rel(b'\xe8', spare, entry))])
    run('jump between push and call', 'entry-edges', [(file(spare), rel(b'\xe9', spare, call))])
    run('jump to watson continuation', 'entry-edges', [(file(spare), rel(b'\xe9', spare, fail + 5))])
    run('entry address taken', 'address-taken', [(zero, word(entry))])
    run('watson continuation address taken', 'address-taken', [(zero, word(fail + 5))])
    run('listing-only extra edge', 'transfer-disagreement', edge=(spare, 'BRANCH', fail + 5))

    # Bytes and listing out of step.
    run('bytes changed, old listing', 'listing', code(6, b'\x68' + word(0x20000)), coherent=False)

    def listing(change, size=BODY):
        return lambda out: change(out) if sum(r[1] for r in out) == size else None

    run('listing row missing', 'listing', row=listing(lambda out: out.pop(6)))
    run('listing operation missing', 'listing', row=listing(lambda out: out[6][3].pop(0)))
    run('listing boolean for one', 'listing', row=listing(lambda out: out[0].__setitem__(1, True)))
    run('listing call retargeted', 'listing', row=listing(lambda out: out[5][3][-1][2][0].__setitem__(1, stop)))
    run('listing return word changed', 'listing', row=listing(lambda out: out[5][3][1][2][2].__setitem__(1, entry)))
    run('thunk listing slot changed', 'listing', row=listing(lambda out: out[0][3][0][2][0].__setitem__(1, 0), 6))

    # Owners.
    run('body truncated before failure', 'owner', own=lambda a: [(a, a + 26)] if a == entry else body(a))
    run('continuation split from body', 'owner',
        own=lambda a: [(a, fail + 5), (fail + 8, a + BODY)] if a == entry else body(a))
    run('thunk not an entry', 'owner', own=lambda a: [] if a == gate else body(a))
    return {'accepted': accepted, 'refused': refused}


# --- pinned inputs ---------------------------------------------------------------------------------

EDGE = re.compile(rb'"(CALL|BRANCH|CBRANCH)",null,\[\["ram",(\d+),')


def scan(text, low, high):
    """Direct listing transfers into [low, high). Text is the whole decompressed listing."""
    out = []
    for hit in EDGE.finditer(text):
        target = int(hit[2])
        if low <= target < high:
            start = text.rfind(b'\n', 0, hit.start()) + 1
            out.append((int(text[start + 1:text.index(b',', start)]), hit[1].decode(), target))
    return out


def audit(repo):
    sys.path[:0] = [str(repo / 'tools'), str(repo / 'tools/offline')]
    from ghidra_listing import IMAGE, LISTING, Listing
    from pe_imports import Image
    data = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(hashlib.sha256(data).hexdigest() == IMAGE, 'client-hash')
    export = repo / 'runs/sho-init-913311e/export'
    table = (export / 'functions.tsv').read_bytes()
    require(hashlib.sha256(table).hexdigest() == FUNCTIONS_SHA, 'functions-hash')
    packed = (export / 'indexed' / LISTING).read_bytes()
    require(hashlib.sha256(packed).hexdigest() == LISTING_SHA, 'listing-hash')
    bodies = {}
    for row in csv.DictReader(table.decode('utf-8').splitlines(), delimiter='\t'):
        spans = [tuple(int(v, 16) for v in part.split('-')) for part in row['inclusive_ranges'].split(';')]
        bodies[int(row['entry_va'], 16)] = [(a, b + 1) for a, b in spans]
    listing = Listing(export / 'indexed')
    ram_id = listing.index['ram_id']
    window = 0x695000, 0x696000             # holds every span; a span outside it is refused below
    text = gzip.decompress(packed)
    edges = scan(text, *window)

    def rows(a, b):
        # Undo the reader's operand-width annotation: all admitted accesses use the exported form.
        out = [list(row) for row in listing.instructions(a, b)]
        for _, _, _, ops in out:
            for op, _, inputs in ops:
                if op in ('LOAD', 'STORE'):
                    require(inputs[0] == ['const', ram_id, 8], 'space-operand')
        return out

    def body(entry):
        return bodies.get(entry, [])

    def listed(spans):
        require(all(window[0] <= a < b <= window[1] for a, b in spans), 'scan-window')
        return {e for e in edges if any(a <= e[2] < b for a, b in spans)}

    result = match(Image(data), rows, body, listed, ram_id)
    for name, slot in ((CONTROL, result['control']['slot']), (WATSON, result['failure']['slot'])):
        require(text.count(b'"ram",%d,' % slot) == 1 and b'"const",%d,' % slot not in text, 'listing-slot-use')
    tests = controls(Image, data, result, rows, body, listed, ram_id)
    return {'inputs': {'client_sha256': IMAGE, 'functions_sha256': FUNCTIONS_SHA, 'listing_sha256': LISTING_SHA},
            'match': result, 'controls': tests,
            'counts': {'accepted': len(tests['accepted']), 'refused': len(tests['refused'])},
            'assumptions': [
                'MSVCR80.dll!_controlfp_s follows cdecl: 3 words, EAX result, ESI/EDI/EBX/EBP preserved, plain return',
                'the DLL is not an input: neither its device effects nor the no-return of _invoke_watson is proved here',
                'computed transfers are bounded only by the whole-file absence of a literal for these addresses']}


def hexed(value, key=''):
    if isinstance(value, dict):
        return {k: v if k in ('counts', 'lowest_stack_byte') else hexed(v, k) for k, v in value.items()}
    if isinstance(value, list):
        return [hexed(v) for v in value]
    return hex(value) if type(value) is int and key not in ('length', 'cleanup_bytes') else value


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    print(json.dumps(hexed(audit(parser.parse_args().repo.resolve())), indent=2))
