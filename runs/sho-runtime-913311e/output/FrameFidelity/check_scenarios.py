"""Check the Row tables of test_FrameFidelity.cpp against a separate Python model of CallPolicy.

The model is written from the policy text, before and after proposal.patch. It checks the expected
numbers and shows which rows need the patch. It does not compile or replace the C++ test.
"""
import re
import sys
from pathlib import Path

TEXT, STACK, WORD, TOP = (0x1000, 0x2000), (0x3000, 0x5000), 4, 1 << 32
NUMBER = r'(0x[0-9a-f]+|\d+)'


def parse(source):
    block = source[source.index('constexpr CallEdge edges[]'):]
    block = block[:block.index('};')]
    edges = {}
    for m in re.finditer(rf'\{{{NUMBER}, {NUMBER}, {NUMBER}(?:, FrameAction::(\w+), {NUMBER}, {NUMBER}, {NUMBER})?\}},', block):
        n = [int(v, 0) if v else 0 for v in (m[1], m[2], m[3], m[5], m[6], m[7])]
        edges[n[0]] = dict(site=n[0], target=n[1], resume=n[2], action=m[4] or 'ordinary', locals=n[3], ret=n[4], partner=n[5])
    tables = {}
    for name, body in re.findall(r'constexpr Row (\w+)\[\] = \{\n(.*?)\n\};', source, re.S):
        rows = [line for line in body.splitlines() if not line.lstrip().startswith('//')]
        found = [re.fullmatch(rf'    \{{Op::(\w+), {NUMBER}, {NUMBER}, {NUMBER}, {NUMBER}, (\w+), {NUMBER}, {NUMBER}\}},', r) for r in rows]
        assert all(found), (name, rows[[bool(f) for f in found].index(False)])
        tables[name] = [(f[1], *(int(f[i], 0) for i in range(2, 6)), f[6], int(f[7], 0), int(f[8], 0)) for f in found]
    asserted = set(re.findall(r'static_assert\(run\((\w+)\) == -1\);', source))
    assert asserted == set(tables), 'a table is not asserted'
    return edges, tables


class Policy:
    def __init__(self, edges, patched, depth=4):
        self.edges, self.patched, self.limit = edges, patched, depth
        self.frames, self.open = [], {}

    def outer(self, level):
        return self.frames[level - 1][1] if level else STACK[1]

    def top(self, level):
        edge = self.open.get(level)
        return self.outer(level) - (36 + edge['locals'] if edge and self.patched else 0)

    def fits(self, args, _b, _c, esp):
        return ('ok' if STACK[0] + WORD <= esp and esp + args <= self.top(len(self.frames)) else 'stack_bounds'), 0, 0

    def call(self, site, target, resume, esp):
        level, edge = len(self.frames), self.edges.get(site)
        if level == self.limit:
            return 'depth_limit', 0, 0
        if esp > self.top(level) or esp < STACK[0] + WORD:
            return 'stack_bounds', 0, 0
        if not edge or (edge['target'], edge['resume']) != (target, resume):
            return 'unknown', 0, 0
        slot = expected = esp - WORD
        if edge['action'] != 'ordinary':
            if not all(TEXT[0] <= edge[k] < TEXT[1] for k in ('ret', 'partner')):
                return 'unknown', 0, 0
            live, outer, size = self.open.get(level), self.outer(level), edge['locals']
            if edge['action'] == 'open':
                if live:
                    return 'return_mismatch', 0, 0
                expected, fits = slot - 28 - size, outer - slot == 12 and slot - 28 - size >= STACK[0]
            else:
                if not live or live['partner'] != site or live['site'] != edge['partner'] or live['locals'] != size:
                    return 'return_mismatch', 0, 0
                expected, fits = outer - WORD, outer - slot == 40 + size
            if not fits or size < 8 or any(v % WORD for v in (outer, slot, size)):
                return 'stack_bounds', 0, 0
        self.frames.append((resume, expected, edge))
        self.open.pop(level + 1, None)
        return 'ok', target, slot

    def ret(self, observed, cleanup, site, esp):
        if not self.frames:
            return 'empty_shadow', 0, 0
        level = len(self.frames)
        resume, slot, edge = self.frames[-1]
        if not STACK[0] <= esp <= STACK[1] - WORD:
            return 'stack_bounds', 0, 0
        if (esp, observed) != (slot, resume) or level in self.open:
            return 'return_mismatch', 0, 0
        if edge['action'] != 'ordinary' and (site, cleanup) != (edge['ret'], 0):
            return 'return_mismatch', 0, 0
        after = esp + WORD + cleanup
        if after > (self.outer(level - 1) if edge['action'] == 'close' else self.top(level - 1)):
            return 'stack_bounds', 0, 0
        self.frames.pop()
        if edge['action'] == 'open':
            self.open[level - 1] = edge
        elif edge['action'] == 'close':
            del self.open[level - 1]
        return 'ok', resume, after


def differences(edges, rows, patched):
    """Rows whose expectation the model does not meet. State is resynchronized by refusing to apply those rows."""
    policy, out = Policy(edges, patched), []
    for i, (op, a, b, c, esp, *want) in enumerate(rows):
        before = list(policy.frames), dict(policy.open)
        if list(getattr(policy, op)(a, b, c, esp)) != want:
            out.append(i)
            policy.frames, policy.open = before
    return out


def main():
    edges, tables = parse(Path(sys.argv[1]).read_text(encoding='utf-8'))
    assert len(edges) == 11 and sum(map(len, tables.values())) > 60
    failed = False
    for name, rows in tables.items():
        new, old = differences(edges, rows, True), differences(edges, rows, False)
        print(f'{name}: {len(rows)} rows, patched mismatches {new}, current mismatches {old}')
        failed |= bool(new)
        failed |= any(rows[i][5] != 'stack_bounds' for i in old)  # the patch may only add refusals
    sys.exit(failed)


if __name__ == '__main__':
    main()
