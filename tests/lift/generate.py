"""Generate inert C++ test data with exact rational arithmetic. No client inputs."""

import argparse
from collections import Counter
from dataclasses import dataclass
from fractions import Fraction
from hashlib import sha256
from itertools import combinations_with_replacement, product
import json
from pathlib import Path
from random import Random


def power(e):
    return Fraction(1 << e) if e >= 0 else Fraction(1, 1 << -e)


@dataclass(frozen=True)
class Binary:
    precision: int
    bias: int
    explicit: bool

    @property
    def width(self):
        return self.precision - 1 + self.explicit

    @property
    def sign(self):
        return 1 << (self.bias.bit_length() + 1 + self.width)

    @property
    def infinity(self):
        return ((2 * self.bias + 1) << self.width) | (self.explicit << (self.precision - 1))

    @property
    def minimum(self):
        return power(1 - self.bias)

    def decode(self, bits):
        """(codec refusal status, exact finite value); raw sign stays available for zero."""
        field, mant = divmod(bits & (self.sign - 1), 1 << self.width)
        leading = 1 << (self.precision - 1)
        if self.explicit and bool(field) != bool(mant & leading):
            return 0x202, None
        if field == 2 * self.bias + 1:
            return 0x201, None
        if field and not self.explicit:
            mant += leading
        unit = power(max(field, 1) - self.bias - (self.precision - 1))
        return 0, (-mant if bits & self.sign else mant) * unit

    def encode(self, x, negative_zero=False):
        """One rounding directly to destination units, never through a host float."""
        if not x:
            return self.sign if negative_zero else 0
        sign = self.sign if x < 0 else 0
        v = abs(x)
        e = v.numerator.bit_length() - v.denominator.bit_length()
        if v < power(e):
            e -= 1
        e = max(1 - self.bias, e)
        mant = round(v / power(e - self.precision + 1))  # Fraction: nearest, ties even
        if mant == 1 << self.precision:
            mant //= 2
            e += 1
        if e > self.bias:
            return sign | self.infinity
        leading = 1 << (self.precision - 1)
        field = e + self.bias if mant >= leading else 0
        if field and not self.explicit:
            mant -= leading
        return sign | (field << self.width) | mant


S = Binary(24, 127, False)
X = Binary(64, 16383, True)
J = 1 << 63
MASK = (1 << 64) - 1
ONE = (16383 << 64) | J
MIN = (1 << 64) | J
MAX = (32766 << 64) | MASK
BINARY = ('add', 'mul')


def oracle(op, a, b=0):
    """Returns status, raw result, and fact mask. Failure leaves no result/facts."""
    src = S if op == 'widen' else X
    dst = S if op == 'narrow' else X
    refusal, x = src.decode(a)
    if op in BINARY:
        bad, y = X.decode(b)
        if refusal or bad or 0 < abs(x) < X.minimum or 0 < abs(y) < X.minimum:
            return 0x220, 0, 0
        if op == 'add':
            exact = x + y
            negzero = bool(a & b & X.sign)
        else:
            exact = x * y
            negzero = bool((a ^ b) & X.sign)
        if 0 < abs(exact) < X.minimum:
            return 0x221, 0, 0
    else:
        if refusal:
            return refusal, 0, 0
        exact, negzero = x, bool(a & src.sign)

    bits = dst.encode(exact, negzero)
    overflow = (bits & (dst.sign - 1)) == dst.infinity
    if overflow and op in BINARY:
        return 0x222, 0, 0
    rounded = None if overflow else dst.decode(bits)[1]
    facts = (overflow or rounded != exact,
             overflow or abs(rounded) > abs(exact),
             0 < abs(x) < src.minimum,
             0 < abs(exact) < dst.minimum,
             bool(exact) and not overflow and abs(rounded) < dst.minimum,
             overflow)
    return 0, bits, sum(int(v) << i for i, v in enumerate(facts))


