"""Offline static dependency inventory. python -I -B manifest.py REPO OUTPUT BINDINGS_TSV
Only reads SHA-pinned data. No package execution, imports or Python object loaders.
"""
import argparse
import collections as co
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
W0 = 'runs/sho-wave0-913311e/output'
RES = 'Storm Hawks Sky Race/dev/res'
PIN = {
    'source-selection.tsv': 'fd4bfcdd09bd15237e55456b9eb99adf286f25f7155fcb522d120efd6fdef33e',
    'script-host-sites.tsv': 'c3e20d70fbb86c836982d09b3ff4447b0081a38a878219645e2b1aa7c4ed945e',
    'native-bindings.tsv': 'da2fed800f834138eb87cd811c41b3c34816dfdb51e1f92c9960da8ec1b150e0',
}
EXT_PIN = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
CONFIG = {
    'engine_config.xml': '0bef5bedd2fdb5f630ad3135498f2f699bb839017fc50b8cba7dfd9e9cb06822',
    'scripts_config.xml': '653e00e8a28ad62ce09d51c7a0cb2d291f88d81ef82cdcc11bb2ef2b1c2b6905',
    'entities/entities.xml': 'a1fc7cf793dced7b3582c2837041b832fc1adb54533384bafa054ad2cb7a1839',
    'entities/defs/Avatar.def': 'cb76cd0707a8a9f1bd5ca97d5bbd5bcd9519a7f40f20f8dc9998e117c0be06bf',
}
HOST = {'BigWorld', 'Math', 'GUI', 'Pixie', 'ResMgr'}
ROOT = 'entities/client/'
MODE = 'Bitcasters/mode/'
LAYER = 'Bitcasters/layers/'
LOAD = {101, 116, 124, 136}  # NAME, GLOBAL, FAST, DEREF
STORE = {90, 97, 125, 137}
CALL = {131: 0, 140: 1, 141: 1, 142: 2}


def data(path, expected):
    if path.stat().st_size > 2**20:
        raise ValueError(path)
    b = path.read_bytes()
    if hashlib.sha256(b).hexdigest() != expected:
        raise ValueError(f'pin mismatch: {path}')
    return b


def packed(buf):
    # Packed sections: string indices, then bounded child spans from cumulative
    # offsets relative to the containing section's payload. Type 0 nests sections.
    if buf[:5] != bytes.fromhex('454ea16200'):
        raise ValueError('packed section header')
    start = buf.index(b'\0\0', 5) + 2
    names = buf[5:start-2].decode('ascii').split('\0')
    def walk(pos, limit, parent):
        count, own = struct.unpack_from('<HI', buf, pos)
        base = pos + 6 + 6*count
        low = base + (own & 0xfffffff)
        if not base <= low <= limit:
            raise ValueError('packed section size')
        for j in range(count):
            at = pos + 6 + 6*j
            idx, end = struct.unpack_from('<HI', buf, at)
            path = parent+'/'+names[idx]
            typ, high = end >> 28, base + (end & 0xfffffff)
            if not low <= high <= limit:
                raise ValueError('packed child span')
            yield path, at, typ, low, high
            if typ == 0:
                yield from walk(low, high, path)
            low = high
        if low != limit:
            raise ValueError('packed trailing bytes')
    yield from walk(start, len(buf), '')


def declarations(repo):
    configs, entities, methods = {}, [], {}
    for file, sha in CONFIG.items():
        buf = data(repo/RES/file, sha)
        for path, at, typ, lo, hi in packed(buf):
            if file == 'entities/entities.xml' and path.count('/') == 1:
                entities.append(path[1:])
            elif file == 'entities/defs/Avatar.def':
                parts = path[1:].split('/')
                if parts[0] not in ('BaseMethods','CellMethods') or len(parts) < 2:
                    continue
                key = '.'.join(parts[:2])
                if len(parts) == 2:
                    methods[key] = dict(entry=hex(at), arg_count=0, exposed=False)
                elif parts[2:] == ['Arg']:
                    methods[key]['arg_count'] += 1
                elif parts[2:] == ['Exposed']:
                    methods[key].update(exposed=True, exposed_entry=hex(at))
            elif path in ('/personality', '/player/entityType', '/player/startDirection'):
                configs[path] = dict(file=file, entry=hex(at), payload=hex(lo), type=typ)
                if path != '/player/startDirection':
                    configs[path]['name'] = buf[lo:hi].decode('ascii')
    return configs, entities, methods


# Restricted record reader for this pinned 2.5 corpus. Preserve positions, names,
# small integers and strings; skip numeric payloads not used in the analysis.
Record = co.namedtuple('Record', 'start flags code consts names locals closure name line lines')
Insn = co.namedtuple('Insn', 'pos line op arg value')


