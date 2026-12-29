"""Exact-integer oracle for fp_calculate_rne. Invented numbers only; no host FP.

usage: python -I -B oracle.py OUT.cpp    (writes test_RoundWitness.cpp, prints a summary)
"""
import random
import sys
from fractions import Fraction
from pathlib import Path

BIAS, TOP, UNIT, FULL = 16383, 0x7FFF, 1 << 63, (1 << 64) - 1
OK, UNSUPPORTED, TINY, OVERFLOW = 0, 0x220, 0x221, 0x222
ADD, SUB, MUL = "add", "subtract", "multiply"
PRECISIONS = (24, 53, 64)


def split(x):
    se, sig = x
    return se >> 15, se & TOP, sig


def canonical(x):
    _, e, s = split(x)
    return s == 0 if e == 0 else e < TOP and s >= UNIT


def scaled(x):
    """Signed integer M with value M * 2**(-16382-63)."""
    neg, e, s = split(x)
    m = s << (e - 1) if s else 0
    return -m if neg else m


def exact(op, a, b):
    """(sign, magnitude, exponent of magnitude bit zero), before rounding."""
    sa, sb = a[0] >> 15, b[0] >> 15
    if op == MUL:
        m = abs(scaled(a) * scaled(b))
        return sa ^ sb, m, 2 * (-16382 - 63)
    if op == SUB:
        sb ^= 1
    x, y = abs(scaled(a)), abs(scaled(b))
    total = (-x if sa else x) + (-y if sb else y)
    # A zero sum is +0 under nearest-even unless both addends are negative.
    sign = int(total < 0) if total else sa & sb
    return sign, abs(total), -16382 - 63


def calculate(op, bits, a, b):
    """(status, result, inexact, incremented)"""
    if bits not in PRECISIONS or op not in (ADD, SUB, MUL) or not canonical(a) or not canonical(b):
        return UNSUPPORTED, None, False, False
    sign, m, base = exact(op, a, b)
    if not m:
        return OK, (sign << 15, 0), False, False
    exponent = base + m.bit_length() - 1
    if exponent < -16382:
        return TINY, None, False, False
    drop = max(m.bit_length() - bits, 0)
    q, rest = divmod(m, 1 << drop)
    twice, whole = 2 * rest, 1 << drop
    up = twice > whole or (twice == whole and q % 2 == 1)
    q += up
    exponent = base + drop + q.bit_length() - 1
    if exponent > 16383:
        return OVERFLOW, None, False, False
    shift = 64 - q.bit_length()
    sig = q << shift if shift >= 0 else q >> -shift  # -shift only after a 65-bit carry
    return OK, (sign << 15 | exponent + BIAS, sig), rest != 0, bool(up)


