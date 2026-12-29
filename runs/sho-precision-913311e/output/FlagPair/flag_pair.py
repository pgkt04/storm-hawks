"""Recognize PUSHFD/POPFD and prove which unknown status flags in their stack words are never observed.

Static P-Code algebra only. Every bit of a flags word is an affine GF(2) form over symbols, so the
ID-toggle test (push, pop, xor, push, pop, push, pop, subtract, branch) is decided without choosing a
value for an unknown flag. A body that cannot be proved keeps mask 0, where the runtime stops.
"""
import argparse
import csv
import hashlib
import json
import sys
from pathlib import Path

PUSH, POP = 'PUSHFD', 'POPFD'
FORMS = {PUSH: b'\x9c', POP: b'\x9d'}
RAM = ['space', 'ram', 0]
EAX, ECX, EDX, EBX, ESP = 0, 4, 8, 12, 16
FLAGS_WORD = ['register', 640, 4]
AF = 516
# Register-file offset -> EFLAGS bit, in the order Ghidra composes the word.
LOW = {525: 14, 523: 11, 522: 10, 521: 9, 520: 8, 519: 7, 518: 6, 516: 4, 514: 2, 512: 0}
BITS = {**LOW, 532: 21, 531: 20, 530: 19, 529: 18}
STATUS = {512, 514, 516, 518, 519, 523}
IF, ID, VIF, VIP = 521, 532, 530, 531
# Architecturally undefined AF, as in integer.Lower.retire. Other undefined results are refused.
AF_UNDEFINED = {'AND', 'OR', 'XOR', 'TEST'}
FLAG_FREE = {'MOV', 'PUSH', 'POP', 'LEA', 'LEAVE', 'NOP', 'JZ', 'JNZ', 'JMP', 'RET', 'MOVZX', 'MOVSX'}
ARITHMETIC = {'ADD', 'SUB', 'CMP', 'INC', 'DEC', 'NEG'}
MOD = 1 << 32


class Refuse(Exception):
    pass


def require(ok, why):
    if not ok:
        raise Refuse(why)


def _const(value, size=4):
    return ['const', value, size]


def push_shape():
    ops, at, total = [], 280320, None

    def temp(size=4):
        nonlocal at
        at += 256
        return ['unique', at - 256, size]

    for index, (reg, bit) in enumerate(BITS.items()):
        one, wide, scaled = temp(1), temp(), temp()
        ops += [['INT_AND', one, [['register', reg, 1], _const(1, 1)]], ['INT_ZEXT', wide, [one]],
                ['INT_MULT', scaled, [_const(1 << bit), wide]]]
        if index:
            slot = temp()
            result = FLAGS_WORD if index in (len(LOW) - 1, len(BITS) - 1) else slot
            ops.append(['INT_OR', result, [total, scaled]])
            total = result
        else:
            total = scaled
    stack = ['register', ESP, 4]
    return ops + [['INT_SUB', stack, [stack, _const(4)]], ['STORE', None, [RAM, stack, FLAGS_WORD]]]


def pop_shape():
    stack = ['register', ESP, 4]
    ops = [['LOAD', FLAGS_WORD, [RAM, stack]], ['INT_ADD', stack, [stack, _const(4)]]]
    for index, (reg, bit) in enumerate((r, b) for r, b in BITS.items() if r not in (VIF, VIP)):
        masked = ['unique', 274176 + 512 * index, 4]
        ops += [['INT_AND', masked, [FLAGS_WORD, _const(1 << bit)]],
                ['INT_NOTEQUAL', ['register', reg, 1], [masked, _const(0)]]]
    return ops + [['COPY', ['register', reg, 1], [_const(0, 1)]] for reg in (VIP, VIF)]


SHAPES = {PUSH: json.dumps(push_shape()), POP: json.dumps(pop_shape())}


