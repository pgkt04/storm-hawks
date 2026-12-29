"""Static check of RaceInfo.doneRace:594. Reads pinned files as bytes; no import, marshal, compile or exec of inputs.

python -I -B alert_check.py REPO [--json OUT]
"""
import argparse
import codecs
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import token
import tokenize

EXPORT = 'runs/sho-wave1-913311e/output/SourceSelect/export'
MANIFEST = '00765d52e724c65ef68db7978eb17edec2fe0284d9f715607132a0a0bd804a2f'
MODULE = 'entities/client/RaceInfo.pyc'
LOAD_CONST, POP_TOP, EXTENDED = 100, 1, 143
SKIP = {token.INDENT, token.DEDENT, tokenize.NL, tokenize.COMMENT, tokenize.ENCODING, token.ENDMARKER}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def sha(b):
    return hashlib.sha256(b).hexdigest()


class Reader:
    """Bounded reader for the CPython 2.5 .pyc tags this corpus uses. Code becomes a dict, never a code object."""

    def __init__(self, data):
        need(data[:4] == b'\xb3\xf2\r\n', 'magic')
        self.b, self.p, self.refs, self.n = data, 8, [], 0

    def take(self, n):
        need(0 <= n <= len(self.b) - self.p, 'length')
        self.p += n
        return self.b[self.p - n:self.p]

    def i32(self):
        return struct.unpack('<i', self.take(4))[0]

    def obj(self, depth=0):
        self.n += 1
        need(depth < 64 and self.n < 200000, 'budget')
        at, t = self.p, self.take(1)
        if t == b'N':
            return None
        if t == b'i':
            return self.i32()
        if t == b'g':
            return struct.unpack('<d', self.take(8))[0]
        if t in b'st':
            s = self.take(self.i32())
            if t == b't':
                self.refs.append(s)
            return s
        if t == b'u':
            return self.take(self.i32()).decode('utf-8')
        if t == b'R':
            i = self.i32()
            need(0 <= i < len(self.refs), 'ref')
            return self.refs[i]
        if t == b'(':
            n = self.i32()
            need(0 <= n <= len(self.b) - self.p, 'tuple')
            return tuple(self.obj(depth + 1) for _ in range(n))
        if t == b'c':
            self.take(16)
            start = self.p + 5
            code, consts, *_, filename, name = [self.obj(depth + 1) for _ in range(8)]
            first = self.i32()
            return {'at': at, 'code_at': start, 'code': code, 'consts': consts, 'name': name.decode(),
                    'first': first, 'lnotab': self.obj(depth + 1)}
        raise ValueError(f'tag {t!r} at {at:#x}')


def read_pyc(data):
    r = Reader(data)
    root = r.obj()
    need(r.p == len(data) and isinstance(root, dict), 'trailing data')
    return root


def codes(c):
    yield c
    for k in c['consts']:
        if isinstance(k, dict):
            yield from codes(k)


def ops(c):
    """[(offset, line, opcode, arg)]; EXTENDED_ARG refused."""
    code, tab = c['code'], c['lnotab']
    need(len(tab) % 2 == 0, 'lnotab')
    marks, addr, line = {0: c['first']}, 0, c['first']
    for da, dl in zip(tab[::2], tab[1::2]):
        addr += da
        line += dl
        marks[addr] = line
    out, p, cur = [], 0, c['first']
    while p < len(code):
        cur = marks.get(p, cur)
        need(code[p] != EXTENDED, 'extended arg')
        size = 3 if code[p] >= 90 else 1
        need(p + size <= len(code), 'truncated')
        out.append((p, cur, code[p], int.from_bytes(code[p + 1:p + 3], 'little') if size == 3 else None))
        p += size
    need(set(marks) <= {o[0] for o in out} | {len(code)}, 'line mark inside instruction')
    return out


