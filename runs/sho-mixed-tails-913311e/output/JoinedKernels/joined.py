"""Join fixed W42 statement and helper witnesses to detached mixed typed records.
Only literal records, static source text and coordinates. No generator imports or execution.
"""
import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass
import gzip
from hashlib import sha256
from itertools import groupby
import json
from pathlib import Path
import re


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OFFSETS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
ROSTER = '35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
PREVIOUS = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
TRIALS = ['91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
          '035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3',
          'ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4',
          'bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500']


def require(test, context):
    if not test:
        raise ValueError(context)


def digest(raw):
    return sha256(raw).hexdigest()


def signed(path, pin):
    data = path.read_bytes()
    require(digest(data) == pin, str(path))
    return data


def compact(obj):
    return json.dumps(obj, separators=(',', ':'))


@dataclass(frozen=True)
class Record:
    entry: int
    end: int
    source: str
    origin: str
    raw: bytes
    tape: bytes
    pc: int
    size: int
    form: str
    ops: list

    @property
    def target(self):
        tag, _, args = self.ops[-1]
        if tag in ('BRANCH', 'CBRANCH', 'CALL') and args[0][0] == 'ram':
            return args[0][1]

    @property
    def template(self):
        return self.form not in ('CALL', 'RET') and self.ops[-1][0] != 'BRANCHIND'

    @property
    def serialized(self):
        return compact([self.size, self.form, self.ops])[1:].encode()


