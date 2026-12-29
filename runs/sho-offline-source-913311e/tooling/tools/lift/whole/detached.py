"""Produce inspection-only C++ for complete packets withheld from the W42 program.

There is no dispatch table, startup, service binding, guest entry or build target.
Owners and active cases remain those in the independently sealed translation.
"""
import argparse
from bisect import bisect_right
from collections import Counter
import io
import json
import os
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parent))
import generate
import bindings
import gap_packets
import sitefast


BASELINE = bindings.RUNS / 'sho-gap-methods-913311e'
REVIEW = bindings.RUNS / 'sho-detached-methods-913311e'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
ROSTER = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
SCOPE = 'detached-source-only'


def ensure(value, message):
    if not value:
        raise ValueError(message)


def intervals(roster, gaps):
    """Every fragment must remain unlisted. An adjacent entry is not a continuation."""
    starts = [a for a, _ in gaps]
    selected = []
    for row in bindings.rows(roster):
        entry = int(row['entry'], 16)
        ranges = [tuple(int(x, 16) for x in span.split('-')) for span in row['ranges'].split(';')]
        ensure(ranges[0][0] == entry, 'missing first packet')
        for lo, last in ranges:
            i = bisect_right(starts, lo) - 1
            ensure(i >= 0 and lo <= last < gaps[i][1] and (not selected or selected[-1][1] <= lo),
                   'overlap with an earlier packet or published code')
            selected.append((lo, last+1, entry, ranges[-1][1]+1))
    return selected


def case_map(source, spans, sites):
    result = io.StringIO()
    result.write('entry\tend\tpc\tline\n')
    position, line, part = 0, 1, 0
    cursor = spans[0][0]
    for case, record in zip(sitefast.records(source), bindings.rows(sites), strict=True):
        ensure(part < len(spans), 'extra inspection site')
        _, end, entry, limit = spans[part]
        line += source.count(b'\n', position, case.start())
        position = case.start()
        pc = int(case[1], 16)
        ensure(pc == cursor and not record['owner'] and
               tuple(record[k] for k in ('va', 'size', 'ops', 'kind')) == tuple(s.decode() for s in case.group(1, 2, 3, 4)),
               'inspection case, scope or ledger mismatch')
        ensure(record['kind'] in ('native', 'ret', 'branch', 'stop') and
               (record['mnemonic'] != 'CALL' or record['kind'] == 'stop'), 'active call or import in inspection source')
        result.write(f'{entry:#x}\t{limit:#x}\t{pc:#x}\t{line}\n')
        cursor += int(record['size'])
        ensure(cursor <= end, 'instruction crosses inspection boundary')
        if cursor == end:
            part += 1
            if part < len(spans):
                cursor = spans[part][0]
    ensure(part == len(spans), 'missing inspection cases')
    return result.getvalue().encode('ascii')


def translate(compiler, records, spans):
    out = io.BytesIO()
    starts = {lo for lo, _, _, _ in spans}
    band = None
    for pc, row, widths in records:
        key = pc >> 16
        if band is not None and key != band:
            out.write(compiler.end_band())
        elif pc in starts:
            compiler.close_block()
        band = key
        ensure(not compiler.layout.owner(pc), 'inspection overlaps a confirmed owner')
        compiler.add(pc, row, widths)
    ensure(not compiler.effects and not compiler.calls, 'unexpected authority in inspection compiler')
    out.write(compiler.end_band())
    for _, source in compiler.kernels():
        out.write(source)
    code = out.getvalue()
    ledger = compiler.sites.getvalue().encode('ascii')
    return {'review.cpp': code, 'sites.tsv': ledger, 'locations.tsv': case_map(code, spans, ledger)}


