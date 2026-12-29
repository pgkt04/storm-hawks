"""Bounded, non-evaluating readers for the offline inputs the 2008 scripts pass to eval.

    python -I -B literal_schema.py --repo REPO --out FILE [--profile DIR ...]
    python -I -B literal_schema.py --self-test

A hand-written recursive-descent reader accepts only the literal forms these files use. It has no names,
calls, attributes, operators, comprehensions, implicit concatenation or string prefixes, and it bounds
bytes, depth, nodes, digits and string length before building a value. Files are never written or repaired.
Errors carry a code and position, never file content.
"""
import argparse
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from script_effects import DEV, REV, Bad, find, load, packed, scan  # noqa: E402


class Reject(ValueError):
    def __init__(self, code, where=''):
        super().__init__(code, where)
        self.code, self.where = code, where


def need(ok, code, where=''):
    if not ok:
        raise Reject(code, where)


NUM = re.compile(rb'-?(0|[1-9][0-9]*)(\.[0-9]+)?(e[+-]?[0-9]{1,3})?(L)?')
ESC = {b'n': '\n', b't': '\t', b'r': '\r', b'\\': '\\', b"'": "'", b'"': '"'}
TAIL = re.compile(rb'[A-Za-z0-9_.]')


def literal(b, size, depth, nodes, comments=False):
    """One Python 2.5 repr-style literal: dict, list, tuple, str, int, finite float, True, False, None."""
    need(len(b) <= size, 'size')
    p = count = 0

    def space():
        nonlocal p
        while p < len(b):
            if b[p] in b' \t\r\n':
                p += 1
            elif comments and b[p] == 35:
                e = b.find(b'\n', p)
                p = len(b) if e < 0 else e
            else:
                return

    def text():
        nonlocal p
        q, start, out = b[p:p + 1], p, []
        p += 1
        while True:
            need(p < len(b), 'unterminated_string', start)
            c = b[p:p + 1]
            p += 1
            if c == q:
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
                out.append(c.decode())
            need(len(out) <= 1024, 'string_length', start)

    def items(end, level, pair):
        nonlocal p
        out = []
        comma = False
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
            rows, _ = items(b'}', level + 1, True)
            out = {}
            for k, v in rows:
                need(type(k) in (str, int), 'key_type', at)
                need(k not in out, 'duplicate_key', at)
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
            if b.startswith(word, p) and not TAIL.match(b, p + len(word)):
                p += len(word)
                return v
        m = NUM.match(b, p)
        need(m and not TAIL.match(b, m.end()), 'not_a_literal', p)
        need(len(m[0]) <= 24, 'digits', p)
        p = m.end()
        if m[2] or m[3]:
            need(not m[4], 'not_a_literal', at)
            v = float(m[0])
            need(abs(v) < 1e300, 'not_finite', at)
            return v
        return int(m[0].rstrip(b'L'))

    v = value(1)
    space()
    need(p == len(b), 'trailing_data', p)
    return v


# --- declarative shapes ------------------------------------------------------------------------------------------
# int [lo, hi] | num [lo, hi] | str [lo, hi, regex] | enum [...] | list/map [.., max] | tuple [shape, n] | record
U8 = ['int', 0, 255]
APPEARANCE = {'eyeColour': U8, 'skinColour': U8, 'hairColour1': U8, 'hairColour2': U8, 'clothesColour1': U8,
              'clothesColour2': U8, 'species': ['int', 0, 2], 'gender': ['int', 0, 1], 'hair': ['int', 0, 2],
              'class': ['int', 0, 5], 'clothes': ['int', 0, 2]}
NAME = ['str', 1, 15, r'[ -~]+']


