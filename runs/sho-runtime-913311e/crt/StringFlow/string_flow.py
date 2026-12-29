"""Read-only normal-CFG register-use inventory; no executable input or dispatch API."""
import csv
import gzip
import hashlib
import json
from collections import deque
from pathlib import Path

EXPORT = Path('runs/sho-init-913311e/export')
LEDGER = Path('runs/sho-bringup-913311e/generated/sites.tsv')
OWNER, LOAD = 0x623e00, 0x623e3e
NONVOLATILE = {12, 20, 24, 28}


def require(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(path, digest):
    with path.open('rb') as stream:
        require(hashlib.file_digest(stream, 'sha256').hexdigest() == digest, path)


def owner_rows(root, entry):
    table = root / 'functions.tsv'
    base = root / 'indexed/sho.text.jsonl.gz'
    pinned(table, 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3')
    pinned(base, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    with table.open(encoding='utf8') as f:
        owner, = [r for r in csv.DictReader(f, delimiter='\t') if int(r['entry_va'], 16) == entry]
    start, end = (int(n, 16) for n in owner['inclusive_ranges'].split('-'))
    require(start == entry and start >> 16 == end >> 16 and end-start+1 == int(owner['body_byte_count']), 'single complete band required')
    with Path(str(base)+'.tsv').open(encoding='ascii') as f:
        band, = [r for r in csv.DictReader(f, delimiter='\t') if int(r['band_va'], 16) == start & ~65535]
    with base.open('rb') as f:
        f.seek(int(band['file_offset']))
        text = gzip.decompress(f.read(int(band['compressed_bytes'])))
    pos = text.index(b'\n[' + str(entry).encode() + b',')+1 if not text.startswith(b'['+str(entry).encode()+b',') else 0
    rows = {}
    while start <= end:
        stop = text.index(b'\n', pos)
        pc, size, name, ops = json.loads(text[pos:stop])
        require(start == pc and 0 < size <= 15 and ops, 'incomplete listing')
        rows[pc] = size, name, ops
        start += size
        pos = stop+1
    require(start == end+1, 'split instruction')
    return rows


def successors(rows):
    graph = {}
    for pc, (size, name, ops) in rows.items():
        edges = [pc+size]
        for i, (op, _, inputs) in enumerate(ops):
            if op not in ('BRANCH','CBRANCH','BRANCHIND','CALL','CALLIND','RETURN'):
                continue
            require(i == len(ops)-1 and op != 'BRANCHIND', 'unresolved or internal transfer')
            if op == 'RETURN':
                edges.clear()
            elif op in ('BRANCH','CBRANCH'):
                space, target, width = inputs[0]
                require(space == 'ram' and width == 4, 'internal jump')
                edges = [target] + (edges if op == 'CBRANCH' else [])
            else:
                require(name == 'CALL', 'unknown call')
        require(all(dst in rows for dst in edges), 'edge outside owner')
        graph[pc] = edges
    return graph


def overlaps(node, reg):
    return node and node[0] == 'register' and node[1] < reg+4 and node[1]+node[2] > reg


def indirect_source(ops):
    """Only accept a same-instruction unique COPY chain, never memory as a register."""
    if ops[-1][0] != 'CALLIND':
        return None
    src, = ops[-1][2]
    for op, dst, inputs in reversed(ops[:-1]):
        if src[0] != 'unique':
            break
        if dst and dst[0] == 'unique' and dst[1] < src[1]+src[2] and src[1] < dst[1]+dst[2]:
            if dst != src or op != 'COPY' or len(inputs) != 1 or inputs[0][2] != src[2]:
                return None
            src = inputs[0]
    return src


def trace(rows, entry, load, preserve=False):
    """Two-point reaching-definition product; both states at a join exclude certainty."""
    _, name, ops = rows[load]
    op, dest, sources = ops[0]
    source, = sources
    require(name == 'MOV' and len(ops) == 1 and op == 'COPY' and dest[0] == 'register'
            and dest[1] in NONVOLATILE and dest[2] == 4 and source[0] == 'ram' and source[2] == 4, 'not a nonvolatile slot load')
    reg = dest[1]
    graph = successors(rows)
    states = {pc:set() for pc in rows}
    todo = deque([(entry, False)])
    while todo:
        pc, live = todo.popleft()
        if live in states[pc]:
            continue
        states[pc].add(live)
        ops = rows[pc][2]
        if pc == load:
            live = True
        elif any(overlaps(dst, reg) for _, dst, _ in ops) or (not preserve and ops[-1][0] in ('CALL','CALLIND')):
            live = False
        todo.extend((dst, live) for dst in graph[pc])
    uses, kills = [], []
    for pc, (_, _, ops) in rows.items():
        if True not in states[pc]:
            continue
        if any(overlaps(dst, reg) for _, dst, _ in ops):
            kills.append(hex(pc))
            # Reject mixed read/write instructions unless they are zeroing idioms.
            for op, dst, args in ops:
                if any(overlaps(v, reg) for v in args):
                    require(op == 'INT_XOR' and dst == dest and args == [dest,dest], 'mixed register use')
                if overlaps(dst, reg):
                    break
        elif any(overlaps(v, reg) for _,_,args in ops for v in args):
            require(indirect_source(ops) == dest and sum(bool(overlaps(v, reg)) for _,_,args in ops for v in args) == 1, 'unclassified read')
            uses.append({'pc':hex(pc), 'unique_definition':states[pc] == {True}})
    return {'slot':hex(source[1]), 'register_offset':reg, 'uses':uses, 'explicit_kills':kills,
            'reachable':sum(bool(s) for s in states.values()), 'states':sum(map(len, states.values()))}


def argument_window(rows, call, count=2, bound=8):
    """Collect nearby push sources in ABI order; reject joins or ambiguous stores."""
    require(0 < count <= bound and rows[call][2][-1][0] == 'CALLIND', 'invalid window')
    pred = {}
    for pc, edges in successors(rows).items():
        for dst in edges:
            pred.setdefault(dst, []).append(pc)
    sp, word, space = ['register',16,4], ['const',4,4], ['space','ram',0]
    cursor, args = call, []
    for _ in range(bound):
        prev, = pred.get(cursor, [])
        size, name, ops = rows[prev]
        require(prev + size == cursor and name in ('PUSH','MOV','LEA'), 'nonlinear argument setup')
        cursor = prev
        if name == 'PUSH':
            copy, adjust, store = ops
            src, = copy[2]
            require(copy[0] == 'COPY' and copy[1][0] == 'unique' and copy[1][2] == src[2] == 4
                    and adjust == ['INT_SUB',sp,[sp,word]] and store == ['STORE',None,[space,sp,copy[1]]], 'unexpected push')
            args.append({'at':hex(prev),'source':src})
            if len(args) == count:
                return args
        else:
            require(not any(overlaps(dst, 16) or (dst and dst[0] == 'ram') for _,dst,_ in ops), 'intervening stack write')
            if any(op == 'STORE' for op,_,_ in ops):
                add, copy, store = ops
                delta, base = add[2]
                require(add[0] == 'INT_ADD' and add[1][0] == 'unique' and base == sp and delta[0] == 'const'
                        and 4*(count-len(args)) <= delta[1] <= 0x7ffffffb and copy[0] == 'COPY'
                        and copy[1][0] == 'unique' and copy[1][2] == add[1][2] == 4 and abs(copy[1][1]-add[1][1]) >= 4
                        and store == ['STORE',None,[space,add[1],copy[1]]], 'possible argument overwrite')
    raise ValueError('argument window exhausted')


def report():
    rows = owner_rows(EXPORT, OWNER)
    pinned(LEDGER, '8d2b4eac64d5c39018acab053120ce5ec38c52b862f3644f55f682311d986b98')
    with LEDGER.open(encoding='utf8') as f:
        selected = {int(r['va'],16):r for r in csv.DictReader(f,delimiter='\t') if r['owner'] == hex(OWNER)}
    require(selected[LOAD]['reason'] == 'import-value:MSVCR80.dll!strchr' and selected[LOAD]['kind'] == 'stop', 'wrong load label')
    evidence = {}
    for pc, (size, name, ops) in rows.items():
        if ops[-1][0] != 'CALLIND':
            continue
        r = selected[pc]
        require(r['kind'] == 'stop' and int(r['size']) == size and r['mnemonic'] == name and int(r['ops']) == len(ops), 'ledger mismatch')
        evidence[hex(pc)] = [indirect_source(ops),r['reason']]
    abi = trace(rows, OWNER, LOAD, True)
    for use in abi['uses']:
        use['pushes'] = argument_window(rows, int(use['pc'],16))
    return {'owner':hex(OWNER), 'instructions':len(rows), 'no_preservation':trace(rows, OWNER, LOAD),
            'assuming_abi':abi, 'W5_stops':evidence, 'execution_observed':False,
            'dynamic_calls_authorized':False}


if __name__ == '__main__':
    print(json.dumps(report(), indent=2))
