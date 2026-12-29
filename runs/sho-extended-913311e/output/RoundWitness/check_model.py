"""Hand transcription of ExtendedRound's fp_arith.patch, compared with the oracle.

This is a model of the C++ text, not the C++ itself. Invented numbers only.
usage: python -I -B check_model.py REPO/tools/lift/fp_arith.hpp ../ExtendedRound/fp_arith.patch
"""
import hashlib
import importlib.util
import re
import sys
from pathlib import Path

spec = importlib.util.spec_from_file_location("oracle", Path(__file__).with_name("oracle.py"))
o = importlib.util.module_from_spec(spec)
spec.loader.exec_module(o)

W, UNIT = o.FULL, o.UNIT


class Refused(Exception):
    pass


def align(sig, gap, m):
    if gap == 0:
        return sig, 0
    if gap < 64:
        return sig >> gap, sig << (64 - gap) & W
    if gap == 64:
        return 0, sig
    if gap >= 128:
        return 0, int(m != "gap128 drops sticky")
    s = gap - 64
    lost = (sig << (64 - s) & W) != 0
    return 0, sig >> s | (lost and m != "gap65 drops sticky")


def left(hi, lo, exp):
    if not hi:
        hi, lo, exp = lo, 0, exp - 64
    s = 64 - hi.bit_length()
    if s:
        hi, lo, exp = (hi << s & W) | lo >> (64 - s), lo << s & W, exp - s
    return hi, lo, exp


def finish(hi, lo, exp, neg, bits, m):
    if exp <= 0 and m != "tiny after rounding":
        raise Refused(o.TINY)
    if m == "double rounding" and bits != 64:
        up = lo > UNIT or (lo == UNIT and hi & 1)
        kept, lo = lo, 0
        hi += up
        if hi > W:
            hi, exp = UNIT, exp + 1
        lost = kept != 0
    else:
        lost = False
    step = 1 << (64 - bits)
    if bits != 64:
        lo = (hi << bits & W) | (lo != 0 and m != "low word ignored")
        hi &= ~(step - 1) & W
    odd = hi & (1 if m == "parity at bit 0" else step)
    up = lo > UNIT or (lo == UNIT and (odd or m == "ties away"))
    if up:
        hi = (hi + step) & W
        if not hi:
            hi, exp = UNIT, exp + (m != "carry keeps exponent")
    if exp <= 0:
        raise Refused(o.TINY)
    if exp >= o.TOP and m != "overflow unchecked":
        raise Refused(o.OVERFLOW)
    return o.OK, (neg << 15 | exp & 0x7FFF, hi), lo != 0 or lost, bool(up)


def add(x, y, bits, m):
    if (x[1], x[2]) < (y[1], y[2]):
        x, y = y, x
    sub = x[0] != y[0]
    if sub and x[1:] == y[1:]:
        x = (0 if m != "cancel keeps sign" else x[0], 0, 0)
    if not x[2]:
        return o.OK, (x[0] << 15, 0), False, False
    if not y[2]:
        if m == "zero skips rounding":
            return o.OK, (x[0] << 15 | x[1], x[2]), False, False
        return finish(x[2], 0, x[1], x[0], bits, m)
    hi, lo = align(y[2], x[1] - y[1], m)
    exp = x[1]
    if sub:
        hi = (x[2] - hi - (lo != 0 and m != "no borrow")) & W
        lo = -lo & W
        hi, lo, exp = left(hi, lo, exp)
    else:
        hi += x[2]
        if hi > W:
            hi &= W
            lo = (hi << 63 & W) | lo >> 1 | (lo & 1 if m != "carry drops sticky" else 0)
            hi, exp = UNIT | hi >> 1, exp + 1
    return finish(hi, lo, exp, x[0], bits, m)


def multiply(x, y, bits, m):
    neg = x[0] ^ y[0]
    if not x[2] or not y[2]:
        return o.OK, ((neg if m != "zero product unsigned" else 0) << 15, 0), False, False
    a, b, mask = x[2], y[2], 0xFFFFFFFF
    ll, lh = (a & mask) * (b & mask), (a & mask) * (b >> 32)
    hl, hh = (a >> 32) * (b & mask), (a >> 32) * (b >> 32)
    mid = (ll >> 32) + (lh & mask) + (hl & mask)
    hi = hh + (lh >> 32) + (hl >> 32) + (mid >> 32)
    lo = (mid << 32 & W) | ll & mask
    assert max(hi, mid) <= W and hi << 64 | lo == a * b
    return finish(*left(hi, lo, x[1] + y[1] - o.BIAS + 1), neg, bits, m)


def model(op, bits, a, b, m=None):
    if bits not in (24, 53, 64):
        return o.UNSUPPORTED, None, False, False
    x, y = o.split(a), o.split(b)
    if not o.canonical(a) or not o.canonical(b):
        return o.UNSUPPORTED, None, False, False
    try:
        if op == o.SUB and m != "subtract adds":
            y = (y[0] ^ 1, *y[1:])
        return (multiply if op == o.MUL else add)(x, y, bits, m)
    except Refused as e:
        return e.args[0], None, False, False


