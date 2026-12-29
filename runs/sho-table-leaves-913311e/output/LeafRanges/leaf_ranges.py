"""W26 static single-span leaf census. Inputs are metadata/bytes only."""
import argparse
import csv
import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import sys
from collections import Counter
from contextlib import ExitStack

W13 = 'runs/sho-methods-913311e/output/TableEvidence/'
W22 = 'runs/sho-script-owners-913311e/'
W23 = 'runs/sho-data-ops-913311e/'
IR = W22+'export/indexed/sho.text.jsonl.gz'
PE = 'Storm Hawks Sky Race/dev/game/sho.exe'
LIB = W22+'output/BodyRanges/ranges.py'
COVER = 'runs/sho-wave2-913311e/derived/coverage/intervals.tsv'
POLICY = 'tools/offline/checkpoints.tsv'
SITES = W23+'generated/sites.tsv'
LAYOUT = 'bf7b95ae70479679006599c6627a3d6967d21f5155d0c7b3df0bd7ccc0d11251'
PINS = {
    SITES:'233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
    W23+'INDEX.json':'6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    W22+'export/functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    W13+'confidence.tsv':'746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649',
    COVER:'010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9',
    POLICY:'9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
    PE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    LIB:'c4e97ef611edb2e36568ec53d9ee2c44f6e5ef461263dba38768c8e588618acb',
    IR:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    IR+'.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
}
HEADER = 'entry\tend_exclusive\tcell\trun_start\trun_end'

def need(cond, message):
    if not cond:
        raise ValueError(message)

def verify(path, pin):
    with path.open('rb') as stream:
        need(hashlib.file_digest(stream, 'sha256').hexdigest()==pin, 'pin mismatch: '+str(path))

def library(repo):
    verify(repo/LIB, PINS[LIB])
    spec = importlib.util.spec_from_file_location('w22_ranges_metadata', repo/LIB)
    mod = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = mod
    spec.loader.exec_module(mod)
    return mod

