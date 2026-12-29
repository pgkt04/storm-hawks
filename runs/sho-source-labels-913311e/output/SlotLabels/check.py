"""W39: prove W1 slot origins against a pinned inert PE image. No target execution."""
import argparse
from collections import Counter
from dataclasses import dataclass
from hashlib import sha256
from pathlib import Path
import struct
import sys


PE_PATH = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
TABLE_DIR = Path('runs/sho-wave1-913311e/output/EngineTypes')
TABLE_SHAS = {
    'types': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    'slots': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
    'protocols': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
}
W22 = Path('runs/sho-script-owners-913311e')
W22_PINS = {
    'export/functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'output/ProtocolRoots/anchors.tsv': 'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
    'output/ProtocolRoots/refusals.tsv': '261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
}
HEADER = b'source\tline\tscope\tname\trole\ttarget\twitness\n'
DATA = (b'.data', b'.rdata')
TEXT = (b'.text',)
# 32-bit, word-indexed ABI of this build. Dashes are deliberately not callback slots.
DIRECT = {name: i * 4 for i, name in enumerate('''
- - - - - - tp_dealloc tp_print tp_getattr tp_setattr tp_compare tp_repr
- - - tp_hash tp_call tp_str tp_getattro tp_setattro - - - tp_traverse
tp_clear tp_richcompare - tp_iter tp_iternext - - - - - tp_descr_get tp_descr_set
- tp_init tp_alloc tp_new tp_free tp_is_gc - - - - - tp_del
'''.split()) if name != '-'}
# (Type-record word offset, protocol table's sequence of ABI field spellings.)
PROTOCOL = {
    'tp_as_number': (0x30, 'nb_', '''add subtract multiply divide remainder divmod power
        negative positive absolute nonzero invert lshift rshift and xor or coerce int long float
        oct hex inplace_add inplace_subtract inplace_multiply inplace_divide inplace_remainder
        inplace_power inplace_lshift inplace_rshift inplace_and inplace_xor inplace_or
        floor_divide true_divide inplace_floor_divide inplace_true_divide index'''.split()),
    'tp_as_sequence': (0x34, 'sq_', 'length concat repeat item slice ass_item ass_slice contains inplace_concat inplace_repeat'.split()),
    'tp_as_mapping': (0x38, 'mp_', 'length subscript ass_subscript'.split()),
    'tp_as_buffer': (0x50, 'bf_', 'getreadbuffer getwritebuffer getsegcount getcharbuffer'.split()),
}


class Mismatch(ValueError):
    pass


def require(ok, message):
    if not ok:
        raise Mismatch(message)


def pinned(blob, expected, description):
    require(sha256(blob).hexdigest() == expected, f'{description}: SHA-256 mismatch')
    return blob


def input_rows(blob):
    # Count actual physical lines, not logical CSV records. All W1 inputs are pinned LF TSV.
    lines = blob.decode('ascii').split('\n')
    require(lines[-1] == '', 'TSV missing final LF')
    columns = lines[0].split('\t')
    require(len(set(columns)) == len(columns), 'duplicate TSV header')
    return [(i, dict(zip(columns, text.split('\t'), strict=True)))
            for i, text in enumerate(lines[1:-1], 2)]