class Reader:
    def __init__(self, b):
        self.buf, self.pos, self.refs = b, 0, []
        if self.take(8)[:4] != b'\xb3\xf2\r\n':
            raise ValueError('not a 2.5 file')

    def take(self, n):
        p = self.pos
        if not 0 <= n <= len(self.buf) - p:
            raise ValueError('record length')
        self.pos += n
        return self.buf[p:p+n]

    def num(self):
        return struct.unpack('<i', self.take(4))[0]

    def item(self, depth=0):
        if depth > 50:
            raise ValueError('record nesting')
        start = self.pos
        tag = self.take(1)
        if tag == b'c':
            self.take(12)
            flags = self.num()
            body, const, names, loc, free, cell, _, name = [self.item(depth+1) for _ in range(8)]
            return Record(start, flags, body, const, names, loc, cell+free, name.decode('ascii'),
                          self.num(), self.item(depth+1))
        if tag == b'(':
            n = self.num()
            if not 0 <= n <= len(self.buf) - self.pos:
                raise ValueError('tuple length')
            return tuple(self.item(depth+1) for _ in range(n))
        if tag == b'R':
            i = self.num()
            if not 0 <= i < len(self.refs):
                raise ValueError('reference')
            return self.refs[i]
        if tag in (b't', b's', b'u'):
            b = self.take(self.num())
            if tag == b't':
                self.refs.append(b)
            return b
        if tag == b'i':
            return self.num()
        if tag == b'l':
            self.take(abs(self.num())*2)
        elif tag in (b'I', b'g', b'y'):
            self.take(16 if tag == b'y' else 8)
        elif tag in (b'x', b'f'):
            for _ in range(2 if tag == b'x' else 1):
                self.take(self.take(1)[0])
        elif tag not in (b'N', b'F', b'T', b'.'):
            raise ValueError(f'unexpected tag at {start}')
        return None


def instructions(c):
    pos, line, mark, k = 0, c.line, 0, 0
    while pos < len(c.code):
        while k < len(c.lines) and mark + c.lines[k] <= pos:
            mark += c.lines[k]
            line += c.lines[k+1]
            k += 2
        here, op, arg, value = pos, c.code[pos], None, None
        pos += 1
        if op >= 90:
            if op == 143:
                raise ValueError('unhandled EXTENDED_ARG')
            arg = struct.unpack_from('<H', c.code, pos)[0]
            pos += 2
        if op == 100:
            value = c.consts[arg]
        elif op in LOAD | STORE | {95, 96, 105, 107, 108}:
            pool = c.locals if op in (124, 125) else c.closure if op >= 135 else c.names
            value = pool[arg].decode('ascii')
        yield Insn(here, line, op, arg, value)


def scopes(c, name=''):
    yield name or '<module>', c, list(instructions(c))
    for child in c.consts:
        if isinstance(child, Record):
            yield from scopes(child, (name + '.' if name else '') + child.name)


# Identify expression producers by matching contiguous instruction patterns
# backwards. Never infer a stack across a branch, loop, exception or shuffle.
# Keep a '?' when an argument could not be bounded without flow analysis.
def expressions(seq):
    trees = {}
    for i, ins in enumerate(seq):
        op, arg = ins.op, ins.arg
        if op in LOAD | {100, 104, 135}:
            n = 0
        elif op in CALL:
            n = 1 + (arg & 255) + 2*(arg >> 8) + CALL[op]
        elif op in {105, 10, 11, 12, 13, 15, 30, 68}:
            n = 1
        elif op in {19, 20, 21, 22, 23, 24, 25, 26, 27, 31, 32, 62, 63, 64, 65, 66, 106}:
            n = 2
        elif op == 33:
            n = 3
        elif op in (102, 103, 133):
            n = arg
        elif op in (132, 134):
            n = 1 + arg + (op == 134)
        elif op == 60 and i-1 in trees:
            # CPython 2.5 dict literal: BUILD_MAP, repeated
            # DUP_TOP <value> ROT_TWO <key> STORE_SUBSCR. Not a general store.
            rot = trees[i-1][0]-1
            if rot > 0 and seq[rot].op == 2 and rot-1 in trees:
                dup = trees[rot-1][0]-1
                if dup > 0 and seq[dup].op == 4 and dup-1 in trees:
                    start = trees[dup-1][0]
                    if seq[start].op == 104:
                        trees[i] = (start, ())
            continue
        else:
            continue
        children, p = [], i
        while len(children) < n and p-1 in trees:
            children.append(p-1)
            p = trees[p-1][0]
        if len(children) == n:
            trees[i] = (p, tuple(reversed(children)))
    return trees


def shape(seq, trees, i):
    if i not in trees:
        return '?'
    ins, args = seq[i], trees[i][1]
    if ins.op in LOAD:
        return ins.value
    if ins.op == 105:
        return shape(seq, trees, args[0]) + '.' + ins.value
    if ins.op in CALL:
        return shape(seq, trees, args[0]) + '()'
    if ins.op == 25:
        return shape(seq, trees, args[0]) + '[]'
    if ins.op in (132, 134):
        return '<function>'
    return '<expr>'


