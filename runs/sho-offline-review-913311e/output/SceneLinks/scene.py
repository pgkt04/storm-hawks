"""Static W1 script records -> W48 labels -> independently enumerated W45 cut paths.
No imported kit code. Paths are literal label sequences, never instruction semantics.
"""
import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict, deque
import csv
from functools import lru_cache
from hashlib import sha256
import io
import json
from pathlib import Path
import re

W48 = 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
W45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
W1 = {
    'BindingIndex/bindings_ext.tsv': 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8',
    'ApiReach/route.tsv': '47ab5e647be1e6234ad882aadeb914995aad12ab8c05c5cf6e1d63554349054d',
    'ApiReach/sites.tsv': 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627',
    'ApiReach/scopes.tsv': 'd02e2592e6428120c61878b92cd6a69e7ba2f63aaaaf100a6fc888dc290077f1',
    'ApiReach/calls.tsv': '4fca05bb4e2f22a131f3ec6e9e77ac10ff23d0f2af8aec2bd993e41f3fa319d6',
}


def need(cond, reason):
    if not cond:
        raise ValueError(reason)


def digest(raw):
    return sha256(raw).hexdigest()


def canonical(value):
    return (json.dumps(value, sort_keys=True, separators=(',', ':'))+'\n').encode('ascii')


def read(path, expected):
    data = path.read_bytes()
    need(digest(data) == expected, str(path))
    return data


def rows(raw):
    return list(csv.DictReader(io.StringIO(raw.decode('utf-8-sig')), delimiter='\t'))


def index(items, key):
    result = {key(x): x for x in items}
    need(len(result) == len(items), 'ambiguous physical key')
    return result


def record(r):
    return r['script'], r['record_file_offset']


def binding(r):
    return r['module'], r['member']


def exports_for(exports):
    by_name = {}
    labels = []
    for ordinal, r in enumerate(exports, 2):
        need(binding(r) not in by_name, 'ambiguous export')
        by_name[binding(r)] = (str(ordinal), r)
        roles = [(r['kind'], r['target_va'])]
        if r['tp_new']:
            need(r['kind'] == 'type', 'non-type constructor')
            roles.insert(0, ('tp_new', r['tp_new']))
        for role, target in roles:
            labels.append(dict(source='exports', line=str(ordinal), scope=r['module'], name=r['member'],
                               role=role, target=target, witness=r['registration_va']))
    return by_name, labels


def reference(r, ordinal, by_name):
    line, item = by_name.get(binding(r), ('', {}))
    fields = ('extended_kind', 'extended_target_va', 'tp_new', 'registration_va')
    need(tuple(r[k] for k in fields) == (item.get('kind', 'unknown'), item.get('target_va', ''),
         item.get('tp_new', ''), item.get('registration_va', '')), 'registration or target mismatch')
    prior = item if item.get('in_wave0') == '1' else {}
    need((r['W0_role'], r['W0_candidate_va'], r['W0_registrar_va']) ==
         (prior.get('kind', 'unknown'), prior.get('target_va', ''), prior.get('registrar_va', '')),
         'prior registrar mismatch')
    return dict(source_line=ordinal, export_line=line, **{k: r[k] for k in (
        'script', 'qualified_scope', 'line', 'record_file_offset', 'spelling', 'member_offset',
        'call_offset', 'candidate_phases')})


def route_rows(route, calls):
    seeds = {}
    for line, r in enumerate(route, 2):
        for pair in r['offset_target_pairs'].split(';'):
            offset, target = pair.split(':', 1)
            call = calls.get((record(r), offset))
            need(call and call['target'] == target, 'route call identity')
        parts = r['candidate_phases'].split(';')
        phase = min((s for s in parts if s[:2].isdigit()), default=None)
        if not phase:
            phase = 'shared' if any(s.startswith('shared_') for s in parts) else 'alternative'
        if record(r) not in seeds:
            seeds[record(r)] = dict(script=r['script'], record_file_offset=r['record_file_offset'],
                                    qualified_scope=r['qualified_scope'], review_phase=phase, evidence=[])
        seeds[record(r)]['evidence'].append(dict(line=line, candidate_phases=parts,
            offset_target_pairs=r['offset_target_pairs'], review_context=r['review_context']))
    ordered = sorted(seeds.values(), key=lambda s: (s['review_phase']=='alternative', s['review_phase']))
    return [dict(rank=i, **r) for i, r in enumerate(ordered, 1)]


