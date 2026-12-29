"""Static W2 transfer-exclusion proof. Does not execute or translate instructions."""
import argparse
from collections import Counter, defaultdict
from copy import deepcopy
import csv
import gzip
import json
from pathlib import Path
import sys

JUMPS = {'BRANCH', 'CBRANCH', 'BRANCHIND'}
# Preferred VA -> exact bytes, mnemonic, p-code count, expected decision.
WITNESSES = {
    0x40101d: ('7439', 'JZ', 1, 'direct'),
    0x40102b: ('eb03', 'JMP', 1, 'direct'),
    0x4010f2: ('f3a6', 'CMPSB.REPE', 27, 'interior'),
    0x4011f3: ('f3a5', 'MOVSD.REP', 17, 'interior'),
    0x4012e2: ('ff248598144000', 'JMP', 4, 'indirect'),
    0x401be8: ('ff2570438a00', 'JMP', 1, 'indirect'),
    0x405621: ('f00fb15104', 'CMPXCHG.LOCK', 19, 'local'),
    0x41ba55: ('ffe0', 'JMP', 1, 'indirect'),
    0x4ad152: ('0f44f3', 'CMOVZ', 4, 'interior'),
    0x62e115: ('0fbd442410', 'BSR', 13, 'local'),
    0x695872: ('0fa2', 'CPUID', 74, 'local'),
    0x695885: ('0fa2', 'CPUID', 74, 'local'),
}
BANDS = {va >> 16 for va in WITNESSES}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def signed32(x):
    require(type(x) is int and 0 <= x < 2**32, 'not uint32')
    return x - 2**32 if x >= 2**31 else x


def hazard(op, space, interior):
    if op == 'BRANCHIND':
        return 'indirect'
    if space == 'const':
        return 'local'
    if interior:
        return 'interior'
    return None


def decide(row, code, starts):
    """Return (reason, native edges). Only prove bare rel8 JZ/JMP shapes.

    Every failure is a whole-instruction refusal, never a partial effect prefix.
    This is a shape check, not a proof of flag definition or target safety.
    """
    va, size, name, ops = row
    for i, (op, _, args) in enumerate(ops):
        if op in JUMPS:
            reason = hazard(op, args[0][0], i + 1 < len(ops))
            if reason:
                return reason, ()
    if type(va) is not int or va not in starts or type(size) is not int or size != 2 or len(code) != 2:
        return 'encoding', ()
    if (name, code[0]) not in {('JZ', 0x74), ('JMP', 0xeb)} or len(ops) != 1:
        return 'unsupported', ()
    target = va + 2 + int.from_bytes(code[1:], 'little', signed=True)
    edges = (target, va + 2) if name == 'JZ' else (target,)
    args = [['ram', target, 4]]
    if name == 'JZ':
        args.append(['register', 0x206, 1])
    expected = ['CBRANCH' if name == 'JZ' else 'BRANCH', None, args]
    if ops[0] != expected or any(type(x) is not int for v in ops[0][2] for x in v[1:]):
        return 'operand', ()
    if not all(addr in starts for addr in edges):
        return 'unlisted', ()
    return 'direct', edges


