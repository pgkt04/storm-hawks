"""Read pinned 32-bit CPython 2.5 records as data; do not import or compile inputs."""
import argparse
import codecs
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from hashlib import sha256
import json
from pathlib import Path
import re
import struct
import warnings

with warnings.catch_warnings():
    warnings.simplefilter('ignore', DeprecationWarning)
    from lib2to3 import pygram, pytree
    from lib2to3.pgen2 import driver, token

PARSER = driver.Driver(pygram.python_grammar, convert=pytree.convert)
G = pygram.python_symbols
TEXT = ('str', 'unicode')
W1 = Path('runs/sho-wave1-913311e')
MANIFEST = '00765d52e724c65ef68db7978eb17edec2fe0284d9f715607132a0a0bd804a2f'
CORRECTION = '29434297de8acfb1bdb863220ade859cd968a4ac118f2db967e1d6460b3a8e36'


def digest(data):
    return sha256(data).hexdigest()


@dataclass(frozen=True)
class Scalar:
    type: str
    value: object


@dataclass
class Code:
    offset: int
    flags: int
    instructions: bytes
    consts: tuple
    names: tuple
    locals: tuple
    name: str
    line: int

    def kind(self):
        if self.name == '<module>':
            return 'module'
        if self.name.startswith('<'):
            return 'anonymous'
        return 'function' if self.flags & 1 else 'class'


def require(test, reason):
    if not test:
        raise ValueError(reason)


class Records:
    """Minimal bounded subset of the 2.5 wire format. Offsets include the file header."""
    def __init__(self, data):
        self.data = data
        self.pos = 0
        self.refs = []
        self.objects = 0
        self.tags = Counter()

    def read(self):
        require(self.take(4) == b'\xb3\xf2\r\n', 'not 2.5')
        self.take(4)
        root = self.object()
        require(self.pos == len(self.data), 'trailing data')
        require(isinstance(root, Code) and root.kind() == 'module', 'expected module')
        return root

    def take(self, n):
        require(0 <= n <= len(self.data) - self.pos, 'invalid length')
        start = self.pos
        self.pos += n
        return self.data[start:self.pos]

    def integer(self):
        return int.from_bytes(self.take(4), 'little', signed=True)

    def object(self, depth=0):
        self.objects += 1
        require(depth < 80 and self.objects <= 500000, 'record budget')
        offset = self.pos
        tag = chr(self.take(1)[0])
        self.tags[tag] += 1
        if tag == 'N':
            return None
        if tag in ('F', 'T'):
            return Scalar('bool', tag == 'T')
        if tag == 'i':
            return Scalar('int', self.integer())
        if tag == 'l':
            n = self.integer()
            require(abs(n) <= 512, 'long budget')
            value = 0
            for k in range(abs(n)):
                digit = int.from_bytes(self.take(2), 'little')
                require(digit < 32768 and (digit or k+1 < abs(n)), 'bad long')
                value |= digit << (k * 15)
            return Scalar('long', value if n >= 0 else -value)
        if tag == 'g':
            return Scalar('float', self.take(8))
        if tag in ('s', 't', 'u'):
            value = self.take(self.integer())
            if tag == 'u':
                return Scalar('unicode', value.decode('utf-8'))
            item = Scalar('str', value)
            if tag == 't':
                self.refs.append(item)
            return item
        if tag == 'R':
            index = self.integer()
            require(0 <= index < len(self.refs), 'bad ref')
            return self.refs[index]
        if tag == '(':
            n = self.integer()
            require(0 <= n <= len(self.data) - self.pos, 'tuple count')
            return tuple(self.object(depth+1) for _ in range(n))
        if tag == 'c':
            self.take(12)  # argcount, locals, stack
            flags = self.integer()
            code, consts, names, locals_, free, cells, filename, name = (
                self.object(depth+1) for _ in range(8))
            line = self.integer()
            lnotab = self.object(depth+1)
            require(all(isinstance(v, tuple) for v in (consts, names, locals_, free, cells)), 'code lists')
            require(all(isinstance(v, Scalar) and v.type == 'str'
                        for v in (code, filename, name, lnotab, *names, *locals_)), 'code strings')
            return Code(offset, flags, code.value, consts, tuple(n.value for n in names),
                        tuple(n.value for n in locals_), name.value.decode('ascii'), line)
        raise ValueError(f'unsupported tag {tag!r} at {offset}')


