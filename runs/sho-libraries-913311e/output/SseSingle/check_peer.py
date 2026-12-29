"""Peer check of SseCases: materialized C++ vectors against this directory's rational oracle."""
import ast
import re
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).parent
CASES = Path(sys.argv[1])

# Load only the oracle function and its constants, not the checker's main().
tree = ast.parse((HERE / 'check_SseSingle.py').read_text('ascii'))
tree.body = [n for n in tree.body if not (isinstance(n, ast.Expr) and isinstance(n.value, ast.Call))]
mine = {'__file__': str(HERE / 'check_SseSingle.py')}
exec(compile(tree, 'check_SseSingle.py', 'exec'), mine)
oracle = mine['oracle']

text = (CASES / 'test_SseCases.cpp').read_text('ascii')
rows = re.findall(r'^    \{(Op::\w+|static_cast<Op>\(3\)),(0x\w{8})u?,(0x\w{8})u?,(0|0x\w{8}u),(\w+)\},$', text, re.M)
body = text.split('vectors[] = {\n', 1)[1].split('\n};', 1)[0]
assert len(rows) == sum(line.startswith('    {') for line in body.splitlines())
kinds, wrong = Counter(), []
for op, a, b, bits, flags in rows:
    a, b = int(a, 16), int(b, 16)
    want = oracle(op.removeprefix('Op::'), a, b)
    if flags == 'refused':
        good = isinstance(want, int)
    else:
        good = want == (int(bits.rstrip('u'), 16), int(flags.rstrip('u'), 16))
    kinds[hex(want) if isinstance(want, int) else 'inexact' if want[1] else 'exact'] += 1
    if not good:
        wrong.append((op, hex(a), hex(b), bits, flags, want))
print(len(rows), 'vectors;', len(wrong), 'disagree;', dict(sorted(kinds.items())))
print(*wrong[:10], sep='\n')

model = mine['model']
for bug in ('two-step', 'away', 'down', 'truncate', 'carry', 'tiny-before', 'max', 'pe', 'order', 'zero',
            'cancel', 'sticky'):
    hits = 0
    for op, a, b, _, _ in rows:
        op, a, b = op.removeprefix('Op::'), int(a, 16), int(b, 16)
        try:
            hits += model(op, a, b, bug) != oracle(op, a, b)
        except AssertionError:  # the defect broke the model's own range invariant
            hits += 1
    print(f'defect {bug}: {hits} vectors fail')
