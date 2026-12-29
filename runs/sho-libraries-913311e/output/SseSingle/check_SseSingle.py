"""Static check of scalar32.hpp and test_SseSingle.cpp without compiling either.

1. Every row of the C++ tables is recomputed with exact rationals (Fraction).
2. `model` transcribes scalar32.hpp statement by statement; its text anchors must
   still be present in the header. It is compared with the rational oracle.
3. Single-point defects in the model must be caught by the C++ tables alone.
Usage: python -I -B check_SseSingle.py [path/to/scalar_cases.py]
"""
import importlib.util
import re
import sys
from fractions import Fraction
from pathlib import Path

HERE = Path(__file__).parent
SIGN, INF, MIN = 1 << 31, 0x7f800000, 1 << 23
M64 = (1 << 64) - 1
CODES = dict(refused_nonfinite=0x280, refused_subnormal=0x281, refused_tiny=0x282,
             refused_overflow=0x283, refused_operation=0x284)
NONFINITE, SUBNORMAL, TINY, OVERFLOW, BAD_OP = CODES.values()


def oracle(op, a, b):
    """(bits, flags) or a refusal code, from the definition only."""
    for x in (a, b):
        if x & ~SIGN >= INF:
            return NONFINITE
    for x in (a, b):
        if 0 < x & ~SIGN < MIN:
            return SUBNORMAL
    if op not in ('add', 'sub', 'mul'):
        return BAD_OP
    if op == 'sub':
        b ^= SIGN

    def number(x):
        m = x & ~SIGN
        v = Fraction(0) if m == 0 else Fraction(MIN | m & MIN - 1) * Fraction(2) ** ((m >> 23) - 150)
        return -v if x & SIGN else v
    exact = number(a) * number(b) if op == 'mul' else number(a) + number(b)
    if exact == 0:
        return ((a ^ b) & SIGN if op == 'mul' else a & b & SIGN), 0
    size, e = abs(exact), 0
    while size >= 2:
        size, e = size / 2, e + 1
    while size < 1:
        size, e = size * 2, e - 1
    kept = round(size * MIN)  # Fraction.__round__ is exact and half-even
    inexact = kept != size * MIN
    if kept == 2 * MIN:
        kept, e = MIN, e + 1
    if e < -126:
        return TINY
    if e > 127:
        return OVERFLOW
    return (SIGN if exact < 0 else 0) | (e + 127) << 23 | kept - MIN, 0x20 if inexact else 0


def model(op, lhs, rhs, bug=None):
    mag = lambda v: v & ~SIGN
    exp = lambda v: v >> 23 & 0xff
    sig = lambda v: v & MIN - 1 | MIN

    def finish(sign, exact, bias):
        assert MIN * 2 <= exact <= M64
        top = 63 - (64 - exact.bit_length())
        shift = top - 23
        assert 1 <= shift <= 40
        half = 1 << shift - 1
        tail = exact & 2 * half - 1
        rounded = exact >> shift
        if bug == 'two-step' and shift > 3:  # round to 26 bits, then to 24
            e = exact >> shift - 2
            t, h = exact & (1 << shift - 2) - 1, 1 << shift - 3
            e += t > h or (t == h and e & 1)
            rounded = (e >> 2) + ((e & 3) > 2 or ((e & 3) == 2 and e >> 2 & 1))
        elif bug == 'away':
            rounded += tail >= half
        elif bug == 'down':
            rounded += tail > half
        elif bug == 'truncate':
            pass
        elif tail > half or (tail == half and rounded & 1):
            rounded += 1
        biased = top + bias + (rounded >> 24 if bug != 'carry' else 0)
        if (top + bias if bug == 'tiny-before' else biased) < 1:
            return TINY
        if biased > (255 if bug == 'max' else 254):
            return OVERFLOW
        return sign | biased << 23 | rounded & MIN - 1, 0x20 if tail and bug != 'pe' else 0

    def add(a, b):
        if mag(a) < mag(b) and bug != 'order':
            a, b = b, a
        if mag(b) == 0:
            return (a & b if mag(a) == 0 and bug != 'zero' else a), 0
        opposite = (a ^ b) & SIGN
        if opposite and mag(a) == mag(b):
            return (a & SIGN if bug == 'cancel' else 0), 0
        high, gap = sig(a) << 32, exp(a) - exp(b)
        if gap < 0:
            return None
        low = (sig(b) << 32) >> gap if gap <= 32 else 1
        if bug == 'sticky' and gap > 32:
            low = 0
        if gap <= 32:
            assert low << gap == sig(b) << 32  # no bit is lost
        return finish(a & SIGN, high - low if opposite else high + low, exp(a) - 55)

    def mul(a, b):
        sign = (a ^ b) & SIGN
        if mag(a) == 0 or mag(b) == 0:
            return sign, 0
        return finish(sign, sig(a) * sig(b), exp(a) + exp(b) - 173)

    x, y = mag(lhs), mag(rhs)
    if x >= INF or y >= INF:
        return NONFINITE
    if (x and x < MIN) or (y and y < MIN):
        return SUBNORMAL
    return {'add': lambda: add(lhs, rhs), 'sub': lambda: add(lhs, rhs ^ SIGN),
            'mul': lambda: mul(lhs, rhs)}.get(op, lambda: BAD_OP)()