# Qualify the deliberately scoped review roots. These are candidates, not
# claims of execution. Include nested callbacks, not unrelated sibling methods.
# Eager module/class dependencies are added below, separately from methods.
PHASES = {
    'shared_import_effects': {'Bitcasters/CharCreationColours': 'hex'},
    '01_init': {
        'BWPersonality': 'init start', 'KeyHandler': 'KeyHandler.__init__',
        'Startup': 'Startup.__init__ Startup.fade Startup.setProgress Startup.onLoad Startup.onBound Console.__init__',
        'ConnectionManager': 'ConnectionManager.__init__', 'Sound': 'InitSound',
        'Bitcasters/Const': 'addGeometry',
    },
    '02_local': {
        'BWPersonality': 'enterGame', 'Bitcasters/mode/cursor': '_cursor_impl._mouse',
        MODE+'Prelogin': 'FakeAccount.__init__ FakeAccount.loaded FakeAccount.selectCharacters',
        'ConnectionManager': 'ConnectionManager.makeScene', 'Bitcasters/Const': 'addViewer',
        'CharCreationScene': '*', 'SpaceViewer': '*', 'Cameras': '_setCamera AimCursorCameraTo',
    },
    '03_select': {
        MODE+'CharSelection': '_load_offline_characters _coerce_char CharSelection.__init__ CharSelection._load_and_apply CharSelection._refresh_later CharSelection.click_done',
        LAYER+'CharSelection': 'Layer.preinit Layer.postinit Layer.click_char',
    },
    '04_spawn': {'BWPersonality': 'EnterOfflineWorld fixCamera', 'Cameras': 'AimCursorCameraAt _setCamera',
                 'entities/common/InventoryItem': 'deserialize serialize'},
    '05_avatar': {
        'Avatar': 'PlayerAvatar.enterWorld Avatar.enterWorld Avatar.refreshEquipment PlayerAvatar.pollForPositions',
        'User': 'User.__init__ User.setupTimeouts User.setVehicle User.ownClient',
        'Cameras': '_setCamera AimFlexiCamAt AimCursorCameraAt', 'Physics': 'attach',
        'Bitcasters/Const': 'isOnline',
        'BipedPhysics': 'BipedPhysics.__init__', 'BikePhysics': 'BikePhysics.__init__',
        'DummyPhysics': 'DummyPhysics.__init__', 'PlanePhysics': 'PlanePhysics.__init__',
    },
    '06_world_ui': {
        MODE+'WorldMode': 'WorldMode.__init__ WorldMode.set_selection', MODE+'handlers': 'movekeyhandler.__init__',
        MODE+'cursor': '_cursor_impl._direction', LAYER+'PlayerStatus': 'Layer.preinit Layer.postinit Layer.update',
        LAYER+'ChatConsole': 'Layer.preinit Layer.postinit Layer.attachTo Layer.getFriendNames',
        'Avatar': 'PlayerAvatar.updateFriendsGUI',
    },
    '07_deferred': {'BWPersonality': 'spawn_console spawn_vendor', 'Console': 'Console.enterWorld Console.set_itemType',
                    'Vendor': 'Vendor.enterWorld Vendor.set_vendorType'},
    'shared_dispatch': {
        'BWPersonality': 'changeMode do handleAxisEvent handleKeyEvent handleMouseEvent checkAndFixGraphicsState onRecreateDevice',
        MODE+'Mode': '*', MODE+'Loading': '*', MODE+'cursor': '_cursor_impl.__call__ _cursor_impl.__init__',
        'KeyHandler': 'KeyHandler.continueWith KeyHandler.handleKeyEvent',
        'LoadScreenController': '*', 'Bitcasters/RepeatedTask': '*',
        LAYER+'Loading': '*', LAYER+'Factory': 'create _compile Layer.__init__ Layer.cleanup Layer.set_chain_of_command',
    },
    'shared_model_candidates': {'Bitcasters/CharacterModel': '*', 'Bitcasters/Math': '*', 'Bitcasters/ParticleEffect': '*'},
    'shared_gui_candidates': {},
    'branch_edit_or_empty': {MODE+'CharSelection': 'CharSelection.click_delete_character CharSelection.click_new_character _write_offline_characters',
                             MODE+'CharCreation': '*', LAYER+'CharCreation': '*'},
    'branch_login_or_exit': {'BWPersonality': 'fini confirmQuit EnterOnlineWorld', MODE+'Login': '*',
        MODE+'CharSelection': 'CharSelection.esc CharSelection.click_back',
        'ConnectionManager': 'ConnectionManager.connectToBigWorld ConnectionManager.handleConnectionResponse ConnectionManager.restartLogin ConnectionManager.transmit'},
}


def module(m):
    return m.removeprefix(ROOT)


def labels(m, q):
    name = module(m)
    if name.startswith('Bitcasters/GUI/'):
        return ['shared_gui_candidates']
    return [phase for phase, spec in PHASES.items() if any(
        rule == '*' or q == rule or q.startswith(rule+'.') for rule in spec.get(name, '').split())]


def literal(v):
    if isinstance(v, bytes) and re.fullmatch(rb'[a-zA-Z_][a-zA-Z_0-9.]{0,79}|\*', v):
        return v.decode('ascii')
    return ''


def exports(seq):
    for i, ins in enumerate(seq):
        if ins.op in STORE and ins.value == '__all__' and i and seq[i-1].op in (102, 103):
            values = [literal(x.value) for x in seq[i-1-seq[i-1].arg:i-1]]
            if not all(values):
                raise ValueError('nonliteral __all__')
            return values
    return []


def resolve(mods, stars, m, name, members, level):
    pkg = m.rsplit('/', 1)[0]+'/'
    bases = [pkg] if level > 0 else ([pkg] if level < 0 and pkg+'__init__' in mods else []) + [ROOT, 'entities/common/']
    def find(p):
        return p if p in mods else p+'/__init__' if p+'/__init__' in mods else None
    for root in bases:
        parts = name.split('.')
        if not find(root+parts[0]):
            continue
        path = root+'/'.join(parts)
        hit = find(path)
        result = {find(root+'/'.join(parts[:i])) for i in range(1, len(parts)+1)}
        for k in stars.get(hit, []) if '*' in members else members:
            result.add(find(path+'/'+k))
        return 'local' if hit else 'partial', sorted(result-{None})
    return ('relative_unknown' if level > 0 else 'host' if name in HOST else 'external'), []


