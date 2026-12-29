"""Independent integer oracle for synthetic square-root arithmetic (no client inputs)."""
import math
import random


BITS = (24, 53, 64)
UNIT = 1 << 63
MASK = 2 * UNIT - 1
BIAS = 16383


def oracle(bits, exp, sig):
    # Scale the *square* to an integer without any loss, then decide between
    # adjacent output encodings by comparing the exact input with midpoint^2.
    n = sig << (63 + ((exp - BIAS) % 2))
    step = 1 << (64 - bits)
    low = math.isqrt(n) // step
    mid2 = (step * (2 * low + 1)) ** 2
    up = 4 * n > mid2 or (4 * n == mid2 and bool(low % 2))
    ans = (low + up) * step
    e = BIAS + (exp - BIAS) // 2
    return (e + 1, UNIT, True, up) if ans > MASK else (e, ans, (low * step) ** 2 != n, up)


def limb_root(bits, exp, sig):
    # Unsigned-word recurrence, tested against the exact midpoint-square oracle.
    k = 1 + ((exp + BIAS) % 2)
    frac = (sig << k) & MASK
    q, hi, rem = 1, 0, (sig >> (64 - k)) - 1
    for i in range(1, bits):
        assert hi == 0 and rem <= 2 * q
        if rem == frac == 0:
            q <<= bits - i
            break
        hi, rem = rem >> 62, (rem << 2 & MASK) | (frac >> 62)
        frac = frac << 2 & MASK
        thi, tlo = q >> 62, (q << 2 & MASK) | 1
        take = (hi, rem) >= (thi, tlo)
        if take:
            hi -= thi + (rem < tlo)
            rem = (rem - tlo) & MASK
        q = (q << 1) | take
        assert 0 <= hi <= 1 and (hi << 64 | rem) <= 2 * q
    up = bool(hi or rem > q or (rem == q and (frac > UNIT // 2 or (frac == UNIT // 2 and q & 1))))
    value = (q + up) << (64 - bits)
    e = (exp + BIAS) // 2
    return (e + (value > MASK), UNIT if value > MASK else value, bool(hi or rem or frac), up)


def fixtures():
    # Exact 24-bit midpoint squares and immediately adjacent input encodings.
    for j in (0, 1):
        q = (1 << 23) + j
        mid = (2 * q + 1) ** 2 << 15
        for delta in (-1, 0, 1):
            yield 24, BIAS, mid + delta
    last = (2 * ((1 << 24) - 1) + 1) ** 2 << 14  # tie crosses the binade, odd input exponent
    for delta in (-1, 0, 1):
        yield 24, BIAS + 1, last + delta
    for p in BITS:
        yield p, BIAS + 1, UNIT                  # irrational, opposite C1 across PC modes
        yield p, BIAS + 1, MASK                  # carry or no carry into a binade
        yield p, 1, UNIT                         # sqrt(min normal)
        yield p, 0x7ffe, MASK                    # extended output exponents, not float/double
    yield 53, BIAS, UNIT + 3 * (1 << 11)         # rounding first to 64 would produce a false tie
    yield 53, 0x3ffe, 9 << 60                    # sqrt(9/16) = 3/4
    yield 64, 0x3ffe, UNIT                       # odd negative exponent
    yield 64, BIAS, UNIT + 1                     # immediately above a perfect square
    yield 64, BIAS + 1, 0xe414da4f468482ff       # 65-bit final remainder (low limb alone rounds down)


def main():
    rng = random.Random(7321501)
    fixtures_count = 0
    for p, e, s in fixtures():
        want = oracle(p, e, s)
        assert limb_root(p, e, s) == want, (p, e, hex(s), want)
        fixtures_count += 1
        print(f'{p:2d} {e:04x} {s:016x} -> {want[0]:04x} {want[1]:016x} {int(want[2])} {int(want[3])}')
    count = 0
    for p in BITS:
        for _ in range(4096):
            e = rng.randrange(1, 0x7fff)
            s = UNIT | rng.getrandbits(63)
            assert limb_root(p, e, s) == oracle(p, e, s), (p, e, hex(s))
            count += 1
    print(f'{fixtures_count} fixed, {count} fixed-seed synthetic samples agreed; no client data read')


if __name__ == '__main__':
    main()
