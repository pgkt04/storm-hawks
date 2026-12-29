"""W26 static W13-tier2 / W22 export / W23 listing join. No runtime authority."""
import argparse
from bisect import bisect_right
from collections import Counter
from contextlib import ExitStack
import hashlib
import json
from pathlib import Path
import re
import sys

CONFIDENCE = Path('runs/sho-methods-913311e/output/TableEvidence/confidence.tsv')
OLD = Path('runs/sho-script-owners-913311e/export/functions.tsv')
BASE = Path('runs/sho-data-ops-913311e/generated')
W13 = '746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649'
W22 = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W23 = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
W23_FUNCTIONS = 'ddbc47a0f192328ffecb095288e5ed72eea47fd68cb0e7e467a110cc88e144ac'
LAYOUT = 'bf7b95ae70479679006599c6627a3d6967d21f5155d0c7b3df0bd7ccc0d11251'
FUNCTIONS = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
GENERATED = FUNCTIONS + b'\tinstructions\tops\tstops'
SITES = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
SOURCE = (b'tier\tentry\tcell\trun_start\trun_end\tknown\tsource\towner\t'
          b'max_same_offset_owners\tprintable_triple\tfrozen_cell')
PROPOSED = b'entry\tend_exclusive\tcell\trun_start\trun_end'
HEADER = b'va\tsize\towner\n'
VA = re.compile(rb'0x[1-9a-f][0-9a-f]{0,7}')
HEX = re.compile(rb'[0-9a-fA-F]{1,8}')
DEC = re.compile(rb'0|[1-9][0-9]{0,9}')
BRANCH = frozenset(b'JMP JA JBE JC JG JGE JL JLE JNC JNP JNS JNZ JP JS JZ'.split())
NON_NATIVE = (b'J', b'CALL', b'RET', b'LOOP', b'INT', b'IRET', b'SYS', b'HLT', b'RDTSC')


class Refused(ValueError):
    pass


def table(stream, label, header, hashes, pins):
    """Hash the exact bytes consumed. Requiring LF also preserves old row endings."""
    first = stream.readline()
    if first != header + b'\n':
        raise Refused(f'{label}: unexpected header')
    digest = hashlib.sha256(first)
    width = header.count(b'\t') + 1
    for n, raw in enumerate(stream, 2):
        digest.update(raw)
        if not raw.endswith(b'\n') or b'\r' in raw:
            raise Refused(f'{label}:{n}: expected LF')
        row = raw[:-1].split(b'\t')
        if len(row) != width:
            raise Refused(f'{label}:{n}: expected {width} fields')
        yield n, raw, row
    hashes[label] = digest.hexdigest()
    if label in pins and hashes[label] != pins[label]:
        raise Refused(f'{label}: SHA-256 mismatch ({hashes[label]})')


def num(field, pattern, where):
    if not pattern.fullmatch(field):
        raise Refused(f'{where}: malformed number {field!r}')
    return int(field, 10 if pattern is DEC else 16)


def proposals(confidence, proposed, hashes, pins):
    anchors = {}
    for n, _, row in table(confidence, 'confidence', SOURCE, hashes, pins):
        if row[0] != b'2-repeated-store':
            continue
        where = f'confidence:{n}'
        key, cell, lo, hi, source, owner = (num(row[i], VA, where) for i in (1, 2, 3, 4, 6, 7))
        if (key in anchors or (cell | lo | hi) % 4 or not lo <= cell < hi or
                num(row[5], DEC, where) < 2 or num(row[8], DEC, where) < 2 or row[9:] != [b'0', b'']):
            raise Refused(f'{where}: invalid or ambiguous repeated-store row')
        anchors[key] = (cell, lo, hi, source, owner)
    bounds, stores = {}, {}
    last_end = 0
    for n, _, row in table(proposed, 'proposed', PROPOSED, hashes, pins):
        key, end, cell, lo, hi = (num(x, VA, f'proposed:{n}') for x in row)
        if key < last_end or key >= end:
            raise Refused(f'proposed:{n}: unsorted, duplicate, overlapping or empty extent')
        if key not in anchors or anchors[key][:3] != (cell, lo, hi):
            raise Refused(f'proposed:{n}: no exact W13 tier-2 tuple')
        source, owner = anchors[key][3:]
        if stores.setdefault(source, owner) != owner:
            raise Refused(f'proposed:{n}: conflicting store owners')
        bounds[key] = last_end = end
    return bounds, stores