def imports(m, seq, trees):
    for i, x in enumerate(seq):
        if x.op == 107:
            level = seq[i-2].value
            if not isinstance(level, int) or level not in (-1, 0, 1):
                raise ValueError((m, x.pos, 'unsupported import level'))
            pairs = []
            j = i + 1
            if seq[j].op == 84:
                pairs.append(('*', '*'))
            elif seq[j].op in STORE:
                pairs.append(('', seq[j].value))
            elif seq[j].op == 105:
                while seq[j].op == 105:
                    j += 1
                if seq[j].op in STORE:
                    pairs.append(('', seq[j].value))
            while seq[j].op == 108 and seq[j+1].op in STORE:
                pairs.append((seq[j].value, seq[j+1].value))
                j += 2
            if not pairs:
                raise ValueError(('import form', m, x.pos))
            yield i, level, x.value, pairs
        elif x.op in CALL and i in trees:
            children = trees[i][1]
            if seq[children[0]].value == '__import__':
                name = literal(seq[children[1]].value) or '?'
                pairs = []
                if len(children) == 4 and seq[children[2]].value == b'fromlist':
                    pairs = [(literal(seq[k].value) or '?', '') for k in trees[children[3]][1]]
                yield i, -1, name, pairs


def join(values):
    return ';'.join(sorted(set(values)))


def table(out, filename, columns, rows):
    with (out/filename).open('w', encoding='utf-8', newline='') as f:
        t = csv.writer(f, delimiter='\t', lineterminator='\n')
        t.writerow(columns.split())
        t.writerows(rows)


def static_index(repo):
    def rows(name):
        return csv.DictReader(io.StringIO(data(repo/W0/name, PIN[name]).decode('utf-8')), delimiter='\t')
    native = {(r['module'], r['member']): (r['registrar_va'], r['candidate_target_va'])
              for r in rows('native-bindings.tsv')}
    w0 = co.Counter((r['module'], r['attribute'], r['script'], r['scope'], int(r['name_load_offset']),
                     r['candidate_target_va']) for r in rows('script-host-sites.tsv'))
    mods = {}
    for row in rows('source-selection.tsv'):
        path = row['pyc_relative_to_dev_res']
        reader = Reader(data(repo/RES/path, row['pyc_sha256']))
        root = reader.item()
        if reader.pos != len(reader.buf) or root.name != '<module>':
            raise ValueError(path)
        mods[path[:-4]] = list(scopes(root))
    return mods, native, w0


def dependencies(mods, entities, personality):
    stars = {m: names for m in mods if (names := exports(mods[m][0][2]))}
    bindings, imports_by_scope, deps = co.defaultdict(dict), co.defaultdict(list), co.defaultdict(set)
    roots, eager = co.defaultdict(set), co.defaultdict(list)
    variants = {name: co.defaultdict(set) for name in ('ordinary', 'mode_star', 'mode_gui_star')}
    for m, scopes_ in mods.items():
        for q, c, seq in scopes_:
            key = (m, c.start)
            if not c.flags & 1:
                eager[m].append(key)
            for phase in labels(m, q):
                roots[phase].add(key)
            dynamic = expressions(seq) if b'__import__' in c.names else {}
            for i, level, name, pairs in imports(m, seq, dynamic):
                members = [p[0] for p in pairs]
                kind, hits = resolve(mods, stars, m, name, members, level)
                x = seq[i]
                how = 'literal' if x.op == 107 else 'dynamic'
                if name == '?':
                    kind = 'unknown'
                elif '?' in members:
                    kind += '_dynamic_member'
                deps[key].update(hits)
                if not c.flags & 1:
                    variants['mode_gui_star'][m].update(hits)
                    if x.op == 107:
                        variants['mode_star'][m].update(hits)
                        basic = resolve(mods, {}, m, name, members, level)[1] if '*' in members else hits
                        variants['ordinary'][m].update(basic)
                imports_by_scope[key].append((x.pos, x.line, how, level, name, join(a+':'+b for a,b in pairs), kind, join(hits)))
                if x.op == 107 and (kind == 'host' or name == 'BWMath'):
                    for orig, local in pairs:
                        if orig == '*':
                            bindings[key]['*'] = name
                        elif orig:
                            bindings[key][local] = ('Math' if name == 'BWMath' else name, orig)
                        else:
                            bindings[key][local] = (name, '')
    # Entity loading and explicit personality initialization are distinct native
    # sites. Import cycles mean the personality module may be needed earlier.
    roots['00_entities'].update((ROOT+name, 8) for name in entities if ROOT+name in mods)
    roots['00_import'].add((ROOT+personality, 8))
    closures = {}
    for name, graph in variants.items():
        seen, todo = set(), [ROOT+personality]
        while todo:
            m = todo.pop()
            if m not in seen:
                seen.add(m)
                todo.extend(graph[m])
        closures[name] = sorted(seen)
    marks = co.defaultdict(set)
    for phase, initial in roots.items():
        todo, seen = list(initial), set()
        while todo:
            key = todo.pop()
            if key in seen:
                continue
            seen.add(key)
            marks[key].add(phase)
            for m in deps[key] | {key[0]}:
                todo.extend(eager[m])
    for member in ('Vector3', 'Matrix', 'MatrixProduct'):
        if bindings[ROOT+'BWMath', 8].get(member) != ('Math', member):
            raise ValueError('BWMath re-export mismatch')
    return stars, bindings, imports_by_scope, marks, roots, closures


