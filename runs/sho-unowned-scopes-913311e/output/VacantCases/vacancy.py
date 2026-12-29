"""Offline label/hold and byte-cut audit. Reads data and C++ as text, never imports the kit."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re

BASE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
TARGETS = 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a'
SOURCE = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
W1 = {
    'exports': ('BindingIndex/bindings_ext.tsv', 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'),
    'members': ('EngineTypes/members.tsv', 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'),
    'slots': ('EngineTypes/slots.tsv', '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5'),
    'protocols': ('EngineTypes/protocols.tsv', 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c'),
}
ANCHOR = 'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab'
PROTOCOL = 'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9'
W22 = {
    'PropertyRoots/anchors.tsv': ANCHOR, 'PropertyCheck/anchors.tsv': ANCHOR,
    'PropertyRoots/refusals.tsv': 'd02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    'PropertyCheck/holds.tsv': '4823886a9584b27db9b793e785671d81b0d284cf5551f00db7fa7816205d57d6',
    'ProtocolRoots/anchors.tsv': PROTOCOL, 'ProtocolCheck/anchors.tsv': PROTOCOL,
    'ProtocolRoots/refusals.tsv': '261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
    'BodyRanges/extents.tsv': '6cb07cc57b04b996dbc1a15d4fceec2202a5a3240abbf7ed1572f892f2dbda36',
    'BodyRanges/excluded.tsv': 'b627cf790df2d96005c2fece9887132a2f8dea2044c0f6ad78785ea7cfb12fde',
    'BodyProof/extents.tsv': 'bd7446941a54b19b223b8a5b92eb370f4407ae147353503d336ee8ff1834577e',
    'BodyProof/holds.tsv': 'fb750b92bc751cbb062e738b46d26b6f8ee8bf74200945dbbd3c46201b1eb783',
    'ExposureGate/holds.tsv': '2e1a42d9f1ea51104233e42f7ad57d2cf44ea2d30d085873fcdb88902cdeb149',
    'ExposureGate/census.json': 'b155240d0a7f1b98bf3e9f252c6f845f96d87de7d92879f5952ae9244bb9d8a0',
}


def need(condition, problem):
    if not condition:
        raise ValueError(problem)


def digest(buf):
    return sha256(buf).hexdigest()


def pinned(path, pin):
    buf = path.read_bytes()
    need(digest(buf) == pin, f'pin: {path}')
    return buf


def rows(buf):
    return csv.DictReader(io.StringIO(buf.decode('utf-8')), delimiter='\t')


def table(fields, records):
    out = io.StringIO()
    writer = csv.writer(out, delimiter='\t', lineterminator='\n')
    writer.writerow(fields.split())
    writer.writerows(records)
    return out.getvalue().encode('ascii')


def by_entry(records):
    result = {}
    for r in records:
        need(r['entry'] not in result, 'duplicate decision')
        result[r['entry']] = r
    return result


def key(record):
    return (record['entry'], record.get('role', 'protocol'), record['witness'], record['owner'])


def canonical(number):
    return hex(int(number, 16))


def source_labels(root):
    for source, (path, pin) in W1.items():
        for line, r in enumerate(rows(pinned(root / path, pin)), 2):
            prefix = (source, str(line))
            if source == 'exports':
                name = (*prefix, r['module'], r['member'])
                yield (*name, r['kind'], canonical(r['target_va']), canonical(r['registration_va'])), None
                if r['tp_new']:
                    yield (*name, 'tp_new', canonical(r['tp_new']), canonical(r['registration_va'])), None
            elif source == 'members':
                name = (*prefix, r['map_anchor'], r['name'])
                for field in ('getter', 'setter'):
                    label = 'setter_diagnostic' if field == 'setter' and r['setter_evidence'] == 'read_only_diagnostic' else field
                    yield (*name, label, canonical(r[field + '_va']), canonical(r[field + '_literal_va'])), canonical(r['writer_va'])
                if r['method_va']:
                    yield (*name, 'method', canonical(r['method_va']), canonical(r['methoddef_va'])), None
            else:
                yield (*prefix, r['type'], r['slot'], source[:-1], canonical(r['target_va']), canonical(r['cell_va'])), canonical(r['type_va']) if source == 'protocols' else None


def compare_labels(found, expected):
    need(Counter(found) == Counter(expected), 'source/line/role/alias/witness loss or drift')


def witness_state(k, anchors, vetoes):
    need((k in anchors) != (k in vetoes), f'not exactly one witness decision: {k}')
    return 'anchor' if k in anchors else 'veto'


def check_literal(image, offset, target):
    need(0 <= offset <= len(image)-4 and image[offset:offset+4] == target.to_bytes(4, 'little'), 'witness dword')


def roles(runs, image, labels, targets, roots, old, historic, output, summary):
    original = dict(source_labels(runs/'sho-wave1-913311e/output'))
    compare_labels([tuple(r.values()) for r in labels], original.keys())
    anchors = {key(r) for category in ('PropertyRoots', 'ProtocolRoots') for r in old[category+'/anchors.tsv']}
    vetoes = {key(r): r['reason'] for category in ('PropertyRoots', 'ProtocolRoots') for r in old[category+'/refusals.tsv']}
    need({key(r) for r in old['PropertyCheck/holds.tsv']} == {k for k in vetoes if k[0] in historic and k[1] != 'protocol'}, 'property witness disagreements')
    counts, aliases, roles_by_va = Counter(), Counter(), defaultdict(set)
    names = defaultdict(set)
    records, selected, veto_rows = [], set(), []
    for r in labels:
        label = tuple(r.values())
        role, entry, witness = label[-3:]
        names[(r['scope'], r['name'])].add(targets[entry]['status'])
        if entry not in roots:
            continue
        literal = int(witness,16) + (r['source'] in ('members', 'exports'))
        check_literal(image, literal - 0x400000, int(entry, 16))
        status = 'outside'
        if original[label] is not None:
            k = (entry, 'setter' if role == 'setter_diagnostic' else role, witness, original[label])
            status = witness_state(k, anchors, vetoes)
            need(k not in selected and entry in historic, 'witness collapse')
            selected.add(k)
            if status == 'veto':
                veto_rows.append((*label, original[label], vetoes[k]))
        else:
            need(entry not in historic, 'missing witness')
        records.append((*label, status, hex(literal)))
        counts[role, status] += 1
        aliases[entry] += 1
        roles_by_va[role].add(entry)
    need(selected == {k for k in anchors | vetoes.keys() if k[0] in roots}, 'missing W22 alias')
    need(aliases.keys() == roots.keys(), 'unlabeled root')
    fields = 'source line scope name role target witness'
    output['roles.tsv'] = table(fields+' status literal_va', records)
    output['role-vetoes.tsv'] = table(fields+' prior_owner reason', veto_rows)
    summary.update(aliases=len(records), multiplicities=Counter(aliases.values()), distinct_roots={r: len(v) for r,v in roles_by_va.items()},
                   labels={f'{r}/{s}': n for (r,s),n in counts.items()}, name_statuses=Counter('+'.join(sorted(v)) for v in names.values() if 'unowned' in v))


def pass_geometry(root, spans, old_end):
    need(spans == [[int(root,16), int(old_end,16)]], f'geometry disagreement {root}')


def historical(runs, roots, current, output, summary):
    base = runs/'sho-script-owners-913311e'
    old = {}
    for file, pin in W22.items():
        data = pinned(base/'output'/file, pin)
        old[file] = json.loads(data) if file.endswith('json') else list(rows(data))
    proposal = by_entry(rows(pinned(base/'proposed.tsv', '7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0')))
    census = old['ExposureGate/census.json']
    need(census['approval'] is False and census['authorization']=='none', 'exposure is not permission')
    envelopes = census['records']
    ranges = by_entry(old['BodyRanges/extents.tsv'])
    proof = by_entry(old['BodyProof/extents.tsv'])
    excluded = by_entry(old['BodyRanges/excluded.tsv'])
    holds = by_entry(old['BodyProof/holds.tsv'])
    exposure = by_entry(old['ExposureGate/holds.tsv'])
    for accepted, held in ((ranges,excluded), (proof,holds)):
        need(not accepted.keys() & held.keys() and accepted.keys() | held.keys() == envelopes.keys(), 'historic gate partition')
        for e, r in accepted.items():
            need(envelopes[e]['end'] == r['end_exclusive'], 'historic gate end')
            if e in roots:
                pass_geometry(e, roots[e], r['end_exclusive'])
    need({e:r['reasons'].split(',') for e,r in exposure.items()} == census['findings'], 'historic exposure reason drift')
    need(all(envelopes[e]['end']==r['end_exclusive'] for e,r in exposure.items()), 'exposure fence')
    need(ranges.keys() & proof.keys() - exposure.keys() == proposal.keys() == envelopes.keys()-roots.keys(), 'historic intersection')
    need(not proposal.keys() & roots.keys(), 'historic activation overlap')
    physical = functions(pinned(base/'export/functions.tsv', '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'))
    approvals = {key(r) for r in old['PropertyRoots/anchors.tsv']}
    for e,r in proposal.items():
        pair = [(int(e,16),int(r['end_exclusive'],16))]
        need(key(r) in approvals and physical[int(e,16)] == pair == current[int(e,16)], 'historic accepted getter drift')
    records, shape_changes = [], []
    census_counts = Counter()
    for e,spans in roots.items():
        if e not in envelopes:
            census_counts['outside'] += 1
            continue
        end = envelopes[e]['end']
        v = [excluded.get(e,{}).get('reason',''), holds.get(e,{}).get('first_hold',''), exposure.get(e,{}).get('reasons','')]
        need(any(v), 'prior hold dropped')
        records.append((e,*v,end))
        census_counts['/'.join('held' if f else 'clear' for f in v)] += 1
        if spans != [[int(e,16), int(end,16)]]:
            shape_changes.append((e, end, display(spans), sum(b-a for a,b in spans)-(int(end,16)-int(e,16))))
    output['historical.tsv'] = table('entry ranges proof exposure envelope', records)
    output['envelope-delta.tsv'] = table('entry old_end inclusive_ranges delta_bytes', shape_changes)
    summary.update(previous=census_counts, changes=Counter('larger' if r[-1]>0 else 'smaller' for r in shape_changes),
                   historical_approved=len(proposal), ranges_only=sorted(ranges.keys()-proof.keys()), proof_only=sorted(proof.keys()-ranges.keys()))
    return old, envelopes


def functions(data):
    owners = {}
    for r in rows(data):
        entry = int(r['entry_va'],16)
        spans = []
        for item in r['inclusive_ranges'].split(';'):
            a,b = item.split('-')
            spans.append((int(a,16), int(b,16)+1))
        need(entry not in owners and sum(b-a for a,b in spans)==int(r['body_byte_count']), 'owner extent')
        owners[entry] = spans
    return owners


def display(spans):
    return ';'.join(f'{lo:08x}-{hi-1:08x}' for lo,hi in spans)


def footprint(roots):
    span_set, coverage = [], {}
    for entry, spans in roots.items():
        last = 0
        for lo,hi in spans:
            need(last < lo < hi and 0x401000 <= lo < hi <= 0x8a37f7, 'fragment ordering')
            last = hi
            span_set.append((lo,hi,entry))
            for address in range(lo,hi):
                need(address not in coverage, 'shared held byte')
                coverage[address] = entry
        need(coverage.get(int(entry,16)) == entry, 'entry outside fragments')
    return sorted(span_set), coverage


def vacant(block, lo, hi):
    start,end,owner,kind = block
    need(start<=lo<hi<=end and owner == 0 and kind=='orphan', f'not inside orphan: {hex(lo)}')


def no_activation(fields, selected):
    need(all(v not in selected for v in fields), 'edge into/out of held bytes')


def physical(prog, owners, gaps, spans, coverage, output, summary):
    blocks = []
    for a,b,c,k,symbol in re.findall(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&([a-z]+)_([0-9a-f]{8})\},$',prog,re.M):
        lo,hi,owner = (int(n,16) for n in (a,b,c))
        need(lo==int(symbol,16) and lo<hi and ((not owner)==(k==b'orphan')), 'physical symbol')
        blocks.append((lo,hi,owner,k.decode()))
    owned = []
    subdivisions = 0
    for lo,hi,owner,_ in blocks:
        if not owner:
            continue
        if owned and owned[-1][1:] == (lo,owner):
            owned[-1] = (owned[-1][0],hi,owner)
            subdivisions += 1
        else:
            owned.append((lo,hi,owner))
    summary.update(owner_ranges=len(owned), adjacent_owner_subdivisions=subdivisions)
    need(owned==sorted((a,b,e) for e,ranges in owners.items() for a,b in ranges), 'function/physical cuts disagree')
    holes = [(int(r['start'],16),int(r['end_exclusive'],16)) for r in rows(gaps)]
    cursor = 0x401000
    for lo,hi in sorted(holes+[(a,b) for a,b,_,_ in blocks]):
        need(cursor==lo<hi, 'block/gap overlap or hole')
        cursor = hi
    need(cursor==0x8a37f7, 'incomplete text')
    starts = [b[0] for b in blocks]
    touched, sides, cuts, extent = Counter(), Counter(), [], {}
    for lo,hi,e in spans:
        block = blocks[bisect_right(starts,lo)-1]
        vacant(block,lo,hi)
        start,end,_,_ = block
        touched[(start,end)] += 1
        extent[lo] = (start,end)
        sides[('start' if start==lo else '-')+'/'+('end' if end==hi else '-')] += 1
        cuts.append((e,hex(lo),hex(hi),hex(start),hex(end)))
    output['fragments.tsv'] = table('entry lo hi start end',cuts)
    proj_edges = prog.split(b'> edges{{\n',1)[1]
    edges = re.findall(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),\d+,(0x[0-9a-f]+),(0x[0-9a-f]+))?\},$',proj_edges,re.M)
    need(len(edges)==int(re.search(rb'array<CallEdge,(\d+)> edges',prog)[1]) and len(proj_edges.split(b'}};',1)[0].splitlines())==len(edges), 'edge count')
    for coordinates in edges:
        no_activation((int(v,16) for v in coordinates if v), coverage)
    summary['typed_frames'] = sum(bool(t[-1]) for t in edges)
    summary.update(blocks=len(blocks), owners=len(owners), physical_orphans=sum(not o for _,_,o,_ in blocks),
                   physical_unowned_bytes=sum(z-a for a,z,o,_ in blocks if not o), edges=len(edges), touched=len(touched),
                   touched_bytes=sum(b-a for a,b in touched), fragments_per_block=Counter(touched.values()), cuts=sides)
    return extent


def exact_case(pc, r, lines):
    line = int(r['line'])
    kind, va = r['kind'], hex(pc)
    need(not r['owner'] and r['va']==va and kind in ('native','branch','ret','stop'), 'held case changed class or owner')
    need(lines[line-1]==f'case {va}:'.encode() and lines[line]==f"// guest {va} size={r['size']} ops={r['ops']} kind={kind}".encode(), 'source coordinate')
    text = lines[line+1].decode('ascii')
    if kind == 'stop':
        need(text.startswith(f'''return stop({va},"{r['mnemonic']}","{r['reason']}");'''), 'stop statement drift')
    elif kind == 'branch':
        need(text.startswith(f"return branch(0x0,{r['target']},"), 'branch cut drift')
    elif kind == 'ret':
        need(text.startswith(f'return ret(m,{va},'), 'ret coordinate')
    else:
        need(text.startswith('op_') and '(m,'+va in text, 'native coordinate')


def advance(cursor, end, pc, size):
    need(cursor==pc and pc<pc+size<=end, 'site gap/overlap or boundary straddle')
    return pc+size


def cases(read_review, read_source, roots, targets, packets, spans, coverage, extent, output, summary):
    active = {}
    for domain in ('methods','helpers','mixed'):
        for r in rows(read_review(domain+'/sites.tsv')):
            no_activation(range(int(r['va'],16), int(r['va'],16)+int(r['size'])),coverage)
    sources = defaultdict(list)
    for (pc,size,form,ops),_,_ in packets:
        sources[pc & ~0xffff].append((pc,size,form,len(ops)))
    for band, expected in sources.items():
        lines = read_source(f'generated/bands/{band:08x}.cpp').splitlines()
        found = []
        for r in rows(read_review(f'bands/{band:08x}.tsv')):
            pc = int(r['va'],16)
            if pc in coverage:
                exact_case(pc, r, lines)
                found.append((pc,int(r['size']),r['mnemonic'],int(r['ops'])))
                active[pc] = r
        need(found == expected, 'site/packet mismatch')
    for name in ('services','switches'):
        no_activation((int(r['va' if name=='services' else 'pc'],16) for r in rows(read_review(name+'.tsv'))),coverage)
    counts = defaultdict(Counter)
    stops = Counter()
    ledger = []
    for lo,hi,e in spans:
        cursor = lo
        while cursor < hi:
            r = active[cursor]
            c = counts[e]
            c['rows'] += 1
            c['bytes'] += int(r['size'])
            c['ops'] += int(r['ops'])
            c[r['kind']] += 1
            if r['kind']=='stop':
                stops[r['mnemonic']+'/'+r['reason']] += 1
            if r['kind']=='branch':
                need(r['target'] and int(r['target'],16) in active and coverage[int(r['target'],16)]==e, 'literal branch beyond fragment union')
            ledger.append((e,hex(extent[lo][0]),r['va'],r['line'],r['size'],r['ops'],r['mnemonic'],r['kind'],r['target'],r['reason']))
            cursor = advance(cursor,hi,int(r['va'],16),int(r['size']))
    need(len(ledger)==len(active)==len(packets), 'incomplete case ledger')
    projection = []
    for e,sp in roots.items():
        pc = int(e,16)
        need(pc in active and targets[e]['active']==active[pc]['line'], 'root not exact case')
        need(not any(targets[e][field] for field in ('owner','methods','helpers','mixed')), 'active owner or detached root')
        projection.append((e,display(sp),*(counts[e][k] for k in ('rows','bytes','ops','native','branch','ret','stop'))))
    output['cases.tsv'] = table('entry physical_start pc line size ops mnemonic kind target reason',ledger)
    output['orphans.tsv'] = table('entry ranges rows bytes ops native branch ret stops',projection)
    summary.update(cases=sum(counts.values(),Counter()), refusals=stops, fragments=len(spans), roots=len(roots))


def check_catalog(old, post, expected):
    need({k:v for k,v in old.items() if k!='files'}=={k:v for k,v in post.items() if k!='files'}, 'authority/catalog drift')
    names = old['files'].keys() | {'orphans.tsv','contacts.tsv'}
    need(post['files'].keys()==names and all(post['files'][k]==v for k,v in old['files'].items() if k!='query.py'), 'baseline review drift')
    need(post['files']['orphans.tsv']==digest(expected), 'orphan projection drift')


def audit(args):
    need((args.baseline_sha,args.trial_sha)==(BASE,TRIAL), 'wrong baseline/trial')
    runs = args.root/'runs'
    catalog = json.loads(pinned(args.baseline/'review/catalog.json',BASE))
    manifest = json.loads(pinned(args.baseline/'source-manifest.json',SOURCE))
    need(catalog['runtime_authority'] is False and catalog['observed_gameplay'] is False and catalog['source_manifest']==SOURCE and catalog['files']['targets.tsv']==TARGETS, 'baseline authority')
    def review(name):
        return pinned(args.baseline/'review'/name,catalog['files'][name])
    def source(name):
        return pinned(args.baseline/name,manifest['files'][name])
    data = json.loads(pinned(args.trial/'index.json',TRIAL))
    need(data['read_only'] is True and data['authorized'] is False and not data['held'] and data['targets']==TARGETS and data['catalog']==BASE and data['image']==IMAGE, 'trial authority')
    packets = list(map(json.loads,pinned(args.trial/'packets.jsonl',data['packets']).splitlines()))
    need(len(packets)==data['rows'], 'trial row count')
    roots = dict(sorted(data['ranges'].items(),key=lambda pair:int(pair[0],16)))
    labels = list(rows(review('labels.tsv')))
    targets = {r['target']:r for r in rows(review('targets.tsv'))}
    need({r['target'] for r in labels}==targets.keys() and {e for e,t in targets.items() if t['status']=='unowned'}==roots.keys(), 'target projection')
    summary, output = {}, {}
    owners = functions(review('functions.tsv'))
    old, envelopes = historical(runs,roots,owners,output,summary)
    roles(runs,pinned(args.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE),labels,targets,roots,old,envelopes,output,summary)
    spans, coverage = footprint(roots)
    extent = physical(source('generated/program.cpp'),owners,review('gaps.tsv'),spans,coverage,output,summary)
    cases(review,source,roots,targets,packets,spans,coverage,extent,output,summary)
    if args.post:
        post = json.loads(pinned(args.post/'review/catalog.json',args.post_sha))
        check_catalog(catalog,post,output['orphans.tsv'])
        pinned(args.post/'source-manifest.json',SOURCE)
        for name,pin in post['files'].items():
            pinned(args.post/'review'/name,pin)
        for name,pin in manifest['files'].items():
            pinned(args.post/name,pin)
        summary['post'] = args.post_sha
    summary['artifacts'] = {k:digest(v) for k,v in output.items()}
    return output, summary


def controls():
    rejected = []
    def reject(name, fn, *args):
        try:
            fn(*args)
        except ValueError:
            rejected.append(name)
        else:
            raise AssertionError(name)
    label = ('x','2','s','n','setter_diagnostic','0x1','0x12')
    alias = ('x','3','s','other','setter_diagnostic','0x1','0x16')
    compare_labels([alias,label],[label,alias])
    reject('dropped alias',compare_labels,[label],[label,alias])
    reject('duplicate alias',compare_labels,[alias,label,label],[label,alias])
    reject('promoted diagnostic',compare_labels,[(*label[:4],'setter',*label[5:])],[label])
    reject('veto also accepted',witness_state,alias,{alias},{alias})
    reject('other witness borrowed',witness_state,alias,{label},set())
    check_literal(b'\x77\x12\x34\x56\x78',1,0x78563412)
    reject('wrong witness byte',check_literal,b'\x77\x12\x34\x56\x78',0,0x78563412)
    windows = [[0x403050,0x40305a],[0x403060,0x40307c]]
    _,seen = footprint({'0x403054':windows})
    need(0x403059 in seen and 0x40305a not in seen and 0x403060 in seen, 'fragment fence')
    reject('shared',footprint,{'0x403054':windows,'0x40305b':[[0x403059,0x40305c]]})
    reject('entry in gap',footprint,{'0x40305b':windows})
    reject('unsorted',footprint,{'0x403054':windows[::-1]})
    reject('changed historic span',pass_geometry,'0x403050',windows,'0x40307c')
    vacant((10,40,0,'orphan'),20,30)
    reject('owner',vacant,(10,40,12,'fn'),20,30)
    reject('straddle end',vacant,(10,40,0,'orphan'),20,41)
    reject('straddle start',vacant,(10,40,0,'orphan'),9,20)
    reject('interior edge',no_activation,(0,0x403056,0),seen)
    reject('second span resume',no_activation,(0,0,0x403070),seen)
    reject('site overlap',advance,8,11,7,2)
    reject('site straddle',advance,8,11,8,4)
    reject('site gap',advance,8,11,9,2)
    before = {'authority':False,'files':{'labels.tsv':'pin','query.py':'q'}}
    after = {'authority':False,'files':{**before['files'],'contacts.tsv':'c','orphans.tsv':digest(b'example')}}
    check_catalog(before,after,b'example')
    reject('authority',check_catalog,before,dict(after,authority=True),b'example')
    reject('orphan edit',check_catalog,before,after,b'examplE')
    reject('role edit',check_catalog,before,dict(after,files={**after['files'],'labels.tsv':'changed'}),b'example')
    return rejected


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    parser.add_argument('--baseline',type=Path,default=Path('runs/sho-readable-913311e/project'))
    parser.add_argument('--baseline-sha',default=BASE)
    parser.add_argument('--trial',type=Path,default=Path('runs/sho-unowned-scopes-913311e/trial'))
    parser.add_argument('--trial-sha',default=TRIAL)
    parser.add_argument('--post',type=Path)
    parser.add_argument('--post-sha')
    parser.add_argument('--emit',action='store_true')
    parser.add_argument('--controls',action='store_true')
    args = parser.parse_args()
    if bool(args.post)!=bool(args.post_sha) or args.post and args.emit:
        parser.error('post needs --post and --post-sha; --emit is preflight only')
    if args.controls:
        print(json.dumps(controls()))
        return
    output, summary = audit(args)
    summary['negatives'] = controls()
    body = json.dumps(summary,sort_keys=True,indent=2)+'\n'
    if args.emit:
        output['evidence.json'] = body.encode('ascii')
        for name,buf in output.items():
            Path(__file__).with_name(name).write_bytes(buf)
    print(body,end='')


if __name__ == '__main__':
    main()
