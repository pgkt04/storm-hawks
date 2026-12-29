"""Private static W6 shape census; optional post-integration sites.tsv cross-check."""
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
from pathlib import Path
import sys

ROOT = Path.cwd()
W6 = ROOT / 'runs/sho-init-913311e'
LISTING = W6 / 'export/indexed/sho.text.jsonl.gz'
sys.path[:0] = [str(Path(__file__).resolve().parent), str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
import compare_shape
from emit import BASE, bounds


FILES = {
    'image': (ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe',
              '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'listing': (LISTING, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'widths': (LISTING.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'),
    'sites': (W6 / 'generated/sites.tsv', 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20'),
    'owners': (W6 / 'export/functions.tsv', 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'),
}


def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def sites(path, *, control):
    found = {}
    with path.open('rb') as src:
        for line in src:
            if b'COMISS\t' not in line:
                continue
            pc, size, n, owner, form, kind, target, reason = line.decode('ascii').rstrip('\r\n').split('\t')
            if form not in ('COMISS', 'UCOMISS'):
                continue
            expected = ('stop', '', 'instruction:' + form) if control else ('native', '', '')
            va = int(pc, 16)
            if va in found or (kind, target, reason) != expected:
                raise ValueError(f'unexpected disposition at {pc} in {path}')
            found[va] = int(size), int(n), int(owner or '0', 16), form
    return found


def audit(candidate=None):
    pins = {}
    for name, (path, pin) in FILES.items():
        pins[name] = digest(path)
        if pins[name] != pin:
            raise ValueError(f'incorrect W6 input {path}')
    stops = sites(FILES['sites'][0], control=True)
    if candidate is not None:
        if sites(candidate, control=False) != stops:
            raise ValueError('candidate compare inventory differs from W6')
        pins['candidate'] = digest(candidate)
    with FILES['owners'][0].open(encoding='utf-8') as f:
        spans = sorted((a, b, int(row['entry_va'], 16)) for row in csv.DictReader(f, delimiter='\t')
                       for a, b in bounds(row))
    starts = [a for a, _, _ in spans]
    image, widths = (FILES[k][0].read_bytes() for k in ('image', 'widths'))
    totals, orphans, examples = defaultdict(Counter), defaultdict(Counter), {}
    sizes, addressing, owners = Counter(), Counter(), set()
    cursor = selectors = n = 0
    with gzip.open(LISTING) as src:
        for line in src:
            start = cursor
            cursor += line.count(b'["space",')
            if b'COMISS"' not in line:
                continue
            row = json.loads(line)
            va, size, form, ops = row
            if form not in ('COMISS', 'UCOMISS'):
                continue
            i = bisect_right(starts, va) - 1
            owner = spans[i][2] if i >= 0 and va + size <= spans[i][1] else 0
            if stops.pop(va) != (size, len(ops), owner, form):
                raise ValueError(f'W6 site/extent mismatch at {va:#x}')
            side = widths[start:cursor]
            plan = compare_shape.decode(row, image, side)
            data = image[va-BASE:va-BASE+size]
            if isinstance(plan.src, int):
                mode = 'reg'
            elif plan.src.absolute:
                mode = 'absolute'
            else:
                mode = 'load'
                mod, sib = data[2] >> 6, data[2] & 7 == 4
                addressing[f'mod={mod},sib={int(sib)}'] += 1
            if side != (b'\4\4\4' if mode == 'load' else b''):
                raise ValueError(f'unexpected selector slice at {va:#x}')
            examples.setdefault(f'{form}/{mode}', (hex(va), data.hex(), side.hex()))
            if owner:
                owners.add(owner)
            else:
                orphans[form][mode] += 1
            sizes[len(ops)] += 1
            totals[form][mode] += 1
            selectors += len(side)
            n += 1
    if stops or cursor != len(widths):
        raise ValueError('not all W6 stops or selectors accounted for')
    return dict(pins=pins, decoded=n, owners=len(owners), totals=totals, orphans=orphans,
                indirect=addressing, graph_sizes=sizes, all_selectors=cursor,
                compare_selectors=selectors, examples=examples)


if __name__ == '__main__':
    print(json.dumps(audit(*(Path(p) for p in sys.argv[1:])), sort_keys=True, indent=2))
