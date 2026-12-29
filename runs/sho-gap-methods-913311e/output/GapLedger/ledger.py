"""W42 independent static insertion ledger. Reads data only; no translator imports."""
from argparse import ArgumentParser
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path
import gzip
import hashlib
import json
import re

W40 = ('b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d',
       '096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66',
       '83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356',
       'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954')
W41 = ('237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915',
       '3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068',
       '6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb',
       '662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c')
PINS = {'sho-backward-methods-913311e': W40, 'sho-player-method-913311e': W41}
RUN = 'runs/sho-gap-methods-913311e'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
INDEX = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
ROSTER = b'entry\tranges\n'
BASE = 0x400000


def need(ok, what):
    if not ok:
        raise ValueError(what)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    need(sha(data) == expected, f'identity: {path}')
    return data


def unique(pairs):
    result = dict(pairs)
    need(len(result) == len(pairs), 'ambiguous JSON')
    return result


def parse(data):
    return json.loads(data, object_pairs_hook=unique)


def verify_catalog(directory, files):
    for key, digest in files.items():
        with (directory / key).open('rb') as f:
            need(hashlib.file_digest(f, 'sha256').hexdigest() == digest, key)


def baseline(root, old, pins):
    expected = PINS[old.parent.name]
    need(old.resolve() == (root / 'runs' / old.parent.name / 'generated').resolve(), 'predecessor path')
    need(pins == expected[:3], 'predecessor authority')
    index = parse(pinned(old.parent / 'INDEX.json', pins[2]))
    catalog = parse(pinned(old / 'generated.json', pins[1]))
    for key, value in zip(('sites.tsv', 'generated.json'), pins):
        need(index['integrity']['generated/' + key] == value, key)
    files = catalog['files']
    need(files['sites.tsv'] == pins[0] and files['gaps.tsv'] == GAPS, 'sites or gaps')
    need(index['input_sha256'] == catalog['inputs']['client'] == IMAGE, 'image authority')
    need(catalog['inputs']['functions'] == expected[3], 'owner authority')
    owners = pinned(old.parent / 'export/functions.tsv', expected[3])
    verify_catalog(old, files)
    need(b''.join(line.rsplit(b'\t', 3)[0] + b'\n' for line in (old / 'functions.tsv').read_bytes().splitlines()) == owners, 'old function projection')
    return catalog, owners


def inclusive(intervals):
    return ';'.join(f'{a:08x}-{b-1:08x}' for a, b in intervals)


def roster(rows):
    return ROSTER + b''.join(f'{e:#x}\t{inclusive(r)}\n'.encode() for e, r in rows.items())


def select(raw, eligible):
    selected = {}
    for line in raw.splitlines()[1:]:
        entry = int(line.partition(b'\t')[0], 16)
        need(entry in eligible, f'held or unknown: {entry:#x}')
        selected[entry] = eligible[entry]
    need(raw == roster(dict(sorted(selected.items()))), 'noncanonical roster')
    return selected


@dataclass(frozen=True)
class Row:
    owner: int
    pc: int
    size: int
    form: str
    ops: list
    kind: str
    target: int = 0
    reason: str = ''

    @property
    def after(self):
        return self.pc + self.size

    def site(self):
        dst = hex(self.target) if self.target else ''
        return (f'{self.pc:#x}\t{self.size}\t{len(self.ops)}\t{self.owner:#x}\t{self.form}\t'
                f'{self.kind}\t{dst}\t{self.reason}\n').encode()


CONTROL = {'CALL', 'CALLIND', 'BRANCH', 'CBRANCH', 'BRANCHIND', 'RETURN', 'CALLOTHER'}


