"""Inert CRT table and bounded direct-edge index for the pinned SHO PE/W0 snapshot."""
import argparse
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import hashlib
from importlib.metadata import version
import io
import json
from pathlib import Path
import struct

import capstone as cs
from capstone import x86_const as x86

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W0 = 'runs/sho-wave0-913311e/output/'
FUNCS, ROOTS = W0 + 'client-functions.tsv', W0 + 'startup-roots.tsv'
PINS = {IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
        FUNCS: 'fd7169dc8e9902630a3d7d3ed33da440c6f628df919a948af23188f9ee600247',
        ROOTS: 'ef6cca9a29c0e4361fc21a7ddfb5283f772872ec36d864b40a2101ef94c14889'}
MAX_SPAN = 4096


def require(condition, message):
    if not condition:
        raise ValueError(message)


def h(v):
    return '' if v is None else f'0x{v:08x}'


def pinned(repo, name):
    data = (repo / name).read_bytes()
    require(hashlib.sha256(data).hexdigest() == PINS[name], 'input hash mismatch: ' + name)
    return data


def rows(repo, name):
    return csv.DictReader(io.StringIO(pinned(repo, name).decode('ascii')), delimiter='\t')


@dataclass(frozen=True)
class Section:
    name: str
    start: int
    end: int  # virtual, exclusive
    offset: int
    raw_size: int
    flags: int

    def maps(self, va, length=1):
        return self.start <= va and va + length <= min(self.end, self.start + self.raw_size)


class PE:
    def __init__(self, data):
        self.data = data
        pe = struct.unpack_from('<I', data, 60)[0]
        require(data[pe:pe + 4] == b'PE\0\0', 'expected PE')
        machine, nsec = struct.unpack_from('<HH', data, pe + 4)
        opt = pe + 24
        require(machine == 0x14c and struct.unpack_from('<H', data, opt)[0] == 0x10b, 'expected i386 PE32')
        self.base = struct.unpack_from('<I', data, opt + 28)[0]
        self.import_dir, self.import_size = struct.unpack_from('<II', data, opt + 104)
        table = opt + struct.unpack_from('<H', data, pe + 20)[0]
        self.sections = []
        for i in range(nsec):
            pos = table + 40 * i
            name = data[pos:pos + 8].rstrip(b'\0').decode('ascii')
            size, rva, raw_size, offset = struct.unpack_from('<IIII', data, pos + 8)
            flags = struct.unpack_from('<I', data, pos + 36)[0]
            require(offset + raw_size <= len(data), 'unbacked raw section')
            self.sections.append(Section(name, self.base + rva, self.base + rva + size, offset, raw_size, flags))
        self.text = next(s for s in self.sections if s.name == '.text')
        require(self.text.flags & 0x20000000, '.text not executable')

    def off(self, va, size=1):
        for s in self.sections:
            if s.maps(va, size):
                return s.offset + va - s.start
        raise ValueError(f'not file-backed: {va:#x}+{size}')

    def u32(self, va):
        return struct.unpack_from('<I', self.data, self.off(va, 4))[0]

    def zstr(self, va):
        off = self.off(va)
        return self.data[off:self.data.index(0, off, off + 256)].decode('ascii')

    def import_at(self, slot):
        base = self.base
        start = base + self.import_dir
        for desc in range(start, start + self.import_size - 19, 20):
            orig, _, _, dll, first = struct.unpack_from('<5I', self.data, self.off(desc, 20))
            if not first:
                break
            if slot < base + first or (slot - base - first) % 4:
                continue
            j = 0
            while (name := self.u32(base + (orig or first) + j)):
                if base + first + j == slot:
                    require(not name & 0x80000000, 'expected name import')
                    return self.zstr(base + dll) + '!' + self.zstr(base + name + 2)
                j += 4
        raise ValueError('startup IAT slot not found')

    def table_bounds(self):
        # Validate the observed push end; push begin; near call; FF25 -> named IAT slot.
        site = 0x694d97
        off = self.off(site, 15)
        require(tuple(self.data[off + i] for i in (0, 5, 10)) == (0x68, 0x68, 0xe8), 'startup anchor')
        end, begin = self.u32(site + 1), self.u32(site + 6)
        thunk = (site + 15 + struct.unpack_from('<i', self.data, off + 11)[0]) & 0xffffffff
        p = self.off(thunk, 6)
        require(self.data[p:p + 2] == b'\xff\x25', 'expected absolute import thunk')
        iat = self.u32(thunk + 2)
        imp = self.import_at(iat)
        require(imp.split('!')[1] == '_initterm', 'unexpected CRT import')
        require(begin < end and not ((end | begin) & 3) and any(s.name == '.rdata' and s.maps(begin, end - begin) for s in self.sections), 'bad table bounds')
        return begin, end, {'push_end_va': h(site), 'push_begin_va': h(site + 5), 'call_va': h(site + 10), 'thunk_va': h(thunk), 'iat_va': h(iat), 'import': imp}


