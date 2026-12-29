"""Bytecode-side facts and checker controls. Trusted local tool: python -I PythonO_effects.py (static only, no game code runs)."""
import collections, importlib.util, json, os, random, re, sys
H = os.path.dirname(os.path.abspath(__file__))
sp = importlib.util.spec_from_file_location('inv', os.path.join(H, 'PythonO_inventory.py'))
sys.dont_write_bytecode = True
inv = importlib.util.module_from_spec(sp)
sp.loader.exec_module(inv)
D = json.load(open(os.path.join(H, 'PythonO_modules.json')))
R = inv.ROOT
mods = {m['module']: m for m in D['modules']}
blob = lambda o: inv.git('cat-file', 'blob', o)
feat = {k: inv.pyc_features(blob(m['git_blob'])) for k, m in mods.items()}
dec = lambda b: b.decode('latin-1')

# --- per-instruction facts -------------------------------------------------
SINK_G = {'eval', 'execfile', 'file', 'open', 'compile', '__import__', 'reload', 'input'}
SINK_A = {'connect', 'connectToBigWorld', 'system', 'popen', 'startfile', 'spawnl', 'spawnv', 'socket', 'urlopen', 'urlretrieve', 'copyfile',
          'remove', 'unlink', 'rename', 'rmtree', 'savePreferences', 'save', 'openSection', 'disconnect', 'loads', 'load', 'dump', 'dumps'}


def insns(c):
    """offset, op, arg, line"""
    tab, marks, off, l = c.lnotab, [], 0, c.firstlineno
    for i in range(0, len(tab), 2):
        off += tab[i]
        l += tab[i + 1]
        marks.append((off, l))
    i, ext, b, k, line = 0, 0, c.code, 0, c.firstlineno
    while i < len(b):
        while k < len(marks) and marks[k][0] <= i:
            line = marks[k][1]
            k += 1
        op, at = b[i], i
        if op < 90:
            i += 1
            yield at, op, None, line
        else:
            a = b[i + 1] | b[i + 2] << 8 | ext
            i += 3
            ext = a << 16 if op == 143 else 0
            yield at, op, a, line


bw, sinks, raw_imports = collections.Counter(), [], collections.defaultdict(list)
bw_mods, bw_sites = collections.defaultdict(set), 0
for k, f in feat.items():
    for q, c in f['codes']:
        prev = None
        seq = list(insns(c))
        for j, (at, op, a, line) in enumerate(seq):
            if op in (105, 95, 96):
                n = dec(c.names[a])
                if prev and prev[0] in (101, 116) and dec(c.names[prev[1]]) == 'BigWorld':
                    bw[n] += 1
                    bw_mods[k].add(n)
                if n in SINK_A: sinks.append(dict(module=k, scope=q or '<module>', line=line, offset=at, ref='.' + n))
            if op in (101, 116) and dec(c.names[a]) in SINK_G:
                sinks.append(dict(module=k, scope=q or '<module>', line=line, offset=at, ref=dec(c.names[a])))
            if op == 85: sinks.append(dict(module=k, scope=q or '<module>', line=line, offset=at, ref='EXEC_STMT'))
            if op == 107:
                froms, t = [], j + 1
                while t < len(seq) and seq[t][1] in (108, 125, 90, 97, 137):
                    if seq[t][1] == 108: froms.append(dec(c.names[seq[t][2]]))
                    t += 1
                raw_imports[k].append((dec(c.names[a]), froms, not q))
            prev = (op, a)

# --- import graph: package-relative first, then entities/client, entities/common ---
SP = ['entities/client/', 'entities/common/']
LIB = {p[len('Storm Hawks Sky Race/dev/big_res_packed/entities/common/Lib/'):-4] for p in inv.git('ls-tree', '-r', '--name-only', inv.REV).decode().splitlines()
       if p.startswith('Storm Hawks Sky Race/dev/big_res_packed/entities/common/Lib/') and p.endswith('.pyc')}


def find(base, name):
    p = base + name.replace('.', '/')
    return p if p in mods else p + '/__init__' if p + '/__init__' in mods else None


def resolve(k, name):
    for base in [os.path.dirname(k) + '/'] * (os.path.dirname(k) + '/__init__' in mods) + SP:
        first = find(base, name.split('.')[0])
        if first:
            return base, find(base, name)
    return None, None


deps, top, ext = {}, {}, {}
for k in mods:
    deps[k], top[k], ext[k] = set(), set(), set()
    for name, froms, attop in raw_imports[k]:
        base, hit = resolve(k, name)
        if not base:
            ext[k].add(name)
            continue
        got = {hit} if hit else set()
        parts = name.split('.')
        got |= {find(base, '.'.join(parts[:i])) for i in range(1, len(parts))}
        got |= {find(base, name + '.' + x) for x in froms}
        got -= {None, k}
        deps[k] |= got
        if attop: top[k] |= got
