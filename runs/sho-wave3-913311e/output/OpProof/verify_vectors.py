"""Static cross-check of test_OpProof.cpp using Python integers.

usage: python -I -B verify_vectors.py [test_OpProof.cpp]
Reads the literal tables as text, recomputes each from its mathematical definition,
rebuilds the input corpora, confirms every seeded defect is observable on them, and
prints the summary line a passing C++ run must produce. Does not compile anything.
"""
import pathlib
import re
import sys

path = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(__file__).with_name('test_OpProof.cpp')
text = path.read_text(encoding='utf-8')
code = re.sub(r'//.*', '', text)
WIDTHS = (8, 16, 32, 64)
M64 = 2**64 - 1


def low(v, w):
    return v % 2**w


def signed(v, w):
    v = low(v, w)
    return v - 2**w if v >= 2**(w - 1) else v


def outside(v, w):
    return int(not -2**(w - 1) <= v < 2**(w - 1))


EXPECT = {
    'trunc': lambda a, b, w: a, 'negate': lambda a, b, w: low(-a, w),
    'invert': lambda a, b, w: 2**w - 1 - a, 'popcount': lambda a, b, w: bin(a).count('1'),
    'add': lambda a, b, w: low(a + b, w), 'sub': lambda a, b, w: low(a - b, w),
    'mul': lambda a, b, w: low(a * b, w), 'bit_and': lambda a, b, w: a & b,
    'bit_or': lambda a, b, w: a | b, 'bit_xor': lambda a, b, w: a ^ b,
    'equal': lambda a, b, w: int(a == b), 'not_equal': lambda a, b, w: int(a != b),
    'less': lambda a, b, w: int(a < b), 'less_equal': lambda a, b, w: int(a <= b),
    'sless': lambda a, b, w: int(signed(a, w) < signed(b, w)),
    'sless_equal': lambda a, b, w: int(signed(a, w) <= signed(b, w)),
    'carry': lambda a, b, w: int(a + b >= 2**w),
    'scarry': lambda a, b, w: outside(signed(a, w) + signed(b, w), w),
    'sborrow': lambda a, b, w: outside(signed(a, w) - signed(b, w), w),
}
UNARY = {'trunc', 'negate', 'invert', 'popcount'}


def expect(op, a, b, w):
    return EXPECT[op](low(a, w), low(b, w), w)


def expect_conv(conv, v, f, d):
    if conv == 'subpiece':
        return low(v >> (8 * f), d)
    return low(signed(v, f) if conv == 'sext' else low(v, f), d)


def table(name):
    body = re.search(r'\b' + name + r'\[\] = \{(.*?)\n\};', code, re.S)[1]
    return [[x.strip() for x in row.split(',')] for row in re.findall(r'\{([^{}]*)\}', body)]


def require(condition, message):
    if not condition:
        raise SystemExit(f'FAIL {message}')


ops = [r[0].removeprefix('Op::') for r in table('kOps')]
require(ops == list(dict.fromkeys(ops)) and set(ops) == set(EXPECT), 'operation list')
unary = {r[0].removeprefix('Op::') for r in table('kOps') if r[2] == 'true'}
require(unary == UNARY, 'unary list')

golden = table('kGolden')
for row in golden:
    op, (w, a, b, want) = row[0].removeprefix('Op::'), (int(x, 0) for x in row[1:])
    require(expect(op, a, b, w) == want, f'golden {row}')
require({r[0].removeprefix('Op::') for r in golden} >= set(ops) - {'bit_and', 'bit_or', 'bit_xor'}, 'golden coverage')
conv = table('kGoldenConv')
for row in conv:
    v, f, d, want = (int(x, 0) for x in row[1:])
    require(expect_conv(row[0].removeprefix('Conv::'), v, f, d) == want, f'golden {row}')
booleans = table('kGoldenBool')
for row in booleans:
    a, b = (bool(int(x, 0)) for x in row[:2])
    require([x == 'true' for x in row[2:]] == [a and b, a or b, a != b, not a], f'golden {row}')


def corpus(w):
    if w == 8:
        return list(range(256))
    out = {0, 3, low(0x5555555555555555, w), low(0xaaaaaaaaaaaaaaaa, w)}
    for i in range(w):
        out |= {1 << i, (1 << i) - 1, low(~(1 << i), w)}
    state = w
    for _ in range(12):
        state = r = (state + 0x9e3779b97f4a7c15) & M64
        r = ((r ^ r >> 30) * 0xbf58476d1ce4e5b9) & M64
        r = ((r ^ r >> 27) * 0x94d049bb133111eb) & M64
        r ^= r >> 31
        out |= {low(r, w), low(~r, w), low(-r, w), low(r + 1, w)}
    return sorted(out)


CORPUS = {w: corpus(w) for w in WIDTHS}


def dirty(a, b, w):
    if w == 64:
        return [(a, b)]
    ones = M64 >> w << w
    return [(a, b), (a | ones, b), (a, b | ones),
            (a | (0xa5a5a5a5a5a5a5a5 << w & M64), b | (0x5a5a5a5a5a5a5a5a << w & M64))]