class Bodies:
    def __init__(self, table):
        self.entries = set()
        ranges = []
        for row in table:
            entry = int(row['entry_va'], 16)
            blocks = [tuple(int(p, 16) for p in item.split('-')) for item in row['inclusive_ranges'].split(';')]
            require(entry not in self.entries and any(lo <= entry <= hi for lo, hi in blocks), 'inconsistent entry')
            require(sum(hi - lo + 1 for lo, hi in blocks) == int(row['body_byte_count']), 'inconsistent body size')
            self.entries.add(entry)
            ranges.extend((lo, hi, entry) for lo, hi in blocks)
        self.ranges = sorted(ranges)
        prev = -1
        for lo, hi, _ in self.ranges:
            require(prev < lo <= hi, 'overlapping or reversed W0 body interval')
            prev = hi
        self.starts = [r[0] for r in self.ranges]
        self.starts_set = set(self.starts)

    def at(self, va):
        i = bisect_right(self.starts, va) - 1
        return self.ranges[i] if i >= 0 and va <= self.ranges[i][1] else None

    def kind(self, va):
        if va in self.entries:
            return 'entry'
        return 'interior' if self.at(va) else 'absent'


@dataclass(frozen=True)
class Edge:
    root: int
    site: int
    op: str
    kind: str
    target: int
    alternate: int | None


def walk(pe, md, root, fence, owner, starts):
    """Traverse intrawindow paths, never entering callees; record but don't follow indirect control."""
    notes, edges, todo = [], [], [root]
    local = set()
    data = memoryview(pe.data)
    while todo:
        pc = todo.pop()
        if pc in local:
            continue
        off = pe.off(pc)
        for ins in md.disasm(data[off:off + fence - pc], pc):
            require(ins.address == pc, 'nonconsecutive decode')
            if pc in local:
                break
            overlap = any(v in owner for v in range(pc, pc + ins.size))
            require(not overlap, f'conflicting instruction boundaries at {pc:#x}')
            local.add(pc)
            starts[pc] = ins.mnemonic
            for v in range(pc, pc + ins.size):
                owner[v] = (root, pc)
            nxt = pc + ins.size
            groups = ins.groups
            if cs.CS_GRP_RET in groups:
                notes.append((pc, 'return', None)); break
            if cs.CS_GRP_INT in groups or cs.CS_GRP_IRET in groups or ins.mnemonic in ('hlt', 'ud2'):
                notes.append((pc, 'trap_or_special', None)); break
            call = cs.CS_GRP_CALL in groups
            branch = cs.CS_GRP_JUMP in groups or cs.CS_GRP_BRANCH_RELATIVE in groups
            if call or branch:
                ops = ins.operands
                uncond = ins.id in (x86.X86_INS_JMP, x86.X86_INS_LJMP)
                if len(ops) == 1 and ops[0].type == x86.X86_OP_IMM and cs.CS_GRP_BRANCH_RELATIVE in groups:
                    size = ins.imm_size
                    require(size in (1, 4) and ins.imm_offset + size == ins.size, 'unexpected relative encoding')
                    k = pe.off(pc) + ins.imm_offset
                    delta = struct.unpack_from('<b' if size == 1 else '<i', pe.data, k)[0]
                    tgt = (nxt + delta) & 0xffffffff
                    require(tgt == ops[0].imm & 0xffffffff, 'encoded target disagrees with decoder')
                    kind = 'call' if call else ('jump' if uncond else 'conditional')
                    edges.append(Edge(root, pc, ins.mnemonic, kind, tgt, None if uncond else nxt))
                    if not call:
                        if root <= tgt < fence:
                            todo.append(tgt)
                        else:
                            notes.append((pc, 'branch_exits_window', tgt))
                        if uncond:
                            break
                else:
                    require(len(ops) == 1 and ops[0].type in (x86.X86_OP_REG, x86.X86_OP_MEM), f'unhandled transfer at {pc:#x}')
                    slot = None
                    if ops[0].type == x86.X86_OP_MEM:
                        mem = ops[0].mem
                        if not (mem.base or mem.index or mem.segment):
                            slot = mem.disp & 0xffffffff
                    notes.append((pc, 'indirect_call' if call else 'indirect_jump', slot))
                    if not call:
                        break
            pc = nxt
        else:
            notes.append((pc, 'window_fallthrough' if pc == fence else 'decode_stopped', None))
    return edges, notes, len(local)


