"""Static closure audit for code that follows CALLs to a callee treated as no-return.

Files are inert data: nothing is loaded, imported or executed. "Closed" is always
conditional on the audited callee and every other followed CALL returning.
"""
import argparse
import csv
import gzip
import hashlib
import json
import struct
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

import capstone
from capstone import x86

EXE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
TERMINAL_IMPORTS = {'exit', '_exit', 'abort', '_CxxThrowException', '?terminate@@YAXXZ',
                    'ExitProcess', 'ExitThread'}


class AuditError(ValueError):
    pass


class Image:
    """Bounds-checked view of file-backed PE32 sections by preferred VA."""

    def __init__(self, raw):
        pe = struct.unpack_from('<I', raw, 0x3c)[0]
        if raw[:2] != b'MZ' or raw[pe:pe + 4] != b'PE\0\0':
            raise AuditError('not a PE image')
        count, opt_size = struct.unpack_from('<H12xH', raw, pe + 6)
        opt = pe + 24
        if struct.unpack_from('<H', raw, opt)[0] != 0x10b:
            raise AuditError('not PE32')
        self.raw, self.base = raw, struct.unpack_from('<I', raw, opt + 28)[0]
        self.sections = []
        for i in range(count):
            name, vsize, rva, rsize, at = struct.unpack_from('<8s4I', raw, opt + opt_size + 40 * i)
            self.sections.append((name.rstrip(b'\0'), self.base + rva, min(vsize, rsize), at))
        _, self.lo, size, at = next(s for s in self.sections if s[0] == b'.text')
        self.hi, self.text = self.lo + size, raw[at:at + size]
        self.import_rva = struct.unpack_from('<I', raw, opt + 104)[0]

    def read(self, va, size):
        for _, start, backed, at in self.sections:
            if start <= va and va + size <= start + backed:
                return self.raw[at + va - start:at + va - start + size]
        raise AuditError(f'unbacked read at {va:#x}')

    def cstr(self, va):
        out = bytearray()
        while (c := self.read(va + len(out), 1)) != b'\0':
            out += c
        return out.decode('latin-1')

    def imports(self):
        """{IAT slot VA: 'dll!name'}; ordinal imports keep '#number'."""
        out, at = {}, self.base + self.import_rva
        while True:
            names, _, _, dll, iat = struct.unpack('<5I', self.read(at, 20))
            if not dll:
                return out
            at, i, dll = at + 20, 0, self.cstr(self.base + dll)
            while value := struct.unpack('<I', self.read(self.base + (names or iat) + 4 * i, 4))[0]:
                name = f'#{value & 0xffff}' if value >> 31 else self.cstr(self.base + value + 2)
                out[self.base + iat + 4 * i] = f'{dll}!{name}'
                i += 1


class Program:
    """Text bytes plus known function records. owners: {entry: [(lo, hi_exclusive), ...]}."""

    def __init__(self, text, lo, owners, callee, terminal=()):
        self.text, self.lo, self.hi = text, lo, lo + len(text)
        self.owners, self.callee, self.terminal = owners, callee, frozenset(terminal)
        self.spans = sorted((a, b, e) for e, ranges in owners.items() for a, b in ranges)
        self.keys = [s[0] for s in self.spans]
        self.decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.decoder.detail = True
        self.cache = {}

    def owner(self, va):
        i = bisect_right(self.keys, va) - 1
        return self.spans[i][2] if i >= 0 and va < self.spans[i][1] else None

    def at(self, va):
        if va not in self.cache:
            code = self.text[va - self.lo:va - self.lo + 15] if self.lo <= va < self.hi else b''
            self.cache[va] = next(self.decoder.disasm(code, va, 1), None)
        return self.cache[va]

    def hole(self, va):
        """Owner of both neighbours when va lies in an unowned hole between two of its ranges."""
        i = bisect_right(self.keys, va) - 1
        if 0 <= i < len(self.spans) - 1 and self.spans[i][1] <= va and self.spans[i][2] == self.spans[i + 1][2]:
            return self.spans[i][2]
        return None

    def starts(self, entry):
        """Instruction starts of an owner, by linear decode of each recorded range."""
        out = set()
        for a, b in self.owners[entry]:
            while a < b and (ins := self.at(a)):
                out.add(a)
                a += ins.size
        return out