def shapes(item_ids):
    item = {'prototype_id': ['enum', sorted(item_ids)], 'colour1': U8, 'colour2': U8, 'condition': ['int', 0, 65535],
            'socketCode': ['int', 1, 1]}
    record = {'name': NAME, 'class': APPEARANCE['class'], 'data': ['record', APPEARANCE | {'name': NAME}, {}],
              'offline': ['record', {'gold': ['int', 0, 4294967295],
                                     'inventory_equipped': ['list', ['record', item | {'inventoryLocation': ['int', 0, 0]}, {}], 1],
                                     'inventory_bag': ['list', ['record', item | {'inventoryLocation': ['int', 16, 255]}, {}], 240]}, {}]}
    label = ['record', {'bounds': ['tuple', ['num', 0, 1], 4], 'text_align': ['num', 0, 1],
                        'font': ['enum', ['Bronic_14', 'Bronic_17', 'Bronic_27', 'tos_pp']]},
             {'behaviour': ['enum', ['squeeze', 'wrap']], 'line_padding': ['int', 0, 16], 'handle_clicks': ['bool']}]
    sprite = ['record', {'sheet': ['str', 0, 32, r'(maps/[a-z0-9_]+)?'], 'tiles': ['tuple', ['int', 1, 16], 2],
                         'rect': ['tuple', ['int', 0, 4096], 4]},
              {'labels': ['map', ['str', 1, 32, r'[a-z_]+'], label, 16]}]
    vector = ['tuple', ['num', -1000, 1000], 3]
    particle = ['record', {'name': ['str', 1, 64, r'[A-Za-z0-9_]+'], 'attachTo': ['str', 1, 64, r'[A-Za-z0-9_]+'],
                           'startDelay': ['num', 0, 60], 'timeToLive': ['num', 0, 60], 'offset': vector, 'direction': vector}, {}]
    return {
        'player.dat': ['record', record, {}],
        'gui/common.bsd': ['record', {'sheets': ['map', ['str', 1, 32, r'maps/[a-z0-9_]+'], ['tuple', ['int', 1, 4096], 2], 16],
                                      'sprites': ['map', ['str', 0, 32, r'[A-Za-z0-9_]*'], sprite, 512]}, {}],
        'entities/client/particles.bpf': ['map', ['str', 1, 64, r'[A-Za-z0-9_]+'], ['record', {
            'name': ['str', 1, 64, r'[A-Za-z0-9_]+']}, {'emotion': ['enum', ['Happy', 'Sad', 'Normal']],
                                                      'particles': ['tuple*', particle, 16]}], 64],
        'offline.txt': {'line1': ['enum', ['saharr_test_2', 'cave_track']], 'line2': ['optional', ['tuple', ['num', -1000, 1000], 3]]},
        'SHOConfig.xml': [['save_login_name', ['enum', ['True', 'False']]], ['login_name', ['str', 0, 15, r'[ -~]*']],
                          ['sound_flag', ['enum', ['On', 'Off']]]],
        'gui/*.gui script': ['enum', ['"Startup.Startup"']],
        'defs PYTHON default': ['enum', ['{}']],
        'engine_config.xml personality': ['enum', ['BWPersonality']],
    }


# Where each bound comes from. "policy" marks a limit chosen here, not found in the package.
EVIDENCE = {
    'colours, species, hair, gender, class storage': 'UINT8 in res/entities/defs/alias.xml AVATAR_APPEARANCE',
    'species 0..2, gender 0..1, hair 0..2, class 0..5, clothes 0..2': 'NAMES tuple lengths, Bitcasters/layers/CharCreation.pyc',
    'name <= 15': 'DatabaseLength 15, Avatar.def Properties/name; the offline creation path does not enforce it',
    'name printable ASCII, no duplicates': 'policy; lookups return the first match by name',
    'gold': 'UINT32, Avatar.def Properties/gold',
    'items': 'ITEM_INFO in alias.xml (UINT8, UINT16) and ITEM_MAP keys in entities/common/items.pyc',
    'slot 0 equipped, 16..255 bag': 'WEAR_SLOTS has one named slot of 16; TOTAL_SLOT_COUNT 256, InventoryItem.pyc',
    'socketCode 1 only': 'policy; all shipped items use 1 and every offline writer inserts 1',
    '1..5 records': 'assert charcount in range(1, 6), Bitcasters/layers/CharSelection.pyc; mode keeps the last 5',
    'offline.txt spaces': 'BWPersonality spacePosMap keys that also exist under res/spaces',
    'offline.txt X/Z': 'space.settings bounds times 100 m chunks (chunk size is an engine convention, not checked here)',
    'offline.txt Y': 'policy',
    'bytes, depth, node, sprite and label limits': 'policy, above shipped maxima',
    'fonts, behaviours, emotions': 'values present in shipped files; Normal is the AnimationWrapper default',
}


