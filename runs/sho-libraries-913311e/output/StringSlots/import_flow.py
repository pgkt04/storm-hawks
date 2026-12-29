"""Recover `MOV r32,[IAT slot]` ... `CALL r32` flows inside one owner. Inert bytes and P-Code only.

A use is granted only when the loaded word is the sole definition reaching it on every
incoming edge, no path crosses an unreviewed call, and nothing else in the owner can read
the word. Any doubt refuses the load; a refused site stays the explicit stop it is today.
"""
import argparse
import csv
import gzip
import hashlib
import json
import re
import sys
from collections import Counter, defaultdict, deque
from pathlib import Path

BASE = 0x400000
ESP, FOUR = ['register', 16, 4], ['const', 4, 4]
NAMES = ('EAX', 'ECX', 'EDX', 'EBX', 'ESP', 'EBP', 'ESI', 'EDI')
VOLATILE = {0, 4, 8}
CONTROL = {'BRANCH', 'CBRANCH', 'BRANCHIND', 'CALL', 'CALLIND', 'RETURN', 'CALLOTHER'}
# cdecl dword argument counts. A name absent here never yields a grant.
CDECL = {'MSVCR80.dll!strtok': 2, 'MSVCR80.dll!memmove': 3, 'MSVCR80.dll!strchr': 2}
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FUNCTIONS_SHA = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
OTHER = (0, False)  # any value that is not one of the tracked loads


class Refuse(ValueError):
    pass


def require(ok, why):
    if not ok:
        raise Refuse(why)


def load_slot(row, code):
    """(register offset, slot) for the two exact encodings, or None."""
    pc, size, form, ops = row
    if form != 'MOV' or len(code) != size:
        return None
    if size == 6 and code[0] == 0x8b and code[1] & 0xc7 == 5:
        reg = (code[1] >> 3 & 7) * 4
    elif size == 5 and code[0] == 0xa1:
        reg = 0
    else:
        return None
    slot = int.from_bytes(code[-4:], 'little')
    return (reg, slot) if reg != 16 and ops == [['COPY', ['register', reg, 4], [['ram', slot, 4]]]] else None


def call_register(row, code, ram):
    """Register offset of an exact FF /2 register call, or None."""
    pc, size, form, ops = row
    if form != 'CALL' or size != 2 or len(code) != 2 or code[0] != 0xff or code[1] & 0xf8 != 0xd0 or len(ops) != 4:
        return None
    reg, tmp = (code[1] & 7) * 4, ops[0][1]
    if reg == 16 or not tmp or tmp[0] != 'unique' or tmp[2] != 4:
        return None
    return reg if ops == [['COPY', tmp, [['register', reg, 4]]], ['INT_SUB', ESP, [ESP, FOUR]],
                          ['STORE', None, [ram, ESP, ['const', pc + 2, 4]]], ['CALLIND', None, [tmp]]] else None


def call_slot(row, code, ram):
    """Slot of an exact FF 15 memory call, or None."""
    pc, size, form, ops = row
    if form != 'CALL' or size != 6 or code[:2] != b'\xff\x15' or len(ops) != 4:
        return None
    slot, tmp = int.from_bytes(code[2:], 'little'), ops[0][1]
    if not tmp or tmp[0] != 'unique' or tmp[2] != 4:
        return None
    return slot if ops == [['COPY', tmp, [['ram', slot, 4]]], ['INT_SUB', ESP, [ESP, FOUR]],
                           ['STORE', None, [ram, ESP, ['const', pc + 6, 4]]], ['CALLIND', None, [tmp]]] else None


def overlaps(node, reg):
    return node is not None and node[0] == 'register' and node[1] < reg + 4 and node[1] + node[2] > reg


def effect(ops, reg):
    """How one instruction treats a live register: read, partial, kill or none.

    A write after an instruction-local branch is conditional and cannot kill.
    """
    straight = True
    for i, (op, out, inputs) in enumerate(ops):
        if any(overlaps(v, reg) for v in inputs):
            whole = ['register', reg, 4]
            if not (straight and op == 'INT_XOR' and out == whole and inputs == [whole, whole]):
                return 'read'
        if overlaps(out, reg):
            if not straight or out[1] > reg or out[1] + out[2] < reg + 4:
                return 'partial'
            return 'kill'
        if op in CONTROL:
            straight = False
    return 'none'


