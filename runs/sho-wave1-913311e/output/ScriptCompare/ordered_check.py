"""Compare straight-line syntactic event order, never import/execute game material.

Run with CPython 3.12: python -I -B ordered_check.py --repo REPO --output RESULT.json
The only loaded non-stdlib tool is the reviewed, hash-pinned Wave 0 analysis parser.
"""
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import runpy
import subprocess
from types import SimpleNamespace

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
OLD = '7fdeec9101628ed7d3707bfc28f17f817704d607'
ROOT = 'Storm Hawks Sky Race/dev/res/'
W0 = Path('runs/sho-wave0-913311e/output')
PARSER_HASH = '2bdd4dba931be70a29e6ec36c68e44225c2d33e0a49bad13f5289f600ac51487'
SELECT_HASH = 'fd4bfcdd09bd15237e55456b9eb99adf286f25f7155fcb522d120efd6fdef33e'
MAGIC = bytes.fromhex('b3f20d0a')
CONTROL_LIMIT = 8  # at most one per module and kind; lexicographic module / lexical site order
sha = lambda b: hashlib.sha256(b).hexdigest()


def pinned(path, digest):
    data = path.read_bytes()
    if sha(data) != digest:
        raise ValueError('wrong input digest: ' + path.name)
    return data


def git(repo, *args, stdin=None):
    return subprocess.run(['git', '--no-optional-locks', '-C', str(repo), *args], input=stdin,
                          stdout=subprocess.PIPE, check=True,
                          env={**os.environ, 'GIT_NO_LAZY_FETCH': '1', 'GIT_TERMINAL_PROMPT': '0',
                               'GIT_NO_REPLACE_OBJECTS': '1'}).stdout


def tree(repo, revision):
    table = {}
    for rec in git(repo, 'ls-tree', '-rz', revision, '--', ROOT).split(b'\0'):
        if not rec:
            continue
        meta, path = rec.split(b'\t', 1)
        if path.endswith((b'.py', b'.pyc')):
            table[path.decode('utf-8')[len(ROOT):]] = meta.split()[2].decode('ascii')
    return table


def blobs(repo, oids):
    ids = sorted(oids)
    data = git(repo, 'cat-file', '--batch', stdin=('\n'.join(ids) + '\n').encode('ascii'))
    by_id, pos = {}, 0
    for oid in ids:
        end = data.index(b'\n', pos)
        actual, typ, size = data[pos:end].split()
        n = int(size)
        if actual.decode() != oid or typ != b'blob' or not 0 <= n <= (2 << 20):
            raise ValueError('unexpected historical blob')
        pos = end + 1 + n
        if data[pos:pos + 1] != b'\n':
            raise ValueError('bad batch framing')
        by_id[oid] = data[end + 1:pos]
        pos += 1
    if pos != len(data):
        raise ValueError('extra batch bytes')
    return by_id


class Unsupported(Exception):
    pass


# Values stay in memory: reports contain no argument values, literal strings or instruction dumps.
def const(v):
    if v is None:
        return ('constant:none',)
    if type(v) in (int, bool):
        return ('constant:' + type(v).__name__, v)
    if type(v) is float:
        return ('constant:float', v.hex())
    if type(v) in (bytes, str):
        return ('constant:' + type(v).__name__, v)
    raise Unsupported('compound-or-other-constant')


BIN = {19: '**', 20: '*', 21: '/', 22: '%', 23: '+', 24: '-', 26: '//',
       62: '<<', 63: '>>', 64: '&', 65: '^', 66: '|'}
CMP = ('<', '<=', '==', '!=', '>', '>=', 'in', 'not in', 'is', 'is not')
UNARY = {10: '+', 11: '-', 12: 'not', 15: '~'}


