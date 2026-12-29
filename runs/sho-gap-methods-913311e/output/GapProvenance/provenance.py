"""Read-only W42 registration proof; not a control-transfer authorization."""
import argparse
import csv
import hashlib
import io
import json
import struct
from collections import Counter, defaultdict
from pathlib import Path

W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
W39 = 'runs/sho-source-labels-913311e/'
W41 = 'runs/sho-player-method-913311e/'
W42 = 'runs/sho-gap-methods-913311e/'
PE = 'Storm Hawks Sky Race/dev/game/sho.exe'
GAPS = 'runs/sho-backward-methods-913311e/generated/gaps.tsv'
PINS = {
    PE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    GAPS: '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
    W41+'INDEX.json': '6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb',
    W41+'generated/generated.json': '3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068',
    W41+'generated/sites.tsv': '237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915',
    W41+'export/functions.tsv': '662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c',
    W39+'labels.tsv': '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27',
    W39+'checks/locations38.tsv': '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a',
    W42+'seeds.tsv': '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f',
    W42+'trial/index.json': '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
    W42+'trial/packets.jsonl': '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
    W1+'types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    W1+'dispatch.tsv': '5701f8fc2da3a532c8722fd0dcc84928cc829fa8ec4dc03d82b8190e008608aa',
    W1+'registry-parents.tsv': 'b791cf9d64a2101e5e3284da9400c8d66fbc0a1e3cf1ba4c511ae8632aa58a5a',
    W1+'members.tsv': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    W1+'slots.tsv': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
    W1+'protocols.tsv': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
}


def require(ok, why):
    if not ok:
        raise ValueError(why)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def pinned(root, name):
    b = (root / name).read_bytes()
    require(sha(b) == PINS[name], 'unsealed '+name)
    return b


def rows(root, name):
    return csv.DictReader(io.TextIOWrapper(io.BytesIO(pinned(root, name)), encoding='ascii', newline=''), delimiter='\t')


def number(x):
    return int(x, 0)


def unique(items, field):
    out = {}
    for row in items:
        key = row[field]
        require(key not in out, 'duplicate '+field+' '+key)
        out[key] = row
    return out


class Image:
    def __init__(self, raw):
        self.raw = raw
        nt, = struct.unpack_from('<I', raw, 60)
        sig, machine, count, size, magic = struct.unpack_from('<4sHH12xH2xH', raw, nt)
        require((sig, machine, magic) == (b'PE\0\0', 332, 267), 'not expected PE32')
        base, = struct.unpack_from('<I', raw, nt+52)
        self.sections = {}
        for i in range(count):
            tag, virtual, rva, length, start = struct.unpack_from('<8sIIII', raw, nt+24+size+40*i)
            self.sections[tag.rstrip(b'\0').decode()] = (base+rva, start, min(length, virtual), length)

    def offset(self, va, size, section):
        origin, start, mapped, _ = self.sections[section]
        delta = va-origin
        require(0 <= delta and delta+size <= mapped, f'{section} raw bounds {va:#x}')
        return start+delta

    def word(self, va, section='.data'):
        return struct.unpack_from('<I', self.raw, self.offset(va, 4, section))[0]

    def string(self, va, name):
        data = name.encode('ascii') + b'\0'
        require(self.raw.startswith(data, self.offset(va, len(data), '.rdata')), f'name mismatch {va:#x}')

    def source(self, off):
        for name, (va, start, mapped, length) in self.sections.items():
            delta = off-start
            if 0 <= delta and delta+4 <= length:
                return name, va+delta if delta+4 <= mapped else None
        return 'unmapped_or_cross_section', None


SLOTS = {'tp_repr': 0x2c, 'tp_hash': 0x3c, 'tp_richcompare': 0x64, 'tp_dealloc': 0x18}
TABLES = {
    'tp_as_number': (0x30, {'nb_negative': 0x1c, 'nb_positive': 0x20, 'nb_nonzero': 0x28}),
    'tp_as_sequence': (0x34, {'sq_item': 12, 'sq_slice': 16, 'sq_ass_item': 20}),
    'tp_as_mapping': (0x38, {'mp_length': 0, 'mp_subscript': 4}),
}


def type_proof(im, t):
    va, name = number(t['type_va']), number(t['name_va'])
    require(im.offset(va, 0xc0, '.data') == number(t['file_offset']), 'type file position')
    require(not va % 4 and number(t['base_cell_va']) == va+0x80, 'type alignment/base cell')
    header = (1, 0xa15380, 0, name, number(t['basic_size']), number(t['item_size']))
    require(all(im.word(va+4*i) == value for i, value in enumerate(header)), 'static type header')
    require(im.word(va+0x54) == number(t['flags']) and im.word(va+0x80) == number(t['base_va'] or '0'), 'flags/base')
    im.string(name, t['type'])
    return va