def classify(entry, rows, owners, helpers, trial):
    result, issues = [], set()
    starts = {r[0] for r in rows}
    for pc, size, form, ops in rows:
        kind, target, why = 'native', 0, ''
        controls = [op for op in ops if op[0] in CONTROL]
        if len(controls) > 1 or controls and controls[-1] != ops[-1]:
            issues.add('compound-control')
            continue
        code = controls[0][0] if controls else None
        if code in ('CALLIND', 'BRANCHIND', 'CALLOTHER'):
            issues.add(code)
            continue
        if code in ('CALL', 'BRANCH', 'CBRANCH'):
            space, target, width = controls[0][2][0]
            if (space, width) != ('ram', 4):
                issues.add('unresolved-control')
                continue
            if code == 'CALL':
                need(form == 'CALL' and size == 5, 'call shape')
                if target in helpers or target in trial:
                    issues.add(f'nonordinary-callee:{target:#x}')
                if target not in owners:
                    kind, why = 'stop', 'call-unresolved-entry'
                elif owners[target][2] == b'1':
                    kind, why = 'stop', 'call-thunk'
                else:
                    kind = 'call'
                    if owners[target][1].startswith((b'Catch@', b'Unwind@', b'Filter@', b'Handler@')):
                        issues.add(f'handler:{target:#x}')
            else:
                kind = 'branch'
                if target not in starts:
                    issues.add(f'external-branch:{target:#x}')
        elif code == 'RETURN':
            need(form == 'RET' and size == 1, 'return shape')
            kind = 'ret'
        if code not in ('RETURN', 'BRANCH') and pc + size not in starts:
            issues.add(f'exit:{pc:#x}')
        for _, out, args in ops:
            if any(node and node[0] == 'ram' and 0x8a4000 <= node[1] < 0x8a4a48 for node in [out, *args]):
                issues.add('iat')
        result.append(Row(entry, pc, size, form, ops, kind, target, why))
    return result, sorted(issues)


def forecast(root, image, owners_raw, old_program):
    run = root / RUN
    idx = parse(pinned(run / 'trial/index.json', INDEX))
    seeds = pinned(run / 'seeds.tsv', SEEDS)
    data = pinned(run / 'trial/packets.jsonl', PACKETS)
    need(idx['rollback_verified'] and not idx['authorized'] and idx['image'] == IMAGE, 'trial state')
    labels = defaultdict(list)
    for line in pinned(root / 'runs/sho-source-labels-913311e/labels.tsv', LABELS).decode().splitlines()[1:]:
        cells = line.split('\t')
        labels[int(cells[5], 16)].append(cells)
    owners = {int(f[0],16): f for f in (s.split(b'\t') for s in owners_raw.splitlines()[1:])}
    helpers = {int(line.split(b',')[1],16) for line in old_program.splitlines() if b'FrameAction::' in line}
    rows = defaultdict(list)
    for line in data.splitlines():
        entry, row, widths, literal = json.loads(line)
        pc, n, _, ops = row
        need(image[pc-BASE:pc-BASE+n].hex() == literal, f'packet bytes at {pc:#x}')
        need(len(bytes.fromhex(widths)) == sum(i[0] == 'space' for _, _, args in ops for i in args), 'selector count')
        rows[entry].append(row)
    need(len(rows) == 125 and sum(map(len, rows.values())) == 3789, 'packet count')
    candidates, held, classified = {}, {}, {}
    for seed in seeds.splitlines()[1:]:
        e, limit, lo, hi = (int(v, 16) for v in seed.split(b'\t')[:4])
        body = idx['bodies'][hex(e)]
        need(labels[e] and e not in owners, f'old label/owner {e:#x}')
        if not (body['complete'] and body['contained']):
            held[e] = ['incomplete-or-outside']
            continue
        spans = []
        for pc, n, _, _ in rows[e]:
            need(lo <= e <= pc < pc+n <= limit <= hi, 'seed boundary')
            if spans and spans[-1][1] == pc:
                spans[-1][1] += n
            else:
                need(not spans or pc > spans[-1][1], 'packet order')
                spans.append([pc, pc+n])
        need(spans == body['ranges'] and spans[0][0] == e, 'body projection')
        classified[e], issues = classify(e, rows[e], owners, helpers, rows)
        issues.extend(sorted({r.reason for r in classified[e] if r.kind == 'stop'}))
        if issues:
            held[e] = issues
        else:
            candidates[e] = spans
    need(candidates.keys() | held.keys() == rows.keys(), 'seed universe')
    return dict(sorted(candidates.items())), held, classified, labels


