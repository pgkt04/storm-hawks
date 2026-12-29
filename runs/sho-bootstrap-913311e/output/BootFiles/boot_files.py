"""Static witness: W6 404371 (paths.xml probe) through WinFileSystem to its native file imports.

Reads pinned inert evidence only (PE bytes, P-Code listing, owner and site tables). Never loads,
translates or runs anything. A receipt states what the recovered code requests, not that a site is
reachable today, and grants no service: every listed site must still be an explicit W6 stop.

Every path through each reviewed body is walked symbolically with a two-visit limit per branch
edge. Calls use the contracts below; everything else comes from the P-Code. The ABI assumptions
are in ASSUMPTIONS and are part of the receipt.
"""
import argparse
import csv
import gzip
import hashlib
import json
from pathlib import Path
import struct
import sys

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
SITES = 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20'
INDEX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
VTABLE, BLOCK_VTABLE = 0x8a7e74, 0x8a7fb8
MASK = 0xffffffff
EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI = range(0, 32, 4)
SAVED = (EBX, EBP, ESI, EDI)
STR = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
CPP = '?$char_traits@D@std@@V?$allocator@D@1@@std@@'

ASSUMPTIONS = (
    'callees keep EBX/ESI/EDI/EBP and use only the argument bytes in their contract',
    'callees change caller stack cells only through the objects and buffers passed to them',
    'MSVC80 operator new never returns NULL (null branches are not claimed)',
    'std::string members follow their decorated MSVC ABI; string contents are not evaluated',
    '404190 is walked only for the readFile result that owns one block reference',
    'parsed-section releases 40442f, 40457a and 4045c4 are unidentified thiscalls popping one word',
    'the object graph is the one built by 4048c0->403e60->403d10->408fb0->419d30; a different '
    'object or vtable at run time must stop',
)


class Refused(ValueError):
    pass


def need(ok, why):
    if not ok:
        raise Refused(why)


# symbol: (argument words, callee-popped bytes, result). "this"/"arg0" are MSVC return conventions.
IMPORTS = {
    '??0' + STR + 'QAE@PBD@Z': (1, 4, 'this'),
    '??0' + STR + 'QAE@ABV01@@Z': (1, 4, 'this'),
    '??0' + STR + 'QAE@XZ': (0, 0, 'this'),
    '??1' + STR + 'QAE@XZ': (0, 0, 'value'),
    '??4' + STR + 'QAEAAV01@ABV01@@Z': (1, 4, 'this'),
    '??4' + STR + 'QAEAAV01@PBD@Z': (1, 4, 'this'),
    '?c_str@' + STR + 'QBEPBDXZ': (0, 0, 'cstr'),
    '??$?HDU' + CPP + 'YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@0@Z': (3, 0, 'arg0'),
    '??$?HDU' + CPP + 'YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@PBD@Z': (3, 0, 'arg0'),
    '??$?8DU' + CPP + 'YA_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@PBD@Z': (2, 0, 'value'),
    'getenv': (1, 0, 'value'), 'fopen': (2, 0, 'value'), 'fseek': (3, 0, 'value'), 'ftell': (1, 0, 'value'),
    'fread': (4, 0, 'value'), 'fclose': (1, 0, 'value'), 'GetFileAttributesExA': (3, 12, 'value'),
}
# Local callees: argument words and result. The popped bytes are read from their own RETs.
LOCAL = {0x401c30: (2, 'value'), 0x620e60: (0, 'value'), 0x620be0: (1, 'value'), 0x419d20: (0, 'value'),
         0x694b8e: (0, 'keep'), 0x520c80: (1, 'value'), 0x41a830: (3, 'this'), 0x419d30: (1, 'this'),
         0x408fb0: (1, 'value'), 0x403d10: (0, 'this'), 0x403e60: (1, 'this'), 0x4048c0: (0, 'value'),
         0x403420: (1, 'arg0'), 0x418d40: (3, 'arg0'), 0x401ad0: (0, 'value'), 0x401ae0: (0, 'value'),
         0x40e780: (3, 'arg0'), 0x413a20: (3, 'value'), 0x403f70: (3, 'value'), 0x694c8c: (1, 'value'),
         0x61fc50: (2, 'value'), 0x4046d0: (2, 'value'), 0x404190: (7, 'value'), 0x4023a0: (0, 'value'),
         0x402b60: (0, 'value'),
         0x419df0: (2, 'value'), 0x41a010: (2, 'arg0'), 0x419bb0: (2, 'value'), 0x41aab0: (1, 'this')}
NEW, DELETE = 0x694fd8, 0x694fc6
THUNKS = {NEW: '??2@YAPAXI@Z', DELETE: '??3@YAXPAX@Z'}
# Parsed-section releases in the caller. Their targets are NOT identified here; only the thiscall
# shape (one flag word) is assumed so the walk can reach the block release that follows them.
SECTION_RELEASES = (0x40442f, 0x40457a, 0x4045c4)
FILE_CALLS = ('GetFileAttributesExA', 'fopen', 'fseek', 'ftell', 'fread', 'fclose')
BODIES = (0x419d30, 0x408fb0, 0x403d10, 0x403e60, 0x4048c0, 0x4046d0, 0x404190, 0x419df0, 0x41a010,
          0x419bb0, 0x41a830, 0x41aab0, 0x520c80, 0x419d20, 0x529b70, 0x418d40)


