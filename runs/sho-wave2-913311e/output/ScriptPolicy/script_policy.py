"""Pinned, non-evaluating policy for the offline fixture inputs and script module selection.

    python -I -B script_policy.py check --repo REPO [--profile DIR ...] [--select bytecode]
    python -I -B script_policy.py literal --kind KIND FILE
    python -I -B script_policy.py pin --repo REPO --literals input-literals.json --out NEW_FILE

Exit 0: every requested check matched the pins. 1: rejected input. 2: source or bytecode was not chosen.
3: blocked, because an input is changed, redirected, missing or unexpected.
No result is launch clearance. Inputs are read as bytes: never imported, unmarshalled, evaluated, repaired
or written. Issues name a field and a code, never a value.
"""
import argparse
import base64
import hashlib
import json
import os
import re
import stat
import struct
import subprocess
import sys
from pathlib import Path, PurePosixPath

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
DEV = 'Storm Hawks Sky Race/dev'
TREE = '82be3a1d98e918ceb5a532cf98c201507d50f5ac'
LITERALS_SHA256 = '8834780b686e526217e39b5748a913186df96f8ddfe06a326880b93f702c4eb1'  # W1 checks/input-literals.json
POLICY_SHA256 = 'ef4e802d3485c93f22b5bdab5e18adedc963de48e0bf4fe9b918fa2b728ebb17'
ROOTS = ('res', 'big_res_packed')                 # paths.xml order
SEARCH = ('entities/client', 'entities/common', 'entities/common/Lib', 'entities/common/DLLs')
CODE = ('.py', '.pyc', '.pyo', '.pyw', '.pyd', '.so', '.dll', '.zip', '.egg', '.pth')
MAGIC25 = b'\xb3\xf2\r\n'
SHIPPED = {'res/player.dat': 'player.dat', 'res/gui/common.bsd': 'gui/common.bsd', 'res/SHOConfig.xml': 'SHOConfig.xml',
           'res/entities/client/particles.bpf': 'entities/client/particles.bpf', 'res/SHODefaultConfig.xml': 'SHOConfig.xml'}
PROFILE = ('SHOConfig.xml', 'entities/client/particles.bpf', 'gui/common.bsd', 'offline.txt', 'paths.xml', 'player.dat')
CONFIG_FIELDS = ('save_login_name', 'login_name', 'sound_flag')     # scripts read child(0..2)
MAX_FILE = 16 << 20


class Reject(ValueError):
    """The bytes were read and break the policy."""
    def __init__(self, code, where=''):
        super().__init__(code, where)
        self.code, self.where = code, str(where)


class Blocked(Reject):
    """The input could not be trusted or read as pinned."""


def need(ok, code, where='', kind=Reject):
    if not ok:
        raise kind(code, where)


# --- literal reader ----------------------------------------------------------------------------------------------
NUM = re.compile(rb'-?(0|[1-9][0-9]*)(\.[0-9]+)?(e[+-]?[0-9]{1,3})?(L)?')
WORD = re.compile(rb'[A-Za-z0-9_.]')
COOKIE = re.compile(rb'coding[:=]')               # Python 2.5 applies a coding comment even inside eval(str)
ESC = {b'n': '\n', b't': '\t', b'r': '\r', b'\\': '\\', b"'": "'", b'"': '"'}


