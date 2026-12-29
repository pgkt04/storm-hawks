"""Recount coverage_map.py output with interval arithmetic. Does not import coverage_map.

python -I -B recount.py DATA_DIR client-functions.tsv
"""
import csv
import json
import sys
from pathlib import Path


def rows(path):
    with open(path, encoding='utf-8', newline='') as fd:
        yield from csv.DictReader(fd, delimiter='\t')


def merge(spans):
    out = []
    for lo, hi in sorted(spans):
        if out and lo < out[-1][1]:
            raise SystemExit(f'FAIL overlap at {lo:#x}')
        if out and lo == out[-1][1]:
            out[-1][1] = hi
        else:
            out.append([lo, hi])
    return out


data, w0 = Path(sys.argv[1]), sys.argv[2]
summary = json.loads((data / 'coverage.json').read_bytes())
at, end = (int(x, 16) for x in summary['text_half_open'])
size, owned = {}, []
for r in rows(data / 'intervals.tsv'):
    lo, hi = int(r['lo'], 16), int(r['hi_exclusive'], 16)
    if lo != at or hi - lo != int(r['bytes']) or hi <= lo:
        raise SystemExit(f'FAIL tiling at {lo:#x}')
    at = hi
    size[r['label']] = size.get(r['label'], 0) + hi - lo
    if r['label'].startswith('w0_'):
        owned.append((lo, hi))
if at != end:
    raise SystemExit('FAIL intervals stop before .text ends')
if size != {k: v for k, v in summary['bytes_by_label'].items() if v}:
    raise SystemExit('FAIL label totals')
source = [(int(a, 16), int(b, 16) + 1) for r in rows(w0)
          for a, b in (p.split('-') for p in r['inclusive_ranges'].split(';'))]
if merge(owned) != merge(source):
    raise SystemExit('FAIL w0 labels differ from the W0 range union')
print(f'OK {sum(size.values())} bytes in {len(size)} labels; W0 union {sum(b - a for a, b in source)}')