def byte_trace(w, c):
    trace = []
    off = 0
    for op, arg in w.ops(c):
        if op == 100:
            event = const(c.consts[arg])
        elif op in (101, 116, 124, 136, 90, 97, 125, 137, 95, 105):
            names = (c.varnames if op in (124, 125) else c.cellvars + c.freevars if op in (136, 137)
                     else c.names)
            name = names[arg].decode('latin-1')
            role = ('read' if op in (101, 116, 124, 136) else 'store' if op in (90, 97, 125, 137)
                    else 'attr-store' if op == 95 else 'attr-read')
            event = (role, name)
        elif op == 131 and arg < 256:
            event = ('positional-call', arg)
        elif op == 106 and arg < len(CMP):
            event = ('compare', CMP[arg])
        elif op in BIN:
            event = ('binary', BIN[op])
        elif op in UNARY:
            event = ('unary', UNARY[op])
        elif op in (1, 25, 83):
            event = ({1: 'discard', 25: 'subscript', 83: 'return'}[op],)
        else:
            raise Unsupported(f'opcode-{op}')
        trace.append((event, off))
        off += 1 if arg is None else 3
    return trace


def decode(w, data):
    if data[:4] != MAGIC:
        raise ValueError('not CPython 2.5 bytecode')
    r = w.Reader(data)
    r.take(8)
    root = r.obj()
    if not isinstance(root, w.Code) or r.p != len(data):
        raise ValueError('unexpected compiled record framing')
    out = defaultdict(list)
    for q, c in w.walk(root):
        if c.flags & 1 and not c.name.startswith(b'<'):
            out[q].append(c)
    return out


def parse(w, src):
    text = src.decode('latin-1').replace('\r\n', '\n').replace('\r', '\n')
    if not text.endswith('\n'):
        text += '\n'
    root = w.DRV.parse_string(text)
    scopes = defaultdict(list)

    def visit(n, parent):
        sym = w.SYMN.get(n.type)
        if sym in ('funcdef', 'classdef'):
            q = parent + '.' + n.children[1].value if parent else n.children[1].value
            if sym == 'funcdef':
                scopes[q].append(n)
            visit(n.children[-1], q)
        else:
            for child in n.children:
                visit(child, parent)
    visit(root, '')
    return scopes, text


def value(n):
    return getattr(n, 'value', None)


def name(n):
    s = n.value
    if s.startswith('__') and not s.endswith('__'):
        raise Unsupported('private-name-mangling')
    return s


