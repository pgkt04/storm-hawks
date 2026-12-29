"""Recheck consequential Storm Hawks findings from pinned bytes. Reads files as data; runs nothing from the package.

python -I -B verify_claims.py --repo <checkout> --out claims.json     (stdlib + Capstone)
"""
import argparse
import bisect
import hashlib
import json
import struct
from collections import Counter, defaultdict
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

FMOD_EVENT = 'Storm Hawks Sky Race/dev/game/fmod_event.dll'
SHO = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    SHO: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    FMOD_EVENT: '8ce7f1ed5a0dfadbfabeff7827210a6200e597dc41672456a5c0246bba95c1c5',
    'runs/inspection/fmodex/image.bin': 'c159b46f7bee75594f6a8c2980c79c866103815f4e59a2475b117ebf8da04a15',
    'runs/inspection/umbra/image.bin': '38f29dcdbe74036e008db1a97a307ff8137a62a55f36141e41c6898a87532884',
}
TEXT_SIZE = {'fmodex': 540672, 'umbra': 692224}
JCC = {'loop', 'loope', 'loopne', 'jecxz', 'jcxz'}


def u32(data, at, order='<'):
    return struct.unpack_from(order + 'I', data, at)[0]


class Image:
    def __init__(self, data):
        self.data = data
        nt = u32(data, 0x3c)
        count, opt_size = struct.unpack_from('<H', data, nt + 6)[0], struct.unpack_from('<H', data, nt + 20)[0]
        opt = nt + 24
        self.base = u32(data, opt + 28)
        self.import_rva = u32(data, opt + 104)
        self.sections = [struct.unpack_from('<8s4I', data, opt + opt_size + 40 * i) for i in range(count)]
        text = next(s for s in self.sections if s[0].rstrip(b'\0') == b'.text')
        self.start = self.base + text[2]
        self.text = data[text[4]:text[4] + min(text[1], text[3])]
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)
        self.md.detail = True
        self.calls = defaultdict(list)
        for i in range(len(self.text) - 4):
            if self.text[i] in (0xe8, 0xe9):
                target = self.start + i + 5 + struct.unpack_from('<i', self.text, i + 1)[0]
                self.calls[target & 0xffffffff].append(self.start + i)

    def offset(self, rva):
        for _, _, start, size, raw in self.sections:
            if start <= rva < start + size:
                return raw + rva - start
        raise ValueError(f'RVA {rva:#x} has no file data')

    def name(self, rva):
        at = self.offset(rva)
        return self.data[at:self.data.index(b'\0', at)].decode('latin1')

    def imports(self):
        at, found = self.offset(self.import_rva), {}
        while u32(self.data, at + 12):
            lookup, _, _, name, iat = struct.unpack_from('<5I', self.data, at)
            table, i = self.offset(lookup or iat), 0
            while entry := u32(self.data, table + 4 * i):
                found[self.base + iat + 4 * i] = (self.name(name).lower(),
                                                 entry & 0xffff if entry >> 31 else self.name(entry + 2))
                i += 1
            at += 20
        return found

    def insn(self, va):
        at = va - self.start
        return next(self.md.disasm(self.text[at:at + 15], va))

    def exits_avoiding(self, entry, sites):
        """Follow direct flow from entry, stopping at sites. Return exits still reached and the branches that lead away.
        Calls are assumed to return; exceptions are not modelled."""
        graph, todo = {}, [entry]
        while todo:
            va = todo.pop()
            if va in graph:
                continue
            ins = self.insn(va)
            nxt = []
            mnem = ins.mnemonic
            if mnem.startswith('ret'):
                pass
            elif mnem.startswith('j') or mnem in JCC:
                if not ins.op_str.startswith('0x'):
                    raise ValueError(f'indirect jump at {va:#x}')
                nxt = [int(ins.op_str, 16)] + ([] if mnem == 'jmp' else [va + ins.size])
            else:
                nxt = [va + ins.size]
            graph[va] = nxt
            todo += nxt
        missing = [hex(s) for s in sites if s not in graph]
        if missing:
            raise ValueError(f'sites not reached from {entry:#x}: {missing}')
        seen, todo = set(), [entry]
        while todo:
            va = todo.pop()
            if va not in seen and va not in sites:
                seen.add(va)
                todo += graph[va]
        can_hit, back = set(sites), defaultdict(list)
        for va, nxt in graph.items():
            for target in nxt:
                back[target].append(va)
        todo = list(sites)
        while todo:
            for va in back[todo.pop()]:
                if va not in can_hit:
                    can_hit.add(va)
                    todo.append(va)
        away = sorted(va for va in seen & can_hit if len(graph[va]) == 2 and any(t not in can_hit for t in graph[va]))
        return sorted(va for va in seen if not graph[va]), away


