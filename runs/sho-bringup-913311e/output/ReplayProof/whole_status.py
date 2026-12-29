"""Reconcile W4 static receipts. Never import project code, launch a target or accept a trace.

--record emits a candidate static replay. After independent review retain its
replay_sha256 outside the evidence tree. --replay FILE --pin SHA256 checks that
record against a fresh recount. Exit 0 concerns static evidence only.
"""

import argparse
from collections import Counter
import csv
import hashlib
import io
import json
import mmap
from pathlib import Path
import re
import sys


WHOLE = 'runs/sho-whole-913311e'
EXPORT = 'runs/sho-wave3-913311e/export'
CLIENT = 'Storm Hawks Sky Race/dev/game/sho.exe'
POLICY = 'tools/offline/checkpoints.tsv'
ENTRY = '0x694faa'
IMAGE_BASE = 0x400000
TEXT_BEGIN, TEXT_END = 0x401000, 0x8a37f7
BAND = 1 << 16
FUNCTION_COUNT = 32173
PINS = {
    'client': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'listing': '714d653dbfe33983bb020ea2dad51eff19ab6b8a7bd4cc4f80f5515d8aca99ef',
    'functions': 'd965f63dfb9c6eb93283b077f582240ae50d845d8a3a96c2cefdf9eab9b40d62',
    'policy': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}
EXPORT_TOTALS = dict(instructions=1407631, ops=6148104, decoded_bytes=4369827, empty_ops=711, bands=75)
TOOLS = ('lift/whole/generate.py', 'lift/whole/image_data.py', 'lift/integer/emit.py',
         'lift/integer/dup_load.py', 'offline/pe_imports.py')
SOURCES = ([f'bands/{base:08x}.cpp' for base in range(TEXT_BEGIN & -BAND, TEXT_END, BAND)] + ['program.cpp']
           + [f'operations/{i:x}.cpp' for i in range(16)] + ['image_data.cpp'])
GENERATED = set(SOURCES) | {'program.json', 'functions.tsv', 'sites.tsv', 'gaps.tsv', 'unlisted.bin',
                            'image_data.json', 'sources.cmake'}
FIELDS = 'va size ops owner mnemonic kind target reason'.split()
SITE_HEADER = ('\t'.join(FIELDS) + '\n').encode('ascii')
KINDS = {b'call', b'branch', b'native', b'ret', b'stop', b'service'}
STOP_KEYS = set(FIELDS) | {'rank', 'cause', 'steps', 'destination', 'checkpoint', 'pending_resumes'}
SYMBOL = re.compile(rb'^([0-9a-f]+)\s+\S+\s+\d+\s+whole::((?:fn|part|orphan)_[0-9a-f]{8}|op_\w+)\(')
LINK_SCOPE = 'Static link and import check only; not runtime equivalence or network isolation.'
START_SCOPE = 'Static direct-flow candidates only. Review seeds are independent; no runtime reachability or grants.'
AUDIT_SCOPE = 'Static instruction, source marker/statement, ownership, transfer and gap coverage; not semantic equivalence.'
NO_LAUNCH = dict(launch_clearance=False, trusted_launch_observations=0, runtime='not_observed')
SCHEMA = 'whole-static-replay/1'
BLOCKED = 'blocked_explicit_stops'


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def unique(pairs):
    result = {}
    for key, value in pairs:
        require(key not in result, 'duplicate JSON member')
        result[key] = value
    return result


def reject_number(value):
    raise ValueError('non-integer JSON number')


def load(data):
    row = json.loads(data.decode('utf-8-sig'), object_pairs_hook=unique,
                     parse_constant=reject_number, parse_float=reject_number)
    require(isinstance(row, dict), 'expected JSON object')
    return row


def encoded(value):
    return json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False).encode('ascii')


def same(actual, expected, reason):
    # Structural equality alone would accept true for 1, false for 0.
    require(encoded(actual) == encoded(expected), reason)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def regular(root, name):
    path = root / name
    require(path.is_file() and path.resolve().is_relative_to(root), f'missing or redirected: {name}')
    return path


