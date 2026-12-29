"""W22 protocol anchors, static image only. Never resolves calls or grants dispatch."""
import argparse
import csv
import hashlib
import io
import struct
from bisect import bisect_left
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
W1 = Path('runs/sho-wave1-913311e/output/EngineTypes')
W20 = Path('runs/sho-window-contracts-913311e')
SITES = W20 / 'generated/sites.tsv'
EXPORT = Path('runs/sho-shutdown-913311e/export/functions.tsv')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    SITES: '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7',
    W20 / 'INDEX.json': '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e',
    EXPORT: '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    W1 / 'protocols.tsv': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
    W1 / 'types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    W1 / 'members.tsv': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    W1 / 'slots.tsv': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
}
# Byte offset in type, word count in table, index of each supported field.
LAYOUT = {
    'tp_as_number': (48, 39, dict(nb_add=0, nb_subtract=1, nb_multiply=2,
        nb_divide=3, nb_negative=7, nb_positive=8, nb_nonzero=10,
        nb_inplace_add=23, nb_inplace_subtract=24, nb_inplace_multiply=25,
        nb_inplace_divide=26)),
    'tp_as_sequence': (52, 10, dict(sq_length=0, sq_item=3, sq_slice=4, sq_ass_item=5)),
    'tp_as_mapping': (56, 3, dict(mp_length=0, mp_subscript=1)),
}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def pinned(path):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == PINS[path], f'pin mismatch: {path}')
    return data


def rows(path):
    return csv.DictReader(io.StringIO(pinned(path).decode('utf-8')), delimiter='\t')


def va(x):
    return int(x, 16)


class Image:
    def __init__(self, raw):
        self.raw = raw
        pe, = struct.unpack_from('<I', raw, 60)
        sig, arch, count, size, magic = struct.unpack_from('<4sHH12xH2xH', raw, pe)
        require(raw[:2] == b'MZ' and (sig, arch, magic) == (b'PE\0\0', 332, 267), 'not PE32 x86')
        base, = struct.unpack_from('<I', raw, pe + 52)
        self.sections = []
        for i in range(count):
            name, span, rva, length, off, flags = struct.unpack_from(
                '<8sIIII12xI', raw, pe + 24 + size + 40*i)
            require(off + length <= len(raw), 'section past EOF')
            self.sections.append((base+rva, min(length, span), off, name.rstrip(b'\0'), flags))

    def offset(self, addr, size, name=b'.data'):
        hits = [(off+addr-start, label, flags) for start, length, off, label, flags in self.sections
                if start <= addr and addr + size <= start + length]
        require(len(hits) == 1 and hits[0][1] == name, 'wrong section or ambiguous mapping')
        off, _, flags = hits[0]
        require(flags >> 29 == {b'.data': 6, b'.rdata': 2, b'.text': 3}[name], 'section permissions')
        return off

    def word(self, addr):
        require(not addr % 4, 'unaligned word')
        return struct.unpack_from('<I', self.raw, self.offset(addr, 4))[0]


def type_identity(image, t, meta):
    owner = va(t['type_va'])
    require(image.offset(owner, 132) == va(t['file_offset']), 'type file offset')
    name = t['type'].encode('ascii') + b'\0'
    pos = image.offset(va(t['name_va']), len(name), b'.rdata')
    require(image.raw.startswith(name, pos), 'raw type name')
    require(tuple(image.word(owner + k) for k in range(0, 24, 4)) ==
            (1, meta, 0, va(t['name_va']), int(t['basic_size']), int(t['item_size'])), 'type header')
    require(image.word(owner+84) == va(t['flags']) and owner+128 == va(t['base_cell_va'])
            and image.word(owner+128) == va(t['base_va'] or '0'), 'type flags/base')


