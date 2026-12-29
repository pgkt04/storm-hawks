"""Static argument, width and side-effect ledger for __set_app_type and three MSVCR80 data cells.

Reads the pinned PE and W6 P-Code rows as inert data. The walk below names where each word came from;
it has no concrete guest state, runs no instruction and follows no import.
"""
import argparse
import csv
import gzip
import hashlib
import json
import re
import sys
from bisect import bisect_right
from pathlib import Path

FUNCTIONS = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FIRST, LAST = 0x694f28, 0x694f71          # straight-line window; LAST is the next direct call
OWNER = 0x694ec8
ESP, EAX, ECX, EDX = (['register', n, 4] for n in (16, 0, 4, 8))
APP, ENCODE, FMODE, COMMODE, FDIV = ('__set_app_type', '_encode_pointer', '__p__fmode', '__p__commode',
                                     '_adjust_fdiv')
MODULE = 'MSVCR80.dll'
SCRATCH = (EAX, ECX, EDX)
FLAGS = {512, 514, 516, 518, 519, 523}


class Reject(Exception):
    pass


def need(ok, why):
    if not ok:
        raise Reject(why)


def walk(rows, slots, callee_pops=None):
    """Provenance of every word in one branch-free run of rows. callee_pops is a what-if ABI, in bytes."""
    pops = callee_pops or {}
    key = lambda node: tuple(node)
    env = {key(EAX): 'entry:EAX', key(ECX): 'entry:ECX', key(EDX): 'entry:EDX'}
    depth, stack, calls, stores, loads, removed, uses = 0, {}, [], [], [], [], []
    expected_pc = rows[0][0]

    for pc, size, form, ops in rows:
        need(pc == expected_pc, 'gap or overlap')
        expected_pc = pc + size
        env = {k: v for k, v in env.items() if k[0] != 'unique'}

        def value(node):
            if node[0] == 'const':
                return ('const', node[1], node[2])
            if node[0] == 'ram':
                if node[1] in slots:
                    need(node[2] == 4, 'partial import slot')
                    return 'slot:' + slots[node[1]]
                loads.append((pc, node[1], node[2]))
                return f'image:{node[1]:#x}:{node[2]}'
            need(node[1] not in FLAGS or node[0] != 'register', 'flag read after call')
            found = env.get(key(node))
            need(found is not None, f'unknown or partial value at {pc:#x}')
            if isinstance(found, str) and found.startswith(('clobber:', 'ret:', 'void:')):
                uses.append((pc, found))
            return found

        for op, out, inputs in ops:
            if op in ('INT_ADD', 'INT_SUB') and out == ESP:
                need(inputs == [ESP, ['const', 4, 4]], 'unexpected ESP change')
                depth += 4 if op == 'INT_ADD' else -4
            elif op == 'COPY':
                got = value(inputs[0])
                if out[0] == 'ram':
                    need(out[1] not in slots, 'IAT write')
                    stores.append((pc, f'image:{out[1]:#x}', got, out[2]))
                else:
                    env[key(out)] = got
            elif op == 'LOAD':
                if inputs[1] == ESP:
                    need(out[2] == 4, 'partial stack load')
                    got = stack.pop(depth, 'stack:not-pushed-here')
                    removed.append((pc, depth, got))
                else:
                    base = value(inputs[1])
                    loads.append((pc, base, out[2]))
                    got = f'deref:{base}:{out[2]}'
                env[key(out)] = got
            elif op == 'STORE':
                if inputs[1] == ESP:
                    got = value(inputs[2])
                    need(inputs[2][2] == 4, 'partial push')
                    stack[depth] = (pc, got)
                else:
                    stores.append((pc, value(inputs[1]), value(inputs[2]), inputs[2][2]))
            elif op == 'CALLIND':
                target = value(inputs[0])
                need(isinstance(target, str) and target.startswith('slot:'), 'unnamed indirect call')
                name = target[5:]
                ret = stack.pop(depth, None)
                need(ret == (pc, ('const', pc + size, 4)), 'return word')
                depth += 4 + pops.get(name, 0)
                calls.append({'pc': pc, 'name': name, 'resume': pc + size, 'esp_at_call': depth - pops.get(name, 0),
                              'stack': [stack[at] for at in sorted(stack)]})
                env[key(EAX)] = ('void:' if name == APP else 'ret:') + name
                env[key(ECX)] = env[key(EDX)] = 'clobber:' + name
            else:
                raise Reject(f'{op} in straight-line window')
    return {'calls': calls, 'stores': stores, 'loads': loads, 'removed': removed, 'uses': uses,
            'final_esp': depth, 'left': stack}


