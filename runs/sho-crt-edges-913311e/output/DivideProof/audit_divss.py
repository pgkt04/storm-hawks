"""Static W12 DIVSS inventory. No evaluation, generation, emulation, or guest state.

Run from the repository root with -I -B. The local scalar_shape is the proposed
validator. Only decode() is used; the listing and PE are inert data throughout.
"""
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
from itertools import islice
import json
from pathlib import Path
import struct
import sys

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), 'tools/lift/whole', 'tools/lift/integer']
import scalar_shape
from emit import BASE, TEXT, bounds

W6 = Path('runs/sho-init-913311e/export')
W12 = Path('runs/sho-effects-913311e')
INDEXED = W6 / 'indexed/sho.text.jsonl.gz'
PINS = {
    'image': (Path('Storm Hawks Sky Race/dev/game/sho.exe'),
              '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'listing': (INDEXED, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'bands': (INDEXED.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'),
    'widths': (INDEXED.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'),
    'regs': (INDEXED.with_suffix('.gz.registers.tsv'), 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'),
    'owners': (W6 / 'functions.tsv', 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'),
    'w13': (Path('runs/sho-methods-913311e/export/functions.tsv'),
            '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759'),
    'sites': (W12 / 'generated/sites.tsv', '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0'),
    'roots': (W12 / 'checks/constructors.tsv', '141edd857cfaff1fe6e2a72a8b6afdcfe83524559523506e9d0669c8b565c67f'),
    'summary': (W12 / 'checks/constructors.json', '21c6833be9c8e7076bee27c740281ea67104d1b5d998fa5046f2f72702e1b96f'),
}
EFFECT = 'instruction:DIVSS'


def check(ok, why):
    if not ok:
        raise ValueError(why)


def path(key):
    return PINS[key][0]


def rows(key):
    with path(key).open(encoding='utf-8', newline='') as source:
        yield from csv.DictReader(source, delimiter='\t')


def pins():
    sha = {}
    for key, (file, expected) in PINS.items():
        with file.open('rb') as src:
            sha[key] = hashlib.file_digest(src, 'sha256').hexdigest()
        check(sha[key] == expected, file)
    return sha


def evidence():
    # Validate direct file indexing on the pinned PE32 .text section, never load the image.
    raw = path('image').read_bytes()
    pe, = struct.unpack_from('<I', raw, 0x3c)
    size, = struct.unpack_from('<H', raw, pe + 20)
    section = pe + 24 + size
    length, rva, disk_size, offset = struct.unpack_from('<4I', raw, section + 8)
    check(raw[pe:pe + 6] == b'PE\0\0\x4c\x01' and raw[pe + 24:pe + 26] == b'\x0b\x01'
          and struct.unpack_from('<I', raw, pe + 52)[0] == BASE
          and raw[section:section + 8] == b'.text\0\0\0' and rva == offset
          and length <= disk_size and (BASE + rva, BASE + rva + length) == TEXT,
          'unproved text offset convention')
    regs = {r['name']: (int(r['offset'], 16), int(r['bytes'])) for r in rows('regs')}
    for i in range(8):
        check(regs[f'XMM{i}_Da'] == (0x1200 + i * 64, 4), 'bad low lane')
    return raw


def ownership(key):
    spans = sorted((start, end, int(row['entry_va'], 16)) for row in rows(key)
                   for start, end in bounds(row))
    starts = [low for low, _, _ in spans]

    def owner(va, size):
        pos = bisect_right(starts, va) - 1
        return spans[pos][2] if pos >= 0 and va + size <= spans[pos][1] else 0
    return owner


def ledger(roots):
    direct, calls, sites = defaultdict(list), defaultdict(set), {}
    keys = {hex(k).encode() for k in roots}
    with path('sites').open('rb') as source:
        for line in source:
            pc, length, n, owner, rest = line.split(b'\t', 4)
            if owner not in keys and not rest.startswith((b'DIVSS\t', b'CALL\t', b'JMP\t')):
                continue
            form, kind, target, why = rest.decode('ascii').rstrip('\r\n').split('\t')
            va, entry = int(pc, 16), int(owner or b'0', 16)
            if entry in roots:
                direct[entry].append((va, int(length), form, kind))
            if form in ('CALL', 'JMP') and target and entry:
                # Broad owner-level incidence, not a path or an execution claim.
                calls[int(target, 16)].add(entry)
            if form == 'DIVSS':
                check(va not in sites and (kind, target, why) == ('stop', '', EFFECT), pc)
                sites[va] = (int(length), int(n), entry)
    owners = {o for _, _, o in sites.values() if o}
    reachable, pending = set(owners), list(owners)
    while pending:
        for entry in calls.get(pending.pop(), ()):
            if entry not in reachable:
                reachable.add(entry)
                pending.append(entry)
    return sites, direct, owners, reachable.intersection(roots)


def records(widths):
    # In the pinned compact JSON every compressed selector contributes exactly one
    # ["space", marker. Reconcile separately with the width offsets in every band.
    cursor = count = 0
    with gzip.open(path('listing')) as src:
        for band in rows('bands'):
            start = int(band['widths_offset'])
            check(cursor == start, 'widths start')
            for line in islice(src, int(band['instructions'])):
                count += 1
                pos = cursor
                cursor += line.count(b'["space",')
                if b'"DIVSS"' in line:
                    yield json.loads(line), pos, widths[pos:cursor]
            check(cursor == start + int(band['widths_bytes']), 'widths end')
        check(count == 1422697 and cursor == len(widths) and not src.read(1), 'listing extent')


def impact(roots, direct, reachable, matched):
    summary = json.loads(path('summary').read_bytes())
    check(len(roots) == 1301 == summary['roots'] and not summary['authorized']
          and summary['sites_sha256'] == PINS['sites'][1] and summary['image'] == PINS['image'][1],
          'unbound constructor summary')
    slots = [int(r['slot_index']) for r in roots.values()]
    check(slots == sorted(set(slots)), 'root order')
    classes = Counter(r['class'] for r in roots.values())
    check(classes == Counter(summary['classes']), 'class count')
    affected = {k: r for k, r in roots.items() if r['first_effect'] == EFFECT}
    check(set(affected) == set(matched) and len(affected) == summary['first_required_effects'][EFFECT],
          'unexpected direct DIVSS root set')
    for entry, r in affected.items():
        expected = [(entry, 8, 'MOVSS', 'native'), (entry + 8, 8, 'DIVSS', 'stop'),
                    (entry + 16, 8, 'MOVSS', 'native'), (entry + 24, 1, 'RET', 'ret')]
        check(direct[entry] == expected and matched[entry] == [(entry + 8, 'absolute')]
              and r['class'] == 'blocked-certain' and r['required_sites'] == '1'
              and r['first_owner'] == r['root'] and int(r['first_site'], 16) == entry + 8,
              'root/owner join ' + hex(entry))
    clean = classes['closed'] + classes['open-path']
    bound = summary['supplied_clean_path_bound'][EFFECT]
    check(clean + len(affected) == bound, 'unexpected clean path bound')
    return dict(roots=len(roots), authorized=False, gate=summary['dispatch_gate'],
                earliest_blocked=summary['first_blocked_slot'], direct_single_stop=len(affected),
                first_slot=int(next(iter(affected.values()))['slot_index']),
                last_slot=int(next(reversed(affected.values()))['slot_index']),
                other_roots_with_owner_call_or_jump_chain=len(reachable - affected.keys()),
                closed_before=classes['closed'], closed_with_direct_stops_removed_at_least=classes['closed'] + len(affected),
                possible_clean_return_before=clean, possible_clean_return_with_divss=bound)


def audit(output):
    sha = pins()
    image, widths = evidence(), path('widths').read_bytes()
    roots = {int(r['root'], 16): r for r in rows('roots')}
    sites, direct, owners, reachable = ledger(roots)
    owner, next_owner = ownership('owners'), ownership('w13')
    graph_sizes, modes, orphan = Counter(), Counter(), Counter()
    matched, inventory = defaultdict(list), []
    changed = selectors = 0
    for row, pos, side in records(widths):
        pc, size, form, ops = row
        entry = owner(pc, size)
        check(form == 'DIVSS' and sites.pop(pc) == (size, len(ops), entry), hex(pc))
        plan = scalar_shape.decode(row, image, side)  # structural only
        data = image[pc - BASE:pc - BASE + size]
        mode = 'reg' if isinstance(plan.src, int) else 'absolute' if plan.src.absolute else 'indirect'
        check(plan.op == 'div' and side == (b'\x04' if mode == 'indirect' else b''), hex(pc))
        later = next_owner(pc, size)
        changed += later != entry
        selectors += len(side)
        if not entry:
            orphan[mode] += 1
        if entry in roots:
            matched[entry].append((pc, mode))
        graph_sizes[len(ops)] += 1
        modes[mode] += 1
        inventory.append((hex(pc), data.hex(), len(ops), hex(entry) if entry else '', hex(later) if later else '',
                          mode, pos, side.hex(), roots[entry]['slot_index'] if entry in roots else ''))
    check(not sites, 'unmatched W12 DIVSS stops')
    root_report = impact(roots, direct, reachable, matched)
    with output.open('w', encoding='ascii', newline='') as target:
        sink = csv.writer(target, delimiter='\t', lineterminator='\n')
        sink.writerow(('va', 'encoding', 'ops', 'w12_owner', 'w13_owner', 'rhs', 'widths_offset', 'widths_hex', 'slot'))
        sink.writerows(inventory)
    return dict(sha256=sha, w12_divss_stops_matched=len(inventory), owners=len(owners), orphan=orphan,
                w13_owner_changes=changed, forms=modes, graph_sizes=graph_sizes, all_width_bytes=len(widths),
                divss_width_bytes=selectors, constructors=root_report)


if __name__ == '__main__':
    print(json.dumps(audit(HERE / 'divss.tsv'), sort_keys=True, indent=2))
