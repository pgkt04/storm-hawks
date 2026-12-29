"""Static CALL destination classifier for the pinned sho.exe. Reads bytes and TSVs only; runs nothing."""
import argparse, array, bisect, csv, hashlib, json, re, struct, sys
from collections import Counter, defaultdict
from pathlib import Path

PINS = {
    'exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'w0': 'fd7169dc8e9902630a3d7d3ed33da440c6f628df919a948af23188f9ee600247',
}
REGS = ('eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi')
VOLATILE = ('eax', 'ecx', 'edx')
PARENT = {r: r for r in REGS}
for _r in 'acdb':
    for _s in (_r + 'x', _r + 'l', _r + 'h'):
        PARENT[_s] = 'e' + _r + 'x'
PARENT.update(sp='esp', bp='ebp', si='esi', di='edi')
# Named helpers that restore or rebuild callee-saved registers for their caller.
REG_HELPER = re.compile(r'prolog|epilog', re.I)
COLUMNS = ('site_va', 'source_w0', 'form', 'decision', 'resolved', 'static_target', 'final_target',
           'target_w0', 'hops', 'iat_va', 'module', 'symbol', 'policy_class', 'policy_disposition', 'reason')
AMBIGUOUS = 'AMBIGUOUS'


class InputError(ValueError):
    pass


class Pe:
    def __init__(self, data):
        self.data = data
        e = struct.unpack_from('<I', data, 0x3c)[0]
        if data[:2] != b'MZ' or data[e:e + 4] != b'PE\0\0' or struct.unpack_from('<H', data, e + 24)[0] != 0x10b:
            raise InputError('not PE32')
        count, opt = struct.unpack_from('<H', data, e + 6)[0], struct.unpack_from('<H', data, e + 20)[0]
        self.base = struct.unpack_from('<I', data, e + 24 + 28)[0]
        self.dirs = [struct.unpack_from('<II', data, e + 24 + 96 + 8 * i) for i in range(16)]
        self.sections = []
        for i in range(count):
            name, vs, va, rs, ro = struct.unpack_from('<8sIIII', data, e + 24 + opt + 40 * i)
            flags = struct.unpack_from('<I', data, e + 24 + opt + 40 * i + 36)[0]
            self.sections.append((name.rstrip(b'\0').decode('ascii'), self.base + va, vs, ro, min(rs, vs), flags))

    def section(self, va):
        for s in self.sections:
            if s[1] <= va < s[1] + s[2]:
                return s
        return None

    def at(self, va, size):
        s = self.section(va)
        if s is None or va - s[1] + size > s[4]:
            raise InputError(f'no file bytes at {va:08x}')
        off = s[3] + va - s[1]
        return self.data[off:off + size]

    def u32(self, va):
        return struct.unpack('<I', self.at(va, 4))[0]

    def cstr(self, va):
        s = self.section(va)
        off = s[3] + va - s[1]
        return self.data[off:self.data.index(b'\0', off)].decode('ascii')

    def imports(self):
        if self.dirs[13] != (0, 0):
            raise InputError('delay imports present')
        out, d = {}, self.base + self.dirs[1][0]
        while True:
            ilt, _, _, name, iat = struct.unpack('<5I', self.at(d, 20))
            if not name:
                return out
            module, i = self.cstr(self.base + name), 0
            while (v := self.u32(self.base + (ilt or iat) + 4 * i)):
                slot = self.base + iat + 4 * i
                if slot in out:
                    raise InputError('duplicate IAT slot')
                out[slot] = (module, f'#{v & 0xffff}' if v >> 31 else self.cstr(self.base + v + 2))
                i += 1
            d += 20


def rows(path):
    with open(path, newline='', encoding='utf-8') as f:
        yield from csv.DictReader(f, delimiter='\t')