class SourceTrace:
    def __init__(self, w):
        self.w = w
        self.trace = []
        self.sites = []

    def emit(self, n, *t):
        self.trace.append((t, n.get_lineno()))

    def atom_pair(self, kind, a, b):
        t = self.w.token
        if (a.type in (t.NAME, t.STRING, t.NUMBER) and b.type in (t.NAME, t.STRING, t.NUMBER)
                and a.value != b.value and '\n' not in a.value + b.value):
            self.sites.append((kind, (a.lineno, a.column, a.column + len(a.value)),
                                     (b.lineno, b.column, b.column + len(b.value))))

    def expr(self, n):
        t = self.w.token
        sym = self.w.SYMN.get(n.type)
        cs = n.children
        if n.type == t.NAME:
            if name(n) == 'None':
                self.emit(n, *const(None))
            else:
                self.emit(n, 'read', n.value)
        elif n.type == t.NUMBER:
            v = self.w.num(n.value)
            if v is None:
                raise Unsupported('numeric-literal')
            self.emit(n, *const(v))
        elif n.type == t.STRING:
            # Literal decoding restricted to ASCII and reviewed Python-2 escapes; no source codecs.
            s = n.value
            if not s.isascii() or re.search(r'\\(?:N|[89])', s):
                raise Unsupported('literal-encoding')
            pre = re.match('[A-Za-z]*', s)[0].lower()
            if pre not in ('', 'u', 'r'):
                raise Unsupported('literal-prefix')
            v = self.w.lit(s)
            self.emit(n, *const(v if pre == 'u' else v.encode('latin-1')))
        elif sym == 'atom' and len(cs) == 3 and value(cs[0]) == '(' and value(cs[-1]) == ')':
            self.expr(cs[1])
        elif sym == 'power':
            self.expr(cs[0])
            i = 1
            while i < len(cs):
                if value(cs[i]) == '**' and i + 2 == len(cs):
                    self.expr(cs[i + 1]); self.emit(cs[i], 'binary', '**')
                    if i == 1:
                        self.atom_pair('swap-noncommutative-operands', cs[0], cs[i + 1])
                    break
                self.trailer(cs[i]); i += 1
        elif sym in ('arith_expr', 'term', 'shift_expr', 'and_expr', 'xor_expr', 'expr', 'comparison'):
            if sym == 'comparison' and len(cs) != 3:
                raise Unsupported('chained-comparison')
            self.expr(cs[0])
            for i in range(1, len(cs), 2):
                op = ' '.join(x.value for x in cs[i].leaves())
                if op == '<>':
                    op = '!='
                if op not in BIN.values() and op not in CMP:
                    raise Unsupported('operator')
                self.expr(cs[i + 1]); self.emit(cs[i], 'compare' if op in CMP else 'binary', op)
                if i == 1 and op in ('-', '/', '//', '%', '<<', '>>', '<', '<=', '>', '>=', 'in', 'not in'):
                    self.atom_pair('swap-noncommutative-operands', cs[0], cs[i + 1])
        elif sym in ('factor', 'not_test') and len(cs) == 2 and value(cs[0]) in UNARY.values():
            numeric = self.w.num(cs[1].value) if value(cs[0]) == '-' and cs[1].type == t.NUMBER else None
            if numeric is not None:
                # Project a signed numeric literal as one typed constant, as in the pinned records.
                self.emit(cs[0], *const(-numeric))
            else:
                self.expr(cs[1]); self.emit(cs[0], 'unary', cs[0].value)
        else:
            raise Unsupported('expr-' + (sym or 'other-leaf'))

    def trailer(self, n):
        if self.w.SYMN.get(n.type) != 'trailer':
            raise Unsupported('nontrailer')
        cs = n.children
        if value(cs[0]) == '.':
            self.emit(cs[1], 'attr-read', name(cs[1]))
        elif value(cs[0]) == '(':
            args = []
            if len(cs) == 3:
                body = cs[1]
                args = ([a for a in body.children if a.type != self.w.token.COMMA]
                        if self.w.SYMN.get(body.type) == 'arglist' else [body])
            for a in args:
                self.expr(a)
            for a, b in zip(args, args[1:]):
                self.atom_pair('swap-positional-arguments', a, b)
            self.emit(cs[0], 'positional-call', len(args))
        elif value(cs[0]) == '[' and len(cs) == 3:
            self.expr(cs[1]); self.emit(cs[0], 'subscript')
        else:
            raise Unsupported('trailer')

    def statement(self, n):
        w, cs = self.w, n.children
        sym = w.SYMN.get(n.type)
        if value(n) == 'pass':
            return 'pass'
        if value(n) == 'return' or sym == 'return_stmt':
            if len(cs) == 2:
                self.expr(cs[1])
            else:
                self.emit(n, *const(None))
            self.emit(n, 'return'); return 'return'
        if sym == 'expr_stmt':
            if len(cs) != 3 or value(cs[1]) != '=':
                raise Unsupported('non-simple-assignment')
            dst = cs[0]
            self.expr(cs[2])
            if dst.type == w.token.NAME:
                self.emit(dst, 'store', name(dst)); return 'name-assignment'
            if w.SYMN.get(dst.type) == 'power':
                parts = dst.children
                last = parts[-1]
                if w.SYMN.get(last.type) == 'trailer' and value(last.children[0]) == '.':
                    self.expr(parts[0])
                    for tr in parts[1:-1]:
                        self.trailer(tr)
                    field = last.children[1]; self.emit(field, 'attr-store', name(field)); return 'attr-assignment'
            raise Unsupported('assignment-target')
        # Standalone name/string/number and other non-call expressions can be optimized away.
        if sym != 'power' or not cs[-1].children or value(cs[-1].children[0]) != '(':
            raise Unsupported('non-call-expression-statement')
        self.expr(n); self.emit(n, 'discard'); return 'call'

    def function(self, fn):
        w, suite = self.w, fn.children[-1]
        statements = ([suite] if w.SYMN.get(suite.type) == 'simple_stmt' else
                      [n for n in suite.children if n.type not in (w.token.NEWLINE, w.token.INDENT, w.token.DEDENT)])
        last = ''
        for i, st in enumerate(statements):
            if w.SYMN.get(st.type) != 'simple_stmt' or len(st.children) != 2:
                raise Unsupported('suite-' + (w.SYMN.get(st.type) or 'multi-statement'))
            n = st.children[0]
            if i == 0 and n.type == w.token.STRING:
                continue  # docstring metadata excluded, not a runtime statement event here
            if last == 'return':
                raise Unsupported('unreachable-tail')
            last = self.statement(n)
        if last != 'return':
            self.emit(fn, *const(None)); self.emit(fn, 'return')
        return self.trace