ANCHORS = '''
const int top = 63 - std::countl_zero(exact);
const int shift = top - 23;
const Word half = Word{1} << (shift - 1);
const Word tail = exact & (2 * half - 1);
u32 rounded = static_cast<u32>(exact >> shift);
if (tail > half || (tail == half && (rounded & 1u) != 0)) ++rounded;
const int biased = top + bias + static_cast<int>(rounded >> 24);
if (biased < 1) return refused_tiny;
if (biased > 254) return refused_overflow;
if (magnitude(a) < magnitude(b)) std::swap(a, b);
result = {magnitude(a) == 0 ? a & b : a, 0u};
if (opposite && magnitude(a) == magnitude(b)) {
const Word high = significand(a) << 32;
const int gap = exponent(a) - exponent(b);
const Word low = gap <= 32 ? (significand(b) << 32) >> gap : Word{1};
return finish(a & sign_bit, opposite ? high - low : high + low, exponent(a) - 55, result);
return finish(sign, significand(a) * significand(b), exponent(a) + exponent(b) - 173, result);
if (x >= infinity || y >= infinity) return refused_nonfinite;
if ((x != 0 && x < hidden_bit) || (y != 0 && y < hidden_bit)) return refused_subnormal;
case Op::sub: return sum(lhs, rhs ^ sign_bit, result);
'''.strip().splitlines()


def tables(text):
    rows = []
    for op, a, b, want, flags in re.findall(
            r'\{Op::(\w+), (0x\w{8}), (0x\w{8}), (0x\w{8}), (0|pe)\}', text):
        rows.append((op, int(a, 16), int(b, 16), (int(want, 16), 0x20 if flags == 'pe' else 0)))
    values = len(rows)
    for op, a, b, code in re.findall(
            r'\{(Op::\w+|static_cast<Op>\(3\)), (0x\w{8}), (0x\w{8}), sse::(\w+)\}', text):
        rows.append((op.removeprefix('Op::'), int(a, 16), int(b, 16), CODES[code]))
    # Guard the parser itself: every initializer row must have been read.
    assert len(rows) == len(re.findall(r'^    \{(?:Op::|static_cast<Op>)', text, re.M))
    return rows, values


def sweep():
    fr = (0, 1, 2, 3, 0x118e00, 0x2aaaaa, 0x3504f3, 0x3504f4, 0x400000, 0x400002, 0x612000,
          0x7ffffd, 0x7ffffe, 0x7fffff)
    for f in fr:
        for g in fr:
            for s in (0, SIGN):
                for gap in (0, 1, 2, 3, 8, 22, 23, 24, 25, 26, 31, 32, 33, 34, 40, 64, 253):
                    for top in (254, 1 + gap):
                        for op in ('add', 'sub'):
                            yield op, top << 23 | f, s | top - gap << 23 | g
                for total in (2, 125, 126, 127, 128, 129, 254, 379, 380, 381, 382, 508):
                    low = max(1, total - 254)
                    yield 'mul', low << 23 | f, s | total - low << 23 | g
    state = 0x9e3779b97f4a7c15
    def draw():
        nonlocal state
        state ^= state << 13 & M64
        state ^= state >> 7
        state ^= state << 17 & M64
        return state >> 32
    for _ in range(12000):
        f, g, s, e = draw() & MIN - 1, draw() & MIN - 1, draw() & SIGN, 1 + draw() % 254
        for op in ('add', 'sub'):
            yield op, e << 23 | f, s | max(1, e - draw() % 40) << 23 | g
        yield 'mul', e << 23 | f, s | 1 + draw() % 254 << 23 | g