def slot_proof(im, t, row, va, field, name, cell, entry):
    require(number(row['type_va']) == va and number(row['cell_va']) == cell, 'foreign type/cell')
    if field:
        require(field in TABLES and name in TABLES[field][1], 'unreviewed protocol')
        offset, slots = TABLES[field]
        table = im.word(va+offset)
        require(table == number(t[field]) == number(row['table_va']) and table % 4 == 0, 'protocol pointer')
        require(table+slots[name] == cell, 'protocol index')
        require(number(row['file_offset']) == im.offset(cell, 4, '.data'), 'protocol file offset')
        return va+offset, table, slots[name]
    require(name in SLOTS and va+SLOTS[name] == cell and number(row['offset']) == SLOTS[name], 'direct slot index')
    require(number(t[name]) == entry and number(row['cell_file_offset']) == im.offset(cell, 4, '.data'), 'direct type cell')
    require(number(row['target_file_offset']) == im.offset(entry, 1, '.text'), 'slot target offset')
    return None, va, SLOTS[name]


def descriptor(im, base, name, entry, flags):
    require(base % 4 == 0 and im.word(base+4) == entry, 'descriptor target')
    require(im.word(base+8) == flags == 1 and im.word(base+12) == 0, 'descriptor flags/doc')
    native = im.word(base)
    im.string(native, 'py_'+name)
    return native


def method_proof(im, t, row, va, registry, dispatch, entry, name, base):
    require(row['registry_class'] == 'method_registry' and row['native_name'] == 'py_'+name, 'method key/native name')
    native = descriptor(im, base, name, entry, number(row['method_flags']))
    getter, key, anchor = (number(row[k]) for k in ('getter_va', 'name_va', 'map_va'))
    require(registry['map_anchor'] == t['type'] == dispatch['type'] and anchor == number(dispatch['map_va']), 'map identity')
    require(im.word(number(registry['crt_cell_va']), '.rdata') == number(registry['initializer_va']), 'CRT anchor')
    names = number(registry['name_registry_va'])
    require(names == anchor+40, 'name registry')
    require(number(dispatch['type_va']) == va and number(dispatch['slot_cell_va']) == va+0x48, 'wrapper cell')
    require(im.word(va+0x48) == number(t['tp_getattro']) == number(dispatch['wrapper_va']), 'wrapper identity')
    if dispatch['route'] == 'vtable':
        vt = number(dispatch['vtable_va'])
        path = list(map(number, dispatch['vptr_path'].split(' > ')))
        require(dispatch['vptr_witness_kind'] == 'tp_new_path' and path[0] == im.word(va+0x9c) == number(t['tp_new']), 'creation witness')
        require(im.word(path[-1]+2, '.text') == vt and number(dispatch['vtable_cell_va']) == vt+4 and
                number(dispatch['vtable_slot_offset']) == 4 and im.word(vt+4, '.rdata') == number(dispatch['target_va']), 'vtable lookup metadata')
    else:
        require(dispatch['route'] == 'direct', 'unknown map witness')
    im.string(key, name)
    helper = number(row['name_helper_call_va'])
    fields = ((number(row['key_push_va'])+1, key), (number(row['getter_literal_va'])+1, getter),
              (number(row['setter_literal_va'])+1, number(row['setter_va'])),
              (number(row['map_load_va'])+1, anchor), (number(dispatch['map_load_va'])+1, anchor),
              (helper-9, key), (helper-4, names))
    for address, expected in fields:
        require(im.word(address, '.text') == expected, f'registration literal {address:#x}')
    require(getter != entry and getter != number(row['setter_va']), 'accessor ambiguity')
    kinds = {'plain_pointer': (4,), 'pointer_with_adjustment': (11, 29)}
    require(row['pair_kind'] in kinds, 'unknown getter record layout')
    refs = tuple(getter+d for d in kinds[row['pair_kind']])
    require(refs[0]+4 == number(row['method_creator_call_va']), 'descriptor site')
    require(all(im.word(r, '.text') == base for r in refs), 'descriptor literal')
    return dict(key_va=hex(key), native_name=row['native_name'], native_name_va=hex(native), flags=row['method_flags'],
                map_va=hex(anchor), map_consumers=registry['dispatch_consumers'], get_route=dispatch['route'],
                wrapper=hex(number(dispatch['wrapper_va'])), wrapper_map_literal=hex(number(dispatch['map_load_va'])+1),
                key_literal=hex(fields[0][0]), getter_literal=hex(fields[1][0]), writer_map_literal=hex(fields[3][0]),
                registry_key_literal=hex(helper-9), getter=hex(getter), descriptor_literals=','.join(map(hex, refs))), refs


