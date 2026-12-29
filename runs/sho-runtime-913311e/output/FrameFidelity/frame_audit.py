"""Static W5 audit of the shadow-frame edges. Reads bytes, listing and generated text; runs no client code.

Edges are rebuilt from executable bytes alone, then compared with sites.tsv and program.cpp.
"""
import argparse
import hashlib
import json
import re
import sys
from collections import Counter, defaultdict, deque
from pathlib import Path

BASE, TEXT = 0x400000, (0x401000, 0x8a37f7)
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SITES = '8d2b4eac64d5c39018acab053120ce5ec38c52b862f3644f55f682311d986b98'
OPEN, CLOSE = 0x69557c, 0x6955c1
ENTRY = 0x694faa
# Written out by hand from the instruction encodings. None is an address operand.
OPEN_CODE = [('68', 4), ('64ff3500000000', 0), ('8b442410', 0), ('896c2410', 0), ('8d6c2410', 0), ('2be0', 0),
             ('53', 0), ('56', 0), ('57', 0), ('a1', 4), ('3145fc', 0), ('33c5', 0), ('50', 0), ('8965e8', 0),
             ('ff75f8', 0), ('8b45fc', 0), ('c745fcfeffffff', 0), ('8945f8', 0), ('8d45f0', 0),
             ('64a300000000', 0), ('c3', 0)]
CLOSE_CODE = [('8b4df0', 0), ('64890d00000000', 0), ('59', 0), ('5f', 0), ('5f', 0), ('5e', 0), ('5b', 0),
              ('8be5', 0), ('5d', 0), ('51', 0), ('c3', 0)]
# Callee-popped bytes for the imports these eight bodies use. MSVCR80 exports used here are cdecl.
STDCALL = {'GetStartupInfoA': 4, 'InterlockedCompareExchange': 12, 'InterlockedExchange': 8, 'Sleep': 4,
           'HeapFree': 12, 'GetProcessHeap': 0, 'GetVersionExA': 4, 'HeapAlloc': 12, 'GetModuleHandleA': 4}
NORETURN = 'import:MSVCR80.dll!exit'
ESP, EBP = 16, 20


def require(ok, why):
    if not ok:
        raise SystemExit('REFUSED ' + why)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def decode_fixed(image, va, code):
    """Match an exact hand-written encoding list; return instruction starts."""
    starts = []
    for text, wild in code:
        raw = bytes.fromhex(text)
        require(image[va - BASE:va - BASE + len(raw)] == raw, f'helper bytes differ at {va:#x}')
        starts.append(va)
        va += len(raw) + wild
    return starts, va


def references(image, targets):
    """Every byte offset that would decode as a rel32/rel8 transfer to a helper, plus absolute words."""
    lo, hi = TEXT
    text = image[lo - BASE:hi - BASE]
    found = []
    for target in targets:
        for i in range(len(text) - 4):
            va = lo + i
            if (va + 5 + int.from_bytes(text[i + 1:i + 5], 'little', signed=True)) == target and text[i] in (0xe8, 0xe9):
                found.append((va, 'call' if text[i] == 0xe8 else 'jmp', target))
            if i and text[i - 1] == 0x0f and text[i] & 0xf0 == 0x80 and \
                    va + 5 + int.from_bytes(text[i + 1:i + 5], 'little', signed=True) == target:
                found.append((va - 1, 'jcc', target))
        for i in range(max(0, target - lo - 130), min(len(text) - 1, target - lo + 128)):
            if (text[i] == 0xeb or text[i] & 0xf0 == 0x70) and lo + i + 2 + int.from_bytes(text[i + 1:i + 2], 'little', signed=True) == target:
                found.append((lo + i, 'short', target))
        word, at = target.to_bytes(4, 'little'), -1
        while (at := image.find(word, at + 1)) >= 0:
            found.append((BASE + at, 'absolute', target))
    return sorted(found)