def shrink(image, original, selected):
    edits = iter(sorted(span for body in selected.values() for span in body))
    edit = next(edits, None)
    lines = original.splitlines(keepends=True)
    result = bytearray(lines[0])
    unlisted = bytearray()
    for line in lines[1:]:
        lo, hi, n, digest = line.split()
        lo, hi = int(lo,16), int(hi,16)
        raw = image[lo-BASE:hi-BASE]
        need(len(raw) == int(n) and sha(raw).encode() == digest, 'prior gap bytes')
        start = lo
        while edit and edit[0] < hi:
            a, b = edit
            need(start <= a < b <= hi, 'outside gap or overlapping edits')
            if start < a:
                part = image[start-BASE:a-BASE]
                unlisted.extend(part)
                result.extend(f'{start:#x}\t{a:#x}\t{len(part)}\t{sha(part)}\n'.encode())
            start = b
            edit = next(edits, None)
        if start < hi:
            part = image[start-BASE:hi-BASE]
            unlisted.extend(part)
            result.extend(line if start == lo else f'{start:#x}\t{hi:#x}\t{len(part)}\t{sha(part)}\n'.encode())
    need(edit is None, 'edit beyond last gap')
    return result, unlisted


def old_contacts(old, labels, rows):
    interests = {hex(e).encode():e for e in labels}
    touched = {pc:r.owner for group in rows.values() for r in group for pc in range(r.pc, r.after)}
    inbound, locations = defaultdict(list), {}
    with (old / 'sites.tsv').open('rb') as f:
        next(f)
        for line in f:
            va, n, _, owner, form, kind, dest, reason = line.split(b'\t')
            if va in interests:
                locations[interests[va]] = 'entry' if owner == va else ('owned' if owner else 'unowned')
            if dest and (e := touched.get(int(dest,16))):
                inbound[e].append('target:' + va.decode())
            if kind not in (b'stop', b'ret', b'switch') and form != b'JMP':
                if e := touched.get(int(va,16)+int(n)):
                    inbound[e].append('continuation:' + va.decode())
    return inbound, locations


def label_status(root, labels, locations, trials):
    table = pinned(root / 'runs/sho-source-labels-913311e/checks/locations38.tsv',
                   '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a')
    status = {int(r[0],16):r[1] for r in (l.split('\t') for l in table.decode().splitlines()[1:])}
    need(status.keys() == labels.keys(), 'label locations')
    need({e for e, s in status.items() if s == 'gap'} == trials, 'trial names')
    for e, s in status.items():
        if s in ('gap','data'):
            need(e not in locations, 'prior gap/data changed')
        else:
            need(locations[e] == s or s == 'unowned' and locations[e] == 'entry', f'old label {e:#x}')
    return Counter(locations.get(e, s) for e, s in status.items())


def merge_lines(old, inserted, key):
    edits = iter(sorted(inserted.items()))
    item = next(edits, None)
    for line in old:
        if item:
            p = key(line)
            while item and item[0] < p:
                yield item[1]
                item = next(edits, None)
            need(not item or item[0] != p, 'old record collision')
        yield line
    while item:
        yield item[1]
        item = next(edits, None)


def merged_table(data, inserted):
    head, *old = data.splitlines(keepends=True)
    return head + b''.join(merge_lines(old, inserted, lambda line:int(line.partition(b'\t')[0],16)))


def sites_projection(old, rows):
    digest = hashlib.sha256()
    with (old / 'sites.tsv').open('rb') as f:
        digest.update(next(f))
        for line in merge_lines(f, {r.pc:r.site() for r in rows}, lambda l:int(l.partition(b'\t')[0],16)):
            digest.update(line)
    return digest.hexdigest()


def functions(old_raw, old_stats, selected, grouped):
    inserts, summaries = {}, {}
    for e, intervals in selected.items():
        group = grouped[e]
        n = sum(r.size for r in group)
        ops = sum(len(r.ops) for r in group)
        stops = sum(r.kind == 'stop' for r in group)
        prefix = f'{e:08x}\tFUN_{e:08x}\t0\tDEFAULT\t{n}\t{inclusive(intervals)}'
        inserts[e] = (prefix + '\n').encode()
        summaries[e] = (prefix + f'\t{len(group)}\t{ops}\t{stops}\n').encode()
    return merged_table(old_raw, inserts), merged_table(old_stats, summaries)


def blocks(rows):
    out = {}
    for r in rows:
        if not out or r.pc != last.after or r.owner != last.owner or r.pc >> 16 != last.pc >> 16 or len(block) == 512:
            block = out[r.pc] = []
        block.append(r)
        last = r
    return out


