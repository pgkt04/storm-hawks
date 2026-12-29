"""Literal .text tables preceding held named-root cuts. Never map or select an arm."""
from collections import defaultdict
from hashlib import sha256
import json
import struct

from detached import bindings, ensure, gap_packets
from mixed_views import indexed
from listing import tail_windows


HEADER = 'pc\towner\tcmp\tja\tdefault\tload\tsource_reg\tindex_reg\tlimit\ttable\tremap\ttargets\tselectors\troots\n'
PATTERN = (('CMP', 'native'), ('JA', 'branch'), ('MOVZX', 'native'), ('JMP', 'stop'))
BASE = gap_packets.BASE


def fields(load, jump):
    """Unprefixed dword addressing and scale-four indirect literal slots only."""
    (_, size, form, ops), raw, tape = load
    ensure(form == 'MOVZX' and len(raw) == size == 7 and raw[:2] == b'\x0f\xb6' and
           raw[2] >> 6 == 2 and raw[2] & 7 != 4 and tape == b'\x04', 'different byte load')
    source, index = 4*(raw[2] & 7), 4*((raw[2] >> 3) & 7)
    remap = int.from_bytes(raw[3:], 'little')
    address, byte = ['unique', 26624, 4], ['unique', 94208, 1]
    ram = ['space', 'ram', 0]
    ensure(ops == [['INT_ADD', address, [['register', source, 4], ['const', remap, 4]]],
                   ['LOAD', byte, [ram, address]], ['INT_ZEXT', ['register', index, 4], [byte]]],
           'byte operand mismatch')
    (_, size, form, ops), raw, tape = jump
    ensure(form == 'JMP' and len(raw) == size == 7 and index != 16 and
           raw[:3] == bytes([0xff, 0x24, 0x85 | index << 1]) and tape == b'\x04', 'different indirect operand')
    table = int.from_bytes(raw[3:], 'little')
    scaled, ptr, value = ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
    ensure(ops == [['INT_MULT', scaled, [['register', index, 4], ['const', 4, 4]]],
                   ['INT_ADD', ptr, [['const', table, 4], scaled]], ['LOAD', value, [ram, ptr]],
                   ['BRANCHIND', None, [value]]], 'indirect graph mismatch')
    return source, index, table, remap


def literals(gap_start, gap, table, remap, limit):
    ensure(gap_start <= table < remap and table % 4 == remap % 4 == 0 and
           0 <= limit < 256 and remap+limit+1 <= gap_start+len(gap), 'table spans not contained in one gap')
    words = [v for v, in struct.iter_unpack('<I', gap[table-gap_start:remap-gap_start])]
    selectors = gap[remap-gap_start:remap-gap_start+limit+1]
    ensure(set(selectors) == set(range(len(words))), 'different literal selector domain')
    return words, selectors


def guard(check, branch, source):
    (_, size, form, ops), raw, tape = check
    ensure(form == 'CMP' and size == len(raw) and not tape, 'missing compare')
    reg = ['register', source, 4]
    if size == 3 and raw[:2] == bytes([0x83, 0xf8+source//4]) and raw[2] < 128:
        limit = raw[2]
        ensure(ops[0][0] == 'COPY' and ops[0][2] == [reg], 'compare source changed')
        reg = ops[0][1]
        ops = ops[1:]
    else:
        ensure(size == 5 and raw[0] == 0x3d and source == 0, 'unreviewed compare form')
        limit = int.from_bytes(raw[1:], 'little')
    args = [reg, ['const', limit, 4]]
    ensure(len(ops) == 9 and ops[0] == ['INT_LESS', ['register', 512, 1], args] and
           ops[2][0] == 'INT_SUB' and ops[2][2] == args and
           ops[4] == ['INT_EQUAL', ['register', 518, 1], [ops[2][1], ['const', 0, 4]]], 'different bound operands')
    row, raw, tape = branch
    ensure(row[2] == 'JA' and row[3][0][0] == 'BOOL_OR' and
           row[3][0][2] == [['register', 512, 1], ['register', 518, 1]] and
           row[3][1][0] == 'BOOL_NEGATE' and row[3][1][2] == [row[3][0][1]], 'missing unsigned guard')
    return limit, tail_windows.transfer(row, tape, raw)


def emit(payload, folder, frontier):
    """Only the observed four-instruction suffixes of the existing graph are eligible."""
    suffixes = defaultdict(list)
    for root, report in json.loads(frontier)['roots'].items():
        for cut in report['first_stops']:
            if cut['reason'] == 'indirect-or-local-branch' and len(cut['path']) >= 4:
                suffixes[tuple(int(p, 16) for p in cut['path'][-4:])].append(int(root, 16))
    bands = {path[-1] & ~65535 for path in suffixes}
    sites = {}
    for band in bands:
        for row in bindings.rows((folder/f'bands/{band:08x}.tsv').read_bytes()):
            sites[int(row['va'], 16)] = row
    selected = {path: roots for path, roots in suffixes.items() if all(pc in sites for pc in path) and
                tuple((sites[pc]['mnemonic'], sites[pc]['kind']) for pc in path) == PATTERN}
    requested = {pc for path in selected for pc in path}
    image = bindings.checked(bindings.RUNS.parent/'Storm Hawks Sky Race/dev/game/sho.exe', bindings.IMAGE)
    records = {}
    for pc, line, tape in indexed({p & ~65535 for p in requested}):
        if pc in requested:
            item = json.loads(line)
            records[pc] = item, image[pc-BASE:pc-BASE+item[1]], tape
    ensure(requested == records.keys(), 'incomplete original suffix evidence')
    data, offset, gaps = payload('unlisted.bin'), 0, []
    for row in bindings.rows(payload('gaps.tsv')):
        start, end = int(row['start'], 16), int(row['end_exclusive'], 16)
        gaps.append((start, end, offset, row['sha256']))
        offset += end-start
    ensure(offset == len(data), 'wrong packed gap extent')
    sections = json.loads(payload('image_data.json'))['sections']
    result = [HEADER]
    for path in sorted(selected, key=lambda k: k[-1]):
        cmp_pc, ja, load, pc = path
        owner = sites[pc]['owner']
        ensure(owner and all(sites[p]['owner'] == owner for p in path) and
               all(p+records[p][0][1] == q for p, q in zip(path, path[1:])), 'noncontiguous remap guard')
        source, index, table, remap = fields(records[load], records[pc])
        limit, default = guard(records[cmp_pc], records[ja], source)
        gap = next((g for g in gaps if g[0] <= table < g[1]), None)
        ensure(gap, 'no unlisted data interval')
        lo, hi, pos, digest = gap
        block = data[pos:pos+hi-lo]
        ensure(block == image[lo-BASE:hi-BASE] and sha256(block).hexdigest() == digest,
               'original table bytes changed')
        ensure(all(int(s['va'], 16) >= hi or int(s['va'], 16)+s['virtual_size']+s['page_padding_bytes'] <= lo
                   for s in sections), 'guest image covers unlisted data')
        words, selectors = literals(lo, block, table, remap, limit)
        ensure(sites[ja]['target'] == hex(default) and all(sites.get(t, {}).get('owner') == owner
               for t in (default, *words)), 'foreign or non-case table word')
        fields_hex = (pc, int(owner, 16), cmp_pc, ja, default, load, source, index, limit, table, remap)
        result.append('\t'.join([*map(hex, fields_hex), ','.join(map(hex, words)), selectors.hex(),
                                ','.join(map(hex, sorted(set(selected[path]))))])+'\n')
    return ''.join(result).encode('ascii')
