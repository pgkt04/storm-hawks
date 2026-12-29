"""Certify one EBX import prefix, never grant the MSVCR80 slot globally.

The caller (generate.emit) already pins image, body map, complete listing and
selector stream. Independently pin the joined byte/IR/selector rows here, so
that neither a shifted selector index nor a stale review TSV suffices. No
P-Code execution. The second CALL EBX is a *negative* witness, not a grant.
"""
import csv
import gzip
import hashlib
import json

BASE = 0x400000
PARENT, ENTRY, END = 0x88f100, 0x623e00, 0x624125
LOAD, FIRST, SECOND, KILL = 0x623e3e, 0x623e4f, 0x623f00, 0x623f11
LITERAL, SLOT, IMPORT = 0x8a86a8, 0x8a46b0, 'MSVCR80.dll!strchr'
GRANTS_SHA = '0248174e09b6efc488ee1da0fdde7c4aff9d6b7cd415d00e30f9d0cdb972bf55'
INDEX_SHA = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
LITERAL_SHA = '4d84f727024113e0f99bb91e5855dca3726df637077b262fbeb546bbe9ae94fe'
BODY_SHA = {ENTRY: '8b7df088a06eef65ab2f5b28c8063d08c4a917b3fc21859adb752efe4f8c6725',
            PARENT: 'bfd1ea267451e66cf6d863295f751086fb50f8f7e0a9d4fe304e794a29d7e820'}
RAM = ['space', 'ram', 0]
ESP, EBX, EBP = (['register', n, 4] for n in (16, 12, 20))
DOWN = ['INT_SUB', ESP, [ESP, ['const', 4, 4]]]