def store_projection(w, fn, c):
    """Compare lexical name-write order with physical instruction order (not a trace of execution).

    Restrict possible sources of local bindings before interpreting any lhs. Nested scopes,
    comprehensions, import/exec/try/with, unpack and chained assignments are not adjudicated.
    An ordinary expression/call may affect arbitrary state at runtime: not checked here.
    """
    src, sites = [], []
    body = fn.children[-1]
    blocked = {'funcdef', 'classdef', 'decorated', 'lambdef', 'old_lambdef', 'comp_for', 'old_comp_for',
               'try_stmt', 'with_stmt', 'exec_stmt', 'import_name', 'import_from', 'global_stmt',
               'del_stmt', 'yield_stmt', 'yield_expr', 'namedexpr_test'}
    expr_symbols = {'power', 'atom', 'comparison', 'arith_expr', 'term', 'factor', 'not_test', 'and_test',
                    'or_test', 'and_expr', 'xor_expr', 'expr', 'shift_expr', 'test', 'testlist_star_expr'}

    def target(n):
        if n.type == w.token.NAME:
            src.append((('store', name(n)), n.get_lineno())); return
        if w.SYMN.get(n.type) == 'power':
            end = n.children[-1]
            if w.SYMN.get(end.type) == 'trailer' and value(end.children[0]) in ('.', '['):
                return  # attribute/item assignment is not a write to a local binding
        raise Unsupported('complex-assignment-target')

    def simple(st):
        if len(st.children) != 2:
            raise Unsupported('semicolon-list')
        n = st.children[0]
        sym = w.SYMN.get(n.type)
        if sym == 'expr_stmt':
            cs = n.children
            if len(cs) != 3 or value(cs[1]) not in ('=', '+=', '-=', '*=', '/=', '//=', '%=', '**=',
                                                    '&=', '|=', '^=', '<<=', '>>='):
                raise Unsupported('assignment-form')
            target(cs[0])
            if (cs[0].type == w.token.NAME and value(cs[1]) == '=' and
                    n.get_lineno() == st.children[-1].lineno and not any(x.type == w.token.DOT for x in n.leaves())):
                return n.get_lineno(), cs[0].value
        elif not (sym in expr_symbols or sym in ('return_stmt', 'print_stmt', 'raise_stmt', 'assert_stmt') or
                  n.type in (w.token.NAME, w.token.NUMBER, w.token.STRING)):
            raise Unsupported('simple-' + (sym or 'other'))
        return None

    def visit(n):
        sym = w.SYMN.get(n.type)
        if sym == 'simple_stmt':
            return simple(n)
        if sym == 'suite':
            previous = None
            for child in n.children:
                if child.type in (w.token.NEWLINE, w.token.INDENT, w.token.DEDENT):
                    continue
                here = visit(child)
                if here and previous and previous[0] + 1 == here[0] and previous[1] != here[1]:
                    sites.append(('swap-adjacent-name-assignments', (previous[0],), (here[0],)))
                previous = here
        elif sym in ('if_stmt', 'while_stmt', 'for_stmt'):
            if sym == 'for_stmt':
                target(n.children[1])
            for child in n.children:
                if w.SYMN.get(child.type) in ('simple_stmt', 'suite'):
                    visit(child)
        else:
            raise Unsupported('suite-' + (sym or 'other'))
        return None

    try:
        for n in body.pre_order():
            sym = w.SYMN.get(n.type)
            if sym in blocked:
                raise Unsupported(sym)
        visit(body)
    except Unsupported as e:
        return dict(status='OUTSIDE_STORE_SUBSET', reason=str(e)), []
    bc = []
    off = 0
    for op, a in w.ops(c):
        if op == 125:
            bc.append((('store', c.varnames[a].decode('latin-1')), off))
        elif op in (90, 91, 97, 98, 126, 137):
            return dict(status='OUTSIDE_STORE_SUBSET', reason=f'non-fast-bind-or-delete-{op}'), []
        off += 1 if a is None else 3
    if not src and not bc:
        return dict(status='NO_LOCAL_STORES'), []
    mismatch = differ(src, bc)
    status = 'LOCAL_STORE_ORDER_DIFFERS' if mismatch else 'LOCAL_STORE_ORDER_AGREES'
    result = dict(status=status, source_stores=len(src), compiled_stores=len(bc))
    if mismatch:
        result['first_difference'] = mismatch
    return result, [] if mismatch else sites


