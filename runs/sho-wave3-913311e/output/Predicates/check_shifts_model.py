"""Peer check of shifts.hpp arithmetic (model only, no C++ compiled or run).
usage: python -I -B check_shifts_model.py
"""
import random
import sys

M = (1 << 64) - 1


def model(a, k, n):
    mask = M >> (64 - n)
    fill = mask if a & (1 << (n - 1)) else 0
    if k >= n:
        return 0, 0, fill
    return ((a << k) & M) & mask, (a & mask) >> k, (((a & mask) ^ fill) >> k) ^ fill


def definition(a, k, n):
    size = 1 << n
    a %= size
    s = a - size if a >= size // 2 else a
    k = min(k, 200)  # counts past the width already yield the limit value
    return a * 2**k % size, a // 2**k, s // 2**k % size


rng = random.Random(913311)
total = bad = 0
for n in (8, 16, 32, 64):
    values = set(range(256)) | {(1 << i) for i in range(64)} | {M ^ (1 << i) for i in range(64)}
    values |= {rng.getrandbits(64) for _ in range(200)} | {M}
    for a in values:
        for k in list(range(n + 2)) + [127, 255, 256, 1 << 32, (1 << 32) + 1, M]:
            total += 1
            bad += model(a, k, n) != definition(a, k, n)
print(f'shift-model\tcases={total}\tmismatches={bad}')
sys.exit(bool(bad))
