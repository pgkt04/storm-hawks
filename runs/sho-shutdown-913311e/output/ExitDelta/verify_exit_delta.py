"""Check a W13-approved -> shutdown export delta against W14. No runtime grants."""
import argparse
from collections import Counter
from contextlib import ExitStack
import hashlib
import json
from pathlib import Path
import re
import sys

W13_SHA = 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'
W14_SHA = '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a'
W12_SHA = '7fbd825aa980f7b4f53d5a196978f73b2e29d123b052143bd92cffa2cd517aa2'
REG_PATH = Path('runs/sho-effects-913311e/output/CtorProof/registrations.tsv')
REG = (b'index\tslot\troot\tpush\targument\tintervening_stores\tregistration_call\tencoded_resume\t'
       b'resume_op\timmediate_cleanup_bytes\targument_last_va\targument_last_class\tother_owner')
FUNCTIONS = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
SITES = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
PROPOSED = b'entry\troot\tpush\tregistration_call\tend_exclusive\treason'
LOWER_VA = re.compile(rb'0x[1-9a-f][0-9a-f]{0,7}')
REASON = re.compile(rb'[a-zA-Z_][a-zA-Z_0-9]*')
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
    if line not in (header + b'\n', header + b'\r\n'):
        raise Refused(f'{role}: unexpected header')
    width = header.count(b'\t') + 1
    for n, line in enumerate(stream, 2):
        digest.update(line)
        if not line.endswith(b'\n'):
            raise Refused(f'{role}:{n}: missing final newline')
        fields = line.removesuffix(b'\n').removesuffix(b'\r').split(b'\t')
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
        if (key in result or not name.strip() or not source.strip() or thunk not in (b'0', b'1')
                or not name.decode('utf-8').isprintable() or not source.decode('utf-8').isprintable()):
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


def witnesses(stream, registrations, hashes, pins):
    orphan = set()
    for n, row in rows(registrations, 'registrations', REG, hashes, pins):
        if row[11] == b'orphan-entry':
            orphan.add(tuple(number(row[i], VA, 16, f'registrations:{n}') for i in (4, 2, 3, 6)))
    bounds, evidence = {}, {}
    last_end = 0
    for n, (*addresses, reason) in rows(stream, 'proposed', PROPOSED, hashes, pins):
        where = f'proposed:{n}'
        entry, root, push, call, end = (number(a, LOWER_VA, 16, where) for a in addresses)
        if entry < last_end or end <= entry or not REASON.fullmatch(reason):
            raise Refused(f'{where}: unsorted, overlapping, invalid extent or invalid reason')
        if (entry, root, push, call) not in orphan:
            raise Refused(f'{where}: missing W12 orphan witness')
        for site in (push, call):
            if site in evidence:
                raise Refused(f'{where}: reused witness site')
            evidence[site] = root
        bounds[entry] = end
        last_end = end
    return bounds, evidence