def body(row, key, where):
    _, name, thunk, source, size, ranges = row
    if (thunk not in (b'0', b'1') or not name.strip() or not source.strip() or
            not name.decode('utf-8').isprintable() or not source.decode('utf-8').isprintable()):
        raise Refused(f'{where}: invalid function metadata')
    spans = []
    for item in ranges.split(b';'):
        a, _, b = item.partition(b'-')
        lo, hi = num(a, HEX, where), num(b, HEX, where) + 1
        if hi <= lo or (spans and lo < spans[-1][1]):
            raise Refused(f'{where}: reversed, overlapping or unsorted ranges')
        spans.append((lo, hi, key))
    if not any(lo <= key < hi for lo, hi, _ in spans):
        raise Refused(f'{where}: entry outside body')
    if sum(hi - lo for lo, hi, _ in spans) != num(size, DEC, where):
        raise Refused(f'{where}: incorrect body byte count')
    return spans


def maps(old, baseline, new, bounds, stores, hashes, pins):
    prior, spans, thunks = {}, [], set()
    for n, raw, row in table(old, 'old', FUNCTIONS, hashes, pins):
        key = num(row[0], HEX, f'old:{n}')
        if key in prior or key in bounds:
            raise Refused(f'old:{n}: duplicate or proposed prior entry')
        spans.extend(body(row, key, f'old:{n}'))
        prior[key] = raw
        if row[2] == b'1':
            thunks.add(key)
    if any(owner not in prior or owner in thunks for owner in stores.values()):
        raise Refused('store witness lacks prior non-thunk owner')
    counts = {}
    expected = iter(prior.values())
    for n, raw, row in table(baseline, 'baseline_functions', GENERATED, hashes, pins):
        key = num(row[0], HEX, f'baseline_functions:{n}')
        if next(expected, None) != raw.rsplit(b'\t', 3)[0] + b'\n':
            raise Refused(f'baseline_functions:{n}: changed, extra or reordered prior row')
        counts[key] = [num(x, DEC, f'baseline_functions:{n}') for x in row[6:]]
    if next(expected, None) is not None:
        raise Refused('baseline_functions: missing prior row')
    added = set()
    expected = iter(prior.values())
    for n, raw, row in table(new, 'new', FUNCTIONS, hashes, pins):
        key = num(row[0], HEX, f'new:{n}')
        if key in counts:
            if raw != next(expected, None):
                raise Refused(f'new:{n}: changed, reordered or duplicate prior row {key:#x}')
        elif key in added or key not in bounds:
            raise Refused(f'new:{n}: duplicate or unproposed new owner {key:#x}')
        else:
            if (row[2] != b'0' or row[0] != b'%08x' % key or
                    row[5] != b'%08x-%08x' % (key, bounds[key]-1)):
                raise Refused(f'new:{n}: expected non-thunk single exact extent for {key:#x}')
            body(row, key, f'new:{n}')
            added.add(key)
    if next(expected, None) is not None:
        raise Refused('new: missing prior row')
    spans.extend((key, hi, key) for key, hi in bounds.items())
    spans.sort()
    for i in range(1, len(spans)):
        if spans[i][0] < spans[i-1][1]:
            raise Refused(f'overlapping prior/proposed bodies at {spans[i][0]:#x}')
    return counts, spans, added, len(thunks)