def differ(a, b):
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else None
        y = b[i] if i < len(b) else None
        if not x or not y or x[0] != y[0]:
            return dict(event_index=i, source_role=x[0][0] if x else None, source_line=x[1] if x else None,
                        compiled_role=y[0][0] if y else None, co_code_offset=y[1] if y else None)
    return None


def compare(w, scopes, codes, want_sites=False):
    rows, sites = [], []
    for q in sorted(scopes.keys() | codes.keys()):
        fns, cs = scopes.get(q, []), codes.get(q, [])
        r = dict(scope=q); rows.append(r)
        if len(fns) != 1 or len(cs) != 1:
            r.update(status='UNPAIRED_OR_REDEFINED', source_occurrences=len(fns), pyc_occurrences=len(cs)); continue
        fn, c = fns[0], cs[0]
        r.update(source_line=fn.get_lineno(), compiled_first_line=c.firstlineno)
        r['local_store_projection'], swaps = store_projection(w, fn, c)
        if want_sites:
            sites.extend((q, *s) for s in swaps)
        st = SourceTrace(w)
        try:
            a = st.function(fn)
        except Unsupported as e:
            r.update(status='OUTSIDE_SOURCE_SUBSET', reason=str(e)); continue
        try:
            b = byte_trace(w, c)
        except Unsupported as e:
            r.update(status='OUTSIDE_BYTECODE_SUBSET', reason=str(e)); continue
        d = differ(a, b)
        r.update(status='ORDER_DIFFERS' if d else 'PROJECTION_AGREES', source_events=len(a),
                 compiled_events=len(b), co_code_bytes=len(c.code))
        if d:
            r['first_difference'] = d
        elif want_sites:
            sites.extend((q, *site) for site in st.sites)
    return rows, sites


def swap(text, a, b):
    lines = text.split('\n')
    if len(a) == 1:
        i, j = a[0] - 1, b[0] - 1
        lines[i], lines[j] = lines[j], lines[i]
        return '\n'.join(lines)
    starts = [0]
    for s in lines:
        starts.append(starts[-1] + len(s) + 1)
    ai, aj = starts[a[0]-1] + a[1], starts[a[0]-1] + a[2]
    bi, bj = starts[b[0]-1] + b[1], starts[b[0]-1] + b[2]
    if not 0 <= ai < aj <= bi < bj <= len(text):
        raise ValueError('invalid mutation spans')
    return text[:ai] + text[bi:bj] + text[aj:bi] + text[ai:aj] + text[bj:]


