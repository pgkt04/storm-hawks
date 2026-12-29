"""Read-only census of pinned W6 x87 register sites. Writes sites.tsv and receipt.json beside this file."""
import csv
import gzip
import hashlib
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
sys.path[:0] = [str(HERE), *sys.argv[1:2], str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
import fp_register as fp
from emit import BASE, TEXT

W6 = ROOT / 'runs/sho-init-913311e'
W9 = ROOT / 'runs/sho-precision-913311e'
INDEXED = W6 / 'export/indexed'
PINS = {
    ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W6 / 'export/functions.tsv': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    INDEXED / 'sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    INDEXED / 'sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W6 / 'generated/sites.tsv': 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
    W9 / 'generated/sites.tsv': '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd',
}
EXPECTED = {'FLD': 609, 'FXCH': 998, 'FSTP': 1063, 'FCHS': 120, 'FABS': 111}


def check(ok, why):
    if not ok:
        raise SystemExit('census: ' + why)


def ledger(path):
    found = {}
    with path.open(encoding='ascii', newline='') as src:
        for r in csv.DictReader(src, delimiter='\t'):
            if r['mnemonic'] in fp.FORMS:
                found[int(r['va'], 16)] = r
    return found


for path, sha in PINS.items():
    check(hashlib.sha256(path.read_bytes()).hexdigest() == sha, f'pin {path.name}')
data = next(iter(PINS)).read_bytes()
pe = int.from_bytes(data[60:64], 'little')
first = pe + 24 + int.from_bytes(data[pe + 20:pe + 22], 'little')
rva, _, offset = (int.from_bytes(data[first + k:first + k + 4], 'little') for k in (12, 16, 20))
check(data[first:first + 5] == b'.text' and BASE + rva == TEXT[0], 'text section')
widths = (INDEXED / 'sho.text.jsonl.gz.widths').read_bytes()
old, new = ledger(W6 / 'generated/sites.tsv'), ledger(W9 / 'generated/sites.tsv')

rows = cursor = 0
forms, encodings, plans, memory, other, sites = Counter(), Counter(), Counter(), Counter(), Counter(), []
with gzip.open(INDEXED / 'sho.text.jsonl.gz', 'rb') as src:
    for line in src:
        rows += 1
        va, size, form, ops = row = json.loads(line)
        end = cursor + sum(op[0] in ('LOAD', 'STORE') for op in ops)
        side, cursor = widths[cursor:end], end
        at = offset + va - TEXT[0]
        raw = data[at:at + size]
        if not fp.applies(form, raw):
            if form in fp.FORMS:
                memory[form] += 1
            elif size == 2 and (raw[0] == 0xd9 and 0xc0 <= raw[1] <= 0xcf or raw[0] == 0xdd and raw[1] >= 0xd0 and raw[1] < 0xe0
                                or raw in (b'\xd9\xe0', b'\xd9\xe1')):
                other[form] += 1
            continue
        plan = fp.decode(row, raw, side)     # any refusal aborts the census
        fp.lower(row, raw, side)
        before, after = old[va], new[va]
        check(before['owner'] == after['owner'], f'owner changed {va:#x}')
        forms[form] += 1
        encodings[raw.hex()] += 1
        plans[plan.method, plan.st_read, plan.delta, plan.fip_op] += 1
        sites.append((f'{va:#x}', raw.hex(), plan.method, '-' if plan.i is None else plan.i,
                      '-' if plan.fip_op is None else plan.fip_op, f'{plan.st_read:#04x}', plan.delta,
                      before['owner'], before['kind'], before['reason'], after['kind'], after['reason']))
check(rows == 1422697 and cursor == len(widths), 'row or selector count')
check(dict(forms) == EXPECTED, f'counts {dict(forms)}')
check(not other, f'unclaimed encodings {dict(other)}')
header = 'va\tbytes\tmethod\ti\tfip_op\tst_read\tdelta\towner\tw6_kind\tw6_reason\tw9_kind\tw9_reason\n'
text = header + ''.join('\t'.join(map(str, s)) + '\n' for s in sites)
(HERE / 'sites.tsv').write_bytes(text.encode('ascii'))
receipt = {
    'inputs': {p.relative_to(ROOT).as_posix(): h for p, h in PINS.items()}, 'instructions': rows,
    'matcher': hashlib.sha256((HERE / 'fp_register.py').read_bytes()).hexdigest(),
    'sites_sha256': hashlib.sha256(text.encode('ascii')).hexdigest(),
    'accepted': len(sites), 'refused': 0, 'forms': dict(sorted(forms.items())),
    'encodings': dict(sorted(encodings.items())),
    'fip_op_missing': sum(s[4] == '-' for s in sites), 'fst_st_sites': forms['FST'],
    'unowned': sum(not s[7] for s in sites), 'owners': len({s[7] for s in sites if s[7]}),
    'w6_dispositions': dict(Counter(f'{s[8]}:{s[9]}' for s in sites)),
    'w9_dispositions': dict(Counter(f'{s[10]}:{s[11]}' for s in sites)),
    'memory_rows_not_ours': dict(sorted(memory.items())),
    'scope': 'static match only; no instruction executed; no success claimed for owners',
}
(HERE / 'receipt.json').write_text(json.dumps(receipt, indent=2) + '\n', encoding='ascii', newline='\n')
print(json.dumps({k: receipt[k] for k in list(receipt)[1:]}, indent=1))