def evidence(image, t, row):
    owner, table, cell, target = (va(row[k]) for k in ('type_va', 'table_va', 'cell_va', 'target_va'))
    require(t['focus'] == '1' and t['type'] == row['type'] and va(t['type_va']) == owner, 'type identity')
    field = row['table_field']
    require(field in LAYOUT and row['slot'] in LAYOUT[field][2], 'field/slot')
    offset, width, slots = LAYOUT[field]
    require(table and table == va(t[field] or '0') == image.word(owner+offset), 'table pointer')
    image.offset(table, 4*width)
    require(cell == table + 4*slots[row['slot']], 'slot cell')
    require(image.offset(cell, 4) == va(row['file_offset']), 'cell file offset')
    require(image.word(cell) == target, 'target word')
    image.offset(target, 1, b'.text')
    return target, cell, owner


def catalog(image):
    types = list(rows(W1 / 'types.tsv'))
    by_va = {va(t['type_va']): t for t in types}
    require(len(types) == len(by_va), 'duplicate type VA')
    meta, = [a for a, t in by_va.items() if t['type'] == 'type']
    type_identity(image, by_va[meta], meta)
    expected = set()
    occupied = [(meta, meta+192)]
    for owner, t in by_va.items():
        if t['focus'] != '1' or not any(t[f] for f in LAYOUT):
            continue
        type_identity(image, t, meta)
        occupied.append((owner, owner+192))
        for f, (offset, width, _) in LAYOUT.items():
            table = va(t[f] or '0')
            require(image.word(owner+offset) == table, 'type field mismatch')
            if not table:
                continue
            occupied.append((table, table+width*4))
            for cell in range(table, table+width*4, 4):
                if image.word(cell):
                    expected.add((owner, f, cell))
    occupied.sort()
    for i in range(1, len(occupied)):
        require(occupied[i-1][1] <= occupied[i][0], 'ambiguous type/table span')
    groups = defaultdict(list)
    for row in rows(W1 / 'protocols.tsv'):
        entry, cell, owner = evidence(image, by_va[va(row['type_va'])], row)
        field = row['table_field']
        require((owner, field, cell) in expected, 'extra or duplicate cell')
        expected.remove((owner, field, cell))
        groups[owner, field].append((entry, cell, owner))
    require(not expected, 'unaccounted nonzero cells')
    return groups


def canonical(s):
    addr = va(s)
    require(0 < addr < 2**32 and hex(addr) == s, 'noncanonical VA')
    return addr


def proposal(raw):
    require(raw.endswith(b'\n') and b'\r' not in raw, 'expected LF')
    header, *lines = raw.decode('utf-8')[:-1].split('\n')
    require(header == 'entry\tend_exclusive\trole\twitness\towner', 'proposal schema')
    result = []
    last = 0
    for line in lines:
        a, b, role, cell, owner = line.split('\t')
        entry, end = canonical(a), canonical(b)
        require(last <= entry < end, 'duplicate, unsorted or overlapping interval')
        require(role in ('getter', 'setter', 'protocol'), 'role')
        result.append((entry, end, role, canonical(cell), canonical(owner)))
        last = end
    return result


def spans(targets, proposed):
    # Preserve range membership (including secondary chunks), not just entry equality.
    starts = set()
    covered = defaultdict(list)
    addresses = sorted(targets)
    for row in rows(EXPORT):
        owner = va(row['entry_va'])
        if owner in targets:
            require(owner not in starts, 'W17 duplicate entry')
            starts.add(owner)
        for part in row['inclusive_ranges'].split(';'):
            lo, hi = map(va, part.split('-'))
            i = bisect_left(addresses, lo-14)
            while i < len(addresses) and addresses[i] <= hi:
                a = addresses[i]
                end = targets[a]
                if lo < end:
                    covered[a].append(owner if lo <= a and hi+1 >= end else None)
                i += 1
            j = bisect_left(proposed, (hi+1,))
            require(not j or proposed[j-1][1] <= lo, 'W17 proposal overlap')
    return starts, covered


