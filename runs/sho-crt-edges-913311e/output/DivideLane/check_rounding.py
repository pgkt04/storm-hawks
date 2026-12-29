"""Validate a rounding identity on invented significands, without source or image inputs."""
from fractions import Fraction
from random import Random


def witness(a, b, precision):
    # Exact fractions and Python's nearest/even integer provide the reference.
    grid = 1 << (precision if a < b else precision - 1)
    units = Fraction(a * grid, b)
    target = round(units)

    q, rem = divmod(a << (precision + 2), b)
    extended = q | bool(rem)
    discarded = extended.bit_length() - precision
    assert discarded in (2, 3)
    floor, low = divmod(extended, 1 << discarded)
    half = 1 << (discarded - 1)
    chosen = floor + (low > half or (low == half and (floor & 1)))
    assert chosen == target and bool(low) == (units != target), (precision, a, b)


pairs = 0
for p in range(2, 9):
    normals = range(1 << (p - 1), 1 << p)
    for a in normals:
        for b in normals:
            witness(a, b, p)
            pairs += 1
print(f'{pairs} complete significand pairs across precisions 2..8 agree with exact Fraction RNE and inexactness')

rng = Random(2107)
for i in range(16384):
    witness(rng.randrange(1 << 23, 1 << 24), rng.randrange(1 << 23, 1 << 24), 24)
print('16384 invented 24-bit significand pairs agree with exact Fraction RNE and inexactness')
