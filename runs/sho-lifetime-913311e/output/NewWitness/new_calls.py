"""Static W18 operator-new witnesses. Reads only pinned data, never imports game/repo code.

Run --repo ROOT for the local review. Only --guard PEER_TSV --out DIR may
emit grants: a nonempty exact tuple intersection, never a union or a slot rule.
"""
import argparse
from bisect import bisect_right
from collections import Counter, deque
import csv
from dataclasses import dataclass, replace
import gzip
from hashlib import sha256
import io
import json
import re
from pathlib import Path
from struct import unpack_from


BASE = 0x400000
NEW, ARRAY, SLOT = 0x694fd8, 0x694b89, 0x8a4690
SERVICE = {NEW: 'allocate_new', ARRAY: 'allocate_array'}
HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\n'
W16 = 'runs/sho-machine-ops-913311e/'
INDEX = 'runs/sho-init-913311e/export/indexed/'
LISTING = 'sho.text.jsonl.gz'
GUARD_PIN = '6cdd57ae8bd40bb77789a4a457a2f9b8b0480b9debe377da8ae8d68e5a3a089e'
RECEIPT_PIN = '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2'
PINS = {
    'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'runs/sho-methods-913311e/approved/export/functions.tsv': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
    'runs/sho-libraries-913311e/output/HeapReview/evidence.json': '8c41f876ca55641ae609ad5bfd7c4ff32a58210874103e20dddfee46ce233b43',
    W16 + 'generated/sites.tsv': 'f0840ae302d126474ba7eb7bd94a0fe62f6f366d20f27198be79ff33eadf758a',
    W16 + 'checks/constructors.tsv': 'd87480441c9e6997c6bd29e8609c23e45c63f240ef2e89e4afad97c47c22d704',
    W16 + 'checks/startup.json': 'c4353d3b3d26cb825224e089fe09922aec5bbab0d784633b34c74dc7f1fac0dc',
    INDEX + 'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
}


def require(test, reason):
    if not test:
        raise ValueError(reason)


def checked(path, digest):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == digest, 'input changed: ' + str(path))
    return data


