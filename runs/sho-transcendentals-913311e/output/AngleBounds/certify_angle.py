"""Rational proof control for invented atan2 fixtures; never evaluates C++.

The optional argument is the AngleOracle synthetic fixture. Only its literal
integer pairs and expected numbers are used. See result.md for the derivation
of the conservative 64-unit enclosure for the Q160 path.
"""
from fractions import Fraction as F
from functools import cache
from pathlib import Path
import re
import sys


U = 1 << 63
MAX = 2*U - 1
TINY = F(1, 1 << 16382)


@cache
def small(r):
    """Two consecutive exact alternating sums for r<=1/2."""
    assert 0 < r <= F(1, 2)
    n = 2 if (r * (1 << 48)) < 1 else 96
    s = 0
    term, factor = r, -r*r
    for j in range(n):
        s += term / (2*j+1)
        term *= factor
    return s, s + term/(2*n+1)


# Independent reduction around atan(1/2), and pi/4=atan(1/2)+atan(1/3).
HALF = small(F(1, 2))
PI = tuple(4*(h+t) for h, t in zip(HALF, small(F(1, 3))))


@cache
def angle(r):
    if r > 1:
        return tuple(p/2-t for p, t in zip(PI, reversed(angle(1/r))))
    if 2*r > 1:
        return tuple(h+t for h, t in zip(HALF, small((2*r-1)/(2+r))))
    return small(r)


def certify(y, x, d, negative=False):
    """Inputs (y, x*2^d); d>=0. Return significand, unbiased exponent and C1."""
    r = F(y, x << d)
    lo, hi = angle(r)
    if negative:
        lo, hi = PI[0]-hi, PI[1]-lo
    # Derive the exponent difference of the *unreduced* input components.
    gap = d + x.bit_length() - y.bit_length()
    normalized = not negative and 2*r < 1
    if not (normalized and gap >= 66):
        extra = F(64, 1 << (160 + (gap if normalized else 0)))
        lo, hi = lo-extra, hi+extra
    if hi < TINY:
        return None
    assert TINY < lo <= hi
    e = lo.numerator.bit_length() - lo.denominator.bit_length()
    if lo < F(2)**e:
        e -= 1
    s = (lo / (F(2)**(e-63)) + F(1, 2)) // 1
    if s == 2*U:
        s //= 2
        e += 1
    assert U <= s < 2*U
    step = F(2)**(e-63)
    rep = s*step
    # Strict same Voronoi cell AND same side of the answer, including at a
    # binade transition. No test here relies on a tie or an exact nonzero.
    assert rep-step/(4 if s == U else 2) < lo and hi < rep+step/2
    assert hi < rep or rep < lo
    return s, e, hi < rep


def proof():
    assert 3**102 > 2**160
    for k in range(1, 160):
        n = 1+79//k
        assert (n-1)*k < 80 <= n*k
        assert (2*n+1) << (2*n*k) > 2 << 160
    assert F(8, 3 << 132) < F(1, 1 << 129)
    assert F(1, MAX << 65) > F(1, 1 << 129)
    # See result.md: closed width recurrence in integer units of 2^-160.
    assert 1+2+6*2+F(27, 100)*24 < 24
    assert 2*24+2+2+2+2+2+1 < 64
    for d in (1, 2, 3, 4, 7, 10, 20, 27, 28, 31, 32):
        y, x = (U, U+1) if d == 1 else (MAX, U)
        s, e, up = certify(y, x, d)
        print('    {%2d, 0x%016xULL, %3d, %s},' % (d, s, e, str(up).lower()))
    for d in (33, 40, 41, 65, 66, 67, 16381, 16382):
        assert certify(MAX, U, d) == (MAX, -d, True)
    for d in (65, 66, 16381, 16382):
        for y, x, s, shift, inc in (
            (U, U, U, 0, True), (U+1, U, U+1, 0, True),
            (MAX, MAX-1, U+1, 0, True), (MAX-1, MAX, MAX, -1, True),
            (U, 7*U//4, 0x9249249249249249, -1, False),
            (U, 3*U//2, 0xaaaaaaaaaaaaaaab, -1, True),
            (7*U//4, 3*U//2, 0x9555555555555555, 0, False)):
            tiny = d == 16382 and y <= x
            assert certify(y, x, d) == (None if tiny else (s, shift-d, inc))
    for d in (16383, 32765):
        assert certify(MAX, U, d) is None
    for d in (65, 66, 80, 81, 97, 98, 160, 161, 32765):
        p = 0xc90fdaa22168c235
        assert certify(U, U, d, True) == (p, 1, True)
        for neg in (False, True):
            assert certify(U << d, U, 0, neg) == (p, 0, not neg or d != 65)
    print('Thresholds, rational and dyadic quotients, tiny refusals, reflected extremes certified.')


def peer(path):
    text = Path(path).read_text(encoding='utf-8')
    word = r'0x([0-9a-f]+)ULL'
    rounded = r'\{' + word + r',\s*(-?\d+), (true|false)\}'
    pattern = r'\{' + ', '.join((word, word, rounded, rounded)) + r'\}'
    rows = re.findall(pattern, text)
    assert len(rows) == 15
    for y, x, s, e, inc, t, f, up in rows:
        assert certify(int(y, 16), int(x, 16), 0) == (int(s, 16), int(e), inc == 'true')
        assert certify(int(y, 16), int(x, 16), 0, True) == (int(t, 16), int(f), up == 'true')
    cases = re.findall(r'\{' + word + r', (\d+), ' + word + r', (true|false)\}', text)
    assert len(cases) == 4
    for y, d, s, inc in cases:
        assert certify(int(y, 16), U+3, int(d)) == (int(s, 16), -int(d), inc == 'true')
    for x, inc in ((7*U//4, True), (15*U//8, False)):
        assert certify(U << 66, x, 0, True) == (0xc90fdaa22168c235, 0, inc)
    proof_limited = re.findall(r'\{' + word + ', ' + word + r', (true|false)\}', text)
    assert len(proof_limited) == 2
    target = F(0xc90fdaa22168c235, U)
    for y, x, inc in proof_limited:
        offset = angle(F(int(x, 16), int(y, 16) << 66))
        diff = tuple(p/2 + t - target for p, t in zip(PI, offset))
        if inc == 'true':
            assert -F(1, 1 << 191) < diff[0] <= diff[1] <= -F(1, 1 << 192)
        else:
            assert F(1, 1 << 194) <= diff[0] <= diff[1] < F(1, 1 << 193)
    print('Peer: certified 30 asymmetric octant outcomes, 4 quotient challenges, 2 axis neighbors,')
    print('and 2 sub-Q160 cases at distances 2^[-192,-191) and 2^[-194,-193) from target.')


if __name__ == '__main__':
    proof()
    if len(sys.argv) > 1:
        peer(sys.argv[1])
