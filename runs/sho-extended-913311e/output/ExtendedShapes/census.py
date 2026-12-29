"""Read-only census of pinned W13 real x87 arithmetic sites. Writes sites.tsv and receipt.json beside this file."""
import csv
import gzip
import hashlib
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
sys.path[:0] = [str(HERE), str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
import fp_arithmetic as fp
from emit import BASE, TEXT

W13 = ROOT / 'runs/sho-methods-913311e'
INDEXED = ROOT / 'runs/sho-init-913311e/export/indexed'
CLIENT = ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe'
LISTING = INDEXED / 'sho.text.jsonl.gz'
SITES = W13 / 'generated/sites.tsv'
PINS = {
    CLIENT: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    INDEXED / 'sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W13 / 'approved/export/functions.tsv': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
    SITES: 'deb05b76eb2bc12d22c1de560556a2e4f3b75cbbdc8b502c44e772bfca86f44e',
}


def check(ok, why):
    if not ok:
        raise SystemExit('census: ' + why)


def real_arithmetic(raw):
    """Independent byte filter, so that a row with an unexpected name cannot go unnoticed."""
    if len(raw) < 2 or raw[0] not in (0xd8, 0xdc, 0xde) or (raw[1] >> 3 & 7) not in (0, 1, 4, 5):
        return False
    return raw[1] >= 0xc0 or raw[0] != 0xde


for path, sha in PINS.items():
    check(hashlib.sha256(path.read_bytes()).hexdigest() == sha, 'pin ' + path.name)
image = CLIENT.read_bytes()
widths = (INDEXED / 'sho.text.jsonl.gz.widths').read_bytes()
with SITES.open(encoding='ascii', newline='') as src:
    ledger = {int(r['va'], 16): r for r in csv.DictReader(src, delimiter='\t') if r['mnemonic'] in fp.FORMS}

rows = cursor = 0
forms, classes, orders, before, bodies, lines = Counter(), Counter(), Counter(), Counter(), set(), []
with gzip.open(LISTING, 'rb') as src:
    for line in src:
        rows += 1
        va, size, form, ops = row = json.loads(line)
        end = cursor + sum(op[0] in ('LOAD', 'STORE') for op in ops)
        side, cursor = widths[cursor:end], end
        raw = image[va - BASE:va - BASE + size]
        check(real_arithmetic(raw) == (form in fp.FORMS), f'name and bytes disagree at {va:#x}')
        if form not in fp.FORMS:
            continue
        plan = fp.decode(row, raw, side)      # any refusal aborts the census
        call = fp.lower(row, raw, side)[0]
        site = ledger.pop(va)
        check((int(site['size']), int(site['ops']), site['mnemonic']) == (size, len(ops), form), f'ledger {va:#x}')
        kind = f'm{plan.width * 8}' if plan.width else 'st'
        source = 'st' if not plan.width else 'inline' if plan.src.absolute else 'indexed' if plan.src.index is not None else 'base'
        forms[form] += 1
        classes[f'{raw[0]:02x}/{raw[1] >> 3 & 7} {form} {kind}'] += 1
        orders[f'{kind} {source} fip={"last" if plan.fip_op > plan.calc_op else "before-read"}'] += 1
        before[f"{site['kind']}:{site['reason']}"] += 1
        bodies.add(call)
        lines.append((f'{va:#x}', raw.hex(), form, kind, plan.op, int(plan.reverse), int(plan.pop), plan.dst,
                      '-' if plan.width else plan.src, plan.fip_op, plan.calc_op,
                      '-' if plan.convert_op is None else plan.convert_op,
                      '-' if plan.memory_op is None else plan.memory_op, site['owner'], site['kind'], site['reason']))
check(rows == 1422697 and cursor == len(widths), 'row or selector count')
check(not ledger, 'ledger sites without a listing row')
text = ('va\tbytes\tform\tsource\top\treverse\tpop\tdst\tsrc\tfip_op\tcalc_op\tconvert_op\tmemory_op\t'
        'owner\tw13_kind\tw13_reason\n' + ''.join('\t'.join(map(str, s)) + '\n' for s in lines)).encode('ascii')
(HERE / 'sites.tsv').write_bytes(text)
receipt = {
    'inputs': {p.relative_to(ROOT).as_posix(): sha for p, sha in PINS.items()}, 'instructions': rows,
    'matcher': hashlib.sha256((HERE / 'fp_arithmetic.py').read_bytes()).hexdigest(),
    'sites_sha256': hashlib.sha256(text).hexdigest(), 'accepted': len(lines), 'refused': 0,
    'forms': dict(sorted(forms.items())), 'encodings': dict(sorted(classes.items())),
    'graphs': dict(sorted(orders.items())), 'distinct_calls': len(bodies),
    'unowned': sum(not s[13] for s in lines), 'owners': len({s[13] for s in lines if s[13]}),
    'w13_dispositions': dict(sorted(before.items())),
    'scope': 'static match only; no instruction executed; no success claimed for owners',
}
(HERE / 'receipt.json').write_text(json.dumps(receipt, indent=2) + '\n', encoding='ascii', newline='\n')
print(json.dumps({k: receipt[k] for k in list(receipt)[1:]}, indent=1))
