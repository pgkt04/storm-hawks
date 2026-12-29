"""Read-only W13 ownership gate. No PE, instruction semantics, or runtime grants."""
import argparse
from collections import Counter
from contextlib import ExitStack
import hashlib
import json
from pathlib import Path
import re
import sys

W6_SHA = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
W10_SHA = '32451a8d864a04ca1f88928e0bc534ee89a7d9a5da7791c8e951fba9cc0f3547'
FUNCTIONS = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
SITES = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
PROPOSED = b'entry\tcell\trun_start\trun_end\tknown\treason'
HEX = re.compile(rb'[0-9a-fA-F]{1,8}\Z')
VA = re.compile(rb'0x[0-9a-fA-F]{1,8}\Z')
DEC = re.compile(rb'[0-9]{1,10}\Z')
U32_END = 1 << 32


class Refused(ValueError):
    pass


def rows(stream, role, header, hashes, pins):
    """Hash exactly what is parsed, including the original line endings."""
    line = stream.readline()
    digest = hashlib.sha256(line)
    if line.rstrip(b'\r\n') != header:
        raise Refused(f'{role}: unexpected header')
    width = header.count(b'\t') + 1
    for n, line in enumerate(stream, 2):
        digest.update(line)
        fields = line.rstrip(b'\r\n').split(b'\t')
        if len(fields) != width:
            raise Refused(f'{role}:{n}: expected {width} fields')
        yield n, fields
    hashes[role] = digest.hexdigest()
    if role in pins and hashes[role] != pins[role]:
        raise Refused(f'{role}: SHA-256 mismatch ({hashes[role]})')


def number(raw, pattern, base, where):
    if not pattern.fullmatch(raw):
        raise Refused(f'{where}: malformed integer {raw!r}')
    return int(raw, base)


def bodies(stream, role, hashes, pins):
    result = {}
    for n, (entry, name, thunk, source, size, bounds) in rows(stream, role, FUNCTIONS, hashes, pins):
        where = f'{role}:{n}'
        key = number(entry, HEX, 16, where)
        if key in result or not name or not source or thunk not in (b'0', b'1'):
            raise Refused(f'{where}: duplicate entry or invalid function metadata')
        ranges = []
        for item in bounds.split(b';'):
            lo_raw, sep, hi_raw = item.partition(b'-')
            if not sep:
                raise Refused(f'{where}: malformed inclusive range')
            lo = number(lo_raw, HEX, 16, where)
            end = number(hi_raw, HEX, 16, where) + 1
            if lo >= end or (ranges and lo < ranges[-1][1]):
                raise Refused(f'{where}: reversed, overlapping or unsorted ranges')
            ranges.append((lo, end))
        if not any(lo <= key < end for lo, end in ranges):
            raise Refused(f'{where}: entry outside its body')
        if sum(end - lo for lo, end in ranges) != number(size, DEC, 10, where):
            raise Refused(f'{where}: incorrect body byte count')
        result[key] = (name, thunk, source, tuple(ranges))
    return result


def witnesses(stream, hashes, pins):
    entries, cells, runs = set(), set(), {}
    last = -1
    for n, (entry, cell, start, end, known, reason) in rows(stream, 'proposed', PROPOSED, hashes, pins):
        where = f'proposed:{n}'
        key, ptr, lo = (number(x, VA, 16, where) for x in (entry, cell, start))
        hi = U32_END if end == b'0x100000000' else number(end, VA, 16, where)
        count = number(known, DEC, 10, where)
        if key <= last or ptr in cells or not reason.strip():
            raise Refused(f'{where}: unsorted/duplicate entry, reused cell or missing reason')
        if (lo | hi | ptr) % 4 or not lo <= ptr < hi:
            raise Refused(f'{where}: witness cell/alignment outside half-open run')
        total = (hi - lo) // 4
        prev, used = runs.get((lo, hi), (count, 0))
        if prev != count or count + used + 1 > total:
            raise Refused(f'{where}: inconsistent known/proposed cell counts')
        runs[lo, hi] = count, used + 1
        cells.add(ptr)
        entries.add(key)
        last = key
    return entries