def script_inputs(root, base, startup, labels):
    source = root/'runs/sho-wave1-913311e/output'
    data = {name: read(source/name, pin) for name, pin in W1.items()}
    need(data['ApiReach/sites.tsv'] == base('uses.tsv'), 'different source site bytes')
    exports = rows(data['BindingIndex/bindings_ext.tsv'])
    route, sites, scopes, call_rows = (rows(data[f'ApiReach/{name}.tsv']) for name in ('route','sites','scopes','calls'))
    by_name, generated = exports_for(exports)
    need(generated == [r for r in labels if r['source']=='exports'], 'literal export records')
    records = index(scopes, record)
    calls = index(call_rows, lambda r: (record(r), r['call_offset']))
    for r in call_rows:
        need(0<=int(r['call_offset'])<int(records[record(r)]['code_bytes']), 'call outside script record')
    for group in (sites, route, call_rows):
        for row in group:
            scope = records[record(row)]
            need(all(row[c]==scope[c] for c in ('qualified_scope', 'candidate_phases')), 'script identity')
    index(sites, lambda r: (record(r), r['member_offset']))
    direct = Counter(binding(x) for x in sites if x['origin']=='W0')
    need(all(str(direct[binding(x)]) == x['direct_script_sites'] for x in exports), 'direct site counts')
    refs = []
    for i, r in enumerate(sites, 2):
        need(all(0<=int(r[k])<int(records[record(r)]['code_bytes']) for k in ('load_offset','member_offset')), 'use outside script record')
        if r['call_offset']:
            need(calls[record(r), r['call_offset']]['target'] == r['spelling'], 'site call spelling')
        refs.append(reference(r, i, by_name))
    expected = [dict(source_line=str(x['source_line']), export_line=x['export_line']) for x in refs]
    need(expected == rows(base('refs.tsv')), 'reference ordinals')
    seeds = route_rows(route, calls)
    need(seeds == startup['script_review'], 'script review grouping')
    used_records = set(map(record,sites))
    scene_scopes = {'EnterOfflineWorld','PlayerAvatar.enterWorld','CharSelection.click_done',
                    '_spawnAvatarInNewSpace','RaceInfo._setup','RaceInfo.beginSolo','RaceInfo.prepare',
                    'RaceInfo.restorePlayerAndExit'}
    scene = [dict(r,original_line=n) for n,r in enumerate(call_rows,2) if r['qualified_scope'] in scene_scopes]
    anchors = defaultdict(list)
    for r in scene:
        anchors[(record(r),r['qualified_scope'],r['candidate_phases'])].append(r['call_offset']+':'+r['target'])
    joined = [dict(call=calls[record(r),r['call_offset']],source_line=n) for n,r in enumerate(sites,2) if r['call_offset']]
    proof = dict(uses=sites,refs=expected,joined_calls=joined,route=route,scene_call_rows=scene,
                 contexts=[s for s in scopes if record(s) in used_records])
    return sites, refs, seeds, proof, dict(script_records=len(records), call_records=len(calls),
        scene_calls=len(scene),scene_records=[dict(script=key[0],record_file_offset=key[1],qualified_scope=scope,
            candidate_phases=phases,anchors=items) for (key,scope,phases),items in anchors.items()],
        exports=len(exports), export_roles=len(generated), anchored_uses=sum(bool(x['call_offset']) for x in refs),
        route_rows=len(route), route_records=len(seeds), route_calls=sum(len(r['offset_target_pairs'].split(';')) for r in route),
        records_with_uses=len(used_records), route_records_with_uses=len(used_records & set(map(record, route))))


# The record index is keyed only by physical labels. No source from the kit is imported.
def site_index(raw, tables):
    starts, offsets = array('I'), array('I')
    header = raw[:raw.index(b'\n')].decode('ascii').split('\t')
    stream = io.BytesIO(raw)
    stream.readline()
    cursor = stream.tell()
    for line in stream:
        starts.append(int(line[:line.index(b'\t')], 16))
        offsets.append(cursor)
        cursor += len(line)
    offsets.append(cursor)
    cases = {int(t['pc'], 16): [int(v, 16) for v in t['targets'].split(',')] for t in tables}

    @lru_cache(maxsize=65536)
    def lookup(address):
        i = bisect_left(starts, address)
        if i == len(starts) or starts[i] != address:
            return None
        fields = raw[offsets[i]:offsets[i+1]].decode('utf-8').rstrip('\r\n').split('\t')
        row = dict(zip(header, fields, strict=True))
        if row['kind']=='switch':
            row['targets'] = cases[address]
        return row
    return lookup


PARENTS = {
    0x403739: {0x404085:0x403f70, 0x404e56:0x404e00}, 0x404204:{0x404880:0x4046d0},
    0x7b2495: {0x622119:0x622070}, 0x7b2822:{0x62212f:0x622070},
    **{v:{0x694e24:0x694ce9} for v in (0x4014fb, 0x401531, 0x4015e8, 0x4016c4)},
    **{v:{0x401600:0x4014b0} for v in (0x42b3c5, 0x42b3cb)},
    **{v:{0x88f112:0x88f100, 0x42f1a3:0x42f170} for v in (0x623e3e, 0x623e4f)},
}
OUTER = {0x694e24: (), 0x401600: ((0x694e24,0x694ce9),),
         0x42f1a3: ((0x694e24,0x694ce9),(0x401611,0x4014b0)),
         0x62212f: ((0x6237e6,0x6236e0),(0x623572,0x6234c0))}
TWO_EDGES = set('JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ'.split())


def parent_ok(site, frames, get):
    va = int(site['va'], 16)
    if va == 0x68b5d2:
        if len(frames)<2:
            return False
        chain = ((frames[-2]-5, frames[-2]-10), (frames[-1]-5, frames[-1]-75))
        destination = '0x68b550'
    else:
        if not frames or frames[-1]-5 not in PARENTS[va]:
            return False
        call = frames[-1]-5
        chain = OUTER.get(call, ()) + ((call, PARENTS[va][call]),)
        if call in OUTER and call != 0x62212f and len(frames)!=len(chain):
            return False
        destination = site['owner']
    if tuple(c+5 for c, _ in chain) != frames[-len(chain):]:
        return False
    for c, owner in reversed(chain):
        src = get(c)
        if not src or (src['kind'], src['size'], src['owner'], src['target']) != ('call','5',hex(owner),destination):
            return False
        destination = hex(owner)
    return True


