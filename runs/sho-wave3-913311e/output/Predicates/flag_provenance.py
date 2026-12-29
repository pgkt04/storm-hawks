"""Are flag writes and boolean inputs provably 0/1 within one instruction?

usage: python -I -B flag_provenance.py --index-dir DIR --band VA [--band ...]
Assumes only that a one-byte flag register is 0/1 on entry to the instruction.
Anything not derivable is counted as unproven, with a witness.
"""
import argparse
import collections
import csv
import gzip
import json
import pathlib

BOOLEAN = {'INT_EQUAL', 'INT_NOTEQUAL', 'INT_LESS', 'INT_SLESS', 'INT_LESSEQUAL', 'INT_SLESSEQUAL',
           'INT_CARRY', 'INT_SCARRY', 'INT_SBORROW', 'BOOL_AND', 'BOOL_OR', 'BOOL_XOR', 'BOOL_NEGATE',
           'FLOAT_EQUAL', 'FLOAT_NOTEQUAL', 'FLOAT_LESS', 'FLOAT_LESSEQUAL', 'FLOAT_NAN'}
ap = argparse.ArgumentParser()
ap.add_argument('--index-dir', required=True, type=pathlib.Path)
ap.add_argument('--band', required=True, action='append')
args = ap.parse_args()
with open(args.index_dir / 'sho.text.jsonl.gz.registers.tsv', newline='') as f:
    flags = {int(r['offset'], 16) for r in csv.DictReader(f, delimiter='\t')
             if r['bytes'] == '1' and 0x200 <= int(r['offset'], 16) < 0x280}
with open(args.index_dir / 'sho.text.jsonl.gz.tsv', newline='') as f:
    bands = {r['band_va']: r for r in csv.DictReader(f, delimiter='\t')}

counts = collections.Counter()
witness = {}
for band in args.band:
    with open(args.index_dir / 'sho.text.jsonl.gz', 'rb') as f:
        f.seek(int(bands[band]['file_offset']))
        lines = gzip.decompress(f.read(int(bands[band]['compressed_bytes']))).splitlines()
    for line in lines:
        va, _, mnemonic, body = json.loads(line)
        state = {}

        def is01(v):
            if v[0] == 'const':
                return v[1] in (0, 1)
            return state.get(tuple(v), v[0] == 'register' and v[2] == 1 and v[1] in flags)

        for name, out, ins in body:
            if name.startswith('BOOL_') or name == 'CBRANCH':
                for v in (ins[1:] if name == 'CBRANCH' else ins):
                    key = ('input', 'CBRANCH' if name == 'CBRANCH' else 'BOOL', name, is01(v))
                    counts[key] += 1
                    witness.setdefault(key, (va, mnemonic))
            if out is None:
                continue
            if name in BOOLEAN:
                ok = True
            elif name in ('COPY', 'INT_ZEXT'):
                ok = is01(ins[0])
            elif name in ('INT_OR', 'INT_XOR', 'INT_MULT'):
                ok = is01(ins[0]) and is01(ins[1])
            elif name == 'INT_AND':
                ok = is01(ins[0]) or is01(ins[1])
            else:
                ok = False
            # A write invalidates every overlapping varnode recorded earlier.
            for old in [o for o in state if o[0] == out[0] and o[1] < out[1] + out[2] and out[1] < o[1] + o[2]]:
                del state[old]
            state[tuple(out)] = ok
            if out[0] == 'register' and out[2] == 1 and out[1] in flags:
                key = ('write', 'flag', name, ok)
                counts[key] += 1
                witness.setdefault(key, (va, mnemonic))
for key, count in sorted(counts.items()):
    va, mnemonic = witness[key]
    print(f'{key[0]}\t{key[2]}\t{"proven01" if key[3] else "UNPROVEN"}\t{count}\t{va:#x} {mnemonic}')
