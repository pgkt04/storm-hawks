"""Inert map of eval, dynamic import, file, process and network call sites in CPython 2.5 bytecode.

    python -I -B script_effects.py --repo REPO --out DIR

Reads .pyc, packed-section and PE files as bytes. Nothing from the package is imported, unmarshalled,
compiled or run. The stack model below visits each instruction once and keeps one state per jump target: it
names call targets and literal arguments, it does not evaluate branches. A listed site is present in the
code, not shown to run.
"""
import argparse
import collections
import hashlib
import json
import re
import struct
from pathlib import Path

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
EXE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
DEV = 'Storm Hawks Sky Race/dev/'
MAGIC = b'\xb3\xf2\r\n'


class Bad(Exception):
    pass


class Code:
    __slots__ = ('argcount', 'flags', 'code', 'consts', 'names', 'varnames', 'freevars', 'cellvars', 'name',
                 'line', 'lnotab')


class Reader:
    """Marshal v2 as plain data. Every length is bounded by the input."""

    def __init__(self, b):
        self.b, self.p, self.refs, self.nodes = b, 8, [], 0

    def take(self, n):
        if n < 0 or self.p + n > len(self.b):
            raise Bad('length')
        self.p += n
        return self.b[self.p - n:self.p]

    def i32(self):
        return struct.unpack('<i', self.take(4))[0]

    def obj(self, depth=0):
        self.nodes += 1
        if depth > 60 or self.nodes > 500000:
            raise Bad('bounds')
        t = self.take(1)
        if t in b'NTF.':
            return {b'N': None, b'T': True, b'F': False, b'.': Ellipsis}[t]
        if t == b'i':
            return self.i32()
        if t == b'I':
            return struct.unpack('<q', self.take(8))[0]
        if t == b'g':
            return struct.unpack('<d', self.take(8))[0]
        if t == b'f':
            return float(self.take(self.take(1)[0]))
        if t == b'y':
            return complex(*struct.unpack('<dd', self.take(16)))
        if t == b'x':
            return complex(float(self.take(self.take(1)[0])), float(self.take(self.take(1)[0])))
        if t == b'l':
            n = self.i32()
            v = sum(d << 15 * k for k, d in enumerate(struct.unpack(f'<{abs(n)}H', self.take(2 * abs(n)))))
            return -v if n < 0 else v
        if t in b'st':
            s = self.take(self.i32()).decode('latin-1')
            if t == b't':
                self.refs.append(s)
            return s
        if t == b'R':
            return self.refs[self.i32()]
        if t == b'u':
            return self.take(self.i32()).decode('utf-8', 'surrogatepass')
        if t == b'(':
            n = self.i32()
            if not 0 <= n <= len(self.b) - self.p:
                raise Bad('tuple')
            return tuple([self.obj(depth + 1) for _ in range(n)])
        if t == b'c':
            c = Code()
            c.argcount, _, _, c.flags = [self.i32() for _ in range(4)]
            c.code, c.consts, c.names, c.varnames, c.freevars, c.cellvars, _, c.name = [
                self.obj(depth + 1) for _ in range(8)]
            c.code = c.code.encode('latin-1')
            c.line, c.lnotab = self.i32(), self.obj(depth + 1).encode('latin-1')
            return c
        raise Bad(f'type {t!r}')


def walk(c, scope=''):
    here = '<module>' if not scope and c.name in ('?', '<module>') else f'{scope}.{c.name}'.lstrip('.')
    yield here, c
    for k in c.consts:
        if isinstance(k, Code):
            yield from walk(k, '' if here == '<module>' else here)


def load(data):
    if data[:4] != MAGIC:
        raise Bad('magic')
    r = Reader(data)
    root = r.obj()
    if not isinstance(root, Code) or r.p != len(data):
        raise Bad('root or trailing bytes')
    return root


# --- symbolic stack -------------------------------------------------------------------------------------
class Sym:
    """text: printable expression; lit: True when .value is a literal; ref: dotted global name when known."""
    __slots__ = 'text', 'lit', 'value', 'ref'

    def __init__(self, text, value=None, lit=False, ref=None):
        self.text, self.value, self.lit, self.ref = text[:160], value, lit, ref


def const(v):
    return Sym(repr(v), v, not isinstance(v, Code))