def frontier(address, get, policy, cap=2000, visited=None, depth=32):
    start = (int(address, 16), ())
    need(cap>0 and depth>0, 'nonpositive graph bound')
    first = get(start[0])
    need(first and first['owner']==address, 'not an entry root')
    queue = deque([start])
    links = {start:None}
    limits, stops = Counter(), {}
    while queue:
        key = queue.popleft()
        pc, stack = key
        r = get(pc)
        kind, op = r['kind'], r['mnemonic']
        nxt = pc + int(r['size'])
        target = int(r['target'], 16) if r['target'] else None
        marker = policy.get(pc)

        def path():
            node = key
            labels = []
            while node is not None:
                labels.append(hex(node[0]))
                node = links[node]
            labels.reverse()
            return labels

        def cut(cause, dest=None, reason=None):
            identity = pc, cause, dest
            if identity not in stops:
                points = path()
                out = dict(r, steps=len(points)-1, path=points, cause=cause,
                           destination=None if dest is None else hex(dest),
                           checkpoint=marker['id'] if marker else None, pending_resumes=list(map(hex,stack)))
                if reason:
                    out['reason'] = reason
                stops[identity] = out

        if marker and visited is not None and pc not in visited:
            visited[pc] = len(path())-1
        edges = []
        if marker and marker['if_presented']!='reached':
            cut('policy-'+marker['if_presented'])
        elif kind=='stop':
            cut('emitted-stop')
        elif (kind,op)==('native','RDTSC'):
            cut('missing-cpu-feature', reason='guest timestamp counter absent')
        elif kind=='initializer':
            if (pc,target,nxt)==(0x694d78,0x695734,0x694d7d):
                edges.append(('call',0x694ec8,stack+(nxt,)))
            else:
                cut('unknown-table',target)
        elif kind=='ret':
            if stack:
                if (pc,stack[-1])==(0x694fa9,0x694d7d):
                    edges.append(('call',0x6958aa,stack))
                edges.append(('resume',stack[-1],stack[:-1]))
        elif ((kind in ('service','bind','invoke') and pc in PARENTS) or
              (kind=='service' and pc==0x68b5d2)) and not parent_ok(r,stack,get):
            pair = pc==0x68b5d2
            why = ('requires paired constructor callers and retired first scalar' if pair else
                   'requires caller '+' or '.join(map(hex,PARENTS[pc])))
            cut('missing-parent' if len(stack)<(2 if pair else 1) else 'wrong-parent', reason=why)
        elif kind in ('service','native','data','bind','invoke'):
            edges.append(('fallthrough',nxt,stack))
        elif kind=='switch':
            edges.extend(('branch',v,stack) for v in r['targets'])
        elif target is None and kind in ('call','branch'):
            cut('indirect-'+kind)
        elif kind=='call':
            edges.append(('call',target,stack+(nxt,)))
        elif kind=='branch':
            if op.upper() in TWO_EDGES:
                edges.extend((('fallthrough',nxt,stack), ('branch',target,stack)))
            elif op.upper()=='JMP':
                edges.append(('branch',target,stack))
            else:
                cut('unknown-branch-form')
        else:
            raise ValueError(kind)
        for transfer, dest, context in edges:
            other = get(dest)
            if not other:
                cut('unlisted-'+transfer,dest)
            elif transfer=='call' and other['owner']!=hex(dest):
                cut('not-function-entry',dest)
            elif transfer in ('branch','fallthrough') and r['owner']!=other['owner'] and not (
                    transfer=='branch' and op=='JMP' and other['owner']==hex(dest)):
                cut('cross-owner-'+transfer,dest)
            elif (dest,context) not in links:
                if len(context)>depth:
                    limits['depth'] += 1
                elif len(links)>=cap:
                    limits['states'] += 1
                else:
                    links[dest,context] = key
                    queue.append((dest,context))
    ranked = sorted(stops.values(),key=lambda x:(x['steps'],int(x['va'],16),x['cause']))
    return dict(states=len(links), max_states=cap, max_depth=depth, truncated=bool(limits), cut_edges=dict(limits),
                first_stops=[dict(rank=i, **r) for i,r in enumerate(ranked,1)])


