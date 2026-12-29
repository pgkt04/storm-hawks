"""Pinned W16 storage review, structural data only. Never produces permissions.

A reference is an owned direct call/tail chain, ignoring program order.
A prefix follows branches, owner-entry JMPs and matched calls. Its debt counts
missing storage effects on one path; zero means no prior emitted stop crossed.
No branch conditions or guest data are interpreted. Python 3.10+, stdlib.
"""
from __future__ import annotations

import argparse
from bisect import bisect_left
from collections import Counter, defaultdict, deque
import csv
from dataclasses import dataclass
import gzip
import hashlib
import heapq
import json
from pathlib import Path
import struct

W6 = 'runs/sho-init-913311e/export/indexed/'
W16 = 'runs/sho-machine-ops-913311e/'
PINS = {
    'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'runs/sho-methods-913311e/approved/export/functions.tsv': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
    W6+'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    W6+'sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W6+'sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W16+'generated/sites.tsv': 'f0840ae302d126474ba7eb7bd94a0fe62f6f366d20f27198be79ff33eadf758a',
    W16+'checks/constructors.tsv': 'd87480441c9e6997c6bd29e8609c23e45c63f240ef2e89e4afad97c47c22d704',
    W16+'checks/startup.json': 'c4353d3b3d26cb825224e089fe09922aec5bbab0d784633b34c74dc7f1fac0dc',
    'runs/sho-init-913311e/output/BindingLoss/registrations.tsv': 'd58f9f7732384a64fb0bf167060bbe7d4a0c007de1fdc2b9932918b60416d18f',
}
BASE = 0x400000
THUNKS = {0x694fd8: ('new', 0x8a4690, '??2@YAPAXI@Z'),
          0x694b89: ('new[]', 0x8a4690, '??2@YAPAXI@Z'),
          0x694fc6: ('delete', 0x8a46a0, '??3@YAXPAX@Z'),
          0x69501a: ('delete[]', 0x8a4658, '??_V@YAXPAX@Z')}
PRIOR = {0x401212, 0x41f14f, 0x62317e, 0x811b82}
REGISTRARS = {0x694c8c: 'exit', 0x65a6a0: 'method', 0x65a6f0: 'provider', 0x65a720: 'type'}
NEW_EFFECT = 'import:MSVCR80.dll!??2@YAPAXI@Z'
JCC = 'JO JNO JC JNC JZ JNZ JBE JA JS JNS JP JNP JL JGE JLE JG'.split()
REP = {'MOVSD.REP': 'f3a5', 'CMPSB.REPE': 'f3a6', 'MOVSB.REP': 'f3a4',
       'STOSD.REP': 'f3ab', 'STOSW.REP': '66f3ab'}
ESP = ['register', 16, 4]
SPACE = ['space', 'ram', 0]
WINDOW = 10


def require(ok, why):
    if not ok:
        raise ValueError(why)


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