class Evidence:
    """Pinned tables. `patch`, `rows` and `sites` exist so controls can present altered evidence."""

    def __init__(self, repo):
        tools = repo / 'tools'
        sys.path[:0] = [str(tools), str(tools / 'offline')]
        from pe_imports import Image
        export = repo / 'runs/sho-init-913311e/export'
        image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
        functions = (export / 'functions.tsv').read_bytes()
        index = (export / 'indexed/index.json').read_bytes()
        for raw, pin, what in ((image, IMAGE, 'image'), (functions, FUNCTIONS, 'owner map'), (index, INDEX, 'index')):
            need(hashlib.sha256(raw).hexdigest() == pin, 'unreviewed ' + what)
        self.pe = Image(image)
        self.base = self.pe.base
        self.patch = {}
        self.slots = {self.base + r['iat_rva']: (r['module'], r['symbol'])
                      for r in self.pe.imports() + self.pe.delay_imports()}
        rdata, = [s for s in self.pe.sections if s['name'] == '.rdata']
        self.rdata = range(self.base + rdata['rva'], self.base + rdata['rva'] + rdata['virtual_size'])
        self.ranges = {}
        for r in csv.DictReader(functions.decode('ascii').splitlines(), delimiter='\t'):
            va = int(r['entry_va'], 16)
            if va in BODIES or va in LOCAL:
                self.ranges[va] = [tuple(int(x, 16) for x in p.split('-')) for p in r['inclusive_ranges'].split(';')]
        need(set(BODIES) | set(LOCAL) <= set(self.ranges), 'reviewed body has no owner')
        self.rows = self._listing(export / 'indexed', json.loads(index)['bands'])
        self.sites = self._sites(repo / 'runs/sho-init-913311e/generated/sites.tsv')

    def _listing(self, directory, pins):
        wanted = [span for spans in self.ranges.values() for span in spans]
        bands = {lo & ~0xffff for span in wanted for lo in span}
        out = {}
        with (directory / 'sho.text.jsonl.gz.tsv').open(encoding='ascii') as table, \
                (directory / 'sho.text.jsonl.gz').open('rb') as stream:
            for r in csv.DictReader(table, delimiter='\t'):
                band = int(r['band_va'], 16)
                if band not in bands:
                    continue
                stream.seek(int(r['file_offset']))
                raw = stream.read(int(r['compressed_bytes']))
                need(hashlib.sha256(raw).hexdigest() == pins[r['band_va']], 'unreviewed listing band')
                spans = [s for s in wanted if s[0] >> 16 << 16 <= band <= s[1]]
                for line in gzip.decompress(raw).splitlines():
                    va = int(line[1:line.index(b',')])
                    if any(lo <= va <= hi for lo, hi in spans):
                        row = json.loads(line)
                        out[va] = row
        return out

    def _sites(self, path):
        raw = path.read_bytes()
        need(hashlib.sha256(raw).hexdigest() == SITES, 'unreviewed sites table')
        out = {}
        for line in raw.splitlines()[1:]:
            va, _, _, owner, _, kind, _, reason = line.split(b'\t')
            va = int(va, 16)
            if va in self.rows:
                out[va] = (int(owner, 16) if owner else None, kind.decode(), reason.decode())
        return out

    def raw(self, va, size):
        at = self.pe.offset(va - self.base, size)
        data = bytearray(self.pe.data[at:at + size])
        for i in range(size):
            data[i] = self.patch.get(va + i, data[i])
        return bytes(data)

    def u32(self, va):
        return struct.unpack('<I', self.raw(va, 4))[0]

    def owner(self, va):
        return next((f for f, spans in self.ranges.items() if any(lo <= va <= hi for lo, hi in spans)), None)

    def body(self, entry):
        rows = [self.rows[va] for va in sorted(self.rows) if self.owner(va) == entry]
        need(rows and rows[0][0] == entry, f'no body {entry:x}')
        return rows

    def pop(self, entry):
        """Callee cleanup, read from the RET bytes and joined with the P-Code stack effect."""
        found = set()
        for va, width, name, ops in self.body(entry):
            if name == 'RET':
                raw = self.raw(va, width)
                need(raw in (b'\xc3', b'\xf3\xc3') or width == 3 and raw[0] == 0xc2, f'unknown RET {va:x}')
                count = int.from_bytes(raw[1:], 'little') if width == 3 else 0
                adds = [o[2][1][1] for o in ops if o[0] == 'INT_ADD' and o[1][:2] == ['register', ESP]]
                need(sum(adds) == 4 + count, f'RET {va:x} differs from its P-Code')
                found.add(count)
        need(len(found) == 1, f'{entry:x} has no single cleanup')
        return found.pop()


# Symbolic values: int, or ('L', atom, offset) for atom+offset modulo 2^32.
def lin(atom, offset=0):
    return ('L', atom, offset & MASK)


def plus(a, b, sign=1):
    if isinstance(b, int):
        return (a + sign * b) & MASK if isinstance(a, int) else lin(a[1], a[2] + sign * b)
    if sign == 1 and isinstance(a, int):
        return plus(b, a)
    if sign == -1 and not isinstance(a, int) and a[1] == b[1]:
        return (a[2] - b[2]) & MASK
    return lin(('add' if sign == 1 else 'sub', a, b))


