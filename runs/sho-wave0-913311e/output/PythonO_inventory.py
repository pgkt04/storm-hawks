"""Inert inventory of dev/res Python 2.5 .pyc files. Trusted local tool: python -I PythonO_inventory.py

Never imports, unmarshals, evals or compiles game input. .pyc files go through the bounded reader
below; .py files are tokenised/parsed to a syntax tree by stdlib lib2to3 (no execution).
Reads git objects with read-only plumbing (ls-tree, cat-file, log).
"""
import bisect, collections, datetime, hashlib, json, os, re, struct, subprocess, sys, warnings
warnings.simplefilter('ignore')
from lib2to3 import pygram, pytree
from lib2to3.pgen2 import driver, token

OUT = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(OUT, '..', '..', '..'))
REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
ROOT = 'Storm Hawks Sky Race/dev/res/'
SYMS = pygram.python_grammar.symbol2number
SYMN = pygram.python_grammar.number2symbol
IDENT = re.compile(r'[A-Za-z_]\w*\Z')


def git(*a, stdin=None):
    return subprocess.run(['git', '--no-optional-locks', '-C', REPO, *a], input=stdin, stdout=subprocess.PIPE, check=True).stdout


def sha(b):
    return hashlib.sha256(b).hexdigest()


class Bad(Exception):
    pass


class Code:
    __slots__ = 'argcount nlocals stacksize flags code consts names varnames freevars cellvars filename name firstlineno lnotab'.split()


class Reader:
    """Marshal version 2 (CPython 2.5) data reader. Builds plain data only; every length is bounded by the file."""
    def __init__(self, b):
        self.b, self.p, self.refs, self.nodes = b, 0, [], 0

    def take(self, n):
        if n < 0 or self.p + n > len(self.b):
            raise Bad(f'length {n} at {self.p}')
        r = self.b[self.p:self.p + n]
        self.p += n
        return r

    def i32(self):
        return struct.unpack('<i', self.take(4))[0]

    def obj(self, d=0):
        self.nodes += 1
        if d > 60 or self.nodes > 500000:
            raise Bad('bounds')
        t = self.take(1)
        if t == b'N': return None
        if t == b'T': return True
        if t == b'F': return False
        if t == b'.': return Ellipsis
        if t == b'i': return self.i32()
        if t == b'I': return struct.unpack('<q', self.take(8))[0]
        if t == b'g': return struct.unpack('<d', self.take(8))[0]
        if t == b'f': return float(self.take(self.take(1)[0]))
        if t == b'x': return complex(float(self.take(self.take(1)[0])), float(self.take(self.take(1)[0])))
        if t == b'y': return complex(*struct.unpack('<dd', self.take(16)))
        if t == b'l':
            n = self.i32()
            v = 0
            for k, dg in enumerate(struct.unpack(f'<{abs(n)}H', self.take(2 * abs(n)))):
                v |= dg << (15 * k)
            return -v if n < 0 else v
        if t == b's': return self.take(self.i32())
        if t == b't':
            s = self.take(self.i32())
            self.refs.append(s)
            return s
        if t == b'R':
            n = self.i32()
            if not 0 <= n < len(self.refs): raise Bad('ref')
            return self.refs[n]
        if t == b'u': return self.take(self.i32()).decode('utf-8', 'surrogatepass')
        if t == b'(':
            n = self.i32()
            if not 0 <= n <= len(self.b) - self.p: raise Bad('tuple')
            return tuple([self.obj(d + 1) for _ in range(n)])
        if t == b'c':
            c = Code()
            c.argcount, c.nlocals, c.stacksize, c.flags = [self.i32() for _ in range(4)]
            for f in Code.__slots__[4:12]:
                setattr(c, f, self.obj(d + 1))
            c.firstlineno = self.i32()
            c.lnotab = self.obj(d + 1)
            return c
        raise Bad(f'type {t!r} at {self.p - 1}')


def walk(c, q=''):
    n = c.name.decode('latin-1')
    me = q + '.' + n if q else (n if n != '<module>' else '')
    yield me, c
    for k in c.consts:
        if isinstance(k, Code):
            yield from walk(k, me)


def flat(k):
    if isinstance(k, tuple):
        for x in k:
            yield from flat(x)
    else:
        yield k


