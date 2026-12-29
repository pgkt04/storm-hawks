"""Measure static W2 selection costs without invoking any project code."""
import argparse
from collections import Counter
import csv
import gzip
import json
from pathlib import Path
import platform
from statistics import median
import sys
from time import perf_counter_ns

sys.path.insert(0, str(Path(__file__).resolve().parent))
from shard_replay import BAND, digest, fingerprint, plan

LISTING = 'sho.text.jsonl.gz'


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def candidates(path):
    counts = Counter()
    chosen = []
    with path.open(encoding='ascii') as f:
        for r in csv.DictReader(f, delimiter='\t'):
            kind = r['class']
            counts[kind] += 1
            if kind in ('leaf_candidate', 'call_boundary'):
                start = int(r['entry_va'], 16)
                require(int(r['fragments']) == 1 and not r['blockers'] and not int(r['hole_bytes']),
                        'inconsistent eligibility')
                chosen.append((start, start+int(r['body_bytes']), int(r['whole_rows']), int(r['ops'])))
    return counts, sorted(chosen)


def summarize(units):
    rows = []
    for unit in units:
        start = cursor = int(unit['start'], 16)
        require(start == int(unit['function_va'], 16), 'not an entry region')
        insns = unit['instructions']
        for insn in insns:
            require(cursor == int(insn['va'], 16) and 1 <= insn['bytes'] <= 15 and insn['ops'], 'bad tiling')
            cursor += insn['bytes']
        require(cursor == int(unit['end_exclusive'], 16), 'partial region')
        rows.append((start, cursor, len(insns), sum(len(i['ops']) for i in insns), fingerprint(unit)))
    return rows


def visit_counts(regions, bands):
    visits = Counter()
    for region in regions:
        # A valid tiled region stops as soon as the last instruction is consumed.
        first = int(region['start'], 16) // BAND * BAND
        last = int(region['instructions'][-1]['va'], 16)
        visits.update(range(first, last + 1, BAND))
    result = {'per_region_visits': sum(visits.values()), 'distinct_members': len(visits),
              'visits': {f'{va:08x}': visits[va] for va in sorted(visits)}}
    for metric in ('compressed_bytes', 'gzip_isize', 'instructions'):
        original = sum(bands[a][metric]*n for a, n in visits.items())
        once = sum(bands[a][metric] for a in visits)
        result[metric] = {'per_region': original, 'once_per_member': once, 'redundant': original-once}
    return result


def read_members(folder, index, widths):
    bands, keys = {}, {}
    with (folder / (LISTING+'.tsv')).open(encoding='ascii') as t, (folder / LISTING).open('rb') as f:
        for row in csv.DictReader(t, delimiter='\t'):
            label = row.pop('band_va')
            base = int(label, 16)
            b = {k: int(v) for k, v in row.items()}
            f.seek(b['file_offset'] + b['compressed_bytes'] - 4)
            trailer = f.read(4)
            require(len(trailer) == 4 and base not in bands, 'missing trailer or duplicate index')
            b['gzip_isize'] = int.from_bytes(trailer, 'little')
            bands[base] = b
            off, size = b['widths_offset'], b['widths_bytes']
            require(0 <= off <= off+size <= len(widths), 'truncated width sidecar')
            keys[base] = fingerprint([index['bands'][label], digest(memoryview(widths)[off:off+size])])
    return bands, keys


def scan_hot(data, expected_sha, intervals, widths, ram_id):
    """One ascending pass over a single indexed member, touching selected operands only."""
    require(digest(data) == expected_sha, 'compressed member drift')
    found = []
    pos = offset = skipped = 0
    cursor, end = intervals[pos]
    lines = gzip.decompress(data).splitlines()
    for line in lines:
        va = int(line[1:line.index(b',')])
        if va < cursor:
            offset += line.count(b'["space",')
            skipped += 1
            continue
        require(va == cursor, 'missing selected instruction')
        _, length, name, ops = json.loads(line)
        for op, _, inputs in ops:
            if op in ('LOAD', 'STORE'):
                require(inputs[0] == ['space', 'ram', 0], 'memory selector')
                inputs[0] = ['const', ram_id, widths[offset]]
                offset += 1
        found.append((va, length, name, ops))
        cursor += length
        require(cursor <= end, 'partial selection')
        if cursor == end:
            pos += 1
            if pos == len(intervals):
                return found, skipped, len(lines)
            cursor, end = intervals[pos]
    raise ValueError('short member')