def signed(x, size=4):
    top = 1 << size * 8 - 1
    return (x & 2 * top - 1 ^ top) - top


PREDICATES = ('INT_EQUAL', 'INT_LESS', 'INT_SLESS', 'INT_SBORROW', 'BOOL_AND', 'BOOL_OR', 'not')


def fold(op, size, args):
    a, b = (*args, None)[:2]
    ints = all(isinstance(x, int) for x in args)
    if op == 'COPY':
        return a
    if op in ('INT_ADD', 'INT_SUB') and size == 4:
        return plus(a, b, 1 if op == 'INT_ADD' else -1)
    if op == 'INT_MULT' and b == 1:
        return a
    if a == b and op in ('INT_AND', 'INT_OR'):
        return a
    if a == b and op in ('INT_XOR', 'INT_SUB', 'INT_NOTEQUAL', 'INT_LESS', 'INT_SLESS'):
        return 0
    if a == b and op == 'INT_EQUAL':
        return 1
    if op == 'BOOL_NEGATE':
        if ints:
            return 1 - a
        return a[1][1] if a[1][0] == 'not' else lin(('not', a))
    if op == 'INT_EQUAL' and isinstance(a, int) and not isinstance(b, int):
        a, b = b, a
    if op == 'INT_SBORROW' and b == 0:
        return 0
    if op == 'INT_EQUAL' and b == 0 and isinstance(a, tuple) and a[1][0] in PREDICATES:
        return fold('BOOL_NEGATE', 1, [a])
    if op == 'INT_EQUAL' and isinstance(b, int) and not isinstance(a, int):
        return lin((op, size, lin(a[1]), (b - a[2]) & MASK))
    if op == 'INT_NOTEQUAL':
        return fold('BOOL_NEGATE', 1, [fold('INT_EQUAL', 1, args)])
    if op in ('BOOL_AND', 'BOOL_OR'):
        absorb = op == 'BOOL_OR'
        if absorb in (a, b):
            return int(absorb)
        if isinstance(a, int):
            return b
        if isinstance(b, int):
            return a
    if ints:
        if op == 'INT_EQUAL':
            return int(a == b)
        if op == 'INT_LESS':
            return int(a < b)
        if op == 'INT_SLESS':
            return int(signed(a) < signed(b))
        if op in ('INT_AND', 'INT_OR', 'INT_XOR'):
            return {'INT_AND': a & b, 'INT_OR': a | b, 'INT_XOR': a ^ b}[op]
        if op == 'INT_SBORROW':
            return int(not -1 << 31 <= signed(a) - signed(b) < 1 << 31)
    return lin((op, size, *args))


class State:
    def __init__(self, seeds=()):
        self.reg = {r: lin(f'r{r}') for r in range(0, 32, 4)}
        self.mem = {}
        self.facts = {}
        self.edges = {}
        self.calls = []
        self.stores = []
        self.trace = []
        self.loads = []
        self.serial = 0
        for address, value in seeds:
            self.mem[address] = (4, value)

    def copy(self):
        new = object.__new__(State)
        new.__dict__ = {k: v.copy() if isinstance(v, (dict, list)) else v for k, v in self.__dict__.items()}
        return new

    def load(self, e, address, size):
        self.loads.append(address)
        cell = self.mem.get(address)
        if cell and cell[0] == size:
            return cell[1]
        if isinstance(address, int):
            if address in e.slots and size == 4:
                return lin(('iat', address))
            if address in e.rdata and address + size - 1 in e.rdata:
                return int.from_bytes(e.raw(address, size), 'little')
        for other, (width, _) in self.mem.items():
            distance = plus(other, address, -1)
            if isinstance(distance, int) and -width < signed(distance) < size:
                return lin(('partial', address, size, len(self.stores)))
        return lin(('mem', address, size))

    def store(self, address, size, value):
        for other in list(self.mem):
            distance = plus(other, address, -1)
            if isinstance(distance, int) and -self.mem[other][0] < signed(distance) < size:
                del self.mem[other]
        self.mem[address] = (size, value)
        self.stores.append((address, size, value))

    def get(self, e, node, unique):
        space, at, size = node
        if space == 'const':
            return at & (1 << size * 8) - 1
        if space == 'ram':
            return self.load(e, at, size)
        if space == 'unique':
            return unique[at, size]
        need(space == 'register', f'unknown space {space}')
        if at >= 32:
            return self.reg.get((at, size), lin(('reg', at, size)))
        base = at & ~3
        value = self.reg[base]
        if size == 4 and at == base:
            return value
        if isinstance(value, int):
            return value >> (at - base) * 8 & (1 << size * 8) - 1
        if value[1][0] == 'insert' and value[1][1:3] == (at - base, size):
            return value[1][3]
        return lin(('piece', at - base, size, value))

    def put(self, node, value, unique):
        space, at, size = node
        if space == 'unique':
            unique[at, size] = value
        elif space == 'ram':
            self.store(at, size, value)
        elif at >= 32:
            self.reg[at, size] = value
        elif size == 4 and not at & 3:
            self.reg[at] = value
        else:
            base = at & ~3
            self.reg[base] = lin(('insert', at - base, size, value, self.reg[base]))