def immediate(ins):
    op = ins.operands[0] if ins.operands else None
    return op.imm & 0xffffffff if op is not None and op.type == x86.X86_OP_IMM else None


def absolute_slot(ins):
    op = ins.operands[0] if ins.operands else None
    if op is not None and op.type == x86.X86_OP_MEM and not (op.mem.base or op.mem.index or op.mem.segment):
        return op.mem.disp & 0xffffffff
    return None


def flow(prog, entry, roots, joint=True, slots=None, entries=()):
    """Follow roots until an owned byte, RET, tail jump, terminal call or a refusal.

    entries are known funclets without a record: flow may reach one but never absorbs it.
    joint=False stops at later calls to the audited callee, as a one-site trial does.
    A jump to unowned bytes is accepted only into a decoded run that holds a root, or into a
    hole between two ranges of the same record. Any other unowned target is refused.
    """
    slots = slots or {}
    seen, cover, edges, refused, nested, calls = {}, {}, [], [], [], []
    own_starts = None
    todo = [(None, 'root', va) for va in reversed(roots)]
    jumps = []
    while todo:
        src, kind, va = todo.pop()
        if va in seen:
            if kind != 'next':
                edges.append((src, 'local_' + kind if src else 'root', va))
            continue
        holder = prog.owner(va)
        if holder is not None:
            if holder == entry:
                if own_starts is None:
                    own_starts = prog.starts(entry)
                if va not in own_starts:
                    refused.append((va, 'joins_owner_mid_instruction'))
                edges.append((src, 'join_owner', va))
            elif va == holder and kind == 'jmp':
                edges.append((src, 'tail_jump', va))
            else:
                refused.append((va, f'{kind}_into_other_record_{holder:#x}'))
            continue
        if va in entries and va not in roots:
            refused.append((va, f'{kind}_into_unrecorded_entry'))
            continue
        ins = prog.at(va)
        if ins is None:
            refused.append((va, 'undecodable'))
            continue
        if ins.mnemonic == 'int3':
            refused.append((va, 'int3'))
            continue
        span = range(va, va + ins.size)
        if any(b in cover for b in span) or any(prog.owner(b) is not None for b in span):
            refused.append((va, 'overlapping_decode'))
            continue
        seen[va] = ins
        cover.update(dict.fromkeys(span, va))
        if kind in ('jmp', 'jcc'):
            jumps.append((src, kind, va))
        nxt = va + ins.size
        if ins.group(x86.X86_GRP_RET):
            edges.append((va, 'ret', None))
        elif ins.group(x86.X86_GRP_CALL):
            target, slot = immediate(ins), absolute_slot(ins)
            name = slots.get(slot, '').split('!')[-1]
            calls.append((va, target, slot))
            if target in prog.terminal or name in TERMINAL_IMPORTS:
                edges.append((va, 'terminal_call', target or slot))
            elif target == prog.callee:
                nested.append(va)
                if joint:
                    todo.append((va, 'next', nxt))
            else:
                todo.append((va, 'next', nxt))
        elif ins.group(x86.X86_GRP_JUMP):
            target = immediate(ins)
            if target is None:
                refused.append((va, 'indirect_jump'))
            elif ins.mnemonic == 'jmp':
                todo.append((va, 'jmp', target))
            else:
                todo += [(va, 'jcc', target), (va, 'next', nxt)]
        else:
            todo.append((va, 'next', nxt))
    # An unowned jump target needs a contiguous run back to a root; a jump alone cannot tell
    # a private chunk from a tail call to a function that has no record.
    runs = merge(cover)
    rooted = [r for r in runs if any(r[0] <= v < r[1] for v in roots)]
    for src, kind, va in jumps:
        if any(a <= va < b for a, b in rooted):
            edges.append((src, 'local_' + kind, va))
        elif prog.hole(va) == entry:
            edges.append((src, 'enclosed_hole', va))
        else:
            refused.append((va, 'detached_unowned_target'))
    return {'insns': seen, 'runs': runs, 'edges': edges, 'refused': refused,
            'nested': nested, 'calls': calls}


def merge(points):
    out = []
    for va in sorted(points):
        if out and out[-1][1] == va:
            out[-1][1] = va + 1
        else:
            out.append([va, va + 1])
    return [tuple(r) for r in out]


def minus(lo, hi, runs):
    out = []
    for a, b in runs:
        if b <= lo or a >= hi:
            continue
        if a > lo:
            out.append((lo, a))
        lo = max(lo, b)
    if lo < hi:
        out.append((lo, hi))
    return out