def byte_edges(image, refs):
    opens = sorted(v for v, k, t in refs if k == 'call' and t == OPEN)
    closes = sorted(v for v, k, t in refs if k == 'call' and t == CLOSE)
    require(len(opens) == len(closes), 'unequal helper call counts')
    edges = {}
    for i, a in enumerate(opens):
        b = closes[i]
        require(a < b and (i + 1 == len(opens) or b < opens[i + 1]), 'interleaved pairs')
        at = a - BASE
        require(image[at - 5] == 0x68, 'scope table push')
        if image[at - 7] == 0x6a:
            size, owner = int.from_bytes(image[at - 6:at - 5], 'little', signed=True), a - 7
        else:
            require(image[at - 10] == 0x68, 'frame size push')
            size, owner = int.from_bytes(image[at - 9:at - 5], 'little'), a - 10
        require(size >= 8 and size % 4 == 0, 'frame size')
        require(image[b + 5 - BASE] in (0xc3, 0xc2), 'close is not followed by RET')
        edges[a] = (OPEN, a + 5, 'open', size, b, owner)
        edges[b] = (CLOSE, b + 5, 'close', size, a, owner)
    return edges


def load_sites(path):
    data = path.read_bytes()
    require(sha(data) == SITES, 'sites identity')
    sites = {}
    for line in data.decode('ascii').splitlines()[1:]:
        va, size, _, owner, form, kind, target, reason = line.split('\t')
        sites[int(va, 16)] = (int(size), int(owner, 16) if owner else 0, form, kind, int(target, 16) if target else None, reason)
    return sites


def successors(va, row, returns, through):
    """Intra-owner flow. `returns` is a predicate on callees; `through` lets a stopped non-return CALL fall through."""
    size, _, form, kind, target, _ = row
    after = va + size
    if kind in ('native', 'service'):
        return [after]
    if kind == 'branch':
        return [target] if form == 'JMP' else [target, after]
    if kind == 'call':
        return [after] if through or returns(target) else []
    if kind == 'stop' and through and form != 'JMP' and form != 'RET':
        return [after]
    return []


def may_return(sites):
    """Least fixed point: an owner may return only when W5 has a path to RET through callees that may return."""
    entries = {row[1] for row in sites.values() if row[1]}
    waiting, done, seen = defaultdict(list), set(), set()
    queue = deque((e, e) for e in entries)

    def after(callee, item):
        queue.append(item) if callee in done else waiting[callee].append(item)

    while queue:
        root, va = queue.popleft()
        if root in done or (root, va) in seen:
            continue
        seen.add((root, va))
        row = sites.get(va)
        if va is None or (row and row[3] == 'ret'):  # None: a tail-called entry returned for this owner
            done.add(root)
            queue.extend(waiting.pop(root, ()))
            continue
        if row is None:
            continue
        if row[3] == 'call':
            after(row[4], (root, va + row[0]))
            continue
        for n in successors(va, row, None, False):
            if n in sites and sites[n][1] != row[1]:
                after(n, (root, None))
            else:
                queue.append((root, n))
    return done


def entry_reach(sites, returning):
    """W5 sites statically reachable from the PE entry; a call resumes only if its callee may return."""
    seen, queue = {ENTRY}, deque([ENTRY])
    while queue:
        va = queue.popleft()
        row = sites.get(va)
        if row is None:
            continue
        nxt = [row[4]] if row[3] == 'call' else []
        nxt += successors(va, row, returning.__contains__, False)
        for n in nxt:
            if n not in seen:
                seen.add(n)
                queue.append(n)
    return seen


def flow(sites, start, goal, returns, through):
    seen, queue, order = {start: 0}, deque([start]), []
    while queue:
        va = queue.popleft()
        order.append(va)
        if va == goal:
            continue
        for n in successors(va, sites[va], returns, through):
            if n in sites and sites[n][1] == sites[start][1] and n not in seen:
                seen[n] = seen[va] + 1
                queue.append(n)
    return seen, order


