"""Certify invented atan2 binary80 fixtures using positive rational quadrature terms.

No floating point, external inputs, or backend code. Output is the initializer
for test_AngleOracle.cpp. All angles are expressed in radians.
"""
from fractions import Fraction
from functools import cache

BITS = 256
Q = 1 << BITS
MAX = (1 << 64) - 1


def ceildiv(n, d):
    return -(-n // d)


@cache
def principal(x):
    """Integer endpoints in units of 1/Q for atan(x) on [0,1]."""
    a, b = x.numerator, x.denominator
    assert 0 <= a <= b
    aa = a*a
    den = aa + b*b
    # Integrate x/(1+x^2 t^2) = [x/(1+x^2)] sum z^j(1-t^2)^j,
    # 0<=t<=1, z=x^2/(1+x^2)<=1/2. Integration by parts gives
    # I_0=1 and I_(j+1)=(2j+2)/(2j+3) I_j for I_j=int (1-t^2)^j dt.
    tlo, thi = (Q*a*b)//den, ceildiv(Q*a*b, den)
    slo = shi = 0
    for k in range(2, 450, 2):
        slo, shi = slo+tlo, shi+thi
        tlo = (tlo*k*aa)//((k+1)*den)
        thi = ceildiv(thi*k*aa, (k+1)*den)
    # Every ratio is <= z <= 1/2: whole positive tail <=2*first omitted.
    return slo, shi+2*thi


def scale(i, n):
    return i[0]*n, i[1]*n


def sub(i, j):
    return i[0]-j[1], i[1]-j[0]


PI4 = principal(Fraction(1))


def angle(r, negative_x=False):
    """Absolute atan2 for nonzero magnitudes y/x=r."""
    i = principal(r) if r <= 1 else sub(scale(PI4, 2), principal(1/r))
    return sub(scale(PI4, 4), i) if negative_x else i


def rne_one(n):
    e = n.bit_length()-1-BITS
    step = 1 << (BITS+e-63)
    s, rem = divmod(n, step)
    s += (2*rem > step or (2*rem == step and s % 2 == 1))
    if s == 1 << 64:
        s //= 2
        e += 1
    return s, e


def certify(i):
    lo, hi = i
    s, e = rne_one(lo)
    assert (s, e) == rne_one(hi), 'RNE ambiguous'
    rep = s << (BITS+e-63)
    assert rep < lo or rep > hi, 'PE or increment ambiguous'
    return s, e, rep > hi


def neighbors(x):
    """Two Farey neighbors bracketing x under the 64-bit denominator cap."""
    p, q, u, v = 0, 1, 1, 0
    n, d = x.as_integer_ratio()
    while True:
        a, rem = divmod(n, d)
        if q+a*v > MAX:
            break
        assert rem
        p, q, u, v = u, v, p+a*u, q+a*v
        n, d = d, rem
    k = (MAX-q)//v
    return sorted((Fraction(p+k*u, q+k*v), Fraction(u, v)))


def hard(label, target, e, negative_x=False, ratio_scale=1, search_bits=168):
    """Find adjacent 64-bit ratios whose angles strictly straddle target."""
    assert target.denominator <= Q and Q % target.denominator == 0
    t = int(target*Q)
    # Search for a dyadic proxy to the inverse. The proxy need not be the
    # true inverse: both final strict sidedness and distances are proved below.
    denom = 1 << search_bits
    l, h = 0, denom
    while h-l > 1:
        m = (h+l)//2
        i = angle(Fraction(m, denom)*ratio_scale, negative_x)
        assert i[1] < t or i[0] > t
        if (i[1] < t) != negative_x:
            l = m
        else:
            h = m
    rs = neighbors(Fraction(l, denom))
    if negative_x:
        rs.reverse()
    a, b = (angle(r*ratio_scale, negative_x) for r in rs)
    assert a[1] < t < b[0]
    ulp = 1 << (BITS+e-63)
    assert max(t-a[0], b[1]-t)*(1 << 48) < ulp, 'not a hard case'
    return [(label+' below', rs[0]), (label+' above', rs[1])]


def fmt(o):
    s, e, inc = o
    return '{0x%016xULL, %2d, %s}' % (s, e, str(inc).lower())


def main():
    f = Fraction
    rows = [
        ('diagonal', f(1)), ('half ratio', f(1, 2)), ('double ratio', f(2)),
        ('below diagonal', f((1 << 63)-1, 1 << 63)),
        ('above diagonal', f(1 << 63, (1 << 63)-1)),
    ]
    # Thresholds include both parities, a binade carry and both sides of a
    # representable angle (same rounded bytes but opposite C1).
    rows += hard('even midpoint', f(3,4)+f(1,1<<65), -1)
    rows += hard('odd midpoint', f(3,4)+f(3,1<<65), -1)
    rows += hard('exact grid point', f(3,4), -1)
    rows += hard('binade transition', f(1,2)-f(1,1<<66), -2)
    rows += hard('negative-x midpoint', f(5,2)+f(1,1<<63), 1, True)
    # The forward-error derivation in result.md bounds the reviewed
    # algorithm's enclosures on these normal cases by 64 Q160 units.
    # Perform the sensitivity check independently of backend arithmetic.
    def guarded(i, shift=0):
        margin = 1 << (BITS-160+6+shift)
        value = certify(i)
        assert certify((i[0]-margin, i[1]+margin)) == value
        return value

    for label, r in rows:
        a = fmt(guarded(angle(r)))
        b = fmt(guarded(angle(r, True)))
        print('    {0x%016xULL, 0x%016xULL, %s, %s},  // %s' %
              (r.numerator, r.denominator, a, b, label))
    # Quotient rounding is *not* angle rounding. Construct neighbors using
    # the numerator of q-grid times its denominator: the residue is +1 in
    # both cases. A single bit of exponent changes which side atan lands on.
    x = (1 << 63)+3
    for y, d, grid in [(0xeaaaaaaaaaaaaab0, 64, 1 << 64),
                       (0xeaaaaaaaaaaaaab0, 65, 1 << 64),
                       (0xd55555555555555a, 63, 1 << 63),
                       (0xd55555555555555a, 64, 1 << 63)]:
        k, residue = divmod(grid*y, x)
        assert residue == 1
        if grid == 1 << 64:
            assert k % 2  # midpoint
        r = f(y, x << d)
        a = angle(r)
        t = k*(Q//(grid << d))
        assert (a[1] < t) if d == grid.bit_length()-1 else (a[0] > t)
        print('quotient challenge: y=%016x x=%016x d=%d %s' %
              (y, x, d, fmt(guarded(a, -d))))
    # In QII, even at exponent gap 66 it is not sound to return pi/2 with
    # pi/2's flags. Two tiny x components straddle the representable result.
    vertical = [guarded(angle((1 << 66)/q, True)) for q in (f(7,4), f(15,8))]
    assert vertical[0][:2] == vertical[1][:2] and vertical[0][2] and not vertical[1][2]
    for result in vertical:
        print('QII near vertical:', fmt(result))
    # A Q160 enclosure of either of these angles must touch the grid point:
    # the entire difference from the exactly represented RNE value is smaller
    # than one Q160 unit. Prove the side anyway using the independent oracle.
    point = f(vertical[0][0], 1 << 63)
    for label, r in hard('sub-Q160', point, 0, True, 1 << 66, 144):
        i = angle(r*(1 << 66), True)
        assert max(abs(v-int(point*Q)) for v in i) < (Q >> 160)
        print('%s: y=%016x x=%016x %s' % (label, r.numerator, r.denominator, fmt(certify(i))))
    for label, i in [('pi/2', scale(PI4,2)), ('pi', scale(PI4,4))]:
        print(label, fmt(certify(i)))


if __name__ == '__main__':
    main()