def normalized(units):
    def node(v):
        return None if v is None else [v[0], int(v[1], 16), v[2]]
    return [(int(i['va'], 16), i['bytes'], i['mnemonic'],
             [[o['op'], node(o['out']), [node(v) for v in o['inputs']]] for o in i['ops']])
            for u in units for i in u['instructions']]


def sample_hot(folder, data, bands, index, widths, counts):
    owner = max(counts['visits'], key=counts['visits'].get)
    base = int(owner, 16)
    b = bands[base]
    units = [u for u in data['units'] if int(u['start'], 16)//BAND*BAND == base]
    spans = [(int(u['start'], 16), int(u['end_exclusive'], 16)) for u in units]
    require(spans[-1][1] <= base+BAND, 'sample must be single-band')
    with (folder / LISTING).open('rb') as f:
        f.seek(b['file_offset'])
        raw = f.read(b['compressed_bytes'])
    expected = index['bands']['0x'+owner]
    off = b['widths_offset']
    local = memoryview(widths)[off:off+b['widths_bytes']]
    target = normalized(units)

    def probe(grouped):
        rows = []
        skipped = materialized = 0
        for group in ([spans] if grouped else ([span] for span in spans)):
            selected, skip, lines = scan_hot(raw, expected, group, local, index['ram_id'])
            rows.extend(selected)
            skipped += skip
            materialized += lines
        require(rows == target, 'sample does not match stored unit operands')
        return {'skipped': skipped, 'splitlines': materialized}

    stats = {'owner': owner, 'regions': len(units), 'matched_instructions': len(target),
             'matched_ops': sum(len(r[3]) for r in target), 'per_region': probe(False),
             'grouped': probe(True)}
    return stats, {'hot_per_region': lambda: probe(False), 'hot_grouped': lambda: probe(True)}


def measure(tasks):
    timings = {label: [] for label in tasks}
    for trial in range(4):
        for label in (tasks if trial % 2 == 0 else reversed(tasks)):
            begin = perf_counter_ns()
            tasks[label]()
            timings[label].append(round((perf_counter_ns()-begin)/1e6, 3))
    return {'python': platform.python_version(), 'platform': sys.platform,
            'runs_ms': timings, 'median_ms': {k: round(median(v), 3) for k, v in timings.items()}}


def audit(wave, tools):
    indexed = wave / 'export/indexed'
    inventory = wave / 'derived/inventory'
    derived = wave / 'derived/regions'
    selected = derived / 'selected'
    pinned = {}

    def load(file):
        raw = file.read_bytes()
        pinned[file.relative_to(wave).as_posix()] = digest(raw)
        return raw

    index = json.loads(load(indexed / 'index.json'))
    summary = json.loads(load(inventory / 'summary.json'))
    repeat = json.loads(load(wave / 'checks/repeat-build.json'))
    require(summary['listing_sha256'] == index['artifacts'][LISTING], 'wrong listing')
    metadata = {}
    for ext in ('.tsv', '.registers.tsv', '.widths'):
        raw = load(indexed / (LISTING+ext))
        require(digest(raw) == index['artifacts'][LISTING+ext], 'changed metadata')
        metadata[ext] = raw
    widths = metadata['.widths']
    bands, members = read_members(indexed, index, widths)
    table = inventory / 'regions.tsv'
    load(table)
    classes, intervals = candidates(table)
    require(all(summary['bodies'][k] == n for k, n in classes.items()) and
            sum(classes.values()) == summary['bodies']['total'], 'inventory summary')
    files = {name: load(selected / name) for name in ('units.json', 'x87_pilot.hpp', 'coverage.json', 'checked_probe.cpp')}
    data, coverage = json.loads(files['units.json']), json.loads(files['coverage.json'])
    require(coverage['pilot_sha256'] == digest(files['units.json']) and
            data['input']['sha256'] == coverage['image_sha256'] == index['sha256'], 'selected provenance')
    require(repeat['units']['selected']['sha256'] == digest(files['x87_pilot.hpp']) and
            not repeat['units']['selected']['writes'], 'not a warm W2 selected snapshot')
    rows = summarize(data['units'])
    require([r[:4] for r in rows] == intervals, 'selection/inventory discrepancy')
    require([(r['start'], r['end_exclusive'], r['sha256']) for r in data['units']] ==
            [(r['start'], r['end_exclusive'], r['sha256']) for r in coverage['regions']], 'coverage mismatch')
    phases = {'selected': data['units']}
    for pilot in ('integer', 'x87'):
        phases[pilot] = json.loads(load(derived / pilot / 'coverage.json'))['regions']
    phases['all'] = [u for phase in phases.values() for u in phase]
    visits = {label: visit_counts(units, bands) for label, units in phases.items()}
    sample, tasks = sample_hot(indexed, data, bands, index, widths, visits['selected'])
    source = {name: digest((tools / name).read_bytes()) for name in (
        'ghidra_listing.py', 'lift/build_regions.py', 'lift/lift_emit.py')}
    shared = {'input': data['input'], 'registers': data['registers'], 'source': source,
              'register_table': digest(metadata['.registers.tsv']), 'ram_id': index['ram_id'],
              'exporter': index['exporter_sha256'], 'mode': 'w2-static-plan-only',
              'planner': digest(Path(__file__).with_name('shard_replay.py').read_bytes())}
    provenance = {name: key for name, key in pinned.items() if name.startswith('derived/inventory/') or
                  name in ('export/indexed/index.json', 'derived/regions/selected/units.json')}
    shards = plan(rows, members, fingerprint(shared), fingerprint(provenance))
    work = [{'owner': s['owner'], 'regions': len(s['regions']), 'ops': sum(r['ops'] for r in s['regions'])}
            for s in shards['shards']]
    n = len(rows)
    report = {'input_sha256': pinned, 'shared_context': shared, 'selection_sources': provenance,
              'plan_sha256': fingerprint(shards), 'listing_identity_from_index': index['artifacts'][LISTING],
              'inventory': classes, 'visits': visits, 'sample': sample,
              'selected': {'regions': n, 'bytes': sum(b-a for a,b,*_ in rows),
                           'instructions': sum(r[2] for r in rows), 'ops': sum(r[3] for r in rows),
                           'compare_bytes': {k: len(v) for k,v in files.items()},
                           'total_compare_bytes': sum(map(len, files.values())),
                           'pairwise_region_checks': n*(n-1)//2, 'sorted_neighbor_checks': n-1,
                           'shards': len(work), 'largest_by_ops': max(work, key=lambda s:s['ops']),
                           'median_shard_ops': median(s['ops'] for s in work)},
              'recorded_w2_ms': repeat['ms']}

    def json_slice():
        # Isolate just build_regions' export serialization, lower's JSON parse and report serialization.
        raw = json.dumps(data, separators=(',', ':')).encode() + b'\n'
        json.loads(raw)
        cov = (json.dumps(coverage, indent=1) + '\n').encode()
        require(raw == files['units.json'] and cov == files['coverage.json'], 'serialization drift')

    def read_compare():
        for name, content in files.items():
            require((selected / name).read_bytes() == content, 'output drift')

    json_slice()
    read_compare()
    tasks.update(inventory_scan=lambda: candidates(table), emitter_json_slice=json_slice,
                 output_read_compare=read_compare)
    return report, shards, measure(tasks)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('wave', type=Path)
    parser.add_argument('tools', type=Path)
    parser.add_argument('out', type=Path)
    args = parser.parse_args()
    report, shards, timings = audit(args.wave, args.tools)
    args.out.mkdir(parents=True, exist_ok=True)
    for name, value in [('counts.json', report), ('plan.json', shards), ('times.json', timings)]:
        (args.out / name).write_bytes((json.dumps(value, indent=2, sort_keys=True)+'\n').encode())
    print(json.dumps({**{k: report[k] for k in ('sample', 'selected', 'plan_sha256')},
                      'visits': {k: {a:b for a,b in v.items() if a != 'visits'} for k,v in report['visits'].items()},
                      'timings': timings}, indent=2))
