"""Verify a proposed W22 owner-map delta as static metadata. Grants no runtime authority."""
import argparse
from collections import Counter
from contextlib import ExitStack
import hashlib
import json
from pathlib import Path
import re
import sys

W17 = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
W20 = '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7'
LAYOUT = 'af35c9a983f55519ae2cfa4eaad50f94ad2fd9c78b0c6ee70eb993f705e3ba43'
W1_DIR = Path('runs/sho-wave1-913311e/output/EngineTypes')
W1 = {'members': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
      'protocols': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
      'types': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
      'slots': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5'}
FUNCTIONS = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
SITES = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
PROPOSED = b'entry\tend_exclusive\trole\twitness\towner'
DELTA_HEADER = b'va\tsize\towner\n'
HEX = re.compile(rb'[0-9a-fA-F]{1,8}')
VA = re.compile(rb'0x[0-9a-fA-F]{1,8}')
CANON = re.compile(rb'0x[1-9a-f][0-9a-f]{0,7}')
DEC = re.compile(rb'[0-9]{1,10}')


class Refused(ValueError):
    pass


def record(label, digest, hashes, pins):
    hashes[label] = value = digest.hexdigest()
    if label in pins and value != pins[label]:
        raise Refused(f'{label}: SHA-256 mismatch ({value})')


def lines(f, label, hashes, pins, *, lf_only=False):
    """Digest the actual bytes in this pass, not a reopened path or normalized TSV."""
    h = hashlib.sha256()
    for n, line in enumerate(f, 1):
        h.update(line)
        if not line.endswith(b'\n') or (lf_only and b'\r' in line):
            raise Refused(f'{label}:{n}: invalid line ending')
        yield n, line[:-2] if line.endswith(b'\r\n') else line[:-1]
    record(label, h, hashes, pins)


def table(f, label, header, hashes, pins, *, columns=(), lf_only=False):
    it = lines(f, label, hashes, pins, lf_only=lf_only)
    _, raw = next(it, (0, b''))
    if not raw or (header is not None and raw != header):
        raise Refused(f'{label}: unexpected header')
    names = raw.split(b'\t')
    if len(set(names)) != len(names) or not set(columns).issubset(names):
        raise Refused(f'{label}: missing or duplicate columns')
    keep = [names.index(field) for field in columns]
    width = len(names)
    for n, raw in it:
        fields = raw.split(b'\t')
        if len(fields) != width:
            raise Refused(f'{label}:{n}: expected {width} fields')
        yield n, raw, [fields[i] for i in keep] if columns else fields


def num(raw, pattern, base, where):
    if not pattern.fullmatch(raw):
        raise Refused(f'{where}: malformed number {raw!r}')
    return int(raw, base)


def source_identities(files, hashes, pins):
    # None of the many other VA/offset/method fields is a source of entries.
    source = set()
    cols = b'writer_va getter_va getter_literal_va setter_va setter_literal_va'.split()
    for n, _, row in table(files['members'], 'members', None, hashes, pins, columns=cols):
        owner, get, gw, put, pw = (num(v, VA, 16, f'members:{n}') for v in row)
        source.add((get, b'getter', gw, owner))
        source.add((put, b'setter', pw, owner))
    cols = b'target_va cell_va type_va'.split()
    for n, _, row in table(files['protocols'], 'protocols', None, hashes, pins, columns=cols):
        entry, witness, owner = (num(v, VA, 16, f'protocols:{n}') for v in row)
        source.add((entry, b'protocol', witness, owner))
    # Seal the rest of the W1 input bundle without treating either table as roots.
    for label in ('types', 'slots'):
        record(label, hashlib.file_digest(files[label], 'sha256'), hashes, pins)
    return source


def proposals(f, source, hashes, pins):
    bounds, witnesses = {}, {}
    last_end = 0
    for n, _, (key, hi, role, witness, owner) in table(f, 'proposed', PROPOSED, hashes, pins, lf_only=True):
        key, hi, witness, owner = (num(v, CANON, 16, f'proposed:{n}') for v in (key, hi, witness, owner))
        if key < last_end or key >= hi:
            raise Refused(f'proposed:{n}: unsorted, duplicate, overlapping or empty extent')
        if (key, role, witness, owner) not in source:
            raise Refused(f'proposed:{n}: no exact W1 entry/role/witness/owner tuple')
        if role != b'protocol':
            if witness in witnesses:
                raise Refused(f'proposed:{n}: reused property literal site')
            witnesses[witness] = owner
        bounds[key] = last_end = hi
    return bounds, witnesses


def body(row, key, where):
    _, name, thunk, source, size, bounds = row
    if (not name.strip() or not source.strip() or thunk not in (b'0', b'1') or
            not name.decode('utf-8').isprintable() or not source.decode('utf-8').isprintable()):
        raise Refused(f'{where}: invalid function metadata')
    spans = []
    for item in bounds.split(b';'):
        start, _, last = item.partition(b'-')
        lo = num(start, HEX, 16, where)
        hi = num(last, HEX, 16, where) + 1
        if hi <= lo or (spans and lo < spans[-1][1]):
            raise Refused(f'{where}: reversed, overlapping or unsorted body ranges')
        spans.append((lo, hi, key))
    if not any(lo <= key < hi for lo, hi, _ in spans):
        raise Refused(f'{where}: entry outside body')
    if sum(hi - lo for lo, hi, _ in spans) != num(size, DEC, 10, where):
        raise Refused(f'{where}: incorrect body byte count')
    return spans


def maps(old_file, new_file, bounds, hashes, pins):
    old, spans = {}, []
    thunks = 0
    for n, raw, row in table(old_file, 'old', FUNCTIONS, hashes, pins):
        where = f'old:{n}'
        key = num(row[0], HEX, 16, where)
        if key in old:
            raise Refused(f'{where}: duplicate owner')
        spans.extend(body(row, key, where))
        old[key] = raw
        thunks += row[2] == b'1'
    if old.keys() & bounds.keys():
        raise Refused('proposed entry already in prior owner map')
    remaining, added = set(old), set()
    for n, raw, row in table(new_file, 'new', FUNCTIONS, hashes, pins):
        where = f'new:{n}'
        key = num(row[0], HEX, 16, where)
        if key in old:
            if raw != old[key] or key not in remaining:
                raise Refused(f'{where}: changed or duplicate prior owner {key:#x}')
            remaining.remove(key)
        else:
            if key in added or key not in bounds:
                raise Refused(f'{where}: duplicate or unproposed new entry {key:#x}')
            if row[2] != b'0' or body(row, key, where) != [(key, bounds[key], key)]:
                raise Refused(f'{where}: expected non-thunk exact single proposed range for {key:#x}')
            added.add(key)
    if remaining:
        raise Refused(f'missing prior owner {min(remaining):#x}')
    spans.extend((key, hi, key) for key, hi in bounds.items())
    spans.sort()
    for i in range(1, len(spans)):
        if spans[i][0] < spans[i-1][1]:
            raise Refused(f'overlapping prior/proposed ranges at {spans[i][0]:#x}')
    return old.keys() | bounds.keys(), spans, added, len(old), thunks


def _verify(old, sites, proposed, new, sources, *, pins, layout_sha):
    hashes = {}
    bounds, witnesses = proposals(proposed, source_identities(sources, hashes, pins), hashes, pins)
    missing, spans, added, old_count, thunks = maps(old, new, bounds, hashes, pins)
    i = prev_end = site_count = added_bytes = 0
    cursor = spans[0][0] if spans else None
    kinds, stops = Counter(), Counter()
    delta = hashlib.sha256(DELTA_HEADER)
    # W20's full pin already seals its layout. A successor baseline must also
    # prove the *same complete* W20 listing, including ownerless starts/widths.
    layout = None if pins['sites'] == W20 else hashlib.sha256(DELTA_HEADER)
    for n, _, (addr, width, _, raw_owner, _, kind, _, reason) in table(sites, 'sites', SITES, hashes, pins):
        if not VA.fullmatch(addr) or not DEC.fullmatch(width) or (raw_owner and not VA.fullmatch(raw_owner)):
            raise Refused(f'sites:{n}: invalid address, width or owner')
        va, size = int(addr, 16), int(width)
        owner = int(raw_owner, 16) if raw_owner else None
        end = va + size
        if not 1 <= size <= 15 or end > 1 << 32 or va < prev_end:
            raise Refused(f'sites:{n}: invalid, overlapping or unsorted instruction')
        prev_end = end
        missing.discard(va)
        site_count += 1
        if layout is not None:
            layout.update(b'%#x\t%d\t%s\n' % (va, size, b'' if owner is None else b'%#x' % owner))
        if va in witnesses and owner != witnesses.pop(va):
            raise Refused(f'sites:{n}: property literal not owned by W1 writer')
        if i < len(spans):
            lo, hi, key = spans[i]
            if va >= hi:
                raise Refused(f'owner {key:#x}: unlisted byte at {cursor:#x}')
            if end > lo:
                if va != cursor or end > hi:
                    raise Refused(f'owner {key:#x}: gap or partial instruction at {cursor:#x}')
                if key in bounds:
                    if owner is not None:
                        raise Refused(f'proposed {key:#x}: baseline already owns {va:#x}')
                elif owner != key:
                    raise Refused(f'prior {key:#x}: baseline owner differs at {va:#x}')
                if key in added:
                    delta.update(b'%#x\t%d\t%#x\n' % (va, size, key))
                    kinds[kind.decode('ascii')] += 1
                    if kind == b'stop':
                        stops[reason.partition(b':')[0].decode('ascii')] += 1
                    added_bytes += size
                cursor = end
                if end == hi:
                    i += 1
                    cursor = spans[i][0] if i < len(spans) else None
                continue
        if owner is not None:
            raise Refused(f'sites:{n}: claimed owner outside W17 ranges')
    if i != len(spans):
        raise Refused(f'owner {spans[i][2]:#x}: unlisted byte at {cursor:#x}')
    if missing:
        raise Refused(f'entry {min(missing):#x}: not a listed instruction start')
    if witnesses:
        raise Refused(f'property literal {min(witnesses):#x}: not a listed instruction start')
    if layout is not None and layout.hexdigest() != layout_sha:
        raise Refused('sites: different W20 instruction/owner layout')
    return {'status': 'PASS_OWNER_METADATA_ONLY', 'authorization': 'none', 'sha256': hashes,
            'baseline_layout_sha256': layout_sha, 'old_owners': old_count, 'old_thunks': thunks,
            'listed_sites': site_count, 'proposed_entries': len(bounds), 'added_owners': len(added),
            'added_entries': [hex(k) for k in sorted(added)],
            'added_bounds_exclusive': {hex(k): hex(bounds[k]) for k in sorted(added)},
            'skipped_entries': [hex(k) for k in sorted(bounds.keys() - added)],
            'added_sites': sum(kinds.values()), 'added_body_bytes': added_bytes,
            'added_baseline_kinds': dict(kinds), 'added_baseline_stop_classes': dict(stops),
            'expected_owner_delta_sha256': delta.hexdigest()}


def digest(value):
    if not re.fullmatch(r'[a-fA-F0-9]{64}', value):
        raise argparse.ArgumentTypeError('expected SHA-256 hex digest')
    return value.lower()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ('old', 'sites', 'proposed', 'new'):
        p.add_argument(name, type=Path)
    p.add_argument('--engine-types', type=Path, default=W1_DIR, help='pinned W1 EngineTypes bundle')
    p.add_argument('--proposed-sha256', type=digest, required=True, help='independently reviewed manifest pin')
    p.add_argument('--sites-sha256', type=digest, default=W20,
                   help='independently approved immutable sites baseline; W20 by default; identical layout required')
    args = p.parse_args()
    try:
        with ExitStack() as stack:
            def opened(path):
                return stack.enter_context(path.open('rb'))
            sources = {k: opened(args.engine_types / (k + '.tsv')) for k in W1}
            out = _verify(opened(args.old), opened(args.sites), opened(args.proposed), opened(args.new), sources,
                          pins={**W1, 'old': W17, 'sites': args.sites_sha256, 'proposed': args.proposed_sha256},
                          layout_sha=LAYOUT)
    except (OSError, ValueError) as exc:
        print(f'REFUSED: {exc}', file=sys.stderr)
        return 1
    print(json.dumps(out, sort_keys=True))
    return 0


if __name__ == '__main__':
    sys.exit(main())
