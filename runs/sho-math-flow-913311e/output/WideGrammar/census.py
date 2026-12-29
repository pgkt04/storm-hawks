"""W19 static evidence: no client execution, generated code evaluation or sample arithmetic."""
import argparse
from bisect import bisect_left
from collections import Counter
import csv
import gzip
import hashlib
import json
from pathlib import Path
import sys


PINS = {
    'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'runs/sho-shutdown-913311e/export/functions.tsv': '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    'runs/sho-shutdown-913311e/export/indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'runs/sho-shutdown-913311e/export/indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'runs/sho-lifetime-913311e/generated/sites.tsv': '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806',
}


def need(condition, message):
    if not condition:
        raise ValueError(message)


def scan(repo, inventory):
    sys.path[:0] = [str(Path(__file__).resolve().parent), str(repo / 'tools/lift/whole'), str(repo / 'tools/lift/integer')]
    import wide_shapes
    from emit import BASE

    for name, pin in PINS.items():
        with (repo / name).open('rb') as stream:
            need(hashlib.file_digest(stream, 'sha256').hexdigest() == pin, f'changed evidence: {name}')
    image_path, functions, listing, sidecar, stops = (repo / name for name in PINS)
    image = image_path.read_bytes()
    widths = sidecar.read_bytes()

    sites = {}
    with stops.open('rb') as stream:
        for line in stream:
            if not (b'\tMUL\t' in line or b'\tDIV\t' in line or b'\tIDIV\t' in line):
                continue
            va, size, count, owner, form, kind, target, reason = line.rstrip(b'\r\n').decode('ascii').split('\t')
            pc = int(va, 16)
            need(form in wide_shapes.FORMS and kind == 'stop' and not target and reason == 'instruction:' + form,
                 f'not a W18 explicit wide stop: {va}')
            need(pc not in sites, f'duplicate W18 site: {va}')
            sites[pc] = (int(size), int(count), int(owner, 16) if owner else None, form)

    # Join separately to the authoritative W17 inclusive owner intervals, including orphans.
    owners = {}
    ordered = sorted(sites)
    with functions.open(encoding='ascii', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            for item in row['inclusive_ranges'].split(';'):
                lo, hi = (int(bound, 16) for bound in item.split('-'))
                start, end = bisect_left(ordered, lo), bisect_left(ordered, hi + 1)
                for i in range(start, end):
                    va = ordered[i]
                    need(va not in owners and va + sites[va][0] - 1 <= hi, f'overlap/straddling: {va:x}')
                    owners[va] = int(row['entry_va'], 16)
    need(all(owners.get(va) == record[2] for va, record in sites.items()), 'W17/W18 owner mismatch')

    records = []
    shapes = {form: Counter() for form in sorted(wide_shapes.FORMS)}
    aliases = {form: Counter() for form in sorted(wide_shapes.FORMS)}
    cursor = 0
    focus = None
    with gzip.open(listing, 'rb') as stream:
        for line in stream:
            end = cursor + line.count(b'["space",')
            if b',"MUL",' in line or b',"DIV",' in line or b',"IDIV",' in line:
                row = json.loads(line)
                va, size, form, ops = row
                owner = owners.get(va)
                need(sites.get(va) == (size, len(ops), owner, form), f'W17/W18 join mismatch: {va:x}')
                raw, selectors = image[va-BASE:va-BASE+size], widths[cursor:end]
                source = wide_shapes.decode(row, raw, selectors)
                if source.disp is None:
                    shape = 'reg'
                    alias = {0: 'eax', 8: 'edx'}.get(source.reg, 'distinct')
                elif source.reg is None:
                    shape, alias = 'absolute', '-'
                else:
                    shape = 'esp-sib24+disp8' if source.reg == 16 else ('base+disp8' if size == 3 else 'base+disp32')
                    alias = {0: 'ea-base-eax', 8: 'ea-base-edx'}.get(source.reg, 'ea-base-distinct')
                shapes[form][shape] += 1
                aliases[form][alias] += 1
                owner_text = hex(owner) if owner is not None else '-'
                record = (hex(va), owner_text, form, shape, alias, raw.hex(), selectors.hex() or '-', str(len(ops)),
                          hashlib.sha256(line).hexdigest())
                records.append(record)
                if va == 0x7b24a6:
                    focus = record
            cursor = end
    need(cursor == len(widths), 'selector sidecar extent')
    need([int(rec[0], 16) for rec in records] == ordered, 'wide site set/order mismatch')
    need(focus is not None and focus[1:8] == ('0x7b2480','DIV','reg','distinct','f7f1','-','9'), 'focus mismatch')
    columns = ('va', 'owner', 'form', 'shape', 'alias', 'encoding', 'selector_widths', 'ops', 'listing_line_sha256')
    tsv = ('\n'.join('\t'.join(row) for row in [columns, *records]) + '\n').encode('ascii')
    if inventory is not None:
        inventory.write_bytes(tsv)
    return {'inputs': PINS, 'scope': 'structural only; no execution or authorization', 'matched': len(records),
            'owned': len(owners), 'orphan': len(records) - len(owners), 'distinct_owners': len(set(owners.values())),
            'orphan_by_form': Counter(form for _, _, owner, form in sites.values() if owner is None),
            'forms': {form: sum(counter.values()) for form, counter in shapes.items()},
            'addressing': shapes, 'source_aliases': aliases, 'focus': dict(zip(columns, focus)),
            'inventory_sha256': hashlib.sha256(tsv).hexdigest(), 'selector_sidecar_bytes': cursor}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('repo', type=Path)
    cli.add_argument('--inventory', type=Path, help='optional structural TSV; not a grant manifest')
    args = cli.parse_args()
    print(json.dumps(scan(args.repo.resolve(), args.inventory), sort_keys=True, indent=2))