def require(ok, why):
    if not ok:
        raise ValueError('strchr: ' + why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def selected_rows(export, image, spans):
    """Return {pc: (raw listing, hex bytes, selector bytes, selector offset)}."""
    source = export / 'indexed/sho.text.jsonl.gz'
    index = source.with_suffix('.gz.tsv').read_bytes()
    require(digest(index) == INDEX_SHA, 'band index')
    rows = {}
    with source.open('rb') as data, source.with_suffix('.gz.widths').open('rb') as side:
        for r in csv.DictReader(index.decode('ascii').splitlines(), delimiter='\t'):
            base = int(r['band_va'], 16)
            wanted = [(lo, hi) for lo, hi in spans if lo < base + 65536 and hi > base]
            if not wanted:
                continue
            data.seek(int(r['file_offset']))
            raw = gzip.decompress(data.read(int(r['compressed_bytes'])))
            origin, count = int(r['widths_offset']), int(r['widths_bytes'])
            side.seek(origin)
            widths = side.read(count)
            pos = 0
            for line in raw.splitlines():
                pc = int(line[1:line.index(b',')])
                end = pos + line.count(b'["space",')
                if any(lo <= pc < hi for lo, hi in wanted):
                    row = json.loads(line)
                    code = image[pc - BASE:pc - BASE + row[1]]
                    require(pc not in rows, 'duplicate instruction')
                    rows[pc] = row, code.hex(), list(widths[pos:end]), origin + pos
                pos = end
            require(pos == count == len(widths), 'selector coverage')
    return rows


def call_record(pc, reg):
    tmp = ['unique', 388864, 4]
    return ([pc, 2, 'CALL', [['COPY', tmp, [['register', reg, 4]]], DOWN,
                            ['STORE', None, [RAM, ESP, ['const', pc + 2, 4]]],
                            ['CALLIND', None, [tmp]]]], bytes((0xff, 0xd0 + reg // 4)).hex(), [8])


def push_record(pc, raw, tmp_id, value):
    tmp = ['unique', tmp_id, 4]
    return ([pc, len(raw) // 2, 'PUSH', [['COPY', tmp, [value]], DOWN,
                                       ['STORE', None, [RAM, ESP, tmp]]]], raw, [8])


def check_call(rows, push, call):
    require(rows[push][:3] == push_record(push, '6a2f', 543488, ['const', 47, 4]), 'slash push')
    require(rows[push + 2][:3] == push_record(push + 2, '55', 267520, EBP), 'source push')
    require(rows[call][:3] == call_record(call, 12), 'CALL EBX return, stack or selector')
    reg = ['register', 24, 4]
    require(rows[call + 2][:3] == ([call + 2, 2, 'MOV', [['COPY', reg, [['register', 0, 4]]]]],
                                    '8bf0', []), 'EAX result')
    row, raw, widths, _ = rows[call + 4]
    require(row[:3] == [call + 4, 3, 'ADD'] and raw == '83c408' and not widths and
            [op for op in row[3] if op[1] == ESP] == [['INT_ADD', ESP, [ESP, ['const', 8, 4]]]],
            'cdecl cleanup')


def certify(rows):
    """Validate both operands of the loop; only the leading straight prefix is closed."""
    for start, stop in ((ENTRY, END), (PARENT, 0x88f125)):
        body = [v[:3] for pc, v in sorted(rows.items()) if start <= pc < stop]
        pc = start
        for row, code, widths in body:
            require(row[0] == pc and len(code) == 2 * row[1], 'body coverage')
            pc += row[1]
        require(pc == stop and digest(json.dumps(body, separators=(',', ':')).encode()) == BODY_SHA[start],
                'joined byte/operand/selector witness')
    require(rows[0x88f102][:3] == push_record(0x88f102, '68a8868a00', 544512, ['const', LITERAL, 4]),
            'literal producer')
    require(rows[0x623416][:3] == ([0x623416, 1, 'RET', [
        ['LOAD', ['register', 644, 4], [RAM, ESP]], ['INT_ADD', ESP, [ESP, ['const', 4, 4]]],
        ['RETURN', None, [['register', 644, 4]]]]], 'c3', [8]), 'intervening return form')
    require(rows[LOAD][:3] == ([LOAD, 6, 'MOV', [['COPY', EBX, [['ram', SLOT, 4]]]]],
                                '8b1db0468a00', []), 'EBX definition')
    require(rows[0x623e36][0][3] == [
        ['INT_ADD', ['unique', 30208, 4], [['const', 112, 4], ESP]],
        ['LOAD', ['unique', 94720, 4], [RAM, ['unique', 30208, 4]]],
        ['COPY', EBP, [['unique', 94720, 4]]]], 'EBP source')
    # The only pre-invoke stores after the two pushes are provably above both arguments.
    for pc, delta, reg in ((0x623e47, 44, 28), (0x623e4b, 32, 0)):
        require(rows[pc][0][3] == [
            ['INT_ADD', ['unique', 30208, 4], [['const', delta, 4], ESP]],
            ['COPY', ['unique', 41728, 4], [['register', reg, 4]]],
            ['STORE', None, [RAM, ['unique', 30208, 4], ['unique', 41728, 4]]]], 'argument spill')
    check_call(rows, 0x623e44, FIRST)
    check_call(rows, 0x623efd, SECOND)
    touches = [pc for pc, (row, _, _, _) in sorted(rows.items()) if LOAD <= pc <= KILL and
               any(v and v[0] == 'register' and v[1] < 16 and 12 < v[1] + v[2]
                   for _, out, ins in row[3] for v in [out, *ins])]
    require(touches == [LOAD, FIRST, SECOND, KILL] and rows[KILL][1] == '33db' and
            rows[KILL][0][3][2] == ['INT_XOR', EBX, [EBX, EBX]], 'EBX lifetime')


def review(export, image, owner, thunks, imports, denied):
    require(imports.get(SLOT) == IMPORT, 'import identity')
    require(digest(image[LITERAL - BASE:LITERAL - BASE + 11]) == LITERAL_SHA, 'read-only literal')
    spans = [(PARENT, 0x88f125), (ENTRY, END), (0x623416, 0x623417)]
    for (start, stop), home in zip(spans, (PARENT, ENTRY, 0x6233b0)):
        require(home not in thunks and all(owner(pc) == home for pc in range(start, stop)), 'owner')
    require(not any(pc in denied for pc in (LOAD, FIRST)), 'offline checkpoint')
    rows = selected_rows(export, image, spans)
    certify(rows)
    return rows


def collect(export, image, layout, imports, denied, raw):
    # Only the generator calls this, after checking its complete pinned inputs.
    # Keep the temporary approval out of the direct-import services dictionary.
    import import_flow
    review(export, image, layout.owner, layout.thunks, imports, denied)
    return import_flow.plan(raw, GRANTS_SHA, image, layout, imports, {SLOT: 'string_search'})
