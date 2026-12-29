"""Independent static wire/PE join for W42. Never executes, translates or interprets a guest record."""
import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from
import sys

HERE = Path(__file__).resolve().parent
RUN = 'runs/sho-gap-methods-913311e'
GAPS = 'runs/sho-backward-methods-913311e/generated/gaps.tsv'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
EXPECTED = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    GAPS: '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
    RUN + '/seeds.tsv': '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f',
    RUN + '/trial/index.json': '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
    RUN + '/trial/packets.jsonl': '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
}
GATEWAY_SHA = '37ba962e9b2b1bd8a70addee22b380e55c35525406c2124c0e73b5478a3e66f1'
HEADER = b'entry\tranges\n'


def need(condition, context):
    if not condition:
        raise ValueError(context)


def digest(data):
    return sha256(data).hexdigest()


def lines(path):
    with path.open('rb') as stream:
        for line in stream:
            need(line.endswith(b'\n') and b'\r' not in line and line.isascii(), str(path))
            yield line[:-1]


def verify_files(root, gateway):
    for path, expected in EXPECTED.items():
        if path == IMAGE:
            continue
        h = sha256()
        with (root / path).open('rb') as stream:
            for chunk in iter(lambda: stream.read(1 << 16), b''):
                h.update(chunk)
        need(h.hexdigest() == expected, path)
    image = (root / IMAGE).read_bytes()
    need(digest(image) == EXPECTED[IMAGE], IMAGE)
    need(gateway.name == 'gap_packets.py' and digest(gateway.read_bytes()) == GATEWAY_SHA,
         'unreviewed gateway source; refusing import')
    return image


def sections(image):
    # Map only file-backed initialized spans by PE section descriptors, not by VA subtraction.
    pe, = unpack_from('<I', image, 0x3c)
    need(image[pe:pe + 4] == b'PE\0\0', 'PE')
    count, size = unpack_from('<H12xH', image, pe + 6)
    base, = unpack_from('<I', image, pe + 52)
    spans = []
    for i in range(count):
        label, vsize, rva, raw_size, offset = unpack_from('<8s4I', image, pe + 24 + size + 40 * i)
        need(offset + raw_size <= len(image), 'raw section')
        spans.append((label.rstrip(b'\0'), base + rva, base + rva + min(vsize, raw_size), offset))
    view = memoryview(image)

    def read(va, length, labels=(b'.text',)):
        matches = [(name, raw + va - start) for name, start, stop, raw in spans if start <= va < va + length <= stop]
        need(len(matches) == 1 and matches[0][0] in labels, ('section binding', hex(va)))
        name, off = matches[0]
        return view[off:off + length]

    return read


def registrations(root, read):
    table = lines(root / RUN / 'seeds.tsv')
    need(next(table) == b'entry\tlimit\tgap\tend\tcells', 'seed columns')
    seeds, origins, gaps = {}, set(), set()
    for line in table:
        entry, limit, gap, end, cells = line.split(b'\t')
        entry, limit, gap, end = (int(t, 16) for t in (entry, limit, gap, end))
        words = [int(t, 16) for t in cells.split(b',')]
        need(entry not in seeds and gap <= entry < limit <= end, 'seed bound')
        need(words == sorted(set(words)) and origins.isdisjoint(words), 'cell uniqueness')
        for va in words:
            need(va % 4 == 0 and unpack_from('<I', read(va, 4, (b'.rdata', b'.data')))[0] == entry,
                 ('registration', hex(va)))
        origins.update(words)
        seeds[entry] = (gap, end, limit, cells.decode('ascii'))
        gaps.add((gap, end))
    entries = sorted(seeds)
    need(entries == list(seeds) and (len(entries), len(origins), len(gaps)) == (125, 127, 80), 'seed totals')
    for entry, following in zip(entries, entries[1:] + [1 << 32]):
        gap, end, limit, _ = seeds[entry]
        need(limit == min(end, following), ('successor bound', hex(entry)))
    ledger = lines(root / GAPS)
    need(next(ledger) == b'start\tend_exclusive\tbytes\tsha256', 'gap columns')
    for row in ledger:
        lo, hi, size, sha = row.split(b'\t')
        extent = int(lo, 16), int(hi, 16)
        if extent in gaps:
            start, stop = extent
            need(stop - start == int(size) and digest(read(start, int(size))) == sha.decode('ascii'), 'W40 gap')
            gaps.remove(extent)
    need(not gaps, 'unmatched W40 gaps')
    return seeds


def ranges(spans):
    return ';'.join(f'{lo:08x}-{hi-1:08x}' for lo, hi in spans)


