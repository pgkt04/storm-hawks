"""Static cross-check of ExpandedTargets evidence (data only; no imported project/peer code)."""
from argparse import ArgumentParser
from collections import Counter,defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re

D=('active','methods','helpers','mixed')


def require(ok,why):
    if not ok: raise ValueError(why)


def sha(b):return hashlib.sha256(b).hexdigest()

def canon(o):return json.dumps(o,separators=(',',':'),ensure_ascii=True).encode('ascii')

def sorted_cases(rows):return sorted(rows,key=lambda r:(D.index(r[0]),int(r[1],16)))

def get(p):return json.loads(p.read_bytes())

def digest_file(p):return sha(p.read_bytes())

def sealed(path,pin):
    b=path.read_bytes();require(sha(b)==pin,'digest '+str(path));return b

def tsv(b):return csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t')


def main():
    p=ArgumentParser(description=__doc__);here=Path(__file__).resolve().parent
    p.add_argument('--own',type=Path,default=here);p.add_argument('--peer',type=Path,default=here.parent/'ExpandedTargets');p.add_argument('--root',type=Path,default=Path('.'));a=p.parse_args()
    own=a.own; peer=a.peer; baseline=a.root/'runs/sho-readable-913311e/project'; trial=a.root/'runs/sho-unowned-scopes-913311e/trial'
    s=get(own/'summary.json'); db=json.loads(sealed(own/'physical.json',s['files']['physical.json'])); specs=json.loads(sealed(own/'selectors.json',s['files']['selectors.json']))
    er=get(peer/'roots.json'); ef=get(peer/'fixtures.json'); ev=get(peer/'evidence.json');require(ev['authority'] is False and ev['baseline_sha']==s['baseline'] and ev['trial_sha']==s['trial'],'evidence input pins')
    rr=db['cases']; require(set(er)=={k for k,v in rr.items() if v},'non-empty physical universe')
    for k,vec in er.items():require(canon(rr[k])==canon(vec),'peer physical vectors: '+k)
    require({mode+':'+k for mode,section in ef.items() for k in section}==set(specs),'selector universe')
    status={r['target']:r['status'] for r in db['targets']}
    query_stats={mode:dict(total=0,labels=0,references=0,counts={d:0 for d in D},sets=Counter()) for mode in ef}
    for mode,section in ef.items():
        for k,v in section.items():
            key=mode+':'+k; spec=specs[key]
            us=[db['uses'][i] for i in spec['references']]
            want=dict(roots=spec['roots'],counts={d:spec['counts'].get(d,0) for d in D},references=len(us),uses=[x for x in us if x['export_line']],
                       unresolved=[x for x in us if not x['export_line']],labels=[db['labels'][i] for i in spec['labels']],targets=[db['targets'][i] for i in spec['targets']],case_sha256=spec['case_sha256'])
            require(want==v,'selector metadata: '+key)
            q=query_stats[mode];q['total']+=1;q['labels']+=len(want['labels']);q['references']+=len(us)
            for d in D:q['counts'][d]+=want['counts'][d]
            q['sets'][','.join(sorted({status.get(root,'unnamed') for root in spec['roots']})) or 'unresolved']+=1
    require(query_stats==ev['queries'],'queries summary')
    groups={}
    for st in set(status.values())|{'unnamed'}:
        keys=[k for k in rr if status.get(k,'unnamed')==st];vals=sorted_cases(x for k in keys for x in rr[k]);groups[st]=dict(case_sha256=sha(canon(vals)),cases=len(vals),counts=dict(Counter(x[0] for x in vals)),kinds=dict(Counter(x[4] for x in vals)),roots=len(keys))
    require(groups==ev['groups'],'population vectors')
    named=sorted_cases(x for k in status for x in rr[k]);require(len(named)==ev['named'] and len({x[1] for x in named})==ev['unique_named_pc'] and sha(canon(named))==ev['named_sha256'],'named blanket')
    rv=baseline/'review';catalog=json.loads(sealed(rv/'catalog.json',s['baseline'])); manifest=json.loads(sealed(baseline/'source-manifest.json',catalog['source_manifest']))
    def data(f):return sealed(rv/f,catalog['files'][f])
    fns={hex(int(x['entry_va'],16)):[[int(l,16),int(h,16)+1] for l,h in (p.split('-') for p in x['inclusive_ranges'].split(';'))] for x in tsv(data('functions.tsv'))}
    idx=json.loads(sealed(trial/'index.json',s['trial']));special={}
    for k,st in status.items():
        if st not in ('entry','unowned'):continue
        spans=idx['ranges'][k] if st=='unowned' else fns[k];vec=rr[k];before=sum(int(x[1],16)<int(k,16) for x in vec)
        if before or len(spans)>1 or len({v>>16 for lo,hi in spans for v in (lo,hi-1)})>1:
            special[k]=dict(before=before,ranges=spans,rows=len(vec),status=st)
    require(special==ev['fragments'],'split/reverse/cross-band evidence')
    breaks=[]
    for d in D[1:]:
        sizes={r['va']:int(r['size']) for r in tsv(data(d+'/sites.tsv'))};by=defaultdict(list)
        for row in tsv(data(d+'/locations.tsv')):by[row['entry']].append((int(row['pc'],16),sizes[row['pc']]))
        for k,v in by.items():
            ordered=sorted(v)
            for (x,n),(y,_) in zip(ordered,ordered[1:]):
                if x+n!=y:breaks.append([d,k,hex(x+n),hex(y)])
    require(breaks==ev['detached_breaks'],'detached holes')
    funcs=set()
    for vec in rr.values():
        for x in vec:
            funcs.update((x[0],sym) for sym in re.findall(r'\b(op_\w+_[0-9a-f]{16})\(',x[6]))
    rows=[r for r in tsv(data('kernels.tsv')) if (r['domain'],r['symbol']) in funcs];require(len(rows)==len(funcs) and {(r['domain'],r['symbol']) for r in rows}==funcs,'literal symbol/definition bijection')
    byfile=defaultdict(list)
    for r in rows:byfile[r['path']].append(r)
    for path,records in byfile.items():
        raw=(data(path[7:]) if path.startswith('review/') else sealed(baseline/path,manifest['files'][path])).splitlines()
        for r in records:
            lo=int(r['line'])-1; hi=int(r['end'])-1
            require(0<=lo<hi<len(raw) and r['symbol'].encode()+b'(' in raw[lo] and raw[hi]==b'}','physical definition: '+r['symbol'])
    require(dict(Counter(d for d,_ in funcs))==ev['kernel_counts'],'domain-keyed definition counts')
    original={}
    for line in sealed(trial/'packets.jsonl',idx['packets']).splitlines():
        (pc,size,_,ops),_,_=json.loads(line);original[hex(pc)]=(size,len(ops))
    lines=['entry\tranges\trows\tbytes\tops\tnative\tbranch\tret\tstops']
    for root,spans in sorted(idx['ranges'].items(),key=lambda kv:int(kv[0],16)):
        v=[x for x in rr[root] if x[0]=='active'];z=Counter(x[4] for x in v);pairs=[original.pop(x[1]) for x in v]
        fields=(root,';'.join(f'{lo:08x}-{hi-1:08x}' for lo,hi in spans),len(v),sum(x for x,_ in pairs),sum(x for _,x in pairs),z['native'],z['branch'],z['ret'],z['stop']);lines.append('\t'.join(map(str,fields)))
    require(not original and sha(('\n'.join(lines)+'\n').encode('ascii'))==ev['orphans_sha256'],'orphan groups')
    receipt=dict(check='ExpandedTargets: OK',nonempty_roots=len(er),data_only_roots=len(rr)-len(er),physical_vectors=sum(map(len,er.values())),case_fields=len(db['fields']),
                 selectors=len(specs),query_stats=query_stats,groups=groups,special_roots=len(special),detached_breaks=breaks,domain_definitions=len(funcs),named_sha256=ev['named_sha256'],
                 peer_file_sha256={f:digest_file(peer/f) for f in ('roots.json','fixtures.json','evidence.json')})
    print(json.dumps(receipt,sort_keys=True,indent=2))

if __name__=='__main__':main()