def edges(rows, entry):
    """Normal successors; `None` marks control leaving the owner. Indirect jumps refuse the owner."""
    graph = {}
    for pc, size, form, ops in rows.values():
        nxt, out = pc + size, []
        fall = True
        for i, (op, _, inputs) in enumerate(ops):
            last = i == len(ops) - 1
            if op in ('BRANCH', 'CBRANCH'):
                space, target, _ = inputs[0]
                if space == 'const':  # P-Code relative: stays in this instruction
                    continue
                require(space == 'ram', f'branch-space:{pc:#x}')
                out.append(target if target in rows else None)
                fall = fall and not (op == 'BRANCH' and last)
            elif op == 'RETURN':
                require(last, f'internal-return:{pc:#x}')
                out.append(None)
                fall = False
            elif op == 'BRANCHIND':
                raise Refuse(f'indirect-jump:{pc:#x}')
            elif op in ('CALL', 'CALLIND'):
                require(last and form == 'CALL', f'call-shape:{pc:#x}')
        if fall:
            out.append(nxt if nxt in rows else None)
        graph[pc] = out
    require(entry in rows, 'missing-entry')
    return graph


class Owner:
    """One complete owner plus every known external way into its interior."""

    def __init__(self, entry, rows, code, ram, roots=(), slots=None, services=()):
        self.entry, self.ram, self.code = entry, ram, code
        self.rows = {r[0]: r for r in rows}
        require(len(self.rows) == len(rows), 'duplicate-row')
        self.graph = edges(self.rows, entry)
        self.roots = {entry, *roots}
        require(self.roots <= self.rows.keys(), 'incoming-control-inside-instruction')
        self.slots, self.services = slots or {}, set(services)
        self.slot_of = {}
        self.preds = defaultdict(set)
        for pc, out in self.graph.items():
            for target in out:
                if target is not None:
                    self.preds[target].add(pc)

    def flow(self, reg, loads, seed=None):
        """Reaching definitions of `reg`. States are (load pc, crossed an unreviewed call)."""
        self.slot_of = loads
        states = defaultdict(set)
        todo = deque((root, seed if seed and root == self.entry else OTHER) for root in sorted(self.roots))
        while todo:
            pc, state = todo.popleft()
            if state in states[pc]:
                continue
            states[pc].add(state)
            after = self.step(pc, reg, loads, state)
            todo.extend((n, after) for n in self.graph[pc] if n is not None)
        return states

    def reviewed(self, pc, reg, state):
        """Name of the reviewed service this call reaches, assuming `state` holds in `reg`."""
        row, code = self.rows[pc], self.code[pc]
        slot = call_slot(row, code, self.ram)
        if slot is None and state != OTHER and state[0] in self.slot_of and call_register(row, code, self.ram) == reg:
            slot = self.slot_of[state[0]]
        name = self.slots.get(slot)
        return name if name in self.services else None

    def step(self, pc, reg, loads, state):
        if pc in loads:
            return pc, False
        ops = self.rows[pc][3]
        if effect(ops, reg) in ('kill', 'partial'):
            return OTHER
        if state != OTHER and ops and ops[-1][0] in ('CALL', 'CALLIND'):
            if reg in VOLATILE:
                return OTHER
            if not self.reviewed(pc, reg, state):
                return state[0], True
        return state

    def classify(self, reg, loads):
        """Per load: exact uses, and every other event that touches or outlives it."""
        states = self.flow(reg, loads)
        facts = {pc: {'uses': [], 'conditional': [], 'escapes': [], 'boundaries': [], 'kills': [], 'live': []}
                 for pc in loads}
        for pc, seen in sorted(states.items()):
            row, tracked = self.rows[pc], {s for s in seen if s != OTHER}
            if not tracked:
                continue
            kind = effect(row[3], reg)
            call = bool(row[3]) and row[3][-1][0] in ('CALL', 'CALLIND')
            leaves = None in self.graph[pc]
            for load in {s[0] for s in tracked}:
                fact = facts[load]
                fact['live'].append(pc)
                own = {s for s in tracked if s[0] == load}
                if pc in loads:
                    fact['kills'].append(pc)
                elif call_register(row, self.code[pc], self.ram) == reg:
                    if seen == {(load, False)}:
                        fact['uses'].append(pc)
                    else:
                        why = 'crosses-unreviewed-call' if len({s[0] for s in seen}) == 1 else 'mixed-definitions'
                        fact['conditional'].append((pc, why))
                elif kind == 'kill':
                    fact['kills'].append(pc)
                elif kind != 'none':
                    fact['escapes'].append((pc, kind))
                elif call and any(not self.reviewed(pc, reg, s) for s in own):
                    # ECX/EDX/EAX can be implicit arguments; nonvolatile words are merely visible.
                    if reg in VOLATILE:
                        fact['escapes'].append((pc, 'volatile-at-call'))
                    else:
                        fact['boundaries'].append(pc)
                elif any(op == 'CALLOTHER' for op, _, _ in row[3]):
                    fact['escapes'].append((pc, 'opaque-operation'))
                if leaves and kind != 'kill':
                    fact['escapes'].append((pc, 'leaves-owner'))
        return facts

    def arguments(self, call, count, bound=10):
        """Outgoing dword pushes in ABI order. Joins, ESP rewrites and overlapping stores refuse."""
        args, cursor = [], call
        for _ in range(bound):
            require(cursor not in self.roots and len(self.preds[cursor]) == 1, 'argument-join')
            prev, = self.preds[cursor]
            pc, size, form, ops = self.rows[prev]
            require(pc + size == cursor and not any(o[0] in CONTROL for o in ops), 'argument-control')
            if form == 'PUSH':
                require(len(ops) == 3, 'argument-push')
                (copy, tmp, source), down, store = ops
                require(copy == 'COPY' and tmp[0] == 'unique' and tmp[2] == source[0][2] == 4
                        and down == ['INT_SUB', ESP, [ESP, FOUR]]
                        and store == ['STORE', None, [self.ram, ESP, tmp]], 'argument-push')
                args.append({'pc': pc, 'bytes': self.code[pc].hex(), 'source': source[0]})
                if len(args) == count:
                    return args
            else:
                require(not any(overlaps(out, 16) or (out and out[0] == 'ram') for _, out, _ in ops), 'argument-stack')
                for i, (op, _, inputs) in enumerate(ops):
                    if op == 'STORE':
                        # Only [ESP+n] above the pushes already found is provably separate.
                        add = next((o for o in ops[:i] if o[1] == inputs[1]), None)
                        require(add is not None and add[0] == 'INT_ADD' and ESP in add[2], 'argument-overwrite')
                        delta, = [v for v in add[2] if v != ESP] or [None]
                        require(delta and delta[0] == 'const' and 4 * (count - len(args)) <= delta[1] < 0x10000,
                                'argument-overwrite')
            cursor = prev
        raise Refuse('argument-window')

    def cleanup(self, call, count, bound=4):
        """The first ESP write after a cdecl call must remove exactly its arguments."""
        pc = call + self.rows[call][1]
        for _ in range(bound):
            require(pc in self.rows and pc not in self.roots and len(self.preds[pc]) == 1, 'cleanup-join')
            _, size, form, ops = self.rows[pc]
            writes = [o for o in ops if overlaps(o[1], 16)]
            if writes:
                require(self.code[pc] == bytes((0x83, 0xc4, 4 * count)) and form == 'ADD'
                        and writes == [['INT_ADD', ESP, [ESP, ['const', 4 * count, 4]]]], 'cleanup-shape')
                return pc
            require(not any(o[0] in CONTROL for o in ops), 'cleanup-control')
            pc += size
        raise Refuse('cleanup-window')