def join_call(e, row):
    """Decode the CALL bytes independently of the P-Code target."""
    va, width, name, ops = row
    raw = e.raw(va, width)
    op, _, (target,) = ops[-1]
    if raw[0] == 0xe8 and width == 5:
        want = va + 5 + int.from_bytes(raw[1:], 'little', signed=True) & MASK
        need(op == 'CALL' and target[:2] == ['ram', want], f'CALL {va:x} bytes and P-Code differ')
        return 'direct'
    if raw[:2] == b'\xff\x15' and width == 6:
        form, source = 'iat', ['ram', int.from_bytes(raw[2:], 'little'), 4]
    else:
        need(width == 2 and raw[0] == 0xff and raw[1] & 0xf8 == 0xd0, f'unreviewed CALL form {va:x}')
        form, source = 'register', ['register', (raw[1] & 7) * 4, 4]
    need(op == 'CALLIND' and ops[0] == ['COPY', target, [source]], f'{form} CALL {va:x} bytes and P-Code differ')
    return form


class Walk:
    """All bounded paths of one body. `effects` maps a callee to an extra reviewed state change."""

    def __init__(self, e, effects=None):
        self.e, self.effects = e, effects or {}

    def call(self, state, row):
        e, (va, width, _, ops) = self.e, row
        form = join_call(e, row)
        target = ops[-1][2][0]
        value = target[1] if form == 'direct' else state.get(e, target, self.unique)
        top = state.reg[ESP]
        need(top[1] == 'r16' and state.load(e, top, 4) == va + width, f'CALL {va:x} return slot')
        before = plus(top, 4)
        this = state.reg[ECX]
        if isinstance(value, tuple) and value[1][0] == 'iat':
            module, name = e.slots[value[1][1]]
            need(name in IMPORTS, f'{va:x}: no contract for {module}!{name}')
            count, pop, result = IMPORTS[name]
            name = f'{module}!{name}'
        elif form == 'register' and va in SECTION_RELEASES and not isinstance(value, int):
            count, pop, result, name = 1, 4, 'value', 'unidentified section release'
        else:
            need(isinstance(value, int), f'{va:x}: unresolved call target')
            if value in THUNKS:
                raw = e.raw(value, 6)
                slot = int.from_bytes(raw[2:], 'little')
                need(raw[:2] == b'\xff\x25' and e.slots.get(slot) == ('MSVCR80.dll', THUNKS[value]),
                     f'{va:x}: allocation thunk')
                count, pop, result, name = 1, 0, 'value', THUNKS[value]
            else:
                need(value in LOCAL, f'{va:x}: no contract for {value:x}')
                (count, result), pop, name = LOCAL[value], e.pop(value), f'{value:x}'
        args = tuple(state.load(e, plus(before, 4 * i), 4) for i in range(count))
        state.serial += 1
        ret = lin(('ret', va, state.serial))
        event = {'pc': va, 'form': form, 'target': name, 'this': this, 'args': args, 'pop': pop, 'ret': ret,
                 'resume': va + width, 'ceiling': -signed(before[2])}
        state.calls.append(event)
        keep = state.reg[EAX], state.reg[EDX]
        state.reg[ESP] = after = plus(before, pop)
        state.reg[ECX] = lin(('clobbered', va, state.serial, ECX))
        state.reg[EDX] = lin(('clobbered', va, state.serial, EDX))
        if result == 'keep':
            state.reg[EAX], state.reg[EDX] = keep
        else:
            state.reg[EAX] = {'this': this, 'arg0': args[0] if args else None, 'cstr': lin(('cstr', this)),
                              'value': ret}[result]
        event['ret'] = state.reg[EAX]
        if name == THUNKS[NEW]:
            state.facts[('INT_EQUAL', 1, ret, 0)] = 0
        for address in [a for a in state.mem if isinstance(a, tuple) and a[1] == 'r16' and signed(a[2]) < signed(after[2])]:
            del state.mem[address]
        if value in self.effects:
            self.effects[value](state, event)

    def decide(self, state, value):
        """Truth under this path's earlier branches, or None. Never guesses a direction."""
        if isinstance(value, int):
            return bool(value)
        op, *parts = value[1]
        if value[1] in state.facts:
            return bool(state.facts[value[1]])
        if op == 'not':
            known = self.decide(state, parts[0])
            return None if known is None else not known
        if op in ('BOOL_AND', 'BOOL_OR'):
            known = [self.decide(state, p) for p in parts[1:]]
            absorb = op == 'BOOL_OR'
            return absorb if absorb in known else None if None in known else not absorb
        return None

    def learn(self, state, value, taken):
        if isinstance(value, int):
            return
        op, *parts = value[1]
        state.facts[value[1]] = int(taken)
        if op == 'not':
            self.learn(state, parts[0], not taken)
        elif op == 'BOOL_AND' and taken or op == 'BOOL_OR' and not taken:
            for p in parts[1:]:
                self.learn(state, p, taken)

    def run(self, entry, seeds=(), stop=(), facts=None, start=None, visits=2):
        e = self.e
        rows = {r[0]: r for r in e.body(entry)}
        first = State(seeds)
        first.facts.update(facts or {})
        work, done = [(entry, first)], []
        while work:
            need(len(work) + len(done) < 4000, f'{entry:x}: too many paths')
            pc, state = work.pop()
            while True:
                if pc in stop:
                    state.end = pc
                    done.append(state)
                    break
                need(pc in rows, f'{entry:x}: control leaves the reviewed body at {pc:x}')
                row = rows[pc]
                self.unique, follow = {}, pc + row[1]
                state.trace.append(pc)
                finished = dead = False
                for op, out, args in row[3]:
                    if op in ('CALL', 'CALLIND'):
                        self.call(state, row)
                    elif op == 'STORE':
                        address, value = (state.get(e, x, self.unique) for x in args[1:])
                        state.store(address, args[2][2], value)
                    elif op == 'LOAD':
                        address = state.get(e, args[1], self.unique)
                        state.put(out, state.load(e, address, out[2]), self.unique)
                    elif op == 'BRANCH':
                        follow = args[0][1]
                    elif op == 'CBRANCH':
                        value = state.get(e, args[1], self.unique)
                        known = self.decide(state, value)
                        choices = [True, False] if known is None else [known]
                        allowed = [t for t in choices if state.edges.get((pc, t), 0) < visits]
                        if not allowed:
                            dead = True
                            break
                        for taken in allowed:
                            other = state if taken == allowed[-1] else state.copy()
                            other.edges[pc, taken] = other.edges.get((pc, taken), 0) + 1
                            self.learn(other, value, taken)
                            if other is not state:
                                work.append((args[0][1] if taken else pc + row[1], other))
                        follow = args[0][1] if allowed[-1] else pc + row[1]
                    elif op == 'RETURN':
                        need(state.get(e, args[0], self.unique) == lin(('mem', lin('r16'), 4)), f'{pc:x}: return address')
                        need(state.reg[ESP] == lin('r16', 4 + e.pop(entry)), f'{pc:x}: unbalanced stack')
                        need(all(state.reg[r] == lin(f'r{r}') for r in SAVED), f'{pc:x}: callee-saved register')
                        finished = True
                    else:
                        values = [state.get(e, x, self.unique) for x in args]
                        state.put(out, fold(op, out[2], values), self.unique)
                if dead:
                    break
                if finished:
                    state.end = pc
                    done.append(state)
                    break
                pc = follow
        need(done, f'{entry:x}: no complete path')
        return done


