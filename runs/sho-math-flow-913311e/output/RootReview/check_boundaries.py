"""Integer certificates for synthetic root families. No files, client inputs or floating point."""
from collections import Counter


UNIT = 1 << 63
LIMIT = 2 * UNIT


def families():
    for k in (0x800000, 0x800001, 0x95a3f2, 0xb504f2, 0xb504f3,
              0xb504f4, 0xc00001, 0xfffffd, 0xfffffe, 0xffffff):
        parity = int(k * k >= 1 << 47)
        for p in (24, 53, 64):
            yield p, parity, k * k << (17 - parity), k << (p - 24), False, False
        square = (2 * k + 1) ** 2
        r = int(square >= 1 << 49)
        m = square << (15 - r)
        for delta in (-1, 0, 1):
            yield 24, r, m + delta, k, True, delta > 0 or (delta == 0 and k % 2 == 1)
    for p in (53, 64):
        for j in (0, 1, 2, 511, 512, 1023, 1024, 2047, 2048, 0xffffe, 0xfffff):
            d = (2 * j + 1) << (64 - p)
            for r, m, k in ((0, UNIT + d, (1 << (p - 1)) + j), (1, LIMIT - d, (1 << p) - 1 - j)):
                yield p, r, m, k, True, False
                if m + 1 < LIMIT:
                    yield p, r, m + 1, k, True, True


def verify():
    counts = Counter()
    for exp, root_exp in ((1, 0x2000), (0x7ffd, 0x5ffe)):
        for p, r, m, k, pe, up in families():
            assert 1 <= exp + r <= 0x7ffe and UNIT <= m < LIMIT
            assert exp + r - 0x3fff == 2 * (root_exp - 0x3fff) + r
            assert 1 << (p - 1) <= k < 1 << p
            scale = 2 * p + r - 65
            n, den = m << max(0, scale), 1 << max(0, -scale)
            assert k * k * den <= n < (k + 1) ** 2 * den
            assert pe == (k * k * den != n)
            diff = 4 * n - (2 * k + 1) ** 2 * den
            assert up == (diff > 0 or (diff == 0 and k % 2 == 1))
            counts[p] += 1
            counts['exact'] += not pe
            counts['tie'] += diff == 0
            counts['increment'] += up
            counts['carry'] += k + up == 1 << p
    print(counts)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('run without -O')
    verify()