def check(row, raw):
    """raw: the instruction's image bytes. Exact unprefixed encoding and complete P-Code, or Refuse."""
    require(type(row) in (list, tuple) and len(row) == 4 and type(row[0]) is int, 'flag-word-row')
    va, size, form, ops = row
    require(form in FORMS, 'instruction:' + form)
    require(type(size) is int and size == 1 and raw == FORMS[form], 'flag-word-encoding')
    # Serialized comparison: Python equality would accept true or 1.0 for 1.
    require(json.dumps(ops) == SHAPES[form], 'flag-word-shape')


def lower(row, raw, widths, masks):
    """Generated native statement. masks comes from prove(); an unproved site is strict.

    widths is the listing's sidecar for this row: one RAM operand with an 8-byte space selector.
    """
    check(row, raw)
    require(type(widths) is bytes and widths == b'\x08', 'flag-word-selector-width')
    return f'op_{row[2].lower()}(m,{row[0]:#x},{masks.get(row[0], 0):#x}u);'


# Abstract values: ('int', n), ('stack', offset from entry ESP), ('bits', 32 affine forms),
# ('other', symbols, nonzero). A form is (symbols, constant). Symbol classes:
#   '?0' a flag which is unknown at run time; push_flags stores it as 0, so its value is fixed to 0
#   '?c' a flag left by a callee, known or not
#   '?x' a value computed from an unknown bit; a flag of this class wrongly looks known at run time
ZERO, ONE = (frozenset(), 0), (frozenset(), 1)


def fresh(tag, unknown):
    return frozenset({('?x' if unknown else '') + tag})


def dirty(symbols):
    return any(s.startswith('?') for s in symbols)


def symbols(value):
    if value[0] == 'bits':
        return frozenset().union(*(form[0] for form in value[1]))
    return value[1] if value[0] == 'other' else frozenset()


def forms(value):
    if value[0] == 'int':
        return tuple((frozenset(), value[1] >> i & 1) for i in range(32))
    return value[1] if value[0] == 'bits' else None


def exclusive(a, b):
    return a[0] ^ b[0], a[1] ^ b[1]


def word(bits):
    if all(not s for s, _ in bits):
        return 'int', sum(c << i for i, (_, c) in enumerate(bits))
    return 'bits', tuple(bits)


def difference(a, b):
    """(symbols deciding a-b and its flags, constant ZF or None).

    If every a_i^b_i is constant, a-b is the sum of (a_j-b_j)*2^j over the differing positions only.
    It is zero iff there are none: distinct 32-bit words never subtract to zero.
    """
    left, right = forms(a), forms(b)
    if left and right:
        delta = [exclusive(x, y) for x, y in zip(left, right)]
        if all(not s for s, _ in delta):
            used = [x[0] for x, (_, c) in zip(left, delta) if c]
            return frozenset().union(*used), int(not used)
    return symbols(a) | symbols(b), None


class State:
    def __init__(self):
        self.regs = {r: ('other', fresh(f'entry-r{r}', False), False) for r in range(0, 32, 4)}
        self.regs[ESP] = ('stack', 0)
        # Unknown entry flags are not excused: a strict read stops at run time.
        self.flags = {r: (fresh(f'entry-f{r}', False), 0) for r in BITS}
        self.stack = {}

    def copy(self):
        other = object.__new__(State)
        other.regs, other.flags, other.stack = dict(self.regs), dict(self.flags), dict(self.stack)
        return other


