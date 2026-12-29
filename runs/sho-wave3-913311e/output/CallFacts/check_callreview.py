"""Python model of CallPolicy (from reading call_policy.hpp) against CallReview's transcribed expectations. Not a C++ run."""
import itertools
from collections import Counter
H = 1 << 32
TL, TH, SL, SH, SP = 0x1000, 0x2000, 0x10000, 0x40000, 0x20000
E = [(0x1120, 0x1180, 0x1125), (0x1180, 0x11d0, 0x1185), (0x11d0, 0x1120, 0x11d5)]
a, b, c = E


class P:
    def __init__(s, n=2, budget=10, lo=SL, hi=SH):
        s.n, s.b, s.lo, s.hi, s.f = n, budget, lo, hi, []

    def call(s, kind, site, target, resume, esp):
        if s.b == 0: return 'budget_exhausted'
        if kind == 'external': return 'external'
        if kind != 'direct': return 'unknown'
        if not TL <= target < TH: return 'external'
        if not TL <= site < TH or not TL <= resume < TH or resume <= site or resume - site > 15: return 'unknown'
        if len(s.f) == s.n: return 'depth_limit'
        if esp >= H or esp > (s.f[-1][1] if s.f else s.hi) or esp < s.lo + 4: return 'stack_bounds'
        if (site, target, resume) not in E: return 'unknown'
        s.f.append((resume, esp - 4)); s.b -= 1
        return target, esp - 4, len(s.f)

    def d(s, e, esp): return s.call('direct', *e, esp)

    def ret(s, pc, esp, n=0):
        if s.b == 0: return 'budget_exhausted'
        if not s.f: return 'empty_shadow'
        if esp < s.lo or esp >= s.hi or s.hi - esp < 4: return 'stack_bounds'
        if (pc, esp) != s.f[-1]: return 'return_mismatch'
        if n > 0xffff: return 'stack_bounds'
        x = esp + 4 + n
        if x > (s.f[-2][1] if len(s.f) > 1 else s.hi) or x >= H: return 'stack_bounds'
        s.f.pop(); s.b -= 1
        return pc, x, len(s.f)


n, bad, matrix = 0, [], Counter()


def eq(name, got, want):
    global n
    n += 1
    if got != want: bad.append((name, got, want))


for k, x, y, z in itertools.product(('direct', 'external', 'unknown', 'indirect'), range(3), range(3), range(3)):
    got = P().call(k, E[x][0], E[y][1], E[z][2], SP)
    want = (E[y][1], SP - 4, 1) if k == 'direct' and x == y == z else 'external' if k == 'external' else 'unknown'
    matrix['ok' if isinstance(got, tuple) else got] += 1
    eq('matrix', got, want)
U, X, S, R = 'unknown', 'external', 'stack_bounds', 'return_mismatch'
p = P()
for i, (e, sp, w) in enumerate([((H+a[0], a[1], a[2]), SP, U), ((a[0], H+a[1], a[2]), SP, X), ((a[0], a[1], H+a[2]), SP, U),
                                (a, H+SP, S), (a, SL+3, S), ((a[0], a[1], a[2]+1), SP, U), ((a[0], a[1]+1, a[2]), SP, U),
                                ((a[0], TH, a[2]), SP, X), (a, SP, (a[1], SP-4, 1))]):
    eq(f'width push {i}', p.d(e, sp), w)
for i, (args, w) in enumerate([((H+a[2], SP-4), R), ((a[2], H+SP-4), S), ((a[2], SP-4, 0x10004), S), ((a[2], SP-4, H+4), S),
                               ((a[2], SP-4, 2**64-1), S), ((a[2], SP-4, 0xffff), (a[2], SP+0xffff, 0))]):
    eq(f'width ret {i}', p.ret(*args), w)
p = P()
for i, (f, w) in enumerate([
        (lambda: p.ret(a[2], SP-4), 'empty_shadow'), (lambda: p.d(a, SP), (a[1], SP-4, 1)),
        (lambda: p.call('external', *b, SP-4), X), (lambda: p.d(b, SP), S), (lambda: p.d(b, SP-12), (b[1], SP-16, 2)),
        (lambda: p.d(c, SP-16), 'depth_limit'), (lambda: p.ret(a[2], SP-4), R), (lambda: p.ret(b[2], SP-4), R),
        (lambda: p.ret(a[2], SP-16), R), (lambda: p.ret(b[2], SP-16, 9), S), (lambda: p.ret(b[2], SP-16, 8), (b[2], SP-4, 1)),
        (lambda: p.ret(b[2], SP-16), R), (lambda: p.ret(a[2], SP-4), (a[2], SP, 0)), (lambda: p.ret(a[2], SP-4), 'empty_shadow')]):
    eq(f'shadow {i}', f(), w)
t, q, w = P(1, 2, SL, SL+4), P(1, 1, H-0x100, H), P(1, 2, H-0x100, H)
for i, (f, want) in enumerate([
        (lambda: t.d(c, SL+4), (c[1], SL, 1)), (lambda: t.ret(c[2], SL, 1), S), (lambda: t.ret(c[2], SL), (c[2], SL+4, 0)),
        (lambda: t.d(c, SL+4), 'budget_exhausted'), (lambda: q.d(a, H), S), (lambda: q.d(a, H-1), (a[1], H-5, 1)),
        (lambda: q.ret(a[2], H-5), 'budget_exhausted'), (lambda: w.d(a, H-1), (a[1], H-5, 1)),
        (lambda: w.ret(a[2], H-5, 1), S), (lambda: w.ret(a[2], H-5), (a[2], H-1, 0))]):
    eq(f'bounds {i}', f(), want)
print(f'{n} transitions, {len(bad)} mismatches, matrix {dict(matrix)}')
for x in bad: print(x)
raise SystemExit(bool(bad))