def judge(facts, sources):
    """Fail unless the whole window has the one proposed ABI. sources: fmode, commode, fdiv destination."""
    fmode_src, commode_src, fdiv_dst = sources
    calls = facts['calls']
    need([c['name'] for c in calls] == [APP, ENCODE, FMODE, COMMODE], 'call order')
    app, encode, fmode, commode = calls
    word = lambda n: ('const', n, 4)
    need(app['esp_at_call'] == -4 and [v for _, v in app['stack']] == [word(2)], 'app-type argument')
    need(encode['esp_at_call'] == -8 and [v for _, v in encode['stack']] == [word(0xffffffff), word(2)],
         'deferred argument layout')
    need([v[1] for _, _, v in facts['removed'] if v != 'stack:not-pushed-here'] == [word(0xffffffff), word(2)],
         'argument cleanup')
    need(all(encode['pc'] < pc < fmode['pc'] for pc, _, _ in facts['removed']), 'cleanup position')
    need(fmode['esp_at_call'] == commode['esp_at_call'] == 0, 'accessor arguments')
    need(facts['final_esp'] == 0 and not facts['left'], 'unbalanced stack')
    need(not any(v.startswith(('void:', 'clobber:')) for _, v in facts['uses']), 'volatile result read')
    pointer = [s for s in facts['stores'] if not s[1].startswith('image:')]
    need([s[1:] for s in pointer] == [
        ('ret:' + FMODE, f'image:{fmode_src:#x}:4', 4), ('ret:' + COMMODE, f'image:{commode_src:#x}:4', 4)],
        'mode cell stores')
    need([s[1:] for s in facts['stores'] if s[1] == f'image:{fdiv_dst:#x}'] ==
         [(f'image:{fdiv_dst:#x}', f'deref:slot:{FDIV}:4', 4)], 'adjust-fdiv copy')
    # The addresses may not be saved: each accessor result is used once, as a store address.
    for name in (FMODE, COMMODE):
        need(sum(v == 'ret:' + name for _, v in facts['uses']) == 1, 'accessor address escapes')
        need(not any(s[2] == 'ret:' + name for s in facts['stores']), 'accessor address saved')


def raw_references(data, pe, va):
    out = []
    for hit in re.finditer(b'(?s)(?=' + re.escape(va.to_bytes(4, 'little')) + b')', data):
        where = [pe.base + s['rva'] + hit.start() - s['raw'] for s in pe.sections
                 if s['raw'] <= hit.start() < s['raw'] + s['raw_size']]
        out.append(where[0] if where else None)
    return out


def zero_filled(pe, va):
    rva = va - pe.base
    s = next(s for s in pe.sections if s['rva'] <= rva and rva + 4 <= s['rva'] + s['virtual_size'])
    return s['name'] == '.data' and rva - s['rva'] >= s['raw_size']


def scan(path, cells, inside):
    """All listed operands overlapping each cell or slot, and all direct edges into the window."""
    digest = hashlib.sha256()
    with path.open('rb') as src:
        for block in iter(lambda: src.read(1 << 20), b''):
            digest.update(block)
    need(digest.hexdigest() == LISTING, 'listing hash')
    spelled = {str(n).encode() for va in cells for n in range(va - 3, va + 4)}
    spelled |= {str(n).encode() for n in range(inside[0], inside[1] + 1)}
    # Decimal prefixes only choose rows to parse; the numeric tests below decide.
    likely = re.compile(b'(?<!\\d)(?:' + b'|'.join(sorted(spelled)) + b')(?!\\d)')
    touches, edges, count = {va: [] for va in cells}, [], 0
    with gzip.open(path, 'rb') as src:
        for line in src:
            count += 1
            if not likely.search(line):
                continue
            pc, _, form, ops = json.loads(line)
            for op, out, inputs in ops:
                for node, access in [(n, 'read') for n in inputs] + ([(out, 'write')] if out else []):
                    if node[0] not in ('ram', 'const') or not isinstance(node[1], int):
                        continue
                    if op in ('BRANCH', 'CBRANCH', 'CALL'):
                        if node[0] == 'ram' and inside[0] < node[1] <= inside[1]:
                            edges.append((pc, node[1]))
                        continue
                    for va in cells:
                        width = node[2] if node[0] == 'ram' else 1
                        if node[1] < va + 4 and va < node[1] + width:
                            item = [hex(pc), form, 'address' if node[0] == 'const' else access, node[1] - va, node[2]]
                            if item not in touches[va]:
                                touches[va].append(item)
    return touches, edges, count