@dataclass
class Target:
    code: Code
    path: tuple
    pool: dict = field(default_factory=lambda: defaultdict(list))

    def doc_slot(self):
        c = self.code
        if c.kind() == 'function':
            require(c.consts and (c.consts[0] is None or (
                isinstance(c.consts[0], Scalar) and c.consts[0].type in TEXT)), 'function first slot')
            return 0 if c.consts[0] is not None else None
        # Only the fixed class/module prologue qualifies, never an arbitrary later store.
        start = 0
        if c.kind() == 'class':
            require(c.instructions[:6] == b'e\x00\x00Z\x01\x00'
                    and c.names[:2] == (b'__name__', b'__module__'), 'class prologue')
            start = 6
        code = c.instructions[start:start+6]
        if len(code) == 6 and code[0] == 100 and code[3] == 90:
            const, name = int.from_bytes(code[1:3], 'little'), int.from_bytes(code[4:6], 'little')
            require(name < len(c.names) and const < len(c.consts), 'prologue indices')
            value = c.consts[const]
            if c.names[name] == b'__doc__' and isinstance(value, Scalar) and value.type in TEXT:
                return const
        return None


def targets(root):
    scopes = defaultdict(list)

    def visit(value, names, path, owner):
        if isinstance(value, Code):
            if value.kind() != 'anonymous':
                if path:
                    names = names + (value.name,)
                owner = Target(value, path)
                scopes[names].append(owner)
            value = value.consts
        if isinstance(value, tuple):
            for i, child in enumerate(value):
                visit(child, names, path + (i,), owner)
        elif isinstance(value, Scalar):
            owner.pool[value].append(path)

    visit(root, (), (), None)
    return scopes


def decode_string(text):
    match = re.match(r"(?i)(u?r?|ru)(\"\"\"|'''|\"|')", text)
    require(match, 'unsupported string syntax')
    prefix, quote = match.groups()
    body = text[match.end():-len(quote)].encode('ascii')
    prefix = prefix.lower()
    if prefix == 'u':
        return Scalar('unicode', body.decode('unicode_escape'))
    require(prefix in ('', 'r'), 'unsupported unicode raw literal')
    return Scalar('str', body if prefix else codecs.escape_decode(body)[0])


def number(text):
    if re.fullmatch(r'-?(?:0|[1-9][0-9]*)[lL]?', text):
        n = int(text.rstrip('lL'))
        kind = 'long' if text.endswith(('l', 'L')) or not -(1<<31) <= n < 1<<31 else 'int'
        return Scalar(kind, n)
    require(re.fullmatch(r'-?(?:[0-9]+\.[0-9]*|\.[0-9]+|[0-9]+[eE][+-]?[0-9]+)(?:[eE][+-]?[0-9]+)?', text), 'unsupported number')
    return Scalar('float', struct.pack('<d', float(text)))


@dataclass
class Literal:
    full: Scalar
    line: int
    start: int
    end: int
    discarded: bool


@dataclass
class Source:
    kind: str
    line: int
    literals: list = field(default_factory=list)
    doc: Literal | None = None
    prefix: list = field(default_factory=list)


