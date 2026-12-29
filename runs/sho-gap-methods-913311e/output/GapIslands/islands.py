"""Inert W42 packet and W40 gap comparison. No decoding, guest state or lifting."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

TRIAL = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
LISTING_INDEX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
BASELINES = {'backward-methods': ('83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356',
    '096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66',
    'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954',
    'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'),
    'player-method': ('6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb',
    '3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068',
    '662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c',
    '237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915')}
HEADER = b'entry\tranges\n'
GAP_HEADER = b'start\tend_exclusive\tbytes\tsha256\n'
CONTROL = {'RETURN','BRANCH','CBRANCH','CALL','BRANCHIND','CALLIND'}
UNARY = set('COPY POPCOUNT BOOL_NEGATE FLOAT2FLOAT INT_SEXT FLOAT_NAN INT_ZEXT INT2FLOAT'.split())
BINARY = set('INT_AND INT_EQUAL INT_ADD INT_SUB INT_SLESS INT_CARRY INT_SCARRY INT_XOR INT_LESS INT_SBORROW INT_MULT BOOL_OR INT_OR INT_NOTEQUAL FLOAT_MULT INT_LEFT SUBPIECE FLOAT_ADD FLOAT_EQUAL FLOAT_LESS BOOL_AND'.split())
BRANCHES = set('JZ JNZ JA JL JGE JLE JBE JG JNS'.split())
PLAIN = set('PUSH MOV ADD POP LEA TEST XOR MOVSS CMP SUB FSTP FLD XORPS MULSS MOVAPS ADDSS AND SHL IMUL COMISS OR MOVZX FLDZ FST SETNZ SETZ'.split())
TYPED = CONTROL|UNARY|BINARY|{'LOAD','STORE'}
FIP = ['register',4268,4]


def need(condition, why):
    if not condition:
        raise ValueError(why)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def checked(path, pin):
    raw = path.read_bytes()
    need(sha(raw) == pin, 'identity: ' + str(path))
    return raw


def tsv(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def fmt(ranges):
    return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in ranges)


def encode(entries, bodies):
    return HEADER + ''.join(f'{e:#x}\t{fmt(bodies[e])}\n' for e in entries).encode('ascii')


def subset(raw, pin, allowed, bodies):
    need(sha(raw) == pin and raw.startswith(HEADER), 'roster identity or header')
    approved = [int(line.split(b'\t')[0],16) for line in raw.splitlines()[1:]]
    need(set(approved) <= set(allowed) and approved == sorted(set(approved)) and
         raw == encode(approved, bodies), 'noncanonical, held, reordered, duplicate or partial roster')
    return approved


def carve(lo, hi, cuts):
    cursor = lo
    left = []
    for a,b in cuts:
        need(cursor <= a < b <= hi, 'overlap or out-of-gap cut')
        if cursor < a:
            left.append((cursor,a))
        cursor = b
    if cursor < hi:
        left.append((cursor,hi))
    return left


def coalesce(intervals):
    result = []
    for a,b in intervals:
        need(a < b and (not result or result[-1][1] <= a), 'empty/overlapping/out of order interval')
        if result and result[-1][1] == a:
            result[-1] = (result[-1][0],b)
        else:
            result.append((a,b))
    return result


def pe(raw):
    p = struct.unpack_from('<I',raw,60)[0]
    need(raw[p:p+4] == b'PE\0\0' and struct.unpack_from('<H',raw,p+24)[0] == 0x10b, 'PE32')
    base = struct.unpack_from('<I',raw,p+52)[0]
    tables = p + 24 + struct.unpack_from('<H',raw,p+20)[0]
    sections = {}
    for i in range(struct.unpack_from('<H',raw,p+6)[0]):
        name,live,rva,size,off,flags = struct.unpack_from('<8sIIII12xI',raw,tables+i*40)
        need(off+size <= len(raw), 'truncated section')
        sections[name.rstrip(b'\0')] = (base+rva, base+rva+min(live,size), off,flags)
    start,end,offset,flags = sections[b'.text']
    need((start,end,flags) == (0x401000,0x8a37f7,0x60000020), 'text range')
    def fetch(a,b,section=b'.text'):
        x,y,o,_ = sections[section]
        need(x <= a < b <= y, 'non-file-backed address')
        return memoryview(raw)[o+a-x:o+b-x]
    return fetch,start,end


def project(fetch, gaps, cuts, changed):
    text = hashlib.sha256(GAP_HEADER)
    payload = hashlib.sha256()
    count = length = 0
    need(cuts.keys() <= gaps.keys(), 'unknown gap')
    for lo,hi in gaps.items():
        remaining = carve(lo,hi,cuts.get(lo,()))
        if lo in cuts:
            changed.append((hex(lo),hex(hi),fmt(cuts[lo]),fmt(remaining),
                            ';'.join(sha(fetch(a,b)) for a,b in remaining)))
        for a,b in remaining:
            block = fetch(a,b)
            payload.update(block)
            text.update(f'{a:#x}\t{b:#x}\t{b-a}\t{sha(block)}\n'.encode('ascii'))
            count += 1
            length += b-a
    return dict(gaps=count, bytes=length, gaps_sha256=text.hexdigest(), unlisted_sha256=payload.hexdigest())


def validate_node(v, regs):
    need(type(v) is list and len(v) == 3, 'node')
    s,x,n = v
    need(s in {'register','ram','const','unique'} and type(x) is int and 0 <= x < 2**64 and
         type(n) is int and n in {1,4,8,10}, 'node fields')
    if s == 'register':
        need((x,n) in regs, 'register outside published map')
    if s == 'ram':
        need(n == 4 and x < 2**32, 'ram address')


def typed(pc,m,ops,selectors,regs):
    controls = []
    count = fip = 0
    need(type(ops) is list and ops and type(m) is str and re.fullmatch('[A-Z][A-Z0-9.]*',m), 'typed header')
    for i,(op,out,args) in enumerate(ops):
        need(op in TYPED and type(args) is list and FIP not in args, 'unclassified operator or FIP read')
        need((out is None) == (op in CONTROL or op == 'STORE'), 'output arity')
        if out is not None:
            validate_node(out,regs)
            if out == FIP:
                need(op == 'COPY' and args == [['const',pc,4]] and m in {'FLD','FLDZ','FST','FSTP'} and not fip, 'unbound FIP')
                fip += 1
        arity = 3 if op == 'STORE' else 2 if op in BINARY or op in {'LOAD','CBRANCH'} else 1
        need(len(args) == arity, 'input arity')
        memory = op in {'LOAD','STORE'}
        if memory:
            need(args[0] == ['space','ram',0] and type(args[0][2]) is int, 'selector space')
            count += 1
        for v in args[int(memory):]:
            validate_node(v,regs)
        if op in CONTROL:
            kind,dest,size = args[0]
            need(size == 4, 'control width')
            if op == 'RETURN':
                need(args[0] == ['register',644,4] and m == 'RET', 'return identity')
            elif op.endswith('IND'):
                need(kind == 'unique' and m == ('CALL' if op == 'CALLIND' else 'JMP'), 'indirect identity')
            else:
                need(kind == 'ram', 'not a direct record')
                if op == 'CBRANCH':
                    need((m in BRANCHES or m == 'MOVSD.REP') and args[1][0] in {'register','unique'} and args[1][2] == 1,'condition')
                else:
                    need(m == 'CALL' if op == 'CALL' else m in {'JMP','MOVSD.REP'}, 'control mnemonic')
            controls.append((i,op,dest if kind == 'ram' else None))
    need((m in BRANCHES|{'RET','JMP','CALL','MOVSD.REP'}) == bool(controls), 'control record mismatch')
    need(controls or m in PLAIN, 'unclassified mnemonic')
    selector_count(count,selectors)
    need(not controls or controls[-1][0] == len(ops)-1, 'partial control')
    return controls,fip


def selector_count(count,selectors):
    need(count == len(selectors) and all(x in (4,8) for x in selectors), 'selector stream mismatch')


def direct_shape(row, raw, selectors):
    """Exclude only direct VA and CALL continuation, checking both against signed record fields."""
    pc,n,m,ops = row
    op,out,args = ops[-1]
    if op == 'RETURN' and m == 'RET' and n == 1:
        return (n,m,bytes(raw),selectors,json.dumps(ops))
    if op not in {'BRANCH','CBRANCH','CALL'} or args[0][0]!='ram' or m not in BRANCHES|{'CALL','JMP'}:
        return None
    if n not in (2,5,6) or args[0][2]!=4 or out is not None:
        return None
    width = 1 if n == 2 else 4
    delta = args[0][1] - (pc+n)
    if not -(1 << (width*8-1)) <= delta < 1 << (width*8-1) or raw[-width:] != delta.to_bytes(width,'little',signed=True):
        return None
    prefix = ops[:-1]
    if op == 'CALL':
        if not prefix or prefix[-1] != ['STORE',None,[['space','ram',0],['register',16,4],['const',pc+n,4]]]:
            return None
        prefix = prefix[:-1]
    return (n,m,bytes(raw[:-width]),selectors,json.dumps([prefix,op,args[1:]]))


def closure(entry, graph, terminals):
    reasons = set()
    def flood(starts, links):
        seen = set()
        todo = list(starts)
        while todo:
            p = todo.pop()
            if p not in seen:
                seen.add(p)
                todo.extend(links.get(p,()))
        return seen
    reverse = defaultdict(set)
    for p,targets in graph.items():
        for q in targets:
            if q not in graph:
                reasons.add('outside-or-midpoint')
            else:
                reverse[q].add(p)
    if flood([entry],graph) != graph.keys():
        reasons.add('not-exact-entry-closure')
    if flood(terminals,reverse) != graph.keys():
        reasons.add('no-structural-exit-path')
    return reasons


def old_inventory(folder,pins,fetch,first,limit):
    index,catalog,owners,sites = pins
    old = json.loads(checked(folder/'INDEX.json',index))
    ref = json.loads(checked(folder/'generated/generated.json',catalog))
    need(old['input_sha256'] == ref['inputs']['client'] == IMAGE and
         ref['inputs']['functions'] == owners and ref['files']['sites.tsv'] == sites and
         ref['files']['gaps.tsv'] == GAPS, 'old identities')
    need(old['integrity']['generated/generated.json'] == catalog and old['integrity']['generated/sites.tsv'] == sites and
         ref['inputs']['compiler'][f'runs/{folder.name}/export/indexed/index.json'] == LISTING_INDEX, 'old lineage')
    with (folder/'generated/sites.tsv').open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest() == sites, 'old sites seal')
    gaps = {}
    last = first
    for r in tsv(checked(folder/'generated/gaps.tsv',GAPS)):
        lo,hi = int(r['start'],16),int(r['end_exclusive'],16)
        need(last <= lo < hi <= limit and hi-lo == int(r['bytes']) and sha(fetch(lo,hi)) == r['sha256'], 'gap geometry')
        gaps[lo] = last = hi
    baseline = project(fetch,gaps,{},[])
    need(baseline['gaps_sha256'] == GAPS and baseline['unlisted_sha256'] == ref['files']['unlisted.bin'], 'gap projection')
    checked(folder/'generated/unlisted.bin',baseline['unlisted_sha256'])
    owner = {}
    intervals = []
    for row in tsv(checked(folder/'export/functions.tsv',owners)):
        e = int(row['entry_va'],16)
        owner[e] = ('old-thunk' if row['thunk']=='1' else 'old-handler' if re.search(r'(?:catch|unwind|handler|finally)@',row['name'],re.I) else 'old-entry')
        for item in row['inclusive_ranges'].split(';'):
            a,b = (int(s,16) for s in item.split('-'))
            intervals.append((a,b+1))
    intervals.sort()
    need(all(b <= c for (_,b),(c,_) in zip(intervals,intervals[1:])), 'overlapping old functions')
    return gaps,owner,intervals,baseline,ref['inputs']['listing']


def listing(folder,listing_sha,gaps,first,limit,entries):
    indexed = folder/'export/indexed'
    idx = json.loads(checked(indexed/'index.json',LISTING_INDEX))
    name = 'sho.text.jsonl.gz'
    pins = idx['artifacts']
    need(idx['sha256'] == IMAGE and pins[name] == listing_sha and idx['ram_id'] == 417, 'listing identity')
    def side(suffix):
        return checked(indexed/(name+suffix),pins[name+suffix])
    regs = {(int(r['offset'],16),int(r['bytes'])):r['name'] for r in tsv(side('.registers.tsv'))}
    need(regs[4268,4]=='FPUInstructionPointer','FIP registration')
    widths = side('.widths')
    last = first
    gaps_seen = instructions = offset = 0
    prior = None
    adjacent = {}
    incoming = defaultdict(list)
    spans = sorted((a,b,e) for e,parts in entries.items() for a,b in parts)
    direct = re.compile(rb'\["(CALL|BRANCH|CBRANCH)",null,\[\["ram",([0-9]+),4\]')
    whole = hashlib.sha256()
    with (indexed/name).open('rb') as f:
        for r in tsv(side('.tsv')):
            band = int(r['band_va'],16)
            need(f.tell() == int(r['file_offset']) and offset == int(r['widths_offset']), 'old band offset')
            blob = f.read(int(r['compressed_bytes']))
            need(sha(blob) == idx['bands'][r['band_va']], 'band pin')
            whole.update(blob)
            count = total = 0
            rows = gzip.decompress(blob)
            for hit in direct.finditer(rows):
                target = int(hit[2])
                i = bisect_right(spans,(target,2**32,2**32))
                if i and target < spans[i-1][1]:
                    begin = rows.rfind(b'\n',0,hit.start())+1
                    pc = int(rows[begin+1:rows.index(b',',begin+1)])
                    incoming[spans[i-1][2]].append((hex(pc),hit[1].decode(),hex(target)))
            need(rows.count(b'["space","ram",0]') == int(r['widths_bytes']), 'band widths')
            offset += int(r['widths_bytes'])
            for line in io.BytesIO(rows):
                comma = line.index(b',',1)
                pc = int(line[1:comma])
                length = int(line[comma+1:line.index(b',',comma+1)])
                need(pc >= last and pc & ~65535 == band and 0 < length <= 15, 'old extent')
                if last < pc:
                    need(gaps.get(last) == pc, 'old listing complement')
                    gaps_seen += 1
                    if last in entries:
                        previous = json.loads(prior)
                        adjacent[last] = (previous[0],previous[2],previous[3][-1][0] if previous[3] else 'empty')
                prior = line
                last = pc+length
                count += 1
                total += length
            need(count == int(r['instructions']) and total == int(r['decoded_bytes']), 'old band size')
            instructions += count
        need(not f.read(1) and whole.hexdigest() == listing_sha, 'listing digest')
    need(last == limit and gaps_seen == len(gaps) and instructions == idx['export']['instructions'] and
         offset == len(widths), 'incomplete old listing')
    return regs,adjacent,incoming,dict(instructions=instructions,bands=len(idx['bands']),widths=offset)


def witnesses(folder,fetch,requested):
    """Reuse pinned listing and exact selector order to attest each transported direct-control shape."""
    directory = folder/'export/indexed'
    base = directory/'sho.text.jsonl.gz'
    widths = (directory/(base.name+'.widths')).read_bytes()
    missing = set(requested)
    examples = {}
    with base.open('rb') as compressed:
        for band in tsv((directory/(base.name+'.tsv')).read_bytes()):
            data = gzip.decompress(compressed.read(int(band['compressed_bytes'])))
            pos = int(band['widths_offset'])
            for line in io.BytesIO(data):
                width_count = line.count(b'["space","ram",0]')
                pos += width_count
                if not any(t in line for t in (b'["BRANCH",',b'["CBRANCH",',b'["CALL",',b'["RETURN",')):
                    continue
                row = json.loads(line)
                pc,n,m,ops = row
                key = direct_shape(row,fetch(pc,pc+n),widths[pos-width_count:pos])
                if key in missing:
                    missing.remove(key)
                    examples[key] = pc
                    if not missing:
                        return examples
    raise ValueError('direct-control shape not found in old typed listing')


def scan(root,source):
    folder = root/f'runs/sho-{source}-913311e'
    trial = root/'runs/sho-gap-methods-913311e'
    fetch,first,limit = pe(checked(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    gaps,owners,occupied,baseline,listing_sha = old_inventory(folder,BASELINES[source],fetch,first,limit)
    seeds = {}
    cells = set()
    for r in tsv(checked(trial/'seeds.tsv',SEEDS)):
        e,cap,lo,hi = (int(r[key],16) for key in ('entry','limit','gap','end'))
        need(gaps.get(lo) == hi and lo <= e < cap <= hi and e not in seeds, 'seed outside gap')
        seeds[e] = (lo,cap)
        for word in r['cells'].split(','):
            cell = int(word,16)
            need(cell not in cells and fetch(cell,cell+4,b'.data') == e.to_bytes(4,'little'), 'cell identity')
            cells.add(cell)
    entries = list(seeds)
    need(entries == sorted(seeds), 'seed order')
    for e,next_e in zip(entries,entries[1:]+[limit]):
        lo,cap = seeds[e]
        need(cap == min(next_e,gaps[lo]), 'not the next boundary')
    index = json.loads(checked(trial/'trial/index.json',TRIAL))
    need(index['authorized'] is False and index['rollback_verified'] is True and not index['held'] and
         (index['packets'],index['seeds'],index['image'],index['gaps']) == (PACKETS,SEEDS,IMAGE,GAPS), 'trial envelope')
    bodies = {int(k,16):[tuple(x) for x in v['ranges']] for k,v in index['bodies'].items()}
    need(bodies.keys() == seeds.keys(), 'seed/body identity')
    coalesce(sorted(span for parts in bodies.values() for span in parts))
    shapes = defaultdict(list)
    regs,adjacent,incoming,inventory = listing(folder,listing_sha,gaps,first,limit,bodies)
    packets = defaultdict(dict)
    prior = 0
    totals = Counter()
    for line in io.BytesIO(checked(trial/'trial/packets.jsonl',PACKETS)):
        e,row,sel,raw = json.loads(line)
        pc,n,m,ops = row
        need(all(type(x) is int for x in (e,pc,n)) and e in seeds and prior <= pc and
             e <= pc < pc+n <= seeds[e][1] and n <= 15, 'packet order/bounds')
        prior = pc+n
        need(fetch(pc,pc+n).hex() == raw, 'packet vs PE')
        widths = bytes.fromhex(sel)
        need(widths.hex() == sel, 'selector bytes')
        controls,fip = typed(pc,m,ops,widths,regs)
        if len(controls)==1 and controls[0][1] in {'CALL','RETURN','BRANCH','CBRANCH'}:
            signature = direct_shape(row,fetch(pc,pc+n),widths)
            need(signature is not None, 'unbound direct record')
            shapes[signature].append((hex(e),hex(pc)))
        encoded = json.dumps(row,separators=(',',':')).encode('ascii')
        need(line == b'['+str(e).encode()+b','+encoded+b',"'+sel.encode()+b'","'+raw.encode()+b'"]\n','wire normalization')
        packets[e][pc] = (pc+n,m,controls,encoded+b'\n',widths,len(ops),fip)
        totals.update(rows=1,bytes=n,ops=len(ops),selectors=len(widths),fip=fip)
    need(index['rows'] == totals['rows'] and packets.keys() == seeds.keys(), 'missing packet')
    examples = witnesses(folder,fetch,shapes)
    evidence = [(m,n,prefix.hex(),sel.hex(),hex(examples[k]),len(shapes[k]),';'.join(pc for e,pc in shapes[k]))
                for k in shapes for n,m,prefix,sel,ops in [k]]
    calls,edges,summary = [],[],[]
    allowed = []
    flags = Counter()
    all_fingerprint = hashlib.sha256()
    all_widths = hashlib.sha256()
    for e in entries:
        rows = packets[e]
        reasons = set()
        lo,cap = seeds[e]
        target = bodies[e]
        actual = coalesce((pc,v[0]) for pc,v in rows.items())
        need(target == coalesce(target) and target[0][0] == e, 'uncanonical body')
        contained = all(e <= a < b <= cap for a,b in target)
        complete = actual == target
        status = index['bodies'][hex(e)]
        need(status['complete'] is complete and status['contained'] is contained, 'inconsistent trial claims')
        if not complete or not contained:
            reasons.add('incomplete-or-outside')
        for a,b in target:
            i = bisect_right(occupied,(b-1,2**32))
            if i and occupied[i-1][1] > a:
                reasons.add('prior-owner-overlap')
        if e in incoming:
            reasons.add('old-direct-transfer')
        if e in adjacent and adjacent[e][2] not in {'BRANCH','BRANCHIND','RETURN'}:
            reasons.add('possible-old-fallthrough')
        graph = {}
        terminals = set()
        line_digest = hashlib.sha256()
        width_digest = hashlib.sha256()
        metrics = Counter()
        for pc,(end,m,controls,encoded,widths,ops,fip) in rows.items():
            line_digest.update(encoded)
            width_digest.update(widths)
            if contained and complete:
                all_fingerprint.update(encoded)
                all_widths.update(widths)
            metrics.update(rows=1,bytes=end-pc,ops=ops,selectors=len(widths),fip=fip)
            links = graph[pc] = set()
            if not controls:
                links.add(end)
                continue
            if len(controls) > 1:
                reasons.add('multiple-control')
            for _,kind,dest in controls:
                metrics[kind] += 1
                role = '-'
                if kind == 'RETURN':
                    terminals.add(pc)
                elif kind in {'CALLIND','BRANCHIND'}:
                    reasons.add('indirect-transfer')
                    if kind == 'CALLIND':
                        links.add(end)
                elif kind == 'CALL':
                    role = owners.get(dest,'unresolved-entry')
                    calls.append((hex(e),hex(pc),hex(dest),hex(end),role))
                    links.add(end)
                    if role != 'old-entry':
                        reasons.add(role)
                else:
                    role = 'local' if dest in rows else owners.get(dest,'unresolved-branch')
                    if kind == 'CBRANCH':
                        links.add(end)
                    if dest not in rows:
                        reasons.add('cross-owner-or-unknown-branch')
                    links.add(dest)
                edges.append((hex(e),hex(pc),m,kind,'-' if dest is None else hex(dest),role,hex(end) if kind in {'CALL','CALLIND','CBRANCH'} else '-'))
        reasons.update(closure(e,graph,terminals))
        flags.update(reasons)
        if not reasons:
            allowed.append(e)
        summary.append((hex(e),fmt(target),fmt(actual),hex(lo),hex(cap),metrics['rows'],metrics['bytes'],metrics['ops'],metrics['selectors'],metrics['fip'],metrics['CALL'],metrics['RETURN'],line_digest.hexdigest(),width_digest.hexdigest(),';'.join(sorted(reasons)) or 'bounded'))
    context = dict(source=source,baseline=baseline,baseline_pins=BASELINES[source],inventory=inventory,
                   entries=len(entries),cells=len(cells),seed_gaps=len({lo for lo,cap in seeds.values()}),
                   witnessed_forms=len(examples),witnessed_controls=sum(len(v) for v in shapes.values()),
                   old_incoming={hex(k):v for k,v in incoming.items()},
                   totals=totals,holds_nonexclusive=flags,complete_listing_sha256=all_fingerprint.hexdigest(),
                   complete_widths_sha256=all_widths.hexdigest(),adjacent={hex(k):[hex(v[0]),*v[1:]] for k,v in adjacent.items()})
    return fetch,gaps,seeds,bodies,allowed,packets,summary,calls,edges,evidence,context


def controls():
    rejected = []
    def reject(label,func,*args):
        try:
            func(*args)
        except ValueError:
            rejected.append(label)
        else:
            raise AssertionError(label)
    fake = {2:[(2,5),(7,8)],9:[(9,10)],13:[(13,14)]}
    legal = [2,9]
    for group in ([],[2],[9],legal):
        raw = encode(group,fake)
        need(subset(raw,sha(raw),legal,fake) == group, 'valid ordered subset')
    raw = encode(legal,fake)
    reject('wrong digest',subset,raw,sha(HEADER),legal,fake)
    for label,bad in [('non-LF',raw.replace(b'\n',b'\r\n')),('held',encode([13],fake)),
                      ('partial',raw.replace(b';00000007-00000007',b'')),('duplicate',encode([2,2],fake)),
                      ('permuted',encode([9,2],fake)),('hole swallowed',raw.replace(b'04;00000007-00000007',b'07')),
                      ('missing LF',raw[:-1]),('padded entry',raw.replace(b'0x2',b'0x02'))]:
        reject(label,subset,bad,sha(bad),legal,fake)
    need(carve(0,10,[(2,5),(7,8),(8,10)]) == [(0,2),(5,7)],'split remnant')
    need(carve(1,2,[(1,2)]) == [] and carve(1,2,[]) == [(1,2)],'all/none')
    reject('overlapping cut',carve,2,10,[(2,5),(4,6)])
    reject('outside cut',carve,2,10,[(3,11)])
    reject('duplicated segment',coalesce,[(1,4),(1,4)])
    selector_count(2,b'\x04\x08')
    reject('extra selector',selector_count,0,b'\x04')
    reject('missing selector',selector_count,1,b'')
    reject('unexpected selector width',selector_count,1,b'\x01')
    need(not closure(2,{2:{3,5},3:{2},5:set()},{5}), 'connected graph with structural exit')
    for label,graph,exits,expected in [
        ('bad destination',{2:{3}},{2},'outside-or-midpoint'),
        ('unreachable component',{2:set(),3:set()},{2,3},'not-exact-entry-closure'),
        ('closed cycle',{2:{2}},set(),'no-structural-exit-path'),
        ('stranded subcycle',{2:{3,5},3:{3},5:set()},{5},'no-structural-exit-path')]:
        need(expected in closure(2,graph,exits),label)
        rejected.append(label)
    return rejected


def emit(root,source,out,approved=None,pin=None):
    rejected = controls()
    fetch,gaps,seeds,bodies,allowed,packets,summary,calls,edges,evidence,context = scan(root,source)
    roster = encode(allowed,bodies)
    chosen = subset(approved.read_bytes(),pin,allowed,bodies) if approved is not None else allowed
    cuts = defaultdict(list)
    metrics = Counter()
    listing_hash = hashlib.sha256()
    width_hash = hashlib.sha256()
    for e in chosen:
        cuts[seeds[e][0]].extend(bodies[e])
        for pc,(end,m,flow,encoded,widths,n,fip) in packets[e].items():
            metrics.update(rows=1,bytes=end-pc,ops=n,selectors=len(widths),fip=fip)
            metrics.update(kind for _,kind,_ in flow)
            listing_hash.update(encoded)
            width_hash.update(widths)
    changed = []
    projected = project(fetch,gaps,cuts,changed)
    need(projected['bytes']+metrics['bytes'] == context['baseline']['bytes'], 'lost remnant bytes')
    if not chosen:
        need(projected == context['baseline'], 'empty cut not identical')
    context.update(eligible=len(allowed),selected=len(chosen),proposed_sha256=sha(roster),
                   selected_sha256=sha(encode(chosen,bodies)),selected_totals=metrics,
                   selected_listing_sha256=listing_hash.hexdigest(),selected_widths_sha256=width_hash.hexdigest(),
                   projection=projected,affected_gaps=len(cuts),controls=rejected,
                   pins=dict(trial=TRIAL,packets=PACKETS,seeds=SEEDS,image=IMAGE,gaps=GAPS,listing_index=LISTING_INDEX))
    artifacts = {'proposed.tsv':roster}
    for name,header,rows in [
        ('islands','entry declared_ranges wire_ranges gap cap rows bytes ops selectors fip direct_calls returns normalized_sha256 widths_sha256 status',summary),
        ('holds','entry reasons',[(r[0],r[-1]) for r in summary if r[-1]!='bounded']),
        ('controls','entry pc mnemonic type target target_role continuation',edges),
        ('witnesses','mnemonic bytes fixed_literal selectors old_pc trial_count trial_pcs',evidence),
        ('calls','entry pc target continuation baseline_role',calls),
        ('remnants','old_gap old_end cuts_inclusive residual_inclusive residual_sha256',changed)]:
        artifacts[name+'.tsv'] = ('\t'.join(header.split())+'\n'+''.join('\t'.join(map(str,row))+'\n' for row in rows)).encode('ascii')
    context['artifacts'] = {name:sha(blob) for name,blob in artifacts.items()}
    if out:
        out.mkdir(parents=True,exist_ok=True)
        for name,blob in artifacts.items():
            (out/name).write_bytes(blob)
        (out/'receipt.json').write_bytes((json.dumps(context,sort_keys=True,indent=2)+'\n').encode('ascii'))
    print(json.dumps(context,sort_keys=True,indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    parser.add_argument('--source',choices=BASELINES,default='player-method')
    parser.add_argument('--out',type=Path)
    parser.add_argument('--approved',type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--controls',action='store_true')
    args = parser.parse_args()
    if args.controls:
        print(json.dumps(controls()))
    else:
        need(bool(args.approved) == bool(args.approved_sha), 'supply both roster and digest')
        emit(args.root,args.source,args.out,args.approved,args.approved_sha)