def startup_review(checkpoints, lookup, original):
    policy = index([x for x in checkpoints if x['image']=='sho'], lambda r:int(r['primary_va'],16))
    visited = {}
    need(original['entry_va']=='0x694faa', 'startup entry')
    entry = frontier(original['entry_va'], lookup, policy, 50000, visited)
    def plain(stops):
        return [{k:v for k,v in stop.items() if k!='path'} for stop in stops]
    need(dict(entry, first_stops=plain(entry['first_stops']))==original['frontier'], 'entry frontier')
    records = []
    for i,r in enumerate(sorted(checkpoints,key=lambda c:c['phase']!='startup'),1):
        va = int(r['primary_va'],16)
        item = dict(r,rank=i,mapping='other-image')
        if r['image']=='sho':
            item.update(site=lookup(va),mapping='listed' if lookup(va) else 'unlisted')
            if va in visited:
                item.update(entry_walk_steps=visited[va])
        records.append(item)
    need(original['checkpoint_review']==records, 'checkpoint identity')
    phases = dict(crt='0x694ce9', winmain='0x4014b0', config='0x42b310', app='0x42f170', devices='0x426650',
                  scripts='0x42f830', entities='0x47eb70', personality='0x42c040', main_loop='0x42acf0')
    lineage = {'entry':dict(entry=original['entry_va'], **entry)}
    for (name,va), expected in zip(phases.items(), original['native_review'], strict=True):
        full = frontier(va,lookup,policy)
        cuts = full['first_stops']
        need(expected==dict(name=name, entry=va, review_only=True, states=full['states'], truncated=full['truncated'],
             first_stops=plain(cuts[:8]), stop_count=len(cuts)), 'startup phase '+name)
        lineage[name] = dict(entry=va, **full)
    return policy, lineage


def classify(labels, locators, functions, gaps, get):
    owners = {hex(int(x['entry_va'],16)) for x in functions}
    regions = sorted((int(g['start'],16),int(g['end_exclusive'],16)) for g in gaps)
    starts = [a for a,b in regions]
    roles = defaultdict(set)
    for row in labels:
        roles[row['target']].add(row['role'])
    need(roles.keys()==locators.keys(), 'label target universe')
    status = {}
    for va, group in roles.items():
        pos = int(va,16)
        literal = get(pos)
        i = bisect_right(starts,pos)-1
        gap = i>=0 and pos<regions[i][1]
        if 'type' in group:
            need(group=={'type'} and not literal and not gap and va not in owners, 'type/code collision')
            label = 'data'
        elif va in owners:
            need(literal and literal['owner']==va and not gap, 'original function entry')
            label = 'entry'
        elif literal:
            need(not literal['owner'] and not gap, 'named nonentry with owner')
            label = 'unowned'
        else:
            need(gap, 'missing physical extent')
            label = 'gap'
        row = locators[va]
        need((row['status'], row['owner'], bool(row['active']), any(row[d] for d in ('methods','mixed','helpers')))==
             (label, va if label=='entry' else '', bool(literal), label=='gap'), 'status or location mismatch')
        status[va] = label
    return status


DOMAINS = ('active','methods','helpers','mixed')
OP = re.compile(r'\b(op_[A-Za-z0-9_]+_[a-f0-9]{16})\(m,([^,()]+)((?:,[^,()]+)*)\)')


def source_rows(base, code, addresses, lookup):
    by_domain = {d:{} for d in DOMAINS}
    def add(domain, path, lines, row):
        va = row['va']
        line = int(row['line'])
        need(lines[line-1]==f'case {va}:' and lines[line]==f"// guest {va} size={row['size']} ops={row['ops']} kind={row['kind']}", 'physical statement '+va)
        item = dict(row,line=line,path=path,statement=lines[line+1])
        symbol = OP.search(item['statement'])
        if symbol:
            need(symbol[2]==va,'operation site')
            item.update(symbol=symbol[1], operands=symbol[3].split(',')[1:])
        by_domain[domain][va]=item
    bands = defaultdict(set)
    for v in addresses:
        if lookup(int(v,16)):
            bands[int(v,16)>>16].add(v.encode('ascii'))
    for band,wanted in sorted(bands.items()):
        name = f'bands/{band:04x}0000'
        path = 'generated/'+name+'.cpp'
        lines = code(path).decode('ascii').splitlines()
        stream = io.BytesIO(base(name+'.tsv'))
        header = stream.readline().decode('ascii').rstrip().split('\t')
        for raw in stream:
            if raw[:raw.index(b'\t')] not in wanted:
                continue
            r = dict(zip(header,raw.decode('ascii').rstrip('\n').split('\t'),strict=True))
            original = lookup(int(r['va'],16))
            need(all(original[k]==r[k] for k in header[:-1]), 'changed case')
            add('active',path,lines,r)
    for d in DOMAINS[1:]:
        path = d+'/review.cpp'
        lines = base(path).decode('ascii').splitlines()
        for loc, site in zip(rows(base(d+'/locations.tsv')),rows(base(d+'/sites.tsv')),strict=True):
            need(loc['pc']==site['va'] and not site['owner'], 'detached source identity')
            if loc['pc'] in addresses:
                add(d, 'review/'+path,lines,dict(site,packet=loc['entry'],line=loc['line']))
    wanted = {(d,x['symbol']) for d,data in by_domain.items() for x in data.values() if 'symbol' in x}
    files = defaultdict(list)
    for kernel in rows(base('kernels.tsv')):
        if (kernel['domain'],kernel['symbol']) in wanted:
            files[kernel['path']].append(kernel)
    symbols = {}
    for path, kernels in files.items():
        lines = (base(path[7:]) if path.startswith('review/') else code(path)).decode('ascii').splitlines()
        for kernel in kernels:
            first,last = int(kernel['line']),int(kernel['end'])
            need(kernel['symbol']+'(' in lines[first-1] and lines[last-1]=='}', 'operation body receipt')
            symbols[kernel['domain'],kernel['symbol']]=dict(kernel,line=first,end=last,source='\n'.join(lines[first-1:last]))
    need(symbols.keys()==wanted,'operation coverage')
    return by_domain,symbols


