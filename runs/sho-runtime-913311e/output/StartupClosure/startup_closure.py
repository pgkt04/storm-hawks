"""Bounded static C-initializer call graph for the pinned PE and W5 tables.
Standard library only. Never load a DLL, map code, emulate, or follow an indirect edge.
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
from collections import Counter, defaultdict, deque
from dataclasses import dataclass
from pathlib import Path
from struct import unpack_from

CLIENT = 'Storm Hawks Sky Race/dev/game/sho.exe'
W5 = 'runs/sho-bringup-913311e/'
OWNERS = W5 + 'export/functions.tsv'
SITES = W5 + 'generated/sites.tsv'
GAPS = W5 + 'generated/gaps.tsv'
MANIFEST = W5 + 'generated/image_data.json'
REPAIR = W5 + 'export/repair.json'
PINS = {
    CLIENT: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    OWNERS: 'e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e',
    SITES: '8d2b4eac64d5c39018acab053120ce5ec38c52b862f3644f55f682311d986b98',
    GAPS: '4cee3abf2cd6d095b24495c8e6f0c64db062b3b9dfb2fe1f80b746775c5d96b9',
    MANIFEST: 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8',
    REPAIR: 'c3dfc73b4bf9efe76b41b4dc0250518b4ab4319707e25a29071f6962a2caab08',
}
# Independent hard limits, not a start list. Only a callback or decoded E8 can seed.
WINDOWS = ((0x694ec8, 0x694faa), (0x69557c, 0x6955d5), (0x6955fe, 0x695622),
           (0x69573a, 0x695766), (0x6957fa, 0x6958b7), (0x6958d0, 0x6958dc))
OPEN = (WINDOWS[2], WINDOWS[3], WINDOWS[5])
ROOT_SLOT = 0x8a68d4
BASE = 0x400000


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def uint(data):
    return int.from_bytes(data, 'little')


def spans(values):
    result = []
    for va in sorted(values):
        if result and result[-1][1] == va:
            result[-1] = result[-1][0], va + 1
        else:
            result.append((va, va + 1))
    return result


def describe(intervals):
    return ';'.join(f'{a:#x}:{b:#x}' for a, b in intervals)


def claim(occupied, lo, hi, owner):
    require(lo < hi, 'empty span')
    for va in range(lo, hi):
        require(va not in occupied, f'overlap at {va:#x}')
        occupied[va] = owner


class Image:
    """Read exact file-backed VA slices only, after identity verification."""
    def __init__(self, stream):
        self.stream = stream
        head = stream.read(0x1000)
        pe = uint(head[60:64])
        machine, count, _, _, _, optlen, _ = unpack_from('<HHIIIHH', head, pe + 4)
        opt = pe + 24
        require(head[:2] == b'MZ' and head[pe:pe+4] == b'PE\0\0' and machine == 0x14c
                and uint(head[opt:opt+2]) == 0x10b and uint(head[opt+28:opt+32]) == BASE,
                'not the expected PE32')
        self.head = head
        self.sections = {}
        for i in range(count):
            name, vs, rva, raw, off = unpack_from('<8sIIII', head, opt + optlen + i*40)
            self.sections[name.rstrip(b'\0').decode()] = (BASE+rva, BASE+rva+min(vs, raw), off)
        imports, size = unpack_from('<II', head, opt + 104)
        iat, iat_size = unpack_from('<II', head, opt + 192)
        self.iat = (BASE+iat, BASE+iat+iat_size)
        self.ilt, self.first = None, None
        for pos in range(BASE+imports, BASE+imports+size-19, 20):
            ilt, _, _, name, first = unpack_from('<5I', self.data(pos, 20))
            if not name:
                break
            if self.data(BASE+name, 12) == b'MSVCR80.dll\0':
                self.ilt, self.first = BASE+ilt, BASE+first
                break
        require(self.first is not None, 'no CRT import descriptor')

    def read(self, section, va, size):
        low, high, offset = self.sections[section]
        require(low <= va and va + size <= high, f'outside {section}: {va:#x}')
        self.stream.seek(offset + va - low)
        data = self.stream.read(size)
        require(len(data) == size, 'short read')
        return data

    def data(self, va, size):
        return self.read('.rdata', va, size)

    def symbol(self, slot):
        require(self.iat[0] <= self.first <= slot < self.iat[1] and not slot % 4, 'bad IAT slot')
        name = uint(self.data(self.ilt + slot - self.first, 4))
        require(0 < name < 0x80000000, 'not named import')
        text = self.data(BASE+name+2, 64)
        return 'MSVCR80.dll!' + text[:text.index(0)].decode('ascii')


def tables(repo, image):
    owners = defaultdict(list)
    prior = {}
    with (repo / OWNERS).open(encoding='ascii') as f:
        for row in csv.DictReader(f, delimiter='\t'):
            entry = int(row['entry_va'], 16)
            for pair in row['inclusive_ranges'].split(';'):
                a, b = (int(s, 16) for s in pair.split('-'))
                b += 1
                for lo, hi in WINDOWS:
                    if a < hi and lo < b:
                        require(lo <= a < b <= hi, 'W5 body crosses fence')
                        claim(prior, a, b, entry)
                        owners[entry].append((a,b))
    gaps = []
    with (repo / GAPS).open(encoding='ascii') as f:
        for row in csv.DictReader(f, delimiter='\t'):
            a, b = int(row['start'], 16), int(row['end_exclusive'], 16)
            if a >= WINDOWS[-1][1]:
                break
            if b <= WINDOWS[2][0]:
                continue
            if (a,b) in OPEN:
                raw = image.read('.text', a, b-a)
                require(len(raw) == int(row['bytes']) and hashlib.sha256(raw).hexdigest() == row['sha256'],
                        f'W5 gap vs PE {a:#x}')
            gaps.append((a,b))
    require(set(OPEN) <= set(gaps), 'not an exact W5 gap')
    sites, covered = {}, {}
    with (repo / SITES).open('rb') as f:
        next(f)
        for line in f:
            # Pinned, ascending four-million to eight-million .text VAs. Include preceding 15 bytes.
            if line[:8] < b'0x694eb9':
                continue
            if line[:8] >= b'0x6958dc':
                break
            pc, n, _, owner, mnem, kind, target, why = line.rstrip(b'\r\n').decode().split('\t')
            a, n = int(pc, 16), int(n)
            if any(a < hi and lo < a+n for lo, hi in WINDOWS):
                require(owner and all(prior.get(v) == int(owner, 16) for v in range(a,a+n)),
                        f'W5 site outside its owner: {pc}')
                claim(covered, a, a+n, a)
                sites[a] = (n, mnem, kind, int(target, 16) if target else None, why)
    require(covered.keys() == prior.keys(), 'W5 instruction coverage differs from owner bytes')
    for a, b in OPEN:
        require(not any(v in prior for v in range(a,b)), 'W5 owner in candidate gap')
    return owners, sites, gaps


# A closed set of non-transfer opcode/ModR/M forms; size includes immediates.
# All other opcodes stop with an error, not a guessed length or linear sweep.
FORMS = {}
for name, shapes in {
    'PUSH': '50 51 53 55 56 57 68:5 6a:2 64ff35:7 ff75:3',
    'POP': '58 59 5a 5b 5d 5e 5f',
    'MOV': 'a1:5 a3:5 b8:5 bf:5 8b00 8b06 8b0d:6 8b4424:4 8b45:3 8b4d:3 8bc1 8bc8 8be5 8bec 8bf0 8908 8945:3 894d:3 8955:3 895d:3 8965:3 896c24:4 c745:7 64a3:6 64890d:7',
    'MOVZX': '0fb788:7', 'LEA': '8d45:3 8d6c24:4', 'MOVAPD': '660f28c1',
    'XOR': '33c0 33c5 33c9 33f6 3145:3 35:5', 'TEST': '85c0 f745:7',
    'CMP': '66813d:9 81b8:10 81f9:6 83b8:7 833d:7 3988:6 3bc7 3bf7',
    'SUB': '2be0 2bd1 83ec:3', 'ADD': '83c4:3 83c6:3', 'AND': '8365:4',
    'SETNZ': '0f95c1', 'INC': '40', 'LEAVE': 'c9', 'PUSHFD': '9c',
    'POPFD': '9d', 'CPUID': '0fa2',
}.items():
    for form in shapes.split():
        prefix, _, width = form.partition(':')
        op = bytes.fromhex(prefix)
        FORMS.setdefault(op[0], []).append((op, int(width) if width else len(op), name))


JUMPS = {0x72:'JC', 0x73:'JNC', 0x74:'JZ', 0x75:'JNZ', 0x76:'JBE', 0xeb:'JMP'}


@dataclass(frozen=True)
class Insn:
    pc: int
    raw: bytes
    mnemonic: str
    edge: str = ''
    target: int | None = None

    @property
    def end(self):
        return self.pc + len(self.raw)


def decode(pc, buf):
    def ins(size, name, edge='', target=None):
        require(len(buf) >= size, f'truncated at fence {pc:#x}')
        return Insn(pc, buf[:size], name, edge, target)
    require(buf, f'no bytes at {pc:#x}')
    op = buf[0]
    if op == 0xc3:
        return ins(1, 'RET', 'return')
    if op == 0xe8:
        return ins(5, 'CALL', 'direct', pc + 5 + int.from_bytes(buf[1:5], 'little', signed=True))
    if op in JUMPS:
        return ins(2, JUMPS[op], 'jump' if op == 0xeb else 'conditional',
                   pc + 2 + int.from_bytes(buf[1:2], 'little', signed=True))
    if buf.startswith(b'\xff\xd0'):
        return ins(2, 'CALL', 'register_eax')
    if buf[:2] in (b'\xff\x15', b'\xff\x25'):
        return ins(6, 'CALL' if buf[1] == 0x15 else 'JMP',
                   'iat_call' if buf[1] == 0x15 else 'iat_jump', uint(buf[2:6]))
    for prefix, size, name in FORMS.get(op, ()):
        if buf.startswith(prefix):
            return ins(size, name)
    raise ValueError(f'unknown opcode at {pc:#x}')


def walk(entry, ranges, read, occupied):
    todo = [entry]
    code = {}
    while todo:
        pc = todo.pop()
        if pc in code:
            continue
        stop = next((hi for lo,hi in ranges if lo <= pc < hi), None)
        require(stop is not None, f'local edge crosses fence: {pc:#x}')
        inst = decode(pc, read(pc, min(15, stop - pc)))
        claim(occupied, pc, inst.end, entry)
        code[pc] = inst
        if inst.edge in ('conditional', 'jump'):
            todo.append(inst.target)
        if inst.edge not in ('jump', 'return', 'iat_jump'):
            # A call continuation is structural evidence, not a claim the callee returns.
            todo.append(inst.end)
    return [code[p] for p in sorted(code)]


def closure(roots, image, owners, sites):
    code, occupied = {}, {}
    queue = deque(roots)
    known = set(roots)
    while queue:
        entry = queue.popleft()
        if entry in owners:
            ranges = owners[entry]
        else:
            gap = next(((a,b) for a,b in OPEN if a <= entry < b), None)
            require(gap, f'unknown direct target {entry:#x}')
            upper = min((p for p in known if entry < p < gap[1]), default=gap[1])
            ranges = [(entry, upper)]
        code[entry] = walk(entry, ranges, lambda a,n: image.read('.text', a,n), occupied)
        for i in code[entry]:
            if entry in owners:
                n, mnemonic, kind, dst, reason = sites[i.pc]
                require((len(i.raw),i.mnemonic) == (n,mnemonic), f'W5 mismatch {i.pc:#x}')
                if i.edge in ('direct','jump','conditional'):
                    require(i.target == dst, f'bad W5 destination at {i.pc:#x}')
                if i.edge == 'direct' and i.target not in owners:
                    require((kind,reason) == ('stop','call-unresolved-entry'), 'expected unresolved stop')
                if i.edge == 'iat_call':
                    require(reason == 'import:' + image.symbol(i.target), 'IAT name mismatch')
            if i.edge == 'direct' and i.target not in known:
                known.add(i.target)
                queue.append(i.target)
    require(set(sites) == {i.pc for e in code if e in owners for i in code[e]}, 'incomplete W5 walk')
    return code, occupied


def reachable_bytes(body, noreturn):
    """Structural byte envelope minus continuations suppressed by W5's named noreturn policy."""
    instructions = {i.pc:i for i in body}
    todo, result = [body[0].pc], set()
    while todo:
        pc = todo.pop()
        if pc in result:
            continue
        i = instructions[pc]
        result.update(range(pc,i.end))
        if i.edge in ('conditional','jump'):
            todo.append(i.target)
        if i.edge not in ('jump','return','iat_jump') and not (i.edge == 'direct' and i.target in noreturn):
            todo.append(i.end)
    return result