def symbol(pc, block):
    return ('fn' if pc == block[0].owner else 'part') + f'_{pc:08x}'


def program_projection(old, new_blocks, calls):
    marker = b'static constinit const Block blocks[] = {\n'
    start, rest = old.split(marker)
    prefix = start[:start.index(b'Transfer ')]
    records, rest = rest.split(b'};\nstatic constinit const std::array<CallEdge,',1)
    count, rest = rest.split(b'> edges{{\n')
    edges, suffix = rest.split(b'}};\n',1)
    need(edges.count(b'\n') == int(count), 'old edges')
    new = {pc:f'{{{pc:#x},{b[-1].after:#x},{b[0].owner:#x},&{symbol(pc,b)}}},\n'.encode() for pc,b in new_blocks.items()}
    more = {r.pc:f'{{{r.pc:#x},{r.target:#x},{r.after:#x}}},\n'.encode() for r in calls}
    def meld(raw, items):
        return b''.join(merge_lines(raw.splitlines(keepends=True), items, lambda l:int(l[1:l.index(b',')],16)))
    records = meld(records, new)
    names = re.findall(rb',&([a-z_0-9]+)\},\n', records)
    need(len(names) == records.count(b'\n'), 'block symbols')
    declarations = b''.join(b'Transfer ' + name + b'(Client&,u32);\n' for name in names)
    expected = b''.join([prefix, declarations, marker, records, b'};\nstatic constinit const std::array<CallEdge,',
                         str(int(count) + len(more)).encode(), b'> edges{{\n', meld(edges, more), b'}};\n', suffix])
    return expected, names, int(count) + len(more)


def witness_key(r, image):
    key = (r.form.encode(), r.size, len(r.ops))
    if r.kind == 'branch':
        return key, b''
    return key, bytes(image[r.pc-BASE:r.after-BASE])


def substituted(raw):
    return len(raw) > 4 and int.from_bytes(raw[-4:],'little') not in (0,1,2,4,8,16,32,255,65535,0xffffffff)


def typed_witness(row, prior, old_bytes, new_bytes, args):
    if row.kind == 'branch':
        need(prior[-1][2][0][0] == 'ram', 'branch target record')
        prior[-1][2][0] = ['ram',row.target,4]
    elif old_bytes != new_bytes:
        need(old_bytes[:-4] == new_bytes[:-4], 'literal shape')
        before, after = (int.from_bytes(raw[-4:],'little') for raw in (old_bytes,new_bytes))
        fields = args.split(',')
        field = f'{before:#x}u'
        need(fields.count(field) == 1 and f'{after:#x}u' not in fields, f'ambiguous source literal at {row.pc:#x}: {field} / {fields}')
        fields[fields.index(field)] = f'{after:#x}u'
        args = ','.join(fields)
        bound = False
        for _,_,inputs in prior:
            for node in inputs:
                if node == ['const',before,4]:
                    node[1] = after
                    bound = True
        need(bound, 'missing old typed literal')
    need(prior == row.ops, f'typed witness at {row.pc:#x}')
    return args


def indexed_records(old, pcs):
    path = old.parent / 'export/indexed/sho.text.jsonl.gz'
    with path.open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest() == 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a', 'old listing')
        f.seek(0)
        found = {}
        with gzip.GzipFile(fileobj=f) as stream:
            for line in stream:
                pc = int(line[1:line.index(b',')])
                if pc in pcs:
                    found[pc] = line
                    if len(found) == len(pcs):
                        break
    need(found.keys() == pcs, 'unlisted witness')
    return found


