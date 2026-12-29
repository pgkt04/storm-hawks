"""Integer/rational certificates for invented binary80 F2XM1 and FYL2X tests.
No guest data, target implementation, floating arithmetic or transcendental library.
Run with --emit to write the C++ initializer to stdout; otherwise verify it.
"""
from fractions import Fraction as Q
from functools import cache
from math import isqrt
from pathlib import Path
import sys

U = 1 << 63
BIAS = 16383
P = 640
D = 1 << P
BITS = 236


def pow2(e):
    return Q(1 << e) if e >= 0 else Q(1, 1 << -e)


def ceildiv(a, b):
    return -(-a // b)


@cache
def root(j):
    # Q(P) endpoints for 2^(1/2^j). Each sqrt is bounded separately.
    if j == 0:
        return 2 * D, 2 * D
    a, b = root(j - 1)
    return isqrt(a * D), 1 + isqrt(b * D - 1)


def exp_interval(x):
    if x in (-1, 0, 1):
        v = pow2(int(x)) - 1
        return v, v
    a = abs(x)
    assert 0 < a < 1 and a.denominator.bit_count() == 1
    if a <= pow2(-240):
        # h=2^-240; mean derivative of 2^t on [-h,h] bounds (2^x-1)/x.
        # First bound ln(2) by the slopes of [-h,0] and [0,h].
        h = pow2(-240)
        rlo, rhi = [Q(t, D) for t in root(240)]
        lo, hi = (1 - 1 / rlo) / h / rhi, (rhi - 1) / h * rhi
        return tuple(sorted([x * lo, x * hi]))
    # Multiply precisely the roots selected by the terminating binary fraction.
    n, k = a.numerator, a.denominator.bit_length() - 1
    lo = hi = D
    while n:
        if n & 1:
            a0, b0 = root(k)
            lo, hi = lo * a0 // D, ceildiv(hi * b0, D)
        n >>= 1
        k -= 1
    if x < 0:
        return Q(D, hi) - 1, Q(D, lo) - 1
    return Q(lo, D) - 1, Q(hi, D) - 1


@cache
def log_fraction(sig):
    # Every bit is selected by a proved comparison on the squared mantissa.
    assert U <= sig < 2 * U
    if sig == U:
        return Q(0), Q(0)
    lo = hi = sig * (D // U)
    digits = 0
    for _ in range(BITS):
        lo, hi = lo * lo // D, ceildiv(hi * hi, D)
        bit = lo >= 2 * D
        assert bit or hi < 2 * D, 'precision insufficient for next digit'
        digits = 2 * digits + bit
        if bit:
            lo, hi = lo // 2, ceildiv(hi, 2)
    return Q(digits, 1 << BITS), Q(digits + 1, 1 << BITS)


def norm(e, sig=U, neg=False):
    assert -16382 <= e <= 16383 and U <= sig < 2 * U
    return (neg << 15) | (e + BIAS), sig


def zero(neg=False):
    return neg << 15, 0


def value(bits):
    se, sig = bits
    return (-1 if se >> 15 else 1) * pow2((se & 0x7fff) - BIAS - 63) * sig


def rounded(a):
    # Positive rational -> extended normal under nearest, even.
    assert a > 0
    e = a.numerator.bit_length() - a.denominator.bit_length()
    e -= a < pow2(e)
    q = a * pow2(63 - e)
    m, r = divmod(q.numerator, q.denominator)
    if 2 * r > q.denominator or (2 * r == q.denominator and m % 2):
        m += 1
    if m == 2 * U:
        m //= 2
        e += 1
    return norm(e, m)


def certify(bounds, neg_zero=False):
    a, b = bounds
    assert a <= b
    if a == b == 0:
        return zero(neg_zero), False, False
    assert b < 0 or a > 0
    neg = b < 0
    a, b = (-b, -a) if neg else (a, b)
    v = rounded(a)
    assert v == rounded(b), 'ambiguous rounded magnitude'
    exact = a == b == value(v)
    assert exact or b < value(v) or value(v) < a, 'ambiguous PE or C1'
    return (v[0] | (neg << 15), v[1]), not exact, value(v) > b


F2 = [
    ('plus_zero', zero()), ('minus_zero', zero(True)),
    ('endpoint_one', norm(0)), ('endpoint_minus_one', norm(0, neg=True)),
    ('inside_positive_endpoint', norm(-1, 2*U-1)),
    ('inside_negative_endpoint', norm(-1, 2*U-1, True)),
    ('half', norm(-1)), ('minus_half', norm(-1, neg=True)),
    ('positive_dense', norm(-2, 0xdaf1a7e5c3b29187)),
    ('negative_dense', norm(-3, 0xfedcba98a7654321, True)),
    ('small_step', norm(-64, U+1)), ('negative_small_step', norm(-64, U+1, True)),
    ('fixed_point_boundary', norm(-97, 0xb5ab314eb281cde5)),
    ('below_fixed_point', norm(-98, 0xdeaa59c035bd7e51, True)),
    ('very_small', norm(-9000, U+17)), ('very_small_negative', norm(-9000, U+17, True)),
    ('just_above_bottom', norm(-16382, 2*U-1)),
    ('round_down_to_min_normal', norm(-16382, 0xb8aa3b295c17f0bc)),
    ('near_rep_below', norm(-9000, 0xc2275b150b41b944)),
    ('near_rep_above', norm(-9000, 0xf4750965b2fe52d4, True)),
    ('near_mid_below', norm(-9000, 0xebc2132bd6cfceae, True)),
    ('near_mid_above', norm(-9000, 0x801c3ff7f24c076d)),
]

LOG = [
    ('one', norm(-190, neg=True), norm(0)),
    ('plus_zero_negative_log', zero(), norm(-1, U+1)),
    ('minus_zero_negative_log', zero(True), norm(-1)),
    ('minus_zero_positive_log', zero(True), norm(0, U+1)),
    ('plus_zero_one', zero(), norm(0)), ('minus_zero_one', zero(True), norm(0)),
    ('power_of_two', norm(-389, U+7), norm(10)),
    ('power_of_half', norm(202, U+11, True), norm(-128)),
    ('even_tie_up', norm(0, U+1), norm(3)),
    ('even_tie_down', norm(0, U+3), norm(3)),
    ('negative_even_tie_up', norm(0, U+1, True), norm(3)),
    ('negative_even_tie_down', norm(0, U+3), norm(-3)),
    ('carry_across_binade', norm(0, (8*U)//7), norm(7)),
    ('neighbor_above_one', norm(0), norm(0, U+1)),
    ('neighbor_below_one', norm(0), norm(-1, 2*U-1)),
    ('dense_above_one', norm(0, 0xa3b159c71f4580e5), norm(0, U+13)),
    ('dense_below_one', norm(0, 0xa3b159c71f4580e5, True), norm(-1, 2*U-13)),
    ('positive_log_positive_y', norm(2, U+91), norm(7, 0xbf94ad33bc09e121)),
    ('positive_log_negative_y', norm(2, U+91, True), norm(7, 0xbf94ad33bc09e121)),
    ('scaled_up', norm(16000, U+91), norm(7, 0xbf94ad33bc09e121)),
    ('scaled_down', norm(-16000, U+91), norm(7, 0xbf94ad33bc09e121)),
    ('smallest_input', norm(0, U+5), norm(-16382)),
    ('smallest_exponent_nonpower', norm(0, U+5), norm(-16382, U+37)),
    ('largest_input', norm(-10, U+5), norm(16383, 2*U-1)),
    ('adjacent_to_two', norm(0), norm(0, 2*U-1)),
    ('adjacent_to_half', norm(0), norm(-1, U+1)),
    ('just_above_large_power', norm(-10000), norm(13000, U+1)),
    ('just_below_large_power', norm(-10000), norm(12999, 2*U-1)),
    ('near_rep_below', norm(-100, 0x80cb304255e175f0), norm(0, 3*U//2)),
    ('near_rep_above', norm(-100, 0xeb84b46487c0c664, True), norm(0, 3*U//2)),
    ('near_mid_below', norm(200, 0xe1639474164a8e64), norm(0, 3*U//2)),
    ('near_mid_above', norm(200, 0xf021694cf0367505, True), norm(0, 3*U//2)),
    ('smallest_normal_result', norm(-16382), norm(1)),
    ('round_down_to_min_normal', norm(-16382, 0xdad144183fa5193e), norm(0, 3*U//2)),
    ('largest_normal_result', norm(16383, 2*U-1, True), norm(-1)),
]


def row(op, label, y, x):
    if op == 'exp2m1':
        bounds, signzero = exp_interval(value(x)), bool(x[0] >> 15)
    else:
        lo, hi = log_fraction(x[1])
        e = (x[0] & 0x7fff) - BIAS
        bounds = sorted([value(y) * (lo + e), value(y) * (hi + e)])
        signzero = bool(y[0] >> 15) ^ (e < 0)
    want, pe, inc = certify(bounds, signzero)
    if label == 'positive_log_positive_y':
        # A rounded intermediate logarithm gives the adjacent, wrong significand.
        separately, _, _ = certify((lo + e, hi + e))
        double = value(separately) * value(y)
        split, _, _ = certify((double, double))
        assert split == (want[0], want[1] - 1)
    if label.startswith('near_'):
        # Certify the hostile cells, not merely that ordinary RNE succeeded.
        _, kind, side = label.split('_')
        ulp = pow2((want[0] & 0x7fff) - BIAS - 63)
        assert U < want[1] < 2 * U - 1
        target = abs(value(want))
        if kind == 'mid':
            target += ulp / 2 * (1 if side == 'below' else -1)
        residual = [abs(v) - target for v in bounds]
        assert all(0 < d * (1 if side == 'above' else -1) < ulp * pow2(-45)
                   for d in residual), (label, residual)
    def literal(z):
        return '{0x%04x, 0x%016xULL}' % z
    return ('    {Op::%s, "%s", %s, %s, %s, %s, %s},' %
            (op, label, literal(y), literal(x), literal(want),
             str(pe).lower(), str(inc).lower()))


def main():
    # Refusal witness: the predecessor of the admitted scaling operand is
    # strictly tiny before rounding, although it lies within 1/4 min-normal ulp.
    y = value(norm(-16382, 0xdad144183fa5193d))
    lo, hi = log_fraction(3*U//2)
    smallest = pow2(-16382)
    assert smallest - smallest / (4 * U) < y*lo <= y*hi < smallest
    rows = [row('exp2m1', label, zero(), x) for label, x in F2]
    rows += [row('ylog2x', label, y, x) for label, y, x in LOG]
    text = '// Exact-rational reference vectors; generated by log_oracle.py.\n' + '\n'.join(rows) + '\n'
    if sys.argv[1:] == ['--emit']:
        sys.stdout.write(text)
    elif not sys.argv[1:]:
        include = Path(__file__).parent / 'tests/lift/whole/log_oracle_vectors.inc'
        if include.read_text(encoding='ascii') != text:
            raise SystemExit('fixture differs from certified vectors')
        print(f'certified {len(F2)} F2XM1 and {len(LOG)} FYL2X vectors')
    else:
        raise SystemExit('usage: log_oracle.py [--emit]')


if __name__ == '__main__':
    main()