def split(addresses, statuses, graphs):
    included, excluded = {}, {}
    for va in addresses:
        status = statuses.get(va,'unnamed')
        if status=='entry':
            included[va] = graphs[va]
        else:
            need(va not in graphs, 'ineligible report')
            excluded[va] = status
    return included,excluded


class Selection:
    def __init__(self,labels,sites,refs):
        self.by_name = defaultdict(list)
        self.by_va = defaultdict(list)
        self.by_export = defaultdict(list)
        self.by_scope = defaultdict(list)
        self.unknown = defaultdict(list)
        self.by_record = defaultdict(list)
        self.by_ref = defaultdict(list)
        for n,row in enumerate(labels):
            self.by_name[row['scope']+'.'+row['name']].append(row)
            self.by_va[row['target']].append(row)
            if row['source']=='exports':
                self.by_export[row['line']].append((n,row))
        for site,ref in zip(sites,refs,strict=True):
            self.by_scope[site['qualified_scope']].append(ref)
            self.by_record[record(site)].append(ref)
            if ref['export_line']:
                self.by_ref[ref['export_line']].append(ref)
            else:
                self.unknown['.'.join(binding(site))].append(ref)

    def roles(self,refs):
        lines = {x['export_line'] for x in refs if x['export_line']}
        return [r for i,r in sorted(pair for line in lines for pair in self.by_export[line])]

    def select(self,kind,value):
        if kind=='scope':
            refs = self.by_scope.get(value,[])
            labels = self.roles(refs)
        else:
            labels = (self.by_va if kind=='va' else self.by_name).get(value,[])
            keys = {r['line'] for r in labels if r['source']=='exports'}
            refs = [u for key in keys for u in self.by_ref.get(key,())]
            if kind=='name':
                refs.extend(self.unknown.get(value,()))
            refs.sort(key=lambda x:x['source_line'])
        need(labels or refs or kind=='va','no exact selection')
        addresses = {x['target'] for x in labels}
        if kind=='va':
            addresses.add(value)
        return labels,refs,sorted(addresses,key=lambda v:int(v,16))


def reader(base,selection,locators,statuses,graphs,sources,symbols):
    services = rows(base('services.tsv'))
    switches = rows(base('switches.tsv'))
    mixed = rows(base('mixed/tables.tsv'))
    origins = rows(base('helpers/origins.tsv'))
    def query(kind,value,uses=False):
        labels,refs,addresses = selection.select(kind,value)
        found,excluded = split(addresses,statuses,graphs)
        cuts = {x['va'] for graph in found.values() for x in graph['first_stops']}
        cases = [dict(sources[d][v],domain=d) for d in DOMAINS for v in addresses if v in sources[d]]
        symbols_needed = {(r['domain'],r['symbol']) for r in cases if 'symbol' in r}
        defs = [symbols[key] for key in sorted(symbols_needed,key=lambda k:(DOMAINS.index(k[0]),k[1]))]
        response = dict(scope='static source only',linked_index=W45,runtime_authority=False,observed_gameplay=False,
            labels=labels,references=len(refs),unresolved=[r for r in refs if not r['export_line']],
            targets=[locators[v] for v in addresses if v in locators],cases=cases,definitions=defs,
            frontiers=found,excluded=excluded,frontier_sources={v:sources['active'][v] for v in cuts})
        if kind=='va':
            need(cases or response['targets'],'not an exact address')
        if uses or kind=='scope':
            response['uses'] = [r for r in refs if r['export_line']]
        for table,out,key,label,attr in ((services,'services','va','service','kind'),(switches,'switches','pc','switch','kind'),
                                         (mixed,'held_tables','pc','mixed','domain')):
            points = {x['va'] for x in cases if x[attr]==label}
            if points:
                response[out] = [r for r in table if r[key] in points]
        held = {(x['domain'],x['va']) for x in cases if x['domain'] in ('methods','helpers')}
        if held:
            response['held_calls'] = [r for r in origins if ('methods' if r['layer']=='43' else 'helpers',r['pc']) in held]
        return response
    return query


FOCUS = {
    'scope': ('EnterOfflineWorld','RaceInfo._setup','_spawnAvatarInNewSpace','PlayerAvatar.enterWorld','start','<module>',
              'ConnectionManager.makeScene','CharSelection.__init__','Avatar.enterWorld','WorldMode.__init__','enterGame'),
    'name': ('BigWorld.cancelCallback','BigWorld.player','Physics.teleport','BigWorld.FullScreenApsectRatio',
             'Math.Vector3','Math.Vector3.tp_new','BigWorld.Entity','BigWorld.FootTrigger','BigWorld.createSpace',
             'BigWorld.serverTime','BigWorld.stime','BigWorld.dcursor','BigWorld.disconnect','BigWorld.changeFullScreenAspectRatio'),
    'va': ('0x660ef0','0xa135c8','0x694faa','0x431f50','0x432030','0x81f1e0','0x44ff10','0x43d430','0x44cb70','0x694d41'),
}


