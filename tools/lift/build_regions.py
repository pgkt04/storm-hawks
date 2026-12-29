"""Generate typed, compile-only probes from the audited full-program listing."""
import argparse
import csv
import hashlib
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(1, str(Path(__file__).resolve().parents[1]))
import ghidra_listing
import lift_emit


def update(path, content):
    if path.exists() and path.read_bytes() == content:
        return 0
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(content)
    return 1


def produce(output, raw, registers):
    name, body, _, report, _ = lift_emit.lower(raw, registers)
    probe = (f'#include "{name}.hpp"\n#include "checked_host.hpp"\n'
             f'template pcode::Exit {name}::enter<pcode::CheckedHost>('
             f'{name}::State&, pcode::CheckedHost&, pcode::u32);\n')
    files = {name + '.hpp': body.encode(), 'checked_probe.cpp': probe.encode(),
             'coverage.json': (json.dumps(report, indent=1) + '\n').encode()}
    writes = sum(update(output / f, data) for f, data in files.items())
    return {**report['totals'], 'writes': writes, 'sha256': hashlib.sha256(files[name + '.hpp']).hexdigest()}


def pilot(listing, image, export, registers, output):
    raw = export.read_bytes()
    original = json.loads(raw)
    regions = [(int(r['function_va'], 16), int(r['start'], 16), int(r['end_exclusive'], 16))
               for r in original['units']]
    actual = listing.select(image, regions)
    if original['units'] != actual['units'] or any(original['input'][k] != v for k, v in actual['input'].items()):
        raise ValueError(f'pilot does not match full listing: {export.name}')
    table = registers.read_bytes() if registers else None
    known = json.loads(table) if table else original['registers']
    if {(name, int(where.removeprefix('register:'), 16), width) for name, where, width in known} != {
            (name, int(where, 16), width) for name, where, width in actual['registers']}:
        raise ValueError('pilot register table mismatch')
    return produce(output, raw, table)


def selected(listing, image, inventory, output):
    summary = json.loads((inventory / 'summary.json').read_bytes())
    if summary['listing_sha256'] != listing.index['artifacts'][ghidra_listing.LISTING]:
        raise ValueError('different listing for candidates')
    intervals = []
    with (inventory / 'regions.tsv').open(encoding='ascii') as table:
        for item in csv.DictReader(table, delimiter='\t'):
            if item['class'] in ('call_boundary', 'leaf_candidate'):
                entry = int(item['entry_va'], 16)
                if int(item['fragments']) != 1 or item['blockers'] or int(item['hole_bytes']):
                    raise ValueError(f'inconsistent eligibility at {entry:#x}')
                intervals.append((entry, entry, entry + int(item['body_bytes'])))
    expected = sum(summary['bodies'].get(tag, 0) for tag in ('call_boundary', 'leaf_candidate'))
    if not intervals or len(intervals) != expected:
        raise ValueError('candidate count mismatch')
    data = listing.select(image, sorted(intervals))
    raw = json.dumps(data, separators=(',', ':')).encode() + b'\n'
    result = produce(output, raw, None)
    result['writes'] += update(output / 'units.json', raw)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('wave', type=Path, help='private Wave 2 artifact directory')
    parser.add_argument('--unit', choices=('integer', 'x87', 'selected'))
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    listing = ghidra_listing.Listing(args.wave / 'export/indexed')
    image = (root / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    w0 = root / 'runs/sho-wave0-913311e/output'
    w1 = root / 'runs/sho-wave1-913311e/shared'
    output = args.wave / 'derived/regions'
    results = {}
    for unit, data, registers in (('integer', w1 / 'integer-pilot.json', None),
                                  ('x87', w0 / 'x87-static-pilot.json', w0 / 'x87-registers.json')):
        if not args.unit or args.unit == unit:
            results[unit] = pilot(listing, image, data, registers, output / unit)
    if not args.unit or args.unit == 'selected':
        results['selected'] = selected(listing, image, args.wave / 'derived/inventory', output / 'selected')
    print(json.dumps(results))


if __name__ == '__main__':
    main()