def verify(old_stream, sites_stream, proposed_stream, new_stream, registrations, *, proposed_sha,
           old_sha=W13_SHA, sites_sha=W14_SHA, registrations_sha=W12_SHA):
    hashes = {}
    pins = {'old': old_sha, 'sites': sites_sha, 'proposed': proposed_sha, 'registrations': registrations_sha}
    old = bodies(old_stream, 'old', hashes, pins)
    proposed, evidence = witnesses(proposed_stream, registrations, hashes, pins)
    new = bodies(new_stream, 'new', hashes, pins)
    for key, row in old.items():
        if new.get(key) != row:
            raise Refused(f'old owner {key:#x}: missing or changed name, thunk, source or ranges')
    added = new.keys() - old.keys()
    unexpected = added - proposed.keys()
    if unexpected:
        raise Refused(f'new owner {min(unexpected):#x}: absent from reviewed proposals')
    for key in added:
        if new[key][1] != b'0':
            raise Refused(f'new owner {key:#x}: marked thunk')

        if new[key][3] != ((key, proposed[key]),):
            raise Refused(f'new owner {key:#x}: expected exactly [{key:#x}, {proposed[key]:#x})')

    # Sweep even skipped proposals. Advance only by whole sites: no byte can
    # be skipped or double-counted. Prior owners may have lower islands.
    spans = [(lo, end, key) for key, row in old.items() for lo, end in row[3]]
    spans.extend((key, end, key) for key, end in proposed.items())
    spans.sort()
    for i in range(1, len(spans)):
        if spans[i][0] < spans[i - 1][1]:
            raise Refused(f'overlapping owner ranges at {spans[i][0]:#x}')
    index = 0
    cursor = spans[0][0] if spans else None
    missing_roots = old.keys() | proposed.keys()
    added_kinds, stop_classes = Counter(), Counter()
    # Portable join key for the separate generated-output gate; only deltas
    # from W14 enter it, in strictly ascending site order (ASCII, LF, no BOM).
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
        if va in evidence:
            root = evidence.pop(va)
            if root not in old or not VA.fullmatch(owner) or int(owner, 16) != root:
                raise Refused(f'sites:{n}: registration witness not owned by root {root:#x}')
        if index < len(spans):
            lo, hi, key = spans[index]
            if va >= hi:
                raise Refused(f'owner {key:#x}: unlisted byte at {cursor:#x}')
            if end > lo:
                if va != cursor or end > hi:
                    raise Refused(f'owner {key:#x}: gap or partial instruction at {cursor:#x}')
                if key in proposed:
                    if owner:
                        raise Refused(f'owner {key:#x}: W14 already owns site {va:#x}')
                elif not VA.fullmatch(owner) or int(owner, 16) != key:
                    raise Refused(f'old owner {key:#x}: W14 owner disagrees at {va:#x}')
                if key in added:
                    added_bytes += size
                    delta.update(b'%#x\t%d\t%#x\n' % (va, size, key))
                    added_kinds[kind.decode('ascii')] += 1
                    if kind == b'stop':
                        stop_classes[reason.partition(b':')[0].decode('ascii')] += 1
                cursor = end
                if end == hi:
                    index += 1
                    cursor = spans[index][0] if index < len(spans) else None
                continue
        if owner:
            raise Refused(f'sites:{n}: W14 claims {va:#x} outside supplied old bodies')
    if evidence:
        raise Refused(f'registration site {min(evidence):#x}: not a listed instruction start')
    if index != len(spans):
        raise Refused(f'owner {spans[index][2]:#x}: unlisted byte at {cursor:#x}')
    if missing_roots:
        raise Refused(f'entry {min(missing_roots):#x}: not a listed instruction start')

    return {'status': 'PASS_OWNER_METADATA_ONLY', 'authorization': 'none', 'sha256': hashes,
            'old_owners': len(old), 'old_thunks': sum(row[1] == b'1' for row in old.values()),
            'proposed_entries': len(proposed), 'added_owners': len(added),
            'added_entries': [hex(k) for k in sorted(added)],
            'added_bounds_exclusive': {hex(k): hex(proposed[k]) for k in sorted(added)},
            'skipped_entries': [hex(k) for k in sorted(proposed.keys() - added)],
            'listed_sites': total_sites, 'added_body_bytes': added_bytes,
            'expected_owner_delta_sha256': delta.hexdigest(),
            'added_sites': sum(added_kinds.values()), 'added_w14_kinds': dict(added_kinds),
            'added_w14_stop_classes': dict(stop_classes)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('old', 'sites', 'proposed', 'new'):
        parser.add_argument(name, type=Path)
    parser.add_argument('--proposed-sha256', required=True, help='digest independently approved after witness review')
    parser.add_argument('--registrations', type=Path, default=REG_PATH)
    args = parser.parse_args()
    if not re.fullmatch(r'[0-9a-fA-F]{64}', args.proposed_sha256):
        parser.error('--proposed-sha256 must be a SHA-256 hex digest')
    try:
        with ExitStack() as stack:
            paths = args.old, args.sites, args.proposed, args.new, args.registrations
            streams = [stack.enter_context(p.open('rb')) for p in paths]
            receipt = verify(*streams, proposed_sha=args.proposed_sha256.lower())
    except (OSError, ValueError) as exc:
        print(f'REFUSED: {exc}', file=sys.stderr)
        return 1
    print(json.dumps(receipt, sort_keys=True))
    return 0


if __name__ == '__main__':
    sys.exit(main())
