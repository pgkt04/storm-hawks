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


ALT_LITERAL = 0x8ab010
# (inclusive start, exclusive end, ordinary owner, SHA of [IR, bytes, selectors,
# absolute selector index] for every row). The WinMain snippet identifies an
# address producer, not a grant of its App constructor, call or return.
ALT_SPANS = (
    (0x4015f3, 0x401616, 0x4014b0, 'baebe9da6d04f545872fd32ab968ca57243a659e771b6b887dda1203c4457619'),
    (0x42f170, 0x42f1ab, 0x42f170, 'd91ffd1a335452e02331ff956843b9e773805c15958b81a0aeb67c6c8dd64dc0'),
    (0x6233b0, 0x623417, 0x6233b0, 'c1bb96edd329b31696ab9871da790fbbb4b8b28ff8f2ef40c66f188ae2460abd'),
)


def certify_alternate(rows, literal):
    """Static origin of the alternate first use; does not assert a helper return."""
    def check(ok, label):
        if not ok:
            raise ValueError('strchr alternate: ' + label)

    check(literal == b'Device\0', 'exact seven-byte literal')
    eax, ecx, esp = (['register', i, 4] for i in (0, 4, 16))
    ram, four = ['space', 'ram', 0], ['const', 4, 4]
    down = ['INT_SUB', esp, [esp, four]]
    for pc, tmp, src in (
        (0x42f174, 267520, ['register', 12, 4]), (0x42f175, 267520, ['register', 24, 4]),
        (0x42f176, 543488, ['const', 0, 4]), (0x42f184, 544512, ['const', ALT_LITERAL, 4]),
        (0x42f189, 543488, ['const', 0, 4]), (0x42f1a2, 267520, eax),
    ):
        value = ['unique', tmp, 4]
        check(rows[pc][0][3] == [['COPY', value, [src]], down, ['STORE', None, [ram, esp, value]]] and
              rows[pc][2] == [8], f'push source or selector at {pc:#x}')
    for pc, target in ((0x401600, 0x42b310), (0x401611, 0x42f170), (0x42f19d, 0x6233b0),
                       (0x42f1a3, 0x623e00)):
        check(rows[pc][0] == [pc, 5, 'CALL', [down, ['STORE', None, [ram, esp, ['const', pc + 5, 4]]],
                                               ['CALL', None, [['ram', target, 4]]]]] and rows[pc][2] == [8],
              f'call, resume or selector at {pc:#x}')
    tmp = ['unique', 26624, 4]
    local = [['INT_ADD', tmp, [['register', 20, 4], ['const', 0xfffffa58, 4]]], ['COPY', ecx, [tmp]]]
    check(rows[0x4015f3][0][3] == rows[0x401607][0][3] == local, 'WinMain local address')
    check(rows[0x623402][0] == [0x623402, 5, 'MOV', [['COPY', eax, [['const', 0xa67c08, 4]]]]],
          'normal-tail EAX object')
    def overlaps_eax(node):
        return node is not None and node[0] == 'register' and node[2] > 0 and node[1] < 4 and node[1] + node[2] > 0
    for pc, (row, _, _, _) in rows.items():
        if 0x623402 < pc <= 0x623416:
            check(not any(overlaps_eax(v) for _, out, ins in row[3] for v in (out, *ins)),
                  f'normal-tail EAX alias at {pc:#x}')
    controls = [(pc, op, src[0]) for pc, (row, _, _, _) in sorted(rows.items()) if 0x6233b0 <= pc <= 0x623416
                for op, _, src in row[3] if op in ('CALL', 'CALLIND', 'CALLOTHER', 'BRANCH', 'BRANCHIND', 'CBRANCH', 'RETURN')]
    check(controls == [(0x6233db, 'CBRANCH', ['ram', 0x623402, 4]), (0x6233f0, 'CALL', ['ram', 0x623340, 4]),
                       (0x6233fa, 'CALL', ['ram', 0x694c8c, 4]), (0x623416, 'RETURN', ['register', 644, 4])],
          'normal helper exits; calls are not presumed to return')
    for lo, hi, _, expected in ALT_SPANS:
        body = [v for pc, v in sorted(rows.items()) if lo <= pc < hi]
        check(hashlib.sha256(json.dumps(body, separators=(',', ':')).encode('ascii')).hexdigest() == expected,
              f'byte/IR/selector/offset witness {lo:#x}')


def review(export, image, owner, thunks, imports, denied):
    require(imports.get(SLOT) == IMPORT, 'import identity')
    require(digest(image[LITERAL - BASE:LITERAL - BASE + 11]) == LITERAL_SHA, 'read-only literal')
    spans = [(PARENT, 0x88f125), (ENTRY, END), *((lo, hi) for lo, hi, _, _ in ALT_SPANS)]
    for (start, stop), home in zip(spans, (PARENT, ENTRY, *(home for _, _, home, _ in ALT_SPANS))):
        require(home not in thunks and all(owner(pc) == home for pc in range(start, stop)), 'owner')
    require(not any(pc in denied for pc in (LOAD, FIRST)), 'offline checkpoint')
    rows = selected_rows(export, image, spans)
    certify(rows)
    certify_alternate(rows, image[ALT_LITERAL - BASE:ALT_LITERAL - BASE + 7])
    return rows


def collect(export, image, layout, imports, denied, raw):
    # Only the generator calls this, after checking its complete pinned inputs.
    # Keep the temporary approval out of the direct-import services dictionary.
    import import_flow
    review(export, image, layout.owner, layout.thunks, imports, denied)
    return import_flow.plan(raw, GRANTS_SHA, image, layout, imports, {SLOT: 'string_search'})