def sources(data):
    require(data.isascii() and b'\r' not in data and b'from __future__' not in data, 'need ASCII LF default language')
    root = PARSER.parse_string(data.decode('ascii') + '\n')
    offsets = [0] + [m.end() for m in re.finditer(b'\n', data)]
    scopes = defaultdict(list)

    def scope(body, names, kind, line):
        source = Source(kind, line)
        scopes[names].append(source)
        if body.type == G.simple_stmt:
            first = body
        else:
            first = next((x for x in body.children if x.type not in (token.NEWLINE, token.INDENT)), None)
        doc = None
        if first and first.type == G.simple_stmt:
            doc = first.children[0]
            while doc.type == G.atom and doc.children[0].type == token.LPAR and len(doc.children) == 3:
                doc = doc.children[1]

        def walk(node):
            if node.type in (G.funcdef, G.classdef):
                # Default expressions and bases belong to the defining scope.
                for child in node.children[:-1]:
                    walk(child)
                scope(node.children[-1], names + (node.children[1].value,),
                      'function' if node.type == G.funcdef else 'class', node.get_lineno())
            elif node.type in (token.STRING, token.NUMBER):
                start = offsets[node.lineno-1] + node.column
                end = start + len(node.value)
                require(data[start:end] == node.value.encode('ascii'), 'token offsets')
                if node.type == token.STRING:
                    require(not (node.parent.type == G.atom and all(
                        child.type == token.STRING for child in node.parent.children)), 'implicit concatenation')
                    full = decode_string(node.value)
                else:
                    sign = ''
                    if node.parent.type == G.factor and node.parent.children[0].type == token.MINUS:
                        minus = node.parent.children[0]
                        start = offsets[minus.lineno-1] + minus.column
                        sign = '-'
                    full = number(sign + node.value)
                standalone = node.parent.type == G.simple_stmt and len(node.parent.children) == 2
                literal = Literal(full, node.lineno, start, end, standalone and node is not doc)
                if node is doc and node.type == token.STRING:
                    source.doc = literal
                source.literals.append(literal)
            else:
                for child in node.children:
                    walk(child)
        walk(body)
        # Only an uninterrupted initial series of simple scalar stores/returns
        # can carry positional evidence beyond the docstring slot.
        statements = [body] if body.type == G.simple_stmt else body.children
        for stmt in statements:
            if stmt.type in (token.NEWLINE, token.INDENT):
                continue
            if stmt.type != G.simple_stmt or len(stmt.children) != 2:
                break
            item = stmt.children[0]
            if stmt is first and source.doc:
                continue
            if (item.type == G.expr_stmt and len(item.children) == 3 and
                    item.children[0].type == token.NAME and item.children[1].type == token.EQUAL):
                lhs = item.children[0].value.encode('ascii')
            elif item.type == G.return_stmt and len(item.children) == 2:
                lhs = None
            else:
                break
            rhs = item.children[-1]
            if rhs.type == G.factor and rhs.children[0].type == token.MINUS:
                rhs = rhs.children[1]
            if rhs.type not in (token.NUMBER, token.STRING):
                break
            source.prefix.append((offsets[rhs.lineno-1] + rhs.column + len(rhs.value), lhs))
            if lhs is None:
                break

    scope(root, (), 'module', 1)
    return scopes


def inputs(repo):
    export = repo / W1 / 'output/SourceSelect/export'
    raw = (export / 'manifest.json').read_bytes()
    require(digest(raw) == MANIFEST, 'unrecognized W1 manifest')
    for row in json.loads(raw)['modules']:
        require(row['pyc']['path'].startswith('Storm Hawks Sky Race/dev/res/entities/') and
                row['pyc']['path'].endswith('.pyc') and row['export'].endswith('.py.txt'), 'non-script input')
        text = (export / row['export']).read_bytes()
        pyc = (repo / row['pyc']['path']).read_bytes()
        require(digest(text) == row['source']['sha256'] and digest(pyc) == row['pyc']['sha256'], 'input hash')
        yield row, text, pyc, row['export']
        if row['classification'] == 'unverified':
            corrected = repo / W1 / 'derived/script/CharacterModel.py.txt'
            candidate = corrected.read_bytes()
            require(digest(candidate) == CORRECTION, 'unrecognized derivative')
            yield row, candidate, pyc, corrected.relative_to(repo / W1).as_posix()


def anchors(source, target, doc):
    """Return source token end -> (constant index, instruction offset). Stop at first gap."""
    if (doc is None) != (source.doc is None):
        return {}
    c = target.code
    pos = 6 if c.kind() == 'class' else 0
    if doc is not None and c.kind() != 'function':
        pos += 6
    slots = {}
    for end, lhs in source.prefix:
        chunk = c.instructions[pos:pos+6]
        if len(chunk) < 4 or chunk[0] != 100:
            break
        index = int.from_bytes(chunk[1:3], 'little')
        require(index < len(c.consts), 'LOAD_CONST index')
        if not isinstance(c.consts[index], Scalar):
            break
        if lhs is None:
            if chunk[3] != 83 or pos+4 != len(c.instructions):
                break
        else:
            if len(chunk) != 6 or chunk[3] not in (90, 125):
                break
            names = c.names if chunk[3] == 90 else c.locals
            name = int.from_bytes(chunk[4:6], 'little')
            require(name < len(names), 'store index')
            if names[name] != lhs:
                break
        slots[end] = (index, pos)
        pos += 6
    return slots


def value_bytes(s):
    if s.type in ('str', 'float'):
        return s.value
    if s.type == 'unicode':
        return s.value.encode('utf-8')
    return str(s.value).encode('ascii')


def describe(s):
    b = value_bytes(s)
    return dict(type=s.type, bytes=len(b), sha256=digest(b))


