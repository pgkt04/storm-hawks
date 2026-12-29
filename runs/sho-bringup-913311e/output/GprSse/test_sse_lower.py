"""python -I -B test_sse_lower.py CHECKOUT [--write]"""
import copy
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(Path(sys.argv[1]).resolve() / 'tools/lift/integer')]
from emit import RAM, Refuse
from sse_cases import (ADDRESS, BASE_DISP, CASES, DATA, EAX, FULL, INDEX, SCALED, SUM,
                       const, cpp, lane, load, load_tail, moves, store, xors)
from sse_lower import Copy, Load, Merge, Store, Xor, decode, lower

FIXTURE = HERE / 'sse_cases.inc'


def edit(ops, path, value):
    """Copy of ops with one nested element replaced."""
    ops = copy.deepcopy(ops)
    *parents, last = path
    node = ops
    for key in parents:
        node = node[key]
    node[last] = value
    return ops


def rejects(form, ops, reason):
    try:
        got = lower(form, ops)
    except Refuse as error:
        assert str(error) == reason, (str(error), reason)
    else:
        raise AssertionError((reason, got))


plans = {name: decode(*case) for name, case in CASES.items()}
assert plans['load_base_disp'] == Load(1, 'add(s.reg(0,4),0x10u,32)')
assert plans['load_full'] == Load(7, 'add(add(0x8u,s.reg(0,4),32),mul(s.reg(4,4),0x4u,32),32)')
assert plans['load_absolute'] == Load(0, '0x2010u')
assert plans['store_register'] == Store(2, 's.reg(0,4)')
assert plans['store_absolute'] == Store(2, '0x2020u')
assert plans['merge'] == Merge(3, 4)
assert plans['copy'] == plans['copy_double'] == Copy(5, 6)
assert plans['xor_self'] == Xor(3, 3) and plans['xor_pair'] == Xor(3, 4)

simple, full = load(1, BASE_DISP, ADDRESS), load(1, FULL, SUM)
saved, packed = store(2, BASE_DISP, ADDRESS), moves(5, 6)
NEGATIVE = [
    ('ADDSS', [['FLOAT_ADD', lane(0, 0), [lane(0, 0), lane(1, 0)]]], 'sse-form'),
    ('MOVUPS', packed, 'sse-form'),
    ('MOVSS', [], 'sse-load-shape'),
    # Upper lanes: nonzero, missing, other register, wrong order.
    ('MOVSS', edit(simple, (3, 2, 0), const(1)), 'sse-load-upper'),
    ('MOVSS', simple[:-1], 'sse-load-shape'),
    ('MOVSS', edit(simple, (4, 1), lane(2, 2)), 'sse-load-upper'),
    ('MOVSS', edit(simple, (4, 1), lane(1, 3)), 'sse-register'),
    # Memory width, space and data flow.
    ('MOVSS', edit(simple, (1, 1), ['unique', 0x400, 8]), 'sse-load-shape'),
    ('MOVSS', edit(simple, (1, 2, 0), ['space', 'other', 1]), 'sse-load-shape'),
    ('MOVSS', edit(simple, (2, 2, 0), SUM), 'sse-load-shape'),
    ('MOVSS', simple[1:], 'sse-address-operand'),
    ('MOVSS', edit(edit(simple, (1, 1), ADDRESS), (2, 2, 0), ADDRESS), 'sse-temporary-overlap'),
    ('MOVSS', BASE_DISP + load_tail(1, ['ram', 0x2010, 4]), 'sse-load-shape'),
    ('MOVSS', load_tail(1, ['ram', 0x2010, 8]), 'sse-address-absolute'),
    ('MOVSS', load_tail(1, ['ram', 1 << 32, 4]), 'sse-address-absolute'),
    # Addressing.
    ('MOVSS', edit(simple, (0, 2, 0), ['register', 0x110, 4]), 'sse-address-register'),
    ('MOVSS', edit(simple, (0, 2, 0), ['register', 1, 4]), 'sse-address-register'),
    ('MOVSS', edit(simple, (0, 2, 0), ['register', 0, 2]), 'sse-address-width'),
    ('MOVSS', edit(simple, (0, 0), 'INT_SUB'), 'sse-address-op'),
    ('MOVSS', edit(simple, (0, 2, 1), EAX), 'sse-address-shape'),
    ('MOVSS', edit(full, (1, 2, 1), const(3)), 'sse-address-scale'),
    ('MOVSS', edit(full, (2, 2, 1), ADDRESS), 'sse-address-operand'),
    ('MOVSS', edit(full, (1, 1), ['unique', ADDRESS[1] + 2, 4]), 'sse-temporary-overlap'),
    ('MOVSS', load(1, BASE_DISP + SCALED, ADDRESS), 'sse-address-shape'),
    ('MOVSS', load(1, SCALED, INDEX), 'sse-address-shape'),
    # Stores.
    ('MOVSS', edit(saved, (1, 2, 0), lane(2, 1)), 'sse-register'),
    ('MOVSS', edit(saved, (2, 2, 2), SUM), 'sse-store-shape'),
    ('MOVSS', saved[1:], 'sse-address-operand'),
    ('MOVSS', saved + saved[-1:], 'sse-store-shape'),
    ('MOVSS', [['COPY', ['ram', 0x2020, 8], [lane(2, 0)]]], 'sse-address-absolute'),
    # Register file edges and packed forms.
    ('MOVSS', [['COPY', lane(8, 0), [lane(0, 0)]]], 'sse-register'),
    ('MOVSS', [['COPY', lane(0, 0), [lane(-1, 0)]]], 'sse-register'),
    ('MOVSS', [['COPY', lane(0, 0), [EAX]]], 'sse-register'),
    ('MOVAPS', packed[:3], 'sse-packed-shape'),
    ('MOVAPS', edit(packed, (2, 2, 0), lane(7, 2)), 'sse-packed-registers'),
    ('MOVAPS', edit(packed, (2, 1), lane(4, 2)), 'sse-packed-registers'),
    ('MOVAPS', packed[::-1], 'sse-register'),
    ('MOVAPS', edit(packed, (0, 2, 0), DATA), 'sse-packed-memory'),
    ('MOVAPD', packed, 'sse-packed-shape'),
    ('XORPS', packed, 'sse-packed-shape'),
    ('XORPS', edit(xors(3, 4), (1, 2, 0), lane(4, 1)), 'sse-packed-shape'),
]
for case in NEGATIVE:
    rejects(*case)

# Every opcode, output and input in every accepted row is load-bearing.
mutations = 0
for form, ops in CASES.values():
    for i, (_, out, inputs) in enumerate(ops):
        paths = [(i, 0)] + ([(i, 1)] if out else []) + [(i, 2, j) for j in range(len(inputs))]
        for path in paths:
            bad = edit(ops, path, 'INT_LEFT' if len(path) == 2 and path[1] == 0 else ['join', 0, 4])
            try:
                lower(form, bad)
            except Refuse:
                mutations += 1
            else:
                raise AssertionError((form, path))
assert RAM == ['space', 'ram', 0]

text = cpp().encode()
if '--write' in sys.argv[2:]:
    FIXTURE.write_bytes(text)
assert FIXTURE.read_bytes() == text, 'stale sse_cases.inc'
print(f'{len(CASES)} accepted, {len(NEGATIVE)} named rejections, {mutations} mutations refused')
