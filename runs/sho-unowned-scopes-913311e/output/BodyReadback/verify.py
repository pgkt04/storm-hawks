"""Purely static expansion oracle. Does not import project modules or run a query."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re

DOMAINS = ('active', 'methods', 'helpers', 'mixed')
FIELDS = ('domain', 'va', 'path', 'line', 'kind', 'owner', 'statement')
USE = ('script', 'qualified_scope', 'line', 'record_file_offset', 'spelling', 'member_offset', 'call_offset', 'candidate_phases')
HEADER = re.compile(rb'(?m)^case (0x[0-9a-f]+):\r?\n// guest ([^\r\n]+)\r?\n([^\r\n]+)')
BASE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
EXAMPLES = {
    'va': ('0x41fe40','0x42ff00','0x44ff10','0x529110','0x6f5130','0x6e0680','0x6ead90','0x721040','0x4314f0','0x64ec30','0x7ed5f0','0x81f1e0','0x814d30','0xa135c8'),
    'name': ('BigWorld.cancelCallback','PyModel.motors','list.tp_traverse','BigWorld.player','Physics.teleport','Math.Vector3','Entity.base','BigWorld.Entity','BigWorld.FullScreenApsectRatio'),
    'scope': ('EnterOfflineWorld','start','_spawnAvatarInNewSpace','RaceInfo._setup'),
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def canon(o):
    return json.dumps(o, separators=(',', ':'), ensure_ascii=True).encode('ascii')


def sha(b):
    return hashlib.sha256(b).hexdigest()


def read_bound(p, digest):
    require(p.is_file() and not p.is_symlink() and p.resolve() == p, 'nonlocal receipt: '+str(p))
    b = p.read_bytes()
    require(sha(b) == digest, 'digest mismatch: '+str(p))
    return b


def tsv(b):
    return csv.DictReader(io.StringIO(b.decode('ascii'), newline=''), delimiter='\t')


def put(out, name, obj):
    blob = canon(obj)+b'\n'
    path = out/name
    if not path.exists() or path.read_bytes()!=blob:
        path.write_bytes(blob)
    return sha(blob)


class Sealed:
    def __init__(self, project, pin):
        self.root = project.resolve(strict=True)
        self.review = self.root/'review'
        self.catalog = json.loads(read_bound(self.review/'catalog.json', pin))
        req = self.catalog
        require(req['scope'] == 'static-source-review' and req['runtime_authority'] is False and req['observed_gameplay'] is False, 'review authority')
        manifest = json.loads(read_bound(self.root/'source-manifest.json', req['source_manifest']))
        require(manifest['snapshot_index_sha256'] == req['linked_index'] and manifest['live_clearance'] is False, 'source authority')
        self.src = manifest['files']

    def data(self, file):
        return read_bound(self.review/file, self.catalog['files'][file])

    def source(self, path):
        return self.data(path[7:]) if path.startswith('review/') else read_bound(self.root/path, self.src[path])


def intervals(index, functions, named):
    roots = {k:[tuple(pair) for pair in parts] for k, parts in index['ranges'].items()}
    for k in named:
        if k in functions:
            require(k not in roots, 'owned/unowned overlap')
            roots[k] = [(int(a,16), int(b,16)+1) for a,b in (s.split('-') for s in functions[k]['inclusive_ranges'].split(';'))]
    pieces = sorted((lo, hi, k) for k, spans in roots.items() for lo,hi in spans)
    require(all(0 <= lo < hi <= 2**32 for lo,hi,_ in pieces) and all(a[1] <= b[0] for a,b in zip(pieces, pieces[1:])), 'overlapping or empty selected extent')
    return roots, pieces


def lookup(pieces, starts, pc):
    j = bisect_right(starts, pc)-1
    return pieces[j] if j >= 0 and pc < pieces[j][1] else None


def physical(raw, expected, domain, path):
    # Derive the coordinate by scanning actual C++ case labels, not by copying a TSV line.
    remaining = set(expected)
    seen = set()
    line, cursor = 1, 0
    for match in HEADER.finditer(raw):
        pc = match[1].decode('ascii')
        if pc not in expected:
            continue
        require(pc not in seen, f'duplicate physical case {domain}:{pc}')
        seen.add(pc)
        remaining.remove(pc)
        entry, row, recorded_line = expected[pc]
        line += raw.count(b'\n', cursor, match.start())
        cursor = match.start()
        note = f"{pc} size={row['size']} ops={row['ops']} kind={row['kind']}"
        require(line == int(recorded_line) and match[2].decode('ascii') == note, f'line/receipt mismatch {domain}:{pc}')
        yield entry, [domain, pc, path, line, row['kind'], row['owner'], match[3].decode('ascii')]
    require(not remaining, f'missing physical cases in {path}: {len(remaining)}')


def add_payload(project, index, packets, extra_owners):
    targets = list(tsv(project.data('targets.tsv')))
    label_rows = list(tsv(project.data('labels.tsv')))
    named = {r['target'] for r in targets}
    require(named == {r['target'] for r in label_rows}, 'named target census')
    orphan = {r['target'] for r in targets if r['status'] == 'unowned'}
    require(orphan == set(index['ranges']), 'trial/named unowned keys differ')
    functions = {hex(int(r['entry_va'],16)):r for r in tsv(project.data('functions.tsv'))}
    require(named & functions.keys() == {r['target'] for r in targets if r['status'] == 'entry'}, 'function/target entry census')
    locations = {d:list(tsv(project.data(d+'/locations.tsv'))) for d in DOMAINS[1:]}
    detached = {r['entry'] for items in locations.values() for r in items}
    require(set(extra_owners) <= functions.keys(), 'requested extra VA is not an exact owner entry')
    selected = named | detached | set(extra_owners)
    roots, pieces = intervals(index, functions, selected)
    starts = [x[0] for x in pieces]
    original = {}
    for line in packets.splitlines():
        (pc, size, form, ops), _, _ = json.loads(line)
        require(hex(pc) not in original, 'duplicate original PC')
        original[hex(pc)] = (size, form, len(ops))
    require(len(original) == index['rows'], 'trial row count')
    cases = {k:[] for k in sorted(named,key=lambda k:int(k,16))}
    cursor = {lo:lo for lo,_,_ in pieces}
    bands = {k for lo,hi,_ in pieces for k in range(lo>>16, ((hi-1)>>16)+1)}
    for band in sorted(bands):
        prefix = f'bands/{band:04x}0000'
        wanted = {}
        for row in tsv(project.data(prefix+'.tsv')):
            va = row['va']; pc = int(va,16); span = lookup(pieces, starts, pc)
            if span is None:
                require(row['owner'] not in roots, 'owned PC outside selected physical fragment '+va)
                continue
            lo,hi,entry = span
            size = int(row['size'])
            require(cursor[lo] == pc < pc+size <= hi and va == hex(pc), 'active physical byte cut '+va)
            cursor[lo] = pc+size
            require(row['owner'] == ('' if entry in orphan else entry), 'active case ownership at '+va)
            if entry in orphan:
                require(original.pop(va,None) == (size,row['mnemonic'],int(row['ops'])), 'original listing correspondence '+va)
            require(va not in wanted,'duplicate active ledger key '+va)
            wanted[va] = entry,row,row['line']
        path = 'generated/'+prefix+'.cpp'
        for entry,r in physical(project.source(path),wanted,'active',path):
            cases.setdefault(entry,[]).append(r)
    require(not original and all(cursor[lo] == hi for lo,hi,_ in pieces), 'incomplete active physical extents')
    for k in selected & functions.keys():
        require(len(cases[k]) == int(functions[k]['instructions']), 'incomplete owner '+k)
    for domain in DOMAINS[1:]:
        # Independent PC-keyed ledger/location join: the physical scan determines the ordering.
        sites = {r['va']:r for r in tsv(project.data(domain+'/sites.tsv'))}
        wanted = {}
        for loc in locations[domain]:
            k,pc = loc['entry'],loc['pc']
            row = sites.pop(pc)
            require(row['owner'] == '' and pc == hex(int(pc,16)), 'detached site authority')
            wanted[pc] = k, row, loc['line']
        require(not sites, 'detached location coverage')
        path = 'review/'+domain+'/review.cpp'
        for entry,r in physical(project.source(path),wanted,domain,path):
            cases.setdefault(entry,[]).append(r)
        for k,rr in cases.items():
            part = [r for r in rr if r[0] == domain]
            require(not part or any(r[1] == k for r in part), 'detached packet lacks exact root '+k)
    for entry, rr in cases.items():
        require(rr == sorted(rr,key=order),'noncanonical literal order '+entry)
    use_rows = list(tsv(project.data('uses.tsv')))
    refs = {int(r['source_line']):r['export_line'] for r in tsv(project.data('refs.tsv'))}
    require(set(refs) == set(range(2,len(use_rows)+2)), 'reference coordinates')
    uses = [dict(source_line=i, export_line=refs[i], **{k:u[k] for k in USE}) for i,u in enumerate(use_rows,2)]
    use_names = [u['module']+'.'+u['member'] for u in use_rows]
    export_records = {r['line'] for r in label_rows if r['source'] == 'exports'}
    require(set(refs.values()) <= export_records|{''}, 'reference to missing export record')
    extra = {k:cases[k] for k in extra_owners}
    for k in set(extra) - named - detached:
        del cases[k]
    return dict(fields=FIELDS, cases=cases, labels=label_rows, targets=targets, uses=uses, use_names=use_names,
                linked_index=project.catalog['linked_index']), roots, extra


def history(root, project):
    original = {'labels.tsv': ('runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'),
                'refs.tsv': ('runs/sho-source-labels-913311e/refs.tsv','5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'),
                'uses.tsv': ('runs/sho-wave1-913311e/output/ApiReach/sites.tsv','b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627')}
    old = {}
    for name,(path,pin) in original.items():
        data = read_bound((root/path).resolve(strict=True),pin)
        require(data == project.data(name),'changed prior contexts: '+name)
        old[name] = list(tsv(data))
    exports = defaultdict(set)
    for l in old['labels.tsv']:
        if l['source']=='exports':
            exports[l['line']].add((l['scope'],l['name'],l['role'],l['target'],l['witness']))
    reverse = defaultdict(set)
    for line,keys in exports.items():
        reverse[frozenset(keys)].add(line)
    kinds=Counter(); constructors=0
    for i,(u,ref) in enumerate(zip(old['uses.tsv'],old['refs.tsv'],strict=True),2):
        kind=u['extended_kind']; kinds[kind]+=1
        wanted={(u['module'],u['member'],kind,u['extended_target_va'],u['registration_va'])} if kind!='unknown' else set()
        if u['tp_new']:
            wanted.add((u['module'],u['member'],'tp_new',u['tp_new'],u['registration_va'])); constructors+=1
        lines=reverse.get(frozenset(wanted),set())
        require(str(i)==ref['source_line'] and (lines=={ref['export_line']} if wanted else not lines and not ref['export_line']), 'original exact export witness '+str(i))
    return dict(original={k:{'path':v[0],'sha256':v[1]} for k,v in original.items()},kinds=dict(kinds),constructor_contexts=constructors,
                references=len(old['refs.tsv']),export_record_lines=len({r['export_line'] for r in old['refs.tsv'] if r['export_line']}))


def order(row):
    return DOMAINS.index(row[0]), int(row[1],16)


def indices(data):
    names, byva, exported = defaultdict(list),defaultdict(list),defaultdict(list)
    for i, r in enumerate(data['labels']):
        names[r['scope']+'.'+r['name']].append(i)
        byva[r['target']].append(i)
        if r['source']=='exports':
            exported[r['line']].append(i)
    scopes, bound, unresolved = defaultdict(list),defaultdict(list),defaultdict(list)
    for i,r in enumerate(data['uses']):
        scopes[r['qualified_scope']].append(i)
        if r['export_line']:
            bound[r['export_line']].append(i)
        else:
            unresolved[data['use_names'][i]].append(i)
    target_id = {r['target']:i for i,r in enumerate(data['targets'])}
    rootspec = {}
    def mark(mode,val,ls,us):
        ls,us=sorted(set(ls)),sorted(set(us))
        kk = {data['labels'][i]['target'] for i in ls}
        if mode=='va':
            kk.add(val)
        keys=sorted(kk,key=lambda x:int(x,16))
        rr = combined(data['cases'],keys)
        ti=sorted(target_id[k] for k in keys if k in target_id)
        contexts=[data['uses'][i] for i in us]
        rootspec[mode+':'+val] = dict(roots=keys, labels=ls, references=us, targets=ti, counts=dict(Counter(r[0] for r in rr)),
                                      case_sha256=sha(canon(rr)), reference_sha256=sha(canon(contexts)))
    for mode,select in (('name',names),('va',byva)):
        keys=set(select)|(set(unresolved) if mode=='name' else set(data['cases']))
        for val in sorted(keys):
            ls=select[val]
            exports={data['labels'][i]['line'] for i in ls if data['labels'][i]['source']=='exports'}
            us=[i for k in exports for i in bound[k]]
            if mode=='name':
                us.extend(unresolved.get(val,()))
            mark(mode,val,ls,us)
    for scope,us in sorted(scopes.items()):
        exports={data['uses'][i]['export_line'] for i in us if data['uses'][i]['export_line']}
        mark('scope',scope,[i for k in exports for i in exported[k]],us)
    return rootspec


def combined(byroot, keys, domain=None):
    # Same PC under two domains remains two cases; labels never duplicate a root's cases.
    return sorted((r for k in set(keys) for r in byroot[k] if domain is None or r[0]==domain),key=order)


def expected(data, s, domain=None):
    us = [data['uses'][i] for i in s['references']]
    return dict(cases=combined(data['cases'],s['roots'],domain), labels=[data['labels'][i] for i in s['labels']],
                targets=[data['targets'][i] for i in s['targets']], references=len(us), uses=[r for r in us if r['export_line']],
                unresolved=[r for r in us if not r['export_line']],runtime_authority=False,observed_gameplay=False,
                scope='static source only',linked_index=data['linked_index'])


def compare_report(report, want, include_uses=True):
    for k, value in want.items():
        if k == 'uses' and not include_uses:
            require(k not in report,'unexpected uses')
            continue
        if k == 'cases':
            projection = [[r[field] for field in FIELDS] for r in report['cases']]
            require(all(type(r[3]) is int for r in projection), 'line type')
            require(projection == value,'physical case projection differs')
        else:
            require(canon(report[k]) == canon(value) if k in ('runtime_authority','observed_gameplay','references') else report[k]==value, 'different '+k)


def boundaries(project, specs):
    # Negative fixture parameters are addresses/strings, never an allowed/forbidden inference from a gap.
    probes = ('0x0','0x44fe20','0x44ff11','0x529111','0x52913d','0x52913f','0x6f514a','0x4314f4','0x75183d')
    named = {r['target'] for r in tsv(project.data('targets.tsv'))}
    owners = {hex(int(r['entry_va'],16)) for r in tsv(project.data('functions.tsv'))}
    sites = {k:[] for k in probes}
    for band in sorted({int(k,16)>>16 for k in probes}):
        prefix=f'bands/{band:04x}0000'
        if prefix+'.tsv' in project.catalog['files']:
            for row in tsv(project.data(prefix+'.tsv')):
                if row['va'] in sites:
                    sites[row['va']].append(dict(domain='active',path='generated/'+prefix+'.cpp',line=int(row['line']),kind=row['kind'],owner=row['owner']))
    packets=set()
    for domain in DOMAINS[1:]:
        for row in tsv(project.data(domain+'/locations.tsv')):
            packets.add(row['entry'])
            if row['pc'] in sites:
                sites[row['pc']].append(dict(domain=domain,path='review/'+domain+'/review.cpp',line=int(row['line']),packet=row['entry'],owner=''))
    for k in probes:
        require(k not in named|owners|packets and 'va:'+k not in specs, 'not a non-root: '+k)
    selectors = ['name:BigWorld.FullScreenAspectRatio','name:entity.base','scope:enterOfflineWorld']
    require(all(k not in specs for k in selectors), 'negative name/scope now exists')
    return dict(non_roots={k:dict(applicable_extent_roots=[],exact_nonexpanded_cases=sites[k]) for k in probes},
                unknown_exact_selectors=selectors,
                empty_case_exact_selectors={k:v['roots'] for k,v in specs.items() if not v['counts']})


def controls():
    # Independent tiny fixture with disjoint, reverse, data, diagnostic, duplicate alias, and alternative domain records.
    raw=b'case 0x5:\n// guest 0x5 size=1 ops=2 kind=native\nkeep(1);\n\ncase 0x9:\n// guest 0x9 size=2 ops=0 kind=stop\nhold();\n'
    records = {'0x5':('0x9',dict(size='1',ops='2',kind='native',owner=''),'1'), '0x9':('0x9',dict(size='2',ops='0',kind='stop',owner=''),'5')}
    rr=[r for _,r in physical(raw,records,'active','s.cpp')]
    require([r[1] for r in rr] == ['0x5','0x9'] and rr[1][-1] == 'hold();','control physical')
    require(lookup([(5,6,'x'),(9,11,'x')],[5,9],8) is None and lookup([(5,6,'x'),(9,11,'x')],[5,9],11) is None,'hole/exclusive end')
    lab=lambda a,b,c,d,e:dict(source=a,line=b,scope='S',name=c,target=d,role=e,witness='0x1')
    us=lambda j,e,n:dict(source_line=j,export_line=e,script='literal',qualified_scope=n,line='3',record_file_offset='0x7',spelling='S.x',member_offset='8',call_offset='',candidate_phases='none')
    payload=dict(cases={'0x9':rr+[['mixed','0x9','m.cpp',2,'stop','','held();']], '0xc':[], '0xd':[]},
                 labels=[lab('members','11','x','0x9','setter_diagnostic'),lab('exports','11','x','0xc','type'),lab('exports','12','alias','0x9','provider'),lab('exports','13','z','0xd','type')],
                 targets=[dict(target=k) for k in ('0x9','0xc','0xd')], uses=[us(2,'11','A'),us(3,'12','B'),us(4,'','A')],use_names=['S.x','S.alias','S.unresolved'],linked_index='none')
    specs=indices(payload); x=expected(payload,specs['name:S.x'])
    require(x['references']==1 and [q['target'] for q in x['targets']]==['0x9','0xc'] and len(x['cases'])==3,'name collision')
    require(specs['va:0x9']['references']==[1] and specs['scope:A']['labels']==[1] and specs['name:S.unresolved']['roots']==[], 'export/evidence isolation')
    require(combined(payload['cases'],['0x9','0x9'],'mixed')==[payload['cases']['0x9'][-1]],'alias/domain separation')
    good=dict(x,cases=[dict(zip(FIELDS,row)) for row in x['cases']]); compare_report(good,x)
    controls_rejected=[]
    def reject(name,fn):
        try:
            fn()
        except (ValueError,KeyError):
            controls_rejected.append(name)
        else:
            raise ValueError('accepted control: '+name)
    for name, rows in [('forward-only',good['cases'][1:]),('dropped-detached',good['cases'][:-1]),('reversed-physical',good['cases'][::-1]),('alias-repeated',good['cases']*2),('body-in-gap',good['cases']+[dict(good['cases'][0],va='0x7')])]:
        reject(name,lambda:compare_report(dict(good,cases=rows),x))
    for key,new in [('domain','methods'),('path','other.cpp'),('line','1'),('kind','native-other'),('owner','0x9'),('statement','keep(2);')]:
        wrong=[dict(row) for row in good['cases']]; wrong[0][key]=new
        reject('changed-'+key,lambda:compare_report(dict(good,cases=wrong),x))
    for key,new in [('labels',x['labels'][1:]),('targets',x['targets'][:1]),('references',2),('runtime_authority',0),('observed_gameplay',True),('uses',[dict(x['uses'][0],member_offset='9')]),('unresolved',[payload['uses'][-1]])]:
        reject('changed-'+key,lambda:compare_report(dict(good,**{key:new}),x))
    reject('stale-source-line',lambda:list(physical(raw,dict(records,**{'0x5':('0x9',records['0x5'][1],'2')}),'active','s.cpp')))
    reject('duplicate-physical-label',lambda:list(physical(raw+raw,records,'active','s.cpp')))
    reject('missing-physical-label',lambda:list(physical(raw[:raw.find(b'case 0x9')],records,'active','s.cpp')))
    reject('wrong-physical-receipt',lambda:list(physical(raw.replace(b'ops=2',b'ops=1'),records,'active','s.cpp')))
    return controls_rejected


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root',type=Path,required=True); cli.add_argument('--baseline',type=Path,required=True); cli.add_argument('--baseline-sha',required=True)
    cli.add_argument('--trial',type=Path,required=True); cli.add_argument('--trial-sha',required=True)
    cli.add_argument('--post',type=Path); cli.add_argument('--post-sha'); cli.add_argument('--out',type=Path,default=Path(__file__).resolve().parent)
    cli.add_argument('--owner-va',action='append',default=[],type=lambda s:hex(int(s,0)),help='additional exact active owner VA (does not need a label)')
    args=cli.parse_args(); require(bool(args.post) == bool(args.post_sha),'pair --post and --post-sha')
    extra_owners=sorted({'0x401000','0x88f6f0',*args.owner_va},key=lambda k:int(k,16))
    require(args.baseline_sha==BASE and args.trial_sha==TRIAL,'unexpected external pins')
    out=args.out.resolve(strict=True); baseline=Sealed(args.root/args.baseline,args.baseline_sha)
    trial=(args.root/args.trial).resolve(strict=True); index=json.loads(read_bound(trial/'index.json',args.trial_sha))
    require(index['authorized'] is False and index['read_only'] is True and not index['held'] and index['catalog']==BASE and index['targets']==baseline.catalog['files']['targets.tsv'],'trial provenance')
    packets=read_bound(trial/'packets.jsonl',index['packets']); rejected=controls()
    payload,roots,extra=add_payload(baseline,index,packets,extra_owners); specs=indices(payload)
    hashes={'physical.json':put(out,'physical.json',payload), 'selectors.json':put(out,'selectors.json',specs)}
    samples={mode+':'+v:expected(payload,specs[mode+':'+v]) for mode,values in EXAMPLES.items() for v in values}
    hashes['fixtures.json']=put(out,'fixtures.json',samples)
    hashes['boundaries.json']=put(out,'boundaries.json',boundaries(baseline,specs))
    hashes['owner-examples.json']=put(out,'owner-examples.json',extra)
    hashes['context-origin.json']=put(out,'context-origin.json',history(args.root,baseline))
    named={t['target'] for t in payload['targets']}; populations={}
    for status in sorted({r['status'] for r in payload['targets']}):
        targets={r['target'] for r in payload['targets'] if r['status']==status}; rr=combined(payload['cases'],targets)
        populations[status]=dict(roots=len(targets),domains=dict(Counter(row[0] for row in rr)), kinds=dict(Counter(row[4] for row in rr)))
    blanket=combined(payload['cases'],named)
    probes={k:dict(cases=len(v['cases']),counts=dict(Counter(r[0] for r in v['cases'])),sha256=specs[k]['case_sha256'],refs=v['references'],labels=len(v['labels']),roots=specs[k]['roots']) for k,v in samples.items()}
    result=dict(baseline=BASE,trial=TRIAL,files=hashes,fields=FIELDS,controls_rejected=rejected,probes=probes,
                selections=dict(Counter(k.split(':',1)[0] for k in specs)), named_roots=len(named), named_cases=len(blanket),named_sha256=sha(canon(blanket)),
                named_domain=dict(Counter(r[0] for r in blanket)),populations=populations,selectors=len(specs),physical_roots=len(payload['cases']),
                extents=len(roots),unowned_roots=len(index['ranges']),source_contexts=len(payload['uses']),runtime_authority=False,observed_gameplay=False)
    if args.post:
        post=Sealed(args.root/args.post,args.post_sha)
        require(post.catalog['source_manifest']==baseline.catalog['source_manifest'],'changed compiler inputs')
        post_data,post_roots,post_extra=add_payload(post,index,packets,extra_owners)
        require(post_data == payload and post_roots == roots and post_extra == extra,'post expansion/source changed')
        po=list(tsv(post.data('orphans.tsv'))); seen=set()
        for row in po:
            k=row['entry']; require(k not in seen and k in index['ranges'],'post orphan key')
            seen.add(k); pcs=payload['cases'][k]
            require(row['ranges']==';'.join(f'{lo:08x}-{hi-1:08x}' for lo,hi in index['ranges'][k]) and int(row['rows'])==sum(x[0]=='active' for x in pcs),'post orphan geometry '+k)
        require(seen==set(index['ranges']),'post orphan coverage'); result['post']=args.post_sha
    put(out,'summary.json',result)
    print(json.dumps(result,sort_keys=True))


if __name__=='__main__':
    main()
