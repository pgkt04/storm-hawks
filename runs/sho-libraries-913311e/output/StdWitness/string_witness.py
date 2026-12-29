"""Static witnesses for the 32-bit MSVCP80 std::string object, from the pinned W6 p-code listing.

Inert bytes only: nothing here runs guest code, resolves a host DLL or grants a call.
An object is typed ONLY when its address is ECX at a call through an MSVCP80 narrow
basic_string *member* IAT slot. A client load/store then counts only when its address has
the same symbolic base inside the same function. Public MSVC headers are not an input.
"""
import argparse
from collections import Counter, defaultdict
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct

PINS = {
    'Storm Hawks Sky Race/dev/game/sho.exe':
        '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'runs/sho-init-913311e/export/functions.tsv':
        'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    'runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz':
        'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
}
MASK = 0xffffffff
EAX, ECX, EDX, ESP = 0, 4, 8, 16
GPRS = tuple(range(0, 32, 4))
CONST = ('const',)
FRAME = ('in', ESP)
NARROW = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
CTOR, DTOR = '??0' + NARROW, '??1' + NARROW
CTOR_CSTR, CTOR_DEFAULT = CTOR + 'QAE@PBD@Z', CTOR + 'QAE@XZ'
CSTR = '?c_str@' + NARROW + 'QBEPBDXZ'
EXTENT = 28          # observe() bound; report() refuses unless every array witness agrees
PROBES = (0x4046d0, 0x404190, 0x4023a0, 0x813160, 0x813700)  # W6 WinMain path, then inlined c_str owners
# ESP moves inside these compiler helpers, so their RET operand is not the whole effect.
STACK_HELPERS = ('prolog', 'epilog', 'chkstk', 'alloca')


def need(ok, message):
    if not ok:
        raise ValueError(message)


def is_member(name):
    """Narrow basic_string non-static member (thiscall), including its _String_val base methods."""
    at = name.find(NARROW)
    return at > 0 and '$' not in name[:at] and name[at + len(NARROW):][:3] in ('QAE', 'QBE', 'IAE')


def imports(image):
    u16 = lambda i: struct.unpack_from('<H', image, i)[0]
    u32 = lambda i: struct.unpack_from('<I', image, i)[0]
    pe = u32(0x3c)
    need(image[:2] == b'MZ' and image[pe:pe + 4] == b'PE\0\0' and u16(pe + 24) == 0x10b, 'not PE32')
    base = u32(pe + 52)
    table = pe + 24 + u16(pe + 20)
    sections = [struct.unpack_from('<4I', image, table + 40 * i + 8) for i in range(u16(pe + 6))]

    def at(rva):
        for vsize, start, raw, where in sections:
            if start <= rva < start + min(vsize, raw):
                return where + rva - start
        raise ValueError('RVA outside file-backed section')

    def text(rva):
        lo = at(rva)
        return image[lo:image.index(b'\0', lo)].decode('ascii')

    rows, desc = {}, at(u32(pe + 24 + 96 + 8))
    while u32(desc + 12):
        module, ilt, iat = text(u32(desc + 12)), u32(desc), u32(desc + 16)
        need(ilt and iat, 'missing import table')
        while u32(at(ilt)):
            word = u32(at(ilt))
            slot = base + iat
            need(slot not in rows, 'aliased import slot')
            rows[slot] = (module, '#%d' % (word & 0xffff) if word >> 31 else text(word + 2))
            ilt, iat = ilt + 4, iat + 4
        desc += 20
    return rows


def signed(word):
    return word - (1 << 32) if word >> 31 else word


