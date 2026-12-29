"""Time trusted W0 data operations only. No game code is loaded or emitted."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import json
from pathlib import Path
import platform
from statistics import median
from struct import unpack_from
from time import perf_counter_ns

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W0 = 'runs/sho-wave0-913311e/'
PIN = {
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W0+'output/client-functions.tsv': 'fd7169dc8e9902630a3d7d3ed33da440c6f628df919a948af23188f9ee600247',
    W0+'output/client-census.json': '3f5455a5e60974ccea2f75044dda2bb40ae40c315ed7e8f3348a60b598ea2d08',
    W0+'output/startup-roots.tsv': 'ef6cca9a29c0e4361fc21a7ddfb5283f772872ec36d864b40a2101ef94c14889',
    W0+'output/x87-static-pilot.json': '5d6165061336a39a21f9cdc94fd652b8a06ac41dc5d9055811c4ae472a8b6f8c',
    W0+'output/x87-registers.json': 'dedcd8a3d57c1ebf113ab720e9732c030702b08ac12332d7f1d2e2e71375261c',
    W0+'pseudocode/manifest.json': 'ce7a77092af25f56a78dc97f7f7aa254add8a63d7de01997655857fb48d96769',
}
# Only for this pinned PE: .text and .rdata RVA equal their file offsets.
BASE, TEXT, END = 0x400000, 0x401000, 0x8a37f7


def require(ok, cause):
    if not ok:
        raise ValueError(cause)


def index(tsv):
    # Retain every fragment; do not fill gaps or let one entry swallow another.
    ranges = []
    bodies = {}
    for line in tsv.splitlines()[1:]:
        va, _, _, _, size, parts = line.split(b'\t')
        va = int(va, 16)
        body = []
        count = 0
        for pair in parts.split(b';'):
            lo, hi = pair.split(b'-')
            lo, stop = int(lo, 16), int(hi, 16) + 1
            require(TEXT <= lo < stop <= END, 'invalid .text extent')
            count += stop - lo
            body.append((lo, stop))
            ranges.append((lo, stop, va))
        require(va not in bodies and count == int(size), 'duplicate entry or wrong body size')
        bodies[va] = body
    ranges.sort()
    last = TEXT
    starts = []
    for start, last_excl, _ in ranges:
        require(start >= last, 'overlap needs a multi-owner index')
        starts.append(start)
        last = last_excl
    return starts, ranges, bodies


def owner(idx, va):
    starts, ranges, _ = idx
    i = bisect_right(starts, va) - 1
    if i >= 0 and va < ranges[i][1]:
        return ranges[i][2]
    return None


def shard_stats(entries, extra, width):
    # Assign once, by function entry even if the body spans several pages.
    counts = Counter(e // width for e in entries)
    touched = {e // width for e in extra}
    weighted = sorted(counts[e // width] for e in entries)
    return {'nonempty': len(counts), 'members_for_uniform_entry_edit': {
                'p50': weighted[(len(entries)-1)//2],
                'p95': weighted[(95*len(entries)-1)//100], 'max': weighted[-1]},
            'pilot_leaf_bucket_members': counts[0x6027a0 // width],
            'seed_projection': {'buckets_touched_including_new': len(touched),
                                'existing_members_in_touched_buckets': sum(counts[k] for k in touched)}}


def root_join(raw, tsv, idx):
    pairs = {}
    nulls = 0
    for slot in range(0x8a4a4c, 0x8a68cc+4, 4):
        address, = unpack_from('<I', raw, slot-BASE)
        if not address:
            nulls += 1
            continue
        require(TEXT <= address < END, 'unexpected initializer target')
        pairs[slot] = address
    rows = list(csv.DictReader(tsv.decode().splitlines(), delimiter='\t'))
    require(len(rows) == len(pairs), 'slot count mismatch')
    missing = set()
    for row in rows:
        addr = int(row['target_va'],16)
        require(pairs.pop(int(row['slot_va'],16)) == addr, 'PE/TSV disagreement')
        fn = owner(idx, addr)
        state = 'absent' if fn is None else ('entry' if fn == addr else 'interior')
        require(state == row['function_coverage'], 'coverage mismatch')
        if fn is None:
            missing.add(addr)
    queries = tuple(int(row['target_va'],16) for row in rows)
    return queries, missing, {'null_slots': nulls, 'targets': len(queries), 'unique': len(set(queries)),
            'absent_unique': len(missing), 'absent_high_words': Counter(hex(v>>16) for v in missing),
            'absent_min': hex(min(missing)), 'absent_max': hex(max(missing))}


def pilot_inputs(raw, idx, pilot):
    units = {}
    consumers = defaultdict(list)
    edges = []
    for unit in pilot['units']:
        fn = int(unit['function_va'], 16)
        lo, end = int(unit['start'],16), int(unit['end_exclusive'],16)
        require(any(a <= lo < end <= b for a,b in idx[2][fn]), 'unit outside body')
        require(sha256(raw[lo-BASE:end-BASE]).hexdigest() == unit['sha256'], 'extent mismatch')
        cursor = lo
        ops = Counter()
        for ins in unit['instructions']:
            n = ins['bytes']
            chunk = raw[cursor-BASE:cursor-BASE+n]
            require(int(ins['va'],16) == cursor and sha256(chunk).hexdigest() == ins['sha256'],
                    'instruction mismatch')
            for op in ins['ops']:
                ops[op['op']] += 1
                if op['op'] == 'CALL':
                    target = int(op['inputs'][0][1],16)
                    require(n == 5 and chunk[0] == 0xe8 and cursor+n+unpack_from('<i',chunk,1)[0] == target,
                            'unconfirmed direct call')
                    edges.append({'unit': hex(lo), 'site': hex(cursor), 'target': hex(target)})
            cursor += n
        require(cursor == end and hex(lo) not in units, 'incomplete or duplicate unit')
        for op in ops:
            consumers[op].append(hex(lo))
        units[hex(lo)] = {'entry': hex(fn), 'end_exclusive': hex(end), 'extent_sha256': unit['sha256'],
                          'instructions': len(unit['instructions']), 'op_counts': ops,
                          'ops': sum(ops.values()), 'canonical_unit_json_sha256': canonical(unit)}
    return {'units': units, 'direct_call_edges_in_slices_only': edges, 'opcode_consumers': consumers}


def canonical(unit):
    return sha256(json.dumps(unit, sort_keys=True, separators=(',',':')).encode()).hexdigest()


def sample(action, batch, trials=7):
    # Warmup excludes tool startup and disk; report every sample as well as the median.
    action()
    samples = []
    for _ in range(trials):
        start = perf_counter_ns()
        for _ in range(batch):
            action()
        samples.append(round((perf_counter_ns()-start)/batch))
    return {'batch': batch, 'ns_per_action': samples, 'median_ns': median(samples)}


def save(path, obj):
    path.write_bytes((json.dumps(obj, sort_keys=True, indent=2)+'\n').encode())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--measure', action='store_true')
    args = parser.parse_args()
    blobs = {}
    for name, pin in PIN.items():
        data = (args.repo/name).read_bytes()
        require(sha256(data).hexdigest() == pin, 'snapshot drift: '+name)
        blobs[Path(name).name] = data
    raw = memoryview(blobs['sho.exe'])
    census = json.loads(blobs['client-census.json'])
    pilot = json.loads(blobs['x87-static-pilot.json'])
    manifest = json.loads(blobs['manifest.json'])
    require(pilot['input'] == census and manifest['image'] == census['sha256'] == PIN[EXE], 'image mismatch')
    tsv = blobs['client-functions.tsv']
    idx = index(tsv)
    _, ranges, bodies = idx
    entries = sorted(bodies)
    require(len(entries) == census['functionStats']['internal'] and all(owner(idx,v)==v for v in entries),
            'inconsistent function inventory')
    queries, missing, roots = root_join(raw, blobs['startup-roots.tsv'], idx)
    pseudo = []
    for row in manifest['functions']:
        path = args.repo/W0/'pseudocode'/row['file']
        require(sha256(path.read_bytes()).hexdigest() == row['sha256'], 'pseudo-C hash mismatch')
        pseudo.append(int(row['va'],16))
    # Number of bytes for which a nearest-preceding-entry heuristic is wrong.
    used = sum(b-a for a,b,_ in ranges)
    misplaced = 0
    for a,b,v in ranges:
        i = bisect_right(entries,v)
        right = entries[i] if i < len(entries) else END
        misplaced += (b-a) - max(0, min(b,right)-max(a,v))
    # Hypothetical insertion of absent starts only. No assumptions about their bodies.
    new_ranks = {e:i for i,e in enumerate(sorted(set(entries)|missing))}
    result = {'revision': REV, 'inputs_sha256': PIN, 'text_half_open_va': [hex(TEXT),hex(END)],
              'entries': len(entries), 'fragments': len(ranges), 'body_bytes': used,
              'discontiguous': sum(len(body)>1 for body in bodies.values()),
              'unowned_text_bytes': END-TEXT-used, 'owned_bytes_wrong_if_preceding_entry': misplaced,
              'pseudo_files_hashed': len(pseudo), 'pseudo_missing_from_ranges': sorted(hex(v) for v in pseudo if owner(idx,v) is None),
              'roots': roots, 'seed_projection_rank32_existing_entries_changing_bucket':
              sum(i//32 != new_ranks[v]//32 for i,v in enumerate(entries)),
              'fixed_va_buckets': {str(size): shard_stats(entries, missing, size) for size in (4096,16384,65536)},
              'pilot': pilot_inputs(raw, idx, pilot)}
    args.out.mkdir(parents=True, exist_ok=True)
    save(args.out/'review.json', result)
    if args.measure:
        def hash_bodies(functions):
            for v in functions:
                h = sha256()
                for a,b in bodies[v]:
                    h.update(raw[a-BASE:b-BASE])
                h.digest()
        units = pilot['units']
        times = {'python': platform.python_version(), 'timer': 'perf_counter_ns',
                 'tsv_index_rebuild_and_release': sample(lambda: index(tsv), 1),
                 'root_batch_owner_count': sample(lambda: sum(owner(idx,v) is not None for v in queries), 50),
                 'one_owner_6634d9': sample(lambda: owner(idx,0x6634d9), 20000),
                 'all_body_hashes': sample(lambda: hash_bodies(entries), 1),
                 'one_body_hash_6027a0': sample(lambda: hash_bodies((0x6027a0,)), 10000),
                 'pilot_json_parse': sample(lambda: json.loads(blobs['x87-static-pilot.json']), 50),
                 'canonical_both_unit_keys': sample(lambda: tuple(map(canonical,units)), 50),
                 'canonical_one_unit_key_6027a0': sample(lambda: canonical(units[0]), 100)}
        save(args.out/'measurements.json', times)
        print({k:v['median_ns'] for k,v in times.items() if isinstance(v,dict)})
    print({k:v for k,v in result.items() if k not in ('inputs_sha256','pilot')})
    print([(k,v['ops']) for k,v in result['pilot']['units'].items()])

if __name__ == '__main__':
    main()