def compiler_hashes(repo, extra):
    tools = {}
    for name in (*TOOLS, *extra):
        require(re.fullmatch(r'(?:lift/(?:integer|whole)|offline)/[A-Za-z_]\w*\.(?:py|tsv)', name),
                'unexpected compiler input path')
        key = Path(name).name
        require(key not in tools, 'duplicate compiler input')
        tools[key] = digest(regular(repo, 'tools/' + name))
    return tools


def inputs(repo, receipt, extra):
    policy = regular(repo, POLICY).read_bytes()
    measured = dict(client=digest(regular(repo, CLIENT)),
                    listing=digest(regular(repo, EXPORT + '/indexed/sho.text.jsonl.gz')),
                    functions=digest(regular(repo, EXPORT + '/functions.tsv')),
                    policy=sha(policy.replace(b'\r\n', b'\n')))
    same(measured, PINS, 'reviewed input hash mismatch')
    # The policy pin normalizes CRLF, the generation cache hashes raw bytes.
    measured['policy'] = sha(policy)
    measured['compiler'] = compiler_hashes(repo, extra)
    same(receipt, measured, 'stale generation inputs or compiler')
    return list(csv.DictReader(io.StringIO(policy.decode('ascii')), delimiter='\t'))


def generated_files(root, files):
    require(isinstance(files, dict) and files.keys() == GENERATED, 'incomplete or unexpected generation file set')
    for name in sorted(GENERATED):
        # Paths are from the fixed layout above, never from arbitrary receipt keys.
        require(digest(regular(root, 'generated/' + name)) == files[name], 'generated digest: ' + name)


def owners(source, generated):
    base = csv.reader(source, delimiter='\t')
    output = csv.reader(generated, delimiter='\t')
    require(next(output, []) == next(base, []) + ['instructions', 'ops', 'stops'], 'function header')
    expected = {}
    for row, actual in zip(base, output, strict=True):
        require(actual[:-3] == row, 'changed function identity')
        address = hex(int(row[0], 16)).encode('ascii')
        require(address not in expected, 'duplicate function')
        expected[address] = [int(row[4]), *map(int, actual[-3:])]
    require(len(expected) == FUNCTION_COUNT and ENTRY.encode() in expected, 'incorrect function inventory')
    return expected


def gap_ranges(table, unlisted, image):
    require(table.readline() == b'start\tend_exclusive\tbytes\tsha256\n', 'gap header')
    for line in table:
        start, end, size, checksum = line.rstrip(b'\n').split(b'\t')
        lo, hi = int(start, 16), int(end, 16)
        require(TEXT_BEGIN <= lo < hi <= TEXT_END and hi-lo == int(size), 'gap range')
        data = image[lo-IMAGE_BASE:hi-IMAGE_BASE]
        require(data == unlisted.read(hi-lo) and sha(data) == checksum.decode('ascii'), 'unlisted bytes or digest')
        yield lo, hi
    require(not unlisted.read(1), 'extra unlisted bytes')