def check(shape, v, path=''):
    kind = shape[0]
    if kind == 'int':
        need(type(v) is int, 'type', path)
        need(shape[1] <= v <= shape[2], 'range', path)
    elif kind == 'num':
        need(type(v) in (int, float), 'type', path)
        need(shape[1] <= v <= shape[2], 'range', path)
    elif kind == 'bool':
        need(type(v) is bool, 'type', path)
    elif kind == 'str':
        need(type(v) is str, 'type', path)
        need(shape[1] <= len(v) <= shape[2], 'length', path)
        need(re.fullmatch(shape[3], v), 'charset', path)
    elif kind == 'enum':
        need(type(v) is type(shape[1][0]) and v in shape[1], 'enum', path)
    elif kind in ('list', 'tuple*'):
        need(type(v) is (list if kind == 'list' else tuple), 'type', path)
        need(len(v) <= shape[2], 'count', path)
        for i, x in enumerate(v):
            check(shape[1], x, f'{path}[{i}]')
    elif kind == 'tuple':
        need(type(v) is tuple and len(v) == shape[2], 'type', path)
        for i, x in enumerate(v):
            check(shape[1], x, f'{path}[{i}]')
    elif kind == 'map':
        need(type(v) is dict, 'type', path)
        need(len(v) <= shape[3], 'count', path)
        for i, (k, x) in enumerate(v.items()):
            check(shape[1], k, f'{path}.key{i}')
            check(shape[2], x, f'{path}.{k}')
    elif kind == 'record':
        need(type(v) is dict, 'type', path)
        need(not shape[1].keys() - v.keys(), 'missing_field', path)
        need(not v.keys() - shape[1].keys() - shape[2].keys(), 'unknown_field', path)
        for k, x in v.items():
            check(shape[1].get(k) or shape[2][k], x, f'{path}.{k}'.lstrip('.'))
    else:
        raise AssertionError(kind)


# --- readers -----------------------------------------------------------------------------------------------------
def player(b, shape):
    """All rows are read before any verdict; the caller must refuse to rewrite when one row is rejected."""
    need(len(b) <= 262144, 'size')
    need(b.endswith(b'\n'), 'unterminated_last_record')
    raw = b[:-1].split(b'\n')
    need(1 <= len(raw) <= 5, 'record_count')
    rows, names = [], []
    legacy_ok = APPEARANCE.keys() | {'gold'}
    for i, line in enumerate(raw):
        line = line.removesuffix(b'\r')
        row = {'row': i, 'shape': 'canonical', 'notes': []}
        try:
            v = literal(line, 65536, 4, 4096)
            need(type(v) is dict, 'type')
            extra = v.keys() - {'name', 'class', 'data', 'offline'}
            if extra and extra <= legacy_ok and type(v.get('data')) is dict and type(v.get('offline')) is dict:
                row['shape'] = 'legacy_flat'
                same = [k for k in extra - {'gold'} if type(v[k]) is type(v['data'].get(k)) and v[k] == v['data'][k]]
                row['duplicated_fields'] = len(same)
                row['notes'] += [f'conflict:{k}' for k in sorted(extra - {'gold'} - set(same))]
                if 'gold' in extra:
                    check(['int', 0, 4294967295], v['gold'], 'gold')
                    if v['gold'] != v['offline'].get('gold'):
                        row['notes'].append(f"conflict:gold top={v['gold']} offline={v['offline'].get('gold')}")
                v = {k: x for k, x in v.items() if k not in extra}
            check(shape, v)
            need(v['name'] == v['data']['name'] and v['class'] == v['data']['class'], 'identity_mismatch')
            slots = [x['inventoryLocation'] for x in v['offline']['inventory_bag']]
            need(len(slots) == len(set(slots)), 'duplicate_slot', 'offline.inventory_bag')
            names.append(v['name'])
            row['status'] = 'needs_migration' if row['shape'] != 'canonical' else 'accepted'
            row['items'] = len(slots) + len(v['offline']['inventory_equipped'])
        except Reject as e:
            row |= {'status': 'rejected', 'code': e.code, 'where': str(e.where)}
        rows.append(row)
    need(len(names) == len(set(names)), 'duplicate_name')
    order = ['accepted', 'needs_migration', 'rejected']
    return {'status': order[max(order.index(r['status']) for r in rows)], 'rows': rows}