def emit(out, name, header, records):
    with (out / name).open('w', encoding='utf-8', newline='') as f:
        writer = csv.writer(f, delimiter='\t', lineterminator='\n')
        writer.writerow(header.split())
        writer.writerows(records)


def build(repo, out):
    pe = PE(pinned(repo, IMAGE))
    body = Bodies(rows(repo, FUNCS))
    md = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
    md.detail = True
    begin, end, anchor = pe.table_bounds()
    w0 = {int(r['slot_va'], 16): (int(r['target_va'], 16), r['function_coverage'], int(r['decoded_instruction'])) for r in rows(repo, ROOTS)}
    roots, table, missing, gaps = {}, [], {}, defaultdict(list)
    for slot in range(begin, end, 4):
        va = pe.u32(slot)
        if not va:
            require(slot not in w0, 'null slot in W0')
            table.append((h(slot), h(pe.off(slot)), h(0), '', 'null', '', '', '', '')); continue
        require(pe.text.maps(va) and va not in roots, 'unexpected non-text or duplicate root')
        kind = body.kind(va)
        require(slot in w0 and w0[slot][:2] == (va, kind) and w0[slot][2] in (0, 1), 'W0/table mismatch')
        roots[va] = slot
        r = body.at(va)
        table.append((h(slot), h(pe.off(slot)), h(va), h(pe.off(va)), kind, h(r[2]) if r else '', h(r[0]) if r else '', h(r[1]) if r else '', w0[slot][2]))
        if not r:
            missing[va] = w0[slot][2]
            i = bisect_left(body.starts, va)
            gaps[i].append(va)
    require(len(roots) == len(w0), 'W0 slot outside observed table')
    require((len(table), len(roots), len(missing), sum(v in body.entries for v in roots)) == (1954, 1301, 1168, 133), 'pinned table reconciliation failed')
    boundaries = sorted(set(body.starts) | roots.keys() | {pe.text.end})
    edges, notes, owners, starts, seed_rows, fence_map = [], [], {}, {}, [], {}
    for va, listed in sorted(missing.items()):
        bound = boundaries[bisect_right(boundaries, va)]
        fence = min(bound, va + MAX_SPAN)
        fence_map[va] = fence
        fence_kind = 'byte_cap' if fence < bound else ('table_root' if fence in roots else 'w0_range' if fence in body.starts_set else 'text_end')
        ee, nn, count = walk(pe, md, va, fence, owners, starts)
        require(va in starts and starts[va] not in ('int3', 'ud2'), f'row does not validate as decodable entry: {va:#x}')
        edges.extend(ee)
        notes.extend((va, site, reason, aux) for site, reason, aux in nn)
        ec, nc = Counter(e.kind for e in ee), Counter(r for _, r, _ in nn)
        tier = 1 if listed else 2
        seed_rows.append((tier, h(va), h(pe.off(va)), h(roots[va]), h(pe.off(roots[va])), listed, starts[va], h(fence), fence_kind, count, ec['call'], ec['jump'], ec['conditional'], nc['return'], nc['indirect_call'], nc['indirect_jump'], nc['branch_exits_window'], nc['window_fallthrough'], nc['decode_stopped'], nc['trap_or_special']))
    direct_rows, external = [], defaultdict(list)
    for e in sorted(edges, key=lambda e: (e.root, e.site)):
        t = e.target
        own = owners.get(t)
        root_class = ('same_root' if own[0] == e.root else 'other_root') + ('_insn' if own[1] == t else '_insn_interior') if own else 'not_in_walk'
        require(not root_class.endswith('_insn_interior'), 'edge enters decoded instruction interior')
        loc = 'window' if e.root <= t < fence_map[e.root] else 'outside_window'
        try:
            toff = pe.off(t)
        except ValueError:
            toff = None
        r = body.at(t)
        direct_rows.append((h(e.root), h(e.site), h(pe.off(e.site)), e.op, e.kind, h(t), h(toff), body.kind(t), h(r[2]) if r else '', int(t in roots), loc, root_class, h(e.alternate)))
        if loc == 'outside_window' or e.kind == 'call':
            external[t].append(e)
    target_rows, frontier = [], []
    ranked = [(r[0], 'table_root', r[1], r[2], r[3], r[4], '', r[3], r[5], r[6]) for r in seed_rows]
    for t, refs in external.items():
        calls = [e for e in refs if e.kind == 'call']
        kinds = Counter(e.kind for e in refs)
        sample = min(calls or refs, key=lambda e: (e.root, e.site))
        require(pe.text.maps(t), 'non-text explicit transfer in pinned snapshot')
        cls = body.kind(t)
        target_rows.append((h(t), h(pe.off(t)), cls, int(t in roots), len({e.root for e in calls}), kinds['call'], kinds['jump'], kinds['conditional'], h(sample.root), h(sample.site)))
        if cls == 'absent' and t not in roots:
            # The five observed exits are JMPs, not CALLs. Check only target-start evidence;
            # don't infer stack conventions, ownership or the end of another function.
            require(not calls and kinds == {'jump': len(refs)} and t not in owners, 'unexpected control frontier')
            i = bisect_left(body.starts, t)
            prev, nxt = body.ranges[i - 1], body.ranges[i]
            lo, hi = prev[1] + 1, nxt[0] - 1
            require(lo < t <= hi, 'frontier is not in a bounded W0 gap')
            p = pe.off(t)
            pad = 0
            while pad < t - lo and pe.data[p - pad - 1] == 0xcc:
                pad += 1
            first = next(md.disasm_lite(pe.data[p:p + min(15, hi - t + 1)], t, 1), None)
            require(first and first[2] == 'push' and first[3] == 'ecx' and pad == t - lo and not (t & 15), 'unexpected frontier evidence')
            frontier.append((h(t), h(p), h(sample.root), h(sample.site), h(pe.off(sample.site)), len(refs), h(lo), h(hi), h(prev[2]), h(nxt[2]), pad, 'push ecx'))
            ranked.append((3, 'direct_jump_target_only', h(t), h(p), h(sample.site), h(pe.off(sample.site)), h(sample.root), h(roots[sample.root]), '', first[2]))
    require(len({r[2] for r in ranked}) == len(ranked), 'duplicate ranked target')
    gap_rows = []
    for i, vs in sorted(gaps.items()):
        prev = body.ranges[i - 1] if i else None
        nxt = body.ranges[i] if i < len(body.ranges) else None
        lo, hi = max(pe.text.start, prev[1] + 1) if prev else pe.text.start, min(pe.text.end - 1, nxt[0] - 1) if nxt else pe.text.end - 1
        require(all(lo <= va <= hi for va in vs), 'hole join failed')
        gap_rows.append((h(lo), h(hi), hi - lo + 1, h(prev[2]) if prev else '', h(nxt[2]) if nxt else '', len(vs), h(min(vs)), h(max(vs))))
    # Publish only after the complete index and all cross-checks have succeeded.
    out.mkdir(exist_ok=True, parents=True)
    emit(out, 'table.tsv', 'slot_va slot_fileoff target_va target_fileoff w0_coverage w0_owner_va w0_range_lo w0_range_hi w0_instruction_at_target', table)
    emit(out, 'missing_ranges.tsv', 'hole_lo_va hole_hi_va_inclusive hole_bytes left_owner_va right_owner_va root_count first_root_va last_root_va', gap_rows)
    emit(out, 'seeds.tsv', 'certainty_tier kind target_va target_fileoff source_va source_fileoff originating_root_va linked_slot_va w0_instruction_at_target first_op', sorted(ranked))
    emit(out, 'root_walks.tsv', 'certainty_tier target_va target_fileoff slot_va slot_fileoff w0_instruction_at_target first_op fence_exclusive fence_source decoded_insns direct_calls direct_jumps conditionals return_sites indirect_calls indirect_jumps branch_exits window_fallthroughs decode_stops trap_stops', sorted(seed_rows))
    emit(out, 'frontier.tsv', 'target_va target_fileoff example_root_va example_jump_va jump_fileoff jump_sites w0_gap_lo w0_gap_hi_inclusive left_owner_va right_owner_va preceding_cc_bytes head', sorted(frontier))
    emit(out, 'direct_edges.tsv', 'root_va site_va site_fileoff op kind target_va target_fileoff w0_coverage w0_owner_va is_table_root window_membership destination_walk_membership possible_continuation_va', direct_rows)
    emit(out, 'flow_notes.tsv', 'root_va site_va reason absolute_slot_or_branch_target_va', [(h(v), h(pc), r, h(aux)) for v, pc, r, aux in sorted(notes)])
    emit(out, 'targets.tsv', 'target_va target_fileoff w0_coverage is_table_root distinct_calling_roots call_sites jump_sites conditional_sites example_root_va example_site_va', sorted(target_rows))
    summary = {
        'revision': REV, 'sha256': PINS, 'capstone': version('capstone'), 'capstone_core': cs.cs_version(),
        'va_base': h(pe.base), 'text': [h(pe.text.start), h(pe.text.end)], 'startup_anchor': anchor,
        'table_bounds_half_open': [h(begin), h(end)], 'table_file_bounds_half_open': [h(pe.off(begin)), h(pe.off(end - 1) + 1)],
        'slot_counts': dict(Counter(r[4] for r in table)), 'distinct_non_null': len(roots), 'function_entries': len(body.entries),
        'inclusive_body_ranges': len(body.ranges), 'missing_holes': len(gap_rows), 'seed_tiers': dict(Counter(r[0] for r in ranked)),
        'walk_byte_cap': MAX_SPAN, 'fence_types': dict(Counter(r[8] for r in seed_rows)), 'decoded_instruction_starts': len(starts),
        'decoded_instruction_bytes': len(owners), 'explicit_edges': dict(Counter(e.kind for e in edges)),
        'edge_destination_coverage': dict(Counter(r[7] for r in direct_rows)), 'flow_notes': dict(Counter(r[2] for r in notes)),
        'distinct_target_classes_for_calls_and_exiting_branches': dict(Counter(row[2] for row in target_rows)),
    }
    (out / 'summary.json').write_bytes((json.dumps(summary, indent=2, sort_keys=True) + '\n').encode())


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--repo', required=True, type=Path)
    ap.add_argument('--out', required=True, type=Path)
    args = ap.parse_args()
    build(args.repo, args.out)
