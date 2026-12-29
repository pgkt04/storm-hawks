"""Static provenance matcher for CreateMutexA and its slot 4-6 handle consumers.

Reads pinned bytes and P-code as records. Def/use edges and literals are compared;
nothing is executed or evaluated. A match says what a site requires, never what a
host call returned. Any shape outside the grammar is refused.
"""
import argparse
import csv
import gzip
import hashlib
import json
import struct
from collections import Counter, defaultdict, deque
from pathlib import Path
from typing import NamedTuple

W6 = Path('runs/sho-init-913311e/export')
W12 = Path('runs/sho-effects-913311e/generated/sites.tsv')
W13 = Path('runs/sho-methods-913311e/export/functions.tsv')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W12: '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0',
    W13: '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759',
    W6/'functions.tsv': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    W6/'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W6/'indexed/sho.text.jsonl.gz.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
}
BASE, TABLE, TABLE_END, ATEXIT = 0x400000, 0x8a4a48, 0x8a68d0, 0x694c8c
CREATE, CLOSE, WAIT, RELEASE = 0x8a40fc, 0x8a40f8, 0x8a40f4, 0x8a40f0
IAT = {CREATE: ('KERNEL32.dll!CreateMutexA', 3), CLOSE: ('KERNEL32.dll!CloseHandle', 1),
       WAIT: ('KERNEL32.dll!WaitForSingleObject', 2), RELEASE: ('KERNEL32.dll!ReleaseMutex', 1)}
EAX, ECX, EBX, ESP, EBP, ESI, EDI = 0, 4, 12, 16, 20, 24, 28
NAMES = dict(zip(range(0, 32, 4), 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()))
SLOTS = {4: (0x88e860, 0xa53f44), 5: (0x88e8a0, 0xa53f5c), 6: (0x88e8d0, 0xa53f7c)}
# (call site, owner, IAT slot, handle provenance). Pool methods take the object in ECX.
CONSUMERS = [
    (0x41b308, 0x41b2c0, WAIT, '[a53f5c]'), (0x41b565, 0x41b2c0, RELEASE, '[a53f5c]'),
    (0x41dbe9, 0x41dbe0, WAIT, '[in:ECX+10]'), (0x41dc2c, 0x41dbe0, RELEASE, '[in:ECX+10]'),
    (0x41dc41, 0x41dbe0, RELEASE, '[in:ECX+10]'),
    (0x4180fb, 0x418090, WAIT, '[in:ECX+10]'), (0x418131, 0x418090, RELEASE, '[in:ECX+10]'),
    (0x41e44b, 0x41e3e0, WAIT, '[in:ECX+10]'), (0x41e481, 0x41e3e0, RELEASE, '[in:ECX+10]'),
    (0x4055c9, 0x4055c0, RELEASE, '[[in:ECX]]'),
]
POOLS = {0x417bc0: 0xa53f34, 0x418090: 0xa53f34, 0x41df20: 0xa53f6c, 0x41e3e0: 0xa53f6c}
BOUND = {0x41dbe0, 0x418090, 0x41e3e0}
POP_CALLS = {0x417bf0: 0x417bc0, 0x41df50: 0x41df20}


class Refused(ValueError):
    pass


def need(ok, why):
    if not ok:
        raise Refused(why)


class Row(NamedTuple):
    a: int
    data: bytes
    ir: list
    owner: int
    kind: str
    why: str

    @property
    def end(self):
        return self.a+len(self.data)


def pinned(path):
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest() == PINS[path], f'pin {path}')
    return data


def u32(b, i=0):
    return struct.unpack_from('<I', b, i)[0]


def reg(n): return ['register', n, 4]
def const(n): return ['const', n, 4]
def push_ir(tmp, src):
    return [['COPY', ['unique', tmp, 4], [src]], ['INT_SUB', reg(ESP), [reg(ESP), const(4)]],
            ['STORE', None, [['space', 'ram', 0], reg(ESP), ['unique', tmp, 4]]]]


def call_ir(end, target=None, slot=None):
    keep = [['INT_SUB', reg(ESP), [reg(ESP), const(4)]],
            ['STORE', None, [['space', 'ram', 0], reg(ESP), const(end)]]]
    if slot is None:
        return keep+[['CALL', None, [['ram', target, 4]]]]
    tmp = ['unique', 388864, 4]
    return [['COPY', tmp, [['ram', slot, 4]]]]+keep+[['CALLIND', None, [tmp]]]


def canon(ir):
    """Name P-code temporaries by first use; everything else stays literal."""
    ids = {}

    def fix(v):
        return ['unique', ids.setdefault(v[1], len(ids)), v[2]] if v and v[0] == 'unique' else v
    return [[op, *([fix(v) for v in ins] for ins in [ins]), fix(out)] for op, out, ins in ir]