UNARY = {10: '+', 11: '-', 12: 'not ', 13: 'repr ', 15: '~'}
BINARY = {19: '**', 20: '*', 21: '/', 22: '%', 23: '+', 24: '-', 26: '//', 27: '/', 28: '//=', 29: '/=', 55: '+=',
          56: '-=', 57: '*=', 58: '/=', 59: '%=', 62: '<<', 63: '>>', 64: '&', 65: '^', 66: '|', 67: '**=',
          75: '<<=', 76: '>>=', 77: '&=', 78: '^=', 79: '|='}
POPS = {1: 1, 40: 2, 41: 3, 42: 3, 43: 4, 50: 1, 51: 2, 52: 2, 53: 3, 61: 2, 70: 1, 71: 1, 73: 2, 74: 1, 83: 1,
        84: 1, 85: 3, 90: 1, 95: 2, 96: 1, 97: 1, 125: 1, 137: 1, 18: 2}


def instructions(b):
    i = ext = 0
    while i < len(b):
        at, op = i, b[i]
        if op < 90:
            i += 1
            yield at, op, None
        else:
            a = b[i + 1] | b[i + 2] << 8 | ext
            i += 3
            ext = a << 16 if op == 143 else 0
            yield at, op, a


def trace(c, aliases, module_level):
    """Yield ('call'|'exec'|'import'|'ref', offset, target, args, kwargs). Fills aliases from import statements."""
    st = []
    local = {} if not module_level else aliases
    names = c.names

    def pop():
        return st.pop() if st else Sym('?')

    def take(n):
        out = [pop() for _ in range(n)]
        return out[::-1]

    def name(n, table=None):
        return Sym(n, ref=local.get(n) or aliases.get(n) or n)

    saved, dead = {}, False                             # stack at forward jump targets, first path wins
    for at, op, a in instructions(c.code):
        if dead:
            st[:] = saved.get(at, [])
        dead = op in (80, 83, 110, 113, 119, 130)
        if op in (110, 111, 112):
            saved.setdefault(at + 3 + a, st[:])
        elif op in (121, 122):
            saved.setdefault(at + 3 + a, st + [Sym('exception')] * 3)
        elif op == 93:
            saved.setdefault(at + 3 + a, st[:-1])
        if op == 100:
            st.append(const(c.consts[a]))
        elif op in (101, 116):
            st.append(name(names[a]))
            yield 'ref', at, st[-1].ref, (), {}
        elif op == 124:
            v = c.varnames[a]
            st.append(Sym(v, ref=local.get(v)))
        elif op in (135, 136):
            v = (c.cellvars + c.freevars)[a]
            st.append(Sym(v, ref=local.get(v)))
        elif op == 105:
            o = pop()
            ref = f'{o.ref}.{names[a]}' if o.ref else None
            st.append(Sym(f'{o.text}.{names[a]}', ref=ref))
            yield 'ref', at, ref or f'{o.text}.{names[a]}', (), {}
        elif op == 107:
            level, froms = take(2)
            fl = froms.value if froms.lit else None
            st.append(Sym(names[a], ref=names[a] if fl else names[a].split('.')[0]))
            yield 'import', at, names[a], (level.value if level.lit else -1, fl), {}
        elif op == 108:
            o = st[-1] if st else Sym('?')
            st.append(Sym(names[a], ref=f'{o.ref}.{names[a]}'))
        elif op in (90, 97, 125, 137):
            v = pop()
            n = names[a] if op in (90, 97) else c.varnames[a] if op == 125 else (c.cellvars + c.freevars)[a]
            if v.ref and v.ref != n:
                local[n] = v.ref
            else:
                local.pop(n, None)
            if module_level and op == 90:
                yield 'store', at, n, (v,), {}
        elif op in (131, 140, 141, 142):
            var = pop() if op in (141, 142) else None
            star = None
            if op in (140, 142):
                star = pop()
            kw = {}
            for _ in range(a >> 8):
                k, v = take(2)
                kw[str(k.value)] = v
            args = take(a & 255)
            if star:
                args.append(Sym('*' + star.text))
            if var:
                kw['**'] = var
            f = pop()
            target = f.ref or f.text
            text = f'{f.text}({", ".join([x.text for x in args] + [f"{k}={v.text}" for k, v in kw.items()])})'
            ref = None
            if target == '__import__' and args and args[0].lit:
                ref = args[0].value
            st.append(Sym(text, ref=ref))
            yield 'call', at, target, args, kw
        elif op == 85:
            x = take(3)
            yield 'exec', at, 'exec', x, {}
        elif op in UNARY:
            v = pop()
            st.append(const(-v.value) if op == 11 and v.lit and isinstance(v.value, (int, float)) else
                      Sym(UNARY[op] + v.text))
        elif op in BINARY:
            x, y = take(2)
            st.append(Sym(f'({x.text} {BINARY[op]} {y.text})'))
        elif op == 25:
            x, y = take(2)
            st.append(Sym(f'{x.text}[{y.text}]'))
        elif op in (30, 31, 32, 33):
            x = take({30: 1, 31: 2, 32: 2, 33: 3}[op])
            st.append(Sym(f'{x[0].text}[{":".join(y.text for y in x[1:])}]'))
        elif op in (102, 103):
            x = take(a)
            lit = all(y.lit for y in x)
            v = tuple(y.value for y in x) if lit else None
            st.append(Sym('(' + ', '.join(y.text for y in x) + ')', v if op == 102 or not lit else list(v), lit))
        elif op == 104:
            st.append(Sym('{...}', {}, True))
        elif op == 60:                                  # container[key] = value
            v, o, k = take(3)
            if o.lit and isinstance(o.value, dict) and k.lit and isinstance(k.value, (str, int)):
                o.value[k.value] = v.value if v.lit else {'$expr': v.text}
        elif op == 2:
            x, y = take(2)
            st += [y, x]
        elif op == 3:
            x = take(3)
            st += [x[2], x[0], x[1]]
        elif op == 5:
            x = take(4)
            st += [x[3], *x[:3]]
        elif op == 4:
            st.append(st[-1] if st else Sym('?'))
        elif op == 99:
            st += st[-a:]
        elif op == 106:
            x, y = take(2)
            st.append(Sym(f'({x.text} cmp{a} {y.text})'))
        elif op in (68, 111, 112, 9, 72, 80, 81, 87, 88, 110, 113, 119, 120, 121, 122, 91, 98, 126, 143, 0):
            pass                                        # GET_ITER keeps its operand; blocks are not modelled
        elif op == 93:
            st.append(Sym('next(' + (st[-1].text if st else '?') + ')'))
        elif op == 92:
            v = pop()
            st += [Sym(f'{v.text}[{i}]') for i in reversed(range(a))]
        elif op == 82:
            st.append(Sym('locals'))
        elif op == 86:
            pop()
            st.append(Sym('yield'))
        elif op == 89:
            take(3)
            st.append(Sym('class'))
        elif op == 130:
            take(a)
        elif op in (132, 134):
            take(a + (2 if op == 134 else 1))
            st.append(Sym('<function>'))
        elif op == 133:
            take(a)
            st.append(Sym('slice'))
        elif op in POPS:
            take(POPS[op])
        else:
            raise Bad(f'opcode {op}')