def candidates(seq, trees, bound):
    """Emit (origin, member, module, spelling) keyed to the last producing opcode."""
    for i, x in enumerate(seq):
        if x.op in LOAD:
            if x.value in bound:
                mod, member = bound[x.value]
                if member:
                    yield i, ('from', member, mod, x.value, i)
            elif bound.get('*') == 'Math' and x.value in {'Vector2','Vector3','Vector4','Matrix','MatrixProduct','Vector4Animation'}:
                yield i, ('star_candidate', x.value, 'Math', x.value, i)
        elif x.op in (105, 95, 96) and i:
            prev = seq[i-1]
            if prev.op in (101,116) and prev.value in HOST:
                yield i, ('W0', x.value, prev.value, prev.value+'.'+x.value, i-1)
            elif prev.op in LOAD and prev.value in bound:
                mod, member = bound[prev.value]
                if not member:
                    yield i, ('reexport' if mod == 'BWMath' else 'local_import', x.value,
                              'Math' if mod == 'BWMath' else mod, prev.value+'.'+x.value, i-1)
            elif prev.op in CALL and i-1 in trees:
                children = trees[i-1][1]
                if len(children) > 1 and seq[children[0]].value == '__import__':
                    mod = literal(seq[children[1]].value)
                    if mod in HOST:
                        yield i, ('dynamic_import', x.value, mod, '__import__().'+x.value, children[0])


# Names only: do not emit arbitrary string literals, file contents, endpoint data,
# positional values or other user data from constants.
SPECIAL = {'open', 'file', 'eval', 'execfile', 'input', 'reload', 'compile', 'globals',
           'locals', 'getattr', 'setattr', 'hasattr', 'delattr', 'vars', '__import__'}
LOOKUP = {'changeMode', 'create', 'attach', 'cursor', 'do', 'connectToBigWorld', 'EnterOfflineWorld',
          'EnterOnlineWorld', 'makeScene', 'loaded', 'enterWorld', 'controlEntity', 'createEntity', 'setProgress'}
SERVICE = {'copyfile', 'save', 'openSection', 'readString', 'readVector3', 'getSound', 'play', 'stop',
           'node', 'attach', 'action', 'setMapping', 'getPos', 'checkGold', 'logOff', 'transmit',
           'connectToBigWorld', 'connect', 'disconnect', 'check', 'enterWorld', 'setProgress', 'child'}


def category(target):
    parts = target.rsplit('.', 2)
    leaf = parts[-1]
    if target == '?':
        return 'unparsed'
    if len(parts) == 3 and parts[1] in ('base', 'cell'):
        return 'mailbox_candidate'
    if leaf in LOOKUP:
        return 'dispatch_candidate'
    if leaf in SERVICE:
        return 'service_candidate'
    if '()' in target or '[]' in target:
        return 'indirect'
    return 'name_or_member'


