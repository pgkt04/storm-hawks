"""Standalone W42 transport check. No decoder, interpreter, generator, or writes to the checkout."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
import importlib.util
import json
from pathlib import Path


HERE = Path(__file__).resolve().parent
SRC = HERE / 'tools/lift/gap_packets.py'
RUN = Path('runs/sho-gap-methods-913311e')
EXE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'index': '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
    'seeds': '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f',
    'packets': '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
}
HEADER = b'entry\tranges\n'


def require(ok, message):
    if not ok:
        raise ValueError(message)


def sha(data):
    return sha256(data).hexdigest()


def check(root, write_rosters):
    spec = importlib.util.spec_from_file_location('gap_packets', SRC)
    gateway = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(gateway)
    run = root / RUN
    image = (root / EXE).read_bytes()
    index = (run / 'trial/index.json').read_bytes()
    cells = (run / 'seeds.tsv').read_bytes()
    for name, blob in [('image', image), ('index', index), ('seeds', cells)]:
        require(sha(blob) == PINS[name], name)
    idx = json.loads(index)
    limits = {}
    origins = set()
    for line in cells.splitlines()[1:]:
        entry, limit, start, end, addresses = line.split(b'\t')
        owner = int(entry, 16)
        limits[owner] = int(limit, 16)
        for addr in addresses.split(b','):
            at = int(addr, 16)
            require(at not in origins and image[at-0x400000:at-0x400000+4] == owner.to_bytes(4, 'little'), 'PE origin')
            origins.add(at)

    digest = sha256()
    components = defaultdict(list)
    counts = Counter()
    held_counts = Counter()
    with (run / 'trial/packets.jsonl').open('rb') as f:
        for wire in f:
            digest.update(wire)
            owner, (pc, size, label, ops), widths, raw = json.loads(wire)
            body = components[owner]
            require(image[pc-0x400000:pc-0x400000+size] == bytes.fromhex(raw), 'PE text')
            if body and body[-1][1] == pc:
                body[-1][1] += size
            else:
                body.append([pc, pc + size])
            tally = {'rows': 1, 'bytes': size, 'operations': len(ops), 'selectors': len(widths)//2}
            counts.update(tally)
            if not idx['bodies'][hex(owner)]['contained']:
                held_counts.update(tally)
    require(digest.hexdigest() == PINS['packets'], 'wire seal')
    require(set(limits) == set(components) == {int(k, 16) for k in idx['bodies']}, 'missing owner')
    lines = {}
    held = [b'entry\treason\n']
    for owner, ranges in sorted(components.items()):
        summary = idx['bodies'][hex(owner)]
        all_inside = all(owner <= start < stop <= limits[owner] for start, stop in summary['ranges'])
        if ranges == summary['ranges'] and all_inside and summary['contained'] is True and summary['complete'] is True:
            text = b';'.join(b'%08x-%08x' % (a, b-1) for a,b in ranges)
            lines[owner] = hex(owner).encode() + b'\t' + text + b'\n'
        else:
            held.append(hex(owner).encode() + b'\tincomplete-or-outside-seed-window\n')
    raw = HEADER + b''.join(lines.values())
    require(len(lines) == 124 and len(held) == 2 and 0x721040 not in lines, 'unexpected trial/hold census')
    admitted = gateway.load(run, raw, sha(raw), image)
    # Compare against the literal nested listing bytes on the signed wire, NOT
    # against a second serialization that shares normalization with production.
    it = iter(admitted)
    list_digest = sha256()
    width_digest = sha256()
    with (run / 'trial/packets.jsonl').open('rb') as f:
        for wire in f:
            owner, (pc, _, _, _), widths, packed = json.loads(wire)
            if owner not in lines:
                continue
            prefix = b'[%d,' % owner
            suffix = b',"%b","%b"]\n' % (widths.encode('ascii'), packed.encode('ascii'))
            require(wire.startswith(prefix) and wire.endswith(suffix), 'wire boundary')
            row = wire[len(prefix):-len(suffix)] + b'\n'
            sidecar = bytes.fromhex(widths)
            require(next(it) == (pc, row, sidecar), 'normalized listing line/selector drift')
            list_digest.update(row)
            width_digest.update(sidecar)
    require(next(it, None) is None, 'extra rows')
    require(not gateway.load(run, HEADER, sha(HEADER), image), 'header-only')
    # Exercise an owner with a detached component; focus is a filter, not a grant.
    focus = next(k for k in lines if len(components[k]) > 1)
    first = next(iter(lines))
    partial = HEADER + lines[first] + lines[focus]
    narrow = gateway.load(run, partial, sha(partial), image, focus=focus)
    require(narrow == tuple(r for r in admitted if focus <= r[0] < limits[focus]), 'ordered subset/focus')
    require(not gateway.load(run, partial, sha(partial), image, focus=0x721040), 'focus granted absent entry')
    summary = {'eligible': len(lines), 'held': len(held)-1, 'cells': len(origins), 'totals': dict(counts),
               'held_totals': dict(held_counts), 'output_rows': len(admitted), 'proposal': sha(raw),
               'normalized_lines': list_digest.hexdigest(), 'normalized_selectors': width_digest.hexdigest(),
               'focused_owner': hex(focus), 'focused_rows': len(narrow), 'module': sha(SRC.read_bytes())}
    if write_rosters:
        (HERE / 'proposed.tsv').write_bytes(raw)
        (HERE / 'held.tsv').write_bytes(b''.join(held))
    print(json.dumps(summary, indent=2, sort_keys=True))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--write-rosters', action='store_true')
    args = parser.parse_args()
    check(args.root, args.write_rosters)
