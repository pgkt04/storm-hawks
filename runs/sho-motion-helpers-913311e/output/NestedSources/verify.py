"""W44 independent byte/coordinate certificate. Only read pinned files as data."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from hashlib import sha256
from pathlib import Path
import json
import struct

B = Path('runs/sho-gap-methods-913311e/generated')
P = Path('runs/sho-detached-methods-913311e')
N = Path('runs/sho-motion-helpers-913311e')
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
IDX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
OWN = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
GAPS = 'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
PARENT = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
PRIOR = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
OLD = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
ROSTER = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
POST = '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'
PRIMARY = ('32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c',
           'b8d9ad80f049ddb78eba5f9386aa2aa1866b453816a7ea331d7e3f96a920c741',
           'add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640')
SECOND = ('6017ec3a5e51d863f14b8384c63ebc81832b1c3d6832b826a9a6a7bfdba0fefa',
          'e45d3684864ebfcce805ae9970a1c78a594af1f41cda383c3a30203d35063c9b',
          '3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681')


def need(ok, why):
    if not ok:
        raise ValueError(why)


def sha(data):
    return sha256(data).hexdigest()


def checked(path, expected):
    data = path.read_bytes()
    need(sha(data) == expected, f'pin {path.name}')
    return data


def table(data, header):
    rows = data.decode('ascii').splitlines()
    need(rows[0] == header.replace(' ', '\t') and b'\r' not in data and data.endswith(b'\n'), 'table')
    for row in rows[1:]:
        cells = row.split('\t')
        need(len(cells) == len(header.split()), 'columns')
        yield cells


def pe(data):
    pos, = struct.unpack_from('<I', data, 60)
    sig, cpu, n, opt, magic = struct.unpack_from('<4sHH12xH2xH', data, pos)
    need((data[:2], sig, cpu, magic) == (b'MZ', b'PE\0\0', 332, 267), 'PE32')
    base, = struct.unpack_from('<I', data, pos + 52)
    parts = {}
    for index in range(n):
        name, size, rva, count, offset = struct.unpack_from('<8sIIII', data, pos + 24 + opt + 40*index)
        name = name.rstrip(b'\0')
        need(name not in parts and offset + count <= len(data), 'section bounds')
        parts[name] = (base + rva, base + rva + min(size, count), offset)
    return parts


def literal(data, section, start, end):
    low, high, offset = section
    need(low <= start < end <= high, 'not file backed')
    return data[offset + start - low:offset + end - low]


def baseline(base, image, text, report):
    index = json.loads(checked(base.parent / 'INDEX.json', IDX))
    catalog = json.loads(checked(base / 'generated.json', CAT))
    need(index['input_sha256'] == catalog['inputs']['client'] == IMAGE and
         index['live_clearance'] is False and index['observed_gameplay'] is False, 'baseline state')
    need(index['integrity']['generated/generated.json'] == CAT and
         index['integrity']['generated/sites.tsv'] == catalog['files']['sites.tsv'] == SITES and
         catalog['inputs']['functions'] == OWN and catalog['files']['gaps.tsv'] == GAPS, 'baseline chain')
    export = checked(base.parent / 'export/functions.tsv', OWN)
    owners, parts = set(), []
    for entry, _, _, _, size, ranges in table(export, 'entry_va name thunk name_source body_byte_count inclusive_ranges'):
        entry = int(entry, 16)
        need(entry not in owners, 'duplicate owner')
        owners.add(entry)
        spans = parse_ranges(ranges)
        need(sum(b-a for a,b in spans) == int(size), 'export span')
        parts.extend(spans)
    blob = checked(base / 'unlisted.bin', catalog['files']['unlisted.bin'])
    gaps = {}
    offset = 0
    for first, end, count, digest in table(checked(base / 'gaps.tsv', GAPS), 'start end_exclusive bytes sha256'):
        a, b = int(first, 16), int(end, 16)
        raw = literal(image, text, a, b)
        need(int(count) == b-a and sha(raw) == digest and raw == blob[offset:offset+b-a], 'original gap')
        need(a not in gaps, 'duplicate gap')
        gaps[a] = b
        offset += b-a
    starts = sorted(gaps)
    need(offset == len(blob) and starts == list(gaps), 'unlisted order')
    for a,b in parts:
        idx = bisect_right(starts, b-1)
        need(idx == 0 or gaps[starts[idx-1]] <= a, 'owner intersects gap')
    # Exhaustive complementary cover, including issued sites with blank owners.
    cursor, end, _ = text
    site_hash = sha256()
    step = 0
    with (base / 'sites.tsv').open('rb') as stream:
        header = next(stream)
        need(header == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'site header')
        site_hash.update(header)
        for count, line in enumerate(stream, 1):
            site_hash.update(line)
            addr, width, _ = line.split(b'\t', 2)
            if step < len(starts) and cursor == starts[step]:
                cursor = gaps[cursor]
                step += 1
            n = int(width)
            need(int(addr, 16) == cursor and 1 <= n <= 15, 'site partition')
            cursor += n
    need(site_hash.hexdigest() == SITES and cursor == end and step == len(gaps), 'text partition')
    report['baseline'] = dict(gaps=len(gaps), unlisted=offset, owners=len(owners),
                              fragments=len(parts), sites=count, text=list(map(hex,text)))
    pins = catalog['inputs']['compiler']
    return owners, gaps, tuple(pins[f'{B.parent.as_posix()}/{file}'] for file in
                               ('seeds.tsv', 'trial/index.json', 'trial/packets.jsonl'))


def parse_ranges(s):
    return [(int(a, 16), int(b, 16)+1) for a,b in (p.split('-') for p in s.split(';'))]


def node(v):
    kind, num, width = v
    need(type(num) is int and 0 <= num < 2**32 and type(width) is int and
         width in {'ram': (1,4,8), 'register': (1,2,4,10), 'unique': (1,2,4,8,10),
                   'const': (1,4)}.get(kind, ()), 'typed operand')


def selectors(mnemonic, ops):
    tape = bytearray()
    for op, out, args in ops:
        if out is not None:
            node(out)
            need(out[0] != 'const', 'destination')
        if op in ('LOAD', 'STORE'):
            need((len(args), out is None) == ((2,False) if op == 'LOAD' else (3,True)) and
                 args[0] == ['space','ram',0] and type(args[0][2]) is int and args[1][2] == 4, 'RAM selector')
            # Literal selector rule for these signed corpora. Not the transfer width.
            stack_form = mnemonic in ('PUSH','POP','RET','CALL') and args[1] == ['register',16,4]
            tape.append(8 if stack_form else 4)
            args = args[1:]
        for arg in args:
            node(arg)
    return tape.hex()


def e8(pc, size, mnemonic, ops, raw):
    direct = [args for tag,out,args in ops if tag == 'CALL']
    need(bool(direct) == raw.startswith('e8'), 'CALL form')
    if not direct:
        return None
    target = direct[0][0][1]
    need(mnemonic == 'CALL' and size == 5 and ops == [
        ['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
        ['STORE',None,[['space','ram',0],['register',16,4],['const',pc+5,4]]],
        ['CALL',None,[['ram',target,4]]]], 'CALL fields')
    # Compare encoded relative coordinate to the already supplied target; no guest operation runs.
    need(raw == 'e8' + struct.pack('<i', target-(pc+size)).hex(), 'rel32 bytes')
    return target


def check_coverage(spans, rows):
    i = 0
    for a,b in spans:
        need(a < b, 'range')
        while a < b:
            need(i < len(rows) and rows[i][1][0] == a, 'body hole')
            a += rows[i][1][1]
            i += 1
        need(a == b, 'body overrun')
    need(i == len(rows), 'extra row')


def packet_set(folder, stage, seed, pins, image, text):
    seeds = {}
    for a,limit,low,high,cells in table(checked(folder / seed, pins[0]), 'entry limit gap end cells'):
        entry = int(a,16)
        need(entry not in seeds, 'duplicate seed')
        seeds[entry] = (int(limit,16),int(low,16),int(high,16),[int(x,16) for x in cells.split(',')])
    idx = json.loads(checked(folder / stage / 'index.json', pins[1]))
    need(idx['authorized'] is False and idx['rollback_verified'] is True and idx['held'] == {} and
         (idx['image'],idx['seeds'],idx['packets']) == (IMAGE,pins[0],pins[2]), 'trial bindings')
    old = pins[2] == OLD
    need(old or idx['gaps'] == GAPS, 'new trial gaps')
    bodies = {int(k,16):v for k,v in idx['bodies'].items()}
    need(list(seeds) == sorted(bodies), 'index keys')
    raw_tape = checked(folder / stage / 'packets.jsonl', pins[2])
    groups = defaultdict(list)
    origins = {}
    last = (0,0)
    for number, line in enumerate(raw_tape.splitlines(keepends=True), 1):
        entry,(pc,size,mnemonic,ops),widths,raw = row = json.loads(line)
        need(type(entry) is type(pc) is type(size) is int and 1 <= size <= 15 and (entry,pc) > last,
             'row order')
        last = (entry,pc)
        need(entry in seeds and seeds[entry][1] <= entry <= pc < pc+size <= seeds[entry][0] <= seeds[entry][2],
             'row escaped ceiling')
        need(raw == literal(image,text,pc,pc+size).hex(), 'PE mismatch')
        need(selectors(mnemonic,ops) == widths, 'selector order')
        target = e8(pc, size, mnemonic, ops, raw)
        if target is not None:
            need(pc not in origins, 'repeated PC')
            origins[pc] = (entry,target)
        groups[entry].append((entry,row[1],widths,raw,number,line))
    need(number == idx['rows'] and set(groups) == set(bodies), 'trial cardinality')
    ranges = {}
    for entry,b in bodies.items():
        spans = [tuple(pair) for pair in b['ranges']]
        need(spans[0][0] == entry, 'first span')
        if b['complete'] is True and b['contained'] is True:
            need((old or len(spans)==1) and spans[-1][1] <= seeds[entry][0], 'fragment or ceiling')
            check_coverage(spans,groups[entry])
            ranges[entry] = spans
        else:
            need(old and b['complete'] is False and b['contained'] is False, 'incomplete')
    return seeds,ranges,groups,origins


def gap_at(starts, gaps, first, end):
    pos = bisect_right(starts, first)
    if pos and first < end <= gaps[starts[pos-1]]:
        return starts[pos-1]
    return None


def aliases(labels, old_seeds, image, data):
    roles = defaultdict(list)
    delta = {('members','method'):4, ('slots','slot'):0, ('protocols','protocol'):0}
    for source,line,scope,name,role,target,witness in table(labels, 'source line scope name role target witness'):
        entry = int(target,16)
        if entry in old_seeds:
            ptr = int(witness,16)+delta[source,role]
            need(literal(image,data,ptr,ptr+4) == struct.pack('<I',entry), 'role original')
            roles[entry].append((ptr,source,line,scope,name,role,witness))
    for entry,(_,_,_,cells) in old_seeds.items():
        need(sorted(row[0] for row in roles[entry]) == cells, 'role multiplicity')
    return roles


def resolve_sites(calls, active, owners):
    return {pc:(src,dst) for pc,(src,dst) in calls.items() if src in active and dst not in owners}


def check_cells(calls, seeds):
    incoming = defaultdict(list)
    for pc,(_,target) in calls.items():
        incoming[target].append(pc)
    need({k:sorted(v) for k,v in incoming.items()} == {k:v[3] for k,v in seeds.items()}, 'origin multimap')


def ceilings(new, parent, seeds, gaps):
    spans = sorted((a,b,e) for group in (new,parent) for e,parts in group.items() for a,b in parts)
    starts = list(gaps)
    for i,(a,b,entry) in enumerate(spans):
        lo = gap_at(starts, gaps, a, b)
        need(lo is not None, 'outside live gap')
        following = spans[i+1][0] if i+1 < len(spans) else gaps[lo]
        need(b <= following, 'cross-wave intersection')
        if entry in new:
            need(seeds[entry][:3] == (min(gaps[lo], following), lo, gaps[lo]), 'wrong ceiling')


def roster_bytes(ranges):
    return ('entry\tranges\n'+''.join(f'{e:#x}\t'+ ';'.join(f'{a:08x}-{b-1:08x}' for a,b in ranges[e])+'\n'
                                      for e in sorted(ranges))).encode('ascii')


def source(directory, pin, groups, ranges, unresolved, origins=None):
    m = json.loads(checked(directory/'manifest.json',pin))
    parent = origins is None
    need(m['runtime_authority'] is False and m['linked'] is False and m['schema']==1 and
         m['scope'] == ('detached-source-only' if parent else 'detached-helpers-only') and
         m['roster'] == sha(roster_bytes(ranges)) and m['trial'] == (OLD if parent else PRIMARY[2]) and
         m['predecessor_index'] == IDX and m['owners']==OWN and len(ranges)==m['entries'], 'scope')
    def file(name):
        return checked(directory/name,m['files'][name])
    if not parent:
        need(m['parent_manifest']==PARENT and m['second']==SECOND[2] and file('origins.tsv')==origins, 'parentage')
    lines = file('review.cpp').decode('ascii').splitlines()
    sites = table(file('sites.tsv'),'va size ops owner mnemonic kind target reason')
    locs = table(file('locations.tsv'),'entry end pc line')
    rows = (row for entry in sorted(ranges) for row in groups[entry])
    positions = {}
    for site,loc,row in zip(sites,locs,rows,strict=True):
        entry,(pc,n,mnem,ops),_,_,_,_ = row
        line = int(loc[3])
        need(loc[:3]==[hex(entry),hex(ranges[entry][-1][1]),hex(pc)] and pc not in positions and
             0 < line < len(lines) and lines[line-1] == f'case {pc:#x}:' and
             lines[line]==f'// guest {pc:#x} size={n} ops={len(ops)} kind={site[5]}' and
             site[:5]==[hex(pc),str(n),str(len(ops)),'',mnem], 'case coordinates')
        positions[pc] = line
        need((site[7]=='call-unresolved-entry') == (pc in unresolved), 'unresolved set')
        if mnem == 'CALL':
            need(site[5]=='stop','call cut')
        if pc in unresolved:
            need(unresolved[pc]==(entry,int(site[6],16)) and lines[line+1]==
                 f'return stop({pc:#x},"CALL","call-unresolved-entry"); // '+json.dumps(ops,separators=(',',':')),
                 'literal unresolved cut')
    need(len(positions)==m['rows'], 'source count')
    return positions


def controls():
    # Independently invented coordinates; no mutation or interpretation of guest code.
    groups = {10:[(10,14)]}
    parent = {16:[(16,18)]}
    gaps = {9:19}
    seed = {10:(16,9,19,[30,36])}
    cells = {30:(25,10),36:(25,10)}
    rows = [(10,(10,1)),(10,(11,3))]
    check_coverage(groups[10],rows)
    check_cells(cells,seed)
    ceilings(groups,parent,seed,gaps)
    ops = [['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
           ['STORE',None,[['space','ram',0],['register',16,4],['const',35,4]]],
           ['CALL',None,[['ram',10,4]]]]
    need(e8(30,5,'CALL',ops,'e8e7ffffff') == 10 and selectors('CALL',ops)=='08','synthetic positive')
    rejected = []
    def reject(why,fn,*args):
        try:
            fn(*args)
        except ValueError as exc:
            need(str(exc)==why, 'unexpected control failure')
            rejected.append(why)
        else:
            raise ValueError(f'control accepted: {why}')
    reject('rel32 bytes',e8,30,5,'CALL',ops,'e8e7000000')
    reject('CALL fields',e8,30,5,'CALL',ops[:2]+[['CALL',None,[['register',10,4]]]],'e8e7ffffff')
    reject('CALL form',e8,30,5,'CALL',ops,'ffe7ffffff')
    reject('RAM selector',selectors,'CALL',[['STORE',None,[['const',0,4],['register',16,4],['const',35,4]]]])
    reject('typed operand',node,['register',False,4])
    reject('destination',selectors,'MOV',[['COPY',['const',1,4],[['register',0,4]]]])
    reject('origin multimap',check_cells,{30:cells[30]},seed)
    reject('body hole',check_coverage,groups[10],rows[1:])
    reject('extra row',check_coverage,groups[10],rows+rows)
    reject('body overrun',check_coverage,[(10,13)],rows)
    reject('wrong ceiling',ceilings,groups,parent,{10:(19,9,19,[30,36])},gaps)
    reject('cross-wave intersection',ceilings,{10:[(10,17)]},parent,seed,gaps)
    reject('outside live gap',ceilings,groups,parent,seed,{9:13})
    reject('not file backed',literal,b'0123',(6,10,0),9,11)
    return rejected


def tsv(header, rows):
    return (header.replace(' ','\t')+'\n'+''.join('\t'.join(map(str,row))+'\n' for row in rows)).encode('ascii')


def partition(image,text,gaps,parent,new,seeds,report):
    assigned = {i:(wave,hex(entry)) for wave,group in [('W43',parent),('W44',new)]
                for entry,parts in group.items() for a,b in parts for i in range(a,b)}
    active = {lo for _,lo,_,_ in seeds.values()}
    off = 0
    totals, length = Counter(), Counter()
    rows = []
    noncc = 0
    for lo,hi in gaps.items():
        if lo in active:
            i = lo
            while i < hi:
                tag = assigned.get(i)
                j = i+1
                while j < hi and assigned.get(j)==tag:
                    j += 1
                data = literal(image,text,i,j)
                wave,entry = tag or ('outside','')
                if not tag:
                    noncc += len(data)-data.count(b'\xcc')
                rows.append((hex(lo),hex(hi),hex(i),hex(j),wave,entry,j-i,hex(off+i-lo),sha(data),data.hex() if not tag else ''))
                totals[wave] += j-i
                length[wave] += 1
                i = j
        off += hi-lo
    report['partition'] = dict(gaps=len(active),bytes=totals,spans=length,outside_non_cc=noncc)
    return rows


def compare(peer, name, rows):
    lines = (peer/name).read_bytes().decode('ascii').splitlines()[1:]
    expected = ['\t'.join(map(str,r)) for r in rows]
    need(len(lines)==len(expected), f'peer {name} length')
    for pos,(a,b) in enumerate(zip(lines,expected,strict=True),2):
        need(a==b, f'peer {name}:{pos}: {a} != {b}')


def prove(args):
    report = dict(post=bool(args.post),runtime_authority=False,controls=controls())
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha)==
         (SITES,CAT,IDX,ROSTER),'CLI overrides pinned digest')
    root = args.root
    image = checked(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    sections = pe(image)
    text = sections[b'.text']
    base = root/args.baseline
    folder = (root/args.roster).parent
    owners,gaps,old_pins = baseline(base,image,text,report)
    need(old_pins[2]==OLD, 'trial ancestry')
    old,eligible,prior,all_old = packet_set(base.parent,'trial','seeds.tsv',old_pins,image,text)
    labels = checked(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS)
    roles = aliases(labels,old,image,sections[b'.data'])
    starts = list(gaps)
    parent = {e:parts for e,parts in eligible.items() if e not in owners and
              all(gap_at(starts,gaps,a,b) is not None for a,b in parts)}
    need(roster_bytes(parent)==checked(root/P/'inspection.tsv',PRIOR), 'parent rederivation')
    report['ancestry'] = dict(original=len(old),cells=sum(map(len,roles.values())),
                              complete=len(eligible), owned=len(owners & eligible.keys()),
                              detached=len(parent),detached_rows=sum(len(prior[e]) for e in parent))
    a,first,g1,c1 = packet_set(folder,'trial','seeds.tsv',PRIMARY,image,text)
    b,second,g2,c2 = packet_set(folder,'second','secondary.tsv',SECOND,image,text)
    need(first.keys().isdisjoint(second) and (first.keys()|second.keys()).isdisjoint(parent),'alias entry')
    seeds,groups,new = a|b,g1|g2,first|second
    need(roster_bytes(new)==checked(root/args.roster,ROSTER), 'body roster')
    ceilings(new,parent,seeds,gaps)
    unresolved = resolve_sites(all_old,parent,owners)
    onward = resolve_sites(c1,first,owners)
    check_cells(unresolved,a)
    check_cells(onward,b)
    check_cells(resolve_sites(c2,second,owners),{})
    links = [(layer,hex(src),hex(pc),hex(dst)) for layer,table_ in ((43,unresolved),(44,onward))
             for pc,(src,dst) in sorted(table_.items())]
    origins = tsv('layer entry pc target',links)
    report['links'] = dict(origins=sha(origins),parents=len({e for e,t in unresolved.values()}),
                           direct=[sum(e in parent for e,_ in all_old.values()),len(c1),len(c2)],
                           unowned=[len(unresolved),len(onward),0],final=[(hex(p),hex(t)) for p,(e,t) in c2.items()])
    need(all(t < p+5 for c in (unresolved,onward) for p,(_,t) in c.items()),'signed orientation')
    locations = source(root/P/'sources',PARENT,prior,parent,unresolved)
    if args.post:
        source(root/args.post,POST,groups,new,onward,origins)
    pe_union,typed,sel = sha256(),sha256(),sha256()
    components,records,evidence = [],[],[]
    nops = 0
    hist = Counter()
    for entry in sorted(new):
        rows = groups[entry]
        stage = 'trial' if entry in first else 'second'
        hi = new[entry][0][1]
        limit,lo,end,cells = seeds[entry]
        data = literal(image,text,entry,hi)
        stream = b''.join(r[5] for r in rows)
        widths = bytes.fromhex(''.join(r[2] for r in rows))
        ops = sum(len(r[1][3]) for r in rows)
        nops += ops
        pe_union.update(data)
        typed.update(stream)
        sel.update(widths)
        hist.update(widths)
        if args.peer:
            # The peer's typed-line field covers only [PC,size,mnemonic,ops]. Keep the
            # signed four-field outer line as the independent certificate below.
            inner = [json.dumps(r[1],separators=(',',':')).encode('ascii') for r in rows]
            components.append((stage,hex(entry),hex(hi),hex(limit),hex(lo),hex(end),entry-lo,limit-hi,len(rows),
                               len(data),ops,len(widths),sha(data),sha(widths),sha(b'\n'.join(inner)+b'\n'),','.join(map(hex,cells))))
        reason = 'gap-end' if limit==end else 'W43' if limit in parent else 'W44'
        evidence.append((stage,rows[0][4],rows[-1][4],hex(entry),hex(hi),hex(limit),reason,hex(lo),hex(end),
                         hex(entry-text[0]+text[2]),limit-hi,len(rows),len(data),ops,len(widths),sha(data),sha(stream)))
        if not args.peer:
            continue
        for (_, (pc,size,m,operations),tape,raw,_,_),record in zip(rows,inner,strict=True):
            memory = [(i,op) for i,(op,_,_) in enumerate(operations) if op in ('LOAD','STORE')]
            detail = ','.join(f'{i}:{op}:{w}' for (i,op),w in zip(memory,bytes.fromhex(tape),strict=True))
            records.append((hex(entry),hex(pc),hex(pc-text[0]+text[2]),size,raw,tape,len(operations),detail,sha(record)))
    report['union'] = dict(entries=len(new),rows=sum(map(len,groups.values())),ops=nops,selectors=hist,
                           bytes=sum(spans[0][1]-e for e,spans in new.items()),sha256=pe_union.hexdigest(),
                           selector_sha256=sel.hexdigest(),typed_sha256=typed.hexdigest())
    spans = partition(image,text,gaps,parent,new,seeds,report)
    if args.peer:
        compare(args.peer,'records.tsv',records)
        compare(args.peer,'components.tsv',components)
        compare(args.peer,'partition.tsv',spans)
        need((args.peer/'origins.tsv').read_bytes()==origins,'peer origins')
        producers = []
        for pc,(e,dst) in sorted(unresolved.items()):
            _,_,tape,raw,_,_ = next(row for row in prior[e] if row[1][0]==pc)
            for cell,src,num,scope,name,role,witness in roles[e]:
                producers.append((43,hex(e),hex(pc),hex(dst),raw,tape,locations[pc],src,num,scope,name,role,hex(e),witness,hex(cell)))
        compare(args.peer,'aliases.tsv',producers)
        report['peer_matched'] = dict(records=len(records),components=len(components),partitions=len(spans),
                                      origins=len(links),aliases=len(producers))
    if args.emit:
        outputs = {'origins.tsv':origins,'ceilings.tsv':tsv('stage first_line last_line entry body_end ceiling barrier gap gap_end PE_offset excluded rows bytes ops selectors PE_sha256 typed_sha256',evidence)}
        report['files'] = {k:sha(v) for k,v in outputs.items()}
        outputs['summary.json'] = (json.dumps(report,indent=2,sort_keys=True)+'\n').encode('ascii')
        for name,data in outputs.items():
            Path(__file__).with_name(name).write_bytes(data)
    return report


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    parser.add_argument('--baseline',type=Path,default=B)
    parser.add_argument('--baseline-sha',default=SITES)
    parser.add_argument('--baseline-catalog-sha',default=CAT)
    parser.add_argument('--baseline-index-sha',default=IDX)
    parser.add_argument('--roster',type=Path,default=N/'inspection.tsv')
    parser.add_argument('--roster-sha',default=ROSTER)
    parser.add_argument('--post',type=Path)
    parser.add_argument('--peer',type=Path)
    parser.add_argument('--emit',action='store_true')
    print(json.dumps(prove(parser.parse_args()),indent=2,sort_keys=True))
