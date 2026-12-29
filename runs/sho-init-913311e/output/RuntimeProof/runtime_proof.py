"""Scoped W5 evidence checks. Static layout arithmetic, not a guest interpreter or grant."""
import argparse
import csv
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path


FUNCTIONS = 'e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e'
INDEX = '87ada2d5afdd7a49ee16db03969c08181fc8996d96db2f3b7edae0c3202a9265'
IMPORTS = '95fcd62539f1e6bcf51b8edd17527e022d4dfec4c95a639463503ff78d000d63'
PAGES = 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8'
LIST = 'sho.text.jsonl.gz'
# owner, begin, exclusive end; no claim about any omitted body or path.
REGIONS = ((0x401730, 0x401730, 0x40174a), (0x694ce9, 0x694ce9, 0x694d35),
           (0x694ce9, 0x694ec2, 0x694ec8), (0x694faa, 0x694faa, 0x694fb4),
           (0x69557c, 0x69557c, 0x6955c1), (0x6955c1, 0x6955c1, 0x6955d5),
           (0x695766, 0x695766, 0x6957fa))
# direct IAT calls: service, argument words, bytes written through argument 0, EAX contract
SERVICES = {0x69579b: ('system_filetime', 1, 8, 'void'),
            0x6957a7: ('process_id', 0, 0, 'u32'),
            0x6957af: ('thread_id', 0, 0, 'u32'),
            0x6957b7: ('tick_count', 0, 0, 'u32'),
            0x6957c3: ('performance_counter', 1, 8, 'BOOL'),
            0x694d01: ('startup_info', 1, 68, 'void'),
            0x694d27: ('interlocked_compare_exchange', 3, 4, 'old-dword')}
DIRECT = {0x694faa: 0x695766, 0x694cf0: 0x69557c, 0x694ec2: 0x6955c1}
RAM = ['space', 'ram', 0]
SP = ['register', 16, 4]
BP = ['register', 20, 4]
FS = ['register', 0x110, 4]
IP = ['register', 0x284, 4]
FOUR = ['const', 4, 4]


def need(condition, reason):
    if not condition:
        raise ValueError(reason)


def checked(path, expected):
    raw = path.read_bytes()
    need(sha256(raw).hexdigest() == expected, f'identity: {path.name}')
    return raw