def recount(stream, expected, points, intervals):
    """Independently account for every site, including unowned rows and explicit stop reasons."""
    require(stream.readline() == SITE_HEADER, 'sites header')
    totals = {owner: [0, 0, 0, 0] for owner in expected}
    totals[b''] = [0, 0, 0, 0]
    kinds, entries, reasons = Counter(), Counter(), Counter()
    gaps = empty = stopped_ops = bands = 0
    previous_band = -1
    cursor = TEXT_BEGIN
    rows = {}
    for line in stream:
        fields = line.rstrip(b'\n').split(b'\t')
        address, width, operations, owner, _, kind, _, reason = fields
        va, size, ops = int(address, 16), int(width), int(operations)
        if not (cursor <= va and 1 <= size <= 15 and va + size <= TEXT_END and ops >= 0 and kind in KINDS):
            raise ValueError(f'invalid site at {va:#x}')
        band = va & -BAND
        if band != previous_band:
            bands += 1
            previous_band = band
        if cursor != va:
            require(next(intervals, None) == (cursor, va), 'gap and site boundaries differ')
            gaps += 1
        cursor = va + size
        empty += ops == 0
        kinds[kind] += 1
        if address == owner:
            entries[kind] += 1
        counts = totals[owner]
        counts[0] += size
        counts[1] += 1
        counts[2] += ops
        if kind == b'stop':
            if not reason.strip():
                raise ValueError(f'unnamed stop at {va:#x}')
            counts[3] += 1
            stopped_ops += ops
            reasons[reason] += 1
        elif reason and kind != b'service':
            raise ValueError(f'unexpected reason at {va:#x}')
        if address in points:
            rows[va] = dict(zip(FIELDS, (s.decode('ascii') for s in fields), strict=True))
    if cursor != TEXT_END:
        require(next(intervals, None) == (cursor, TEXT_END), 'final gap differs')
        gaps += 1
    require(next(intervals, None) is None, 'unexpected gaps')
    decoded, instructions, ops, stops = map(sum, zip(*totals.values()))
    orphan = dict(zip(('decoded_bytes', 'instructions', 'ops', 'stops'), totals.pop(b''), strict=True))
    require(totals == expected and sum(entries.values()) == len(expected), 'function counts or entries disagree')
    require(stops > 0, 'no explicit stop evidence')
    affected = sum(row[3] > 0 for row in totals.values())
    export = dict(instructions=instructions, ops=ops, decoded_bytes=decoded, empty_ops=empty, bands=bands)
    audit = dict(ok=True, functions=len(expected), export=export, orphans=orphan, stops=stops,
                 stopped_ops=stopped_ops, kinds={k.decode(): n for k, n in kinds.items()},
                 entry_kinds={k.decode(): n for k, n in entries.items()},
                 gaps=dict(intervals=gaps, bytes=TEXT_END - TEXT_BEGIN - decoded, sha256_checked=True))
    return audit, affected, {k.decode('ascii'): n for k, n in reasons.items()}, rows


def check_counts(stats, report, measured, affected, reasons):
    same(measured['export'], EXPORT_TOTALS, 'wrong corrected-export totals')
    same(report, dict(measured, scope=AUDIT_SCOPE, cli='audit_whole.py EXPORT GENERATED [--image IMAGE]'),
         'independent audit mismatch')
    counts = {key: EXPORT_TOTALS[key] for key in ('instructions', 'ops', 'decoded_bytes')}
    expect = dict(image=PINS['client'], listing=PINS['listing'], entry=ENTRY, functions=measured['functions'],
                  **counts, unlisted_bytes=measured['gaps']['bytes'], gaps=measured['gaps']['intervals'],
                  orphan_instructions=measured['orphans']['instructions'], blocks=stats['blocks'],
                  instruction_bodies=stats['instruction_bodies'], kinds=measured['kinds'], functions_with_stops=affected,
                  stops=reasons, sources=SOURCES)
    same(stats, expect, 'program counts, sources or explicit stop histogram disagree')


def map_counts(stream, expected):
    symbols = {}
    for line in stream:
        match = SYMBOL.match(line)
        if match:
            rva, name = match.groups()
            # The map repeats a definition at the same RVA for referencing objects.
            require(symbols.setdefault(name, rva) == rva, 'conflicting link symbol addresses')
    functions = {name for name in symbols if name.startswith(b'fn_')}
    require(functions == {f'fn_{int(owner, 16):08x}'.encode('ascii') for owner in expected}, 'link function set')
    ops = sum(name.startswith(b'op_') for name in symbols)
    require(ops > 0, 'missing linked operations')
    entry_name = f'fn_{int(ENTRY, 16):08x}'.encode('ascii')
    return dict(functions=len(functions), blocks=len(symbols) - ops, operation_bodies=ops, entry=ENTRY,
                entry_symbol_rva='0x' + symbols[entry_name].decode('ascii'))