def evaluate(ops, regs):
    """Track only ESP/EBP as caller-entry-ESP + constant. Anything else is None."""
    temps = {}

    def get(node):
        space, off, size = node
        if space == 'const':
            return ('k', off if off < 1 << 31 else off - (1 << 32))
        if space == 'register' and off in (ESP, EBP) and size == 4:
            return ('c', regs[off]) if regs[off] is not None else None
        return temps.get((space, off, size))

    for code, out, ins in ops:
        if out is None:
            continue
        value = None
        if code == 'COPY':
            value = get(ins[0])
        elif code in ('INT_ADD', 'INT_SUB'):
            a, b = get(ins[0]), get(ins[1])
            if a and b and a[0] == 'c' and b[0] == 'k':
                value = ('c', a[1] + (b[1] if code == 'INT_ADD' else -b[1]))
        if out[0] == 'register' and out[1] in (ESP, EBP):
            regs[out[1]] = value[1] if value and value[0] == 'c' and out[2] == 4 else None
        elif out[0] == 'unique':
            temps[tuple(out)] = value
    return regs


def cleanup(sites, owners, imports, target):
    """Bytes popped by an internal callee, or an import thunk's convention."""
    sizes = set()
    for v in owners.get(target, ()):
        row = sites[v]
        if row[3] == 'ret':
            sizes.add(int.from_bytes(IMAGE[v + 1 - BASE:v + row[0] - BASE], 'little'))
        elif row[2] == 'JMP' and row[3] == 'stop' and v in imports:
            sizes.add(import_cleanup(imports[v]))
    require(len(sizes) == 1, f'ambiguous cleanup at {target:#x}: {sizes}')
    return sizes.pop()


def import_cleanup(reason):
    module, name = reason.removeprefix('import:').split('!', 1)
    if module == 'KERNEL32.dll':
        require(name in STDCALL, 'unlisted stdcall import ' + name)
        return STDCALL[name]
    require(module == 'MSVCR80.dll', 'unlisted import module ' + reason)
    return 0


def balance(sites, owners, code, edges, imports, a):
    """Depth of ESP below caller entry at every site of one body, following stopped CALLs structurally."""
    _, _, _, size, b, owner = edges[a]
    floor = -36 - size
    state, queue, notes = {}, deque([(owner, 0, None)]), {'calls': [], 'above_floor': [], 'unknown': [], 'conflict': [],
                                                          'ebp_changed': [], 'indirect': []}
    while queue:
        va, sp, bp = queue.popleft()
        if va in state:
            if state[va][0] != sp:
                notes['conflict'].append([hex(va), state[va][0], sp])
            continue
        row = sites[va]
        opened = va > a and va <= b
        state[va] = sp, bp
        if opened and (sp is None or sp > floor):
            notes['above_floor' if sp is not None else 'unknown'].append(hex(va))
        if opened and bp != -4:
            notes['ebp_changed'].append(hex(va))
        size_, _, form, kind, target, reason = row
        if form == 'CALL':
            notes['calls'].append([hex(va), sp])
            if va == a:
                require(sp == -8, 'open entry depth')
                sp, bp = floor, -4
            elif va == b:
                require(sp == floor, f'unbalanced close {va:#x} {sp} {floor}')
                sp, bp = 0, None
            elif target is not None:
                sp += cleanup(sites, owners, imports, target)
            else:
                name = imports.get(va, reason)
                if name == NORETURN:
                    continue
                if name.startswith('import:'):
                    sp += import_cleanup(name)
                else:
                    notes['indirect'].append(hex(va))
                    sp += INDIRECT[va]
        elif kind == 'ret':
            require(sp == 0, f'return depth {va:#x} {sp}')
        else:
            regs = evaluate(code[va][3], {ESP: sp, EBP: bp})
            sp, bp = regs[ESP], regs[EBP]
        for n in successors(va, row, None, True):
            require(n in sites and sites[n][1] == owner, f'leaves body at {va:#x}')
            queue.append((n, sp, bp))
    return state, notes