def named(q):
    # lambdas and generator expressions are folded into the nearest named scope on both sides
    return '.'.join(x for x in q.split('.') if not x.startswith('<'))


def ops(c):
    i, ext, b = 0, 0, c.code
    while i < len(b):
        op = b[i]
        if op < 90:
            yield op, None
            i += 1
            continue
        if i + 3 > len(b): raise Bad('operand')
        a = b[i + 1] | b[i + 2] << 8 | ext
        i += 3
        ext = a << 16 if op == 143 else 0
        yield op, a


# CPython 2.5 opcode numbers -> profile class
PROF = {105: 'attr', 95: 'attr', 96: 'attr', 131: 'call', 140: 'call', 141: 'call', 142: 'call', 106: 'cmp', 111: 'cjump',
        112: 'cjump', 93: 'iter', 120: 'loop', 130: 'raise', 86: 'yield', 121: 'try', 122: 'finally', 119: 'continue'}


CMP = '< <= == != > >= in notin is isnot except bad'.split()
BIN = {20: '*', 21: '/', 22: '%', 23: '+', 24: '-', 26: '//', 19: '**', 57: '*=', 58: '/=', 59: '%=', 55: '+=', 56: '-=', 28: '//='}


def profile(codes):
    out = collections.defaultdict(collections.Counter)
    for q, c in codes:
        pr = out[named(q)]
        for op, a in ops(c):
            k = PROF.get(op)
            if op in (12, 112): pr['or/not/assert'] += 1    # peephole turns NOT + JUMP_IF_FALSE into JUMP_IF_TRUE
            if op in BIN: pr['op' + BIN[op]] += 1
            if k == 'cmp': k = 'cmp:' + CMP[a]
            if k == 'attr': pr['.' + c.names[a].decode('latin-1')] += 1
            elif k and k != 'continue': pr[k] += 1
    return out


def attr_order(codes):
    out = collections.defaultdict(list)
    for q, c in codes:
        if not c.name.startswith(b'<') or not q: out[q].append([c.names[a].decode('latin-1') for op, a in ops(c) if op in (105, 95, 96)])
    return out


def order_ok(seq, stmts):
    # statements compile contiguously and in order, so each one must consume exactly its own attribute multiset
    i = 0
    for want in stmts:
        n = sum(want.values())
        if collections.Counter(seq[i:i + n]) != want: return False
        i += n
    return i == len(seq)


def nesting(codes):
    # attribute+call count guarded by each conditional jump, FOR_ITER and SETUP_EXCEPT, in bytecode order
    out = {}
    for q, c in codes:
        if c.name.startswith(b'<') and q: continue
        at, units, ev = [], [], dict(cj=[], it=[], tr=[])
        i = 0
        seq = []
        for op, a in ops(c):
            i += 1 if a is None else 3
            seq.append((i, op, a))
        pos = [e for e, op, a in seq if op in (105, 95, 96, 131, 140, 141, 142)]
        for e, op, a in seq:
            k = 'cj' if op in (111, 112) else 'it' if op == 93 else 'tr' if op == 121 else None
            if k: ev[k].append(bisect.bisect_right(pos, e + a) - bisect.bisect_right(pos, e))
        out[q] = ev
    return out


def nest_ok(a, b):
    return all(len(a[k]) == len(b[k]) and all(y is None or x == y for x, y in zip(a[k], b[k])) for k in a)


def lines_of(c):
    l, out, tab = c.firstlineno, {c.firstlineno}, c.lnotab
    for i in range(0, len(tab), 2):
        l += tab[i + 1]
        if tab[i + 1] and not (tab[i + 1] == 255 and i + 2 < len(tab) and tab[i + 2] == 0):
            out.add(l)
    return out


def norm_consts(c):
    return tuple(('code', k.name) if isinstance(k, Code) else (type(k).__name__, repr(k)) for k in c.consts)


