"""Read-only source of E8 anchors from previously withheld static records.

Unlike method-table cells, the `cells` in this roster are instruction starts.
Every caller must still be an explicit unresolved call in the detached view.
"""
from bisect import bisect_right
import csv
import io
import json

from lift import gap_packets
from listing import gap_scan
from listing.owner_overlay import IMAGE, RUNS, pinned, require


ROOT = RUNS / 'sho-motion-helpers-913311e'
BASE = RUNS / 'sho-gap-methods-913311e'
DETACHED = RUNS / 'sho-detached-methods-913311e'
GAPS = 'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
VIEW = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
SITES = 'c489adf6596eba31680d294b56cfe99a618e5525bc2c76cc58beb9d0b2f97212'
SEEDS = '32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c'
SECOND = '6017ec3a5e51d863f14b8384c63ebc81832b1c3d6832b826a9a6a7bfdba0fefa'
TRIAL = 'b8d9ad80f049ddb78eba5f9386aa2aa1866b453816a7ea331d7e3f96a920c741'


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def destination(row, tape, raw):
    pc, size, form, ops = row
    require(size == 5 and form == 'CALL' and len(raw) == 5 and raw[:1] == b'\xe8' and tape == b'\x08',
            'not an original direct call')
    target = pc + 5 + int.from_bytes(raw[1:], 'little', signed=True)
    sp = ['register', 16, 4]
    require(ops == [['INT_SUB', sp, [sp, ['const', 4, 4]]],
                    ['STORE', None, [['space', 'ram', 0], sp, ['const', pc+5, 4]]],
                    ['CALL', None, [['ram', target, 4]]]], 'call or continuation disagreement')
    return target


def intervals(roster, gaps, origins, occupied):
    result, previous = {}, 0
    fences = sorted(set(origins) | {a for a, _ in occupied})
    for r in rows(roster):
        entry, limit, lo, hi = (int(r[k], 16) for k in ('entry', 'limit', 'gap', 'end'))
        require((lo, hi) in gaps and previous <= entry and lo <= entry < limit <= hi and entry % 16 == 0,
                'outside the unlisted range')
        require(entry in origins and r['cells'] == ','.join(map(hex, origins[entry])), 'incorrect call witnesses')
        i = bisect_right(fences, entry)
        require(limit == (min(hi, fences[i]) if i < len(fences) else hi) and
                all(b <= entry or a >= limit for a, b in occupied), 'ambiguous decode ceiling')
        result[entry] = limit
        previous = limit
    require(result.keys() == origins.keys(), 'missing anchored destination')
    return result


def collect(program):
    image = pinned(RUNS.parent / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    packets = gap_packets.load(BASE, pinned(DETACHED / 'inspection.tsv', VIEW), VIEW, image)
    prior = json.loads(pinned(BASE / 'trial/index.json', gap_packets.INDEX_SHA))
    occupied = [span for body in prior['bodies'].values() for span in body['ranges']]
    gaps = {(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in rows(pinned(BASE / 'generated/gaps.tsv', GAPS))}
    origins = {}
    ledger = rows(pinned(DETACHED / 'sources/sites.tsv', SITES))
    for (pc, line, widths), site in zip(packets, ledger, strict=True):
        require(int(site['va'], 16) == pc and not site['owner'], 'changed detached program')
        if site['reason'] != 'call-unresolved-entry':
            continue
        target = destination(json.loads(line), widths, image[pc-gap_scan.BASE:pc-gap_scan.BASE+5])
        require(site['kind'] == 'stop' and site['target'] == hex(target), 'wrong detached refusal')
        origins.setdefault(target, []).append(pc)
    windows = intervals(pinned(ROOT / 'seeds.tsv', SEEDS), gaps, origins, occupied)
    return gap_scan.scan(program, image, windows, SEEDS, GAPS)


def follow(program):
    """Use only whole, reviewed first-layer bodies. Never extend a partial record."""
    image = pinned(RUNS.parent / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    gaps = {(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in rows(pinned(BASE / 'generated/gaps.tsv', GAPS))}
    prior = json.loads(pinned(BASE / 'trial/index.json', gap_packets.INDEX_SHA))
    index = json.loads(pinned(ROOT / 'trial/index.json', TRIAL))
    require(index['rollback_verified'] and not index['authorized'] and index['seeds'] == SEEDS and
            index['gaps'] == GAPS and index['image'] == IMAGE, 'different direct-call proof')
    occupied = [span for bundle in (prior, index) for body in bundle['bodies'].values() for span in body['ranges']]
    origins = {}
    for line in pinned(ROOT / 'trial/packets.jsonl', index['packets']).splitlines():
        entry, row, widths, code = json.loads(line)
        body = index['bodies'][hex(entry)]
        if not body['contained'] or not body['complete'] or row[2] != 'CALL' or not code.startswith('e8'):
            continue
        pc = row[0]
        raw = image[pc-gap_scan.BASE:pc-gap_scan.BASE+5]
        require(raw.hex() == code, 'changed call bytes')
        target = destination(row, bytes.fromhex(widths), raw)
        if any(lo <= target < hi for lo, hi in gaps):
            origins.setdefault(target, []).append(pc)
    windows = intervals(pinned(ROOT / 'secondary.tsv', SECOND), gaps, origins, occupied)
    return gap_scan.scan(program, image, windows, SECOND, GAPS)
