"""Static W22/W28 plain-malloc collars and independent ingress proof. Does not lower any operation."""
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

BASE, TEXT, SLOT = 0x400000, (0x401000, 0x8a37f7), 0x8a45bc
SYMBOL = 'MSVCR80.dll!malloc'
W22 = Path('runs/sho-script-owners-913311e/export')
W28 = Path('runs/sho-transcendentals-913311e/generated')
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
SITES = 'f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93'
CATALOG = '23fe5dcd456c40df6f88bffbb32dca73e116ee47e6954952d8350aefec7b8de1'
HEADER = 'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup\n'


def need(test, why):
    if not test:
        raise ValueError(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def read(path, expected):
    data = path.read_bytes()
    need(digest(data) == expected, f'wrong pin: {path}')
    return data


class Owners:
    def __init__(self, data):
        rows = csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')
        spans, self.thunks = [], set()
        for row in rows:
            owner = int(row['entry_va'], 16)
            if row['thunk'] == '1':
                self.thunks.add(owner)
            for span in row['inclusive_ranges'].split(';'):
                lo, hi = (int(x, 16) for x in span.split('-'))
                spans.append((lo, hi, owner))
        self.spans = sorted(spans)
        self.starts = [s[0] for s in self.spans]
        need(all(a[1] < b[0] for a, b in zip(self.spans, self.spans[1:])), 'overlapping W22 owners')

    def owner(self, pc):
        i = bisect_right(self.starts, pc)-1
        return self.spans[i][2] if i >= 0 and self.spans[i][1] >= pc else 0


def imports(image):
    # Pinned PE32: the import directory, IAT, names and .text have identical file offsets and RVAs.
    def word(i):
        return struct.unpack_from('<I', image, i)[0]

    def text(i):
        return image[i:image.index(b'\0', i)].decode('ascii')

    pe = word(0x3c)
    opt = pe+24
    need(image[pe:pe+4] == b'PE\0\0' and image[opt:opt+2] == b'\x0b\x01' and word(opt+28) == BASE,
         'PE32 identity')
    table, size = struct.unpack_from('<II', image, opt+104)
    evidence, symbols = {}, {}
    for desc in range(table, table+size, 20):
        lookup, _, _, module, iat = struct.unpack_from('<5I', image, desc)
        if not module:
            break
        if text(module) != 'MSVCR80.dll':
            continue
        for slot in (SLOT, 0x8a4624):
            offset = slot-BASE-iat
            need(0 <= offset < len(image)-lookup-4 and offset % 4 == 0, 'IAT offset')
            for pos in range(lookup, lookup+offset+4, 4):
                need(word(pos) != 0, 'unbound lookup')
            name = word(lookup+offset)
            need(slot not in symbols and name == word(slot-BASE) and 0 < name < 0x80000000, 'slot identity')
            symbols[slot] = text(module)+'!'+text(name+2)
            evidence[hex(slot)] = [hex(BASE+desc), hex(BASE+lookup+offset), hex(BASE+name), symbols[slot]]
    need(symbols == {SLOT: SYMBOL, 0x8a4624: 'MSVCR80.dll!_aligned_malloc'}, 'named import')
    return symbols, evidence


def raw_sources(image):
    refs, candidates = {}, {}
    for m in re.finditer(re.escape(SLOT.to_bytes(4, 'little')), image):
        offset = m.start()-2
        pc = offset+BASE
        opcode = image[offset:offset+2]
        need(opcode in (b'\xff\x15', b'\xff\x25') or opcode[0] == 0x8b and opcode[1] & 0xc7 == 5,
             'unexpected plain import alias')
        refs[pc] = 'CALL' if opcode == b'\xff\x15' else ('JMP' if opcode == b'\xff\x25' else 'MOV')
        if refs[pc] != 'CALL' or image[offset+6:offset+9] != bytes.fromhex('83c404'):
            continue
        # Resolve candidate PUSH starts against whole listed instructions below.
        starts = [n for n, tag in ((2, 0x6a), (5, 0x68)) if image[offset-n] == tag]
        if not starts:
            continue
        need(len(starts) == 1, 'ambiguous PUSH bytes')
        width = starts[0]
        size = int.from_bytes(image[offset-width+1:offset], 'little', signed=True)
        use = image[offset+9:offset+12]
        form = {b'\x85\xc0': 'TEST', b'\x3b\xc3': 'CMP'}.get(use[:2])
        if use == b'\x89\x46\x0c':
            form = 'MOV'
        need(form and 0 < size <= 16 << 20, 'unqualified result or size')
        candidates[pc] = (pc-width, size, form, pc+(12 if form == 'MOV' else 11))
    need(len(refs) == 104 and len(candidates) == 13, 'plain inventory')
    return refs, candidates


def control(image, candidates, layout):
    interior = {i: pc for pc, (start, _, _, end) in candidates.items() for i in range(start+1, end)}
    owners = {layout.owner(pc) for pc in candidates}
    owner_words = []
    # All possible text pointers, including unaligned fields and fields straddling data words.
    for match in re.finditer(rb'(?=(..[\x40-\x8a]\x00))', image, re.S):
        target = int.from_bytes(match[1], 'little')
        need(target not in interior, 'raw pointer inside argument/return/use')
        if target in owners:
            owner_words.append([hex(match.start()), hex(target)])
    pe = int.from_bytes(image[0x3c:0x40], 'little')+24
    u32 = lambda i: int.from_bytes(image[i:i+4], 'little')
    config = u32(pe+176)
    handlers, count = u32(config+64)-BASE, u32(config+68)
    need(count == 6870 and BASE+u32(pe+16) not in interior and
         not any(BASE+u32(handlers+4*j) in interior for j in range(count)), 'handler or PE entry')
    need(u32(u32(u32(pe+168)+12)-BASE) == 0, 'TLS callback list changed')
    nested = {}
    # Raw coincidences are not edges. Require each source inside a *different* listed instruction.
    edges = re.compile(rb'(?=(\x0f[\x80-\x8f]....|[\xe8\xe9]....|[\xeb\x70-\x7f\xe0-\xe3].))', re.S)
    for match in edges.finditer(image, TEXT[0]-BASE, TEXT[1]-BASE):
        code, pc = match[1], match.start()+BASE
        resume = pc+len(code)
        dest = resume+int.from_bytes(code[2 if len(code) == 6 else 1:], 'little', signed=True)
        if dest in interior or code[0] == 232 and resume in interior:
            nested[pc] = hex(dest if dest in interior else resume)
    return interior, nested, owner_words


def typed(export, candidates, interior):
    src = export / 'indexed/sho.text.jsonl.gz'
    with src.open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == LISTING, 'wrong W22 listing')
    widths = read(src.with_suffix('.gz.widths'), WIDTHS)
    starts = {v for pc, (push, _, _, _) in candidates.items() for v in (push, pc, pc+6, pc+9)}
    returns, rows, cursor = Counter(), {}, 0
    # Search every overlapping address-valued typed constant/ram field (not unique offsets).
    alias = re.compile(rb'\["(?:ram|const)",(\d{7}),')
    with gzip.open(src, 'rb') as stream:
        tail = b''
        while chunk := stream.read(8 << 20):
            data, tail = (tail+chunk).rsplit(b'\n', 1)
            for m in alias.finditer(data):
                value = int(m[1])
                if value in interior:
                    begin = data.rfind(b'\n', 0, m.start())+1
                    pc = int(data[begin+1:data.index(b',', begin)])
                    need(pc == interior[value] and value == pc+6 and data.startswith(b'["const",', m.start()),
                         f'unexpected typed address alias {pc:#x}->{value:#x}')
                    returns[pc] += 1
            lo, hi = int(data[1:data.index(b',')]), int(data[data.rfind(b'\n')+2:].split(b',', 1)[0])
            for pc in starts:
                if lo <= pc <= hi:
                    prefix = f'[{pc},'.encode()
                    start = 0 if data.startswith(prefix) else data.index(b'\n'+prefix)+1
                    end = data.find(b'\n', start)
                    row = data[start:end if end >= 0 else len(data)]
                    pos = cursor+data.count(b'["space",', 0, start)
                    rows[pc] = (json.loads(row), widths[pos:pos+row.count(b'["space",')])
            cursor += data.count(b'["space",')
    need(not tail and cursor == len(widths) and starts == rows.keys() and returns == Counter(candidates.keys()),
         'typed alias inventory or selector sidecar')
    eax, esp = ['register', 0, 4], ['register', 16, 4]
    flag_set = {512, 514, 518, 519, 523}
    for pc, (push, size, use, end) in candidates.items():
        for va, n, name, selectors, reads, writes in (
                (push, pc-push, 'PUSH', b'\x08', {16}, {16}), (pc, 6, 'CALL', b'\x08', {16}, {16}),
                (pc+6, 3, 'ADD', b'', {16}, flag_set | {16}),
                (pc+9, end-pc-9, use, b'\x04' if use == 'MOV' else b'',
                 {'MOV': {0, 24}, 'TEST': {0}, 'CMP': {0, 12}}[use], set() if use == 'MOV' else flag_set)):
            row, actual = rows[va]
            need(row[:3] == [va, n, name] and actual == selectors, 'typed row identity')
            ops = row[3]
            inputs = [node for _, _, ins in ops for node in ins if node[0] == 'register']
            outputs = [out for _, out, _ in ops if out and out[0] == 'register']
            need({i[1] for i in inputs} == reads and {i[1] for i in outputs} == writes and
                 all(i[2] == 4 for i in inputs) and all(i[2] == (1 if i[1] in flag_set else 4) for i in outputs),
                 'stale register/flag or partial register')
            if name in ('PUSH', 'CALL'):
                tmp = ops[0][1]
                src_node = ['const', size, 4] if name == 'PUSH' else ['ram', SLOT, 4]
                word = tmp if name == 'PUSH' else ['const', pc+6, 4]
                expected = [['COPY', tmp, [src_node]], ['INT_SUB', esp, [esp, ['const', 4, 4]]],
                            ['STORE', None, [['space', 'ram', 0], esp, word]]]
                if name == 'CALL':
                    expected.append(['CALLIND', None, [tmp]])
                need(ops == expected and tmp[0] == 'unique' and tmp[2] == 4, 'stack or result word mismatch')
            elif name == 'ADD':
                need(ops[2] == ['INT_ADD', esp, [esp, ['const', 4, 4]]] and ops[1][0] == 'INT_SCARRY', 'cleanup')
            elif name == 'MOV':
                need(ops[0][2] == [['register', 24, 4], ['const', 12, 4]] and ops[1][2] == [eax] and
                     ops[2] == ['STORE', None, [['space', 'ram', 0], ops[0][1], ops[1][1]]], 'result store')
            else:
                need(any(op == ('INT_AND' if name == 'TEST' else 'INT_SUB') and args[0] == eax
                         for op, _, args in ops), 'result flags')
    return rows