allext = collections.Counter(x for v in ext.values() for x in v)
stdlib = sorted(x for x in allext if x.replace('.', '/') in LIB or x.replace('.', '/') + '/__init__' in LIB)
host = sorted(set(allext) - set(stdlib))

# Tarjan over module-level imports; emission order is dependencies first
idx, low, st, on, sccs = {}, {}, [], set(), []
def visit(v):
    idx[v] = low[v] = len(idx)
    st.append(v); on.add(v)
    for w in sorted(top[v]):
        if w not in idx:
            visit(w); low[v] = min(low[v], low[w])
        elif w in on: low[v] = min(low[v], idx[w])
    if low[v] == idx[v]:
        s = []
        while True:
            w = st.pop(); on.discard(w); s.append(w)
            if w == v: break
        sccs.append(sorted(s))
for v in sorted(mods):
    if v not in idx: visit(v)
def reach(g, r):
    seen, todo = set(), [r]
    while todo:
        x = todo.pop()
        if x not in seen:
            seen.add(x); todo += g[x]
    return seen
BOOT = 'entities/client/BWPersonality'
r_top, r_all = reach(top, BOOT), reach(deps, BOOT)
# entities.xml is a packed binary section: its names are concatenated, so take defs/*.def stems that occur in its bytes
exml = inv.git('show', inv.REV + ':' + R + 'entities/entities.xml').decode('latin-1')
defs = [x.rsplit('/', 1)[1][:-4] for x in inv.git('ls-tree', '-r', '--name-only', inv.REV, '--', R + 'entities/defs/').decode().splitlines() if x.endswith('.def')]
ents = sorted({'entities/client/' + e for e in defs if e in exml} & set(mods))
no_script = sorted(e for e in defs if 'entities/client/' + e not in mods)
FACT = 'entities/client/Bitcasters/layers/Factory'
dyn = sorted(k for k in mods if k.startswith(('entities/client/Bitcasters/layers/', 'entities/client/Bitcasters/mode/', 'entities/client/Bitcasters/GUI/')))
r_ent = set().union(r_all, *[reach(deps, e) for e in ents])
r_dyn = set().union(r_ent, *[reach(deps, e) for e in dyn])

# --- checker controls -------------------------------------------------------
good = {k: next(c for c in [m['best_historical_source']] if c) for k, m in mods.items()}
srcs = {k: blob(c['git_blob']) for k, c in good.items()}
cons = [k for k in mods if good[k]['verdict'].startswith('CONS')]
ctl = {}
# A: rebuilt module versus an older same-path source whose pyc differs from today's
n = r = 0
missed = []
for k in cons:
    m = mods[k]
    if m['identical_to_first_archived']: continue
    p = R + m['pyc'][:-1]
    row = inv.git('ls-tree', '7fdeec9', '--', p).split()
    if not row: continue
    o = row[2].decode()
    if o == good[k]['git_blob']: continue
    n += 1
    bad = not inv.compare(feat[k], inv.src_features(blob(o)))['verdict'].startswith('CONS')
    r += bad
    if not bad: missed.append(k)
ctl['older_source_vs_rebuilt_pyc'] = dict(cases=n, rejected=r, accepted=missed)
# B: one synthetic edit in the matched source, first applicable site chosen by a fixed seed
rng = random.Random(913311)
def edit(kind, text):
    ls = text.split('\n')
    if kind == 'swap_adjacent_statements':
        c = [i for i in range(len(ls) - 1) if re.match(r'\s+[\w.]+ = ', ls[i]) and re.match(r'\s+[\w.]+ = ', ls[i + 1]) and ls[i] != ls[i + 1]
             and re.match(r'\s*', ls[i])[0] == re.match(r'\s*', ls[i + 1])[0] and ls[i].count('(') == ls[i].count(')') and ls[i + 1].count('(') == ls[i + 1].count(')')]
        if not c: return None
        i = rng.choice(c); ls[i], ls[i + 1] = ls[i + 1], ls[i]
        return '\n'.join(ls)
    pat, rep = {'drop_call_statement': (r'(?m)^(\s+)self\.\w+\([^()\n]*\)$', r'\1pass'), 'eq_to_ne': (r' == ', ' != '),
                'and_to_or': (r' and ', ' or '), 'plus_to_minus': (r'(?<=\w) \+ (?=\w)', ' - '), 'number_plus_1000003': (r'(?<=[ (])\d+(?=[,)])', lambda m: str(int(m[0]) + 1000003)),
                'dedent_after_if': (r'(?m)^( +)(if [^\n]*:)\n\1    ([^\n]+)\n\1    ([\w.]+\([^()\n]*\))$', r'\1\2\n\1    \3\n\1\4')}[kind]
    ms = [m for m in re.finditer(pat, text) if '#' not in text[text.rfind('\n', 0, m.start()) + 1:m.start()]]
    if not ms: return None
    m = rng.choice(ms)
    return text[:m.start()] + (rep(m) if callable(rep) else m.expand(rep)) + text[m.end():]
