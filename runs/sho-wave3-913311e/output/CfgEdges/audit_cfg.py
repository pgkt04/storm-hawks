"""Bounded comparison of CFG classifications with W0 bodies and W2 transfer metadata."""

import argparse
from bisect import bisect_left
from collections import Counter
import csv
import gzip
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from cfg_edges import check_region


def records(path):
    with path.open(encoding='utf-8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def sample(listing, bands):
    rows = []
    with listing.open('rb') as f:
        for record in records(Path(str(listing) + '.tsv')):
            band = int(record['band_va'], 0)
            if band not in bands:
                continue
            f.seek(int(record['file_offset']))
            lines = gzip.decompress(f.read(int(record['compressed_bytes']))).splitlines()
            if len(lines) != int(record['instructions']):
                raise ValueError(f'bad row count for {band:#x}')
            rows.extend(map(json.loads, lines))
    return rows


def summarize(w0, w2):
    bands = {0x400000, 0x420000, 0x620000}
    rows = sample(w2 / 'export/indexed/sho.text.jsonl.gz', bands)
    starts = [r[0] for r in rows]
    if {v & ~65535 for v in starts} != bands or any(a >= b for a, b in zip(starts, starts[1:])):
        raise ValueError('missing or unordered indexed bands')
    kinds, resolutions, reasons, pairs = Counter(), Counter(), Counter(), Counter()
    totals = Counter()
    witnesses = {}
    transfers = {}
    selected = set()
    for record in records(w0 / 'client-functions.tsv'):
        entry = int(record['entry_va'], 16)
        if entry & ~65535 not in bands:
            continue
        spans = []
        for fragment in record['inclusive_ranges'].split(';'):
            a, b = (int(v, 16) for v in fragment.split('-'))
            spans.append((a, b + 1))
        if any((a & ~65535) != (entry & ~65535) or (b-1) >> 16 != entry >> 16 for a, b in spans):
            totals['excluded_cross_band'] += 1
            continue
        body = [rows[i] for a, b in spans for i in range(bisect_left(starts, a), bisect_left(starts, b))]
        report = check_region(body, ranges=spans, entry=entry)
        selected.add(f'{entry:08x}')
        totals['regions'] += 1
        totals['fragments'] += len(spans)
        totals['rows'] += len(body)
        totals['bytes'] += sum(r[1] for r in body)
        totals['holes'] += len(report['holes'])
        totals['bad_entries'] += report['entry_resolution'] != 'row'
        totals['unreached'] += len(report['unreached'])
        kinds.update(report['kinds'])
        resolutions.update(report['resolutions'])
        for edge in report['edges']:
            k = edge['kind']
            v = edge['site']
            pairs[k + ':' + edge['resolution']] += 1
            if k == 'unknown':
                reasons[edge['reason']] += 1
            if k not in ('unknown', 'fallthrough', 'branch_false', 'resume_if_returned'):
                if v in transfers:
                    raise ValueError(f'duplicate modeled transfer {v:#x}')
                transfers[v] = (k, edge['target'])
            if v in (0x401019, 0x40101d, 0x40102b, 0x401060, 0x4010f2, 0x401212,
                     0x401be8, 0x405621, 0x421440, 0x62e115):
                witnesses.setdefault(f'{v:08x}', []).append(edge)
    # Compare only native J*, CALL, RET and traps; these have distinct op vs mnemonic semantics.
    reference = {}
    codes = {'BRANCH': 'jump', 'CBRANCH': 'branch_taken', 'BRANCHIND': 'indirect_jump',
             'CALL': 'call', 'CALLIND': 'indirect_call', 'RETURN': 'return'}
    for r in records(w2 / 'derived/inventory/flow_sites.tsv'):
        va = int(r['site_va'], 16)
        if va > starts[-1]:
            break
        if r['source_w0'] not in selected:
            continue
        m = r['insn']
        if m == 'INT3':
            reference[va] = ('trap', None)
        elif m.startswith('J') or m in ('CALL', 'RET'):
            dest = int(r['target_va'], 16) if r['target_class'] == 'direct-ram' else None
            reference[va] = (codes[r['op']], dest)
    mismatches = {f'{v:08x}': [reference.get(v), transfers.get(v)]
                  for v in reference.keys() | transfers.keys() if reference.get(v) != transfers.get(v)}
    return dict(bands=sorted(bands), band_rows=len(rows), totals=totals, kinds=kinds,
                resolutions=resolutions, combinations=pairs, unknown_reasons=reasons,
                native_reference=len(reference), mismatches=mismatches, witnesses=witnesses)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('w0_output', type=Path)
    parser.add_argument('w2_root', type=Path)
    args = parser.parse_args()
    result = summarize(args.w0_output, args.w2_root)
    print(json.dumps(result, indent=2, sort_keys=True))
    raise SystemExit(int(bool(result['mismatches'])))