def registrations(root, im, seeds):
    loc = unique(rows(root, W39+'checks/locations38.tsv'), 'target')
    gaps = {number(key) for key, r in loc.items() if r['status'] == 'gap' and not (r['owner'] or r['band'] or r['line'])}
    require(gaps == set(seeds) and sum(r['status']=='gap' for r in loc.values()) == len(gaps), 'gap target set')
    labels, accessors = Counter(), {}
    for r in rows(root, W39+'labels.tsv'):
        if number(r['target']) in gaps:
            labels[tuple(r.values())] += 1
        if r['source'] == 'members' and r['role'] in ('getter','setter_diagnostic'):
            k = (r['line'], r['role'])
            require(k not in accessors, 'duplicate accessor')
            accessors[k] = (r['scope'],r['name'],r['target'],r['witness'])
    types = unique(rows(root, W1+'types.tsv'), 'type')
    registry = unique(rows(root, W1+'registry-parents.tsv'), 'map_va')
    dispatch = unique((r for r in rows(root, W1+'dispatch.tsv') if r['operation']=='get'), 'type')
    evidence, metadata, known, cells = [], {}, {}, defaultdict(list)
    require(im.word(0xa15384) == 0xa15380, 'metatype self')
    # Reverse join from all W1 records, not from seed cell or line guesses.
    for source, role in [('members', 'method'), ('protocols', 'protocol'), ('slots', 'slot')]:
        for line, row in enumerate(rows(root, W1+source+'.tsv'), 2):
            method = role == 'method'
            entry = number((row['method_va'] if method else row['target_va']) or '0')
            if entry not in gaps:
                continue
            scope, name, witness = ((row['map_anchor'], row['name'], number(row['methoddef_va'])) if method else
                                    (row['type'], row['slot'], number(row['cell_va'])))
            key = (source, str(line), scope, name, role, hex(entry), hex(witness))
            require(labels[key] == 1, 'missing/duplicate W39 record '+str(key))
            del labels[key]
            cell = witness+4 if method else witness
            require(cell % 4 == 0 and im.word(cell) == entry, 'registration cell')
            cells[entry].append(cell)
            for i in range(16 if method else 4):
                require(witness+i not in metadata, 'registration record overlap')
                metadata[witness+i] = (entry, witness)
            t = types[scope]
            va = type_proof(im, t)
            item = dict(entry=hex(entry), cell=hex(cell), cell_file=hex(im.offset(cell, 4, '.data')),
                        target_file=hex(im.offset(entry, 1, '.text')), source=source, line=str(line), scope=scope,
                        name=name, role=role, witness=hex(witness), type_va=hex(va), type_name_va=hex(number(t['name_va'])))
            if method:
                require(row['setter_evidence'] == 'read_only_diagnostic', 'setter is not diagnostic')
                for tag, prefix in [('getter','getter'), ('setter_diagnostic','setter')]:
                    expected = (scope, name, hex(number(row[prefix+'_va'])), hex(number(row[prefix+'_literal_va'])))
                    require(accessors.get((str(line), tag)) == expected, 'W39 accessor role')
                record, refs = method_proof(im, t, row, va, registry[row['map_va']], dispatch[scope], entry, name, witness)
                item.update(record)
                for i, ref in enumerate(refs):
                    known[im.offset(ref, 4, '.text')] = (witness, 'getter_primary' if not i else 'getter_secondary')
            else:
                field = row.get('table_field', '')
                require(bool(field) == (role == 'protocol'), 'slot kind')
                link, table, index = slot_proof(im, t, row, va, field, name, cell, entry)
                item.update(table_field=field, table_link=hex(link) if link else '', table=hex(table), field_offset=hex(index))
                if field:
                    roots = [(other['type'], f) for other in types.values() for f in (*TABLES,'tp_as_buffer')
                             if other[f] and number(other[f]) == table]
                    require(roots == [(scope, field)], 'shared protocol root')
                    if table == cell:
                        known[im.offset(link, 4, '.data')] = (table, 'type_table_link')
            evidence.append(item)
    require(not labels, 'unmatched W39 origins')
    for entry, row in seeds.items():
        require(row['cells'] == ','.join(map(hex, sorted(cells[entry]))), 'incomplete registration cells')
    evidence.sort(key=lambda x: (number(x['entry']), number(x['cell'])))
    return evidence, metadata, known


