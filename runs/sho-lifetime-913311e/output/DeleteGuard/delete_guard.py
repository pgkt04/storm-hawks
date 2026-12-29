"""Independent, data-only x86 delete call guard. Never loads client code or runs IR.

The proposed side effect is storage release only, not destruction or a return value.
The service must separately check defined stack words and a live matching C++ base.
"""
import argparse
from bisect import bisect_right
from collections import Counter, deque
import csv
from dataclasses import dataclass, field
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import unpack_from
from typing import NamedTuple


IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W6 = 'runs/sho-init-913311e/export/indexed/'
W10 = 'runs/sho-libraries-913311e/output/HeapReview/evidence.json'
W13 = 'runs/sho-methods-913311e/approved/export/functions.tsv'
W16 = 'runs/sho-machine-ops-913311e/'
SITES = W16 + 'generated/sites.tsv'
LISTING = 'sho.text.jsonl.gz'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W10: '8c41f876ca55641ae609ad5bfd7c4ff32a58210874103e20dddfee46ce233b43',
    W6 + 'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    W13: 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
    W16 + 'INDEX.json': '55d084c52340d9687bc8769161ab65a27972d835e10198adadbc895cae3906df',
    SITES: 'f0840ae302d126474ba7eb7bd94a0fe62f6f366d20f27198be79ff33eadf758a',
}
BASE = 0x400000
THUNKS = {
    0x694fc6: (0x8a46a0, 'release_new', b'??3@YAXPAX@Z'),
    0x69501a: (0x8a4658, 'release_array', b'??_V@YAXPAX@Z'),
}
# W10's new[] label is a bare E9 alias to scalar operator new. This identity
# is used only for conditional argument origin evidence. It grants no allocation.
ARRAY_STUB, NEW, NEW_SLOT = 0x694b89, 0x694fd8, 0x8a4690
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
NAMES = ('EAX', 'ECX', 'EDX', 'EBX', 'ESP', 'EBP', 'ESI', 'EDI')


class Refused(ValueError):
    pass


def require(ok, reason):
    if not ok:
        raise Refused(reason)


def pinned(root, path, pins=PINS):
    data = (root / path).read_bytes()
    require(sha256(data).hexdigest() == pins[path], 'pin mismatch: ' + path)
    return data


def dword(n):
    return n.to_bytes(4, 'little')


def forwarder(raw, target, slot):
    require(raw.count(dword(slot)) == 1 and raw[target-BASE:target-BASE+6] == b'\xff\x25' + dword(slot),
            'storage thunk not unique FF25')


def providers(raw):
    # The pinned image has RVA == file offset throughout .text and .rdata.
    def u32(i):
        return unpack_from('<I', raw, i)[0]

    def string(i):
        return raw[i:raw.index(b'\x00', i)]

    pe = u32(60)
    opt = pe + 24
    require(raw[pe:pe+6] == b'PE\x00\x00L\x01' and raw[opt:opt+2] == b'\x0b\x01'
            and u32(opt + 28) == BASE, 'wrong PE32 layout')
    sec = opt + unpack_from('<H', raw, pe + 20)[0]
    for name, start, length, flags in ((b'.text', 0x1000, 0x4a27f7, 0x60000000),
                                       (b'.rdata', 0x4a4000, 0x168d02, 0x40000000)):
        require(string(sec) == name and u32(sec + 12) == u32(sec + 20) == start
                and u32(sec + 8) == length <= u32(sec + 16)
                and u32(sec + 36) & 0xe0000000 == flags, 'section mapping')
        sec += 40
    imported = []
    for desc in range(u32(opt + 104), u32(opt + 104) + u32(opt + 108), 20):
        if not u32(desc + 12):
            break
        module = string(u32(desc + 12))
        table, iat = u32(desc), u32(desc + 16)
        require(table != 0, 'no import name table')
        while (entry := u32(table)):
            if entry < 0x80000000:
                imported.append((module, string(entry + 2), BASE + iat, u32(desc + 4), u32(iat) == entry))
            table += 4
            iat += 4
    require(not any(r[1] == b'??_U@YAPAXI@Z' for r in imported), 'separate operator new[]')
    for target, (slot, _, name) in {**THUNKS, NEW: (NEW_SLOT, None, b'??2@YAPAXI@Z')}.items():
        matches = [r for r in imported if r[1] == name or r[2] == slot]
        require(matches == [(b'MSVCR80.dll', name, slot, 0, True)], 'ambiguous/bound storage import')
        forwarder(raw, target, slot)


class Layout:
    def __init__(self, table):
        ranges = []
        self.owners = {}
        for row in csv.DictReader(table.decode('ascii').splitlines(), delimiter='\t'):
            start = int(row['entry_va'], 16)
            self.owners[start] = (row['name'], row['thunk'], int(row['body_byte_count']))
            for part in row['inclusive_ranges'].split(';'):
                a, b = (int(v, 16) for v in part.split('-'))
                ranges.append((a, b + 1, start))
        ranges.sort()
        require(all(a[1] <= b[0] for a, b in zip(ranges, ranges[1:])), 'overlapping owners')
        self.ranges = ranges

    def covers(self, owner, start, end):
        i = bisect_right(self.ranges, (start + 1,))
        return i > 0 and self.ranges[i-1][2] == owner and self.ranges[i-1][1] >= end