def render(s):
    """ASCII spelling of a single Python 2 token (or signed number)."""
    if s.type == 'str':
        if b'\n' not in s.value:
            return repr(s.value)[1:].encode('ascii')
        parts = ['"""']
        for b in s.value:
            if b in (34, 92):
                parts.append('\\' + chr(b))
            elif b in (9, 10) or 32 <= b < 127:
                parts.append(chr(b))
            else:
                parts.append(f'\\x{b:02x}')
        parts.append('"""')
        return ''.join(parts).encode('ascii')
    if s.type == 'unicode':
        return b'u' + ascii(s.value).encode('ascii')
    if s.type == 'float':
        return repr(struct.unpack('<d', s.value)[0]).encode('ascii')
    require(s.type in ('int', 'long'), 'unsupported replacement')
    return value_bytes(s) + (b'L' if s.type == 'long' else b'')


def same_content(a, b):
    # This deliberately *coercive* comparison only labels collisions, never agreement.
    if a.type in TEXT or b.type in TEXT:
        return (a.type in TEXT and b.type in TEXT and value_bytes(a).isascii() and
                value_bytes(a) == value_bytes(b))
    x = struct.unpack('<d', a.value)[0] if a.type == 'float' else a.value
    y = struct.unpack('<d', b.value)[0] if b.type == 'float' else b.value
    return x == y


def proposal(data, name, literal, target, index, offset, reason):
    old, new = literal.full, target.code.consts[index]
    before = data[literal.start:literal.end]
    after = render(new)
    x, y = value_bytes(old), value_bytes(new)
    diff = next((i for i, (a,b) in enumerate(zip(x, y)) if a != b), min(len(x), len(y)))
    p = dict(scope=name, kind=target.code.kind(), line=literal.line,
             span=[literal.start, literal.end], old_token_sha256=digest(before),
             new_token_sha256=digest(after), code_file_offset=target.code.offset,
             const_path=target.path + (index,), evidence=reason, old=describe(old), new=describe(new),
             value_first_difference=None if x == y else diff)
    if x != y:
        p['first_old_new'] = [x[diff] if diff < len(x) else None, y[diff] if diff < len(y) else None]
    if offset is not None:
        p['load_const_offset'] = offset
    return p, after



def import_level(t, scalar):
    """Require each reference to the integer -1 to occupy the import-level position."""
    if scalar != Scalar('int', -1) or any(len(p) != len(t.path)+1 for p in t.pool[scalar]):
        return False
    code, pos, found = t.code.instructions, 0, set()
    while pos < len(code):
        op = code[pos]
        if op == 143:  # EXTENDED_ARG
            return False
        if op == 100:
            index = int.from_bytes(code[pos+1:pos+3], 'little')
            require(index < len(t.code.consts), 'bad constant index')
            if t.code.consts[index] == scalar:
                if pos+9 > len(code) or code[pos+3] != 100 or code[pos+6] != 107:
                    return False
                found.add(t.path + (index,))
        pos += 1 if op < 90 else 3
    return pos == len(code) and found == set(t.pool[scalar])

