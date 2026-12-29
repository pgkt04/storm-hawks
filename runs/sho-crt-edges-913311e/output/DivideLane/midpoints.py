"""Construct invented binary32 ratios a single integer step from a rounding midpoint.

No file inputs. This independent Fraction witness is optional; the C++ oracle
computes expected results from its own integer lattice, not from this script.
"""
from fractions import Fraction

H = 1 << 23
found = {}
for delta in range(1, 512, 2):
    for den in (H + delta, 2 * H - delta):
        for below_one in (False, True):
            grid = 2 * H if below_one else H
            for side in (-1, 1):
                base = (side * pow(2 * grid, -1, den)) % den
                for num in (base, base + den):
                    if not H <= num < 2 * H or (num < den) != below_one:
                        continue
                    units = Fraction(num * grid, den)
                    lower = units.numerator // units.denominator
                    if 2 * num * grid - (2 * lower + 1) * den != side:
                        continue
                    key = (below_one, side, lower & 1)
                    if key not in found:
                        # nearest integer, using Python's exact Fraction RNE
                        nearest = round(units)
                        bits = ((126 if below_one else 127) << 23) + nearest - H
                        a, b = (127 << 23) + num - H, (127 << 23) + den - H
                        found[key] = a, b, bits, den
    if len(found) == 8:
        break
assert len(found) == 8
for (below, side, odd), (a, b, bits, den) in sorted(found.items()):
    print(f'{a:08x} / {b:08x} -> {bits:08x} PE; below_one={int(below)}; '
          f'lower_odd={odd}; offset={side:+d}/{2 * den} ulp')