def controls(w, path, src, pyc, codes, sites, text, counts, positive):
    output = []
    used = set()
    pfeat = None
    for q, kind, a, b in sorted(sites, key=lambda s: (s[2], s[3], s[0], s[1])):
        if kind in used or counts[kind] >= CONTROL_LIMIT:
            continue
        if pfeat is None:
            pfeat = w.pyc_features(pyc)
            before = w.compare(pfeat, w.src_features(src))['verdict']
            if not before.startswith('CONSISTENT_'):
                break
        mutated = swap(text, a, b).encode('latin-1')
        if mutated == text.encode('latin-1'):
            raise ValueError('ineffective control')
        changed, _ = parse(w, mutated)
        rows, _ = compare(w, {q: changed[q]}, {q: codes[q]})
        both = rows[0]
        local = kind == 'swap-adjacent-name-assignments'
        r = both['local_store_projection'] if local else both
        older = w.compare(pfeat, w.src_features(mutated))['verdict']
        output.append(dict(pyc=path, scope=q, kind=kind, source_spans=[a, b],
                           mutated_source_sha256_lf=sha(mutated), w0_before=before, w0_after=older,
                           ordered_before='LOCAL_STORE_ORDER_AGREES' if local else 'PROJECTION_AGREES', ordered_after=r['status'],
                           first_difference=r.get('first_difference'), whole_scope_after=both['status'],
                           local_store_after=both['local_store_projection']['status']))
        if kind == 'swap-positional-arguments' and not positive:
            # Harmless grouping edit at the same real argument site, reparsed through both paths.
            line, left, right = a
            lines = text.split('\n'); s = lines[line - 1]
            lines[line - 1] = s[:left] + '(' + s[left:right] + ')' + s[right:]
            grouped = '\n'.join(lines).encode('latin-1')
            changed, _ = parse(w, grouped)
            rs, _ = compare(w, {q: changed[q]}, {q: codes[q]})
            positive.append(dict(pyc=path, scope=q, kind='group-one-positional-argument', source_span=a,
                                 mutated_source_sha256_lf=sha(grouped), w0_before=before,
                                 w0_after=w.compare(pfeat, w.src_features(grouped))['verdict'],
                                 ordered_before='PROJECTION_AGREES', ordered_after=rs[0]['status']))
        used.add(kind); counts[kind] += 1
    return output


def tally(modules):
    return dict(modules=len(modules), scopes=dict(sorted(Counter(r['status'] for m in modules for r in m['scopes']).items())),
                compiled_named_function_records=sum(m['compiled_named_function_records'] for m in modules),
                compiled_named_function_bytes=sum(m['compiled_named_function_bytes'] for m in modules),
                modules_with_compared_scope=sum(any('co_code_bytes' in r for r in m['scopes']) for m in modules),
                modules_with_order_difference=sum(any(r['status'] == 'ORDER_DIFFERS' for r in m['scopes']) for m in modules),
                compared_co_code_bytes=sum(r.get('co_code_bytes', 0) for m in modules for r in m['scopes']),
                compared_compiled_events=sum(r.get('compiled_events', 0) for m in modules for r in m['scopes']),
                local_store_scopes=dict(sorted(Counter(r.get('local_store_projection', r)['status'] for m in modules for r in m['scopes']).items())),
                compared_store_events=sum(r.get('local_store_projection', {}).get('compiled_stores', 0) for m in modules for r in m['scopes']),
                modules_with_store_difference=sum(any(r.get('local_store_projection', {}).get('status') == 'LOCAL_STORE_ORDER_DIFFERS'
                                                      for r in m['scopes']) for m in modules))