def inspect(data, compiled):
    parsed = sources(data)
    require(parsed.keys() == compiled.keys(), 'unpaired names')
    changes, alerts, duplicates = [], [], []
    tally = Counter()
    for names, group in parsed.items():
        name = '.'.join(names) or '<module>'
        records = compiled[names]
        require(len(group) == len(records), 'scope multiplicity')
        if len(group) > 1:
            # No last-definition-wins join. Require both order and distinct line identities.
            lines = [s.line for s in group]
            require(len(set(lines)) == len(lines) and lines == [t.code.line for t in records],
                    'ambiguous redefinitions')
            duplicates.append(dict(scope=name, lines=lines, code_paths=[t.path for t in records]))
        for s, t in zip(group, records):
            require(s.kind == t.code.kind(), 'scope kind')
            tally['scopes'] += 1
            slot = t.doc_slot()
            if (s.doc is None) != (slot is None):
                alerts.append(dict(scope=name, line=s.line, code_path=t.path, reason='one_sided_doc'))
            prefix = anchors(s, t, slot)
            present = set()
            for lit in s.literals:
                x = lit.full
                present.add(x)
                tally['tokens_' + x.type] += 1
                if lit is s.doc:
                    if slot is None:
                        continue
                    tally['docs_' + s.kind] += 1
                    y = t.code.consts[slot]
                    if x == y:
                        tally['doc_exact'] += 1
                        continue
                    reason = 'function_const_0' if s.kind == 'function' else 'prologue_store_doc'
                    if x.type == y.type and x.value.split() == y.value.split():
                        tally['doc_whitespace'] += 1
                    if x.type != y.type:
                        tally['type_drift'] += 1
                    tally['doc_changed_' + s.kind] += 1
                    changes.append(proposal(data, name, lit, t, slot,
                                            {'class': 6, 'module': 0}.get(s.kind), reason))
                elif lit.end in prefix:
                    index, offset = prefix[lit.end]
                    y = t.code.consts[index]
                    tally['prefix_anchored'] += 1
                    if x == y:
                        tally['prefix_exact'] += 1
                    elif x.type != y.type and same_content(x, y) and y.type != 'bool':
                        tally['type_drift'] += 1
                        changes.append(proposal(data, name, lit, t, index, offset, 'typed_prefix'))
                        present.add(y)
                    else:
                        alerts.append(dict(scope=name, line=lit.line, reason='prefix_value_drift',
                                           source=describe(x), target=describe(y), const_path=t.path+(index,)))
                elif x in t.pool:
                    tally['pool_only_present'] += 1
                else:
                    tally['pool_only_absent'] += 1
                    other = [dict(type=v.type, paths=paths) for v,paths in t.pool.items()
                             if x.type != v.type and same_content(x, v)]
                    reason = ('non_doc_expression' if lit.discarded else
                              'unanchored_type_collision' if other else 'unanchored_absence')
                    alerts.append(dict(scope=name, line=lit.line, source=describe(x), code_path=t.path,
                                       reason=reason, other_types=other, span=[lit.start, lit.end]))
            # Includes compiler-created constants, e.g. class names and import tuples.
            # Target-only is not by itself evidence of a missing source token.
            for scalar, paths in t.pool.items():
                if scalar in present:
                    continue
                tally['target_only_distinct_per_scope_' + scalar.type] += 1
                if scalar.type not in TEXT:
                    if import_level(t, scalar):
                        tally['import_level_only'] += 1
                    else:
                        alerts.append(dict(scope=name, reason='unpaired_target_number',
                                           target=describe(scalar), const_paths=paths))
    changes.sort(key=lambda item: item[0]['span'][0])
    return tally, changes, alerts, duplicates


def rebuild(data, changes):
    start, out = 0, bytearray()
    for patch, replacement in changes:
        a,b = patch['span']
        require(start <= a < b <= len(data), 'overlap')
        require(digest(data[a:b]) == patch['old_token_sha256'] and
                digest(replacement) == patch['new_token_sha256'], 'token hash')
        out.extend(data[start:a])
        out.extend(replacement)
        start = b
    out.extend(data[start:])
    return bytes(out)


def analyze(data, root):
    compiled = targets(root)
    counts, changes, alerts, duplicates = inspect(data, compiled)
    after = data
    if changes:
        after = rebuild(data, changes)
        second, remaining, again, repeated = inspect(after, compiled)
        require(not remaining and repeated == duplicates, 'non-idempotent reconstruction')
        require(second['doc_exact'] == counts['doc_exact'] + sum(
            patch['evidence'] != 'typed_prefix' for patch, _ in changes), 'doc not recovered')
        require(second['prefix_exact'] == counts['prefix_exact'] + sum(
            patch['evidence'] == 'typed_prefix' for patch, _ in changes), 'type not recovered')
        require([a['reason'] for a in alerts] == [a['reason'] for a in again], 'alert change')
    counts.update(dict(rows=1, patches=len(changes), changed_rows=int(bool(changes)), alerts=len(alerts)))
    report = dict(counts=dict(counts), alerts=alerts, patches=[p for p,_ in changes],
                  redefinitions=duplicates, output_sha256=digest(after))
    return report, after


def run(repo, output, materialize):
    records, generated = [], []
    totals = {'selected': Counter(), 'archive_control': Counter()}
    for row, text, pyc, export in inputs(repo):
        original = row['export'] == export
        source = W1 / 'output/SourceSelect/export' / export if original else W1 / export
        selected = row['classification'] != 'unverified' or not original
        report, result = analyze(text, Records(pyc).read())
        report.update(source=source.as_posix(), source_sha256=digest(text),
                      pyc=row['pyc']['path'], pyc_sha256=digest(pyc), selected=selected)
        if report['patches']:
            report['relative_output'] = 'reconstructed/' + export
            if materialize:
                generated.append((report['relative_output'], result))
        totals['selected' if selected else 'archive_control'].update(report['counts'])
        records.append(report)
    ledger = dict(format='py-drift-1', source_manifest_sha256=MANIFEST,
                  span='zero-based half-open source bytes; lines start at 1',
                  recipe='Replace span by render(co_consts path) only from matching input SHA-256 pair; rerun with --materialize.',
                  scope='pinned game scripts only', equivalence='NOT_TESTED',
                  totals=totals, records=records)
    encoded = (json.dumps(ledger, sort_keys=True, indent=1) + '\n').encode('ascii')
    output.mkdir(parents=True, exist_ok=False)
    for relative, text in generated:
        dest = output / relative
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(text)
    (output / 'ledger.json').write_bytes(encoded)
    print(json.dumps(dict(ledger_sha256=digest(encoded), totals=totals), sort_keys=True))