def check_link(receipt, stats, linked, image):
    same([stats['functions'], stats['blocks'], stats['instruction_bodies'], stats['entry']],
         [linked['functions'], linked['blocks'], linked['operation_bodies'], linked['entry']], 'link map counts')
    imports = receipt['imports']
    require(isinstance(imports, dict) and imports and all(
        dll and isinstance(names, list) and names and all(isinstance(n, str) and n for n in names)
        for dll, names in imports.items()), 'missing import ledger')
    require(image['bytes'] > 0, 'empty executable')
    same(receipt, dict(linked, **image, imports=imports, scope=LINK_SCOPE), 'link receipt or executable mismatch')


def startup_points(start, policy):
    require(set(start) == {'entry_va', 'native_review', 'scope', 'frontier', 'checkpoint_review', 'script_review'}
            and start['scope'] == START_SCOPE and start['entry_va'] == ENTRY, 'unexpected startup evidence')
    points = {hex(int(r['primary_va'], 16)).encode() for r in policy if r['image'] == 'sho'}
    frontier = start['frontier']
    require(set(frontier) == {'states', 'max_states', 'max_depth', 'truncated', 'cut_edges', 'first_stops'}
            and frontier['truncated'] is False and not frontier['cut_edges'] and frontier['first_stops'],
            'missing or incomplete entry frontier')
    for script in start['script_review']:
        require(set(script) == {'rank', 'script', 'record_file_offset', 'qualified_scope', 'review_phase', 'evidence'}
                and all(set(row) == {'line', 'candidate_phases', 'offset_target_pairs', 'review_context'}
                        for row in script['evidence']), 'non-static script evidence')
    for phase in start['native_review']:
        require(set(phase) == {'name', 'entry', 'review_only', 'states', 'truncated', 'first_stops', 'stop_count'}
                and phase['review_only'] is True, 'review root treated as an observation')
    for phase in [frontier, *start['native_review']]:
        for stop in phase.get('first_stops', []):
            require(set(stop) == STOP_KEYS
                    and type(stop['steps']) is int and stop['steps'] >= 0, 'unexpected stop evidence')
            points.add(stop['va'].encode('ascii'))
    return points


def check_stops(start, policy, rows):
    checkpoints = {r['id']: r for r in start['checkpoint_review']}
    require(len(checkpoints) == len(start['checkpoint_review']) == len(policy), 'checkpoint count')
    for source in policy:
        item = checkpoints[source['id']]
        require(item.keys() <= source.keys() | {'rank', 'mapping', 'entry_walk_steps', 'site'},
                'non-static checkpoint evidence')
        same({k: item[k] for k in source}, source, 'stale checkpoint policy')
        if source['image'] == 'sho':
            row = rows.get(int(source['primary_va'], 16))
            same(item['site'], row, 'checkpoint site mismatch')
            if row and source['if_presented'] != 'reached':
                require(row['kind'] == 'stop' and row['reason'] == 'offline:' + source['id'], 'lost policy stop')
    for phase in [start['frontier'], *start['native_review']]:
        for stop in phase.get('first_stops', []):
            row = rows[int(stop['va'], 16)]
            same({key: stop[key] for key in FIELDS}, row, 'stale startup stop')
            require(stop['kind'] == 'stop' and stop['cause'] in ('emitted-stop', 'policy-gated', 'policy-unsupported'),
                    'entry or review stop is not explicit')
    return [{k: s[k] for k in ('va', 'reason', 'steps')} for s in start['frontier']['first_stops']]


