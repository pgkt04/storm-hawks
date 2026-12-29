"""Tabulate direct IA-32 Jcc forms, never executing instructions or following edges."""
import argparse
import csv
import gzip
import json
import sys
from collections import Counter
from pathlib import Path

# Condition-code nibble order. The literal mask for the even member is the
# independent architectural oracle. Odd members complement within 32 states.
NAMES = 'JO JNO JC JNC JZ JNZ JBE JA JS JNS JP JNP JL JGE JLE JG'.split()
EVEN = (0xffff0000, 0xaaaaaaaa, 0xf0f0f0f0, 0xfafafafa,
        0xff00ff00, 0xcccccccc, 0x00ffff00, 0xf0fffff0)
FLAGS = ('CF', 'PF', 'ZF', 'SF', 'OF')
WIDTH = 0xffffffff
BANDS = (0x400000, 0x470000)
OPS = {'BOOL_NEGATE': (1, lambda x: not x), 'BOOL_OR': (2, any),
       'BOOL_AND': (2, all), 'INT_EQUAL': (2, lambda xs: xs[0] == xs[1]),
       'INT_NOTEQUAL': (2, lambda xs: xs[0] != xs[1])}


def require(test, msg):
    if not test:
        raise ValueError(msg)


def oracle(cc):
    return EVEN[cc >> 1] ^ (WIDTH if cc & 1 else 0)


def predicate(expr, state):
    if isinstance(expr, str):
        return (state >> FLAGS.index(expr)) & 1
    op, *args = expr
    arity, fn = OPS[op]
    require(len(args) == arity, f'invalid arity: {expr}')
    values = tuple(predicate(a, state) for a in args)
    return fn(values[0] if arity == 1 else values)


def truth(expr):
    return sum(int(predicate(expr, state)) << state for state in range(32))


def synthetic():
    # Independent of listing, include absent even/odd overflow forms. Synthetic
    # operands (flag states), not sample instructions, go into the truth table.
    for cc, base in enumerate(('OF', 'CF', 'ZF', ('BOOL_OR', 'ZF', 'CF'),
                               'SF', 'PF', ('INT_NOTEQUAL', 'SF', 'OF'),
                               ('BOOL_OR', ('INT_NOTEQUAL', 'SF', 'OF'), 'ZF'))):
        require(truth(base) == oracle(2*cc), NAMES[2*cc])
        require(truth(('BOOL_NEGATE', base)) == oracle(2*cc+1), NAMES[2*cc+1])
    require(truth(('BOOL_AND', 'ZF', 'CF')) != oracle(6), 'bad BE mutation accepted')
    require(truth(('INT_EQUAL', 'SF', 'OF')) != oracle(12), 'bad L mutation accepted')


def render(expr):
    return expr if isinstance(expr, str) else f'{expr[0]}({",".join(map(render, expr[1:]))})'


def shape(ops, flags):
    require(ops and ops[-1][:2] == ['CBRANCH', None], 'not a final CBRANCH')
    target, cond = ops[-1][2]
    require(target[0] == 'ram' and target[2] == 4, 'not a direct RAM target')
    temps = {}
    used = set()

    def resolve(node):
        sp, off, size = node
        require(size == 1, 'non-byte condition')
        if sp == 'register':
            return flags[off]
        require(sp == 'unique' and off in temps, f'unknown condition operand {node}')
        used.add(off)
        return temps[off]

    for op, out, args in ops[:-1]:
        require(op in OPS and len(args) == OPS[op][0], f'unrecognized operation {op}')
        require(out[0] == 'unique' and out[2] == 1 and out[1] not in temps, 'invalid temp')
        temps[out[1]] = (op, *map(resolve, args))
    expr = resolve(cond)
    require(used == temps.keys(), 'unused temp')
    return target[1], expr


def decoded(code, va):
    if len(code) == 2 and 0x70 <= code[0] <= 0x7f:
        cc, disp = code[0] & 15, code[1:]
    elif len(code) == 6 and code[0] == 15 and 0x80 <= code[1] <= 0x8f:
        cc, disp = code[1] & 15, code[2:]
    else:
        raise ValueError(f'unsupported branch encoding at {va:#x}')
    return cc, (va + len(code) + int.from_bytes(disp, 'little', signed=True)) & WIDTH


def audit(indexed, image):
    listing = indexed / 'sho.text.jsonl.gz'
    with Path(str(listing)+'.registers.tsv').open() as f:
        flags = {int(row['offset'], 0): row['name'] for row in csv.DictReader(f, delimiter='\t')
                 if row['name'] in FLAGS and row['bytes'] == '1'}
    require(set(flags.values()) == set(FLAGS), 'missing flag map')
    counts, witnesses, observed, bands = Counter(), {}, set(), set()
    with listing.open('rb') as data, Path(str(listing)+'.tsv').open() as idx, image.open('rb') as pe:
        for row in csv.DictReader(idx, delimiter='\t'):
            band = int(row['band_va'], 0)
            if band not in BANDS:
                continue
            require(band not in bands, 'duplicate band')
            bands.add(band)
            data.seek(int(row['file_offset']))
            lines = gzip.decompress(data.read(int(row['compressed_bytes']))).splitlines()
            require(len(lines) == int(row['instructions']), 'band size mismatch')
            for line in lines:
                va, width, mnemonic, ops = json.loads(line)
                if not mnemonic.startswith('J') or mnemonic == 'JMP':
                    continue
                require(band <= va < band + 65536, 'unexpected VA')
                pe.seek(va - 0x400000)  # contracted .text file map
                cc, dest = decoded(pe.read(width), va)
                require(mnemonic == NAMES[cc], f'condition nibble mismatch at {va:#x}')
                target, expr = shape(ops, flags)
                require(target == dest, f'target mismatch at {va:#x}')
                if (cc, expr) not in observed:
                    require(truth(expr) == oracle(cc), f'condition mismatch at {va:#x}: {expr}')
                    observed.add((cc, expr))
                counts[cc, expr, width] += 1
                witnesses.setdefault((cc, expr), va)
    require(bands == set(BANDS), 'missing band')
    w = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
    w.writerow(('cc_hex', 'mnemonic', 'synthetic_mask', 'short', 'near', 'first_va', 'direct_CBRANCH_input1'))
    for cc, name in enumerate(NAMES):
        forms = sorted((expr for c, expr in observed if c == cc), key=render)
        if not forms:
            w.writerow((f'{cc:X}', name, f'{oracle(cc):08x}', 0, 0, '-', 'not observed'))
        for expr in forms:
            w.writerow((f'{cc:X}', name, f'{oracle(cc):08x}', counts[cc, expr, 2], counts[cc, expr, 6],
                        f'{witnesses[cc, expr]:08x}', render(expr)))


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--indexed', type=Path)
    p.add_argument('--image', type=Path)
    args = p.parse_args()
    synthetic()
    if args.indexed and args.image:
        audit(args.indexed, args.image)
    elif args.indexed or args.image:
        p.error('supply both --indexed and --image, or neither')
    else:
        print('PASS: 16 synthetic condition families x 32 states; 2 wrong-predicate controls rejected')