# Human-selected review anchors, ordered by dependency, NOT an execution trace.
# Every referenced call instruction is joined back to the decoded pyc. Context
# comes from the source-selection rows; it is not a recovered runtime argument.
BW = 'BWPersonality'
SELECT = MODE+'CharSelection'
FACTORY = LAYER+'Factory'
ROUTE = [
    (BW, '<module>', '151 184', 'Log stream setup; publish Startup on __main__. Entity imports may pull this forward.'),
    ('Bitcasters/Const', '<module>', '45', 'Optional server_id.txt; a read is not a connection.'),
    (BW, 'init', '19 58 111 168 291', 'Key handler, config/default copy, optional offline marker and optional longer second-line expression.'),
    (BW, 'init', '359 378 420 453 482 498 501', 'Scheduler, graphics, manager, progress controller, sound config, camera.'),
    ('ConnectionManager', 'ConnectionManager.__init__', '56 77', 'Initial space and geometry even on the local branch; not yet the player spawn.'),
    ('Bitcasters/Const', 'addGeometry', '19', 'Initial geometry mapping.'),
    (BW, 'start', '15 81', 'Fullscreen typo only in locked branch with matching modes; not a resolved binding.'),
    ('Bitcasters/RepeatedTask', 'RepeatedTask.run', '28 167 242', 'Clock, indirect task action (complex arguments), reschedule; callback scheduling is not delivery.'),
    ('LoadScreenController', 'LoadScreenController.check', '9 55 88 108', 'Progress from spaceLoadStatus(-1); suspend and invoke provided callback at threshold.'),
    (BW, 'init.onSpaceLoaded', '15 31', 'Fade and enterGame scheduled separately.'),
    (BW, 'enterGame', '177 191', 'Empty space: Prelogin condition includes 1==0; Login is the alternative, not automatic submit.'),
    (BW, 'enterGame', '221 250 265 272 296', 'Nonempty space: mouse, Loading(next=None), FakeAccount, deferred loaded.'),
    (BW, 'enterGame.<lambda>', '12', 'Empty tuple to CM.account.loaded; callback ordering unresolved.'),
    (MODE+'Prelogin', 'FakeAccount.loaded', '46 61', 'Preview then selectCharacters.'),
    ('ConnectionManager', 'ConnectionManager.makeScene', '69 73', 'Viewer looked up in entities; build preview scene.'),
    ('Bitcasters/Const', 'addViewer', '24', 'SpaceViewer entity, not Avatar.'),
    ('CharCreationScene', 'CharCreationScene.setViewer', '33 63', 'CharacterModel source stale; viewer requires model, motors, physics and control.'),
    (MODE+'Prelogin', 'FakeAccount.selectCharacters', '24', 'Pass online=False to CharSelection.'),
    (BW, 'changeMode', '19 29 38 53', 'Lookup globals()[name], getattr of same name; instantiate then continueWith.'),
    (MODE+'Mode', 'Mode.__init__', '24 30', 'Dynamic BigWorld import and player lookup; player existence not established.'),
    (MODE+'cursor', '_cursor_impl.__call__', '83 204', 'Method by cursor name; mouse and direction are distinct.'),
    (FACTORY, 'create', '15 30 70 85', 'Bitcasters.layers fromlist=[name]; getattr then layer constructor with copied data.'),
    (FACTORY, 'Layer.__init__', '12 151 186 269 288', 'Preinit, viewport, component compilation, local GUI import, postinit.'),
    (FACTORY, '_compile', '86 99', 'Component class selected by item type through globals; assets not inspected.'),
    ('Bitcasters/GUI/Component', 'loadSprites', '12 42', 'When component data not initialized: gui/common.bsd expression.'),
    (SELECT, 'CharSelection.__init__', '30 46 53 205 263 323 348', 'Early click and refresh scheduled before load. Empty => creation; otherwise cap at five, layer, keymap, second click.'),
    (SELECT, '_load_offline_characters', '18 119', 'Local player.dat read; dict-shaped records evaluated. Missing/invalid input changes branches.'),
    (SELECT, 'CharSelection.__init__.<lambda>', '12', 'Two distinct callbacks; early one can be scheduled even on empty branch.'),
    (SELECT, 'CharSelection._load_and_apply', '6 216', 'Deferred reload replaces list without initial cap; surviving layer and selected index unknown.'),
    (LAYER+'CharSelection', 'Layer.click_char', '54 131', 'Show preview and apply record fields.'),
    ('CharCreationScene', 'CharCreationScene.adjustModel', '100 131', 'Equipment dispatch or dynamic setattr for model fields.'),
    ('KeyHandler', 'KeyHandler.handleKeyEvent', '346 349', 'If event reaches active mode.'),
    (MODE+'Mode', 'Mode.key', '58 100', 'Callable or indexed command; selected keymap may point to click_done.'),
    (SELECT, 'CharSelection.click_done', '50 85 112 129', 'Delayed refresh; selected record then destroy preview. Online and local calls are alternatives.'),
    (BW, 'EnterOfflineWorld', '45 104 183 330 351 357', 'New space; mapping fallback on exception. Config selects entity type and direction.'),
    (BW, 'EnterOfflineWorld', '400 416 422 557 625 698 719', 'Set player from entities, grant control, deserialize equipped/bag and serialize wardrobe alternatives.'),
    (BW, 'EnterOfflineWorld._ensure_property', '12 66', 'Read before fallback assignment; existing values may survive.'),
    (BW, 'EnterOfflineWorld', '937 1008', 'Explicit player.enterWorld then fixCamera on success. Native player specialization/order unresolved.'),
    ('Avatar', 'PlayerAvatar.enterWorld', '42 69 79 104 117 127 139', 'Candidate player path: Loading(next=WorldMode), controller, camera, deferred projection, Avatar.enterWorld, Physics.attach Biped.'),
    ('Avatar', 'Avatar.enterWorld', '18 205 294 576 691 704 773 858', 'Avatar filter, guarded save read/evaluation, appearance, equipment, shadow, user and vehicle.'),
    ('User', 'User.setVehicle', '22 261 273', 'Vehicle creation and Physics.attach; actual class depends on state.'),
    ('Physics', 'attach', '56 62 93 112 236', 'Dynamic <name>Physics module and class; player FILTER constructor or nonplayer AvatarFilter.'),
    ('Avatar', 'PlayerAvatar.enterWorld', '173 207 225 243 261 294 318 408 426', 'Target, nodes, sound handles, foot triggers and position polling.'),
    ('Avatar', 'PlayerAvatar.pollForPositions', '28', 'Only for pending IDs. Avatar.def BaseMethods.getPos; no local provider proved.'),
    ('Avatar', 'PlayerAvatar.enterWorld.<lambda>', '9', 'Load controller completion drives screen progress.'),
    (MODE+'Loading', 'Loading.setProgress', '15 59', 'Layer completion and truthy next required; first local Loading(next=None) cannot itself enter WorldMode.'),
    (MODE+'Loading', 'Loading.setProgress.transition', '24', 'Dynamic self.next transition.'),
    (MODE+'WorldMode', 'WorldMode.__init__', '6 35 368 408 427', 'Cursor, PlayerStatus, keymap, schedule chat, then unguarded base.checkGold if reached.'),
    (MODE+'WorldMode', 'WorldMode.__init__.attachChatConsole', '25 79 89 105', 'ChatConsole creation conditional; attach, friend list and selection.'),
    (LAYER+'PlayerStatus', 'Layer.postinit', '25 43 66 98', 'Deferred HUD update, map and player name.'),
    (LAYER+'PlayerStatus', 'Layer.update', '194', 'Physics direction update; not evidence of movement.'),
    (BW, 'EnterOfflineWorld', '1024 1043 1062 1081', 'Console and three vendor callbacks; relative order with WorldMode not established.'),
    (SELECT, 'CharSelection.click_back', '12 25', 'Alternative: destroy scene and restart login.'),
    (MODE+'Login', 'Login.click_done', '70', 'Separate submit route to ConnectionManager.'),
    ('ConnectionManager', 'ConnectionManager.connectToBigWorld', '72', 'Schedule connect callback; not the manager constructor.'),
    ('ConnectionManager', 'ConnectionManager.connectToBigWorld.<lambda>', '21', 'BigWorld.connect binding candidate; network outcome unknown.'),
    (BW, 'fini', '43 91', 'Conditional logOff via base, then disconnect. Not a startup dependency.'),
]