class Proof:
    def __init__(self, rows, raw_at, id_writable):
        self.rows, self.raw_at, self.id_writable = {r[0]: r for r in rows}, raw_at, id_writable
        self.masks, self.branches, self.residue, self.calls = {}, {}, set(), set()

    def slot(self, value):
        require(value[0] == 'stack', 'flag-word-not-on-known-stack')
        return value[1]

    def load(self, state, where):
        if where[0] == 'stack':
            at = where[1]
            require(all(k == at or abs(k - at) >= 4 for k in state.stack), 'partial-stack-word')
            return state.stack.get(at, ('other', fresh(f'mem{at}', False), False))
        require(not dirty(symbols(where)), 'unknown-flag-in-address')
        # A pointer of unknown origin might name a live word that holds an unknown flag.
        require(not any(dirty(symbols(v)) for v in state.stack.values()), 'load-may-alias-unknown-flag')
        return 'other', fresh('memory', False), False

    def store(self, state, where, value):
        if where[0] == 'stack':
            at = where[1]
            for key in [k for k in state.stack if abs(k - at) < 4]:
                require(key == at, 'partial-stack-word')
            state.stack[at] = value
            return
        require(not dirty(symbols(where)), 'unknown-flag-in-address')
        require(not dirty(symbols(value)), 'unknown-flag-escapes-to-memory')
        raise Refuse('store-may-alias-stack')

    def push(self, va, state):
        image, mask = [ZERO] * 32, 0
        image[1] = ONE
        image[12], image[13] = (fresh('iopl0', False), 0), (fresh('iopl1', False), 0)
        for reg, bit in BITS.items():
            image[bit] = state.flags[reg]
            used, constant = state.flags[reg]
            if dirty(used):
                require(reg in STATUS, 'unknown-system-flag')
                # The stored 0 must equal the form under the one assignment used everywhere. Otherwise an
                # inverted unknown bit would be pushed back as 0 and compare equal to its original.
                require(not constant and all(s.startswith('?0') for s in used), 'inconsistent-placeholder')
                mask |= 1 << bit
        self.note(va, mask)
        at = self.slot(state.regs[ESP]) - 4
        self.store(state, ('stack', at), word(image))
        state.regs[ESP] = ('stack', at)

    def pop(self, va, state):
        at = self.slot(state.regs[ESP])
        image, mask = self.load(state, ('stack', at)), 0
        bits = forms(image)
        if bits is None:
            require(not dirty(symbols(image)), 'unknown-flag-mixed-into-word')
            bits = [(fresh(f'{va:x}-b{i}', False), 0) for i in range(32)]
        # IF is fixed for CPL3 with IOPL<3. With IOPL 3 it is written, which is the same known bit here
        # or a strict system bit, so neither choice can admit an unknown status flag.
        for reg, bit in BITS.items():
            if reg in (IF, VIF, VIP) or (reg == ID and not self.id_writable):
                require(not dirty(bits[bit][0]), 'unknown-system-flag')
                continue
            state.flags[reg] = bits[bit]
            if dirty(bits[bit][0]):
                require(reg in STATUS, 'unknown-system-flag')
                mask |= 1 << bit
        self.note(va, mask)
        state.regs[ESP] = ('stack', at + 4)

    def note(self, va, mask):
        require(self.masks.setdefault(va, mask) == mask, 'path-dependent-flag-mask')

    def read(self, state, temps, node):
        space, offset, size = node
        if space == 'const':
            return 'int', offset % (1 << 8 * size)
        if space == 'unique':
            require((offset, size) in temps, 'undefined-temporary')
            return temps[offset, size]
        require(space == 'register', 'absolute-memory')
        if size == 1 and offset in BITS:
            used, constant = state.flags[offset]
            return ('other', used, False) if used else ('int', constant)
        require(size == 4 and offset in state.regs, 'partial-register')
        return state.regs[offset]

    def evaluate(self, va, index, op, args, size, same):
        a, b = args[0], args[1] if len(args) > 1 else None
        mixed = frozenset().union(*map(symbols, args))
        if op == 'COPY':
            return a
        if op in ('INT_ADD', 'INT_SUB') and a[0] == 'stack' and b[0] == 'int':
            offset = b[1] - MOD if b[1] >= MOD // 2 else b[1]
            return 'stack', a[1] + (offset if op == 'INT_ADD' else -offset)
        if op == 'INT_XOR' and size == 4 and forms(a) and forms(b):
            return word([exclusive(x, y) for x, y in zip(forms(a), forms(b))])
        if op in ('INT_XOR', 'INT_SUB') and same:
            return 'int', 0
        if op in ('INT_SUB', 'INT_LESS', 'INT_SBORROW', 'INT_EQUAL'):
            used, equal = difference(a, b)
            if equal == 1:
                return 'int', int(op == 'INT_EQUAL')
            if op == 'INT_EQUAL' and (equal == 0 or (b == ('int', 0) and a[0] == 'other' and a[2])):
                return 'int', 0
            return 'other', fresh(f'{va:x}-{index}', dirty(used)), op == 'INT_SUB' and equal == 0
        if all(x[0] == 'int' for x in args):
            if op == 'INT_AND':
                return 'int', a[1] & b[1]
            if op == 'POPCOUNT':
                return 'int', a[1].bit_count()
        require(op in ('INT_ADD', 'INT_SUB', 'INT_XOR', 'INT_AND', 'INT_OR', 'INT_SLESS', 'POPCOUNT', 'INT_CARRY',
                       'INT_SCARRY', 'INT_NOTEQUAL', 'INT_ZEXT', 'INT_SEXT'), 'op:' + op)
        return 'other', fresh(f'{va:x}-{index}', dirty(mixed)), False

    def plain(self, row, state):
        """Interpret one ordinary instruction; return its branch predicate if it has one."""
        va, _, form, ops = row
        require(form in FLAG_FREE | AF_UNDEFINED | ARITHMETIC, 'instruction:' + form)
        temps, predicate = {}, None
        carried = None
        for index, (op, out, inputs) in enumerate(ops):
            if op in ('BRANCH', 'CBRANCH'):
                require(index == len(ops) - 1 and inputs[0][0] == 'ram', 'instruction-internal-control')
                predicate = self.read(state, temps, inputs[1]) if op == 'CBRANCH' else None
                continue
            if op == 'STORE':
                require(inputs[0] == RAM and inputs[2][2] == 4, 'subword-memory')
                self.store(state, self.read(state, temps, inputs[1]), self.read(state, temps, inputs[2]))
                continue
            if op == 'LOAD':
                require(inputs[0] == RAM and out[2] == 4, 'subword-memory')
                value = self.load(state, self.read(state, temps, inputs[1]))
            else:
                args = [self.read(state, temps, n) for n in inputs]
                if op in ('INT_SBORROW', 'INT_SCARRY'):
                    carried = difference(*args)[0] if op == 'INT_SBORROW' else symbols(args[0]) | symbols(args[1])
                value = self.evaluate(va, index, op, args, out[2], len(inputs) == 2 and inputs[0] == inputs[1])
            space, offset, size = out
            if space == 'unique':
                temps[offset, size] = value
            elif space == 'register' and size == 1 and offset in STATUS:
                used = symbols(value)
                state.flags[offset] = (fresh(f'{va:x}-f{offset}', dirty(used)), 0) if value[0] != 'int' else \
                    (frozenset(), value[1] & 1)
            else:
                require(space == 'register' and size == 4 and offset in state.regs, 'output-storage')
                state.regs[offset] = value
        if form in AF_UNDEFINED:
            state.flags[AF] = (frozenset({f'?0af@{va:x}'}), 0)
        elif form in ARITHMETIC:
            require(carried is not None, 'missing-auxiliary-carry')
            state.flags[AF] = (fresh(f'{va:x}-af', dirty(carried)), 0)
        return predicate

    def cpuid(self, row, state):
        # A dependency barrier only. The generated CPUID is somebody else's contract.
        require(row[1] == 2 and self.raw_at(row[0], 2) == b'\x0f\xa2', 'cpuid-encoding')
        leaf = state.regs[EAX]
        require(leaf in (('int', 0), ('int', 1)) or not dirty(symbols(leaf) | symbols(state.regs[ECX])),
                'unknown-flag-in-cpuid-input')
        for reg in (EAX, ECX, EDX, EBX):
            state.regs[reg] = ('other', fresh(f'{row[0]:x}-r{reg}', False), False)

    def call(self, row, state):
        va, _, _, ops = row
        require([o[0] for o in ops] == ['INT_SUB', 'STORE', 'CALL'] and ops[2][2][0][0] == 'ram', 'call-shape')
        at = self.slot(state.regs[ESP]) - 4
        self.store(state, ('stack', at), ('int', 0))
        self.leaving(state)
        for value in state.regs.values():
            require(not dirty(symbols(value)), 'unknown-flag-in-call-register')
        for key, value in state.stack.items():
            require(key < at or not dirty(symbols(value)), 'unknown-flag-visible-to-callee')
        self.calls.add((va, ops[2][2][0][1]))
        for reg in (EAX, ECX, EDX):
            state.regs[reg] = ('other', fresh(f'{va:x}-r{reg}', False), False)
        for reg in STATUS:
            state.flags[reg] = (frozenset({f'?cf{reg}@{va:x}'}), 0)

    def leaving(self, state):
        require(not any(s.startswith('?x') for used, _ in state.flags.values() for s in used),
                'unknown-flag-looks-known')

    def finish(self, va, state):
        require(state.regs[ESP] == ('stack', 0), 'unbalanced-stack')
        self.leaving(state)
        for key, value in state.stack.items():
            if dirty(symbols(value)):
                require(key < 0, 'unknown-flag-in-live-frame')
                self.residue.add(('dead-stack', key))
        for reg, value in state.regs.items():
            if dirty(symbols(value)):
                require(reg in (ECX, EDX), 'unknown-flag-in-returned-register')
                self.residue.add(('register', reg))

    def run(self, entry):
        todo, steps = [(entry, State(), frozenset())], 0
        while todo:
            va, state, seen = todo.pop()
            while True:
                steps += 1
                require(va in self.rows and va not in seen and steps < 20000, 'loop-or-out-of-body')
                seen |= {va}
                row = self.rows[va]
                form, following = row[2], va + row[1]
                if form in FORMS:
                    check(row, self.raw_at(va, row[1]))
                    (self.push if form == PUSH else self.pop)(va, state)
                elif form == 'CPUID':
                    self.cpuid(row, state)
                elif form == 'CALL':
                    self.call(row, state)
                elif form == 'RET':
                    require(row[1] == 1 and [o[0] for o in row[3]] == ['LOAD', 'INT_ADD', 'RETURN'], 'return-shape')
                    self.finish(va, state)
                    break
                else:
                    predicate = self.plain(row, state)
                    if row[3] and row[3][-1][0] in ('BRANCH', 'CBRANCH'):
                        target = row[3][-1][2][0][1]
                        if predicate is None:
                            va = target
                            continue
                        require(not dirty(symbols(predicate)), f'unknown-flag-decides-branch:{va:#x}')
                        decided = predicate[1] if predicate[0] == 'int' else None
                        self.branches.setdefault(va, set()).add(decided)
                        if decided is None:
                            todo.append((target, state.copy(), seen))
                        elif decided:
                            va = target
                            continue
                va = following
        return self


