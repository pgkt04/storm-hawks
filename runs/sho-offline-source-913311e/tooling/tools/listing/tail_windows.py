"""Bound inspection of literal branch landings not covered by prior trials.

No entry grant. In particular a conditional landing is not a function entry.
The earlier partial Unicode trial supplies one E8 witness, not a selectable body.
"""
from bisect import bisect_right
from collections import defaultdict
import json

from lift import gap_packets
from listing import direct_gaps as direct, gap_scan
from listing.owner_overlay import IMAGE, RUNS, pinned, require


ROOT = RUNS / 'sho-mixed-tails-913311e'
SEEDS = '10daafc87ac99510fa1e51bdbebf5ae4c2dbcd05022d86424d318f6a16a5a0b7'
SECOND = 'd083c868ea864a15b005ea1a6f3a32891e468703a814985a51ea8fec4c2b6a07'
FIRST = '035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3'
SECOND_INDEX = 'ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4'
LAST = 'aa6e953fe15152b0375a782a087fe011caab2927021d9f6abf93de41c837425f'
TRIALS = ((direct.BASE / 'trial', gap_packets.INDEX_SHA),
          (direct.ROOT / 'trial', direct.TRIAL),
          (direct.ROOT / 'second', 'e45d3684864ebfcce805ae9970a1c78a594af1f41cda383c3a30203d35063c9b'))
# Only literal indexed JMP tables found in the bound prior evidence.
# They fence the decoder; their contents never select a branch.
TABLES = {0x6e072c: 0x6e07e4, 0x6eadea: 0x6eafe8, 0x7210fb: 0x72117c}
CONDITIONS = {b'\x0f\x8c': 'JL', b'\x0f\x87': 'JA', b'\x0f\x85': 'JNZ', b'\x75': 'JNZ', b'\x77': 'JA'}


def transfer(row, widths, raw):
    pc, size, form, ops = row
    if form == 'CALL':
        return direct.destination(row, widths, raw)
    require(size == len(raw) and not widths and ops, 'missing branch encoding')
    if form == 'JMP':
        require(size == 5 and raw[:1] == b'\xe9', 'not a near jump')
        target = pc + size + int.from_bytes(raw[1:], 'little', signed=True)
        require(ops == [['BRANCH', None, [['ram', target, 4]]]], 'jump operand disagreement')
    else:
        require(size in (2, 6) and CONDITIONS.get(raw[:1 if size == 2 else 2]) == form, 'wrong conditional')
        target = pc + size + int.from_bytes(raw[1 if size == 2 else 2:], 'little', signed=True)
        require(len(ops) >= 2 and ops[-2][1] and ops[-2][1][2] == 1 and
                ops[-1] == ['CBRANCH', None, [['ram', target, 4], ops[-2][1]]], 'condition or target mismatch')
    return target


def windows(data, gaps, occupied, origins):
    """A borrowed landing can be unaligned. Never include another landing or table."""
    bounds = {}
    fences = sorted(set(origins) | {a for a, _ in occupied})
    for row in direct.rows(data):
        pc, limit, lo, hi = (int(row[k], 16) for k in ('entry', 'limit', 'gap', 'end'))
        require((lo, hi) in gaps and lo <= pc < limit <= hi and pc in origins and pc not in bounds and
                row['cells'] == ','.join(map(hex, origins[pc])), 'different tail origin')
        j = bisect_right(fences, pc)
        require(limit == (min(hi, fences[j]) if j < len(fences) else hi) and
                not any(a <= pc < b for a, b in occupied), 'tail crosses protected bytes')
        bounds[pc] = limit
    require(list(bounds) == sorted(origins), 'missing or unordered tail landing')
    return bounds


def evidence(image, trials, seed_file, seed_hash):
    gaps = [(int(r['start'], 16), int(r['end_exclusive'], 16))
            for r in direct.rows(pinned(direct.BASE / 'generated/gaps.tsv', direct.GAPS))]
    starts = [a for a, _ in gaps]
    protected, packets = [], []
    for folder, pin in trials:
        index = json.loads(pinned(folder / 'index.json', pin))
        require(index['image'] == IMAGE and index['rollback_verified'] is True and index['authorized'] is False,
                'unverified predecessor')
        protected.extend(span for body in index['bodies'].values() for span in body['ranges'])
        packets.extend(json.loads(line) for line in pinned(folder / 'packets.jsonl', index['packets']).splitlines())
    fences = TABLES if seed_hash != LAST else TABLES | {0x6eaf90: 0x6eb000}
    protected.extend((a, a+24) for a in fences.values())
    origins, tables = defaultdict(list), set()
    for _, row, tape, code in packets:
        pc, size, form, ops = row
        if pc in fences:
            require(form == 'JMP' and code[:4] == 'ff24' and len(code) == 14 and
                    int.from_bytes(bytes.fromhex(code[6:]), 'little') == fences[pc] and
                    ops[-1][0] == 'BRANCHIND', 'missing indexed branch fence')
            tables.add(pc)
        if not ops or ops[-1][0] not in ('BRANCH', 'CBRANCH', 'CALL') or ops[-1][2][0][0] != 'ram':
            continue
        target = ops[-1][2][0][1]
        i = bisect_right(starts, target) - 1
        if i < 0 or target >= gaps[i][1] or any(a <= target < b for a, b in protected):
            continue
        raw = image[pc-gap_scan.BASE:pc-gap_scan.BASE+size]
        require(code == raw.hex() and transfer(row, bytes.fromhex(tape), raw) == target,
                'changed original tail contact')
        origins[target].append(pc)
    require(tables == fences.keys(), 'incomplete table inventory')
    return windows(pinned(ROOT / seed_file, seed_hash), set(gaps), protected, origins)


def collect(program, *, layer='trial'):
    image = pinned(RUNS.parent / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    first = TRIALS + ((ROOT / 'trial', FIRST),)
    trials, path, pin = {
        'trial': (TRIALS, 'seeds.tsv', SEEDS),
        'second': (first, 'secondary.tsv', SECOND),
        'last': (first + ((ROOT / 'second', SECOND_INDEX),), 'last.tsv', LAST),
    }[layer]
    return gap_scan.scan(program, image, evidence(image, trials, path, pin), pin, direct.GAPS)