def route(calls):
    lookup = co.defaultdict(list)
    for row in calls:
        lookup[module(row[0][:-4]), row[2], row[5]].append(row)
    for m, scope, offsets, context in ROUTE:
        grouped = co.defaultdict(list)
        for pos in map(int, offsets.split()):
            matches = lookup[m, scope, pos]
            if not matches:
                raise ValueError(('missing dependency anchor', m, scope, pos))
            for row in matches:
                grouped[row[:4]].append(f'{pos}:{row[10]}')
        for key, targets in grouped.items():
            yield key+(';'.join(targets), context)


def inventory(repo, out, binding_tsv):
    mods, native, w0 = static_index(repo)
    ext = {(r['module'], r['member']):r for r in csv.DictReader(
        io.StringIO(data(binding_tsv, EXT_PIN).decode('utf-8')), delimiter='\t')}
    config, entities, methods = declarations(repo)
    stars, bindings, imports_by_scope, marks, roots, closures = dependencies(mods, entities, config['/personality']['name'])
    unmatched = {phase: [m+':'+rule for m, spec in specs.items() for rule in spec.split()
                         if rule != '*' and not any(q == rule for q, _, _ in mods[m if m.startswith('entities/') else ROOT+m])]
                 for phase, specs in PHASES.items()}
    records, imps, sites, calls, mailbox, builtins = [], [], [], [], [], []
    actual = co.Counter()
    summary = {}
    for m, scopes_ in mods.items():
        for q, c, seq in scopes_:
            key = (m, c.start)
            phases = marks[key] or {'unassigned'}
            info = (m+'.pyc', hex(c.start), q, join(phases))
            records.append(info+(c.line, len(c.code), join(p for p in phases if key in roots.get(p, ()))))
            imps.extend(info+row for row in imports_by_scope[key])
            trees = expressions(seq)
            bound = bindings.get((m, 8), {}) | bindings.get(key, {})
            hits = dict(candidates(seq, trees, bound))
            uses = {}
            builtin_loads = {i for i, x in enumerate(seq) if x.op in (101,116) and x.value in SPECIAL}
            for i, x in enumerate(seq):
                if x.op not in CALL:
                    continue
                children = trees[i][1] if i in trees else ()
                producer = children[0] if children else None
                target = shape(seq, trees, producer)
                kind = category(target)
                canonical = ''
                if producer in builtin_loads:
                    kind = 'builtin_candidate'
                    uses[producer] = x.pos
                if producer in hits:
                    _, member, host, _, _ = hits[producer]
                    canonical = host+'.'+member
                    uses[producer] = x.pos
                    kind = 'host_candidate'
                hint = ''
                if len(children) > 1 and (target == '__import__' or target.split('.')[-1] in LOOKUP):
                    hint = literal(seq[children[1]].value) or '?'
                if canonical == 'BigWorld.callback' and len(children) > 2:
                    hint = shape(seq, trees, children[2])
                if target == 'getattr()':
                    lookup_args = trees[producer][1]
                    receiver = shape(seq, trees, lookup_args[1])
                    if receiver.endswith(('.base', '.cell')):
                        kind = 'mailbox_dynamic'
                        obj, node = receiver.rsplit('.', 1)
                        mailbox.append(info+(x.pos, obj, node.title()+'Methods.?', x.arg & 255, '', '', ''))
                        hint = receiver+'.?'
                calls.append(info+(x.line, x.pos, x.op, x.arg & 255, x.arg >> 8, kind, target, canonical, hint))
                if kind == 'mailbox_candidate':
                    receiver, node, attr = target.rsplit('.', 2)
                    decl = node.title()+'Methods.'+attr
                    hit = methods.get(decl, {})
                    mailbox.append(info+(x.pos, receiver, decl, x.arg & 255, hit.get('entry',''), hit.get('exposed',''), hit.get('arg_count','')))
            for i in sorted(builtin_loads):
                x = seq[i]
                builtins.append(info+(x.line, x.pos, x.value, uses.get(i,'')))
            for i, (origin, member, host, spelling, first) in hits.items():
                registrar, va = native.get((host, member), ('', ''))
                if origin == 'W0':
                    actual[host, member, m+'.pyc', c.name, seq[first].pos, va] += 1
                role = {'0x65a6f0':'provider', '0x65a6a0':'method'}.get(registrar, 'unknown')
                extended = ext.get((host, member), {})
                if va and (extended.get('registrar_va'), extended.get('target_va')) != (registrar, va):
                    raise ValueError(('W0 binding changed', host, member))
                sites.append(info+(seq[first].line, seq[first].pos, seq[i].pos, origin, spelling, host, member,
                                   uses.get(i,''), registrar, role, va, extended.get('kind','unknown'),
                                   extended.get('target_va',''), extended.get('tp_new',''), extended.get('registration_va','')))
    if w0 != actual:
        raise ValueError(('W0 mismatch', w0-actual, actual-w0))
    for phase in sorted(set(roots) | {'unassigned'}):
        def choose(rows):
            return [row for row in rows if phase in row[3].split(';')]
        refs, dependencies_, activations = choose(sites), choose(imps), choose(calls)
        summary[phase] = dict(scopes=len(choose(records)), root_scopes=len(roots.get(phase, ())),
            modules=sorted({row[0] for row in choose(records)}),
            external_imports=sorted({r[8] for r in dependencies_ if r[10]=='external'}),
            unresolved_imports=sorted({r[8] for r in dependencies_ if r[10] not in ('local','host','external')}),
            host_references=dict(sorted(co.Counter(r[9]+'.'+r[10] for r in refs).items())),
            absent_W0_native=sorted({r[9]+'.'+r[10] for r in refs if not r[14]}),
            absent_extended=sorted({r[9]+'.'+r[10] for r in refs if not r[16]}),
            selected_host_calls=dict(sorted(co.Counter(r[9]+'.'+r[10] for r in refs if r[11]!='').items())),
            site_origins=dict(co.Counter(r[7] for r in refs)),
            call_shapes=dict(sorted(co.Counter(r[9] for r in activations).items())),
            mailbox_calls=sorted({r[10] if r[9]=='mailbox_candidate' else r[12] for r in activations if r[9].startswith('mailbox_')}),
            builtin_candidates=sorted({r[10] for r in activations if r[9]=='builtin_candidate'}))
    counts = dict(modules=len(mods), scopes=len(records), code_bytes=sum(r[5] for r in records),
        imports=len(imps), dynamic_imports=sum(r[6]=='dynamic' for r in imps),
        W0_multiset_matches=actual.total(), duplicated_W0_keys=len(actual)-sum(v==1 for v in actual.values()),
        origins=dict(co.Counter(r[7] for r in sites)), host_references=len(sites),
        host_names=len({r[9:11] for r in sites}), call_shapes=dict(co.Counter(r[9] for r in calls)),
        W0_native_roles=dict(co.Counter(r[13] for r in sites)), extended_roles=dict(co.Counter(r[15] for r in sites)))
    path_rows = list(route(calls))
    counts.update(route_rows=len(path_rows), calls=len(calls), builtin_name_loads=len(builtins),
                  unparsed_builtin_uses=sum(r[-1]=='' for r in builtins),
                  mailbox_matched_name=sum(bool(r[8]) for r in mailbox))
    if any(unmatched.values()):
        raise ValueError({k:v for k,v in unmatched.items() if v})
    out.mkdir(parents=True, exist_ok=True)
    prefix = 'script record_file_offset qualified_scope candidate_phases '
    table(out, 'scopes.tsv', prefix+'first_line code_bytes review_roots', records)
    table(out, 'route.tsv', prefix+'offset_target_pairs review_context', path_rows)
    table(out, 'builtins.tsv', prefix+'line load_offset name call_offset', builtins)
    table(out, 'imports.tsv', prefix+'op_offset line kind level module from_local resolution local_candidates', imps)
    table(out, 'sites.tsv', prefix+'line load_offset member_offset origin spelling module member call_offset W0_registrar_va W0_role W0_candidate_va extended_kind extended_target_va tp_new registration_va', sites)
    table(out, 'mailbox.tsv', prefix+'call_offset receiver member positional Avatar_def_entry Avatar_Exposed Avatar_Arg_count', mailbox)
    table(out, 'calls.tsv', prefix+'line call_offset opcode positional keyword kind target host argument_hint', calls)
    manifest = dict(revision=REV, W0_sha256=PIN, binding_index_sha256=EXT_PIN, config_sha256=CONFIG,
                    scope='static candidate dependencies, overlapping phases; not runtime reachability or clearance',
                    offsets='record_file_offset: hex within .pyc; load/member/call/op: decimal within record co_code; VAs preferred',
                    counts=counts, star_exports=stars, candidate_phases=summary,
                    personality_import_variants=closures, packed_fields=config,
                    entities_xml=entities, entities_without_client_module=[e for e in entities if ROOT+e not in mods],
                    avatar_declarations=methods)
    (out/'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2)+'\n', encoding='utf-8', newline='\n')
    print(json.dumps(counts, sort_keys=True))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('bindings', type=Path, help='BindingIndex/bindings_ext.tsv from this wave')
    args = parser.parse_args()
    inventory(args.repo, args.output, args.bindings)
