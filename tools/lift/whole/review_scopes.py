"""Join read-only Ghidra observations to the original listing and physical C++ cases.

The resulting coordinates are for review only. They never enter the owner map.
"""
from collections import Counter
import io
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mixed_views import indexed
from detached import bindings, gap_packets, ensure


ROOT = bindings.RUNS/'sho-unowned-scopes-913311e/trial'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
TARGETS = 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a'
CATALOG = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'


def candidates(image):
    meta = json.loads(bindings.checked(ROOT/'index.json', TRIAL))
    ensure(meta['read_only'] is True and meta['authorized'] is False and not meta['held'] and
           meta['image'] == bindings.IMAGE and meta['targets'] == TARGETS and meta['catalog'] == CATALOG,
           'wrong observation or source lineage')
    observed = {}
    for line in bindings.checked(ROOT/'packets.jsonl', meta['packets']).splitlines():
        row, tape, code = json.loads(line)
        pc, size, form, ops = row
        raw, widths = bytes.fromhex(code), bytes.fromhex(tape)
        gap_packets._typed(row, widths)
        ensure(pc not in observed and 1 <= size == len(raw) <= 15 and
               image[pc-gap_packets.BASE:pc-gap_packets.BASE+size] == raw, 'different original bytes')
        observed[pc] = (row, widths)
    ensure(len(observed) == meta['rows'], 'incomplete observations')
    pending = set(observed)
    for pc, line, widths in indexed({va & ~65535 for va in observed}):
        if pc in pending:
            row, proof = observed[pc]
            ensure(widths == proof and json.loads(line) == row, 'different original operand graph or widths')
            pending.remove(pc)
    ensure(not pending, 'observation missing from original listing')
    return meta['ranges'], {pc: (row[1], row[2], len(row[3])) for pc, (row, _) in observed.items()}


def roster(ranges, labels, observed, sites):
    need = {hex(pc) for pc, label in labels.items() if label['status'] == 'unowned'}
    ensure(need == ranges.keys() and observed.keys() == sites.keys(), 'missing unowned observation')
    out = io.StringIO()
    out.write('entry\tranges\trows\tbytes\tops\tnative\tbranch\tret\tstops\n')
    used = set()
    for name in sorted(need, key=lambda value: int(value, 16)):
        fragments, counts, starts, branches = [], Counter(), set(), set()
        previous = 0
        for first, end in ranges[name]:
            ensure(previous < first < end, 'overlap or unordered observation')
            fragments.append(f'{first:08x}-{end-1:08x}')
            previous = end
            pc = first
            while pc < end:
                ensure(pc in observed and pc not in used, 'hole or shared instruction')
                size, form, ops = observed[pc]
                r = sites[pc]
                ensure(not r['owner'] and (int(r['size']), r['mnemonic'], int(r['ops'])) == (size, form, ops)
                       and r['kind'] in ('native', 'branch', 'ret', 'stop') and
                       (form != 'CALL' or r['kind'] == 'stop'), 'not a matching unowned case')
                if r['kind'] == 'branch':
                    branches.add(int(r['target'], 16))
                used.add(pc)
                starts.add(pc)
                counts[r['kind']] += 1
                counts['bytes'] += size
                counts['ops'] += ops
                pc += size
            ensure(pc == end, 'clipped instruction')
        ensure(int(name, 16) in starts and branches <= starts, 'foreign landing or absent entry')
        values = [counts[k] for k in ('bytes', 'ops', 'native', 'branch', 'ret', 'stop')]
        out.write('\t'.join([name, ';'.join(fragments), str(len(starts)), *map(str, values)])+'\n')
    ensure(used == observed.keys(), 'unassigned instructions')
    return out.getvalue().encode('ascii')


def contacts(out, domain, pc, kind, target, tables):
    """Record literal references, never inferred fallthrough, call return or computed dispatch."""
    if target:
        out.write(f'{domain}\t{pc}\t{kind}\t{target}\t\n')
    if pc in tables:
        table = tables[pc]
        ensure(not target and ((domain, kind) == ('active', 'switch') or (domain, kind) == ('mixed', 'stop')),
               'different table evidence')
        role = 'switch' if domain == 'active' else 'held-table'
        for i, address in enumerate(table['targets'].split(',')):
            out.write(f'{domain}\t{pc}\t{role}\t{address}\t{i}\n')
        out.write(f"{domain}\t{pc}\t{role}\t{table['default']}\tdefault\n")


def indices(folder, targets):
    image = bindings.checked(bindings.RUNS.parent/'Storm Hawks Sky Race/dev/game/sho.exe', bindings.IMAGE)
    ranges, observed = candidates(image)
    sites = {}
    references = io.StringIO()
    references.write('domain\tpc\tkind\ttarget\tordinal\n')
    switches = {r['pc']: r for r in bindings.rows((folder/'switches.tsv').read_bytes())}
    for path in sorted((folder/'bands').glob('*.tsv')):
        with path.open('rb') as stream:
            columns = stream.readline().decode('ascii').rstrip().split('\t')
            for line in stream:
                va, size, ops, owner, mnemonic, kind, target, reason, position = data = line.rstrip(b'\n').split(b'\t')
                pc = int(va, 16)
                if pc in observed:
                    sites[pc] = dict(zip(columns, (v.decode('ascii') for v in data), strict=True))
                if target or kind == b'switch':
                    contacts(references, 'active', va.decode(), kind.decode(), target.decode(), switches)
    for domain in ('methods', 'helpers', 'mixed'):
        tables = ({r['pc']: r for r in bindings.rows((folder/domain/'tables.tsv').read_bytes())}
                  if domain == 'mixed' else {})
        for r in bindings.rows((folder/domain/'sites.tsv').read_bytes()):
            contacts(references, domain, r['va'], r['kind'], r['target'], tables)
    return roster(ranges, targets, observed, sites), references.getvalue().encode('ascii')