def lines(c):
    t, off, ln = [], 0, c.line
    for i in range(0, len(c.lnotab), 2):
        off += c.lnotab[i]
        ln += c.lnotab[i + 1]
        t.append((off, ln))

    def at(o):
        r = c.line
        for x, y in t:
            if x > o:
                break
            r = y
        return r
    return at


# --- sink table ------------------------------------------------------------------------------------------------
SINKS = [
    ('code', r'(__builtin__\.)?(eval|execfile|compile|input|exec)|code\.\w+|codeop\.\w+|new\.(code|function)|imp\.load_\w+|imp\.init_\w+|'
             r'runpy\.\w+|py_compile\.compile'),
    ('dynamic_import', r'(__builtin__\.)?(__import__|reload)|imp\.find_module|ihooks\.\w+'),
    ('deserialize', r'(c?[pP]ickle|marshal)\.(load|loads|Unpickler)|shelve\.\w+'),
    ('process', r'os\.(system|popen[234]?|spawn\w+|exec[lv]\w*|startfile|fork\w*|kill|_exit)|popen2\.\w+|'
                r'(subprocess|commands)\.\w+|_subprocess\.\w+|webbrowser\.\w+|pty\.\w+'),
    ('native_load', r'c?types\.(CDLL|WinDLL|OleDLL|PyDLL|windll|cdll|oledll)\S*|ctypes\.\w+|_ctypes\.\w+'),
    ('network', r'(_?socket|_?ssl|urllib2?|httplib|ftplib|smtplib|poplib|imaplib|nntplib|telnetlib|gopherlib|asyncore|asynchat|'
                r'xmlrpclib|SocketServer|BaseHTTPServer|SimpleXMLRPCServer)\.\w+(\.\w+)*|BigWorld\.(connect|disconnect)'),
    ('file', r'(__builtin__\.)?(open|file)|shutil\.\w+|os\.(remove|unlink|rename|renames|rmdir|removedirs|mkdir|makedirs|chmod|'
             r'chdir|open|utime|tmpfile|tempnam|tmpnam)|tempfile\.\w+|ResMgr\.\w+'),
]
SINKS = [(k, re.compile(rf'(?:{p})\Z')) for k, p in SINKS]
RPC = re.compile(r'(.+\.)(base|cell)\.(\w+)\Z')
SAVE = re.compile(r'.*ConfigFile\.save\Z')


