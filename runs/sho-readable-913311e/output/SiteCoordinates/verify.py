"""Static W47 case/line proof. Read pinned source and literal metadata only."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import re

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CATALOG = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
W42 = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
ADMITTED = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
TREE = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
DETACHED = {
    'methods': ('detached-methods', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),
    'helpers': ('motion-helpers', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),
    'mixed': ('mixed-tails', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1'),
}
HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
TARGET = b'target\tstatus\towner\tactive\tmethods\thelpers\tmixed\n'
DEFAULT = b'default: return stop(pc,"dispatch","unaligned instruction");'
TRANSFER = re.compile(rb'Transfer (fn|part|orphan)_([0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{')


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def digest(data):
    return sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    require(digest(data) == expected, f'pin: {path}')
    return data


def tsv(data, header):
    stream = BytesIO(data)
    require(stream.readline() == header + b'\n', 'TSV header')
    return stream


def addr(pc):
    return hex(pc).encode()


def fields(line):
    return line[:-1].split(b'\t')


def read_owners(data, original, admitted):
    header = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
    older = tsv(original, header)
    expected = {}
    spans = []
    previous = 0
    for row in tsv(data, header + b'\tinstructions\tops\tstops'):
        key, name, thunk, origin, size, ranges, count, ops, stops = fields(row)
        pc = int(key, 16)
        require(previous < pc and older.readline() == b'\t'.join((key, name, thunk, origin, size, ranges)) + b'\n', 'W42 owner identity/order')
        previous = pc
        if pc in admitted:
            require(admitted[pc] == ranges, 'old admission ranges')
        total = end = 0
        for pair in ranges.split(b';'):
            lo, hi = (int(x, 16) for x in pair.split(b'-'))
            require(end <= lo <= hi, 'owner range order')
            end = hi + 1
            total += end - lo
            spans.append((lo, end, pc))
        require(total == int(size), 'owner size')
        expected[pc] = list(map(int, (size, count, ops, stops)))
    require(not older.read(1) and admitted.keys() <= expected.keys(), 'missing owner')
    spans.sort()
    end = 0
    for lo, hi, owner in spans:
        require(end <= lo, 'owner overlap')
        end = hi
    return spans, expected


def physical(source, stream, blocks):
    """Consume one TSV row per physical case, not one case per expected address."""
    lines = source.split(b'\n')
    require(not lines[-1] and b'\r' not in source, 'source LF')
    count = 0
    i = 0
    while i < len(lines):
        if not lines[i].startswith(b'Transfer '):
            i += 1
            continue
        signature = TRANSFER.fullmatch(lines[i])
        require(signature and lines[i+1] == b'switch(pc) {', 'block header')
        tag, start = signature.groups()
        blocks[tag.decode()] += 1
        owner = None
        if tag != b'orphan':
            entry = re.search(rb' \(entry (0x[0-9a-f]+)\)$', lines[i-1])
            require(entry and lines[i-1].startswith(b'// '), 'owner comment')
            owner = entry[1]
        i += 2
        cursor = int(start, 16)
        require(lines[i].startswith(b'case ') and (tag == b'fn') == (addr(cursor) == owner), 'block entry')
        while lines[i].startswith(b'case '):
            row = stream.readline()
            require(row.endswith(b'\n') and b'\r' not in row, 'site row')
            va, size, ops, own, mnemonic, kind, target, reason = fields(row)
            require(lines[i] == b'case ' + va + b':' and va == addr(cursor), 'physical label/order')
            require((owner or b'') == own, 'block owner')
            require(lines[i+1] == b'// guest %s size=%s ops=%s kind=%s' % (va, size, ops, kind), 'guest comment')
            statement = lines[i+2]
            require(bool(statement) and (kind == b'stop') == statement.startswith(b'return stop('), 'stop boundary')
            if kind == b'stop':
                require(statement.startswith(b'return stop(%s,"%s","%s");' % (va, mnemonic, reason)), 'stop literal')
            end = cursor + int(size)
            require(cursor < end, 'empty case')
            count += 1
            yield cursor, end, i + 1, row, own, int(ops), kind, reason, statement
            cursor = end
            i += 3
        if lines[i].startswith(b'return {'):
            require(lines[i] == b'return {%s,%s};' % (owner or b'0x0', addr(cursor)), 'split position')
            i += 1
        require(lines[i] == DEFAULT and lines[i+1] == lines[i+2] == b'}', 'block close')
        i += 3
    require(count == source.count(b'case ') == source.count(b'// guest '), 'unscoped label/comment')


def line_bytes(n):
    return str(n).encode() if n else b''


def project(row, line):
    return row[:-1] + b'\t' + line_bytes(line) + b'\n'


def place(index, pc, domain, line):
    require(domain not in index[pc], 'duplicate domain')
    index[pc][domain] = line


def detached_cases(domain, load, manifest, positions, detached):
    sites = tsv(load('sites.tsv'), HEADER)
    locations = tsv(load('locations.tsv'), b'entry\tend\tpc\tline')
    blocks, kinds, stops = Counter(), Counter(), Counter()
    first = end = last = entries = internal_gaps = 0
    for pc, after, line, raw, own, ops, kind, reason, statement in physical(load('review.cpp'), sites, blocks):
        entry, limit, label, number = fields(locations.readline())
        require(label == addr(pc) and number == line_bytes(line) and not own, 'detached line')
        if first != int(entry, 16):
            require(end == last and pc >= last and addr(pc) == entry, 'detached entry extent')
            first, end = pc, int(limit, 16)
            entries += 1
        else:
            internal_gaps += int(last < pc)
        require(pc >= last and after <= end and addr(end) == limit, 'detached order/end')
        last = after
        place(positions, pc, domain, line)
        detached[pc][domain] = (after, raw)
        kinds[kind.decode()] += 1
        if kind == b'stop':
            stops[reason.decode()] += 1
    require(not sites.read(1) and not locations.read(1) and end == last, 'detached coverage')
    require(entries == manifest['entries'] and sum(kinds.values()) == manifest['rows'], 'detached totals')
    require(kinds == manifest['kinds'] and stops == manifest['stops'], 'detached controls')
    return dict(rows=sum(kinds.values()), entries=entries, kinds=kinds, blocks=blocks, internal_gaps=internal_gaps)


def check_band(data, expected):
    require(data == expected, 'band projection')


def gap_coordinates(gaps, detached, positions, targets):
    # A detached row is evidence at its own address, never an active owner.
    missing = set()
    orphan = Counter()
    intervals = iter(gaps)
    lo = hi = 0
    for pc in sorted(detached.keys() | targets):
        if 'active' in positions[pc]:
            continue
        while pc >= hi:
            lo, hi = next(intervals, (1 << 32, 1 << 32))
        if lo <= pc < hi:
            missing.add(pc)
        if pc in detached:
            for domain, (end, raw) in detached[pc].items():
                require(lo <= pc < end <= hi, 'detached not within a gap')
                orphan[domain] += 1
    return missing, orphan


def targets_table(named, positions, owners, gaps, right):
    rows = bytearray(TARGET)
    statuses = Counter()
    for pc in sorted(named):
        coords = positions[pc]
        owner = owners.get(pc, b'')
        if 'active' in coords:
            require(not owner or owner == addr(pc), 'named interior')
            status = 'entry' if owner else 'unowned'
        elif pc in gaps:
            status = 'gap'
        else:
            require(pc >= right, 'unclassified target')
            status = 'data'
        statuses[status] += 1
        columns = [addr(pc), status.encode(), owner]
        columns.extend(line_bytes(coords.get(d)) for d in ('active', *DETACHED))
        rows.extend(b'\t'.join(columns) + b'\n')
    return rows, statuses


def controls():
    good = b'Transfer orphan_00000010([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\ncase 0x10:\n// guest 0x10 size=2 ops=0 kind=stop\nreturn stop(0x10,"SAMPLE","fixture");\n' + DEFAULT + b'\n}\n}\n'
    row = b'0x10\t2\t0\t\tSAMPLE\tstop\t\tfixture\n'
    def scan(text, raw=row):
        return list(physical(text, BytesIO(raw), Counter()))
    require(scan(good)[0][2] == 3, 'fixture position')
    expected = row[:-1] + b'\t3\n'
    require(project(row, 3) == expected, 'fixture projection')
    index = defaultdict(dict)
    place(index, 16, 'methods', 3)
    place(index, 16, 'mixed', 42)
    require(targets_table({16}, index, {}, {16}, 64)[0] == TARGET + b'0x10\tgap\t\t\t3\t\t42\n', 'overlay separation')
    tests = {
        'shift label': lambda: scan(good.replace(b'case 0x10', b'case 0x11')),
        'extra label': lambda: scan(good + b'case 0x20:\n'),
        'shift owner': lambda: scan(good, row.replace(b'\t\tSAMPLE', b'\t0x10\tSAMPLE')),
        'stale metadata': lambda: scan(good.replace(b'size=2', b'size=1')),
        'lost stop': lambda: scan(good.replace(b'return stop(', b'return other(')),
        'stop reason': lambda: scan(good.replace(b'fixture', b'changed')),
        'missing default': lambda: scan(good.replace(DEFAULT, b'')),
        'offset projection': lambda: check_band(project(row, 4), expected),
        'padded projection': lambda: check_band(row[:-1] + b'\t03\n', expected),
        'duplicate domain': lambda: place(index, 16, 'methods', 4),
        'straddled gap': lambda: gap_coordinates([(16,17)], {16:{'methods':(18,row)}}, index, set()),
        'collapsed gap': lambda: targets_table({16}, index, {}, set(), 64),
    }
    rejected = {}
    for name, test in tests.items():
        try:
            test()
        except ValueError as e:
            rejected[name] = str(e)
        else:
            raise AssertionError(name)
    return rejected


def verify(a):
    baseline = a.root / a.baseline
    require((a.baseline_sha, a.baseline_catalog_sha, a.baseline_index_sha) == (SITES, CATALOG, INDEX), 'W45 pins')
    require(bool(a.post) == bool(a.post_sha), 'post requires independent catalog SHA')
    report = {'controls': controls(), 'runtime_authority': False, 'observed_gameplay': False, 'scope': 'static-case-coordinates', 'post': a.post_sha}
    index = json.loads(pinned(baseline.parent/'INDEX.json', INDEX))
    catalog = json.loads(pinned(baseline/'generated.json', CATALOG))
    for key, expected in [('generated.json', CATALOG), ('sites.tsv', SITES)]:
        require(index['integrity']['generated/' + key] == expected, 'W45 index')
    files = catalog['files']
    require(files['sites.tsv'] == SITES, 'W45 sites')
    if a.post:
        project_root = a.root / a.post
        review = project_root / 'review'
        post = json.loads(pinned(review/'catalog.json', a.post_sha))
        require(post['linked_index'] == INDEX and post['source_manifest'] == TREE and post['schema'] == 1 and post['scope'] == 'static-source-review', 'post identity')
        require(post['runtime_authority'] is False and post['observed_gameplay'] is False, 'authority')
    def compare(rel, data):
        if a.post:
            check_band(pinned(review/rel, post['files'][rel]), data)
    def load(key):
        data = pinned(baseline/key, files[key])
        if key in ('functions.tsv', 'gaps.tsv', 'switches.tsv', 'services.tsv'):
            compare(key, data)
        return data
    def run(label):
        return a.root/'runs'/('sho-' + label + '-913311e')
    old = run('gap-methods')
    ix = json.loads(pinned(old/'INDEX.json', W42))
    older = json.loads(pinned(old/'generated/generated.json', ix['integrity']['generated/generated.json']))
    owner_sha = older['inputs']['functions']
    require(owner_sha == catalog['inputs']['functions'] and older['files']['gaps.tsv'] == files['gaps.tsv'], 'old owners/gaps')
    original = pinned(old/'export/functions.tsv', owner_sha)
    admitted = {int(key, 16): spans for key, spans in map(fields, tsv(pinned(old/'proposed.tsv', ADMITTED), b'entry\tranges'))}
    ranges, owners = read_owners(load('functions.tsv'), original, admitted)
    program = json.loads(load('program.json'))
    labels = pinned(run('source-labels')/'labels.tsv', LABELS)
    compare('labels.tsv', labels)
    named = {int(fields(row)[5], 16) for row in tsv(labels, b'source\tline\tscope\tname\trole\ttarget\twitness')}
    positions, detached = defaultdict(dict), defaultdict(dict)
    report['detached'] = {}
    for domain, (directory, expected) in DETACHED.items():
        home = run(directory)/'sources'
        raw = pinned(home/'manifest.json', expected)
        compare(domain + '/manifest.json', raw)
        manifest = json.loads(raw)
        require(manifest['owners'] == owner_sha and manifest['predecessor_index'] == W42, 'detached lineage')
        require(manifest['linked'] is False and manifest['runtime_authority'] is False, 'detached scope')
        def source(key):
            data = pinned(home/key, manifest['files'][key])
            compare(domain + '/' + key, data)
            return data
        report['detached'][domain] = detached_cases(domain, source, manifest, positions, detached)
    switches = {key: (owner, reg, targets) for key, owner, cmp, ja, default, reg, table, targets in map(fields, tsv(load('switches.tsv'), b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets'))}
    services = {key: service for key, service, imp in map(fields, tsv(load('services.tsv'), b'va\tservice\timport'))}
    gaps = []
    for start, end, size, fingerprint in map(fields, tsv(load('gaps.tsv'), b'start\tend_exclusive\tbytes\tsha256')):
        lo, hi = int(start, 16), int(end, 16)
        require(0 < hi - lo == int(size), 'gap size')
        gaps.append((lo, hi))
    sites = tsv(load('sites.tsv'), HEADER)
    names = [f'{band:04x}0000' for band in range(0x40, 0x8b)]
    for folder, suffix in [(baseline/'bands', '.cpp')] + ([(project_root/'generated/bands', '.cpp'), (review/'bands', '.tsv')] if a.post else []):
        require(sorted(p.name for p in folder.iterdir()) == [s + suffix for s in names], 'band inventory')
    ledger, concat = bytearray(), sha256()
    entries, old_counts, blocks, kinds, stops = set(), Counter(), Counter(), Counter(), Counter()
    locations = {}
    report['bands'] = {}
    ranges_iter = iter(ranges)
    lo, hi, owner = next(ranges_iter)
    gap_idx = orphan = orphan_stops = before_entry = consumed = 0
    last = 0x401000
    for name in names:
        base = int(name, 16)
        key = 'bands/' + name + '.cpp'
        source_cpp = load(key)
        if a.post:
            require(source_cpp == pinned(project_root/'generated'/key, files[key]), 'source differs')
        table = bytearray(HEADER + b'\tline\n')
        count = first = 0
        for pc, end, line, row, own, ops, kind, reason, statement in physical(source_cpp, sites, blocks):
            require(base <= pc < base + 65536, 'wrong band')
            if pc != last:
                require(gap_idx < len(gaps) and gaps[gap_idx] == (last, pc), 'missing or extra gap')
                gap_idx += 1
            if pc >= hi:
                lo, hi, owner = next(ranges_iter, (1 << 32, 1 << 32, None))
            if pc >= lo:
                require(end <= hi and own == addr(owner), 'range owner')
                totals = owners[owner]
                totals[0] -= end - pc
                totals[1] -= 1
                totals[2] -= ops
                totals[3] -= kind == b'stop'
                if pc == owner:
                    entries.add(pc)
                before_entry += pc < owner
                if owner in admitted:
                    old_counts[own.decode()] += 1
            else:
                require(end <= lo and not own, 'unowned extent')
                orphan += 1
                orphan_stops += kind == b'stop'
            if pc in named or pc in detached:
                place(positions, pc, 'active', line)
                locations[pc] = own
                if pc in detached:
                    for after, raw in detached[pc].values():
                        require(not own and after == end and raw == row, 'active/detached row disagreement')
            if kind == b'stop':
                stops[reason.decode()] += 1
            elif kind == b'switch':
                own_switch, reg, targets = switches.pop(addr(pc))
                require(own == own_switch and statement == b'return table_branch<%s>(m,%s,%s,%s);' % (targets, addr(pc), own, reg), 'switch literals')
            elif kind == b'service':
                require(statement == b'local_call(m,%s,Service::%s);' % (addr(pc), services.pop(addr(pc))), 'service literals')
            kinds[kind] += 1
            consumed += end - pc
            last = end
            if not count:
                first = line
            count += 1
            table.extend(project(row, line))
        require(count, 'empty band')
        report['bands'][name] = [count, first, line]
        compare('bands/' + name + '.tsv', table)
        ledger.extend(f'{name}.tsv\t{digest(table)}\n'.encode())
        concat.update(table)
    require(not sites.read(1) and not services and not switches, 'active row coverage')
    require(entries == owners.keys() and all(not any(v) for v in owners.values()), 'owner totals')
    require(len(old_counts) == len(admitted) and gap_idx == len(gaps), 'old gap coverage')
    require(stops == program['stops'] and {k.decode():v for k,v in kinds.items()} == program['kinds'], 'active controls')
    summary = dict(functions=len(entries), instructions=sum(kinds.values()), blocks=sum(blocks.values()), orphan_instructions=orphan, decoded_bytes=consumed, gaps=len(gaps), unlisted_bytes=sum(b-a for a,b in gaps))
    require(all(program[key] == value for key,value in summary.items()), 'program totals')
    report['active'] = dict(**summary, ranges=len(ranges), before_entry=before_entry, blocks_by_type=blocks, kinds=program['kinds'], orphan_stops=orphan_stops, admitted=old_counts, admitted_sites=sum(old_counts.values()))
    missing, absent = gap_coordinates(gaps, detached, positions, named)
    targets, statuses = targets_table(named, positions, locations, missing, last)
    compare('targets.tsv', targets)
    layers = bytearray(b'va\tstatus\tactive\tmethods\thelpers\tmixed\n')
    overlaps = Counter()
    for pc in sorted(detached):
        coords = positions[pc]
        status = b'gap' if pc in missing else b'unowned'
        overlaps['+'.join(d for d in ('active', *DETACHED) if d in coords)] += 1
        layers.extend(b'\t'.join([addr(pc), status] + [line_bytes(coords.get(d)) for d in ('active', *DETACHED)]) + b'\n')
    report.update(targets=statuses, targets_sha256=digest(targets), ledger_sha256=digest(ledger), concat_sha256=concat.hexdigest(), layers_sha256=digest(layers), overlays=overlaps, detached_distinct=len(detached), detached_in_gap=absent)
    if a.evidence:
        for key, data in [('band-digests.tsv', ledger), ('layers.tsv', layers), ('targets.tsv', targets)]:
            (a.evidence/key).write_bytes(data)
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--baseline', type=Path, required=True)
    for arg in ['baseline-sha', 'baseline-catalog-sha', 'baseline-index-sha']:
        parser.add_argument('--' + arg, required=True)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--post-sha')
    parser.add_argument('--evidence', type=Path, help='optional output directory for the three independent TSV receipts')
    print(json.dumps(verify(parser.parse_args()), sort_keys=True, indent=2))