class Row(NamedTuple):
    pc: int
    raw: bytes
    ops: int
    owner: int
    form: str
    kind: str
    target: int = 0
    reason: str = ''

    @property
    def end(self):
        return self.pc + len(self.raw)


def parse(line, raw):
    pc, size, count, owner, form, kind, target, reason = line.decode('ascii').split('\t')
    pc, width = int(pc, 16), int(size)
    require(BASE + 0x1000 <= pc < pc + width <= BASE + 0x4a37f7, 'outside .text')
    return Row(pc, raw[pc-BASE:pc-BASE+width], int(count), int(owner or '0', 16), form,
               kind, int(target or '0', 16), reason)


def catalog(sites, raw):
    # Four prior rows and at most six continuation rows; no clause may skip a gap.
    from io import BytesIO
    stream = BytesIO(sites)
    require(stream.readline().rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'sites schema')
    thunks = {hex(pc).encode() for pc in THUNKS}
    providers = thunks | {hex(ARRAY_STUB).encode(), hex(NEW).encode()}
    windows, providers_at, incoming = [], {}, Counter()
    before = deque(maxlen=64)
    remain = 0
    for line in stream:
        line = line.rstrip(b'\r\n')
        va, _, _, _, mnemonic, _, dst, _ = line.split(b'\t')
        if dst:
            incoming[int(dst, 16)] += 1
        if va in providers:
            providers_at[int(va, 16)] = parse(line, raw)
        if remain:
            windows[-1][1].append(line)
            remain -= 1
        if dst in thunks and mnemonic == b'CALL':
            prior = list(before)
            windows.append((prior, prior[-4:] + [line]))
            remain = 6
        before.append(line)
    # In an overlapping pair the earlier proof would cross the next CALL. Such a
    # continuation can never satisfy our grammar. No truncation of its prefix.
    return windows, providers_at, incoming


# These build literal listing shapes, not instruction evaluators. Register arguments
# are x86 register numbers; the listing uses offsets in the register file.
def reg(i):
    return ['register', 4*i, 4]


def flag(n):
    return ['register', n, 1]


def con(n, width=4):
    return ['const', n, width]


def tmp(n, width=4):
    return ['unique', n, width]


ESP, FOUR, RAM = reg(4), con(4), ['space', 'ram', 0]


def status(v):
    return [['INT_SLESS', flag(519), [v, con(0)]], ['INT_EQUAL', flag(518), [v, con(0)]],
            ['INT_AND', tmp(301056), [v, con(255)]], ['POPCOUNT', tmp(301312, 1), [tmp(301056)]],
            ['INT_AND', tmp(301568, 1), [tmp(301312, 1), con(1, 1)]],
            ['INT_EQUAL', flag(514), [tmp(301568, 1), con(0, 1)]]]


def push_ops(r):
    return [['COPY', tmp(267520), [reg(r)]], ['INT_SUB', ESP, [ESP, FOUR]],
            ['STORE', None, [RAM, ESP, tmp(267520)]]]