def fixture_matrix(selection,query):
    result = {}
    hashes = {}
    for kind,options in (('scope',set(selection.by_scope)),('name',set(selection.by_name)|set(selection.unknown)),
                         ('va',set(selection.by_va)|set(FOCUS['va']))):
        need(set(FOCUS[kind])<=options,'missing fixture selector: '+str(set(FOCUS[kind])-options))
        hashes[kind] = {}
        for value in sorted(options):
            expected = query(kind,value)
            hashes[kind][value] = digest(canonical(expected))
            if value in FOCUS[kind]:
                flags = ['--'+kind,value,'--frontier']
                result[tuple(flags)] = expected
                if kind!='scope':
                    result[tuple(flags+['--uses'])] = query(kind,value,True)
    return result,hashes


def compare_peer(folder,fixtures,graphs,proof):
    evidence = json.loads((folder/'evidence.json').read_bytes())
    for key,expected in proof.items():
        other = evidence[key]
        if key=='contexts':
            # The script context set has no reader presentation order.
            expected = sorted(expected,key=canonical)
            other = sorted(other,key=canonical)
        need(canonical(expected)==canonical(other),'different peer '+key)
    peer = json.loads((folder/'fixtures.json').read_bytes())
    need(canonical(graphs)==canonical(peer['reports']), 'different peer graphs')
    need(len({tuple(item['argv']) for item in peer['cases']})>=34,'paired selector coverage')
    for item in peer['cases']:
        expected = fixtures[tuple(item['argv'])]
        compared = dict(item['prior'], excluded=item['excluded'], frontiers={v:peer['reports'][v] for v in item['frontier_keys']})
        compared['frontier_sources'] = item['frontier_sources']
        need(canonical(expected)==canonical(compared),
             'different peer selector '+str(item['argv']))
    return dict(exact_reports=len(graphs),matched_selectors=len(peer['cases']),
                distinct_cut_sources=len({v for item in peer['cases'] for v in item['frontier_sources']}),
                matched_receipts={k:len(v) for k,v in proof.items() if k!='entry'},entry_match=True)


def postcheck(path,pin,catalog,raw,source_pin):
    post = path/'review'
    new = json.loads(read(post/'catalog.json',pin))
    need({k:v for k,v in new.items() if k!='files'}=={k:v for k,v in catalog.items() if k!='files'},'post metadata')
    need(new['runtime_authority'] is False and new['observed_gameplay'] is False,'post authority')
    files = new['files']
    need(set(files)==set(catalog['files'])|{'frontiers.json'},'different review payload set')
    read(path/'source-manifest.json',source_pin)
    for name,sha in catalog['files'].items():
        if name!='query.py':
            need(files[name]==sha, 'changed '+name)
            read(post/name,sha)
    need(files['query.py']!=catalog['files']['query.py'],'missing reader update')
    read(post/'query.py',files['query.py'])
    need(read(post/'frontiers.json',files['frontiers.json'])==raw, 'different canonical reports')
    return dict(catalog=pin,review_files=len(files),unchanged_prior_inputs=len(files)-2)