def arg(i):
    return lin(('mem', lin('r16', 4 + 4 * i), 4))


def only(paths, why):
    need(len(paths) == 1, f'{why}: {len(paths)} paths')
    return paths[0]


def picks(state, *names):
    return [c for c in state.calls if any(c['target'] == n or c['target'].endswith('!' + n) for n in names)]


def constructed(e):
    """Follow the only constructor chain. The result is the concrete vtable, not a type guess."""
    walk = Walk(e)
    fs = only(walk.run(0x419d30), 'filesystem constructor')
    this = lin(f'r{ECX}')
    vtable = fs.load(e, this, 4)
    need(vtable == VTABLE and fs.reg[EAX] == this, '419d30 does not publish the reviewed vtable')
    copy, = picks(fs, '??0' + STR + 'QAE@ABV01@@Z')
    need((copy['this'], copy['args']) == (plus(this, 4), (arg(0),)), '419d30 base path')

    make = only(walk.run(0x408fb0), 'filesystem factory')
    new, ctor = make.calls
    need(new['target'] == THUNKS[NEW] and new['args'] == (0x20,), '408fb0 allocation')
    need(ctor['target'] == '419d30' and ctor['this'] == new['ret'] == make.reg[EAX] and ctor['args'] == (arg(0),),
         '408fb0 construction')

    impl = only(walk.run(0x403d10), 'resource object constructor')
    factory, = picks(impl, '408fb0')
    empty, = picks(impl, '??0' + STR + 'QAE@PBD@Z')
    need(factory['args'] == (empty['this'],) and e.raw(empty['args'][0], 1) == b'\0', '403d10 base path is not ""')
    need(impl.load(e, plus(this, 0xc), 4) == factory['ret'], '403d10 does not store the filesystem at +0c')
    need(impl.load(e, plus(this, 0x18), 4) == 0, '403d10 path vector is not empty')
    need(not [s for s in impl.stores if s[0] == plus(this, 8) and s[2] != 0], '403d10 module filesystem')

    box = only(walk.run(0x403e60), 'resource singleton constructor')
    need([c['target'] for c in box.calls] == [THUNKS[NEW], '403d10'] and box.calls[0]['args'] == (0x40,)
         and box.calls[1]['this'] == box.calls[0]['ret'] == box.load(e, this, 4), '403e60 singleton')

    # Fresh thread slot and unconstructed singleton: the slot becomes &a53f10. Other values are not claimed.
    fresh = [s for s in walk.run(0x4048c0) if picks(s, '403e60')]
    need(fresh, '4048c0 never constructs')
    for state in fresh:
        made, = picks(state, '403e60')
        need(made['this'] == 0xa53f10 == state.reg[EAX] and made['args'] == (0,), '4048c0 singleton address')
    return vtable


