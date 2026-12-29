"""Static W14 ROL/ROR census. Run from the source root; writes no translated code."""
from bisect import bisect_right
from collections import Counter
import csv
import gzip
import hashlib
import json
from pathlib import Path
import sys

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path('tools/lift/whole').resolve()),
                str(Path('tools/lift/integer').resolve())]
import emit
import rotate_shapes

EXPORT = Path('runs/sho-methods-913311e/approved/export')
SITES = Path('runs/sho-crt-edges-913311e/generated/sites.tsv')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
MAP = EXPORT / 'functions.tsv'
LISTING = EXPORT / 'indexed/sho.text.jsonl.gz'
WIDTHS = EXPORT / 'indexed/sho.text.jsonl.gz.widths'
HASHES = {SITES: '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a',
          MAP: 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
          IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
          LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
          WIDTHS: 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'}


def census():
    for path, digest in HASHES.items():
        with path.open('rb') as f:
            emit.require(hashlib.file_digest(f, 'sha256').hexdigest() == digest, str(path))
    with MAP.open(encoding='utf-8', newline='') as f:
        spans = sorted((lo, hi, int(r['entry_va'], 16)) for r in csv.DictReader(f, delimiter='\t')
                       for lo, hi in emit.bounds(r))
    starts = [lo for lo, _, _ in spans]
    sites = {}
    with SITES.open(encoding='ascii') as ledger:
        for line in ledger:
            if '\tROL\t' not in line and '\tROR\t' not in line:
                continue
            pc, size, n, owner, form, kind, target, reason = line.rstrip('\n').split('\t')
            va, size = int(pc, 16), int(size)
            lo, hi, entry = spans[bisect_right(starts, va) - 1]
            emit.require(lo <= va and va + size <= hi and entry == int(owner, 16), 'owner mismatch')
            emit.require((kind, target, reason) == ('stop', '', 'instruction:' + form), 'different boundary')
            emit.require(va not in sites, 'duplicate site')
            sites[va] = (size, int(n), form, owner)
    image, selectors = IMAGE.read_bytes(), WIDTHS.read_bytes()
    totals, owners, encodings, immediates = Counter(), Counter(), Counter(), Counter()
    cursor = 0
    with gzip.open(LISTING, 'rb') as listing:
        for line in listing:
            start = cursor
            cursor += line.count(b'["space",')
            if b'"ROL"' not in line and b'"ROR"' not in line:
                continue
            row = json.loads(line)
            va, size, form, ops = row
            size14, n, form14, owner = sites.pop(va)
            emit.require((size, len(ops), form) == (size14, n, form14) and cursor == start, 'listing mismatch')
            raw = image[va - emit.BASE:va - emit.BASE + size]
            body = rotate_shapes.lower(row, image, selectors[start:cursor])
            direction = {'ROL': 'left', 'ROR': 'right'}[form]
            count = raw[2] if size == 3 else 1
            dst = 4 * (raw[1] % 8)
            expected = f'rotate_reg<Rotate::{direction},4>(s,{dst},{count:#x}u);'
            emit.require(body == [expected, 's.retire();'], 'wrong helper call')
            totals[form] += 1
            owners[owner] += 1
            encodings[f'{raw[0]:02x} /{(raw[1] >> 3) & 7} mod={raw[1] >> 6} ops={n}'] += 1
            if size == 3:
                immediates[f'{form} {count:#04x}'] += 1
    emit.require(not sites and cursor == len(selectors), 'ledger sites or selectors left over')
    return {'sha256': {p.as_posix(): h for p, h in HASHES.items()}, 'selector_cursor': cursor,
            'rotate_selectors': 0, 'accepted': totals, 'owners': owners, 'encodings': encodings,
            'literal_immediates': immediates}


if __name__ == '__main__':
    print(json.dumps(census(), sort_keys=True, indent=2))
