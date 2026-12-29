"""Census of predicate/shift operand widths over selected indexed p-code bands.

usage: python -I -B width_census.py --index-dir DIR --band 0x00410000 [--band ...]
Reads only the named gzip members. Input is parsed as JSON, never executed.
"""
import argparse
import collections
import csv
import gzip
import hashlib
import json
import pathlib

COMPARE = {'INT_EQUAL', 'INT_NOTEQUAL', 'INT_LESS', 'INT_SLESS', 'INT_LESSEQUAL',
           'INT_SLESSEQUAL', 'INT_CARRY', 'INT_SCARRY', 'INT_SBORROW'}
BOOL = {'BOOL_AND', 'BOOL_OR', 'BOOL_XOR', 'BOOL_NEGATE'}
SHIFT = {'INT_LEFT', 'INT_RIGHT', 'INT_SRIGHT'}
FLOAT_PREDICATE = {'FLOAT_EQUAL', 'FLOAT_NOTEQUAL', 'FLOAT_LESS', 'FLOAT_LESSEQUAL', 'FLOAT_NAN'}
NORMALIZED = COMPARE | BOOL | FLOAT_PREDICATE

ap = argparse.ArgumentParser()
ap.add_argument('--index-dir', required=True, type=pathlib.Path)
ap.add_argument('--band', required=True, action='append')
args = ap.parse_args()

with open(args.index_dir / 'sho.text.jsonl.gz.tsv', newline='') as f:
    bands = {r['band_va']: r for r in csv.DictReader(f, delimiter='\t')}

widths = collections.Counter()
producers = collections.Counter()
example = {}
instructions = ops = 0
for band in args.band:
    row = bands[band]
    with open(args.index_dir / 'sho.text.jsonl.gz', 'rb') as f:
        f.seek(int(row['file_offset']))
        blob = f.read(int(row['compressed_bytes']))
    n = 0
    for line in gzip.decompress(blob).splitlines():
        va, _, mnemonic, body = json.loads(line)
        n += 1
        last = {}
        for name, out, ins in body:
            ops += 1
            if name in COMPARE or name in BOOL or name in SHIFT:
                key = (name, out[2], tuple(i[2] for i in ins))
                widths[key] += 1
                example.setdefault(key, (va, mnemonic))
            if name in BOOL or name == 'CBRANCH':
                for v in (ins if name in BOOL else ins[1:]):
                    # Producer of each boolean input, within this instruction.
                    if v[0] == 'const':
                        source = f'const:{v[1]}'
                    else:
                        source = last.get(tuple(v), f'live-in:{v[0]}:{v[1]:#x}:{v[2]}')
                    key = ('BOOL' if name in BOOL else 'CBRANCH', source)
                    producers[key] += 1
                    example.setdefault(key, (va, mnemonic))
            if out is not None:
                last[tuple(out)] = name if name in NORMALIZED else f'raw:{name}'
                if out[0] == 'register' and 0x200 <= out[1] <= 0x20b:
                    key = ('FLAGWRITE', name)
                    producers[key] += 1
                    example.setdefault(key, (va, mnemonic))
    print(f'band\t{band}\tinstructions={n}\texpected={row["instructions"]}\tsha256={hashlib.sha256(blob).hexdigest()}')
    if n != int(row['instructions']):
        raise SystemExit(f'{band}: instruction count mismatch')
    instructions += n

print(f'total\tinstructions={instructions}\tops={ops}')
for key, count in sorted(widths.items(), key=str):
    va, mnemonic = example[key]
    print(f'width\t{key[0]}\tout={key[1]}\tin={",".join(map(str, key[2]))}\t{count}\t{va:#x} {mnemonic}')
for key, count in sorted(producers.items(), key=str):
    va, mnemonic = example[key]
    print(f'source\t{key[0]}\t{key[1]}\t{count}\t{va:#x} {mnemonic}')