class Image:
    """Range-map preferred VAs to raw PE32/i386 bytes; no memory image or fixups."""
    def __init__(self, raw):
        self.raw = raw
        require(raw[:2] == b'MZ', 'not DOS/PE')
        pe, = struct.unpack_from('<I', raw, 0x3c)
        require(raw[pe:pe + 4] == b'PE\0\0', 'not PE')
        machine, count, _, _, _, opt_size, _ = struct.unpack_from('<HHIIIHH', raw, pe + 4)
        opt = pe + 24
        require(machine == 0x14c and struct.unpack_from('<H', raw, opt)[0] == 0x10b,
                'expected 32-bit x86 PE')
        image_base, = struct.unpack_from('<I', raw, opt + 28)
        self.sections = []
        for i in range(count):
            name, size, rva, raw_size, pos = struct.unpack_from('<8s4I', raw, opt + opt_size + i * 40)
            require(pos + raw_size <= len(raw), 'section beyond file')
            start = image_base + rva
            self.sections.append((name.rstrip(b'\0'), start, start + min(raw_size, size), pos))

    def offset(self, va, length, kinds):
        for name, start, end, pos in self.sections:
            if name in kinds and start <= va and va + length <= end:
                return pos + (va - start)
        raise Mismatch(f'{va:#x}+{length:#x}: not file-backed in {kinds!r}')

    def word(self, va):
        return struct.unpack_from('<I', self.raw, self.offset(va, 4, DATA))[0]

    def name(self, va, spelling):
        require(spelling and all(32 <= ord(c) < 127 and c not in '/\\' for c in spelling),
                'invalid scope spelling')
        expected = spelling.encode('ascii') + b'\0'
        pos = self.offset(va, len(expected), DATA)
        require(self.raw[pos:pos + len(expected)] == expected, f'{va:#x}: tp_name differs from {spelling!r}')


def num(value):
    return int(value, 16) if value else 0


@dataclass(frozen=True)
class Origin:
    scope: str
    target: int
    witness: int
    field: str = ''
    table: int = 0


def catalogue(im, type_rows):
    """Enumerate occupied ABI positions from type data, not from source slot rows."""
    expected = {'slots': {}, 'protocols': {}}
    type_vas = {num(r['type_va']) for _, r in type_rows}
    require(len(type_vas) == len(type_rows), 'duplicate type record')
    metas = [num(r['type_va']) for _, r in type_rows if r['type'] == 'type']
    require(len(metas) == 1, 'missing or ambiguous recorded metatype')
    meta, = metas
    for line, row in type_rows:
        a, name = num(row['type_va']), row['type']
        tag = f'types:{line} {name}'
        require(a % 4 == 0 and im.offset(a, 0xc0, DATA) == num(row['file_offset']), tag + ': record layout/offset')
        require(im.word(a + 4) == meta, tag + ': ob_type is not recorded metatype')
        name_va = im.word(a + 0x0c)
        require(name_va == num(row['name_va']), tag + ': tp_name pointer')
        im.name(name_va, name)
        flags = im.word(a + 0x54)
        require(flags == num(row['flags']) and im.word(a + 0x10) == int(row['basic_size'])
                and im.word(a + 0x14) == int(row['item_size']), tag + ': flags or sizes')
        require(row['focus'] in ('0', '1'), tag + ': invalid focus flag')
        for slot, delta in DIRECT.items():
            cell = a + delta
            f = im.word(cell)
            require(f == num(row[slot]), tag + ': ' + slot)
            if f:
                im.offset(f, 1, TEXT)
                expected['slots'][a, slot] = Origin(name, f, cell)
        for field, (delta, prefix, descriptors) in PROTOCOL.items():
            table = im.word(a + delta)
            require(table == num(row[field]), tag + ': ' + field)
            if not table or row['focus'] != '1':
                continue
            for i, suffix in enumerate(descriptors):
                # The nb_index tail cell is only present when advertised by this type ABI.
                if prefix == 'nb_' and suffix == 'index' and not (flags & (1 << 17)):
                    continue
                cell = table + i * 4
                f = im.word(cell)
                if f:
                    im.offset(f, 1, TEXT)
                    expected['protocols'][a, prefix + suffix] = Origin(name, f, cell, field, table)
    return expected


