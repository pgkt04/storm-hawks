"""Static sho.exe -> fmod_event.dll -> fmodex.dll API inventory. Reads bytes only; never loads or runs a DLL.

python -I -B fmod_surface.py --game DIR --flat DIR/fmodex --functions client-functions.tsv --out DIR
"""
import argparse
import bisect
import collections
import csv
import hashlib
import json
import re
import struct
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

PINS = {
    'sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'fmod_event.dll': '8ce7f1ed5a0dfadbfabeff7827210a6200e597dc41672456a5c0246bba95c1c5',
    'fmodex.dll': 'a63a5d0351bdd626b4c5d4951de39a8d91020b4bef75003d75b412c972c2da53',
    'image.bin': 'c159b46f7bee75594f6a8c2980c79c866103815f4e59a2475b117ebf8da04a15',
}
PHASES = ('startup', 'frame', 'script', 'engine-only', 'shutdown')
SOUND_CODE = (0x8113A0, 0x817958)  # SoundManager + PySound; swept linearly because Ghidra bodies have gaps

# sho.exe virtual call sites, reviewed by hand. site, interface, method, phase, argument bytes, note
VIRTUAL = (
    (0x813D2B, 'EventSystem', 'init', 'startup', 'args (64,0,0,0)'),
    (0x8114AB, 'EventSystem', 'setMediaPath', 'startup', 'soundMgr/mediapath'),
    (0x813315, 'EventSystem', 'load', 'startup', 'soundMgr/soundbanks; also on demand for project-qualified paths'),
    (0x8113C9, 'EventSystem', 'update', 'frame', ''),
    (0x81162B, 'EventSystem', 'set3DListenerAttributes', 'frame', 'listener 0'),
    (0x811677, 'EventSystem', 'getCategory', 'script', "'master'; BigWorld.setMasterVolume"),
    (0x8116B3, 'EventCategory', 'setVolume', 'script', 'BigWorld.setMasterVolume'),
    (0x813565, 'EventProject', 'getGroup', 'script', 'cacheevents=1, first use of a group'),
    (0x8135EE, 'EventGroup', 'getEvent', 'script', 'mode=0'),
    (0x8147CA, 'EventGroup', 'getEventByIndex', 'script', 're-acquire a PySound event'),
    (0x813895, 'EventGroup', 'loadEventData', 'engine-only', 'one site selects load or free'),
    (0x813895, 'EventGroup', 'freeEventData', 'engine-only', 'one site selects load or free'),
    (0x813ACB, 'EventProject', 'release', 'shutdown', 'SoundManager destructor'),
)
EVENT_SYSTEM_GLOBAL = 0x100239D0  # fmod_event.dll: EventSystemI singleton pointer
# fmod_event.dll calls through the vtable of an fmodex Sound object (createSound output or its +0x80 subsound array),
# reviewed by hand. These bypass the named import table.
SOUND_PRIVATE = {0x1000AB0C: 0x8C, 0x1000AB53: 0xA8, 0x1000AB68: 0x54, 0x1000AB8D: 0xA8, 0x1000B908: 0xAC}
SPLIT_SITE = {0x813895: ({4, 8}, 'two branch-selected slots; 3 pushes on each path by manual review')}
CALLEE_SAVE_PUSH = {0x8113C9: 1}  # push esi between the null check and the arguments

IMPORT_PHASE = {
    '_FMOD_EventSystem_Create@4': 'startup',
    'start@Event': 'script', 'stop@Event': 'script', 'getInfo@Event': 'script', 'getParentGroup@Event': 'script',
    'getState@Event': 'script', 'set3DAttributes@Event': 'script', 'setCallback@Event': 'script',
    'getParameter@Event': 'script', 'getParameterByIndex@Event': 'script', 'getInfo@EventParameter': 'script',
    'getRange@EventParameter': 'script', 'setValue@EventParameter': 'script',
    'getVolume@Event': 'engine-only', 'setVolume@Event': 'engine-only', 'getValue@EventParameter': 'engine-only',
    'getVelocity@EventParameter': 'engine-only', 'setVelocity@EventParameter': 'engine-only',
}

CS = Cs(CS_ARCH_X86, CS_MODE_32)
CS.detail = True