def literal(b, size, depth, nodes, comments=False):
    """One repr-style literal. No names, calls, operators, prefixes or implicit concatenation."""
    need(len(b) <= size, 'size')
    need(b'\0' not in b, 'nul')
    need(b'\r' not in b.replace(b'\r\n', b''), 'lone_cr')     # text mode only folds CRLF
    p = count = 0

    def space():
        nonlocal p
        while p < len(b):
            if b[p] in b' \t\r\n':
                p += 1
            elif comments and b[p] == 35:
                e = b.find(b'\n', p)
                e = len(b) if e < 0 else e
                line = b[p:e].removesuffix(b'\r')
                need(all(c == 9 or 32 <= c < 127 for c in line), 'raw_byte_in_comment', p)
                need(not COOKIE.search(line), 'coding_comment', p)
                p = e
            else:
                return

    def text():
        nonlocal p
        quote, start, out = b[p:p + 1], p, []
        p += 1
        while True:
            need(p < len(b), 'unterminated_string', start)
            c = b[p:p + 1]
            p += 1
            if c == quote:
                return ''.join(out)
            if c == b'\\':
                c = b[p:p + 1]
                p += 1
                if c == b'x':
                    need(re.fullmatch(rb'[0-9a-f]{2}', b[p:p + 2]), 'escape', p)
                    out.append(chr(int(b[p:p + 2], 16)))
                    p += 2
                else:
                    need(c in ESC, 'escape', p)
                    out.append(ESC[c])
            else:
                need(32 <= c[0] < 127, 'raw_byte_in_string', p - 1)
                out.append(c.decode('ascii'))
            need(len(out) <= 1024, 'string_length', start)

    def items(end, level, pair):
        nonlocal p
        out, comma = [], False
        while True:
            space()
            if b[p:p + 1] == end:
                p += 1
                return out, comma
            need(not out or comma, 'separator', p)
            k = value(level)
            if pair:
                space()
                need(b[p:p + 1] == b':', 'colon', p)
                p += 1
                k = k, value(level)
            out.append(k)
            space()
            comma = b[p:p + 1] == b','
            p += comma

    def value(level):
        nonlocal p, count
        space()
        count += 1
        need(count <= nodes, 'nodes', p)
        at, c = p, b[p:p + 1]
        need(level <= depth or c not in (b'{', b'[', b'('), 'depth', p)
        if c == b'{':
            p += 1
            out = {}
            for k, v in items(b'}', level + 1, True)[0]:
                need(type(k) in (str, int), 'key_type', at)
                need(k not in out, 'duplicate_key', at)       # Python keeps the last one
                out[k] = v
            return out
        if c == b'[':
            p += 1
            return items(b']', level + 1, False)[0]
        if c == b'(':
            p += 1
            rows, comma = items(b')', level + 1, False)
            need(len(rows) != 1 or comma, 'parenthesised_scalar', at)
            return tuple(rows)
        if c in (b"'", b'"'):
            return text()
        for word, v in ((b'True', True), (b'False', False), (b'None', None)):
            if b.startswith(word, p) and not WORD.match(b, p + len(word)):
                p += len(word)
                return v
        m = NUM.match(b, p)
        need(m and not WORD.match(b, m.end()), 'not_a_literal', p)
        need(len(m[0]) <= 24, 'digits', p)
        p = m.end()
        if m[2] or m[3]:
            need(not m[4], 'not_a_literal', at)
            v = float(m[0])
            need(abs(v) < 1e300, 'not_finite', at)
            return v
        return int(m[0].removesuffix(b'L'))

    v = value(1)
    space()
    need(p == len(b), 'trailing_data', p)
    return v


# --- declarative shapes (data in policy.json) --------------------------------------------------------------------
def check(shape, v, path=''):
    kind = shape[0]
    if kind in ('int', 'num'):
        need(type(v) is int or kind == 'num' and type(v) is float, 'type', path)
        need(shape[1] <= v <= shape[2], 'range', path)
    elif kind == 'bool':
        need(type(v) is bool, 'type', path)
    elif kind == 'str':
        need(type(v) is str, 'type', path)
        need(shape[1] <= len(v) <= shape[2], 'length', path)
        need(re.fullmatch(shape[3], v), 'charset', path)
    elif kind == 'enum':
        need(type(v) is type(shape[1][0]) and v in shape[1], 'enum', path)
    elif kind in ('list', 'tuple*', 'tuple'):
        need(type(v) is (list if kind == 'list' else tuple), 'type', path)
        need(len(v) == shape[2] if kind == 'tuple' else len(v) <= shape[2], 'count', path)
        for i, x in enumerate(v):
            check(shape[1], x, f'{path}[{i}]')
    elif kind == 'map':
        need(type(v) is dict, 'type', path)
        need(len(v) <= shape[3], 'count', path)
        for i, (k, x) in enumerate(v.items()):
            check(shape[1], k, f'{path}.key{i}')
            check(shape[2], x, f'{path}.entry{i}')
    elif kind == 'record':
        need(type(v) is dict, 'type', path)
        need(not shape[1].keys() - v.keys(), 'missing_field', path)
        need(not v.keys() - shape[1].keys() - shape[2].keys(), 'unknown_field', path)
        for k, x in v.items():
            check(shape[1].get(k) or shape[2][k], x, f'{path}.{k}'.lstrip('.'))
    else:
        raise AssertionError(kind)