def witnesses(old, image, grouped, eligible):
    wanted = defaultdict(list)
    for e in eligible:
        for r in grouped[e]:
            if r.kind in ('native','branch'):
                wanted[witness_key(r,image)].append(r)
    shapes = {(form,str(n).encode(),str(ops).encode()) for (form,n,ops), raw in wanted}
    variants = {(key,raw[:-4]):None for key,raw in wanted if substituted(raw)}
    sources = defaultdict(list)
    with (old / 'sites.tsv').open('rb') as f:
        for line in f:
            va, n, ops, _, form, kind, _, _ = line.split(b'\t')
            if (form,n,ops) not in shapes or kind not in (b'native',b'branch'):
                continue
            pc, size = int(va,16), int(n)
            raw = bytes(image[pc-BASE:pc-BASE+size]) if kind == b'native' else b''
            key = ((form,size,int(ops)),raw)
            if size > 4:
                variant = (key[0],raw[:-4])
                if variant in variants and variants[variant] is None and substituted(raw):
                    variants[variant] = pc
            matches = wanted.pop(key,None)
            if matches:
                sources[pc & ~65535].append((pc,matches))
                if not wanted:
                    break
    for key,raw in list(wanted):
        if substituted(raw) and (pc := variants.get((key,raw[:-4]))):
            literal = ['const',int.from_bytes(raw[-4:],'little'),4]
            if any(literal in args for _,_,args in wanted[key,raw][0].ops):
                sources[pc & ~65535].append((pc,wanted.pop((key,raw))))
    listing = indexed_records(old, {pc for entries in sources.values() for pc,_ in entries})
    proof = {}
    for band, records in sources.items():
        text = (old / f'bands/{band:08x}.cpp').read_bytes()
        for pc, matches in records:
            r = matches[0]
            marker = f'case {pc:#x}:\n// guest {pc:#x} size={r.size} ops={len(r.ops)} kind={r.kind}\n'.encode()
            start = text.index(marker) + len(marker)
            statement = text[start:text.index(b'\n',start)].decode('ascii')
            op = re.search(r'(op_[A-Za-z0-9_]+_[a-f0-9]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)', statement)
            need(op and op[2] == hex(pc) and op[1].startswith('op_' + r.form.replace('.', '_') + '_'), f'old operation {pc:#x}')
            need((r.kind == 'branch' and not op[3] and statement.startswith('return branch(')) or
                 (r.kind == 'native' and statement == op[0] + ';'), 'operation statement')
            for row in matches:
                _,size,form,prior = json.loads(listing[pc])
                need((size,form) == (row.size,row.form), 'witness metadata')
                if form in ('FLD','FST','FSTP','FLDZ'):
                    for operation in prior:
                        if operation == ['COPY',['register',4268,4],[['const',pc,4]]]:
                            need(f',{pc:#x}u' not in op[3], 'address-dependent FIP source')
                            operation[2][0][1] = row.pc
                args = typed_witness(row,prior,image[pc-BASE:pc-BASE+size],image[row.pc-BASE:row.after-BASE],op[3])
                proof[row.pc] = (pc,op[1],args)
    return proof, [r for group in wanted.values() for r in group]


def expected_case(r, proof):
    head = f'case {r.pc:#x}:\n// guest {r.pc:#x} size={r.size} ops={len(r.ops)} kind={r.kind}\n'
    if r.kind == 'call':
        stmt = f'return call(m,{r.owner:#x},{r.pc:#x},{r.target:#x},{r.after:#x});'
    elif r.kind == 'ret':
        stmt = f'return ret(m,{r.pc:#x},1,0);'
    else:
        need(r.kind in ('native','branch'), 'unexpected insertion')
        _, name, args = proof[r.pc]
        ref = f'{name}(m,{r.pc:#x}{args})'
        stmt = ref + ';' if r.kind == 'native' else f'return branch({r.owner:#x},{r.target:#x},{r.after:#x},{ref});'
    return (head + stmt + '\n').encode()


def expected_block(pc, rows, proof):
    entry = rows[0].owner
    header = (f'// FUN_{entry:08x} (entry {entry:#x})\nTransfer {symbol(pc,rows)}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n').encode()
    tail = b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
    if rows[-1].kind == 'native':
        tail = f'return {{{entry:#x},{rows[-1].after:#x}}};\n'.encode() + tail
    return header + b''.join(expected_case(r,proof) for r in rows) + tail


BLOCK = re.compile(rb'(?m)^(?:// [^\n]* \(entry 0x[0-9a-f]+\)\n)?Transfer (?:fn|part|orphan)_([0-9a-f]{8})\(')
DECL = re.compile(rb'(?m)^(?:bool|void) (op_[A-Za-z0-9_]+)\([^\n]*\);\n')