def sites(targets, proposed):
    found = defaultdict(list)
    digest = hashlib.sha256()
    previous_end = cursor = index = 0
    expected = None
    with SITES.open('rb') as fh:
        digest.update(next(fh))
        for line in fh:
            digest.update(line)
            address, size, _, owner, _ = line.split(b'\t', 4)
            lo = va(address)
            hi = lo + int(size)
            require(previous_end <= lo < hi <= lo+15, 'W20 interior ambiguity')
            previous_end = hi
            if index < len(targets) and targets[index] < hi:
                while index < len(targets) and targets[index] < hi:
                    if lo <= targets[index]:
                        found[targets[index]].append((lo, va(owner) if owner else None, hi))
                    index += 1
            if cursor < len(proposed):
                start, end = proposed[cursor]
                if hi > start:
                    require(lo == (expected or start) and hi <= end and not owner, 'W20 non-tiled or owned interval')
                    expected = hi
                    if hi == end:
                        cursor += 1
                        expected = None
    require(cursor == len(proposed), 'interval outside W20')
    require(digest.hexdigest() == PINS[SITES], 'sites pin')
    return found


def status(entry, hits, starts, covered):
    if not hits:
        return 'absent'
    if len(hits) != 1 or hits[0][0] != entry:
        return 'interior'
    if entry in starts and covered == [entry] and hits[0][1] == entry:
        return 'self'
    if entry in starts or covered or hits[0][1] is not None:
        return 'occupied'
    return 'candidate'


def qualify(groups, states):
    anchors = []
    for group in groups.values():
        siblings = {a for a, _, _ in group if states[a] == 'self'}
        if len(siblings) >= 2:
            anchors.extend(x for x in group if states[x[0]] == 'candidate')
    return sorted(anchors)


def verify(proposed, anchors, protocols, properties, boundaries):
    best = {}
    for entry, cell, owner in sorted(anchors):
        best.setdefault(entry, (cell, owner))
    count = 0
    for entry, end, role, witness, owner in proposed:
        if role != 'protocol':
            require(entry not in protocols and (entry, role, witness, owner) in properties, 'property substitution')
            continue
        require(best.get(entry) == (witness, owner), 'protocol witness/owner')
        i = bisect_left(boundaries, entry+1)
        require(i == len(boundaries) or boundaries[i] >= end, 'interior W1 anchor')
        count += 1
    return count