def geometry(root, im, seeds):
    index = json.loads(pinned(root, W42+'trial/index.json'))
    require(index['authorized'] is False and index['rollback_verified'] is True, 'trial state')
    for field, name in [('gaps', GAPS), ('image', PE), ('seeds', W42+'seeds.tsv'), ('packets', W42+'trial/packets.jsonl')]:
        require(index[field] == PINS[name], 'trial binding '+field)
    bodies = {number(k):v for k,v in index['bodies'].items()}
    require(bodies.keys() == seeds.keys(), 'trial starts')
    grouped = defaultdict(list)
    for e, row in seeds.items():
        grouped[number(row['gap'])].append(e)
    for r in rows(root, GAPS):
        start, end = number(r['start']), number(r['end_exclusive'])
        if start not in grouped:
            continue
        first = im.offset(start, end-start, '.text')
        require(end-start == number(r['bytes']) and sha(memoryview(im.raw)[first:first+end-start]) == r['sha256'], 'live gap bytes')
        entries = grouped.pop(start)
        for e, limit in zip(entries, entries[1:]+[end]):
            require(start <= e < limit <= end and number(seeds[e]['limit']) == limit and number(seeds[e]['end']) == end, 'seed boundary')
    require(not grouped, 'missing old gap')
    reasons = defaultdict(set)
    body = {}
    for e, rec in bodies.items():
        if not (rec['complete'] is True and rec['contained'] is True):
            reasons[e].add('incomplete_or_outside')
        last = None
        for lo, hi in rec['ranges']:
            require(lo < hi and (lo == e if last is None else lo > last), 'trial ranges')
            if hi > number(seeds[e]['limit']):
                reasons[e].add('outside_seed_limit')
            for va in range(lo, hi):
                require(va not in body, 'trial overlap')
                body[va] = e
            last = hi
        require(last is not None, 'empty body')
    require(set(reasons) == {0x721040}, 'unexpected trial containment')
    for r in rows(root, W39+'labels.tsv'):
        target = number(r['target'])
        if target in body and target != body[target]:
            reasons[body[target]].add('interior_label')
    with (root / (W42+'trial/packets.jsonl')).open('rb') as stream:
        require(hashlib.file_digest(stream, 'sha256').hexdigest() == index['packets'], 'stale trial packets')
    return bodies, body, reasons


def check_prior_sites(stream, expected_hash, evidence):
    forbidden = {r['entry'].encode('ascii') for r in evidence}
    expected = {}
    for r in evidence:
        if r['role'] != 'method':
            continue
        for address in map(number, r['descriptor_literals'].split(',')):
            expected[hex(address-1).encode()] = (b'PUSH', b'native', b'', b'')
            expected[hex(address+4).encode()] = (b'CALL', b'stop', b'0x6f94a0', b'call-unowned-resume')
    count = len(expected)
    dig = hashlib.sha256()
    for line in stream:
        dig.update(line)
        pc = line[:line.index(b'\t')]
        require(pc not in forbidden, 'seed already a prior site')
        if pc in expected:
            _, width, _, owner, mnemonic, kind, target, reason = line.rstrip(b'\n').split(b'\t')
            require(width == b'5' and not owner and (mnemonic,kind,target,reason) == expected.pop(pc), 'prior getter case')
    require(not expected and dig.hexdigest() == expected_hash, 'missing/stale prior cases')
    return count


def prior(root, evidence):
    index = json.loads(pinned(root, W41+'INDEX.json'))
    cat = json.loads(pinned(root, W41+'generated/generated.json'))
    require(index['input_sha256'] == PINS[PE] and index['integrity']['generated/generated.json'] == PINS[W41+'generated/generated.json'], 'prior index')
    require(index['integrity']['generated/sites.tsv'] == cat['files']['sites.tsv'] == PINS[W41+'generated/sites.tsv'], 'prior sites binding')
    require(cat['inputs']['functions'] == PINS[W41+'export/functions.tsv'] and cat['files']['gaps.tsv'] == PINS[GAPS], 'prior gap or owner binding')
    for name, pin in [('generated/gaps.tsv', PINS[GAPS]), ('export/functions.tsv', PINS[W41+'export/functions.tsv'])]:
        with (root/W41/name).open('rb') as f:
            require(hashlib.file_digest(f, 'sha256').hexdigest() == pin, 'stale predecessor '+name)
    with (root/W41/'generated/sites.tsv').open('rb') as f:
        return check_prior_sites(f, cat['files']['sites.tsv'], evidence)