def inventory(w2):
    inv = w2 / 'derived/inventory'
    with (inv / 'regions.tsv').open(encoding='utf8', newline='') as f:
        classes = {r['entry_va']: r['class'] for r in csv.DictReader(f, delimiter='\t')}
    require(len(classes) == 31886, 'region denominator')
    counts, spaces, forms = Counter(), Counter(), Counter()
    owner_classes, owners, sites = defaultdict(Counter), defaultdict(set), defaultdict(set)
    slots, sample = set(), set()
    with (inv / 'flow_sites.tsv').open(encoding='utf8', newline='') as f:
        for r in csv.DictReader(f, delimiter='\t'):
            op = r['op']
            if op not in JUMPS:
                continue
            counts[op] += 1
            va, idx = int(r['site_va'], 16), int(r['op_index'])
            space, value, width = json.loads(r['operand'])
            require(width == 4 and type(value) is int and 0 <= value < 2**32, 'target width or offset')
            internal = r['false_backing'] == 'local-op'
            if internal:
                require(op == 'CBRANCH' and r['false_successor'] == f'op:{idx+1}', 'false index')
            kind = hazard(op, space, internal)
            if kind == 'indirect':
                require(space in ('ram', 'register', 'unique') and not internal, 'indirect operand')
                spaces[space] += 1
                if space == 'ram':
                    slots.add(value)
                expected = ('computed-unknown', '-', '-')
            elif kind == 'local':
                expected = ('local-op', '-', str(idx + signed32(value)))
            else:
                require(space == 'ram', 'unknown direct space')
                expected = ('direct-ram', f'{value:08x}', '-')
            require((r['target_class'], r['target_va'], r['local_index']) == expected, 'inventory target')
            if not kind:
                continue
            owner = r['source_w0']
            status = 'unowned' if owner == '-' else classes[owner]
            require(status in ('blocked', 'unowned'), f'hazard in nonblocked W2 owner at {va:08x}')
            owner_classes[kind][status] += 1
            if owner != '-':
                owners[kind].add(owner)
            sites[kind].add(va)
            forms[r['insn']] += 1
            if va >> 16 in BANDS:
                edge = (va, idx, r['insn'], op, space, value, internal)
                require(edge not in sample, 'duplicate sampled edge')
                sample.add(edge)
    require(counts == {'CBRANCH': 95817, 'BRANCH': 36409, 'BRANCHIND': 5816}, 'flow denominator')
    require(spaces == {'ram': 5508, 'unique': 217, 'register': 91}, 'indirect split')
    require({k: v.total() for k, v in owner_classes.items()} ==
            {'local': 71, 'indirect': 5816, 'interior': 1003}, 'hazard totals')
    return sample, dict(op_rows=counts, indirect_spaces=spaces, distinct_ram_slots=len(slots),
                        slot_extrema=[hex(min(slots)), hex(max(slots))], forms=forms,
                        rows_by_w2_owner_class=owner_classes,
                        owners={k: len(v) for k, v in owners.items()},
                        sites={k: len(v) for k, v in sites.items()})


def sample_rows(w2, expected):
    root = w2 / 'export/indexed'
    with (root / 'sho.text.jsonl.gz.tsv').open(encoding='utf8', newline='') as f:
        bands = {int(r['band_va'], 16) >> 16: r for r in csv.DictReader(f, delimiter='\t')}
    starts, selected, edges = set(), {}, set()
    with (root / 'sho.text.jsonl.gz').open('rb') as f:
        for band in sorted(BANDS):
            meta = bands[band]
            f.seek(int(meta['file_offset']))
            lines = gzip.decompress(f.read(int(meta['compressed_bytes']))).splitlines()
            require(len(lines) == int(meta['instructions']), 'band length')
            for line in lines:
                va = int(line[1:line.index(b',')])
                require(va >> 16 == band and va not in starts, 'band ownership')
                starts.add(va)
                if va not in WITNESSES and b'BRANCH' not in line:
                    continue
                row = json.loads(line)
                _, _, name, ops = row
                if va in WITNESSES:
                    selected[va] = row
                for i, (op, out, args) in enumerate(ops):
                    if op not in JUMPS:
                        continue
                    space, offset, width = args[0]
                    kind = hazard(op, space, i + 1 < len(ops))
                    if not kind:
                        continue
                    require(out is None and width == 4 and len(args) == 1 + (op == 'CBRANCH'), 'jump shape')
                    if kind == 'local':
                        require(0 <= i + signed32(offset) < len(ops), 'unproven local destination')
                    internal = op == 'CBRANCH' and i + 1 < len(ops)
                    edges.add((va, i, name, op, space, offset, internal))
                    selected[va] = row
    require(edges == expected, 'band/inventory hazard disagreement')
    require(WITNESSES.keys() <= selected.keys(), 'missing witness')
    return starts, selected