def anchors():
    # Known boundaries in raw encodings; includes direct-vs-staged rounding.
    assert oracle('widen', 1) == (0, (0x3f6a << 64) | J, 4)
    assert oracle('widen', S.sign) == (0, X.sign, 0)
    half = (0x3f69 << 64) | J
    assert oracle('narrow', half | X.sign) == (0, S.sign, 25)
    assert oracle('narrow', half + 1) == (0, 1, 27)
    assert oracle('narrow', ONE + (1 << 39) + 1) == (0, 0x3f800001, 3)
    edge = (0x407e << 64) | 0xffffff8000000000
    assert oracle('narrow', edge - 1) == (0, 0x7f7fffff, 1)
    assert oracle('narrow', edge) == (0, 0x7f800000, 35)
    assert oracle('narrow', J)[0] == 0x202
    assert oracle('add', ONE, ONE | X.sign) == (0, 0, 0)
    assert oracle('add', X.sign, X.sign) == (0, X.sign, 0)
    tiny = ONE - (64 << 64)
    assert oracle('add', ONE, tiny) == (0, ONE, 1)
    assert oracle('add', ONE + 1, tiny) == (0, ONE + 2, 3)
    assert oracle('mul', X.sign, ONE) == (0, X.sign, 0)
    assert oracle('mul', ONE + 1, ONE + J // 2) == (0, ONE + J // 2 + 2, 3)
    assert oracle('mul', ONE + 1, normal(0, MASK - 1)) == (0, normal(1), 3)
    assert oracle('mul', MIN, ONE - (1 << 64))[0] == 0x221
    assert oracle('add', MAX, MAX)[0] == 0x222


def normal(e, sig=J):
    assert -16382 <= e <= 16383 and J <= sig <= MASK
    return ((e + X.bias) << 64) | sig


def signed(bits, neg):
    return bits | (X.sign if neg else 0)


def cases():
    rng = Random(0x57324650)
    singles = [0, 1, 2, 3, 0x400000, 0x7ffffe, 0x7fffff, 0x800000, 0x800001,
               0x3f7fffff, 0x3f800000, 0x3f800001, 0x3fffffff, 0x7f7ffffe,
               0x7f7fffff, 0x7f800000, 0x7f800001, 0x7fc00000, 0x7fffffff]
    for word in [v | s for v in singles for s in (0, S.sign)] + [rng.getrandbits(32) for _ in range(128)]:
        yield 'widen', word, 0
        bad, x = S.decode(word)
        if not bad:
            wide = X.encode(x, bool(word & S.sign))
            assert oracle('narrow', wide)[:2] == (0, word)
            yield 'narrow', wide, 0

    # Exact midpoint and adjacent *extended* numbers. At powers of two the
    # lower neighbor is in the previous binade, with an all-ones significand.
    for low in singles[:15]:
        upper = power(128) if low == 0x7f7fffff else S.decode(low + 1)[1]
        mid = X.encode((S.decode(low)[1] + upper) / 2)
        before = mid - 1 if mid & MASK != J else normal((mid >> 64) - X.bias - 1, MASK)
        for v, neg in product((before, mid, mid + 1), (False, True)):
            yield 'narrow', signed(v, neg), 0

    bad_or_sub = [1, J - 1, J, MASK, 1 << 64, ONE ^ J | 7, 0x7fff << 64,
                  X.infinity, X.infinity + 1, X.infinity + (J >> 1)]
    for v, neg in product(bad_or_sub + [MIN, MAX, normal(-151, MASK), normal(128)], (False, True)):
        yield 'narrow', signed(v, neg), 0
        for op in BINARY:
            yield op, signed(v, neg), ONE
    for _ in range(96):
        yield 'narrow', signed(normal(rng.randint(-155, 130), J | rng.getrandbits(63)), rng.getrandbits(1)), 0

    # Cancellation, all sign combinations of zero, arithmetic underflow,
    # overflow, and transitions across the lower and upper binade limits.
    edges = [0, MIN, MIN + 1, normal(-1), normal(-1, MASK), ONE,
             ONE + 1, normal(0, MASK), normal(1), MAX]
    for a, b in combinations_with_replacement([v | s for v in edges for s in (0, X.sign)], 2):
        for op in BINARY:
            yield op, a, b

    # Alignment and guard/sticky boundaries for both addition and subtraction.
    for gap in (1, 2, 31, 32, 53, 62, 63, 64, 65, 66, 127, 128, 129, 16382):
        for p, q, neg in product((J, J + 1, MASK), (J, J + 1, MASK), (False, True)):
            yield 'add', normal(0, p), signed(normal(-gap, q), neg)
    for sig in (J, J + 1, MASK):
        yield 'add', MAX, normal(16319, sig)
        yield 'add', MAX, normal(16318, sig)

    # Multiplication ties for both 63- and 64-bit product reductions, plus
    # partners one significand unit to either side and both result signs.
    for p, q in ((J + 1, J + J // 2), (J + 3, J + J // 2),
                 (J + J // 2, J + J // 2 + 2), (J + J // 2, J + J // 2 + 6)):
        for delta, neg in product((-1, 0, 1), (False, True)):
            yield 'mul', normal(0, p), signed(normal(0, q + delta), neg)

    # Rounding carries the product into a new binade (or to overflow at emax).
    for e, neg in product((0, 16383), (False, True)):
        yield 'mul', signed(normal(e, J + 1), neg), normal(0, MASK - 1)

    for op in BINARY:
        for i in range(224):
            ea = rng.randint(-16382, 16383)
            eb = rng.randint(-16382, 16383)
            if i % 2:
                eb = ea - rng.randrange(67) if op == 'add' else -ea + rng.randrange(-4, 5)
                eb = min(16383, max(-16382, eb))
            a = signed(normal(ea, J | rng.getrandbits(63)), rng.getrandbits(1))
            b = signed(normal(eb, J | rng.getrandbits(63)), rng.getrandbits(1))
            yield op, a, b


def raw(word):
    return f'{{0x{word >> 64:04x},0x{word & MASK:016x}ULL}}'


def corpus():
    anchors()
    seen, counts, lines = set(), Counter(), []
    for op, a, b in cases():
        key = (op, a, b)
        if key in seen:
            continue
        seen.add(key)
        status, out, facts = oracle(*key)
        if op in BINARY:
            assert oracle(op, b, a) == (status, out, facts)
            seen.add((op, b, a))
        lines.append(f'{{Op::{op},{raw(a)},{raw(b)},{raw(out)},0x{status:03x},0x{facts:02x}}},\n')
        counts[f'{op}:{status:03x}'] += 1
    data = ''.join(lines).encode('ascii')
    return data, {'rows': len(lines), 'ordered_inputs': len(seen),
                  'rows_by_op_status': counts, 'sha256': sha256(data).hexdigest()}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write', action='store_true', help='regenerate instead of checking')
    args = parser.parse_args()
    path = Path(__file__).with_name('fp_vectors.inc')
    data, stats = corpus()
    if args.write:
        path.write_bytes(data)
    elif path.read_bytes() != data:
        raise SystemExit('corpus differs from reference')
    print(json.dumps(stats, sort_keys=True))