def sprites(b, shape):
    v = literal(b, 65536, 7, 16384)
    check(shape, v)
    notes = []
    for n, s in v['sprites'].items():
        (x, y, w, h), (cols, rows) = s['rect'], s['tiles']
        if s['sheet']:
            need(s['sheet'] in v['sheets'], 'unknown_sheet', n)
            sw, sh = v['sheets'][s['sheet']]
            if x + w > sw or y + h > sh:
                notes.append(f'rect_outside_sheet:{n}')
            if w <= 2 * cols or h <= 2 * rows:
                notes.append(f'tile_not_larger_than_border:{n}')
        if w % cols or h % rows:
            notes.append(f'rect_not_divisible_by_tiles:{n}')
        for k, r in s.get('labels', {}).items():
            q = r['bounds']
            if q[0] + q[2] > 1 or q[1] + q[3] > 1:
                notes.append(f'label_outside_sprite:{n}.{k}')
    need('' in v['sprites'], 'missing_empty_sprite')
    return {'status': 'violations' if notes else 'accepted', 'notes': notes, 'sheets': len(v['sheets']),
            'sprites': len(v['sprites']), 'names': sorted(v['sprites'])}


def particles(b, shape):
    v = literal(b, 65536, 6, 4096, comments=True)
    check(shape, v)
    for k, x in v.items():
        need(x['name'] == k, 'name_differs_from_key', k)
    return {'status': 'accepted', 'entries': len(v), 'with_particles': sum('particles' in x for x in v.values())}


def marker(b, bounds):
    need(len(b) <= 256, 'size')
    rows = b.replace(b'\r\n', b'\n').split(b'\n')
    if rows[-1] == b'' and len(rows) > 1:
        rows.pop()
    need(len(rows) <= 2, 'extra_lines')
    try:
        space = rows[0].decode('ascii')
    except UnicodeDecodeError:
        raise Reject('enum', 'line1') from None
    need(space in bounds, 'enum', 'line1')
    if len(rows) == 2:
        v = literal(rows[1], 128, 2, 4)
        check(['tuple', ['num', -1000, 1000], 3], v, 'line2')
        x0, x1, y0, y1 = bounds[space]
        need(100 * x0 <= v[0] < 100 * (x1 + 1) and 100 * y0 <= v[2] < 100 * (y1 + 1), 'outside_space', 'line2')
    return {'status': 'accepted', 'space': space, 'position': len(rows) == 2}


def config(b, shape):
    need(len(b) <= 4096, 'size')
    try:
        sec = packed(b)
    except (Bad, ValueError, KeyError, IndexError, struct.error):
        raise Reject('packed') from None
    need([n for n, _, _ in sec] == [n for n, _ in shape], 'field_order')     # scripts read child(0..2) by position
    for (n, t, v), (_, s) in zip(sec, shape):
        need(t in (1, 5), 'type', n)                                       # 5: base64 text stored as raw bytes
        check(s, v, n)
    return {'status': 'accepted', 'types': {n: t for n, t, _ in sec}}


def attempt(f, *a):
    try:
        return f(*a)
    except Reject as e:
        return {'status': 'rejected', 'code': e.code, 'where': str(e.where)}


def reference(repo):
    dev = repo / DEV
    items = scan(load((dev / 'res/entities/common/items.pyc').read_bytes()), 'items')[2]['ITEM_MAP'].value
    bounds = {}
    for d in sorted((dev / 'res/spaces').iterdir()):
        sec = {p: v for p, _, v in find(packed((d / 'space.settings').read_bytes()))}
        bounds[d.name] = [sec['bounds/' + k] for k in ('minX', 'maxX', 'minY', 'maxY')]
    return dev, items, bounds