class Values:
    """(symbol, offset) values. None means unknown. A symbol names ONE dynamic value at a time."""

    def __init__(self, regs, mem, taken=1 << 31):
        self.regs, self.mem = regs, mem
        self.taken = taken  # lowest frame offset whose address left ESP; slots below cannot be aliased

    def copy(self):
        return Values(dict(self.regs), dict(self.mem), self.taken)

    def take(self, value):
        if value and value[0] == FRAME:
            self.taken = min(self.taken, signed(value[1]))

    def define(self, symbol):
        # Redefinition (loop) must not make an old holder look equal to the new value.
        for table in (self.regs, self.mem):
            for key, value in table.items():
                if value and value[0] == symbol:
                    table[key] = None
        return symbol, 0

    def merge(self, other, block):
        """Lattice value -> phi -> None; returns True on change."""
        changed = other.taken < self.taken
        self.taken = min(self.taken, other.taken)
        for reg in GPRS:
            phi = (('phi', block, reg), 0)
            old = self.regs[reg]
            if old is not None and old != phi and old != other.regs[reg]:
                self.regs[reg] = phi
                changed = True
        for reg, value in self.regs.items():
            if value and value[0][0] == 'phi' and value[0][1] == block and value != (('phi', block, reg), 0):
                self.regs[reg] = None
                changed = True
        for key in list(self.mem):
            value = self.mem[key]
            stale = value and value[0][0] == 'phi' and value[0][1] == block
            if stale or key not in other.mem or other.mem[key] != value:
                del self.mem[key]
                changed = True
        return changed


def entry_state():
    return Values({r: (('in', r), 0) for r in GPRS}, {})


class Step:
    """One instruction's effects. access rows: (value, width, 'r'|'w', destination register|None)."""

    def __init__(self, row, state, slots, pop):
        self.va, self.size, _, ops = row
        self.next = self.va + self.size
        self.access, self.compare = [], []
        self.targets, self.falls, self.ret, self.call = [], True, False, None
        temps, loaded = {}, {}
        esp0 = state.regs[ESP]

        def read(node):
            space, offset, width = node
            if width != 4:
                return None
            if space == 'const':
                return CONST, offset
            if space == 'register':
                return state.regs.get(offset)
            if space == 'unique':
                return temps.get(offset)
            return None

        def write(node, value):
            space, offset, width = node
            if space == 'register':
                for reg in GPRS:
                    if reg < offset + width and offset < reg + 4:
                        if (reg, 4) != (offset, width):
                            value = None
                        state.regs[reg] = value or state.define(('v', self.va, reg))
                        if reg != ESP:
                            state.take(value)
            elif space == 'unique':
                temps[offset] = value if width == 4 else None
            elif space == 'ram':
                self.access.append(((CONST, offset), width, 'w', None))

        for index, (op, out, args) in enumerate(ops):
            nodes = args or []
            if op not in ('BRANCH', 'CBRANCH', 'CALL'):
                for node in nodes:
                    if node[0] == 'ram':
                        self.access.append(((CONST, node[1]), node[2], 'r', None))
            value = None
            if op == 'COPY':
                source = nodes[0]
                value = read(source)
                if source[0] == 'ram' and source[2] == 4 and source[1] in slots:
                    value = (('imp', source[1]), 0)
                if source[0] == 'unique' and source[1] in loaded and out[0] in ('register', 'unique'):
                    loaded[out[1] if out[0] == 'unique' else ('r', out[1])] = loaded[source[1]]
                    if out[0] == 'register' and out[2] == 4:
                        slot = loaded[source[1]]
                        self.access[slot] = self.access[slot][:3] + (out[1],)
            elif op in ('INT_ADD', 'INT_SUB'):
                a, b = read(nodes[0]), read(nodes[1])
                if a and b and b[0] == CONST:
                    value = a[0], (a[1] + (b[1] if op == 'INT_ADD' else -b[1])) & MASK
                elif a and b and op == 'INT_ADD' and a[0] == CONST:
                    value = b[0], (a[1] + b[1]) & MASK
            elif op == 'LOAD':
                address = read(nodes[1])
                self.access.append((address, out[2], 'r', None))
                if out[0] == 'unique':
                    loaded[out[1]] = len(self.access) - 1
                if address and address[0] == FRAME and out[2] == 4:
                    value = state.mem.get(address[1])
            elif op == 'STORE':
                address, width = read(nodes[1]), nodes[2][2]
                self.access.append((address, width, 'w', None))
                if address and address[0] == FRAME:
                    for key in list(state.mem):
                        if (address[1] - key) & MASK < 4 or (key - address[1]) & MASK < width:
                            del state.mem[key]
                    if width == 4:
                        state.mem[address[1]] = read(nodes[2])
                        state.take(read(nodes[2]))
                elif not (address and address[0] == CONST):
                    # A push-only slot below every materialized frame address is not reachable.
                    for key in [k for k in state.mem if signed(k) + 4 > state.taken]:
                        del state.mem[key]
            elif op == 'INT_LESS' and nodes[0][0] == 'unique' and nodes[1][0] == 'const':
                if nodes[0][1] in loaded:
                    self.compare.append((self.access[loaded[nodes[0][1]]][0], nodes[1][1]))
            elif op in ('BRANCH', 'CBRANCH'):
                if nodes[0][0] == 'ram':
                    self.targets.append(nodes[0][1])
                self.falls = op == 'CBRANCH'
            elif op == 'BRANCHIND':
                self.falls = False
            elif op == 'RETURN':
                self.ret, self.falls = True, False
            elif op in ('CALL', 'CALLIND'):
                if op == 'CALL':
                    self.call = 'fn', nodes[0][1]
                else:
                    target = read(nodes[0])
                    self.call = target[0] if target and target[0][0] == 'imp' and not target[1] else ('at', self.va)
                self.this, self.sp, self.args = state.regs[ECX], esp0, dict(state.mem)
                state.mem.clear()
                for reg in (EAX, ECX, EDX):   # i386 ABI: EBX/EBP/ESI/EDI are callee-saved
                    state.regs[reg] = state.define(('v', self.va, reg))
                bytes_ = pop(self.call)
                state.regs[ESP] = ((esp0[0], (esp0[1] + bytes_) & MASK) if esp0 and bytes_ is not None
                                   else state.define(('v', self.va, ESP)))
            if out is not None:
                write(out, value)
        self.esp0 = esp0


