"""W39 SlotNames: prove pinned type + cell paths without decoding any code."""
import argparse
import json
from bisect import bisect_right
from collections import Counter
from hashlib import sha256
from io import BytesIO
from pathlib import Path
from struct import pack, pack_into, unpack_from

IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
EXE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
TABLES = 'runs/sho-wave1-913311e/output/EngineTypes'
PINS = {
    'types': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    'slots': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
    'protocols': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
}
HEADER = 'source\tline\tscope\tname\trole\ttarget\twitness\n'
# W1 field conventions in bytes for this PE32 representation, not host pointers.
DIRECT = {
    'tp_dealloc': 0x18, 'tp_print': 0x1c, 'tp_getattr': 0x20, 'tp_setattr': 0x24,
    'tp_compare': 0x28, 'tp_repr': 0x2c, 'tp_hash': 0x3c, 'tp_call': 0x40,
    'tp_str': 0x44, 'tp_getattro': 0x48, 'tp_setattro': 0x4c, 'tp_traverse': 0x5c,
    'tp_clear': 0x60, 'tp_richcompare': 0x64, 'tp_iter': 0x6c, 'tp_iternext': 0x70,
    'tp_descr_get': 0x88, 'tp_descr_set': 0x8c, 'tp_init': 0x94, 'tp_alloc': 0x98,
    'tp_new': 0x9c, 'tp_free': 0xa0, 'tp_is_gc': 0xa4, 'tp_del': 0xbc,
}
DATA = {'tp_as_number': 0x30, 'tp_as_sequence': 0x34, 'tp_as_mapping': 0x38,
        'tp_as_buffer': 0x50, 'tp_methods': 0x74, 'tp_members': 0x78, 'tp_getset': 0x7c}
# Bounded local windows. Only the listed offsets have occupied cells in focus
# tables; unlabelled words in each window must be zero, not unnamed targets.
PROTOCOL = {
    'tp_as_number': (0x9c, {
        0x00: 'nb_add', 0x04: 'nb_subtract', 0x08: 'nb_multiply', 0x0c: 'nb_divide',
        0x1c: 'nb_negative', 0x20: 'nb_positive', 0x28: 'nb_nonzero',
        0x5c: 'nb_inplace_add', 0x60: 'nb_inplace_subtract',
        0x64: 'nb_inplace_multiply', 0x68: 'nb_inplace_divide'}),
    'tp_as_sequence': (0x28, {0: 'sq_length', 12: 'sq_item', 16: 'sq_slice', 20: 'sq_ass_item'}),
    'tp_as_mapping': (0x0c, {0: 'mp_length', 4: 'mp_subscript'}),
}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(path, digest):
    blob = path.read_bytes()
    need(sha256(blob).hexdigest() == digest, f'SHA-256 mismatch: {path}')
    return blob


def records(blob):
    lines = blob.decode('ascii').split('\n')
    need(lines.pop() == '' and b'\r' not in blob, 'TSV must end in LF and contain no CR')
    header = lines[0].split('\t')
    return [dict(zip(header, line.split('\t'), strict=True)) for line in lines[1:]]


def sections(blob):
    nt, = unpack_from('<I', blob, 60)
    sig, machine, count, opt_len, magic = unpack_from('<4sHH12xH2xH', blob, nt)
    need(sig == b'PE\0\0' and machine == 0x14c and magic == 0x10b, 'not x86 PE32')
    image_base, = unpack_from('<I', blob, nt + 24 + 28)
    result = {}
    for i in range(count):
        pos = nt + 24 + opt_len + i * 40
        name, size, rva, disk_size, raw = unpack_from('<8s4I', blob, pos)
        width = min(size, disk_size)
        need(raw + width <= len(blob), 'truncated section')
        result[name.rstrip(b'\0').decode('ascii')] = image_base + rva, raw, width
    return result


def offset(regions, name, va, width):
    start, raw, size = regions[name]
    delta = va - start
    need(0 <= delta <= size - width, f'{va:#x}+{width} not file backed in {name}')
    return raw + delta


