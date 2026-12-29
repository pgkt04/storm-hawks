"""Exact integer oracle for the binary64 codec: checks a line-by-line model of
fp64_codec.hpp, checks that the model's mutants fail, and writes fp64_vectors.inc.
The oracle searches the ordered binary64 encodings; it shares no shift/round code
with the model. It does not compile or run the C++."""
import random
import struct
import sys
from pathlib import Path

M64 = (1 << 64) - 1
INF, MIN_NORMAL = 0x7ff << 52, 1 << 52
SCALE = 16382 + 63                       # every finite F80 is an integer * 2^-SCALE
DEN, IX, UP, BEFORE, AFTER, OV = 1, 2, 4, 8, 16, 32


def value64(mag):                        # infinity decodes as 2^1024, the RNE overflow limit
    exp, frac = mag >> 52, mag & (MIN_NORMAL - 1)
    return (frac | (MIN_NORMAL if exp else 0)) << (max(exp, 1) - 1075 + SCALE)


def value80(exp, sig):
    return sig << (max(exp, 1) - 1)


def oracle_narrow(exp, sig):
    v = value80(exp, sig)
    lo, hi = 0, INF                      # greatest encoding whose value is <= v
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if value64(mid) <= v: lo = mid
        else: hi = mid - 1
    out = lo
    if lo != INF:
        below, above = v - value64(lo), value64(lo + 1) - v
        if above < below or (above == below and lo & 1): out = lo + 1
    r = value64(out)
    return out, ((DEN if exp == 0 and sig else 0) | (IX if r != v or out == INF else 0) |
                 (UP if r > v or out == INF else 0) |
                 (BEFORE if 0 < v < value64(MIN_NORMAL) else 0) |
                 (AFTER if v and out < MIN_NORMAL else 0) | (OV if out == INF else 0))


def model_narrow(exp, sig, cut=-1075, odd=1, norm=11, sub=1011, top=1023):
    e = -16382 if exp == 0 else exp - 16383
    mag = 0; inexact = inc = False
    if e < cut: inexact = sig != 0
    elif e > top: mag, inexact, inc = INF, True, True
    else:
        shift = norm if e >= -1022 else -e - sub
        assert 1 <= shift <= 64
        half = 1 << (shift - 1)
        floor = 0 if shift == 64 else sig >> shift
        tail = sig if shift == 64 else sig & ((1 << shift) - 1)
        inexact = tail != 0
        inc = tail > half or (tail == half and (floor & 1) == odd)
        rounded = floor + inc
        mag = ((e + 1022) << 52) + rounded if e >= -1022 else rounded
        assert mag <= INF
    return mag, (DEN * (exp == 0 and sig != 0) | IX * inexact | UP * inc |
                 BEFORE * (sig != 0 and e < -1022) | AFTER * (sig != 0 and mag < MIN_NORMAL) |
                 OV * (mag == INF))


def model_widen(mag):
    exp, frac = mag >> 52, mag & (MIN_NORMAL - 1)
    if exp: return exp + 15360, ((MIN_NORMAL | frac) << 11) & M64, 0
    if not frac: return 0, 0, 0
    top = frac.bit_length() - 1
    return 16383 - 1074 + top, (frac << (63 - top)) & M64, DEN


def narrow_inputs(rng, count):
    J = 1 << 63
    yield 0, 0
    for sig in (1, 2, J - 1): yield 0, sig
    # Every significand boundary around every target exponent class.
    exps = [1, 2, 0x7ffe, 0x43fd, 0x43fe, 0x43ff, 0x3fff, *range(16383 - 1078, 16383 - 1018)]
    for exp in exps:
        e = exp - 16383
        shift = 11 if e >= -1022 else min(max(-e - 1011, 12), 64)
        half = 1 << (shift - 1)
        for base in {J, M64 + 1 - (half << 1), J + (half << 1)}:
            for d in (0, 1, half - 1, half, half + 1):
                if J <= base + d <= M64: yield exp, base + d
        yield exp, M64
    for _ in range(count):
        exp = rng.choice((rng.randrange(1, 0x7fff), rng.randrange(15300, 15370),
                          rng.randrange(16000, 17500), rng.randrange(17400, 17412)))
        sig = J | rng.getrandbits(63)
        if rng.random() < .5:            # force ties and one-off ties
            shift = 11 if exp >= 15361 else min(max(15372 - exp, 12), 63)
            sig = (sig >> shift << shift) + (1 << (shift - 1)) + rng.choice((-1, 0, 1))
            if not J <= sig <= M64: continue
        yield exp, sig


def widen_inputs(rng, count):
    yield from (0, 1, 2, 3, MIN_NORMAL - 1, MIN_NORMAL, MIN_NORMAL + 1, 0x3ff << 52,
                0x4024123456789abc, INF - 1)
    yield from (1 << i for i in range(63) if (1 << i) < INF)
    for _ in range(count):
        yield rng.randrange(INF)
        yield rng.getrandbits(rng.randrange(1, 53))


def host_divide(exp, sig):               # second opinion: correctly rounded int/int
    try: return struct.unpack('<Q', struct.pack('<d', value80(exp, sig) / (1 << SCALE)))[0]
    except OverflowError: return INF


def main(out):
    rng = random.Random(0xF64F80)
    cases = list(narrow_inputs(rng, 20000))
    want = [oracle_narrow(*c) for c in cases]
    for c, w in zip(cases, want):
        assert model_narrow(*c) == w, (c, w, model_narrow(*c))
        assert host_divide(*c) == w[0], (c, w)
    wides = list(widen_inputs(rng, 10000))
    for m in wides:
        exp, sig, den = model_widen(m)
        assert value80(exp, sig) == value64(m) and (sig >> 63) == (exp != 0)
        assert den == (DEN if 0 < m < MIN_NORMAL else 0)
        assert oracle_narrow(exp, sig)[0] == m
    mutants = {'cut': -1074, 'odd': 0, 'top': 1022}
    for key, val in mutants.items():
        assert any(model_narrow(*c, **{key: val}) != w for c, w in zip(cases, want)), key


    keep = [i for i in range(len(cases)) if i < 1000 or i % 40 == 0]
    rows = ['// Generated by check_fp64.py from the exact integer oracle. Synthetic values only.',
            '// NARROW(exp80, significand, binary64 magnitude, facts)']
    rows += [f'NARROW(0x{cases[i][0]:04x}, 0x{cases[i][1]:016x}ull, 0x{want[i][0]:016x}ull, {want[i][1]})' for i in keep]
    rows.append('// WIDEN(binary64 magnitude, exp80, significand, facts)')
    kept = [m for i, m in enumerate(wides) if i < 100 or i % 40 == 0]
    for m in kept:
        exp, sig, den = model_widen(m)
        rows.append(f'WIDEN(0x{m:016x}ull, 0x{exp:04x}, 0x{sig:016x}ull, {den})')
    out.write_text('\n'.join(rows) + '\n', encoding='ascii', newline='\n')
    print(f'narrow {len(cases)} widen {len(wides)} mutants {len(mutants)} rejected; '
          f'vectors: {len(keep)} narrow, {len(kept)} widen')


main(Path(sys.argv[1]))