def tsv(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def scoped(export):
    owners = {owner for owner, _, _ in REGIONS}
    rows = {int(row['entry_va'], 16): row for row in tsv(checked(export / 'functions.tsv', FUNCTIONS))
            if int(row['entry_va'], 16) in owners}
    root = export / 'indexed'
    index = json.loads(checked(root / 'index.json', INDEX))
    name = LIST + '.tsv'
    bands = {int(r['band_va'], 16): r for r in tsv(checked(root / name, index['artifacts'][name]))}
    selected = {}
    with (root / LIST).open('rb') as src:
        for band in sorted({start & ~0xffff for _, start, _ in REGIONS}):
            row = bands[band]
            src.seek(int(row['file_offset']))
            member = src.read(int(row['compressed_bytes']))
            need(sha256(member).hexdigest() == index['bands'][row['band_va']], 'band identity')
            for line in gzip.decompress(member).splitlines():
                pc = int(line[1:line.index(b',')])
                if any(start <= pc < end for _, start, end in REGIONS):
                    need(pc not in selected, 'duplicate instruction')
                    selected[pc] = json.loads(line)
    count = 0
    for owner, start, end in REGIONS:
        row = rows[owner]
        spans = [tuple(int(v, 16) for v in span.split('-')) for span in row['inclusive_ranges'].split(';')]
        need(row['thunk'] == '0' and any(lo <= start < end <= hi + 1 for lo, hi in spans), 'owner')
        pc = start
        while pc < end:
            need(pc in selected and 1 <= selected[pc][1] <= 15, f'incomplete {pc:#x}')
            pc += selected[pc][1]
            count += 1
        need(pc == end, 'partial instruction')
    need(count == len(selected), 'overlapping instructions')
    return selected, index


def bindings(repo):
    raw = checked(repo / 'runs/sho-wave2-913311e/output/ImportPolicy/sites.tsv', IMPORTS)
    imports = {int(r['iat_va'], 16): (r['module'], r['name']) for r in tsv(raw)
               if (r['image'], r['view'], r['table'], r['kind']) == ('sho.exe', 'disk', 'import', 'name')}
    result = {}
    for r in tsv((repo / 'tools/lift/whole/services.tsv').read_bytes()):
        slot = int(r['slot'], 16)
        need(imports.get(slot) == (r['module'], r['name']), 'import identity')
        need(slot not in result and r['service'] not in result.values(), 'duplicate service')
        result[slot] = r['service']
    return result


def transfers(rows, slots):
    calls = {pc for pc, row in rows.items() if row[2] == 'CALL'}
    need(calls == DIRECT.keys() | SERVICES.keys(), 'missing or extra call')
    found = {}
    for pc in sorted(calls):
        _, width, _, ops = rows[pc]
        resume = pc + width
        need(resume in rows, 'unlisted resume')
        saves = [['INT_SUB', SP, [SP, FOUR]], ['STORE', None, [RAM, SP, ['const', resume, 4]]]]
        if pc in DIRECT:
            expected = saves + [['CALL', None, [['ram', DIRECT[pc], 4]]]]
            need(width == 5 and ops == expected, f'direct call {pc:#x}')
        else:
            need(width == 6 and len(ops) == 4, 'service shape')
            slot = ops[0][2][0][1]
            tmp = ['unique', 0x5ef00, 4]
            expected = [['COPY', tmp, [['ram', slot, 4]]], *saves, ['CALLIND', None, [tmp]]]
            need(ops == expected and slots.get(slot) == SERVICES[pc][0], f'service {pc:#x}')
            found[pc] = slot
    rets = {pc for pc, row in rows.items() if row[2] == 'RET'}
    need(rets == {0x401749, 0x694ec7, 0x6955c0, 0x6955d4, 0x6957f9}, 'return inventory')
    for pc in rets:
        need(rows[pc][1:] == [1, 'RET', [['LOAD', IP, [RAM, SP]], ['INT_ADD', SP, [SP, FOUR]],
                                        ['RETURN', None, [IP]]]], 'not a plain dword RET')
    need(rows[0x694faf][1:] == [5, 'JMP', [['BRANCH', None, [['ram', 0x694ce9, 4]]]]], 'tail entry')
    return found


def dword_load(row, base, offset, dest):
    ops = row[3]
    addr, val = ops[0][1], ops[1][1]
    need(row[2] == 'MOV' and addr[0] == val[0] == 'unique' and addr[2] == val[2] == 4 and addr != val
         and ops == [['INT_ADD', addr, [base, ['const', offset, 4]]], ['LOAD', val, [RAM, addr]],
                     ['COPY', ['register', dest, 4], [val]]], 'thread dependency')


def check_windows(rows, slots, pages):
    # Static equations conditional on balanced predecessor calls; not a path selection.
    lo, top = 0x100000, 0x200000
    dword_load(rows[0x694d15], FS, 0x18, 0)
    dword_load(rows[0x694d1b], ['register', 0, 4], 4, 24)
    dword_load(rows[0x401735], FS, 0x2c, 4)
    need(rows[0x694d1e][3] == [['COPY', ['register', 28, 4], [['const', 0xa74b14, 4]]]], 'lock')
    for pc, source in ((0x694d23, ['const', 0, 4]), (0x694d25, ['register', 24, 4]),
                       (0x694d26, ['register', 28, 4]), (0x694ce9, ['const', 0x58, 4])):
        need(rows[pc][2] == 'PUSH' and rows[pc][3][0][2] == [source], 'stack argument')
    data, = [s for s in pages['sections'] if s['name'] == '.data']
    base = int(data['va'], 16)
    need(data['rights'] == 'read_write' and base + data['initialized_bytes'] <= 0xa74b14
         and 0xa74b18 <= base + data['virtual_size'], 'lock not in zero-filled RW data')
    # CALL + saved EBP; 16 bytes locals and 3 saved GPRs on the service-containing arm.
    clock_bp = top - 8
    clock_sp = clock_bp - 16 - 12
    # PUSH size, PUSH table, CALL. Seven pushes in helper, then one-word RET.
    size = rows[0x694ce9][3][0][2][0][1]
    opening = top - 12
    relocated = opening - 28 - size
    body_sp, body_bp = relocated + 4, opening + 8
    need(rows[0x6955a7][3][0][2] == [BP, ['const', 0xfffffff8, 4]] and body_bp - 8 == opening,
         'return copy origin')
    need(rows[0x6955d0][3] == [['COPY', SP, [BP]]] and rows[0x6955d3][2] == 'PUSH', 'close origin')
    outputs = {0x69579b: (0x695797, -8), 0x6957c3: (0x6957bf, -16), 0x694d01: (0x694cfd, -104)}
    windows = []
    for pc, (name, words, width, eax) in SERVICES.items():
        early = pc >= 0x695766
        after = clock_sp if early else body_sp
        ceiling = top - 4 if early else top
        pointer = after - 4 * words
        pending = pointer - 4
        need(lo <= pending < pointer <= after <= ceiling, 'stack window exceeds ceiling')
        output = None
        if pc in outputs:
            lea, offset = outputs[pc]
            need(rows[lea][2] == 'LEA' and rows[lea][3][0][2] == [BP, ['const', offset & 0xffffffff, 4]],
                 'output address')
            need(rows[pc-1][2] == 'PUSH' and rows[pc-1][3][0][2] == [['register', 0, 4]], 'output push')
            addr = (clock_bp if early else body_bp) + offset
            low, high = (clock_bp - 16, clock_bp) if early else (opening - 8 - size, body_bp - 24)
            need(after <= low <= addr < addr + width <= high, 'service output overlaps saved state')
            output = [hex(addr), hex(addr + width)]
        elif width:
            need(pc == 0x694d27 and width == 4 and top <= base, 'unreviewed output')
            output = ['0xa74b14', '0xa74b18']
        windows.append(dict(pc=hex(pc), service=name, iat=hex(slots[pc]), esp=hex(pointer),
                            pending=hex(pending), resume=hex(pc + 6), pop=words * 4,
                            after=hex(after), ceiling=hex(ceiling), output=output, eax=eax))
    return dict(services=windows, open_shadow=hex(opening), open_ret=hex(relocated),
                close_shadow_if_balanced=hex(body_sp - 4), close_ret_if_balanced=hex(body_bp),
                root_ret_read_if_balanced=hex(top), root_shadow=False)


def seek_window(src, start, end):
    # Binary-search the sorted TSV; do not walk the rest of the program.
    lo, hi = 0, src.seek(0, 2)
    while hi - lo > 4096:
        mid = (lo + hi) // 2
        src.seek(mid)
        src.readline()
        line = src.readline()
        if line and int(line.split(b'\t', 1)[0], 16) < start:
            lo = mid
        else:
            hi = mid
    src.seek(lo)
    src.readline()
    for line in src:
        pc = int(line.split(b'\t', 1)[0], 16)
        if pc >= end:
            break
        if pc >= start:
            yield pc, line.decode('ascii').rstrip('\r\n').split('\t')


def check_site(row, owner, fields):
    pc, width, mnemonic, ops = row
    kind, target, reason = 'native', '', ''
    if pc in SERVICES:
        kind = 'service'
    elif pc in DIRECT:
        kind, target = 'call', hex(DIRECT[pc])
    elif mnemonic == 'RET':
        kind = 'ret'
    elif ops[-1][0] in ('BRANCH', 'CBRANCH'):
        kind, target = 'branch', hex(ops[-1][2][0][1])
    elif pc == 0x401735:
        kind, reason = 'stop', 'unknown-thread-field'
    need(fields == [hex(pc), str(width), str(len(ops)), hex(owner), mnemonic, kind, target, reason],
         f'generated site disagrees at {pc:#x}')


def check_generated(root, rows, slots):
    checked(root / 'image_data.json', PAGES)
    names = {int(r['slot'], 16): r['module'] + '!' + r['name']
             for r in tsv((root.parents[2] / 'tools/lift/whole/services.tsv').read_bytes())}
    seen = set()
    for r in tsv((root / 'services.tsv').read_bytes()):
        pc = int(r['va'], 16)
        if pc in rows:
            need(pc in slots and pc not in seen and r['service'] == SERVICES[pc][0]
                 and r['import'] == names[slots[pc]], 'generated service identity')
            seen.add(pc)
    need(seen == slots.keys(), 'missing generated service')
    with (root / 'sites.tsv').open('rb') as src:
        for owner, start, end in REGIONS:
            cursor = start
            for pc, fields in seek_window(src, start, end):
                need(pc == cursor, 'missing or duplicated generated site')
                check_site(rows[pc], owner, fields)
                cursor += rows[pc][1]
            need(cursor == end, 'truncated generated window')


def proof(repo):
    rows, index = scoped(repo / 'runs/sho-bringup-913311e/export')
    slots = transfers(rows, bindings(repo))
    check_generated(repo / 'runs/sho-bringup-913311e/generated', rows, slots)
    pages = json.loads(checked(repo / 'runs/sho-whole-913311e/generated/image_data.json', PAGES))
    need(pages['image_sha256'] == index['sha256'], 'image identity')
    return dict(scope='conditional static frame constraints only', grants=[], instructions=len(rows),
                client=index['sha256'], index=INDEX, functions=FUNCTIONS, imports=IMPORTS, pages=PAGES,
                **check_windows(rows, slots, pages))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    args = parser.parse_args()
    print(json.dumps(proof(args.repo), indent=2))