def audit(repo, profiles):
    dev, items, bounds = reference(repo)
    sh = shapes(items)
    readers = {'player.dat': player, 'gui/common.bsd': sprites, 'entities/client/particles.bpf': particles,
               'SHOConfig.xml': config}
    rows = []
    for label, root in [('shipped', dev / 'res'), *((p.name, p) for p in profiles)]:
        for rel, f in readers.items():
            b = (root / rel).read_bytes()
            rows.append({'set': label, 'file': rel, 'bytes': len(b), 'sha256': hashlib.sha256(b).hexdigest()} | attempt(f, b, sh[rel]))
        if label != 'shipped':
            b = (root / 'offline.txt').read_bytes()
            rows.append({'set': label, 'file': 'offline.txt', 'bytes': len(b)} | attempt(marker, b, bounds))
    b = (dev / 'res/SHODefaultConfig.xml').read_bytes()
    rows.append({'set': 'shipped', 'file': 'SHODefaultConfig.xml', 'bytes': len(b)} | attempt(config, b, sh['SHOConfig.xml']))
    natives = json.loads((Path(__file__).resolve().parent / 'script_effects.json').read_text())
    for r in natives['native_eval_inputs']:
        kind = ('gui/*.gui script' if r['path'].endswith('/script') else 'engine_config.xml personality'
                if r['path'] == 'personality' else 'defs PYTHON default')
        for v in [r['value']] if kind != 'defs PYTHON default' else r['default']:
            rows.append({'set': 'shipped', 'file': r['file'], 'field': r['path']} |
                        attempt(lambda v=v, kind=kind: check(sh[kind], v) or {'status': 'accepted'}))
    names = next(r.pop('names') for r in rows if r['file'] == 'gui/common.bsd')
    for r in rows:
        r.pop('names', None)
    used = natives['layer_sprites']
    return {'schema': 1, 'revision': REV, 'scope': 'static format check; no write, repair or launch clearance',
            'shapes': sh, 'evidence': EVIDENCE, 'space_chunk_bounds': bounds, 'results': rows,
            'layer_sprites_missing_from_bsd': {k: v for k, v in used.items() if k not in names},
            'bsd_sprites_without_literal_layer_use': len(set(names) - used.keys())}