# Callee-popped bytes for register/memory calls in these bodies. Assumptions about the declared callee type,
# not proof: 0 for the cdecl pointer coders and argument-free member calls, 4 for the one-argument member call,
# 12 for the three-argument TLS callback. A wrong value would show as a join conflict or unbalanced close.
INDIRECT = {0x694c05: 0, 0x694c2e: 0, 0x694c39: 0, 0x694c5a: 0, 0x694c64: 0, 0x694ddc: 12,
            0x695109: 0, 0x695174: 0, 0x695254: 0, 0x6952f7: 4}


def main():
    global IMAGE
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    repo = args.repo
    sys.path.insert(0, str(repo / 'tools/lift/integer'))
    import emit
    IMAGE = image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(sha(image) == CLIENT, 'client identity')
    pe = int.from_bytes(image[0x3c:0x40], 'little')
    count, optional = int.from_bytes(image[pe + 6:pe + 8], 'little'), int.from_bytes(image[pe + 20:pe + 22], 'little')
    for i in range(count):
        s = pe + 24 + optional + 40 * i
        va, raw = (int.from_bytes(image[s + k:s + k + 4], 'little') for k in (12, 20))
        require(va == raw or not image[s:s + 5] == b'.text', '.text file offset differs from RVA')
    w5 = repo / 'runs/sho-bringup-913311e'
    report = {}
    open_starts, open_end = decode_fixed(image, OPEN, OPEN_CODE)
    close_starts, close_end = decode_fixed(image, CLOSE, CLOSE_CODE)
    refs = references(image, (OPEN, CLOSE))
    edges = byte_edges(image, refs)
    report['references'] = Counter(f'{k}->{t:#x}' for _, k, t in refs)

    sites = load_sites(w5 / 'generated/sites.tsv')
    owners = defaultdict(list)
    for va, row in sites.items():
        owners[row[1]].append(va)
    require(owners[OPEN] == open_starts and owners[CLOSE] == close_starts, 'helper instruction starts')
    require(all(sites[v][3] in ('native', 'ret') for v in open_starts + close_starts), 'helper has a stop')
    listed = sorted((v, r[4]) for v, r in sites.items() if r[4] in (OPEN, CLOSE))
    require(listed == sorted((v, e[0]) for v, e in edges.items()), 'listing calls differ from byte calls')
    require(all(sites[v][3] == 'call' for v in edges), 'helper call is not a generated edge')

    text = (w5 / 'generated/program.cpp').read_text(encoding='ascii')
    emitted, plain, total = {}, Counter(), 0
    for m in re.finditer(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(\w+),(\d+),(0x[0-9a-f]+),(0x[0-9a-f]+))?\},', text):
        site, target, resume = (int(m[i], 16) for i in (1, 2, 3))
        if m[4]:
            require(site not in emitted, 'duplicate frame edge')
            emitted[site] = target, resume, m[4], int(m[5]), int(m[6], 16), int(m[7], 16)
        elif target in (OPEN, CLOSE):
            plain[site] += 1
        raw = image[site - BASE:site + 5 - BASE]
        require(raw[0] == 0xe8 and resume == site + 5 and target == resume + int.from_bytes(raw[1:], 'little', signed=True),
                f'edge differs from CALL bytes at {site:#x}')
        total += 1
    require(not plain, 'ordinary edge to a frame helper')
    require(total == sum(r[3] == 'call' for r in sites.values()), 'edge count differs from generated calls')
    report['edges_checked_against_bytes'] = total
    want = {v: (t, r, k, n, open_starts[-1] if k == 'open' else close_starts[-1], p) for v, (t, r, k, n, p, _) in edges.items()}
    require(emitted == want, 'program.cpp frame edges differ from bytes')
    report['edges'] = {hex(v): dict(zip(('target', 'resume', 'action', 'locals', 'return_site', 'partner'), e)) for v, e in sorted(emitted.items())}

    functions = {int(r['entry_va'], 16): r for r in emit.csv.DictReader((w5 / 'export/functions.tsv').open(encoding='utf-8'), delimiter='\t')}
    names = sorted({e[5] for e in edges.values()})
    code = {row[0]: row for _, body in emit.gather(w5 / 'export/indexed', {o: emit.bounds(functions[o]) for o in names}) for row in body}
    sys.path.insert(0, str(repo / 'tools/offline'))
    from pe_imports import Image
    slots = {BASE + i['iat_rva']: f"import:{i['module']}!{i['symbol']}" for i in Image(image).imports()}
    services = {v: slots[int.from_bytes(image[v + 2 - BASE:v + 6 - BASE], 'little')] for v, r in sites.items()
                if r[0] == 6 and image[v - BASE:v + 2 - BASE] in (b'\xff\x15', b'\xff\x25')
                and int.from_bytes(image[v + 2 - BASE:v + 6 - BASE], 'little') in slots}

    returning = may_return(sites)
    report['may_return_owners'] = len(returning)
    reached = entry_reach(sites, returning)
    report['entry_reachable_sites'] = len(reached)
    report['entry_reachable_frame_edges'] = [[hex(v), edges[v][2]] for v in sorted(edges) if v in reached]
    report['entry_reachable_stops'] = [[hex(v), hex(sites[v][1]), sites[v][5]] for v in sorted(reached) if v in sites and sites[v][3] == 'stop']
    pairs = []
    for a, (_, resume, kind, size, b, owner) in sorted(edges.items()):
        if kind != 'open':
            continue
        body = set(owners[owner])
        structural, _ = flow(sites, resume, b, returning.__contains__, True)
        emitted_flow, order = flow(sites, resume, b, returning.__contains__, False)
        stops = [[hex(v), sites[v][2], sites[v][5]] for v in order if sites[v][3] == 'stop']
        dead = [[hex(v), hex(sites[v][4])] for v in order if sites[v][3] == 'call' and v != b and sites[v][4] not in returning]
        state, notes = balance(sites, owners, code, edges, services, a)
        pairs.append({'owner': hex(owner), 'open': hex(a), 'close': hex(b), 'locals': size,
                      'close_reachable_in_structure': b in structural, 'close_reachable_in_w5': b in emitted_flow,
                      'reachable_stops': stops, 'calls_that_cannot_return': dead,
                      'owner_may_return': owner in returning, 'entry_reachable': owner in reached,
                      'body_sites': len(body), 'unreached_body_sites': sorted(map(hex, body - set(state))),
                      'incoming': [[hex(v), r[3], v in reached] for v, r in sites.items() if r[4] == owner][:6],
                      'post_open_depth': -36 - size, **notes})
    report['pairs'] = pairs

    # W5-wide syntax screen for other helpers whose RET slot is not the entry slot.
    screen, previous = [], None
    for va in sorted(sites):
        row = sites[va]
        if row[2] == 'RET' and previous and previous[1][1] == row[1]:
            pva, prow = previous
            raw = image[pva - BASE:va - BASE]
            if prow[2] in ('PUSH', 'XCHG') or raw[:1] == b'\x64':
                screen.append([hex(row[1]), hex(va), prow[2], prow[3], raw.hex()])
        if row[2] == 'XCHG' and image[va - BASE] == 0x94:
            screen.append([hex(row[1]), hex(va), 'XCHG-ESP', row[3], '94'])
        previous = va, row
    report['relocation_screen'] = screen
    args.out.write_text(json.dumps(report, indent=1) + '\n', encoding='utf-8')
    print(json.dumps({k: v for k, v in report.items() if k != 'edges'}, indent=1))


if __name__ == '__main__':
    main()
