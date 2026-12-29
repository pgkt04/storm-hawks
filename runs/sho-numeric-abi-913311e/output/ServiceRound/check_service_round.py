"""Independent rational oracle for test_ServiceRound --emit (synthetic bits only)."""
import argparse
from fractions import Fraction
import hashlib
from pathlib import Path


SIGN = 1 << 63
HALF = 1 << 51
MASK = (1 << 52) - 1
PAYLOADS = (0, 1, HALF - 1, HALF, HALF + 1, 0x5A120003570AF, MASK - 1, MASK)
HEADER = 'binary64 floor_ext80 ceil_ext80'


def binary_inputs():
    for exp in range(2048):
        for fraction in PAYLOADS:
            for sign in (0, SIGN):
                yield sign | exp << 52 | fraction


def scale(value, power):
    return Fraction(value << power) if power >= 0 else Fraction(value, 1 << -power)


def canonical80(value, negative_zero=False):
    """Encode an exactly representable dyadic. Never round to fit the format."""
    if not value:
        return '80000000000000000000' if negative_zero else '00000000000000000000'
    n, d = abs(value.numerator), value.denominator
    if d & (d - 1):
        raise ValueError('expected dyadic denominator')
    width = n.bit_length()
    top = width - d.bit_length()
    mantissa = scale(n, 64 - width)
    if mantissa.denominator != 1 or not -16382 <= top <= 16383:
        raise ValueError('expected canonical exactly representable normal')
    se = top + 16383 | ((value < 0) << 15)
    return f'{se:04x}{mantissa.numerator:016x}'


def expected(bits):
    if not 0 <= bits < 1 << 64:
        raise ValueError('expected a binary64 encoding')
    field, fraction = (bits >> 52) & 2047, bits & MASK
    if field == 2047 or (not field and fraction):
        # A numerical answer for a subnormal would not establish CRT effects.
        return '-', '-'
    negative = bool(bits & SIGN)
    x = scale((1 << 52 | fraction) if field else 0, field - 1023 - 52)
    if negative:
        x = -x
    floor, ceil = x // 1, -(-x // 1)
    if not (floor <= x < floor + 1 and ceil - 1 < x <= ceil):
        raise ValueError('internal rational bound')
    return canonical80(floor, negative), canonical80(ceil, negative)


def line(bits):
    lo, hi = expected(bits)
    return f'{bits:016x} {lo} {hi}'


def limits():
    return ('limits_max ' + canonical80(scale((1 << 24) - 1, 104)),
            'limits_epsilon ' + canonical80(scale(1, -23)))

def verify(observed, inputs):
    if next(observed, '').rstrip('\r\n') != HEADER:
        raise ValueError('missing numeric report header')
    digest = hashlib.sha256((HEADER + '\n').encode('ascii'))
    count = held = 0
    for bits in inputs:
        actual = next(observed, None)
        want = line(bits)
        if actual is None or want != actual.rstrip('\r\n'):
            raise ValueError(f'expected {want!r}, observed {actual!r}')
        digest.update((want + '\n').encode('ascii'))
        count += 1
        held += want.endswith(' - -')
    for want in limits():
        if next(observed, '').rstrip('\r\n') != want:
            raise ValueError(f'missing or wrong limit: expected {want!r}')
        digest.update((want + '\n').encode('ascii'))
    if next(observed, None) is not None:
        raise ValueError('surplus result rows')
    return count, held, digest.hexdigest()


def anchors_and_mutants():
    pz, nz = '00000000000000000000', '80000000000000000000'
    one, minus_one = '3fff8000000000000000', 'bfff8000000000000000'
    two, minus_two = '40008000000000000000', 'c0008000000000000000'
    # Independent hard-coded boundaries also exercise the report verifier:
    # each third column is a plausible, wrong result pair that MUST fail.
    anchors = (
        (SIGN, (nz, nz), (pz, pz)),
        (0x8010000000000000, (minus_one, nz), (minus_one, pz)),
        (0x3fefffffffffffff, (pz, one), (one, one)),
        (0x3ff0000000000001, (one, two), (one, one)),
        (0xbff0000000000001, (minus_two, minus_one), (minus_one, minus_two)),
        (0x432fffffffffffff, ('4032fffffffffffff000', '40338000000000000000'),
                             ('40338000000000000000', '40338000000000000000')),
        (0x7fefffffffffffff, ('43fefffffffffffff800', '43fefffffffffffff800'),
                             ('43fefffffffffffff000', '43fefffffffffffff800')),
        (0x8000000000000001, ('-', '-'), (minus_one, nz)),
        (0x000fffffffffffff, ('-', '-'), (pz, one)),
        (0xfff0000000000000, ('-', '-'), ('ffff8000000000000000', 'ffff8000000000000000')),
        (0x7ff0000000000001, ('-', '-'), (pz, pz)),
    )
    for bits, want, mutant in anchors:
        if expected(bits) != want:
            raise ValueError(f'anchor mismatch for {bits:016x}: {expected(bits)} vs {want}')
        sample = f'{bits:016x} {mutant[0]} {mutant[1]}'
        try:
            verify(iter((HEADER, sample, *limits())), (bits,))
        except ValueError:
            pass
        else:
            raise ValueError(f'accepted mutant {sample}')
    if (canonical80(scale((1 << 24) - 1, 104)), canonical80(scale(1, -23))) != (
            '407effffff0000000000', '3fe88000000000000000'):
        raise ValueError('binary32 max/epsilon anchors')
    for bad in (('limits_max 407efffffffffffff800', limits()[1]),
                (limits()[0], 'limits_epsilon 3fcb8000000000000000')):
        try:
            verify(iter((HEADER, *bad)), ())
        except ValueError:
            pass
        else:
            raise ValueError(f'accepted wrong binary32 limit {bad}')
    verify(iter((HEADER, line(SIGN), *limits())), (SIGN,))
    return len(anchors) + 2


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--verify', type=Path, help='output of test_ServiceRound --emit (ASCII)')
    args = ap.parse_args()
    mutants = anchors_and_mutants()
    if args.verify:
        with args.verify.open(encoding='ascii') as reader:
            count, held, sha = verify(reader, binary_inputs())
        mode = 'verified C++ report'
    else:
        # Offline oracle evidence; this mode never claims the C++ binary ran.
        digest = hashlib.sha256((HEADER + '\n').encode('ascii'))
        count = held = 0
        for bits in binary_inputs():
            record = line(bits)
            digest.update((record + '\n').encode('ascii'))
            count += 1
            held += record.endswith(' - -')
        for record in limits():
            digest.update((record + '\n').encode('ascii'))
        sha = digest.hexdigest()
        mode = 'rational oracle only'
    print(f'{mode}: inputs={count} held={held} rounded_or_exact={count-held} rejected_mutants={mutants}')
    print('canonical ASCII LF report sha256:', sha)


if __name__ == '__main__':
    main()
