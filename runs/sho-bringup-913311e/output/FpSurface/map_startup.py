"""Map only startup review-root bodies and first x87 blocker owners, from pinned evidence."""
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fp_surface import adapt, Rejected, READ, RAM_ID, ST_BASE, ST_STRIDE

INDEX_SHA = 'e340bc38f9365eaf7c36f22e82daf9087bb686f8992fc500b2ef3ee746ee7ab6'
STARTUP_SHA = 'f3154b81b31c30ea2731714f6ec2b4a7758b4b824a2227a50ea4813d045f5c7e'
IMAGE_DATA_SHA = 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8'
# Sorted, newline-joined exact function rows for the selected owners (without trailing LF).
EXTENTS_SHA = 'a4c0772bd07ce289cbcf0a6138aaa6accc70589adba17aab098b257700dd0d23'
HEADER = 'owner roots va bytes mnemonic raw_ops raw_sha256 raw_shape decision w2_form delta st_read w2_memory raw_memory_op reason'.split()


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    if digest(data) != expected:
        raise ValueError(f'changed evidence: {path}')
    return data


def root_owners(startup):
    roots = defaultdict(set)
    roots[int(startup['entry_va'], 16)].add('entry')
    first_x87 = set()
    for phase in startup['native_review']:
        name = phase['name']
        roots[int(phase['entry'], 16)].add(name)
        for stop in phase['first_stops']:
            if stop['mnemonic'].startswith('F'):
                first_x87.add(int(stop['va'], 16))
                roots[int(stop['owner'], 16)].add(name + ':first-x87')
    return roots, first_x87


def selected_rows(path, roots):
    # The sorted source has fixed-width VA keys but variable-width rows. Find
    # each exact owner without reading or allocating the rest of the layout.
    def exact(stream, target):
        lo = start
        hi = size
        while lo < hi:
            mid = (lo + hi) // 2
            stream.seek(mid if mid == lo else mid-1)
            if mid != lo:
                stream.readline()
            pos = stream.tell()
            if pos >= hi:
                stream.seek(lo)
                pos = lo
            line = stream.readline()
            key = int(line[:8], 16)
            if key == target:
                return line.rstrip(b'\r\n')
            if key < target:
                lo = stream.tell()
            else:
                hi = pos
        raise ValueError(f'absent W3 owner: {target:#x}')

    with path.open('rb') as stream:
        size = path.stat().st_size
        stream.readline()
        start = stream.tell()
        rows = [exact(stream, va) for va in sorted(roots)]
    if digest(b'\n'.join(rows)) != EXTENTS_SHA:
        raise ValueError('startup owner extents changed')
    for line in rows:
        va, _, _, _, _, ranges = line.decode('ascii').split('\t')
        yield int(va, 16), [tuple(int(x, 16) for x in r.split('-')) for r in ranges.split(';')]


def shape_text(record, names):
    """Lossless shorthand for the inspected operations except alpha-renamed uniques.

    Full raw hash includes all unique byte offsets, FIP literal, VA and byte count.
    "," is input separator; ST shifts below denote seven ordered 10-byte COPYs.
    """
    va, _, _, ops = record
    ids = {}

    def desc(n):
        space, off, width = n
        if space == 'register':
            return names.get((off, width), f'reg:{off:x}/{width}')
        if space == 'unique':
            return 't%d:%d' % (ids.setdefault(off, len(ids)), width)
        return f'{space}:{off:#x}/{width}'

    def shift(i):
        direction = None
        for first, step in ((7, -1), (0, 1)):
            if all(op == ['COPY', ['register', ST_BASE + ST_STRIDE * (first+step*j), 10],
                          [['register', ST_BASE + ST_STRIDE * (first+step*(j+1)), 10]]]
                   for j, op in enumerate(ops[i:i+7])) and i + 7 <= len(ops):
                direction = 'ST7..1<-ST6..0' if step == -1 else 'ST0..6<-ST1..7'
                break
        return direction

    summary = []
    i = 0
    while i < len(ops):
        moves = shift(i)
        if moves:
            summary.append(moves)
            i += 7
            continue
        code, dest, ins = ops[i]
        if ops[i] == ['COPY', ['register', 0x10ac, 4], [['const', va, 4]]]:
            summary.append('FIP=VA')
        else:
            prefix = (desc(dest) + '=') if dest else ''
            summary.append(prefix + code + '(' + ','.join(map(desc, ins)) + ')')
        i += 1
    return ';'.join(summary)