def general(b):
    """MOV/LEA/XOR forms used around these calls: (summary, complete IR) or None."""
    op, m = b[0], b[1] if len(b) > 1 else 0
    mod, r, rm = m >> 6, (m >> 3 & 7)*4, (m & 7)*4
    if op in (0x33, 0x31) and len(b) == 2 and mod == 3 and r == rm:
        f = lambda n: ['register', n, 1]
        t = lambda n, w=4: ['unique', n, w]
        return ('zero', r), [
            ['COPY', f(512), [['const', 0, 1]]], ['COPY', f(523), [['const', 0, 1]]],
            ['INT_XOR', reg(r), [reg(r), reg(r)]], ['INT_SLESS', f(519), [reg(r), const(0)]],
            ['INT_EQUAL', f(518), [reg(r), const(0)]], ['INT_AND', t(0), [reg(r), const(255)]],
            ['POPCOUNT', t(1, 1), [t(0)]], ['INT_AND', t(2, 1), [t(1, 1), ['const', 1, 1]]],
            ['INT_EQUAL', f(514), [t(2, 1), ['const', 0, 1]]]]
    if op not in (0x88, 0x89, 0x8b, 0x8d, 0xc6, 0xc7):
        return None
    width = 1 if op in (0x88, 0xc6) else 4
    if mod == 3:
        if op not in (0x89, 0x8b) or len(b) != 2:
            return None
        dst, src = (r, rm) if op == 0x8b else (rm, r)
        return (None if ESP in (dst, src) else ('movr', dst, src)), [['COPY', reg(dst), [reg(src)]]]
    i, base = 2, rm
    if rm == ESP:
        if b[2] != 0x24:
            return None
        i = 3
    if mod == 0 and rm == EBP:
        base, off, i = None, u32(b, i), i+4
    elif mod == 0:
        off = 0
    elif mod == 1:
        off, i = (b[i] ^ 0x80)-0x80 & 0xffffffff, i+1
    else:
        off, i = u32(b, i), i+4
    where, ea = (base, off), []
    if base is not None:
        spot = reg(base)
        if mod:
            spot = ['unique', 'ea', 4]
            ea = [['INT_ADD', spot, [const(off), reg(base)] if base == ESP else [reg(base), const(off)]]]
    if op in (0x8b, 0x8d):
        if len(b) != i or r == ESP:
            return None
        if op == 0x8d:
            return (('lea', r, where), ea+[['COPY', reg(r), [spot]]]) if ea else None
        if base is None:
            return ('ld', r, where), [['COPY', reg(r), [['ram', off, 4]]]]
        t = ['unique', 'v', 4]
        return ('ld', r, where), ea+[['LOAD', t, [['space', 'ram', 0], spot]], ['COPY', reg(r), [t]]]
    if op in (0xc6, 0xc7):
        if r or len(b) != i+width:
            return None
        src = ['const', int.from_bytes(b[i:], 'little'), width]
    else:
        if len(b) != i or width == 1 and r >= 16:
            return None
        src = ['register', r, width]
    if base is None:
        return ('st', where, width), [['COPY', ['ram', off, width], [src]]]
    t = ['unique', 'v', width]
    return ('st', where, width), ea+[['COPY', t, [src]], ['STORE', None, [['space', 'ram', 0], spot, t]]]


def form(x):
    """Encoding and complete IR must name the same operands."""
    b, n = x.data, len(x.data)
    lit = lambda i: u32(b, i)
    if n == 2 and b[0] == 0x6a:
        v = (b[1] ^ 0x80)-0x80 & 0xffffffff
        got, ir = ('push', v), push_ir(543488, const(v))
    elif n == 5 and b[0] == 0x68:
        got, ir = ('push', lit(1)), push_ir(544512, const(lit(1)))
    elif n == 1 and 0x50 <= b[0] <= 0x57 and b[0] != 0x54:
        got, ir = ('pushr', (b[0]-0x50)*4), push_ir(267520, reg((b[0]-0x50)*4))
    elif n == 6 and b[:2] == b'\xff\x15':
        got, ir = ('icall', lit(2)), call_ir(x.end, slot=lit(2))
    elif n == 5 and b[0] == 0xe8:
        t = x.end+lit(1) & 0xffffffff
        got, ir = ('call', t), call_ir(x.end, target=t)
    elif n == 5 and b[0] == 0xa3:
        got, ir = ('save', lit(1)), [['COPY', ['ram', lit(1), 4], [reg(EAX)]]]
    elif n == 5 and b[0] == 0xa1:
        got, ir = ('load', lit(1)), [['COPY', reg(EAX), [['ram', lit(1), 4]]]]
    elif n == 7 and b[:2] == b'\xc6\x05':
        got, ir = ('byte', lit(2), b[6]), [['COPY', ['ram', lit(2), 1], [['const', b[6], 1]]]]
    elif n == 10 and b[:2] == b'\xc7\x05':
        got, ir = ('word', lit(2), lit(6)), [['COPY', ['ram', lit(2), 4], [const(lit(6))]]]
    elif n == 5 and 0xb8 <= b[0] <= 0xbf and b[0] != 0xbc:
        r = (b[0]-0xb8)*4
        got, ir = ('imm', r, lit(1)), [['COPY', reg(r), [const(lit(1))]]]
    elif b == b'\x59':
        t = ['unique', 541440, 4]
        got, ir = ('pop', ECX), [['COPY', t, [const(0)]], ['LOAD', t, [['space', 'ram', 0], reg(ESP)]],
                                ['INT_ADD', reg(ESP), [reg(ESP), const(4)]], ['COPY', reg(ECX), [t]]]
    elif b == b'\xc3':
        pc = ['register', 644, 4]
        got, ir = ('ret',), [['LOAD', pc, [['space', 'ram', 0], reg(ESP)]],
                             ['INT_ADD', reg(ESP), [reg(ESP), const(4)]], ['RETURN', None, [pc]]]
    else:
        found = general(b)
        if found is None:
            return None
        got, ir = found
        need(canon(x.ir) == canon(ir), f'IR/encoding disagree at {x.a:x}')
        return got
    need(x.ir == ir, f'IR/encoding disagree at {x.a:x}')
    return got


