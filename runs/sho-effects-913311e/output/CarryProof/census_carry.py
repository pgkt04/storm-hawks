"""Read-only W6/W9 evidence join. Run from checkout root; --write saves this module's receipt."""
import argparse
from collections import Counter
import gzip
import hashlib
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
ROOT = Path.cwd()
sys.path[:0] = [str(HERE), str(ROOT / 'tools/lift/integer')]
import carry_shapes
from emit import BASE, IMAGE, Refuse, require

W6 = ROOT / 'runs/sho-init-913311e'
W9 = ROOT / 'runs/sho-precision-913311e'
LISTING = W6 / 'export/indexed/sho.text.jsonl.gz'
IMAGE_PATH = ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    IMAGE_PATH: IMAGE,
    LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LISTING.with_suffix('.gz.widths'): 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W6 / 'generated/sites.tsv': 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
    W9 / 'generated/sites.tsv': '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd',
}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def sites(path, native=False):
    rows = {}
    with path.open('rb') as stream:
        require(stream.readline().rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'sites schema')
        for line in stream:
            if b'\tADC\t' not in line and b'\tSBB\t' not in line:
                continue
            va, size, count, owner, form, kind, target, reason = line.decode('ascii').rstrip('\r\n').split('\t')
            pc = int(va, 16)
            expected = ('native', '', '') if native else ('stop', '', 'instruction:' + form)
            require(pc not in rows and (kind, target, reason) == expected, f'{path}: unexpected site {va}')
            rows[pc] = (int(size), int(count), owner, form)
    return rows


def census(compare=None):
    for path, pin in PINS.items():
        with path.open('rb') as stream:
            require(hashlib.file_digest(stream, 'sha256').hexdigest() == pin, f'changed evidence: {path}')
    prior = sites(W6 / 'generated/sites.tsv')
    require(prior == sites(W9 / 'generated/sites.tsv'), 'different W6/W9 controls')
    if compare is not None:
        require(prior == sites(compare, native=True), 'generated carry site set changed')
    image = IMAGE_PATH.read_bytes()
    widths = LISTING.with_suffix('.gz.widths').read_bytes()
    forms, kinds, selectors, templates, owners = Counter(), Counter(), Counter(), set(), Counter()
    ops_total = cursor = 0
    witness = None
    report = ['va\towner\tform\topcode\toperands\tsize\tops\twidths_offset\tselectors\traw_record_sha256\tstatements_sha256']
    with gzip.open(LISTING, 'rb') as stream:
        for line in stream:
            start = cursor
            cursor += line.count(b'["space",')
            if b'"SBB"' not in line and b'"ADC"' not in line:
                continue
            row = json.loads(line)
            pc, size, form, ops = row
            require(pc in prior, f'new or duplicate carry at {pc:#x}')
            old_size, old_count, owner, old_form = prior.pop(pc)
            require((size, len(ops), form) == (old_size, old_count, old_form), f'different shape at {pc:#x}')
            sidecar = widths[start:cursor]
            try:
                statements = carry_shapes.lower(row, image, sidecar)
            except Refuse as exc:
                raise RuntimeError(f'not lowered at {pc:#x}: {exc}') from exc
            raw = image[pc - BASE:pc - BASE + size]
            # Describe operands independently from the first-stage flag inputs, not the decoder.
            args = next(ins for code, out, ins in ops if out == ['register', 512, 1]
                        and code in ('INT_LESS', 'INT_CARRY'))
            kind = ','.join(space + str(n * 8) for space, _, n in args)
            forms[form] += 1
            kinds[f'{form} {raw[0]:02x} {kind}'] += 1
            selectors[len(sidecar)] += 1
            owners[owner] += 1
            ops_total += len(ops)
            template = digest('\n'.join(statements).encode('ascii'))
            templates.add(template)
            report.append(f'{pc:#x}\t{owner}\t{form}\t{raw[0]:02x}\t{kind}\t{size}\t{len(ops)}\t{start}\t'
                          f'{len(sidecar)}\t{digest(line)}\t{template}')
            if pc == 0x694c97:
                require(owner == '0x694c8c' and raw == b'\x1b\xc0' and not sidecar and len(ops) == 15
                        and statements == ['carry_reg<Carry::subtract,4>(s,0,s.reg(0,4));', 's.retire();'],
                        'startup SBB mismatch')
                witness = dict(pc=hex(pc), owner=owner, encoding=raw.hex(), ops=len(ops), statements=statements)
    require(not prior and cursor == len(widths) and witness is not None, 'incomplete census')
    ledger = ('\n'.join(report) + '\n').encode('ascii')
    receipt = dict(evidence={p.relative_to(ROOT).as_posix(): sha for p, sha in PINS.items()},
                   forms=forms, prior_stops=sum(forms.values()), raw_ops=ops_total, owners=len(owners.keys() - {''}),
                   orphan_sites=owners[''], distinct_statement_lists=len(templates), templates=kinds,
                   selector_counts=selectors, selector_bytes=sum(k * n for k, n in selectors.items()),
                   witness=witness, sites_sha256=digest(ledger),
                   generated_native_sites_checked=compare is not None)
    return ledger, json.dumps(receipt, sort_keys=True, indent=2) + '\n'


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--compare', type=Path, help='also require exactly these sites to be native in the new sites.tsv')
    cli.add_argument('--write', action='store_true')
    args = cli.parse_args()
    rows, text = census(args.compare)
    if args.write:
        (HERE / 'sites.tsv').write_bytes(rows)
        (HERE / 'receipt.json').write_bytes(text.encode('ascii'))
    print(text, end='')