# --- file kinds --------------------------------------------------------------------------------------------------
def conflicts(v, known):
    """Names present in more than one place with different values or types. Never says which one is right."""
    data, offline = v.get('data'), v.get('offline')
    places = [{k: x for k, x in v.items() if k not in ('data', 'offline')},
              data if type(data) is dict else {}, offline if type(offline) is dict else {}]
    out = []
    for k in sorted(known):
        seen = [p[k] for p in places if k in p]
        if any(type(x) is not type(seen[0]) or x != seen[0] for x in seen[1:]):
            out.append(k)
    return out


def player(b, shape):
    """Judge every row before any verdict, so a caller can refuse to rewrite the file when one row fails."""
    need(len(b) <= 262144, 'size')
    need(b.endswith(b'\n'), 'unterminated_last_record')
    raw = b[:-1].split(b'\n')
    need(1 <= len(raw) <= 5, 'record_count')
    top, data, offline = shape[1], shape[1]['data'][1], shape[1]['offline'][1]
    known = (top.keys() | data.keys() | offline.keys()) - {'data', 'offline'}
    rows, names = [], []
    for i, line in enumerate(raw):
        row = {'row': i, 'status': 'accepted'}
        try:
            v = literal(line.removesuffix(b'\r'), 65536, 4, 4096)
            need(type(v) is dict, 'type')
            if type(v.get('name')) is str:
                names.append(v['name'])
            clash = conflicts(v, known)
            need(not clash, 'conflicting_fields', ','.join(clash))
            need(not (v.keys() - top.keys()) or v.keys() - top.keys() - known, 'duplicated_flat_fields')
            check(shape, v)
            slots = [x['inventoryLocation'] for x in v['offline']['inventory_bag']]
            need(len(slots) == len(set(slots)), 'duplicate_slot', 'offline.inventory_bag')
        except Reject as e:
            row |= {'status': 'rejected', 'code': e.code, 'where': e.where}
        rows.append(row)
    out = {'status': 'rejected' if any(r['status'] == 'rejected' for r in rows) else 'accepted', 'rows': rows}
    if len(names) != len(set(names)):                 # lookups return the first match by name
        out |= {'status': 'rejected', 'code': 'duplicate_name', 'where': ''}
    return out


def sprites(b, shape):
    v = literal(b, 65536, 7, 16384)
    check(shape, v)
    need('' in v['sprites'], 'missing_empty_sprite')
    for i, s in enumerate(v['sprites'].values()):
        (x, y, w, h), (cols, rows) = s['rect'], s['tiles']
        need(w % cols == 0 and h % rows == 0, 'rect_not_divisible_by_tiles', f'sprites.entry{i}')
        if s['sheet']:
            need(s['sheet'] in v['sheets'], 'unknown_sheet', f'sprites.entry{i}')
            sw, sh = v['sheets'][s['sheet']]
            need(x + w <= sw and y + h <= sh, 'rect_outside_sheet', f'sprites.entry{i}')
            need(w > 2 * cols and h > 2 * rows, 'tile_not_larger_than_border', f'sprites.entry{i}')
        for r in s.get('labels', {}).values():
            q = r['bounds']
            need(q[0] + q[2] <= 1 and q[1] + q[3] <= 1, 'label_outside_sprite', f'sprites.entry{i}')
    return {'status': 'accepted'}


def particles(b, shape):
    v = literal(b, 65536, 6, 4096, comments=True)
    check(shape, v)
    for i, (k, x) in enumerate(v.items()):
        need(x['name'] == k, 'conflicting_fields', f'entry{i}.name')
    return {'status': 'accepted'}


def marker(b, bounds):
    need(len(b) <= 256, 'size')
    need(b'\r' not in b.replace(b'\r\n', b''), 'lone_cr')
    rows = b.replace(b'\r\n', b'\n').split(b'\n')
    if rows[-1] == b'' and len(rows) > 1:
        rows.pop()
    need(len(rows) <= 2, 'extra_lines')               # the script ignores them, which hides mistakes
    # An empty or unreadable first line makes the script take the login route.
    space = next((s for s in bounds if s.encode('ascii') == rows[0]), None)
    need(space, 'enum', 'line1')
    if len(rows) == 2:
        v = literal(rows[1], 128, 2, 4)
        check(['tuple', ['num', -1000, 1000], 3], v, 'line2')
        x0, x1, y0, y1 = bounds[space]
        need(100 * x0 <= v[0] < 100 * (x1 + 1) and 100 * y0 <= v[2] < 100 * (y1 + 1), 'outside_space', 'line2')
    return {'status': 'accepted', 'space': space}