def is_reg(v, r): return v and v[0] == 'register' and r <= v[1] < r+4


def zero_idiom(x):
    f = form(x) if x.data[0] in (0x31, 0x33) else None
    return f[1] if f and f[0] == 'zero' else None


def access(x, r):
    """'read', 'write' or None: what the row does to register family r first."""
    if zero_idiom(x) == r:
        return 'write'
    for _, out, ins in x.ir:
        if any(is_reg(v, r) for v in ins):
            return 'read'
        if is_reg(out, r):
            return 'write'
    return None


def writes(x, r): return any(is_reg(out, r) for _, out, _ in x.ir)
def calls(x): return bool(x.ir) and x.ir[-1][0] in ('CALL', 'CALLIND')


class Code:
    def __init__(self, rows, data):
        self.rows = rows
        self.data = data  # initialized image data, disjoint from any guest stack
        self.pred = defaultdict(set)
        for x in rows.values():
            for t in self.succ(x)[0]:
                self.pred[t].add(x.a)

    def succ(self, x):
        out, leaves, falls = [], [], True
        for op, _, ins in x.ir:
            if op in ('BRANCH', 'CBRANCH') and ins[0][0] == 'ram':
                (out if ins[0][1] in self.rows else leaves).append(ins[0][1])
                falls = op == 'CBRANCH'
            elif op in ('RETURN', 'BRANCHIND'):
                leaves.append(op)
                falls = False
        if falls:
            (out if x.end in self.rows else leaves).append(x.end)
        return out, leaves

    def after(self, a, r):
        """First event touching r on every static successor path."""
        seen, found, todo = set(), set(), deque(self.succ(self.rows[a])[0])
        while todo:
            p = todo.popleft()
            if p in seen:
                continue
            seen.add(p)
            x = self.rows[p]
            hit = access(x, r)
            if hit == 'write' and form(x) is None:
                hit = 'opaque'
            if hit:
                found.add(f'{hit}@{p:x}')
            elif calls(x):
                found.add(f'call@{p:x}')
            else:
                nxt, leaves = self.succ(x)
                todo.extend(nxt)
                found.update(f'leave@{p:x}' for _ in leaves)
        return sorted(found)

    def reaching(self, a, r, entry):
        seen, defs, todo = set(), set(), deque([a])
        while todo:
            p = todo.popleft()
            if p == entry:
                defs.add(None)
            for q in self.pred[p]:
                if q in seen:
                    continue
                seen.add(q)
                x = self.rows[q]
                if writes(x, r) or calls(x) and r in (EAX, ECX, 8):
                    defs.add(q)
                else:
                    todo.append(q)
        need(defs, f'no reaching definition for {NAMES[r]} at {a:x}')
        return defs

    def term(self, a, r, entry, depth=0):
        need(depth < 9, 'provenance depth')
        terms = {self.source(d, r, entry, depth) for d in self.reaching(a, r, entry)}
        need(len(terms) == 1, f'ambiguous {NAMES[r]} at {a:x}: {sorted(terms)}')
        return terms.pop()

    def source(self, d, r, entry, depth):
        if d is None:
            return f'in:{NAMES[r]}'
        x = self.rows[d]
        f = form(x)
        need(f is not None, f'opaque definition {d:x}')
        if f == ('zero', r):
            return '0'
        if f[0] == 'load' and r == EAX:
            return f'[{f[1]:x}]'
        need(f[0] in ('imm', 'movr', 'ld', 'lea') and f[1] == r, f'opaque definition {d:x}')
        if f[0] == 'imm':
            return f'{f[2]:x}'
        if f[0] == 'movr':
            return self.term(d, f[2], entry, depth+1)
        where = self.place(d, f[2], entry, depth)
        return where if f[0] == 'lea' else f'[{where}]'

    def place(self, a, where, entry, depth=0):
        base, off = where
        if base is None:
            return f'{off:x}'
        need(base != ESP, f'stack value at {a:x}')
        t = self.term(a, base, entry, depth+1)
        return f'{t}+{off:x}' if off else t

    def clear(self, q, left, entry):
        """A row between a PUSH and its CALL may not touch a word already pushed."""
        x = self.rows[q]
        need(not writes(x, ESP), f'stack shape at {q:x}')
        f = form(x)
        need(f is not None, f'unreviewed row {q:x} among pushed arguments')
        if f[0] in ('movr', 'ld', 'lea', 'imm', 'zero', 'load'):
            return
        if f[0] == 'st' and f[1][0] == ESP:
            # Exact upward offset from this row's ESP, past every pending argument.
            need(4*left <= f[1][1] < 0x1000, f'store at {q:x} reaches pushed arguments')
            return
        if f[0] == 'st' and f[1][0] is not None:
            # Object fields are safe only where pools() binds ECX to literal data.
            t = self.place(q, f[1], entry)
            need(entry in BOUND and t in ('in:ECX+14', 'in:ECX+10+4'), f'store at {q:x} may alias pushed arguments')
            return
        a, n = (f[1][1], f[2]) if f[0] == 'st' else (f[1], {'save': 4, 'byte': 1, 'word': 4}.get(f[0], 0))
        need(n and self.data[0] <= a and a+n <= self.data[1], f'store at {q:x} may alias pushed arguments')

    def args(self, site, count, entry):
        """Pushed words by static path, first argument first."""
        found, todo, seen = set(), deque([(site, ())]), set()
        while todo:
            p, got = todo.popleft()
            if (p, got) in seen:
                continue
            seen.add((p, got))
            if len(got) == count:
                found.add(got)
                continue
            need(p != entry and self.pred[p], f'arguments of {site:x} not pushed locally')
            for q in self.pred[p]:
                x = self.rows[q]
                if x.data[0] in (0x6a, 0x68) or 0x50 <= x.data[0] < 0x58:
                    f = form(x)
                    need(f and f[0] in ('push', 'pushr'), f'opaque PUSH {q:x}')
                    todo.append((q, got+(q,)))
                elif x.data[0] == 0xeb or x.data[0] == 0xe9:
                    need([o[0] for o in x.ir] == ['BRANCH'], f'opaque JMP {q:x}')
                    todo.append((q, got))
                else:
                    self.clear(q, count-len(got), entry)
                    todo.append((q, got))
        return sorted(found)

    def arg_term(self, p, entry):
        f = form(self.rows[p])
        return f'{f[1]:x}' if f[0] == 'push' else self.term(p, f[1], entry)