def recover(owner, imports, names=CDECL):
    """Verdict for every import load in one Owner. Only `status == 'grant'` may be generated.

    `closed` has the same proof but no reviewed service behind the name.
    """
    found = defaultdict(dict)
    for pc, row in owner.rows.items():
        hit = load_slot(row, owner.code[pc])
        if hit and hit[1] in imports:
            found[hit[0]][pc] = hit[1]
    result = []
    for reg, loads in sorted(found.items()):
        for load, fact in owner.classify(reg, loads).items():
            slot, name = loads[load], imports[loads[load]]
            item = {'owner': owner.entry, 'load': load, 'bytes': owner.code[load].hex(), 'ir': owner.rows[load][3],
                    'register': NAMES[reg // 4], 'reg_offset': reg, 'slot': slot, 'import': name, **fact}
            item['live_sha256'] = hashlib.sha256(b''.join(
                pc.to_bytes(4, 'little') + owner.code[pc] for pc in fact['live'])).hexdigest()
            try:
                require(not fact['escapes'], 'escape:' + (fact['escapes'] or [(0, '')])[0][1])
                require(fact['uses'], 'no-closed-use')
                require(name in names, 'unreviewed-import')
                require(reg not in VOLATILE, 'volatile-register')
                item['uses'] = [{'pc': pc, 'bytes': owner.code[pc].hex(), 'ir': owner.rows[pc][3],
                                 'arguments': owner.arguments(pc, names[name]),
                                 'cleanup': owner.cleanup(pc, names[name])} for pc in fact['uses']]
                item['status'] = 'grant' if name in owner.services else 'closed'
            except Refuse as why:
                item['status'], item['reason'] = 'refuse', str(why)
                item['uses'] = [{'pc': pc, 'bytes': owner.code[pc].hex()} for pc in fact['uses']]
            result.append(item)
    return sorted(result, key=lambda r: r['load'])


class Client:
    """Pinned inputs and the whole-image incoming-control index."""

    def __init__(self, repo):
        tools = repo / 'tools'
        sys.path[:0] = [str(tools), str(tools / 'offline'), str(tools / 'lift/integer'), str(tools / 'lift/whole')]
        from ghidra_listing import IMAGE, Listing
        from pe_imports import Image
        import acmdln_import
        import generate
        self.image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
        require(hashlib.sha256(self.image).hexdigest() == IMAGE, 'client-hash')
        run = repo / 'runs/sho-init-913311e'
        table = (run / 'export/functions.tsv').read_bytes()
        require(hashlib.sha256(table).hexdigest() == FUNCTIONS_SHA, 'functions-hash')
        self.layout = generate.Layout(csv.DictReader(table.decode('utf-8').splitlines(), delimiter='\t'))
        self.bounds = generate.integer.bounds
        self.listing = Listing(run / 'export/indexed')
        self.ram = ['const', self.listing.index['ram_id'], 8]
        pe = Image(self.image)
        self.imports = generate.import_names(self.image)
        for slot, name in self.imports.items():
            if name in CDECL:
                require(acmdln_import.section_flags(pe, slot - pe.base) & 0x80000000 == 0, 'writable-slot')
        self.services = {self.imports[s] for s in generate.abi.table(self.imports)}
        self.incoming, self.loads, self.gaps = defaultdict(set), [], []
        self.scan_listing(run / 'export/indexed/sho.text.jsonl.gz', generate.integer.TEXT)
        self.scan_gaps()
        self.scan_words(pe)

    def scan_listing(self, path, text):
        """One pass: direct transfers from anywhere (orphans too), import loads and undecoded gaps."""
        require(hashlib.sha256(path.read_bytes()).hexdigest() == LISTING_SHA, 'listing-hash')
        cursor = text[0]
        with gzip.open(path) as lines:
            for line in lines:
                pc, size = (int(n) for n in line[1:line.index(b',', line.index(b',') + 1)].split(b','))
                if pc != cursor:
                    self.gaps.append((cursor, pc))
                cursor = pc + size
                if b'BRANCH"' in line or b'"CALL"' in line:
                    for op, _, inputs in json.loads(line)[3]:
                        if op in ('BRANCH', 'CBRANCH', 'CALL') and inputs[0][0] == 'ram':
                            home = self.layout.owner(inputs[0][1])
                            if op == 'CALL' or self.layout.owner(pc) != home:
                                self.note(inputs[0][1], pc, 'direct')
                elif b'"MOV"' in line and size in (5, 6):
                    hit = load_slot(json.loads(line), self.image[pc - BASE:pc - BASE + size])
                    if hit and hit[1] in self.imports:
                        self.loads.append((pc, self.layout.owner(pc), self.imports[hit[1]]))
        if cursor != text[1]:
            self.gaps.append((cursor, text[1]))

    def note(self, target, source, kind):
        home = self.layout.owner(target)
        if home and target != home:
            self.incoming[home].add((target, source, kind))

    def scan_gaps(self):
        """Relative transfers starting in bytes the listing never decoded."""
        for lo, hi in self.gaps:
            for pc in range(lo, hi):
                raw = self.image[pc - BASE:pc - BASE + 6]
                if raw[0] in (0xe8, 0xe9):
                    self.note(pc + 5 + int.from_bytes(raw[1:5], 'little', signed=True) & 0xffffffff, pc, 'gap')
                elif raw[0] == 0x0f and raw[1] & 0xf0 == 0x80:
                    self.note(pc + 6 + int.from_bytes(raw[2:6], 'little', signed=True) & 0xffffffff, pc, 'gap')
                elif raw[0] == 0xeb or raw[0] & 0xf0 == 0x70 or 0xe0 <= raw[0] <= 0xe3:
                    self.note(pc + 2 + int.from_bytes(raw[1:2], 'little', signed=True), pc, 'gap')

    def scan_words(self, pe):
        """Every absolute dword in any section, aligned or not, that names an owner interior."""
        for s in pe.sections:
            raw = self.image[s['raw']:s['raw'] + s['raw_size']]
            for m in re.finditer(rb'(?s)(?=(..[\x40-\x8a]\x00))', raw):
                self.note(int.from_bytes(m[1], 'little'), pe.base + s['rva'] + m.start(), 'word')

    def owner(self, entry):
        rows = [r for a, b in self.bounds(self.layout.rows[entry]) for r in self.listing.instructions(a, b)]
        code = {pc: self.image[pc - BASE:pc - BASE + size] for pc, size, _, _ in rows}
        starts = {r[0] for r in rows}
        entering = self.incoming.get(entry, set())
        # A mid-instruction word is data or another decoding; report it, and refuse real transfers to it.
        roots = {t for t, _, kind in entering if t in starts or kind != 'word'}
        item = Owner(entry, rows, code, self.ram, roots, self.imports, self.services)
        item.entering = sorted(entering)
        return item

    def candidates(self, names=None):
        """Owners holding an import-valued register load, optionally for selected imports only."""
        return sorted({owner for _, owner, name in self.loads if owner and (names is None or name in names)})

    def entry_view(self, target, reg):
        """What a directly called guest body does with an inherited nonvolatile word."""
        if target not in self.layout.rows or target in self.layout.thunks:
            return {'status': 'thunk-or-unowned'}
        try:
            body = self.owner(target)
            states = body.flow(reg, {}, (1, False))
        except Refuse as why:
            return {'status': 'refuse', 'reason': str(why)}
        out = defaultdict(list)
        for pc, seen in sorted(states.items()):
            if any(s != OTHER for s in seen):
                ops = body.rows[pc][3]
                kind = effect(ops, reg)
                if kind == 'read' and body.code[pc] == bytes((0x50 + reg // 4,)):
                    kind = 'push'
                if kind != 'none':
                    out[kind].append(pc)
        return {'status': 'summarized', **out}


def hexed(value, key=''):
    if isinstance(value, dict):
        return {k: v if k in ('ir', 'source', 'reg_offset') else hexed(v, k) for k, v in value.items()}
    if isinstance(value, (list, tuple)):
        return [hexed(v, key) for v in value]
    return hex(value) if isinstance(value, int) and not isinstance(value, bool) else value


def census(client, names):
    items, unresolved = [], []
    for entry in client.candidates(names):
        try:
            owner = client.owner(entry)
            rows = recover(owner, client.imports)
        except (Refuse, ValueError) as why:
            unresolved.append({'owner': entry, 'reason': str(why)})
            continue
        for item in rows:
            if names is not None and item['import'] not in names:
                continue
            live = set(item['live'])
            item['incoming'] = [e for e in owner.entering if any(p <= e[0] < p + owner.rows[p][1] for p in live)]
            item['service'] = item['import'] in client.services
            if item['import'] in CDECL:
                item['boundary_views'] = []
                for pc in item['boundaries']:
                    op, _, inputs = owner.rows[pc][3][-1]
                    target = inputs[0][1] if op == 'CALL' else None
                    view = client.entry_view(target, item['reg_offset']) if target else {'status': 'indirect'}
                    item['boundary_views'].append({'pc': pc, 'target': target, **view})
            items.append(item)
    return items, unresolved


LEDGER = ['load', 'owner', 'import', 'register', 'status', 'reason', 'uses', 'conditional', 'escapes',
          'boundaries', 'kills', 'incoming', 'service']


def ledger(items, unresolved):
    def text(item, key):
        value = item.get(key, '')
        if key == 'uses':
            return ';'.join(hex(u['pc']) for u in value)
        if key in ('conditional', 'escapes'):
            return ';'.join(f'{pc:#x}:{why}' for pc, why in value)
        if key == 'incoming':
            return ';'.join(f'{t:#x}<{s:#x}:{k}' for t, s, k in value)
        if isinstance(value, list):
            return ';'.join(map(hex, value))
        return hex(value) if type(value) is int else str(value)

    lines = ['\t'.join(LEDGER)] + ['\t'.join(text(i, k) for k in LEDGER) for i in items]
    lines += ['\t'.join(['', hex(u['owner']), '', '', 'refuse-owner', u['reason']] + [''] * 7) for u in unresolved]
    return '\n'.join(lines) + '\n'


GRANTS = ['pc', 'role', 'owner', 'load', 'slot', 'reg_offset', 'import', 'size', 'bytes']


def grants(items):
    """Flat rows for the generator: one `bind` per load and one `invoke` per closed use."""
    lines = ['\t'.join(GRANTS)]
    for i in items:
        if i['status'] == 'grant':
            tail = [hex(i['owner']), hex(i['load']), hex(i['slot']), str(i['reg_offset']), i['import']]
            for pc, role, raw in [(i['load'], 'bind', i['bytes'])] + [(u['pc'], 'invoke', u['bytes']) for u in i['uses']]:
                lines.append('\t'.join([hex(pc), role, *tail, str(len(raw) // 2), raw]))
    return '\n'.join(lines) + '\n'


def plan(raw, expected_sha, image, layout, imports, approved):
    """Re-check a reviewed grants table against the generator's own inputs. Returns {pc: row}.

    `approved` maps slot to service as in abi.table. Pin `expected_sha` in the caller.
    """
    require(hashlib.sha256(raw).hexdigest() == expected_sha, 'unreviewed-grants')
    out = {}
    for r in csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t'):
        row = {k: v if k in ('role', 'import', 'bytes') else int(v, 0) for k, v in r.items()}
        pc, size = row['pc'], row['size']
        require(pc not in out and row['role'] in ('bind', 'invoke'), 'grant-row')
        require((row['role'] == 'bind') == (pc == row['load']), 'grant-role')
        require(image[pc - BASE:pc - BASE + size].hex() == row['bytes'], 'grant-bytes')
        require(row['slot'] in approved and imports.get(row['slot']) == row['import'], 'grant-slot')
        owner = row['owner']
        require(owner and owner not in layout.thunks and all(layout.owner(v) == owner for v in (pc, pc + size)),
                'grant-owner')
        out[pc] = row
    for row in out.values():
        bound = out.get(row['load'])
        require(bound and all(bound[k] == row[k] for k in ('owner', 'slot', 'reg_offset')), 'grant-without-definition')
    return out


def lower(row, code, grant, ram):
    """The TextCalls statement for one listing row, only if its own bytes and P-Code still match."""
    pc, reg, slot = row[0], grant['reg_offset'], grant['slot']
    require(pc == grant['pc'] and code.hex() == grant['bytes'], 'grant-bytes')
    definition = f"text_calls::Definition{{{grant['owner']:#x},{grant['load']:#x},{slot:#x},{reg}}}"
    if grant['role'] == 'bind':
        require(row[1] == 6 and load_slot(row, code) == (reg, slot), 'bind-shape')
        return f"text_calls::bind(m,{grant['owner']:#x},{pc:#x},{definition});"
    require(call_register(row, code, ram) == reg, 'invoke-shape')
    return f"text_calls::invoke(m,{grant['owner']:#x},{pc:#x},text_calls::Use{{{definition},{pc:#x}}});"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--all', action='store_true', help='ledger every import-valued load, not just reviewed names')
    args = parser.parse_args()
    client = Client(args.repo.resolve())
    items, unresolved = census(client, None if args.all else set(CDECL))
    (args.out / ('census.tsv' if args.all else 'candidates.tsv')).write_text(ledger(items, unresolved), 'ascii', newline='\n')
    if not args.all:
        (args.out / 'grants.tsv').write_text(grants(items), 'ascii', newline='\n')
        chosen = [hexed(i) for i in items]
        (args.out / 'flows.json').write_text(json.dumps({'flows': chosen, 'unresolved': hexed(unresolved)}, indent=1) + '\n',
                                            'ascii', newline='\n')
    print(json.dumps({'loads': len(items), 'status': Counter(i['status'] for i in items),
                      'reasons': Counter(i.get('reason', '-') for i in items),
                      'owners_refused': Counter(u['reason'].split(':')[0] for u in unresolved)}, indent=1))


if __name__ == '__main__':
    main()
