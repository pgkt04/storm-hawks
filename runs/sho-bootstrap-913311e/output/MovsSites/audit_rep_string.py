"""Read-only W6/W9 REP MOVS/STOS census; optionally check newly generated source/metadata. No guest execution."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
from hashlib import file_digest
import json
from pathlib import Path
import sys

ROOT = Path.cwd()
sys.path[:0] = [str(Path(__file__).resolve().parent), str(ROOT / 'tools/lift'),
                str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
from audit_whole import inventory
from emit import BASE, Refuse
import rep_string

W6 = ROOT / 'runs/sho-init-913311e'
LISTING = W6 / 'export/indexed/sho.text.jsonl.gz'
FILES = {
    'image': (ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe',
              '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'listing': (LISTING, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'widths': (Path(str(LISTING)+'.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'),
    'owners': (W6 / 'export/functions.tsv', 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'),
    'w6sites': (W6 / 'generated/sites.tsv', 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20'),
    'w9sites': (ROOT / 'runs/sho-precision-913311e/generated/sites.tsv',
                '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd'),
}


def interesting(line):
    return b'.REP' in line and (b'MOVS' in line or b'STOS' in line)


def candidate(name):
    return name.startswith(('MOVS', 'STOS')) and '.REP' in name


def site_rows(path):
    result = {}
    following = None
    with path.open('rb') as f:
        if f.readline().strip() != b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason':
            raise ValueError(f'wrong site schema in {path}')
        for line in f:
            if following is None and not interesting(line):
                continue
            pc, n, ops, owner, name, kind, target, why = line.decode('ascii').rstrip('\r\n').split('\t')
            if following is not None and (pc, owner) != following:
                raise ValueError(f'non-contiguous REP exit in {path}: {following}')
            following = None
            if not candidate(name):
                continue
            if int(pc, 16) in result:
                raise ValueError(f'duplicate {pc} in {path}')
            result[int(pc, 16)] = (int(n), int(ops), owner, name, kind, target, why)
            following = hex(int(pc, 16)+int(n)), owner
        if following:
            raise ValueError(f'no REP exit in {path}: {following}')
    return result


# Independent check of the emitted statement (not a call to the code's emitter).
EFFECT = {'MOVSB.REP': b'move_string<1>', 'MOVSD.REP': b'move_string<4>',
          'STOSW.REP': b'store_string<2>', 'STOSD.REP': b'store_string<4>'}


def check_generated(path, approved):
    rows = site_rows(path / 'sites.tsv')
    if rows != approved:
        bad = next(pc for pc in sorted(rows.keys() | approved.keys()) if rows.get(pc) != approved.get(pc))
        raise ValueError(f'generated REP metadata mismatch: {bad:#x}')
    # Only inspect the active case/marker/statement for each witnessed REP PC.
    by_band = defaultdict(dict)
    for pc, (n, ops, owner, name, _, _, _) in approved.items():
        address = hex(pc).encode('ascii')
        marker = b'// guest %s size=%d ops=%d kind=branch' % (address, n, ops)
        stmt = b'return branch(%s,%s,0x%x,%s(m,%s));' % (
            (owner or '0x0').encode('ascii'), address, pc+n, EFFECT[name], address)
        by_band[pc & ~0xffff][b'case '+address+b':'] = marker, stmt
    for band, expected in by_band.items():
        filename = path / f'bands/{band:08x}.cpp'
        seen = set()
        with filename.open('rb') as f:
            for line in f:
                label = line.rstrip(b'\r\n')
                if label not in expected:
                    continue
                if label in seen or (next(f, b'').rstrip(b'\r\n'), next(f, b'').rstrip(b'\r\n')) != expected[label]:
                    raise ValueError(f'wrong/duplicate REP source in {filename}: {label!r}')
                seen.add(label)
        if seen != expected.keys():
            raise ValueError(f'missing REP case in {filename}')


def run(generated=None):
    for p, pin in FILES.values():
        with p.open('rb') as f:
            if file_digest(f, 'sha256').hexdigest() != pin:
                raise ValueError(f'wrong evidence: {p}')
    controls = site_rows(FILES['w6sites'][0])
    if controls != site_rows(FILES['w9sites'][0]):
        raise ValueError('W6 and W9 REP controls differ')
    _, spans = inventory(FILES['owners'][0]); starts = [lo for lo, _, _ in spans]

    def owner(pc):
        i = bisect_right(starts, pc) - 1
        return hex(spans[i][2]) if i >= 0 and pc < spans[i][1] else ''

    image = FILES['image'][0].read_bytes()
    side = FILES['widths'][0].read_bytes()
    w = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
    w.writerow(('pc', 'resume', 'owner', 'form', 'bytes', 'ops', 'selector_widths', 'recognition'))
    approved, rejected, counts, owners = {}, Counter(), defaultdict(Counter), set()
    cursor = 0
    with gzip.open(LISTING, 'rb') as f:
        for line in f:
            first = cursor
            cursor += line.count(b'["space",')
            if not interesting(line):
                continue
            row = json.loads(line); pc, size, name, ops = row
            if not candidate(name):
                continue
            claimed = owner(pc)
            base = (size, len(ops), claimed, name)
            if (controls.pop(pc, None) != (*base, 'stop', hex(pc), 'instruction:'+name) or
                    owner(pc+size-1) != claimed or owner(pc+size) != claimed):
                raise ValueError(f'ownership, identity, prior denial or target mismatch at {pc:#x}')
            raw = image[pc-BASE:pc-BASE+size]
            widths = side[first:cursor]
            try:
                rep_string.check(row, raw, widths)
            except Refuse as exc:
                decision = 'refused:'+str(exc)
                rejected[decision] += 1
            else:
                decision = 'exact'
                approved[pc] = (*base, 'branch', hex(pc), '')
                counts[name]['owned' if claimed else 'orphan'] += 1
                if claimed:
                    owners.add(claimed)
            w.writerow((hex(pc), hex(pc+size), claimed, name, raw.hex(), len(ops), widths.hex(), decision))
    if cursor != len(side) or controls:
        raise ValueError('listing did not consume every selector and claimed REP site')
    if generated is not None:
        if rejected:
            raise ValueError('new refusal needs review before generated comparison')
        check_generated(generated, approved)
    print(json.dumps(dict(evidence={k:sha for k,(_,sha) in FILES.items()}, selector_count=cursor,
                          counts=counts, exact=len(approved), distinct_nonzero_owners=len(owners),
                          refused=rejected, generated_source_checked=str(generated) if generated else None),
                     indent=2, sort_keys=True), file=sys.stderr)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--generated', type=Path, help='optionally require matching W11 sites and per-site C++ statements')
    run(parser.parse_args().generated)