def body(code, entry, fn):
    out = []
    for lo, hi in fn[entry]:
        a = lo
        while a <= hi:
            x = code.rows.get(a)
            need(x is not None and x.owner == entry and x.end <= hi+1, f'incomplete body {entry:x}')
            out.append(x)
            a = x.end
    return out


def imported(x, slot):
    need(form(x) == ('icall', slot), f'not CALL [{slot:x}] at {x.a:x}')
    need((x.kind, x.why) == ('stop', 'import:'+IAT[slot][0]), f'ledger row {x.a:x}')


def root(code, entry, fn):
    """Whole-body grammar: create(0,0,0); save; register one exit body; return."""
    xs = body(code, entry, fn)
    fs = [form(x) for x in xs]
    need(None not in fs, 'unlisted instruction form')
    need(fs[:3] == [('push', 0)]*3, 'create arguments are not three literal zeros')
    imported(xs[3], CREATE)
    need(fs[-2:] == [('pop', ECX), ('ret',)] and fs[-3] == ('call', ATEXIT), 'registration tail')
    need(xs[-3].kind == 'call' and all(x.kind == 'native' for x in xs[4:-3]), 'site kinds')
    fresh, eax, handle, exit_at, cells = True, None, None, None, {}
    for x, f in zip(xs[4:-3], fs[4:-3]):
        if f[0] == 'save':
            if handle is None:
                need(fresh, 'result overwritten before save')
                handle = f[1]
            else:
                need(not fresh, 'result saved twice')
                cells[f[1]] = eax
        elif f[0] == 'imm' and f[1] == EAX:
            need(handle is not None, 'result overwritten before save')
            fresh, eax = False, f[2]
        elif f[0] == 'push':
            need(exit_at is None, 'extra pushed word')
            exit_at = f[1]
        elif f[0] in ('byte', 'word'):
            need(f[1] not in cells, 'duplicate cell')
            cells[f[1]] = f[2] if f[0] == 'word' else ('byte', f[2])
        else:
            raise Refused(f'unexpected {f[0]} between create and registration')
    need(handle is not None, 'result not saved')
    need(exit_at in fn, 'exit argument is not an owned entry')
    need(cells.pop(handle+4, None) == ('byte', 0), 'flag byte')
    need(set(cells) in (set(), {handle+8, handle+12}), 'cell layout')
    ex = body(code, exit_at, fn)
    need([form(x) for x in ex[:2]] == [('load', handle), ('pushr', EAX)], 'exit body handle')
    imported(ex[2], CLOSE)
    return {'root': entry, 'create': xs[3].a, 'resume': xs[3].end, 'handle': handle,
            'save': next(x.a for x, f in zip(xs, fs) if f == ('save', handle)),
            'result_first_use': code.after(xs[3].a, EAX), 'registration': xs[-3].a,
            'exit': exit_at, 'close': ex[2].a, 'close_result': code.after(ex[2].a, EAX),
            'extra_cells': {f'{k:x}': v for k, v in sorted(cells.items())}}


