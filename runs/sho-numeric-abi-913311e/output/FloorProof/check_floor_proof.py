"""Offline W25 binary64 call-site proof; no guest instructions or generated code run."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict, deque
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent / 'tools/lift/whole'))
import floor_calls as producer

W25 = Path('runs/sho-allocation-sites-913311e')
W22 = Path('runs/sho-script-owners-913311e/export')
INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
CTORS = 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe'
HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\n'
BASE = 0x400000
THUNK = 0x69521e
FLOOR, CEIL = 0x8a45f8, 0x8a45ac
SLOTS = {FLOOR: 'MSVCR80.dll!floor', CEIL: 'MSVCR80.dll!ceil'}
# Each value is (next CALL, target, complete typed tail SHA through CALL).
STACK_TAILS = {
    0x4ad0de: (0x4ad133, 0x4ac7d0, '24a282331bb029b4f124f96b243867263ab658b70bc2191889963aac70f1a219'),
    0x508d5c: (0x508db1, 0x6a3da0, '62165f19fc8eed1dea67e30517f5d09f30ea8873c4a5e48a09aec96d4588a27e'),
    0x6c7a2f: (0x6c7a83, 0x657050, 'd851cb8ffdcf9a4b626e180ea4888cff9810d8789f08543038d13afafb56e3be'),
}


def check(valid, message):
    if not valid:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pin(path, expected):
    with path.open('rb') as stream:
        check(hashlib.file_digest(stream, 'sha256').hexdigest() == expected, f'unpinned {path}')
    return path


def table(path):
    with path.open('r', encoding='ascii', newline='') as stream:
        yield from csv.DictReader(stream, delimiter='\t')


class Layout:
    def __init__(self, functions):
        self.rows = {int(row['entry_va'], 16): row for row in table(functions)}
        self.thunks = {v for v, row in self.rows.items() if row['thunk'] == '1'}
        spans = sorted((int(pair[:8], 16), int(pair[9:], 16), v) for v, row in self.rows.items()
                       for pair in row['inclusive_ranges'].split(';'))
        self.starts, self.ends, self.owners = zip(*spans)

    def owner(self, v):
        i = bisect_right(self.starts, v) - 1
        return self.owners[i] if i >= 0 and v <= self.ends[i] else 0


def imports(image):
    # The pinned .text/.rdata files use RVA == raw offset. Check this before looking up ILT/IAT.
    pe = struct.unpack_from('<I', image, 60)[0]
    optional = pe + 24
    section = optional + struct.unpack_from('<H', image, pe + 20)[0]
    check(image[pe:pe+4] == b'PE\0\0' and struct.unpack_from('<I', image, optional+28)[0] == BASE, 'PE base')
    for start in (section, section+40):
        rva, size, offset = struct.unpack_from('<III', image, start+12)
        check(rva == offset and size, 'section mapping')
    descriptors, size = struct.unpack_from('<II', image, optional + 104)
    check(descriptors <= 0x606d44 < descriptors + size and (0x606d44 - descriptors) % 20 == 0, 'descriptor')
    ilt, _, _, dll, iat = struct.unpack_from('<5I', image, 0x606d44)
    check((ilt, iat) == (0x60730c, 0x4a44c4) and image.startswith(b'MSVCR80.dll\0', dll), 'CRT')
    out = {}
    for i, slot in ((58, CEIL), (77, FLOOR)):
        ident = struct.unpack_from('<I', image, ilt + 4*i)[0]
        check(BASE + iat + 4*i == slot and struct.unpack_from('<I', image, iat + 4*i)[0] == ident and
              0 < ident < 0x80000000, 'ILT/IAT disagreement')
        out[slot] = 'MSVCR80.dll!' + image[ident+2:image.index(0, ident+2)].decode('ascii')
    check(out == SLOTS, 'wrong named imports')
    return out


def tuple_line(pc, use):
    return '\t'.join((hex(pc), hex(use.owner), hex(pc + (5 if use.target else 6)),
                      hex(use.target) if use.target else '', hex(use.slot), use.service))


def selected(data, candidates, limits):
    check(data.isascii() and data.endswith(b'\n') and b'\r' not in data, 'canonical LF ASCII required')
    header, *rows = data[:-1].decode('ascii').split('\n')
    check(header + '\n' == HEADER, 'approval schema')
    previous, approved = 0, []
    for line in rows:
        a, _, _, _, _, name = line.split('\t')
        pc = int(a, 16)
        check(previous < pc and a == hex(pc), 'PC order or encoding')
        previous = pc
        if name in ('limits_max', 'limits_epsilon'):
            check(limits.get(pc) == line, 'unknown W25 limits identity')
            continue  # independently checked in the limits proof
        check(candidates.get(pc) == line, f'no exact floor/ceil proof at {a}')
        approved.append(pc)
    return approved


def frame(raw):
    """Classify the closed reservation, first ST0 use, cleanup and terminal role by physical bytes."""
    if raw[2] != b'\xdd\x1c\x24':
        return 'no-adjacent-qword'
    if raw[0] != b'\x83\xec\x08':
        return 'no-private-reservation'
    if not raw[1].startswith((b'\xd8\x0d', b'\xd8\x74\x24', b'\xd8\x76')):
        return 'preparation-outside-profile'
    if not raw[4].startswith((b'\xd8\x0d', b'\xd8\x4c\x24', b'\xd8\x4e')):
        return 'not-first-fmul'
    if raw[3] == b'\xff\x15\xac\x45\x8a\x00':
        if raw[1] != b'\xd8\x76\x34' or raw[4:] != [bytes.fromhex(x) for x in
                ('d84e34', '0f57ed', 'f30f10462c', '83c408', '0f2fc5', 'd95c2424')]:
            return 'other-ceil-tail'
        return 'ceil-register'
    if raw[5] != b'\x83\xc4\x08':
        return 'nonlocal-cleanup'
    if (raw[1] == bytes.fromhex('d80d8cb58a00') and raw[4] == bytes.fromhex('d80d88b58a00') and
            raw[6:8] == [bytes.fromhex('d86c2404'), b'\xc3']):
        return 'floor-absolute'
    if (len(raw[1]) == 4 and raw[1][:3] == b'\xd8\x74\x24' and 8 <= raw[1][3] < 128 and
            raw[4] == b'\xd8\x4c' + raw[1][2:] and len(raw[6]) == 4 and
            raw[6][:3] == b'\xd8\x6c\x24' and 4 <= raw[6][3] < 128 and raw[7] == b'\xd9\x5c' + raw[6][2:]):
        return 'floor-stack'
    return 'other-return-chain'


def control(old, new):
    check(len(old) == len(new) == 8 and old[:5] == new[:5] and old[6] == new[6] and old[5] == b'stop' and not new[7] and
          old[6] != b'0x69521e' and b'!ceil' not in old[7] and b'numeric_limits' not in old[7] and
          ((old[4] == b'CALL' and new[5] == b'service' and
            (old[7] == b'call-thunk' or old[7].startswith(b'import:'))) or
           (old[4].startswith(b'F') and old[7] == b'instruction:' + old[4] and new[5] == b'native')),
          f'changed site/control {old[0]!r}')


def census(path, later, image, layout, denied):
    # Keep only short physical windows and the chosen owner prefixes, not a second instruction database.
    calls, holds, frames, limits = Counter(), Counter(), {}, {}
    incoming, prefixes = defaultdict(list), defaultdict(dict)
    targets = set()
    owners = {hex(v).encode(): v for v in producer.WINDOWS}
    ends = {owner:win.limit for owner,win in producer.WINDOWS.items()}
    ends.update({producer.CALLS[pc].owner:next_call+5 for pc,(next_call,_,_) in STACK_TAILS.items()})
    ring = deque(maxlen=10)
    direct = b'\t0x69521e\tcall-thunk\n'
    indirect = b'\timport:MSVCR80.dll!ceil\n'
    with path.open('rb') as sites:
        for line in sites:
            if later is not None and (other := later.readline()) != line:
                control(line.rstrip(b'\n').split(b'\t'), other.rstrip(b'\n').split(b'\t'))
            ring.append(line)
            if b'\t0x' in line:
                cols = line.rstrip(b'\n').split(b'\t')
                owner = owners.get(cols[3])
                if b'numeric_limits' in cols[7]:
                    value = cols[7].split(b'!?')[1].split(b'@')[0].decode('ascii')
                    slot = {'max':0x8a4284, 'epsilon':0x8a42c8}[value]
                    v = int(cols[0], 16)
                    limits[v] = f'{v:#x}\t{cols[3].decode()}\t{v+6:#x}\t\t{slot:#x}\tlimits_{value}'
                if owner and int(cols[0], 16) < ends[owner]:
                    prefixes[owner][int(cols[0], 16)] = cols
                if cols[6]:
                    targets.add(int(cols[6], 16))
                if cols[6] in owners and cols[5] == b'call':
                    source, dst, parent = int(cols[0], 16), owners[cols[6]], int(cols[3], 16)
                    ret = source + 5
                    check(cols[1:3] == [b'5', b'3'] and cols[4] == b'CALL' and parent not in layout.thunks and
                          all(layout.owner(v) == parent and v not in denied for v in range(source, ret+1)) and
                          image.startswith(b'\xe8' + struct.pack('<i', dst-ret), source-BASE), 'bad parent')
                    incoming[dst].append((source, dst, ret))
            if len(ring) != 10 or not ring[3].endswith((direct, indirect)):
                continue
            rows = [r.rstrip(b'\n').split(b'\t') for r in ring]
            pc = int(rows[3][0], 16)
            addresses = [int(r[0], 16) for r in rows]
            raw = [image[v-BASE:v-BASE+int(row[1])] for v, row in zip(addresses, rows)]
            floor = ring[3].endswith(direct)
            calls['floor' if floor else 'ceil'] += 1
            check(raw[3] == (b'\xe8' + struct.pack('<i', THUNK-pc-5) if floor else b'\xff\x15\xac\x45\x8a\x00'),
                  'unmatched operand')
            role = frame(raw) if rows[3][3] else 'orphan'
            if role not in ('floor-absolute', 'floor-stack', 'ceil-register'):
                holds[role] += 1
                continue
            last, clean = (7, 5) if floor else (9, 7)
            owner = int(rows[3][3], 16)
            for i in range(last+1):
                kind = b'stop' if i == 3 else b'ret' if raw[i] == b'\xc3' else b'native'
                check(rows[i][3] == rows[3][3] and rows[i][5] == kind, 'non-private frame')
                if i:
                    check(addresses[i] == addresses[i-1] + len(raw[i-1]), 'untiled frame')
            check(layout.owner(pc) == owner and producer.CALLS[pc].owner == owner, 'owner mismatch')
            frames[pc] = (role, addresses[0], addresses[clean], addresses[last] + len(raw[last]))
        check(later is None or not later.read(1), 'long successor')
    check(calls == {'floor': 104, 'ceil': 20} and frames.keys() == producer.CALLS.keys(), 'changed population')
    check(not incoming[THUNK], 'thunk executable edge')
    for pc, (_, start, _, limit) in frames.items():
        check(all(v not in targets and struct.pack('<I', v) not in image for v in range(start+1, limit)),
              'private frame entered')
        owner = producer.CALLS[pc].owner
        check(limit == producer.WINDOWS[owner].limit and incoming[owner], 'no direct caller or wrong extent')
    return calls, holds, frames, prefixes, incoming, limits


def stack_tail(pc, start, data, z, widths, cursor, ledger, image):
    # These paths reload XMM0, define EAX before the first CMP, reload XMM1
    # at the loop head and define ECX before the next ordinary call.
    last, target, expected = STACK_TAILS[pc]
    end = data.index(f'\n[{last+5},'.encode(), z-1)+1
    graph = data[z:end]
    selectors = b'\x04' * 9 + (b'' if pc == 0x6c7a2f else b'\x08') + b'\x04'*3 + b'\x08'
    check(sha(graph) == expected and widths[cursor:cursor+graph.count(b'["space",')] == selectors,
          'changed volatile frontier')
    for line in graph.splitlines():
        v, length, form, ops = json.loads(line)
        entry = ledger[v]
        check([int(entry[1]), int(entry[2]), entry[4].decode()] == [length,len(ops),form], 'tail row')
        if form.startswith('J'):
            check(entry[5] == b'branch' and start <= int(entry[6],16) <= last, 'tail escape')
        elif v == last:
            check(entry[5:7] == [b'call',hex(target).encode()] and
                  image.startswith(b'\xe8' + struct.pack('<i',target-v-5),v-BASE), 'tail call')
        else:
            check(entry[5] == b'native', 'tail stop')
        for _, _, inputs in ops:
            for space, offset, size in inputs:
                if space == 'register':
                    check(offset+size <= 4 or 12 <= offset < 0x1000 or offset in (0x1200,0x1240),
                          'tail depends on ECX, EDX, x87 or another XMM lane')


def typed(export, image, layout, prefixes, frames):
    listing = pin(export / 'indexed/sho.text.jsonl.gz', LISTING)
    widths = pin(listing.with_suffix('.gz.widths'), WIDTHS).read_bytes()
    bands = {int(row['band_va'],16): row for row in table(pin(listing.with_suffix('.gz.tsv'), BANDS))}
    lookup = {use.owner:pc for pc,use in producer.CALLS.items()}
    with listing.open('rb') as stream:
        for owner, win in producer.WINDOWS.items():
            band = bands[owner & -65536]
            stream.seek(int(band['file_offset']))
            packed = stream.read(int(band['compressed_bytes']))
            check(sha(packed) == win.band, 'wrong member')
            data = gzip.decompress(packed)
            a = data.index(f'\n[{owner},'.encode()) + 1
            z = data.index(b'\n', data.index(f'\n[{win.last},'.encode(), a-1)+1)+1
            cursor = int(band['widths_offset']) + data.count(b'["space",', 0, a)
            graph = data[a:z]
            check(sha(graph) == win.graph and graph.count(b'\n') == win.count and
                  widths[cursor:cursor+graph.count(b'["space",')] == bytes.fromhex(win.selectors), 'typed prefix')
            rows = {}
            for line in graph.splitlines():
                record = json.loads(line)
                v, length, form, ops = record
                end = cursor + line.count(b'["space",')
                rows[v] = record, widths[cursor:end]
                cursor = end
                entry = prefixes[owner][v]
                check([int(entry[1]), int(entry[2]), entry[4].decode()] == [length,len(ops),form], 'row mismatch')
            if owner == THUNK:
                check(rows[THUNK] == ([THUNK,6,'JMP',[['BRANCHIND',None,[['ram',FLOOR,4]]]]],b'') and
                      prefixes[owner][owner][5:] == [b'stop',b'',b'indirect-or-local-branch'], 'thunk changed')
                continue
            pc = lookup[owner]
            use = producer.CALLS[pc]
            if pc in STACK_TAILS:
                stack_tail(pc, win.limit, data, z, widths, cursor, prefixes[owner], image)
            call, selector = rows[pc]
            check(producer.match(producer.CALLS, call, owner, image, layout, selector) == use.service, 'producer mismatch')
            # Graph equality only: a real qword STORE, not two unrelated argument dwords.
            prod, size = rows[pc-3]
            st0 = ['register',4352,10]
            qword = ['unique',43520,8]
            check(size == b'\x04' and prod[2] == 'FSTP' and prod[3][1:3] == [
                ['FLOAT2FLOAT',qword,[st0]], ['STORE',None,[['space','ram',0],['register',16,4],qword]]],
                  'wrong full-width producer')
            consumer = rows[pc + call[1]][0]
            check(consumer[2] == 'FMUL' and consumer[3][-1][:2] == ['FLOAT_MULT',st0] and
                  consumer[3][-1][2][0] == st0, 'not a first ST0 use')
            # There must be a structural route to the reservation without crossing another service/stop.
            todo, seen = [owner], set()
            while todo:
                v = todo.pop()
                if v not in rows or v in seen:
                    continue
                seen.add(v)
                _, length, form, _ = rows[v][0]
                kind, target = prefixes[owner][v][5:7]
                if kind == b'branch':
                    todo.append(int(target,16))
                if kind == b'native' or (kind == b'branch' and form != 'JMP'):
                    todo.append(v + length)
            check(frames[pc][1] in seen and pc in seen, 'owner has no native arrival')


def edges(program, incoming):
    data = program.read_bytes()
    expected = {edge for group in incoming.values() for edge in group}
    actual = set()
    for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)([^}]*)\},$', data, re.M):
        if m[4].startswith(b',&'):
            continue
        target = int(m[2],16)
        if target in producer.WINDOWS:
            edge = (int(m[1],16), target, int(m[3],16))
            check(not m[4] and edge not in actual, 'helper or duplicate incoming edge')
            actual.add(edge)
    check(actual == expected, 'changed ordinary callers')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path.cwd())
    parser.add_argument('--baseline', type=Path)
    parser.add_argument('--baseline-sha')
    parser.add_argument('--approved', type=Path)
    parser.add_argument('--approved-sha')
    a = parser.parse_args()
    check(bool(a.approved) == bool(a.approved_sha) and bool(a.baseline) == bool(a.baseline_sha), 'unpaired pin')
    w25 = a.root / W25
    gen = w25 / 'generated'
    export = a.root / W22
    index = json.loads(pin(w25/'INDEX.json', INDEX).read_bytes())['integrity']
    files = json.loads(pin(gen/'generated.json', index['generated/generated.json']).read_bytes())['files']
    layout = Layout(pin(export/'functions.tsv', FUNCTIONS))
    image = pin(a.root/'Storm Hawks Sky Race/dev/game/sho.exe', CLIENT).read_bytes()
    policy = {int(v,16) for row in table(pin(a.root/'tools/offline/checkpoints.tsv', POLICY)) if row['image']=='sho'
              for v in (row['primary_va'], *row['additional_evidence_vas'].split()) if v != '-'}
    producer.validate(image, layout, imports(image), policy)
    ctors = {int(row['root'],16) for row in table(pin(w25/'checks/constructors.tsv', CTORS))}
    check(ctors.isdisjoint(producer.OWNERS), 'initializer root')
    sites = pin(gen/'sites.tsv', SITES)
    if a.baseline:
        later = pin(a.baseline/'sites.tsv', a.baseline_sha)
        with later.open('rb') as stream:
            result = census(sites, stream, image, layout, policy)
    else:
        result = census(sites, None, image, layout, policy)
    calls, holds, frames, prefixes, incoming, limits = result
    typed(export, image, layout, prefixes, frames)
    edges(pin(gen/'program.cpp', files['program.cpp']), incoming)
    if a.baseline:
        edges(a.baseline/'program.cpp', incoming)
    selected_bands = {f'bands/{v & -65536:08x}.cpp' for v in producer.WINDOWS}
    for file, digest in files.items():
        if file.startswith('operations/') or file in selected_bands:
            pin(gen/file, digest)
    candidates = {pc:tuple_line(pc, producer.CALLS[pc]) for pc in sorted(frames)}
    proposal = (HEADER + ''.join(line+'\n' for line in candidates.values())).encode('ascii')
    check(Path(__file__).with_name('proposed.tsv').read_bytes() == proposal, 'proposal differs')
    approved = selected(pin(a.approved,a.approved_sha).read_bytes(), candidates, limits) if a.approved else []
    print(json.dumps({'census':calls, 'hold_reasons':holds, 'proposal_sha':sha(proposal),
                      'baseline_sha':a.baseline_sha or SITES, 'selected':[hex(pc) for pc in approved],
                      'frames': {hex(pc): {'profile':role,'sub':hex(start),'fstp':hex(pc-3),
                        'consume':hex(pc+(5 if use.target else 6)), 'add':hex(clean), 'limit':hex(limit),
                        'ordinary_callers':len(incoming[use.owner]),
                        'edges_le32_sha':sha(b''.join(struct.pack('<3I',*e) for e in incoming[use.owner]))}
                        for pc,(role,start,clean,limit) in frames.items() for use in (producer.CALLS[pc],)}},
                     indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