def pyc(data):
    """Bounded marshal reader for Python 2.5 records. Returns code records, never code objects."""
    if data[:4] != b'\xb3\xf2\r\n':
        raise ValueError('wrong magic')
    at, interned, records = 8, [], []

    def take(size):
        nonlocal at
        if not 0 <= size <= len(data) - at:
            raise ValueError('record exceeds file')
        at += size
        return data[at - size:at]

    def integer():
        return struct.unpack('<i', take(4))[0]

    def value(depth=0):
        if depth > 60:
            raise ValueError('nesting limit')
        kind = take(1)
        if kind in b'NTF.S0':
            return kind
        if kind == b'i':
            return integer()
        if kind == b'I' or kind == b'g':
            return take(8)
        if kind == b'f':
            return take(take(1)[0])
        if kind == b'l':
            return take(2 * abs(integer()))
        if kind in b'stu':
            text = take(integer())
            if kind == b't':
                interned.append(text)
            return text
        if kind == b'R':
            return interned[integer()]
        if kind in b'([':
            return [value(depth + 1) for _ in range(integer())]
        if kind == b'c':
            row = {'argcount': integer()}
            records.append(row)
            take(12)
            for key in ('code', 'consts', 'names', 'varnames', 'freevars', 'cellvars', 'filename', 'name'):
                row[key] = value(depth + 1)
            row['line'] = integer()
            value(depth + 1)
            return row
        raise ValueError(f'unsupported record {kind!r}')

    value()
    if at != len(data):
        raise ValueError('trailing data')
    return records


def steps(code):
    at = high = 0
    while at < len(code):
        start, op, arg = at, code[at], None
        at += 1
        if op >= 90:
            arg = code[at] | code[at + 1] << 8 | high
            at, high = at + 2, 0
            if op == 143:
                high = arg << 16
        yield start, op, arg