for kind in ('drop_call_statement', 'eq_to_ne', 'plus_to_minus', 'number_plus_1000003', 'and_to_or', 'swap_adjacent_statements', 'dedent_after_if'):
    n = r = 0
    for k in cons:
        t = edit(kind, srcs[k].decode('latin-1').replace('\r\n', '\n'))
        if t is None: continue
        s = inv.src_features(t.encode('latin-1'))
        if 'error' in s: continue
        n += 1
        r += not inv.compare(feat[k], s)['verdict'].startswith('CONS')
    ctl[kind] = dict(cases=n, rejected=r)

snap = {x.split(b'\t')[1].decode(): x.split()[2].decode() for x in inv.git('ls-tree', '-rz', '8c50cf4', '--', R).split(b'\0') if x}
rank = {k: i for i, k in enumerate(k for g in sccs for k in g)}
def wave(k):
    if not good[k]['verdict'].startswith('CONS'): return 0
    if k in r_all: return 1
    if k in dyn or k in r_dyn - r_ent: return 2
    if k in r_ent or re.search(r'Physics$', k): return 3
    return 4
order = [dict(wave=wave(k), module=k, source_commit=good[k]['first_commit'], source_path=good[k]['path'], source_blob=good[k]['git_blob'], source_sha256=good[k]['sha256'],
              verdict=good[k]['verdict'], same_blob_in_8c50cf4=snap.get(R + mods[k]['pyc'][:-1]) == good[k]['git_blob'], in_head=mods[k]['source'] is not None)
         for k in sorted(mods, key=lambda k: (wave(k), rank[k]))]
print('waves', collections.Counter(o['wave'] for o in order), 'blob in 8c50cf4', sum(o['same_blob_in_8c50cf4'] for o in order), [o['module'] for o in order if not o['same_blob_in_8c50cf4']])
print('defs without client script', no_script)
out = dict(revision=inv.REV, bigworld=dict(sites=sum(bw.values()), unique_names=len(bw), modules=len(bw_mods), counts=dict(sorted(bw.items()))),
           sinks=sorted(sinks, key=lambda s: (s['module'], s['line'])), stdlib_imports=stdlib, host_or_missing_imports=host,
           host_import_users={x: sorted(k for k in mods if x in ext[k]) for x in host},
           import_graph={k: dict(module_level=sorted(top[k]), all=sorted(deps[k]), external=sorted(ext[k])) for k in sorted(mods)},
           scc_order_dependencies_first=sccs, reachable_from_BWPersonality=dict(module_level=sorted(r_top), any_scope=sorted(r_all)),
           recovery_order=order, defs_without_client_script=no_script, entity_roots_from_entities_xml=ents, statically_reached_with_entity_roots=sorted(r_ent),
           reached_only_if_layers_mode_GUI_are_loaded_by_name=sorted(r_dyn - r_ent), not_reached=sorted(set(mods) - r_dyn),
           checker_controls=ctl)
json.dump(out, open(os.path.join(H, 'PythonO_effects.json'), 'w'), indent=1)
print('bigworld', sum(bw.values()), len(bw), len(bw_mods), bw['connect'], [k for k in bw_mods if 'connect' in bw_mods[k]])
print('sinks', collections.Counter(s['ref'] for s in sinks))
for s in sinks:
    if s['ref'] in ('eval', 'EXEC_STMT', 'execfile', '__import__', '.connect', '.connectToBigWorld', '.system', '.socket', '.urlopen', '.startfile', '.copyfile', 'reload', 'compile', '.disconnect', '.load', '.loads'): print(' ', s['module'][16:], s['scope'], s['line'], s['offset'], s['ref'])
print('stdlib', stdlib); print('host', {x: allext[x] for x in host})
print('reach', len(r_top), len(r_all), len(r_ent), len(r_dyn), ents, sorted(set(mods) - r_dyn))
print('sccs>1', [s for s in sccs if len(s) > 1])
print('controls', json.dumps(ctl))
