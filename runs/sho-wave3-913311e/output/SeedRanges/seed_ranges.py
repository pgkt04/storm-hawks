"""Bounded, read-only x86 range evidence for the W2 extent_unproven set."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
from pathlib import Path
import struct

import capstone as cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

BASE = 0x400000
LO, HI = 0x401000, 0x8a37f7
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W2_SEEDS = '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17'
LINKS = {'callbacks': 'mcp-callback-roots', 'initializers': 'mcp-crt-roots',
         'type-teardown': 'mcp-type-teardown'}


def require(ok, what):
    if not ok:
        raise ValueError(what)


def tsv(path):
    with path.open(encoding='utf-8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def digest(data):
    return hashlib.sha256(data).hexdigest()


def va(v):
    return f'{v:08x}'


def spans(addresses):
    pairs = []
    for a in sorted(addresses):
        if pairs and pairs[-1][1] == a:
            pairs[-1][1] += 1
        else:
            pairs.append([a, a + 1])
    return pairs


def ranges(addresses):
    return ';'.join(f'{lo:08x}-{hi:08x}' for lo, hi in spans(addresses)) or '-'


def seeded(shared, seeds):
    require(digest(seeds.read_bytes()) == W2_SEEDS, 'different W2 seeds')
    pending = {int(r['va'], 16): r for r in tsv(seeds) if r['status'] == 'extent_unproven'}
    facts = {}
    for group, source in LINKS.items():
        report = json.loads((shared / (source + '.json')).read_bytes())
        manifest = json.loads((shared / group / 'manifest.json').read_bytes())
        require(report['input'] == manifest['sha256'] == IMAGE, source)
        names = {int(r['va'], 16): r for r in manifest['functions']}
        for r in report['results']:
            a = int(r['address'], 16)
            if a not in pending:
                continue
            p, m = pending[a], names[a]
            require(a not in facts and not r['error'] and not m['error'] and r['created']
                    and r['name'] == m['name'] and int(r['target'], 16) == a
                    and int(p['w1_size']) == r['body_size'] and not p['w0_size']
                    and set(p['sources'].split(',')) == {source, group}, r['address'])
            facts[a] = (group, r['body_size'], m['warnings'])
    require(len(facts) == 21 and facts.keys() == pending.keys(), 'pending seed join')
    return facts


class Intervals:
    def __init__(self, rows):
        self.rows = sorted(rows)
        self.starts = [lo for lo, hi, owner in self.rows]
        end = 0
        for lo, hi, owner in self.rows:
            require(end <= lo < hi, (lo, hi, owner))
            end = hi

    def at(self, a):
        i = bisect_right(self.starts, a) - 1
        if i >= 0 and a < self.rows[i][1]:
            return self.rows[i][2]
        return None


def ownership(w0, coverage):
    bodies = []
    for r in tsv(w0):
        for extent in r['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in extent.split('-'))
            bodies.append((lo, hi + 1, 'w0:' + r['entry_va']))
    for r in tsv(coverage / 'seeds.tsv'):
        if r['status'] == 'span_proven':
            a = int(r['va'], 16)
            bodies.append((a, a + int(r['w1_size']), 'w1:' + va(a)))
    labels = Intervals((int(r['lo'], 16), int(r['hi_exclusive'], 16), r['label'])
                       for r in tsv(coverage / 'intervals.tsv'))
    return Intervals(bodies), labels


def flow(i):
    if i.group(cs.CS_GRP_RET):
        return 'RETURN', None
    call = i.group(cs.CS_GRP_CALL)
    if call or i.group(cs.CS_GRP_JUMP):
        op = 'CALL' if call else ('BRANCH' if i.mnemonic == 'jmp' else 'CBRANCH')
        operand = i.operands[0]
        if operand.type == X86_OP_IMM:
            return op, operand.imm
        require(op != 'CBRANCH', hex(i.address))
        return op + 'IND', None
    require(not i.group(cs.CS_GRP_INT) and not i.group(cs.CS_GRP_IRET)
            and i.mnemonic not in ('ud2', 'hlt'), hex(i.address))
    return None, None


def walk(image, decoder, roots, nodes, covered):
    todo = list(roots)
    while todo:
        a = todo.pop()
        if a in nodes:
            continue
        require(LO <= a < HI and len(nodes) < 512, ('walk bound', va(a)))
        i = next(decoder.disasm(image[a - BASE:a - BASE + 15], a, 1), None)
        require(i is not None and a + i.size <= HI, ('decode', va(a)))
        chunk = range(a, a + i.size)
        require(covered.isdisjoint(chunk), ('overlapping instructions', va(a)))
        covered.update(chunk)
        nodes[a] = i
        op, target = flow(i)
        if op in ('BRANCH', 'CBRANCH'):
            todo.append(target)
        if op not in ('BRANCH', 'BRANCHIND', 'RETURN'):
            todo.append(a + i.size)


def guarded_tables(image, nodes):
    # These are hypotheses only. A memory read is not proof of a runtime destination.
    ends = {a + i.size: i for a, i in nodes.items()}
    for a, i in sorted(nodes.items()):
        if flow(i)[0] != 'BRANCHIND':
            continue
        operand = i.operands[0]
        mem = operand.mem
        ja = ends[a]
        cmp = ends[ja.address]
        if cmp.mnemonic == 'pop':
            require(cmp.operands[0].type == X86_OP_REG and cmp.operands[0].reg != mem.index,
                    ('pop', va(a)))
            cmp = ends[cmp.address]
        require(operand.type == X86_OP_MEM and operand.size == 4 and mem.scale == 4
                and not mem.base and not mem.segment and mem.index and ja.mnemonic == 'ja'
                and cmp.mnemonic == 'cmp' and cmp.operands[0].type == X86_OP_REG
                and cmp.operands[0].reg == mem.index and cmp.operands[0].size == 4
                and cmp.operands[1].type == X86_OP_IMM, ('switch guard', va(a)))
        base, n = mem.disp, cmp.operands[1].imm + 1
        require(1 <= n <= 32 and LO <= base <= HI - n * 4, ('table bounds', va(a)))
        targets = struct.unpack_from(f'<{n}I', image, base - BASE)
        yield (cmp.address, a, base, targets)


def inventory(w2, nodes, sampled):
    """Join W2 unowned instruction widths; fill owned spans from targeted gzip members."""
    inv = w2 / 'derived/inventory'
    index = w2 / 'export/indexed'
    starts = sorted(nodes)
    widths = {}
    for r in tsv(inv / 'unowned.tsv'):
        a, end = int(r['first_start_va'], 16), int(r['last_instruction_end_exclusive'], 16)
        if bisect_right(starts, end - 1) == bisect_right(starts, a - 1):
            continue
        require(len(r['lengths_hex']) == int(r['instruction_count']), va(a))
        for digit in r['lengths_hex']:
            n = int(digit, 16)
            require(n > 0, va(a))
            if a in nodes:
                widths[a] = n
            a += n
        require(a == end, va(end))
    listing = index / 'sho.text.jsonl.gz'
    meta = json.loads((index / 'index.json').read_bytes())
    require(meta['sha256'] == IMAGE, 'listing image')
    sampled_starts = set()
    with listing.open('rb') as f:
        for band in tsv(index / (listing.name + '.tsv')):
            base = int(band['band_va'], 16)
            if base not in sampled:
                continue
            f.seek(int(band['file_offset']))
            block = f.read(int(band['compressed_bytes']))
            require(digest(block) == meta['bands'][band['band_va']], va(base))
            for line in gzip.decompress(block).splitlines():
                a = int(line[1:line.index(b',')])
                if a not in nodes:
                    continue
                _, n, _, ops = json.loads(line)
                require(a not in sampled_starts and widths.get(a, n) == n, va(a))
                sampled_starts.add(a)
                widths[a] = n
                op, target = flow(nodes[a])
                if op:
                    require(any(k == op and (target is None or args[0] == ['ram', target, 4])
                                for k, out, args in ops), ('raw IR', va(a)))
    for a, n in widths.items():
        require(nodes[a].size == n, ('IR width', va(a)))
        require((a & ~65535) not in sampled or a in sampled_starts, ('sample', va(a)))
    controls = {a: flow(i) for a, i in nodes.items() if flow(i)[0]}
    matched = set()
    with (inv / 'flow_sites.tsv').open('rb') as f:
        next(f)
        for line in f:
            a = int(line[:8], 16)
            if a not in controls:
                continue
            fields = line.rstrip().split(b'\t')
            op, target = controls[a]
            if fields[3].decode() == op:
                require(fields[9].decode() == (va(target) if target is not None else '-'), va(a))
                if op == 'CBRANCH':
                    require(fields[16].decode() == 'va:' + va(a + nodes[a].size), va(a))
                matched.add(a)
    require(matched == controls.keys() & widths.keys(), ('IR control mismatch', matched ^ (controls.keys() & widths.keys())))
    print('sample bands', sorted(map(va, sampled)), 'sample IR rows', len(sampled_starts),
          'all widths', len(widths), 'controls', len(matched), '/', len(controls))
    return widths, controls, matched


def main(repo, out):
    runs = repo / 'runs'
    w0 = runs / 'sho-wave0-913311e/output/client-functions.tsv'
    w1 = runs / 'sho-wave1-913311e/shared'
    w2 = runs / 'sho-wave2-913311e'
    cov = w2 / 'derived/coverage'
    image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(digest(image) == IMAGE, 'different client')
    facts = seeded(w1, cov / 'seeds.tsv')
    owners, labels = ownership(w0, cov)
    decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
    decoder.detail = True
    direct, extra, switches, members = {}, {}, {}, {}
    all_nodes, claimants, sampled = {}, defaultdict(list), set()
    for entry in sorted(facts):
        nodes, covered = {}, set()
        walk(image, decoder, [entry], nodes, covered)
        direct[entry] = covered.copy()
        switches[entry] = list(guarded_tables(image, nodes))
        for cmp, a, base, targets in switches[entry]:
            sampled.add(a & ~65535)
            walk(image, decoder, targets, nodes, covered)
            require(covered.isdisjoint(range(base, base + 4 * len(targets))), va(base))
        extra[entry] = covered - direct[entry]
        members[entry] = nodes
        all_nodes.update(nodes)
        for a in covered:
            claimants[a].append(entry)
            if owners.at(a):
                sampled.add(a & ~65535)
    require(len(sampled) <= 4, 'unexpected sampling scope')
    widths, controls, matched = inventory(w2, all_nodes, sampled)
    rows = []
    for entry, nodes in members.items():
        group, size, warnings = facts[entry]
        body, additions = direct[entry], extra[entry]
        parts = spans(body)
        overlap = defaultdict(set)
        for a in body | additions:
            if known := owners.at(a):
                overlap[known].add(a)
            for other in claimants[a]:
                if other != entry:
                    overlap['pending:' + va(other)].add(a)
        end = next(h for l, h in parts if l <= entry < h)
        if len(body) != size:
            status = 'size_conflict'
        elif overlap:
            status = 'owned_tail' if any(k.startswith(('w0:', 'w1:')) for k in overlap) else 'shared_tail'
        elif switches[entry]:
            status = 'indirect_open'
        elif len(parts) == 1:
            status = 'single_below_entry' if parts[0][0] < entry else 'single_entry'
        elif end < max(body) and max(body) - min(body) + 1 - len(body) <= 15:
            status = 'local_skip'
        else:
            status = 'detached_jump'
        starts = body & nodes.keys()
        ir = {b for a in nodes if a in widths for b in range(a, a + widths[a])}
        jumps = []
        for a in sorted(starts & controls.keys()):
            op, dst = controls[a]
            if op == 'BRANCH' and (entry <= a < end or not any(l <= a < h and l <= dst < h for l, h in parts)):
                jumps.append(f'{va(a)}>{va(dst)}')
        tables = [f'{va(cmp)}>{va(a)}@{va(base)}:' + ','.join(map(va, targets))
                  for cmp, a, base, targets in switches[entry]]
        fields = dict(entry_va=va(entry), status=status, w1_group=group, w1_warnings=warnings,
                      w1_bytes=size, candidate_ranges=ranges(body), candidate_bytes=len(body),
                      entry_run_end_exclusive=va(end), candidate_insns=len(starts),
                      overlaps=';'.join(f'{k}@{ranges(v)}' for k, v in sorted(overlap.items())) or '-',
                      prior_labels=';'.join(f'{k}:{v}' for k, v in sorted(Counter(labels.at(a) for a in body).items())),
                      naive_owned_bytes=sum(owners.at(a) is not None for a in range(entry, entry + size)),
                      jump_edges=';'.join(jumps) or '-', return_sites=';'.join(va(a) for a in sorted(starts & controls.keys()) if controls[a][0] == 'RETURN') or '-',
                      w2_ir_ranges=ranges(body & ir), w2_ir_bytes=len(body & ir),
                      w2_ir_insns=len(starts & widths.keys()), w2_flow_matches=len(starts & matched),
                      control_insns=len(starts & controls.keys()), switch_evidence=';'.join(tables) or '-',
                      switch_extra_ranges=ranges(additions), switch_extra_bytes=len(additions),
                      switch_extra_ir_ranges=ranges(additions & ir))
        rows.append(fields)
    with out.open('w', encoding='ascii', newline='') as f:
        w = csv.DictWriter(f, fieldnames=rows[0], delimiter='\t', lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
    print('capstone', cs.__version__, Counter(r['status'] for r in rows))
    print('sums', {k: sum(r[k] for r in rows) for k in rows[0] if type(rows[0][k]) is int})
    for name, addr in [('candidate', set.union(*direct.values())), ('switch-extra', set.union(*extra.values()))]:
        print(name, len(addr), Counter(labels.at(a) for a in addr), 'W2 exact IR bytes',
              sum(widths[a] for a in addr if a in widths), 'W2 exact IR starts', len(addr & widths.keys()),
              'overlap', sum(bool(owners.at(a)) for a in addr))
    print('sha256', digest(out.read_bytes()))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    main(args.repo, args.output)