def classify(kind, target):
    if kind == 'exec':
        return 'code'
    if kind != 'call':
        return None
    for k, p in SINKS:
        if p.match(target):
            return k
    if SAVE.match(target):
        return 'file'
    m = RPC.match(target)
    if m and not target.startswith('BigWorld.Model'):
        return 'server_rpc'
    return None


def scan(root, module):
    aliases, sites, imports, stores = {}, [], [], {}
    for scope, c in walk(root):
        at_line = lines(c)
        top = scope == '<module>'
        # class bodies run at import; functions carry CO_NEWLOCALS|CO_OPTIMIZED
        eager = top or not c.flags & 1
        online = 'isOnline' in c.names                  # mention only, not proof that this site is guarded
        for kind, off, target, args, kw in trace(c, aliases, top):
            if kind == 'import':
                imports.append((target, args[0], args[1], eager, scope, at_line(off)))
            elif kind == 'store':
                stores[target] = args[0]
            else:
                k = classify(kind, target)
                if k or (kind == 'call' and target.split('.')[-1] in DISPATCH):
                    sites.append(dict(module=module, scope=scope, line=at_line(off), offset=off, kind=k,
                                      target=target, at_import=eager, mentions_isOnline=online,
                                      args=[repr(x.value)[:160] if x.lit and isinstance(x.value, dict) else x.text for x in args], literal=[x.lit for x in args],
                                      values=[x.value if x.lit and isinstance(x.value, (str, int, type(None))) else None
                                              for x in args],
                                      kwargs={n: v.text for n, v in kw.items()}))
    # 'code.append' on a local list is not the code module: qualified names must start at an imported module
    bound = {t.split('.')[0] for t, *_ in imports} | {'__builtin__'}
    for s in sites:
        if s['kind'] not in (None, 'server_rpc') and '.' in s['target'] and not SAVE.match(s['target']) and \
                s['target'].split('.')[0] not in bound:
            s['kind'] = None
    return sites, imports, stores


# name-driven dispatchers in the game code: (argument index of the name, what the name selects)
DISPATCH = {'changeMode': (0, 'Bitcasters.mode.<name>.<name>'), 'create': (0, 'Bitcasters.layers.<name>.Layer'),
            'attach_child': (1, 'Bitcasters.layers.<name>.Layer'), 'dialog': (0, 'Bitcasters.layers.<name>.Layer'),
            'attach': (1, '<name>Physics.<name>Physics'),
            'setVehicle': (1, '<name>Physics via Physics.attach'), 'do': (0, 'current mode method <name>'),
            'attachPolicy': (0, 'Bitcasters.GUI.MouseEventHandler.<name>'),
            'attachPolicyTo': (0, 'Bitcasters.GUI.MouseEventHandler.<name>'),
            'transmit': (0, 'BigWorld.player().base.<name>')}