def virtual(e, vtable, offset):
    need(vtable in e.rdata, 'vtable is not in read-only data')
    return e.u32(vtable + offset)


def owned_file(state, sret):
    """One readFile path: exact handle use, one close, and what the return slot owns."""
    calls = state.calls
    opened, = [c for c in calls if c['target'] == '419bb0']
    need(opened['form'] == 'register' and opened['this'] == lin(f'r{ECX}') and opened['args'] == (arg(1), 0x8a7744),
         'readFile open request')
    handle = opened['ret']
    files = picks(state, *FILE_CALLS)
    null = state.facts.get(('INT_EQUAL', 1, handle, 0))
    need(not [a for a in state.loads + [s[0] for s in state.stores] if isinstance(a, tuple) and a[1] == handle[1]],
         'readFile dereferences the FILE pointer')
    kept = [s[0] for s in state.stores if s[2] == handle and (isinstance(s[0], int) or s[0][1] != 'r16')]
    need(kept == ([sret] if null else []), 'readFile stores the FILE pointer')
    result = state.load(None, sret, 4) if sret in state.mem else None
    if null:
        need(not files and result == handle, 'readFile uses a null handle')
        return 'missing'
    need(null == 0, 'readFile does not test the handle')
    names = [c['target'].split('!')[1] for c in files]
    reads = [c for c in files if c['target'].endswith('!fread')]
    need(names == ['fseek', 'ftell', 'fseek'] + ['fread'] * len(reads) + ['fclose'], f'file order {names}')
    need(all(c['args'][3 if c in reads else 0] == handle for c in files), 'file handle differs')
    need(files[0]['args'][1:] == (0, 2) and files[2]['args'][1:] == (0, 0), 'seek arguments')
    size = files[1]['ret']
    closed = calls.index(files[-1])
    block = [c for c in calls if c['target'] == '41a830']
    if not block:
        need(not reads and result == 0, 'empty file result')
        return 'empty'
    block, = block
    new = calls[calls.index(block) - 1]
    need(new['target'] == THUNKS[NEW] and new['args'] == (0x14,) and block['this'] == new['ret'] and
         block['args'] == (0, size, 0), 'BinaryBlock construction')
    data = lin(('mem', plus(block['this'], 8), 4))
    at = 0
    for c in reads:
        left = plus(size, at, -1)
        need(c['args'][0] == plus(at, data) and c['args'][1] in (0x20000, left) and c['args'][2] == 1, 'fread request')
        at = plus(at, c['args'][1])
    last = reads[-1]['ret'] if reads else None
    deleted = [c for c in calls if c['target'] == '41aab0']
    if result == block['this']:
        need(reads and not deleted and state.facts.get(('INT_EQUAL', 1, last, 0)) == 0, 'readFile success condition')
        need(state.load(None, plus(result, 4), 4) == 1, 'readFile transfers more or less than one reference')
        return 'read'
    need(result == 0 and len(deleted) == 1 and calls.index(deleted[0]) > closed and
         deleted[0]['this'] == block['this'] and deleted[0]['args'] == (1,), 'failed readFile leaks its block')
    return 'read-failed' if reads else 'no-buffer'


def block_effect(e):
    """BinaryBlock constructor facts used after 41a830: vtable, zero reference count, length."""
    for va, raw in ((0x41a854, b'\x8b\xf1'), (0x41a862, b'\xc7\x46\x04' + bytes(4)),
                    (0x41a873, b'\xc7\x06' + BLOCK_VTABLE.to_bytes(4, 'little')), (0x41a879, b'\x89\x5e\x0c')):
        need(e.raw(va, len(raw)) == raw, f'BinaryBlock initial state {va:x}')

    def install(state, call):
        for offset, value in ((0, BLOCK_VTABLE), (4, 0), (0xc, call['args'][1])):
            state.mem[plus(call['this'], offset)] = (4, value)
    return install


# How the caller spells the directory: strip the leaf, map \\ to /, end with one /. Bytes only;
# the resulting text is an inference because no std::string member is evaluated here.
NAME_FORM = ((0x4034c0, 'e83bfdffff'), (0x4034f2, 'c64424172f'), (0x4034f7, 'c64424165c'), (0x403529, 'e802edffff'),
             (0x4032ff, '688c698a00'), (0x40335c, 'e8bff9ffff'), (0x402da6, 'c64424172f'), (0x402dab, 'c64424165c'),
             (0x402ddf, 'e84cf4ffff'), (0x402e06, '80382f740c6a2f'), (0x402256, '3a1675048a118810'))