def judged(op, a, b, got):
    """The test's runtime judge, transcribed; place() also checks its 20-limb bound."""
    def place(v, shift):
        assert shift >= 0 and shift // 32 + 2 < 20 and v < 1 << 64
        assert v << shift < 1 << 32 * 20 - 1
        return v << shift
    digits = lambda v: v & 0x7fffff | 0x800000
    field = lambda v: v >> 23 & 0xff
    value = lambda v: place(digits(v), field(v) + 148)
    negative = bool((a ^ b) & SIGN)
    if op == 'mul':
        exact = place(digits(a) * digits(b), field(a) + field(b) - 2)
    else:
        addend = b ^ SIGN if op == 'sub' else b
        x, y = value(a), value(addend)
        negative = bool((a if x >= y else addend) & SIGN)
        if not (a ^ addend) & SIGN:
            exact = x + y
        elif x == y:
            return got == (0, 0)
        else:
            exact = abs(x - y)
    twice, under = 2 * exact, place(0xffffff, 148)
    if twice < under + value(MIN):
        return got == TINY
    if twice >= value(INF - 1) + value(INF):
        return got == OVERFLOW
    if isinstance(got, int):
        return False
    mag = got[0] & ~SIGN
    if bool(got[0] & SIGN) != negative or not MIN <= mag < INF:
        return False
    here = value(mag)
    below = twice - ((under if mag == MIN else value(mag - 1)) + here)
    above = twice - (here + value(mag + 1))
    even = not mag & 1
    return ((below > 0 or (below == 0 and even)) and (above < 0 or (above == 0 and even)) and
            got[1] == (0 if exact == here else 0x20))


def main():
    header = (HERE / 'scalar32.hpp').read_text('ascii')
    lines = [line.split('//')[0].strip() for line in header.splitlines()]
    for anchor in ANCHORS:
        assert lines.count(anchor) == 1, anchor
    for name, code in CODES.items():
        assert f'{name} = static_cast<pcode::Status>({code:#x});' in header
    assert not re.search(r'\b(float|double|long double|cmath|fenv)\b', header)

    rows, values = tables((HERE / 'test_SseSingle.cpp').read_text('ascii'))
    assert len(set(r[:3] for r in rows)) == len(rows)
    for op, a, b, want in rows:
        assert oracle(op, a, b) == want, (op, hex(a), hex(b), want, oracle(op, a, b))
        assert model(op, a, b) == want
    print(f'tables: {values} values, {len(rows) - values} refusals match exact rationals')

    count, kinds = 0, {}
    for op, a, b in sweep():
        want = oracle(op, a, b)
        assert model(op, a, b) == want == model(*((op, b, a) if op != 'sub' else ('add', b ^ SIGN, a)))
        assert judged(op, a, b, want)
        if isinstance(want, int):
            wrong = [(MIN, 0x20), (INF - 1, 0x20), TINY + OVERFLOW - want]
        else:
            wrong = [(want[0] + 1, want[1]), (want[0] - 1, want[1]), (want[0] ^ SIGN, want[1]),
                     (want[0], want[1] ^ 0x20), TINY, OVERFLOW]
        assert not any(judged(op, a, b, other) for other in wrong)
        kind = hex(want) if isinstance(want, int) else 'inexact' if want[1] else 'exact'
        kinds[kind] = kinds.get(kind, 0) + 1
        count += 1
    print(f'model: {count} pairs match, runtime judge accepts only those', dict(sorted(kinds.items())))

    for bug in ('two-step', 'away', 'down', 'truncate', 'carry', 'tiny-before', 'max', 'pe', 'order',
                'zero', 'cancel', 'sticky'):
        hits = sum(model(op, a, b, bug) != want for op, a, b, want in rows)
        assert hits, bug
        print(f'defect {bug}: {hits} table rows fail')

    if len(sys.argv) > 1:
        spec = importlib.util.spec_from_file_location('scalar_cases', sys.argv[1])
        peer = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(peer)
        seen = 0
        for op, a, b in {(op, a, b) for _, op, a, b in peer.stimuli()} | {r[:3] for r in rows}:
            want = oracle(op, a, b)
            assert peer.calculate(op, a, b) == (None if isinstance(want, int) else want), (op, hex(a), hex(b))
            assert model(op, a, b) == want
            seen += 1
        print(f'peer oracle: {seen} distinct vectors agree')


main()