def prove(entry, rows, raw_at, incoming=()):
    """Masks for one body, valid for either guest ID capability. Refuse means: use {} (strict)."""
    require(not any(va in incoming for va, *_ in rows if va != entry), 'external-entry-into-body')
    runs = {w: Proof(rows, raw_at, w).run(entry) for w in (False, True)}
    masks = {}
    for run in runs.values():
        for va, mask in run.masks.items():
            require(masks.setdefault(va, mask) == mask, 'capability-dependent-flag-mask')
    return masks, runs


def plan(entry, rows, raw_at, incoming=()):
    """(masks, reason). An unproved body gets no masks, so its flag words stop on any unknown flag."""
    try:
        return prove(entry, rows, raw_at, incoming)[0], ''
    except Refuse as error:
        return {}, str(error)


def liveness(rows, start, registers):
    """First uses of the residual registers from start: 'read', 'call', 'return' or nothing if all die."""
    by_va, found, seen = {r[0]: r for r in rows}, [], set()
    todo = [(start, frozenset(registers))]
    while todo:
        va, live = todo.pop()
        if (va, live) in seen or not live:
            continue
        seen.add((va, live))
        require(va in by_va, 'liveness-out-of-body')
        _, size, form, ops = by_va[va]
        following = [va + size]
        cancels = form in ('XOR', 'SUB') and any(o[0] in ('INT_XOR', 'INT_SUB') and o[1] and o[1][0] == 'register'
                                                 and o[2][0] == o[2][1] for o in ops)
        for op, out, inputs in ops:
            for space, offset, width in ([] if cancels else inputs):
                hit = [r for r in live if space == 'register' and offset < r + 4 and r < offset + width]
                found += [('read', va, r) for r in hit]
            if op in ('CALL', 'CALLIND'):
                found += [('call', va, r) for r in sorted(live)]
                following = []
            elif op in ('RETURN', 'BRANCHIND'):
                found += [('return', va, r) for r in sorted(live)]
                following = []
            elif op in ('BRANCH', 'CBRANCH'):
                require(inputs[0][0] == 'ram', 'instruction-internal-control')
                following = [inputs[0][1]] + (following if op == 'CBRANCH' else [])
            elif out and out[0] == 'register' and out[2] == 4:
                live -= {out[1]}
        todo += [(n, live) for n in following]
    return sorted(set(found))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    args = parser.parse_args()
    repo = args.repo.resolve()
    sys.path[:0] = [str(repo / 'tools/lift/integer')]
    sys.path.append(str(repo / 'tools'))
    import emit
    from ghidra_listing import Listing
    image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(hashlib.sha256(image).hexdigest() == emit.IMAGE, 'wrong-image')

    def raw_at(va, size):
        return image[va - emit.BASE:va - emit.BASE + size]

    listing = Listing(repo / 'runs/sho-init-913311e/export/indexed')

    def selector(va):
        _, _, _, ops = next(listing.instructions(va, va + 1))
        return bytes(inputs[0][2] for op, _, inputs in ops if op in ('LOAD', 'STORE'))

    export = repo / 'runs/sho-init-913311e/export'
    table = (export / 'functions.tsv').read_bytes()
    bodies = {int(r['entry_va'], 16): sorted(emit.bounds(r)) for r in
              csv.DictReader(table.decode('utf-8').splitlines(), delimiter='\t')}
    sites = (repo / 'runs/sho-bringup-913311e/generated/sites.tsv').read_bytes()
    incoming, owners = {}, {}
    for r in csv.DictReader(sites.decode('ascii').splitlines(), delimiter='\t'):
        owner = int(r['owner'], 16) if r['owner'] else 0
        if r['target']:
            incoming.setdefault(int(r['target'], 16), set()).add(owner)
        if r['mnemonic'] in FORMS:
            owners.setdefault(owner, []).append(int(r['va'], 16))
    extra = {0x6958aa, 0x694ce9}
    rows = dict(emit.gather(export / 'indexed', {o: bodies[o] for o in owners.keys() | extra}))
    report = {'inputs': {'image': emit.IMAGE, 'functions': hashlib.sha256(table).hexdigest(),
                         'sites': hashlib.sha256(sites).hexdigest()}, 'bodies': []}
    for owner, flag_sites in sorted(owners.items()):
        external = {t for t, users in incoming.items() if users - {owner}}
        item = {'owner': hex(owner)}
        try:
            masks, runs = prove(owner, rows[owner], raw_at, external)
            item['status'] = 'proved'
            for writable, run in runs.items():
                item['id_writable' if writable else 'id_fixed'] = {
                    'visited': [hex(v) for v in sorted(run.masks)],
                    'branches': {hex(v): sorted(map(str, d)) for v, d in sorted(run.branches.items())},
                    'residue': sorted(map(list, run.residue)),
                    'calls': [[hex(a), hex(b)] for a, b in sorted(run.calls)]}
        except Refuse as error:
            masks = {}
            item.update(status='strict', reason=str(error))
        by_va = {r[0]: r for r in rows[owner]}
        item['statements'] = {hex(va): lower(by_va[va], raw_at(va, 1), selector(va), masks) for va in flag_sites}
        report['bodies'].append(item)
    report['residual_ecx'] = {hex(start): [[k, hex(v), r] for k, v, r in liveness(rows[owner], start, {ECX})]
                              for owner, start in ((0x6958aa, 0x6958af), (0x694ce9, 0x694d7d))}
    print(json.dumps(report, indent=1))


if __name__ == '__main__':
    main()