def flow(entry, code, slots, pop):
    """Fixpoint over one function. Returns {va: (Step, state-after)} using final entry states."""
    leaders = {entry}
    for row in code.values():
        branch = [o for o in row[3] if o[0] in ('BRANCH', 'CBRANCH', 'BRANCHIND', 'RETURN')]
        if branch:
            leaders.add(row[0] + row[1])
            leaders.update(o[2][0][1] for o in branch if o[0] != 'RETURN' and o[2][0][0] == 'ram')
    starts, work, steps = {entry: entry_state()}, [entry], {}
    budget = 60 * (len(leaders) + 1)
    while work:
        budget -= 1
        need(budget > 0, 'flow did not converge')
        va = work.pop()
        state = starts[va].copy()
        while va in code:
            step = Step(code[va], state, slots, pop)
            steps[va] = step, state.copy()
            for target in step.targets + ([step.next] if step.falls and step.next in leaders else []):
                if target not in code:
                    continue
                if target not in starts:
                    starts[target] = state.copy()
                    work.append(target)
                elif starts[target].merge(state, target) and target not in work:
                    work.append(target)
            if not step.falls or step.next in leaders:
                break
            va = step.next
    return steps


def balanced(steps):
    """Every normal RET sees the entry ESP."""
    rets = [s.esp0 for s, _ in steps.values() if s.ret]
    return bool(rets) and all(v == (FRAME, 0) for v in rets)


def split(symbol):
    return (symbol[1], symbol[2]) if symbol[0] == 'pops' else (symbol, ())


