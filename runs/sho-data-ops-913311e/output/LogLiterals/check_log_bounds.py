"""Independent rational bounds for three mathematical constants; no input files or host FP."""
from fractions import Fraction as Q


def log_bounds(q, n=48):
    # ln((q+1)/(q-1)) = 2 atanh(1/q). The tail is positive and
    # bounded above by replacing every denominator 2i+1 with 2n+1.
    lo = sum(Q(2, (2*i + 1) * q**(2*i + 1)) for i in range(n))
    first = Q(2, (2*n + 1) * q**(2*n + 1))
    return lo, lo + first / (1 - Q(1, q*q))


def prove(name, lo, hi, exponent, floor_sig, prefix):
    # Bound the exact normalized significand strictly between two adjacent
    # 80-bit integers scaled by 2^-16. In particular, none is a halfway case.
    scale = 1 << (63 - exponent + 16)
    k = (floor_sig << 16) + prefix
    assert 1 << 63 <= floor_sig < (1 << 64) - 1
    assert k < lo * scale < hi * scale < k + 1
    assert 0x8000 < prefix < 0x10000
    print(f'{name}: exp={exponent+16383:04X} RD/RZ={floor_sig:016X} '
          f'RN/RU={floor_sig+1:016X} discarded prefix={prefix:04X}')


if __name__ == '__main__':
    a, b = log_bounds(3)  # ln 2
    c, d = log_bounds(9)  # ln(5/4), so ln 10 = 3 ln 2 + ln(5/4)
    prove('ln(2)', a, b, -1, 0xb17217f7d1cf79ab, 0xc9e3)
    prove('log2(e)', 1/b, 1/a, 0, 0xb8aa3b295c17f0bb, 0xbe87)
    prove('log10(2)', a/(3*b + d), b/(3*a + c), -2, 0x9a209a84fbcff798, 0x8f89)