def linear_to_callee(prog, lo, hi):
    """Instructions from lo through the first later CALL to the audited callee, in address order."""
    count = 0
    while lo < hi and (ins := prog.at(lo)):
        count += 1
        if ins.group(x86.X86_GRP_CALL) and immediate(ins) == prog.callee:
            return count
        lo += ins.size
    return None


def cleanup(prog, va):
    """Caller stack adjustment on the straight line after a CALL. Evidence of return, not proof.

    Consecutive calls to the callee may share one adjustment, so it must cover all of them."""
    owed = 4
    while (ins := prog.at(va)) is not None:
        if ins.mnemonic == 'add' and ins.op_str.startswith('esp, '):
            if int(ins.op_str[5:], 0) < owed:
                return 'short_adjustment'
            return 'add_esp' if owed == 4 else 'shared_add_esp'
        if ins.mnemonic == 'pop' and ins.op_str == 'ecx':
            return 'pop_ecx'
        if ins.group(x86.X86_GRP_CALL) and immediate(ins) == prog.callee:
            owed += 4
        elif (ins.mnemonic == 'int3' or ins.group(x86.X86_GRP_CALL) or ins.group(x86.X86_GRP_JUMP)
              or ins.group(x86.X86_GRP_RET)):
            return 'control_flow_first'
        va += ins.size
    return 'undecodable'


def listed_starts(path, lo, hi):
    """Instruction starts already present in the indexed listing within [lo, hi)."""
    out = []
    bands = {int(r['band_va'], 16): r for r in tsv(str(path) + '.tsv')}
    for band in range(lo & ~0xffff, hi, 0x10000):
        row = bands[band]
        with open(path, 'rb') as fd:
            fd.seek(int(row['file_offset']))
            data = gzip.decompress(fd.read(int(row['compressed_bytes'])))
        for line in data.splitlines():
            if line[:1] == b'[' and line[1:2].isdigit():
                va = int(line[1:line.index(b',')])
                if lo <= va < hi:
                    out.append(va)
    return out


def reasons(row):
    """Why the trial row was not accepted, from measured properties only."""
    out = []
    if row['verdict'] == 'incomplete_disassembly' and row['linear'] == row['decoded']:
        out.append('stopped_at_next_noreturn_call')
    if row['misaligned']:
        out.append('misaligned_existing_instruction')
    if row['split_at']:
        out.append('trial_end_splits_instruction')
    if row['leftover']:
        out.append('separate_code_inside_trial_range')
    return out or ['unexplained']


def audit(prog, sites, catches=(), slots=None):
    """sites: [{'entry','lo','hi','verdict','decoded'}]. Returns one row per site."""
    group = defaultdict(list)
    for s in sites:
        group[s['entry']].append(s)
    rows = []
    for entry, members in sorted(group.items()):
        lows = [s['lo'] for s in members]
        for s in members:
            lo, hi = s['lo'], s['hi']
            single = flow(prog, entry, [lo], False, slots, catches)
            inner = sorted(c for c in catches if lo < c < hi)
            res = alone = flow(prog, entry, [lo], True, slots, catches)
            # Another gap of the same record supplies context for a jump out of this gap.
            borrowed = []
            if (any(why == 'detached_unowned_target' for _, why in res['refused'])
                    or any(e[1] == 'enclosed_hole' for e in res['edges'])):
                peers = [v for v in lows if v != lo]
                res = flow(prog, entry, [lo] + peers, True, slots, catches)
                own = [r for r in res['runs'] if r[0] <= lo < r[1]]
                a, b = own[0] if own else (lo, lo)
                borrowed = sorted({(src, dst) for src, kind, dst in res['edges']
                                   if kind in ('local_jmp', 'local_jcc') and a <= src < b and not a <= dst < b})
            left = minus(lo, hi, res['runs'])
            split = [va for va, i in res['insns'].items() if va < hi < va + i.size]
            home = next((r for r in res['runs'] if r[0] <= lo < r[1]), None)
            rows.append({**s, 'linear': linear_to_callee(prog, lo, hi), 'misaligned': [], 'flow_end': home and home[1],
                         'holes': sorted({(src, dst) for src, kind, dst in res['edges'] if kind == 'enclosed_hole'}),
                         'insns': alone['insns'], 'single': len(single['insns']), 'single_nested': single['nested'],
                         'single_refused': single['refused'], 'nested': alone['nested'],
                         'joint_insns': len(alone['insns']), 'edges': res['edges'],
                         'refused': res['refused'], 'inner_catches': inner, 'borrowed': borrowed,
                         'leftover': left, 'split_at': split, 'runs': res['runs'],
                         'calls': res['calls'], 'cleanup': cleanup(prog, lo),
                         'closed': not res['refused']})
    return rows


