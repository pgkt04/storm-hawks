"""Look through held E8 references to detached helper source. No dispatch or call grants."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import json
import os
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import detached
from detached import bindings, ensure, generate, gap_packets
from listing import direct_gaps


ROOT = direct_gaps.ROOT
SCOPE = 'detached-helpers-only'
ROSTER = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
PARENT = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
SECOND = 'e45d3684864ebfcce805ae9970a1c78a594af1f41cda383c3a30203d35063c9b'


def trial(folder, pin, seed_file, seeds, image, gaps, previous):
    index = json.loads(bindings.checked(ROOT / folder / 'index.json', pin))
    ensure(index['authorized'] is False and index['rollback_verified'] is True and not index['held'] and
           index['image'] == bindings.IMAGE and index['gaps'] == direct_gaps.GAPS and index['seeds'] == seeds,
           'unverified direct-call trial')
    origins = defaultdict(list)
    for origin, pc, target in previous:
        origins[target].append(pc)
    cells = bindings.checked(ROOT / seed_file, seeds)
    limits = {int(r['entry'], 16): int(r['limit'], 16) for r in bindings.rows(cells)}
    ensure(limits.keys() == origins.keys() and set(map(hex, limits)) == index['bodies'].keys(), 'lost helper origin')
    for r in bindings.rows(cells):
        ensure(r['cells'] == ','.join(map(hex, origins[int(r['entry'], 16)])), 'mismatched origin PCs')
    spans = []
    for entry, limit in limits.items():
        body = index['bodies'][hex(entry)]
        ensure(body['complete'] and body['contained'] and len(body['ranges']) == 1, 'clipped helper body')
        (first, end), = body['ranges']
        ensure(first == entry < end <= limit, 'helper outside the signed window')
        spans.append((first, end, entry, end))
    packets, contacts, pos = [], [], 0
    cursor = spans[0][0]
    for line in bindings.checked(ROOT / folder / 'packets.jsonl', index['packets']).splitlines():
        entry, row, tape, code = json.loads(line)
        pc, size, form, ops = row
        ensure(pos < len(spans) and entry == spans[pos][2] and pc == cursor and 0 < size <= 15 and
               pc+size <= spans[pos][1], 'helper row overlap, gap or foreign owner')
        raw = image[pc-0x400000:pc-0x400000+size]
        widths = bytes.fromhex(tape)
        ensure(raw.hex() == code and len(widths) == sum(op[0] in ('LOAD', 'STORE') for op in ops),
               'changed source bytes or selector count')
        if form == 'CALL' and raw[0] == 0xe8:
            target = direct_gaps.destination(row, widths, raw)
            i = bisect_right(gaps, (target, 1 << 32)) - 1
            if i >= 0 and target < gaps[i][1]:
                contacts.append((entry, pc, target))
        packets.append((pc, json.dumps(row, separators=(',', ':')).encode('ascii')+b'\n', widths))
        cursor = pc+size
        if cursor == spans[pos][1]:
            pos += 1
            if pos < len(spans):
                cursor = spans[pos][0]
    ensure(pos == len(spans) and len(packets) == index['rows'], 'incomplete helper listing')
    return spans, packets, contacts, index['packets']


def previous_calls(image):
    directory = detached.REVIEW / 'sources'
    receipt = json.loads(bindings.checked(directory / 'manifest.json', PARENT))
    ensure(receipt['scope'] == detached.SCOPE and receipt['runtime_authority'] is False and receipt['linked'] is False,
           'not a detached predecessor')
    entries = bindings.rows(bindings.checked(directory / 'locations.tsv', receipt['files']['locations.tsv']))
    rows = bindings.rows(bindings.checked(directory / 'sites.tsv', direct_gaps.SITES))
    raw = bindings.checked(detached.REVIEW / 'inspection.tsv', direct_gaps.VIEW)
    packets = gap_packets.load(detached.BASELINE, raw, direct_gaps.VIEW, image)
    result = []
    for loc, site, (pc, row, widths) in zip(entries, rows, packets, strict=True):
        if site['reason'] == 'call-unresolved-entry':
            target = direct_gaps.destination(json.loads(row), widths, image[pc-0x400000:pc-0x400000+5])
            ensure(loc['pc'] == site['va'] == hex(pc) and site['target'] == hex(target) and
                   site['kind'] == 'stop' and not site['owner'], 'changed unresolved call')
            result.append((int(loc['entry'], 16), pc, target))
    return result


def emit(destination):
    ensure(not os.path.lexists(destination), 'use a fresh helper directory')
    base = detached.BASELINE
    image = bindings.checked(generate.REPO / 'Storm Hawks Sky Race/dev/game/sho.exe', bindings.IMAGE)
    inputs = bindings.snapshot(base, detached.INDEX)
    gaps = [(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in bindings.rows(inputs('gaps.tsv'))]
    roster = bindings.checked(ROOT / 'inspection.tsv', ROSTER)
    spans = detached.intervals(roster, gaps)
    origins = previous_calls(image)
    first, rows, nested, primary = trial('trial', direct_gaps.TRIAL, 'seeds.tsv', direct_gaps.SEEDS, image, gaps, origins)
    second, extra, outside, secondary = trial('second', SECOND, 'secondary.tsv', direct_gaps.SECOND, image, gaps, nested)
    ensure(not outside and sorted(first+second) == spans, 'unresolved direct helper closure or stale roster')
    layout = generate.Layout(bindings.rows(bindings.checked(base / 'export/functions.tsv', detached.OWNERS)))
    denied = generate.security_stops(generate.REPO / 'tools/offline/checkpoints.tsv')
    compiler = generate.Compiler(layout, image, denied, generate.import_names(image))
    rows.extend(extra)
    rows.sort(key=lambda x: x[0])
    files = detached.translate(compiler, rows, spans)
    files['origins.tsv'] = ('layer\tentry\tpc\ttarget\n' + ''.join(
        f'{layer}\t{entry:#x}\t{pc:#x}\t{target:#x}\n' for layer, group in ((43, origins), (44, nested))
        for entry, pc, target in group)).encode('ascii')
    report = dict(schema=1, scope=SCOPE, runtime_authority=False, linked=False, predecessor_index=detached.INDEX,
                  roster=ROSTER, parent_manifest=PARENT, trial=primary, second=secondary, owners=detached.OWNERS,
                  files={name: generate.digest(b) for name, b in files.items()}, entries=len(spans),
                  rows=len(rows), kinds=compiler.kinds, stops=compiler.stops, kernels=len(compiler.used))
    manifest = (json.dumps(report, sort_keys=True, indent=2)+'\n').encode('ascii')
    with TemporaryDirectory(dir=destination.parent) as temporary:
        stage = Path(temporary) / 'sources'
        stage.mkdir()
        for name, data in files.items():
            (stage / name).write_bytes(data)
        (stage / 'manifest.json').write_bytes(manifest)
        stage.rename(destination)
    return dict(manifest_sha256=generate.digest(manifest), **report)


def references(roots, edges, parent_lines, helper_lines):
    """Preserve parallel callers. Never report a static E8 as a live transfer."""
    reached, links = set(), []
    for edge in edges:
        origin, pc, target = (edge[k] for k in ('entry', 'pc', 'target'))
        first = edge['layer'] == '43'
        ensure(first or edge['layer'] == '44', 'invalid helper layer')
        if origin not in (roots if first else reached):
            continue
        caller, line = (parent_lines if first else helper_lines)[pc]
        ensure(caller == origin and helper_lines[target][0] == target, 'inconsistent helper link')
        links.append(dict(**edge, source_line=line, target_line=helper_lines[target][1]))
        reached.add(target)
    ensure(links, 'no detached helper for this exact name')
    return reached, links


def lookup(directory, pin, name):
    manifest = json.loads(bindings.checked(directory / 'manifest.json', pin))
    ensure(manifest['scope'] == SCOPE and manifest['parent_manifest'] == PARENT and manifest['roster'] == ROSTER
           and manifest['linked'] is False and manifest['runtime_authority'] is False, 'wrong helper evidence')
    parent = detached.REVIEW / 'sources'
    original = json.loads(bindings.checked(parent / 'manifest.json', PARENT))
    roots = {r['target'] for r in bindings.rows(bindings.checked(bindings.LABELS / 'labels.tsv', bindings.LABEL_SHA))
             if r['scope'] + '.' + r['name'] == name}

    def lines(folder, report):
        bindings.checked(folder / 'review.cpp', report['files']['review.cpp'])
        data = bindings.checked(folder / 'locations.tsv', report['files']['locations.tsv'])
        return {r['pc']: (r['entry'], int(r['line'])) for r in bindings.rows(data)}

    local = lines(directory, manifest)
    edges = bindings.rows(bindings.checked(directory / 'origins.tsv', manifest['files']['origins.tsv']))
    targets, links = references(roots, edges, lines(parent, original), local)
    totals = defaultdict(Counter)
    for site in bindings.rows(bindings.checked(directory / 'sites.tsv', manifest['files']['sites.tsv'])):
        entry = local[site['va']][0]
        if entry in targets:
            totals[entry][site['kind']] += 1
    return dict(scope=SCOPE, name=name, caller_source=(parent/'review.cpp').as_posix(),
                helper_source=(directory/'review.cpp').as_posix(), held_calls=links, packets=totals)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    parser.add_argument('--name')
    parser.add_argument('--manifest-sha256')
    args = parser.parse_args()
    if (args.name is None) != (args.manifest_sha256 is None):
        parser.error('--name and --manifest-sha256 must be supplied together')
    try:
        result = emit(args.directory) if args.name is None else lookup(args.directory, args.manifest_sha256, args.name)
        print(json.dumps(result, indent=2))
    except (OSError, KeyError, ValueError) as error:
        parser.error(str(error))


if __name__ == '__main__':
    main()