def call_ops(resume, target):
    return [['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [RAM, ESP, con(resume)]],
            ['CALL', None, [['ram', target, 4]]]]


CLEANUP = [['INT_CARRY', flag(512), [ESP, FOUR]], ['INT_SCARRY', flag(523), [ESP, FOUR]],
           ['INT_ADD', ESP, [ESP, FOUR]], *status(ESP)]


def test_ops(r):
    return [['COPY', flag(512), [con(0, 1)]], ['COPY', flag(523), [con(0, 1)]],
            ['INT_AND', tmp(673280), [reg(r), reg(r)]], *status(tmp(673280))]


def shape(row, form, ops, widths=b'', kind='native', target=0, reason=''):
    require((row.form, row.kind, row.target, row.reason, row.ops) == (form, kind, target, reason, len(ops)),
            'W16 shape')
    return [row.pc, len(row.raw), form, ops], widths


def movement(row):
    """One dword MOV load, scaled LEA, or register SUB. No memory writes, branches or partial definitions."""
    b = row.raw
    require(len(b) >= 2, 'short movement')
    mode, dst, base = b[1] >> 6, (b[1] >> 3) & 7, b[1] & 7
    require(dst != 4, 'stack register change')
    d = reg(dst)
    if b[0] == 0x2b and mode == 3 and len(b) == 2:
        args = [d, reg(base)]
        ops = [['INT_LESS', flag(512), args], ['INT_SBORROW', flag(523), args],
               ['INT_SUB', d, args], *status(d)]
        return shape(row, 'SUB', ops), dst, {dst, base}
    if b[0] == 0x8d and mode == 0 and base == 4 and len(b) >= 3:
        scale, index, origin = b[2] >> 6, (b[2] >> 3) & 7, b[2] & 7
        require(scale > 0 and index != 4, 'LEA index')
        if origin == 5:
            require(b[3:] == dword(0), 'LEA displacement')
            mult, add, left, uses = tmp(27904), tmp(28416), con(0), {index}
        else:
            require(len(b) == 3, 'LEA width')
            mult, add, left, uses = tmp(27136), tmp(27648), reg(origin), {index, origin}
        ops = [['INT_MULT', mult, [reg(index), con(1 << scale)]],
               ['INT_ADD', add, [left, mult]], ['COPY', d, [add]]]
        return shape(row, 'LEA', ops), dst, uses
    require(b[0] == 0x8b and mode != 3, 'unsupported movement')
    prefix = []
    if base == 4:
        require(mode == 1 and len(b) == 4 and b[2] == 0x24 and 4 <= b[3] < 128, 'stack displacement')
        ptr = tmp(30208)
        prefix = [['INT_ADD', ptr, [con(b[3]), ESP]]]
    elif mode == 0:
        require(base != 5 and len(b) == 2, 'absolute load')
        ptr = reg(base)
    else:
        require(len(b) == (3 if mode == 1 else 6), 'load width')
        disp = int.from_bytes(b[2:], 'little', signed=True) & 0xffffffff
        ptr = tmp(26112 if mode == 1 else 26624)
        prefix = [['INT_ADD', ptr, [reg(base), con(disp)]]]
    ops = [*prefix, ['LOAD', tmp(94720), [RAM, ptr]], ['COPY', d, [tmp(94720)]]]
    return shape(row, 'MOV', ops, b'\x04'), dst, {base}


@dataclass
class Proof:
    grant: tuple
    source: str
    push: int
    argument: str
    cleanup: int
    definitions: dict
    rows: list
    expected: list
    origin: dict = field(default_factory=dict)
    track: list = field(default_factory=list)

    def receipt(self):
        return {'grant': grant_line(self.grant).decode().strip().split('\t'), 'source': self.source,
                'origin': self.origin,
                'arg_push': hex(self.push), 'arg_register': self.argument, 'cleanup': hex(self.cleanup),
                'first_full_definitions': self.definitions,
                'rows': [[hex(r.pc), r.raw.hex(), r.form] for r in self.rows]}


def prove(rows, layout, incoming):
    call = rows[4]
    pc, owner, resume, target = call.pc, call.owner, call.end, call.target
    require(target in THUNKS and call.raw == b'\xe8' + dword((target - pc - 5) & 0xffffffff), 'not direct E8')
    slot, service, _ = THUNKS[target]
    require(owner in layout.owners and layout.owners[owner][:2] == (f'FUN_{owner:08x}', '0'), 'owner gate')
    at = 2 if rows[3].form == 'SUB' else 3
    push = rows[at]
    require(len(push.raw) == 1 and 0x50 <= push.raw[0] <= 0x57 and push.raw[0] != 0x54, 'argument push')
    arg = push.raw[0] - 0x50
    expected = []
    if at == 2:
        # A branch to the PUSH is allowed. The SUB cannot alias the saved word.
        require(arg in {3, 5, 6, 7}, 'nonvolatile argument required')
        first, source = at, 'nonvolatile-push-before-sub'
    elif rows[2].form == 'JZ':
        test, jump = rows[1:3]
        require(test.raw == bytes((0x85, 0xc0 + 9*arg)) and jump.raw == b'\x74\x09', 'argument guard')
        expected.append(shape(test, 'TEST', test_ops(arg)))
        expected.append(shape(jump, 'JZ', [['CBRANCH', None, [['ram', resume + 3, 4], flag(518)]]],
                              kind='branch', target=resume + 3))
        first, source = 1, 'tested-register'
    else:
        prev = rows[2]
        require(prev.form == 'MOV', 'no adjacent source')
        literal, dst, _ = movement(prev)
        require(dst == arg, 'wrong argument register')
        expected.append(literal)
        first, source = 2, 'loaded-dword'
    expected.append(shape(push, 'PUSH', push_ops(arg), b'\x08'))
    if at == 2:
        literal, dst, _ = movement(rows[3])
        require(dst != arg, 'argument register changed')
        expected.append(literal)
    expected.append(shape(call, 'CALL', call_ops(resume, target), b'\x08', 'stop', target, 'call-thunk'))
    cleanup = 0
    definitions = {}
    for i, row in enumerate(rows[5:], 5):
        if row.raw == b'\x83\xc4\x04':
            require(not cleanup, 'duplicate cleanup')
            expected.append(shape(row, 'ADD', CLEANUP))
            cleanup = row.pc
        else:
            literal, dst, uses = movement(row)
            require(all(r >= 3 or NAMES[r] in definitions for r in uses), 'volatile use before full definition')
            expected.append(literal)
            if dst < 3:
                definitions.setdefault(NAMES[dst], hex(row.pc))
        if cleanup and len(definitions) == 3:
            break
    else:
        raise Refused('no straight-line cleanup and three definitions')
    used = rows[first:i+1]
    require(all(r.owner == owner for r in used) and layout.covers(owner, used[0].pc, used[-1].end), 'owner span')
    require(all(a.end == b.pc for a, b in zip(used, used[1:])), 'window gap')
    require(source != 'tested-register' or cleanup == resume, 'guard skip extent')
    require(not any(v in incoming or v in layout.owners for v in range(used[0].pc + 1, cleanup + 3)),
            'alternate arrival')
    return Proof((pc, owner, resume, target, slot, service), source, push.pc, NAMES[arg], cleanup,
                 definitions, used, expected)


# Keep argument provenance separate from the proof that the register is pushed.
# The interval is closed to explicit outside entries, even via unaligned literals.
def closed(start, end, rows, layout, incoming, literals):
    links = Counter(r.target for r in rows if r.target)
    starts = {r.pc for r in rows} | {end - 1}
    require(all(v in starts for v in links if start < v < end), 'arrival inside source instruction')
    require(all(v not in literals and v not in layout.owners and links[v] == incoming[v]
                for v in range(start+1, end)), 'outside source arrival')


def direct_call(row, target, kind):
    require(row.raw == b'\xe8' + dword((target-row.pc-5) & 0xffffffff), 'origin call bytes')
    reason = 'call-thunk' if kind == 'stop' else ''
    return shape(row, 'CALL', call_ops(row.end, target), b'\x08', kind, target, reason)


def blocker(sites, raw, layout, entry):
    # Under W16 stop policy this callee cannot normally return. Even if every
    # nested direct guest call returns, the straight prefix still reaches STOP.
    at = sites.find(b'\n' + hex(entry).encode() + b'\t')
    require(at >= 0, 'callee not listed')
    prefix = []
    pc = entry
    for line in sites[at+1:at+2048].splitlines()[:20]:
        row = parse(line, raw)
        require(row.owner == entry and row.pc == pc and layout.covers(entry, entry, row.end), 'callee gap')
        prefix.append(row)
        if row.kind == 'stop' and row.reason.startswith('import-value:'):
            return prefix
        require(row.kind in ('native', 'call'), 'callee prefix can escape')
        pc = row.end
    raise Refused('no mandatory stop')


def argument(proof, prior, layout, incoming, literals, raw, sites):
    pc, owner, _, _, _, service = proof.grant
    regno = NAMES.index(proof.argument)
    anchor = proof.rows[0]
    if proof.source == 'loaded-dword':
        require(service == 'release_new', 'array needs local allocation origin')
        proof.origin = {'dword_load': hex(anchor.pc), 'bytes': anchor.raw.hex()}
        return
    before = [parse(line, raw) for line in prior]
    before = [r for r in before if r.pc < anchor.pc]
    if service == 'release_new':
        require(proof.source == 'tested-register', 'scalar needs tested or loaded argument')
        # Require one literal dword load followed by an interval with no calls
        # and no other write (even a byte) to the parameter register.
        candidates = [i for i, r in enumerate(before) if r.form == 'MOV' and r.raw[0] == 0x8b
                      and len(r.raw) >= 2 and ((r.raw[1] >> 3) & 7) == regno]
        require(candidates, 'no earlier argument load')
        run = before[candidates[-1]:]
        source = run[0]
        literal, _, _ = movement(source)
        proof.expected.append(literal)
        proof.origin = {'dword_load': hex(source.pc), 'bytes': source.raw.hex()}
        require(all(r.kind == 'native' or (r.kind == 'branch' and source.pc < r.target <= anchor.pc)
                    for r in run[1:]), 'unclosed source control')
        proof.track.extend((r, regno) for r in run[1:])
    else:
        require(proof.source == 'nonvolatile-push-before-sub', 'array argument shape')
        # One path through the direct Jcc is the only one that can reach PUSH
        # under the pinned stops. The other has no entry past a closed callee.
        new_calls = [i for i, r in enumerate(before) if r.target == ARRAY_STUB and r.form == 'CALL']
        require(new_calls, 'no local new[] result')
        run = before[new_calls[-1]:]
        source = run[0]
        proof.expected.append(direct_call(source, ARRAY_STUB, 'stop'))
        copies = [i for i, r in enumerate(run) if r.raw == bytes((0x8b, 0xc0 | (regno << 3)))]
        arrivals = [i for i, r in enumerate(run) if r.kind == 'branch' and r.target == proof.push]
        calls = [i for i, r in enumerate(run) if r.kind == 'call']
        require(len(copies) == len(arrivals) == 1 and calls, 'ambiguous array origin')
        save, split, last = copies[0], arrivals[0], calls[-1]
        # A downstream backward branch cannot enter the post-blocker suffix;
        # check its destination as well as the complete incoming-target census.
        require(0 < save < split < last and run[split].form != 'JMP' and
                all(r.kind == 'native' for r in run[1:split]) and
                all(r.kind == 'native' or (r.kind == 'branch' and r.target < run[last].pc)
                    for r in run[last+1:]), 'array split')
        require(incoming[proof.push] == 1 and not any(incoming[v] for v in range(source.end, run[split].end)) and
                not any(incoming[v] for v in range(run[last].end, proof.push)), 'array bypass')
        proof.expected.append(shape(run[save], 'MOV', [['COPY', reg(regno), [reg(0)]]]))
        proof.track.extend((r, 0) for r in run[1:save])
        proof.track.extend((r, regno) for r in run[save+1:split+1])
        gate = run[last]
        proof.expected.append(direct_call(gate, gate.target, 'call'))
        prefix = blocker(sites, raw, layout, gate.target)
        proof.track.extend((r, None) for r in prefix)
        proof.origin = {'conditional_new_array_call': hex(source.pc), 'save_result': hex(run[save].pc),
                        'branch_to_push': hex(run[split].pc), 'closed_alternative': hex(gate.pc),
                        'callee': hex(gate.target), 'mandatory_stop': hex(prefix[-1].pc), 'reason': prefix[-1].reason}
    require(all(r.owner == owner for r in run) and layout.covers(owner, source.pc, pc+5) and
            all(a.end == b.pc for a, b in zip(run, run[1:]+[anchor])), 'source span')
    closed(source.pc, anchor.pc+1, run, layout, incoming, literals)
    proof.origin['checked_interval'] = [hex(source.pc), hex(anchor.pc)]
    proof.origin['tracked'] = [hex(r.pc) for r, _ in proof.track]


def preserved(row, protected, record):
    actual, widths = record
    pc, size, form, ops = actual
    require((pc, size, form, len(ops)) == (row.pc, len(row.raw), row.form, row.ops), 'source metadata')
    if row.kind == 'call':
        check_ir(actual, widths, direct_call(row, row.target, 'call'))
        return
    if row.kind == 'stop':
        require(form == 'MOV' and row.reason.startswith('import-value:'), 'stop dependency')
    if row.kind == 'branch':
        op, out, args = ops[-1]
        require(op in ('BRANCH', 'CBRANCH') and out is None and args[0] == ['ram', row.target, 4], 'source branch')
        ops = ops[:-1]
    memory = [args for op, _, args in ops if op in ('LOAD', 'STORE')]
    require(len(memory) == len(widths) and all(args[0] == RAM for args in memory)
            and all(w in (4, 8) for w in widths), 'source selector widths')
    for op, out, _ in ops:
        require(op.startswith(('INT_', 'BOOL_')) or op in ('COPY', 'LOAD', 'STORE', 'POPCOUNT'), 'source effects')
        if protected is not None and out is not None and out[0] == 'register':
            require(out[1]+out[2] <= protected*4 or out[1] >= protected*4+4, 'argument clobbered')


def check_ir(actual, widths, expected):
    require(actual == expected[0] and widths == expected[1], 'indexed IR or memory width mismatch')


def listing(root, expected, tracked):
    index = json.loads(pinned(root, W6 + 'index.json'))
    require((index['sha256'], index['language'], index['ram_id']) == (PINS[IMAGE], 'x86:LE:32:default', 417),
            'W6 identity')
    pins = {W6 + k: v for k, v in index['artifacts'].items()}
    blob = pinned(root, W6 + LISTING, pins)
    widths = pinned(root, W6 + LISTING + '.widths', pins)
    table = pinned(root, W6 + LISTING + '.tsv', pins)
    pending = set(expected) | set(tracked)
    bands = {pc & ~0xffff for pc in pending}
    # W16 stores the classified target, not every embedded transfer. Count
    # literal machine-space destinations even in nonfinal or stopped IR rows.
    control = re.compile(rb'\["(?:C?BRANCH|CALL)",null,\[\["ram",(\d+),')
    direct = Counter()
    for item in csv.DictReader(table.decode('ascii').splitlines(), delimiter='\t'):
        band = int(item['band_va'], 16)
        start = int(item['file_offset'])
        data = blob[start:start + int(item['compressed_bytes'])]
        require(sha256(data).hexdigest() == index['bands'][item['band_va']], 'W6 band')
        decoded = gzip.decompress(data)
        direct.update(map(int, control.findall(decoded)))
        if band not in bands:
            continue
        off = int(item['widths_offset'])
        for line in decoded.splitlines():
            va = int(line[1:line.index(b',')])
            count = line.count(b'["space",')
            if va in expected or va in tracked:
                require(va in pending, 'duplicate IR row')
                record = json.loads(line), widths[off:off+count]
                if va in expected:
                    check_ir(*record, expected[va])
                if va in tracked:
                    tracked[va] = record
                pending.remove(va)
            off += count
        require(off == int(item['widths_offset']) + int(item['widths_bytes']), 'W6 band widths')
    require(not pending, 'missing indexed IR')
    return pins, direct


def no_unlisted_arrival(proof, disputed):
    first = min(record[0] for record, _ in proof.expected)
    require(not any(v in disputed for v in range(first+1, proof.cleanup+3)), 'extra indexed arrival')


def review(root):
    raw = pinned(root, IMAGE)
    providers(raw)
    prior = json.loads(pinned(root, W10))
    require(prior['pins']['image'] == PINS[IMAGE] and prior['import'] == {
        'symbol': '??2@YAPAXI@Z', 'slot': hex(NEW_SLOT), 'thunk': hex(NEW), 'new[] stub': hex(ARRAY_STUB)},
        'prior allocation identity')
    old = {int(item['pc'], 16) for item in prior['sites']}
    meta = json.loads(pinned(root, W16 + 'INDEX.json'))
    require(meta['program']['image'] == PINS[IMAGE] and meta['export'] + '/functions.tsv' == W13, 'W16 identity')
    layout = Layout(pinned(root, W13))
    sites = pinned(root, SITES)
    windows, thunks, incoming = catalog(sites, raw)
    stub = thunks[ARRAY_STUB]
    require(stub.owner == ARRAY_STUB and layout.owners[ARRAY_STUB][1:] == ('1', 5)
            and layout.covers(ARRAY_STUB, ARRAY_STUB, ARRAY_STUB+5)
            and stub.raw == b'\xe9' + dword(NEW-ARRAY_STUB-5), 'unexpected new[] alias')
    expected = {ARRAY_STUB: shape(stub, 'JMP', [['BRANCH', None, [['ram', NEW, 4]]]],
                                  kind='stop', target=NEW, reason='out-of-body-branch')}
    for pc, (slot, _, _) in {**THUNKS, NEW: (NEW_SLOT, None, None)}.items():
        row = thunks[pc]
        require(row.owner == pc and layout.owners[pc][1:] == ('1', 6) and layout.covers(pc, pc, pc+6)
                and row.raw == b'\xff\x25' + dword(slot), 'W13/W16 thunk extent')
        expected[pc] = shape(row, 'JMP', [['BRANCHIND', None, [['ram', slot, 4]]]],
                             kind='stop', reason='indirect-or-local-branch')
    # Conservative extra veto for literal VA references anywhere in the image,
    # including unaligned data. Never invent edges for unresolved indirect transfers.
    literals = {int.from_bytes(m[1], 'little') for m in re.finditer(rb'(?=(..[\x40-\x8a]\x00))', raw, re.S)}
    veto = literals.union(incoming)
    rejected, calls, proofs, tracked = Counter(), Counter(), {}, {}
    for prior, lines in windows:
        rows = [parse(line, raw) for line in lines]
        calls[hex(rows[4].target)] += 1
        try:
            proof = prove(rows, layout, veto)
            argument(proof, prior, layout, incoming, literals, raw, sites)
        except Refused as e:
            rejected[str(e)] += 1
            continue
        pc = proof.grant[0]
        require(pc not in proofs, 'duplicate CALL')
        proofs[pc] = proof
        tracked.update((r.pc, None) for r, _ in proof.track)
        for literal in proof.expected:
            at = literal[0][0]
            require(expected.setdefault(at, literal) == literal, 'inconsistent proof windows')
    require(old.isdisjoint(proofs), 'duplicate prior allocation site')
    pins, direct = listing(root, expected, tracked)
    disputed = {v for v in direct.keys() | incoming.keys() if direct[v] != incoming[v]}
    require(meta['program']['listing'] == pins[W6 + LISTING], 'W16 listing identity')
    eligible = {}
    for pc, proof in proofs.items():
        try:
            no_unlisted_arrival(proof, disputed)
            for row, protected in proof.track:
                preserved(row, protected, tracked[row.pc])
        except Refused as e:
            rejected[str(e)] += 1
        else:
            eligible[pc] = proof
    require(eligible, 'empty eligible set')
    return eligible, {'pins': {**PINS, **pins}, 'calls': calls, 'rejections': rejected,
                      'direct_references': {'W6': direct.total(), 'W16': incoming.total(), 'vetoes': len(disputed)},
                      'indexed_rows': len(expected.keys() | tracked.keys())}


def grant_line(grant):
    return ('\t'.join([*(hex(v) for v in grant[:5]), grant[5]]) + '\n').encode('ascii')


def subset(data, allowed):
    # Exact canonical bytes exclude alternate number syntax, CRLF, BOM, blank rows,
    # extra columns, duplicates and unsorted requests, with no silent filtering.
    require(data.startswith(HEADER) and len(data) > len(HEADER), 'missing header or empty grant table')
    approved = {grant_line(p.grant): pc for pc, p in allowed.items()}
    result = []
    for n, line in enumerate(data[len(HEADER):].splitlines(keepends=True), 2):
        pc = approved.get(line)
        require(pc is not None and (not result or pc > result[-1]), f'ineligible, duplicate or unordered grant at line {n}')
        result.append(pc)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path.cwd())
    parser.add_argument('--grants', type=Path, help='validate any nonempty canonical subset (including the full set)')
    parser.add_argument('--emit', type=Path, help='write the checked subset, or independent inventory without --grants')
    parser.add_argument('--self-test', action='store_true', help='original synthetic fixtures only')
    parser.add_argument('--proof', type=Path, help='write detailed evidence for selected rows')
    args = parser.parse_args()
    try:
        if args.self_test:
            require(not (args.grants or args.emit or args.proof), 'self-test cannot validate or emit grants')
            synthetic()
            return
        proofs, report = review(args.repo)
        if args.grants:
            selected = subset(args.grants.read_bytes(), proofs)
        else:
            selected = sorted(proofs)
        if args.emit:
            args.emit.write_bytes(HEADER + b''.join(grant_line(proofs[pc].grant) for pc in selected))
        report['eligible'] = len(proofs)
        report['selected'] = Counter(proofs[pc].grant[-1] for pc in selected)
        if args.proof:
            report['evidence'] = [proofs[pc].receipt() for pc in selected]
            args.proof.write_text(json.dumps(report, indent=2) + '\n', encoding='ascii')
        print(json.dumps({k: v for k, v in report.items() if k not in ('evidence', 'pins')}, sort_keys=True))
    except (Refused, OSError) as exc:
        parser.exit(1, 'refused: ' + str(exc) + '\n')