def pyc_features(b):
    if len(b) < 9: raise Bad('short')
    r = Reader(b)
    magic = r.take(4)
    mtime = struct.unpack('<I', r.take(4))[0]
    root = r.obj()
    if not isinstance(root, Code): raise Bad('root is not code')
    codes = list(walk(root))
    toks, strs, nums, lines, defs = set(), set(), set(), set(), []
    classes = {c.name.decode('latin-1').lstrip('_') for _, c in codes}
    for q, c in codes:
        for n in c.names + c.varnames + c.freevars + c.cellvars:
            for part in n.decode('latin-1').split('.'):
                m = re.match(r'_(.+?)(__\w*[^_]\w?)\Z', part)
                if m and m[1] in classes and not part.endswith('__'):
                    part = m[2]
                if IDENT.match(part): toks.add(part)
        for k in c.consts:
            for v in flat(k):
                if isinstance(v, (bytes, str)):
                    s = v.decode('latin-1') if isinstance(v, bytes) else v
                    (toks if IDENT.match(s) else strs).add(s)
                elif isinstance(v, (int, float)) and not isinstance(v, bool):
                    nums.add(abs(v))
        lines |= lines_of(c)
        n = c.name.decode('latin-1')
        if not n.startswith('<'):
            # class bodies lack CO_OPTIMIZED|CO_NEWLOCALS (3); functions have them
            defs.append([q, 'def' if c.flags & 2 and c.flags & 1 else ('def' if c.flags & 1 else 'class'),
                         c.firstlineno, c.argcount])
    # position-free identity: everything except line table, first line and filename
    sem = hashlib.sha256()
    for q, c in codes:
        sem.update(repr((q, c.argcount, c.nlocals, c.stacksize, c.flags, c.code, norm_consts(c), c.names,
                         c.varnames, c.freevars, c.cellvars)).encode())
    return dict(magic=magic.hex(), mtime=mtime, trailing=len(b) - r.p, root=root, codes=codes, toks=toks, strs=strs,
                nums=nums, lines=lines, defs=defs, sem=sem.hexdigest(),
                filenames=sorted({c.filename.decode('latin-1') for _, c in codes}),
                code_bytes=sum(len(c.code) for _, c in codes),
                imports=imports(codes), prof=profile(codes), order=attr_order(codes), nest=nesting(codes),
                params=sorted((named(q), [v.decode('latin-1') for v in c.varnames[:c.argcount]]) for q, c in codes if c.flags & 1 and not c.name.startswith(b'<')))


def imports(codes):
    return sorted({c.names[a].decode('latin-1') for _, c in codes for op, a in ops(c) if op == 107})


ESC = {'n': '\n', 't': '\t', 'r': '\r', 'a': '\a', 'b': '\b', 'f': '\f', 'v': '\v', '\\': '\\', "'": "'", '"': '"', '\n': ''}


def lit(s):
    m = re.match(r'([a-zA-Z]*)("""|\'\'\'|"|\')', s)
    pre, q = m[1].lower(), m[2]
    body = s[m.end():-len(q)]
    if 'r' in pre: return body
    def f(m):
        x = m[1]
        if x in ESC: return ESC[x]
        if x[0] == 'x' and len(x) > 1: return chr(int(x[1:], 16))
        if x[0] in '01234567': return chr(int(x, 8) & 255)
        if x[0] in 'uU' and 'u' in pre and len(x) > 1: return chr(int(x[1:], 16))
        return '\\' + x
    return re.sub(r'\\(x[0-9a-fA-F]{2}|[0-7]{1,3}|u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8}|.)', f, body, flags=re.S)


KW = set('and as assert break class continue def del elif else except exec finally for from global if import in is lambda not or pass print raise return try while with yield None'.split())
DRV = driver.Driver(pygram.python_grammar, convert=pytree.convert)


def num(s):
    s = s.rstrip('lL')
    try:
        if re.match(r'0[0-7]+\Z', s): return int(s, 8)
        return int(s, 0)
    except ValueError:
        try: return float(s)
        except ValueError: return None


