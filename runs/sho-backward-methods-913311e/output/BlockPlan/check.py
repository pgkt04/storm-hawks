"""Cold W38 -> W40 generated layout projection. Reads metadata and inert bytes only."""
import argparse
import bisect
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import struct

INDEX = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
CAT = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
SITES = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
SWITCH = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PRIOR = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
REPAIR = '994e8b02d9edd0d809dff16eacdde0218b1c7a52251a51bc8663ad0605de34b9'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OFFSETS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
REFS = '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'
BINDINGS = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
SCOPE = {0x41fe40:0x41fd70, 0x43d430:0x43d3b0, 0x44ff10:0x44fe20,
         0x652000:0x651fb0, 0x6521a0:0x652150, 0x815110:0x8150c0}
TEXT = 0x401000, 0x8a37f7
HEAD = 'entry name registration slot destination ranges'


def need(check, why):
    if not check:
        raise ValueError(why)


def digest(data):
    return sha256(data).hexdigest()


def read(path, pin):
    data = path.read_bytes()
    need(digest(data) == pin, f'unsealed: {path}')
    return data


def unique_keys(pairs):
    result = dict(pairs)
    need(len(result)==len(pairs), 'ambiguous post catalog')
    return result


def lines(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def tsv(header, rows):
    return ('\t'.join(header.split()) + '\n' + ''.join('\t'.join(map(str, r)) + '\n' for r in rows)).encode('ascii')


def span_text(spans):
    return ';'.join(f'{lo:08x}-{hi-1:08x}' for lo, hi in spans)


def authorized(raw, possible):
    allowed = {r[0]: r for r in possible}
    keys = [r.partition(b'\t')[0].decode('ascii') for r in raw.splitlines()[1:]]
    chosen = {int(k, 16) for k in keys}
    expected = tsv(HEAD, [r for k,r in allowed.items() if int(k, 16) in chosen])
    need(raw == expected, 'not a canonical ordered subset of eligible projections')
    return chosen


def catalog(args):
    base = args.baseline
    need((args.baseline_index_sha,args.baseline_catalog_sha,args.baseline_sha) == (INDEX,CAT,SITES), 'W38 pins')
    index = json.loads(read(base.parent/'INDEX.json', INDEX))
    catalog = json.loads(read(base/'generated.json', CAT))
    files = catalog['files']
    need(index['input_sha256'] == catalog['inputs']['client'] == IMAGE, 'client pin')
    need(catalog['inputs']['functions'] == PRIOR and catalog['inputs']['listing'] == LISTING, 'listing pair')
    for name, pin in [('generated.json',CAT),('sites.tsv',SITES),('switches.tsv',SWITCH)]:
        need(index['integrity']['generated/'+name] == pin and (name=='generated.json' or files[name]==pin), name)
    return files


def block(lo, hi, owner):
    role = 'fn' if lo == owner else ('part' if owner else 'orphan')
    return lo, hi, owner, f'{role}_{lo:08x}'


def owner_data(raw):
    bounds = []
    functions = {}
    for row in lines(raw):
        entry = int(row['entry_va'],16)
        ranges = []
        for item in row['inclusive_ranges'].split(';'):
            left, right = (int(v,16) for v in item.split('-'))
            ranges.append((left,right+1,entry))
        need(entry not in functions and any(a<=entry<b for a,b,_ in ranges), 'owner entry')
        need(sum(b-a for a,b,_ in ranges) == int(row['body_byte_count']), 'owner bytes')
        bounds.extend(ranges)
        functions[entry] = row
    bounds.sort()
    need(all(a<b<=n for (a,b,_),(n,_,_) in zip(bounds,bounds[1:])), 'owner overlap')
    return functions, bounds


@dataclass(frozen=True)
class Site:
    pc: int
    size: int
    ops: int
    owner: int
    form: str
    kind: str
    target: int
    why: str
    start: int
    raw: bytes

    @property
    def end(self):
        return self.pc+self.size

    @property
    def upgrade(self):
        return self.kind=='stop' and self.why=='call-unowned-resume'

    def projected(self, entry):
        cells = self.raw[:-1].split(b'\t')
        cells[3] = hex(entry).encode()
        if self.upgrade:
            cells[5], cells[7] = b'call', b''
        return b'\t'.join(cells)+b'\n'


def census(sites, owners, bounds, gaps, targets, roots):
    # Sweep the complete W22 interval table, cold site ledger and physical gaps together.
    stats = defaultdict(lambda: [0,0,0,0])
    limits = {x for entry,lo in SCOPE.items() for x in range(lo,entry+9)}
    keep = targets | limits | roots
    starts, ingress, blocks, calls = {}, [], [], []
    ib, total, count = 0, 0, 0
    length, old, left, end = 0, None, 0, TEXT[0]
    gap_it = iter(lines(gaps))
    def gap(lo,hi):
        row = next(gap_it)
        need((row['start'],row['end_exclusive'],int(row['bytes'])) == (hex(lo),hex(hi),hi-lo), 'gap mismatch')
    stream = io.BytesIO(sites)
    offset = len(stream.readline())
    for raw in stream:
        v,sz,op,o,m,k,t,why = raw[:-1].split(b'\t')
        pc, size, ops = int(v,16), int(sz), int(op)
        owner = int(o,16) if o else 0
        target = int(t,16) if t else 0
        if not end<=pc<pc+size<=TEXT[1]:
            raise ValueError('site order/width')
        while ib<len(bounds) and bounds[ib][1]<=pc:
            ib+=1
        if ib<len(bounds) and bounds[ib][0]<pc+size:
            a,b,u = bounds[ib]
            if not (a<=pc and pc+size<=b and u==owner):
                raise ValueError('owner crossing')
        elif owner:
            raise ValueError('unknown owner')
        if pc!=end:
            gap(end,pc)
        if pc!=end or owner!=old or pc==owner or length==512 or (pc>>16)!=(left>>16):
            if old is not None:
                blocks.append(block(left,end,old))
            left,old,length = pc,owner,0
        length += 1
        end = pc+size
        if pc in keep:
            starts[pc] = Site(pc,size,ops,owner,m.decode(),k.decode(),target,why.decode(),offset,raw)
        if target in limits:
            ingress.append((pc,target))
        if k in (b'call',b'initializer'):
            calls.append((pc,target,end))
        vals = stats[owner]
        vals[0]+=1
        vals[1]+=ops
        vals[2]+=k==b'stop'
        vals[3]+=size
        offset+=len(raw)
        total+=size
        count+=1
    blocks.append(block(left,end,old))
    if end!=TEXT[1]:
        gap(end,TEXT[1])
    need(next(gap_it,None) is None, 'extra gaps')
    need((count,total,len(blocks),len(calls),stats[0][0])==(1422697,4409493,45790,61385,95054), 'W38 counts')
    need({a for a,_,u,_ in blocks if a==u} == owners.keys(), 'missing true entry')
    need(all(stats[u][3] == int(row['body_byte_count']) for u,row in owners.items()), 'incomplete owner')
    return starts, ingress, blocks, calls, stats


def listing(path, starts):
    # Only parse record envelopes and count opaque operations. Never consume operation meanings.
    listing = read(path/'sho.text.jsonl.gz',LISTING)
    index = read(path/'sho.text.jsonl.gz.tsv',OFFSETS)
    widths = read(path/'sho.text.jsonl.gz.widths',WIDTHS)
    needed = {pc for pc in starts if any(lo<=pc<e+9 for e,lo in SCOPE.items())}
    bands = {pc&~65535 for pc in needed}
    matched = set()
    for meta in lines(index):
        if int(meta['band_va'],16) not in bands:
            continue
        p, length = int(meta['file_offset']), int(meta['compressed_bytes'])
        i, n = int(meta['widths_offset']), int(meta['widths_bytes'])
        need(i+n<=len(widths), 'width band')
        rows = gzip.decompress(listing[p:p+length]).splitlines()
        need(len(rows)==int(meta['instructions']), 'listing count')
        for row in rows:
            pc = int(row[1:row.index(b',')])
            if pc not in needed:
                continue
            va,size,form,opaque = json.loads(row)
            s = starts[pc]
            need((va,size,form,len(opaque))==(pc,s.size,s.form,s.ops) and pc not in matched, 'listing mismatch')
            matched.add(pc)
    need(matched==needed, 'missing requested listing')


def components(rows):
    spans = []
    for s in rows:
        if spans and spans[-1][1]==s.pc:
            spans[-1]=(spans[-1][0],s.end)
        else:
            need(not spans or spans[-1][1]<s.pc,'overlap')
            spans.append((s.pc,s.end))
    return spans


def body(entry, destination, starts, owners, ingress, image):
    pending, seen = [entry], set()
    while pending:
        pc = pending.pop()
        if pc in seen:
            continue
        s = starts[pc]
        need(not s.owner and destination<=pc<s.end<=entry+9, 'not ownerless or outside scope')
        seen.add(pc)
        if s.kind=='branch':
            pending.append(s.target)
            if s.form=='JMP':
                continue
        elif s.kind=='ret':
            continue
        elif s.kind=='stop':
            need(s.form=='CALL' and s.why in ('call-unowned-resume','not-near-direct-call'),'unknown stop')
            if s.upgrade:
                need(s.size==5 and owners[s.target]['thunk']=='0', 'call target')
        else:
            need(s.kind=='native','other effect')
        pending.append(s.end)  # structural resume only, not evidence of return
    rows = [starts[pc] for pc in sorted(seen)]
    need(seen=={pc for pc in starts if destination<=pc<entry+9}, 'disconnected listing')
    need((rows[0].pc,rows[-2].pc,rows[-1].pc,rows[-1].target)==(destination,entry,entry+4,destination),'wrapper split')
    need(rows[-2].form=='MOV' and rows[-1].form=='JMP' and rows[-1].end==entry+9, 'wrapper shape')
    off = entry-0x400000
    need(image[off]==0x8b and image[off+1]&0xc7==0x44 and image[off+2:off+5]==b'\x24\x08\xe9' and
         entry+9+struct.unpack_from('<i',image,off+5)[0]==destination,'wrapper bytes')
    need(all(src in seen and dst in seen for src,dst in ingress if destination<=dst<entry+9), 'external or offcut target')
    return rows


def words(image, lo, hi):
    # Exhaust every overlapping file window via the high half-word(s) of the VA envelope.
    for high in range(lo>>16,((hi-1)>>16)+1):
        needle = struct.pack('<H',high)
        pos = image.find(needle,2)
        while pos!=-1:
            value = struct.unpack_from('<I',image,pos-2)[0]
            if lo<=value<hi:
                yield pos-2,value
            pos = image.find(needle,pos+1)


def owner_line(entry, rows, generated):
    size = sum(s.size for s in rows)
    ranges = span_text(components(rows))
    text = f'{entry:08x}\tFUN_{entry:08x}\t0\tDEFAULT\t{size}\t{ranges}'
    if generated:
        held = sum(s.kind=='stop' and not s.upgrade for s in rows)
        text += f'\t{len(rows)}\t{sum(s.ops for s in rows)}\t{held}'
    return text.encode()+b'\n'


def merge(cold, additions):
    header, *rows = cold.splitlines(keepends=True)
    for item in additions:
        bisect.insort(rows,item)
    return header+b''.join(rows)


def projected_site_sha(cold, chosen):
    out = sha256()
    view = memoryview(cold)
    pos = 0
    for entry,rows in chosen.items():
        for s in rows:
            need(s.start>=pos and cold.startswith(s.raw,s.start), 'site splice')
            out.update(view[pos:s.start])
            out.update(s.projected(entry))
            pos = s.start+len(s.raw)
    out.update(view[pos:])
    return out.hexdigest()


def repartition(blocks, bodies):
    # Require whole cold orphan blocks, no clipped prefix/suffix. Ownership and
    # gaps have already forced every boundary except a new nonminimum entry.
    updates = {}
    offsets = {a:(a,b,u,z) for a,b,u,z in blocks}
    for entry,rows in bodies.items():
        for lo,hi in components(rows):
            need(offsets[lo] == block(lo,hi,0) and lo not in updates, 'orphan block clipping')
            cuts = [lo,entry,hi] if lo<entry<hi else [lo,hi]
            updates[lo] = [block(a,b,entry) for a,b in zip(cuts,cuts[1:])]
    out = [item for old in blocks for item in updates.get(old[0], (old,))]
    need(Counter(u for a,b,u,z in out if a==u and u in bodies)==Counter(bodies.keys()), 'entry block')
    return out,updates


def names(blocks):
    return ''.join(z+'\n' for _,_,_,z in blocks).encode()


def table(blocks):
    proto = ''.join(f'Transfer {z}(Client&,u32);\n' for _,_,_,z in blocks)
    rows = ''.join(f'{{{a:#x},{b:#x},{u:#x},&{z}}},\n' for a,b,u,z in blocks)
    return (proto+'static constinit const Block blocks[] = {\n'+rows+'};\n').encode()


def dispatch(raw, blocks, out, calls, direct):
    start = raw.index(b'\nTransfer ')+1
    middle = raw.index(b'static constinit const std::array<CallEdge,')
    need(raw[start:middle] == table(blocks), 'cold dispatch table')
    header,tail = raw[middle:].split(b'\n',1)
    edge_bytes,suffix = tail.split(b'}};\n',1)
    expected = b'static constinit const std::array<CallEdge,%d> edges{{\n'
    need(header+b'\n'==expected%len(calls), 'edge count')
    edges = edge_bytes.splitlines(keepends=True)
    for (pc,t,ret),row in zip(calls,edges,strict=True):
        head = f'{{{pc:#x},{t:#x},{ret:#x}'.encode()
        need(row==head+b'},\n' or row.startswith(head+b',FrameAction::'), 'cold edge')
    need(edge_bytes.count(b'FrameAction::')==16, 'frame action count')
    keys = [pc for pc,_,_ in calls]
    need(keys==sorted(set(keys)) and not set(keys).intersection(s.pc for s in direct), 'call order')
    for s in reversed(direct):
        edges.insert(bisect.bisect_left(keys,s.pc),f'{{{s.pc:#x},{s.target:#x},{s.end:#x}}},\n'.encode())
    return raw[:start]+table(out)+expected%len(edges)+b''.join(edges)+b'}};\n'+suffix


OPEN = 'Transfer {}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'
CLOSE = b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'


def open_block(symbol):
    return OPEN.format(symbol).encode()


def annotate(s, kind):
    return f'case {s.pc:#x}:\n// guest {s.pc:#x} size={s.size} ops={s.ops} kind={kind}\n'.encode()


def source_projection(raw, entry, rows):
    # Cold grammar of the selected blocks: dispatch, one case/annotation and
    # one opaque statement per site, default refusal. Never evaluate text.
    dst = io.BytesIO()
    pos = 0
    idx = 0
    for lo,hi in components(rows):
        cold_header = open_block(block(lo,hi,0)[3])
        start = raw.index(cold_header,pos)
        dst.write(memoryview(raw)[pos:start])
        pos = start+len(cold_header)
        while idx<len(rows) and rows[idx].pc<hi:
            s = rows[idx]
            if s.pc in (lo,entry):
                if s.pc!=lo:
                    need(rows[idx-1].kind=='ret','unexpected fallthrough to wrapper')
                    dst.write(CLOSE)
                dst.write(f'// FUN_{entry:08x} (entry {entry:#x})\n'.encode())
                dst.write(open_block(block(s.pc,hi,entry)[3]))
            cold = annotate(s,s.kind)
            need(raw.startswith(cold,pos),'cold case annotation')
            pos += len(cold)
            end = raw.index(b'\n',pos)+1
            statement = raw[pos:end]
            dst.write(annotate(s,'call' if s.upgrade else s.kind))
            if s.upgrade:
                need(statement.startswith(f'return stop({s.pc:#x},"CALL","call-unowned-resume");'.encode()), 'call hold')
                statement = f'return call(m,{entry:#x},{s.pc:#x},{s.target:#x},{s.end:#x});\n'.encode()
            elif s.kind=='branch':
                need(statement.startswith(f'return branch(0x0,{s.target:#x},{s.end:#x},'.encode()), 'branch hold')
                statement = statement.replace(b'branch(0x0,',f'branch({entry:#x},'.encode(),1)
            dst.write(statement)
            pos = end
            idx+=1
        need(raw.startswith(CLOSE,pos), 'missing dispatch refusal')
    dst.write(memoryview(raw)[pos:])
    return dst.getvalue()


def links(raw, points, starts, blocks, offsets, active):
    result = {}
    cursor, line = 0, 1
    for pc in points:
        s = starts[pc]
        mark = annotate(s,'call' if s.upgrade and pc in active else s.kind)
        pos = raw.index(mark,cursor)
        line += raw.count(b'\n',cursor,pos)
        cursor = pos
        a,b,u,symbol = blocks[bisect.bisect_right(offsets,pc)-1]
        need(a<=pc<s.end<=b and u==active.get(pc,s.owner), 'location owner')
        opening = raw.rfind(b'\nTransfer ',0,pos)+1
        need(raw.startswith(open_block(symbol),opening), 'wrong enclosing block')
        result[pc] = (line,symbol)
    return result


def program_stats(raw, chosen, count, edge_delta):
    stats = json.loads(raw)
    stats['functions']+=len(chosen)
    stats['orphan_instructions']-=sum(map(len,chosen.values()))
    stats['blocks']=count
    stats['functions_with_stops']+=sum(any(s.kind=='stop' and not s.upgrade for s in body) for body in chosen.values())
    stats['kinds']['call']+=edge_delta
    stats['kinds']['stop']-=edge_delta
    stats['stops']['call-unowned-resume']-=edge_delta
    stats['stops']=dict(sorted(stats['stops'].items(),key=lambda item:-item[1]))
    return (json.dumps(stats,indent=2)+'\n').encode()


def status(pc, owner, owners, gaps, rows):
    if pc not in rows:
        if not TEXT[0]<=pc<TEXT[1]:
            return 'data'
        need(any(a<=pc<b for a,b in gaps), 'offcut numeric label')
        return 'gap'
    if not owner:
        return 'unowned'
    if pc!=owner:
        return 'interior'
    return 'thunk' if owner in owners and owners[owner]['thunk']=='1' else 'entry'


def loc(pc, before, after, starts, active, owners, gaps):
    initial = starts[pc].owner if pc in starts else 0
    final = active.get(pc,initial)
    def desc(owner, mapping):
        l,z = mapping.get(pc,('',''))
        return (status(pc,owner,owners,gaps,starts), hex(owner) if owner else '',
                f'bands/{pc&~65535:08x}.cpp' if l else '',l,z)
    return desc(initial,before),desc(final,after)


def link_output(evidence, labels, refs, locations):
    targets = sorted(locations)
    evidence['locations.tsv'] = tsv('target status owner band line',
        [(hex(pc),*locations[pc][1][:4]) for pc in targets])
    evidence['cold-locations.tsv'] = tsv('target status owner band line',
        [(hex(pc),*locations[pc][0][:4]) for pc in targets])
    cols = 'before owner_before band_before line_before symbol_before after owner_after band_after line_after symbol_after'
    joined = []
    exports = defaultdict(list)
    for label in labels:
        pc = int(label['target'],16)
        old,new = locations[pc]
        joined.append((*label.values(),*old,*new))
        if label['source']=='exports':
            exports[label['line']].append((label['role'],label['target'],old[0],new[0]))
    evidence['labels.tsv'] = tsv('source line scope name role target witness '+cols,joined)
    # One source/export relation may join several labels. Never choose tp_new over type.
    pairs = []
    for ref in refs:
        if not ref['export_line']:
            pairs.append((*ref.values(),'','','',''))
            continue
        rows = exports[ref['export_line']]
        need(rows,'absent export line')
        pairs.extend((*ref.values(),*r) for r in rows)
    evidence['refs.tsv'] = tsv('source_line export_line role target before after',pairs)
    return {'unique_before':Counter(p[0][0] for p in locations.values()),
            'unique_after':Counter(p[1][0] for p in locations.values()),
            'labels_before':Counter(r[7] for r in joined),'labels_after':Counter(r[12] for r in joined),
            'moved':sum(a[3]!=b[3] for a,b in locations.values()),
            'refs':len(refs),'joined_refs':len(pairs)}


def proofs(args):
    root = args.root
    runs = root/'runs'
    files = catalog(args)
    def cold(name):
        return read(args.baseline/name,files[name])
    evidence = {}
    post = args.post
    image = read(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    prior = runs/'sho-script-owners-913311e/export'
    repair = json.loads(read(prior/'repair.json',REPAIR))
    need(repair['functions_sha256']==PRIOR and repair['internal_entries']==34243,'W22 records')
    old = read(prior/'functions.tsv',PRIOR)
    owners,bounds = owner_data(old)
    labels_dir = runs/'sho-source-labels-913311e'
    labels = list(lines(read(labels_dir/'labels.tsv',LABELS)))
    refs = list(lines(read(labels_dir/'refs.tsv',REFS)))
    binding = read(runs/'sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv',BINDINGS)
    w1 = {str(i):row for i,row in enumerate(lines(binding),2)}
    targets = {int(row['target'],16) for row in labels}
    roots = {int(row['witness'],16) for row in labels if row['source']=='exports' and row['role']=='method'}
    all_sites = cold('sites.tsv')
    gap_raw = cold('gaps.tsv')
    gaps = [(int(r['start'],16),int(r['end_exclusive'],16)) for r in lines(gap_raw)]
    starts, ingress, blocks, calls, stats = census(all_sites,owners,bounds,gap_raw,targets,roots)
    listing(prior/'indexed',starts)
    functions = cold('functions.tsv')
    header,*prior_rows = old.splitlines()
    actual = io.BytesIO(functions)
    need(actual.readline()==header+b'\tinstructions\tops\tstops\n','functions header')
    for key,row in zip(owners,prior_rows,strict=True):
        n,ops,stops,_ = stats[key]
        need(actual.readline()==row+f'\t{n}\t{ops}\t{stops}\n'.encode(), 'recount mismatch')
    need(not actual.read(), 'extra function')
    methods = [r for r in labels if r['source']=='exports' and r['role']=='method']
    need(len(methods)==136 and {int(r['target'],16) for r in methods if not starts[int(r['target'],16)].owner}==SCOPE.keys(), 'scope')
    bodies, possible, names_rows, word_rows = {}, [], [], []
    for entry,dest in SCOPE.items():
        rows = body(entry,dest,starts,owners,ingress,image)
        bodies[entry] = rows
        label, = [r for r in labels if dest<=int(r['target'],16)<entry+9]
        bound = w1[label['line']]
        reg = int(bound['registration_va'],16)
        slot = int(bound['crt_slot_va'],16)
        need((label['scope'],label['name'],label['role'],label['target'],label['witness']) ==
             (bound['module'],bound['member'],bound['kind'],bound['target_va'],bound['registration_va']) ==
             ('BigWorld',bound['member'],'method',hex(entry),hex(reg)), 'label provenance')
        need(starts[reg].owner==reg and starts[reg].form=='PUSH' and starts[reg].size==5 and
             image[reg-0x400000]==0x68 and struct.unpack_from('<I',image,slot-0x400000)[0]==reg, 'registration')
        aliases = sorted(words(image,dest,entry+9))
        witness = (reg+1-0x400000,entry)
        need(witness in aliases, 'missing registration word')
        for off,word in aliases:
            word_rows.append((hex(entry),hex(off),hex(word),'registration' if (off,word)==witness else 'veto'))
        proposal = (hex(entry),bound['member'],hex(reg),hex(slot),hex(dest),span_text(components(rows)))
        if aliases==[witness]:
            possible.append(proposal)
        names_rows.append((*proposal,label['line'],bound['direct_script_sites'],
                          sum(r['export_line']==label['line'] for r in refs),len(aliases)-1))
    # Only a signed selector can choose what is checked against a physical export.
    proposal_bytes = tsv(HEAD,possible)
    selected = authorized(read(args.approved,args.approved_sha),possible) if args.approved else set()
    chosen = {e:rows for e,rows in bodies.items() if e in selected}
    active = {s.pc:e for e,rows in chosen.items() for s in rows}
    evidence['proposed.tsv'] = proposal_bytes
    evidence['raw-words.tsv'] = tsv('entry file_offset target classification',word_rows)
    evidence['scope.tsv'] = tsv(HEAD+' export_line w1_direct w39_refs raw_vetoes selected',
        [(*r,int(int(r[0],16) in selected)) for r in names_rows])
    owners_post = merge(old,[owner_line(e,r,False) for e,r in chosen.items()])
    functions_post = merge(functions,[owner_line(e,r,True) for e,r in chosen.items()])
    projected_pin = digest(owners_post)
    if post:
        need(args.owners_sha==projected_pin and read(args.owners,projected_pin)==owners_post,'physical W40 owners')
    evidence['added-functions.tsv'] = functions[:functions.index(b'\n')+1]+b''.join(owner_line(e,r,True) for e,r in chosen.items())
    out,_ = repartition(blocks,chosen)
    # Also model the pure geometry of excluded candidates, without authorizing them.
    _,potential = repartition(blocks,bodies)
    evidence['blocks.tsv'] = tsv('cold_symbol start end_exclusive owner projected_symbol selected',
        [(block(lo,spans[-1][1],0)[3],hex(a),hex(b),hex(u),z,int(u in selected))
         for lo,spans in potential.items() for a,b,u,z in spans])
    site_rows, direct = [], []
    for e,rows in bodies.items():
        for s in rows:
            if e in selected and s.upgrade:
                direct.append(s)
            site_rows.append((hex(e),hex(s.pc),s.size,s.ops,s.form,s.kind,hex(s.target) if s.target else '',s.why,
                              hex(active[s.pc]) if s.pc in active else '', 'call' if e in selected and s.upgrade else s.kind))
    evidence['sites.tsv'] = tsv('entry pc size ops form cold_kind target cold_reason projected_owner projected_kind',site_rows)
    evidence['edges.tsv'] = tsv('owner pc target resume',[(hex(active[s.pc]),hex(s.pc),hex(s.target),hex(s.end)) for s in direct])
    expected = dict(files)
    def project(name,raw):
        expected[name] = digest(raw)
    project('functions.tsv',functions_post)
    expected['sites.tsv'] = projected_site_sha(all_sites,chosen)
    project('program.cpp',dispatch(cold('program.cpp'),blocks,out,calls,direct))
    project('program.json',program_stats(cold('program.json'),chosen,len(out),len(direct)))
    symbols = cold('link_symbols.txt')
    prefix = names(blocks)
    need(symbols.startswith(prefix),'cold symbol partition')
    project('link_symbols.txt',names(out)+symbols[len(prefix):])
    before,after = {},{}
    old_starts,new_starts = [r[0] for r in blocks],[r[0] for r in out]
    points = sorted(targets.intersection(starts) | {s.pc for rows in bodies.values() for s in rows})
    for band in range(TEXT[0]&~65535,TEXT[1],65536):
        name = f'bands/{band:08x}.cpp'
        raw = cold(name)
        here = points[bisect.bisect_left(points,band):bisect.bisect_left(points,band+65536)]
        before.update(links(raw,here,starts,blocks,old_starts,{}))
        for e,rows in bodies.items():
            if e&~65535==band:
                projected = source_projection(raw,e,rows)
                if e in chosen:
                    raw = projected
        project(name,raw)
        after.update(links(raw,here,starts,out,new_starts,active))
    locations = {pc:loc(pc,before,after,starts,active,owners,gaps) for pc in targets}
    counts = link_output(evidence,labels,refs,locations)
    need(counts['unique_before']==Counter(entry=963,unowned=658,gap=125,data=97),'W39 cold join')
    need(evidence['cold-locations.tsv']==read(labels_dir/'checks/locations38.tsv',
         '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'),'cold coordinates differ')
    need({pc for pc,(a,b) in locations.items() if a[0]!=b[0]}==selected, 'alias promotion')
    evidence['cases.tsv'] = tsv('entry pc band before_line before_symbol after_line after_symbol',
        [(hex(e),hex(s.pc),f'bands/{s.pc&~65535:08x}.cpp',*before[s.pc],*after[s.pc])
         for e,rows in bodies.items() for s in rows])
    if not selected:
        need(files==expected, 'identity plan must reproduce W38')
    if post:
        actual_catalog = json.loads((post/'generated.json').read_bytes(),object_pairs_hook=unique_keys)
        need(actual_catalog['files']==expected and actual_catalog['inputs']['functions']==projected_pin and
             actual_catalog['inputs']['listing']==LISTING and actual_catalog['inputs']['client']==IMAGE, 'post generated catalog')
        for filename,pin in expected.items():
            with (post/filename).open('rb') as stream:
                h = sha256()
                for chunk in iter(lambda:stream.read(1<<20),b''):
                    h.update(chunk)
                need(h.hexdigest()==pin, 'changed post file: '+filename)
    evidence['projection.tsv'] = tsv('path cold_sha256 projected_sha256',
        [('export/functions.tsv',PRIOR,projected_pin)]+[('generated/'+k,files[k],expected[k]) for k in sorted(files) if files[k]!=expected[k]])
    result = dict(proposal_ceiling=digest(proposal_bytes),selected=sorted(map(hex,selected)),
                  owners_sha=projected_pin,functions_sha=expected['functions.tsv'],sites_sha=expected['sites.tsv'],
                  owners=len(owners)+len(selected),blocks=len(out),symbols=Counter(z.split('_')[0] for _,_,_,z in out),
                  promoted=len(active),former_orphans=stats[0][0],orphan_sites=stats[0][0]-len(active),
                  added_calls=len(direct),edges=len(calls)+len(direct),branch_retags=sum(s.kind=='branch' for r in chosen.values() for s in r),
                  held_stops=59290-len(direct),physical=bool(post),authorized_dispatch=False,**counts)
    return evidence,result


def controls():
    rejected = []
    def veto(tag, func, *args):
        try:
            func(*args)
        except ValueError:
            rejected.append(tag)
        else:
            raise ValueError(f'accepted {tag}')
    first = ('0x25','left','0x80','0x90','0x20','00000020-00000026')
    last = ('0x55','right','0x84','0x94','0x50','00000050-00000051;00000055-00000056')
    ceiling = [first,last]
    for rows in ([],[first],[last],ceiling):
        need(authorized(tsv(HEAD,rows),ceiling)=={int(r[0],16) for r in rows}, 'invented subset')
    for tag,rows in [('duplicate',[first,first]),('unsorted',[last,first]),('substitute-root',[(first[0],first[1],*last[2:])]),
                     ('invented alias',[(first[0],'right',*first[2:])]),('fill-gap',[(*last[:-1],'00000050-00000056')]),
                     ('held',[('0x40',*first[1:])])]:
        veto(tag,authorized,tsv(HEAD,rows),ceiling)
    veto('framing',authorized,tsv(HEAD,[last]).replace(b'\n',b'\r\n'),ceiling)
    veto('ambiguous metadata',unique_keys,[('a','first'),('a','other')])
    def fake(pc,size):
        return Site(pc,size,0,0,'invented','native',0,'',0,b'')
    listed = {0x25:[fake(0x20,5),fake(0x25,2)],0x55:[fake(0x50,2),fake(0x55,2)]}
    cold = [block(0x20,0x27,0),block(0x50,0x52,0),block(0x55,0x57,0)]
    changed,_ = repartition(cold,listed)
    need([z for _,_,_,z in changed]==['part_00000020','fn_00000025','part_00000050','fn_00000055'], 'role split')
    veto('clipped orphan',repartition,[block(0x20,0x28,0),*cold[1:]],listed)
    veto('claimed alias',repartition,[block(0x20,0x27,0x20),*cold[1:]],listed)
    veto('overlap',components,[fake(0x20,7),fake(0x25,2)])
    other = b'a'+struct.pack('<I',0x51)+b'b'+struct.pack('<I',0x57)
    need(list(words(other,0x50,0x57))==[(1,0x51)], 'unaligned raw veto and exclusive end')
    refs = [{'source_line':'72','export_line':''}]
    result = {}
    link_output(result,[],refs,{})
    need(result['refs.tsv'].endswith(b'72\t\t\t\t\t\n'), 'unresolved source was lost or linked')
    veto('missing nonempty evidence',link_output,{},[],[{'source_line':'73','export_line':'19'}],{})
    return {'rejections':rejected,'subsets':4,'nonminimum_roles':4,'raw_offcut':True}


def main():
    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument('--root',type=Path,required=True)
    parser.add_argument('--baseline',type=Path,required=True)
    parser.add_argument('--baseline-index-sha',required=True)
    parser.add_argument('--baseline-catalog-sha',required=True)
    parser.add_argument('--baseline-sha',required=True)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--approved',type=Path)
    mode.add_argument('--inventory',action='store_true')
    parser.add_argument('--approved-sha')
    parser.add_argument('--post',type=Path)
    parser.add_argument('--owners',type=Path)
    parser.add_argument('--owners-sha')
    parser.add_argument('--emit',type=Path)
    parser.add_argument('--verify',type=Path)
    a = parser.parse_args()
    for field in ('baseline','post','approved','owners'):
        path = getattr(a,field)
        if path is not None:
            setattr(a,field,a.root/path)
    need(bool(a.approved)==bool(a.approved_sha),'need --approved and --approved-sha')
    need(bool(a.post)==bool(a.owners)==bool(a.owners_sha) and not (a.post and a.inventory),'post requires approved, owners, owners-sha')
    evidence,report = proofs(a)
    if a.verify:
        for name,raw in evidence.items():
            need((a.verify/name).read_bytes()==raw,f'artifact mismatch: {name}')
    if a.emit:
        a.emit.mkdir(exist_ok=False,parents=True)
        for name,raw in evidence.items():
            with (a.emit/name).open('xb') as stream:
                stream.write(raw)
    return report


if __name__=='__main__':
    import sys
    try:
        print(json.dumps(controls() if sys.argv[1:]==['--controls'] else main(),sort_keys=True))
    except (ValueError,KeyError,IndexError,OSError,StopIteration) as error:
        raise SystemExit(f'REFUSE: {error}') from error
