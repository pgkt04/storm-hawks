"""Static W14 x87 comparison audit; run from the repo root with python -I -B."""
from collections import Counter
import csv
import gzip
from hashlib import file_digest
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), 'tools/lift/whole', 'tools/lift/integer']
import fp_compare
from emit import BASE, IMAGE, Refuse, bounds, require


EXPORT = Path('runs/sho-methods-913311e/approved/export')
FILES = {
    'image': (Path('Storm Hawks Sky Race/dev/game/sho.exe'), IMAGE),
    'owners': (EXPORT / 'functions.tsv', 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'),
    'listing': (EXPORT / 'indexed/sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'selectors': (EXPORT / 'indexed/sho.text.jsonl.gz.widths', 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'),
    'ledger': (Path('runs/sho-crt-edges-913311e/generated/sites.tsv'), '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a'),
}
FAMILY = {'FCOM', 'FCOMP', 'FCOMPP', 'FUCOM', 'FUCOMP', 'FUCOMPP', 'FCOMI', 'FCOMIP', 'FUCOMI', 'FUCOMIP'}


def sha(path):
    with path.open('rb') as stream:
        return file_digest(stream, 'sha256').hexdigest()


def corruptions(row, raw, widths):
    """Independent single-defect controls on actual graph and byte shapes, never their values."""
    va, size, form, ops = row
    # Pop suffix, mnemonic, FIP, operation order, typed inputs and sidecar evidence are all essential.
    yield 'bad-opcode', row, b'\x90' + raw[1:], widths
    yield 'changed-rm', row, bytes((raw[0], raw[1] ^ 1)) + raw[2:], widths
    yield 'changed-size', [va, size + 1, form, ops], raw, widths
    yield 'changed-form', [va, size, 'FCOMP' if form != 'FCOMP' else 'FCOM', ops], raw, widths
    yield 'extra-selector', row, raw, widths + b'\x04'
    if widths:
        yield 'lost-selector', row, raw, b''
        yield 'wrong-selector', row, raw, b'\x08'
    yield 'lost-first', [va, size, form, ops[1:]], raw, widths
    yield 'lost-last', [va, size, form, ops[:-1]], raw, widths
    yield 'extra-effect', [va, size, form, ops + ops[-1:]], raw, widths
    for i, (opcode, out, inputs) in enumerate(ops):
        yield 'operation', [va, size, form, ops[:i] + [['OTHER', out, inputs]] + ops[i+1:]], raw, widths
        if opcode in ('FLOAT_LESS', 'FLOAT_EQUAL') and inputs[0] != inputs[1]:
            bad = [opcode, out, inputs[::-1]]
            yield 'reversed-operands', [va, size, form, ops[:i] + [bad] + ops[i+1:]], raw, widths
        if opcode in ('FLOAT_NAN', 'FLOAT2FLOAT', 'LOAD'):
            bad = [opcode, [*out[:2], 2], inputs]
            yield 'wrong-temporary-width', [va, size, form, ops[:i] + [bad] + ops[i+1:]], raw, widths


def audit():
    hashes = {}
    for key, (path, expected) in FILES.items():
        hashes[key] = sha(path)
        require(hashes[key] == expected, f'wrong {key}')
    image = FILES['image'][0].read_bytes()
    selectors = FILES['selectors'][0].read_bytes()
    ledger = {}
    with FILES['ledger'][0].open(encoding='ascii') as sites:
        for line in sites:
            if '\tFCOM' not in line and '\tFUCOM' not in line:
                continue
            va, size, n, owner, form, kind, target, reason = line.rstrip('\n').split('\t')
            require(form in FAMILY and kind == 'stop' and not target and reason == 'instruction:' + form,
                    f'unexpected W14 site {va}')
            pc = int(va, 16)
            require(pc not in ledger, 'duplicate W14 comparison')
            ledger[pc] = int(size), form, int(n), owner
    owners = {int(item[3], 16) for item in ledger.values() if item[3]}
    with FILES['owners'][0].open(encoding='ascii') as table:
        ranges = {int(r['entry_va'], 16): bounds(r) for r in csv.DictReader(table, delimiter='\t')
                  if int(r['entry_va'], 16) in owners}
    require(owners == ranges.keys(), 'missing comparison owner')
    forms, sources, lanes, pops, controls = (Counter() for _ in range(5))
    cursor = orphans = operations = flag_sites = absent_fip = 0
    evidence = []
    with gzip.open(FILES['listing'][0]) as listing:
        for line in listing:
            start = cursor
            cursor += line.count(b'["space",')
            if b'"FCOM' not in line and b'"FUCOM' not in line:
                continue
            row = json.loads(line)
            va, size, form, ops = row
            size0, form0, n0, owner = ledger.pop(va)
            require((size, form, len(ops)) == (size0, form0, n0), f'listing disagreement {va:#x}')
            if owner:
                require(any(lo <= va and va + size <= hi for lo, hi in ranges[int(owner, 16)]), 'outside owner')
            else:
                orphans += 1
            raw = image[va - BASE:va - BASE + size]
            widths = selectors[start:cursor]
            plan = fp_compare.decode(row, raw, widths)
            fp_compare.lower(row, raw, widths)
            for label, bad, data, sidecar in corruptions(row, raw, widths):
                try:
                    fp_compare.decode(bad, data, sidecar)
                except Refuse:
                    controls[label] += 1
                else:
                    raise AssertionError(f'accepted {label} at {va:#x}')
            source = 'register'
            if plan.width:
                source = ('absolute' if plan.src.absolute else 'indirect') + f'-m{plan.width * 8}'
            else:
                lanes[plan.src] += 1
            forms[form] += 1
            pops[plan.pops] += 1
            sources[source] += 1
            absent_fip += plan.fip_op is None
            flag_sites += plan.flags
            operations += len(ops)
            evidence.append((hex(va), owner, form, raw.hex(), len(ops), start, widths.hex(), source,
                             plan.src if not plan.width else None, plan.pops, plan.fip_op, plan.calc_op,
                             plan.convert_op, plan.memory_op))
    require(not ledger and cursor == len(selectors), 'incomplete W14 or selector coverage')
    require(forms.keys() == fp_compare.FORMS, 'unwitnessed form')
    with (HERE / 'sites.tsv').open('w', encoding='ascii', newline='') as stream:
        rows = csv.writer(stream, delimiter='\t', lineterminator='\n')
        rows.writerow('va owner mnemonic raw ops selector_offset widths source pre_st pops fip calc convert memory'.split())
        rows.writerows(evidence)
    result = dict(static_only=True, inputs=hashes, sites_sha256=sha(HERE / 'sites.tsv'),
                  forms=forms, unwitnessed=sorted(FAMILY - forms.keys()), sources=sources, pre_st=lanes,
                  pops=pops, fip_omitted=absent_fip, integer_flags=flag_sites, x87_cc=len(evidence) - flag_sites,
                  sites=len(evidence), owners=len(owners), unowned=orphans, operations=operations,
                  listing_selector_count=cursor, rejected=controls, negative_controls=sum(controls.values()))
    text = json.dumps(result, sort_keys=True, indent=2)
    (HERE / 'receipt.json').write_text(text + '\n', encoding='ascii', newline='\n')
    print(text)


if __name__ == '__main__':
    audit()
