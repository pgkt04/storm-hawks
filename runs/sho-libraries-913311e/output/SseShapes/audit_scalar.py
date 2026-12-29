"""Private static W6 census. Run from the repo root; no translated code is executed."""
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
from pathlib import Path
import sys

ROOT = Path.cwd()
W6 = ROOT / 'runs/sho-init-913311e'
sys.path[:0] = [str(Path(__file__).resolve().parent), str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
import scalar_shape
from emit import BASE, Refuse


PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'listing': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'sites': 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
    'functions': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
}
TARGET = (b'ADDSS', b'SUBSS', b'MULSS')


def main():
    listing = W6 / 'export/indexed/sho.text.jsonl.gz'
    files = dict(image=ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe', listing=listing,
                 widths=listing.with_suffix('.gz.widths'), sites=W6 / 'generated/sites.tsv',
                 functions=W6 / 'export/functions.tsv')
    for key, path in files.items():
        with path.open('rb') as f:
            if hashlib.file_digest(f, 'sha256').hexdigest() != PINS[key]:
                raise ValueError(f'wrong W6 input: {key}')
    widths, image = files['widths'].read_bytes(), files['image'].read_bytes()
    with files['functions'].open(encoding='utf-8') as src:
        entries = {int(r['entry_va'], 16) for r in csv.DictReader(src, delimiter='\t')}
    stops = {}
    with files['sites'].open('rb') as src:
        for line in src:
            if not any(token in line for token in TARGET):
                continue
            pc, size, n, owner, form, kind, target, reason = line.decode('ascii').rstrip('\r\n').split('\t')
            if form.encode() not in TARGET:
                continue
            va = int(pc, 16)
            if (va in stops or (kind, target, reason) != ('stop', '', 'instruction:' + form)
                    or owner and int(owner, 16) not in entries):
                raise ValueError(f'unexpected W6 disposition at {pc}')
            stops[va] = (int(size), int(n), owner, form)
    writer = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
    writer.writerow(('va', 'owner', 'mnemonic', 'bytes', 'ops', 'selector_widths', 'decision', 'lowering'))
    counts, refused, owners = defaultdict(Counter), Counter(), set()
    cursor = 0
    with gzip.open(listing) as src:
        for line in src:
            start = cursor
            cursor += line.count(b'["space",')
            if not any(token in line for token in TARGET):
                continue
            record = json.loads(line)
            va, size, form, ops = record
            oldsize, oldops, owner, oldform = stops.pop(va)
            if (size, len(ops), form) != (oldsize, oldops, oldform):
                raise ValueError(f'site mismatch at {va:#x}')
            owners.add(owner)
            data = image[va-BASE:va-BASE+size]
            side = widths[start:cursor]
            try:
                text = ' '.join(scalar_shape.lower(record, image, side))
                mode = 'reg' if data[3] >> 6 == 3 else 'absolute' if not side else 'load'
            except Refuse as exc:
                text, mode = str(exc), 'refused'
                refused[text] += 1
            counts[form][mode] += 1
            writer.writerow((hex(va), owner, form, data.hex(), len(ops), side.hex(), mode, text))
    if cursor != len(widths) or stops:
        raise ValueError('unconsumed selectors or unmatched W6 sites')
    print(json.dumps(dict(pins=PINS, selector_count=cursor, distinct_owners=len(owners - {''}),
                          includes_orphans='' in owners, coverage=counts, refused=refused),
                     indent=2, sort_keys=True), file=sys.stderr)


if __name__ == '__main__':
    main()