def band_projection(text, added, proof, declarations):
    old_blocks = list(BLOCK.finditer(text))
    need(old_blocks and text.endswith(b'}\n'), 'band framing')
    head = text[:old_blocks[0].start()]
    prefix = head[:head.index(b'namespace whole {\n') + len(b'namespace whole {\n')]
    decls = {m[1]:m[0] for m in DECL.finditer(head)}
    need(head == prefix + b''.join(decls[k] for k in sorted(decls)), 'old declaration order')
    for group in added.values():
        for r in group:
            if r.pc in proof:
                name = proof[r.pc][1].encode()
                decls[name] = declarations[name]
    digest = hashlib.sha256(prefix)
    for name in sorted(decls):
        digest.update(decls[name])
    inserts = iter(sorted(added))
    current = next(inserts,None)
    view = memoryview(text)
    old_end = old_blocks[0].start()
    for match in old_blocks:
        pc = int(match[1],16)
        while current and current < pc:
            digest.update(view[old_end:match.start()])
            old_end = match.start()
            digest.update(expected_block(current,added[current],proof))
            current = next(inserts,None)
        need(current != pc, 'source block collision')
    digest.update(view[old_end:-2])
    while current:
        digest.update(expected_block(current,added[current],proof))
        current = next(inserts,None)
    digest.update(b'}\n')
    return digest.hexdigest()


def source_projection(old, files, names, added, proof):
    declarations = {}
    for key in files:
        if key.startswith('operations/'):
            for m in re.finditer(rb'(?m)^((?:bool|void) (op_[A-Za-z0-9_]+)\([^\n]*\)) \{\n', (old / key).read_bytes()):
                need(m[2] not in declarations, 'duplicate old kernel')
                declarations[m[2]] = m[1] + b';\n'
    symbols = b'\n'.join([*names,*sorted(declarations)]) + b'\n'
    changed = {'link_symbols.txt':sha(symbols)}
    bands = defaultdict(dict)
    for pc, group in added.items():
        bands[f'bands/{pc & ~65535:08x}.cpp'][pc] = group
    for key, group in bands.items():
        changed[key] = band_projection((old / key).read_bytes(), group, proof, declarations)
    return changed


def postcheck(old, post, catalog, projections, stats, owners_sha):
    current = parse((post / 'generated.json').read_bytes())
    need(current.keys() == catalog.keys() and current['space'] == catalog['space'], 'catalog shape or profile')
    need(current['inputs']['functions'] == owners_sha, 'post owner pin')
    for k,v in catalog['inputs'].items():
        if k not in ('compiler','functions'):
            need(current['inputs'][k] == v, 'changed old input ' + k)
    expected = catalog['files'] | projections
    files = current['files']
    need(files.keys() == expected.keys(), 'catalog membership')
    for name,digest in expected.items():
        if name != 'program.json':
            need(files[name] == digest, 'nonprojected change ' + name)
    verify_catalog(post,files)
    measured = parse((post / 'program.json').read_bytes())
    for key,value in stats.items():
        need(json.dumps(measured[key],sort_keys=True) == json.dumps(value,sort_keys=True), 'program summary ' + key)
    return dict(files=len(files), unchanged=sum(v == catalog['files'][k] for k,v in files.items()),
                catalog_sha=sha((post / 'generated.json').read_bytes()))