def format_list(values):
    return ';'.join(map(hex,values))


def header_fields(image, code):
    by_pc = {i.pc:i.raw for i in code[0x694ec8]}
    pe = uint(image.head[60:64])
    fields = []
    # (site, disp32 location, indexed by e_lfanew, load width) for the PE32 path.
    for pc, offset, indexed, size in ((0x694ec8,3,False,2), (0x694ed7,1,False,4),
                                      (0x694edc,2,True,4), (0x694ee8,3,True,2),
                                      (0x694f12,2,True,4), (0x694f1d,2,True,4)):
        rva = uint(by_pc[pc][offset:offset+4]) - BASE + (pe if indexed else 0)
        require(0 <= rva <= len(image.head)-size, 'header offset')
        fields.append(dict(site=hex(pc), va=hex(BASE+rva), width=size,
                           value=hex(uint(image.head[rva:rva+size]))))
    return fields


def tsv(out, name, columns, rows):
    with (out / name).open('w', newline='', encoding='ascii') as f:
        writer = csv.writer(f, delimiter='\t', lineterminator='\n')
        writer.writerow(columns.split())
        writer.writerows(rows)


def analyze(repo, out):
    for path, pin in PINS.items():
        with (repo / path).open('rb') as f:
            require(hashlib.file_digest(f,'sha256').hexdigest() == pin, f'wrong input: {path}')
    with (repo / CLIENT).open('rb') as f:
        image = Image(f)
        slots = unpack_from('<III', image.data(ROOT_SLOT,12))
        roots = [p for p in slots if p]
        require(slots == (0, WINDOWS[0][0], 0x6958aa), 'C table changed')
        manifest = json.loads((repo / MANIFEST).read_bytes())
        require(manifest['image_sha256'] == PINS[CLIENT] and
                all(int(s['va'],16) >= BASE+0x1000 for s in manifest['sections']), 'W5 manifest')
        iat = manifest['iat']
        require(int(iat['va'],16) == image.iat[0] and iat['bytes'] == image.iat[1]-image.iat[0]
                and iat['policy'] == 'zeroed, read-only', 'W5 IAT mismatch')
        owners, sites, gaps = tables(repo, image)
        code, occupied = closure(roots, image, owners, sites)
        fields = header_fields(image, code)
        repair = json.loads((repo / REPAIR).read_bytes())
        require(repair['sha256'] == PINS[CLIENT] and repair['functions_sha256'] == PINS[OWNERS],
                'wrong repair manifest')
        noreturn = {e for e,b in code.items() if len(b) == 1 and b[0].edge == 'iat_jump'
                    and image.symbol(b[0].target).split('!')[1] in repair['other_noreturn']}
        children = {e:[i.target for i in body if i.edge == 'direct'] for e,body in code.items()}
        callers = defaultdict(list)
        counts = Counter()
        functions, edges, seeds, listing, intervals = [], [], [], [], []
        missing = code.keys() - owners.keys()
        for entry, body in sorted(code.items()):
            body_bytes = [x for i in body for x in range(i.pc,i.end)]
            direct = children[entry]
            local = Counter(i.edge for i in body if i.edge)
            counts.update(local)
            locations = spans(body_bytes)
            functions.append([hex(entry), 'new' if entry in missing else 'W5', describe(locations),
                              len(body), len(body_bytes), format_list(direct),
                              format_list(v for v in direct if v in missing),
                              local['register_eax'], local['iat_call'], local['iat_jump'], local['return']])
            for i in body:
                if i.edge == 'direct':
                    callers[i.target].append((entry, i.pc))
                symbol = image.symbol(i.target) if i.edge in ('iat_call','iat_jump') else ''
                target = hex(i.target) if i.target is not None else ''
                if i.edge:
                    edges.append([hex(entry), hex(i.pc), i.raw.hex(), i.edge, target, symbol,
                                  hex(i.end) if i.edge in ('direct','conditional','iat_call','register_eax') else ''])
                if entry in missing:
                    listing.append([hex(entry), hex(i.pc), hex(i.end), i.raw.hex(), i.mnemonic, i.edge,
                                    target, symbol])
        for entry in sorted(missing):
            body = code[entry]
            require(body[0].pc == entry and all(x.end == y.pc for x,y in zip(body,body[1:]))
                    and body[-1].edge in ('return','iat_jump'), 'noncontiguous candidate')
            stop = body[-1].end
            raw = b''.join(i.raw for i in body)
            usable = reachable_bytes(body, noreturn)
            unconfirmed = describe(spans(v for v in range(entry,stop) if v not in usable))
            seeds.append([hex(entry), hex(stop), len(raw), len(body),
                          ';'.join(f'{e:#x}@{p:#x}' for e,p in callers[entry]),
                          body[-1].edge, hashlib.sha256(raw).hexdigest(), describe(spans(usable)), unconfirmed])
        for a,b in gaps:
            selected = sorted(e for e in missing if a <= e < b)
            residue = spans(x for x in range(a,b) if x not in occupied)
            if (a,b) in OPEN:
                require(not residue, f'unaccounted bytes inside candidate gap {a:#x}')
            intervals.append([hex(a),hex(b),b-a,format_list(selected),describe(residue)])
        require(set(occupied).issubset(v for a,b in WINDOWS for v in range(a,b)), 'range escape')
        probe = {i.pc:i for i in code[0x6957fa]}
        scope = uint(probe[0x6957fc].raw[1:])
        exception = unpack_from('<II', image.data(scope+20,8))
        require(exception == (0x695817,0x695833), 'unexpected scope references')
        adjust = uint(next(i.raw for i in code[roots[0]] if i.pc == 0x694f65)[1:])
        require(sites[0x694f65][4] == 'import-value:' + image.symbol(adjust), 'data import')
        report = dict(pinned_inputs=PINS, c_slots_va=hex(ROOT_SLOT), c_table=list(map(hex,slots)),
                      roots={}, header_reads=fields, data_import={hex(adjust):image.symbol(adjust)},
                      no_header_page_in_w5=True, scope_table=hex(scope),
                      scope_refs_not_direct=list(map(hex,exception)),
                      w5_owners=len(owners), w5_sites=len(sites), missing_entries=len(missing),
                      missing_instructions=len(listing), missing_bytes=sum(x[2] for x in seeds),
                      closure_bytes=len(occupied), overlap_bytes=0, edges=dict(counts),
                      noreturn_thunks=list(map(hex,sorted(noreturn))),
                      indirect_excluding_ret=counts['register_eax']+counts['iat_call']+counts['iat_jump'],
                      register_indirect_excluding_ret=counts['register_eax'],
                      w5_stops={hex(pc):row[4] for pc,row in sites.items() if row[2]=='stop'})
        for root in roots:
            seen, todo = set(), [root]
            while todo:
                entry = todo.pop()
                if entry not in seen:
                    seen.add(entry)
                    todo.extend(children[entry])
            report['roots'][hex(root)] = dict(entries=list(map(hex, sorted(seen))),
                candidates=list(map(hex, sorted(seen & missing))),
                edges=dict(Counter(i.edge for e in seen for i in code[e] if i.edge)))
    out.mkdir(parents=True, exist_ok=True)
    tsv(out, 'seeds.tsv', 'entry_va stop_exclusive byte_count instructions caller_at_site last_edge sha256 w5_ranges_exclusive unconfirmed_exclusive', seeds)
    tsv(out, 'functions.tsv', 'entry_va source ranges_exclusive instructions bytes direct_children candidate_children register_calls iat_calls iat_jumps returns', functions)
    tsv(out, 'edges.tsv', 'function site bytes kind target_or_slot import structural_next', edges)
    tsv(out, 'candidates.tsv', 'function site end_exclusive bytes mnemonic edge target_or_slot import', listing)
    tsv(out, 'gaps.tsv', 'gap_start end_exclusive bytes seeds excluded_ranges_exclusive', intervals)
    (out / 'report.json').write_text(json.dumps(report, indent=2, sort_keys=True)+'\n', encoding='ascii')
    print(f'{len(code)} functions, {len(sites)} W5 rows, {len(seeds)} seeds, {len(listing)} candidate instructions, '
          f'{len(occupied)} closure bytes, edges={dict(counts)}')
    print('seeds:', [(r[0], r[1], r[3], r[4], r[7], r[8]) for r in seeds])
    print('gaps:', intervals)
    print('header:', fields)
    print('roots:', report['roots'])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', required=True, type=Path)
    parser.add_argument('--out', required=True, type=Path)
    options = parser.parse_args()
    analyze(options.repo, options.out)