def flat(root, stem, order='>', bias=0x1000):
    """Count memory-indirect call/jump operands which name an import slot."""
    data = (root / f'runs/inspection/{stem}/image.bin').read_bytes()
    rows = (root / f'runs/inspection/{stem}/imports.tsv').read_text().splitlines()[1:]
    slots = {int(r.split('\t')[0], 16): r.split('\t')[1:] for r in rows}
    hits = [(i, u32(data, i + 2, order) + bias) for i in range(TEXT_SIZE[stem] - 6)
            if data[i] == 0xff and data[i + 1] in (0x15, 0x25)]
    return data, slots, [(i, slot) for i, slot in hits if slot in slots]


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument('--repo', type=Path, required=True)
    cli.add_argument('--out', type=Path, required=True)
    args = cli.parse_args()
    root, rows = args.repo, []

    def row(name, source, ok, seen, limit):
        rows.append({'claim': name, 'source': source, 'verdict': 'REPRODUCED' if ok else 'DIFFERS',
                     'observed': seen, 'limit': limit})

    for rel, want in PINS.items():
        if hashlib.sha256((root / rel).read_bytes()).hexdigest() != want:
            raise SystemExit(f'input changed: {rel}')
    exe = Image((root / SHO).read_bytes())
    imports = exe.imports()
    thunk = {}
    for i in range(len(exe.text) - 5):
        if exe.text[i:i + 2] == b'\xff\x25' and u32(exe.text, i + 2) in imports:
            thunk[exe.start + i] = imports[u32(exe.text, i + 2)]
    ws2 = sorted(n for d, n in imports.values() if d == 'ws2_32.dll')
    row('client Winsock imports', 'OfflineG, LoginPath', len(ws2) == 24 and not {4, 13} & set(ws2) and {20, 52} <= set(ws2),
        {'ordinals': ws2}, 'direct imports only; ordinals 4 connect and 13 listen absent; send, sendto, gethostbyname present')

    chain = [  # function, site(s), target, meaning
        (0x426650, [0x42679c], 0x7bfba0, 'Winsock start helper'),
        (0x426650, [0x4267b3], 0x43efb0, 'connection singleton'),
        (0x43efb0, [0x43eff0], 0x43ede0, 'first-use constructor'),
        (0x43ede0, [0x43ee9a], 0x43dfb0, 'UDP socket'),
        (0x43ede0, [0x43eea3], 0x43e020, 'bind 0.0.0.0:0'),
        (0x43ede0, [0x43ee2e], 0x457a80, 'server connection'),
        (0x457a80, [0x457b74], 0x7bd760, 'Mercury nub'),
        (0x7bd760, [0x7bdd7b], 0x7bb1f0, 'nub socket setup'),
        (0x7bb1f0, [0x7bb28f], 0x43dfb0, 'second UDP socket'),
        (0x43ede0, [0x43ef3c], 0x7c2410, 'logger forwarder'),
        (0x7c2410, [0x7c24f8], 0x7c2180, 'logger init'),
        (0x7c2180, [0x7c2193], 0x7c0570, 'find loggers'),
        (0x7c0570, [0x7c05f8], 0x7cbf60, 'query, address -1'),
        (0x7cbf60, [0x7cc05d], 0x7cbc90, 'send query, port 20018'),
        (0x7cbc90, [0x7cbd68], 0x7b3900, 'endpoint send'),
        (0x7b3900, [0x7b39b8], 0x82ad9e, 'sendto'),
    ]
    seen, ok = [], exe.data[exe.offset(0x8a8694 - exe.base):][:4] == struct.pack('<I', 0x426650)
    for entry, sites, target, meaning in chain:
        direct = all(int(exe.insn(s).op_str, 16) == target for s in sites)
        exits, away = exe.exits_avoiding(entry, sites)
        ok &= direct
        seen.append({'function': hex(entry), 'call': hex(sites[0]), 'target': hex(target), 'meaning': meaning,
                     'edge': direct, 'exits_avoiding_call': len(exits), 'branches_away': [hex(a) for a in away]})
    port = exe.insn(0x7cc049)
    ok &= port.op_str == '0x4e32' and exe.insn(0x7c05ec).op_str in ('-1', '0xffffffff') and thunk[0x82ad9e][1] == 20
    row('automatic UDP broadcast before script or login', 'LoginPath, WatcherNet', ok, {'chain': seen, 'port': 0x4e32},
        'Static path. Calls assumed to return, exceptions ignored. Delivery, reply and execution not observed.')

    row('discovery enable has one direct path', 'DiscoveryNet', exe.calls[0x48f9c0] == [0x48fc6e] and
        exe.calls[0x48fc40] == [] and exe.insn(0x48f9ca).mnemonic == 'je',
        {'callers_of_enable': [hex(a) for a in exe.calls[0x48f9c0]]},
        'The setter is reached through an attribute map. Separate from the automatic logger broadcast on the same port.')
    row('native eval entry callers', 'ScriptSafety', exe.calls[0x656410] == [0x4bd85e, 0x4bf7df, 0x63c9ad, 0x6b017d],
        {'callers': [hex(a) for a in exe.calls[0x656410]]}, 'Caller count only; labels and input reachability are the peer finding')

    callers = {hex(t): [hex(a) for a in exe.calls[t]] for t in (0x4203f0, 0x47c1d0, 0x476550)}
    pushes = {hex(a): exe.insn(a - 2).op_str for a in exe.calls[0x4203f0]}
    row('restart and update callers', 'W0 network-paths.json (incomplete)',
        callers['0x4203f0'] == ['0x44c429', '0x4765f1', '0x47847f', '0x49670a']
        and callers['0x47c1d0'] == ['0x47cb70', '0x47cc3e'],
        {'callers': callers, 'argument_before_0x4203f0': pushes},
        'Direct rel32 only. 0x49670a passes 0 (close, no relaunch). 0x47cc30 is stored as a callback at 0x47d561.')

    table = exe.offset(0x8a4a48 - exe.base)
    roots = {v for v in struct.unpack_from('<1954I', exe.data, table) if v}
    ranges = []
    for line in (root / 'runs/sho-wave0-913311e/output/client-functions.tsv').read_text().splitlines()[1:]:
        ranges += [tuple(int(x, 16) for x in r.split('-')) for r in line.split('\t')[5].split(';')]
    ranges.sort()
    starts = [r[0] for r in ranges]
    owned = sum(1 for v in roots if (i := bisect.bisect_right(starts, v)) and ranges[i - 1][1] >= v)
    row('CRT initializer coverage', 'OfflineG, CrtRoots, CrtGroups', (len(roots), len(roots) - owned) == (1301, 1168),
        {'targets': len(roots), 'unowned': len(roots) - owned}, 'coverage of the W0 census, not the current database')
    regs = {hex(t): sum(0x88e000 <= a < 0x89e000 for a in exe.calls[t]) for t in (0x65a6a0, 0x65a6f0, 0x65a720)}
    row('third registration form', 'BindingIndex', len(exe.calls[0x65a720]) == 93,
        {'all_calls': {hex(t): len(exe.calls[t]) for t in (0x65a6a0, 0x65a6f0, 0x65a720)}, 'in_CRT_stub_area': regs},
        'W0 binding table omits 0x65a720; registration does not prove availability at a given phase')

    event = Image((root / FMOD_EVENT).read_bytes())
    event_imports = event.imports()
    slot = lambda va: event_imports.get(u32(event.text, va - event.start + 2), ('', ''))[1]
    plugin = int(event.insn(0x10016320).op_str, 16)
    tables = [event.base + s[2] + i for s in event.sections if s[0].rstrip(b'\0') == b'.rdata'
              for i in range(0, s[3] - 3, 4) if u32(event.data, s[4] + i) == 0x10016250]
    text = {hex(v): event.name(v - event.base) for v in (0x10023690, 0x100237b0, 0x100237a8)}
    startup = [int(exe.insn(a).op_str, 16) == t for a, t in ((0x4273ea, 0x813bc0),)]
    row('FMOD Event scans the working directory for plugin DLLs', 'DllBoundary',
        all(startup) and slot(0x1001628e) == '_findfirst' and slot(plugin).startswith('?loadPlugin@')
        and text == {'0x10023690': '.\\', '0x100237b0': '%s%s*.*', '0x100237a8': '.dll'} and len(tables) == 1,
        {'strings': text, 'find': slot(0x1001628e), 'load': slot(plugin), 'method_pointer': [hex(t) for t in tables]},
        'Static route from audio startup 0x4273ea to 0x813d2b. Interface dispatch joined by one table slot, not observed.')

    middleware = {}
    for stem in TEXT_SIZE:
        data, slots, hits = flat(root, stem)
        text = data[:TEXT_SIZE[stem]]
        calls = defaultdict(list)
        for i in range(len(text) - 4):
            if text[i] == 0xe8:
                calls[(i + 5 + struct.unpack_from('<i', text, i + 1)[0]) & 0xffffffff].append(i)
        sockets = {i: slots[s][1] for i, s in hits if slots[s][0].lower() == 'wsock32.dll'}
        middleware[stem] = {
            'indirect_import_sites': len(hits), 'slots_named_by_FF15_FF25': len({s for _, s in hits}), 'slots': len(slots),
            'little_endian_sites': len(flat(root, stem, '<', 0)[2]) + len(flat(root, stem, '<', -0x10000000)[2]),
            'socket_thunks': {hex(0x10001000 + i): n for i, n in sockets.items()},
            'socket_thunk_calls': sorted(hex(0x10001000 + a) for i in sockets for a in calls[i])}
    row('flat DLL address form and FMOD sockets', 'DllBoundary, UmbraImports, FmodSockets',
        middleware['fmodex']['indirect_import_sites'] == 292 and middleware['umbra']['indirect_import_sites'] == 326
        and len(middleware['fmodex']['socket_thunks']) == 14 and len(middleware['fmodex']['socket_thunk_calls']) == 20
        and not any(m['little_endian_sites'] for m in middleware.values()), middleware,
        'Stored operand is big-endian offset from RVA 0x1000. FMOD connect exists; no reachable network URL shown.')

    base, evals, names, sites, strings = root / 'Storm Hawks Sky Race/dev/res', [], Counter(), 0, defaultdict(list)
    native_only = {b'serverDiscovery', b'resUpdateInstallAndRelaunch', b'restartGame', b'addWatcher'}
    total, stale = Counter(), []
    cached = json.loads((root / 'runs/sho-wave0-913311e/output/PythonO_modules.json').read_text(encoding='utf-8'))
    skipped = [m for m in cached['modules'] if m['module'].endswith('/keys')]
    cached_loads = sum(line.startswith('BigWorld\t') and '/keys.pyc\t' in line for line in
                       (root / 'runs/sho-wave0-913311e/output/script-host-sites.tsv').read_text().splitlines())
    for path in sorted(base.rglob('*.pyc')):
        if path.name == 'keys.pyc':  # named by the no-key-files rule; use cached counts only
            continue
        records, rel = pyc(path.read_bytes()), path.relative_to(base).as_posix()
        total.update(files=1, records=len(records), bytes=sum(len(r['code']) for r in records))
        for rec in records:
            if rel.endswith('/CharacterModel.pyc') and rec['name'] == b'HumanCharacter':
                stale.append([rec['argcount'], [v.decode() for v in rec['varnames'][:rec['argcount']]]])
            last = None
            for at, op, arg in steps(rec['code']):
                loaded = rec['names'][arg] if op in (101, 105, 116) else None
                if op in (101, 116) and loaded == b'eval':
                    evals.append(f'{rel}:{rec["name"].decode()}@{at}')
                if op == 105 and last == b'BigWorld':
                    names[loaded.decode()] += 1
                last = loaded if op in (101, 116) else None
            for item in rec['names'] + [c for c in rec['consts'] if isinstance(c, bytes)]:
                if item in native_only:
                    strings[item.decode()].append(rel)
    row('script inventory and eval sites', 'PythonO, ReviewEvidence',
        [total['files'] + len(skipped), total['records'] + sum(m['code_objects'] for m in skipped),
         total['bytes'] + sum(m['code_bytes'] for m in skipped)] == [106, 1370, 143532] and len(evals) == 11 and sum(names.values()) + cached_loads == 342,
        {'read': total, 'not_opened': [m['module'] for m in skipped], 'eval_sites': evals, 'BigWorld_loads': sum(names.values()), 'cached_BigWorld_loads': cached_loads, 'BigWorld_names': len(names)},
        'Own reader. Native eval sinks (ScriptSafety) are outside this count.')
    row('scripts do not directly name update, restart, discovery or watcher functions', 'DiscoveryNet (serverDiscovery)',
        not strings and names['connect'] == 1, {'matches': strings, 'connect_loads': names['connect']},
        'Whole names or string constants in 105 dev/res modules (keys.pyc not opened). Built strings, native callbacks and console input not excluded.')
    row('CharacterModel source is stale', 'CharacterDelta, ScriptCompare', stale and stale[0][0] == 5, stale,
        'Pinned compiled record only; historical source comparison is in the peer reports')

    controls = {}
    good = (base / 'entities/client/Account.pyc').read_bytes()
    for label, bad in (('truncated', good[:-1]), ('extra byte', good + b'N'), ('wrong magic', b'\0' + good[1:])):
        try:
            pyc(bad)
            controls['script reader: ' + label] = 'NOT_REJECTED'
        except (ValueError, IndexError):
            controls['script reader: ' + label] = 'REJECTED'
    for entry, site, gate in ((0x47c640, 0x47cb70, 0x47c683), (0x48fc40, 0x48fc6e, 0x48fc65)):
        exits, away = exe.exits_avoiding(entry, [site])
        controls[f'path check finds the gate before {site:#x}'] = 'REJECTED' if exits and gate in away else 'NOT_REJECTED'
    shifted = struct.unpack_from('<1954I', exe.data, table + 1)
    controls['CRT table read one byte late'] = 'REJECTED' if len({v for v in shifted if v} & roots) < 10 else 'NOT_REJECTED'
    report = {'inputs': PINS, 'claims': rows, 'controls': controls,
              'scope': 'static reproduction; no original code ran and no network activity was observed'}
    args.out.write_text(json.dumps(report, indent=1) + '\n', encoding='utf-8')
    failed = [r['claim'] for r in rows if r['verdict'] != 'REPRODUCED'] + [c for c, v in controls.items() if v != 'REJECTED']
    print(json.dumps({'claims': len(rows), 'controls': len(controls), 'failed': failed}))
    return bool(failed)


if __name__ == '__main__':
    raise SystemExit(main())
