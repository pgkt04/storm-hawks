"""Independent W35 normal-product witness: PE bytes, W22 typed shapes and labels only.

A proposal is local evidence. No operation, import or recovered body is evaluated.
"""
import argparse
from collections import defaultdict, deque
from functools import lru_cache
from hashlib import sha256
import gzip
from io import BytesIO
import json
from pathlib import Path
import re
from struct import unpack_from
from typing import NamedTuple

BASE, TARGET, SLOT = 0x400000, 0x696cd6, 0x8a49d8
DLL, IMPORT = 'd3dx9_36.dll', 'D3DXVec3TransformNormal'
KINDS = {'normal_product': (TARGET, SLOT, IMPORT),
         'matrix_product': (0x696cac, 0x8a495c, 'D3DXMatrixMultiply')}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W22 = 'runs/sho-script-owners-913311e/export'
OLD = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
NEW = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
CAT = {OLD: '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1',
       NEW: '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'}
OVERLAY = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
PROGRAM = '7a077c0a28426c49264cb9425807ccbc4afee5ad7c718559e3be13a3f2db41de'
SERVICES = '97c550ea44dd7d19e682c2174114e22abff3f7d84d4d04a33786191015b2603a'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def digest(data):
    return sha256(data).hexdigest()


def sealed(path, pin):
    data = path.read_bytes()
    need(digest(data) == pin, f'pin {path}')
    return data


def integer(data, at, size=4, signed=False):
    need(0 <= at <= len(data) - size, 'short field')
    return int.from_bytes(data[at:at + size], 'little', signed=signed)


def raw_calls(text, address, target):
    return {address + i for m in re.finditer(b'\xe8', text)
            if (i := m.start()) + 5 <= len(text)
            and address + i + 5 + unpack_from('<i', text, i + 1)[0] == target}


