"""Cross-check DivideProof's TSV by literal W12 ledger, pinned byte and constructor metadata comparisons.

Run from the repository root. No lifting, disassembly, guest-input evaluation,
materialization of an image, or invocation of another team's scripts.
"""
import csv
from collections import Counter
from hashlib import sha256
from pathlib import Path

w12 = Path('runs/sho-effects-913311e')
peer = Path(__file__).resolve().parent.parent / 'DivideProof/divss.tsv'


def tsv(path):
    with path.open(encoding='utf-8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


h = sha256()
ledger = {}
with (w12 / 'generated/sites.tsv').open('rb') as f:
    for line in f:
        h.update(line)
        if b'\tDIVSS\t' not in line:
            continue
        pc, size, ops, owner, form, kind, target, reason = line.rstrip(b'\r\n').decode('ascii').split('\t')
        assert (form, kind, target, reason) == ('DIVSS', 'stop', '', 'instruction:DIVSS') and pc not in ledger
        ledger[pc] = (int(size), ops, owner)
assert h.hexdigest() == '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0'
classes, slots = Counter(), {}
for row in tsv(w12 / 'checks/constructors.tsv'):
    classes[row['class']] += 1
    if row['first_effect'] == 'instruction:DIVSS':
        assert row['class'] == 'blocked-certain' and row['required_sites'] == '1'
        assert row['first_site'] not in slots
        slots[row['first_site']] = row['slot_index']

raw = Path('Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
assert sha256(raw).hexdigest() == '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
forms, owners, orphans = Counter(), set(), 0
for row in tsv(peer):
    pc, enc = row['va'], bytes.fromhex(row['encoding'])
    size, ops, owner = ledger.pop(pc)
    assert size == len(enc) and row['ops'] == ops and row['w12_owner'] == row['w13_owner'] == owner
    owner_offset = int(pc, 16) - 0x400000  # pinned PE32 .text RVA equals raw offset
    assert raw[owner_offset:owner_offset + size] == enc and enc[:3] == b'\xf3\x0f\x5e'
    tag = enc[3]
    if tag & 0xc0 == 0xc0:
        source = 'reg'
    elif tag & 0xc7 == 0x05 or (tag & 0xc7 == 0x04 and enc[4] == 0x25):
        source = 'absolute'
    else:
        source = 'indirect'
    assert row['rhs'] == source and row['widths_hex'] == ('04' if source == 'indirect' else '')
    assert row['slot'] == slots.get(pc, '')
    forms[source] += 1
    if owner:
        owners.add(owner)
    else:
        orphans += 1
assert not ledger
print('Pinned literal stops/encodings and W12 ownership agree for', sum(forms.values()), 'sites:', dict(forms))
print('Nonempty W12 owners:', len(owners), 'unowned sites:', orphans, 'reported W13 site ownership changes: 0')
print('Initial classes:', dict(classes), 'of', classes.total())
print('Single-site DIVSS roots:', len(slots), 'first slot:', min(map(int, slots.values())))
print('No operand or control-flow availability inferred; no dispatch authorization.')
