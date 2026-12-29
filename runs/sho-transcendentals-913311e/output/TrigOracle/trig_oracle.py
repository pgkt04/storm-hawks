"""Independent artificial binary80 trigonometric fixtures. No libm, pi or machine FP.

Generate the initialization rows with --emit. Default: check the checked-in rows.
"""
from fractions import Fraction as Q
from pathlib import Path
import sys


BIAS = 16383
J = 1 << 63
GRID = 1 << 384
TEST = Path(__file__).parent / 'tests/lift/whole/test_TrigOracle.cpp'


def hull(a, b):
    """Outward rounding only for compact intermediate rationals."""
    return Q((a * GRID) // 1, GRID), Q(-((-b * GRID) // 1), GRID)


def product(a, b):
    corners = [x * y for x in a for y in b]
    return min(corners), max(corners)


def alternating(x, degree):
    """Enclose by two consecutive alternating sums, beginning with x or 1."""
    assert 0 < x <= 1 and degree in (0, 1)
    term = total = x ** degree
    factor = -x * x
    for k in range(degree + 2, degree + 83, 2):
        term *= factor / ((k - 1) * k)
        prev, total = total, total + term
    return hull(min(prev, total), max(prev, total))


def trig(x):
    # Use exact binary halvings followed by angle doubling, never pi reduction.
    n = 0
    while x > 1:
        x /= 2
        n += 1
    s, c = alternating(x, 1), alternating(x, 0)
    for _ in range(n):
        sc = product(s, c)
        cc, ss = product(c, c), product(s, s)
        s = hull(2 * sc[0], 2 * sc[1])
        c = hull(cc[0] - ss[1], cc[1] - ss[0])
    assert c[0] * c[1] > 0
    return s, c, product(s, (1 / c[1], 1 / c[0]))


def rounded(bounds):
    """Prove one normal result by strict inclusion in its Voronoi cell."""
    lo, hi = bounds
    assert lo <= hi and lo * hi > 0
    sign = 0
    if hi < 0:
        sign = 0x8000
        lo, hi = -hi, -lo
    exp = lo.numerator.bit_length() - lo.denominator.bit_length()
    if lo < Q(2) ** exp:
        exp -= 1
    unit = Q(2) ** (exp - 63)
    sig = (lo / unit + Q(1, 2)) // 1
    if sig == 2 * J:
        sig = J
        exp += 1
        unit *= 2
    assert J <= sig < 2 * J and 0 < exp + BIAS < 0x7fff
    y = sig * unit
    # At a binade boundary the preceding spacing is half the new spacing.
    left = y - unit / (4 if sig == J else 2)
    right = y + unit / 2
    assert left < lo <= hi < right
    assert hi < y or y < lo  # PE and magnitude direction are BOTH forced
    return (sign | (exp + BIAS), sig, hi < y), min(lo - left, right - hi) / unit


def root(k):
    """Largest integral r with (r / J)**3 <= k."""
    lo, hi = J, 2 * J
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if mid ** 3 <= k * J ** 3:
            lo = mid
        else:
            hi = mid
    return lo


def samples():
    # For x=m*2^-32, leading displacement in ulps from x is m^3/12
    # for sin and m^3/6 for tan. Cosine's displacement from 1 is m^2/2
    # in units of its predecessor spacing. Certify both sides independently.
    for op, m in enumerate((root(6), J, root(3))):
        for offset in (-16384, 16384):
            exp, sig = -32, m + offset
            if sig < J:
                exp, sig = exp - 1, sig * 2
            yield exp, sig, op
    # Synthetic dyadics in all quadrants, both sides of reduction boundaries,
    # and pairs separated by one input ulp around the pole and the sine zero.
    p = 0xc90fdaa22168c235
    for exp, sig in [
        (-34, 2 * J - 1), (-33, J), (-2, J), (-1, p - 1), (-1, p), (0, J),
        (0, p - (1 << 35)), (0, p + (1 << 35)),
        (0, p - 1), (0, p), (1, J), (1, 5 * J // 4),
        (1, p - 1), (1, p), (2, J), (2, 5 * J // 4),
        (2, 3 * J // 2), (3, J), (12, J + 1), (30, p),
        (30, p + (p >> 30)), (30, 2 * J - 1), (31, J + 1),
    ]:
        yield exp, sig, None


def margins(x, s, c):
    """Separate safety check: the Q160 error budget in result.md can certify these."""
    u = Q(1, 1 << 160)
    cap = -((-x) // 1)
    assert Q(2, 3) * x + 1 < (1 << 31) and x + 2 < (1 << 32)
    separation = abs(s[0]) - abs(c[0])
    assert abs(separation) > 4 * (cap + 1) * u + (s[1] - s[0]) + (c[1] - c[0])
    b = (3 * cap + 8) * u
    assert min(map(abs, c)) > 3 * b
    sw, cw = (s[0] - b, s[1] + b), (c[0] - b, c[1] + b)
    a, z = product(sw, (1 / cw[1], 1 / cw[0]))
    d = u / min(1, *map(abs, cw))
    return sw, cw, (a - d, z + d)


def bits(se, sig):
    return f'0x{se:04x}, 0x{sig:016x}ull'


def rows():
    for exp, sig, hard in samples():
        x = Q(sig, J) * Q(2) ** exp
        s, c, t = trig(x)
        results = [rounded(z) for z in (s, c, t)]
        if x >= Q(1, 1 << 33):
            for wide, (expected, _) in zip(margins(x, s, c), results):
                assert rounded(wide)[0] == expected
        if hard is not None:
            assert results[hard][1] < Q(1, 1 << 46)
            below = x * (1 << 32) < (root(6), J, root(3))[hard] / Q(J)
            assert results[hard][0][2] == (below != (hard == 2))
        fields = [bits(exp + BIAS, sig)]
        for (se, mant, up), _ in results:
            fields.append('{' + bits(se, mant) + ', ' + ('true' if up else 'false') + '}')
        yield '    {' + ',\n     '.join(fields) + '},'


if __name__ == '__main__':
    vectors = '\n'.join(rows())
    if sys.argv[1:] == ['--emit']:
        print(vectors)
    else:
        assert not sys.argv[1:]
        contents = TEST.read_text(encoding='ascii')
        assert contents.split('constexpr Vector vectors[] = {\n')[1].split('\n};')[0] == vectors
        print('Certified all nonzero TrigOracle rows (both signs by parity).')