def require(ok, message):
    if not ok:
        raise SystemExit('FAIL ' + message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def short(name):
    match = re.match(r'\?(\w+)@(\w+)@FMOD@@', name)
    return f'{match[1]}@{match[2]}' if match else name


class PE:
    def __init__(self, path):
        self.data = path.read_bytes()
        self.sha = sha(self.data)
        require(self.sha == PINS[path.name], 'hash ' + path.name)
        pe = struct.unpack_from('<I', self.data, 60)[0]
        count, size = struct.unpack_from('<H', self.data, pe + 6)[0], struct.unpack_from('<H', self.data, pe + 20)[0]
        opt = pe + 24
        self.entry, self.base = (struct.unpack_from('<I', self.data, opt + i)[0] for i in (16, 28))
        self.dirs = [struct.unpack_from('<II', self.data, opt + 96 + 8 * i) for i in range(16)]
        self.secs = [struct.unpack_from('<IIII', self.data, opt + size + 40 * i + 8) for i in range(count)]

    def off(self, va):
        rva = va - self.base
        for _, start, raw, pos in self.secs:
            if start <= rva < start + raw:
                return rva - start + pos
        return None

    def u32(self, va):
        pos = self.off(va)
        return None if pos is None else struct.unpack_from('<I', self.data, pos)[0]

    def text(self, va):
        pos = self.off(va)
        return self.data[pos:self.data.index(b'\0', pos)].decode('latin1')

    def imports(self):
        out, desc = {}, self.base + self.dirs[1][0]
        while name := self.u32(desc + 12):
            lookup, iat = self.u32(desc) or self.u32(desc + 16), self.u32(desc + 16)
            i = 0
            while thunk := self.u32(self.base + lookup + i):
                symbol = f'#{thunk & 0xffff}' if thunk >> 31 else self.text(self.base + thunk + 2)
                out[self.base + iat + i] = self.text(self.base + name), symbol
                i += 4
            desc += 20
        return out

    def exports(self):
        head = self.base + self.dirs[0][0]
        funcs, names, ordinals = (self.base + self.u32(head + i) for i in (28, 32, 36))
        out = {}
        for i in range(self.u32(head + 24)):
            index = struct.unpack_from('<H', self.data, self.off(ordinals + 2 * i))[0]
            out[self.text(self.base + self.u32(names + 4 * i))] = self.base + self.u32(funcs + 4 * index)
        return out

    def relocs(self):
        at, size = self.dirs[5]
        at += self.base
        end, out = at + size, set()
        while at < end:
            page, block = self.u32(at), self.u32(at + 4)
            for i in range(8, block, 2):
                word = struct.unpack_from('<H', self.data, self.off(at + i))[0]
                if word >> 12 == 3:
                    out.add(self.base + page + (word & 0xFFF))
            at += block
        return out


class Graph:
    """Recursive-descent call graph. `absolute(ins)` yields the relocated 32-bit operand VAs of an instruction."""

    def __init__(self, code, start, imports, absolute, table=None):
        self.code, self.start, self.end = code, start, start + len(code)
        self.imports, self.absolute, self.table = imports, absolute, table
        self.cache = {}

    def inside(self, va):
        return self.start <= va < self.end

    def decode(self, va):
        return next(CS.disasm(self.code[va - self.start:va - self.start + 16], va), None)

    def scan(self, root):
        if root in self.cache:
            return self.cache[root]
        node = dict(imports=set(), calls=set(), taken=set(), data=set(), virtual=set())
        self.cache[root] = node
        seen, work = set(), [root]
        while work:
            va, loaded, origin = work.pop(), {}, {}
            while va not in seen and self.inside(va):
                ins = self.decode(va)
                if ins is None:
                    break
                seen.add(va)
                ops, name = ins.operands, ins.mnemonic
                direct = (name == 'call' or name.startswith(('j', 'loop'))) and ops[0].type == X86_OP_IMM
                if not direct:
                    for value in self.absolute(ins):
                        if value in self.imports:
                            node['imports'].add((value, va))
                        elif self.inside(value):
                            node['taken'].add(value)
                        else:
                            node['data'].add(value)
                if name == 'mov' and ops[0].type == X86_OP_REG and ops[1].type == X86_OP_MEM:
                    mem = ops[1].mem
                    loaded[ops[0].reg] = mem.disp if mem.base else None
                    origin[ops[0].reg] = origin.get(mem.base) if mem.base else mem.disp & 0xFFFFFFFF
                if direct:
                    target = ops[0].imm & 0xFFFFFFFF
                    if name == 'call':
                        node['calls'].add(target)
                    elif name == 'jmp':
                        va = target
                        continue
                    else:
                        work.append(target)
                elif name in ('call', 'jmp'):
                    op = ops[0]
                    if op.type == X86_OP_MEM and op.mem.index and name == 'jmp' and self.table:
                        work += self.table(op.mem.disp & 0xFFFFFFFF)
                    elif op.type == X86_OP_MEM and op.mem.base:
                        node['virtual'].add((va, op.mem.disp, origin.get(op.mem.base)))
                    elif op.type == X86_OP_REG and loaded.get(op.reg) is not None:
                        node['virtual'].add((va, loaded[op.reg], origin.get(op.reg)))
                if name in ('jmp', 'int3') or name.startswith('ret'):
                    break
                va += ins.size
        return node

    def closure(self, roots, taken=False, vtables=None, live=(), unique=None):
        """Direct calls; optionally address-taken code, resolved EventSystemI-private slots,
        and offset-matched slots of every live vtable."""
        parent, work, live, offsets = {}, [(r, None) for r in roots], set(live), set()
        while True:
            while work:
                va, up = work.pop()
                if va in parent or not self.inside(va):
                    continue
                parent[va] = up
                node = self.scan(va)
                work += [(x, va) for x in node['calls']] + ([(x, va) for x in node['taken']] if taken else [])
                work += [(x, va) for _, x in self.private_calls(va, unique or {})]
                if vtables is not None:
                    live |= node['data'] & vtables.keys()
                    offsets |= {o for _, o, _ in node['virtual']}
            if vtables is not None:
                for table in live:
                    slots = vtables[table]
                    work += [(slots[o // 4], ('slot', table, o)) for o in offsets
                             if o % 4 == 0 and 0 <= o // 4 < len(slots) and slots[o // 4] not in parent]
            if not work:
                return parent, live

    def private_calls(self, va, unique):
        """Offset exists only in EventSystemI's table and the object is `this` of one of its methods or the singleton."""
        return [(site, unique[o]) for site, o, source in self.scan(va)['virtual']
                if o in unique and (source == EVENT_SYSTEM_GLOBAL or va in unique['methods'])]

    def reached(self, parent):
        out = {}
        for va in parent:
            for slot, site in self.scan(va)['imports']:
                out.setdefault(slot, []).append(site)
        return {k: sorted(v) for k, v in out.items()}


def event_vtables(event, relocs, code_end):
    refs = {event.u32(a) for a in relocs if event.base + 0x1000 <= a < code_end}

    def code_ptr(va):
        return va in relocs and event.base + 0x1000 <= event.u32(va) < code_end
    out = {}
    for start in sorted(v for v in refs if v >= code_end and code_ptr(v)):
        slots, va = [], start
        while code_ptr(va) and (va == start or va not in refs):
            slots.append(event.u32(va))
            va += 4
        out[start] = slots
    return out


def interface_tables(vtables, exports):
    """Name the public interface tables from exported virtual ...@<Class>I@FMOD@@UAG symbols."""
    by_va = collections.defaultdict(dict)
    for name, va in exports.items():
        if match := re.match(r'\?(\w+)@(\w+)I@FMOD@@UAG', name):
            by_va[va][match[2]] = match[1]
    out = {}
    for table, slots in vtables.items():
        votes = collections.Counter(c for va in slots for c in by_va.get(va, ()))
        if votes:
            cls, count = votes.most_common(1)[0]
            if count > len(out.get(cls, (0, {}))[1]):
                out[cls] = table, {by_va[va][cls]: 4 * i for i, va in enumerate(slots) if cls in by_va.get(va, ())}
    return out


def check_wrappers(graph, exports, tables):
    """Each C wrapper _FMOD_<Class>_<Method>@N must dispatch through the slot derived from the C++ vtable."""
    checked, skipped = 0, []
    for name, va in exports.items():
        match = re.match(r'_FMOD_(Event\w*?)_(\w+)@(\d+)$', name)
        if not match or match[2] == 'Create':
            continue
        slots = {k.lower(): v for k, v in tables[match[1]][1].items()}
        node = graph.scan(va)
        found = {o for _, o, _ in node['virtual']} or {o for c in node['calls'] for _, o, _ in graph.scan(c)['virtual']}
        if match[2].lower() not in slots or not found:
            skipped.append(name)
            continue
        require(found == {slots[match[2].lower()]}, f'slot disagreement {name} {found}')
        checked += 1
    return checked, skipped


def client_sites(sho, imports, functions):
    code = sho.data[sho.off(0x401000):sho.off(0x401000) + sho.secs[0][2]]
    starts = [f[0] for f in functions]

    def owner(va):
        i = bisect.bisect_right(starts, va)
        for start, ranges in reversed(functions[max(0, i - 6):i]):
            if any(a <= va <= b for a, b in ranges):
                return f'{start:#x}'
        return 'ghidra-gap'
    thunks = {}
    for match in re.finditer(rb'\xff\x25', code):
        if match.start() + 6 <= len(code):
            slot = struct.unpack_from('<I', code, match.start() + 2)[0]
            if imports.get(slot, ('',))[0] == 'fmod_event.dll':
                require(slot not in thunks, 'duplicate thunk')
                thunks[slot] = 0x401000 + match.start()
    callers = collections.defaultdict(list)
    for match in re.finditer(rb'[\xe8\xe9]', code):
        i = match.start()
        if i + 5 <= len(code):
            callers[(0x401006 + i - 1 + struct.unpack_from('<i', code, i + 1)[0]) & 0xFFFFFFFF].append(0x401000 + i)
    refs = {slot: len(re.findall(re.escape(struct.pack('<I', slot)), code)) for slot in thunks}
    require(set(refs.values()) == {1}, 'IAT slot used outside its thunk')
    sweep = list(CS.disasm(sho.data[sho.off(SOUND_CODE[0]):sho.off(SOUND_CODE[1])], SOUND_CODE[0]))
    require(sweep[-1].address + sweep[-1].size == SOUND_CODE[1], 'linear sweep stopped early')
    return thunks, callers, owner, sweep


def check_virtual(sweep, tables, exports):
    index = {ins.address: i for i, ins in enumerate(sweep)}
    size = {n.rsplit('@', 1)[0].lower(): int(n.rsplit('@', 1)[1]) for n in exports if n.startswith('_FMOD_')}
    rows = []
    for site, cls, method, phase, note in VIRTUAL:
        i, slot = index[site], tables[cls][1][method]
        reg = sweep[i].operands[0].reg
        loads = {p.operands[1].mem.disp for p in sweep[i - 12:i]
                 if p.mnemonic == 'mov' and p.operands[0].type == X86_OP_REG and p.operands[0].reg == reg
                 and p.operands[1].type == X86_OP_MEM and p.operands[1].mem.base}
        want = size[f'_fmod_{cls}_{method}'.lower()]
        if site in SPLIT_SITE:
            require(SPLIT_SITE[site][0] <= loads and slot in loads, f'split slot {site:#x}')
            argcheck = 'manual: ' + SPLIT_SITE[site][1]
        else:
            last = next(p for p in reversed(sweep[:i]) if p.operands and p.operands[0].type == X86_OP_REG
                        and p.operands[0].reg == reg and p.mnemonic == 'mov')
            require(last.operands[1].mem.disp == slot, f'slot at {site:#x}')
            pushes = 0
            for p in reversed(sweep[:i]):
                if p.mnemonic == 'call' or p.mnemonic.startswith(('j', 'ret')):
                    break
                pushes += p.mnemonic == 'push'
            require(4 * (pushes - CALLEE_SAVE_PUSH.get(site, 0)) == want, f'argument bytes at {site:#x}')
            argcheck = 'pushes match decorated C API size'
        rows.append(dict(kind='virtual', api=f'{method}@{cls}', phase=phase, slot=f'{slot:#x}', arg_bytes=want,
                         sites=[f'{site:#x}'], check=argcheck, note=note))
    return rows


def main():
    parser = argparse.ArgumentParser()
    for name in ('game', 'flat', 'functions', 'out'):
        parser.add_argument('--' + name, type=Path, required=True)
    args = parser.parse_args()
    sho, event, core = (PE(args.game / n) for n in ('sho.exe', 'fmod_event.dll', 'fmodex.dll'))
    flat = (args.flat / 'image.bin').read_bytes()
    require(sha(flat) == PINS['image.bin'], 'hash image.bin')
    sho_imp, event_imp = sho.imports(), event.imports()
    event_exp, core_exp = event.exports(), core.exports()
    used = {k: v[1] for k, v in sho_imp.items() if v[0] == 'fmod_event.dll'}
    core_used = {k: v[1] for k, v in event_imp.items() if v[0] == 'fmodex.dll'}
    require(not set(used.values()) - event_exp.keys(), 'unresolved fmod_event import')
    require(not set(core_used.values()) - core_exp.keys(), 'unresolved fmodex import')

    with args.functions.open(encoding='utf-8') as handle:
        functions = [(int(r['entry_va'], 16), [tuple(int(x, 16) for x in span.split('-'))
                      for span in r['inclusive_ranges'].split(';')]) for r in csv.DictReader(handle, delimiter='\t')]

    relocs = event.relocs()
    code_end = event.base + 0x1000 + event.secs[0][2]
    vtables = event_vtables(event, relocs, code_end)
    tables = interface_tables(vtables, event_exp)

    def event_abs(ins):
        for pos, width in ((ins.disp_offset, ins.disp_size), (ins.imm_offset, ins.imm_size)):
            if width == 4 and pos and ins.address + pos in relocs:
                yield struct.unpack_from('<I', ins.bytes, pos)[0]

    def event_table(va):
        while va in relocs and event.base + 0x1000 <= event.u32(va) < code_end:
            yield event.u32(va)
            va += 4
    text = event.off(event.base + 0x1000)
    graph = Graph(event.data[text:text + event.secs[0][2]], event.base + 0x1000, event_imp, event_abs, event_table)
    wrappers, skipped = check_wrappers(graph, event_exp, tables)

    thunks, callers, owner, sweep = client_sites(sho, sho_imp, functions)
    apis = []
    for slot, name in used.items():
        sites = callers[thunks[slot]]
        apis.append(dict(kind='import', api=short(name), phase=IMPORT_PHASE[short(name)], slot=f'{slot:#x}',
                         arg_bytes=None, sites=[f'{s:#x}' for s in sites], check='resolves by name', note=''))
    apis += check_virtual(sweep, tables, event_exp)
    for row in apis:
        row['owners'] = sorted({owner(int(s, 16)) for s in row['sites']})
    apis.sort(key=lambda r: (PHASES.index(r['phase']), r['kind'], r['api']))

    decorated = {short(n): n for n in event_exp}
    roots = {p: set() for p in PHASES}
    for row in apis:
        name, _, cls = row['api'].partition('@')
        if row['api'] in decorated and row['kind'] == 'import':
            roots[row['phase']].add(event_exp[decorated[row['api']]])
        if cls in tables:  # both the exported forwarder and the implementation it dispatches to
            roots[row['phase']].add(vtables[tables[cls][0]][tables[cls][1][name] // 4])
    offers = collections.defaultdict(set)
    for slots in vtables.values():
        for i, target in enumerate(slots):
            offers[4 * i].add(target)
    system = vtables[tables['EventSystem'][0]]
    unique = {o: system[o // 4] for o, t in offers.items() if len(t) == 1 and o // 4 < len(system)}
    unique['methods'] = set(system)
    every = set().union(*roots.values())
    live = graph.closure(every, True, vtables)[1]
    startup_live = graph.closure(roots['startup'], True, vtables)[1]
    lower = {p: graph.reached(graph.closure(roots[p], True, unique=unique)[0]) for p in PHASES}
    upper = {p: graph.reached(graph.closure(roots[p], True, vtables, startup_live if p == 'startup' else live)[0])
             for p in PHASES}

    private = {}
    for phase in PHASES:
        for va in graph.closure(roots[phase], True, unique=unique)[0]:
            for site, offset, _ in graph.scan(va)['virtual']:
                if site in SOUND_PRIVATE:
                    require(offset == SOUND_PRIVATE[site], f'Sound slot at {site:#x}')
                    private.setdefault(f'{site:#x} +{offset:#x}', []).append(phase)
    require(len(private) == len(SOUND_PRIVATE), 'private Sound site not reached')

    core_imp = {}
    with (args.flat / 'imports.tsv').open(encoding='utf-8') as handle:
        for r in csv.DictReader(handle, delimiter='\t'):
            core_imp[core.base + int(r['iat_rva'], 16)] = r['module'], r['symbol']

    def flat_abs(ins):  # UPX-normalised operand: big-endian (RVA - 0x1000)
        for pos, width in ((ins.disp_offset, ins.disp_size), (ins.imm_offset, ins.imm_size)):
            if width == 4 and pos and ins.bytes[pos] == 0:
                rva = struct.unpack_from('>I', ins.bytes, pos)[0] + 0x1000
                if rva < 0x186000 and (pos != ins.imm_offset or rva >= 0x2000):
                    yield core.base + rva
    core_graph = Graph(flat[:0x84000], core.base + 0x1000, core_imp, flat_abs)

    rows = []
    for slot, name in sorted(core_used.items()):
        first = next((p for p in PHASES if slot in lower[p]), None)
        maybe = next((p for p in PHASES if slot in upper[p]), None)
        os_direct = core_graph.reached(core_graph.closure([core_exp[name]])[0])
        rows.append(dict(
            api=short(name), decorated=name, event_iat_va=f'{slot:#x}', fmodex_export_rva=f'{core_exp[name] - core.base:#x}',
            load_required=True, direct_phase=first or '-', possible_phase=maybe or '-',
            direct_phases=[p for p in PHASES if slot in lower[p]],
            possible_phases=[p for p in PHASES if slot in upper[p]],
            event_sites=[f'{s:#x}' for s in (lower[first] if first else upper[maybe] if maybe else {}).get(slot, [])],
            fmodex_os_direct=sorted({core_imp[s][0] for s in os_direct}),
            fmodex_wsock_direct=sorted(core_imp[s][1] for s in os_direct if core_imp[s][0] == 'WSOCK32.dll')))

    summary = dict(
        sha256={n: PINS[n] for n in PINS},
        exports=dict(fmod_event=len(event_exp), fmodex=len(core_exp)),
        imports=dict(sho_fmod_event=len(used), sho_fmodex=sum(v[0].lower() == 'fmodex.dll' for v in sho_imp.values()),
                     fmod_event_fmodex=len(core_used),
                     fmod_event_modules=dict(collections.Counter(v[0] for v in event_imp.values())),
                     fmodex_packed_modules=dict(collections.Counter(v[0] for v in core.imports().values())),
                     fmodex_unpacked_modules=dict(collections.Counter(v[0] for v in core_imp.values()))),
        sho_event_api=dict(total=len(apis), by_kind=dict(collections.Counter(r['kind'] for r in apis)),
                           by_phase={p: sum(r['phase'] == p for r in apis) for p in PHASES}),
        fmodex_by_first_direct_phase={p: sum(r['direct_phase'] == p for r in rows) for p in (*PHASES, '-')},
        fmodex_by_first_possible_phase={p: sum(r['possible_phase'] == p for r in rows) for p in (*PHASES, '-')},
        fmodex_per_phase={p: dict(direct=len(set(lower[p]) & core_used.keys()),
                                  possible=len(set(upper[p]) & core_used.keys())) for p in PHASES},
        private_slot_calls=sorted({f'{site:#x} -> {target:#x}' for va in list(graph.cache)
                                   for site, target in graph.private_calls(va, unique)}),
        fmodex_sound_private_calls=private,
        unresolved_private_offset_calls=sorted(
            {f'{site:#x} +{o:#x}' for node in graph.cache.values() for site, o, _ in node['virtual'] if o in unique}
            - {f'{site:#x} +{o:#x}' for va in list(graph.cache) for site, t in graph.private_calls(va, unique)
               for s, o, _ in graph.scan(va)['virtual'] if s == site}),
        checks=dict(c_wrapper_slots_agree=wrappers, c_wrappers_not_checked=skipped, virtual_sites=len(VIRTUAL)),
        interface_vtables={c: dict(va=f'{t[0]:#x}', named_slots=len(t[1])) for c, t in sorted(tables.items())})
    require(len(rows) == len(core_used) and len(apis) == len(used) + len(VIRTUAL), 'row count')

    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / 'inventory.json').write_text(
        json.dumps(dict(summary=summary, sho_to_event=apis, event_to_fmodex=rows), indent=1) + '\n', encoding='utf-8')
    for name, table in (('sho_to_event.tsv', apis), ('event_to_fmodex.tsv', rows)):
        with (args.out / name).open('w', encoding='utf-8', newline='') as handle:
            writer = csv.DictWriter(handle, table[0].keys(), delimiter='\t', lineterminator='\n')
            writer.writeheader()
            for row in table:
                writer.writerow({k: ';'.join(v) if isinstance(v, list) else '' if v is None else v for k, v in row.items()})
    print(json.dumps(summary, indent=1))


if __name__ == '__main__':
    main()