def self_test():
    def rejects(action, result):
        try:
            action()
        except ValueError as err:
            require(str(err) == result, 'wrong rejection')
        else:
            raise AssertionError('unexpected acceptance')

    def module(values, instructions=b'', names=()):
        return Code(8, 64, instructions, values, names, (), '<module>', 1)

    def op(code, index):
        return bytes((code,)) + index.to_bytes(2, 'little')

    # Distinct type tags, even when host equality would collapse them.
    small = Records(b'i\x01\x00\x00\x00').object()
    big = Records(b'l\x01\x00\x00\x00\x01\x00').object()
    require(len({small, big, Records(b'T').object()}) == 3, 'tag collapse')
    pair = op(100, 0)+op(90, 0)+op(100, 1)+op(90, 1)
    root = module((big, small), pair, (b'x', b'y'))
    old = b'x = 1\ny = 1\n'
    report, fixed = analyze(old, root)
    require(fixed == b'x = 1L\ny = 1\n' and report['counts']['type_drift'] == 1,
            'direct type drift masked by a duplicate pool value')
    _, edits, _, _ = inspect(old, targets(root))
    rejects(lambda: rebuild(old.replace(b'1', b'2'), edits), 'token hash')
    # Same content, no direct evidence: do not substitute from a pool hit.
    report, fixed = analyze(b'f(1)', module((big,)))
    require(fixed == b'f(1)' and report['alerts'][0]['reason'] == 'unanchored_type_collision', 'pool guess')
    report, _ = analyze(b'x = 0.0', module((number('-0.0'),), pair[:6], (b'x',)))
    require(report['alerts'][0]['reason'] == 'prefix_value_drift' and not report['patches'], 'signed zero')
    # Directly stored __doc__ is not a source docstring expression.
    original = b'__doc__ = "x"'
    report, fixed = analyze(original, module((Scalar('str', b'y'),), pair[:6], (b'__doc__',)))
    require(fixed == original and report['alerts'][0]['reason'] == 'one_sided_doc', 'assignment mistaken for doc')
    original = b'"x"\n'
    report, fixed = analyze(original, module((Scalar('unicode', 'x'),), pair[:6], (b'__doc__',)))
    require(fixed == b"u'x'\n" and report['counts']['type_drift'] == 1, 'unicode doc')
    payload = Scalar('str', b'first\n\t"""\\\x00\xff')
    function = Code(32, 67, op(100, 1)+bytes([83]), (payload, big), (), (), 'f', 1)
    report, fixed = analyze(b'def f():\n    "first"\n    return 1', module((function,)))
    require(sources(fixed)[('f',)][0].doc.full == payload and fixed.endswith(b'return 1L') and
            report['patches'][0]['const_path'] == (0, 0), 'function slots')
    rejects(lambda: analyze(b'def f(): pass\ndef f(): pass', module((function, function))), 'ambiguous redefinitions')
    rejects(lambda: Records(b'\0'*16).read(), 'not 2.5')
    rejects(lambda: Records(b's\xff\xff\xff\xff').object(), 'invalid length')
    rejects(lambda: Records(b'R\x00\x00\x00\x00').object(), 'bad ref')
    print('Synthetic drift and refusal controls passed; compiler not used.')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--self-test', action='store_true')
    p.add_argument('--repo', type=Path)
    p.add_argument('--output', type=Path, help='new directory')
    p.add_argument('--materialize', action='store_true', help='write separate changed-only inert .py.txt files')
    args = p.parse_args()
    if args.self_test:
        if args.repo or args.output or args.materialize:
            p.error('--self-test must be used alone')
        self_test()
    else:
        if args.repo is None or args.output is None:
            p.error('require --repo and --output')
        run(args.repo, args.output, args.materialize)


if __name__ == '__main__':
    main()