def table(path):
    with path.open(encoding='utf8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def emit(path, rows):
    with path.open('w', encoding='utf8', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=rows[0], delimiter='\t', lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


def pcs(items):
    return ';'.join(map(hex, items))


def raw(image, va, n):
    return image[va-BASE:va-BASE+n]


def check_image(image):
    """Check image-layout assumptions for just .text and .rdata, IAT and table."""
    def u32(at):
        return struct.unpack_from('<I', image, at)[0]

    pe = u32(60)
    opt = pe + 24
    require(image[pe:pe+4] == b'PE\0\0' and u32(opt+28) == BASE, 'PE base')
    section = opt + struct.unpack_from('<H', image, pe+20)[0]
    for i, (expected, lo, hi) in enumerate(((b'.text', 0x401000, 0x8a4000),
                                           (b'.rdata', 0x8a4000, 0xa0d000))):
        name, _, start, length, offset = struct.unpack_from('<8s4I', image, section+40*i)
        require(name.rstrip(b'\0') == expected and start == offset == lo-BASE
                and offset+length == hi-BASE, 'section layout')
    desc = u32(opt+104)
    while u32(desc) and image[u32(desc+12):u32(desc+12)+12] != b'MSVCR80.dll\0':
        desc += 20
    require(u32(desc), 'MSVCR80 import descriptor')
    lookup, iat = u32(desc), u32(desc+16)
    for thunk, (_, slot, symbol) in THUNKS.items():
        index = slot-BASE-iat
        require(index >= 0 and index % 4 == 0 and all(u32(lookup+i) for i in range(0, index, 4)), 'IAT span')
        name = u32(lookup+index)
        require(u32(slot-BASE) == name and image.startswith(symbol.encode()+b'\0', name+2), 'IAT identity')
        if thunk == 0x694b89:
            require(raw(image, thunk, 5) == bytes.fromhex('e94a040000'), 'array stub')
        else:
            require(raw(image, thunk, 6) == b'\xff\x25'+struct.pack('<I', slot), 'thunk bytes')
    require(raw(image, 0x694d97, 10) == bytes.fromhex('68d0688a0068484a8a00'), 'initializer bounds')
    start = 0x8a4a48
    roots = {start+i*4: v for i, (v,) in enumerate(struct.iter_unpack('<I', raw(image, start, 0x8a68d0-start))) if v}
    require(len(roots) == len(set(roots.values())) == 1301, 'C++ roots')
    return roots


def ownership(path):
    owners, ranges = {}, []
    for row in table(path):
        owner = int(row['entry_va'], 16)
        parts = [tuple(int(s, 16) for s in p.split('-')) for p in row['inclusive_ranges'].split(';')]
        require(owner not in owners and any(a <= owner <= b for a, b in parts), 'entry')
        require(sum(b+1-a for a, b in parts) == int(row['body_byte_count']), 'body length')
        owners[owner] = int(row['thunk'])
        ranges.extend((a, b+1, owner) for a, b in parts)
    ranges.sort()
    require(all(b <= c for (_, b, _), (c, _, _) in zip(ranges, ranges[1:])), 'overlap')
    require(all(owners.get(p) == 1 for p in THUNKS), 'thunk flags')
    return owners, ranges


def direct_call(pc, target, code, ir, widths):
    body = [['INT_SUB', ESP, [ESP, ['const', 4, 4]]],
            ['STORE', None, [SPACE, ESP, ['const', pc+5, 4]]],
            ['CALL', None, [['ram', target, 4]]]]
    require(code == b'\xe8'+struct.pack('<i', target-pc-5) and widths == b'\x08'
            and json.loads(ir) == [pc, 5, 'CALL', body], f'E8 {pc:x}')


def branch(pc, op, target, code, ir):
    if op in REP:
        require(code.hex() == REP[op] and target == pc, f'repeat {pc:x}')
    else:
        if op == 'JMP':
            prefix = b'\xeb' if len(code) == 2 else b'\xe9'
        else:
            index = JCC.index(op)
            prefix = bytes([0x70+index]) if len(code) == 2 else bytes([15, 0x80+index])
        disp = target-pc-len(code)
        require(code == prefix+struct.pack('<b' if len(code) == 2 else '<i', disp), f'branch {pc:x}')
    require(any(x[0] in ('BRANCH', 'CBRANCH') and x[2][0] == ['ram', target, 4]
                for x in json.loads(ir)[3]), f'branch target {pc:x}')


@dataclass(slots=True)
class Node:
    # A straight native span [begin,pc), followed by one event. Entry into any
    # instruction of the span leads to the same event under this structural lens.
    begin: int
    pc: int
    owner: int
    kind: str
    op: str
    resume: int
    target: int
    reason: str
    family: str = ''


@dataclass(slots=True)
class Window:
    node: Node
    before: tuple
    after: list


def load(paths, image, owners, ranges):
    widths = paths['sho.text.jsonl.gz.widths'].read_bytes()
    index = json.loads(paths['index.json'].read_bytes())
    require(index['ram_id'] == 417 and index['sha256'] == PINS['Storm Hawks Sky Race/dev/game/sho.exe'], 'W6 image')
    nodes, windows, labels = {}, {}, defaultdict(set)
    branches, entries = set(owners), set()
    starts = bytearray(0x8a4000-BASE)
    previous = deque(maxlen=WINDOW)
    last_owner = last_end = begin = cursor = ix = 0
    pending = None
    with paths['sites.tsv'].open(encoding='ascii') as sites, gzip.open(paths['sho.text.jsonl.gz'], 'rb') as lines:
        require(next(sites).split() == 'va size ops owner mnemonic kind target reason'.split(), 'W16 schema')
        for n, (text, ir) in enumerate(zip(sites, lines, strict=True), 1):
            va, size, ops, own, op, kind, dest, why = text.rstrip('\n').split('\t')
            pc, size = int(va, 16), int(size)
            owner, target = int(own or '0', 16), int(dest or '0', 16)
            end = pc+size
            require(last_end <= pc and ir.startswith(f'[{pc},{size},"{op}",['.encode()), va)
            while ix < len(ranges) and pc >= ranges[ix][1]:
                ix += 1
            extent = ranges[ix] if ix < len(ranges) and pc >= ranges[ix][0] else None
            require((not extent and not owner) or (extent and extent[2] == owner and end <= extent[1]), va)
            if owner:
                starts[pc-BASE] = 1
            if pc == owner:
                entries.add(pc)
            if pc != last_end or owner != last_owner:
                require(not begin, f'unfinished span at {pc:x}')
                previous.clear()
                pending = None
            last_end, last_owner = end, owner
            selectors = ir.count(b'["space","ram",0]')
            start = cursor
            cursor += selectors
            if target:
                branches.add(target)
            if op == 'CALL' and target:
                direct_call(pc, target, raw(image, pc, size), ir, widths[start:cursor])
                if target in REGISTRARS and kind == 'call':
                    labels[owner].add(REGISTRARS[target])
            elif owner and kind == 'branch':
                branch(pc, op, target, raw(image, pc, size), ir)
            elif owner and kind == 'ret':
                code = raw(image, pc, size)
                require(op == 'RET' and (code in (b'\xc3', b'\xf3\xc3') or (size == 3 and code[0] == 194))
                        and json.loads(ir)[3][-1][0] == 'RETURN', va)
            family = THUNKS[target][0] if target in THUNKS and op == 'CALL' else ''
            if family:
                require((kind == 'stop' and why == 'call-thunk') or (kind == 'service' and pc in PRIOR), va)
                require(ops == '3', va)
            if not owner and not family:
                continue
            if pending:
                pending.after.append((pc, ir, widths[start:cursor], kind))
                if kind != 'native' or len(pending.after) == WINDOW:
                    pending = None
            if kind == 'native' and end != extent[1]:
                begin = begin or pc
                previous.append((pc, ir, widths[start:cursor]))
                continue
            node = Node(begin or pc, pc, owner, kind, op, end, target, why, family)
            if owner:
                nodes[pc] = node
            if family:
                windows[pc] = Window(node, tuple(previous), [])
                pending = windows[pc] if owner else None
            previous.clear()
            begin = 0
    require(cursor == len(widths) and n == index['export']['instructions'], 'W6 selector/instruction count')
    require(entries == set(owners) and {p for p, w in windows.items() if w.node.kind == 'service'} == PRIOR, 'owners/prior')
    require(all(starts[x.target-BASE] for x in nodes.values() if x.kind in ('call', 'branch')), 'unlisted target')
    require(all(not w.node.owner or (w.after and w.after[0][0] == pc+5) for pc, w in windows.items()), 'storage resumes')
    return nodes, windows, branches, labels


def push_form(pc, row, widths, image):
    _, n, _, ops = row
    code = raw(image, pc, n)
    operands = ops[0][2]
    form = 'other'
    if n == 2 and code[0] == 106:
        form = 'imm8'
        source = ['const', int.from_bytes(code[1:], 'little', signed=True) & 0xffffffff, 4]
    elif n == 5 and code[0] == 104:
        form = 'imm32'
        source = ['const', int.from_bytes(code[1:], 'little'), 4]
    elif n == 1 and 80 <= code[0] <= 87:
        form = 'register'
        source = ['register', 4*(code[0]-80), 4]
    else:
        return ('memory' if code[0] == 255 else form), ''
    require(widths == b'\x08' and len(ops) == 3 and ops[0][0] == 'COPY' and operands == [source]
            and ops[1] == ['INT_SUB', ESP, [ESP, ['const', 4, 4]]]
            and ops[2] == ['STORE', None, [SPACE, ESP, ops[0][1]]], f'PUSH {pc:x}')
    return form, (hex(source[1]) if form.startswith('imm') else 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()[source[1]//4])


def lexical(window, image, branch_targets):
    node = window.node
    gap = []
    push = value = ''
    shape = 'no-local-push'
    for pc, ir, widths in reversed(window.before):
        row = json.loads(ir)
        if row[2] == 'PUSH':
            push = hex(pc)
            shape, value = push_form(pc, row, widths, image)
            break
        gap.append(row)
    gap.reverse()
    gap_codes = [raw(image, p, n) for p, n, _, _ in gap]
    # Shape labels, not assertions about which value a later instruction sees.
    gap_shape = 'none' if not gap else 'other'
    if not push:
        gap_shape = 'unknown'
    elif len(gap) == 1:
        code = gap_codes[0]
        if len(code) == 5 and code[:3] == b'\xc6D$' and 4 <= code[3] <= 127:
            gap_shape = 'mov-[esp+disp8]-imm8'
        elif len(code) == 4 and code[0] == 137 and code[1] & 199 == 68 and code[2] == 36 and 4 <= code[3] <= 127:
            gap_shape = 'mov-[esp+disp8]-r32'
    bypass = [p for p in [r[0] for r in gap]+[node.pc] if p in branch_targets]
    after = []
    cleanup = eax = volatile = ''
    first_non_native = ''
    # This is only a lexical use/definition inventory. Include XOR-self inputs.
    unknown = set(range(0 if node.family.startswith('delete') else 4, 12))
    for pc, ir, _, kind in window.after:
        _, size, op, ops = json.loads(ir)
        code = raw(image, pc, size)
        after.append(f'{op}:{code.hex()}')
        if kind != 'native':
            first_non_native = f'{hex(pc)}:{kind}'
            break
        if not cleanup and (code in (b'\x83\xc4\x04', b'\x81\xc4\x04\0\0\0') or op == 'POP'):
            cleanup = f'{hex(pc)}:{code.hex()}'
        for _, out, inputs in ops:
            for space, off, width in inputs:
                if space != 'register':
                    continue
                if off < 4 and not eax:
                    eax = f'{hex(pc)}:read:{op}'
                if unknown.intersection(range(off, off+width)) and not volatile:
                    volatile = f'{hex(pc)}:{op}:offset{off}:width{width}'
            if out and out[0] == 'register':
                _, off, width = out
                if off < 4 and not eax:
                    eax = f'{hex(pc)}:write:{op}'
                unknown.difference_update(range(off, off+width))
    prefix = []
    for pc, ir, _ in window.before:
        _, n, op, _ = json.loads(ir)
        prefix.append(f'{hex(pc)}:{op}:{raw(image, pc, n).hex()}')
    return dict(pc=hex(node.pc), owner=hex(node.owner) if node.owner else '', status=node.kind,
                family=node.family, target=hex(node.target), resume=hex(node.resume) if node.owner else '',
                encoding=raw(image, node.pc, 5).hex(), native_before=';'.join(prefix),
                push=push, form=shape if node.owner else 'orphan', operand=value,
                gap=gap_shape, gap_bytes=';'.join(c.hex() for c in gap_codes) if push else '',
                explicit_interior_targets=pcs(bypass) if push else '',
                tail=';'.join(after), first_adjust_or_pop=cleanup, first_eax=eax,
                volatile_input=volatile, next_control=first_non_native)


def relationships(nodes):
    """AND/OR grammar. CALL returns iff both the callee and continuation can return.

    A storage-stop edge is only a labeled missing-effect obligation. Other
    stops and the fused C-initializer service have no outgoing arcs here.
    Owner references deliberately ignore order, never close indirect edges.
    """
    keys = sorted(nodes)
    owners, references, sites = {}, defaultdict(list), defaultdict(list)
    arcs = {}

    def event(pc, owner):
        i = bisect_left(keys, pc)
        if i != len(keys):
            x = nodes[keys[i]]
            if x.owner == owner and x.begin <= pc:
                return x.pc
        return None

    for pc, x in nodes.items():
        if x.owner not in owners:
            owners[x.owner] = event(x.owner, x.owner)
            require(owners[x.owner] is not None, 'missing owner event')
        if x.family:
            sites[x.owner].append(pc)
        if x.kind in ('native', 'initializer') or (x.kind == 'stop' and not x.family):
            # native here is the last row of a body extent with no transfer.
            # A physically adjacent extent of the same owner is allowed below.
            if x.kind != 'native' or event(x.resume, x.owner) is None:
                continue
        if x.kind == 'ret':
            arcs[pc] = ((),)
        elif x.kind == 'branch':
            dest = event(x.target, x.owner)
            if dest is None:
                dest = event(x.target, x.target)
                require(x.op == 'JMP' and dest is not None, f'non-entry transfer {pc:x}')
                references[x.owner].append((x.target, pc))
            arcs[pc] = ((dest,),)
            if x.op != 'JMP':
                fall = event(x.resume, x.owner)
                require(fall is not None, f'branch fallthrough {pc:x}')
                if fall != dest:
                    arcs[pc] += ((fall,),)
        elif x.kind == 'call':
            callee, fall = event(x.target, x.target), event(x.resume, x.owner)
            require(callee is not None and fall is not None, f'direct call {pc:x}')
            arcs[pc] = ((callee, fall),)
            references[x.owner].append((x.target, pc))
        else:
            require(x.kind in ('service', 'bind', 'invoke', 'data', 'native') or x.family, 'unexpected event')
            fall = event(x.resume, x.owner)
            if fall is not None:
                arcs[pc] = ((fall,),)
    return owners, arcs, references, sites


def missing(x):
    return x.kind == 'stop' and bool(x.family)


def returns(nodes, arcs):
    """Least (number of missing calls, control events) cost to a matched RET.

    A return-less recursive SCC never seeds the worklist. For a rule with
    two prerequisites, enqueue only after both are final. Every rule has
    positive event cost, so the first finalized derivation is minimal.
    """
    reverse, queue = defaultdict(list), []
    for pc, choices in arcs.items():
        for heads in choices:
            if not heads:
                heapq.heappush(queue, (0, 1, pc, ()))
            for head in set(heads):
                reverse[head].append((pc, heads))
    costs, debts = {}, {}
    while queue:
        d, length, pc, heads = heapq.heappop(queue)
        if pc in costs:
            continue
        costs[pc] = d, length
        if d:
            debts[pc] = ((pc,) if missing(nodes[pc]) else ()) + tuple(p for h in heads for p in debts.get(h, ()))
        for parent, reqs in reverse.pop(pc, ()):
            if parent in costs or any(h not in costs for h in reqs):
                continue
            weight = int(missing(nodes[parent])) + sum(costs[h][0] for h in reqs)
            distance = 1 + sum(costs[h][1] for h in reqs)
            heapq.heappush(queue, (weight, distance, parent, reqs))
    return costs, debts


def prefixes(root, nodes, arcs, costs, debts):
    """Minimum prior debt to each event. Descend or use a matched summary;
    never splice a callee RET into an unrelated caller's continuation.
    """
    seen, queue = {}, [(0, 0, root, (), ())]
    while queue:
        d, length, pc, calls, due = heapq.heappop(queue)
        if pc in seen:
            continue
        seen[pc] = length, calls, due
        if nodes[pc].kind == 'call':
            ((callee, fall),) = arcs[pc]
            if callee not in seen:
                heapq.heappush(queue, (d, length+1, callee, calls+(pc,), due))
            if callee in costs and fall not in seen:
                debt, distance = costs[callee]
                heapq.heappush(queue, (d+debt, length+1+distance, fall, calls, due+debts.get(callee, ())))
        else:
            if missing(nodes[pc]):
                due += (pc,)
            for heads in arcs.get(pc, ()):
                if heads and heads[0] not in seen:
                    tail = nodes[pc].owner != nodes[heads[0]].owner
                    active = calls+(pc,) if tail else calls
                    heapq.heappush(queue, (len(due), length+1, heads[0], active, due))
    return seen


def reference_paths(root, references, sites):
    """BFS over *owners*, not instructions. Includes lexically later calls."""
    paths = {root: ()}
    queue = deque([root])
    while queue:
        owner = queue.popleft()
        path = paths[owner]
        for pc in sites.get(owner, ()):
            yield pc, path
        for dest, pc in references.get(owner, ()):
            if dest not in paths:
                paths[dest] = path+(pc,)
                queue.append(dest)


def local_frontier(start, nodes, arcs, costs):
    """Zero-debt events within one owner. No inlining or guessed RET.

    Expose local stops and calls without a zero-debt return. These are
    alternatives, not necessary predecessors of a particular site.
    """
    seen, stops, blocked_calls = set(), set(), set()
    todo = [start]
    while todo:
        pc = todo.pop()
        if pc in seen:
            continue
        seen.add(pc)
        if missing(nodes[pc]) or pc not in arcs:
            stops.add(pc)
        elif nodes[pc].kind == 'call':
            ((callee, fall),) = arcs[pc]
            if callee not in costs or costs[callee][0]:
                blocked_calls.add(pc)
            else:
                todo.append(fall)
        else:
            todo.extend(heads[0] for heads in arcs[pc]
                        if heads and nodes[heads[0]].owner == nodes[start].owner)
    return seen, pcs(sorted(stops)), pcs(sorted(blocked_calls))


def gaps(chain, entry, nodes, arcs, costs, local):
    """First reference along this exact chain missing a free prefix."""
    for pc in chain:
        owner = nodes[pc].owner
        if owner not in local:
            local[owner] = local_frontier(entry[owner], nodes, arcs, costs)
        seen, blockers, calls = local[owner]
        if pc not in seen:
            return hex(owner), hex(pc), blockers, calls
    return '', '', '', ''


def continuations(sites, nodes, arcs, costs, debts):
    """Independent suffix seeds for the first conditional following a storage
    call. This splits on graph arcs, not a predicate or allocation result.
    Subsequent RET/debt refers to the site's own frame, not the root caller.
    """
    for site in sorted(sites):
        x = nodes[site]
        ((event,),) = arcs[site]
        y = nodes[event]
        if y.kind == 'branch' and y.op != 'JMP':
            # A native stretch may collapse different addresses to one event.
            start_points = [('target', y.target, arcs[event][0][0]),
                            ('fall', y.resume, arcs[event][-1][0])]
        else:
            start_points = [('resume', x.resume, event)]
        for arm, start, head in start_points:
            visits = prefixes(head, nodes, arcs, costs, debts)
            boundary = sorted(pc for pc, (_, _, due) in visits.items()
                              if not due and (missing(nodes[pc]) or pc not in arcs))
            yield dict(pc=hex(site), owner=hex(x.owner), family=x.family, status=x.kind,
                       first_event=hex(event), first_op=y.op, arm=arm, start=hex(start),
                       suffix_ret_debt=costs[head][0] if head in costs else '',
                       one_ret_missing=pcs(debts.get(head, ())), suffix_first_stops=pcs(boundary))


def read_annotations(files, nodes):
    # Optional evidence join only. Does not change the graph or its costs.
    marks = set()
    names = {'new': 'allocate_new', 'new[]': 'allocate_array', 'delete': 'release_new', 'delete[]': 'release_array'}
    for path in files:
        for row in table(path):
            pc = int(row['pc'], 16)
            x = nodes[pc]
            require(missing(x) and row == dict(pc=hex(pc), owner=hex(x.owner), resume=hex(x.resume),
                    target=hex(x.target), slot=hex(THUNKS[x.target][1]), service=names[x.family]), f'annotation {pc:x}')
            marks.add(pc)
    return marks


def roots_and_labels(paths, roots, nodes, owners, labels):
    baseline, phases = {}, {}
    for row in table(paths['constructors.tsv']):
        slot, owner = int(row['slot_va'], 16), int(row['root'], 16)
        require(roots[slot] == owner and owners[owner] == 0 and owner not in baseline, 'table join')
        require(int(row['slot_index']) == (slot-0x8a4a48)//4, 'table index')
        if row['first_effect'] == NEW_EFFECT:
            x = nodes[int(row['first_site'], 16)]
            require(x.family == 'new' and x.owner == int(row['first_owner'], 16) and missing(x), 'baseline site')
        baseline[owner] = row
    require(len(roots) == len(baseline), 'constructor records')
    for task in table(paths['registrations.tsv']):
        if task['root']:
            owner = int(task['root'], 16)
            add = nodes[int(task['add'], 16)]
            require(roots[int(task['crt_slot'], 16)] == owner and add.kind == 'call' and add.target == 0x623e00
                    and add.owner == int(task['registrar'], 16), 'task add')
            if add.owner != owner:
                ctor = nodes[int(task['constructor_call'], 16)]
                require(ctor.owner == owner and ctor.kind == 'call' and ctor.target == add.owner, 'task constructor')
            labels[owner].add('task:'+task['task'])
    review = json.loads(paths['startup.json'].read_bytes())
    for item in review['native_review']:
        phases[item['name']] = int(item['entry'], 16)
    phases.update(entry=int(review['entry_va'], 16), command=0x401080, argv_consumer=0x4046d0,
                  get_group=0x6233b0, add_task=0x623e00, init_group=0x623010, messages=0x401000)
    require(all(owners[p] == 0 for p in phases.values()), 'phase entries')
    return baseline, phases, {r['name']: {int(x['va'], 16) for x in r['first_stops']} for r in review['native_review']}


def group_counts(items):
    return dict(sorted(Counter(items).items(), key=lambda x: (-x[1], x[0])))


def analyze(paths, annotations, out):
    image = paths['sho.exe'].read_bytes()
    roots = check_image(image)
    owners, ranges = ownership(paths['functions.tsv'])
    nodes, windows, branches, labels = load(paths, image, owners, ranges)
    baseline, phases, w16 = roots_and_labels(paths, roots, nodes, owners, labels)
    marks = read_annotations(annotations, nodes)
    inventory = {p: lexical(w, image, branches) for p, w in windows.items()}
    entry, arcs, refs, owned = relationships(nodes)
    costs, debts = returns(nodes, arcs)
    roots_report, nearest, phase_refs, frontier, barriers = [], [], [], [], []
    first, strict, latent, registered, referenced = (Counter() for _ in range(5))
    phase_delta, local = {}, {}
    for tag, owner in list(phases.items()) + [('ctor', p) for p in roots.values()]:
        origin = entry[owner]
        base = baseline.get(owner, {})
        ctor = tag == 'ctor'
        ident = dict(seed=tag, root=hex(owner), slot=base.get('slot_index', ''))
        reach = prefixes(origin, nodes, arcs, costs, debts)
        open_sites, debt_sites, other, prior = [], [], [], []
        for pc, (length, calls, due) in reach.items():
            x = nodes[pc]
            if x.family:
                frontier.append(dict(**ident, pc=hex(pc), owner=hex(x.owner), family=x.family,
                                     status=x.kind, prior_debt=len(due), prior_missing=pcs(due),
                                     events_before=length, active_transfers=pcs(calls)))
                if x.kind == 'service':
                    if not due:
                        prior.append(pc)
                elif due:
                    debt_sites.append(pc)
                    if ctor:
                        latent[pc] += 1
                else:
                    open_sites.append(pc)
                    if ctor:
                        strict[pc] += 1
                        if 'exit' in labels[owner]:
                            registered[pc] += 1
            elif pc not in arcs:
                if not due:
                    other.append(pc)
                barriers.append(dict(**ident, pc=hex(pc), owner=hex(x.owner),
                                     effect=x.reason or ('boundary:'+x.kind), target=hex(x.target) if x.target else '',
                                     prior_debt=len(due), prior_missing=pcs(due), active_transfers=pcs(calls)))
        if tag in w16:
            ours = set(open_sites+other)
            phase_delta[tag] = {'only_here': pcs(sorted(ours-w16[tag])), 'only_w16': pcs(sorted(w16[tag]-ours))}
        closest = {}
        refs_count = 0
        for pc, calls in reference_paths(owner, refs, owned):
            x = nodes[pc]
            if ctor:
                referenced[pc] += 1
            is_nearest = missing(x) and closest.setdefault(x.family, len(calls)) == len(calls)
            if missing(x):
                refs_count += 1
            if not ctor or is_nearest:
                cut_owner, gap, stops, blocking_calls = gaps(calls+(pc,), entry, nodes, arcs, costs, local)
                require(bool(gap) or (pc in reach and not reach[pc][2]), 'missing balanced prefix')
                row = dict(**ident, family=x.family, status=x.kind, pc=hex(pc), owner=hex(x.owner),
                           depth=len(calls), transfers=pcs(calls), first_gap_owner=cut_owner,
                           first_gap_pc=gap, local_stops=stops, local_calls_without_free_ret=blocking_calls,
                           any_route_min_debt=len(reach[pc][2]) if pc in reach else '')
                if not ctor:
                    phase_refs.append(row)
                if is_nearest:
                    nearest.append(row)
        required = NEW_EFFECT in base.get('required_families', '').split(';')
        first_site = ''
        if base.get('first_effect') == NEW_EFFECT:
            first_site = base['first_site']
            first[int(first_site, 16)] += 1
        roots_report.append(dict(**ident, tags=';'.join(sorted(labels[owner])),
            w16_class=base.get('class', ''), w16_first=base.get('first_site', ''),
            w16_new_required=int(required) if ctor else '', w16_new_first=first_site,
            w16_required=base.get('required_families', ''), strict_storage=pcs(sorted(open_sites)),
            strict_other=pcs(sorted(other)), prior_services=pcs(sorted(prior)),
            after_storage_debt=pcs(sorted(debt_sites)), ret_debt=costs[origin][0] if origin in costs else '',
            one_ret_missing=pcs(debts.get(origin, ())), syntactic_stop_count=refs_count))
    for pc, row in inventory.items():
        row.update(ctor_refs=referenced[pc], ctor_strict=strict[pc], ctor_exit_strict=registered[pc],
                   ctor_after_debt=latent[pc], w16_new_first=first[pc],
                   annotation=int(pc in marks) if annotations else '')
    summary = {
        'scope': 'Static references and balanced structural prefixes only. No guest execution, eligibility or activation.',
        'authorized': False,
        'inputs': PINS, 'script_sha256': digest(Path(__file__)),
        'annotation_inputs': {str(p): digest(p) for p in annotations},
        'owners': len(owners), 'cpp_roots': len(roots), 'phase_seeds': {k: hex(v) for k, v in phases.items()},
        'root_tags': group_counts(t.split(':')[0] for p in roots.values() for t in labels[p]),
        'E8': group_counts(r['family']+':'+(r['status'] if r['owner'] else 'orphan') for r in inventory.values()),
        'owned_stop_shapes': group_counts(r['family']+':'+r['form']+':'+r['gap'] for r in inventory.values()
                                          if r['owner'] and r['status'] == 'stop'),
        'w16_phase_stop_set_differences': phase_delta,
        'w16_new_first': {hex(p): n for p, n in first.most_common()},
        'ctor_strict': {hex(p): n for p, n in strict.most_common()},
        'ctor_after_debt': {hex(p): n for p, n in latent.most_common()},
    }
    ctor_rows = [r for r in roots_report if r['seed'] == 'ctor']
    for key, counters in (('syntactic', referenced), ('strict', strict), ('after_debt', latent)):
        summary[key+'_site_counts'] = group_counts(nodes[p].family for p in counters if missing(nodes[p]))
    summary['first_new_other_requirements'] = group_counts(
        effect for r in ctor_rows if r['w16_new_first']
        for effect in r['w16_required'].split(';') if effect != NEW_EFFECT)
    if annotations:
        summary['unmarked_strict_site_counts'] = {hex(p): v for p, v in strict.most_common() if p not in marks}
        phases_for = defaultdict(list)
        for r in phase_refs:
            phases_for[r['pc']].append(r['seed'])
        summary['marked_phases'] = {hex(p): phases_for[hex(p)] for p in sorted(marks)}
    for label, subset in [('all', ctor_rows), ('exit', [r for r in ctor_rows if 'exit' in r['tags'].split(';')]),
                          ('other', [r for r in ctor_rows if 'exit' not in r['tags'].split(';')]),
                          ('task', [r for r in ctor_rows if 'task:' in r['tags']]),
                          ('new_first', [r for r in ctor_rows if r['w16_new_first']]),
                          ('new_required', [r for r in ctor_rows if r['w16_new_required']])]:
        summary[label] = dict(roots=len(subset), ret_debt=group_counts(str(r['ret_debt']) or 'none' for r in subset),
            strict_storage=sum(bool(r['strict_storage']) for r in subset),
            after_storage_debt=sum(bool(r['after_storage_debt']) for r in subset),
            lexical_storage=sum(bool(r['syntactic_stop_count']) for r in subset),
            required_new=sum(r['w16_new_required'] for r in subset),
            first_new=sum(bool(r['w16_new_first']) for r in subset),
            first_new_strict=sum(r['w16_new_first'] in r['strict_storage'].split(';') for r in subset if r['w16_new_first']),
            first_new_annotated=sum(int(r['w16_new_first'], 16) in marks for r in subset if r['w16_new_first']) if annotations else None,
            strict_any_annotated=sum(any(int(p, 16) in marks for p in r['strict_storage'].split(';') if p)
                                     for r in subset) if annotations else None,
            ret_one_annotated=sum(r['ret_debt'] == 1 and int(r['one_ret_missing'], 16) in marks
                                  for r in subset) if annotations else None)
    out.mkdir(parents=True, exist_ok=True)
    suffix_seeds = {int(r['pc'], 16) for r in frontier} | marks
    products = {'inventory': list(inventory.values()), 'roots': roots_report, 'nearest': nearest,
                'phase_refs': phase_refs, 'frontier': frontier, 'barriers': barriers,
                'continuations': list(continuations(suffix_seeds, nodes, arcs, costs, debts))}
    summary['products'] = {}
    for name, rows in products.items():
        path = out/(name+'.tsv')
        emit(path, rows)
        summary['products'][path.name] = dict(rows=len(rows), sha256=digest(path))
    (out/'receipt.json').write_text(json.dumps(summary, indent=2)+'\n', encoding='utf8', newline='\n')
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path('.'))
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--annotation', action='append', default=[], type=Path,
                        help='Optional six-column exact-site TSV, comparison only, never changes graph')
    args = parser.parse_args()
    paths = {}
    for rel, expected in PINS.items():
        path = args.repo/rel
        require(digest(path) == expected, 'pin mismatch: '+rel)
        paths[path.name] = path
    summary = analyze(paths, args.annotation, args.out)
    print(json.dumps({k: summary[k] for k in ('E8', 'all', 'exit', 'other', 'task', 'new_first', 'new_required')}, indent=2))


if __name__ == '__main__':
    main()