def run(repo):
    folder = repo / W0
    tool = folder / 'PythonO_inventory.py'
    pinned(tool, PARSER_HASH)
    w = SimpleNamespace(**runpy.run_path(str(tool)))  # vetted analysis tool, not a supplied game script
    selected = list(csv.DictReader(pinned(folder / 'source-selection.tsv', SELECT_HASH).decode('utf-8').splitlines(), delimiter='\t'))
    excluded = [r['pyc_relative_to_dev_res'] for r in selected if PurePosixPath(r['pyc_relative_to_dev_res']).stem.lower() == 'keys']
    tables = {rev: tree(repo, rev) for rev in sorted({REV, OLD} | {r['source_revision'] for r in selected})}
    pairs, ids = [], set()
    for r in selected:
        path = r['pyc_relative_to_dev_res']
        if path in excluded:
            continue
        sid, pid = tables[r['source_revision']][path[:-1]], tables[REV][path]
        if sid != r['source_blob']:
            raise ValueError('selection does not resolve at source revision')
        old = tables[OLD].get(path[:-1]); pairs.append((path, r, sid, pid, old))
        ids.update((sid, pid))
        if old:
            ids.add(old)
    data = blobs(repo, ids)
    main, earlier, tests, counts, positive = [], [], [], Counter(), []
    for path, r, sid, pid, old in sorted(pairs, key=lambda x: x[0]):
        pyc, src = data[pid], data[sid]
        if sha(pyc) != r['pyc_sha256'] or sha(src) != r['source_sha256']:
            raise ValueError('raw blob digest mismatch')
        codes = decode(w, pyc)
        meta = dict(pyc=path, pyc_blob=pid, compiled_named_function_records=sum(map(len, codes.values())),
                    compiled_named_function_bytes=sum(len(c.code) for family in codes.values() for c in family))
        scopes, text = parse(w, src)
        rows, sites = compare(w, scopes, codes, want_sites=True)
        main.append(dict(**meta, source_blob=sid, selected_revision=r['source_revision'],
                         w0=r['static_comparison'], scopes=rows))
        if r['static_comparison'].startswith('CONSISTENT_'):
            tests.extend(controls(w, path, src, pyc, codes, sites, text, counts, positive))
        if old and old != sid:
            s, _ = parse(w, data[old]); rows, _ = compare(w, s, codes)
            verdict = w.compare(w.pyc_features(pyc), w.src_features(data[old]))['verdict']
            earlier.append(dict(**meta, source_blob=old, w0=verdict, scopes=rows))
    summary = {}
    for kind in sorted(counts):
        rs = [t for t in tests if t['kind'] == kind]
        summary[kind] = dict(challenges=len(rs), w0_consistent=sum(t['w0_after'].startswith('CONSISTENT_') for t in rs),
                             ordered_differences=sum(t['ordered_after'] in ('ORDER_DIFFERS', 'LOCAL_STORE_ORDER_DIFFERS') for t in rs))
    return dict(format_version=1, bytecode_equivalence='NOT_TESTED', behavioral_equivalence='NOT_TESTED',
                revision=REV, earlier_revision=OLD, w0_parser_sha256=PARSER_HASH,
                selection_tsv_sha256=SELECT_HASH, manifest_rows=len(selected), excluded_paths=excluded,
                coordinate_system='source spans: 1-based LF line, 0-based half-open columns; co_code_offset: byte offset within named code object',
                selected_summary=tally(main), historical_summary=tally(earlier), control_counts=dict(sorted(counts.items())),
                control_outcomes=summary, controls=tests, positive_controls=positive,
                selected=main, earlier_different_source_blobs=earlier)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    evidence = run(args.repo.resolve())
    args.output.write_text(json.dumps(evidence, sort_keys=True, separators=(',', ':')) + '\n', encoding='ascii')
    print(json.dumps({k: evidence[k] for k in ('selected_summary', 'historical_summary', 'control_counts')}, sort_keys=True))