def suffix(export, labels, callers, candidates):
    """Backward byte def-use: include both branch arms and at most one literal caller return.

    Each vertex is an instruction label and a local/caller bit. A path is syntax,
    not a claim about values, branch feasibility, ABI success or pointer routing.
    """
    successors = defaultdict(set)
    starts = {(pc+6, False) for pc in candidates}
    pending = list(starts)
    reached = set()
    while pending:
        vertex = pending.pop()
        if vertex in reached:
            continue
        reached.add(vertex)
        pc, outer = vertex
        owner, kind, op, n, target = labels[pc]
        if kind == b'ret' and not outer:
            successors[vertex].update((resume, True) for resume in callers[owner])
        elif kind in (b'native', b'branch'):
            dests = [] if op == b'JMP' else [pc+n]
            if kind == b'branch':
                need(target, 'branch without target')
                dests.append(target)
            for dest in dests:
                if dest in labels and labels[dest][0] == owner:
                    successors[vertex].add((dest, outer))
        pending.extend(successors[vertex]-reached)
    # Read only the relevant independently compressed bands. Overall file and index hashes were checked.
    indexed = export / 'indexed'
    index = read(indexed/'sho.text.jsonl.gz.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    wanted = {pc for pc, _ in reached if labels[pc][1] in (b'native', b'branch')}
    bands = {pc & ~65535 for pc in wanted}
    graphs = {}
    with (indexed/'sho.text.jsonl.gz').open('rb') as stream:
        for band in csv.DictReader(index.decode().splitlines(), delimiter='\t'):
            if int(band['band_va'], 16) not in bands:
                continue
            stream.seek(int(band['file_offset']))
            for row in gzip.decompress(stream.read(int(band['compressed_bytes']))).splitlines():
                va = int(row[1:row.index(b',')])
                if va in wanted:
                    _, n, name, ops = json.loads(row)
                    need(labels[va][2:4] == (name.encode(), n), 'suffix tile')
                    graphs[va] = ops
    need(graphs.keys() == wanted, 'unknown suffix row')
    flags = {512, 514, 516, 518, 519, 523}
    x87 = set(range(0x1090, 0x1094))
    exposed = set(range(4, 12)) | flags | x87 | {x+b for x in range(0x1200, 0x1400, 64) for b in range(16)}
    def regs(node):
        if not node or node[0] != 'register':
            return set()
        return set(range(node[1], node[1]+node[2]))
    kills, reads = {}, {}
    for va, ops in graphs.items():
        defs, references = set(), set()
        for _, out, operands in ops:
            for value in operands:
                touched = regs(value)
                if 0x280 in touched:
                    touched |= flags
                if 0x10a2 in touched:
                    touched |= x87
                references |= touched-defs
            defs |= regs(out)
        kills[va], reads[va] = exposed & defs, exposed & references
    previous = defaultdict(set)
    for node, destinations in successors.items():
        for dest in destinations:
            previous[dest].add(node)
    # A def between a read and the candidate cuts only the bytes fully redefined.
    queue = deque(((v,), reads[v[0]]) for v in sorted(reached) if reads.get(v[0]))
    seen, holds = defaultdict(set), defaultdict(list)
    while queue:
        path, offsets = queue.popleft()
        node = path[0]
        pending_bytes = offsets-seen[node]
        if not pending_bytes:
            continue
        seen[node].update(pending_bytes)
        if node in starts:
            holds[hex(node[0]-6)].append(dict(path=[hex(pc) for pc, _ in path],
                matched_return=path[-1][1], undefined_bytes=sorted(pending_bytes)))
        for pred in sorted(previous[node]):
            remaining = pending_bytes-kills.get(pred[0], set())
            if remaining:
                queue.append(((pred,)+path, remaining))
    return dict(labels=len(reached), typed=len(graphs), holds=dict(holds))


def ledger(directory, catalog_pin, sites_pin, refs, candidates, interior, nested, layout, typed_rows, image, export,
           selected=None, approval_pin=None):
    catalog = (directory / 'generated.json').read_bytes()
    if catalog_pin:
        need(digest(catalog) == catalog_pin, 'generated catalog pin')
    manifest = json.loads(catalog)
    need(all(manifest['inputs'][k] == v for k, v in zip(('client', 'listing', 'functions', 'policy'),
            (CLIENT, LISTING, FUNCTIONS, POLICY))), 'catalog provenance')
    files = manifest['files']
    if selected is not None and approval_pin != digest(HEADER.encode()):
        compiler = manifest['inputs']['compiler']
        need(compiler.get('runs/sho-aligned-storage-913311e/approved.tsv') == approval_pin and
             compiler.get('tools/lift/whole/crt_calls.py') == digest((Path(__file__).resolve().parent /
                'tools/lift/whole/crt_calls.py').read_bytes()), 'post producer or approval binding')
    if sites_pin:
        need(files['sites.tsv'] == sites_pin, 'sites/catalog binding')
    blocks = read(directory / 'program.cpp', files['program.cpp'])
    matched = set()
    for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&\w+\},$', blocks, re.M):
        lo, hi, owner = (int(x, 16) for x in m.groups())
        need(lo not in interior, 'synthetic partition starts inside collar')
        for pc, (push, _, _, end) in candidates.items():
            if lo <= pc < hi:
                need(pc not in matched and lo <= push and end <= hi and owner == layout.owner(pc), 'dispatch owner')
                matched.add(pc)
    need(matched == candidates.keys(), 'incomplete dispatch')
    gaps = read(directory / 'gaps.tsv', files['gaps.tsv'])
    omitted = set()
    ref_pcs = sorted(refs)
    for row in gaps.splitlines()[1:]:
        a, b, _, _ = row.split(b'\t')
        lo, hi = int(a, 16), int(b, 16)
        omitted.update(ref_pcs[bisect_right(ref_pcs, lo-1):bisect_right(ref_pcs, hi-6)])
    need(len(omitted) == 11, 'unexpected raw-only census')
    services = read(directory / 'services.tsv', files['services.tsv'])
    allowed = selected or {}
    actual = [t.decode() for t in services.splitlines()[1:] if b'\tc_allocate\t' in t or t.endswith(b'!malloc')]
    need(actual == [f'{pc:#x}\tc_allocate\t{SYMBOL}' for pc in sorted(allowed)], 'unapproved malloc service')
    table = directory / 'sites.tsv'
    with table.open('rb') as stream:
        need(hashlib.file_digest(stream, 'sha256').hexdigest() == files['sites.tsv'], 'sites pin')
    holds, classified, proof, sources = {}, set(), set(), {}
    arrivals = []
    owners = {layout.owner(pc) for pc in candidates}
    callers, labels, parents = defaultdict(set), {}, set()
    for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::[^}]*)?\},$', blocks, re.M):
        site, owner, resume = (int(x, 16) for x in m.groups())
        need(resume not in interior and owner not in interior, 'call table interior')
        if owner in owners:
            need(layout.owner(site) == layout.owner(resume) != 0 and resume == site+5, 'unowned matched resume')
            callers[owner].add(resume)
            parents.add(layout.owner(site))
    focus = {hex(o).encode() for o in owners | parents}
    owner_arrivals = Counter()
    push_starts = {w[0] for w in candidates.values()}
    first_nested, last_nested = min(nested)-15, max(nested)
    previous = None
    last = TEXT[0]
    with table.open('rb') as stream:
        need(next(stream) == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'sites schema')
        for line in stream:
            address, extent, ops, entry, mnemonic, kind, target, why = line[:-1].split(b'\t')
            va, n = int(address, 16), int(extent)
            end = va+n
            need(last <= va and 1 <= n <= 15, 'site ordering')
            last = end
            if entry in focus:
                labels[va] = int(entry, 16), kind, mnemonic, n, int(target, 16) if target else 0
            if target:
                dest = int(target, 16)
                need(dest not in interior, 'nonsequential arrival inside collar')
                if dest in push_starts:
                    arrivals.append([address.decode(), target.decode()])
                if dest in owners and kind == b'call':
                    owner_arrivals[hex(dest)] += 1
            if mnemonic == b'CALL' and end in interior:
                need(va == interior[end] and end == va+6, 'foreign saved return')
            if va in typed_rows:
                row = typed_rows[va][0]
                expected_kind = b'native' if va not in candidates else (b'service' if va in allowed else b'stop')
                need(row[:3] == [va, n, mnemonic.decode()] and len(row[3]) == int(ops) and
                     int(entry, 16) == layout.owner(va) and not target and kind == expected_kind and
                     why == (b'import:MSVCR80.dll!malloc' if expected_kind == b'stop' else b''), 'ledger collar')
                proof.add(va)
            if va in refs:
                need(n == 6 and mnemonic.decode() == refs[va] and va not in omitted, 'slot reference boundary')
                classified.add(va)
                if va not in candidates:
                    reason = {b'CALL': b'import:MSVCR80.dll!malloc', b'MOV': b'import-value:MSVCR80.dll!malloc',
                              b'JMP': b'indirect-or-local-branch'}[mnemonic]
                    need(kind == b'stop' and why == reason, 'held reference drift')
                    if mnemonic == b'CALL':
                        literal = (previous and previous[0] == va and previous[1] == b'PUSH' and
                                   (previous[2], image[va-BASE-previous[2]]) in ((2, 0x6a), (5, 0x68)))
                        hold = 'not-immediate-cleanup' if literal else 'no-adjacent-literal'
                    else:
                        hold = 'import-value' if mnemonic == b'MOV' else 'tail-jump'
                    holds[hex(va)] = hold
            previous = end, mnemonic, n
            if first_nested <= va <= last_nested:
                for origin in nested:
                    if va < origin < end:
                        sources[hex(origin)] = [hex(va), nested[origin]]
    need(proof == typed_rows.keys() and len(sources) == len(nested) and classified | omitted == refs.keys(),
         'missing proof rows, unaccounted raw transfer or import occurrence')
    for pc in sorted(omitted):
        holds[hex(pc)] = 'unlisted-'+refs[pc]
    for owner in owners:
        need(len(callers[owner]) == owner_arrivals[hex(owner)] and all(
              labels[r-5][1:] == (b'call', b'CALL', 5, owner) for r in callers[owner]), 'matched call table')
    continuation = suffix(export, labels, callers, candidates)
    return dict(catalog=digest(catalog), sites=files['sites.tsv'], dispatch=files['program.cpp'],
                holds=holds, hold_counts=dict(Counter(holds.values())), nested_relative=sources, push_arrivals=arrivals,
                owner_direct_calls=dict(owner_arrivals), services=actual, continuation=continuation)


