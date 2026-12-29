"""Classify count provenance at raw shift ops; indexed bands only, no guest execution."""
import argparse
import csv
import gzip
import json
from collections import Counter
from pathlib import Path

SHIFTS = {'INT_LEFT', 'INT_RIGHT', 'INT_SRIGHT'}
FLOW = {'BRANCH', 'CBRANCH', 'BRANCHIND', 'CALL', 'CALLIND', 'RETURN', 'CALLOTHER'}


def count_source(ops, end, node):
    space, offset, size = node
    mask = (1 << (8 * size)) - 1
    if space == 'const':
        return 'fixed', offset & mask
    if space not in ('unique', 'register') or not size:
        return 'unknown', None
    for i in range(end - 1, -1, -1):
        op, out, args = ops[i]
        if op in FLOW:
            return 'unknown', None
        if not out or out[0] != space or offset >= out[1]+out[2] or out[1] >= offset+size:
            continue
        if out != node:
            return 'unknown', None
        if op == 'COPY' and len(args) == 1 and args[0][2] == size:
            return count_source(ops, i, args[0])
        if op not in ('INT_AND', 'INT_SUB') or len(args) != 2 or any(a[2] != size for a in args):
            return 'unknown', None
        (ak, av), (bk, bv) = (count_source(ops, i, a) for a in args)
        if ak == bk == 'fixed':
            return 'fixed', (av & bv) if op == 'INT_AND' else (av - bv) & mask
        if op == 'INT_SUB' and {ak, bk} == {'fixed', 'dynamic'}:
            # Subtracting from or subtracting a constant is bijective at this width.
            return 'dynamic', None
        if op == 'INT_AND' and {ak, bk} == {'register', 'fixed'}:
            return ('dynamic', None) if (av if ak == 'fixed' else bv) else ('fixed', 0)
        return 'unknown', None
    return ('register', None) if space == 'register' else ('unknown', None)


def classify_band(f, r):
    f.seek(int(r['file_offset']))
    lines = gzip.decompress(f.read(int(r['compressed_bytes']))).splitlines()
    assert len(lines) == int(r['instructions'])
    counts = Counter()
    shapes = Counter()
    examples = {}
    for line in lines:
        va, _, mnemonic, ops = json.loads(line)
        for i, (op, out, args) in enumerate(ops):
            if op not in SHIFTS:
                continue
            value, amount = args
            assert out[2] == value[2]
            bits = 8 * value[2]
            shapes[(op, bits, amount[2] * 8)] += 1
            kind, n = count_source(ops, i, amount)
            if kind == 'fixed':
                kind = 'literal' if amount[0] == 'const' else 'derived'
                bucket = 'zero' if n == 0 else 'overshift' if n >= bits else 'interior'
            else:
                if kind == 'register':
                    kind = 'dynamic'
                bucket = '-'
            counts[(op, kind, bucket)] += 1
            examples.setdefault((kind, bucket), (f'{va:08x}:{i}', mnemonic, op, bits, n))
    print(r['band_va'], len(lines), 'rows;', sum(counts.values()), 'shift ops')
    for key, count in sorted(counts.items()):
        print('  ', *key, count)
    print('  widths (op,value_bits,count_bits):', dict(sorted(shapes.items())))
    print('  first witnesses (va:op_index,mnemonic,op,bits,known_count):', examples)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('listing', type=Path)
    ap.add_argument('band', type=lambda s: int(s, 0), nargs='+')
    args = ap.parse_args()
    requested = set(args.band)
    with Path(str(args.listing) + '.tsv').open(encoding='utf-8', newline='') as idx, args.listing.open('rb') as f:
        for r in csv.DictReader(idx, delimiter='\t'):
            va = int(r['band_va'], 16)
            if va in requested:
                classify_band(f, r)
                requested.remove(va)
    if requested:
        ap.error(f'no indexed band: {sorted(requested)}')


if __name__ == '__main__':
    main()