def verify(op, bits, a, b, got):
    """Second route: rationals and neighbour distances, not the divmod above."""
    status, r, inexact, up = got
    if status == UNSUPPORTED:
        return
    va = Fraction(scaled(a), 1 << 16445)
    vb = Fraction(scaled(b), 1 << 16445)
    v = va + vb if op == ADD else va - vb if op == SUB else va * vb
    if status == TINY:
        assert 0 < abs(v) < Fraction(1, 1 << 16382)
        return
    ulp_top = Fraction(1 << 16383, 1 << (bits - 1))
    if status == OVERFLOW:
        largest = (Fraction(2) - Fraction(1, 1 << (bits - 1))) * (1 << 16383)
        assert abs(v) >= largest + ulp_top / 2
        return
    assert canonical(r) and r[1] % (1 << (64 - bits)) == 0
    w = Fraction(scaled(r), 1 << 16445)
    assert inexact == (w != v) and up == (abs(w) > abs(v))
    if v == 0:
        assert r[1] == 0
        return
    assert (v < 0) == bool(r[0] >> 15)
    # Neighbours of |w| on the bits-wide grid, unbounded above and below.
    mag, e, step = abs(w), (r[0] & TOP) - BIAS, 1 << (64 - bits)
    ulp = Fraction(2) ** (e - bits + 1)
    below = mag - (ulp / 2 if r[1] == UNIT else ulp)
    above = mag + ulp
    here = abs(mag - abs(v))
    for other in (below, above):
        there = abs(other - abs(v))
        assert here < there or (here == there and (r[1] // step) % 2 == 0)


def n(e, sig=UNIT, neg=0):
    return (neg << 15 | e + BIAS, sig)


def negate(x):
    return x[0] ^ 0x8000, x[1]


Z, NZ, ONE = (0, 0), (0x8000, 0), n(0)
LEAST, MOST = n(-16382), n(16383, FULL)


def structured():
    rows = []

    def put(op, bits, a, b):
        rows.append((op, bits, a, b))

    for p in PRECISIONS:
        u = 1 << (64 - p)        # one result ulp, in input significand units
        last = FULL + 1 - u      # largest p-bit significand
        # Every zero sign pair, and zero with a value.  Below 64 bits the
        # surviving operand still has to be rounded.
        for op in (ADD, SUB, MUL):
            for a in (Z, NZ):
                for b in (Z, NZ):
                    put(op, p, a, b)
        for z in (Z, NZ):
            for neg in (0, 1):
                for sig in (UNIT + 1, FULL):
                    for op in (ADD, SUB):
                        put(op, p, n(3, sig, neg), z)
                        put(op, p, z, n(3, sig, neg))
                put(MUL, p, z, n(16383, FULL, neg))
                put(MUL, p, n(-16382, UNIT, neg), z)
        if p < 64:
            half = u >> 1
            for sig in (UNIT, UNIT + u, last - u, last):
                for tail in (half - 1, half, half + 1, 1, u - 1):
                    for neg in (0, 1):
                        put(ADD, p, n(5, sig + tail, neg), Z)
                        put(MUL, p, n(5, sig + tail, neg), ONE)
                # A tie seen at 64 bits that a farther term breaks: rounding
                # to 64 first gives the wrong answer in one of these.
                for g in (65, 66, 70, 128, 129, 200):
                    put(ADD, p, n(0, sig + half), n(-g))
                    put(SUB, p, n(0, sig + half), n(-g))
                    put(SUB, p, n(-g), n(0, sig + half))
        # Midpoint of the p-bit grid built from two p-bit operands.
        for sig in (UNIT, UNIT + u, last):
            for tail in (UNIT, UNIT + 1, UNIT + u, FULL):
                for e in (-p - 1, -p, 1 - p):
                    put(ADD, p, n(0, sig), n(e, tail))
                    put(SUB, p, n(0, sig), n(e, tail))
                    put(ADD, p, n(0, sig, 1), n(e, tail, 1))
                    put(SUB, p, n(e, tail), n(0, sig))
        # Alignment boundaries.
        for g in (0, 1, 31, 32, 63, 64, 65, 66, 127, 128, 129, 192, 5000, 32765):
            hi = 16383 if g > 16000 else 40
            for a, b in ((UNIT, UNIT), (UNIT, FULL), (UNIT + u, UNIT + 1), (last, FULL)):
                put(ADD, p, n(hi, a), n(hi - g, b, g & 1))
                put(SUB, p, n(hi, a), n(hi - g, b))
                put(SUB, p, n(hi - g, b, 1), n(hi, a, 1))
        # Cancellation, total and partial.
        for a, b in ((n(7, FULL), n(7, FULL)), (n(7, UNIT + 1), n(7, UNIT)), (n(7), n(6, FULL)),
                     (n(7, FULL), n(7, FULL - u)), (n(7, UNIT + 3), n(5, FULL)),
                     (n(7, UNIT + 1), n(6, FULL)), (n(7, 0xDEADBEEF12345678), n(7, 0xDEADBEEF02345679))):
            put(SUB, p, a, b)
            put(SUB, p, b, a)
            put(ADD, p, a, negate(b))
            put(SUB, p, negate(a), negate(b))
        # Products: exact, carry-out, ties in both normalizations.
        three = 3 << 62
        for a, b in ((UNIT, UNIT), (three, three), (FULL, FULL), (last, last), (UNIT + u, UNIT + u),
                     (UNIT + u, three), (UNIT + 3 * u, three), (UNIT + u, last - u), (UNIT + u, last),
                     (UNIT + 1, FULL), (UNIT + 1, FULL - 1), (0xFFFFFFFEDCBA9876, 0xFFFFFFFF87654321)):
            put(MUL, p, n(11, a), n(-9, b, 1))
            put(MUL, p, n(11, b, 1), n(-9, a, 1))
        # Range edges.
        put(MUL, p, n(16383, last), ONE)
        put(MUL, p, n(16383, last), n(1))
        put(MUL, p, n(8191), n(8192))
        put(MUL, p, n(8192), n(8192))
        put(MUL, p, n(8191, FULL), n(8192, UNIT + 1))
        put(MUL, p, MOST, MOST)
        put(MUL, p, MOST, ONE)
        put(MUL, p, LEAST, MOST)
        put(MUL, p, n(-8191), n(-8191))
        put(MUL, p, n(-8191), n(-8192))
        put(MUL, p, n(-8191, FULL), n(-8192, UNIT))
        put(MUL, p, n(-8191, FULL), n(-8192, FULL, 1))
        put(MUL, p, LEAST, LEAST)
        put(MUL, p, LEAST, n(-1, FULL))      # would round to the least normal
        put(MUL, p, LEAST, n(0, FULL))
        for neg in (0, 1):
            put(ADD, p, n(16383, last, neg), n(16383 - p, UNIT, neg))     # tie, odd, carries out
            put(ADD, p, n(16383, last, neg), n(16382 - p, FULL, neg))     # just under
            put(ADD, p, n(16383, last, neg), n(-16382, UNIT, neg))
            put(ADD, p, n(16383, last - u, neg), n(16383 - p, UNIT, neg)) # tie, even
            put(ADD, p, n(16382, last, neg), n(16382 - p, UNIT, neg))     # carry into top exponent
        put(ADD, p, MOST, Z)
        put(ADD, p, MOST, MOST)
        put(SUB, p, MOST, MOST)
        put(SUB, p, MOST, LEAST)
        put(SUB, p, LEAST, MOST)
        put(ADD, p, LEAST, LEAST)
        put(ADD, p, LEAST, Z)
        put(ADD, p, n(-16382, FULL), Z)
        put(SUB, p, LEAST, LEAST)
        put(SUB, p, n(-16382, UNIT + 1), LEAST)
        put(SUB, p, LEAST, n(-16382, UNIT + 1))
        put(SUB, p, n(-16381), n(-16382, UNIT + 1))
        put(SUB, p, n(-16381), LEAST)
        put(SUB, p, n(-16319, UNIT + 1), n(-16319))
        put(SUB, p, n(-16320, UNIT + 1), n(-16320))
        # Noncanonical operands on either side, also beside zero.
        for bad in ((0, 1), (0x8000, UNIT), (0, FULL), (1, UNIT - 1), (0x4000, 0), (0xBFFF, 1),
                    (0x7FFF, UNIT), (0xFFFF, UNIT), (0x7FFF, 3 << 62), (0xFFFF, FULL), (0x7FFF, 0)):
            for op in (ADD, SUB, MUL):
                for other in (ONE, Z):
                    put(op, p, bad, other)
                    put(op, p, other, bad)
    for bits in (0, 1, 23, 25, 32, 52, 54, 63, 65, 80, 0xFFFFFFFF):
        for op in (ADD, SUB, MUL):
            put(op, bits, ONE, ONE)
            put(op, bits, Z, NZ)
    return rows


def sampled(count, seed):
    rng, rows = random.Random(seed), []

    def sig(p):
        kind = rng.randrange(5)
        if kind == 0:
            return UNIT | rng.getrandbits(63)
        if kind == 1:
            return UNIT | rng.getrandbits(p - 1) << (64 - p)
        if kind == 2:
            return UNIT | 1 << rng.randrange(63)
        if kind == 3:
            return FULL - (1 << rng.randrange(63))
        return (UNIT | rng.getrandbits(p - 1) << (64 - p)) ^ (1 << max(63 - p, 0))

    for _ in range(count):
        p = rng.choice(PRECISIONS)
        op = rng.choice((ADD, SUB, MUL))
        e = rng.randrange(-200, 200)
        if op == MUL:
            f = rng.randrange(-200, 200)
        else:
            f = e - rng.choice((0, 1, 2, p - 1, p, p + 1, rng.randrange(140)))
        a, b = n(e, sig(p), rng.randrange(2)), n(f, sig(p), rng.randrange(2))
        rows.append((op, p, a, b) if rng.randrange(2) else (op, p, b, a))
    return rows


# Worked by hand, not by calculate().
ANCHORS = [
    (ADD, 24, ONE, n(-24), (OK, ONE, True, False)),
    (ADD, 24, n(0, UNIT + (1 << 40)), n(-24), (OK, n(0, UNIT + (2 << 40)), True, True)),
    (ADD, 53, ONE, n(-53, UNIT + 1), (OK, n(0, UNIT + (1 << 11)), True, True)),
    (ADD, 24, n(0, UNIT + (1 << 39)), n(-70), (OK, n(0, UNIT + (1 << 40)), True, True)),
    (SUB, 24, n(0, UNIT + (3 << 39)), n(-70), (OK, n(0, UNIT + (1 << 40)), True, False)),
    (SUB, 64, ONE, n(-65), (OK, ONE, True, True)),
    (SUB, 24, ONE, n(-24), (OK, n(-1, FULL + 1 - (1 << 40)), False, False)),
    (SUB, 24, Z, n(0, FULL), (OK, n(1, UNIT, 1), True, True)),
    (SUB, 53, NZ, Z, (OK, NZ, False, False)),
    (SUB, 53, Z, Z, (OK, Z, False, False)),
    (MUL, 24, n(0, UNIT + (1 << 40)), n(0, 3 << 62), (OK, n(0, (3 << 62) + (2 << 40)), True, True)),
    (MUL, 24, MOST, ONE, (OVERFLOW, None, False, False)),
    (MUL, 53, LEAST, n(-1, FULL), (TINY, None, False, False)),
]


def number(x):
    return f"0x{x[0]:04x}, 0x{x[1]:016x}ULL"


def emit(rows):
    body = []
    for op, bits, a, b in rows:
        status, r, inexact, up = calculate(op, bits, a, b)
        body.append(f"    {{{'asm'['add subtract multiply'.split().index(op)]!r}, {bits}u, {number(a)}, "
                    f"{number(b)}, 0x{status:x}, {number(r or Z)}, {int(inexact)}, {int(up)}}},")
    return TEMPLATE.replace("@ROWS@", "\n".join(body))


TEMPLATE = Path(__file__).with_name("test_RoundWitness.in").read_text(encoding="utf8")


def main():
    rows = list(dict.fromkeys(structured() + sampled(400, 20261229)))
    for *key, want in ANCHORS:
        assert calculate(*key) == want, (key, want, calculate(*key))
    for row in rows:
        verify(*row, calculate(*row))
    extra = sampled(20000, 7)
    for row in extra:
        verify(*row, calculate(*row))
    Path(sys.argv[1]).write_text(emit(rows), encoding="utf8", newline="\n")
    seen = {}
    for row in rows:
        s, _, ix, up = calculate(*row)
        key = (f"{row[1]}" if row[1] in PRECISIONS else "other", f"{s:#x}" + (" exact" if not s and not ix else " up" if up else " down" if not s else ""))
        seen[key] = seen.get(key, 0) + 1
    print(len(rows), "emitted rows;", len(ANCHORS), "hand anchors;", len(extra), "further samples, two routes agree")
    for key in sorted(seen):
        print(*key, seen[key])


if __name__ == "__main__":
    main()