def synthetic():
    """Original instructions and metadata only. No client inputs, code execution or simulated state."""
    start = 0x500000
    owners = (b'entry_va\tname\tthunk\tbody_byte_count\tinclusive_ranges\n'
              b'00500000\tFUN_00500000\t0\t256\t00500000-005000ff\n')
    layout = Layout(owners)

    def fixture(offset, target):
        rows = []
        pc = start + offset

        def add(raw, count, mnemonic, kind='native', dst=0, reason=''):
            nonlocal pc
            rows.append(Row(pc, raw, count, start, mnemonic, kind, dst, reason))
            pc += len(raw)

        add(b'\x53', 3, 'PUSH')
        add(b'\x57', 3, 'PUSH')
        add(b'\x8b\x53\x20', 3, 'MOV')
        add(b'\x52', 3, 'PUSH')
        add(b'\xe8' + dword((target-pc-5) & 0xffffffff), 3, 'CALL', 'stop', target, 'call-thunk')
        add(b'\x83\xc4\x04', 9, 'ADD')
        add(b'\x8b\x47\x08', 3, 'MOV')
        add(b'\x8b\x48\x0c', 3, 'MOV')
        add(b'\x8d\x14\x4f', 3, 'LEA')
        return rows

    n = 0

    def reject(f, *args):
        nonlocal n
        try:
            f(*args)
        except Refused:
            n += 1
        else:
            raise AssertionError(f'{f.__name__}: mutation accepted after {n} refusals')

    rows = fixture(0, 0x694fc6)
    example = prove(rows, layout, set())
    argument(example, [], layout, Counter(), set(), b'', b'')
    other = prove(fixture(100, 0x694fc6), layout, set())
    for i, patch in [(2, dict(raw=b'\x8b\x43\x20')), (3, dict(raw=b'\x54')), (3, dict(kind='stop')),
                     (4, dict(owner=0)), (4, dict(raw=b'\xe9'+rows[4].raw[1:])), (4, dict(target=0x69501a)),
                     (4, dict(kind='service')), (4, dict(reason='offline:blocked')), (4, dict(ops=2)),
                     (5, dict(raw=b'\x83\xc4\x08')), (5, dict(pc=rows[5].pc+1)), (5, dict(owner=start+1)),
                     (6, dict(raw=b'\x8b\x40\x08')), (6, dict(raw=b'\x8a\x47\x08')),
                     (6, dict(raw=b'\x8b\x67\x08')), (7, dict(raw=b'\x8b\x4a\x0c')),
                     (8, dict(raw=b'\x8d\x14\x57')), (8, dict(raw=b'\x8d\x0c\x4f'))]:
        changed = rows.copy()
        changed[i] = rows[i]._replace(**patch)
        reject(prove, changed, layout, set())
    reject(prove, rows, Layout(owners.replace(b'\t0\t', b'\t1\t')), set())
    reject(prove, rows, Layout(owners.replace(b'005000ff', b'0050000a')), set())
    for pc in (rows[3].pc, rows[4].pc, rows[4].pc+2, rows[5].pc):
        reject(prove, rows, layout, {pc})
    call, widths = example.expected[2]
    bad_return = json.loads(json.dumps(call))
    bad_return[3][1][2][2][1] += 1
    reject(check_ir, bad_return, widths, (call, widths))
    reject(check_ir, call, b'\x04', (call, widths))
    reject(no_unlisted_arrival, example, {example.grant[0]})
    reject(argument, prove(fixture(100, 0x69501a), layout, set()), [], layout, Counter(), set(), b'', b'')
    approved = {p.grant[0]: p for p in (example, other)}
    a, b = grant_line(example.grant), grant_line(other.grant)
    require(subset(HEADER + b, approved) == [other.grant[0]], 'proper subset failed')
    for data in (b'', HEADER, b'\xef\xbb\xbf'+HEADER+a, HEADER+a+b'\n', HEADER+a[:-1], HEADER+b+a, HEADER+a+a,
                 HEADER+a.upper(), HEADER+a.replace(b'0x', b'0x0'), HEADER+a.replace(b'new', b'array'),
                 HEADER+a.replace(b'8a46a0', b'8a4658'), HEADER+a.replace(b'\n', b'\textra\n'),
                 (HEADER+a).replace(b'\n', b'\r\n')):
        reject(subset, data, approved)
    # Provider substitution, including CALL through the right slot rather than a JMP.
    slot = 0x918374
    reject(forwarder, b'\xff\x15' + dword(slot), BASE, slot)
    reject(forwarder, b'\xff\x25' + dword(slot+4), BASE, slot)
    reject(forwarder, b'\xff\x25' + dword(slot)*2, BASE, slot)
    # An overlapping AH definition destroys a carried EAX source. A separate
    # counter distinguishes an internal arm from a second incoming edge.
    partial = Row(start, b'\xb4\x27', 1, start, 'MOV', 'native')
    reject(preserved, partial, 0, ([start, 2, 'MOV', [['COPY', ['register', 1, 1], [con(39, 1)]]]], b''))
    jump = Row(start+1, b'\x74\x06', 1, start, 'JZ', 'branch', start+9)
    one = Counter([start+9])
    closed(start, start+10, [jump], layout, one, set())
    reject(closed, start, start+10, [jump], layout, one+one, set())
    reject(closed, start, start+10, [jump], layout, one, {start+7})
    reject(closed, start, start+10, [jump._replace(target=start+2)], layout, Counter([start+2]), set())
    # The array proof requires a single direct conditional arrival at the
    # PUSH and an alternative through a stopped callee, not ABI preservation.
    def array_window(activate=False, extra=None, slot_change=False):
        layout = Layout(b'entry_va\tname\tthunk\tbody_byte_count\tinclusive_ranges\n'
                        b'00401000\tFUN_00401000\t0\t64\t00401000-0040103f\n'
                        b'00401040\tFUN_00401040\t0\t5\t00401040-00401044\n')
        base = BASE + 0x1000
        raw = bytearray(0x1045)
        rows, lines = [], []

        def put(off, code, ops, form, kind='native', target=0, why=''):
            raw[0x1000+off:0x1000+off+len(code)] = code
            owner = base + (64 if off == 64 else 0)
            r = Row(base+off, code, ops, owner, form, kind, target, why)
            rows.append(r)
            lines.append('\t'.join((hex(r.pc), str(len(code)), str(ops), hex(owner), form, kind,
                                    hex(target) if target else '', why)).encode())

        put(0, b'\xe8'+dword(ARRAY_STUB-base-5), 3, 'CALL', 'stop', ARRAY_STUB, 'call-thunk')
        put(5, b'\x8b\xf0', 1, 'MOV')
        put(7, b'\x73\x08', 2, 'JNC', 'branch', base+17)
        put(9, b'\x53', 3, 'PUSH')
        put(10, b'\xe8'+dword(49), 3, 'CALL', 'call', base+64)
        put(15, b'\x72\xf8', 1, 'JC', 'branch', base+9)
        put(17, b'\x56', 3, 'PUSH')
        put(18, b'\x2b\xe1' if slot_change else b'\x2b\xf9', 9, 'SUB')
        put(20, b'\xe8'+dword(0x69501a-base-25), 3, 'CALL', 'stop', 0x69501a, 'call-thunk')
        put(25, b'\x8b\x54\x24\x14', 3, 'MOV')
        put(29, b'\x8b\x4a\x04', 3, 'MOV')
        put(32, b'\x8b\x01', 2, 'MOV')
        put(34, b'\x83\xc4\x04', 9, 'ADD')
        put(64, b'\xa1'+dword(0x901234), 1, 'MOV', 'native' if activate else 'stop',
            why='' if activate else 'import-value:synthetic!held')
        arrivals = Counter([base+9, base+17, base+64, ARRAY_STUB, 0x69501a])
        if extra is not None:
            arrivals[base+extra] += 1
        proof = prove(rows[4:13], layout, arrivals)
        argument(proof, lines[:8], layout, arrivals, set(), raw, b'\n'.join(lines))
        return proof

    array = array_window()
    require(array.cleanup == 0x401022 and array.origin['mandatory_stop'] == '0x401040', 'array continuation')
    reject(array_window, True)
    for bypass in (6, 15, 17, 18, 20, 29):
        reject(array_window, False, bypass)
    reject(array_window, False, None, True)
    print(f'synthetic: three windows, proper subset, {n} refusals')


if __name__ == '__main__':
    main()
