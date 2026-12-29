"""python -I -B audit_sse.py CHECKOUT OUT.tsv
Static check of every SSE listing row against the client encoding. Nothing is executed.
"""
import csv
import gzip
import hashlib
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

REPO, OUT = Path(sys.argv[1]).resolve(), Path(sys.argv[2])
sys.path[:0] = [str(Path(__file__).resolve().parent), str(REPO / 'tools/lift/integer')]
from emit import BASE, IMAGE, Refuse
from sse_lower import FORMS, Copy, Load, Merge, Store, Xor, decode, lower

LISTING_SHA = '714d653dbfe33983bb020ea2dad51eff19ab6b8a7bd4cc4f80f5515d8aca99ef'
SITES_SHA = '3375bac60374303ab4e0233cf62c4cd7ffc8e76a4c986cc0448fe5e5ad688ff4'
OUTSIDE = {'ADDSS', 'SUBSS', 'MULSS', 'DIVSS', 'COMISS', 'UCOMISS', 'CVTSI2SS', 'CVTTSS2SI', 'CVTTSD2SI',
           'MOVUPS', 'SHUFPS', 'ADDPS', 'SUBPS', 'MULPS', 'MINPS', 'MAXPS'}
ROW = re.compile(rb'\[\d+,\d+,"([A-Z0-9]+)"')
OPCODES = {b'\xf3\x0f\x10': 'load', b'\xf3\x0f\x11': 'store', b'\x0f\x28': 'MOVAPS',
           b'\x66\x0f\x28': 'MOVAPD', b'\x0f\x57': 'XORPS'}
LIMIT = 1 << 32


def pinned(path, sha):
    data = path.read_bytes()
    assert hashlib.sha256(data).hexdigest() == sha, path
    return data


def encoding(raw):
    """(kind, reg field, rm XMM or None, {gpr offset: scale}, displacement)."""
    prefix = next(p for p in OPCODES if raw.startswith(p))
    at = len(prefix)
    mode, reg, rm = raw[at] >> 6, raw[at] >> 3 & 7, raw[at] & 7
    at += 1
    if mode == 3:
        assert at == len(raw)
        return OPCODES[prefix], reg, rm, None, None
    terms, base = Counter(), rm
    if rm == 4:
        scale, index, base = 1 << (raw[at] >> 6), raw[at] >> 3 & 7, raw[at] & 7
        at += 1
        if index != 4:
            terms[4 * index] += scale
    width = {0: 0, 1: 1, 2: 4}[mode]
    if mode == 0 and base == 5:
        width = 4
    else:
        terms[4 * base] += 1
    assert at + width == len(raw)
    return OPCODES[prefix], reg, None, terms, int.from_bytes(raw[at:], 'little', signed=width == 1) % LIMIT


def linear(text):
    """Reduce an emitted address expression to the same linear form."""
    terms = Counter()

    def scaled(m):
        terms[int(m[1])] += int(m[2], 16)
        return ''

    def single(m):
        terms[int(m[1])] += 1
        return ''

    text = re.sub(r'mul\(s\.reg\((\d+),4\),(0x[0-9a-f]+)u,32\)', scaled, text)
    text = re.sub(r's\.reg\((\d+),4\)', single, text)
    total = sum(int(v, 16) for v in re.findall(r'0x([0-9a-f]+)u', text))
    assert not re.sub(r'0x[0-9a-f]+u|add\(|,32\)|[,)]', '', text), text
    return terms, total % LIMIT


def agrees(plan, raw):
    kind, reg, rm, terms, displacement = encoding(raw)
    if isinstance(plan, Load):
        return kind == 'load' and rm is None and plan.target == reg and linear(plan.address) == (terms, displacement)
    if isinstance(plan, Store):
        return kind == 'store' and rm is None and plan.source == reg and linear(plan.address) == (terms, displacement)
    if isinstance(plan, Merge):
        return (kind, plan.target, plan.source) in (('load', reg, rm), ('store', rm, reg))
    name = {Copy: ('MOVAPS', 'MOVAPD'), Xor: ('XORPS',)}[type(plan)]
    return kind in name and (plan.target, plan.source) == (reg, rm)


image = pinned(REPO / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
listing = pinned(REPO / 'runs/sho-wave3-913311e/export/indexed/sho.text.jsonl.gz', LISTING_SHA)
sites = pinned(REPO / 'runs/sho-whole-913311e/generated/sites.tsv', SITES_SHA)
counts, seen, supported, bodies = Counter(), Counter(), set(), set()
for line in gzip.decompress(listing).splitlines():
    match = ROW.match(line)
    form = match and match[1].decode()
    if form not in FORMS and form not in OUTSIDE:
        continue
    va, size, form, ops = json.loads(line)
    seen[form] += 1
    try:
        plan = decode(form, ops)
        body = lower(form, ops)
    except Refuse as error:
        counts[form, 'refused', str(error)] += 1
        continue
    assert agrees(plan, image[va - BASE:va - BASE + size]), hex(va)
    counts[form, 'lowered', type(plan).__name__] += 1
    supported.add(va)
    bodies.add(re.sub(r'\b0x[0-9a-f]+u\b', 'p', '\n'.join(body)))

stops, resolved = defaultdict(set), 0
for row in csv.DictReader(sites.decode('ascii').splitlines(), delimiter='\t'):
    va = int(row['va'], 16)
    if row['kind'] != 'stop':
        assert va not in supported, hex(va)
        continue
    if va in supported:
        assert row['reason'] == 'instruction:' + row['mnemonic'], hex(va)
        resolved += 1
    if row['owner']:
        stops[row['owner']].add(va)
assert resolved == len(supported)
touched = sum(bool(v & supported) for v in stops.values())
cleared = sum(v <= supported for v in stops.values())
with OUT.open('w', encoding='ascii', newline='\n') as out:
    out.write('mnemonic\tresult\tform\tsites\n')
    for key, n in sorted(counts.items(), key=lambda item: (item[0][1], -item[1], item[0])):
        out.write('\t'.join(key) + f'\t{n}\n')
print(json.dumps({'sse_sites': sum(seen.values()), 'lowered': len(supported), 'body_templates': len(bodies),
                  'functions_with_stops': len(stops), 'functions_touched': touched,
                  'functions_stop_free_after': cleared}))