# --- data containers -------------------------------------------------------------------------------------------
def packed(b):
    """BigWorld packed section -> [(name, type, value)]. Type 5 is a base64 run stored as raw bytes."""
    import base64
    if b[:5] != b'EN\xa1b\0':
        raise Bad('packed magic')
    p, names = 5, []
    while b[p]:
        e = b.index(0, p)
        names.append(b[p:e].decode('latin-1'))
        p = e + 1

    def value(t, d, depth):
        if t == 0:
            return section(d, depth + 1)
        return {1: lambda: d.decode('latin-1'), 2: lambda: int.from_bytes(d, 'little', signed=True),
                3: lambda: list(struct.unpack(f'<{len(d) // 4}f', d)), 4: lambda: bool(d),
                5: lambda: base64.b64encode(d).decode()}[t]()

    def section(d, depth):
        if depth > 20:
            raise Bad('packed depth')
        n, own = struct.unpack_from('<hI', d)
        rows = [struct.unpack_from('<hI', d, 6 + 6 * i) for i in range(n)]
        body, prev, out = d[6 + 6 * n:], own & 0xfffffff, []
        if prev:
            out.append(('', own >> 28, value(own >> 28, body[:prev], depth)))
        for k, e in rows:
            end = e & 0xfffffff
            if not prev <= end <= len(body):
                raise Bad('packed range')
            out.append((names[k], e >> 28, value(e >> 28, body[prev:end], depth)))
            prev = end
        return out
    return section(b[p + 1:], 0)


def find(section, path=''):
    for n, t, v in section:
        here = f'{path}/{n}'.strip('/')
        yield here, t, v
        if t == 0:
            yield from find(v, here)