u = lambda v: v & M64
MUTANTS = {
    'trunc: identity': lambda a, b, w: a,
    'negate: complement': lambda a, b, w: low(~a, w),
    'negate: unmasked': lambda a, b, w: u(-a),
    'invert: unmasked': lambda a, b, w: u(~a),
    'popcount: ignores width': lambda a, b, w: bin(a).count('1'),
    'add: unmasked': lambda a, b, w: u(a + b),
    'sub: unmasked': lambda a, b, w: u(a - b),
    'mul: unmasked': lambda a, b, w: u(a * b),
    'mul: 32-bit operands': lambda a, b, w: low(a, 32) * low(b, 32),
    'equal: unmasked': lambda a, b, w: int(a == b),
    'less: unmasked': lambda a, b, w: int(a < b),
    'less: signed': lambda a, b, w: expect('sless', a, b, w),
    'less: inclusive': lambda a, b, w: expect('less_equal', a, b, w),
    'sless: unsigned': lambda a, b, w: expect('less', a, b, w),
    'sless: sign of difference': lambda a, b, w: u(a - b) >> (w - 1) & 1,
    'less_equal: strict': lambda a, b, w: expect('less', a, b, w),
    'sless_equal: strict': lambda a, b, w: expect('sless', a, b, w),
    'carry: only out of bit 63': lambda a, b, w: int(u(a + b) < a),
    'carry: inclusive': lambda a, b, w: int(low(a + b, w) <= low(a, w)),
    'scarry: carry': lambda a, b, w: expect('carry', a, b, w),
    'scarry: result sign': lambda a, b, w: u(a + b) >> (w - 1) & 1,
    'sborrow: borrow': lambda a, b, w: expect('less', a, b, w),
    'sborrow: addition rule': lambda a, b, w: expect('scarry', a, b, w),
    'sborrow: scarry of negation': lambda a, b, w: expect('scarry', a, low(-b, w), w),
}
CONV_MUTANTS = {
    'sext: zero fill': lambda v, f, d: low(v, f),
    'sext: result unmasked': lambda v, f, d: expect_conv('sext', v, f, 64),
    'zext: sign fill': lambda v, f, d: expect_conv('sext', v, f, d),
    'zext: source unmasked': lambda v, f, d: low(v, d),
    'subpiece: offset in bits': lambda v, f, d: low(v >> f % 64, d),
    'subpiece: result unmasked': lambda v, f, d: expect_conv('subpiece', v, f, 64),
    'subpiece: offset wraps': lambda v, f, d: low(v >> (f * 8 % 2**32 % 64), d),
}

declared = re.findall(r'\{"([^"]+)", Op::(\w+), (\d+), (\d+),', code)
declared_conv = re.findall(r'\{"([^"]+)", Conv::(\w+),', code)
require([d[0] for d in declared] == list(MUTANTS), 'defect list')
require([d[0] for d in declared_conv] == list(CONV_MUTANTS), 'conversion defect list')

controls = 0
for name, op, lo, hi in declared:
    for w in WIDTHS:
        if not int(lo) <= w <= int(hi):
            continue
        controls += 1
        seen = any(MUTANTS[name](x, y, w) != expect(op, a, b, w)
                   for a in CORPUS[w] for b in ([0] if op in UNARY else CORPUS[w])
                   for x, y in dirty(a, b, w))
        require(seen, f'defect not observable: {name} width={w}')

offsets = [int(x, 0) for x in re.search(r'kByteOffsets\[\] = \{([^}]*)\}', code)[1].split(',')]
bad = [int(x, 0) for x in re.search(r'kBadWidths\[\] = \{([^}]*)\}', code)[1].split(',')]
require(not set(bad) & set(WIDTHS), 'bad width list')


def shapes(kind):
    for d in WIDTHS:
        if kind == 'subpiece':
            yield from ((64, f, d) for f in offsets)
        else:
            yield from ((s, s, d) for s in WIDTHS if s <= d)


conv_checks = 0
for kind in ('sext', 'zext', 'subpiece'):
    conv_checks += sum(3 * len(CORPUS[i]) for i, _, _ in shapes(kind))
for name, kind in declared_conv:
    controls += 1
    seen = any(CONV_MUTANTS[name](v | junk << i & M64, f, d) != expect_conv(kind, v, f, d)
               for i, f, d in shapes(kind) for v in CORPUS[i] for junk in (0, M64, 0xa5a5a5a5a5a5a5a5))
    require(seen, f'defect not observable: {name}')

binary = len(ops) - len(UNARY)
literal = 2 * len(golden) + 2 * len(conv) + 4 * len(booleans) + 4
native = len(UNARY) * 256 + binary * 65536
subject = sum((1 if w == 64 else 4) * (len(UNARY) * len(CORPUS[w]) + binary * len(CORPUS[w])**2) for w in WIDTHS)
rejected = len(bad) * (len(ops) + 6)
total = literal + native + subject + conv_checks + rejected + controls
print(f'literals ok: {len(golden)} operation, {len(conv)} conversion, {len(booleans)} boolean')
print('corpus sizes: ' + ', '.join(f'{w}:{len(CORPUS[w])}' for w in WIDTHS))
print(f'checks: literal={literal} oracle8={native} subject={subject} conversion={conv_checks} rejected={rejected} controls={controls}')
print(f'expected: PASS test_OpProof: checks={total} failures=0 negative_controls={controls}')