def scan(root, read, seeds):
    run = root / RUN
    idx = json.loads((run / 'trial/index.json').read_bytes())
    need(idx['rollback_verified'] is True and idx['authorized'] is False and idx['held'] == {}, 'trial flags')
    for field, rel in [('seeds', RUN + '/seeds.tsv'), ('packets', RUN + '/trial/packets.jsonl'),
                       ('image', IMAGE), ('gaps', GAPS)]:
        need(idx[field] == EXPECTED[rel], field)
    need(set(idx['bodies']) == {hex(entry) for entry in seeds}, 'trial keyset')
    spans = {entry: [] for entry in seeds}
    counts = {entry: Counter() for entry in seeds}
    width_counts = Counter()
    previous = 0
    for raw in lines(run / 'trial/packets.jsonl'):
        entry, (pc, size, mnemonic, ops), selectors, literal = json.loads(raw)
        need(previous <= pc and entry <= pc < pc + size <= seeds[entry][2], 'packet window')
        need(read(pc, size).hex() == literal, ('PE literal', hex(pc)))
        previous = pc + size
        body = spans[entry]
        if body and body[-1][1] == pc:
            body[-1][1] = previous
        else:
            body.append([pc, previous])
        widths = bytes.fromhex(selectors)
        spaces = [(name, i, node) for name, out, args in ops for i, node in enumerate(args) if node[0] == 'space']
        expected = [(name, 0, ['space', 'ram', 0]) for name, out, args in ops if name in ('LOAD', 'STORE')]
        need(spaces == expected and len(widths) == len(expected) and all(1 <= n <= 8 for n in widths), 'selectors')
        width_counts.update(widths)
        counts[entry].update(rows=1, bytes=size, selectors=len(widths), operations=len(ops))
    total = sum(counts.values(), Counter())
    need(total['rows'] == idx['rows'] == 3789 and total['bytes'] == 10747 and total['operations'] == 16479,
         'trial totals')
    eligible, held = {}, {}
    ledger = ['entry\tgap\tend\tlimit\tcells\ttrial_ranges\tpacket_ranges\trows\tbytes\tops\tselectors\ttransport']
    for entry, (gap, end, limit, cells) in seeds.items():
        body, observed = idx['bodies'][hex(entry)], spans[entry]
        declared = body['ranges']
        contained = all(entry <= lo < hi <= limit for lo, hi in declared)
        complete = observed == declared and observed[0][0] == entry
        need(body['contained'] is contained and body['complete'] is complete, ('trial flags', hex(entry)))
        if complete and contained:
            eligible[entry] = f'{entry:#x}\t{ranges(observed)}\n'.encode('ascii')
            reason = 'transport-only'
        else:
            reason = 'hold-outside-window-incomplete'
            need(observed == declared[:len(observed)] and declared[len(observed)][0] >= limit, 'held tail')
            held[entry] = reason
        n = counts[entry]
        ledger.append(f'{entry:#x}\t{gap:#x}\t{end:#x}\t{limit:#x}\t{cells}\t{ranges(declared)}\t{ranges(observed)}\t'
                      f"{n['rows']}\t{n['bytes']}\t{n['operations']}\t{n['selectors']}\t{reason}")
    need(list(held) == [0x721040], 'held set')
    result = dict(entries=len(seeds), cells=sum(cells.count(',') + 1 for *_, cells in seeds.values()),
                  gaps=len({x[:2] for x in seeds.values()}), total=total, widths=width_counts,
                  eligible=len(eligible), selected=sum((counts[k] for k in eligible), Counter()),
                  held={hex(k): v for k, v in held.items()})
    return eligible, ('\n'.join(ledger) + '\n').encode('ascii'), result


def check_projection(load, run, image, roster, focus=None):
    raw = HEADER + b''.join(roster.values())
    actual = load(run, raw, digest(raw), image, focus=focus)
    need(type(actual) is tuple, 'result type')
    listing, selectors, n = sha256(), sha256(), 0
    # Extract the exact Java-compatible listing field by delimiters. No JSON reserialization.
    for packet in lines(run / 'trial/packets.jsonl'):
        prefix, rest = packet[1:].split(b',', 1)
        owner = int(prefix)
        if owner not in roster or (focus is not None and owner != focus):
            continue
        record, widths, _ = rest.rsplit(b',', 2)
        pc = int(record[1:record.index(b',')])
        widths = bytes.fromhex(widths[1:-1].decode('ascii'))
        line = record + b'\n'
        need(n < len(actual) and actual[n] == (pc, line, widths), ('wrong projection', hex(pc)))
        listing.update(line)
        selectors.update(widths)
        n += 1
    need(n == len(actual), 'surplus rows')
    return dict(proposed=digest(raw), rows=n, listing=listing.hexdigest(), selectors=selectors.hexdigest())


def main():
    args = argparse.ArgumentParser()
    args.add_argument('--root', type=Path, default=Path.cwd())
    args.add_argument('--gateway', type=Path, default=HERE.parent / 'GapStream/tools/lift/gap_packets.py')
    opt = args.parse_args()
    gateway = opt.gateway.resolve()
    image = verify_files(opt.root, gateway)
    read = sections(image)
    eligible, ledger, result = scan(opt.root, read, registrations(opt.root, read))
    sys.path.insert(0, str(gateway.parent))
    import gap_packets
    need(Path(gap_packets.__file__).resolve() == gateway, 'module path')
    run = opt.root / RUN
    sparse = {k: eligible[k] for k in list(eligible)[1::2]}
    focus = 0x7387f0  # two transported islands, three uncovered bytes between
    need(focus in eligible, 'split witness')
    result['gateway'] = GATEWAY_SHA
    result['projections'] = {
        name: check_projection(gap_packets.load, run, image, subset, owner)
        for name, subset, owner in (
            ('all', eligible, None), ('alternate', sparse, None), ('split', eligible, focus),
            ('absent', sparse, next(iter(eligible))), ('held', eligible, 0x721040), ('empty', {}, None))
    }
    need(result['projections']['all']['rows'] == result['selected']['rows'], 'selected count')
    (HERE / 'proposed.tsv').write_bytes(HEADER + b''.join(eligible.values()))
    (HERE / 'join.tsv').write_bytes(ledger)
    (HERE / 'summary.json').write_bytes((json.dumps(result, sort_keys=True, indent=2) + '\n').encode('ascii'))
    print(json.dumps(result, sort_keys=True))


if __name__ == '__main__':
    main()