def logical(text):
    """[(tokens, depth)] logical lines via the host tokenizer only (no grammar)."""
    out, cur, depth = [], [], 0
    for t in tokenize.generate_tokens(io.StringIO(text).readline):
        depth += (t.type == token.INDENT) - (t.type == token.DEDENT)
        if t.type == token.NEWLINE:
            if cur:
                out.append((cur, depth))
            cur = []
        elif t.type not in SKIP:
            cur.append(t)
    return out


def literal(t, neg=False):
    if t.type == token.NUMBER:
        v = float(t.string) if re.search(r'[.eE]', t.string) else int(t.string)
        return -v if neg else v
    m = re.fullmatch(r"('''|\"\"\"|'|\")(.*)\1", t.string, re.S)
    need(m, 'string form')
    return codecs.escape_decode(m[2].encode('ascii'))[0]


def standalone(lines):
    """Statements that are exactly one string/number token and not a docstring."""
    prev = None
    for toks, _ in lines:
        doc = prev is None or (prev[0].string in ('def', 'class') and prev[-1].string == ':')
        if len(toks) == 1 and toks[0].type in (token.STRING, token.NUMBER) and not doc:
            yield toks[0]
        prev = toks


def function(lines, name):
    hits = [i for i, (t, _) in enumerate(lines) if [x.string for x in t[:2]] == ['def', name]]
    need(len(hits) == 1, 'function not unique')
    i, base = hits[0], lines[hits[0]][1]
    body = []
    for toks, depth in lines[i + 1:]:
        if depth <= base:
            break
        body.append(toks)
    return lines[i][0], body


def compare(text, code):
    """Ordered constant and line comparison for one function, ignoring listed standalone literals."""
    header, body = function(logical(text), code['name'])
    dead = [t for t in standalone([(header, 0)] + [(b, 1) for b in body])]
    skip = {t.start for t in dead}
    want = []
    for toks in body:
        for k, t in enumerate(toks):
            if t.type in (token.STRING, token.NUMBER) and t.start not in skip:
                neg = t.type == token.NUMBER and toks[k - 1].string == '-' and k >= 2 and toks[k - 2].string in '=(,'
                want.append((t.start[0], literal(t, neg)))
    rows = ops(code)
    got = [(ln, code['consts'][a]) for _, ln, op, a in rows if op == LOAD_CONST and code['consts'][a] is not None]
    typed = lambda seq: [(ln, type(v).__name__, v) for ln, v in seq]
    seen = {r[1] for r in rows}
    heads = {b[0].start[0] for b in body}
    pairs = [(a, b) for a, b in zip(rows, rows[1:]) if a[2] == LOAD_CONST and b[2] == POP_TOP]
    doc = len(body[0]) == 1 and body[0][0].type == token.STRING
    return {
        'def_line': [header[0].start[0], code['first']],
        'source_has_docstring': doc, 'co_consts_0_is_none': code['consts'][0] is None,
        'dead_lines': [t.start[0] for t in dead],
        'dead_values_in_consts': sum(literal(t) in code['consts'] for t in dead),
        'constants_source': len(want), 'constants_loaded': len(got),
        'constants_equal_ordered_with_lines': typed(want) == typed(got),
        'first_constant_mismatch': next(([str(a), str(b)] for a, b in zip(typed(want), typed(got)) if a != b), None),
        'load_const_pop_top': len(pairs),
        'statement_lines': len(heads), 'lnotab_lines': len(seen),
        'statement_lines_without_code': sorted(heads - seen),
        'code_lines_without_statement': sorted(seen - heads),
    }


def load(repo):
    base = repo / EXPORT
    raw = (base / 'manifest.json').read_bytes()
    need(sha(raw) == MANIFEST, 'manifest digest')
    for row in json.loads(raw)['modules']:
        if row['export'].casefold().endswith('/keys.py.txt') or row['classification'] != 'consistent_candidate':
            continue
        src, pyc = (base / row['export']).read_bytes(), (repo / row['pyc']['path']).read_bytes()
        need(sha(src) == row['source']['sha256'] and sha(pyc) == row['pyc']['sha256'], 'input digest')
        yield row, src, pyc