def controls():
    # Original synthetic little-endian data; no client bytes or operation semantics.
    image = Image.__new__(Image)
    image.sections = [(0x1000, 0x200, 0, b'.data', 0xc0000040), (0x2000, 32, 512, b'.text', 0x60000020)]
    image.raw = bytearray(544)
    struct.pack_into('<I', image.raw, 48, 0x1100)
    struct.pack_into('<II', image.raw, 256, 0x2000, 0x2000)
    t = dict(type='S', type_va='0x1000', focus='1', tp_as_number='0x1100', tp_as_sequence='0x1100')
    row = dict(type='S', type_va='0x1000', table_field='tp_as_number', slot='nb_add', table_va='0x1100',
               cell_va='0x1100', file_offset='0x100', target_va='0x2000')
    anchor = evidence(image, t, row)
    require(anchor == (8192, 4352, 4096), 'synthetic positive')
    checks = []
    def reject(reason, fn, *args):
        try:
            fn(*args)
        except ValueError as error:
            require(str(error) == reason, f'wrong rejection: {error}')
            checks.append(reason)
        else:
            raise ValueError(f'accepted {reason}')
    for reason, change in [
        ('slot cell', dict(cell_va='0x1104', file_offset='0x104')),
        ('type identity', dict(type_va='0x1004')),
        ('type identity', dict(type='T')),
        ('field/slot', dict(table_field='tp_as_sequence')),
        ('table pointer', dict(table_field='tp_as_sequence', slot='sq_length')),
        ('cell file offset', dict(file_offset='0x1100')),
        ('target word', dict(target_va='0x2004')),
    ]:
        reject(reason, evidence, image, t, row | change)
    require(status(8192, [(8191, None, 8193)], set(), []) == 'interior', 'interior W20')
    require(status(8192, [(8191, None, 8193), (8192, None, 8196)], set(), []) == 'interior', 'ambiguous W20')
    require(status(8192, [(8192, None, 8196)], set(), [8180]) == 'occupied', 'W17 interior')
    require(not qualify({1: [anchor], 2: [(1, 2, 3), (4, 5, 6)]}, {8192: 'candidate', 1: 'self', 4: 'self'}),
            'borrowed table evidence')
    data = b'entry\tend_exclusive\trole\twitness\towner\n0x2000\t0x2004\tprotocol\t0x1100\t0x1000\n'
    args = ([anchor], {8192}, set(), [8192, 8196])
    require(verify(proposal(data), *args) == 1, 'positive proposal')
    for before, after, reason in [(b'0x1100', b'0x1104', 'protocol witness/owner'),
                                  (b'0x1000', b'0x1004', 'protocol witness/owner'),
                                  (b'protocol', b'getter', 'property substitution'),
                                  (b'0x2004', b'0x2005', 'interior W1 anchor')]:
        reject(reason, verify, proposal(data.replace(before, after)), *args)
    print('synthetic refusals:', len(checks)+4, 'passed')


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--controls', action='store_true')
    cli.add_argument('--emit', action='store_true', help='write anchors.tsv beside this script')
    cli.add_argument('--proposed', type=Path)
    cli.add_argument('--proposal-sha256')
    options = cli.parse_args()
    if options.controls:
        controls()
    require(not options.proposal_sha256 or options.proposed, 'missing proposal')
    selected = []
    if options.proposed:
        raw = options.proposed.read_bytes()
        digest = hashlib.sha256(raw).hexdigest()
        require(options.proposal_sha256 in (None, digest), 'proposal pin')
        selected = proposal(raw)
        print('proposal sha256', digest)
    intervals = [(a, b) for a, b, role, _, _ in selected if role == 'protocol']
    pinned(W20 / 'INDEX.json')
    groups = catalog(Image(pinned(IMAGE)))
    protocols = {entry for group in groups.values() for entry, _, _ in group}
    targets = sorted(protocols)
    found = sites(targets, intervals)
    ends = {a: found[a][0][2] if found[a] else a+1 for a in targets}
    starts, covered = spans(ends, intervals)
    states = {a: status(a, found[a], starts, covered[a]) for a in targets}
    anchors = qualify(groups, states)
    properties = set()
    boundaries = {va(x['target_va']) for x in rows(W1 / 'slots.tsv')} | protocols
    for member in rows(W1 / 'members.tsv'):
        for role in ('getter', 'setter'):
            if member[role+'_va']:
                entry = va(member[role+'_va'])
                properties.add((entry, role, va(member[role+'_literal_va']), va(member['writer_va'])))
                boundaries.add(entry)
        if member['method_va']:
            boundaries.add(va(member['method_va']))
    count = verify(selected, anchors, protocols, properties, sorted(boundaries))
    print('tables', len(groups), 'cells', sum(map(len, groups.values())), dict(Counter(states.values())))
    print('held uncorroborated:', [hex(a) for a in targets if states[a] == 'candidate' and not any(a == x[0] for x in anchors)])
    output = ('entry\trole\twitness\towner\n' + ''.join(f'{a:#x}\tprotocol\t{c:#x}\t{o:#x}\n' for a,c,o in anchors)).encode()
    print('anchors', len(anchors), 'sha256', hashlib.sha256(output).hexdigest())
    if options.emit:
        (HERE / 'anchors.tsv').write_bytes(output)
    if options.proposed:
        print('PASS protocol projection', count, 'of', len(selected), 'rows; body and property proofs separate')


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError, KeyError, struct.error) as error:
        raise SystemExit(f'REFUSE: {error}')
