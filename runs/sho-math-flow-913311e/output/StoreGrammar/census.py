"""Pinned W17/W18 FISTP ownership/bytes/typed identity check. Outputs per-site TSV only."""
import csv
import gzip
import hashlib
import json
import sys
from collections import Counter
from pathlib import Path


ROOT = Path(sys.argv[1]).resolve()
WORK = Path(__file__).resolve().parent
sys.path[:0] = [str(WORK), str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
from store_integer_shape import decode


CLIENT = ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe'
EXPORT = ROOT / 'runs/sho-shutdown-913311e/export'
FUNCTIONS = EXPORT / 'functions.tsv'
LISTING = EXPORT / 'indexed/sho.text.jsonl.gz'
WIDTHS = LISTING.with_suffix('.gz.widths')
SITES = ROOT / 'runs/sho-lifetime-913311e/generated/sites.tsv'
INPUTS = {CLIENT: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
          FUNCTIONS: '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
          LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
          WIDTHS: 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
          SITES: '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806'}


def need(test, message):
    if not test:
        raise ValueError(message)


def main():
    for path, digest in INPUTS.items():
        with path.open('rb') as stream:
            need(hashlib.file_digest(stream, 'sha256').hexdigest() == digest, f'wrong input {path}')
    image = CLIENT.read_bytes()
    widths = WIDTHS.read_bytes()
    stops = {}
    with SITES.open('rb') as stream:
        for line in stream:
            if b'\tFISTP\t' in line:
                va, size, ops, owner, form, kind, dest, reason = line.decode('ascii').rstrip('\r\n').split('\t')
                need((form, kind, dest, reason) == ('FISTP', 'stop', '', 'instruction:FISTP'), 'wrong control')
                pc = int(va, 16)
                need(pc not in stops, 'duplicate control')
                stops[pc] = int(size), int(ops), int(owner, 16)
    owners = {owner for _, _, owner in stops.values()}
    ranges = {}
    with FUNCTIONS.open(encoding='ascii', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            owner = int(row['entry_va'], 16)
            if owner in owners:
                need(owner not in ranges, 'duplicate owner')
                ranges[owner] = [tuple(int(s, 16) for s in interval.split('-'))
                                 for interval in row['inclusive_ranges'].split(';')]
    need(owners == ranges.keys(), 'missing owner')
    rows = []
    envelopes = Counter()
    selectors = 0
    with gzip.open(LISTING, 'rb') as stream:
        for line in stream:
            start = selectors
            selectors += line.count(b'["space",')
            if b',"FISTP",[' not in line:
                continue
            row = json.loads(line)
            va, size, _, ops = row
            nbytes, count, owner = stops.pop(va)
            need((nbytes, count) == (size, len(ops)), 'listing/control disagreement')
            need(any(lo <= va and va + size-1 <= hi for lo, hi in ranges[owner]), 'cross-owner extent')
            data = image[va-0x400000:va-0x400000+size]  # pinned .text RVA == raw offset
            sidecar = widths[start:selectors]
            plan = decode(row, data, sidecar)  # structural equality only; no calls to generated code
            envelopes[data[:3].hex()] += 1
            rows.append((f'{va:#x}', f'{owner:#x}', data.hex(), plan.width, f'{plan.address.disp:#x}',
                         start, sidecar.hex(), plan.fip_op, plan.round_op, ','.join(map(str, plan.pop_ops)),
                         plan.trunc_op, plan.memory_op))
    need(selectors == len(widths) and not stops, 'incomplete listing/sidecar cross-check')
    need(envelopes == {'df7c24': 120, 'dfbc24': 2, 'df3c24': 1, 'db5c24': 7}, 'wrong form census')
    # Publish rows only after every join, digest, shape and cardinality check has succeeded.
    print('va\towner\tbytes\twidth\tdisp_u32\tselector_offset\tselector_width\tfip\tround\tpop_ordinals\ttrunc\tstore')
    for r in rows:
        print(*r, sep='\t')
    print(f'{len(rows)} records; {len(owners)} owners; {selectors} selector bytes; {dict(envelopes)}', file=sys.stderr)


if __name__ == '__main__':
    main()