def mode_consumers(pe, slots, listing):
    """Listed stream opens with a literal mode. No b or t means the CRT consults _fmode."""
    out = []
    for site, gap, symbol in ((0x68bdec, 10, 'fopen'), (0x7a2745, 6, '_fdopen'), (0x7a279a, 6, '_fdopen'),
                              (0x40aa0d, 6, 'fopen')):
        call, = listing.instructions(site, site + 6)
        push, = listing.instructions(site - gap, site - gap + 5)
        need(call[2] == 'CALL' and slots.get(call[3][0][2][0][1]) == symbol, 'stream-open import')
        need(list(push[1:3]) == [5, 'PUSH'] and push[3][0][2][0][0] == 'const', 'literal mode')
        mode = pe.cstr(push[3][0][2][0][1] - pe.base)
        out.append({'site': hex(site), 'import': symbol, 'mode': mode, 'consults_fmode': not set(mode) & set('bt')})
    return out


def controls(rows, slots, sources):
    """Copies with one changed fact. Each must be refused by the walk or by the ledger rules."""
    index = {row[0]: i for i, row in enumerate(rows)}

    def edit(change):
        copy = json.loads(json.dumps(rows))
        change(copy)
        return copy

    def swap(a, b):
        def change(r):
            r[index[a]][3][0][2][0][1], r[index[b]][3][0][2][0][1] = (r[index[b]][3][0][2][0][1],
                                                                    r[index[a]][3][0][2][0][1])
        return change

    def put(pc, op, *path):
        *path, new = path

        def change(r):
            node = r[index[pc]][3][op]
            for step in path[:-1]:
                node = node[step]
            node[path[-1]] = new
        return change

    cases = {
        'app type 1': (put(0x694f28, 0, 2, 0, 1, 1), None),
        'cleanup skipped': (put(0x694f3e, 2, 0, 'INT_SUB'), None),
        'fmode and commode slots swapped': (swap(0x694f49, 0x694f57), None),
        'fmode and commode sources swapped': (swap(0x694f4f, 0x694f5d), None),
        'fmode store narrowed to 2 bytes': (put(0x694f55, 1, 2, 2, 2, 2), None),
        'commode source narrowed to 2 bytes': (put(0x694f5d, 0, 2, 0, 2, 2), None),
        'fdiv load narrowed to 2 bytes': (put(0x694f6a, 0, 1, 2, 2), None),
        'fdiv slot replaced by commode slot': (put(0x694f65, 0, 2, 0, 1, 0x8a4524), None),
        'fdiv pointer copied without dereference': (put(0x694f6a, 1, 2, 0, ['register', 0, 4]), None),
        'accessor address saved': (put(0x694f4f, 0, 2, 0, EAX), None),
        'stores through EDX left by the call': (put(0x694f55, 1, 2, 1, EDX), None),
        '__set_app_type pops its argument': (lambda r: None, {APP: 4}),
        '__p__fmode pops 4 bytes': (lambda r: None, {FMODE: 4}),
        '__p__commode pops 4 bytes': (lambda r: None, {COMMODE: 4}),
    }
    seen = {}
    for name, (change, pops) in cases.items():
        try:
            judge(walk(edit(change), slots, pops), sources)
        except Reject as why:
            seen[name] = str(why)
        else:
            raise SystemExit(f'control accepted: {name}')
    return seen