def consumer(code, site, owner, slot, want):
    x = code.rows.get(site)
    need(x is not None and x.owner == owner, f'site owner {site:x}')
    imported(x, slot)
    paths = code.args(site, IAT[slot][1], owner)
    terms = {tuple(code.arg_term(p, owner) for p in path) for path in paths}
    expect = (want, 'ffffffff') if slot == WAIT else (want,)
    need(terms == {expect}, f'arguments at {site:x}: {sorted(terms)}')
    used = code.after(site, EAX)
    need(not any(u.startswith(('read', 'opaque')) for u in used), f'result read after {site:x}: {used}')
    return {'site': site, 'owner': owner, 'import': IAT[slot][0], 'args': list(expect),
            'push_paths': [[f'{p:x}' for p in path] for path in paths], 'result': used}


def pools(code):
    """Every direct caller of a pool method passes the literal object in ECX."""
    out = {}
    for x in code.rows.values():
        f = form(x) if len(x.data) == 5 and x.data[0] == 0xe8 else None
        if f and f[1] in POOLS:
            need(code.term(x.a, ECX, x.owner) == f'{POOLS[f[1]]:x}', f'pool object at {x.a:x}')
            out[x.a] = f[1]
        elif f and f[1] == 0x41dbe0:
            need(POP_CALLS.get(x.a) == x.owner, f'pop caller {x.a:x}')
            need(code.term(x.a, ECX, x.owner) == 'in:ECX', f'forwarded object {x.a:x}')
    return out


def classify(code, x, entry):
    """Argument classes for every other create call; not a grant."""
    try:
        paths = code.args(x.a, 3, entry)
        vals = {tuple(code.arg_term(p, entry) for p in path) for path in paths}
        need(vals == {('0', '0', '0')}, f'nonzero {sorted(vals)}')
        kinds = {form(code.rows[p])[0] for path in paths for p in path}
        return 'literal-zero' if kinds == {'push'} else 'zeroed-register'
    except Refused as e:
        return f'unproved: {e}'


def load(raw):
    imports = {}
    nt = u32(raw, 60)
    rva, size = struct.unpack_from('<II', raw, nt+24+104)
    for p in range(rva, rva+size, 20):
        look, _, _, dll, iat = struct.unpack_from('<5I', raw, p)
        if not dll:
            break
        lib, j = raw[dll:raw.index(0, dll)].decode('ascii'), 0
        while w := u32(raw, look+j):
            if not w >> 31:
                imports[BASE+iat+j] = f'{lib}!'+raw[w+2:raw.index(0, w+2)].decode('ascii')
            j += 4
    need(all(imports.get(k) == v[0] for k, v in IAT.items()), 'IAT names')
    tables = []
    for path in (W6/'functions.tsv', W13):
        t = {}
        for line in pinned(path).decode().splitlines()[1:]:
            c = line.split('\t')
            t[int(c[0], 16)] = [tuple(int(v, 16) for v in r.split('-')) for r in c[5].split(';')]
        tables.append(t)
    site, creates, edges = {}, set(), defaultdict(set)
    for line in pinned(W12).decode().splitlines()[1:]:
        va, n, ops, own, op, kind, target, why = line.split('\t')
        a, o = int(va, 16), int(own, 16) if own else 0
        site[a] = (int(n), int(ops), o, op, kind, why)
        if target and o:
            edges[o].add(int(target, 16))
        if why.endswith('!CreateMutexA'):
            creates.add(o)
    callers = POOLS.keys() | {0x41dbe0, 0x41b2c0}
    marks = {h: str(h).encode()+b',' for _, h in SLOTS.values()}
    refs = {h: [] for h in marks}
    blob, wanted, rows = pinned(W6/'indexed/sho.text.jsonl.gz'), set(), {}
    keep = creates | {c[1] for c in CONSUMERS}
    parsed = {}
    for line in pinned(W6/'indexed/sho.text.jsonl.gz.tsv').splitlines()[1:]:
        _, p, n = (int(v, 0) for v in line.split()[:3])
        for r in gzip.decompress(blob[p:p+n]).splitlines():
            a = int(r[1:r.index(b',')])
            parsed[a] = r
            for h, mark in marks.items():
                if mark in r:
                    for op, dst, src in json.loads(r)[3]:
                        refs[h] += [(a, 'write')] if dst == ['ram', h, 4] else []
                        refs[h] += [(a, 'read')] if ['ram', h, 4] in src else []
                        refs[h] += [(a, 'address')] if const(h) in src else []
            if raw[a-BASE] == 0xe8 and site[a][0] == 5 and a+5+u32(raw, a+1-BASE) & 0xffffffff in callers:
                keep.add(site[a][2])
                wanted.add(a)
    keep |= {u32(raw, x+0xd-BASE) for x, _ in SLOTS.values()}
    keep |= {t for x in creates for t in [u32(raw, x+0xd-BASE)] if t in tables[0]}
    keep |= {u32(raw, 0x88e8e7-BASE)}
    keep.discard(0)
    for a, r in parsed.items():
        n, ops, o, op, kind, why = site[a]
        # Unowned callers are kept only as short windows for result queries.
        if o in keep or any(0 <= a-w < 0x40 for w in wanted if site[w][2] == 0):
            va, size, name, ir = json.loads(r)
            need((va, size, name, len(ir)) == (a, n, op, ops), f'listing join {a:x}')
            rows[a] = Row(a, raw[a-BASE:a-BASE+n], ir, o, kind, why)
    need(len(parsed) == len(site), 'ledger coverage')
    opt = struct.unpack_from('<H', raw, nt+20)[0]
    sec = {n.rstrip(b'\0'): (v, r) for n, v, r in struct.iter_unpack(
        '<8sII24x', raw[nt+24+opt:nt+24+opt+40*struct.unpack_from('<H', raw, nt+6)[0]])}
    size, rva = sec[b'.data']
    return rows, tables, creates, edges, wanted, (BASE+rva, BASE+rva+size), refs