def table(repo, name):
    with (repo/name).open('rt', encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')

def load(repo, w, successor):
    for name, pin in PINS.items():
        if name != LIB:
            verify(repo/name, pin)
    raw = (repo/PE).read_bytes()
    eh, frames = w.handlers(raw)
    e = w.Evidence(raw, handler=eh, frames=frames)
    tuples = {}
    for r in table(repo, W13+'confidence.tsv'):
        if r['tier']=='2-repeated-store':
            a,c,s,b = (int(r[k],16) for k in ('entry','cell','run_start','run_end'))
            need(a not in tuples and s<=c<b and c%4==0 and int.from_bytes(raw[c-w.B:c-w.B+4],'little')==a,'anchor projection')
            tuples[a] = c,s,b
            e.anchors[a].add(('protocol',c,s)) # W22's single expected data-word witness, no typed entry aliases
    need(len(tuples)==260 and len({s for _,s,_ in tuples.values()})==117,'W13 universe')
    for r in table(repo,COVER):
        if r['label']=='residual':
            e.residual.append((int(r['lo'],16),int(r['hi_exclusive'],16)))
    primary = set()
    for r in table(repo,POLICY):
        if r['image']=='sho':
            primary.add(int(r['primary_va'],16))
            e.checkpoint.update(int(v,16) for v in r['additional_evidence_vas'].split() if v!='-')
    e.checkpoint.update(primary)
    spans = []
    for r in table(repo,W22+'export/functions.tsv'):
        entry = int(r['entry_va'],16)
        if r['thunk']=='0':
            e.ordinary.add(entry)
        for rng in r['inclusive_ranges'].split(';'):
            a,b = (int(v,16) for v in rng.split('-'))
            spans.append((a,b+1,entry))
    spans.sort()
    occ = bytearray(w.HI-w.LO)
    last = w.LO
    for a,b,entry in spans:
        need(last<=a<b<=w.HI,'overlapping owner bounds')
        occ[a-w.LO:b-w.LO] = b'\1'*(b-a)
        last=b
    spans.append((w.HI,w.HI,0))
    def add(dst,kind,origin):
        if w.LO<=dst<w.HI and not occ[dst-w.LO]:
            e.refs[dst].add((kind,origin))
    for phase in range(4):
        for idx,(v,) in enumerate(struct.iter_unpack('<I', memoryview(raw)[phase:len(raw)-(len(raw)-phase)%4])):
            if w.LO<=v<w.HI and not occ[v-w.LO]:
                add(v,'word',w.B+phase+4*idx)
    # Check original and optional successor in one join. A changed row cannot
    # relax W23 locally, including at the left fence; new remote references veto.
    head='va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
    layout=hashlib.sha256(b'va\tsize\towner\n')
    pos=total=count=0
    prev=None
    with ExitStack() as stack:
        old=stack.enter_context((repo/SITES).open(encoding='ascii'))
        ir=stack.enter_context(gzip.open(repo/IR,'rb'))
        need(next(old)==head,'W23 ledger header')
        streams=[old,ir]
        if successor:
            new=stack.enter_context(successor.open(encoding='ascii'))
            need(next(new)==head,'successor header')
            streams.append(new)
        for line,record,*later in zip(*streams,strict=True):
            va,size,ops_n,owner,name,kind,target,reason=line.rstrip('\n').split('\t')
            a,n,m,ops=json.loads(record)
            b=a+n
            need((int(va,16),int(size),int(ops_n),name)==(a,n,len(ops),m),'ledger/listing disagreement')
            need(w.LO<=a<b<=w.HI and (prev is None or prev.end<=a),'bad listing geometry')
            layout.update(f'{va}\t{size}\t{owner}\n'.encode('ascii'))
            own=int(owner,16) if owner else 0
            while spans[pos][1]<=a:
                pos+=1
            low,high,registered=spans[pos]
            need((own==registered and low<=a<b<=high) if own else b<=low,'owner span mismatch')
            t=int(target,16) if target else 0
            if a in primary:
                e.checkpoint.update(v for v in (t,own) if v)
            if t: add(t,'ledger',a)
            code=raw[a-w.B:b-w.B]
            enc=w.relative(a,code)
            if enc[0]: add(enc[1],'encoded',a)
            typ=w.classify(a,code,m,ops,kind,t,reason,enc) if not own or m in ('RET','JMP') else 'owned'
            if typ=='call': typ='forbidden-call'
            if later and later[0]!=line:
                va2,n2,o2,owner2,m2,k2,t2,r2=later[0].rstrip('\n').split('\t')
                need((va2,n2,o2,owner2,m2)==(va,size,ops_n,owner,name),'successor changed listing/layout')
                if t2:
                    add(int(t2,16),'successor-ledger',a)
                    if a in primary: e.checkpoint.add(int(t2,16))
                typ='changed-ledger-row'
            site=w.Site(a,b,typ,t,own)
            if not own:
                e.sites[a]=site
                if a in tuples: e.before[a]=prev
            if prev and not prev.owner: e.following[prev.end]=a
            for op,out,args in ops:
                if out and out[0] in ('ram','const'): add(out[1],'operand',a)
                for i,(space,v,width) in enumerate(args):
                    if space in ('ram','const') and w.LO<=v<w.HI and not occ[v-w.LO]:
                        add(v,'typed' if i==0 and space=='ram' and op in ('CALL','BRANCH','CBRANCH') else 'operand',a)
            prev=site; count+=1; total+=n
    need((count,total)==(1422697,4409493) and layout.hexdigest()==LAYOUT,'incomplete listing/layout')
    need(tuples.keys()<=e.sites.keys(),'W23 candidate occupancy')
    return e,tuples

def proposal(data,pin,extents,tuples):
    need(hashlib.sha256(data).hexdigest()==pin,'proposal SHA-256')
    lines=data.decode('ascii').splitlines()
    need(lines and lines[0]==HEADER and data==tsv(lines),'proposal header/encoding')
    last=0
    for row in lines[1:]:
        fields=row.split('\t')
        a,b,c,s,end=(int(v,16) for v in fields)
        need(fields==list(map(hex,(a,b,c,s,end))) and a>=last and extents.get(a)==b and tuples.get(a)==(c,s,end),'proposal refusal: '+row)
        last=b
    return len(lines)-1

def tsv(lines):
    return ('\n'.join(lines)+'\n').encode('ascii')

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path.cwd()); parser.add_argument('--emit',action='store_true')
    parser.add_argument('--baseline',type=Path); parser.add_argument('--baseline-sha')
    parser.add_argument('--proposed',type=Path); parser.add_argument('--proposal-sha256'); parser.add_argument('--controls',action='store_true')
    args=parser.parse_args(); w=library(args.repo)
    if args.controls:
        need(not any((args.baseline,args.baseline_sha,args.proposed,args.proposal_sha256,args.emit)),'controls are standalone'); controls(w); return
    need(bool(args.proposed)==bool(args.proposal_sha256),'proposal requires path and pin')
    need(bool(args.baseline)==bool(args.baseline_sha),'baseline requires directory and pin')
    successor=args.baseline/'sites.tsv' if args.baseline else None
    if successor: verify(successor,args.baseline_sha)
    e,tuples=load(args.repo,w,successor)
    ends,holds,evidence=w.analyze(e)
    files={'extents.tsv':tsv(['entry\tend_exclusive']+[f'{a:#x}\t{b:#x}' for a,b in ends.items()]),
           'holds.tsv':tsv(['entry\treason']+[f'{a:#x}\t{r}:{p:#x}:{s:#x}' for a,(r,p,s) in holds.items()]),'evidence.tsv':tsv(evidence)}
    report={'roots':len(tuples),'extents':len(ends),'bytes':sum(b-a for a,b in ends.items()),'holds':Counter(r for r,_,_ in holds.values()),
            'sha256':{k:hashlib.sha256(v).hexdigest() for k,v in files.items()},'input_sha256':PINS,'baseline_layout_sha256':LAYOUT,
            'baseline_sites_sha256':args.baseline_sha or PINS[SITES],'authorization':'none'}
    if args.proposed:
        report['checked_rows']=proposal(args.proposed.read_bytes(),args.proposal_sha256,ends,tuples)
        report['proposal_sha256']=args.proposal_sha256
    if args.emit:
        need(not successor and not args.proposed,'only default sealed census may emit')
        for name,data in files.items(): (Path(__file__).parent/name).write_bytes(data)
        (Path(__file__).parent/'summary.json').write_text(json.dumps(report,indent=2,sort_keys=True)+'\n',encoding='ascii',newline='\n')
    print(json.dumps(report,sort_keys=True))