def solve_pops(functions, slots, known):
    """Infer callee-pop bytes from caller stack balance alone, one unknown target at a time.

    An unknown pop is a variable carried inside the ESP symbol, so an EBP restore drops it.
    A path merge or RET gives a linear equation. Decoration is not consulted. Conflicting
    solutions stay unknown.
    """
    equations = []
    for entry, code in functions.items():
        seen, work, rows = {}, [(entry, entry_state())], []

        def equate(left, right):
            (a, x), (b, y) = split(left[0]), split(right[0])
            if a == b:
                rows.append((x, y, left[1] - right[1]))
        while work:
            va, state = work.pop()
            while va in code:
                esp = state.regs[ESP]
                if va in seen:
                    if esp and seen[va]:
                        equate(esp, seen[va])
                    break
                seen[va] = esp
                step = Step(code[va], state, slots, lambda target: 0)
                if step.call and esp:
                    count = known.get(step.call)
                    root, terms = split(esp[0])
                    state.regs[ESP] = ((('pops', root, terms + (step.call,)), esp[1]) if count is None
                                       else (esp[0], (esp[1] + count) & MASK))
                if step.ret and step.esp0:
                    equate(step.esp0, (FRAME, 0))
                work.extend((target, state.copy()) for target in step.targets)
                if not step.falls:
                    break
                va = step.next
        for left, right, constant in rows:
            terms = Counter(left)
            terms.subtract(right)
            terms = {k: n for k, n in terms.items() if n}
            if terms:
                equations.append((entry, terms, signed(constant & MASK)))
    solved, support, conflicts = dict(known), Counter(), set()
    while True:
        votes = defaultdict(Counter)
        for entry, terms, constant in equations:
            left = {k: n for k, n in terms.items() if k not in solved}
            if len(left) == 1:
                (target, count), = left.items()
                rest = -constant - sum(n * solved[k] for k, n in terms.items() if k in solved)
                votes[target][rest // count if rest % count == 0 else None] += 1
        fresh = {}
        for target, options in votes.items():
            (best, n), = options.most_common(1)
            # A no-return continuation can yield nonsense; demand unanimity.
            if target in conflicts:
                continue
            if len(options) == 1 and best is not None and 0 <= best <= 0x400 and best % 4 == 0:
                fresh[target], support[target] = best, n
            else:
                conflicts.add(target)
        if not fresh:
            return solved, support, {t: dict(votes[t]) for t in conflicts}
        solved.update(fresh)


def lifetimes(entry, code, steps, slots, names):
    """Must-live constructed frame/global/pointer objects before each instruction."""
    before, work = {entry: frozenset()}, [entry]
    while work:
        va = work.pop()
        step, after = steps[va]
        live = before[va]
        name = names.get(step.call[1]) if step.call and step.call[0] == 'imp' else None
        if name and is_member(name) and step.this:
            live = live - {step.this} if name.startswith(DTOR) else live | {step.this}
        # Storage released by ESP (including a by-value argument its callee destroys) is dead.
        sp = after.regs[ESP]
        live = frozenset(b for b in live if b[0] == CONST or b[0][-1] != ESP
                         or sp and b[0] == sp[0] and (b[1] - sp[1]) & MASK < 1 << 31)
        for target in step.targets + ([step.next] if step.falls else []):
            if target not in steps:
                continue
            merged = live if target not in before else before[target] & live
            if before.get(target) != merged:
                before[target] = merged
                work.append(target)
    return before


def observe(entry, code, slots, names, pop, helpers, extent=EXTENT):
    """All witnesses in one function. `helpers` maps vector-iterator VA -> dtor argument index."""
    steps = flow(entry, code, slots, pop)
    result = {'typed': [], 'access': [], 'select': [], 'arrays': [], 'by_value': [], 'returned': [],
              'balanced': balanced(steps)}
    members = {}
    for va, (step, _) in steps.items():
        if not step.call:
            continue
        name = names.get(step.call[1]) if step.call[0] == 'imp' else None
        if name and is_member(name) and step.this:
            members.setdefault(step.this, va)
            result['typed'].append((va, step.this, name))
            # EAX of an earlier member call, unmodified, used as the address of a string.
            reference = step.args.get(step.sp[1]) if name.endswith('ABV01@@Z') and step.sp and step.sp[0] == FRAME else None
            for value in (step.this, reference):
                if value and value[0][0] == 'v' and value[0][2] == EAX and not value[1] and value[0][1] in steps:
                    source = steps[value[0][1]][0].call
                    if source and source[0] == 'imp' and source[1] in names:
                        result['returned'].append((value[0][1], va, names[source[1]]))
        if step.call[0] == 'fn' and step.call[1] in helpers and step.sp and step.sp[0] == FRAME:
            args = [step.args.get((step.sp[1] + 4 * i) & MASK) for i in range(5)]
            dtor = args[helpers[step.call[1]]]
            if dtor and dtor[0][0] == 'imp' and names.get(dtor[0][1], '').startswith(DTOR):
                number = lambda v: v[1] if v and v[0] == CONST else None
                result['arrays'].append({'call': va, 'helper': step.call[1], 'base': number(args[0]),
                                         'size': number(args[1]), 'count': number(args[2])})
    if not members:
        return result
    live = lifetimes(entry, code, steps, slots, names)
    owned = {base for _, base, name in result['typed'] if name.startswith((CTOR, DTOR))}

    def usable(base, va):
        """Borrowed pointer/global: same value is the same object. Anything stack-like, or
        constructed/destroyed here, needs a constructor-to-destructor path at the access."""
        if base in live.get(va, ()):
            return True
        return base not in owned and base[0][-1] != ESP
    for va, (step, _) in steps.items():
        for value, width, mode, dest in step.access:
            if not value:
                continue
            for base in members:
                delta = (value[1] - base[1]) & MASK
                if value[0] == base[0] and delta < extent:
                    if not usable(base, va):
                        continue
                    limits = [c for v, c in step.compare if v == value]
                    result['access'].append({'va': va, 'base': base, 'typed_at': members[base], 'offset': delta,
                                             'width': width, 'mode': mode, 'unsigned_limit': limits[0] if limits else None})
        # cmp dword [obj+c],K ; jb T ; mov r,[obj+p] ; (jmp J) ... T: r = obj+p
        for value, limit in step.compare:
            for base in members:
                if not value or value[0] != base[0] or step.next not in steps:
                    continue
                if not usable(base, va):
                    continue
                jump = steps[step.next][0]
                test = code[step.next][3][-1]
                if test[0] != 'CBRANCH' or test[2][1] != ['register', 512, 1] or jump.next not in steps:
                    continue
                heap, inline = steps[jump.next], steps.get(jump.targets[0])
                for address, width, mode, dest in heap[0].access:
                    if (address and address[0] == base[0] and width == 4 and mode == 'r' and dest is not None
                            and inline and inline[1].regs[dest] == address):
                        result['select'].append({'cmp': va, 'base': base, 'typed_at': members[base],
                                                 'field': (value[1] - base[1]) & MASK, 'below': limit,
                                                 'storage': (address[1] - base[1]) & MASK})
    for va, (step, _) in steps.items():
        if step.call and step.call[0] == 'fn' and step.sp in members and step.sp in live.get(va, ()):
            result['by_value'].append({'call': va, 'callee': step.call[1], 'callee_pop': pop(step.call)})
    return result


def sibling(slots, code, functions, pop):
    """Client-instantiated templates calling _String_base::_Xran/_Xlen. NOT narrow strings: control only."""
    raising = [b'"ram",%d,4' % s for s, (_, n) in slots.items() if n.endswith('@_String_base@std@@SAXXZ')]
    found, owners = defaultdict(Counter), 0
    for entry, (_, spans) in functions.items():
        if not any(n in code.get(va, b'') for lo, hi in spans for va in range(lo, hi + 1) for n in raising):
            continue
        owners += 1
        for step, _ in flow(entry, body(spans, code), slots, pop).values():
            for value, width, mode, _ in step.access:
                if value and value[0] == ('in', ECX):
                    limits = [c for v, c in step.compare if v == value]
                    found['+%x:%d%s' % (value[1], width, mode)]['limit %x' % limits[0] if limits else 'plain'] += 1
    return {'functions': owners, 'this_accesses': found}


def load(repo):
    data = {}
    for name, sha in PINS.items():
        data[name] = (repo / name).read_bytes()
        need(hashlib.sha256(data[name]).hexdigest() == sha, 'identity mismatch: ' + name)
    image, table, listing = data.values()
    slots = imports(image)
    code = {}
    for line in gzip.decompress(listing).splitlines():
        if line:
            code[int(line[1:line.index(b',')])] = line
    functions = {}
    for line in table.decode('ascii').splitlines()[1:]:
        entry, name, _, _, _, ranges = line.split('\t')
        spans = [tuple(int(x, 16) for x in pair.split('-')) for pair in ranges.split(';')]
        functions[int(entry, 16)] = name, spans
    return image, slots, code, functions


def body(spans, code):
    return {va: json.loads(code[va]) for lo, hi in spans for va in range(lo, hi + 1) if va in code}


def ret_bytes(rows):
    """Unique RET operand of a function, or None."""
    counts = set()
    for row in rows.values():
        if row[3] and row[3][-1][0] == 'RETURN':
            adds = [o[2][1][1] for o in row[3] if o[0] == 'INT_ADD' and o[1] == ['register', ESP, 4]]
            counts.add(sum(adds) - 4)
    return counts.pop() if len(counts) == 1 else None


def check_helper(image, spans, stride, call):
    data = b''.join(image[lo - 0x400000:hi + 1 - 0x400000] for lo, hi in spans)
    need(stride in data and call in data, 'vector iterator body differs')


def conditional_targets(code):
    """A listed entry reached by a conditional jump is a split body, not a call entry."""
    return {op[2][0][1] for line in code.values() if b'"CBRANCH"' in line
            for op in json.loads(line)[3] if op[0] == 'CBRANCH' and op[2][0][0] == 'ram'}


def unowned_runs(code, functions, wanted):
    """Straight-line unlisted bodies (atexit thunks): from a terminator boundary to RET."""
    owned = {va for _, spans in functions.values() for lo, hi in spans for va in range(lo, hi + 1) if va in wanted}
    runs = {}
    for va in wanted - owned:
        rows, at = {}, va
        while at in code and len(rows) < 32:
            row = rows[at] = json.loads(code[at])
            last = row[3][-1][0] if row[3] else ''
            if last in ('RETURN', 'BRANCH', 'CBRANCH', 'BRANCHIND'):
                break
            at += row[1]
        if last == 'RETURN':
            runs[va] = rows
    return runs


def report(repo):
    image, slots, code, functions = load(repo)
    names = {s: n for s, (m, n) in slots.items() if m.upper() == 'MSVCP80.DLL'}
    members = {s for s, n in names.items() if is_member(n)}
    direct_word = re.compile(rb'"ram",(\d+),4\]').findall
    wanted = {va for va, line in code.items() if b'"ram"' in line and any(int(n) in members for n in direct_word(line))}
    chosen, direct = {}, set()
    for entry, (name, spans) in functions.items():
        if any(va in wanted for lo, hi in spans for va in range(lo, hi + 1)):
            chosen[entry] = body(spans, code)
            direct.update(o[2][0][1] for row in chosen[entry].values() for o in row[3] if o[0] == 'CALL')
    known = {}
    for target in direct & functions.keys():
        name, spans = functions[target]
        if not any(word in name.lower() for word in STACK_HELPERS):
            count = ret_bytes(body(spans, code))
            if count is not None:
                known['fn', target] = count
    split_bodies = chosen.keys() & conditional_targets(code)
    whole = {e: rows for e, rows in chosen.items() if e not in split_bodies}
    pops, support, conflicts = solve_pops(whole, slots, known)
    by_name = {name: entry for entry, (name, _) in functions.items()}
    build, destroy = by_name["`eh_vector_constructor_iterator'"], by_name["`eh_vector_destructor_iterator'"]
    # ctor: mov ecx,esi; call [ebp+14]; add esi,[ebp+c].  dtor: sub [ebp+8],esi; mov ecx,[ebp+8]; call [ebp+14]
    check_helper(image, functions[build][1], b'\x03\x75\x0c', b'\x8b\xce\xff\x55\x14')
    check_helper(image, functions[destroy][1], b'\x29\x75\x08', b'\x8b\x4d\x08\xff\x55\x14')
    helpers = {build: 4, destroy: 3}
    rows, refused = {}, Counter()
    for entry, rows_ in whole.items():
        try:
            rows[entry] = observe(entry, rows_, slots, names, pops.get, helpers)
        except ValueError as error:
            refused[str(error)] += 1
    arrays = [dict(a, owner=e) for e, r in rows.items() for a in r['arrays']]
    for entry, rows_ in unowned_runs(code, functions, wanted).items():
        arrays += [dict(a, owner=None) for a in observe(entry, rows_, slots, names, pops.get, helpers)['arrays']]
    kinds = lambda base: 'global' if base[0] == CONST else 'frame' if base[0][-1] == ESP else 'pointer'
    summary = {'functions_with_member_slots': len(chosen), 'split_bodies_excluded': len(split_bodies),
               'analysed': len(rows), 'refused': refused,
               'esp_balanced_functions': sum(r['balanced'] for r in rows.values())}
    summary['member_calls_with_known_this'] = sum(len(r['typed']) for r in rows.values())
    abi = {}
    for slot in sorted(members):
        key = 'imp', slot
        abi[names[slot]] = {'slot': hex(slot), 'callee_pop': pops.get(key), 'equations': support[key],
                            'conflict': conflicts.get(key)}
    fields = defaultdict(lambda: {'sites': set(), 'functions': set(), 'limits': Counter()})
    listing = []
    for entry, r in sorted(rows.items()):
        for a in r['access']:
            kind = kinds(a['base'])
            f = fields[a['offset'], a['width'], a['mode'], kind]
            f['sites'].add(a['va'])
            f['functions'].add(entry)
            if a['unsigned_limit'] is not None:
                f['limits'][a['unsigned_limit']] += 1
            listing.append((entry, a['va'], a['typed_at'], kind, a['offset'], a['width'], a['mode'],
                            '' if a['unsigned_limit'] is None else a['unsigned_limit']))
    table = [{'offset': k[0], 'width': k[1], 'mode': k[2], 'base': k[3], 'sites': len(v['sites']),
              'functions': len(v['functions']), 'first': [hex(x) for x in sorted(v['sites'])[:4]],
              'unsigned_limits': dict(v['limits'])} for k, v in sorted(fields.items())]
    by_value = Counter(b['callee_pop'] for r in rows.values() for b in r['by_value'])
    selects = [dict(s, owner=e) for e, r in rows.items() for s in r['select']]
    returned = Counter(name for r in rows.values() for _, _, name in r['returned'])
    probes = [{'owner': hex(owner), 'balanced': rows[owner]['balanced'],
               'direct_accesses': sorted({'%x:+%x' % (a['va'], a['offset']) for a in rows[owner]['access']}),
               'members': [{'call': hex(va), 'this_from_entry_esp': signed(base[1]) if base[0] == FRAME else None,
                            'name': name} for va, base, name in sorted(rows[owner]['typed'], key=lambda t: t[0])]}
              for owner in PROBES]
    sizes = {a['size'] for a in arrays}
    need(sizes == {EXTENT}, 'array witnesses disagree with the scan extent')
    choices = {(s['field'], s['below'], s['storage']) for s in selects}
    need(len(choices) == 1, 'storage selection is not unique')
    (capacity, limit, storage), = choices
    layout = {'extent': EXTENT, 'array_witnesses': len(arrays),
              'selector': {'offset': capacity, 'inline_when_unsigned_below': limit},
              'inline_bytes_or_pointer': storage,
              'accessed': sorted({(k[0], k[1], k[2]) for k in fields}),
              'never_accessed': 'no client witness for any other offset, or for any client write'}
    globals_ = sorted({t[1][1] for r in rows.values() for t in r['typed'] if t[1][0] == CONST})
    gaps = Counter(b - a for a, b in zip(globals_, globals_[1:]))
    return {'summary': summary, 'layout': layout, 'probes': probes, 'eax_used_as_string_address': returned,
            'sibling_4_byte_elements': sibling(slots, code, functions, pops.get), 'abi': abi, 'fields': table, 'arrays': arrays, 'selects': selects,
            'by_value_callee_pop': {str(k): v for k, v in sorted(by_value.items(), key=str)},
            'globals': {'count': len(globals_), 'minimum_gap': min(gaps), 'gap_equal_minimum': gaps[min(gaps)]}}, listing


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--repo', type=Path, default=Path.cwd())
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    result, listing = report(args.repo)
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / 'witness.json').write_text(json.dumps(result, indent=1, default=str) + '\n', encoding='utf8')
    with (args.out / 'accesses.tsv').open('w', encoding='utf8', newline='\n') as out:
        out.write('owner\tva\ttyped_at\tbase\toffset\twidth\tmode\tunsigned_limit\n')
        for row in listing:
            out.write('%08x\t%08x\t%08x\t%s\t%x\t%d\t%s\t%s\n' % row)


if __name__ == '__main__':
    main()
