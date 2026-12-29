"""Join complete inspection spans without promoting a partial trial or authorizing a switch."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import json
import os
from pathlib import Path
import struct
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import detached
from detached import bindings, ensure, gap_packets, generate
from helper_views import PARENT
from listing import tail_windows as landings


ROOT = landings.ROOT
BASE = gap_packets.BASE
ROSTER = '35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
SCOPE = 'detached-mixed-only'
TRIALS = (('w42-trial', detached.BASELINE/'trial', gap_packets.INDEX_SHA),
          ('w46-trial', ROOT/'trial', landings.FIRST),
          ('w46-second', ROOT/'second', landings.SECOND_INDEX),
          ('w46-last', ROOT/'last', 'bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500'))
LISTED = 'w42-listed'
INDEXED = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
TABLE_HASH = '8ce3c653fdd2f7864b611895e8d5aec24b3f5915b1a70b69b113cb25e7a70965'
PROVENANCE = 'cc5d78c6d6ecfc9bcc0c68d13d66e17b3121899cb303df6c50ae73b9eebfbecd'


def bounds(raw):
    result = {}
    previous = 0
    for r in bindings.rows(raw):
        start, last = (int(q, 16) for q in r['ranges'].split('-'))
        ensure(r['entry'] == hex(start) and previous <= start <= last, 'unordered or overlapping review ranges')
        previous = result[start] = last+1
    return result


def indexed(bands):
    """Read only requested original gzip members, preserving the global selector offset."""
    folder = detached.BASELINE/'export/indexed'
    bindings.checked(folder/'index.json', INDEXED)
    offsets = {int(r['band_va'], 16): int(r['widths_offset']) for r in bindings.rows(
        bindings.checked(folder/'sho.text.jsonl.gz.tsv', generate.typed_windows.INDEX))}
    selectors = bindings.checked(folder/'sho.text.jsonl.gz.widths', generate.boot.WIDTH_SHA)
    previous, cursor = None, 0
    for pc, line in generate.integer.listing(folder, bands):
        band = pc & ~65535
        if previous != band:
            cursor = offsets[band]
            previous = band
        end = cursor + line.count(b'["space",')
        yield pc, line, selectors[cursor:end]
        cursor = end


def join(spans, records, image):
    """Require a gapless one-to-one cover, including every borrowed return path."""
    starts = list(spans)
    expected = dict.fromkeys(starts, 0)
    selected, evidence = {}, ['pc\tentry\tsource\torigin\tbytes\twidths\n']
    for origin, row, widths, raw, source in records:
        pc, size = row[:2]
        j = bisect_right(starts, pc)-1
        ensure(j >= 0 and pc not in selected, 'duplicate or extraneous record')
        entry = starts[j]
        ensure(1 <= size <= 15 and pc+size <= spans[entry] and
               len(raw) == size and image[pc-BASE:pc-BASE+size] == raw, 'mixed extent or PE byte mismatch')
        ensure((origin is None) == (source == LISTED) and (origin is None or entry <= origin <= pc),
               'wrong source domain or packet start')
        gap_packets._typed(row, widths)
        selected[pc] = (entry, row, widths, raw, source, origin)
    for pc, (entry, _, widths, raw, source, origin) in sorted(selected.items()):
        ensure(pc == entry+expected[entry], 'duplicate coverage, overlap or missing fragment')
        expected[entry] += len(raw)
        origin_text = '' if origin is None else hex(origin)
        evidence.append(f'{pc:#x}\t{entry:#x}\t{source}\t{origin_text}\t{raw.hex()}\t{widths.hex()}\n')
    ensure(all(start+expected[start] == end for start, end in spans.items()), 'incomplete mixed extent')
    return selected, ''.join(evidence).encode('ascii')


def inputs(spans, image):
    starts = list(spans)

    def contains(pc):
        i = bisect_right(starts, pc)-1
        return i >= 0 and pc < spans[starts[i]]

    for source, folder, pin in TRIALS:
        index = json.loads(bindings.checked(folder/'index.json', pin))
        ensure(index['authorized'] is False and index['rollback_verified'] is True and
               not index['held'] and index['image'] == bindings.IMAGE, 'unverified predecessor')
        data = bindings.checked(folder/'packets.jsonl', index['packets'])
        ensure(data.count(b'\n') == index['rows'], 'trial record count mismatch')
        for line in data.splitlines():
            origin, row, tape, raw = json.loads(line)
            if contains(row[0]):
                # A trial can be incomplete. The selected extent must include all
                # reported components, not only those decoded in this request.
                body = index['bodies'][hex(origin)]
                entry = starts[bisect_right(starts, origin)-1]
                ensure(all(entry <= a < b <= spans[entry] for a, b in body['ranges']), 'clipped original component')
                yield origin, row, bytes.fromhex(tape), bytes.fromhex(raw), source
            else:
                ensure(source == 'w42-trial' and not contains(origin), 'trial is only partially represented')
    bands = {band for start, end in spans.items() for band in range(start & ~65535, end, 65536)}
    for pc, line, widths in indexed(bands):
        if contains(pc):
            row = json.loads(line)
            yield None, row, widths, image[pc-BASE:pc-BASE+row[1]], LISTED


def table_record(pc, cases, image):
    entry, row, widths, raw, _, _ = cases[pc]
    ensure(row[1:3] == [7, 'JMP'] and widths == b'\x04' and raw[:2] == b'\xff\x24' and
           raw[2] in (0x85, 0x95), 'unreviewed indirect form')
    reg = (raw[2] >> 3 & 7)*4
    table = int.from_bytes(raw[3:], 'little')
    scale, ptr, word = ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
    ensure(row[3] == [['INT_MULT', scale, [['register', reg, 4], ['const', 4, 4]]],
                      ['INT_ADD', ptr, [['const', table, 4], scale]],
                      ['LOAD', word, [['space', 'ram', 0], ptr]], ['BRANCHIND', None, [word]]],
           'table or index operand changed')
    ja = pc-2 if pc-2 in cases else pc-6
    _, branch, tape, encoded, *_ = cases[ja]
    ensure(branch[2] == 'JA' and branch[0]+branch[1] == pc and cases[ja][0] == entry, 'missing unsigned bound')
    default = landings.transfer(branch, tape, encoded)
    compare = ja-3
    if ja-1 in cases:
        # This POP is not ignorable padding. Its original EBX write, stack
        # adjustment and load remain separate from the comparison and branch.
        packet = cases[ja-1]
        ensure(packet[0] == entry and packet[1][2] == 'POP' and packet[2:4] == (b'\x08', b'\x5b') and
               packet[1][3][-1][1] == ['register', 12, 4], 'intervening instruction is not the recorded POP')
        compare -= 1
    head, cmp_row, tape, encoded, *_ = cases[compare]
    ensure(head == entry and cmp_row[2] == 'CMP' and not tape and encoded == bytes([0x83, 0xf8+reg//4, 5]) and
           cmp_row[3][0][2] == [['register', reg, 4]] and
           cmp_row[3][1][0] == 'INT_LESS' and cmp_row[3][1][2][1] == ['const', 5, 4], 'different table ceiling')
    ensure(BASE <= table <= BASE+len(image)-24 and not any(b in cases for b in range(table, table+24)),
           'branch table is not separate data')
    targets = struct.unpack_from('<6I', image, table-BASE)
    ensure(all(t in cases and cases[t][0] == entry for t in (*targets, default)), 'target is not an exact local case')
    values = (pc, entry, compare, ja, default, reg, table)
    return '\t'.join(map(hex, values)) + '\t' + ','.join(map(hex, targets))+'\n'


def emit(destination):
    ensure(not os.path.lexists(destination), 'use a fresh mixed inspection directory')
    image = bindings.checked(generate.REPO/'Storm Hawks Sky Race/dev/game/sho.exe', bindings.IMAGE)
    spans = bounds(bindings.checked(ROOT/'inspection.tsv', ROSTER))
    cases, proof = join(spans, inputs(spans, image), image)
    ensure(generate.digest(proof) == PROVENANCE, 'different literal provenance')
    indirect = sorted(pc for pc, (_, row, *_) in cases.items() if row[3] and row[3][-1][0] == 'BRANCHIND')
    tables = ('pc\tentry\tcmp\tja\tdefault\treg\ttable\ttargets\n' + ''.join(
        table_record(pc, cases, image) for pc in indirect)).encode('ascii')
    ensure(generate.digest(tables) == TABLE_HASH, 'changed guard, data, arm order or default')
    base = detached.BASELINE
    active = bindings.snapshot(base, detached.INDEX)
    layout = generate.Layout(bindings.rows(bindings.checked(base/'export/functions.tsv', detached.OWNERS)))
    gaps = [(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in bindings.rows(active('gaps.tsv'))]
    gap_starts = [a for a, b in gaps]
    for pc, (_, row, _, _, source, _) in cases.items():
        i = bisect_right(gap_starts, pc)-1
        if source != LISTED:
            ensure(i >= 0 and pc+row[1] <= gaps[i][1], 'trial overlaps listed bytes')
        else:
            ensure(i < 0 or pc >= gaps[i][1], 'missing predecessor location')
    policy = generate.security_stops(generate.REPO/'tools/offline/checkpoints.tsv')
    compiler = generate.Compiler(layout, image, policy, generate.import_names(image))
    records = ((pc, json.dumps(row, separators=(',', ':')).encode('ascii')+b'\n', widths)
               for pc, (_, row, widths, *_) in sorted(cases.items()))
    files = detached.translate(compiler, records, [(a, b, a, b) for a, b in spans.items()])
    files.update({'provenance.tsv': proof, 'tables.tsv': tables})
    held = {int(r['va'], 16) for r in bindings.rows(files['sites.tsv']) if r['kind'] == 'stop'}
    ensure(set(indirect) <= held and not compiler.switches, 'indexed transfer activated')
    report = dict(schema=1, scope=SCOPE, runtime_authority=False, linked=False, predecessor_index=detached.INDEX,
                  roster=ROSTER, owners=detached.OWNERS, trials=[p for _, _, p in TRIALS],
                  files={name: generate.digest(data) for name, data in files.items()}, entries=len(spans),
                  rows=len(cases), kinds=compiler.kinds, stops=compiler.stops, kernels=len(compiler.used))
    manifest = (json.dumps(report, sort_keys=True, indent=2)+'\n').encode('ascii')
    with TemporaryDirectory(dir=destination.parent) as tmp:
        stage = Path(tmp)/'sources'
        stage.mkdir()
        for name, data in files.items():
            (stage/name).write_bytes(data)
        (stage/'manifest.json').write_bytes(manifest)
        stage.rename(destination)
    return dict(manifest_sha256=generate.digest(manifest), **report)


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


def lookup(folder, pin, name):
    meta = json.loads(bindings.checked(folder/'manifest.json', pin))
    ensure(meta['scope'] == SCOPE and not meta['linked'] and not meta['runtime_authority'] and
           meta['predecessor_index'] == detached.INDEX and meta['roster'] == ROSTER and
           meta['files']['tables.tsv'] == TABLE_HASH and meta['files']['provenance.tsv'] == PROVENANCE,
           'wrong mixed inspection authority')
    source = {k: bindings.checked(folder/k, meta['files'][k]) for k in
              ('review.cpp', 'sites.tsv', 'locations.tsv', 'provenance.tsv', 'tables.tsv')}
    labels = bindings.rows(bindings.checked(bindings.LABELS/'labels.tsv', bindings.LABEL_SHA))
    roles = [r for r in labels if r['role'] == 'slot' and r['scope']+'.'+r['name'] == name]
    roots = {r['target'] for r in roles}
    locations = {r['pc']: r for r in bindings.rows(source['locations.tsv'])}
    entries = {r['entry'] for r in locations.values()}
    selected = roots & entries
    wrappers = []
    parent = detached.REVIEW/'sources'
    if roots - entries:
        files = json.loads(bindings.checked(parent/'manifest.json', PARENT))['files']
        bindings.checked(parent/'review.cpp', files['review.cpp'])
        calls = bindings.rows(bindings.checked(parent/'sites.tsv', files['sites.tsv']))
        lines = bindings.rows(bindings.checked(parent/'locations.tsv', files['locations.tsv']))
        for row, domain in zip(calls, lines, strict=True):
            ensure(domain['pc'] == row['va'], 'incorrect wrapper line')
            if (domain['entry'] in roots and row['kind'] == 'branch' and
                    row['mnemonic'] == 'JMP' and row['target'] in entries):
                selected.add(row['target'])
                wrappers.append(dict(origin=domain['entry'], pc=row['va'], line=int(domain['line']), target=row['target']))
    ensure(selected, 'no exact mixed slot or wrapper')
    sites = list(bindings.rows(source['sites.tsv']))
    # Reference closure only. Never follow a call as if it returned.
    refs = defaultdict(list)
    for site in sites:
        if site['mnemonic'] == 'CALL' and site['target'] in entries:
            refs[locations[site['va']]['entry']].append(site)
    todo = list(selected)
    while todo:
        for call in refs[todo.pop()]:
            if call['target'] not in selected:
                selected.add(call['target'])
                todo.append(call['target'])
    packets = {entry: dict(line=int(locations[entry]['line']), kinds=Counter(), stops=[], tables=[])
               for entry in sorted(selected)}
    for site in sites:
        loc = locations[site['va']]
        if loc['entry'] in selected:
            packet = packets[loc['entry']]
            packet['kinds'][site['kind']] += 1
            if site['kind'] == 'stop':
                packet['stops'].append(dict(pc=site['va'], line=int(loc['line']), reason=site['reason'], target=site['target']))
    for row in bindings.rows(source['tables.tsv']):
        if row['entry'] in selected:
            packet = packets[row['entry']]
            packet['tables'].append(dict(**row, lines=[int(locations[t]['line']) for t in row['targets'].split(',')]))
    return dict(name=name, scope=SCOPE, runtime_authority=False, labels=roles, source=(folder/'review.cpp').as_posix(),
                wrapper_source=(detached.REVIEW/'sources/review.cpp').as_posix(), wrappers=wrappers, packets=packets)


if __name__ == '__main__':
    main()
