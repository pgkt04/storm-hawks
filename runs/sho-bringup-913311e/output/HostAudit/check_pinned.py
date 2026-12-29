"""Static census over the pinned W3 listing. Usage: python -I -B check_pinned.py REPO TOOLS_LIFT_DIR
No instruction is evaluated: rows are matched as text and data-flow only."""
from collections import Counter
import gzip
import hashlib
import json
from pathlib import Path
import sys

repo, lift = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
sys.path.insert(0, str(lift / 'whole'))
import generate

I = generate.integer
HIDDEN = {512, 523}         # invalidated by every shift, whatever the p-code computed
STATUS = {514, 518, 519}    # defined by a nonzero count, preserved by zero


def flag(node):
    return node[1] if node[0] == 'register' and node[1] in I.FLAGS else None


def prove_shift(ops):
    """Unknown prior flags reach only their own output, and only when the count is zero."""
    count, nonzero, zero, taint, written, prior = None, set(), set(), {}, set(), set()
    for op, out, ins in ops:
        sources = set()
        for node in ins:
            f = flag(node)
            if f is not None and f not in written:
                prior.add(f)
                sources.add(f)
                if f in STATUS:
                    other = [tuple(n) for n in ins if n != node]
                    assert op == 'INT_AND' and len(other) == 1 and other[0] in zero, 'unmasked prior flag'
            elif f in HIDDEN:
                sources |= taint.get(tuple(node), set())
            elif f is None:
                sources |= taint.get(tuple(node), set())
        if out is None:
            assert not sources, 'prior flag reaches memory'
            continue
        key, f = tuple(out), flag(out)
        nonzero.discard(key), zero.discard(key)
        if op == 'INT_AND' and ins[1][:2] == ['const', 31]:
            assert count is None and out[0] == 'unique', 'ambiguous count'
            count = key
        else:
            assert key != count, 'count overwritten'
        if op == 'INT_NOTEQUAL' and tuple(ins[0]) == count and ins[1][:2] == ['const', 0]:
            nonzero.add(key)
        if op == 'BOOL_NEGATE' and tuple(ins[0]) in nonzero:
            zero.add(key)
        if f is not None:
            assert sources <= (HIDDEN if f in HIDDEN else {f}), 'prior flag reaches another flag'
            written.add(f)
        else:
            assert out[0] == 'unique' or not sources, 'prior flag reaches a register or memory'
        taint[key] = sources
    if prior:
        assert count is not None and prior <= written
    return bool(prior)


image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
assert generate.digest(image) == I.IMAGE
slots = generate.import_names(image)
denied = generate.security_stops(repo / 'tools/offline/checkpoints.tsv')
current, owners = {}, {}
with (repo / 'runs/sho-whole-913311e/generated/sites.tsv').open(encoding='ascii') as f:
    next(f)
    for line in f:
        va, _, _, owner, _, kind, _ = line.split('\t', 6)
        current[int(va, 16)] = kind
        owners[int(va, 16)] = owner

UNDEFINED = dict.fromkeys(I.SHIFT_FORMS, {512, 516, 523}) | {'IMUL': {514, 516, 518, 519}}
UNDEFINED |= dict.fromkeys(('AND', 'OR', 'XOR', 'TEST'), {516})
unknown, following = set(), None


def undefined_read(ops):
    written = set()
    for _, out, ins in ops:
        if any(flag(node) in unknown - written for node in ins):
            return True
        if out and flag(out) is not None:
            written.add(flag(out))
    unknown.difference_update(written)
    return False


policy, guarded = sorted(denied), set()
masked_stops = Counter()
values, shapes, prior_sites, was_native = Counter(), {}, 0, 0
listing = repo / 'runs/sho-wave3-913311e/export/indexed/sho.text.jsonl.gz'
with listing.open('rb') as raw:
    assert hashlib.file_digest(raw, 'sha256').hexdigest() == generate.LISTING_SHA
    raw.seek(0)
    with gzip.GzipFile(fileobj=raw) as rows:
        for line in rows:
            va = int(line[1:line.index(b',')])
            _, size, form, ops = json.loads(line)
            # Straight-line fallthrough only: joins, calls and stops forget everything.
            if following != (va, owners[va]) or not owners[va] or current[va] not in ('native', 'branch'):
                unknown.clear()
            following = va + size, owners.get(va + size)
            if current[va] in ('native', 'branch'):
                if undefined_read(ops):
                    masked_stops[form] += 1
                    unknown.clear()
                else:
                    unknown |= UNDEFINED.get(form, set())
                if form == 'JMP':
                    unknown.clear()
            if b'"ram",90' in line:
                name = generate.import_value(ops, slots)
                if name and not (form in ('CALL', 'JMP') and generate.static_import(ops, slots)):
                    values[current[va]] += 1
            if va in denied:
                assert current[va] == 'stop'
                guarded.add(va)
            if form in I.SHIFT_FORMS:
                key = json.dumps([size, form, ops])
                if key not in shapes:
                    lower = I.Lower(0, size, form)
                    I.lower_ops(lower, ops, None)
                    lower.retire()
                    shapes[key] = prove_shift(ops)
                prior_sites += shapes[key]
                was_native += current[va] == 'native'
print(json.dumps({'import_value_sites_by_current_kind': values, 'policy': len(policy), 'policy_stops': len(guarded),
                  'policy_without_site': [hex(v) for v in policy if v not in guarded],
                  'shift_shapes_proved_and_lowered': len(shapes), 'shift_sites_native': was_native,
                  'shift_sites_reading_prior_flags': prior_sites,
                  'straight_line_undefined_flag_stops': masked_stops}, indent=2))