def negative_controls(selected, starts):
    denied = {}

    def deny(label, row, code, listed=starts):
        reason, targets = decide(row, bytes.fromhex(code), listed)
        require(reason != 'direct' and not targets, f'accepted negative: {label}')
        denied[label] = reason

    jz = selected[0x40101d]
    deny('missing_taken', jz, '7439', {0x40101d, 0x40101f})
    deny('missing_false', jz, '7439', {0x40101d, 0x401058})
    deny('wrong_displacement', jz, '7438')
    deny('wrong_opcode', jz, '7539')
    for label, arg, value in [('local_space', 0, ['const', 0x401058, 4]),
                              ('computed_space', 0, ['unique', 0x401058, 4]),
                              ('narrow_target', 0, ['ram', 0x401058, 2]),
                              ('wrong_flag', 1, ['register', 0x200, 1]),
                              ('wide_flag', 1, ['register', 0x206, 4]),
                              ('bool_width', 1, ['register', 0x206, True])]:
        row = deepcopy(jz)
        row[3][0][2][arg] = value
        deny(label, row, '7439')
    row = deepcopy(jz)
    row[3].append(selected[0x4ad152][3][-1])
    deny('effect_after_jcc', row, '7439')
    row = deepcopy(selected[0x401be8])
    row[3][0][0] = 'BRANCH'
    deny('slot_relabelled_direct', row, 'ff2570438a00')
    row = deepcopy(selected[0x40102b])
    row[3][0][0] = 'BRANCHIND'
    deny('indirect_even_with_listed_ram', row, 'eb03')
    row = deepcopy(selected[0x40102b])
    row[3].insert(0, selected[0x62e115][3][11])
    deny('local_hidden_before_terminal', row, 'eb03')
    return denied


def verify(w2, image):
    expected, totals = inventory(w2)
    starts, selected = sample_rows(w2, expected)
    decisions, witnesses, traps = {}, {}, Counter()
    with image.open('rb') as f:
        for va, row in sorted(selected.items()):
            _, size, mnemonic, ops = row
            require(type(size) is int and 1 <= size <= 15, 'invalid size')
            f.seek(va - 0x400000)
            code = f.read(size)
            require(len(code) == size, 'truncated image')
            reason, targets = decide(row, code, starts)
            decisions[va] = reason
            if reason != 'direct':
                require(not targets, 'trap leaked a target')
                traps[reason] += 1
            if va not in WITNESSES:
                require(reason in ('local', 'interior', 'indirect'), 'missed hazard')
                continue
            require((code.hex(), mnemonic, len(ops), reason) == WITNESSES[va], f'witness drift {va:08x}')
            local = {i: i + signed32(args[0][1]) for i, (op, _, args) in enumerate(ops)
                     if op in ('BRANCH', 'CBRANCH') and args[0][0] == 'const'}
            witnesses[f'{va:08x}'] = dict(mnemonic=mnemonic, code=code.hex(), op_count=len(ops),
                                         decision=reason, native_edges=[hex(x) for x in targets],
                                         local_taken_op=local)
    require(traps == {'local': 4, 'indirect': 90, 'interior': 58}, 'sample trap split')
    return decisions, dict(inventory=totals, bands=[hex(x << 16) for x in sorted(BANDS)],
                           instruction_starts=len(starts), matched_hazard_rows=len(expected),
                           trapped_instructions=traps, witnesses=witnesses,
                           mutation_denials=negative_controls(selected, starts))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--w2', type=Path, required=True)
    ap.add_argument('--image', type=Path, required=True)
    ap.add_argument('--require-direct', type=lambda v: int(v, 0), action='append', default=[])
    args = ap.parse_args()
    try:
        decisions, report = verify(args.w2, args.image)
        for va in args.require_direct:
            reason = decisions.get(va, 'not-certified')
            require(reason == 'direct', f'TRAP {va:08x}: {reason}; no native edges')
    except (OSError, EOFError, ValueError, KeyError, TypeError, IndexError, csv.Error) as err:
        print(f'DENIED: {err}', file=sys.stderr)
        return 1
    if not args.require_direct:
        print(json.dumps(report, indent=2, sort_keys=True))
    return 0


if __name__ == '__main__':
    sys.exit(main())