def derive(im, rows):
    expected = catalogue(im, rows['types'])
    out = bytearray(HEADER)
    counts = Counter()
    # Source lexicographic, then physical line order; each input row has one role.
    for source, role in (('protocols', 'protocol'), ('slots', 'slot')):
        pending = expected[source]
        for line, row in rows[source]:
            a, slot = num(row['type_va']), row['slot']
            tag = f'{source}:{line} {a:#x}:{slot}'
            key = (a, slot)
            require(key in pending, tag + ': duplicate, unoccupied or unsupported slot')
            o = pending.pop(key)
            require(row['type'] == o.scope and num(row['target_va']) == o.target
                    and num(row['cell_va']) == o.witness, tag + ': scope, target or witness differs')
            if source == 'slots':
                require(num(row['offset']) == o.witness - a, tag + ': direct field position')
                require(num(row['target_file_offset']) == im.offset(o.target, 1, TEXT), tag + ': target file offset')
                raw_cell = row['cell_file_offset']
            else:
                require(row['table_field'] == o.field and num(row['table_va']) == o.table,
                        tag + ': protocol table identity')
                raw_cell = row['file_offset']
            require(num(raw_cell) == im.offset(o.witness, 4, DATA), tag + ': cell file offset')
            out.extend(f'{source}\t{line}\t{o.scope}\t{slot}\t{role}\t{o.target:#x}\t{o.witness:#x}\n'.encode('ascii'))
            counts[source] += 1
        require(not pending, f'{source}: {len(pending)} occupied positions absent from source')
    return bytes(out), counts


def compare(expected, actual):
    if actual != expected:
        a = actual.splitlines(keepends=True)
        b = expected.splitlines(keepends=True)
        idx = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
        raise Mismatch(f'labels bytes differ at physical output line {idx + 1}')


def historical_protocols(protocols, anchors, refusals):
    # W22's misleadingly named `owner` column contains a type-record VA, NOT an entry.
    remaining = {(num(r['target_va']), num(r['cell_va']), num(r['type_va'])):
                 (r['slot'], r['table_field']) for _, r in protocols}
    require(len(remaining) == len(protocols), 'ambiguous protocol triple')
    counts = Counter()
    for is_anchor, records in ((True, anchors), (False, refusals)):
        for line, row in records:
            key = num(row['entry']), num(row['witness']), num(row['owner'])
            require(key in remaining, f'historical protocol row {line}: target/cell/type triple')
            names = remaining.pop(key)
            if is_anchor:
                require(row['role'] == 'protocol', 'historical root is not protocol')
                counts['candidate-only'] += 1
            else:
                require(names == (row['slot'], row['table_field']), 'historical protocol field differs')
                counts[row['reason']] += 1
    require(not remaining, 'protocol records absent from W22 anchor/refusal partition')
    return counts


def historical_context(root, rows):
    def get(path):
        return input_rows(pinned((root / W22 / path).read_bytes(), W22_PINS[path], path))

    entry_vas = {num(r['entry_va']) for _, r in get('export/functions.tsv')}
    for source in ('slots', 'protocols'):
        targets = [num(r['target_va']) for _, r in rows[source]]
        print(f'W22 exact entries ({source}): {sum(x in entry_vas for x in targets)}/{len(targets)} rows; '
              f'{len(set(targets) & entry_vas)}/{len(set(targets))} distinct')
    counts = historical_protocols(rows['protocols'], get('output/ProtocolRoots/anchors.tsv'),
                                  get('output/ProtocolRoots/refusals.tsv'))
    print('W22 partition:', ' '.join(f'{k}={n}' for k, n in sorted(counts.items())))