def references(image, va):
    """Aligned absolute dwords in any section and rel32 CALL/JMP byte patterns in .text."""
    data, needle, near = [], struct.pack('<I', va), []
    for name, start, size, at in image.sections:
        blob, i = image.raw[at:at + size], -1
        while (i := blob.find(needle, i + 1)) >= 0:
            data.append((name.decode('latin-1'), start + i))
    for op in (b'\xe8', b'\xe9'):
        i = -1
        while (i := image.text.find(op, i + 1)) >= 0:
            if i + 5 <= len(image.text) and image.lo + i + 5 + struct.unpack_from('<i', image.text, i + 1)[0] == va:
                near.append((op.hex(), image.lo + i))
    return data, near


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def tsv(path):
    with open(path, encoding='utf-8', newline='') as fd:
        return list(csv.DictReader(fd, delimiter='\t'))


def load_owners(path):
    out = {}
    for r in tsv(path):
        out[int(r['entry_va'], 16)] = [(int(a, 16), int(b, 16) + 1) for a, b in
                                       (p.split('-') for p in r['inclusive_ranges'].split(';'))]
    return out


def hexes(values):
    return ','.join(f'{v:#x}' for v in values)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ('exe', 'w0', 'trials', 'funclets', 'out'):
        p.add_argument('--' + name, required=True)
    p.add_argument('--listing', required=True, help='indexed .jsonl.gz with its .tsv band index')
    p.add_argument('--callee', type=lambda v: int(v, 0), default=0x694fc6)
    a = p.parse_args()
    raw = Path(a.exe).read_bytes()
    if hashlib.sha256(raw).hexdigest() != EXE_SHA:
        raise AuditError('unexpected executable')
    image, owners = Image(raw), load_owners(a.w0)
    slots = image.imports()
    terminal = set()
    for va in owners:
        code = image.read(va, 6)
        if code[:2] == b'\xff\x25':
            if slots.get(struct.unpack('<I', code[2:])[0], '').split('!')[-1] in TERMINAL_IMPORTS:
                terminal.add(va)
    prog = Program(image.text, image.lo, owners, a.callee, terminal)
    catches = {int(r['va'], 16) for r in tsv(a.funclets) if r['kind'] == 'catch'} - owners.keys()
    sites = []
    for r in tsv(a.trials):
        lo = int(r['lo'], 16)
        ins = prog.at(lo - 5)
        if ins is None or immediate(ins) != a.callee or ins.address != int(r['site'], 16):
            raise AuditError(f'{lo:#x}: not after a direct CALL to the callee')
        sites.append({'entry': int(r['w0_entry'], 16), 'lo': lo, 'hi': int(r['end_exclusive'], 16),
                      'verdict': r['verdict'], 'decoded': int(r['decoded_instructions'])})
    rows = audit(prog, sites, catches, slots)
    for r in rows:
        if r['verdict'] != 'consistent' and r['linear'] != r['decoded']:
            r['misaligned'] = [v for v in listed_starts(a.listing, r['lo'], r['hi'])
                               if v not in r['insns'] and any(i.address < v < i.address + i.size for i in r['insns'].values())]
        r['reasons'] = reasons(r)
    out = Path(a.out)
    head = ('lo', 'w0_entry', 'end_exclusive', 'trial_verdict', 'reasons', 'trial_decoded', 'linear_to_next_callee', 'one_site_decoded',
            'one_site_stops_at', 'joint_decoded', 'nested_callee_calls', 'cleanup_after_call', 'edge_kinds',
            'inner_catches', 'shared_epilogue', 'flow_end_exclusive', 'leftover', 'end_splits_insn_at', 'misaligned_listed_at', 'refused', 'flow_closed_if_returns')
    audited = [r for r in rows if r['verdict'] != 'consistent']
    with open(out / 'trials.tsv', 'w', encoding='utf-8', newline='') as fd:
        w = csv.writer(fd, delimiter='\t', lineterminator='\n')
        w.writerow(head)
        for r in sorted(audited, key=lambda r: r['lo']):
            w.writerow((f"{r['lo']:#x}", f"{r['entry']:#x}", f"{r['hi']:#x}", r['verdict'], ','.join(r['reasons']), r['decoded'],
                        r['linear'] or '', r['single'], hexes(r['single_nested']), r['joint_insns'], hexes(r['nested']), r['cleanup'],
                        ','.join(f'{k}={n}' for k, n in sorted(Counter(e[1] for e in r['edges']).items())),
                        hexes(r['inner_catches']), ','.join(f'{s:#x}->{d:#x}' for s, d in r['borrowed']),
                        f"{r['flow_end']:#x}" if r['flow_end'] else '',
                        ','.join(f'{x:#x}-{y:#x}' for x, y in r['leftover']), hexes(r['split_at']), hexes(r['misaligned']),
                        ','.join(f'{v:#x}:{why}' for v, why in r['refused']), int(r['closed'])))
    summary = {'inputs': {n: digest(getattr(a, n)) for n in ('exe', 'w0', 'trials', 'funclets', 'listing')},
               'callee': f'{a.callee:#x}', 'callee_import': slots.get(struct.unpack('<I', image.read(a.callee + 2, 4))[0]),
               'terminal_thunks': [f'{v:#x}' for v in sorted(terminal)], 'capstone': capstone.__version__}
    for name, part in (('audited', audited), ('consistent', [r for r in rows if r['verdict'] == 'consistent'])):
        leftovers = [x for r in part for x in r['leftover']]
        summary[name] = {
            'sites': len(part), 'verdicts': dict(Counter(r['verdict'] for r in part)),
            'reasons': dict(Counter(w for r in part for w in r['reasons'])) if name == 'audited' else None,
            'enclosed_holes': [[f"{r['lo']:#x}", *(f'{s:#x}->{d:#x}' for s, d in r['holes'])] for r in part if r['holes']],
            'with_nested_callee': sum(bool(r['nested']) for r in part),
            'one_site_count_matches_trial': sum(r['single'] == r['decoded'] for r in part),
            'closed': sum(r['closed'] for r in part), 'cleanup': dict(Counter(r['cleanup'] for r in part)),
            'edges': dict(Counter(e[1] for r in part for e in r['edges'])),
            'refusals': dict(Counter(w.split('_0x')[0] for r in part for _, w in r['refused'])),
            'sites_with_inner_catch': sum(bool(r['inner_catches']) for r in part),
            'shared_epilogue': [[f"{r['lo']:#x}", *(f'{s:#x}->{d:#x}' for s, d in r['borrowed'])] for r in part if r['borrowed']],
            'end_splits_insn': [f"{r['lo']:#x}" for r in part if r['split_at']],
            'tail_jumps': [[f'{s:#x}', f'{d:#x}'] for r in part for s, k, d in r['edges'] if k == 'tail_jump'],
            'leftover': []}
        if name == 'audited':
            for x, y in leftovers:
                data, near = references(image, x)
                summary[name]['leftover'].append({'range': [f'{x:#x}', f'{y:#x}'], 'bytes': image.read(x, y - x).hex(),
                    'dword_refs': [[n, f'{v:#x}'] for n, v in data], 'rel32_refs': [[o, f'{v:#x}'] for o, v in near]})
        else:
            summary[name]['leftover'] = [[f'{x:#x}', f'{y:#x}'] for x, y in leftovers]
    callees = Counter(t for r in audited for _, t, _ in r['calls'] if t is not None)
    returns = {}
    for t in callees:
        ends = Counter()
        for lo, hi in owners.get(t, ()):
            while lo < hi and (i := prog.at(lo)):
                ends['ret' if i.group(x86.X86_GRP_RET) else 'jmp' if i.mnemonic == 'jmp' else 'other'] += 1
                lo += i.size
        returns[f'{t:#x}'] = {'calls': callees[t], 'w0_record': t in owners, 'ret_insns': ends['ret'], 'jmp_insns': ends['jmp']}
    summary['audited_direct_callees'] = returns
    (out / 'summary.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    print(json.dumps({k: v for k, v in summary.items() if k not in ('inputs', 'audited_direct_callees')}, indent=1)[:9000])


if __name__ == '__main__':
    main()