MUTANTS = ("gap128 drops sticky", "gap65 drops sticky", "tiny after rounding", "double rounding",
           "low word ignored", "parity at bit 0", "ties away", "carry keeps exponent",
           "overflow unchecked", "cancel keeps sign", "zero skips rounding", "no borrow",
           "zero product unsigned", "subtract adds")
# Not a defect: a carry needs an exponent gap below 64, where the low word is
# sig << (64 - gap) and so even. The (lo & 1) kept by the C++ is always zero.
EQUIVALENT = "carry drops sticky"


def peer_vectors():
    """The expectations in test_ExtendedRound.cpp, transcribed by hand."""
    n, neg = o.n, o.negate
    F, U, Z, NZ, ONE = o.FULL, UNIT, o.Z, o.NZ, o.ONE
    A, S, M = o.ADD, o.SUB, o.MUL
    for p in (24, 53, 64):
        q = 1 << (64 - p)
        yield from (
            (A, p, NZ, NZ, NZ, 0, 0), (A, p, NZ, Z, Z, 0, 0), (S, p, NZ, Z, NZ, 0, 0),
            (S, p, NZ, NZ, Z, 0, 0), (S, p, n(-5000, F), n(-5000, F), Z, 0, 0),
            (M, p, NZ, n(-9000), NZ, 0, 0), (A, p, ONE, n(-p), ONE, 1, 0),
            (A, p, n(0, U + q, 1), n(-p, U, 1), n(0, U + 2 * q, 1), 1, 1),
            (A, p, ONE, n(-p, U + 1), n(0, U + q), 1, 1),
            (S, p, ONE, n(-p - 1, U + 1), n(-1, F + 1 - q), 1, 0),
            (S, p, ONE, n(-10000), ONE, 1, 1), (S, p, n(-10000, U + 1), n(-10000), n(-10063), 0, 0),
            (M, p, n(7500), n(8500, U, 1), n(16000, U, 1), 0, 0),
            (M, p, n(-16382), n(-1, F), o.TINY), (A, p, n(16383), n(16383), o.OVERFLOW),
            (M, p, Z, (1, 0), o.UNSUPPORTED))
        if p == 64:
            continue
        h = q // 2
        yield from (
            (S, p, n(0, U + q + h), n(-100), n(0, U + q), 1, 0),
            (M, p, n(0, U + 1), n(0, U + h - 1), n(0, U + q), 1, 1),
            (A, p, NZ, n(-14000, U + q + h), n(-14000, U + 2 * q), 1, 1),
            (S, p, Z, n(14000, U + h), n(14000, U, 1), 1, 0),
            (M, p, n(12000, F), ONE, n(12001), 1, 1),
            (A, p, n(16383, F), Z, o.OVERFLOW))


def check_patch(base, patch):
    """Every hunk's old side must match the base at its stated line."""
    old, lines = base.read_text(encoding="utf8").splitlines(), patch.read_text(encoding="utf8").splitlines()
    out, at, i, hunks = [], 0, 2, 0
    while i < len(lines):
        start, before, _, after = map(int, re.match(r"@@ -(\d+),(\d+) \+(\d+),(\d+) @@", lines[i]).groups())
        out += old[at:start - 1]
        at, i, hunks = start - 1, i + 1, hunks + 1
        while before or after:
            tag, text = lines[i][:1] or " ", lines[i][1:]
            if tag in " -":
                assert old[at] == text, (at + 1, text)
                at, before = at + 1, before - 1
            if tag in " +":
                out.append(text)
                after -= 1
            i += 1
    return hunks, len(out + old[at:])


def main():
    base, patch = map(Path, sys.argv[1:])
    print("base", hashlib.sha256(base.read_bytes()).hexdigest())
    print("patch", hashlib.sha256(patch.read_bytes()).hexdigest())
    print("patch hunks applied, resulting lines:", *check_patch(base, patch))
    rows = list(dict.fromkeys(o.structured() + o.sampled(400, 20261229)))
    extra = o.sampled(100000, 99)
    for row in rows + extra:
        assert model(*row) == o.calculate(*row), (row, model(*row), o.calculate(*row))
    print("model agrees on", len(rows), "emitted and", len(extra), "further rows")
    peers = list(peer_vectors())
    for op, p, a, b, *want in peers:
        got = o.calculate(op, p, a, b)
        assert got[0] == want[0] if len(want) == 1 else got == (o.OK, want[0], bool(want[1]), bool(want[2])), (op, p, a, b)
    print("peer test expectations agree:", len(peers))
    for m in MUTANTS:
        kills = sum(model(*row, m) != o.calculate(*row) for row in rows)
        print(f"  {m}: {kills} emitted rows differ")
        assert kills, m
    assert all(model(*row, EQUIVALENT) == o.calculate(*row) for row in rows + extra)
    print("  equivalent, as argued:", EQUIVALENT)


if __name__ == "__main__":
    main()