def post_projection(base, catalog_sha, post, sites, symbols):
    """Hash only the exact authorized substitutions. An empty diagnostic has no new compiler input."""
    catalog = read(base/'generated.json', catalog_sha)
    old = json.loads(catalog)['files']
    current = (post/'generated.json').read_bytes()
    if not sites:
        need(current == catalog, 'empty selection must leave baseline unchanged')
    files = json.loads(current)['files']
    need(old['program.cpp'] == files['program.cpp'] and old['gaps.tsv'] == files['gaps.tsv'],
         'partition, saved-edge or gaps change')
    bindings = read(base/'services.tsv', old['services.tsv']).splitlines(keepends=True)
    header = bindings.pop(0)
    table = {int(line.partition(b'\t')[0], 16): line for line in bindings}
    need(len(table) == len(bindings) and not (table.keys() & sites.keys()), 'duplicate binding')
    edits = {}
    for pc, (owner, slot, service) in sites.items():
        common = f'{pc:#x}\t6\t4\t{owner:#x}\tCALL\t'.encode()
        edits[common+f'stop\t\timport:{symbols[slot]}\n'.encode()] = common+b'service\t\t\n'
        table[pc] = f'{pc:#x}\t{service}\t{symbols[slot]}\n'.encode()
    need(digest(header+b''.join(table[v] for v in sorted(table))) == files['services.tsv'], 'service delta')
    read(post/'services.tsv', files['services.tsv'])
    before, after = hashlib.sha256(), hashlib.sha256()
    with (base/'sites.tsv').open('rb') as stream:
        for row in stream:
            before.update(row)
            after.update(edits.pop(row, row))
    need(not edits and before.hexdigest() == old['sites.tsv'] and after.hexdigest() == files['sites.tsv'],
         'unexpected post ledger change')
    return digest(current), after.hexdigest()