def leaf_edges(va, end, form, kind, target, reason):
    if not reason:
        if kind == b'ret' and form == b'RET' and not target and end - va in (1, 3):
            return ()
        if kind == b'native' and not target and form and not form.startswith(NON_NATIVE):
            return (end,)
        if kind == b'branch' and form in BRANCH and VA.fullmatch(target):
            dest = int(target, 16)
            return (dest,) if form == b'JMP' else (dest, end)
    raise Refused(f'leaf {va:#x}: not a native, direct branch or plain RET')


def check_graph(key, edges):
    """Only whole local starts; every listed node reached, no cycle or fall-off."""
    indegree = dict.fromkeys(edges, 0)
    for va, targets in edges.items():
        for dest in targets:
            if dest not in edges:
                raise Refused(f'leaf {key:#x}: exterior or non-start target {va:#x} -> {dest:#x}')
            indegree[dest] += 1
    pending = [key] if not indegree[key] else []
    seen = 0
    while pending:
        seen += 1
        for dest in edges[pending.pop()]:
            indegree[dest] -= 1
            if not indegree[dest]:
                pending.append(dest)
    if seen != len(edges):
        raise Refused(f'leaf {key:#x}: cycle or unreachable rows')


def verify(old, baseline_functions, sites, confidence, proposed, new, *, pins, layout_sha, sealed=None):
    hashes = {}
    bounds, stores = proposals(confidence, proposed, hashes, pins)
    counts, spans, added, thunks = maps(old, baseline_functions, new, bounds, stores, hashes, pins)
    missing = counts.keys() | bounds.keys()
    entries = list(bounds)
    i = last_end = site_count = added_bytes = 0
    cursor = spans[0][0] if spans else None
    kinds, edges = Counter(), {}
    layout, delta = hashlib.sha256(HEADER), hashlib.sha256(HEADER)
    # Successors may change effects elsewhere, never inside a proposed body.
    if sealed is not None:
        reference, reference_sha = sealed
        original = hashlib.sha256(reference.readline())
    for n, raw, row in table(sites, 'sites', SITES, hashes, pins):
        if sealed is not None:
            original_row = reference.readline()
            original.update(original_row)
            if original_row != raw:
                before = original_row[:-1].split(b'\t')
                if len(before) != 8 or row[:5] != before[:5] or row[6] != before[6]:
                    raise Refused(f'sites:{n}: successor changed fixed listing fields')
        addr, width, ops, raw_owner, form, kind, target, reason = row
        va, size = int(addr, 16), int(width)
        end = va + size
        if not 1 <= size <= 15 or va < last_end or end > 1 << 32 or not DEC.fullmatch(ops):
            raise Refused(f'sites:{n}: invalid or unsorted instruction')
        last_end = end
        site_count += 1
        missing.discard(va)
        layout.update(b'%s\t%s\t%s\n' % (addr, width, raw_owner))
        if va in stores and (raw_owner != b'%#x' % stores.pop(va) or form != b'MOV' or kind != b'native' or target or reason):
            raise Refused(f'sites:{n}: store witness not a prior native MOV at {va:#x}')
        if target and entries:
            dest = num(target, VA, f'sites:{n}')
            j = bisect_right(entries, dest) - 1
            if j >= 0 and dest < bounds[entries[j]] and not entries[j] <= va < bounds[entries[j]]:
                raise Refused(f'sites:{n}: exterior arrival {va:#x} -> {dest:#x}')
        if end in bounds and not (kind == b'ret' or (kind == b'branch' and form == b'JMP')):
            raise Refused(f'sites:{n}: possible fallthrough into {end:#x}')
        if i == len(spans) or end <= spans[i][0]:
            if raw_owner:
                raise Refused(f'sites:{n}: owner outside prior ranges')
            continue
        lo, hi, key = spans[i]
        if va != cursor or end > hi:
            raise Refused(f'owner {key:#x}: gap or partial instruction at {cursor:#x}')
        if key in bounds:
            if raw_owner:
                raise Refused(f'leaf {key:#x}: already owned at {va:#x}')
            if sealed is not None and original_row != raw:
                raise Refused(f'leaf {key:#x}: successor drift at {va:#x}')
            edges[va] = leaf_edges(va, end, form, kind, target, reason)
            if end == hi:
                if kind != b'ret':
                    raise Refused(f'leaf {key:#x}: last row not RET')
                check_graph(key, edges)
                edges.clear()
            if key in added:
                delta.update(b'%#x\t%d\t%#x\n' % (va, size, key))
                added_bytes += size
                kinds[kind.decode('ascii')] += 1
        else:
            if not raw_owner or int(raw_owner, 16) != key:
                raise Refused(f'prior {key:#x}: owner differs at {va:#x}')
            rest = counts[key]
            rest[0] -= 1
            rest[1] -= int(ops)
            rest[2] -= kind == b'stop'
        cursor = end
        if end == hi:
            i += 1
            cursor = spans[i][0] if i < len(spans) else None
    if sealed is not None and (reference.read(1) or original.hexdigest() != reference_sha):
        raise Refused('reference W23 sites digest/length')
    if i != len(spans) or missing or stores:
        raise Refused('unlisted body byte, owner entry or store witness')
    for key, rest in counts.items():
        if any(rest):
            raise Refused(f'prior {key:#x}: generated instruction/op/stop count drift')
    if layout.hexdigest() != layout_sha:
        raise Refused('sites: different W23 instruction/owner layout')
    return {'status': 'PASS_OWNER_METADATA_ONLY', 'authorization': 'none', 'sha256': hashes,
            'baseline_layout_sha256': layout_sha, 'old_owners': len(counts), 'old_thunks': thunks,
            'listed_sites': site_count, 'proposed_entries': len(bounds), 'added_owners': len(added),
            'added_entries': [hex(k) for k in entries if k in added],
            'added_bounds_exclusive': {hex(k): hex(bounds[k]) for k in entries if k in added},
            'skipped_entries': [hex(k) for k in entries if k not in added],
            'added_sites': sum(kinds.values()), 'added_body_bytes': added_bytes,
            'added_baseline_kinds': dict(kinds), 'added_baseline_stop_classes': {},
            'expected_owner_delta_sha256': delta.hexdigest()}