def named_headers(blob, regions, meta):
    start, raw, span = regions['.data']
    signature = pack('<III', 1, meta, 0)
    cursor = raw
    named, unnamed = set(), set()
    while (pos := blob.find(signature, cursor, raw + span)) >= 0:
        cursor = pos + 1
        va = pos - raw + start
        if va % 4 == 0 and pos + 0xc0 <= raw + span:
            (named if unpack_from('<I', blob, pos + 12)[0] else unnamed).add(va)
    return named, unnamed


def reconstruct(blob, regions, types):
    meta, = (int(row['type_va'], 0) for row in types if row['type'] == 'type')
    remaining, unnamed = named_headers(blob, regions, meta)
    expected = {'slots': {}, 'protocols': {}}
    for row in types:
        label = row['type']
        va = int(row['type_va'], 0)
        need(va in remaining, f'{label}: unexpected or duplicate header')
        remaining.remove(va)
        start = offset(regions, '.data', va, 0xc0)
        need(start == int(row['file_offset'], 0), f'{label}: record offset')
        words = unpack_from('<48I', blob, start)
        for field, index in [('name_va', 3), ('basic_size', 4), ('item_size', 5), ('flags', 21), ('base_va', 32)]:
            need(words[index] == int(row[field] or '0', 0), f'{label}: {field}')
        need(va + 0x80 == int(row['base_cell_va'], 0), f'{label}: base cell')
        name = label.encode('ascii') + b'\0'
        name_pos = offset(regions, '.rdata', words[3], len(name))
        need(blob.startswith(name, name_pos), f'{label}: name bytes')
        for field, delta in DIRECT.items():
            target = words[delta // 4]
            need(target == int(row[field] or '0', 0), f'{label}: {field}')
            if target:
                expected['slots'][va, field] = label, va + delta, target, '', va
        for field, delta in DATA.items():
            table = words[delta // 4]
            need(table == int(row[field] or '0', 0), f'{label}: {field}')
            if not table or row['focus'] != '1' or field not in PROTOCOL:
                continue
            size, names = PROTOCOL[field]
            table_pos = offset(regions, '.data', table, size)
            for pos in range(0, size, 4):
                target, = unpack_from('<I', blob, table_pos + pos)
                if target:
                    need(pos in names, f'{label}: unlabelled {field}+{pos:#x}')
                    expected['protocols'][va, names[pos]] = label, table + pos, target, field, table
    need(not remaining, 'named PE header absent in types')
    return expected, unnamed


def serialize(regions, expected, inputs):
    output = [HEADER]
    targets = Counter()
    for source, role in [('protocols', 'protocol'), ('slots', 'slot')]:
        pending = expected[source]
        for line, row in enumerate(inputs[source], 2):
            where = f'{source}:{line}'
            key = int(row['type_va'], 0), row['slot']
            need(key in pending, f'{where}: duplicate or unknown origin')
            scope, cell, target, field, base = pending.pop(key)
            need(scope == row['type'], f'{where}: scope')
            need(cell == int(row['cell_va'], 0), f'{where}: witness')
            need(target == int(row['target_va'], 0), f'{where}: target')
            target_pos = offset(regions, '.text', target, 1)
            cell_pos = offset(regions, '.data', cell, 4)
            if source == 'slots':
                need(int(row['offset'], 0) == cell - base, f'{where}: direct offset')
                need(int(row['target_file_offset'], 0) == target_pos, f'{where}: target file offset')
                need(int(row['cell_file_offset'], 0) == cell_pos, f'{where}: cell file offset')
            else:
                need(field == row['table_field'] and base == int(row['table_va'], 0), f'{where}: protocol pointer')
                need(int(row['file_offset'], 0) == cell_pos, f'{where}: cell file offset')
            parts = [source, str(line), scope, key[1], role, hex(target), hex(cell)]
            need(all(p and p.isprintable() and '/' not in p and '\\' not in p for p in parts), f'{where}: unsafe field')
            output.append('\t'.join(parts) + '\n')
            targets[target] += 1
        need(not pending, f'{source}: missing occupied cells')
    return ''.join(output).encode('ascii'), targets


def compare(data, proposed):
    need(data == proposed, 'labels do not match reconstructed bytes')


def trace(root, data, origins):
    # Separate, optional evidence only. Do not filter labels by ownership.
    w22 = root / 'runs/sho-script-owners-913311e/export/functions.tsv'
    w37 = root / 'runs/sho-thread-values-913311e/generated'
    functions = pinned(w22, '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
    entries = {int(r['entry_va'], 16): r['thunk'] for r in records(functions)}
    manifest = pinned(w37 / 'generated.json', 'ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899')
    files = json.loads(manifest)['files']
    gaps = records(pinned(w37 / 'gaps.tsv', files['gaps.tsv']))
    starts = [int(r['start'], 0) for r in gaps]
    need(starts == sorted(starts), 'unordered gaps')
    rows = records(data)
    wanted = {r['target'].encode('ascii') for r in rows}
    sites = {}
    for line in BytesIO(pinned(w37 / 'sites.tsv', files['sites.tsv'])):
        va = line.partition(b'\t')[0]
        if va in wanted:
            pc = int(va, 0)
            need(pc not in sites, 'duplicate W37 site')
            owner = line.split(b'\t', 4)[3]
            sites[pc] = int(owner, 0) if owner else None
    status = {}
    for va in wanted:
        pc = int(va, 0)
        i = bisect_right(starts, pc) - 1
        gap = i >= 0 and pc < int(gaps[i]['end_exclusive'], 0)
        need(gap == (pc not in sites), f'{pc:#x}: not an exact start or verified gap')
        if pc in entries:
            need(sites.get(pc) == pc, f'{pc:#x}: W22/W37 entry mismatch')
            status[pc] = 'thunk' if entries[pc] == '1' else 'entry'
        else:
            need(sites.get(pc) is None, f'{pc:#x}: unexpected interior target')
            status[pc] = 'gap' if gap else 'unowned'
    print('distinct', sorted(Counter(status.values()).items()))
    for source in ['slots', 'protocols']:
        print(source, sorted(Counter(status[int(r['target'], 0)] for r in rows if r['source'] == source).items()))
    selected = set(origins)
    chosen = {}
    for r in rows:
        key = r['source'] + ':' + r['line']
        if key in selected:
            chosen[key] = r
    need(not selected - chosen.keys(), f'unknown origin: {sorted(selected - chosen.keys())}')
    previous = None
    locations = {}
    for pc in sorted({int(r['target'], 0) for r in chosen.values()}):
        band = f'bands/{pc & ~65535:08x}.cpp'
        if band != previous:
            code = pinned(w37 / band, files[band])
            previous = band
        marker = f'\ncase {pc:#x}:\n'.encode('ascii')
        need(code.count(marker) == int(pc in sites), f'{pc:#x}: case count')
        if pc in sites:
            line_no = code.count(b'\n', 0, code.index(marker) + 1) + 1
            locations[pc] = f'{band}:{line_no}'
    for key, r in chosen.items():
        pc = int(r['target'], 0)
        print(key, r['scope'], r['name'], r['witness'], r['target'], status[pc], locations.get(pc, '-'))


def synthetic():
    # Sparse artificial sections; two direct aliases and one indirect cell.
    regions = {'.text': (0x1000, 0, 16), '.rdata': (0x2000, 16, 16), '.data': (0x3000, 32, 256)}
    blob = bytearray(288)
    blob[16:21] = b'type\0'
    pack_into('<4I', blob, 32, 1, 0x3000, 0, 0x2000)
    for pos, value in [(0x18, 0x1004), (0x2c, 0x1004), (0x38, 0x30c0), (0xc4, 0x1008), (0xd4, 0x1008)]:
        pack_into('<I', blob, 32 + pos, value)
    record = dict.fromkeys(DIRECT.keys() | DATA.keys(), '')
    record.update(type='type', focus='1', type_va='0x3000', file_offset='32', name_va='0x2000',
                  basic_size='0', item_size='0', flags='0', base_va='', base_cell_va='0x3080',
                  tp_dealloc='0x1004', tp_repr='0x1004', tp_as_mapping='0x30c0')
    first = dict(type='type', type_va='0x3000', slot='tp_dealloc', offset='24', cell_va='0x3018',
                 cell_file_offset='56', target_va='0x1004', target_file_offset='4')
    other = dict(first, slot='tp_repr', offset='44', cell_va='0x302c', cell_file_offset='76')
    protocol = dict(type='type', type_va='0x3000', table_field='tp_as_mapping', table_va='0x30c0',
                    slot='mp_subscript', cell_va='0x30c4', file_offset='228', target_va='0x1008')

    def make(image=blob, types=(record,), slots=(first, other), protocols=(protocol,)):
        expected, _ = reconstruct(image, regions, types)
        data, _ = serialize(regions, expected, {'protocols': protocols, 'slots': slots})
        return data

    good = make()
    rows = good.splitlines(keepends=True)
    need(rows[1:] == [b'protocols\t2\ttype\tmp_subscript\tprotocol\t0x1008\t0x30c4\n',
                      b'slots\t2\ttype\ttp_dealloc\tslot\t0x1004\t0x3018\n',
                      b'slots\t3\ttype\ttp_repr\tslot\t0x1004\t0x302c\n'], 'lost alias or physical line')
    checked = 0

    def reject(fn, *args, **kwargs):
        nonlocal checked
        try:
            fn(*args, **kwargs)
        except ValueError:
            checked += 1
        else:
            raise AssertionError('synthetic mutation accepted')

    for pos in (16, 20, 36, 44, 32 + 0x18, 32 + 0x38, 32 + 0xc4, 32 + 0xc8):
        changed = blob.copy()
        changed[pos] ^= 1
        reject(make, image=changed)
    reject(make, types=[dict(record, tp_repr='')])
    reject(make, slots=[first])
    reject(make, slots=[first, first])
    reject(make, slots=[first, dict(other, cell_va='0x3018', cell_file_offset='56')])
    reject(make, slots=[first, dict(other, type='Type')])
    reject(make, slots=[first, dict(other, offset='24')])
    reject(make, slots=[first, dict(other, target_file_offset='8')])
    reject(make, protocols=[dict(protocol, table_field='tp_as_sequence')])
    reject(make, protocols=[dict(protocol, table_va='0x30d0', cell_va='0x30d4', file_offset='244')])
    reject(make, protocols=[dict(protocol, target_va='0x1004')])
    bad = blob.copy()
    pack_into('<I', bad, 32 + 0xc4, 0x1010)
    reject(make, image=bad, protocols=[dict(protocol, target_va='0x1010')])
    for stale in (good + rows[-1], b''.join(rows[:-1]), good.replace(b'\n', b'\r\n'),
                  good.replace(b'\t3\t', b'\t03\t'), good.replace(b'0x1004', b'0x01004'),
                  good.replace(b'\tslot\t', b'\tprotocol\t'), b''.join((rows[0], rows[1], rows[3], rows[2]))):
        reject(compare, good, stale)
    print(f'synthetic: alias + protocol preserved, rejected={checked}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--emit', type=Path)
    parser.add_argument('--verify', type=Path)
    parser.add_argument('--synthetic', action='store_true', help='also run invented structural controls')
    parser.add_argument('--trace', nargs='+', metavar='SOURCE:LINE', help='also check W22/W37 and print exact example cases')
    args = parser.parse_args()
    if args.synthetic:
        synthetic()
    blob = pinned(args.root / IMAGE, EXE_SHA)
    tables = {k: records(pinned(args.root / TABLES / f'{k}.tsv', pin)) for k, pin in PINS.items()}
    regions = sections(blob)
    expected, unnamed = reconstruct(blob, regions, tables['types'])
    data, targets = serialize(regions, expected, tables)
    if args.verify:
        compare(data, args.verify.read_bytes())
    if args.trace:
        trace(args.root, data, args.trace)
    if args.emit:
        with args.emit.open('xb') as f:
            f.write(data)
    print(' '.join(f'{k}={len(v)}' for k, v in tables.items()),
          f'unnamed={sorted(map(hex, unnamed))} targets={len(targets)} shared={sum(n > 1 for n in targets.values())}',
          f'labels={targets.total()} sha256={sha256(data).hexdigest()}')


if __name__ == '__main__':
    main()