def emit(destination):
    ensure(not os.path.lexists(destination), 'use a fresh inspection directory')
    root = generate.REPO
    index = json.loads(bindings.checked(BASELINE / 'INDEX.json', INDEX))
    catalog = json.loads(bindings.checked(BASELINE / 'generated/generated.json',
                                          index['integrity']['generated/generated.json']))
    ensure(index['input_sha256'] == catalog['inputs']['client'] == bindings.IMAGE and
           not index['live_clearance'] and not index['observed_gameplay'] and
           catalog['inputs']['functions'] == OWNERS, 'wrong inspection predecessor')
    roster = bindings.checked(REVIEW / 'inspection.tsv', ROSTER)
    image = (root / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    packets = gap_packets.load(BASELINE, roster, ROSTER, image)
    gaps = bindings.checked(BASELINE / 'generated/gaps.tsv', catalog['files']['gaps.tsv'])
    spans = intervals(roster, [(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in bindings.rows(gaps)])
    layout = generate.Layout(bindings.rows(bindings.checked(BASELINE / 'export/functions.tsv', OWNERS)))
    policy = generate.security_stops(root / 'tools/offline/checkpoints.tsv')
    compiler = generate.Compiler(layout, image, policy, generate.import_names(image))
    files = translate(compiler, packets, spans)
    report = dict(schema=1, scope=SCOPE, runtime_authority=False, linked=False, predecessor_index=INDEX,
                  roster=ROSTER, trial=gap_packets.PACKETS_SHA, owners=OWNERS,
                  files={name: generate.digest(body) for name, body in files.items()},
                  entries=len({s[2] for s in spans}), rows=len(packets), kinds=compiler.kinds,
                  stops=compiler.stops, kernels=len(compiler.used))
    manifest = (json.dumps(report, sort_keys=True, indent=2) + '\n').encode('ascii')
    with TemporaryDirectory(dir=destination.parent) as temp:
        stage = Path(temp) / 'sources'
        stage.mkdir()
        for name, data in files.items():
            (stage / name).write_bytes(data)
        (stage / 'manifest.json').write_bytes(manifest)
        stage.rename(destination)
    return dict(manifest_sha256=generate.digest(manifest), **report)


def lookup(directory, pin, name):
    report = json.loads(bindings.checked(directory / 'manifest.json', pin))
    ensure(report['scope'] == SCOPE and report['linked'] is False and report['runtime_authority'] is False and
           report['predecessor_index'] == INDEX and report['roster'] == ROSTER, 'different view or authority')
    files = {k: bindings.checked(directory / k, report['files'][k]) for k in ('review.cpp', 'locations.tsv', 'sites.tsv')}
    labels = [r for r in bindings.rows(bindings.checked(bindings.LABELS / 'labels.tsv', bindings.LABEL_SHA))
              if r['scope'] + '.' + r['name'] == name]
    roles = {r['target']: r['role'] for r in labels}
    matches = {}
    for location, row in zip(bindings.rows(files['locations.tsv']), bindings.rows(files['sites.tsv']), strict=True):
        entry = location['entry']
        if entry not in roles:
            continue
        ensure(location['pc'] == row['va'] and not row['owner'], 'conflicting source coordinates')
        if entry not in matches:
            matches[entry] = dict(role=roles[entry], line=int(location['line']), end=location['end'],
                                  kinds=Counter(), stops=[])
        record = matches[entry]
        record['kinds'][row['kind']] += 1
        if row['kind'] == 'stop':
            record['stops'].append(dict(pc=row['va'], target=row['target'], reason=row['reason']))
    ensure(matches, 'no complete detached packet for this name; do not infer an entry')
    return dict(scope=SCOPE, name=name, source=(directory / 'review.cpp').as_posix(), packets=matches)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    parser.add_argument('--name')
    parser.add_argument('--manifest-sha256')
    args = parser.parse_args()
    if (args.name is None) != (args.manifest_sha256 is None):
        parser.error('--name and --manifest-sha256 must be supplied together')
    try:
        result = (emit(args.directory) if args.name is None else
                  lookup(args.directory, args.manifest_sha256, args.name))
        print(json.dumps(result, indent=2))
    except (OSError, KeyError, ValueError) as error:
        parser.error(str(error))


if __name__ == '__main__':
    main()