def controls(w):
    # Invented address-space metadata; no code is interpreted.
    from copy import deepcopy
    a=w.LO+16; b=a+4; cell=w.LO+64
    e=w.Evidence(b'\xcc'*0x2000)
    e.before[a]=w.Site(a-4,a-2,'ret'); e.anchors[a].add(('protocol',cell,cell))
    for va,k,t in [(a,'conditional',a+2),(a+1,'jump',a+3),(a+2,'linear',0),(a+3,'ret',0)]:
        e.sites[va]=w.Site(va,va+1,k,t)
        if t: e.refs[t].update((tag,va) for tag in ('typed','ledger','encoded'))
    e.refs[a].add(('word',cell)); e.residual=[(a,b)]; e.following[b]=b+2
    need(w.inspect(e,a)[0]==b,'control positive')
    def refused(fn):
        try: fn()
        except (w.Hold,ValueError): return
        raise ValueError('negative control admitted')
    for v,k,src in [(a,'typed',a-30),(a+1,'word',cell+4),(b,'operand',a+2),(a-1,'ledger',a-16),(a,'word',cell+1)]:
        x=deepcopy(e); x.refs[v].add((k,src)); refused(lambda:w.inspect(x,a))
    for site in [w.Site(a+2,b-1,'forbidden-call',a+32),w.Site(a+2,b-1,'jump',a+20),w.Site(a+2,b-1,'jump',a),w.Site(a+2,b-1,'linear',0,a-32),w.Site(a+2,b-1,'unsupported-site')]:
        x=deepcopy(e); x.sites[a+2]=site; refused(lambda:w.inspect(x,a))
    for apply in [lambda x:x.handler.add(a+1),lambda x:x.frames.add(b),lambda x:x.checkpoint.add(a-1),lambda x:x.sites.pop(a+1),lambda x:x.refs[a].clear(),lambda x:x.anchors[a+1].add(('protocol',cell+4,cell)),lambda x:x.following.update({b:b+16}),lambda x:x.before.update({a:w.Site(a-4,a-2,'linear')})]:
        x=deepcopy(e); apply(x); refused(lambda:w.inspect(x,a))
    # Compare RET shapes as literal metadata, never execute an instruction.
    retops=[['LOAD',w.IP,[w.SPACE,w.SP]],['INT_ADD',w.SP,[w.SP,['const',4,4]]],['RETURN',None,[w.IP]]]
    need(w.classify(a,b'\xc3','RET',retops,'ret',0,'',('',0))=='ret' and w.classify(a,b'\xc3','RET',retops[:-1],'ret',0,'',('',0))!='ret','terminal shape')
    row='\t'.join(map(hex,(a,b,cell,cell,cell+4))); tuples={a:(cell,cell,cell+4)}
    data=tsv([HEADER,row]); pin=lambda d:hashlib.sha256(d).hexdigest()
    need(proposal(data,pin(data),{a:b},tuples)==1,'proposal control')
    for bad in [tsv([HEADER,row,row]),data.replace(hex(b).encode(),hex(b+1).encode(),1),data.replace(hex(cell).encode(),hex(cell+4).encode(),1),data.replace(b'\n',b'\r\n'),data[:-1],data.replace(b'0x',b'0X')]:
        refused(lambda:proposal(bad,pin(bad),{a:b},tuples))
    refused(lambda:proposal(data,'0'*64,{a:b},tuples)); print('PASS: synthetic span, ingress, terminal, fences, ownership and manifest controls')

if __name__=='__main__':
    try: main()
    except (ValueError,OSError,KeyError) as exc: sys.exit('REFUSED: '+str(exc))