def digest(value):
    if not re.fullmatch(r'[0-9a-f]{64}', value):
        raise argparse.ArgumentTypeError('expected lowercase SHA-256 hex digest')
    return value


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--owners', type=Path, required=True, help='candidate export/functions.tsv')
    p.add_argument('--proposed', type=Path, required=True, help='full reviewed manifest, not a filtered subset')
    p.add_argument('--proposal-sha256', type=digest, required=True)
    p.add_argument('--baseline', type=Path, help='approved successor generated directory; default W23')
    p.add_argument('--baseline-sha', type=digest, help='approved successor sites.tsv digest')
    args = p.parse_args()
    if (args.baseline is None) != (args.baseline_sha is None):
        p.error('--baseline and --baseline-sha must be supplied together')
    base = args.baseline or BASE
    pins = dict(old=W22, confidence=W13, sites=args.baseline_sha or W23, proposed=args.proposal_sha256)
    if pins['sites'] == W23:
        pins['baseline_functions'] = W23_FUNCTIONS
    try:
        with ExitStack() as stack:
            def opened(path):
                return stack.enter_context(path.open('rb'))
            out = verify(opened(OLD), opened(base/'functions.tsv'), opened(base/'sites.tsv'),
                         opened(CONFIDENCE), opened(args.proposed), opened(args.owners),
                         pins=pins, layout_sha=LAYOUT,
                         sealed=(opened(BASE/'sites.tsv'), W23) if pins['sites'] != W23 else None)
    except (ValueError, OSError) as exc:
        print(f'REFUSED: {exc}', file=sys.stderr)
        return 1
    print(json.dumps(out, sort_keys=True))
    return 0


if __name__ == '__main__':
    sys.exit(main())