def table(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t', quoting=csv.QUOTE_NONE)


def little(data):
    return int.from_bytes(data, 'little')


def relative(opcode, pc, target):
    return bytes([opcode]) + (target - pc - 5).to_bytes(4, 'little', signed=True)


class Ownership:
    def __init__(self, data):
        self.entries = {}
        self.thunks = set()
        intervals = []
        for row in table(data):
            entry = int(row['entry_va'], 16)
            ranges = []
            for part in row['inclusive_ranges'].split(';'):
                a, b = (int(x, 16) for x in part.split('-'))
                ranges.append((a, b + 1))
                intervals.append((a, b + 1, entry))
            require(entry not in self.entries and any(a <= entry < b for a, b in ranges)
                    and sum(b - a for a, b in ranges) == int(row['body_byte_count']), 'bad owner')
            self.entries[entry] = ranges
            if row['thunk'] == '1':
                self.thunks.add(entry)
        self.spans = sorted(intervals)
        self.starts = [a for a, _, _ in self.spans]
        end = BASE
        for a, b, _ in self.spans:
            require(end <= a < b, 'overlapping owners')
            end = b

    def owner(self, address):
        pos = bisect_right(self.starts, address) - 1
        return self.spans[pos][2] if pos >= 0 and address < self.spans[pos][1] else 0


@dataclass(frozen=True)
class Row:
    pc: int
    code: bytes
    owner: int
    name: str
    kind: str
    target: int
    reason: str
    ops: list
    widths: bytes

    @property
    def end(self):
        return self.pc + len(self.code)


def neighborhoods(sites, owners):
    # Capture two preceding rows and up to six successors for every direct
    # target reference. Keep incoming edges from the entire listing, even stops.
    lines = io.BytesIO(sites)
    require(next(lines).rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'sites header')
    queue = deque(maxlen=9)
    windows, selected = {}, {}
    arrivals = dict.fromkeys(owners.entries, 'owner-entry')
    returns, registrations = {}, set()
    end = BASE
    for line in lines:
        a, n, count, e, name, kind, dest, reason = line.rstrip(b'\r\n').split(b'\t')
        pc, n = int(a, 16), int(n)
        require(pc >= end and 1 <= n <= 15, 'overlapping listing')
        end = pc + n
        target = int(dest, 16) if dest else 0
        if target:
            arrivals.setdefault(target, 'target-of-' + hex(pc))
        if name == b'CALL':
            returns[end] = pc
            if target == 0x694c8c and e:
                registrations.add(int(e, 16))
        item = (pc, n, count, e, name, kind, target, reason)
        if pc in SERVICE:
            selected[pc] = item
        queue.append(item)
        if len(queue) == 9 and queue[2][6] in SERVICE:
            windows[queue[2][0]] = [r[0] for r in queue]
            selected.update((r[0], r) for r in queue)
    require(len(windows) == 1374, 'missing direct provider references')
    return windows, selected, arrivals, returns, registrations


def raw_arrivals(image, selected, arrivals):
    # Deliberately veto even accidental unaligned address literals, including
    # split instructions. These are *potential references*, not asserted edges.
    near = {a for pc, n, *_ in selected.values() for a in range(pc, pc+n)}
    require(all(0x400000 <= a < 0x8b0000 for a in near), 'unexpected text range')
    for hit in re.finditer(rb'[\x40-\x8a]\x00', image):
        offset = hit.start() - 2
        if offset >= 0:
            address = little(image[offset:offset+4])
            if address in near:
                arrivals.setdefault(address, 'raw-file-offset-' + hex(offset))


def listing(data, index, image, selected, arrivals):
    result = {}
    widths = data[LISTING + '.widths']
    for member in table(data[LISTING + '.tsv']):
        p, n = int(member['file_offset']), int(member['compressed_bytes'])
        compressed = data[LISTING][p:p+n]
        require(sha256(compressed).hexdigest() == index['bands'][member['band_va']], 'band digest')
        cursor = int(member['widths_offset'])
        limit = cursor + int(member['widths_bytes'])
        for line in gzip.decompress(compressed).splitlines():
            pc = int(line[1:line.index(b',')])
            start = cursor
            cursor += line.count(b'["space",')
            # Include internal direct edges as well as W16's final transfer.
            if pc not in selected and b'BRANCH"' not in line and b'"CALL"' not in line:
                continue
            address, n, form, ops = json.loads(line)
            for tag, _, inputs in ops:
                if tag in ('BRANCH', 'CBRANCH', 'CALL') and inputs[0][0] == 'ram':
                    arrivals.setdefault(inputs[0][1], 'IR-edge-of-' + hex(pc))
            if pc not in selected:
                continue
            _, size, count, e, name, kind, target, reason = selected[pc]
            require(pc == address and pc not in result and (size, int(count), name.decode()) == (n, len(ops), form),
                    f'W6/W16 join at {pc:#x}')
            result[pc] = Row(pc, image[pc-BASE:pc-BASE+n], int(e, 16) if e else 0, form, kind.decode(),
                             target, reason.decode(), ops, widths[start:cursor])
        require(cursor == limit, 'width cursor')
    require(result.keys() == selected.keys(), 'missing IR')
    return result


def provider(image, owners, rows, prior):
    # In this pinned PE32 .text and .rdata have RVA == file offset. Require
    # the import descriptor's original lookup and unbound IAT word to agree.
    nt = little(image[60:64])
    opt = nt + 24
    require(image[nt:nt+6] == b'PE\0\0L\x01' and little(image[opt:opt+2]) == 267
            and little(image[opt+28:opt+32]) == BASE, 'not the i386 PE')
    sec = opt + little(image[nt+20:nt+22])
    for i, name, flags in ((0, b'.text', 0x60000000), (1, b'.rdata', 0x40000000)):
        at = sec + i * 40
        label, _, rva, size, raw = unpack_from('<8sIIII', image, at)
        require(label.rstrip(b'\0') == name and rva == raw and
                little(image[at+36:at+40]) & 0xe0000000 == flags, 'unexpected PE mapping')
        if i:
            require(rva <= SLOT - BASE <= rva + size - 4, 'slot not read-only')
    off, size = unpack_from('<II', image, opt + 104)
    identities = []
    for at in range(off, off + size, 20):
        lookup, stamp, _, dll, iat = unpack_from('<5I', image, at)
        if not image.startswith(b'MSVCR80.dll\0', dll):
            continue
        delta = SLOT - BASE - iat
        word = little(image[SLOT-BASE:SLOT-BASE+4])
        require(stamp == 0 and lookup and delta >= 0 and not delta % 4 and
                all(little(image[p:p+4]) for p in range(lookup, lookup+delta, 4)) and
                little(image[lookup+delta:lookup+delta+4]) == word, 'bound or missing IAT')
        identities.append(image[word+2:image.index(0, word+2)])
    require(identities == [b'??2@YAPAXI@Z'] and image.count(SLOT.to_bytes(4, 'little')) == 1, 'provider symbol')
    require(prior['import'] == {'symbol': '??2@YAPAXI@Z', 'slot': hex(SLOT), 'thunk': hex(NEW),
                                'new[] stub': hex(ARRAY)}, 'prior provider differs')
    for pc, code, tag, dest in ((NEW, b'\xff\x25' + SLOT.to_bytes(4, 'little'), 'BRANCHIND', SLOT),
                                (ARRAY, relative(0xe9, ARRAY, NEW), 'BRANCH', NEW)):
        row = rows[pc]
        require(pc in owners.thunks and owners.entries[pc] == [(pc, pc + len(code))] and row.owner == pc
                and row.name == 'JMP' and row.kind == 'stop' and row.code == code and not row.widths
                and row.ops == [[tag, None, [['ram', dest, 4]]]], 'provider body')
    return {int(s['pc'], 16): (int(s['owner'], 16), int(s['resume'], 16),
                               ARRAY if s['operation'] == 'new[]' else NEW) for s in prior['sites']}


# Literal listing schemas. The 4/8 width annotations describe the exported
# address-space operand, not the stored object's width. No IR is executed.
def reg(number, n=4):
    return ['register', number * 4, n]


def const(value, n=4):
    return ['const', value, n]


def temp(offset, n=4):
    return ['unique', offset, n]


RAM, ESP, EAX, FOUR = ['space', 'ram', 0], reg(4), reg(0), const(4)
DOWN = ['INT_SUB', ESP, [ESP, FOUR]]


def pushed(node, temporary):
    return [['COPY', temporary, [node]], DOWN, ['STORE', None, [RAM, ESP, temporary]]]


def call_ops(pc, target):
    return [DOWN, ['STORE', None, [RAM, ESP, const(pc + 5)]], ['CALL', None, [['ram', target, 4]]]]


def flags(result):
    return [['INT_SLESS', ['register', 519, 1], [result, const(0)]],
            ['INT_EQUAL', ['register', 518, 1], [result, const(0)]],
            ['INT_AND', temp(301056), [result, const(255)]], ['POPCOUNT', temp(301312, 1), [temp(301056)]],
            ['INT_AND', temp(301568, 1), [temp(301312, 1), const(1, 1)]],
            ['INT_EQUAL', ['register', 514, 1], [temp(301568, 1), const(0, 1)]]]


CLEAN = [['INT_CARRY', ['register', 512, 1], [ESP, FOUR]],
         ['INT_SCARRY', ['register', 523, 1], [ESP, FOUR]], ['INT_ADD', ESP, [ESP, FOUR]]] + flags(ESP)


class Refusal(Exception):
    pass


def insist(test, reason):
    if not test:
        raise Refusal(reason)


def shape(row, name, ops, widths=b''):
    insist((row.name, row.ops, row.widths) == (name, ops, widths), 'IR-or-width-mismatch@' + hex(row.pc))


def immediate(row):
    b = row.code
    insist((len(b), b[0]) in ((2, 0x6a), (5, 0x68)), 'not-immediate-dword-push:' + b.hex())
    size = int.from_bytes(b[1:], 'little', signed=True)
    insist(size > 0, 'zero-or-negative-immediate:' + b.hex())
    insist(size <= (16 << 20), 'exceeds-arena-capacity:' + b.hex())
    shape(row, 'PUSH', pushed(const(size), temp(543488 if len(b) == 2 else 544512)), b'\x08')
    return size


def mem_prefix(b):
    # Only fixed [ESP+d8/d32] and [nonvolatile+d8/d32]; no indexed aliases.
    insist(len(b) >= 3, 'not-displacement-addressed:' + b.hex())
    mode, base = b[1] >> 6, b[1] & 7
    insist(mode in (1, 2) and base >= 3, 'unsupported-memory-address:' + b.hex())
    n = 1 if mode == 1 else 4
    start = 3 if base == 4 else 2
    insist(len(b) >= start + n and (base != 4 or b[2] == 0x24), 'indexed-or-short-address:' + b.hex())
    d = int.from_bytes(b[start:start+n], 'little', signed=True)
    disp = const(d & 0xffffffff)
    dst = temp((30208 if n == 1 else 32512) if base == 4 else (26112 if n == 1 else 26624))
    inputs = [disp, ESP] if base == 4 else [reg(base), disp]
    return base, d, start + n, ['INT_ADD', dst, inputs]


def store(row, before):
    b = row.code
    base, disp, end, address = mem_prefix(b)
    source = (b[1] >> 3) & 7
    if before:
        insist(base == 4 and 4 <= disp <= 0x7ffffffb, 'not-proven-disjoint-from-size:' + b.hex())
    else:
        insist(b[0] == 0x89 and source != base, 'not-distinct-pointer-word-store:' + b.hex())
    width = 1 if b[0] in (0xc6, 0x88) else 4
    if b[0] in (0xc6, 0xc7):
        insist(source == 0 and len(b) == end + width, 'unsupported-MOV-immediate')
        value = const(little(b[end:]), width)
    else:
        insist(b[0] in (0x88, 0x89) and len(b) == end and (width == 4 or source < 4), 'unsupported-MOV-register')
        value = reg(source, width)
    t = temp(41216 if width == 1 else 41728, width)
    shape(row, 'MOV', [address, ['COPY', t, [value]], ['STORE', None, [RAM, address[1], t]]], b'\x04')
    return source


def reg_copy(row):
    b = row.code
    insist(len(b) == 2 and b[0] == 0x8b and b[1] >= 0xc0, 'not-register-copy')
    dst, src = (b[1] >> 3) & 7, b[1] & 7
    insist(dst != 4 and dst != src, 'ESP-write-or-self-copy')
    shape(row, 'MOV', [['COPY', reg(dst), [reg(src)]]])
    return dst, src


def continuation(after):
    # An EAX copy alone does not suffice. Require the actual word store or
    # full test/compare of that exact register, with no intervening reuse.
    # The allocation service invalidates ECX and EDX and returns EAX. Do not
    # treat a read-modify-write, even XOR ECX,ECX, as a new definition.
    first, alias, i = None, 0, 0
    if after[0].code[0] == 0x8b and len(after[0].code) == 2:
        first = after[0]
        alias, src = reg_copy(first)
        insist(src == 0, 'not-full-EAX-copy:' + first.code.hex())
        i += 1
    cleanup = after[i]
    insist(cleanup.code == b'\x83\xc4\x04', 'not-exact-four-byte-cleanup:' + cleanup.code.hex())
    shape(cleanup, 'ADD', CLEAN)
    i += 1
    # Allow setup for a later call only after the caller has reclaimed the
    # size. Neither form uses nor overwrites EAX. No other volatile is trusted.
    if not alias and after[i].name == 'PUSH':
        immediate(after[i])
        i += 1
    if not alias and after[i].name == 'LEA':
        lea = after[i]
        insist(lea.code[:3] in (b'\x8d\x4c\x24', b'\x8d\x8c\x24'), 'not-ECX-stack-LEA')
        _, _, end, address = mem_prefix(lea.code)
        insist(len(lea.code) == end, 'malformed-LEA')
        shape(lea, 'LEA', [address, ['COPY', reg(1), [address[1]]]])
        i += 1
        if after[i].code == b'\x51':
            shape(after[i], 'PUSH', pushed(reg(1), temp(267520)), b'\x08')
            dst, src = reg_copy(after[i+1])
            insist(dst == 1 and src >= 3, 'not-full-ECX-redefinition')
            i += 2
    use = after[i]
    b = use.code
    if b[0] == 0x89:
        insist(store(use, False) == alias, 'store-not-of-result:' + b.hex())
    elif b == bytes((0x85, 0xc0 + 9*alias)):
        shape(use, 'TEST', [['COPY', ['register', 512, 1], [const(0, 1)]],
                            ['COPY', ['register', 523, 1], [const(0, 1)]],
                            ['INT_AND', temp(673280), [reg(alias), reg(alias)]]] + flags(temp(673280)))
    elif len(b) == 2 and b[0] == 0x3b and b[1]-8*alias in (0xc3, 0xc5, 0xc6, 0xc7):
        value, out = temp(404736), temp(405248)
        shape(use, 'CMP', [['COPY', value, [reg(b[1] & 7)]],
                           ['INT_LESS', ['register', 512, 1], [reg(alias), value]],
                           ['INT_SBORROW', ['register', 523, 1], [reg(alias), value]],
                           ['INT_SUB', out, [reg(alias), value]]] + flags(out))
    elif b in (b'\x33\xc9', b'\x33\xd2'):
        raise Refusal('invalidated-volatile-input:' + b.hex())
    else:
        raise Refusal('before-pointer-consumption:' + use.name + ':' + b.hex())
    return cleanup, first or use, use


def witness(window, owners, arrivals, returns, prior):
    prev, near, call, *after = window
    pc, owner, target = call.pc, call.owner, call.target
    insist(pc not in prior, 'prior-W10-service')
    insist(call.name == 'CALL' and target in SERVICE, 'not-direct-CALL')
    insist(owner and owner not in owners.thunks, 'unowned-or-thunk-caller')
    insist((call.kind, call.reason) == ('stop', 'call-thunk'), 'not-a-call-thunk-stop')
    insist(call.code == relative(0xe8, pc, target), 'not-E8-to-exact-provider')
    shape(call, 'CALL', call_ops(pc, target), b'\x08')
    push = near
    if near.name != 'PUSH':
        insist(prev.name == 'PUSH', 'no-immediate-push-in-window:' + near.code.hex())
        push = prev
        if near.code[0] in (0xc6, 0xc7, 0x88, 0x89):
            store(near, True)
        else:
            raise Refusal('unproved-intervening-operation:' + near.code.hex())
    size = immediate(push)
    cleanup, use, last = continuation(after)
    cursor = push.pc
    for row in window[window.index(push):window.index(last)+1]:
        insist(cursor == row.pc, 'instruction-gap@' + hex(cursor))
        insist(row.owner == owner and all(owners.owner(a) == owner for a in range(row.pc, row.end)),
               'owner-mismatch@' + hex(row.pc))
        insist(row is call or (row.kind == 'native' and not row.reason and not row.target),
               'not-ordinary-native@' + hex(row.pc))
        cursor = row.end
    for a in range(push.pc + 1, last.end):
        if a in arrivals:
            raise Refusal(f'alternate-reference@{a:#x}:{arrivals[a]}')
        insist(a not in returns or (a == call.end and returns[a] == pc), 'foreign-return@' + hex(a))
    insist(returns.get(call.end) == pc, 'no-checked-resume')
    return push, size, cleanup, use, last


def grant(call):
    return '\t'.join([hex(call.pc), hex(call.owner), hex(call.end), hex(call.target), hex(SLOT), SERVICE[call.target]])


def peer_rows(data):
    lines = data.decode('ascii').splitlines(keepends=True)
    require(len(lines) > 1 and lines[0] == HEADER, 'peer header or empty proposal')
    result = {}
    previous = 0
    for line in lines[1:]:
        fields = line.split('\t')
        require(len(fields) == 6, 'peer column count')
        pc, owner, resume, target, slot = (int(s, 16) for s in fields[:5])
        require(previous < pc < 2**32 - 5 and 0 < owner < 2**32 and resume == pc + 5 and
                target in SERVICE and slot == SLOT and line == '\t'.join([hex(pc), hex(owner), hex(resume),
                hex(target), hex(SLOT), SERVICE[target]]) + '\n', 'peer row not canonical')
        result[pc] = line[:-1]
        previous = pc
    return result


def controls():
    """Invented static records, not alterations of a game window or an interpreter."""
    start = 0x510000
    owners = Ownership(b'entry_va\tthunk\tbody_byte_count\tinclusive_ranges\n510000\t0\t64\t510000-51003f\n')
    # Synthetic nonadjacent PUSH 0x45; MOV [ESP+0x30],EBX; CALL; MOV
    # EDI,EAX; ADD ESP,4; MOV [ESP+0x20],EDI. The extra rows are outside
    # the witness; an edge to the *start* of the PUSH is legal.
    def native(a, b, m, ops, widths=b''):
        return Row(start+a, bytes.fromhex(b), start, m, 'native', 0, '', ops, widths)

    def slot(a, b, source, disp):
        return native(a, b, 'MOV', [['INT_ADD', temp(30208), [const(disp), ESP]],
                                    ['COPY', temp(41728), [reg(source)]],
                                    ['STORE', None, [RAM, temp(30208), temp(41728)]]], b'\x04')

    push = native(0, '6a45', 'PUSH', pushed(const(0x45), temp(543488)), b'\x08')
    bridge = slot(2, '895c2430', 3, 48)
    pc = start + 6
    call = Row(pc, relative(0xe8, pc, NEW), start, 'CALL', 'stop', NEW, 'call-thunk', call_ops(pc, NEW), b'\x08')
    copy = native(11, '8bf8', 'MOV', [['COPY', reg(7), [EAX]]])
    clean = native(13, '83c404', 'ADD', CLEAN)
    use = slot(16, '897c2420', 7, 32)
    basic = [push, bridge, call, copy, clean, use]
    returns = {pc+5: pc}
    arrivals = {start: 'entry'}
    expected = (push, 0x45, clean, copy, use)
    require(witness(basic, owners, arrivals, returns, {}) == expected, 'synthetic scalar')
    array = replace(call, target=ARRAY, code=relative(0xe8, pc, ARRAY), ops=call_ops(pc, ARRAY))
    long_push = native(1, '6802030000', 'PUSH', pushed(const(0x302), temp(544512)), b'\x08')
    wide = [native(0, '90', 'NOP', []), long_push, array, copy, clean, use]
    require(witness(wide, owners, arrivals, returns, {}) == (long_push, 0x302, clean, copy, use), 'synthetic array')
    negative = 0

    def deny(window, reason, edges=arrivals, ret=returns, prior=(), layout=owners):
        nonlocal negative
        try:
            witness(window, layout, edges, ret, prior)
        except Refusal as exc:
            require(str(exc).startswith(reason), 'wrong control reason: ' + str(exc))
            negative += 1
            return
        raise ValueError('unexpected acceptance: ' + reason)

    def changed(i, row):
        return basic[:i] + [row] + basic[i+1:]

    for code in ('6a00', '6aff', '6a80', '68ffffffff'):
        deny(changed(0, replace(push, code=bytes.fromhex(code))), 'zero-or-negative')
    for code in ('52', '666a45', 'ff30'):
        deny(changed(0, replace(push, code=bytes.fromhex(code))), 'not-immediate')
    deny(changed(0, replace(push, code=b'\x68\x01\x00\x00\x01')), 'exceeds-arena')
    deny(changed(0, replace(push, ops=pushed(const(0x44), temp(543488)))), 'IR-or-width')
    deny(changed(1, slot(2, '895c2403', 3, 3)), 'not-proven-disjoint')
    deny(changed(1, replace(bridge, code=b'\x89\x5c\x44\x30')), 'indexed-or-short')
    deny(changed(1, replace(bridge, code=b'\x90')), 'unproved-intervening')
    deny(changed(1, replace(bridge, pc=start+3)), 'instruction-gap')
    deny(changed(1, replace(bridge, kind='stop')), 'not-ordinary-native')
    deny(changed(2, replace(call, code=array.code)), 'not-E8')
    deny(changed(2, replace(call, code=b'\xff\x15\x00\x00\x00\x00')), 'not-E8')
    deny(changed(2, replace(call, ops=call_ops(pc+1, NEW))), 'IR-or-width')
    deny(changed(2, replace(call, ops=call_ops(pc, ARRAY))), 'IR-or-width')
    deny(changed(2, replace(call, reason='offline-policy')), 'not-a-call-thunk')
    deny(changed(2, replace(call, owner=0)), 'unowned')
    deny(changed(2, replace(call, target=NEW+1)), 'not-direct-CALL')
    deny(changed(3, replace(copy, code=b'\x8b\xc7', ops=[['COPY', EAX, [reg(7)]]])), 'not-full-EAX-copy')
    deny(changed(3, replace(copy, code=b'\x8b\xe0')), 'ESP-write')
    deny(changed(4, replace(clean, code=b'\x83\xc4\x0c')), 'not-exact-four-byte')
    deny(changed(5, slot(16, '89742420', 6, 32)), 'store-not-of-result')
    deny(changed(5, replace(use, code=b'\x33\xc9')), 'invalidated-volatile-input')
    deny(changed(5, replace(use, code=b'\x8b\xf8')), 'before-pointer-consumption')
    deny(changed(5, replace(use, code=b'\x84\xc0')), 'before-pointer-consumption')
    deny(changed(5, replace(use, owner=start+32)), 'owner-mismatch')
    short = Ownership(b'entry_va\tthunk\tbody_byte_count\tinclusive_ranges\n510000\t0\t19\t510000-510012\n')
    deny(basic, 'owner-mismatch', layout=short)
    for i, row in enumerate(basic):
        deny(changed(i, replace(row, ops=row.ops[:-1])), 'IR-or-width')
        deny(changed(i, replace(row, widths=row.widths+b'\x04')), 'IR-or-width')
    for addr in range(start+1, use.end):
        deny(basic, 'alternate-reference', edges={addr: 'test-edge'})
    raw = {}
    raw_arrivals(b'\x99' + pc.to_bytes(4, 'little'), {pc: (pc, 5)}, raw)
    deny(basic, 'alternate-reference', edges=raw)
    deny(basic, 'foreign-return', ret={pc+5: start-4})
    deny(basic, 'no-checked-resume', ret={})
    deny(basic, 'prior-W10', prior={pc})
    valid = HEADER + grant(call) + '\n'
    require(peer_rows(valid.encode()) == {pc: grant(call)}, 'valid synthetic TSV')
    for text in (HEADER, valid.rstrip(), valid.replace('0x510006', '0x0510006'), valid + grant(call) + '\n',
                 valid.replace('allocate_new', 'allocate_array'), valid.replace('0x8a4690', '0x8a4694'),
                 valid.replace('0x51000b', '0x51000c'), valid.replace('\t', ' ')):
        try:
            peer_rows(text.encode())
        except ValueError:
            negative += 1
        else:
            raise ValueError('noncanonical TSV accepted')
    return {'positive': 3, 'refused': negative}


def review(repo, guard=None, out=None):
    synthetic = controls()
    manifest = json.loads(checked(repo / W16 / 'INDEX.json', '55d084c52340d9687bc8769161ab65a27972d835e10198adadbc895cae3906df'))
    require(manifest['integrity']['generated/sites.tsv'] == PINS[W16 + 'generated/sites.tsv'], 'W16 generation identity')
    image, functions, evidence, sites, constructors, startup, meta = (checked(repo / p, h) for p, h in PINS.items())
    index = json.loads(meta)
    require(index['sha256'] == sha256(image).hexdigest() and index['ram_id'] == 417, 'index identity')
    data = {name: checked(repo / INDEX / name, h) for name, h in index['artifacts'].items()}
    owners = Ownership(functions)
    windows, selected, arrivals, returns, registrations = neighborhoods(sites, owners)
    rows = listing(data, index, image, selected, arrivals)
    raw_arrivals(image, selected, arrivals)
    prior = provider(image, owners, rows, json.loads(evidence))
    require({pc: (rows[pc].owner, rows[pc].end, rows[pc].target) for pc in windows if rows[pc].kind == 'service'}
            == prior and len(prior) == 4, 'W10 services changed')
    roots = {little(image[a-BASE:a-BASE+4]) for a in range(0x8a4a48, 0x8a68d0, 4)} - {0}
    require(len(roots) == 1301 and roots <= owners.entries.keys(), 'initializer roots')
    first = Counter(int(r['first_site'], 16) for r in table(constructors) if r['first_site'])
    phases = {r['name']: {int(x['va'], 16) for x in r['first_stops']} for r in json.loads(startup)['native_review']}
    peer = peer_rows(checked(guard, GUARD_PIN)) if guard else {}
    receipts = {}
    if guard:
        receipts = {int(r['pc'], 16): r for r in table(checked(guard.with_name('per_site.tsv'), RECEIPT_PIN))
                    if r['verdict'] == 'proved'}
        require(receipts.keys() == peer.keys(), 'peer receipts differ from peer proposals')
    results, accepted, common = [], {}, {}
    refusals = Counter()
    priority = []
    for pc, addresses in windows.items():
        window = [rows[a] for a in addresses]
        call = window[2]
        root = ('registration' if call.owner in registrations else 'other') if call.owner in roots else ''
        phase = ','.join(name for name, stops in phases.items() if pc in stops)
        try:
            push, size, clean, use, last = witness(window, owners, arrivals, returns, prior)
        except Refusal as exc:
            reason = str(exc)
            refusals[reason.split(':')[0].split('@')[0]] += 1
            detail = [''] * 8
            span = window
        else:
            # Review inventory is not a proposal. Restrict to the W16 startup
            # frontier plus the array family with an adjacent PUSH and early cleanup.
            eligible = first[pc] or pc in phases['app'] or (
                call.target == ARRAY and push.end == pc and clean.pc == call.end)
            if not eligible:
                reason = 'outside-proposal-scope'
            else:
                accepted[pc] = grant(call)
                if pc in peer:
                    receipt = receipts[pc]
                    require(accepted[pc] == peer[pc] and
                            [receipt[k] for k in ('size_pc', 'size', 'cleanup', 'first', 'use')] ==
                            list(map(hex, (push.pc, size, clean.pc, use.pc, last.pc))),
                            'peer evidence conflict at ' + hex(pc))
                    common[pc] = accepted[pc]
                reason = 'agreed' if pc in common else ('not-in-independent-set' if guard else 'local-only')
            detail = [hex(push.pc), hex(size), hex(clean.pc), hex(use.pc), use.name, hex(last.pc), last.name, hex(last.end)]
            span = window[window.index(push):window.index(last)+1]
        if root or phase or first[pc] or (pc in accepted and call.target == ARRAY):
            priority.append([hex(pc), root, phase, reason, *detail])
        results.append([hex(pc), hex(call.owner), hex(call.end), hex(call.target), reason, *detail, root, phase,
                        str(first[pc]), hex(span[0].pc), ' '.join(r.code.hex() for r in span),
                        ' '.join(r.widths.hex() or '-' for r in span)])
    summary = {'inputs_sha256': {**PINS, **{INDEX+k: v for k, v in index['artifacts'].items()}},
               'controls': synthetic, 'direct_references': len(windows),
               'outside_scope': sum(r[4] == 'outside-proposal-scope' for r in results),
               'local': len(accepted), 'peer': len(peer), 'agreed': len(common),
               'local_services': dict(Counter(SERVICE[rows[p].target] for p in accepted)),
               'agreed_services': dict(Counter(SERVICE[rows[p].target] for p in common)),
               'constructor_first_stops_covered_locally': sum(first[p] for p in accepted),
               'constructor_first_stops_agreed': sum(first[p] for p in common),
               'refusals': dict(sorted(refusals.items())), 'priority': priority,
               'peer_not_proposed': len(peer.keys() - accepted.keys()),
               'local_only': [hex(p) for p in accepted if p not in peer] if guard else []}
    if guard:
        summary['peer_sha256'] = GUARD_PIN
        summary['peer_receipts_sha256'] = RECEIPT_PIN
    if out:
        require(common and guard, 'a nonempty independent intersection is mandatory')
        grants = (HEADER + ''.join(line + '\n' for line in common.values())).encode('ascii')
        require(peer_rows(grants) == common, 'grant serialization mismatch')
        ledger = ('pc\towner\tresume\ttarget\tdecision\tpush\tsize\tcleanup\tfirst\tfirst_form\tuse\tuse_form\tend_exclusive\troot\tphase\t'
                  'constructor_first_count\twindow_start\tbytes\tspace_widths\n' +
                  ''.join('\t'.join(line) + '\n' for line in results)).encode('ascii')
        summary['outputs_sha256'] = {'new_grants.tsv': sha256(grants).hexdigest(), 'witness.tsv': sha256(ledger).hexdigest()}
        out.mkdir(parents=True, exist_ok=True)
        (out / 'witness.tsv').write_bytes(ledger)
        (out / 'summary.json').write_bytes((json.dumps(summary, indent=2) + '\n').encode('ascii'))
        (out / 'new_grants.tsv').write_bytes(grants)
    return summary


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--guard', type=Path)
    parser.add_argument('--out', type=Path)
    options = parser.parse_args()
    if options.out and not options.guard:
        parser.error('--out requires --guard')
    result = review(options.repo, options.guard, options.out)
    print(json.dumps({k: v for k, v in result.items() if k not in ('inputs_sha256', 'peer_only', 'priority')}, indent=2))
    for item in result['priority']:
        print(' '.join(item))