def run(repo, output):
    sys.path.insert(0, str(repo / 'tools'))
    sys.path.insert(0, str(repo / 'tools/lift'))
    from ghidra_listing import Listing
    from lift_emit import Instruction

    export = repo / 'runs/sho-wave3-913311e/export'
    idx = export / 'indexed'
    pinned(idx / 'index.json', INDEX_SHA)
    listing = Listing(idx)
    startup = json.loads(pinned(repo / 'runs/sho-whole-913311e/checks/startup.json', STARTUP_SHA))
    roots, first = root_owners(startup)
    image = json.loads(pinned(repo / 'runs/sho-whole-913311e/generated/image_data.json', IMAGE_DATA_SHA))
    section, = (s for s in image['sections'] if s['name'] == '.rdata' and s['rights'] == 'read')
    rdata_lo = int(section['va'], 16)
    rdata_end = rdata_lo + section['initialized_bytes']
    iat_end = int(image['iat']['va'], 16) + image['iat']['bytes']
    absolute_reads = Counter()
    seen = set()
    sites = []
    decisions = Counter()
    reasons = Counter()
    owners = {}
    for owner, spans in selected_rows(export / 'functions.tsv', roots):
        n = nx = 0
        for a, inclusive in spans:
            for rec in listing.instructions(a, inclusive + 1):
                va, size, form, rawops = rec
                n += 1
                if not form.startswith('F'):
                    continue
                nx += 1
                seen.add(va)
                rawsha = digest(json.dumps(rec, separators=(',', ':'), ensure_ascii=True).encode('ascii'))
                row = [f'{owner:08x}', ','.join(sorted(roots[owner])), f'{va:08x}', size,
                       form, len(rawops), rawsha, shape_text(rec, listing.names)]
                try:
                    plan = adapt(rec, ram_id=listing.index['ram_id'])
                except Rejected as exc:
                    row += ['rejected', '-', '-', '-', '-', '-', str(exc)]
                    decisions[form + ':rejected'] += 1
                    reasons[str(exc)] += 1
                else:
                    # Static W2 checker only. No emit, compile or execution.
                    checked = Instruction(plan.w2_record(), listing.names)
                    if (checked.x87, checked.st_read) != (plan.delta, plan.st_read):
                        raise ValueError(f'{va:#x}: adapter and W2 stack proofs differ')
                    if any(plan.origins[i] is None for i in checked.host):
                        raise ValueError(f'{va:#x}: unmapped fallible backend operation')
                    memory, at = '-', '-'
                    if (m := plan.memory) is not None:
                        if m.base_register is None:
                            if m.access != READ or not (max(rdata_lo, iat_end) <= m.addend and m.addend + m.width <= rdata_end):
                                raise ValueError(f'{va:#x}: absolute word outside initialized post-IAT read-only data')
                            absolute_reads[f'{m.addend:#x}'] += 1
                        loc = f'{m.addend:#x}' if m.base_register is None else listing.names[m.base_register, 4] + f'+{m.addend:#x}'
                        memory, at = ('R' if m.access == READ else 'W') + f'{m.width}[{loc}]', m.source_op
                    row += ['conditional', plan.backend_form, plan.delta, f'{plan.st_read:#04x}', memory, at, '-']
                    decisions[form + ':conditional'] += 1
                sites.append(row)
        owners[f'{owner:08x}'] = dict(roots=sorted(roots[owner]), instructions=n, x87=nx)
    if not first <= seen or listing.index['ram_id'] != RAM_ID:
        raise ValueError('missing x87 startup stop or wrong RAM mapping')
    summary = dict(index_sha256=INDEX_SHA, startup_sha256=STARTUP_SHA, owner_rows_sha256=EXTENTS_SHA,
                   raw_sha256_encoding='compact JSON array [va,size,mnemonic,ops] with Listing-normalized space IDs',
                   scope='PE entry, nine native review-root bodies, and owners of their first x87 stops; not a runtime path',
                   conditional='complete W3 shape passed adapter and W2 Instruction; runtime CheckedHost gates not evaluated',
                   image_layout_sha256=IMAGE_DATA_SHA,
                   absolute_m32_reads_in_initialized_post_iat_rdata=dict(sorted(absolute_reads.items())),
                   owners=owners, first_stop_x87=[f'{v:08x}' for v in sorted(first)],
                   counts=dict(sorted(decisions.items())), rejections=dict(sorted(reasons.items())))
    output.mkdir(parents=True, exist_ok=True)
    with (output / 'sites.tsv').open('w', encoding='utf-8', newline='') as f:
        writer = csv.writer(f, delimiter='\t', lineterminator='\n')
        writer.writerow(HEADER)
        writer.writerows(sites)
    (output / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')
    print(f'{len(owners)} owners, {sum(o["instructions"] for o in owners.values())} instructions; '
          f'{len(sites)} x87: {len(sites)-sum(reasons.values())} conditional, {sum(reasons.values())} rejected')
    print(json.dumps(summary['counts'], sort_keys=True))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('repo', type=Path)
    cli.add_argument('output', type=Path)
    args = cli.parse_args()
    run(args.repo.resolve(), args.output)
