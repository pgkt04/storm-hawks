"""Cold read-only W39 location proof; neither a loader nor a callable index."""
import argparse
from collections import Counter
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import struct

W37 = Path('runs/sho-thread-values-913311e/generated')
W22 = Path('runs/sho-script-owners-913311e/export')
W1 = Path('runs/sho-wave1-913311e/output')
INDEX = '1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'
MANIFEST = 'ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
SITES = '8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
TABLES = {
    'exports': ('BindingIndex/bindings_ext.tsv', 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'),
    'members': ('EngineTypes/members.tsv', 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'),
    'protocols': ('EngineTypes/protocols.tsv', 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c'),
    'slots': ('EngineTypes/slots.tsv', '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5'),
}
LABEL_HEADER = 'source\tline\tscope\tname\trole\ttarget\twitness\n'
LOCATION_HEADER = 'target\tstatus\towner\tband\tline\n'


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(raw):
    return sha256(raw).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    require(digest(raw) == expected, f'unsealed bytes: {path}')
    return raw


def bounds(root):
    image = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    pe, = struct.unpack_from('<I', image, 60)
    optional_size, = struct.unpack_from('<H', image, pe + 20)
    base, = struct.unpack_from('<I', image, pe + 24 + 28)
    name, size, rva = struct.unpack_from('<8sII', image, pe + 24 + optional_size)
    require(name.rstrip(b'\x00') == b'.text', 'unexpected first section')
    return base + rva, base + rva + size


def labels(root):
    # A projection of the pinned tables, not a replacement for the producer PE proofs.
    for source, (name, pin) in TABLES.items():
        lines = pinned(root / W1 / name, pin).decode('ascii').splitlines()
        fields = lines[0].split('\t')
        for line, text in enumerate(lines[1:], 2):
            row = dict(zip(fields, text.split('\t'), strict=True))
            if source == 'exports':
                scope, key = row['module'], row['member']
                pairs = [(row['kind'], 'target_va', 'registration_va'), ('tp_new', 'tp_new', 'registration_va')]
            elif source == 'members':
                scope, key = row['map_anchor'], row['name']
                setter = 'setter_diagnostic' if row['setter_evidence'] == 'read_only_diagnostic' else 'setter'
                pairs = [('getter', 'getter_va', 'getter_literal_va'), ('method', 'method_va', 'methoddef_va'),
                         (setter, 'setter_va', 'setter_literal_va')]
            else:
                scope, key = row['type'], row['slot']
                pairs = [(source[:-1], 'target_va', 'cell_va')]
            for role, target, witness in sorted(pairs):
                if row[target]:
                    yield (source, str(line), scope, key, role, hex(int(row[target], 16)), hex(int(row[witness], 16)))


def target_map(records, aggregate):
    encoded = bytearray(LABEL_HEADER, 'ascii')
    types = {}
    counts = Counter()
    for row in records:
        encoded.extend(('\t'.join(row) + '\n').encode('ascii'))
        target, data = int(row[5], 16), row[4] == 'type'
        require(types.setdefault(target, data) == data, 'mixed code/type target')
        counts[target] += 1
    if aggregate is not None:
        require(aggregate == encoded, 'aggregate differs from canonical W1 projection')
    return types, counts, digest(encoded)


def seal(baseline, index_sha):
    require(index_sha == INDEX, 'not W37')
    index = json.loads(pinned(baseline.parent / 'INDEX.json', INDEX))
    integrity = index['integrity']
    require(index['input_sha256'] == IMAGE and index['export'] == W22.as_posix(), 'unexpected inputs')
    require(integrity['generated/generated.json'] == MANIFEST, 'generation seal')
    manifest = json.loads(pinned(baseline / 'generated.json', MANIFEST))
    require(manifest['inputs']['functions'] == FUNCTIONS and manifest['inputs']['client'] == IMAGE, 'generation inputs')
    files = manifest['files']
    report = 'checks/sites-index.json'
    receipt = json.loads(pinned(baseline.parent / report, integrity[report]))
    for stem, expected in [('sites', SITES), ('switches', SWITCHES)]:
        name = stem + '.tsv'
        require(receipt[stem + '_sha256'] == integrity['generated/' + name] == files[name] == expected, name)
    pinned(baseline / 'switches.tsv', SWITCHES)
    expected = {name for name in files if name.startswith('bands/')}
    actual = {path.relative_to(baseline).as_posix() for path in (baseline / 'bands').iterdir()}
    require(expected == actual and len(actual) == receipt['bands'], 'band inventory')
    require(index['program']['instructions'] == receipt['rows'], 'site count')
    return files, sorted(expected), index['program']


def owners(raw, generated):
    entries, intervals = {}, []
    for i, (a, b) in enumerate(zip(raw.splitlines(), generated.splitlines(), strict=True)):
        require(b.rsplit(b'\t', 3)[0] == a, 'W22 / W37 function mismatch')
        if not i:
            continue
        address, _, thunk, _, size, ranges = a.split(b'\t')
        owner = int(address, 16)
        require(owner not in entries and thunk in (b'0', b'1'), 'invalid entry')
        entries[owner] = thunk == b'1'
        length = 0
        found = False
        for span in ranges.split(b';'):
            lo, hi = (int(v, 16) for v in span.split(b'-'))
            require(lo <= hi, 'inverted function span')
            length += hi - lo + 1
            found |= lo <= owner <= hi
            intervals.append((lo, hi + 1, owner))
        require(length == int(size) and found, 'invalid owner body')
    intervals.sort()
    end = 0
    for start, stop, _ in intervals:
        require(start >= end, 'overlapping owners')
        end = stop
    return entries, intervals


def sources(baseline, files, bands):
    # Count physical lines in the actual bytes, ignoring statements entirely.
    for name in bands:
        base = int(Path(name).stem, 16)
        blob = pinned(baseline / name, files[name])
        pos, number = 0, 1
        while (at := blob.find(b'\ncase ', pos)) >= 0:
            number += blob.count(b'\n', pos, at + 1)
            pos = at + 1
            yield base, name, number, blob, pos
        require(number > 1, 'empty band')


def classify(target, is_data, text, entries, hit):
    if is_data:
        require(not (text[0] <= target < text[1]), 'type in text')
        return 'data', '', '', ''
    if not text[0] <= target < text[1]:
        return 'outside', '', '', ''
    if hit is None:
        require(target not in entries, 'entry without site')
        return 'gap', '', '', ''
    pc, owner, band, line, _ = hit
    if target in entries:
        require(target == pc == owner, 'entry is not an owned start')
        status = 'thunk' if entries[target] else 'entry'
    else:
        status = 'unowned' if owner is None else 'interior'
    return status, '' if owner is None else hex(owner), band if pc == target else '', str(line) if pc == target else ''


def join(raw, cases, gaps, text, intervals, entries, targets):
    sites = BytesIO(raw)
    require(sites.readline() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'site schema')
    ordered = iter(sorted(t for t in targets if text[0] <= t < text[1]))
    target = next(ordered, text[1])
    hits = {}
    cursor = text[0]
    gap_iter = iter(gaps)
    ranges = iter(intervals)
    lo, hi, owner = next(ranges, (text[1], text[1], None))
    n = orphan = nentry = 0
    for base, name, line, blob, pos in cases:
        addr, width, ops, field, _, kind, _ = sites.readline().split(b'\t', 6)
        pc = int(addr, 16)
        end = pc + int(width)
        if not (cursor <= pc < end <= text[1] and pc & ~65535 == base):
            raise ValueError(f'bad ordering or band at {addr!r}')
        if pc > cursor:
            require(next(gap_iter, None) == (cursor, pc), 'gap mismatch')
        marker = b'case %s:\n// guest %s size=%s ops=%s kind=%s\n' % (addr, addr, width, ops, kind)
        if not blob.startswith(marker, pos):
            raise ValueError(f'site/case mismatch: {name}:{line}')
        claimed = int(field, 16) if field else None
        if pc >= lo:
            if pc != lo or end > hi or claimed != owner:
                raise ValueError(f'W22 extent mismatch: {addr!r}')
            if end == hi:
                lo, hi, owner = next(ranges, (text[1], text[1], None))
            else:
                lo = end
        elif claimed is not None or end > lo:
            raise ValueError(f'W22 orphan mismatch: {addr!r}')
        orphan += claimed is None
        nentry += pc == claimed
        n += 1
        while target < end:
            if target >= pc:
                hits[target] = (pc, claimed, name, line, kind.decode('ascii'))
            target = next(ordered, text[1])
        cursor = end
    if cursor < text[1]:
        require(next(gap_iter, None) == (cursor, text[1]), 'trailing gap mismatch')
    require(not sites.read(1) and next(gap_iter, None) is None, 'unmatched site or gap')
    require(lo == text[1] and nentry == len(entries), 'incomplete owners')
    return hits, n, orphan


def derive(args):
    root, baseline = args.root.resolve(), args.baseline.resolve()
    require(baseline == root / W37, 'baseline must be W37 under root')
    files, bands, program = seal(baseline, args.baseline_index_sha)
    text = bounds(root)
    targets, counts, labels_sha = target_map(labels(root), args.labels.read_bytes() if args.labels else None)
    entries, intervals = owners(pinned(root / W22 / 'functions.tsv', FUNCTIONS),
                                pinned(baseline / 'functions.tsv', files['functions.tsv']))
    require(len(entries) == program['functions'], 'owner count')
    gaps = []
    for row in pinned(baseline / 'gaps.tsv', files['gaps.tsv']).splitlines()[1:]:
        start, stop, size, _ = row.split(b'\t')
        span = int(start, 16), int(stop, 16)
        require(span[1] - span[0] == int(size), 'gap width')
        gaps.append(span)
    require(len(gaps) == program['gaps'], 'gap count')
    hits, n, orphan = join(pinned(baseline / 'sites.tsv', SITES), sources(baseline, files, bands), gaps,
                           text, intervals, entries, targets)
    require((n, orphan) == (program['instructions'], program['orphan_instructions']), 'site census')
    result = bytearray(LOCATION_HEADER, 'ascii')
    statuses, aliases, kinds, used = Counter(), Counter(), Counter(), set()
    for target in sorted(targets):
        hit = hits.get(target)
        row = classify(target, targets[target], text, entries, hit)
        statuses[row[0]] += 1
        aliases[row[0]] += counts[target]
        if row[2]:
            used.add(row[2])
            kinds[row[0], hit[4]] += 1
        result.extend(('\t'.join((hex(target), *row)) + '\n').encode('ascii'))
    return result, dict(source='aggregate' if args.labels else 'raw', labels_sha256=labels_sha, labels=counts.total(),
                        targets=len(targets), shared=sum(v > 1 for v in counts.values()), by_status=statuses,
                        labels_by_status=aliases, cases={':'.join(k): v for k, v in kinds.items()},
                        bands=len(bands), matched_bands=len(used), sites=n, orphan_sites=orphan,
                        owners=len(entries), spans=len(intervals), gaps=len(gaps), locations_sha256=digest(result))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--baseline', type=Path, required=True)
    parser.add_argument('--baseline-index-sha', required=True)
    parser.add_argument('--labels', type=Path)
    parser.add_argument('--emit', type=Path)
    parser.add_argument('--verify', type=Path)
    args = parser.parse_args()
    try:
        result, facts = derive(args)
        if args.verify:
            require(args.verify.read_bytes() == result, 'location bytes differ')
        if args.emit:
            with args.emit.open('xb') as out:
                out.write(result)
        print(json.dumps(facts, sort_keys=True))
    except (OSError, ValueError, KeyError) as error:
        parser.error(str(error))


if __name__ == '__main__':
    main()
