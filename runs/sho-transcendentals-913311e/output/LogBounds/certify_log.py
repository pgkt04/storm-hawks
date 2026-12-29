"""Q160 rational certificates for artificial binary80 fixtures. No client data.
Pass the path of the independent LogOracle .inc to cross-check its inert records.
"""
from fractions import Fraction as F
from math import factorial
from pathlib import Path
import re
import sys


U, BIAS, D = 1 << 63, 16383, 1 << 160
ONE, ERROR = (D, D), (-1, 1)


def ln2_bounds():
    # ln(2)=2*atanh(1/3), omitted terms bounded by a geometric series.
    a = sum(F(2, (2*i+1)*3**(2*i+1)) for i in range(54))
    b = a + F(2*9, 8*109*3**109)
    q = int(a*D)
    assert q < a*D < b*D < q+1
    return q, q+1


LN2 = ln2_bounds()


def exp_terms(e):
    return 40 if e >= -5 else 1 + 159 // (-e-1)


def log_terms(scale):
    return 34 if scale <= 3 else 1 + 79 // (scale-1)


def tails():
    for e in range(-16382, 0):
        n = exp_terms(e)
        # First omitted exponential coefficient 1/(n+1)!; ratio <= 1/3.
        assert 1 <= n <= 40 and 3*D < 2 * (1 << (n*(-e-1))) * factorial(n+1)
        assert (n == 1) == (e <= -161)
    for scale in range(2, 65):
        n = log_terms(scale)
        q = max(5, 1 << (scale-1))
        # |z| <= 1/q; first omitted coefficient 1/(2*n+1).
        assert 2 <= n <= 34 and D*q*q < (q*q-1) * (2*n+1) * q**(2*n)


def point(q):
    return q, q


def add(a, b):
    return a[0]+b[0], a[1]+b[1]


def mul(a, b):
    p = [x*y for x in a for y in b]
    return min(p)//D, -(-max(p)//D)


def div(a, b):
    assert b[0] > 0
    p = [F(x*D, y) for x in a for y in b]
    return min(p)//1, -(-max(p)//1)


def by(a, n):
    return a[0]//n, -(-a[1]//n)


def normal(sig, negative):
    assert U <= sig < 2*U
    return point((-sig if negative else sig) << 97)


