"""Exact, synthetic-only ProductBounds oracle. No imports from the lift.

--self-test compares exhaustive pair reductions against a closed-form subset
certificate on invented dyadics. --check FILE checks the test's --emit rows.
Both work solely on integers, including the sign of an exact zero.
"""

import argparse
from collections import Counter
from functools import lru_cache
from itertools import combinations_with_replacement
from pathlib import Path
import re
import sys


SIGN = 1 << 31
GRID = 298  # Units of exact products: 2^-149 times 2^-149.
POS_ZERO = (0, False)
NEG_ZERO = (0, True)


class Held(ValueError):
    """The mathematical certificate does not cover this reduction."""


@lru_cache(maxsize=4096)
def units(word):
    """A signed integer in units of 2^-149. Zero sign is tracked separately."""
    exponent, fraction = (word >> 23) & 255, word & 0x7fffff
    if exponent == 0 and fraction == 0:
        return 0
    if not 1 <= exponent <= 254:
        raise Held("inadmissible operand")
    magnitude = ((1 << 23) + fraction) << (exponent - 1)
    return -magnitude if word & SIGN else magnitude


def encode(node):
    """Exact binary32 or refusal, never a rounded finite word."""
    signed, negative_zero = node
    if not signed:
        return SIGN if negative_zero else 0
    mag = abs(signed)
    high = mag.bit_length() - 1
    exponent = high - GRID + 127
    if not 1 <= exponent <= 254:
        raise Held("non-normal exact magnitude")
    step = 1 << (high - 23)
    mantissa, remainder = divmod(mag, step)
    if remainder:
        raise Held("no exact 24-bit significand")
    return (SIGN if signed < 0 else 0) | (exponent << 23) | (mantissa - (1 << 23))


def product(a, b):
    integer = units(a) * units(b)
    node = (integer, not integer and bool((a ^ b) & SIGN))
    encode(node)
    return node


@lru_cache(maxsize=8192)
def endings(nodes):
    """Try every unordered pair at each step, including non-prefix pairings.

    Nodes are a canonical multiset of (signed integer, negative-zero bool).
    A single inexact intermediate in ANY possible schedule raises Held.
    Otherwise the set contains every attainable RN-even end encoding.
    """
    if len(nodes) == 1:
        return frozenset((encode(nodes[0]),))
    result = set()
    for i, (a, az) in enumerate(nodes):
        for j in range(i + 1, len(nodes)):
            b, bz = nodes[j]
            # An exact sum is -0 under RN only for (-0) + (-0).
            combined = (a + b, az and bz)
            encode(combined)
            remaining = nodes[:i] + nodes[i+1:j] + nodes[j+1:] + (combined,)
            result.update(endings(tuple(sorted(remaining))))
    return frozenset(result)


def certified(terms, homogeneous=None):
    # Independent of subset-table recurrences. These include every placement
    # of an optional explicit +0 seed and of a normal's optional +0*M[3,col].
    for term in terms:
        encode(term)
    result = set()
    extra_sets = ((), (POS_ZERO,))
    if homogeneous is not None:
        extra_sets += ((homogeneous,), (homogeneous, POS_ZERO))
    for extra in extra_sets:
        result.update(endings(tuple(sorted(terms + extra))))
    if len(result) != 1:
        raise Held("reduction-dependent zero sign")
    return result.pop()


def oracle(kind, left, right):
    try:
        for w in left + right:
            units(w)  # Includes all words that are otherwise unused.
        out = []
        width = 4 if kind == 'M' else 3
        columns = tuple(zip(*(right[i:i+4] for i in range(0, 16, 4))))
        for i in range(0, len(left), width):
            row = left[i:i+width]
            for j, column in enumerate(columns):
                terms = tuple(product(a, b) for a, b in zip(row, column))
                word = certified(terms, None if kind == 'M' else product(0, column[3]))
                if j < width:
                    out.append(word)
        return tuple(out)
    except Held:
        return None