def inspect(repo, root, extra=()):
    evidence = {}

    def read(name):
        raw = regular(root, name).read_bytes()
        evidence[name] = sha(raw)
        return load(raw)

    receipt = read('generated/generated.json')
    require(set(receipt) == {'inputs', 'files'}, 'generation receipt fields')
    policy = inputs(repo, receipt['inputs'], extra)
    generated_files(root, receipt['files'])
    stats = read('generated/program.json')
    start = read('checks/startup.json')
    points = startup_points(start, policy)
    with (regular(repo, EXPORT + '/functions.tsv').open(encoding='utf-8', newline='') as source,
          (root / 'generated/functions.tsv').open(encoding='utf-8', newline='') as generated):
        expected = owners(source, generated)
    with ((root / 'generated/sites.tsv').open('rb') as sites,
          (root / 'generated/gaps.tsv').open('rb') as gaps,
          (root / 'generated/unlisted.bin').open('rb') as unlisted,
          (repo / CLIENT).open('rb') as client,
          mmap.mmap(client.fileno(), 0, access=mmap.ACCESS_READ) as image_data):
        measured, affected, reasons, rows = recount(sites, expected, points, gap_ranges(gaps, unlisted, image_data))
    check_counts(stats, read('checks/audit.json'), measured, affected, reasons)
    stops = check_stops(start, policy, rows)
    link_map = regular(root, 'build/skyrace-offline.map')
    evidence['build/skyrace-offline.map'] = digest(link_map)
    with link_map.open('rb') as stream:
        linked = map_counts(stream, expected)
    exe = regular(root, 'build/skyrace-offline.exe')
    image = dict(bytes=exe.stat().st_size, sha256=digest(exe))
    check_link(read('checks/link.json'), stats, linked, image)
    return dict(schema=SCHEMA, status=BLOCKED, **NO_LAUNCH,
                scope='Static receipt agreement; no execution, semantic, import-policy or isolation proof.',
                inputs=receipt['inputs'], evidence_sha256=evidence, generated_files=len(GENERATED),
                sites_sha256=receipt['files']['sites.tsv'], counts=measured, functions_with_stops=affected,
                entry_stop_candidates=stops, link=dict(linked, **image))


def record(report):
    same({key: report[key] for key in NO_LAUNCH}, NO_LAUNCH, 'launch evidence is not admissible')
    require(report['schema'] == SCHEMA and report['status'] == BLOCKED, 'not a blocked W4 static report')
    return dict(record=report, replay_sha256=sha(encoded(report)))


def verify(snapshot, pin, current):
    require(isinstance(pin, str) and re.fullmatch('[0-9a-f]{64}', pin), 'independent replay pin required')
    require(snapshot['replay_sha256'] == pin == sha(encoded(snapshot['record'])), 'untrusted replay record')
    same(snapshot, record(current), 'static replay drift')
    return dict(ok=True, replay_verified=True, replay_sha256=pin, status=current['status'], **NO_LAUNCH)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--repo', type=Path, required=True, help='checkout root')
    cli.add_argument('--whole', type=Path, help='W4 artifact root (default: REPO/' + WHOLE + ')')
    cli.add_argument('--compiler-source', action='append', default=[], metavar='TOOLS_RELATIVE_PATH',
                     help='additional reviewed compiler input in the generation receipt; repeat as needed')
    mode = cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--record', action='store_true')
    mode.add_argument('--replay', type=Path)
    cli.add_argument('--pin', help='independently retained replay_sha256 of the canonical record')
    args = cli.parse_args()
    try:
        require((args.pin is None) == args.record, 'supply --pin only and always with --replay')
        repo = args.repo.resolve(strict=True)
        root = (args.whole or repo / WHOLE).resolve(strict=True)
        current = inspect(repo, root, args.compiler_source)
        result = record(current) if args.record else verify(load(args.replay.read_bytes()), args.pin, current)
    except (OSError, ValueError, KeyError, TypeError, AttributeError, csv.Error, RecursionError) as error:
        print(json.dumps(dict(ok=False, status='invalid_static_evidence', replay_verified=False,
                              launch_clearance=False, error=str(error)), sort_keys=True))
        return 1
    print(json.dumps(result, indent=2, sort_keys=True))
    return 0


if __name__ == '__main__':
    sys.exit(main())