def exp_bound(x):
    e, sig, neg = x
    if not sig:
        return point(0), 0, neg
    if e == 0:
        assert sig == U
        return point(-D//2 if neg else D), 0, neg
    assert -16382 <= e < 0
    a = mul(normal(sig, neg), LN2)
    s = ONE
    n = exp_terms(e)
    if n > 1:
        t = by(by(a, 1 << min(-e, 97)), 1 << max(0, -e-97))
        for d in range(n, 1, -1):
            s = add(ONE, by(mul(t, s), d))
    return mul(a, add(s, ERROR)), e, neg


def log_bound(y, x):
    e, sig, neg = x
    ey, sy, ny = y
    assert not neg and U <= sig < 2*U
    sign = ny != (e < 0)
    if not sy or (e == 0 and sig == U):
        return point(0), 0, sign
    half = int(sig >= 3*U//2)
    k = e + half
    log = point(k*D)
    if sig != U:
        m = sig << (97-half)
        delta = m-D
        r = div(point(2*D), point(m+D))
        z = by(mul(point(delta), r), 2)
        zz = mul(z, z)
        scale = 161-abs(delta).bit_length()
        assert 2 <= scale <= 64
        n = log_terms(scale)
        s = by(ONE, 2*n-1)
        for j in range(n-2, -1, -1):
            s = add(by(ONE, 2*j+1), mul(zz, s))
        factor = div(mul(r, add(s, ERROR)), LN2)
        if not k:
            delta <<= scale
            ey -= scale
        log = add(log, mul(point(delta), factor))
    return mul(log, normal(sy, ny)), ey, sign


def certify(interval):
    # Work in ulps of the reported binade. At a power of two the lower
    # neighbor is only half an ulp away, so the lower midpoint is 1/4 ulp.
    (a, b), shift, neg = interval
    if a == b == 0:
        return (0, 0, neg), False, False, F(0), False
    if neg:
        a, b = -b, -a
    assert 0 < a <= b
    exponent = a.bit_length()-161 + shift
    to_ulp = F(2)**(shift-97-exponent)
    target = round(a*to_ulp)  # exact Fraction RNE
    if target == 2*U:
        to_ulp /= 2
        exponent += 1
        target = U
    lo, hi = a*to_ulp, b*to_ulp
    assert -16382 <= exponent <= 16383 and U <= target < 2*U
    assert exponent > -16382 or lo >= U
    left, right = target-F(1, 4 if target == U else 2), target+F(1, 2)
    assert left <= lo <= hi <= right
    assert target % 2 == 0 or (left < lo and hi < right)
    exact = lo == hi == target
    assert exact or hi < target or lo > target
    # Distance to the nearest grid point or midpoint, in ulps.
    margin, midpoint = min((max(abs(lo-v), abs(hi-v)), v != target)
                           for v in (left, target, right))
    return (exponent, target, neg), not exact, hi < target, margin, midpoint


def oracle(path):
    # Parsing numerical fields only; never import/execute a fixture.
    count = dict(exp2m1=0, ylog2x=0)
    def decode(se, sig):
        se, sig = int(se, 16), int(sig, 16)
        return ((se & 0x7fff)-BIAS if sig else 0, sig, bool(se >> 15))
    bits = r'\{0x([\da-f]{4}), 0x([\da-f]{16})ULL\}'
    pattern = re.compile(r'    \{Op::(exp2m1|ylog2x), "(\w+)", ' + (bits+', ')*3 +
                         r'(true|false), (true|false)\},')
    for line in Path(path).read_text(encoding='ascii').splitlines():
        if line.startswith('//'):
            continue
        m = pattern.fullmatch(line)
        assert m, line
        op, name, *fields = m.groups()
        y, x, result = (decode(*fields[i:i+2]) for i in range(0, 6, 2))
        pe, up = (z == 'true' for z in fields[6:])
        bounds = exp_bound(x) if op == 'exp2m1' else log_bound(y, x)
        got = certify(bounds)
        assert got[:3] == (result, pe, up), (op, name, got)
        count[op] += 1
    print('independent LogOracle rows certified:', count)


def adversarial():
    # Candidate significands from rational approximations. Acceptance follows
    # only from the enclosure and strict grid/midpoint checks above.
    for e in (-97, -98, -160, -161):
        for negative in (False, True):
            value, pe, up, distance, midpoint = certify(exp_bound((e, 0xd0059871f9c66b12, negative)))
            assert pe and midpoint and distance < F(1, 1 << 31)
            print('F2XM1', e, negative, '=>', value[0], hex(value[1]), value[2], 'up', up)
    for below, ys in [
        (False, (0xb1b668d94cf19dc4, 0xbfde97d891a9bcc4, 0x98c9aa53b1182f10, 0xbf1e7a761fb5a280)),
        (True, (0xec1dfd136001ee4c, 0xb9b3f376b65b21a8, 0xb9dcd7386d113f00, 0xb312187b9d8ebbe2)),
    ]:
        x = (-1, 2*U-1, False) if below else (0, U+1, False)
        (le, ls, _), *_ = certify(log_bound((0, U, False), x))
        split_errors = 0
        for i, q in enumerate(ys):
            value, pe, up, distance, midpoint = certify(log_bound((0, q, False), x))
            assert pe and distance < F(1, 1 << 52)
            assert midpoint == (i >= 2) and up == (i in (1, 2))
            # Exact product of q/U with the nearest binary80 log. Rounding
            # the logarithm first sometimes changes even the final value.
            split = certify((point((-1 if below else 1) * q * ls << 34), le, below))
            split_errors += split[0] != value
            print('FYL2X', 'below' if below else 'above', hex(q), '=>', value[0], hex(value[1]), value[2], 'up', up)
        print('value errors with a separately rounded logarithm:', split_errors, 'of', len(ys))
        assert split_errors


if __name__ == '__main__':
    tails()
    adversarial()
    if len(sys.argv) > 1:
        oracle(sys.argv[1])