def prove(args):
    root = args.repo.resolve()
    export = root / W22
    image = read(root / 'Storm Hawks Sky Race/dev/game/sho.exe', CLIENT)
    layout = Owners(read(export / 'functions.tsv', FUNCTIONS))
    policy = (root / 'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n', b'\n')
    need(digest(policy) == POLICY, 'policy pin')
    denied = {int(r['primary_va'], 16) for r in csv.DictReader(policy.decode().splitlines(), delimiter='\t')
              if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
    symbols, provenance = imports(image)
    refs, windows = raw_sources(image)
    interior, nested, words = control(image, windows, layout)
    rows = typed(export, windows, interior)
    proposed = {}
    for pc, (push, size, form, end) in windows.items():
        owner = layout.owner(pc)
        need(owner and owner not in layout.thunks and owner not in interior and
             all(v not in denied and layout.owner(v) == owner for v in range(push, end)), 'denied or aliased owner')
        proposed[pc] = f'{pc:#x}\t{owner:#x}\t{pc+6:#x}\t{SLOT:#x}\tc_allocate\t{push:#x}\t{size:#x}\t\t{pc+6:#x}\n'
    candidate_file = (HEADER+''.join(proposed.values())).encode('ascii')
    result = dict(pins=dict(client=CLIENT, functions=FUNCTIONS, listing=LISTING, widths=WIDTHS, policy=POLICY),
                  imports=provenance, owner_word_file_offsets=words, raw_inventory=dict(Counter(refs.values())),
                  typed_rows=len(rows), interior_bytes=len(interior), owners=len({layout.owner(pc) for pc in windows}),
                  consumers={hex(pc): w[2] for pc, w in windows.items()}, proposal_sha256=digest(candidate_file))
    def inspect(path, catalog, sites, selected=None):
        return ledger(path, catalog, sites, refs, windows, interior, nested, layout, rows, image, export,
                      selected, args.approved_sha)
    result['w28'] = inspect(root/W28, CATALOG, SITES)
    if args.baseline:
        result['baseline'] = inspect(args.baseline, args.baseline_catalog_sha, args.baseline_sha)
    # Independently derived proposal above; compare the staged producer's complete typed signatures as well.
    sys.path[:0] = [str(Path(__file__).resolve().parent / 'tools/lift/whole'), str(root / 'tools/lift/whole'),
                    str(root / 'tools/lift/integer')]
    import crt_calls
    def producer(data, expected):
        sites = crt_calls.collect(export, image, layout, symbols, denied, data, expected)
        lines = set(data.splitlines(keepends=True))
        for pc, (owner, slot, kind) in sites.items():
            if slot == SLOT:
                need(pc in proposed and proposed[pc].encode() in lines, 'not a local proposal')
                row, widths = rows[pc]
                need(crt_calls.match(sites, row, owner, image, layout, widths) == kind, 'producer mismatch')
        return sites
    need(producer(candidate_file, digest(candidate_file)).keys() == proposed.keys(), 'producer completeness')
    if args.approved:
        approved = read(args.approved, args.approved_sha)
        sites = {} if approved == HEADER.encode() else producer(approved, args.approved_sha)
        plain = {pc: entry for pc, entry in sites.items() if entry[1] == SLOT}
        for stage in ('w28', 'baseline'):
            if stage in result:
                need(all(hex(pc) not in result[stage]['continuation']['holds'] for pc in plain),
                     'selected stale-input witness')
        result['selection'] = dict(sha256=args.approved_sha, plain=list(map(hex, plain)), aligned=len(sites)-len(plain))
        if args.post:
            cat, sha = post_projection(args.baseline or root/W28, args.baseline_catalog_sha or CATALOG,
                                       args.post, sites, symbols)
            result['post'] = inspect(args.post, cat, sha, plain)
            need(all(hex(pc) not in result['post']['continuation']['holds'] for pc in plain),
                 'post stale-input witness')
    if args.format == 'tsv':
        sys.stdout.buffer.write(candidate_file)
    else:
        sys.stdout.buffer.write((json.dumps(result, indent=2, sort_keys=True)+'\n').encode('ascii'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path.cwd())
    parser.add_argument('--format', choices=('json', 'tsv'), default='json')
    parser.add_argument('--approved', type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--baseline', type=Path)
    parser.add_argument('--baseline-sha')
    parser.add_argument('--baseline-catalog-sha')
    parser.add_argument('--post', type=Path)
    args = parser.parse_args()
    if len({bool(args.baseline), bool(args.baseline_sha), bool(args.baseline_catalog_sha)}) != 1:
        parser.error('supply baseline and both pins together')
    if bool(args.approved) != bool(args.approved_sha) or args.post and not args.approved:
        parser.error('supply approved with its SHA; required for post')
    prove(args)