class PE:
    def __init__(self, root):
        raw = self.raw = sealed(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
        nt = integer(raw, 60)
        opt = nt + 24
        need(raw[nt:nt + 6] == b'PE\0\0L\x01' and integer(raw, opt, 2) == 267
             and integer(raw, opt + 28) == BASE, 'PE32')
        sections = []
        for n in range(integer(raw, nt + 6, 2)):
            at = opt + integer(raw, nt + 20, 2) + n * 40
            _, va, size, off = unpack_from('<IIII', raw, at + 8)
            if integer(raw, at + 36) & 0x20000000:
                sections.append((va, size, off))
        (lo, length, pos), = sections
        need(lo == pos, 'code file offset')
        self.text = raw[pos:pos + length]
        self.start = BASE + lo
        self.calls = raw_calls(self.text, self.start, TARGET)
        need(self.at(TARGET, 6) == b'\xff\x25' + SLOT.to_bytes(4, 'little'), 'FF25')
        desc = integer(raw, opt + 104)
        end = desc + integer(raw, opt + 108)
        matches = []
        while desc + 20 <= end and integer(raw, desc + 12):
            ilt, _, _, name, iat = unpack_from('<5I', raw, desc)
            if raw[name:raw.index(0, name)] == DLL.encode():
                index = SLOT - BASE - iat
                need(ilt and index >= 0 and index % 4 == 0 and all(
                    integer(raw, ilt + j) for j in range(0, index, 4)), 'import ordinal')
                rva = integer(raw, ilt + index)
                need(rva == integer(raw, SLOT - BASE) and not rva & 0x80000000
                     and raw[rva + 2:raw.index(0, rva + 2)] == IMPORT.encode(), 'import name')
                matches.append(dict(descriptor=hex(BASE + desc), lookup=hex(BASE + ilt + index),
                                    name=hex(BASE + rva), hint=integer(raw, rva, 2), slot=hex(SLOT)))
            desc += 20
        self.binding, = matches

    def at(self, pc, n):
        need(self.start <= pc <= self.start + len(self.text) - n, 'outside code')
        return self.raw[pc - BASE:pc - BASE + n]


class Site(NamedTuple):
    pc: int
    n: int
    count: int
    owner: int
    mnemonic: str
    kind: str
    target: int
    reason: str

    def next(self):
        return self.pc + self.n


def parse_site(line):
    p, n, count, owner, mnemonic, kind, target, reason = line.decode('ascii').rstrip('\n').split('\t')
    return Site(int(p, 16), int(n), int(count), int(owner or '0', 16), mnemonic, kind,
                int(target or '0', 16), reason)


class Evidence:
    def __init__(self, root, baseline, sites_sha, catalog_sha):
        self.pe = PE(root)
        need(sites_sha in CAT and CAT[sites_sha] == catalog_sha, 'predecessor identity')
        self.catalog = sealed(baseline / 'generated.json', catalog_sha)
        catalog = json.loads(self.catalog)['files']
        need(catalog['sites.tsv'] == sites_sha and catalog['program.cpp'] == PROGRAM
             and catalog['services.tsv'] == SERVICES and catalog['gaps.tsv'] == GAPS, 'catalog')
        self.sites = sealed(baseline / 'sites.tsv', sites_sha)
        self.services = sealed(baseline / 'services.tsv', SERVICES)
        self.gaps = sealed(baseline / 'gaps.tsv', GAPS)
        program = sealed(baseline / 'program.cpp', PROGRAM)
        self.blocks = [tuple(int(x, 16) for x in m) for m in re.findall(
            rb'^\{(0x\w+),(0x\w+),(0x\w+),&', program, re.M)]
        self.edges = {int(p, 16): (int(t, 16), int(r, 16)) for p, t, r in re.findall(
            rb'^\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::[^}]+)?\},$', program, re.M)}
        need((len(self.blocks), len(self.edges)) == (45790, 61385), 'program census')
        self.parents = defaultdict(list)
        for p, (t, _) in self.edges.items():
            self.parents[t].append(p)
        self.arms = {}
        if sites_sha == NEW:
            need(catalog['switches.tsv'] == OVERLAY, 'switch catalog')
            for row in sealed(baseline / 'switches.tsv', OVERLAY).splitlines()[1:]:
                p, owner, *_, targets = row.split(b'\t')
                branch = self.site(int(p, 16))
                arms = tuple(int(a, 16) for a in targets.split(b','))
                need(branch.kind == 'switch' and not branch.target and branch.mnemonic == 'JMP'
                     and len(set(arms)) == 5 and all(self.site(a).owner == branch.owner
                     == int(owner, 16) for a in arms), 'switch shape')
                self.arms[branch.pc] = arms
        else:
            need(not (baseline / 'switches.tsv').exists(), 'unexpected switch')
        export = root / W22
        functions = sealed(export / 'functions.tsv', '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
        self.owners = {}
        self.ranges = []
        for line in functions.splitlines()[1:]:
            entry, name, thunk, _, _, ranges = line.split(b'\t')
            owner = int(entry, 16)
            self.owners[owner] = name, int(thunk)
            for item in ranges.split(b';'):
                a, z = item.split(b'-')
                self.ranges.append((int(a, 16), int(z, 16) + 1, owner))
        need(self.owners[TARGET] == (IMPORT.encode(), 1), 'thunk name')
        source = export / 'indexed/sho.text.jsonl.gz'
        self.packed = sealed(source, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
        self.widths = sealed(Path(str(source) + '.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
        sealed(Path(str(source) + '.registers.tsv'), 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489')
        index = sealed(Path(str(source) + '.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
        self.index = {int(b, 16): tuple(map(int, parts)) for b, *parts in
                      (line.split() for line in index.splitlines()[1:])}

    @lru_cache(8)
    def ledger(self, band):
        at = self.sites.index(b'\n' + hex(band >> 16).encode()) + 1
        end = self.sites.find(b'\n' + hex((band >> 16) + 1).encode(), at)
        rows, prev = {}, {}
        for line in self.sites[at:end if end != -1 else None].splitlines():
            row = parse_site(line)
            rows[row.pc] = row
            prev[row.next()] = row
        return rows, prev

    def site(self, pc):
        return self.ledger(pc & ~65535)[0][pc]

    def previous(self, pc):
        return self.ledger((pc - 1) & ~65535)[1][pc]

    def inflate(self, b):
        start, length, *_ = self.index[b]
        return gzip.decompress(self.packed[start:start + length])

    @lru_cache(4)
    def listing(self, b):
        _, _, count, _, _, _, off, n = self.index[b]
        width = off
        items = {}
        for line in BytesIO(self.inflate(b)):
            pc = int(line[1:line.index(b',')])
            end = width + line.count(b'"space"')
            items[pc] = line, self.widths[width:end]
            width = end
        need(len(items) == count and width == off + n, 'selector partition')
        return items

    @lru_cache(32768)
    def typed(self, pc):
        row = self.site(pc)
        line, widths = self.listing(pc & ~65535)[pc]
        at, size, mnemonic, ops = json.loads(line)
        need((at, size, len(ops), mnemonic) == (pc, row.n, row.count, row.mnemonic), 'typed row')
        return ops, widths

    def code(self, pc):
        return self.pe.at(pc, self.site(pc).n)

    def record(self, pc):
        line, widths = self.listing(pc & ~65535)[pc]
        self.typed(pc)
        return [hex(pc), self.code(pc).hex(), self.site(pc).mnemonic, widths.hex(), digest(line)]


ESP = ['register', 16, 4]
RAM = ['space', 'ram', 0]
FOUR = ['const', 4, 4]
DECREMENT = ['INT_SUB', ESP, [ESP, FOUR]]


def reg(i):
    return ['register', i * 4, 4]


def check_call(pc, target, code, ops, widths):
    need(len(code) == 5 and code[0] == 232 and pc + 5 + integer(code, 1, signed=True) == target
         and widths == b'\x08' and ops == [DECREMENT,
         ['STORE', None, [RAM, ESP, ['const', pc + 5, 4]]],
         ['CALL', None, [['ram', target, 4]]]], 'E8 saved return or operand')


def check_push(code, ops, widths):
    need(len(code) == 1 and 80 <= code[0] <= 87 and widths == b'\x08', 'PUSH width')
    i = code[0] - 80
    tmp = ['unique', 267520, 4]
    need(i != 4 and ops == [['COPY', tmp, [reg(i)]], DECREMENT,
                            ['STORE', None, [RAM, ESP, tmp]]], 'PUSH identity')
    return i


def stack_disp(code, ops):
    # Require the unindexed, positive ESP+disp8/disp32 SIB encoding and exact typed base.
    if len(code) < 4 or code[2] != 36 or code[1] & 199 not in (68, 132):
        return None
    n = 1 if code[1] & 192 == 64 else 4
    if len(code) != 3 + n:
        return None
    d = integer(code, 3, n, signed=True)
    if d <= 0:
        return None
    tmp = ['unique', 30208 if n == 1 else 32512, 4]
    need(ops[0] == ['INT_ADD', tmp, [['const', d, 4], ESP]], 'typed local')
    return d


def overlaps(offsets, sizes, floor, limit):
    for i, (d, n) in enumerate(zip(offsets, sizes, strict=True)):
        if d % 4 or d < floor or d + n > limit:
            return True
        for j in range(i):
            if j == 0 and d == offsets[0] and n == sizes[0]:
                continue
            if d < offsets[j] + sizes[j] and offsets[j] < d + n:
                return True
    return False


def reservation(ev, owner):
    pc = owner
    for literal in (b'\x55', b'\x8b\xec', b'\x83\xe4\xf0'):
        row = ev.site(pc)
        need(row.owner == owner and row.kind == 'native' and ev.code(pc) == literal, 'aligned prefix')
        ops, widths = ev.typed(pc)
        if literal == b'\x55':
            check_push(literal, ops, widths)
        elif literal == b'\x8b\xec':
            need(ops == [['COPY', reg(5), [ESP]]], 'frame base')
        else:
            need(['INT_AND', ESP, [ESP, ['const', 0xfffffff0, 4]]] in ops, 'aligned ESP')
        pc = row.next()
    saved, size = [], None
    for _ in range(40):
        row = ev.site(pc)
        if row.kind != 'native' or row.owner != owner:
            break
        ops, widths = ev.typed(pc)
        code = ev.code(pc)
        if code[:2] in (b'\x81\xec', b'\x83\xec') and not size:
            size = integer(code, 2, len(code) - 2, signed=True)
            need(size > 0 and ['INT_SUB', ESP, [ESP, ['const', size, 4]]] in ops, 'local reservation')
        elif code in (b'\x53', b'\x56', b'\x57'):
            need(size and code not in saved, 'saved register prefix')
            check_push(code, ops, widths)
            saved.append(code)
        elif any(dst == ESP for _, dst, _ in ops):
            break
        pc = row.next()
    need(size and saved, 'missing locals')
    floor = 12 + 4 * len(saved)
    return floor, floor + size, ev.pe.at(owner, pc - owner).hex()


def setup(ev, call):
    # Backward def-use only. Each outstanding PUSH contributes four bytes to the
    # displacement of an earlier LEA. No integer or FP data operation is evaluated.
    at, pushes = call.pc, []
    need_reg = defaultdict(list)
    origins, stores, window, reasons = {}, [], [], []
    while len(pushes) < 3 or need_reg:
        row = ev.previous(at)
        if row.kind != 'native' or row.owner != call.owner:
            reasons.append(f'cut {row.kind} {hex(row.pc)} pending {sorted(need_reg)}')
            break
        at = row.pc
        window.append(at)
        code, (ops, widths) = ev.code(at), ev.typed(at)
        if row.mnemonic == 'PUSH':
            if len(pushes) == 3 or len(code) != 1 or not 80 <= code[0] <= 87:
                reasons.append(f'nonlocal PUSH {hex(at)}:{code.hex()}')
                break
            need_reg[check_push(code, ops, widths)].append(len(pushes))
            pushes.append(at)
            continue
        if any(dst == ESP for _, dst, _ in ops):
            reasons.append(f'ESP change {hex(at)}')
            break
        for i in tuple(need_reg):
            touched = any(dst and dst[0] == 'register' and dst[1] < 4 * i + 4
                          and dst[1] + dst[2] > 4 * i for _, dst, _ in ops)
            if not touched:
                continue
            roles = need_reg.pop(i)
            if code[0] == 141 and (code[1] >> 3) & 7 == i and (disp := stack_disp(code, ops)):
                need(not widths and ops[1:] == [['COPY', reg(i), [ops[0][1]]]], 'LEA destination')
                for role in roles:
                    origins[role] = (disp + 4 * len(pushes), at)
            elif len(code) == 2 and code[0] == 139 and code[1] >> 3 == 24 + i:
                source = code[1] & 7
                need(not widths and ops == [['COPY', reg(i), [reg(source)]]], 'copy destination')
                need_reg[source].extend(roles)
            else:
                reasons.append(f'exterior {roles} at {hex(at)}:{code.hex()}')
        for op, dst, args in ops:
            if op == 'STORE':
                body = code[2:] if code.startswith(b'\xf3\x0f') else code
                d = stack_disp(body, ops) if row.mnemonic in ('MOVSS', 'FSTP', 'MOV') else None
                if not d or args != [RAM, ops[0][1], args[2]] or args[2][2] != 4 or widths != b'\x04':
                    reasons.append('unresolved intervening store ' + hex(at))
                else:
                    stores.append((at, d + 4 * len(pushes)))
            if dst and dst[0] == 'ram':
                reasons.append('exterior write ' + hex(at))
        if reasons:
            break
    proof = dict(first=hex(at), pushes=[hex(x) for x in pushes],
                 origins={str(i): [hex(d), hex(p)] for i, (d, p) in origins.items()},
                 interleaved=[[hex(p), hex(d)] for p, d in stores],
                 packet=[ev.record(p) for p in [*reversed(window), call.pc, call.next()]],
                 holds=reasons)
    if not reasons:
        offsets = [origins[i][0] for i in range(3)]
        low, high, prefix = reservation(ev, call.owner)
        proof.update(offsets=list(map(hex, offsets)), local=[hex(low), hex(high)], prefix=prefix)
        if overlaps(offsets, (12, 12, 64), low, high):
            reasons.append('nonlocal or overlapping extent')
        if any(d not in range(offsets[1], offsets[1] + 12, 4) for _, d in stores):
            reasons.append('interleaved write outside staged input')
    return proof


FLAGS = (512, 514, 516, 518, 519, 523)
CONDITIONS = tuple(range(0x1090, 0x1094))
VOLATILE = frozenset((*range(4, 12), *FLAGS, *CONDITIONS, *range(0x10ac, 0x10b0),
                      *(0x1200 + 64 * i + j for i in range(8) for j in range(16))))


def aliases(v):
    if not v or v[0] != 'register':
        return ()
    _, offset, size = v
    if 0x280 <= offset < 0x284:
        return FLAGS
    if 0x10a2 <= offset < 0x10a4:
        return CONDITIONS
    return range(offset, offset + size)


def def_use(ops, stale, eax):
    event = None
    # A conditional transfer may skip the remaining writes in the same instruction.
    conditional = False
    for opcode, dst, args in ops:
        for arg in args:
            used = aliases(arg)
            if stale.intersection(used):
                return stale, eax, event, 'volatile ' + str(arg)
            if eax and any(x < 4 for x in used):
                event, eax = 'read', False
        changed = aliases(dst)
        if not conditional:
            if eax and any(x < 4 for x in changed):
                if dst != reg(0):
                    return stale, eax, event, 'partial EAX write'
                event, eax = 'overwrite', False
            if stale.intersection(changed):
                stale = stale.difference(changed)
        conditional |= opcode == 'CBRANCH'
    return stale, eax, event, None


def check_return(ev, row):
    code = ev.code(row.pc)
    ops, widths = ev.typed(row.pc)
    expected = [['LOAD', reg(161), [RAM, ESP]], ['INT_ADD', ESP, [ESP, FOUR]]]
    if len(code) == 3 and code[0] == 194:
        expected.append(['INT_ADD', ESP, [ESP, ['const', integer(code, 1, 2), 4]]])
    else:
        need(code == b'\xc3', 'nonstandard return')
    expected.append(['RETURN', None, [reg(161)]])
    need(ops == expected and widths == b'\x08', 'typed return')


def successors(row, arms):
    if row.kind == 'switch':
        return arms[row.pc]
    if row.kind == 'branch':
        return (row.target,) if row.mnemonic == 'JMP' else (row.target, row.next())
    need(row.kind == 'native', 'non-local successor')
    return (row.next(),)


def edge(ev, pc):
    row = ev.site(pc)
    need(row.kind == 'call' and ev.edges[pc] == (row.target, row.next()), 'direct edge')
    check_call(pc, row.target, ev.code(pc), *ev.typed(pc))
    return row.next()


def suffix(ev, start):
    work = deque([(start, VOLATILE, True, ())])
    seen, events, cuts, links, hazards = set(), set(), set(), set(), set()
    while work and not hazards:
        state = work.popleft()
        if state in seen:
            continue
        seen.add(state)
        pc, stale, eax, saved = state
        if len(seen) > 32000 or len(saved) > 32:
            hazards.add(f'unclosed suffix {hex(pc)}')
            break
        row = ev.site(pc)
        ops, _ = ev.typed(pc)
        if row.kind in ('stop', 'service'):
            cuts.add(f'{row.kind} {hex(pc)} eax={int(eax)}')
            if row.mnemonic in ('CALL', 'JMP') and any(op in ('CALLIND', 'BRANCHIND') for op, _, _ in ops):
                _, _, event, failure = def_use(ops, stale, eax)
                if event == 'read' or failure:
                    hazards.add(f'indirect operand {hex(pc)} {failure or event}')
            continue
        stale, eax, event, failure = def_use(ops, stale, eax)
        if event:
            events.add(f'{event} {hex(pc)}')
            if event == 'read':
                hazards.add(f'unresolved EAX use {hex(pc)}')
        if failure:
            hazards.add(f'{hex(pc)} {failure}')
            continue
        if row.kind == 'call':
            links.add((pc, row.target, edge(ev, pc)))
            work.append((row.target, stale, eax, saved + (row.next(),)))
        elif row.kind == 'ret':
            check_return(ev, row)
            if saved:
                work.append((saved[-1], stale, eax, saved[:-1]))
            elif ev.parents[row.owner]:
                for caller in ev.parents[row.owner]:
                    ret = edge(ev, caller)
                    links.add((caller, row.owner, ret))
                    work.append((ret, stale, eax, ()))
            else:
                cuts.add(f'no published parent {hex(pc)} eax={int(eax)}')
        elif row.kind in ('branch', 'switch', 'native'):
            for target in successors(row, ev.arms):
                if ev.site(target).owner != row.owner:
                    hazards.add(f'exterior {hex(pc)}->{hex(target)}')
                else:
                    work.append((target, stale, eax, saved))
        else:
            hazards.add(f'unknown boundary {hex(pc)} {row.kind}')
    return dict(states=len(seen), eax=sorted(events), ends=sorted(cuts), hazards=sorted(hazards),
                calls=[list(map(hex, e)) for e in sorted(links)])


def first_contacts(ev, resume, offsets):
    # This linear evidence deliberately ends at a control transfer, before any
    # assumption about another call's convention or a subsequent ESP adjustment.
    pc, level, found = resume, 12, {}
    while ev.site(pc).kind == 'native':
        row = ev.site(pc)
        ops, _ = ev.typed(pc)
        locations = {tuple(ESP): level}
        for opcode, dst, args in ops:
            if opcode == 'INT_ADD' and args[1] == ESP and args[0][0] == 'const':
                locations[tuple(dst)] = level + args[0][1]
            if opcode in ('STORE', 'LOAD'):
                address = locations.get(tuple(args[1]))
                size = (dst if opcode == 'LOAD' else args[2])[2]
                action = opcode
            elif row.mnemonic == 'LEA' and opcode == 'COPY':
                address = locations.get(tuple(args[0]))
                size, action = 1, 'LEA'
            else:
                continue
            if address is not None:
                for i, (d, n) in enumerate(zip(offsets, (12, 12, 64), strict=True)):
                    if address < d + n and d < address + size:
                        found.setdefault(str(i), [hex(pc), action, hex(address), n if action == 'LEA' else size])
        if any(dst == ESP for _, dst, _ in ops):
            if row.mnemonic not in ('PUSH', 'POP'):
                break
            level += -4 if row.mnemonic == 'PUSH' else 4
        pc = row.next()
    return dict(cut=hex(pc), contacts=found)


def project(ev):
    thunk = ev.site(TARGET)
    need(thunk == Site(TARGET, 6, 1, TARGET, 'JMP', 'stop', 0, 'indirect-or-local-branch')
         and ev.typed(TARGET) == ([['BRANCHIND', None, [['ram', SLOT, 4]]]], b''), 'typed thunk')
    candidates = {int(m[1], 16) for m in re.finditer(rb'^(0x\w+)\t[^\n]+\t0x696cd6\tcall-thunk$',
                                                     ev.sites, re.M)}
    gaps = [(int(a, 16), int(b, 16)) for a, b, *_ in (x.split() for x in ev.gaps.splitlines()[1:])]
    orphan = sorted(ev.pe.calls - candidates)
    need(len(candidates) == 83 and len(orphan) == 1 and candidates <= ev.pe.calls
         and all(any(a <= pc and pc + 5 <= b for a, b in gaps) for pc in orphan), 'raw/listed census')
    proofs, packets = {}, {}
    for pc in sorted(candidates):
        call = ev.site(pc)
        need(call == Site(pc, 5, 3, call.owner, 'CALL', 'stop', TARGET, 'call-thunk')
             and ev.owners[call.owner][1] == 0 and ev.site(pc + 5).owner == call.owner, 'site shape')
        check_call(pc, TARGET, ev.code(pc), *ev.typed(pc))
        proof = proofs[pc] = setup(ev, call)
        proof['owner'] = hex(call.owner)
        if 'offsets' in proof:
            packets[pc] = (int(proof['first'], 16), ev.site(pc + 5).next())
            proof['first_use'] = first_contacts(ev, pc + 5, [int(x, 16) for x in proof['offsets']])
            proof['continuation'] = suffix(ev, pc + 5)
            proof['holds'].extend(proof['continuation']['hazards'])
    audit_ingress(ev, packets, proofs)
    rows = {}
    for pc, proof in proofs.items():
        if not proof['holds']:
            rows[pc] = (hex(pc), proof['owner'], hex(pc + 5), hex(TARGET), hex(SLOT),
                        'normal_product', *proof['offsets'])
    return rows, dict(binding=ev.pe.binding, thunk=ev.record(TARGET), gap=list(map(hex, orphan)),
                      calls={hex(p): proof for p, proof in proofs.items()})


def audit_ingress(ev, packets, proofs):
    # Include every byte, not just instruction starts. Keep owner-role vetoes separate
    # from direct bypasses: an edge to the first LEA cannot omit an argument.
    watch = defaultdict(list)
    region = {}
    owner_words = defaultdict(list)
    owners = {ev.site(pc).owner for pc in packets}
    for a, z, owner in ev.ranges:
        if owner in owners:
            region.update(dict.fromkeys(range(a, z), owner))
    for pc, (lo, hi) in packets.items():
        proof = proofs[pc]
        owner = ev.site(pc).owner
        for name, intervals in [('owner', ev.ranges), ('block', ev.blocks)]:
            hits = [(a, z, n) for a, z, n in intervals if a < hi and z > lo]
            need(all([n for a, z, n in hits if a <= q < z] == [owner] for q in range(lo, hi)), name)
        proof['owner_words'] = owner_words[owner]
        proof['incoming'] = []
        for q in range(lo, hi):
            watch[q].append(pc)
    def note(source, dest, kind, block):
        for pc in watch.get(dest, ()):
            proof = proofs[pc]
            label = f'{kind} {hex(source)}->{hex(dest)}'
            proof['incoming'].append(label)
            if block and dest > packets[pc][0]:
                proof['holds'].append(label)
    for match in re.finditer(rb'^0x\w+\t[^\n]+\t0x[0-9a-f]+\t[^\t\n]*$', ev.sites, re.M):
        row = parse_site(match[0])
        note(row.pc, row.target, 'ledger', True)
    for p, targets in ev.arms.items():
        for t in targets:
            note(p, t, 'switch', True)
    for p, (t, r) in ev.edges.items():
        note(p, t, 'call', True)
        note(p, r, 'return', True)
    for m in re.finditer(rb'(?=..[\x40-\x8a]\x00)', ev.pe.raw, re.S):
        at = m.start()
        addr = unpack_from('<I', ev.pe.raw, at)[0]
        if addr in region:
            owner_words[region[addr]].append([hex(at), hex(addr)])
        if addr in watch:
            note(at, addr, 'word@file', True)
    # Relative residues can be inside instructions: report, never mint an edge.
    for match in re.finditer(rb'(?=[\xe8\xe9]|\x0f[\x80-\x8f])', ev.pe.text):
        i = match.start() + (2 if ev.pe.text[match.start()] == 15 else 1)
        if i + 4 <= len(ev.pe.text):
            t = ev.pe.start + i + 4 + unpack_from('<i', ev.pe.text, i)[0]
            if t in watch:
                note(ev.pe.start + match.start(), t, 'rel32', False)
    for dest in watch:
        for p in range(dest - 129, dest + 127):
            op, off = ev.pe.at(p, 2)
            if (112 <= op <= 127 or 224 <= op <= 227 or op == 235) and (dest - p - 2) % 256 == off:
                note(p, dest, 'rel8', False)
    # Count each address literal by typed operand role, including saved returns.
    # Raw residues inside an existing instruction cannot be separate listed starts.
    prefixes = sorted({str(q)[:-3].encode() for q in watch})
    pattern = re.compile(rb'\["(?:const|ram)",(?:' + b'|'.join(prefixes) + rb')\d{3},')
    for band in ev.index:
        data = ev.inflate(band)
        prior = -1
        for match in pattern.finditer(data):
            start = data.rfind(b'\n', 0, match.start()) + 1
            if start == prior:
                continue
            prior = start
            source, size, mnemonic, ops = json.loads(data[start:data.index(b'\n', start)])
            for opcode, dst, args in ops:
                for space, value, width in args:
                    if space not in ('const', 'ram') or value not in watch:
                        continue
                    if opcode == 'COPY' and dst == reg(0x10ac // 4) and value == source:
                        note(source, value, 'x87 self', False)
                    elif mnemonic == 'CALL' and opcode == 'STORE' and value == source + size:
                        for candidate in watch[value]:
                            if candidate == source:
                                proofs[candidate]['incoming'].append('own return ' + hex(value))
                            elif value > packets[candidate][0]:
                                proofs[candidate]['holds'].append(f'foreign return {hex(source)}->{hex(value)}')
                    else:
                        note(source, value, 'typed ' + opcode, True)
    for pc in packets:
        proof = proofs[pc]
        need('own return ' + hex(pc + 5) in proof['incoming'], 'missing typed return witness')
        proof['scope_holds'] = []
        if proof['owner_words']:
            proof['scope_holds'].append('owner or owner-interior absolute file reference')
        if any(end.startswith(('service', 'no published parent')) for end in proof['continuation']['ends']):
            proof['scope_holds'].append('opaque service or unanchored return')


def encode(rows):
    return HEADER + b''.join(('\t'.join(rows[p]) + '\n').encode('ascii') for p in sorted(rows))


def approved(data, proposed, ev):
    rows = {}
    for line in data.decode('ascii').splitlines()[1:]:
        fields = tuple(line.split('\t'))
        p, owner, ret, target, slot, service, *deltas = fields
        nums = [int(x, 16) for x in [p, owner, ret, target, slot, *deltas]]
        need(list(map(hex, nums)) == [p, owner, ret, target, slot, *deltas]
             and len(nums) == 8 and all(0 <= x <= 0xffffffff for x in nums), 'canonical u32')
        pc, who, resume, dest, addr, *args = nums
        need(pc not in rows and service in KINDS and (dest, addr) == KINDS[service][:2]
             and who and resume == pc + 5, 'approval identity')
        if service == 'normal_product':
            need(proposed.get(pc) == fields, 'unproved normal')
        else:
            need(not overlaps(args, (64, 64, 64), 12, 1 << 32), 'matrix field')
            need(ev.site(pc) == Site(pc, 5, 3, who, 'CALL', 'stop', dest, 'call-thunk')
                 and ev.site(resume).owner == who, 'matrix site')
            check_call(pc, dest, ev.code(pc), *ev.typed(pc))
        rows[pc] = fields
    need(data == encode(rows), 'ASCII LF, header or order')
    return rows


def changes(source, services, rows):
    edits, additions = {}, []
    for pc, fields in rows.items():
        p, owner, _, target, _, service, *_ = fields
        old = f'{p}\t5\t3\t{owner}\tCALL\tstop\t{target}\tcall-thunk\n'.encode('ascii')
        new = f'{p}\t5\t3\t{owner}\tCALL\tservice\t{target}\t\n'.encode('ascii')
        edits[old] = new
        additions.append(f'{p}\t{service}\t{DLL}!{KINDS[service][2]}\n'.encode('ascii'))
    head, *body = services.splitlines(keepends=True)
    resulting = head + b''.join(sorted(body + additions, key=lambda line: int(line.split(b'\t')[0], 16)))
    h = sha256()
    for line in BytesIO(source):
        h.update(edits.pop(line, line))
    need(not edits, 'missing baseline edit')
    return {'sites.tsv': h.hexdigest(), 'services.tsv': digest(resulting)}


def run():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=Path('.'))
    ap.add_argument('--baseline', type=Path, required=True)
    ap.add_argument('--baseline-sha', required=True)
    ap.add_argument('--baseline-catalog-sha', required=True)
    ap.add_argument('--approved', type=Path)
    ap.add_argument('--approved-sha')
    ap.add_argument('--post', type=Path)
    ap.add_argument('--emit', type=Path)
    ap.add_argument('--receipt', type=Path)
    args = ap.parse_args()
    need((args.approved is None) == (args.approved_sha is None) and (args.approved or args.emit)
         and (not args.post or args.approved), 'CLI mode')
    ev = Evidence(args.root, args.baseline, args.baseline_sha, args.baseline_catalog_sha)
    local, receipt = project(ev)
    residual = {pc: row for pc, row in local.items() if not receipt['calls'][hex(pc)]['scope_holds']}
    summary = dict(baseline=args.baseline_sha, catalog=args.baseline_catalog_sha,
                   proposed=digest(encode(local)), calls=len(receipt['calls']),
                   pc=[hex(p) for p in local], residual=[hex(p) for p in residual],
                   switch_arms=sum(map(len, ev.arms.values())))
    if args.approved:
        rows = approved(sealed(args.approved, args.approved_sha), residual, ev)
        summary.update(approved=args.approved_sha, normal=[hex(p) for p in rows if p in local])
        expected = changes(ev.sites, ev.services, rows)
        summary['delta'] = expected
        if args.post:
            raw = (args.post / 'generated.json').read_bytes()
            new, old = json.loads(raw), json.loads(ev.catalog)
            if rows:
                need(args.baseline_sha == NEW and new['inputs']['compiler'][
                    'runs/sho-matrix-product-913311e/approved.tsv'] == args.approved_sha, 'post approval pin')
            else:
                need(ev.catalog == raw, 'unexpected post for empty selection')
            def fixed(files):
                return {k: v for k, v in files.items() if k.startswith('operations/') or
                        k in ('program.cpp', 'switches.tsv', 'gaps.tsv', 'unlisted.bin')}
            frozen = fixed(old['files'])
            need(frozen == fixed(new['files']), 'changed operation or control inventory')
            for name, pin in (frozen | expected).items():
                need(new['files'][name] == pin, 'post catalog ' + name)
                sealed(args.post / name, pin)
            summary['post'] = True
    if args.emit:
        args.emit.write_bytes(encode(local))
    if args.receipt:
        args.receipt.write_bytes((json.dumps(dict(summary=summary, **receipt), indent=2) + '\n').encode('ascii'))
    print(json.dumps(summary, sort_keys=True))


if __name__ == '__main__':
    run()