def config_values(b):
    """Strict flat BigWorld packed section: every name used once, ranges contiguous, every byte consumed."""
    need(len(b) <= 4096, 'size')
    need(b.startswith(b'EN\xa1b\0'), 'packed_magic')
    p, names = 5, []
    while True:
        e = b.find(b'\0', p)
        need(e >= 0, 'packed_names')
        name, p = b[p:e], e + 1
        if not name:
            break
        need(len(names) < 16, 'packed_names')
        names.append(name.decode('latin-1'))
    need(len(b) >= p + 6, 'packed_length')
    n, own = struct.unpack_from('<hI', b, p)
    need(n == len(names) and own & 0xfffffff == 0, 'packed_header')
    need(len(b) >= p + 6 + 6 * n, 'packed_length')
    body, prev, out = b[p + 6 + 6 * n:], 0, {}
    for i in range(n):
        k, e = struct.unpack_from('<hI', b, p + 6 + 6 * i)
        kind, end = e >> 28, e & 0xfffffff
        need(0 <= k < n and names[k] not in out, 'packed_name_index')
        need(prev <= end <= len(body), 'packed_range')
        need(kind in (1, 5), 'type', names[k] if names[k] in CONFIG_FIELDS else '')
        d, prev = body[prev:end], end
        out[names[k]] = base64.b64encode(d).decode() if kind == 5 else d.decode('latin-1')
    need(prev == len(body), 'packed_trailing')
    return out


def config(b, shape):
    v = config_values(b)
    need(tuple(v) == CONFIG_FIELDS == tuple(n for n, _ in shape), 'field_order')
    for n, s in shape:
        check(s, v[n], n)
    return {'status': 'accepted'}


def paths_xml(b, profile, dev):
    """Exact two-root form. Entities, attributes, comments and alternative spellings are not accepted."""
    need(len(b) <= 4096, 'size')
    m = re.fullmatch(rb'<root><Paths>((?:<Path>[^<>&\0\r\n]{1,1024}</Path>){1,8})</Paths></root>', b)
    need(m, 'paths_form')
    try:
        found = [x.decode('ascii') for x in re.findall(rb'<Path>([^<]+)</Path>', m[1])]
    except UnicodeDecodeError:
        raise Reject('paths_form') from None
    want = [Path(os.path.relpath(dev / r, profile)).as_posix() for r in ROOTS]
    if found == want:
        return {'status': 'accepted'}
    targets = [os.path.normcase(os.path.normpath(profile / x)) for x in found]
    allowed = [os.path.normcase(os.path.normpath(dev / r)) for r in ROOTS]
    for i, (x, t) in enumerate(zip(found, targets)):
        need(t in allowed, 'path_outside_pinned_roots', f'Path[{i}]')
        need(x == want[allowed.index(t)], 'path_alias', f'Path[{i}]')
    need(len(set(targets)) == len(targets), 'duplicate_path')
    raise Reject('path_order' if len(found) == len(want) else 'missing_path')


def judge(kind, b, policy):
    readers = {'player.dat': player, 'gui/common.bsd': sprites, 'entities/client/particles.bpf': particles, 'SHOConfig.xml': config}
    try:
        return marker(b, policy['space_bounds']) if kind == 'offline.txt' else readers[kind](b, policy['shapes'][kind])
    except Blocked:
        raise
    except Reject as e:
        return {'status': 'rejected', 'code': e.code, 'where': e.where}


