"""Inventory the two archived CharacterModel bytecode generations as inert data.

No Python code object creation, import of game modules or source compilation.
Run with python -I -B character_delta.py REPO OUT. See result.md for scope.
"""
import argparse
import difflib
import hashlib
import io
import json
import os
from pathlib import Path
import struct
import subprocess
import tokenize
from dataclasses import dataclass


BASE = 'Storm Hawks Sky Race/dev/res/entities/client/Bitcasters/CharacterModel.py'
OLD = '7fdeec9101628ed7d3707bfc28f17f817704d607'
SELECTED = '8c50cf4b7f66793f8f9cbabc1172538b0a606980'
NEW = '913311e027f30ba27b887cb5a66569b8ffe7329d'
PINS = {
    'old': (OLD, BASE + 'c', '4da916ddd5c53039318d487bf13255cd580f0068f494a5dafd11a1101a5f4339'),
    'new': (NEW, BASE + 'c', 'ad5b0f86ec29df6f536571a4c9f63f026d1a2055642b759823f3f86e7a2ba128'),
    'source': (SELECTED, BASE, 'a514198b6c7409131443aa4d0566ee9ab07581310b07913e733c862deea84b57'),
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def inputs(repo):
    def git(*args):
        return subprocess.run(['git', '--no-optional-locks', '--no-replace-objects', '-C', repo, *args],
                              env={**os.environ, 'GIT_NO_LAZY_FETCH': '1'}, check=True,
                              stdout=subprocess.PIPE, timeout=15).stdout
    raw, identities = {}, {}
    for key, (rev, path, digest) in PINS.items():
        obj = git('rev-parse', '--verify', rev + ':' + path).decode('ascii').strip()
        data = git('cat-file', 'blob', obj)
        require(sha(data) == digest, 'input mismatch: ' + key)
        identities[key] = dict(path=path, revision=rev, blob=obj, sha256=digest, size=len(data))
        raw[key] = data
    require(git('rev-parse', '--verify', OLD + ':' + BASE).decode('ascii').strip() ==
            identities['source']['blob'], 'different source at old revision')
    return raw, identities


@dataclass
class Record:
    offset: int
    argc: int
    nlocals: int
    stack: int
    flags: int
    start: int
    code: bytes
    consts: tuple
    names: tuple
    locals: tuple
    free: tuple
    cells: tuple
    filename: bytes
    name: bytes
    firstline: int
    lines: bytes


class Reader:
    """Only the Python 2.5 record tags used here. Never deserialize into executable objects."""
    def __init__(self, data):
        self.data, self.pos, self.refs = data, 0, []

    def take(self, count):
        start = self.pos
        require(0 <= count <= len(self.data) - start, f'length at {start}')
        self.pos += count
        return self.data[start:self.pos]

    def number(self):
        return struct.unpack('<i', self.take(4))[0]

    def item(self, depth=0):
        at = self.pos
        require(depth < 48, 'nesting')
        tag = self.take(1)
        if tag == b'N':
            return None
        if tag == b'i':
            return self.number()
        if tag == b'g':
            return struct.unpack('<d', self.take(8))[0]
        if tag in (b't', b's'):
            value = self.take(self.number())
            if tag == b't':
                self.refs.append(value)
            return value
        if tag == b'R':
            index = self.number()
            require(0 <= index < len(self.refs), f'intern index at {at}')
            return self.refs[index]
        if tag == b'(':
            n = self.number()
            require(0 <= n <= len(self.data) - self.pos, 'tuple length')
            return tuple(self.item(depth + 1) for _ in range(n))
        if tag == b'c':
            head = [self.number() for _ in range(4)]
            code = self.item(depth + 1)
            require(isinstance(code, bytes), 'not co_code')
            start = self.pos - len(code)
            require(self.data[start - 5:start] == b's' + struct.pack('<i', len(code)), 'code extent')
            fields = [self.item(depth + 1) for _ in range(7)]
            rec = Record(at, *head, start, code, *fields, self.number(), self.item(depth + 1))
            require(0 <= rec.argc <= rec.nlocals == len(rec.locals), f'locals at {at}')
            require(len(rec.lines) % 2 == 0, f'lnotab at {at}')
            return rec
        raise ValueError(f'unhandled tag {tag!r} at {at}')

    def read(self):
        require(self.take(4) == b'\xb3\xf2\r\n', 'magic')
        self.take(4)  # file timestamp, not a source identity
        root = self.item()
        require(isinstance(root, Record) and self.pos == len(self.data), 'root or trailing data')
        return root


def flatten(root):
    records = {}
    def visit(rec, scope):
        require(scope not in records, 'ambiguous sibling code name: ' + scope)
        records[scope] = rec
        for child in rec.consts:
            if isinstance(child, Record):
                visit(child, scope + '.' + child.name.decode('ascii'))
    visit(root, root.name.decode('ascii'))
    return records


def instructions(rec):
    pc = 0
    while pc < len(rec.code):
        op = rec.code[pc]
        require(op != 143, 'EXTENDED_ARG unsupported')
        arg = None if op < 90 else struct.unpack_from('<H', rec.code, pc + 1)[0]
        yield pc, op, arg
        pc += 1 if arg is None else 3


# CPython 2.5 only, not the host's opcode table. Unrecognized forms fail closed.
OPS = {
    1: 'POP_TOP', 2: 'ROT_TWO', 4: 'DUP_TOP', 18: 'LIST_APPEND', 20: 'BINARY_MULTIPLY',
    21: 'BINARY_DIVIDE', 22: 'BINARY_MODULO', 23: 'BINARY_ADD', 24: 'BINARY_SUBTRACT',
    25: 'BINARY_SUBSCR', 60: 'STORE_SUBSCR', 68: 'GET_ITER', 71: 'PRINT_ITEM',
    72: 'PRINT_NEWLINE', 82: 'LOAD_LOCALS', 83: 'RETURN_VALUE', 86: 'YIELD_VALUE',
    87: 'POP_BLOCK', 88: 'END_FINALLY', 89: 'BUILD_CLASS', 90: 'STORE_NAME',
    92: 'UNPACK_SEQUENCE', 93: 'FOR_ITER', 95: 'STORE_ATTR', 96: 'DELETE_ATTR',
    100: 'LOAD_CONST', 101: 'LOAD_NAME', 102: 'BUILD_TUPLE', 103: 'BUILD_LIST',
    104: 'BUILD_MAP', 105: 'LOAD_ATTR', 106: 'COMPARE_OP', 107: 'IMPORT_NAME',
    108: 'IMPORT_FROM', 110: 'JUMP_FORWARD', 111: 'JUMP_IF_FALSE', 112: 'JUMP_IF_TRUE',
    113: 'JUMP_ABSOLUTE', 116: 'LOAD_GLOBAL', 120: 'SETUP_LOOP', 121: 'SETUP_EXCEPT',
    124: 'LOAD_FAST', 125: 'STORE_FAST', 126: 'DELETE_FAST', 131: 'CALL_FUNCTION',
    132: 'MAKE_FUNCTION', 134: 'MAKE_CLOSURE', 135: 'LOAD_CLOSURE', 136: 'LOAD_DEREF',
    137: 'STORE_DEREF',
}


def describe(value):
    if isinstance(value, Record):
        return {'code': value.name.decode('ascii')}  # nested records compared separately
    if isinstance(value, bytes):
        if len(value) > 80:
            return {'bytes': len(value), 'sha256': sha(value)}
        return {'bytes_latin1': value.decode('latin1')}
    if isinstance(value, tuple):
        return {'tuple': [describe(v) for v in value]}
    if isinstance(value, float):
        return {'binary64_hex': value.hex(), 'decimal': repr(value)}
    return value


def key(value):
    return json.dumps(describe(value), sort_keys=True)


@dataclass
class Insn:
    pc: int
    line: int
    op: int
    arg: int | None
    operand: object

    def token(self):
        return self.op, key(self.operand)

    def evidence(self):
        out = dict(pc=self.pc, line=self.line, opcode=self.op, op=OPS[self.op])
        if self.arg is not None:
            out.update(arg=self.arg, resolved=describe(self.operand))
        return out


def decode(rec):
    # Python 2.5 unsigned co_lnotab deltas; multiple advances at PC 0 are legal.
    line, pc = rec.firstline, 0
    labels = {pc: line}
    for size, inc in zip(rec.lines[::2], rec.lines[1::2]):
        line += inc
        pc += size
        labels[pc] = line
    raw = list(instructions(rec))
    ordinal = {pc: i for i, (pc, _, _) in enumerate(raw)}
    ordinal[len(rec.code)] = len(raw)
    require(labels.keys() <= ordinal.keys(), 'line alignment')
    line = rec.firstline
    cells = rec.cells + rec.free
    result = []
    for i, (pc, op, arg) in enumerate(raw):
        require(op in OPS, f'unsupported opcode {op}')
        line = labels.get(pc, line)
        operand = arg
        if op in (90, 95, 96, 101, 105, 107, 108, 116):
            operand = rec.names[arg]
        elif op in (124, 125, 126):
            operand = rec.locals[arg]
        elif op in (135, 136, 137):
            operand = cells[arg]
        elif op == 100:
            operand = rec.consts[arg]
        elif op in (93, 110, 111, 112, 113, 120, 121):
            # Ignore address shifts, not control-flow interval changes.
            target = arg if op == 113 else pc + 3 + arg
            operand = ordinal[target] - i
        result.append(Insn(pc, line, op, arg, operand))
    return result


def summary(rec, seq):
    return dict(record=rec.offset, code_start=rec.start, code_bytes=len(rec.code),
                code_sha256=sha(rec.code), instructions=len(seq), constants=len(rec.consts),
                argc=rec.argc, nlocals=rec.nlocals, stack=rec.stack, flags=rec.flags,
                firstline=rec.firstline, filename_sha256=sha(rec.filename), lnotab_sha256=sha(rec.lines))


def differences(a, b, projection):
    m = difflib.SequenceMatcher(None, list(map(projection, a)), list(map(projection, b)), autojunk=False)
    for kind, i, j, k, l in m.get_opcodes():
        if kind != 'equal':
            yield i, j, k, l


def fields(a, b):
    diff = {}
    for field in ('argc', 'nlocals', 'stack', 'flags', 'names', 'locals', 'free', 'cells'):
        x, y = getattr(a, field), getattr(b, field)
        if x != y:
            diff[field] = dict(old=describe(x), new=describe(y))
    constants = [dict(old_start=i, old_values=list(map(describe, a.consts[i:j])),
                      new_start=k, new_values=list(map(describe, b.consts[k:l])))
                 for i, j, k, l in differences(a.consts, b.consts, key)]
    if constants:
        diff['consts'] = constants
    if a.code != b.code:
        diff['code'] = 'see code_sha256 and change evidence'
    return diff


def chunk(seq):
    """Partition at simple statement sinks; never assume every chunk is an expression."""
    start = 0
    for i, ins in enumerate(seq, 1):
        if ins.op in (1, 72, 90, 95, 125):
            yield seq[start:i]
            start = i
    if start != len(seq):
        yield seq[start:]


def ident(name):
    s = name.decode('ascii')
    require(s.isidentifier(), 'identifier')
    return s


def literal(value):
    if isinstance(value, bytes):
        return repr(value.decode('ascii'))
    require(type(value) in (float, int), 'unsupported literal')
    return repr(value)


def expression(seq, end, nested):
    """Read a bounded postfix grammar backwards. No control flow or calls evaluated."""
    require(end > 0, 'missing expression')
    i = end - 1
    node = seq[i]
    if node.op == 100:
        return i, literal(node.operand)
    if node.op in (116, 124, 136):
        return i, ident(node.operand)
    if node.op == 105:
        i, parent = expression(seq, i, nested)
        return i, parent + '.' + ident(node.operand)
    if node.op == 131:
        require(node.arg < 256, 'keyword arguments')
        args = []
        for _ in range(node.arg):
            i, arg = expression(seq, i, nested)
            args.append(arg)
        i, func = expression(seq, i, nested)
        return i, func + '(' + ', '.join(reversed(args)) + ')'
    if node.op == 134:
        require(i >= 2 and node.arg == 0 and seq[i-1].op == 100 and seq[i-2].op == 102, 'closure shape')
        child = seq[i-1].operand
        n = seq[i-2].arg
        cells = seq[i-2-n:i-2]
        require(isinstance(child, Record) and child.name == b'<lambda>' and not child.argc and
                not child.flags & 12 and n == len(cells) and all(e.op == 135 for e in cells) and
                tuple(e.operand for e in cells) == child.free, 'closure capture')
        body = decode(child)
        require(body[-1].op == 83, 'lambda terminator')
        start, expr = expression(body, len(body)-1, nested)
        require(start == 0, 'partial lambda')
        nested.append(dict(code=summary(child, body), captured=[ident(c) for c in child.free],
                           instructions=[e.evidence() for e in body]))
        return i-2-n, 'lambda: ' + expr
    raise ValueError('unsupported expression ' + OPS[node.op])


def render(seq):
    """Only whole matched shapes. A nonsupported shape prevents publishing a ledger."""
    nested = []
    end = len(seq) - 1
    last = seq[end]
    if last.op == 90:
        require(end >= 2 and seq[end-1].op == 132 and seq[end-2].op == 100, 'definition')
        func = seq[end-2].operand
        n = seq[end-1].arg
        require(isinstance(func, Record) and func.name == last.operand and not func.flags & 12 and
                n == end - 2 and n <= func.argc and all(e.op == 100 for e in seq[:n]), 'signature')
        params = [ident(p) for p in func.locals[:func.argc]]
        defaults = [e.operand for e in seq[:n]]
        for j, value in enumerate(defaults, len(params) - n):
            params[j] += '=' + literal(value)
        text = 'def ' + ident(func.name) + '(' + ', '.join(params) + '):'
        details = dict(params=[ident(p) for p in func.locals[:func.argc]], defaults=list(map(describe, defaults)))
    elif last.op == 72:
        j, args = end, []
        while j:
            require(seq[j-1].op == 71, 'print item')
            j, arg = expression(seq, j-1, nested)
            args.append(arg)
        require(args, 'empty print')
        text, details = 'print ' + ', '.join(reversed(args)), {}
    elif last.op in (1, 95, 125):
        j, prefix = end, ''
        if last.op == 95:
            j, obj = expression(seq, j, nested)
            prefix = obj + '.' + ident(last.operand) + ' = '
        if last.op == 125:
            prefix = ident(last.operand) + ' = '
        j, value = expression(seq, j, nested)
        require(j == 0, 'partial statement')
        text, details = prefix + value, {}
    else:
        raise ValueError('unsupported statement ' + OPS[last.op])
    return dict(text=text, instructions=[ins.evidence() for ins in seq], nested=nested, **details)


def source_statements(data):
    # Token boundaries only. No Python 2 parser/compiler, imports or literal evaluation.
    require(data.isascii() and b'\r' not in data, 'source encoding/newlines')
    offsets = [0] + [i+1 for i, ch in enumerate(data) if ch == 10]
    scopes, out, current = ['<module>'], {}, []
    pending = None
    for token in tokenize.tokenize(io.BytesIO(data).readline):
        t = token.type
        if t == tokenize.INDENT:
            scopes.append(scopes[-1] + ('.' + pending if pending else ''))
            pending = None
        elif t == tokenize.DEDENT:
            scopes.pop()
        elif t == tokenize.NEWLINE:
            start, stop = current[0].start, current[-1].end
            words = tuple(x.string for x in current)
            pending = words[1] if words[0] in ('class', 'def') else None
            out.setdefault(scopes[-1], []).append(dict(line=start[0], start=offsets[start[0]-1] + start[1],
                end=offsets[stop[0]-1] + stop[1], words=words, indent=start[1]))
            current = []
        elif t not in (tokenize.ENCODING, tokenize.COMMENT, tokenize.NL, tokenize.ENDMARKER):
            current.append(token)
    return out


def anchor(statements, text):
    words = tuple(t.string for t in tokenize.generate_tokens(io.StringIO(text).readline)
                  if t.type not in (tokenize.NEWLINE, tokenize.ENDMARKER))
    candidates = [s for s in statements if s['words'] == words]
    require(len(candidates) == 1, 'source anchor missing or ambiguous')
    return candidates[0]


def doc_evidence(stmts, old, new):
    require([i.op for i in old] == [100, 90] == [i.op for i in new] and
            old[-1].operand == new[-1].operand == b'__doc__', 'class doc shape')
    before, after = old[0].operand, new[0].operand
    token, = stmts[0]['words']
    require(token[:3] == token[-3:] == '"""' and b'\\' not in after and
            token[3:-3].encode('ascii') == after and before.expandtabs(8) == after, 'class doc content')
    return dict(kind='doc_already_matches_source', source_line=stmts[0]['line'],
                tabs_expanded=before.count(b'\t'), old=[s.evidence() for s in old], new=[s.evidence() for s in new])


def project(scope, a, b, seq_a, seq_b, source, statements):
    # Disclose (rather than discard) parameter FAST -> closure cell conversions.
    captured = set(b.cells).difference(a.cells).intersection(a.locals[:a.argc], b.locals[:b.argc])
    def signature(group):
        return tuple((136, key(ins.operand)) if ins.op == 124 and ins.operand in captured else ins.token()
                     for ins in group)
    left, right = list(chunk(seq_a)), list(chunk(seq_b))
    edits, other = [], []
    match = difflib.SequenceMatcher(None, list(map(signature, left)), list(map(signature, right)), autojunk=False)
    drift = 0
    for tag, i, j, k, l in match.get_opcodes():
        if tag == 'equal':
            for x, y in zip(left[i:j], right[k:l], strict=True):
                for old, new in zip(x, y, strict=True):
                    if old.op != new.op:
                        require(old.op == 124 and new.op == 136 and new.operand in captured, 'cell load')
                        other.append(dict(kind='parameter_now_in_cell', old=old.evidence(), new=new.evidence()))
                    elif old.arg != new.arg:
                        drift += 1
            continue
        require(l-k == 1 and j-i <= 1, 'unsupported statement span: ' + scope)
        changed = right[k]
        if changed[-1].op == 90 and changed[-1].operand == b'__doc__':
            other.append(doc_evidence(statements, left[i], changed))
            continue
        after = render(changed)
        if tag == 'insert':
            require(i == k == 0 and changed[-1].op == 72, 'only leading print insertion supported')
            before = None
            expected = render(left[i])['text']
            require(expected == render(right[l])['text'], 'insertion context')
            s = anchor(statements, expected)
            require(s == statements[0], 'not first statement')
            start = end = s['start'] - s['indent']
            indent = source[start:s['start']].decode('ascii')
            require(not indent.strip(), 'indent')
            replacement = indent + after['text'] + '\n'
        else:
            require(tag == 'replace' and left[i][-1].op == changed[-1].op, 'replacement kind')
            before = render(left[i])
            s = anchor(statements, before['text'])
            start, end = s['start'], s['end']
            replacement = after['text']
        edits.append(dict(scope=scope, kind=tag, line=s['line'], byte_start=start, byte_end=end,
                          source_anchor=source[s['start']:s['end']].decode('ascii'),
                          expected=source[start:end].decode('ascii'), replacement=replacement, old=before, new=after))
    return edits, other, drift


def ledger(repo):
    raw, identities = inputs(repo)
    a, b = [flatten(Reader(raw[k]).read()) for k in ('old', 'new')]
    require(a.keys() <= b.keys(), 'removed or renamed scopes')
    statements = source_statements(raw['source'])
    records, edits, children = {}, [], set()
    for scope, rec in b.items():
        seq = decode(rec)
        row = records[scope] = dict(new=summary(rec, seq))
        if scope not in a:
            row['status'] = 'added'
            continue
        prev = a[scope]
        oldseq = decode(prev)
        diff = fields(prev, rec)
        meta = [f for f in ('firstline', 'filename', 'lines') if getattr(prev, f) != getattr(rec, f)]
        row.update(old=summary(prev, oldseq), metadata_changes=meta,
                   status='local_change' if diff else 'same_local_fields', changes=diff)
        if diff:
            changes, remaining, drift = project(scope, prev, rec, oldseq, seq, raw['source'], statements[scope])
            row.update(other_evidence=remaining, equal_operand_changed_index_or_target_count=drift)
            for e in changes:
                children.update(n['code']['record'] for n in e['new']['nested'])
            edits.extend(changes)
    require(children == {b[s].offset for s in b.keys() - a.keys()}, 'unexplained added code')
    edits.sort(key=lambda x: x['byte_start'])
    require(all(x['byte_end'] <= y['byte_start'] for x, y in zip(edits, edits[1:])), 'overlap')
    return dict(schema='character-delta-1', inputs=identities,
                scope='Static Python 2.5 data; no source equivalence or runtime test. Not approved for execution.',
                offsets='All decimal. PC relative to code_start; source [byte_start,byte_end) in pinned source, apply descending.',
                comparison='Local includes direct constants with child name only, not metadata or nested payloads. Children compared separately.',
                counts=dict(old=len(a), new=len(b), added=len(b)-len(a),
                            changed_code=sum(a[s].code != b[s].code for s in a),
                            changed_local=sum(row['status'] == 'local_change' for row in records.values()),
                            edits=len(edits)), edits=edits, objects=records)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('out', type=Path)
    args = parser.parse_args()
    result = ledger(args.repo)
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / 'ledger.json').write_text(json.dumps(result, indent=2, allow_nan=False) + '\n', encoding='ascii', newline='\n')
    print(result['counts'])
    for e in result['edits']:
        print(e['scope'], e['line'], e['byte_start'], e['byte_end'], e['kind'])


if __name__ == '__main__':
    main()