def subset_bound(terms):
    """Separate proof classifier for self-test, not used by the emit checker.

    Strip powers of two. An exact normal has <=24 significant bits and a
    magnitude between the smallest normal and the largest finite word.
    Test EVERY nonempty subset. Also require a seed-independent final sign.
    """
    if all(z for _, z in terms):
        return False
    smallest = 1 << (GRID - 126)
    largest = ((1 << 24) - 1) << (GRID + 104)
    for mask in range(1, 1 << len(terms)):
        n = abs(sum(a for i, (a, _) in enumerate(terms) if mask & (1 << i)))
        if n and (not smallest <= n <= largest or n // (n & -n) >= (1 << 24)):
            return False
    return True


def self_test():
    atom_words = (0, SIGN, 0x00800000, 0x80800001, 0x3f800000, 0xbf800000,
                  0x40000000, 0x4a800000, 0x4a800002, 0x4b000000, 0xcb000000,
                  0x4b800000, 0xcb800000, 0x7f7fffff, 0xff7fffff)
    atoms = tuple(product(0x3f800000, x) for x in atom_words)
    # Independently hand-labeled exact and inexact product edges (including
    # a below-normal midpoint that rounds to the minimum normal under RN).
    for a, b, expected in ((1 << 23, 0x3f000000, None),
                           (1 << 23, 0x3f7fffff, None),
                           (0x3f800001, 0x3f800001, None),
                           (0x7f7fffff, 0x40000000, None),
                           (0x80800000, 0x40000000, 0x81000000),
                           (0x3f800001, 0x40000000, 0x40000001),
                           (SIGN, 0x7f7fffff, SIGN)):
        try:
            actual = encode(product(a, b))
        except Held:
            actual = None
        if actual != expected:
            raise AssertionError((a, b, expected, actual))
    right = tuple(0x3f800000 + 19*j for j in range(16))
    perm = (2, 0, 3, 1)
    left = tuple(0x3f800000 if i == j else 0 for i in perm for j in range(4))
    if oracle('M', left, right) != tuple(right[4*i+j] for i in perm for j in range(4)):
        raise AssertionError('matrix layout')
    v = (0x3f800000, 0x40000000, 0x40800000)  # (1,2,4)
    right = (0, 0x40000000, 0, 0x3f000000, 0, 0, 0x40800000, 0xbf800000,
             0x41000000, 0, 0, 0x3f800000, 0x7f7fffff, SIGN, 0x00800000, 0xff7fffff)
    if oracle('N', v, right) != (0x42000000, 0x40000000, 0x41000000):
        raise AssertionError('normal layout or translation')
    if oracle('N', v, right[:11] + (0x7f7fffff,) + right[12:]) is not None:
        raise AssertionError('hidden overflow passed')
    if oracle('N', v, right[:-1] + (1,)) is not None:
        raise AssertionError('unused subnormal passed')
    tallies = Counter()
    for width in (3, 4):
        for terms in combinations_with_replacement(atoms, width):
            try:
                answer = certified(terms, NEG_ZERO if width == 3 else None)
            except Held:
                answer = None
            eligible = subset_bound(terms)
            if (answer is not None) != eligible:
                raise AssertionError((terms, eligible, answer))
            if eligible and encode((sum(t[0] for t in terms), False)) != answer:
                raise AssertionError((terms, answer))
            tallies[width, eligible] += 1
    for width in (3, 4):
        print(f'width={width} admitted={tallies[width, True]} held={tallies[width, False]}')


# Named fixture budgets keep truncated or accidentally omitted groups from
# passing as a successful transcript. Expected words NEVER come from them.
BUDGET = {
    'layout': (2, 0), 'zero-signs': (16, 1), 'cancel': (3, 0), 'mantissa': (1, 0),
    'bad-product': (4, 4), 'bad-sum': (5, 5), 'pair-inexact': (24, 24),
    'triple-inexact': (24, 24), 'full-inexact': (24, 24), 'pair-overflow': (24, 24),
    'binade-one': (508, 0), 'binade-two': (508, 2), 'binade-half': (508, 2),
    'late-product': (1, 1), 'no-translation': (1, 0), 'hidden': (5, 3), 'input-class': (306, 306),
}


def check(stream):
    totals, holds = Counter(), Counter()
    serial = 0
    end = False

    def words(raw, count):
        parts = raw.split(',')
        if len(parts) != count or not all(re.fullmatch(r'[0-9a-f]{8}', p) for p in parts):
            raise ValueError(f'case {serial}: malformed word array')
        return tuple(int(p, 16) for p in parts)

    for line in stream:
        if end:
            raise ValueError('data after end record')
        fields = line.rstrip('\r\n').split('\t')
        if fields == ['END', str(serial)]:
            end = True
            continue
        serial += 1
        if len(fields) != 7:
            raise ValueError(f'case {serial}: expected 7 fields')
        idx, group, kind, lhs, rhs, status, actual = fields
        if idx != str(serial) or group not in BUDGET or kind not in ('M','N') or status not in ('0','1'):
            raise ValueError(f'case {serial}: invalid record metadata')
        count = 16 if kind == 'M' else 3
        expected = oracle(kind, words(lhs, count), words(rhs, 16))
        ok = expected is not None
        if not ok:
            expected = tuple(0xffc0b000 + i for i in range(count))
            holds[group] += 1
        totals[group] += 1
        if ok != (status == '1') or expected != words(actual, count):
            raise ValueError(f'case {serial} {group}: expected status={int(ok)} words={expected!r}, '
                             f'got status={status} words={actual}')
    if not end or any((totals[k], holds[k]) != v for k,v in BUDGET.items()):
        raise ValueError(f'incomplete or wrong corpus: end={end}, counts={totals}, holds={holds}')
    print(f'checked={serial} admitted={serial-sum(holds.values())} held={sum(holds.values())}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--self-test', action='store_true')
    mode.add_argument('--check', metavar='FILE', help='read emitted text; use - for stdin')
    args = parser.parse_args()
    if args.self_test:
        self_test()
    elif args.check == '-':
        check(sys.stdin)
    else:
        with Path(args.check).open(encoding='ascii') as f:
            check(f)
