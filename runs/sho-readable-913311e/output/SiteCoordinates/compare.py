"""Compare the two independent preflight receipts with literal source positions."""
from bisect import bisect_right
from hashlib import sha256
from pathlib import Path
import argparse
import json


def require(ok, message):
    if not ok:
        raise ValueError(message)


def pinned(path, target):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == target, str(path))
    return data


def literal(pc):
    return hex(pc).encode()


def compare(root, own, peer):
    report = json.loads((own/'pre.json').read_bytes())
    for mine, theirs, key in [('targets.tsv', 'targets.tsv', 'targets_sha256'), ('band-digests.tsv', 'bands.sha256', 'ledger_sha256')]:
        require(pinned(own/mine, report[key]) == (peer/theirs).read_bytes(), key)
    base = root/'runs/sho-machine-fields-913311e/generated'
    catalog = json.loads(pinned(base/'generated.json', 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'))
    spans = []
    for row in pinned(base/'functions.tsv', catalog['files']['functions.tsv']).splitlines()[1:]:
        cols = row.split(b'\t')
        for extent in cols[5].split(b';'):
            lo, hi = (int(v, 16) for v in extent.split(b'-'))
            spans.append((lo, hi+1, int(cols[0], 16)))
    spans.sort()
    starts = [lo for lo, hi, owner in spans]
    layers = pinned(own/'layers.tsv', report['layers_sha256']).splitlines()[1:]
    overlaps = {}
    for row in layers:
        pc, status, *positions = row.split(b'\t')
        sources = {name:line for name,line in zip((b'active', b'methods', b'helpers', b'mixed'), positions) if line}
        if len(sources) > 1:
            overlaps[pc] = (b'unowned-exact' if status == b'unowned' else status, sources)
    # Reconstruct physical groups from source, independent of peer row boundaries.
    blocks = (peer/'blocks.tsv').read_bytes().splitlines()[1:]
    group_no = 0
    source_pairs = {}
    switches = {}
    for band in sorted(report['bands']):
        rel = 'bands/' + band + '.cpp'
        src = pinned(base/rel, catalog['files'][rel])
        lines = src.splitlines()
        heads = [i for i, s in enumerate(lines) if s.startswith(b'Transfer ')]
        for i in heads:
            symbol = lines[i].split(b'(')[0][9:]
            start = int(symbol.split(b'_')[1], 16)
            lo, hi, owner = spans[bisect_right(starts, start) - 1]
            owner_fields = [literal(owner),literal(lo),literal(hi)] if lo <= start < hi else [b'']*3
            j = i + 2
            stops = 0
            while lines[j].startswith(b'case '):
                pc = lines[j][5:-1]
                if pc in overlaps:
                    source_pairs[pc, b'active'] = (str(j+1).encode(), lines[j+1].split(b'kind=')[1], lines[j+2])
                if lines[j+1].endswith(b'kind=switch'):
                    switches[pc.decode()] = [band, j+1]
                stops += lines[j+2].startswith(b'return stop(')
                j += 3
            end = int(lines[j-3][5:-1], 16) + int(lines[j-2].split()[3][5:])
            coords = (i+3, j-2, (j-i-2)//3, stops)
            proof = [symbol, literal(start), literal(end), *owner_fields, ('generated/' + rel).encode(), *(str(v).encode() for v in coords)]
            require(blocks[group_no].split(b'\t') == proof, symbol)
            group_no += 1
    require(len(blocks) == group_no, 'extra block')
    for name, folder, expected in [(b'methods', 'detached-methods', '416da58062838a59720ebb1438dcd727e1251e9a4e5e0666b8fd4640c44e5cb6'), (b'mixed', 'mixed-tails', '6dff0a00ab08330530465851603b578343fbfa9c7440f1e27e1e9840278634fa')]:
        src = pinned(root/'runs'/('sho-'+folder+'-913311e')/'sources/review.cpp', expected).splitlines()
        for i, line in enumerate(src):
            if line.startswith(b'case ') and line[5:-1] in overlaps:
                source_pairs[line[5:-1], name] = (str(i+1).encode(), src[i+1].split(b'kind=')[1], src[i+2])
    pairs = (peer/'overlap-pairs.tsv').read_bytes().splitlines()[1:]
    for row in pairs:
        pc, status, left, first, lk, right, second, rk, equal = row.split(b'\t')
        require(overlaps.pop(pc) == (status, {left:first,right:second}), pc)
        a = source_pairs.pop((pc,left))
        b = source_pairs.pop((pc,right))
        require(a[:2] == (first,lk) and b[:2] == (second,rk) and (a[2] == b[2]) and equal == b'1', pc)
    require(not overlaps and not source_pairs, 'missing pair')
    return dict(bands=len(report['bands']), blocks=group_no, pairs=len(pairs), targets=sum(report['targets'].values()), switches=switches, result='OK')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, required=True)
    p.add_argument('--output', type=Path, default=Path(__file__).resolve().parent.parent)
    a = p.parse_args()
    print(json.dumps(compare(a.root, a.output/'SiteCoordinates', a.output/'SymbolOrders'), indent=2, sort_keys=True))