def src_features(b):
    text = b.decode('latin-1').replace('\r\n', '\n').replace('\r', '\n')
    try:
        tree = DRV.parse_string(text if text.endswith('\n') else text + '\n')
    except Exception as e:
        return dict(error=f'{type(e).__name__}: {str(e)[:120]}')
    toks, strs, nums, defs, bare, stmts = set(), set(), set(), [], set(), set()
    prof, params = collections.defaultdict(collections.Counter), []
    prof['']
    order, cur, hidden = collections.defaultdict(list), [0], [0]
    seen, units, nest = {}, collections.Counter(), collections.defaultdict(lambda: dict(cj=[], it=[], tr=[]))
    nest['']

    def ev(q, k, n=1):
        if not hidden[0]: nest[q][k] += [None] * n

    def call(q, k=1):
        prof[q]['call'] += k
        if not hidden[0]: units[q] += k

    def attr(q, w, k):
        prof[q]['.' + w] += k
        if hidden[0]: return
        units[q] += k
        if seen.get(q) != cur[0]:
            seen[q] = cur[0]
            order[q].append(collections.Counter())
        order[q][-1][w] += k

    def pname(n):
        return SYMN.get(n.parent.type) if n.parent is not None else None

    def arglist(fn):
        out, ps = [], fn.children[2].children[1:-1]
        if ps and ps[0].type == SYMS['typedargslist']: ps = ps[0].children
        skip = False
        for x in ps:
            if x.type in (token.STAR, token.DOUBLESTAR): break
            if x.type == token.COMMA: skip = False
            elif x.type == token.EQUAL: skip = True
            elif not skip: out.append(x.value if isinstance(x, pytree.Leaf) else '.tuple')
        return out

    def count(n, q):
        pr, v, pn = prof[q], n.value, pname(n)
        if n.type == token.NAME:
            if pn == 'trailer' and n.prev_sibling is not None and n.prev_sibling.type == token.DOT:
                w = n.parent.parent
                aug = w.next_sibling
                tail = n.parent.next_sibling is None and pname(w) == 'expr_stmt' and w.prev_sibling is None and aug is not None \
                    and isinstance(aug, pytree.Leaf) and aug.value.endswith('=') and aug.value != '='
                attr(q, v, 2 if tail else 1)
            elif pn == 'dotted_name' and pname(n.parent) == 'dotted_as_name' and n.prev_sibling is not None: attr(q, v, 1)
            elif pn == 'dotted_name' and pname(n.parent) == 'decorator' and n.prev_sibling is not None: attr(q, v, 1)
            elif v in ('if', 'elif', 'while'):
                k = n.next_sibling
                if not (v != 'if' or pn == 'if_stmt') or k is None or k.type != token.NUMBER:
                    pr['cjump'] += 1
                    if pn not in ('if_stmt', 'while_stmt'): ev(q, 'cj')
                if v == 'while': pr['loop'] += 1
            elif v in ('and', 'or'):
                pr['cjump'] += 1
                ev(q, 'cj')
                if v == 'or': pr['or/not/assert'] += 1
            elif v == 'not' and pn == 'not_test': pr['or/not/assert'] += 1
            elif v == 'assert': ev(q, 'cj'); pr['cjump'] += 1; pr['or/not/assert'] += 1; pr['raise'] += 1
            elif v == 'raise' or v == 'yield': pr[v] += 1
            elif v == 'try':
                kids = [str(getattr(c, 'value', c.children[0].value if c.children else '')) for c in n.parent.children]
                if any(k.strip() == 'except' for k in kids): pr['try'] += 1
                if any(k.strip() == 'finally' for k in kids): pr['finally'] += 1
            elif v == 'for':
                pr['iter'] += 1
                if pn != 'for_stmt': ev(q, 'it')
                holder = n.parent.parent
                gen = pn != 'for_stmt' and not (holder.parent is not None and holder.parent.type == SYMS['atom'] and holder.parent.children[0].value == '[')
                first = pn != 'for_stmt' and SYMN.get(holder.type) not in ('comp_for', 'old_comp_for', 'comp_iter')
                if pn == 'for_stmt' or gen: pr['loop'] += 1
                if gen and first: call(q); pr['yield'] += 1
            elif v == 'except' and pn == 'except_clause': pr['cmp:except'] += 1; pr['cjump'] += 1; ev(q, 'cj')
        elif pn in ('arith_expr', 'term') and v in ('+', '-', '*', '/', '%', '//') or pn == 'power' and v == '**': pr['op' + v] += 1
        elif pn == 'expr_stmt' and v in BIN.values(): pr['op' + v] += 1
        elif n.type == token.LPAR and pn == 'trailer': call(q)
        elif n.type == token.AT and pn == 'decorator': call(q, 1 + any(c.type == token.LPAR for c in n.parent.children))

    def go(n, q):
        if isinstance(n, pytree.Leaf):
            count(n, q)
            if n.type == token.NAME and n.value not in KW: toks.add(n.value)
            elif n.type == token.NUMBER:
                v = num(n.value)
                if v is not None: nums.add(v)
            elif n.type == token.STRING and not (n.parent.type == SYMS['atom'] and n.prev_sibling is not None and n.prev_sibling.type == token.STRING):
                s, k = lit(n.value), n.next_sibling
                while n.parent.type == SYMS['atom'] and k is not None and k.type == token.STRING:
                    s += lit(k.value)
                    k = k.next_sibling
                holder = n.parent if n.parent.type != SYMS['atom'] else n.parent.parent
                if holder.type == SYMS['simple_stmt']: bare.add(s)
                elif IDENT.match(s): toks.add(s)
                else: strs.add(s)
            return
        name = SYMN[n.type]
        if name.endswith('_stmt') or name in ('funcdef', 'classdef', 'decorated'): cur[0] += 1
        if name == 'comparison':
            k = len(n.children) // 2
            for c in n.children[1::2]:
                w = c.value if isinstance(c, pytree.Leaf) else ''.join(x.value for x in c.children)
                prof[q]['cmp:' + ('!=' if w == '<>' else w)] += 1
            prof[q]['cjump'] += k - 1
            ev(q, 'cj', k - 1)
        if name in ('simple_stmt', 'if_stmt', 'for_stmt', 'while_stmt', 'try_stmt', 'with_stmt', 'funcdef', 'classdef'):
            stmts.add(n.get_lineno())
        if name in ('funcdef', 'classdef'):
            nm = n.children[1].value
            line = n.get_lineno()
            if n.parent is not None and SYMN.get(n.parent.type) == 'decorated': line = n.parent.get_lineno()
            defs.append([q + '.' + nm if q else nm, 'def' if name == 'funcdef' else 'class', line, None])
            inner = defs[-1][0]
            prof[inner]
            nest[inner]
            if name == 'classdef': call(q)
            else: params.append((inner, arglist(n)))
            # defaults and base classes are evaluated in the enclosing scope
            for c in n.children[:-1]: go(c, q)
            go(n.children[-1], inner)
            return
        if name == 'lambdef':
            i = next(i for i, c in enumerate(n.children) if c.type == token.COLON)
            for c in n.children[:i]: go(c, q)
            hidden[0] += 1
            for c in n.children[i:]: go(c, q)
            hidden[0] -= 1
            return
        if len(n.children) > 1 and isinstance(n.children[-1], pytree.Node) and SYMN.get(n.children[-1].type) in ('comp_for', 'old_comp_for') \
                and not (n.parent is not None and n.parent.type == SYMS['atom'] and n.parent.children[0].value == '['):
            # generator expression: only the first iterable is evaluated here
            cf = n.children[-1]
            it = next(i for i, c in enumerate(cf.children) if isinstance(c, pytree.Leaf) and c.value == 'in') + 1
            hidden[0] += 1
            for c in n.children[:-1]: go(c, q)
            for i, c in enumerate(cf.children):
                if i == it: hidden[0] -= 1
                go(c, q)
                if i == it: hidden[0] += 1
            hidden[0] -= 1
            if not hidden[0]: units[q] += 1     # the generator call itself
            return
        if name in ('if_stmt', 'while_stmt', 'for_stmt', 'try_stmt'):
            slot, extra, prev = None, 0, None
            for c in n.children:
                w = c.value if isinstance(c, pytree.Leaf) else None
                if name == 'try_stmt' and w == 'try' \
                        and any((x.children[0].value if x.children else getattr(x, 'value', '')) == 'except' for x in n.children if isinstance(x, pytree.Leaf) or SYMN[x.type] == 'except_clause'):
                    slot = 'tr'
                elif w in ('if', 'elif', 'while'):
                    k = c.next_sibling
                    slot = None if k.type == token.NUMBER else 'cj'
                elif name == 'for_stmt' and w == 'for': slot = 'it'
                elif w == 'else': slot = None
                before = units[q]
                if w == ':' and slot and not hidden[0]:
                    nest[q][slot].append(0)
                    prev = (slot, len(nest[q][slot]) - 1, before)
                    slot = None
                go(c, q)
                if name == 'for_stmt' and c is n.children[1]: extra = units[q] - before
                if w is None and prev and c.type in (SYMS['suite'], SYMS['simple_stmt']):
                    nest[q][prev[0]][prev[1]] = units[q] - before + extra
                    prev, extra = None, 0
                if c.type in (SYMS['suite'], SYMS['simple_stmt']): cur[0] += 1
            return
        for c in n.children:
            go(c, q)
            if name.endswith('_stmt') and c.type in (SYMS['suite'], SYMS['simple_stmt']): cur[0] += 1
    sys.setrecursionlimit(20000)
    go(tree, '')
    return dict(toks=toks, strs=strs, nums=nums, defs=defs, bare=bare, stmts=stmts, prof=prof, params=sorted(params), order=order, nest=nest, scopes=[''] + [d[0] for d in defs], nlines=text.count('\n'))