def analyze(e):
    vtable = constructed(e)
    probe, readdir, read, open_ = (virtual(e, vtable, x) for x in (4, 0xc, 0x10, 0x24))
    need((probe, readdir, read, open_) == (0x419df0, 0x41a410, 0x41a010, 0x419bb0), 'vtable entries')
    need(virtual(e, BLOCK_VTABLE, 0) == 0x41aab0, 'BinaryBlock deleting destructor')
    sites, receipt, stops = {}, {}, {}

    def blocked(name, state):
        """Every explicit W6 stop on one concrete path, in order; the shortest such path is kept."""
        found = [f'{va:x} {e.sites[va][2]}' for va in state.trace if va in e.sites and e.sites[va][1] == 'stop']
        if name not in stops or len(found) < len(stops[name]):
            stops[name] = found

    def record(call, role):
        va = call['pc']
        old = sites.setdefault(va, {'role': role, 'owner': e.owner(va), 'form': call['form'], 'target': call['target'],
                                    'args': len(call['args']), 'callee_pop': call['pop'], 'resume': call['resume'],
                                    'return_slot_offset': call['ceiling']})
        need((old['target'], old['return_slot_offset'], old['callee_pop']) ==
             (call['target'], call['ceiling'], call['pop']), f'{va:x}: path-dependent call shape')

    # The caller: a fresh resource object, no environment override, empty search argument.
    this, fs = lin(f'r{ECX}'), lin('filesystem')
    seeds = ((plus(this, 0xc), fs), (plus(this, 0x18), 0), (fs, vtable))

    def parsed(state, call):       # sections keep BinaryPtr copies, so the later count is unknown
        need(state.load(e, plus(call['args'][2], 4), 4) == 2, 'parser BinaryPtr copy is not counted')
        state.store(plus(call['args'][2], 4), 4, lin(('count after parser', call['pc'])))

    def returned(state, call):     # the 'read' result of owned_file; a null block is not modeled
        block = lin(('block', call['pc']))
        state.store(call['args'][0], 4, block)
        state.mem[block], state.mem[plus(block, 4)] = (4, BLOCK_VTABLE), (4, 1)
        state.facts[('INT_EQUAL', 1, block, 0)] = 0
    walk = Walk(e, {0x41a010: returned, 0x418d40: parsed})
    missing = loaded = released = 0
    for state in walk.run(0x404190, seeds, stop=(0x40444f, 0x4045ef, 0x404213), visits=1):
        test = [c for c in state.calls if c['pc'] == 0x404371]
        if state.end == 0x404213:       # BW_RES_PATH present: not this profile
            need(not test, 'environment path reaches the probe')
            continue
        test, = test
        joined, = [c for c in state.calls if c['pc'] == 0x40434f]
        need(test['form'] == 'register' and test['target'] == f'{probe:x}' and test['this'] == fs and
             test['args'] == (joined['args'][0], 0), '404371 request')
        need(joined['args'][2] == 0x8a6c38 and e.raw(0x8a6c38, 10) == b'paths.xml\0', '404371 name')
        need(not [s for s in state.stores if isinstance(s[0], tuple) and s[0][1] in (this[1], fs[1])],
             '404190 changes the resource object or filesystem')
        record(test, 'probe')
        absent = state.facts.get(('INT_EQUAL', 1, test['ret'], 0))
        got = [c for c in state.calls if c['pc'] == 0x4043ab]
        if absent:
            need(not got and state.end == 0x4045ef, 'read after a zero probe')
            missing += 1
            continue
        got, = got
        need(absent == 0 and state.calls.index(got) > state.calls.index(test) and got['form'] == 'register' and
             got['target'] == f'{read:x}' and got['this'] == fs and got['args'][1] == test['args'][0], '4043ab request')
        record(got, 'read whole file')
        parse, = [c for c in state.calls if c['pc'] == 0x4043ef]
        block = lin(('block', got['pc']))
        need(parse['args'][2] == block and parse['args'][1] ==
             next(c['this'] for c in state.calls if c['pc'] == 0x4043be), 'parser arguments')
        loaded += 1
        if state.end == 0x40444f and 0x4042e7 in state.trace:     # empty search argument
            blocked('404190 to parsed section', state)
        if state.end == 0x4045ef:       # parser returned no section: the caller drops its reference
            need(state.load(e, got['args'][0], 4) == 0, 'returned block slot is not cleared')
            for c in [c for c in state.calls if c['pc'] == 0x4045e9]:
                need(c['target'] == '41aab0' and c['this'] == block and c['args'] == (1,), 'block release')
                record(c, 'release returned block at zero references')
                released += 1
    need(loaded and missing and released, '404371 outcomes')

    for va, raw in NAME_FORM:
        need(e.raw(va, len(raw) // 2) == bytes.fromhex(raw), f'directory spelling {va:x}')
    need(e.raw(0x8a698c, 3) == b'\\/\0', 'directory separators')

    # 419df0: attributes only.
    tail = {}
    for state in Walk(e).run(probe):
        native = picks(state, *FILE_CALLS)
        if not native:
            need(state.reg[EAX] == 0, 'probe result without a query')
            tail['empty name'] = 0
            continue
        query, = native
        name, level, data = query['args']
        joined = next(c for c in reversed(state.calls[:state.calls.index(query)]) if '?H' in c['target'])
        need(joined['args'] == (joined['args'][0], plus(this, 4), arg(0)) and name == lin(('cstr', joined['args'][0])),
             'probe name is not base+argument')
        need(level == 0 and data[1] == 'r16' and signed(data[2]) == -0x30, 'probe output buffer')
        record(query, 'attributes only')
        attributes = state.load(e, data, 4)
        failed = state.facts.get(('INT_EQUAL', 1, query['ret'], 0))
        outside = [s for s in state.stores if s[0] == arg(1)]
        if failed or state.facts.get(('INT_EQUAL', 1, attributes, MASK)):
            need(state.reg[EAX] == 0, 'missing file result')
            tail['missing'] = 0
        elif state.facts.get(('INT_EQUAL', 1, arg(1), 0)):
            need(not outside, 'NULL information pointer is written')
            tail['present'] = '2 file, 1 directory'
            blocked('419df0 present', state)
        stamps = [c['pc'] for c in state.calls if c['target'] == '419d20']
        need(len(stamps) == 1, 'probe timing helper')
    need(set(tail) == {'empty name', 'missing', 'present'}, 'probe outcomes')
    need(e.raw(0x419f3c, 9) == bytes.fromhex('2410 f6d8 1bc0 83c002'), 'probe result encoding')

    # 41a010 and 419bb0.
    kinds = set()
    for state in Walk(e, {0x41a830: block_effect(e)}).run(read, ((this, vtable),)):
        kind = owned_file(state, arg(0))
        kinds.add(kind)
        if kind == 'read':
            blocked('41a010 read', state)
        for c in picks(state, *FILE_CALLS):
            record(c, 'whole-file read')
        for c in state.calls:
            if c['target'] == '419bb0':
                record(c, 'open through vtable +24')
            elif c['target'] == '41aab0':
                record(c, 'release failed block')
    need(kinds == {'missing', 'empty', 'read', 'read-failed', 'no-buffer'}, f'readFile outcomes {sorted(kinds)}')
    need(e.raw(0x8a7744, 3) == b'rb\0', 'open mode')
    for state in Walk(e).run(open_):
        call, = picks(state, *FILE_CALLS)
        joined, = [c for c in state.calls if '?H' in c['target']]
        need(call['target'] == 'MSVCR80.dll!fopen' and call['args'] == (lin(('cstr', joined['args'][0])), arg(1)) and
             joined['args'][1:] == (plus(this, 4), arg(0)), 'fopen request')
        null = state.facts[('INT_EQUAL', 1, call['ret'], 0)]
        need(state.reg[EAX] == (0 if null else call['ret']), 'open result')
        record(call, 'open for reading')
        if not null:
            blocked('419bb0 open', state)

    # Parser ownership: value/tag pointers alias block bytes and each section can retain BinaryPtr.
    # 418e54 loads block+08 with no null guard, so a failed read after a positive probe must stop.
    for va, raw in ((0x418e54, '8b4608'), (0x418fd8, 'c60600'), (0x419401, 'c6040100'), (0x4192e2, 'c60600')):
        need(e.raw(va, len(raw) // 2) == bytes.fromhex(raw), f'parser block access {va:x}')
    retained = [r[0] for r in e.body(0x418d40) if r[2] == 'CALL' and r[3][-1][2][0][:2] == ['ram', 0x529b70]]
    need(retained == [0x419198, 0x4192e5, 0x419309], 'parser reference copies')

    # Nothing here is executable in W6: each native or indirect call is still an explicit stop.
    for va, item in sites.items():
        owner, kind, reason = e.sites.get(va, (None, None, None))
        want = 'import:' + item['target'] if item['form'] == 'iat' else 'not-near-direct-call'
        need(owner == item['owner'] and (kind, reason) == ('stop', want), f'{va:x}: W6 site is not the reviewed stop')
        item['w6_reason'] = reason
    need(e.sites[0x41a0d9] == (read, 'stop', 'import-value:MSVCR80.dll!fseek'), 'fseek register source')
    need(e.sites[0x419d20] == (0x419d20, 'stop', 'instruction:RDTSC') and e.raw(0x419d20, 2) == b'\x0f\x31', 'RDTSC stop')
    receipt['vtable'] = {'address': f'{vtable:x}', '+04': f'{probe:x}', '+10': f'{read:x}', '+24': f'{open_:x}',
                         'block': f'{BLOCK_VTABLE:x}', 'block +00': '41aab0'}
    receipt['root'] = {'singleton': 'a53f10', 'filesystem_field': '+0c', 'constructors': '4048c0 403e60 403d10 408fb0 419d30'}
    receipt['probe_result'] = tail
    receipt['read_outcomes'] = sorted(kinds)
    receipt['extra_stops'] = {'41a0d9': e.sites[0x41a0d9][2], '419d20': e.sites[0x419d20][2]}
    receipt['sites'] = {f'{va:x}': {**i, 'owner': f'{i["owner"]:x}', 'resume': f'{i["resume"]:x}'}
                        for va, i in sorted(sites.items())}
    receipt['stops_on_success_path'] = stops
    receipt['stops_in_helper_bodies'] = {
        f'{f:x}': [f'{r[0]:x} {e.sites[r[0]][2]}' for r in e.body(f) if e.sites.get(r[0], ('', ''))[1] == 'stop']
        for f in (0x403420, 0x401c30, 0x620e60, 0x620be0, 0x419d20, 0x41a830, 0x41aab0)}
    receipt['assumptions'] = list(ASSUMPTIONS)
    receipt['grants'] = []
    return receipt


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('repo', type=Path)
    try:
        print(json.dumps(analyze(Evidence(parser.parse_args().repo)), indent=1))
    except (OSError, ValueError) as error:
        sys.exit(f'refused: {error}')


if __name__ == '__main__':
    main()