def contacts(im, seeds, metadata, known, body, reasons):
    # All LE32 windows, including unaligned and unmapped. Body references in
    # .text are screened separately by the ingress pair, not cleared here.
    cell_off = {im.offset(number(c), 4, '.data'):e for e, r in seeds.items() for c in r['cells'].split(',')}
    data = memoryview(im.raw)
    hits = []
    for phase in range(4):
        for i, (value,) in enumerate(struct.iter_unpack('<I', data[phase:len(data)-(len(data)-phase)%4])):
            if value not in metadata and value not in body:
                continue
            off = phase+4*i
            section, at = im.source(off)
            if value in metadata:
                e, origin = metadata[value]
                kind = 'metadata'
                if off in known and known[off][0] == value:
                    _, status = known.pop(off)
                else:
                    status = 'unresolved_metadata_word'
            elif section != '.text':
                e = origin = body[value]
                kind = 'body'
                if cell_off.get(off) == value == e:
                    del cell_off[off]
                    continue
                status = 'unresolved_noncode_word'
            else:
                continue
            if status.startswith('unresolved_'):
                reasons[e].add(status)
            hits.append(dict(entry=hex(e), kind=kind, base=hex(origin), delta=hex(value-origin), value=hex(value),
                             source_file=hex(off), section=section, source_va=hex(at) if at is not None else '', status=status))
    require(not known and not cell_off, 'missing named literal')
    hits.sort(key=lambda r: (number(r['entry']), number(r['source_file'])))
    return hits


def table(items):
    cols = dict.fromkeys(k for r in items for k in r)
    buf = io.StringIO()
    writer = csv.DictWriter(buf, fieldnames=cols, delimiter='\t', lineterminator='\n')
    writer.writeheader()
    writer.writerows(items)
    return buf.getvalue().encode('ascii')


def roster(bodies, reasons):
    return b'entry\tranges\n' + b''.join((hex(e)+'\t'+';'.join(f'{lo:08x}-{hi-1:08x}' for lo,hi in bodies[e]['ranges'])+'\n').encode('ascii')
                                         for e in sorted(bodies) if not reasons.get(e))


def check_subset(raw, digest, eligible):
    require(sha(raw) == digest, 'subset seal')
    lines = iter(eligible.splitlines(keepends=True))
    selected = iter(raw.splitlines(keepends=True))
    require(next(selected, None) == next(lines), 'subset header')
    for line in selected:
        require(line in lines, 'not a canonical ordered eligible subset')


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--write', action='store_true')
    p.add_argument('--approved', type=Path)
    p.add_argument('--approved-sha')
    args = p.parse_args()
    require(bool(args.approved) == bool(args.approved_sha), 'approved path and hash required together')
    im = Image(pinned(args.root, PE))
    seeds = {number(k):v for k,v in unique(rows(args.root, W42+'seeds.tsv'), 'entry').items()}
    require(len(seeds) == 125 and list(seeds) == sorted(seeds), 'trial order')
    evidence, metadata, known = registrations(args.root, im, seeds)
    old = prior(args.root, evidence)
    bodies, body, reasons = geometry(args.root, im, seeds)
    pure = roster(bodies, reasons)
    hits = contacts(im, seeds, metadata, known, body, reasons)
    held = [dict(entry=hex(e), reasons=';'.join(sorted(reasons[e]))) for e in sorted(reasons)]
    proposed = roster(bodies, reasons)
    files = {'origins.tsv':table(evidence), 'contacts.tsv':table(hits), 'held.tsv':table(held), 'proposed.tsv':proposed}
    report = dict(origins=len(evidence), roles=Counter(r['role'] for r in evidence), types=len({r['scope'] for r in evidence}),
                  starts=len(seeds), prior_getter_sites=old, pure_contained_sha=sha(pure), contacts=Counter(r['status'] for r in hits), held=len(held),
                  proposed=len(seeds)-len(held), files={k:sha(v) for k,v in files.items()})
    if args.approved:
        raw = args.approved.read_bytes()
        check_subset(raw, args.approved_sha, proposed)
        report['subset_rows'] = raw.count(b'\n')-1
    if args.write:
        for name, data in files.items():
            out = Path(__file__).with_name(name)
            if out.exists():
                require(out.read_bytes() == data, 'existing artifact differs '+name)
            else:
                with out.open('xb') as f:
                    f.write(data)
    print(json.dumps(report, sort_keys=True))


if __name__ == '__main__':
    main()