def controls():
    passed = []
    def check(condition, name):
        need(condition, name)
        passed.append(name)
    def bad(name,fn):
        try:
            fn()
        except ValueError:
            passed.append(name)
        else:
            raise ValueError('accepted: '+name)
    one = dict(module='Mock', member='select', kind='method', target_va='0x10', registration_va='0x22',
               registrar_va='0x23', in_wave0='1', tp_new='')
    two = dict(one,member='alias',registration_va='0x25')
    three = dict(one,member='Shape',kind='type',target_va='0x50',registration_va='0x26',in_wave0='0',tp_new='0x30')
    by_name,labels = exports_for([one,two,three])
    labels.append(dict(source='members',line='4',scope='Shape',name='spin',role='method',target='0x30',witness='0x28'))
    direct = dict(script='s',record_file_offset='0x1',qualified_scope='p',line='1',spelling='Mock.select',member_offset='1',
        call_offset='2',candidate_phases='01_first',module='Mock',member='select',extended_kind='method',extended_target_va='0x10',
        tp_new='',registration_va='0x22',W0_role='method',W0_candidate_va='0x10',W0_registrar_va='0x23')
    type_use = dict(direct,script='u',spelling='Shape',member='Shape',extended_kind='type',extended_target_va='0x50',
                    tp_new='0x30',registration_va='0x26',W0_role='unknown',W0_candidate_va='',W0_registrar_va='')
    absent = dict(type_use,script='q',spelling='Mock.Shpae',member='Shpae',extended_kind='unknown',extended_target_va='',
                  tp_new='',registration_va='',qualified_scope='z')
    sites = [direct,type_use,absent]
    refs = [reference(x,i,by_name) for i,x in enumerate(sites,2)]
    engine = Selection(labels,sites,refs)
    roles,uses,targets = engine.select('scope','p')
    check([x['role'] for x in roles]==['method','tp_new','type'] and len(uses)==2 and targets==['0x10','0x30','0x50'], 'two records same scope; no same-number member')
    check(engine.select('name','Mock.alias')[1]==[], 'no shared-target use leakage')
    check(engine.select('va','0x10')[0]==labels[:2] and engine.select('va','0x10')[1]==refs[:1], 'VA preserves witnesses')
    check(engine.select('name','Shape.spin')[1]==[], 'no slot inheritance')
    check(engine.select('va','0x50')[2]==['0x50'], 'no implicit constructor at data VA')
    check(engine.select('name','Mock.Shpae')==([],refs[2:],[]), 'misspelling remains unresolved')
    bad('unknown exact scope',lambda:engine.select('scope','P'))
    bad('unknown exact spelling',lambda:engine.select('name','Mock.Shapee'))
    bad('duplicate registration',lambda:exports_for([one,one]))
    bad('type witness replaced',lambda:reference(dict(type_use,registration_va='0x23'),3,by_name))
    bad('registrar mistaken for witness',lambda:reference(dict(direct,W0_registrar_va='0x22'),2,by_name))
    bad('wrong constructor',lambda:reference(dict(type_use,tp_new='0x50'),3,by_name))
    bad('unresolved grant',lambda:reference(dict(absent,extended_target_va='0x10'),4,by_name))
    bad('coalesced record identity',lambda:index([direct,direct],record))
    route = dict(direct,offset_target_pairs='2:Mock.select',review_context='test')
    bad('route call attached to different record',lambda:route_rows([route],{(record(absent),'2'):dict(target='Mock.select')}))
    states = {'0x10':'entry','0x30':'unowned','0x50':'data','0x60':'gap'}
    opts = ['0x10','0x30','0x50','0x60','0x20']
    included, excluded = split(opts,states,{'0x10':{}})
    check(list(included)==['0x10'] and list(excluded.values())==['unowned','data','gap','unnamed'],'four independent exclusions')
    for v in opts[1:]:
        bad('reject '+excluded[v]+' graph',lambda:split([v],states,{v:{}}))
    def label(pc, kind, target='', mnemonic=''):
        return dict(va=hex(pc),owner='0x10',kind=kind,mnemonic=mnemonic,target=target,size='1',ops='0',reason='')
    graph = {16:label(16,'branch','0x12','JE'),17:label(17,'branch','0x13','JMP'),
             18:label(18,'native'),19:label(19,'stop')}
    report = frontier('0x10',graph.get,{})
    check(report['first_stops'][0]['path']==['0x10','0x11','0x13'],'equal-distance first predecessor')
    shortened = frontier('0x10',graph.get,{},cap=2)
    check(shortened['truncated'] and shortened['cut_edges']=={'states':2} and not shortened['first_stops'],'bounded no-cut is incomplete')
    gated = frontier('0x10',graph.get,{16:{'id':'mark','if_presented':'gated'}})
    check(gated['states']==1 and gated['first_stops'][0]['cause']=='policy-gated','hold before any edge')
    bad('interior root',lambda:frontier('0x11',graph.get,{}))
    bad('missing root',lambda:frontier('0x30',graph.get,{}))
    bad('zero depth',lambda:frontier('0x10',graph.get,{},depth=0))
    bad('zero cap',lambda:frontier('0x10',graph.get,{},cap=0))
    return passed


def stats(graphs):
    limits = Counter()
    for r in graphs.values():
        limits.update(r['cut_edges'])
    stops = [s for graph in graphs.values() for s in graph['first_stops']]
    return dict(roots=len(graphs),states=sum(x['states'] for x in graphs.values()), cuts=len(stops),
                truncated=sum(x['truncated'] for x in graphs.values()),limits=dict(limits),
                causes=dict(Counter(s['cause'] for s in stops)),cut_addresses=len({s['va'] for s in stops}),
                no_cuts=sum(not r['first_stops'] for r in graphs.values()),
                report_map_sha256=digest(canonical(graphs)))