# --- files -------------------------------------------------------------------------------------------------------
def plain(s, directory):
    return (stat.S_ISDIR if directory else stat.S_ISREG)(s.st_mode) and not (
        getattr(s, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT)


def lstat(path, label):
    try:
        return path.lstat()
    except OSError:
        raise Blocked('missing_or_unreadable', label) from None


def read(path, label, limit=MAX_FILE):
    first = lstat(path, label)
    need(plain(first, False), 'redirected_or_wrong_type', label, Blocked)
    need(first.st_nlink == 1, 'hard_linked', label, Blocked)
    need(first.st_size <= limit, 'size', label, Blocked)
    with open(path, 'rb') as f:
        opened = os.fstat(f.fileno())
        need(os.path.samestat(first, opened), 'changed_during_check', label, Blocked)
        b = f.read(first.st_size + 1)
        after = os.fstat(f.fileno())
    need(len(b) == first.st_size == after.st_size and first.st_mtime_ns == after.st_mtime_ns,
         'changed_during_check', label, Blocked)
    return b


def listing(root, label=''):
    """Real entry names below root. Refuses links, junctions and case-only duplicates. Never opens a file."""
    out, seen = [], set()
    todo = ['']
    while todo:
        rel = todo.pop()
        with os.scandir(root / rel) as entries:
            for e in entries:
                name = f'{rel}/{e.name}'.lstrip('/')
                s = e.stat(follow_symlinks=False)
                directory = stat.S_ISDIR(s.st_mode)
                need(plain(s, directory), 'redirected_or_wrong_type', label, Blocked)
                need(name.casefold() not in seen, 'case_alias', label, Blocked)
                seen.add(name.casefold())
                todo.append(name) if directory else out.append(name)
    return sorted(out)


def chain(repo, rel):
    path = repo
    for part in PurePosixPath(rel).parts:
        path = path / part
        need(plain(lstat(path, rel), True), 'redirected_or_wrong_type', rel, Blocked)
    return path


def pinned(root, rel, sha):
    """Bytes whose SHA-256 is pinned. A text file may differ only by a complete LF to CRLF checkout."""
    b = read(root / rel, rel)
    if hashlib.sha256(b).hexdigest() != sha:
        lf = b.replace(b'\r\n', b'\n')
        whole = b'\0' not in b and b.count(b'\n') == b.count(b'\r') == b.count(b'\r\n') > 0
        need(rel.endswith(('.py', '.pyw', '.dat', '.bsd', '.bpf')) and whole and hashlib.sha256(lf).hexdigest() == sha,
             'content_not_pinned', rel, Blocked)
        return lf
    return b


# --- module selection --------------------------------------------------------------------------------------------
def module_table(paths):
    """Import name -> files, over both resource roots and all four search directories, in search order."""
    table = {}
    for path in paths:
        root, _, rel = path.partition('/')
        stem, ext = os.path.splitext(rel)
        where = max((s for s in SEARCH if rel.startswith(s + '/')), key=len, default=None)
        if root in ROOTS and where and ext.lower() in CODE:
            name = stem[len(where) + 1:].removesuffix('/__init__')
            table.setdefault(name, []).append((SEARCH.index(where), ROOTS.index(root), path))
    return {k: [p for *_, p in sorted(v)] for k, v in table.items()}


def ambiguities(paths):
    table = module_table(paths)
    folded = {}
    for name in table:
        folded.setdefault(name.casefold(), []).append(name)
    pair, other = [], []
    for name, files in sorted(table.items()):
        if len(files) > 1:
            same = {os.path.splitext(p)[0] for p in files}
            kinds = sorted(os.path.splitext(p)[1] for p in files)
            (pair if len(same) == 1 and kinds == ['.py', '.pyc'] else other).append(name)
    # A package and a plain module with one name share a table entry with different stems, so they land in `other`.
    return {'source_and_bytecode': pair, 'source_only': sorted(n for n, f in table.items() if all(p.endswith('.py') for p in f)),
            'several_candidates': other, 'case_only': sorted(sorted(v) for v in folded.values() if len(v) > 1)}


def is_code(path):
    return path.lower().endswith(CODE)


def modules(dev, policy, select):
    want = policy['code']
    for r in ROOTS:
        chain(dev, f'{r}/entities')
    found = [f'{r}/entities/{p}' for r in ROOTS for p in listing(dev / r / 'entities', f'{r}/entities') if is_code(p)]
    extra, missing = set(found) - want.keys(), want.keys() - set(found)
    need(not extra, 'unpinned_code_file', len(extra), Blocked)       # names of unreviewed files are not reported
    need(not missing, 'missing_or_unreadable', min(missing, default=''), Blocked)
    stale = 0
    for path, sha in want.items():
        b = pinned(dev, path, sha)
        if path.endswith('.pyc'):
            need(b.startswith(MAGIC25), 'not_python25_bytecode', path, Blocked)
            if path[:-1] in want:
                stale += int.from_bytes(b[4:8], 'little') != (dev / path[:-1]).stat().st_mtime_ns // 10**9
    amb = ambiguities(found)
    need(amb == policy['ambiguities'], 'ambiguity_set_changed', '', Blocked)
    selected = sum(p.startswith('res/') and p.endswith('.pyc') for p in want)
    # Timestamps say what a stock 2.5 importer might do on this disk. They are reported, never used to choose.
    return {'status': 'static_match' if select == 'bytecode' else 'ambiguous', 'pinned_code_files': len(want),
            'ambiguities': amb, 'paired_bytecode_older_or_newer_than_source': stale,
            'selection': {'form': select, 'game_modules': selected} if select else None, 'loaded_form': 'unknown'}


# --- fixture profile ---------------------------------------------------------------------------------------------
def profile(work, dev, policy):
    need(work.absolute() == work.resolve(), 'redirected_or_wrong_type', 'profile', Blocked)
    need(plain(lstat(work, 'profile'), True), 'redirected_or_wrong_type', 'profile', Blocked)
    names = listing(work, 'profile')
    need(set(names) <= set(PROFILE), 'unexpected_profile_entry', '', Blocked)
    for rel in PROFILE:
        need(rel in names, 'missing_or_unreadable', rel, Blocked)
    dirs = {d.name for d in os.scandir(work) if d.is_dir(follow_symlinks=False)}
    need(dirs == {'gui', 'entities'}, 'unexpected_profile_entry', '', Blocked)
    files, blobs = {}, {}
    for rel in PROFILE:
        blobs[rel] = b = read(work / rel, rel, 1 << 20)
        if rel == 'paths.xml':
            try:
                files[rel] = paths_xml(b, work, dev)
            except Reject as e:
                files[rel] = {'status': 'rejected', 'code': e.code, 'where': e.where}
        else:
            files[rel] = judge(rel, b, policy)
        files[rel]['sha256'] = hashlib.sha256(b).hexdigest()
    # The scripts open SHOConfig.xml with ResMgr.openSection, not file(). paths.xml excludes the profile, so the
    # shipped copy may be the one read. A differing profile copy is refused rather than resolved.
    if files['SHOConfig.xml']['status'] == 'accepted':
        other = config_values(pinned(dev, 'res/SHOConfig.xml', policy['inputs']['res/SHOConfig.xml']['sha256']))
        clash = [k for k, x in config_values(blobs['SHOConfig.xml']).items() if other[k] != x]
        if clash:
            files['SHOConfig.xml'] |= {'status': 'rejected', 'code': 'conflicting_fields', 'where': ','.join(clash)}
    good = all(r['status'] == 'accepted' for r in files.values())
    save = 'pinned_initial' if files['player.dat']['sha256'] == policy['initial_save_sha256'] else 'other'
    return {'status': 'accepted' if good else 'rejected', 'save': save, 'files': files}


# --- commands ----------------------------------------------------------------------------------------------------
def load_policy(path):
    b = read(path, 'policy.json')
    need(hashlib.sha256(b).hexdigest() == POLICY_SHA256, 'policy_not_pinned', '', Blocked)
    return json.loads(b)


def guarded(f, *a):
    try:
        return f(*a)
    except Reject as e:
        return {'status': 'blocked', 'code': e.code, 'where': e.where}
    except OSError as e:
        return {'status': 'blocked', 'code': type(e).__name__, 'where': ''}


def shipped(dev, policy):
    rows = {}
    for rel, pin in policy['inputs'].items():
        chain(dev, str(PurePosixPath(rel).parent))
        verdict = judge(SHIPPED[rel], pinned(dev, rel, pin['sha256']), policy)
        need(verdict == pin['verdict'], 'verdict_changed', rel, Blocked)
        rows[rel] = verdict
    return {'status': 'static_match', 'files': rows}


def run(repo, profiles, select, policy):
    repo = repo.absolute()
    out = {'schema': 1, 'revision': REV, 'policy_sha256': POLICY_SHA256, 'launch_clearance': False,
           'runtime_observation': 'not_run', 'profiles': []}
    try:
        need(repo == repo.resolve(), 'redirected_or_wrong_type', 'repo', Blocked)
        dev = chain(repo, DEV)
    except Reject as e:
        return out | {'status': 'blocked', 'code': e.code, 'where': e.where}
    out['shipped'] = guarded(shipped, dev, policy)
    out['modules'] = guarded(modules, dev, policy, select)
    out['profiles'] = [{'index': i} | guarded(profile, p.absolute(), dev, policy) for i, p in enumerate(profiles)]
    states = {out['shipped']['status'], out['modules']['status'], *(p['status'] for p in out['profiles'])}
    out['status'] = next((s for s in ('blocked', 'rejected', 'ambiguous') if s in states), 'static_match')
    return out


def pin(repo, literals):
    """Build the policy from local Git objects at the fixed tree, not from the worktree."""
    env = dict(os.environ, GIT_NO_LAZY_FETCH='1', GIT_NO_REPLACE_OBJECTS='1', GIT_TERMINAL_PROMPT='0')

    def git(*args, data=b''):
        return subprocess.run(['git', '--no-optional-locks', *args], cwd=repo, env=env, input=data,
                              capture_output=True, timeout=60, check=True).stdout
    need(git('rev-parse', f'{REV}:{DEV}').strip() == TREE.encode(), 'reference_tree_mismatch', '', Blocked)
    b = read(literals, 'literals')
    need(hashlib.sha256(b).hexdigest() == LITERALS_SHA256, 'content_not_pinned', 'literals', Blocked)
    w1 = json.loads(b)
    oids = {}
    for row in git('ls-tree', '-rz', TREE).split(b'\0'):
        if row:
            info, path = row.split(b'\t', 1)
            path = path.decode()
            if path in SHIPPED or (is_code(path) and path.startswith(tuple(r + '/entities/' for r in ROOTS))):
                oids[path] = info.split()[2]
    data = git('cat-file', '--batch', data=b'\n'.join(oids.values()) + b'\n')
    blobs, p = {}, 0
    for path, oid in oids.items():
        head = data[p:data.index(b'\n', p)]
        name, kind, size = head.split()
        need(name == oid and kind == b'blob', 'reference_object', path, Blocked)
        p += len(head) + 1
        blobs[path] = data[p:p + int(size)]
        p += int(size) + 1
    policy = {'schema': 1, 'revision': REV, 'dev_tree': TREE, 'literals_sha256': LITERALS_SHA256,
              'initial_save_sha256': next(r['sha256'] for r in w1['results'] if r['set'] == 'saharr_test_2' and r['file'] == 'player.dat'),
              'space_bounds': w1['space_chunk_bounds'], 'shapes': {k: w1['shapes'][k] for k in sorted(set(SHIPPED.values()))},
              'code': {k: hashlib.sha256(v).hexdigest() for k, v in sorted(blobs.items()) if is_code(k)}}
    policy['ambiguities'] = ambiguities(policy['code'])
    policy['inputs'] = {k: {'sha256': hashlib.sha256(blobs[k]).hexdigest(), 'verdict': judge(kind, blobs[k], policy)}
                        for k, kind in sorted(SHIPPED.items())}
    return json.dumps(policy, sort_keys=True, separators=(',', ':')).encode() + b'\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--policy', type=Path, default=Path(__file__).resolve().parent / 'policy.json')
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('check')
    c.add_argument('--repo', type=Path, required=True)
    c.add_argument('--profile', type=Path, action='append', default=[])
    c.add_argument('--select', choices=('bytecode',), help='state that pinned bytecode is the static reference form')
    c = sub.add_parser('literal')
    c.add_argument('--kind', required=True, choices=('offline.txt', *sorted(set(SHIPPED.values()))))
    c.add_argument('file', type=Path)
    c = sub.add_parser('pin')
    c.add_argument('--repo', type=Path, required=True)
    c.add_argument('--literals', type=Path, required=True)
    c.add_argument('--out', type=Path, required=True)
    a = ap.parse_args()
    try:
        if a.cmd == 'pin':
            b = pin(a.repo, a.literals)
            with a.out.open('xb') as f:
                f.write(b)
            print(hashlib.sha256(b).hexdigest())
            return 0
        policy = load_policy(a.policy)
        r = run(a.repo, a.profile, a.select, policy) if a.cmd == 'check' else judge(a.kind, read(a.file, 'input', 1 << 20), policy)
    except (Reject, OSError) as e:
        r = {'status': 'blocked', 'code': getattr(e, 'code', type(e).__name__), 'where': getattr(e, 'where', '')}
    print(json.dumps(r, indent=1, sort_keys=True))
    return {'static_match': 0, 'accepted': 0, 'rejected': 1, 'ambiguous': 2}.get(r['status'], 3)


if __name__ == '__main__':
    raise SystemExit(main())