def run(args):
    root, old = args.root, args.baseline
    pins = args.baseline_sha, args.baseline_catalog_sha, args.baseline_index_sha
    catalog, old_raw = baseline(root, old, pins)
    image = memoryview(pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    base_program = (old / 'program.cpp').read_bytes()
    eligible, held, grouped, labels = forecast(root, image, old_raw, base_program)
    inbound, locations = old_contacts(old, labels, grouped)
    for e, reasons in inbound.items():
        eligible.pop(e, None)
        held.setdefault(e, []).extend(reasons)
    statuses = label_status(root, labels, locations, eligible.keys() | held.keys())
    proof, missing = witnesses(old, image, grouped, eligible)
    for r in missing:
        eligible.pop(r.owner,None)
        held.setdefault(r.owner, []).append(f'no-source-witness:{r.pc:#x}')
    if args.discover:
        need(not any((args.approved, args.approved_sha, args.post, args.owners, args.owners_sha)), 'discovery only')
        raw = roster(eligible)
        (args.discover / 'proposed.tsv').write_bytes(raw)
        (args.discover / 'holds.tsv').write_text('entry\treasons\n' + ''.join(
            f'{e:#x}\t{";".join(held[e])}\n' for e in sorted(held)), encoding='ascii', newline='\n')
        (args.discover / 'calls.tsv').write_text('entry\tpc\tdestination\tresume\tprojection\towner_held\n' + ''.join(
            f'{e:#x}\t{r.pc:#x}\t{r.target:#x}\t{r.after:#x}\t{r.reason or r.kind}\t{int(e in held)}\n'
            for e in sorted(grouped) for r in grouped[e] if r.form == 'CALL'), encoding='ascii', newline='\n')
    else:
        need(args.approved and args.approved_sha, 'missing roster authority')
        raw = pinned(args.approved, args.approved_sha)
    selected = select(raw, eligible)
    rows = sorted((r for e in selected for r in grouped[e]), key=lambda r:r.pc)
    added = blocks(rows)
    calls = [r for r in rows if r.kind == 'call']
    old_stats = (old / 'functions.tsv').read_bytes()
    owners, functions_tsv = functions(old_raw, old_stats, selected, grouped)
    sites_sha = sites_projection(old, rows)
    gaps, unlisted = shrink(image, (old / 'gaps.tsv').read_bytes(), selected)
    program, names, edge_count = program_projection(base_program, added, calls)
    files = catalog['files']
    projections = {'sites.tsv':sites_sha, 'functions.tsv':sha(functions_tsv), 'gaps.tsv':sha(gaps),
                   'unlisted.bin':sha(unlisted), 'program.cpp':sha(program)}
    projections.update(source_projection(old,files,names,added,proof))
    if not rows:
        need(all(files[k] == v for k,v in projections.items()), 'empty projection')
    changes = Counter(r.kind for r in rows)
    stats = parse((old / 'program.json').read_bytes())
    n_bytes = sum(r.size for r in rows)
    n_ops = sum(len(r.ops) for r in rows)
    need(len(unlisted) == stats['unlisted_bytes'] - n_bytes, 'byte delta')
    need(len(names) == stats['blocks'] + len(added), 'block delta')
    stats.update(functions=stats['functions'] + len(selected), instructions=stats['instructions'] + len(rows),
                 ops=stats['ops'] + n_ops, decoded_bytes=stats['decoded_bytes'] + n_bytes,
                 gaps=gaps.count(b'\n') - 1, unlisted_bytes=len(unlisted), blocks=len(names),
                 kinds=dict(Counter(stats['kinds']) + changes))
    result = dict(mode='discovery' if args.discover else 'pre', baseline_sha=pins, approved_sha=sha(raw),
                  eligible=len(eligible), selected=len(selected), operations=n_ops, bytes=n_bytes, sites=len(rows),
                  kinds=changes, owners_sha=sha(owners), projections=projections, labels_before=statuses,
                  old_incoming={hex(k):v for k,v in inbound.items()},
                  labels_promoted={hex(e):labels[e] for e in selected},
                  ordinary_added=[[hex(r.owner),hex(r.pc),hex(r.target),hex(r.after)] for r in calls],
                  after={k:stats[k] for k in ('functions','instructions','ops','blocks','gaps','unlisted_bytes','kinds')},
                  edges_after=edge_count, activation_authority=False)
    if any((args.post, args.owners, args.owners_sha)):
        need(args.post and args.owners and args.owners_sha, 'partial post arguments')
        need(args.post.resolve() == (root / RUN / 'generated').resolve() and
             args.owners.resolve() == (root / RUN / 'export/functions.tsv').resolve(), 'post paths')
        need(pinned(args.owners, args.owners_sha) == owners, 'owner projection')
        result.update(mode='post', source=postcheck(old, args.post, catalog, projections, stats, args.owners_sha))
    return result


def main():
    ap = ArgumentParser(description=__doc__)
    for key in ('root','baseline','approved','owners','post','discover'):
        ap.add_argument('--' + key, type=Path, required=key in ('root','baseline'))
    for key in ('baseline','baseline-catalog','baseline-index','approved','owners'):
        ap.add_argument('--' + key + '-sha', required=key.startswith('baseline'))
    print(json.dumps(run(ap.parse_args()), indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