# None and AssertionError enter co_names through the compiler, not through a source token
IMPLICIT = {'__name__', '__module__', '__doc__', '_', 'None', 'AssertionError'}


def compare(p, s):
    if 'error' in s: return dict(verdict='SOURCE_UNPARSED', error=s['error'])
    pd, sd = [(d[0], d[1]) for d in p['defs']], [(d[0], d[1]) for d in s['defs']]
    pc, sc = collections.Counter(pd), collections.Counter(sd)
    # line order, since const order equals source order in both views except for nested defaults
    lines_eq = sorted((d[0], d[2]) for d in p['defs']) == sorted((d[0], d[2]) for d in s['defs'])
    docs = {x for x in s['bare']}
    # '*' is the import-star from-list; docstrings are also compared modulo whitespace because decompilers re-indent them
    squash = lambda x: re.sub(r'\s+', '', x)
    sq = {squash(x) for x in docs}
    ps = p['strs'] - docs - {'*'}
    ws = {x for x in ps - s['strs'] if squash(x) in sq}
    ps -= ws
    pt = p['toks'] - IMPLICIT - {x for x in docs}
    st = s['toks'] - IMPLICIT
    r = dict(
        defs_only_pyc=sorted(x[0] for x in (pc - sc).elements()), defs_only_src=sorted(x[0] for x in (sc - pc).elements()),
        def_lines_equal=lines_eq,
        tokens_only_pyc=sorted(pt - st), tokens_only_src=sorted(st - pt),
        n_strings_only_pyc=len(ps - s['strs']), n_strings_only_src=len(s['strs'] - ps - p['strs']),
        n_numbers_only_src=len(s['nums'] - p['nums']), n_numbers_only_pyc=len(p['nums'] - s['nums'] - {1}),
        lnotab_lines=len(p['lines']), lnotab_lines_on_statement=len(p['lines'] & s['stmts']),
        lnotab_max=max(p['lines']), source_lines=s['nlines'])
    r['n_docstrings_whitespace_only_difference'] = len(ws)
    r['strings_only_pyc_lengths'] = sorted(len(x) for x in ps - s['strs'])
    bad = {}
    for q in sorted(set(p['prof']) | set(s['prof'])):
        a, b = p['prof'].get(q, {}), s['prof'].get(q, {})
        d = {k: [a.get(k, 0), b.get(k, 0)] for k in sorted(set(a) | set(b)) if a.get(k, 0) != b.get(k, 0)}
        if d: bad[q or '<module>'] = d
    r['scopes_compared'] = len(set(p['prof']) | set(s['prof']))
    r['op_profile_mismatch_pyc_vs_src'] = bad
    # duplicate qualified names (redefinitions) are not order-checked
    dup = {q for q, v in p['order'].items() if len(v) > 1}
    r['order_mismatch'] = sorted(q or '<module>' for q, v in p['order'].items() if q not in dup and not order_ok(v[0], s['order'].get(q, [])))
    r['order_unchecked'] = sorted(dup)
    r['nesting_mismatch'] = sorted(q or '<module>' for q, v in p['nest'].items() if q not in dup and not nest_ok(v, s['nest'].get(q, dict(cj=[], it=[], tr=[]))))
    strip = lambda v: [(q, ['.tuple' if x.startswith('.') else x for x in a]) for q, a in v]
    r['params_equal'] = strip(p['params']) == strip(s['params'])
    r['distance'] = 5 * (len(r['defs_only_pyc']) + len(r['defs_only_src'])) + len(r['tokens_only_pyc']) + len(r['tokens_only_src']) \
        + r['n_strings_only_pyc'] + r['n_strings_only_src'] + r['n_numbers_only_src'] + len(bad) + len(r['order_mismatch']) + len(r['nesting_mismatch']) + 5 * (not r['params_equal'])
    struct_ok = not r['defs_only_pyc'] and not r['defs_only_src']
    if r['distance'] == 0 and lines_eq and r['lnotab_max'] <= r['source_lines'] + 1: v = 'CONSISTENT_WITH_LINES'
    elif r['distance'] == 0: v = 'CONSISTENT_LINES_DIFFER'
    elif struct_ok: v = 'SAME_DEFS_CONTENT_DIFFERS'
    else: v = 'DEFS_DIFFER'
    r['verdict'] = v
    return r