def self_test():
    # Entirely invented PE-shaped bytes. No guest instructions, artifact copies or disk writes.
    base = 0x10000000
    text, strings, data = (base + x for x in (0x1000, 0x3000, 0x5000))
    raw = bytearray(0x800)
    raw[:2] = b'MZ'
    struct.pack_into('<I', raw, 0x3c, 0x80)
    raw[0x80:0x84] = b'PE\0\0'
    struct.pack_into('<HHIIIHH', raw, 0x84, 0x14c, 3, 0, 0, 0, 0xe0, 0)
    struct.pack_into('<H', raw, 0x98, 0x10b)
    struct.pack_into('<I', raw, 0x98 + 28, base)
    for i, section in enumerate(((b'.text', 0x30, 0x1000, 0x100, 0x200),
                                 (b'.rdata', 0x70, 0x3000, 0x100, 0x300),
                                 (b'.data', 0x500, 0x5000, 0x400, 0x400))):
        struct.pack_into('<8s4I', raw, 0x178 + i * 40, *section)
    # Two distinct type records and a metatype. Both origins reference the same text byte;
    # both types also explicitly reference the very same protocol table. No target body.
    raw[0x300:0x311] = b'type\0Mint\0Violet\0'
    rows = {'types': [], 'slots': [], 'protocols': []}
    f, table = text + 3, data + 0x280
    for i, (name, name_offset) in enumerate((('type', 0), ('Mint', 5), ('Violet', 10))):
        a, pos = data + i * 0xc0, 0x400 + i * 0xc0
        struct.pack_into('<I', raw, pos + 4, data)
        struct.pack_into('<I', raw, pos + 12, strings + name_offset)
        record = dict.fromkeys((*DIRECT.keys(), *PROTOCOL.keys()), '')
        record.update(type=name, type_va=hex(a), focus=str(int(i != 0)), name_va=hex(strings + name_offset),
                      file_offset=hex(pos), basic_size='0', item_size='0', flags='0x0')
        rows['types'].append((i + 2, record))
        if not i:
            continue
        struct.pack_into('<I', raw, pos + 0x48, f)
        struct.pack_into('<I', raw, pos + 0x38, table)
        record.update(tp_getattro=hex(f), tp_as_mapping=hex(table))
        rows['slots'].append((i + 1, dict(type=name, type_va=hex(a), target_va=hex(f),
                    slot='tp_getattro', offset='0x48', cell_va=hex(a + 0x48),
                    cell_file_offset=hex(pos + 0x48), target_file_offset='0x203')))
        rows['protocols'].append((i + 1, dict(type=name, type_va=hex(a), target_va=hex(f),
                    slot='mp_subscript', cell_va=hex(table + 4), file_offset='0x684',
                    table_va=hex(table), table_field='tp_as_mapping')))
    struct.pack_into('<I', raw, 0x684, f)
    image = Image(raw)
    expected = (HEADER + b'protocols\t2\tMint\tmp_subscript\tprotocol\t0x10001003\t0x10005284\n'
        b'protocols\t3\tViolet\tmp_subscript\tprotocol\t0x10001003\t0x10005284\n'
        b'slots\t2\tMint\ttp_getattro\tslot\t0x10001003\t0x10005108\n'
        b'slots\t3\tViolet\ttp_getattro\tslot\t0x10001003\t0x100051c8\n')
    compare(expected, derive(image, rows)[0])
    n = 0

    def rejects(label, fn):
        nonlocal n
        try:
            fn()
        except Mismatch:
            n += 1
        else:
            raise Mismatch(f'self-test unexpectedly accepted {label}')

    def changed(source, index, fields):
        variants = rows[source].copy()
        line, row = variants[index]
        variants[index] = line, row | fields
        return rows | {source: variants}

    for label, source, index, fields in (
            ('swapped type spelling', 'slots', 0, {'type': 'Violet'}),
            ('stale raw spelling', 'types', 2, {'type': 'Viole'}),
            ('substituted tp_name pointer', 'types', 1, {'name_va': hex(strings + 10)}),
            ('neighbor record with same target', 'slots', 0, {'cell_va': hex(data + 0x180 + 0x48)}),
            ('record instead of cell', 'slots', 0, {'cell_va': hex(data + 0xc0)}),
            ('adjacent direct field', 'slots', 0, {'slot': 'tp_setattro'}),
            ('direct target rounded to entry', 'slots', 0, {'target_va': hex(text)}),
            ('offset mismatched with slot', 'slots', 0, {'offset': '0x4c'}),
            ('RVA as cell file offset', 'slots', 0, {'cell_file_offset': '0x5108'}),
            ('RVA as target file offset', 'slots', 0, {'target_file_offset': '0x1003'}),
            ('wrong protocol position', 'protocols', 0, {'slot': 'mp_length'}),
            ('read table pointer, not table cell', 'protocols', 0, {'cell_va': hex(data + 0xc0 + 0x38)}),
            ('adjacent table', 'protocols', 0, {'table_va': hex(table + 4)}),
            ('wrong table kind', 'protocols', 0, {'table_field': 'tp_as_sequence'}),
            ('protocol target differs', 'protocols', 0, {'target_va': hex(text + 4)}),
            ('wrong record target column', 'types', 1, {'tp_getattro': hex(text + 1)}),
            ('absent focus membership', 'types', 1, {'focus': '0'})):
        rejects(label, lambda: derive(image, changed(source, index, fields)))
    for source in ('slots', 'protocols'):
        rejects(source + ' deleted alias', lambda: derive(image, rows | {source: rows[source][:-1]}))
        rejects(source + ' duplicate origin', lambda: derive(image, rows | {source: rows[source] * 2}))
    # Mutate only fictional bytes here; check contradictions even with all input labels untouched.
    for label, offset, value in (('bad ob_type', 0x4c4, data + 0xc0),
                                ('detached protocol', 0x4f8, table + 4),
                                ('changed table word', 0x684, f + 1),
                                ('changed direct word', 0x508, f + 1)):
        mutant = raw.copy()
        struct.pack_into('<I', mutant, offset, value)
        rejects(label, lambda: derive(Image(mutant), rows))
    rejects('raw padding beyond virtual text', lambda: image.offset(text + 0x30, 1, TEXT))
    rejects('virtual data beyond raw', lambda: image.word(data + 0x400))
    rejects('straddling end of section', lambda: image.word(data + 0x3ff))
    rejects('digest changed', lambda: pinned(b'fiction2', sha256(b'fiction1').hexdigest(), 'test'))
    rejects('foreign role', lambda: compare(expected, expected.replace(b'\tprotocol\t', b'\tslot\t')))
    rejects('CRLF', lambda: compare(expected, expected.replace(b'\n', b'\r\n')))
    rejects('padded hex', lambda: compare(expected, expected.replace(b'0x1', b'0x01')))
    # The historical tables must retain both aliases; a type record was never a function owner.
    anchors = [(2, {'entry': hex(f), 'witness': hex(table + 4), 'owner': hex(data + 0xc0), 'role': 'protocol'})]
    refusals = [(2, {'entry': hex(f), 'witness': hex(table + 4), 'owner': hex(data + 0x180),
                     'slot': 'mp_subscript', 'table_field': 'tp_as_mapping', 'reason': 'invented-hold'})]
    history = historical_protocols(rows['protocols'], anchors, refusals)
    require(history == {'candidate-only': 1, 'invented-hold': 1}, 'synthetic history partition')
    rejects('entry as enclosing type', lambda: historical_protocols(rows['protocols'],
            [(2, anchors[0][1] | {'owner': hex(f)})], refusals))
    rejects('history deduplicated by target', lambda: historical_protocols(rows['protocols'], anchors, []))
    rejects('history promoted wrong slot', lambda: historical_protocols(rows['protocols'], anchors,
            [(2, refusals[0][1] | {'slot': 'mp_length'})]))
    print(f'synthetic aliases and canonical serialization OK; {n} negative controls rejected')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--history', action='store_true', help='also compare pinned W22 data, never filter on it')
    parser.add_argument('--self-test', action='store_true', help='synthetic-only controls, no file access')
    parser.add_argument('--verify', type=Path, metavar='LABELS_PATH')
    parser.add_argument('--emit', type=Path, metavar='NEW_PATH')
    args = parser.parse_args()
    if args.self_test:
        if args.verify or args.emit or args.history:
            parser.error('--self-test is synthetic-only')
        return self_test()
    pe = Image(pinned((args.root / PE_PATH).read_bytes(), PE_SHA, PE_PATH))
    rows = {k: input_rows(pinned((args.root / TABLE_DIR / (k + '.tsv')).read_bytes(), v, k))
            for k, v in TABLE_SHAS.items()}
    labels, counts = derive(pe, rows)
    if args.history:
        historical_context(args.root, rows)
    if args.verify:
        compare(labels, args.verify.read_bytes())
    if args.emit:
        with args.emit.open('xb') as dst:
            dst.write(labels)
    print(' '.join(f'{k}={v}' for k, v in counts.items()), f'rows={sum(counts.values())}',
          f'sha256={sha256(labels).hexdigest()}')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, KeyError, struct.error) as exc:
        sys.exit(f'ERROR: {exc}')