def self_test():
    sh = shapes([1, 2])
    look = {k: 0 for k in APPEARANCE} | {'name': 'A'}
    it = dict(prototype_id=1, colour1=0, colour2=255, condition=0, socketCode=1, inventoryLocation=16)
    good = {'name': 'A', 'class': 0, 'data': look, 'offline': {'gold': 0, 'inventory_bag': [it], 'inventory_equipped': []}}
    enc = lambda *r: b''.join(repr(x).encode() + b'\n' for x in r)

    def mut(path, v):
        r = json.loads(json.dumps(good))
        o = r
        for k in path[:-1]:
            o = o[k]
        o[path[-1]] = v
        return enc(r)

    lit = lambda b: literal(b, 1000, 4, 50)
    ply = lambda b: player(b, sh['player.dat'])
    bounds = {'saharr_test_2': [-10, 9, -10, 9]}
    mark = lambda b: marker(b, bounds)
    flat = lambda **k: enc(good | k)

    def cfg(rows):
        names = b''.join(n.encode() + b'\0' for n, _, _ in rows)
        head, body, end = struct.pack('<hI', len(rows), 0x10000000), b'', 0
        for i, (_, t, d) in enumerate(rows):
            end += len(d)
            head += struct.pack('<hI', i, end | t << 28)
            body += d
        return config(b'EN\xa1b\0' + names + b'\0' + head + body, sh['SHOConfig.xml'])
    ok = [('save_login_name', 5, bytes.fromhex('4ebb9e')), ('login_name', 1, b''), ('sound_flag', 1, b'On')]
    accept = [
        (lit, b"{'a': [1, -2.5, 5000L, True, None, (1,), ()], 'b': '\\x41\\n'}"), (ply, enc(good)),
        (ply, enc(good).replace(b'\n', b'\r\n')), (mark, b'saharr_test_2'), (mark, b'saharr_test_2\r\n(-165, 0, 365.5)\r\n'),
        (cfg, ok), (cfg, [('save_login_name', 1, b'False'), *ok[1:]])]
    reject = [
        (lit, b"__import__('os')", 'not_a_literal'), (lit, b'[].append', 'trailing_data'), (lit, b'1+1', 'trailing_data'),
        (lit, b"'a' 'b'", 'trailing_data'), (lit, b"u'a'", 'not_a_literal'), (lit, b'{1}', 'colon'), (lit, b'(1)', 'parenthesised_scalar'),
        (lit, b'[1 2]', 'separator'), (lit, b'[,]', 'not_a_literal'), (lit, b'010', 'not_a_literal'), (lit, b'0x10', 'not_a_literal'),
        (lit, b'1e999', 'not_finite'), (lit, b'1.#INF', 'not_a_literal'), (lit, b'nan', 'not_a_literal'), (lit, b'9' * 40, 'digits'),
        (lit, b"{'a':1,'a':2}", 'duplicate_key'), (lit, b'[[[[[1]]]]]', 'depth'), (lit, b'[' + b'1,' * 60 + b']', 'nodes'),
        (lit, b"'\x00'", 'raw_byte_in_string'), (lit, b"'\\q'", 'escape'), (lit, b"'a", 'unterminated_string'), (lit, b'Truee', 'not_a_literal'),
        (lit, b'1 # x', 'trailing_data'), (lit, b' ' * 1001, 'size'), (lit, b'', 'not_a_literal'), (lit, b'[1', 'separator'),
        (ply, enc(good)[:-1], 'unterminated_last_record'), (ply, enc(good, good), 'duplicate_name'),
        (ply, enc(*[good | {'name': c} for c in 'ABCDEF']), 'record_count'),
        (mark, b'short_track', 'enum'), (mark, b'', 'enum'), (mark, b'saharr_test_2\n(0, 0, 1000)', 'outside_space'),
        (mark, b'saharr_test_2\n(0, 0)', 'type'), (mark, b'saharr_test_2\nopen("x")', 'not_a_literal'),
        (mark, b'saharr_test_2\n\n\n', 'extra_lines'), (cfg, [ok[1], ok[0], ok[2]], 'field_order'),
        (cfg, [*ok[:2], ('sound_flag', 1, b'on')], 'enum'), (cfg, [('save_login_name', 4, b'\1'), *ok[1:]], 'type')]
    rows = [
        (mut(['data', 'skinColour'], 256), 'range'), (mut(['data', 'gender'], True), 'type'), (mut(['data', 'hair'], 1.0), 'type'),
        (mut(['offline', 'gold'], -1), 'range'), (mut(['offline', 'gold'], 1 << 32), 'range'), (mut(['name'], ''), 'length'),
        (mut(['name'], 'B'), 'identity_mismatch'), (mut(['data', 'name'], 'x' * 16), 'length'), (mut(['class'], 'Unknown'), 'type'),
        (mut(['offline', 'inventory_bag', 0, 'inventoryLocation'], 15), 'range'), (mut(['extra'], 0), 'unknown_field'),
        (mut(['offline', 'inventory_bag', 0, 'prototype_id'], 3), 'enum'), (mut(['offline', 'inventory_bag'], [it, it]), 'duplicate_slot'),
        (mut(['offline', 'inventory_bag', 0, 'socketCode'], 2), 'range'), (b"'Raven'\n", 'type'), (b"{'name': 'A'}\n", 'missing_field')]
    for f, b in accept:
        r = f(b)
        need(f is lit or r['status'] == 'accepted', 'self_test', f'{r} for a valid input')
    for f, b, code in reject:
        try:
            f(b)
        except Reject as e:
            need(e.code == code, 'self_test', f'{e.code} for {code}')
        else:
            raise Reject('self_test', 'accepted ' + code)
    for b, code in rows:
        r = ply(b)
        need(r['status'] == 'rejected' and r['rows'][0]['code'] == code, 'self_test', f"{r['rows'][0]} for {code}")
    r = ply(flat(gold=7, hair=0))
    need(r['status'] == 'needs_migration' and r['rows'][0]['notes'] == ['conflict:gold top=7 offline=0'], 'self_test', 'legacy')
    r = ply(flat(hair=1))
    need(r['rows'][0]['notes'] == ['conflict:hair'], 'self_test', 'legacy conflict')
    return {'accepted': len(accept), 'rejected': len(reject) + len(rows), 'legacy': 2}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--repo', type=Path)
    ap.add_argument('--out', type=Path)
    ap.add_argument('--profile', type=Path, action='append', default=[])
    ap.add_argument('--self-test', action='store_true')
    a = ap.parse_args()
    if a.self_test:
        print(json.dumps(self_test()))
        return 0
    if not (a.repo and a.out):
        ap.error('--repo and --out are required')
    r = audit(a.repo, a.profile)
    a.out.write_text(json.dumps(r, indent=1, sort_keys=True) + '\n', newline='\n')
    for x in r['results']:
        print(x['set'], x['file'], x['status'], x.get('code', ''), len(x.get('notes', ())))
    return 1 if any(x['status'] == 'rejected' for x in r['results']) else 0


if __name__ == '__main__':
    raise SystemExit(main())