# --- interpreter facts from the executable -----------------------------------------------------------------------
def client_python(b):
    """Built-in module table and embedded-interpreter setup, by exact bytes at preferred VA 0x400000."""
    def s(va):
        o = va - 0x400000
        return b[o:b.index(0, o)].decode('latin-1')
    u32 = lambda va: struct.unpack_from('<I', b, va - 0x400000)[0]
    mods, va = [], 0xa2ea18
    while u32(va):
        mods.append(s(u32(va)))
        va += 8
    call = lambda v: (v + 5 + struct.unpack_from('<i', b, v + 1 - 0x400000)[0]) & 0xffffffff
    at = lambda v, h: b[v - 0x400000:v - 0x400000 + len(h) // 2].hex() == h
    checks = {
        'search_path_literal': s(0x8cad78) == ';entities/common;entities/common/Lib;entities/common/DLLs',
        'nosite_flag_set_before_init': at(0x65ab55, 'b801000000a3004ba700a3fc4aa700') and call(0x65ab64) == 0x6e9600,
        'site_import_guard': at(0x6e95be, '833dfc4aa700007505') and call(0x6e95c7) == 0x6e9280 and s(0x8d42ac) == 'site',
        'warnings_import_inside_init': at(0x6e95d3, '6838208d00') and s(0x8d2038) == 'warnings',
        'sys_path_replaced_after_init': call(0x65ab74) == 0x716970,
        'pythonpath_read': at(0x74a024, '6850de8d00') and s(0x8dde50) == 'PYTHONPATH',
        'runstring_modes': at(0x65644e, '8d8c0900010000'),
        'runstring_callers': [hex(v) for v in (0x4bd85e, 0x4bf7df, 0x63c9ad, 0x6b017d) if call(v) == 0x656410],
        'python_section_equals_branch': at(0x63c99b, '80383d') and call(0x63ca0e) == 0x68f1c0,
        'python_stream_loads': call(0x63c62d) == 0x68f1c0,
        'pickler_binds_cpickle_loads': at(0x68f046, '68f0cd8c00') and s(0x8ccdf0) == 'loads' and s(0x8cce00) == 'cPickle',
        'personality_import_module': call(0x42c88e) == 0x6f92b0 and s(0x8aa734) == 'personality',
        'personality_import_statement': at(0x42cdbc, '688ca68a00') and s(0x8aa68c) == 'import ' and call(0x42ce07) == 0x6e92e0,
        'gui_factory_script_key': at(0x6b0093, '68acdd8c00') and s(0x8cddac) == 'script',
    }
    return dict(sha256=hashlib.sha256(b).hexdigest(), inittab_va='0xa2ea18', inittab_end_va=hex(va), builtins=mods,
                checks=checks)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--repo', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True)
    arg = ap.parse_args()
    dev = arg.repo / DEV
    exe = (dev / 'game/sho.exe').read_bytes()
    if hashlib.sha256(exe).hexdigest() != EXE_SHA:
        raise SystemExit('client hash mismatch')
    py = client_python(exe)
    builtins = set(py['builtins'])

    code, hashes = {}, {}
    roots = [('game', dev / 'res/entities/client'), ('game', dev / 'res/entities/common'),
             ('tool', dev / 'res/entities'), ('lib', dev / 'big_res_packed/entities/common/Lib')]
    for group, base in roots:
        for f in sorted(base.glob('*.pyc') if group == 'tool' else base.rglob('*.pyc')):
            name = f.relative_to(base).with_suffix('').as_posix().replace('/', '.')
            pkg = name.endswith('__init__')
            name = name.removesuffix('.__init__')
            data = f.read_bytes()
            hashes[f.relative_to(dev).as_posix()] = hashlib.sha256(data).hexdigest()
            if name in code:
                raise SystemExit('ambiguous module ' + name)
            code[name] = (group, pkg, load(data))

    sites, edges, stores = [], {}, {}
    for name, (group, pkg, root) in code.items():
        s, imps, st = scan(root, name)
        for x in s:
            x['group'] = group
        sites += s
        stores[name] = st
        out = []
        for target, level, froms, eager, scope, line in imps:
            parent = name if pkg else name.rpartition('.')[0]
            cands = [f'{parent}.{target}'] if parent and level != 0 else []
            hit = next((c for c in cands + [target] if c in code or c in builtins), None)
            got = []
            if hit:
                bits = hit.split('.')
                got = ['.'.join(bits[:i + 1]) for i in range(len(bits))]
                got += [f'{hit}.{x}' for x in froms or () if f'{hit}.{x}' in code]
            out.append(dict(target=target, resolved=got, eager=eager, scope=scope, line=line))
        edges[name] = out

    game = sorted(n for n, v in code.items() if v[0] == 'game')

    def closure(start, eager_only):
        seen, todo, via, missing = set(), list(start), {}, collections.Counter()
        while todo:
            m = todo.pop()
            if m in seen:
                continue
            seen.add(m)
            for e in edges.get(m, ()):
                if eager_only and not e['eager']:
                    continue
                if not e['resolved']:
                    missing[e['target']] += 1
                for r in e['resolved']:
                    if r not in seen:
                        via.setdefault(r, m)
                        todo.append(r)
        return seen, via, missing

    direct = {r for n in game for e in edges[n] for r in e['resolved'] if r not in game}
    eager, _, _ = closure(game, True)
    # once a library module is present its functions may import more: use as the conservative upper bound
    full, via, missing = closure(game, False)
    kinds = lambda mods: {k: sorted({s['module'] for s in sites if s['kind'] == k and s['module'] in mods})
                          for k in ('code', 'dynamic_import', 'deserialize', 'process', 'native_load', 'network', 'file')}
    lib = {n for n, v in code.items() if v[0] == 'lib'}

    # closed name sets for dynamic dispatch
    dispatch = collections.defaultdict(lambda: dict(names=collections.Counter(), dynamic=[]))
    for s in sites:
        d = s['target'].split('.')[-1]
        if s['group'] != 'game' or d not in DISPATCH:
            continue
        if d in ('create', 'attach_child', 'dialog') and not (
                s['target'].endswith('Factory.' + d) or s['module'] == 'Bitcasters.layers.Factory' and s['target'] == d):
            continue
        i = DISPATCH[d][0]
        if len(s['args']) <= i:
            continue
        if s['literal'][i] and isinstance(s['values'][i], str):
            dispatch[d]['names'][s['values'][i]] += 1
        else:
            dispatch[d]['dynamic'].append(f"{s['module']}:{s['scope']}:{s['line']} {s['args'][i]}")
    layers = {}
    for n in game:
        d = stores[n].get('data')
        if n.startswith('Bitcasters.layers.') and d is not None and d.lit and isinstance(d.value, dict):
            layers[n.rsplit('.', 1)[1]] = d.value
    comp_types = collections.Counter(str(v.get('type')) for d in layers.values() for v in d.values() if isinstance(v, dict))
    sprites = collections.defaultdict(set)
    for n, d in layers.items():
        for k, v in d.items():
            if isinstance(v, dict) and isinstance(v.get('sprite'), str):
                sprites[v['sprite']].add(n)

    # native evaluation inputs held in packed sections
    native = []
    for f in sorted([*(dev / 'res/entities/defs').iterdir(), *(dev / 'res/gui').glob('*.gui'), dev / 'res/engine_config.xml']):
        sec = packed(f.read_bytes())
        for path, t, v in find(sec):
            leaf = path.rsplit('/', 1)[-1]
            row = dict(file=f.relative_to(dev).as_posix(), path=path, type=t, value=v if t else None)
            if leaf == 'script' and f.suffix == '.gui':
                native.append(row | {'sink': 'SimpleGUIComponent::load 0x6b017d'})
            elif leaf == 'personality':
                native.append(row | {'sink': 'import 0x42c88e and "import " statement 0x42ce07'})
            elif leaf in ('Type', 'of') and v == 'PYTHON':
                prop = path.rsplit('/', 2)[0] if leaf == 'of' else path.rsplit('/', 1)[0]
                dflt = [x for p, _, x in find(sec) if p == prop + '/Default']
                flags = [x for p, _, x in find(sec) if p == prop + '/Flags']
                native.append(row | {'sink': 'PythonDataType section 0x63c8d0 / stream 0x63c5b0', 'default': dflt, 'flags': flags})
            elif leaf in ('implementedBy', 'instanceBy'):
                native.append(row | {'sink': 'custom class import'})

    game_sites = [s for s in sites if s['group'] != 'lib' and s['kind']]
    result = dict(
        schema=1, revision=REV, evidence='static sites; not reachability or observed behaviour',
        modules=dict(collections.Counter(v[0] for v in code.values())),
        input_digest=hashlib.sha256(json.dumps(hashes, sort_keys=True).encode()).hexdigest(),
        client=py,
        game_sites=game_sites,
        game_site_counts=dict(collections.Counter(s['kind'] for s in game_sites)),
        dispatch={k: dict(selects=DISPATCH[k][1], names=dict(sorted(v['names'].items())), dynamic=v['dynamic'])
                  for k, v in sorted(dispatch.items())},
        layer_component_types=dict(comp_types), layer_tables=sorted(layers),
        layer_sprites={k: sorted(v) for k, v in sorted(sprites.items())},
        native_eval_inputs=native,
        library=dict(
            direct_from_game=sorted(direct), builtin_of_direct=sorted(direct & builtins),
            import_time_closure=sorted(eager - set(game)), full_static_closure=sorted(full - set(game)),
            first_importer={k: v for k, v in sorted(via.items()) if k not in game},
            unresolved=dict(missing), sinks_in_import_time_closure=kinds(eager & lib), sinks_in_full_closure=kinds(full & lib),
            sinks_in_all_lib_counts={k: len(v) for k, v in kinds(lib).items()},
            closure_sites=[{k: s[k] for k in ('module', 'scope', 'line', 'offset', 'kind', 'target', 'at_import')}
                           for s in sites if s['module'] in full & lib and s['kind'] and s['kind'] != 'file'],
            network_c_modules_absent=sorted({'_socket', '_ssl', 'select', '_ctypes', 'zlib', 'datetime'} - builtins)))
    arg.out.mkdir(parents=True, exist_ok=True)
    (arg.out / 'script_effects.json').write_text(json.dumps(result, indent=1, sort_keys=True) + '\n', newline='\n')
    with (arg.out / 'game_sites.tsv').open('w', newline='\n') as f:
        f.write('kind\tmodule\tscope\tline\toffset\ttarget\targuments\tat_import\tmentions_isOnline\n')
        for s in sorted(game_sites, key=lambda s: (s['kind'], s['module'], s['line'], s['offset'])):
            args = ', '.join(s['args'] + [f'{k}={v}' for k, v in s['kwargs'].items()])
            f.write('\t'.join(map(str, (s['kind'], s['module'], s['scope'], s['line'], s['offset'], s['target'],
                                        args.replace('\t', ' '), int(s['at_import']), int(s['mentions_isOnline'])))) + '\n')
    bad = [k for k, v in py['checks'].items() if v is False]
    print(json.dumps(dict(modules=result['modules'], counts=result['game_site_counts'], failed_client_checks=bad,
                          direct=result['library']['direct_from_game'],
                          import_time=len(eager - set(game)), full=len(full - set(game)))))
    return 1 if bad else 0


if __name__ == '__main__':
    raise SystemExit(main())