def verify(old_stream, sites_stream, proposed_stream, new_stream, *, old_sha, sites_sha, proposed_sha):
    hashes = {}
    pins = {'old': old_sha, 'sites': sites_sha, 'proposed': proposed_sha}
    old = bodies(old_stream, 'old', hashes, pins)
    proposed = witnesses(proposed_stream, hashes, pins)
    new = bodies(new_stream, 'new', hashes, pins)
    for key, row in old.items():
        if new.get(key) != row:
            raise Refused(f'old owner {key:#x}: missing or changed name, thunk, source or ranges')
    added = new.keys() - old.keys()
    if added - proposed:
        raise Refused(f'new owner {min(added - proposed):#x}: absent from reviewed proposals')
    for key in added:
        if new[key][1] != b'0':
            raise Refused(f'new owner {key:#x}: marked thunk')

    # Monotone sweep. A cursor advances ONLY by a full site inside one range;
    # no byte in a range can be skipped or double-counted. Lower islands are OK.
    spans = sorted((lo, end, key) for key, row in new.items() for lo, end in row[3])
    for i in range(1, len(spans)):
        if spans[i][0] < spans[i - 1][1]:
            raise Refused(f'overlapping owner ranges at {spans[i][0]:#x}')
    index = 0
    cursor = spans[0][0] if spans else None
    missing_roots = set(new) | proposed
    added_kinds, stop_classes = Counter(), Counter()
    # Portable join key for the separate generated-output gate; only deltas
    # from W10 enter it, in strictly ascending site order (ASCII, LF, no BOM).
    delta = hashlib.sha256(b'va\tsize\towner\n')
    added_bytes = total_sites = prev_end = 0
    for n, (addr, width, _, owner, _, kind, _, reason) in rows(sites_stream, 'sites', SITES, hashes, pins):
        if not VA.fullmatch(addr) or not DEC.fullmatch(width):
            raise Refused(f'sites:{n}: malformed start or size')
        va, size = int(addr, 16), int(width)
        end = va + size
        if not 1 <= size <= 15 or end > U32_END or va < prev_end:
            raise Refused(f'sites:{n}: invalid, overlapping or unsorted instruction')
        prev_end = end
        total_sites += 1
        missing_roots.discard(va)
        if va in proposed and owner:
            raise Refused(f'proposal {va:#x}: not a W10 blank-owner start')
        if index < len(spans):
            lo, hi, key = spans[index]
            if va >= hi:
                raise Refused(f'owner {key:#x}: unlisted byte at {cursor:#x}')
            if end > lo:
                if va != cursor or end > hi:
                    raise Refused(f'owner {key:#x}: gap or partial instruction at {cursor:#x}')
                if key in added:
                    if owner:
                        raise Refused(f'owner {key:#x}: W10 already owns site {va:#x}')
                    added_bytes += size
                    delta.update(b'%#x\t%d\t%#x\n' % (va, size, key))
                    added_kinds[kind.decode('ascii')] += 1
                    if kind == b'stop':
                        stop_classes[reason.partition(b':')[0].decode('ascii')] += 1
                elif not VA.fullmatch(owner) or int(owner, 16) != key:
                    raise Refused(f'old owner {key:#x}: W10 owner disagrees at {va:#x}')
                cursor = end
                if end == hi:
                    index += 1
                    cursor = spans[index][0] if index < len(spans) else None
                continue
        if owner:
            raise Refused(f'sites:{n}: W10 claims {va:#x} outside supplied old bodies')
    if index != len(spans):
        raise Refused(f'owner {spans[index][2]:#x}: unlisted byte at {cursor:#x}')
    if missing_roots:
        raise Refused(f'entry {min(missing_roots):#x}: not a listed instruction start')

    return {'status': 'PASS_OWNER_METADATA_ONLY', 'authorization': 'none', 'sha256': hashes,
            'old_owners': len(old), 'old_thunks': sum(row[1] == b'1' for row in old.values()),
            'proposed_entries': len(proposed), 'added_owners': len(added),
            'added_entries': [hex(k) for k in sorted(added)],
            'skipped_entries': [hex(k) for k in sorted(proposed - added)],
            'listed_sites': total_sites, 'added_body_bytes': added_bytes,
            'expected_owner_delta_sha256': delta.hexdigest(),
            'added_sites': sum(added_kinds.values()), 'added_w10_kinds': dict(added_kinds),
            'added_w10_stop_classes': dict(stop_classes)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('old', 'sites', 'proposed', 'new'):
        parser.add_argument(name, type=Path)
    parser.add_argument('--proposed-sha256', required=True, help='digest independently approved after witness review')
    args = parser.parse_args()
    if not re.fullmatch(r'[0-9a-fA-F]{64}', args.proposed_sha256):
        parser.error('--proposed-sha256 must be a SHA-256 hex digest')
    try:
        with ExitStack() as stack:
            streams = [stack.enter_context(p.open('rb')) for p in (args.old, args.sites, args.proposed, args.new)]
            receipt = verify(*streams, old_sha=W6_SHA, sites_sha=W10_SHA, proposed_sha=args.proposed_sha256.lower())
    except (OSError, ValueError) as exc:
        print(f'REFUSED: {exc}', file=sys.stderr)
        return 1
    print(json.dumps(receipt, sort_keys=True))
    return 0


if __name__ == '__main__':
    sys.exit(main())