def main():
    a = argparse.ArgumentParser(description=__doc__)
    a.add_argument('repo', type=Path)
    a.add_argument('--json', type=Path)
    a = a.parse_args()
    report = {'modules': 0, 'untokenizable': [], 'standalone_literals': []}
    for row, src, pyc in load(a.repo):
        report['modules'] += 1
        text, root = src.decode('ascii'), read_pyc(pyc)
        try:
            lines = logical(text)
        except (tokenize.TokenError, SyntaxError) as e:
            report['untokenizable'].append([row['export'], str(e)])
            continue
        for t in standalone(lines):
            v = literal(t)
            report['standalone_literals'].append({
                'export': row['export'], 'line': t.start[0], 'type': type(v).__name__,
                'value_sha256': sha(v if isinstance(v, bytes) else repr(v).encode()),
                'pool_hits_in_module': sum(k == v and type(k) is type(v) for c in codes(root) for k in c['consts']),
                'code_on_literal_lines': sum(t.start[0] <= o[1] <= t.end[0] for c in codes(root) for o in ops(c))})
        if row['pyc']['path'].endswith(MODULE):
            hit = [c for c in codes(root) if c['name'] == 'doneRace']
            need(len(hit) == 1, 'doneRace not unique in bytecode')
            c, rows = hit[0], ops(hit[0])
            k = next(i for i, o in enumerate(rows) if o[1] > 594)
            worktree = (a.repo / row['source']['path']).read_bytes()
            report['doneRace'] = {
                'source_sha256': sha(src), 'pyc_sha256': sha(pyc), 'worktree_sha256': sha(worktree),
                'worktree_equals_archived_after_crlf_to_lf': worktree.replace(b'\r\n', b'\n') == src,
                'record_file_offset': c['at'], 'code_file_offset': c['code_at'], 'code_bytes': len(c['code']),
                'boundary_ops_offset_line_opcode_arg': rows[k - 2:k + 2], **compare(text, c)}
            # Controls run on in-memory copies: each must be noticed.
            srcl = text.split('\n')
            gone = '\n'.join(srcl[:593] + srcl[596:])
            blank = '\n'.join(srcl[:593] + [''] * 3 + srcl[596:])
            at, = struct.unpack('<H', c['code'][rows[k][0] + 1:rows[k][0] + 3])
            cut = rows[k][0]
            real = [i for i, v in enumerate(c['consts']) if isinstance(v, bytes)][0]
            grown = dict(c, code=c['code'][:cut] + bytes([LOAD_CONST, real, 0, POP_TOP]) + c['code'][cut:])
            tab, run = bytearray(c['lnotab']), 0
            for i in range(0, len(tab), 2):
                run += tab[i]
                if run == cut:
                    tab[i + 2] += 4
                    break
            grown['lnotab'] = bytes(tab)
            changed = text.replace("'GAVE UP'", "'GAVE Up'", 1)
            report['controls'] = {
                'literal_deleted_shifts_lines': not compare(gone, c)['constants_equal_ordered_with_lines'],
                'literal_blanked_still_matches': compare(blank, c)['constants_equal_ordered_with_lines'],
                'inserted_load_pop_seen': compare(text, grown)['load_const_pop_top'] == 1
                    and not compare(text, grown)['constants_equal_ordered_with_lines'],
                'one_byte_string_change_seen': not compare(changed, c)['constants_equal_ordered_with_lines']}
    need('doneRace' in report, 'RaceInfo row missing')
    out = json.dumps(report, indent=1)
    if a.json:
        a.json.write_text(out + '\n', encoding='ascii', newline='\n')
    print(out)


if __name__ == '__main__':
    main()
