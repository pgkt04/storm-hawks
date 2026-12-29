"""Integer replay of the pair expectations in test_ShadowReview.cpp against the rules in call_policy.hpp.
Parses its expect(...) lines; it neither compiles nor runs any C++.  usage: replay_shadow.py TEST.cpp"""
import re, sys
from pathlib import Path
E = dict(enter=(0x1010,0x1100,0x1015,'ord',0,0,0),
         open_a=(0x1108,0x1800,0x110d,'open',24,0x1840,0x1120), close_a=(0x1120,0x1900,0x1125,'close',24,0x1910,0x1108),
         open_b=(0x1208,0x1800,0x120d,'open',24,0x1840,0x1220), close_b=(0x1220,0x1900,0x1225,'close',24,0x1910,0x1208))
FIELD = dict(site=0, target=1, resume=2, locals=4, return_site=5, partner=6)
LO, HI = 0x7000, 0x8000
class Policy:
    def __init__(s, budget): s.f, s.pair, s.b = [], [None]*4, budget
    def enc(s, n): return s.f[n-1][1] if n else HI
    def top(s, n): return s.enc(n) - 36 - s.pair[n][4] if s.pair[n] else s.enc(n)
    def push(s, e, esp):
        n = len(s.f)
        if not s.b: return 'budget_exhausted', 0, 0
        if n == 3: return 'depth_limit', 0, 0
        if esp > s.top(n) or esp < LO + 4: return 'stack_bounds', 0, 0
        slot = want = esp - 4; o = s.pair[n]; enc = s.enc(n)
        if e[3] == 'open':
            if o: return 'return_mismatch', 0, 0
            if enc - slot != 12 or slot - LO < 28 + e[4]: return 'stack_bounds', 0, 0
            want = slot - 28 - e[4]
        if e[3] == 'close':
            if not o or o[6] != e[0] or o[0] != e[6] or o[4] != e[4]: return 'return_mismatch', 0, 0
            if enc - slot != 40 + e[4]: return 'stack_bounds', 0, 0
            want = enc - 4
        s.f.append((e[2], want, e)); s.pair[n+1] = None; s.b -= 1
        return 'ok', e[1], slot
    def ret(s, resume, esp, clean=0, site=0):
        n = len(s.f)
        if not s.b: return 'budget_exhausted', 0, 0
        if not n: return 'empty_shadow', 0, 0
        r, slot, e = s.f[-1]
        if not LO <= esp <= HI - 4: return 'stack_bounds', 0, 0
        if esp != slot or resume != r or s.pair[n]: return 'return_mismatch', 0, 0
        if e[3] != 'ord' and (site != e[5] or clean): return 'return_mismatch', 0, 0
        nxt = esp + 4 + clean
        if nxt > (s.enc(n-1) if e[3] == 'close' else s.top(n-1)): return 'stack_bounds', 0, 0
        s.f.pop(); s.b -= 1
        if e[3] != 'ord': s.pair[n-1] = e if e[3] == 'open' else None
        return 'ok', r, nxt
def num(t):
    total = 0
    for part in t.split('+'):
        part = part.strip()
        total += E[part.split('.')[0]][FIELD[part.split('.')[1]]] if '.' in part else int(part, 0)
    return total
text = Path(sys.argv[1]).read_text()
done = bad = 0
for name in ('nested_pairs', 'root_pair', 'pair_binding_and_cutoff'):
    body = text.split(f'void {name}')[1].split('\n}')[0]
    p = None
    for line in body.splitlines():
        line = line.split('//')[0]
        if m := re.search(r'Policy p\((.*)\);', line): p = Policy(int(m[1].split(',')[4]))
        if m := re.search(r'expect\((push|p\.ret)\((.*?)\), (.*)\);', line):
            args = [a.strip() for a in m[2].split(',')]; want = [a.strip() for a in m[3].split(',')]
            got = p.push(E[args[1]], num(args[2])) if m[1] == 'push' else p.ret(*map(num, args))
            expected = (want[0], *(map(num, want[1:]) if len(want) > 1 else (0, 0)))
            done += 1
            if got != expected: bad += 1; print('MISMATCH', line.strip(), got)
        if m := re.search(r'p\.depth\(\) == (\d+)(?: && p\.remaining\(\) == (\d+))?', line):
            done += 1
            if len(p.f) != int(m[1]) or (m[2] and p.b != int(m[2])): bad += 1; print('MISMATCH', line.strip(), len(p.f), p.b)
print(f'{done} expectations, {bad} mismatches')
sys.exit(bool(bad))
