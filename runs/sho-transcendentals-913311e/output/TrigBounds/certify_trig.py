"""Artificial-data check: fit Q160 enclosures into TrigOracle's exact RNE cells.

Takes *only* the peer's synthetic test as inert text; no external code imports,
C++ execution, game input, native FP, or large-integer transcendental library.
"""
from fractions import Fraction
from math import factorial
from pathlib import Path
import re


S = 1 << 160
J = 1 << 63
ONE = (S, S)
BIAS = 0x3fff


def interval(lo, hi):
    assert -(S << 32) < lo <= hi < S << 32
    return lo, hi


def neg(x):
    return -x[1], -x[0]


def add(a, b):
    return interval(a[0] + b[0], a[1] + b[1])


def mul(a, b):
    p = [i * j for i in a for j in b]
    return interval(min(p) // S, -(-max(p) // S))


def idiv(a, n):
    return interval(a[0] // n, -(-a[1] // n))


def div(a, b):
    assert b[0] * b[1] > 0
    return interval(min(i * S // j for i in a for j in b),
                    max(-(-i * S // j) for i in a for j in b))


def atan_pair(n):
    t = Fraction(1, n)
    total = 0
    for k in range(41):
        prev = total
        total += t / (2 * k + 1)
        t /= -n * n
    return min(prev, total), max(prev, total)


def halfpi():
    # tan(4 atan(1/5))=120/119 and tan(4 atan(1/5)-atan(1/239))=1;
    # this positive acute angle is pi/4. Alternating pairs bound both atans.
    a, b = atan_pair(5), atan_pair(239)
    lo, hi = (16 * a[0] - 4 * b[1]) * S, (16 * a[1] - 4 * b[0]) * S
    p = interval(lo // 1, -(-hi // 1))
    assert p[1] - p[0] == 1
    return idiv(p, 2)


def polynomial(r, t, odd):
    value = ONE
    for n in range(40, 0, -2):
        denom = n * (n + 1 if odd else n - 1)
        value = add(ONE, neg(idiv(mul(t, value), denom)))
    return add(mul(r, value) if odd else value, (-1, 1))


def nearest(v):
    return (1 if v >= 0 else -1) * ((abs(v) + S // 2) // S)


def enclosures(z, hp):
    phase = div((z, z), hp)
    k = nearest(phase[0])
    assert -(1 << 31) <= k < 1 << 31 and k == nearest(phase[1])
    r = add((z, z), neg(mul((k * S, k * S), hp)))
    assert -S <= r[0] <= r[1] <= S
    t = mul(r, r)
    s = polynomial(r, t, True)
    c = polynomial(r, t, False)
    s, c = ((s, c), (c, neg(s)), (neg(s), neg(c)), (neg(c), s))[k % 4]
    den = c
    assert den[0] * den[1] > 0
    shift = 0
    while -S >> 16 <= den[0] and den[1] <= S >> 16:
        den = (den[0] << 16, den[1] << 16)
        shift += 16
    q = div(s, den)
    return s, c, (q[0] << shift, q[1] << shift)


def check_cell(a, se, sig, up):
    if se & 0x8000:
        a = neg(a)
    e = (se & 0x7fff) - BIAS
    unit = 1 << (97 + e)
    center = sig * unit
    assert J <= sig < 2 * J
    left = 2 * center - (unit // 2 if sig == J else unit)
    right = 2 * center + unit
    assert left < 2 * a[0] <= 2 * a[1] < right, (a, se, sig, 'midpoint')
    assert a[1] < center if up else center < a[0], (a, se, sig, 'PE/direction')


def main():
    assert factorial(42) > S
    hp = halfpi()
    path = Path(__file__).resolve().parents[1] / 'TrigOracle/tests/lift/whole/test_TrigOracle.cpp'
    text = path.read_text(encoding='utf-8').split('constexpr Vector vectors[] = {', 1)[1].split('};', 1)[0]
    entry = r'(0x[0-9a-f]+),\s*(0x[0-9a-f]+)ull'
    result = r'\{' + entry + r',\s*(true|false)\}'
    row = re.compile(r'\s*\{' + entry + r',\s*' + result + r',\s*' + result + r',\s*' + result + r'\},')
    start = count = 0
    while text[start:].strip():
        m = row.match(text, start)
        assert m is not None
        se, sig, *fields = m.groups()
        start = m.end()
        z = int(sig, 16) << (97 + int(se, 16) - BIAS)
        for negative in (False, True):
            a = enclosures(-z if negative else z, hp)
            for op in range(3):
                exp, mant, up = fields[3 * op:3 * op + 3]
                signed = int(exp, 16) ^ (0x8000 if negative and op != 1 else 0)
                check_cell(a[op], signed, int(mant, 16), up == 'true')
                count += 1
    assert count > 0
    print(f'Q32.160 proved {count} nonzero signed synthetic trig outcomes, including PE/direction.')


if __name__ == '__main__':
    main()