def main(args):
    need(args.snapshot_sha==W45 and args.baseline_sha==W48, 'incorrect input pins')
    root = args.root.resolve(strict=True)
    baseline,snapshot = root/args.baseline,root/args.snapshot
    catalog = json.loads(read(baseline/'review/catalog.json',W48))
    receipt = json.loads(read(snapshot/'INDEX.json',W45))
    need(catalog['linked_index']==W45 and catalog['runtime_authority'] is False and catalog['observed_gameplay'] is False
         and receipt['live_clearance'] is False and receipt['observed_gameplay'] is False,'static source lineage')
    def base(name):
        return read(baseline/'review'/name,catalog['files'][name])
    def signed(name):
        return read(snapshot/name,receipt['integrity'][name])
    manifest = json.loads(read(baseline/'source-manifest.json',catalog['source_manifest']))
    need(manifest['snapshot_index_sha256']==W45 and manifest['live_clearance'] is False,'compiler input lineage')
    def code(name):
        return read(baseline/name,manifest['files'][name])
    generated = json.loads(signed('generated/generated.json'))['files']
    for name in ('functions.tsv','gaps.tsv','switches.tsv'):
        need(read(snapshot/'generated'/name,generated[name])==base(name),'snapshot drift: '+name)
    def source(name):
        return read(snapshot/'source'/name,receipt['source_snapshot'][name])
    source('tools/lift/startup.py')
    checkpoints = rows(source('tools/offline/checkpoints.tsv'))
    need(signed('checks/startup.json')==base('startup.json'),'startup evidence')
    startup = json.loads(base('startup.json'))
    labels = rows(base('labels.tsv'))
    locators = index(rows(base('targets.tsv')),lambda r:r['target'])
    sites,refs,seeds,proof,summary = script_inputs(root,base,startup,labels)
    selection = Selection(labels,sites,refs)
    cited = selection.roles(refs)
    summary.update(scopes=len(selection.by_scope),references=len(refs),resolved=sum(bool(r['export_line']) for r in refs),
                   cited_exports=len(selection.by_ref),role_rows=len(cited),role_targets=len({r['target'] for r in cited}))
    need((summary['scopes'],len(refs),len(selection.by_ref),len(cited),summary['role_targets'])==(233,426,67,91,91),'scope coverage')
    lookup = site_index(signed('generated/sites.tsv'),rows(base('switches.tsv')))
    policy,stages = startup_review(checkpoints,lookup,startup)
    need(signed('checks/cold.json')==base('cold.json'),'cold evidence')
    cold = json.loads(base('cold.json'))['conditional_cold']
    for hold in cold['frontier']:
        site = lookup(int(hold['va'],16))
        need(site['owner']==hold['owner'] and site['reason']==hold['reason'] and site['kind']=='stop', 'different conditional stop')
        need(all(lookup(int(v,16)) for v in hold['required_prior_sites']), 'missing required prior label')
        need(any(all(row[k]==hold[k] for k in ('va','owner','reason','pending_resumes')) and row['cause']==hold['kind']
                 for row in stages['entry']['first_stops']), 'conditional cut identity')
    summary.update(conditional_cold=dict(states=cold['states'],premises=cold['premises'],frontier=cold['frontier']))
    statuses = classify(labels,locators,rows(base('functions.tsv')),rows(base('gaps.tsv')),lookup)
    graphs = {v:frontier(v,lookup,policy) for v,status in statuses.items() if status=='entry'}
    package = canonical(dict(schema=1,scope='named-static-frontiers',linked_index=W45,runtime_authority=False,
                             observed_gameplay=False,roots=graphs))
    role_graphs, excluded = split([r['target'] for r in cited],statuses,graphs)
    summary.update(role_status=Counter(r['role']+'/'+statuses[r['target']] for r in cited),cited_graphs=stats(role_graphs),
                   exclusions=Counter(excluded.values()),all_graphs=stats(graphs),frontier_sha256=digest(package),
                   frontier_bytes=len(package),entry_states=stages['entry']['states'],phase_count=len(stages)-1,
                   checkpoint_count=len(checkpoints),sho_policies=len(policy))
    wanted = set(statuses)|set(FOCUS['va'])|{x['va'] for r in graphs.values() for x in r['first_stops']}
    sources,symbols = source_rows(base,code,wanted,lookup)
    for va,t in locators.items():
        for d in DOMAINS:
            need(str(sources[d].get(va,{}).get('line',''))==t[d], 'named source locator '+va)
    query = reader(base,selection,locators,statuses,graphs,sources,symbols)
    matrix,hashes = fixture_matrix(selection,query)
    fixtures = [dict(argv=list(k),expected=v) for k,v in matrix.items()]
    summary.update(selector_counts={k:len(v) for k,v in hashes.items()},fixture_count=len(fixtures),
                   fixture_sha256=digest(canonical(fixtures)),selector_sha256=digest(canonical(hashes)))
    routes = []
    for row in seeds:
        links = selection.by_record.get(record(row),[])
        roles = selection.roles(links)
        found,skipped = split([r['target'] for r in roles],statuses,graphs)
        routes.append(dict(row,uses=links,roles=roles,frontier_keys=sorted(found),excluded=skipped))
    script_map = {}
    for scope,uses in selection.by_scope.items():
        matched,ordered,selected = selection.select('scope',scope)
        need(ordered==uses,'lost script record')
        found,skipped = split(selected,statuses,graphs)
        script_map[scope] = dict(uses=uses,roles=matched,frontier_keys=sorted(found),excluded=skipped)
    summary['route_uses'] = sum(len(r['uses']) for r in routes)
    summary['route_cited_graphs'] = stats({v:graphs[v] for v in {x for r in routes for x in r['frontier_keys']}})
    if args.peer:
        proof.update(entry=startup['frontier'], phases=startup['native_review'],checkpoints=startup['checkpoint_review'],
            conditional_cold=cold['frontier'],cited_roles=[dict(r,status=statuses[r['target']]) for r in cited],
            scope_matrix={k:dict(excluded=v['excluded'],frontier_keys=v['frontier_keys'],label_lines=[r['line'] for r in v['roles']],
                reference_lines=[r['source_line'] for r in v['uses']]) for k,v in script_map.items()})
        summary['peer'] = compare_peer(args.peer,matrix,role_graphs,proof)
    if args.post:
        summary['post'] = postcheck(root/args.post,args.post_sha,catalog,package,catalog['source_manifest'])
    if args.emit:
        data = {'fixtures':fixtures,'selector_hashes':hashes,'lineage':dict(startup=stages,route=routes,scopes=script_map,
               reports=role_graphs,excluded=excluded,observed_gameplay=False,runtime_authority=False)}
        for name,value in data.items():
            with (args.emit/(name+'.json')).open('xb') as stream:
                stream.write(canonical(value))
    return summary


if __name__=='__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','snapshot','post','emit','peer'):
        cli.add_argument('--'+name,type=Path,required=name in ('root','baseline','snapshot'))
    for name in ('baseline','snapshot','post'):
        cli.add_argument('--'+name+'-sha',required=name!='post')
    args = cli.parse_args()
    need(bool(args.post)==bool(args.post_sha),'pair --post and --post-sha')
    checks = controls()
    print(json.dumps(dict(controls=checks, **main(args)),indent=2,sort_keys=True))
