"""Derive affine proposals independently; verify a separately pinned mixed selection and optional exact post delta."""
import argparse,csv,hashlib,io,json,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import evidence as e
import nested

W31=('d053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1','029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6')
POLICY='9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'

def need(b,why):
    if not b:raise ValueError(why)

def pre(args):
    root=args.root.resolve();base=args.baseline.resolve();pins=args.baseline_sha,args.baseline_catalog_sha
    need(pins in ((e.SITES,e.CATALOG),W31),'not a sealed W30 or W31 predecessor')
    need(e.hashed(base/'generated.json')==pins[1] and e.hashed(base/'sites.tsv')==pins[0],'baseline pin')
    cat=json.loads((base/'generated.json').read_bytes());need(cat['files']['sites.tsv']==pins[0],'catalog linkage')
    export=root/'runs/sho-script-owners-913311e/export';need(all(e.hashed(export/p)==s for p,s in e.FILES.items()),'W22 files')
    policy=(root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n');need(e.digest(policy)==POLICY,'offline veto policy')
    denied={int(r['primary_va'],16) for r in csv.DictReader(io.StringIO(policy.decode('utf8')),delimiter='\t') if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    d=e.Data(root,base)
    for t,(slot,name) in e.PROVIDERS.items():
        address=slot.to_bytes(4,'little');thunk=t.to_bytes(4,'little')
        need(d.image.find(address)==t+2-e.BASE and d.image.find(address,t+3-e.BASE)==-1 and thunk not in d.image,'additional import/thunk contact')
    need(not any(r[2] in ('FLDCW','LDMXCSR','FRSTOR','FXRSTOR','FINIT','FNINIT') for pc,r in d.rows.items() if d.owner(pc) is not None),'owner changes FP controls')
    owned={p for p,t in d.calls.items() if d.owner(p) and t!=0x696d0c};need(owned==e.SETUP.keys(),'affine inventory')
    frames={p:e.frame(d,p,f) for p,(f,_) in e.SETUP.items()}; floors,parts,flow=e.edges(d,base,e.SETUP);ix=nested.Index(d,base);deep,npaths=nested.check(ix,e.SETUP)
    allfirsts={p:f for p,(f,delta) in e.SETUP.items() if delta is not None}|e.TRANSPOSE
    entries,ingress=e.ingress(d,base,allfirsts,parts)
    held={p:['read-before-kill '+v['read']] for p,v in floors.items()}
    for p,v in deep.items():held.setdefault(p,[]).append(v['reason']+' '+v['pc'])
    for p,v in entries.items():held.setdefault(p,[]).extend(v)
    for p,why in ((0x51a208,'EBP-0x90 after unqualified indirect calls; fixed SP relation unproved'),(0x7ce938,'fixed global 0xa6f730'),(0x7ce960,'fixed global 0xa6f730'),(0x81da54,'shared-branch live-in x87 source unresolved')):held.setdefault(p,[]).append(why)
    for p,f in allfirsts.items():
        t=d.calls[p]; need(d.width[t]==b'' and d.rows[t]==[t,6,'JMP',[['BRANCHIND',None,[['ram',e.PROVIDERS[t][0],4]]]]],'provider typed suffix')
        if any(q in denied for q in [d.owner(p),*range(f,p+5+d.rows[p+5][1]),*range(t,t+6)]):held.setdefault(p,[]).append('offline policy')
    local=sorted(owned-held.keys());proposal=e.HEADER+b''.join(e.ledger_row(d,p) for p in local)
    delta=e.DELTAS+b''.join(f'{p:#x}\t{e.SETUP[p][1]:#x}\t0x0\n'.encode() for p in local)
    need(not held.keys()&e.TRANSPOSE.keys(),'transpose ingress requires joint review')
    sys.path[:0]=[str(HERE/'tools/lift/whole'),str(root/'tools/lift/whole')];import matrix_calls as matcher
    # Independently joined data, not the producer module's own internals, supplies
    # both the selection and every as-observed typed instruction to the matcher.
    pcs=sorted(set(local)|e.TRANSPOSE.keys());raw=e.HEADER+b''.join(e.ledger_row(d,p) for p in pcs)
    class Layout:
        owner=d.owner
        rows=d.owners
        thunks={p for p,r in d.owners.items() if r['thunk']=='1'}
    layout=Layout();matched=matcher.collect(export,d.image,layout,d.imports,denied,raw,e.digest(raw));need(set(matched)==set(pcs),'selected W22 rows')
    for p,(owner,target,slot,name) in matched.items():
        need((owner,target,slot)==(d.owner(p),d.calls[p],e.PROVIDERS[target][0]) and matcher.match(matched,d.rows[p],owner,d.image,layout,d.width[p])==name,'live caller signature')
    report=dict(baseline=list(pins),image=e.digest(d.image),export=e.FILES,import_cells={hex(p):v for p,v in d.import_evidence.items()},outside_listing=d.not_rows,unowned=[hex(p) for p in d.calls if d.owner(p) is None],proposal=e.digest(proposal),deltas=e.digest(delta),frame={hex(p):v for p,v in frames.items()},holds={hex(p):v for p,v in held.items()},immediate_flow=flow,ingress=ingress,nested_witnesses={hex(p):v for p,v in deep.items()},nested_paths={hex(p):v for p,v in npaths.items()})
    return proposal,delta,report,raw,matched,cat


def verify_post(base,post,selected,pin,expected_producer,cat):
    after=json.loads((post/'generated.json').read_bytes()); f=after['files']
    if selected:
        deps=after['inputs']['compiler'];need(deps.get('runs/sho-matrix-data-913311e/approved.tsv')==pin and deps.get('tools/lift/whole/matrix_calls.py')==expected_producer,'post producer or ledger')
    else:need(e.hashed(post/'generated.json')==e.hashed(base/'generated.json'),'empty post is unchanged diagnostic only')
    kernels=lambda files:{p for p in files if p=='program.cpp' or p.startswith('operations/')}
    need(kernels(f)==kernels(cat['files']),'dispatch or kernel inventory change')
    for path in kernels(f):
        need(f[path]==cat['files'][path] and e.hashed(post/path)==f[path],'dispatch or operation change')
    lines=(base/'sites.tsv').read_bytes();view=memoryview(lines);signed=hashlib.sha256();cursor=0
    for pc,(owner,target,slot,name) in selected.items():
        prefix=f'{pc:#x}\t5\t3\t{owner:#x}\tCALL\t'.encode();t=f'{target:#x}'.encode();before=prefix+b'stop\t'+t+b'\tcall-thunk\n';after_line=prefix+b'service\t'+t+b'\t\n'
        pos=lines.index(before,cursor);need(pos>0 and lines[pos-1]==10,'baseline stop row');signed.update(view[cursor:pos]);signed.update(after_line);cursor=pos+len(before)
    signed.update(view[cursor:]);need(signed.hexdigest()==f['sites.tsv']==e.hashed(post/'sites.tsv'),'not the exact selected sites delta')
    prior=(base/'services.tsv').read_bytes();need(e.digest(prior)==cat['files']['services.tsv'],'pre service ledger pin');header,*rows=prior.splitlines(keepends=True)
    rows.extend(f'{pc:#x}\t{name}\td3dx9_36.dll!{e.PROVIDERS[t][1]}\n'.encode() for pc,(_,t,_,name) in selected.items());rows.sort(key=lambda line:int(line.split(b'\t',1)[0],16))
    need(e.digest(header+b''.join(rows))==f['services.tsv']==e.hashed(post/'services.tsv'),'not the exact selected service rows')

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,default=Path('.'));p.add_argument('--baseline',type=Path,default=Path('runs/sho-aligned-storage-913311e/generated'));p.add_argument('--baseline-sha',default=e.SITES);p.add_argument('--baseline-catalog-sha',default=e.CATALOG);p.add_argument('--approved',type=Path);p.add_argument('--approved-sha');p.add_argument('--post',type=Path);p.add_argument('--emit',type=Path);args=p.parse_args()
    prop,delta,report,pool,matches,cat=pre(args)
    if args.approved:
        signed=args.approved.read_bytes();need(args.approved_sha and e.digest(signed)==args.approved_sha and signed.startswith(e.HEADER),'selected pin/schema')
        allrows={line:int(line.split(b'\t')[0],16) for line in pool[len(e.HEADER):].splitlines(keepends=True)}
        offered=signed[len(e.HEADER):].splitlines(keepends=True);need(all(s in allrows for s in offered),'selection outside independent local bound')
        # A role table can *only subtract* tuples. Never derive a positive
        # signature, extent, address, service or activation from a role label.
        cohort='w30' if args.baseline_sha==e.SITES else 'w31'
        roles=(HERE.parent/'MatrixRoles'/cohort/'veto.tsv').read_bytes()
        need(e.digest(roles)=='1b3b0d2fc3722d7361ddf7acc9dea16d2abe8ab3d838909f781ba55cacb1fade','role veto pin')
        vetoes={b'\t'.join(line.split(b'\t')[:6])+b'\n' for line in roles.splitlines()[1:] if not line.endswith(b'\tnone-observed-NOT-authority')}
        need(vetoes.isdisjoint(offered),'selection includes independently vetoed record')
        selected=[allrows[s] for s in offered];need(selected==sorted(set(selected)),'selected order');report['selected']=[hex(v) for v in selected]
        if args.post:verify_post(args.baseline,args.post,{p:matches[p] for p in selected},args.approved_sha,e.hashed(HERE/'tools/lift/whole/matrix_calls.py'),cat)
    elif args.post or args.approved_sha:raise ValueError('a post or pin requires a separate approval')
    if args.emit:
        out=args.emit.resolve();need(out==HERE or out.name=='AffineCalls' and out.parent.name=='logs','write only own evidence directory');(out/'proposed.tsv').write_bytes(prop);(out/'deltas.tsv').write_bytes(delta);(out/'receipt.json').write_bytes((json.dumps(report,indent=2,sort_keys=True)+'\n').encode())
    print(json.dumps({k:report[k] for k in ('baseline','proposal','deltas','immediate_flow','ingress')}));print('emittable local rows',len(prop.splitlines())-1,'; signed upper-bound comparison only' if args.approved else '; no approval')

if __name__=='__main__':main()