def reach(edges, starts, goals):
    out = {}
    for i, r in starts:
        prev, todo = {r: 0}, deque([r])
        while todo:
            n = todo.popleft()
            if n in goals and n not in out:
                chain = [n]
                while prev[chain[-1]]:
                    chain.append(prev[chain[-1]])
                out[n] = {'slot': i, 'path': [f'{v:x}' for v in reversed(chain)]}
            for t in edges.get(n, ()):
                if t not in prev:
                    prev[t] = n
                    todo.append(t)
    return out


def controls(rows, fn, data):
    done = []

    def reject(label, why, check, *changes):
        new = dict(rows)
        for a, change in changes:
            if change is None:
                del new[a]
            else:
                new[a] = new[a]._replace(**change)
        try:
            check(Code(new, data))
        except Refused as e:
            need(why in str(e), f'control {label}: wrong reason {e}')
            done.append([label, str(e)])
        else:
            raise Refused(f'control accepted: {label}')

    def swap(a, data, ir): return a, {'data': bytes.fromhex(data), 'ir': ir}
    def at(site): return next(c for c in CONSUMERS if c[0] == site)
    r4 = lambda c: root(c, 0x88e860, fn)
    r5 = lambda c: root(c, 0x88e8a0, fn)
    r6 = lambda c: root(c, 0x88e8d0, fn)
    one = swap(0x88e860, '6a01', push_ir(543488, const(1)))
    reject('named create', 'three literal zeros', r4, one)
    reject('initial owner', 'three literal zeros', r4, (0x88e862, one[1]))
    reject('security attributes', 'three literal zeros', r4, (0x88e864, one[1]))
    reject('IR only literal', 'IR/encoding', r4, (0x88e860, {'ir': push_ir(543488, const(1))}))
    reject('bytes only literal', 'IR/encoding', r4, (0x88e860, {'data': b'\x6a\x01'}))
    reject('wrong IAT slot', 'not CALL [8a40fc]', r4,
           swap(0x88e866, 'ff15f8408a00', call_ir(0x88e86c, slot=CLOSE)))
    reject('wrong return word', 'IR/encoding', r4, (0x88e866, {'ir': call_ir(0x88e86d, slot=CREATE)}))
    reject('promoted site', 'ledger row', r4, (0x88e866, {'kind': 'service', 'why': ''}))
    reject('renamed import', 'ledger row', r4, (0x88e866, {'why': 'import:KERNEL32.dll!CreateMutexW'}))
    reject('missing row', 'incomplete body', r4, (0x88e876, None))
    reject('foreign owner', 'incomplete body', r4, (0x88e876, {'owner': 0x88e8a0}))
    reject('handle and close differ', 'exit body handle', r5,
           swap(0x88e8b1, 'a3443fa500', [['COPY', ['ram', 0xa53f44, 4], [reg(EAX)]]]),
           swap(0x88e8b6, 'c605483fa50000', [['COPY', ['ram', 0xa53f48, 1], [['const', 0, 1]]]]))
    reject('flag set', 'flag byte', r5,
           swap(0x88e8b6, 'c605603fa50001', [['COPY', ['ram', 0xa53f60, 1], [['const', 1, 1]]]]))
    reject('flag elsewhere', 'flag byte', r5,
           swap(0x88e8b6, 'c605613fa50000', [['COPY', ['ram', 0xa53f61, 1], [['const', 0, 1]]]]))
    reject('stray cell', 'cell layout', r4,
           swap(0x88e887, 'c705543fa50000040000', [['COPY', ['ram', 0xa53f54, 4], [const(1024)]]]))
    imm, save = rows[0x88e8e1], rows[0x88e8dc]
    reject('result clobbered first', 'overwritten before save', r6,
           (0x88e8dc, {'data': imm.data, 'ir': imm.ir}), (0x88e8e1, {'data': save.data, 'ir': save.ir}))
    reject('second result save', 'saved twice', r6, (0x88e8e1, {'data': save.data, 'ir': save.ir}))
    reject('different registrar', 'registration tail', r5,
           swap(0x88e8bd, 'e8cb63e0ff', call_ir(0x88e8c2, target=ATEXIT+1)))
    reject('unowned exit argument', 'not an owned entry', r5,
           swap(0x88e8ac, '6821cc8900', push_ir(544512, const(0x89cc21))))
    reject('other exit body', 'exit body handle', r5,
           swap(0x88e8ac, '68e0cb8900', push_ir(544512, const(0x89cbe0))))
    reject('exit calls release', 'not CALL [8a40f8]', r5,
           swap(0x89cc26, 'ff15f0408a00', call_ir(0x89cc2c, slot=RELEASE)))
    use = lambda s: lambda c: consumer(c, *at(s))
    ten = {'data': b'\x6a\x0a', 'ir': push_ir(543488, const(10))}
    reject('finite wait direct', 'arguments at 41b308', use(0x41b308), (0x41b2f7, ten))
    reject('zero wait pool', 'arguments at 41dbe9', use(0x41dbe9),
           (0x41dbe6, {'data': b'\x6a\x00', 'ir': push_ir(543488, const(0))}))
    reject('other global handle', 'arguments at 41b308', use(0x41b308),
           swap(0x41b2f2, 'a1443fa500', [['COPY', reg(EAX), [['ram', 0xa53f44, 4]]]]))
    reject('one release arm differs', 'arguments at 41b565', use(0x41b565),
           swap(0x41b55f, 'a1443fa500', [['COPY', reg(EAX), [['ram', 0xa53f44, 4]]]]))
    x = rows[0x41dbe3]
    ir = json.loads(json.dumps(x.ir).replace('["const", 16, 4]', '["const", 20, 4]'))
    need(ir != x.ir, 'control setup')
    reject('other member', 'arguments at 41dbe9', use(0x41dbe9), (0x41dbe3, {'data': b'\x8b\x46\x14', 'ir': ir}))
    reject('object replaced', 'arguments at 41dbe9', use(0x41dbe9),
           (0x41dbe1, {'data': b'\x8b\xf2', 'ir': [['COPY', reg(ESI), [reg(8)]]]}))
    test = [['INT_EQUAL', ['register', 518, 1], [reg(EAX), const(0)]]]
    reject('wait result tested', 'result read after 41dbe9', use(0x41dbe9), (0x41dbef, {'ir': test}))
    reject('release result tested', 'result read after 418131', use(0x418131), (0x418137, {'ir': test}))
    reject('wait import swapped', 'ledger row', use(0x4180fb), (0x4180fb, {'why': 'import:KERNEL32.dll!Sleep'}))
    reject('stack changed before call', 'stack shape', use(0x41e44b),
           (0x41e447, {'ir': [['INT_ADD', reg(ESP), [reg(ESP), const(4)]]]}))

    def st_esp(off, src):
        return {'data': bytes([0xc7, 0x44, 0x24, off])+src.to_bytes(4, 'little'), 'ir': [
            ['INT_ADD', ['unique', 1, 4], [const(off), reg(ESP)]], ['COPY', ['unique', 2, 4], [const(src)]],
            ['STORE', None, [['space', 'ram', 0], ['unique', 1, 4], ['unique', 2, 4]]]]}
    reject('stored over handle', 'store at 41b300 reaches', use(0x41b308), (0x41b300, st_esp(0, 0xa53f5c)))
    reject('stored over timeout', 'store at 41b300 reaches', use(0x41b308), (0x41b300, st_esp(4, 0xa53f5c)))
    reject('store IR only', 'IR/encoding disagree at 41b300', use(0x41b308),
           (0x41b300, {'ir': st_esp(0, 0xa53f5c)['ir']}))
    need(canon(rows[0x41b300].ir) == canon(st_esp(0x38, 0xa53f5c)['ir']), 'control setup')
    flag = rows[0x41dc28]
    edx = json.loads(json.dumps(flag.ir).replace('["register", 24, 4]', '["register", 8, 4]'))
    need(edx != flag.ir, 'control setup')
    reject('unknown store base', 'may alias', use(0x41dc2c), (0x41dc28, {'data': b'\xc6\x42\x14\x00', 'ir': edx}))
    reject('zero idiom IR differs', 'IR/encoding disagree at 41dc47', use(0x41dc41),
           (0x41dc47, {'ir': [['COPY', reg(EAX), [reg(ECX)]]]}))
    reject('source register IR differs', 'IR/encoding disagree at 41dbe1', use(0x41dbe9),
           (0x41dbe1, {'ir': [['COPY', reg(ESI), [reg(8)]]]}))
    reject('load base IR differs', 'IR/encoding disagree at 41dbe3', use(0x41dbe9),
           (0x41dbe3, {'data': b'\x8b\x47\x10'}))
    reject('pool object changed', 'pool object', pools,
           swap(0x417f2b, 'b96c3fa500', [['COPY', reg(ECX), [const(0xa53f6c)]]]))
    reject('forwarded object lost', 'forwarded object', pools,
           (0x417bc9, {'data': b'\x8b\xcf', 'ir': [['COPY', reg(ECX), [reg(EDI)]]]}))
    return done


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--out', type=Path, required=True)
    out = p.parse_args().out
    raw = pinned(IMAGE)
    rows, (fn, w13), creates, edges, wanted, data, refs = load(raw)
    code = Code(rows, data)
    starts = [(i, a) for i, (a,) in enumerate(struct.iter_unpack('<I', raw[TABLE-BASE:TABLE_END-BASE])) if a]
    index = {a: i for i, a in starts}
    roots, refused = {}, {}
    for entry in sorted(creates):
        try:
            roots[entry] = root(code, entry, fn) | {'slot': index.get(entry)}
        except Refused as e:
            refused[entry] = str(e)
    for slot, (entry, handle) in SLOTS.items():
        got = roots.get(entry)
        need(got and got['handle'] == handle and got['slot'] == slot, f'slot {slot}')
        need([a for a, how in refs[handle] if how == 'write'] == [got['save']], f'other writer of {handle:x}')
        need([a for a, how in refs[handle] if how == 'address'] == ([0x41b300] if slot == 5 else []),
             f'address of {handle:x} taken')
    uses = [consumer(code, *c) for c in CONSUMERS]
    callers = pools(code)
    others = []
    for x in rows.values():
        if x.owner not in creates or not calls(x) or x.ir[-1][0] != 'CALLIND':
            continue
        target = x.ir[0][2][0]
        via = 'IAT' if target == ['ram', CREATE, 4] else ''
        if not via and target[0] == 'register' and target[2] == 4:
            try:
                via = 'register' if code.term(x.a, target[1], x.owner) == f'[{CREATE:x}]' else ''
            except Refused:
                via = ''
        if via:
            others.append({'site': x.a, 'owner': x.owner, 'via': via, 'args': classify(code, x, x.owner),
                           'result': code.after(x.a, EAX), 'root_grammar': x.owner in roots})
    others.sort(key=lambda d: d['site'])
    goals = {c[1] for c in CONSUMERS} | set(POOLS) | {r['exit'] for r in roots.values()}
    owners = {x.owner for x in rows.values() if x.owner}
    tails = {f'{a:x}': code.after(a, EAX) for a in sorted(wanted)
             if form(rows[a])[1] == 0x41b2c0}
    result = {
        'pins': {str(k): v for k, v in PINS.items()},
        'data_section': [f'{v:x}' for v in data],
        'counts': {'create_calls': len(others), 'root_grammar': len(roots),
                   'args': dict(Counter(o['args'].split(':')[0]+'/'+o['via'] for o in others))},
        'roots': [roots[k] for k in sorted(roots, key=lambda k: roots[k]['slot'])],
        'root_grammar_refused': {f'{k:x}': v for k, v in refused.items()},
        'direct_handle_refs': {f'{h:x}': [f'{how}@{a:x}' for a, how in v] for h, v in refs.items()},
        'consumers': uses, 'pool_callers': {f'{k:x}': f'{v:x}' for k, v in callers.items()},
        'result_after_41b2c0_callers': tails, 'creates': others,
        'direct_reach_from_initializers': {f'{k:x}': v for k, v in reach(edges, starts, goals).items()},
        'direct_reach_absent': sorted(f'{g:x}' for g in goals-reach(edges, starts, goals).keys()),
        'w13_same_ranges': all(w13.get(o) == fn[o] for o in owners), 'owners_checked': len(owners),
        'controls': controls(rows, fn, data),
    }
    out.mkdir(parents=True, exist_ok=True)
    (out/'receipt.json').write_text(json.dumps(result, indent=1)+'\n', encoding='utf8')
    with (out/'mutex-sites.tsv').open('w', newline='', encoding='utf8') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow('site owner import cleanup args handle result_first_use scope'.split())
        for r in roots.values():
            scope = 'slot4-6' if r['slot'] in SLOTS else 'later-root'
            h = f"[{r['handle']:x}]"
            w.writerow([f"{r['create']:x}", f"{r['root']:x}", IAT[CREATE][0], 12, '0;0;0', h,
                        ';'.join(r['result_first_use']), scope])
            w.writerow([f"{r['close']:x}", f"{r['exit']:x}", IAT[CLOSE][0], 4, h, h,
                        ';'.join(r['close_result']), scope+'/exit'])
        for u in uses:
            n = 4*len(u['args'])
            w.writerow([f"{u['site']:x}", f"{u['owner']:x}", u['import'], n, ';'.join(u['args']),
                        u['args'][0], ';'.join(u['result']), 'slot4-6/later-use'])
    print(json.dumps({k: result[k] for k in ('counts', 'direct_reach_from_initializers', 'direct_reach_absent',
                                             'w13_same_ranges', 'owners_checked', 'pool_callers',
                                             'result_after_41b2c0_callers', 'root_grammar_refused')}))
    print(len(result['controls']), 'controls refused')


if __name__ == '__main__':
    main()
