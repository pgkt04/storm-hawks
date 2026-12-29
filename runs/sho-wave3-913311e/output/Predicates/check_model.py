"""Static cross-check: python -I -B check_model.py test_Predicates.cpp

1. Models the header's left-aligned 64-bit formulas and compares them with
   unbounded-integer definitions (all 8-bit pairs, plus boundary and seeded
   random pairs with dirty high bits at 16/32/64).
2. Re-derives the test's edge table through sign-magnitude definitions.
This models the arithmetic; it does not compile or run the C++.
"""
import random
import re
import sys

M = (1 << 64) - 1


def signed(v, n):
    return v - ((v >> (n - 1)) << n)


def definition(a, b, n):
    a %= 1 << n
    b %= 1 << n
    sa, sb = signed(a, n), signed(b, n)
    low, high = -(1 << (n - 1)), (1 << (n - 1)) - 1
    return (a == b, a < b, sa < sb, (a + b) >> n == 1,
            not low <= sa + sb <= high, not low <= sa - sb <= high)


def header_model(a, b, n):
    s = 64 - n
    x, y = (a << s) & M, (b << s) & M
    total, diff = (x + y) & M, (x - y) & M
    return (((a ^ b) << s) & M == 0, x < y, signed(x, 64) < signed(y, 64), total < x,
            ((x ^ total) & (y ^ total)) >> 63 != 0, ((x ^ y) & (x ^ diff)) >> 63 != 0)


pairs = [(a, b, 8) for a in range(256) for b in range(256)]
rng = random.Random(913311)
for n in (8, 16, 32, 64):
    h, m = 1 << (n - 1), (1 << n) - 1
    near = [v & m for c in (0, h) for v in range(c - 3, c + 4)]
    for a in near:
        for b in near:
            pairs += [(a, b, n), ((a | (rng.getrandbits(64) << n)) & M, (b | (rng.getrandbits(64) << n)) & M, n)]
    pairs += [(rng.getrandbits(64), rng.getrandbits(64), n) for _ in range(20000)]
bad = sum(definition(*p) != header_model(*p) for p in pairs)
print(f'model\tpairs={len(pairs)}\tmismatches={bad}')

row = re.compile(r'^\s*\{(\d+)U, 0x([0-9a-f]+)U, 0x([0-9a-f]+)U, ([01](?:, [01]){5})\},$', re.M)
rows = row.findall(open(sys.argv[1], encoding='utf-8').read())
wrong = [r for r in rows
         if definition(int(r[1], 16), int(r[2], 16), int(r[0])) != tuple(x == '1' for x in r[3].split(', '))]
print(f'table\trows={len(rows)}\twrong={len(wrong)}')
sys.exit(bool(bad or wrong or not rows))
