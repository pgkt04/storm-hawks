"""Static detached transfer ledger. Read records and literal image fields only."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from collections import Counter, defaultdict
from dataclasses import dataclass
from itertools import groupby
from pathlib import Path


INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
ROSTER = '35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
MACHINE = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
PREVIOUS = {
    'detached-methods': '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c',
    'motion-helpers': '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e',
}
TRIALS = [
    '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
    '035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3',
    'ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4',
    'bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500',
]
FILES = {'review.cpp', 'sites.tsv', 'locations.tsv', 'tables.tsv', 'provenance.tsv'}
SITE_HEADER = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
FLOW = {'BRANCH', 'CBRANCH', 'BRANCHIND', 'CALL', 'CALLIND', 'RETURN'}
CC = {'JC': 2, 'JNC': 3, 'JZ': 4, 'JNZ': 5, 'JA': 7, 'JL': 12, 'JGE': 13, 'JLE': 14, 'JG': 15}


class Reject(ValueError):
    pass


def require(test, why):
    if not test:
        raise Reject(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def sealed(path, sha):
    data = path.read_bytes()
    require(digest(data) == sha, f'unsealed {path}')
    return data


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def integer(b):
    return int.from_bytes(b, 'little')


def run(root, name):
    return root / 'runs' / f'sho-{name}-913311e'


class Image:
    def __init__(self, data):
        self.data = data
        header = integer(data[60:64])
        opt = header + 24
        self.base = integer(data[opt+28:opt+32])
        section = opt + integer(data[header+20:header+22])
        self.parts = [struct.unpack_from('<III', data, section + i*40 + 12)
                      for i in range(integer(data[header+6:header+8]))]
        self.imports = {}
        desc = integer(data[opt+104:opt+108]) + self.base
        while True:
            lookup, _, _, name, slot = struct.unpack('<5I', self.get(desc, 20))
            if not name:
                break
            dll = self.string(name)
            table = (lookup or slot) + self.base
            while (item := integer(self.get(table, 4))):
                if item < 2**31:
                    self.imports[self.base + slot] = dll + '!' + self.string(item+2)
                table += 4
                slot += 4
            desc += 20

    def get(self, va, n):
        rva = va - self.base
        for start, length, offset in self.parts:
            if start <= rva and rva+n <= start+length:
                i = offset + rva-start
                return self.data[i:i+n]
        raise Reject('not file backed')

    def string(self, rva):
        return self.get(self.base + rva, 256).split(b'\0', 1)[0].decode('ascii')


@dataclass(frozen=True)
class Record:
    pc: int
    n: int
    m: str
    ops: list
    raw: bytes
    source: str
    origin: int | None
    tape: bytes

    @property
    def end(self):
        return self.pc + self.n


@dataclass(frozen=True)
class Site:
    row: Record
    kind: str
    target: int | None = None
    reason: str = ''

    def line(self):
        r = self.row
        dst = '' if self.target is None else hex(self.target)
        return f'{r.pc:#x}\t{r.n}\t{len(r.ops)}\t\t{r.m}\t{self.kind}\t{dst}\t{self.reason}\n'


def local(scope, pc, target):
    require(target in scope and scope[pc] == scope[target], f'nonlocal or split landing {pc:#x}')


def relative(r, dst):
    if r.m == 'CALL':
        head = b'\xe8'
    elif r.m == 'JMP':
        head = b'\xeb' if r.n == 2 else b'\xe9'
    else:
        require(r.m in CC, 'unknown condition')
        head = bytes([0x70 + CC[r.m]]) if r.n == 2 else bytes([15, 0x80 + CC[r.m]])
    require(r.raw.startswith(head) and r.n == len(r.raw) == len(head) + (1 if r.n == 2 else 4)
            and dst-r.end == int.from_bytes(r.raw[len(head):], 'little', signed=True), 'literal displacement')


def project(r, scope, owners, imports):
    tags = [o[0] for o in r.ops if o[0] in FLOW]
    if not tags:
        require(not r.m.startswith('J') and r.m not in ('RET', 'CALL'), 'missing transfer')
        local(scope, r.pc, r.end)
        return Site(r, 'native')
    op, out, args = r.ops[-1]
    require(tags == [op] and out is None, 'nonterminal or multiple transfers')
    if op == 'RETURN':
        require(r.m == 'RET' and r.raw == b'\xc3', 'unsupported return')
        return Site(r, 'ret')
    if op == 'BRANCHIND':
        require(r.m == 'JMP' and r.raw.startswith(b'\xff\x24') and r.n == 7, 'unexpected indirect branch')
        return Site(r, 'stop', reason='indirect-or-local-branch')
    if op in ('CALL','CALLIND'):
        require(len(r.ops) >= 2 and r.ops[-2] == ['STORE',None,[['space','ram',0],['register',16,4],['const',r.end,4]]],
                'diagnostic return literal')
    if op == 'CALLIND':
        copy, tmp, inputs = r.ops[0]
        require(r.m == 'CALL' and copy == 'COPY' and [tmp] == args and len(inputs) == 1, 'indirect operand')
        space, offset, width = inputs[0]
        if space == 'ram':
            require(width == 4 and offset in imports and r.raw == b'\xff\x15' + struct.pack('<I', offset), 'import slot')
            reason = 'import:' + imports[offset]
        else:
            require(space == 'register' and width == 4 and offset in range(0, 32, 4)
                    and r.raw == bytes((255, 208 + offset//4)), 'register reference')
            reason = 'not-near-direct-call'
        return Site(r, 'stop', reason=reason)
    space, target, width = args[0]
    require(space == 'ram' and width == 4 and len(args) == 1 + (op == 'CBRANCH'), 'direct operand')
    relative(r, target)
    if op == 'CALL':
        require(r.m == 'CALL', 'not a CALL')
        if target not in owners:
            reason = 'call-unresolved-entry'
        else:
            reason = 'call-thunk' if owners[target] else 'call-unowned-resume'
        return Site(r, 'stop', target, reason)
    require((op == 'BRANCH' and r.m == 'JMP') or (op == 'CBRANCH' and r.m in CC), 'branch kind')
    local(scope, r.pc, target)
    if op == 'CBRANCH':
        local(scope, r.pc, r.end)
    return Site(r, 'branch', target)


def dispatch(data, symbols, expected_count, cells):
    pattern = rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},$'
    found = []
    count = 0
    names = set(symbols.splitlines())
    entries = set(cells.values())
    for m in re.finditer(pattern, data, re.M):
        count += 1
        a, b, owner = (int(m[i], 16) for i in (1,2,3))
        if a not in cells and b-1 not in cells and not any(a < e < b for e in entries):
            continue
        require(owner == 0 and m[4] == f'orphan_{a:08x}'.encode() and m[4] in names, 'new owner or orphan identity')
        require(a in cells and b-1 in cells and cells[a] == cells[b-1], 'orphan straddle')
        found.append((a,b))
    require(count == expected_count, 'dispatch inventory')
    return found


def inventory(data, cells):
    stream = io.BytesIO(data)
    require(stream.readline() == SITE_HEADER.encode(), 'site columns')
    selected, incoming = {}, {}
    for line in stream:
        fields = line.split(b'\t')
        pc = int(fields[0], 16)
        if pc in cells:
            require(pc not in selected and fields[3] == b'', 'owned or repeated row')
            selected[pc] = line
        elif fields[6] and int(fields[6], 16) in cells:
            incoming[pc] = line.decode().rstrip('\n').split('\t')
    return selected, incoming


def registration(base, root, cells):
    idx = json.loads(sealed(base.parent/'INDEX.json', INDEX))
    cat = json.loads(sealed(base/'generated.json', CATALOG))
    require(idx['input_sha256'] == IMAGE and idx['live_clearance'] is False and idx['observed_gameplay'] is False
            and idx['integrity']['generated/generated.json'] == CATALOG and idx['integrity']['generated/sites.tsv'] == SITES
            and cat['files']['sites.tsv'] == SITES and cat['inputs']['listing'] == LISTING, 'baseline identity')
    original = sealed(base.parent/'export/functions.tsv', OWNERS)
    entries = set(cells.values())
    owners = {}
    for item in rows(original):
        va = int(item['entry_va'], 16)
        owners[va] = int(item['thunk'])
        for part in item['inclusive_ranges'].split(';'):
            lo, hi = [int(x, 16) for x in part.split('-')]
            require(not (lo in cells or hi in cells or any(lo < e < hi for e in entries)), 'body ownership')
    machine = run(root, 'machine-fields')/'generated'
    result = []
    for directory, catalog in [(base, cat), (machine, json.loads(sealed(machine/'generated.json', MACHINE)))]:
        files = catalog['files']
        require(catalog['inputs']['functions'] == OWNERS and catalog['inputs']['client'] == IMAGE, 'owner seal')
        def payload(name):
            return sealed(directory/name, files[name])
        for name in ('program.cpp', 'services.tsv', 'switches.tsv', 'sources.cmake', 'gaps.tsv'):
            require(files[name] == cat['files'][name], 'registration delta')
        require(b'review.cpp' not in payload('sources.cmake'), 'build input')
        for row in rows(payload('services.tsv')):
            require(int(row['va'],16) not in cells, 'service grant')
        for row in rows(payload('switches.tsv')):
            fields = [row[k] for k in ('pc', 'owner', 'cmp', 'ja', 'default', 'table')] + row['targets'].split(',')
            require(not any(int(x,16) in cells for x in fields), 'switch grant')
        program = json.loads(payload('program.json'))
        require(program['functions'] == len(owners) and int(program['entry'],16) not in cells, 'entry registration')
        for orig, gen in zip(io.BytesIO(original), io.BytesIO(payload('functions.tsv')), strict=True):
            require(gen.startswith(orig.rstrip(b'\r\n')+b'\t'), 'owner metadata delta')
        ranges = dispatch(payload('program.cpp'), payload('link_symbols.txt'), program['blocks'], cells)
        selected, incoming = inventory(payload('sites.tsv'), cells)
        result.append((ranges, selected, incoming))
    require(result[0] == result[1], 'machine projection changed')
    gaps = set()
    for row in rows(sealed(base/'gaps.tsv', cat['files']['gaps.tsv'])):
        a,b = int(row['start'],16),int(row['end_exclusive'],16)
        if a in cells or b-1 in cells or any(a < e < b for e in entries):
            gaps.update(v for v in range(a,b) if v in cells)
    ranges, selected, incoming = result[0]
    listed = {v for a,b in ranges for v in range(a,b)}
    require(not gaps.intersection(listed) and gaps.union(listed) == cells.keys(), 'gaps and existing blocks')
    return owners, ranges, selected, incoming, gaps


def indexed(parent, wanted, image):
    directory = parent/'export/indexed'
    listing = sealed(directory/'sho.text.jsonl.gz', LISTING)
    widths = sealed(directory/'sho.text.jsonl.gz.widths', WIDTHS)
    bands = {v >> 16 for v in wanted}
    result = {}
    for info in rows(sealed(directory/'sho.text.jsonl.gz.tsv', BANDS)):
        if int(info['band_va'], 16) >> 16 not in bands:
            continue
        start, n, cursor, count = [int(info[k]) for k in ('file_offset','compressed_bytes','widths_offset','widths_bytes')]
        limit = cursor + count
        with gzip.GzipFile(fileobj=io.BytesIO(listing[start:start+n])) as stream:
            for line in stream:
                length = line.count(b'["LOAD",') + line.count(b'["STORE",')
                pc = int(line[1:line.index(b',')])
                if pc in wanted:
                    _,size,m,ops = json.loads(line)
                    result[pc] = Record(pc,size,m,ops,image.get(pc,size),'w42-listed',None,widths[cursor:cursor+length])
                cursor += length
        require(cursor == limit, 'width cursor')
    require(result.keys() == wanted, 'missing indexed records')
    return result


def packets(parent, directory, cells, image, listed, gaps):
    mixed, outside, seeds = dict(listed), {}, {}
    for i, (path, req) in enumerate([(parent/'trial','seeds'), (directory/'trial','seeds'),
                                     (directory/'second','secondary'), (directory/'last','last')]):
        idx = json.loads(sealed(path/'index.json', TRIALS[i]))
        require(idx['authorized'] is False and idx['rollback_verified'] is True and idx['image'] == IMAGE,
                'trial capability')
        requests = sealed(path.parent/(req+'.tsv'), idx['seeds'])
        if i:
            for seed in rows(requests):
                seeds[int(seed['entry'],16)] = [int(x,16) for x in seed['cells'].split(',')]
        tape = sealed(path/'packets.jsonl', idx['packets'])
        count = 0
        for line in io.BytesIO(tape):
            count += 1
            origin, (pc,n,m,ops), widths, raw = json.loads(line)
            record = Record(pc,n,m,ops,bytes.fromhex(raw),('w46-' if i else 'w42-')+path.name,origin,bytes.fromhex(widths))
            if pc in cells:
                require(pc in gaps and pc not in mixed and record.raw == image.get(pc,n), 'packet ownership')
                mixed[pc] = record
            else:
                require(not i and pc not in outside, 'unassigned new packet')
                outside[pc] = record
        require(count == idx['rows'], 'packet count')
    return dict(sorted(mixed.items())), outside, seeds


def coverage(records, cells, gaps):
    occupied = set()
    for pc,r in records.items():
        for v in range(pc,r.end):
            require(v not in occupied and cells.get(v) == cells[pc] and (v in gaps) == (r.origin is not None),
                    'row extent')
            occupied.add(v)
    require(occupied == cells.keys(), 'incomplete projection')


def table_projection(sites, scope, image):
    lines = ['pc\tentry\tcmp\tja\tdefault\treg\ttable\ttargets\n']
    refs = {}
    seq = list(sites.values())
    for i, site in enumerate(seq):
        if site.reason != 'indirect-or-local-branch':
            continue
        r = site.row
        ja = seq[i-1]
        cmp = seq[i-3 if seq[i-2].row.m == 'POP' else i-2].row
        reg = r.ops[0][2][0][1]
        table = r.ops[1][2][0][1]
        require(r.raw == bytes([255,36,133 + 2*reg]) + struct.pack('<I',table) and r.tape == b'\x04'
                and cmp.m == 'CMP' and cmp.raw == bytes([131,248 + reg//4,5])
                and ja.kind == 'branch' and ja.row.m == 'JA' and ja.row.end == r.pc, 'table record')
        local(scope,r.pc,cmp.pc)
        local(scope,r.pc,ja.target)
        targets = struct.unpack('<6I',image.get(table,24))
        for dest in targets:
            local(scope,r.pc,dest)
            require(sites[dest].row.source == 'w42-listed', 'arm outside listed orphan')
        refs[hex(r.pc)] = [hex(v) for v in targets]
        fields = [r.pc,scope[r.pc],cmp.pc,ja.row.pc,ja.target,reg,table]
        lines.append('\t'.join(map(hex,fields))+'\t'+','.join(refs[hex(r.pc)])+'\n')
    return ''.join(lines).encode(), refs


def literal_refs(sites, tables):
    """Source coordinates, not successors. Include held and lexical literals."""
    records = []
    table_rows = {int(row['pc'],16):row for row in rows(tables)}
    for pc,site in sites.items():
        here = hex(pc)
        end = hex(site.row.end)
        if site.kind == 'native':
            records.append([here,'native-next',end])
        elif site.kind == 'branch':
            records.append([here,'branch-target',hex(site.target)])
            records.append([here,'branch-next-literal',end])
        elif site.row.m == 'CALL':
            records.append([here,'diagnostic-return-literal',hex(site.row.ops[-2][2][2][1])])
            if site.target is not None:
                records.append([here,'diagnostic-call-target',hex(site.target)])
        elif site.kind == 'stop':
            table = table_rows[pc]
            records.append([here,'table-default-literal',table['default']])
            for i,word in enumerate(table['targets'].split(',')):
                records.append([here,f'table-word-{i}',word])
    return records


def prior(root, cells, sites):
    links, overlaps = {}, {}
    for name, seal in PREVIOUS.items():
        src = run(root,name)/'sources'
        manifest = json.loads(sealed(src/'manifest.json',seal))
        require(manifest['runtime_authority'] is False and manifest['linked'] is False and manifest['owners'] == OWNERS,
                'prior authority')
        def read(file):
            return sealed(src/file, manifest['files'][file])
        old, ingress = inventory(read('sites.tsv'),cells)
        for pc,line in old.items():
            require(pc in sites and line == sites[pc].line().encode(), 'changed earlier site')
        overlaps[name] = len(old)
        locations = {int(row['pc'],16):int(row['entry'],16) for row in rows(read('locations.tsv'))}
        for pc, fields in ingress.items():
            require(pc not in links and fields[1:6] == ['5','1','','JMP','branch'] and not fields[7], 'prior ingress')
            links[pc] = locations[pc], int(fields[6],16)
    return links, overlaps


def aliases(root, image, scope, links, incoming, originals):
    labels = defaultdict(list)
    for row in rows(sealed(run(root,'source-labels')/'labels.tsv', LABELS)):
        if row['source'] == 'slots':
            labels[int(row['target'],16)].append(row)
    result = {}
    for group, pcs in [('listed', incoming), ('detached', links)]:
        for pc in pcs:
            if group == 'listed':
                fields = incoming[pc]
                require(fields[1:3] == ['5','1'] and fields[4:6] == ['JMP','stop'] and fields[7]=='out-of-body-branch',
                        'active baseline ingress')
                entry, target = int(fields[3],16), int(fields[6],16)
            else:
                entry,target = links[pc]
                require(originals[pc].origin == entry, 'wrapper origin')
            r = originals[pc]
            require(r.m == 'JMP' and r.n == 5 and r.ops == [['BRANCH',None,[['ram',target,4]]]]
                    and r.raw == image.get(pc,5) and scope.get(target) == target, 'E9 wrapper reference')
            relative(r,target)
            result.setdefault(entry, (group,[]))[1].append([hex(pc),hex(target)])
    for entry in labels.keys() & scope.keys():
        require(entry == scope[entry], 'interior slot')
        result[entry] = ('mixed',[])
    receipt = {}
    for entry,(group,refs) in sorted(result.items()):
        name = 'tp_richcompare' if group == 'mixed' else 'tp_repr'
        records = labels[entry]
        require(records and all(row['name'] == name and row['role'] == 'slot' and
                integer(image.get(int(row['witness'],16),4)) == entry for row in records), 'slot evidence')
        receipt[hex(entry)] = dict(group=group,name=name,refs=refs,aliases=[[row['scope'],row['witness']] for row in records])
    return receipt


def graph(sites, scope, seeds, outside):
    direct, nexts, calls, cut = [], [], [], []
    contacts = defaultdict(list)
    for pc,r in outside.items():
        if r.ops and r.ops[-1][0] in ('BRANCH','CBRANCH','CALL'):
            dest = r.ops[-1][2][0]
            if dest[0] == 'ram' and dest[1] in seeds:
                contacts[dest[1]].append(pc)
    transitions = Counter()
    for pc,site in sites.items():
        r = site.row
        if site.target in seeds:
            contacts[site.target].append(pc)
        def edge(kind,dest):
            here, there = r.source, sites[dest].row.source
            transitions[(here,kind,there)] += 1
            if here != there:
                cut.append([hex(pc),kind,hex(dest),here,there])
        if site.kind == 'branch':
            direct.append([hex(pc),r.m,hex(site.target),hex(r.end)])
            edge('branch',site.target)
        if site.kind == 'native' or r.m in CC:
            nexts.append([hex(pc),hex(r.end)])
            edge('adjacent',r.end)
        if r.m == 'CALL':
            require(site.kind == 'stop', 'call activation')
            operand = r.ops[0][2][0] if site.target is None else r.ops[-1][2][0]
            calls.append([hex(pc),r.raw.hex(),operand[0],hex(operand[1]),site.reason])
            if site.target in scope:
                require(scope[site.target] == site.target and site.reason == 'call-unresolved-entry', 'helper edge')
                edge('held-call',site.target)
    require({k:sorted(v) for k,v in contacts.items()} == seeds, 'unmatched seed contacts')
    return dict(branch_target_and_encoded_next=direct,adjacent_count=len(nexts),adjacent_sha=digest(json.dumps(nexts).encode()),
                calls=calls,cross_source=cut,matrix=[[*k,n] for k,n in sorted(transitions.items())],
                seed_contacts={hex(k):list(map(hex,v)) for k,v in seeds.items()})


def statement(site, line):
    r = site.row
    if site.kind == 'stop':
        comment = json.dumps(r.ops, separators=(',',':'))
        require(line == f'return stop({r.pc:#x},"{r.m}","{site.reason}"); // {comment}', 'not an exact stop')
    elif site.kind == 'ret':
        require(line == f'return ret(m,{r.pc:#x},{r.n},0);', 'return identity')
    else:
        call = rf'(op_{r.m}_[0-9a-f]{{16}})\(m,{r.pc:#x}(?:,0x[0-9a-f]+u)*\)'
        if site.kind == 'branch':
            call = rf'return branch\(0x0,{site.target:#x},{r.end:#x},' + call + r'\)'
        match = re.fullmatch(call+';',line)
        require(match, 'case transfer')
        return match[1]


HEADER = ['#include "'+name+'.hpp"' for name in ('repe_cmpsb','string_step','service','text_calls')]
KERNEL_HEADER = ['#include "'+name+'.hpp"' for name in (
    'header_access cpu_view scalar_service carry_ops integer_rotate double_shift float_convert wide_integer '
    'conditional_move window_store string_step packed_move carry_ring locked_word scan_swap time_stamp '
    'trunc_double packed_math compare_service lahf').split()]
SIGNATURE = re.compile(r'(?:bool|void) (op_[A-Z0-9_]+_[0-9a-f]{16})\(Client& m,u32 pc(?:,Word p[0-9]+)*\)')


def source(data, spans, sites, locations):
    require(data.endswith(b'\n') and not re.search(rb'[^\x20-\x7e\n]',data), 'source encoding')
    lines = data.decode('ascii').split('\n')
    cursor = 0
    def take(expected):
        nonlocal cursor
        require(lines[cursor] == expected, f'source boundary at {cursor+1}')
        cursor += 1
    expected_locations = ['entry\tend\tpc\tline\n']
    signatures, used = {}, set()
    for _, band in groupby(spans.items(),key=lambda pair:pair[0] >> 16):
        for text in HEADER:
            take(text)
        take('namespace whole {')
        declared, called = [], set()
        while lines[cursor].endswith(';'):
            sig = lines[cursor][:-1]
            match = SIGNATURE.fullmatch(sig)
            require(match and signatures.setdefault(match[1],sig) == sig, 'operation declaration')
            declared.append(match[1])
            cursor += 1
        for entry,end in band:
            take(f'Transfer orphan_{entry:08x}([[maybe_unused]] Client& m,u32 pc) {{')
            take('switch(pc) {')
            pc = entry
            while pc < end:
                site = sites[pc]
                r = site.row
                expected_locations.append(f'{entry:#x}\t{end:#x}\t{pc:#x}\t{cursor+1}\n')
                take(f'case {pc:#x}:')
                take(f'// guest {pc:#x} size={r.n} ops={len(r.ops)} kind={site.kind}')
                name = statement(site,lines[cursor])
                if name:
                    called.add(name)
                cursor += 1
                pc = r.end
            take('default: return stop(pc,"dispatch","unaligned instruction");')
            take('}')
            take('}')
        require(sorted(called) == declared, 'band declarations')
        used.update(called)
        take('}')
    require(''.join(expected_locations).encode() == locations, 'location mismatch')
    # Bound operation scopes only. Signed kernel equivalence is a separate proof.
    defined = set()
    while cursor < len(lines)-1:
        for text in KERNEL_HEADER:
            take(text)
        take('namespace whole {')
        while lines[cursor] != '}':
            sig = lines[cursor].removesuffix(' {')
            match = SIGNATURE.fullmatch(sig)
            require(match and signatures.get(match[1]) == sig and match[1] not in defined, 'additional operation')
            take(sig+' {')
            defined.add(match[1])
            while lines[cursor] != '}':
                body = lines[cursor]
                require(re.fullmatch(r'    [^;#\\]+;',body) and not re.search(
                    r'\b(?:Transfer|branch|stop|ret|switch|call|initialize_c|local_call|bind|invoke|dispatch|orphan_\w+)\b',body),
                    'operation control transfer')
                cursor += 1
            take('}')
        take('}')
    require(defined == used, 'unbound operations')
    return len(used)


def manifest_matches(raw,expected):
    def unique(pairs):
        require(len(pairs) == len(dict(pairs)), 'duplicate key')
        return dict(pairs)
    actual = json.loads(raw, object_pairs_hook=unique)
    require(json.dumps(actual,sort_keys=True) == json.dumps(expected,sort_keys=True), 'manifest identity')


def post(directory,spans,sites,expected,metadata):
    require({p.name for p in directory.iterdir()} == FILES | {'manifest.json'}, 'extra artifact')
    files = {name:(directory/name).read_bytes() for name in FILES}
    for name,content in expected.items():
        require(files[name] == content, f'{name} mismatch')
    kernels = source(files['review.cpp'],spans,sites,files['locations.tsv'])
    manifest = dict(metadata, kernels=kernels, files={k:digest(v) for k,v in files.items()})
    raw = (directory/'manifest.json').read_bytes()
    manifest_matches(raw,manifest)
    return dict(kernels=kernels,manifest=digest(raw),files=manifest['files'])


def verify(args):
    root, base = args.root, args.baseline
    require((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha)
            == (SITES,CATALOG,INDEX,ROSTER), 'incorrect requested identities')
    spans = {}
    for row in rows(sealed(args.roster,ROSTER)):
        a,last = [int(x,16) for x in row['ranges'].split('-')]
        require(int(row['entry'],16) == a, 'roster order')
        spans[a] = last+1
    cells = {v:a for a,b in spans.items() for v in range(a,b)}
    image = Image(sealed(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE))
    owners,existing,old,ingress,gaps = registration(base,root,cells)
    listed = indexed(base.parent, old.keys() | ingress.keys(),image)
    records,outside,seeds = packets(base.parent,args.roster.parent,cells,image,{v:listed[v] for v in old},gaps)
    coverage(records,cells,gaps)
    scope = {pc:cells[pc] for pc in records}
    sites = {pc:project(r,scope,owners,image.imports) for pc,r in records.items()}
    for pc,line in old.items():
        require(line == sites[pc].line().encode(), 'changed listed orphan')
    links,overlap = prior(root,cells,sites)
    slots = aliases(root,image,scope,links,ingress,listed | outside)
    tables,refs = table_projection(sites,scope,image)
    provenance = ['pc\tentry\tsource\torigin\tbytes\twidths\n']
    for pc,r in records.items():
        origin = '' if r.origin is None else hex(r.origin)
        provenance.append(f'{pc:#x}\t{scope[pc]:#x}\t{r.source}\t{origin}\t{r.raw.hex()}\t{r.tape.hex()}\n')
    expected = {'tables.tsv':tables,'provenance.tsv':''.join(provenance).encode(),
                'sites.tsv':(SITE_HEADER+''.join(s.line() for s in sites.values())).encode()}
    metadata = dict(schema=1,scope='detached-mixed-only',runtime_authority=False,linked=False,predecessor_index=INDEX,
                    roster=ROSTER,owners=OWNERS,trials=TRIALS,entries=len(spans),rows=len(sites),
                    kinds=Counter(s.kind for s in sites.values()),stops=Counter(s.reason for s in sites.values() if s.reason))
    report = dict(metadata=metadata,expected={k:digest(v) for k,v in expected.items()},
                  existing_orphans=[[hex(a),hex(b)] for a,b in existing],listed=len(old),overlap=overlap,
                  dispatch_catalogs=[CATALOG,MACHINE],prior_aliases=slots,held_tables=refs,
                  graph=graph(sites,scope,seeds,outside),per_entry={})
    for entry,group in groupby(sites.values(),key=lambda s:scope[s.row.pc]):
        body = list(group)
        report['per_entry'][hex(entry)] = dict(rows=len(body),kinds=Counter(s.kind for s in body),
            stops=Counter(s.reason for s in body if s.reason),sources=Counter(s.row.source for s in body))
    if args.post:
        report['post'] = post(args.post,spans,sites,expected,metadata)
    return literal_refs(sites,tables) if args.references else report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    parser.add_argument('--baseline',type=Path,required=True)
    parser.add_argument('--baseline-sha',required=True)
    parser.add_argument('--baseline-catalog-sha',required=True)
    parser.add_argument('--baseline-index-sha',required=True)
    parser.add_argument('--roster',type=Path,required=True)
    parser.add_argument('--roster-sha',required=True)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--post',type=Path)
    mode.add_argument('--references',action='store_true',help='emit literal coordinates instead of the summary')
    print(json.dumps(verify(parser.parse_args()),indent=2,sort_keys=True))


if __name__ == '__main__':
    main()