def audit(repo):
    sys.path[:0] = [str(repo / 'tools'), str(repo / 'tools/offline')]
    from ghidra_listing import IMAGE, Listing
    from pe_imports import Image
    data = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    need(hashlib.sha256(data).hexdigest() == IMAGE, 'client hash')
    export = repo / 'runs/sho-init-913311e/export'
    table = (export / 'functions.tsv').read_bytes()
    need(hashlib.sha256(table).hexdigest() == FUNCTIONS, 'functions hash')
    pe = Image(data)
    records = pe.imports() + pe.delay_imports()
    slots = {pe.base + r['iat_rva']: r['symbol'] for r in records if r['kind'] == 'name'}
    named = {}
    for symbol in (APP, FMODE, COMMODE, FDIV):
        found = [r for r in records if r['symbol'] == symbol]
        need(len(found) == 1 and found[0]['module'] == MODULE and not found[0]['bound'], 'import identity')
        named[symbol] = pe.base + found[0]['iat_rva']

    listing = Listing(export / 'indexed')
    rows = [list(row) for row in listing.instructions(FIRST, LAST)]
    need(rows[0][0] == FIRST and rows[-1][0] + rows[-1][1] == LAST, 'window ends')
    ranges = sorted((*(int(x, 16) for x in part.split('-')), int(row['entry_va'], 16))
                    for row in csv.DictReader(table.decode('utf-8').splitlines(), delimiter='\t')
                    for part in row['inclusive_ranges'].split(';') if part)
    at = bisect_right(ranges, (FIRST, 1 << 32, 0)) - 1
    need(ranges[at][0] <= FIRST and LAST - 1 <= ranges[at][1] and ranges[at][2] == OWNER, 'owner')

    # Encoded bytes give independent widths: no 66h prefix, and the literal operand is the slot or cell.
    code = lambda va, size: data[pe.offset(va - pe.base, size):][:size]
    literal = lambda va, size: int.from_bytes(code(va, size)[-4:], 'little')
    fmode_src, commode_src, fdiv_dst = literal(0x694f4f, 6), literal(0x694f5d, 6), literal(0x694f6c, 5)
    shapes = {0x694f28: '6a02', 0x694f2f: 'ff15', 0x694f35: '6aff', 0x694f3d: '59', 0x694f3e: '59',
              0x694f49: 'ff15', 0x694f4f: '8b0d', 0x694f55: '8908', 0x694f57: 'ff15', 0x694f5d: '8b0d',
              0x694f63: '8908', 0x694f65: 'a1', 0x694f6a: '8b00', 0x694f6c: 'a3'}
    for va, shape in shapes.items():
        need(code(va, len(shape) // 2).hex() == shape, f'bytes at {va:#x}')
    for symbol, va, size in ((APP, 0x694f2f, 6), (FMODE, 0x694f49, 6), (COMMODE, 0x694f57, 6), (FDIV, 0x694f65, 5)):
        need(literal(va, size) == named[symbol], 'slot literal')

    sources = (fmode_src, commode_src, fdiv_dst)
    facts = walk(rows, slots)
    judge(facts, sources)
    cells = {**{v: k for k, v in named.items()}, fmode_src: 'fmode source', commode_src: 'commode source',
             fdiv_dst: 'adjust_fdiv copy'}
    touches, edges, count = scan(export / 'indexed' / 'sho.text.jsonl.gz', cells, (FIRST, LAST - 1))
    raw = {va: raw_references(data, pe, va) for va in cells}
    need(all(len(v) == 1 for v in raw.values()) and all(len(v) == 1 for v in touches.values()), 'extra reference')
    need(all(zero_filled(pe, va) for va in sources), 'image cell has file bytes')
    need(not edges or all(a in range(OWNER, FIRST) for a, _ in edges), 'outside edge into window')
    return {
        'schema': 1, 'scope': 'static data only; not proof that startup ran',
        'inputs': {'client': IMAGE, 'functions': FUNCTIONS, 'listing': LISTING, 'listed_rows': count},
        'window': [hex(FIRST), hex(LAST)], 'owner': hex(OWNER),
        'edges_into_window': [[hex(a), hex(b)] for a, b in edges],
        'references': {label: {'va': hex(va), 'raw_literals': [hex(x) for x in raw[va]], 'listed': touches[va]}
                       for va, label in cells.items()},
        'calls': [{**c, 'pc': hex(c['pc']), 'resume': hex(c['resume']),
                   'stack': [[hex(p), v] for p, v in c['stack']]} for c in facts['calls']],
        'cleanup': [[hex(pc), depth, v] for pc, depth, v in facts['removed']],
        'stores': [[hex(pc), *rest] for pc, *rest in facts['stores']],
        'result_uses': [[hex(pc), v] for pc, v in facts['uses']],
        'mode_consumers': mode_consumers(pe, slots, listing),
        'image_cells_zero_filled': [hex(v) for v in sources],
        'controls_refused': controls(rows, slots, sources),
    }


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    print(json.dumps(audit(parser.parse_args().repo.resolve()), indent=1))