class Baseline:
    def __init__(self, args):
        require((args.baseline_sha, args.baseline_catalog_sha, args.baseline_index_sha, args.roster_sha) ==
                (SITES, CATALOG, INDEX, ROSTER), 'wrong predecessor or roster')
        self.base = args.baseline
        export = self.base.parent / 'export'
        idx = json.loads(signed(self.base.parent / 'INDEX.json', INDEX))
        catalog = json.loads(signed(self.base / 'generated.json', CATALOG))
        self.files = catalog['files']
        require(idx['live_clearance'] is False and idx['observed_gameplay'] is False and
                idx['integrity']['generated/generated.json'] == CATALOG and
                idx['integrity']['generated/sites.tsv'] == self.files['sites.tsv'] == SITES and
                idx['input_sha256'] == catalog['inputs']['client'] == IMAGE and
                catalog['inputs']['functions'] == OWNERS and catalog['inputs']['listing'] == LISTING,
                'predecessor binding')
        self.sites = self.member('sites.tsv')
        previous = args.root / 'runs/sho-detached-methods-913311e/sources'
        receipt = json.loads(signed(previous / 'manifest.json', PREVIOUS))
        require(receipt['predecessor_index'] == INDEX and receipt['owners'] == OWNERS and
                receipt['runtime_authority'] is False and receipt['linked'] is False,
                'previous inspection authority')
        self.previous = signed(previous / 'review.cpp', receipt['files']['review.cpp'])
        old_sites = signed(previous / 'sites.tsv', receipt['files']['sites.tsv'])
        self.old = {int(s.split(b'\t', 1)[0], 16):s for s in old_sites.splitlines(keepends=True)[1:]}
        self.image = signed(args.root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
        self.spans = []
        for line in signed(args.roster, ROSTER).decode('ascii').splitlines()[1:]:
            entry, extent = line.split('\t')
            lo, hi = (int(x, 16) for x in extent.split('-'))
            require(int(entry, 16) == lo <= hi and (not self.spans or self.spans[-1][1] <= lo), 'bad scope')
            self.spans.append((lo, hi + 1))
        self.entries = {}
        for line in signed(export / 'functions.tsv', OWNERS).splitlines()[1:]:
            addr, _, thunk, _, _, ranges = line.split(b'\t')
            self.entries[int(addr, 16)] = thunk == b'1'
            for span in ranges.split(b';'):
                start, last = (int(x, 16) for x in span.split(b'-'))
                require(not any(a <= last and start < b for a, b in self.spans), 'current owner intersects review')
        ix = export / 'indexed'
        self.zip = signed(ix / 'sho.text.jsonl.gz', LISTING)
        self.tape = signed(ix / 'sho.text.jsonl.gz.widths', WIDTHS)
        self.offsets = {}
        for line in signed(ix / 'sho.text.jsonl.gz.tsv', OFFSETS).splitlines()[1:]:
            band, off, count, _, _, _, _, wo, wn = map(lambda x: int(x, 0), line.split())
            self.offsets[band] = off, count, wo, wn

    def member(self, path):
        return signed(self.base / path, self.files[path])

    def band(self, va):
        return self.member(f'bands/{va & ~65535:08x}.cpp')

    def lines(self, band):
        start, length, pos, width = self.offsets[band]
        limit = pos + width
        for raw in gzip.decompress(self.zip[start:start + length]).splitlines():
            step = raw.count(b'["space","ram",0]')
            yield raw, self.tape[pos:pos + step]
            pos += step
        require(pos == limit, 'selector boundary')

    def rows(self, root):
        selected = {}
        def insert(row, tape, source, origin='', literal=None):
            pc, size, _, ops = row
            span = next(((a, b) for a, b in self.spans if a <= pc < b), None)
            if span is None:
                require(source in ('w42-trial', 'w42-listed'), 'new packet outside inspection')
                return
            raw = self.image[pc - 0x400000:pc - 0x400000 + size]
            require((literal is None or literal == raw.hex()) and len(raw) == size, f'PE slice {pc:#x}')
            require(pc not in selected and len(tape) == sum(k in ('LOAD', 'STORE') for k, _, _ in ops),
                    f'non-unique or invalid tape {pc:#x}')
            selected[pc] = Record(*span, source, origin, raw, tape, *row)
        for band in sorted({a & ~65535 for a, _ in self.spans}):
            for line, tape in self.lines(band):
                pc = int(line[1:line.index(b',')])
                if any(a <= pc < b for a, b in self.spans):
                    insert(json.loads(line), tape, 'w42-listed')
        for i, label in enumerate(('w42-trial', 'w46-trial', 'w46-second', 'w46-last')):
            path = (root if i else self.base.parent) / label.split('-')[1]
            data = json.loads(signed(path / 'index.json', TRIALS[i]))
            require(data['authorized'] is False and data['rollback_verified'] is True and data['image'] == IMAGE,
                    'trial boundary')
            records = signed(path / 'packets.jsonl', data['packets']).splitlines()
            require(len(records) == data['rows'], 'trial count')
            for origin, row, widths, literal in map(json.loads, records):
                insert(row, bytes.fromhex(widths), label, hex(origin), literal)
        rows = []
        for start, end in self.spans:
            pc = start
            while pc < end:
                row = selected.pop(pc)
                require(0 < row.size <= end - pc, 'scope straddle')
                rows.append(row)
                pc += row.size
        require(not selected, 'overlapping record')
        return rows


# Unify the *whole* typed record minus PC. Literal offsets may change; every
# repeated literal must keep its equivalence class. Widths and spaces stay fixed.
LITERAL = re.compile(rb'\["(?:const|ram)",(\d+),')
GPR = re.compile(rb'\["register",(\d+),(\d+)\]')
REG_READ = re.compile(rb's\.reg\((\d+),(\d+)\)')


def pattern(raw, tape):
    slots = {}
    def repl(m):
        value = int(m[1])
        slot = slots.setdefault(value, len(slots))
        return m[0][:m.start(1)-m.start()] + str(slot).encode() + b','
    body = LITERAL.sub(repl, raw)
    form = raw.split(b',', 2)[1]
    # All-ones OR and zero AND have special register templates. SBB is
    # a dedicated carry helper; do not abstract any of its constants.
    special = tuple(slots) if form in (b'"OR"', b'"SBB"') else ()
    if form == b'"AND"':
        special = tuple(v == 0 for v in slots)
    return (body, tape, special), tuple(slots)


def cmp_swap(raw):
    # Only a pure register compare; no memory, flags, temporaries, widths or
    # repeated-use positions can move. Restrict to two distinct aligned GPRs.
    if b',"CMP",' not in raw or b'"ram"' in raw:
        return None
    fields = sorted({(int(m[1]), int(m[2])) for m in GPR.finditer(raw) if int(m[1]) < 32})
    if len(fields) != 2 or fields[0][1] != fields[1][1] or any(a % 4 for a, _ in fields):
        return None
    (a, w), (b, _) = fields
    flip = {a: b, b: a}
    def sub(m):
        offset = int(m[1])
        return f'["register",{flip[offset]},{w}]'.encode() if offset in flip else m[0]
    return GPR.sub(sub, raw), flip, w


def prefix(raw):
    first = raw.find(b'["const",')
    other = raw.find(b'["ram",')
    if first < 0:
        first = len(raw)
    if other < 0:
        other = len(raw)
    return raw[:min(first, other)]


def marker(pc, size, ops, kind):
    return f'case {pc:#x}:\n// guest {pc:#x} size={size} ops={len(ops)} kind={kind}\n'.encode()


def case_line(source, pc, size, ops, kind):
    key = marker(pc, size, ops, kind)
    off = source.find(key)
    if off >= 0:
        start = off + len(key)
        return source[start:source.index(b'\n', start)]


def witness_call(source, raw, literals):
    pc, size, form, ops = json.loads(raw)
    branch = ops[-1][0] in ('BRANCH', 'CBRANCH')
    line = case_line(source, pc, size, ops, 'branch' if branch else 'native')
    if not line:
        return None
    match = re.search(rb'(op_\w+_[a-f0-9]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u)*)\)\)?;', line)
    if not match or not match[1].startswith(f'op_{form}_'.encode()):
        return None
    require(int(match[2], 16) == pc, 'witness PC')
    actual = tuple(int(arg[:-1], 16) for arg in match[3].split(b',')[1:])
    # Specialized predecessor sites (e.g. TLS index loads) can have the same
    # typed record family but do not pass every literal as a call argument.
    expected = () if branch or form == 'SBB' else literals
    if actual != expected:
        return None
    return pc, match[1], len(actual)


def witnesses(base, rows):
    wanted = {}
    swaps = {}
    for row in rows:
        if not row.template:
            continue
        raw = row.serialized
        key = pattern(raw, row.tape)[0]
        wanted.setdefault(key, row)
        other = cmp_swap(raw)
        if other:
            swapped, flip, width = other
            swaps[key] = pattern(swapped, row.tape)[0], flip, width
    found = {}
    pending = set(wanted) | {a for a, _, _ in swaps.values()}
    for band in base.offsets:
        if wanted.keys() <= found.keys():
            break
        prefixes = {prefix(k[0]) for k in pending}
        source = None
        for line, tape in base.lines(band):
            raw = line[line.index(b',') + 1:]
            if prefix(raw) not in prefixes:
                continue
            key, values = pattern(raw, tape)
            if key not in pending:
                continue
            if source is None:
                source = base.band(band)
            witness = witness_call(source, line, values)
            if witness:
                found[key] = witness
                pending.remove(key)
    resolved = {}
    for key, row in wanted.items():
        if key in found:
            resolved[key] = (*found[key], None)
        else:
            require(key in swaps and swaps[key][0] in found, f'no W42 template {row.pc:#x}')
            other, flip, width = swaps[key]
            resolved[key] = (*found[other], (flip, width))
    return resolved


DEF = re.compile(rb'^(?:void|bool) (op_\w+_[a-f0-9]{16})\(Client& m,u32 pc(?:,Word p\d+)*\) \{\n.*?^\}\n', re.M | re.S)


def kernel(definition, row, name, arity, swap):
    head, body = definition.split(b' {\n', 1)
    result = 'bool' if row.form.startswith('J') else 'void'
    params = ''.join(f',Word p{i}' for i in range(arity))
    require(head == f'{result} {name.decode()}(Client& m,u32 pc{params})'.encode(), 'helper signature')
    setup = f'    Step s(m,pc,{row.size});\n    '.encode()
    require(body.startswith(setup) and body.endswith(b'\n}\n'), 'helper step')
    text = body[len(setup):-3]
    def symbol(value):
        suffix = digest(f'{row.size}:Step:'.encode() + value)[:16]
        return f'op_{row.form}_{suffix}'.encode()
    require(symbol(text) == name, 'helper body hash')
    if swap:
        flip, width = swap
        observed = {(int(m[1]), int(m[2])) for m in REG_READ.finditer(text)}
        require(row.form == 'CMP' and observed == {(x, width) for x in flip} and
                not any(op in text for op in (b's.put', b's.store', b's.load')), 'unsafe register interchange')
        text = REG_READ.sub(lambda m: f's.reg({flip[int(m[1])]},{width})'.encode(), text)
        new = symbol(text)
        head = head.replace(name, new)
        name = new
    return name, head, head + b' {\n' + setup + text + b'\n}\n'


def templates(base, rows):
    links = witnesses(base, rows)
    needed = {name for pc, name, arity, swap in links.values()}
    definitions = {}
    headers = {}
    for key in sorted({name[-16:-15] for name in needed}):
        source = base.member(f'operations/{key.decode()}.cpp')
        headers[key] = source[:source.index(b'namespace whole {\n') + len(b'namespace whole {\n')]
        for match in DEF.finditer(source):
            if match[1] in needed:
                require(match[1] not in definitions, 'duplicate signed kernel')
                definitions[match[1]] = match[0]
    require(definitions.keys() == needed and len(set(headers.values())) == 1, 'signed operation closure')
    calls, helpers, evidence = {}, {}, {}
    for row in rows:
        if not row.template:
            continue
        key, values = pattern(row.serialized, row.tape)
        witness, name, arity, swap = links[key]
        sym, head, body = kernel(definitions[name], row, name, arity, swap)
        require(helpers.setdefault(sym, (head, body)) == (head, body), 'ambiguous helper')
        if sym != name:
            require(sym not in definitions, 'register interchange duplicated an exact witness')
        args = ''.join(f',{v:#x}u' for v in values[:arity])
        calls[row.pc] = sym, sym + f'(m,{row.pc:#x}{args})'.encode()
        if sym.decode() not in evidence:
            offset = witness - 0x400000
            evidence[sym.decode()] = dict(source=name.decode(), witness=hex(witness),
                witness_bytes=base.image[offset:offset+row.size].hex(), selectors=row.tape.hex(),
                gpr_swap=sorted(swap[0]) if swap else [], signature=digest(body), sites=[])
        evidence[sym.decode()]['sites'].append(hex(row.pc))
    return helpers, calls, next(iter(headers.values())), evidence


def reason(base, row):
    if row.ops[-1][0] == 'BRANCHIND':
        require(row.form == 'JMP' and row.raw[:2] == b'\xff\x24', 'unexpected indirect transfer')
        return 'indirect-or-local-branch'
    if row.form != 'CALL':
        return ''
    if row.target is not None:
        require(row.raw[:1] == b'\xe8' and row.size == 5, 'direct-call envelope')
        if row.target not in base.entries:
            return 'call-unresolved-entry'
        return 'call-thunk' if base.entries[row.target] else 'call-unowned-resume'
    require(row.ops[-1][0] == 'CALLIND', 'unexpected CALL tag')
    slot = row.ops[0][2][0]
    if slot[0] != 'ram':
        require(slot[0] == 'register', 'unknown indirect form')
        return 'not-near-direct-call'
    # Match the same import slot and complete typed record in a sealed W42 stop,
    # abstracting only the PC-relative continuation literal.
    require(row.raw == b'\xff\x15' + slot[1].to_bytes(4, 'little'), 'import slot')
    for m in re.finditer(rb'^(0x[0-9a-f]+)\t6\t\d+\t[^\t]*\tCALL\tstop\t\t(import:[^\n]+)$', base.sites, re.M):
        pc = int(m[1], 16)
        if base.image[pc - 0x400000:pc - 0x400000 + row.size] != row.raw:
            continue
        witness = compact(row.ops).replace(f'["const",{row.pc+row.size},4]', f'["const",{pc+row.size},4]')
        line = case_line(base.band(pc), pc, row.size, row.ops, 'stop')
        if line == b'return stop(' + m[1] + b',"CALL","' + m[2] + b'"); // ' + witness.encode():
            return m[2].decode()
    raise ValueError('missing signed import stop')


def statement(base, row, calls):
    why = reason(base, row)
    if why:
        text = f'return stop({row.pc:#x},"{row.form}","{why}"); // {compact(row.ops)}'
        return 'stop', text.encode(), why
    if row.form == 'RET':
        require(row.raw == b'\xc3' and row.ops[-1][0] == 'RETURN', 'unexpected return')
        return 'ret', f'return ret(m,{row.pc:#x},{row.size},0);'.encode(), ''
    _, invoke = calls[row.pc]
    if row.target is None:
        return 'native', invoke + b';', ''
    require(row.ops[-1][0] in ('BRANCH', 'CBRANCH') and row.entry <= row.target < row.end,
            'branch outside inspection scope')
    return 'branch', f'return branch(0x0,{row.target:#x},{row.pc+row.size:#x},'.encode() + invoke + b');', ''


def project(base, rows):
    helpers, calls, op_header, evidence = templates(base, rows)
    cpp = bytearray()
    sites = bytearray(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n')
    locations = bytearray(b'entry\tend\tpc\tline\n')
    provenance = bytearray(b'pc\tentry\tsource\torigin\tbytes\twidths\n')
    kinds, stops, previous = Counter(), Counter(), Counter()
    pcs = {row.pc for row in rows}
    site_cursor = 0
    line = 1
    def append(data):
        nonlocal line
        line += data.count(b'\n')
        cpp.extend(data)
    for band, chunk in groupby(rows, lambda r: r.pc & ~65535):
        group = list(chunk)
        original = base.band(band)
        append(original[:original.index(b'namespace whole {\n') + len(b'namespace whole {\n')])
        for sym in sorted({calls[r.pc][0] for r in group if r.template}):
            append(helpers[sym][0] + b';\n')
        for entry, scope in groupby(group, lambda r: r.entry):
            append(f'Transfer orphan_{entry:08x}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'.encode())
            for row in scope:
                kind, text, why = statement(base, row, calls)
                kinds[kind] += 1
                if why:
                    stops[why] += 1
                if kind == 'branch':
                    require(row.target in pcs, 'branch to non-case')
                target = '' if row.target is None else hex(row.target)
                site = f'{row.pc:#x}\t{row.size}\t{len(row.ops)}\t\t{row.form}\t{kind}\t{target}\t{why}\n'.encode()
                if row.source == 'w42-listed':
                    site_cursor = base.sites.find(b'\n' + site, site_cursor)
                    require(site_cursor >= 0 and case_line(original, row.pc, row.size, row.ops, kind) == text,
                            f'listed source mismatch {row.pc:#x}')
                if row.pc in base.old:
                    require(site == base.old[row.pc] and case_line(base.previous, row.pc, row.size, row.ops, kind) == text,
                            f'prior detached statement mismatch {row.pc:#x}')
                    previous[hex(entry)] += 1
                sites.extend(site)
                locations.extend(f'{entry:#x}\t{row.end:#x}\t{row.pc:#x}\t{line}\n'.encode())
                provenance.extend(f'{row.pc:#x}\t{entry:#x}\t{row.source}\t{row.origin}\t{row.raw.hex()}\t{row.tape.hex()}\n'.encode())
                append(marker(row.pc, row.size, row.ops, kind) + text + b'\n')
            require(row.pc + row.size == row.end and kind != 'native', 'open scope end')
            append(b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n')
        append(b'}\n')
    for key in sorted({name[-16] for name in helpers}):
        append(op_header)
        for name in sorted(name for name in helpers if name[-16] == key):
            append(helpers[name][1])
        append(b'}\n')
    files = {'review.cpp':cpp, 'sites.tsv':sites, 'locations.tsv':locations, 'provenance.tsv':provenance}
    report = dict(schema=1, scope='detached-mixed-only', runtime_authority=False, linked=False,
                  predecessor_index=INDEX, roster=ROSTER, owners=OWNERS, trials=TRIALS,
                  entries=len(base.spans), rows=len(rows), kinds=kinds, stops=stops, kernels=len(helpers),
                  files={k:digest(data) for k, data in files.items()})
    return report, evidence, previous, line - 1


def check_payload(expect, files, manifest):
    require(set(files) == set(expect['files']) | {'tables.tsv'}, 'payload set')
    for key, pin in expect['files'].items():
        require(digest(files[key]) == pin, f'{key} projection')
    # Tables are only references; the table pair verifies their separate derivation.
    full = dict(expect, files={**expect['files'], 'tables.tsv':digest(files['tables.tsv'])})
    require(manifest == (json.dumps(full, indent=2, sort_keys=True) + '\n').encode('ascii'), 'manifest projection')


def controls():
    # Entirely invented textual fixtures, independent of the guest image or source.
    samples = {'review.cpp': b'namespace specimen {\nint scope_a;\n}\n',
               'sites.tsv': b'pc\towner\nfirst\t\n', 'locations.tsv': b'pc\tline\nfirst\t2\n',
               'provenance.tsv': b'pc\ttape\nfirst\tthin\n', 'tables.tsv': b'ref\nnone\n'}
    def manifest(files, linked=False):
        obj = dict(linked=linked, files={k:digest(v) for k, v in files.items()})
        return (json.dumps(obj, sort_keys=True, indent=2) + '\n').encode()
    expect = dict(linked=False, files={k:digest(v) for k,v in samples.items() if k != 'tables.tsv'})
    check_payload(expect, samples, manifest(samples))
    rejected = []
    for label, key, old, new in [('scope', 'review.cpp', b'scope_a', b'scope_b'),
                                 ('extra registration', 'review.cpp', b'}', b'int registration;\n}'),
                                 ('owner', 'sites.tsv', b'first\t', b'first\tactive'),
                                 ('line', 'locations.tsv', b'2', b'3'),
                                 ('tape', 'provenance.tsv', b'thin', b'wide'),
                                 ('authority', 'tables.tsv', b'none', b'none')]:
        altered = {**samples, key:samples[key].replace(old, new)}
        try:
            check_payload(expect, altered, manifest(altered, label == 'authority'))
        except ValueError:
            rejected.append(label)
        else:
            raise ValueError(label + ' escaped')
    example = b'3,"TOKEN",[["PAIR",["unique",9,2],[["const",8,2],["const",8,2]]]]]'
    key, args = pattern(example, b'')
    require(pattern(example.replace(b'8', b'7'), b'') == (key, (7,)) and args == (8,), 'slot bijection')
    for label, value, tape in [('alias', example.replace(b'8', b'7', 1), b''),
                               ('width', example.replace(b',2]', b',1]', 1), b''),
                               ('selector', example, b'\x02'),
                               ('operand space', example.replace(b'const', b'ram'), b'')]:
        require(pattern(value, tape)[0] != key, label)
        rejected.append(label)
    # A fictitious two-field record and an inert textual template. Only exact
    # signature, Step size, body digest and ordered literal witnesses are valid.
    fixture = Record(17, 20, 'sample', '', b'abc', b'', 17, 3, 'TOKEN',
                     [['PAIR', ['unique', 9, 2], [['const', 8, 2], ['const', 4, 2]]]])
    token = b'op_TOKEN_' + digest(b'3:Step:sample(p0,p1);')[:16].encode()
    declaration = b'void ' + token + b'(Client& m,u32 pc,Word p0,Word p1)'
    body = declaration + b' {\n    Step s(m,pc,3);\n    sample(p0,p1);\n}\n'
    require(kernel(body, fixture, token, 2, None) == (token, declaration, body), 'fixture definition')
    for label, old, new in [('parameter order', b'p0,p1', b'p1,p0'),
                            ('step width', b'pc,3', b'pc,4'),
                            ('result type', b'void', b'bool'),
                            ('extra helper action', b'sample(', b'added(); sample(')]:
        try:
            kernel(body.replace(old, new), fixture, token, 2, None)
        except ValueError:
            rejected.append(label)
        else:
            raise ValueError(label + ' escaped')
    record = compact([fixture.pc, fixture.size, fixture.form, fixture.ops]).encode()
    source = marker(fixture.pc, fixture.size, fixture.ops, 'native') + token + b'(m,0x11,0x8u,0x4u);\n'
    require(witness_call(source, record, (8, 4)) == (17, token, 2), 'fixture call')
    for label, replacement in [('literal order', b',0x4u,0x8u'), ('missing literals', b''),
                               ('spurious literal', b',0x8u,0x4u,0x6u')]:
        require(witness_call(source.replace(b',0x8u,0x4u', replacement), record, (8, 4)) is None, label)
        rejected.append(label)
    return rejected


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for flag in ('root', 'baseline', 'roster', 'post'):
        parser.add_argument('--' + flag, type=Path, required=flag != 'post')
    for flag in ('baseline-sha', 'baseline-catalog-sha', 'baseline-index-sha', 'roster-sha'):
        parser.add_argument('--' + flag, required=True)
    args = parser.parse_args()
    rejected = controls()
    base = Baseline(args)
    rows = base.rows(args.roster.parent)
    report, evidence, previous, lines = project(base, rows)
    if args.post:
        require({p.name for p in args.post.iterdir()} == set(report['files']) | {'manifest.json', 'tables.tsv'},
                'extra source artifact')
        check_payload(report, {name:(args.post / name).read_bytes() for name in (*report['files'], 'tables.tsv')},
                      (args.post / 'manifest.json').read_bytes())
    result = dict(phase='post' if args.post else 'pre', projection=report, rejected=rejected,
                  source_counts=Counter(r.source for r in rows), ops=sum(len(r.ops) for r in rows),
                  bytes=sum(r.size for r in rows), selectors=sum(len(r.tape) for r in rows),
                  previous_detached=previous, source_lines=lines, templates=evidence)
    print(json.dumps(result, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