def main():
    commits = [l.split('\t') for l in git('log', '--reverse', '--topo-order', '--format=%H%x09%ct%x09%s', REV).decode().splitlines()]
    hist, trees = collections.defaultdict(list), {}
    for h, ct, sub in commits:
        t = {}
        for row in git('ls-tree', '-rz', h).split(b'\0'):
            if not row: continue
            meta, path = row.split(b'\t', 1)
            path = path.decode('utf-8', 'replace')
            if path.startswith(ROOT) and path.endswith(('.py', '.pyc')):
                t[path] = meta.split()[2].decode()
        trees[h] = t
        for path, o in t.items():
            if not hist[path] or hist[path][-1][2] != o: hist[path].append((h, int(ct), o))
    oids = sorted({o for v in hist.values() for _, _, o in v})
    raw = git('cat-file', '--batch', stdin='\n'.join(oids).encode() + b'\n')
    blobs, p = {}, 0
    for o in oids:
        e = raw.index(b'\n', p)
        n = int(raw[p:e].split()[2])
        blobs[o] = raw[e + 1:e + 1 + n]
        p = e + n + 2
    cur = trees[REV]
    subj = {h: s for h, _, s in commits}
    when = {h: int(c) for h, c, _ in commits}
    iso = lambda t: datetime.datetime.fromtimestamp(t, datetime.timezone.utc).isoformat()
    pf, sf = {}, {}
    def P(o):
        if o not in pf:
            try: pf[o] = pyc_features(blobs[o])
            except (Bad, struct.error, ValueError) as e: pf[o] = dict(error=str(e))
        return pf[o]
    def S(o):
        if o not in sf: sf[o] = src_features(blobs[o])
        return sf[o]
    all_src = collections.defaultdict(dict)   # stem dir -> oid -> first (commit, path)
    for path, v in hist.items():
        if path.endswith('.py'):
            for h, _, o in v:
                all_src[path].setdefault(o, h)
    mods, known = [], {q[:-4] + '.py' for q in cur if q.endswith('.pyc')}
    for path in sorted(q for q in cur if q.endswith('.pyc')):
        o = cur[path]
        b, f = blobs[o], P(o)
        disk = open(os.path.join(REPO, path), 'rb').read()
        rel = path[len(ROOT):]
        src = path[:-1]
        m = dict(module=rel[:-4], pyc=rel, size=len(b), sha256=sha(b), git_blob=o, worktree_equals_blob=disk == b)
        if 'error' in f:
            m['parse_error'] = f['error']
            mods.append(m)
            continue
        m.update(magic=f['magic'], python='2.5 (magic 62131)' if f['magic'] == 'b3f20d0a' else 'UNEXPECTED', header_mtime=f['mtime'],
                 header_mtime_utc=iso(f['mtime']), trailing_bytes=f['trailing'], co_filename=f['filenames'], code_objects=len(f['codes']),
                 code_bytes=f['code_bytes'], functions=sum(d[1] == 'def' for d in f['defs']), classes=sum(d[1] == 'class' for d in f['defs']),
                 imports=f['imports'], normalized_code_sha256=f['sem'])
        vs = hist[path]
        first = vs[0]
        m['pyc_history'] = [dict(commit=h[:7], subject=subj[h], blob=x, header_mtime_utc=iso(P(x)['mtime']) if 'error' not in P(x) else None,
                                 same_normalized_code_as_current='error' not in P(x) and P(x)['sem'] == f['sem']) for h, _, x in vs]
        m['identical_to_first_archived'] = first[2] == o
        m['normalized_code_equals_first_archived'] = 'error' not in P(first[2]) and P(first[2])['sem'] == f['sem']
        if src in cur:
            so = cur[src]
            sd = open(os.path.join(REPO, src), 'rb').read()
            m['source'] = dict(path=rel[:-1], git_blob=so, sha256_blob=sha(blobs[so]), sha256_worktree=sha(sd),
                               worktree_equals_blob_after_eol=sd.replace(b'\r\n', b'\n') == blobs[so].replace(b'\r\n', b'\n'),
                               last_changed_commit=[h for h, _, x in hist[src] if x == so][-1][:7], compare=compare(f, S(so)))
        else:
            m['source'] = None
        # Historical candidates: exact path, plus saved variants such as "Inventory - 1.py" for the same stem
        stem = os.path.basename(src)[:-3]
        cands = []
        for q, vv in all_src.items():
            base = os.path.basename(q)[:-3]
            if os.path.dirname(q) != os.path.dirname(src) or not (q == src or (re.match(re.escape(stem) + r'(\s*-|OG)', base) and q not in known)): continue
            for x, h in vv.items():
                c = compare(f, S(x))
                cands.append(dict(path=q[len(ROOT):], first_commit=h[:7], subject=subj[h], git_blob=x, sha256=sha(blobs[x]), **c))
        rank = dict(CONSISTENT_WITH_LINES=0, CONSISTENT_LINES_DIFFER=1, SAME_DEFS_CONTENT_DIFFERS=2, DEFS_DIFFER=3, SOURCE_UNPARSED=4)
        cands.sort(key=lambda c: (rank[c['verdict']], c.get('distance', 1 << 30), -c.get('lnotab_lines_on_statement', 0), -when[next(h for h in when if h[:7] == c['first_commit'])]))
        m['historical_source_versions'] = len(cands)
        m['best_historical_source'] = cands[0] if cands else None
        mods.append(m)
    json.dump(dict(revision=REV, root=ROOT, generated_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(), method='see PythonO_inventory.py; static only',
                   modules=mods, source_only=[dict(path=q[len(ROOT):], git_blob=o, sha256_blob=sha(blobs[o])) for q, o in sorted(cur.items()) if q.endswith('.py') and q + 'c' not in cur]),
              open(os.path.join(OUT, 'PythonO_modules.json'), 'w'), indent=1)
    C = collections.Counter
    ok = [m for m in mods if 'parse_error' not in m]
    print('modules', len(mods), 'parse errors', len(mods) - len(ok), 'trailing', sum(m['trailing_bytes'] > 0 for m in ok), 'worktree mismatch', sum(not m['worktree_equals_blob'] for m in mods))
    print('current source', C(m['source']['compare']['verdict'] if m['source'] else 'NONE' for m in ok))
    print('best hist', C(m['best_historical_source']['verdict'] if m['best_historical_source'] else 'NONE' for m in ok))
    print('identical to first', C(m['identical_to_first_archived'] for m in ok), 'sem equal', C(m['normalized_code_equals_first_archived'] for m in ok))
    print('first commits', C((m['pyc_history'][0]['commit'], m['pyc_history'][0]['subject']) for m in ok))
    print('totals', sum(m['code_objects'] for m in ok), sum(m['code_bytes'] for m in ok), sum(m['functions'] for m in ok))
    print('co_filename prefixes', C(f.replace('\\', '/').rsplit('/', 1)[0] for m in ok for f in m['co_filename']).most_common(12))
    print('mtime years', C(m['header_mtime_utc'][:7] for m in ok))
    for m in ok:
        s, h = m['source'], m['best_historical_source']
        g = lambda c: f"{c['verdict']}/{c.get('distance')}/L{c.get('lnotab_lines_on_statement')}:{c.get('lnotab_lines')}" if c else '-'
        print(m['module'], '|', m['header_mtime_utc'][:16], '| orig' if m['identical_to_first_archived'] else f"| changed x{len(m['pyc_history'])}", '|', g(s and s['compare']), '|', g(h), h and h['first_commit'], h and (os.path.basename(h['path'])))


if __name__ == '__main__':
    main()