def address_taken(pe, text_lo, text_hi):
    """VAs named by data dwords, code immediates, or jump tables: possible unseen incoming edges."""
    out = set()
    for name, va, _, ro, size, _ in pe.sections:
        if name in ('.rdata', '.data'):
            for shift in range(4):
                a = array.array('I', pe.data[ro + shift:ro + shift + (size - shift) // 4 * 4])
                out.update(v for v in a if text_lo <= v < text_hi)
    text = pe.at(text_lo, text_hi - text_lo)
    for m in re.finditer(rb'(?s)(?=[\xb8-\xbf\x68](.{4}))|(?=\xc7(?:[\x00-\x03\x06\x07]|[\x40-\x47].|\x44\x24.|\x05.{4})(.{4}))', text):
        v = struct.unpack('<I', m.group(1) or m.group(2))[0]
        if text_lo <= v < text_hi:
            out.add(v)
    for m in re.finditer(rb'(?s)(?=\xff[\x24](?:[\x85\x8d\x95\x9d\xad\xb5\xbd])(.{4}))', text):
        t = struct.unpack('<I', m.group(1))[0]
        while text_lo <= t <= text_hi - 4 and text_lo <= (v := pe.u32(t)) < text_hi:
            out.add(v)
            t += 4
    return out


def register_facts(pe, md, ranges, entry, sites, incoming, taken, slots, code, kill_all):
    """Forward must-analysis. State maps a register to (kind, value, crossed_call)."""
    from capstone import CS_AC_WRITE, CS_GRP_CALL, CS_GRP_JUMP, CS_GRP_RET
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG
    ins = {}
    for lo, hi in ranges:
        end = lo
        for i in md.disasm(pe.at(lo, hi - lo + 1), lo):
            ins[i.address] = i
            end = i.address + i.size
        if end != hi + 1:
            return None, 'body-decode-mismatch'
    if not sites <= ins.keys():
        return None, 'site-not-on-decoded-boundary'
    leaders, unknown = {entry}, {entry}
    succ = {}
    for va, i in ins.items():
        nxt = va + i.size
        jump, ret = i.group(CS_GRP_JUMP), i.group(CS_GRP_RET)
        call = i.group(CS_GRP_CALL)
        if jump and not call:
            op = i.operands[0]
            targets = []
            if op.type == X86_OP_IMM:
                targets.append(op.imm & 0xffffffff)
            elif not (op.type == X86_OP_MEM and not op.mem.base and (op.mem.index or op.mem.disp & 0xffffffff in slots)):
                return None, 'unmodeled-indirect-branch'
            if i.mnemonic != 'jmp':
                targets.append(nxt)
            succ[va] = [t for t in targets if t in ins]
        elif ret or i.mnemonic in ('int3', 'hlt', 'ud2'):
            succ[va] = []
        else:
            succ[va] = [nxt] if nxt in ins else []
            continue
        leaders.update(succ[va])
        if nxt in ins:
            leaders.add(nxt)
    for va in ins:
        if va in taken or va in incoming:
            unknown.add(va)
    leaders |= unknown
    has_pred = {t for s in succ.values() for t in s}
    unknown |= {v for v in leaders if v not in has_pred}
    # A block whose sole predecessor is fall-through is still covered because every va is keyed.
    before = {v: {} for v in unknown}
    work = sorted(unknown, reverse=True)

    def step(state, i):
        s = state
        if i.group(CS_GRP_CALL):
            op = i.operands[0]
            if op.type == X86_OP_IMM and op.imm & 0xffffffff in kill_all:
                return {}
            return {r: (k, v, True) for r, (k, v, _) in s.items() if r not in VOLATILE}
        new = None
        ops = i.operands
        if i.mnemonic == 'mov' and ops[0].type == X86_OP_REG and ops[0].size == 4:
            src = ops[1]
            if src.type == X86_OP_MEM and not (src.mem.base or src.mem.index or src.mem.segment):
                va = src.mem.disp & 0xffffffff
                if va in slots:
                    new = ('iat', va, False)
            elif src.type == X86_OP_IMM and src.imm & 0xffffffff in code:
                new = ('code', src.imm & 0xffffffff, False)
            elif src.type == X86_OP_REG:
                new = s.get(i.reg_name(src.reg))
        written = {PARENT.get(i.reg_name(r)) for r in i.regs_access()[1]}
        if new or not written.isdisjoint(s):
            s = {r: v for r, v in s.items() if r not in written}
        if new:
            s[i.reg_name(ops[0].reg)] = new
        return s

    while work:
        va = work.pop()
        out = step(before[va], ins[va])
        for t in succ[va]:
            if t in unknown:
                continue
            old = before.get(t)
            if old is None:
                merged = out
            else:
                merged = {r: (v[0], v[1], v[2] or out[r][2]) for r, v in old.items()
                          if r in out and out[r][:2] == v[:2]}
                if merged == old:
                    continue
            before[t] = merged
            work.append(t)
    return before, ''


def chase(pe, va, slots, thunks, text):
    """Follow byte-verified leading JMPs. Returns (final_va or None, iat slot or None, hop labels)."""
    seen, hops = {va}, []
    while True:
        b = pe.at(va, 6)
        label = 'w0' if va in thunks else 'raw'
        if b[0] == 0xe9:
            va = (va + 5 + struct.unpack('<i', b[1:5])[0]) & 0xffffffff
        elif b[0] == 0xeb:
            va = va + 2 + struct.unpack('<b', b[1:2])[0]
        elif b[:2] == b'\xff\x25':
            slot = struct.unpack('<I', b[2:])[0]
            hops.append(label + '-jmp-mem')
            return (None, slot if slot in slots else None, hops)
        else:
            return va, None, hops
        hops.append(label + '-jmp-rel')
        if va in seen or not text[0] <= va < text[1]:
            raise InputError(f'thunk cycle or escape at {va:08x}')
        seen.add(va)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True)
    a = ap.parse_args()
    runs = a.repo / 'runs'
    paths = {
        'exe': a.repo / 'Storm Hawks Sky Race/dev/game/sho.exe',
        'w0': runs / 'sho-wave0-913311e/output/client-functions.tsv',
        'flow': runs / 'sho-wave2-913311e/derived/inventory/flow_sites.tsv',
        'unowned': runs / 'sho-wave2-913311e/derived/inventory/unowned.tsv',
        'policy': runs / 'sho-wave2-913311e/output/ImportPolicy/sites.tsv',
    }
    digests = {k: hashlib.sha256(p.read_bytes()).hexdigest() for k, p in paths.items()}
    for k, v in PINS.items():
        if digests[k] != v:
            raise InputError(f'{k} digest mismatch')
    pe = Pe(paths['exe'].read_bytes())
    tname, tlo, tsize, *_ = pe.section(pe.base + 0x1000)
    text = (tlo, tlo + tsize)
    slots = pe.imports()

    policy = {}
    for r in rows(paths['policy']):
        if r['image'] == 'sho.exe':
            policy[int(r['iat_va'], 16)] = r
    if policy.keys() != slots.keys():
        raise InputError('W2 policy slots differ from the PE import table')
    for va, (module, symbol) in slots.items():
        r = policy[va]
        want = r['selector'] if r['kind'] == 'name' else '#' + r['selector'].lstrip('#')
        if (r['module'], want) != (module, symbol):
            raise InputError(f'import identity differs at {va:08x}: {r["selector"]} {symbol}')
    writable = {va for va in slots if pe.section(va)[5] & 0x80000000}
    if writable:
        raise InputError('writable IAT section')

    func, thunks, names, spans = {}, {}, {}, []
    for r in rows(paths['w0']):
        entry = int(r['entry_va'], 16)
        func[entry] = [tuple(int(x, 16) for x in s.split('-')) for s in r['inclusive_ranges'].split(';')]
        names[entry] = r['name']
        if r['thunk'] == '1':
            thunks[entry] = r['name']
        spans += [(lo, hi, entry) for lo, hi in func[entry]]
    spans.sort()
    starts = [s[0] for s in spans]

    def owner(va):
        i = bisect.bisect_right(starts, va) - 1
        return spans[i][2] if i >= 0 and spans[i][1] >= va else None

    thunk_check = Counter()
    for va, name in thunks.items():
        final, slot, hops = chase(pe, va, slots, thunks, text)
        first = pe.at(va, 1)[0]
        if first == 0xe9:
            hop = (va + 5 + struct.unpack('<i', pe.at(va + 1, 4))[0]) & 0xffffffff
            ok = hop in func
            thunk_check['jmp-rel to W0 entry' if ok else 'jmp-rel to other'] += 1
            m = re.fullmatch(r'(?:thunk_)+FUN_([0-9a-f]{8})', name)
            if m:
                named = int(m.group(1), 16)
                thunk_check['name matches a hop' if named in (hop, final) else 'name differs from hops'] += 1
        elif slot:
            thunk_check['jmp-mem to IAT'] += 1
        else:
            thunk_check['other'] += 1

    sites, incoming, traps = [], defaultdict(set), []
    for r in rows(paths['flow']):
        if r['target_class'] == 'direct-ram':
            incoming[int(r['target_va'], 16)].add(int(r['site_va'], 16))
        if r['op'] in ('CALL', 'CALLIND'):
            (sites if r['insn'] == 'CALL' else traps).append(r)
    if any(r['insn'] != 'INT3' for r in traps):
        raise InputError('call op on an instruction that is neither CALL nor INT3')
    if len({r['site_va'] for r in sites}) != len(sites):
        raise InputError('duplicate CALL site')

    # Code outside every W0 body is analysed per contiguous listed run.
    run_ends = {int(r['first_start_va'], 16): int(r['last_instruction_end_exclusive'], 16) - 1
                for r in rows(paths['unowned'])}
    run_starts = sorted(run_ends)

    def body_key(r):
        if r['source_w0'] != '-':
            return int(r['source_w0'], 16)
        i = bisect.bisect_right(run_starts, int(r['site_va'], 16)) - 1
        if i < 0 or run_ends[run_starts[i]] < int(r['site_va'], 16):
            raise InputError(f'unowned site outside every listed run: {r["site_va"]}')
        return run_starts[i]

    reg_sites = defaultdict(set)
    for r in sites:
        b = pe.at(int(r['site_va'], 16), 2)
        if b[0] == 0xff and b[1] >= 0xd0:
            reg_sites[body_key(r)].add(int(r['site_va'], 16))
    code = func.keys()
    slot_load = re.compile(rb'(?s)(?:\xa1|\x8b[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]|[\xb8-\xbf])(?=(.{4}))')

    from capstone import CS_ARCH_X86, CS_MODE_32, Cs, __version__ as cs_version
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    taken = address_taken(pe, *text)
    kill_all = {va for va, n in names.items() if REG_HELPER.search(n)}
    facts, why, analyzed = {}, {}, 0
    for entry in sorted(reg_sites):
        body = func.get(entry) or [(entry, run_ends[entry])]
        if not any(struct.unpack('<I', m.group(1))[0] in slots or struct.unpack('<I', m.group(1))[0] in code
                   for lo, hi in body for m in slot_load.finditer(pe.at(lo, hi - lo + 1))):
            why[entry] = 'no-iat-or-entry-constant-load'
            continue
        analyzed += 1
        inside = lambda va: any(lo <= va <= hi for lo, hi in body)
        outside = {va for lo, hi in body for va in range(lo, hi + 1)
                   if va in incoming and not all(map(inside, incoming[va]))}
        facts[entry], reason = register_facts(pe, md, body, entry, reg_sites[entry], outside, taken,
                                              slots, code, kill_all)
        why[entry] = reason or 'register-value-not-proven'

    out = []

    def add(r, form, decision, resolved, static=None, final=None, hops=(), slot=None, reason=''):
        rel = '-'
        if final is not None:
            rel = 'entry' if final in func else 'interior' if owner(final) is not None else 'unowned'
        p = policy[slot] if slot else None
        out.append((r['site_va'], r['source_w0'], form, decision, int(resolved),
                    f'{static:08x}' if static is not None else '-', f'{final:08x}' if final is not None else '-',
                    rel, '>'.join(hops) or '-', f'{slot:08x}' if slot else '-', p['module'] if p else '-',
                    p['name'] if p else '-', p['class'] if p else '-', p['disposition'] if p else '-', reason or '-'))

    def direct(r, form, prefix, target, reason=''):
        final, slot, hops = chase(pe, target, slots, thunks, text)
        if final is None:
            if slot is None:
                add(r, form, AMBIGUOUS, False, target, None, hops, None, 'stub-through-non-iat-slot')
            else:
                add(r, form, prefix + '_IMPORT_STUB', True, target, None, hops, slot, reason)
        else:
            add(r, form, prefix + ('_THUNK' if hops else '') + '_GUEST', True, target, final, hops, None, reason)

    for r in sites:
        va = int(r['site_va'], 16)
        b = pe.at(va, 7)
        if b[0] == 0xe8:
            target = (va + 5 + struct.unpack('<i', b[1:5])[0]) & 0xffffffff
            if r['op'] != 'CALL' or int(r['target_va'], 16) != target:
                raise InputError(f'flow row disagrees with bytes at {va:08x}')
            direct(r, 'rel32', 'DIRECT', target)
        elif b[0] == 0xff and b[1] >> 3 & 7 == 2:
            if r['op'] != 'CALLIND' or r['target_va'] != '-':
                raise InputError(f'flow row disagrees with bytes at {va:08x}')
            mod, rm = b[1] >> 6, b[1] & 7
            if mod == 3:
                reg = REGS[rm]
                src = body_key(r)
                state = facts.get(src)
                got = state.get(va, {}).get(reg) if state is not None else None
                if got is None:
                    add(r, 'reg:' + reg, AMBIGUOUS, False, reason=why[src])
                    continue
                kind, value, crossed = got
                prefix = 'REG_ABI' if crossed else 'REG_FLOW'
                note = 'assumes-callees-preserve-' + reg if crossed else ''
                if kind == 'iat':
                    add(r, 'reg:' + reg, prefix + '_IAT', True, slot=value, reason=note)
                else:
                    direct(r, 'reg:' + reg, prefix + '_CODE', value, note)
            elif mod == 0 and rm == 5:
                slot = struct.unpack('<I', b[2:6])[0]
                if slot in slots:
                    add(r, 'abs-mem', 'IAT', True, slot=slot)
                else:
                    s = pe.section(slot)
                    if s and not s[5] & 0x80000000 and slot - s[1] + 4 <= s[4] and pe.u32(slot) in func:
                        direct(r, 'abs-mem', 'READONLY_POINTER', pe.u32(slot), f'non-iat-pointer:{slot:08x}:{s[0]}')
                        continue
                    add(r, 'abs-mem', AMBIGUOUS, False, reason=f'non-iat-pointer:{slot:08x}:{s[0] if s else "unmapped"}')
            else:
                add(r, 'mem', AMBIGUOUS, False, reason='computed-memory-operand')
        else:
            raise InputError(f'unexpected CALL encoding at {va:08x}')

    out.sort()
    a.out.mkdir(parents=True, exist_ok=True)
    body = '\n'.join('\t'.join(map(str, x)) for x in [COLUMNS, *out]) + '\n'
    (a.out / 'call_targets.tsv').write_bytes(body.encode())
    col = {n: i for i, n in enumerate(COLUMNS)}
    pick = lambda *n: Counter('/'.join(str(x[col[c]]) for c in n) for x in out)
    amb = [x for x in out if x[3] == AMBIGUOUS]
    used = Counter((x[9], x[10], x[11], x[12], x[13]) for x in out if x[9] != '-')
    lines = ['\t'.join(('iat_va', 'module', 'symbol', 'policy_class', 'policy_disposition', 'resolved_call_sites'))]
    lines += ['\t'.join((*k, str(n))) for k, n in sorted(used.items())]
    (a.out / 'import_effects.tsv').write_bytes(('\n'.join(lines) + '\n').encode())
    summary = {
        'inputs_sha256': digests, 'capstone': cs_version, 'table_sha256': hashlib.sha256(body.encode()).hexdigest(),
        'import_slots': len(slots), 'import_slots_with_resolved_calls': len(used),
        'call_sites': len(out), 'int3_callind_excluded': len(traps),
        'resolved': len(out) - len(amb), 'resolved_unconditional': sum(1 for x in out if x[4] and not x[3].startswith('REG_ABI')),
        'resolved_abi_conditional': sum(1 for x in out if x[3].startswith('REG_ABI')), 'ambiguous': len(amb),
        'decisions': pick('decision'), 'forms': pick('form'), 'hops': pick('hops'),
        'final_target_w0_relation': pick('target_w0'),
        'ambiguous_reasons': Counter(re.sub(r':[0-9a-f]{8}:', ':', x[14]) for x in amb),
        'ambiguous_forms': Counter(x[2] for x in amb),
        'import_class_sites': pick('module', 'policy_class', 'policy_disposition'),
        'w0_thunks': len(thunks), 'w0_thunk_check': thunk_check, 'bodies_flow_analyzed': analyzed,
    }
    (a.out / 'summary.json').write_text(json.dumps(summary, indent=1, sort_keys=True) + '\n', newline='\n')
    print(json.dumps({k: v for k, v in summary.items() if k != 'import_class_sites'}, indent=1, sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except InputError as e:
        sys.exit(f'refused: {e}')
