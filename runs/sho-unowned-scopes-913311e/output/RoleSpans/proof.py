"""Static join only. Inputs are digest-sealed text records, never imports or executable code."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re

BASE='60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL='a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
W1={
 'exports':('BindingIndex/bindings_ext.tsv','bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'),
 'members':('EngineTypes/members.tsv','c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'),
 'protocols':('EngineTypes/protocols.tsv','d8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c'),
 'slots':('EngineTypes/slots.tsv','74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5')}
OLD={'output/BodyProof/extents.tsv':'bd7446941a54b19b223b8a5b92eb370f4407ae147353503d336ee8ff1834577e',
 'output/BodyProof/holds.tsv':'fb750b92bc751cbb062e738b46d26b6f8ee8bf74200945dbbd3c46201b1eb783',
 'output/BodyRanges/extents.tsv':'6cb07cc57b04b996dbc1a15d4fceec2202a5a3240abbf7ed1572f892f2dbda36',
 'output/BodyRanges/excluded.tsv':'b627cf790df2d96005c2fece9887132a2f8dea2044c0f6ad78785ea7cfb12fde',
 'output/ExposureGate/holds.tsv':'2e1a42d9f1ea51104233e42f7ad57d2cf44ea2d30d085873fcdb88902cdeb149',
 'output/PropertyRoots/anchors.tsv':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
 'output/PropertyRoots/refusals.tsv':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
 'output/ProtocolRoots/anchors.tsv':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
 'output/ProtocolRoots/refusals.tsv':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
 'proposed.tsv':'7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0'}
LABEL='source line scope name role target witness'
ORPH='entry ranges rows bytes ops native branch ret stops'

def need(ok, why):
    if not ok: raise ValueError(why)

def digest(data): return sha256(data).hexdigest()
def pinned(path, h):
    data=path.read_bytes(); need(digest(data)==h,f'pin mismatch: {path}'); return data

def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii'),newline=''),delimiter='\t',quoting=csv.QUOTE_NONE)

def format_tsv(header,records):
    def line(vals): return '\t'.join(map(str,vals))+'\n'
    return (line(header.split())+''.join(line(r) for r in records)).encode('ascii')

def json_bytes(o): return (json.dumps(o,indent=2,sort_keys=True)+'\n').encode('ascii')
def project_w1(source,r,line):
    if source=='members':
        scope,name=r['map_anchor'],r['name']; need(r['setter_evidence'] in ('read_only_diagnostic','not_established'),'unknown setter evidence')
        roles=[('getter','getter_va','getter_literal_va'),('setter_diagnostic' if r['setter_evidence']=='read_only_diagnostic' else 'setter','setter_va','setter_literal_va'),('method','method_va','methoddef_va')]
    elif source=='exports':
        scope,name=r['module'],r['member']; roles=[(r['kind'],'target_va','registration_va'),('tp_new','tp_new','registration_va')]
    else:
        scope,name=r['type'],r['slot']; roles=[({'protocols':'protocol','slots':'slot'}[source],'target_va','cell_va')]
    return [(source,line,scope,name,role,hex(int(r[t],16)),hex(int(r[w],16))) for role,t,w in roles if r[t]]

def intervals(spans):
    spans=sorted(spans); prev=-1
    for a,b,*_ in spans:
        need(prev<=a<b,'overlapping or empty intervals'); prev=b
    return [r[0] for r in spans],spans

def at(index,x):
    aa,rr=index; i=bisect_right(aa,x)-1
    return rr[i] if i>=0 and x<rr[i][1] else None

def overlap(index,a,b):
    aa,rr=index; i=bisect_right(aa,a)-1
    return (i>=0 and a<rr[i][1]) or (i+1<len(rr) and aa[i+1]<b)

def group_geom(raw_ranges, roots):
    need(set(raw_ranges)==set(roots),'ranges differ from independently vacant roots')
    flat=[]
    for root,rs in raw_ranges.items():
        need(sum(a<=root<b for a,b in rs)==1,'named root not inside exactly one fragment')
        need(list(rs)==sorted(rs),'out-of-order fragment list')
        for a,b in rs: flat.append((a,b,root))
    return intervals(flat)

def physical(source):
    marker=b'static constinit const Block blocks[] = {\n'; need(source.count(marker)==1,'blocks marker'); body=source.split(marker)[1].split(b'\n};',1)[0]
    bb=[]
    for ln in body.splitlines():
        m=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_([0-9a-f]{8}))\},',ln)
        need(m,'unrecognized block row'); a,b,owner=(int(x,16) for x in m.group(1,2,3)); sym=m[4].decode(); need(a==int(m[5],16) and (owner==0)==sym.startswith('orphan_'),'block symbol/owner mismatch'); bb.append((a,b,owner,sym))
    return intervals(bb)

def coalesce_owned(block_records):
    out=[]; pieces=0
    for a,b,owner,_ in block_records:
        if not owner:continue
        pieces+=1
        if out and out[-1][1:]==(a,owner):out[-1]=(out[-1][0],b,owner)
        else:out.append((a,b,owner))
    return out,pieces

def fragment_cut(blocks,owners,a,b):
    block=at(blocks,a); need(block and block[1]>=b and not block[2] and not overlap(owners,a,b),'fragment not inside one vacant physical cut'); return block

def case_at(lines,line,pc,size,ops,form,kind,reason):
    va=hex(pc); i=line-1
    need(i>=0 and i+2<len(lines) and lines[i]==f'case {va}:'.encode() and lines[i+1]==f'// guest {va} size={size} ops={ops} kind={kind}'.encode(),'case or annotation mismatch')
    statement=lines[i+2]
    if kind=='stop':
        need(reason and statement.startswith(f'return stop({va},"{form}","{reason}"); // '.encode()),'withheld transfer no longer an exact stop')
    else:
        need(reason=='' and form!='CALL','call cannot be enabled; no fabricated reason')
        prefix={'native':b'op_', 'branch':b'return branch(0x0,','ret':f'return ret(m,{va},'.encode()}.get(kind)
        need(prefix and statement.startswith(prefix),'case kind not preserved')

def tile(a,b,pcs,records):
    end=a
    for pc in pcs:
        need(pc==end,'hole or duplicate/overlapping PC'); end+=records[pc][0]
    need(end==b,'cut before/after a complete listing row')

def role_match(label,accepted,veto):
    src,line,scope,name,role,t,w=label
    if src not in ('members','protocols'): return ('outside-W22-role','','')
    key=(t,'setter' if role=='setter_diagnostic' else role,w)
    need((key in accepted)!=(key in veto),'ambiguous or absent historical witness')
    if key in accepted:return ('anchor-only',accepted[key]['owner'],'')
    r=veto[key];need(r.get('name',r.get('slot'))==name,'historical veto source spelling mismatch'); return ('role-hold',r['owner'],r['reason'])

def name_statuses(labels,targets):
    grouped=defaultdict(set)
    for _,_,scope,name,_,t,_ in labels: grouped[(scope,name)].add(targets[int(t,16)]['status'])
    return Counter('+'.join(sorted(v)) for v in grouped.values() if 'unowned' in v)

def history_state(geometry,veto,signed,root):
    need(not (geometry and veto),'historical gate both accepted and held a root')
    if geometry:
        need(signed==[(root,int(geometry['end_exclusive'],16))],'signed range disagrees with prior geometry-only extent')
        return 'geometry-only'
    return 'hold' if veto else 'not-reviewed'

def unique_map(rs,col):
    d={}
    for r in rs:
        k=int(r[col],16); need(k not in d,'duplicate historical key'); d[k]=r
    return d

def verify(args):
    root=args.root; base=root/args.baseline; trial=root/args.trial; review=base/'review'
    need(args.baseline_sha==BASE and args.trial_sha==TRIAL,'untrusted W47 or trial root')
    cat=json.loads(pinned(review/'catalog.json',BASE)); need(cat['runtime_authority'] is False and cat['observed_gameplay'] is False,'authority flags')
    man=json.loads(pinned(base/'source-manifest.json',cat['source_manifest'])); need(man['live_clearance'] is False and man['snapshot_index_sha256']==cat['linked_index'],'manifest authority')
    def rev(rel):return pinned(review/rel,cat['files'][rel])
    def source(rel):return pinned(base/rel,man['files'][rel])
    idx=json.loads(pinned(trial/'index.json',TRIAL)); need(idx['catalog']==BASE and idx['targets']==cat['files']['targets.tsv'] and idx['read_only'] is True and idx['authorized'] is False and idx['held']=={},'unsealed trial or authority')
    labels=[]
    for src,(f,h) in W1.items():
        for n,r in enumerate(rows(pinned(root/'runs/sho-wave1-913311e/output'/f,h)),2): labels.extend(project_w1(src,r,n))
    labels.sort(key=lambda v:(v[0],v[1],v[4])); need(format_tsv(LABEL,labels)==rev('labels.tsv'),'W1 source roles/aliases not identical to W47')
    by_va=defaultdict(list)
    for l in labels:by_va[int(l[5],16)].append(l)
    targets=unique_map(rows(rev('targets.tsv')),'target'); need(targets.keys()==by_va.keys(),'named target key mismatch')
    blocks=physical(source('generated/program.cpp')); ownerlist=[]; entries=set()
    original_functions=pinned(root/'runs/sho-gap-methods-913311e/export/functions.tsv','bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'); functions=rev('functions.tsv')
    need(original_functions==b''.join(line.rsplit(b'\t',3)[0]+b'\n' for line in functions.splitlines()),'W42 owner fields differ from W47')
    for r in rows(functions):
        entry=int(r['entry_va'],16); entries.add(entry)
        for pair in r['inclusive_ranges'].split(';'):
            lo,hi=(int(x,16) for x in pair.split('-')); ownerlist.append((lo,hi+1,entry))
    owners=intervals(ownerlist); projected,owned_cuts=coalesce_owned(blocks[1]);need(projected==owners[1],'physical owned blocks differ from complete W42 signed owner map')
    possible={k for k in by_va if (b:=at(blocks,k)) and b[2]==0}; ledger={}; byband=defaultdict(list)
    signed={int(k,16):[tuple(z) for z in rs] for k,rs in idx['ranges'].items()}; ranges=group_geom(signed,{k for k,r in targets.items() if r['status']=='unowned'});
    for a,b,k in ranges[1]:
        fragment_cut(blocks,owners,a,b); need(k not in entries,'has known function entry')
        for band in range(a>>16,((b-1)>>16)+1):byband[band]
    for k in possible:byband[k>>16]
    packets={}; prev=-1
    for raw in pinned(trial/'packets.jsonl',idx['packets']).splitlines():
        (pc,size,mn,ops),widths,original=json.loads(raw); need(pc>prev and size>0 and len(original)==2*size,'packet metadata/order'); prev=pc; packets[pc]=(size,mn,len(ops))
    need(len(packets)==idx['rows'],'trial row count'); site_roots=set(); outcomes=Counter(); fragments=defaultdict(list)
    for band in sorted(byband):
        key=f'{band<<16:08x}'; srcrel=f'generated/bands/{key}.cpp'; lines=source(srcrel).splitlines(); block_defs=[]
        for n,text in enumerate(lines,1):
            if text.startswith(b'Transfer ') and b'([[maybe_unused]] Client& m,u32 pc) {' in text:
                block_defs.append((n,text[9:text.index(b'(')].decode()))
        deflines=[d[0] for d in block_defs]
        for raw in rev(f'bands/{key}.tsv').splitlines()[1:]:
            va,rest=raw.split(b'\t',1); pc=int(va,16); rr=at(ranges,pc)
            if pc in possible:site_roots.add(pc)
            if not rr:continue
            sz,op,owner,mn,kind,tgt,reason,ln=rest.decode('ascii').split('\t'); size,nops,line=int(sz),int(op),int(ln); a,b,k=rr
            need(pc not in ledger and pc+size<=b and packets.get(pc)==(size,mn,nops) and owner=='','ledger owner or packet mismatch'); block=at(blocks,pc)
            i=bisect_right(deflines,line)-1; need(i>=0 and block_defs[i][1]==block[3],'wrong C++ physical block');case_at(lines,line,pc,size,nops,mn,kind,reason)
            if pc==k:need(str(line)==targets[k]['active'] and not any(targets[k][s] for s in ('owner','methods','helpers','mixed')),'target acquired wrong owner or source link')
            ledger[pc]=(size,nops,kind,line,mn,reason,tgt); fragments[a].append(pc); outcomes[(mn,reason)]+=kind=='stop'
    need(site_roots==set(signed) and set(ledger)==packets.keys(),'vacant literal cases/signed packets not complete')
    detached={domain:sum(int(r['va'],16) in ledger for r in rows(rev(f'{domain}/sites.tsv'))) for domain in ('methods','helpers','mixed')}
    cuts=[]; orph=[]; geom=Counter(); byphys=defaultdict(set); totals=Counter(); special={}
    for k in sorted(signed):
        n=Counter(); sizes=ops=0
        for a,b in signed[k]:
            pcs=fragments[a]; tile(a,b,pcs,ledger); lo,hi,_,sym=at(blocks,a); cut=('same' if lo==a and hi==b else 'prefix' if lo==a else 'suffix' if hi==b else 'inside'); geom[cut]+=1; byphys[lo].add(k)
            cuts.append((hex(k),hex(a),hex(b),hex(lo),hex(hi),sym,cut,hex(pcs[0]),hex(pcs[-1]),ledger[pcs[0]][3],ledger[pcs[-1]][3]))
            for pc in pcs:
                size,nops,kind,*_=ledger[pc]; n[kind]+=1; sizes+=size;ops+=nops
        encoded=';'.join(f'{a:08x}-{b-1:08x}' for a,b in signed[k]); orph.append((hex(k),encoded,n.total(),sizes,ops,n['native'],n['branch'],n['ret'],n['stop']));totals.update(n)
        if len(signed[k])>1 or k!=signed[k][0][0]:
            before=[ledger[pc] for a,b in signed[k] for pc in fragments[a] if pc<k]
            special[hex(k)]=dict(ranges=encoded,root_line=targets[k]['active'],first_pc=hex(signed[k][0][0]),first_line=ledger[signed[k][0][0]][3],rows=n.total(),bytes=sizes,ops=ops,fragment_rows=[len(fragments[a]) for a,b in signed[k]],prelabel_rows=len(before),prelabel_bytes=sum(r[0] for r in before),prelabel_ops=sum(r[1] for r in before))
    older=root/'runs/sho-script-owners-913311e'; old={k:list(rows(pinned(older/k,h))) for k,h in OLD.items()}; history=lambda f:old['output/'+f+'.tsv']; hist=lambda f:unique_map(history(f),'entry')
    rpass,rhold,ppass,phold,expose=(hist(f) for f in ['BodyRanges/extents','BodyRanges/excluded','BodyProof/extents','BodyProof/holds','ExposureGate/holds']); prop=unique_map(old['proposed.tsv'],'entry');
    need(not rpass.keys()&rhold.keys() and not ppass.keys()&phold.keys() and rpass.keys()|rhold.keys()==ppass.keys()|phold.keys(),'historical geometry partitions'); need(not (set(prop)&set(signed)),'existing W22 proposal inside vacant roots')
    known=set(rpass)|set(rhold);need(known-set(signed)==prop.keys(),'W22 prior cohort lost or incorrectly added')
    for k,r in prop.items():
        need(k in rpass and k in ppass and k not in expose and at(owners,k)==(k,int(r['end_exclusive'],16),k) and targets[k]['status']=='entry','old proposal no longer an exact existing baseline owner')
        need(any(l[4:]==(r['role'],r['entry'],r['witness']) for l in by_va[k]),'old proposal no longer has its original role/witness')
    census=json.loads(pinned(older/'output/ExposureGate/census.json','b155240d0a7f1b98bf3e9f252c6f845f96d87de7d92879f5952ae9244bb9d8a0'));env={int(k,16):r['end'] for k,r in census['records'].items()}
    need(census['approval'] is False and census['authorization']=='none' and env.keys()==known and {int(k,16):','.join(v) for k,v in census['findings'].items()}=={k:r['reasons'] for k,r in expose.items()} and all(r['end_exclusive']==env[k] for k,r in expose.items()),'W22 exposure inventory/veto disagreement')
    anchor={};veto={}
    for fam,default in [('PropertyRoots',None),('ProtocolRoots','protocol')]:
        for fil,out in [('anchors',anchor),('refusals',veto)]:
            for r in history(f'{fam}/{fil}'):
                key=(r['entry'],r.get('role',default),r['witness']);need(key not in out,'duplicate W22 role witness');out[key]=r
    previous=[]; roles=[]; counts=Counter(); role_roots=defaultdict(set); hcounts=Counter(); role_dec=Counter(); diff=[]; histreasons=defaultdict(Counter)
    for k in sorted(signed):
        ra,rx,pa,px,ex=(d.get(k,{}) for d in (rpass,rhold,ppass,phold,expose)); rstate=history_state(ra,rx,signed[k],k);pstate=history_state(pa,px,signed[k],k); hcounts[(rstate,pstate,'exposure-hold' if ex else 'no-exposure-row')]+=1
        if rstate!=pstate:diff.append(hex(k))
        for bucket,why in [('BodyRanges',rx.get('reason')),('BodyProof',px.get('first_hold'))]:
            if why:histreasons[bucket][why]+=1
        for why in ex.get('reasons','').split(','):
            if why:histreasons['ExposureGate'][why]+=1
        previous.append((hex(k),rstate,ra.get('end_exclusive',''),rx.get('reason',''),rx.get('location',''),rx.get('related',''),pstate,pa.get('end_exclusive',''),px.get('first_hold',''),px.get('witness',''),ex.get('end_exclusive',''),ex.get('reasons',''),env.get(k,'')))
        for l in by_va[k]:
            dec,writer,why=role_match(l,anchor,veto); roles.append((*l,dec,writer,why)); role_dec[l[4]+' '+dec]+=1; counts[l[4]]+=1; role_roots[l[4]].add(k)
    priorloc=unique_map(rows(pinned(root/'runs/sho-source-labels-913311e/output/LabelAudit/locations.tsv','185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a')),'target');need(priorloc.keys()==targets.keys(),'previous names changed')
    changes=Counter((priorloc[k]['status'],r['status']) for k,r in targets.items() if priorloc[k]['status']!=r['status']);prior_unowned=[hex(k) for k,r in targets.items() if priorloc[k]['status']=='unowned' and r['status']!='unowned']
    files={'orphans.tsv':format_tsv(ORPH,orph),'cuts.tsv':format_tsv('entry lo end_exclusive physical_lo physical_end_exclusive symbol shape first_pc last_pc first_line last_line',cuts),'roles.tsv':format_tsv(LABEL+' w22_role_evidence w22_registration_owner w22_hold',roles),'previous.tsv':format_tsv('entry ranges_state ranges_end ranges_veto ranges_where ranges_related proof_state proof_end proof_veto proof_witness exposure_end exposure_vetoes census_end',previous)}
    summary={'case_kinds':dict(totals),'bytes':sum(x[3] for x in orph),'ops':sum(x[4] for x in orph),'roots':len(signed),'fragments':len(cuts),'cuts':dict(geom),'physical_blocks':len(byphys),'named_roots_per_touched_physical_block':dict(Counter(map(len,byphys.values()))),'stops':{a+' '+b:v for (a,b),v in outcomes.items() if v},'labels':len(roles),'w1_source_rows':len(labels),'w1_distinct_targets':len(by_va),'role_rows':dict(counts),'role_distinct':{s:len(v) for s,v in role_roots.items()},'aliases_per_root':dict(Counter(len(by_va[k]) for k in signed)),'w22_roles':dict(role_dec),'w22_geometry_exposure':{' / '.join(p):v for p,v in hcounts.items()},'w22_vetoes':dict(histreasons),'w22_disagreements':diff,'w39_to_w47':{' to '.join(p):v for p,v in changes.items()},'w39_previously_unowned_not_w47':prior_unowned,'special':special,'file_sha256':{f:digest(data) for f,data in files.items()},'runtime_authority':False}
    summary['detached_case_overlaps']=detached; summary['unowned_names_by_status_set']=name_statuses(labels,targets);summary['w22_existing_not_unowned']=Counter(r['role'] for r in prop.values())
    summary['owner_subdivision']={'entries':len(entries),'physical_owned_blocks':owned_cuts,'original_ranges':len(projected),'same_owner_internal_cuts':owned_cuts-len(projected)}
    if args.post is not None:
        post=root/args.post; after=json.loads(pinned(post/'review/catalog.json',args.post_sha)); unchanged_metadata(cat,after); need(pinned(post/'source-manifest.json',cat['source_manifest'])==(base/'source-manifest.json').read_bytes(),'compiler manifest changed'); need(pinned(post/'review/orphans.tsv',after['files']['orphans.tsv'])==files['orphans.tsv'],'candidate orphans differ');
        for rel in ['targets.tsv','labels.tsv','functions.tsv']+[f'{d}/sites.tsv' for d in detached]+[f'bands/{n<<16:08x}.tsv' for n in byband]:pinned(post/'review'/rel,cat['files'][rel])
        for rel in ['generated/program.cpp']+[f'generated/bands/{n<<16:08x}.cpp' for n in byband]:pinned(post/rel,man['files'][rel])
    files['evidence.json']=json_bytes(summary)
    if args.emit:
        folder=Path(__file__).resolve().parent
        for name,data in files.items():
            f=folder/name
            if not f.exists() or f.read_bytes()!=data:f.write_bytes(data)
    print(json_bytes(summary).decode('ascii'),end='')

def unchanged_metadata(before,after):
    need({k:v for k,v in after.items() if k!='files'}=={k:v for k,v in before.items() if k!='files'},'post authority or metadata changed'); a,b=before['files'],after['files']; need(b.keys()==a.keys()|{'orphans.tsv','contacts.tsv'} and all(b[k]==v for k,v in a.items() if k!='query.py'),'post unapproved changes')

def controls():
    n=0
    def reject(fn,*args):
        nonlocal n
        try:fn(*args)
        except ValueError:n+=1;return
        raise AssertionError('refusal control unexpectedly allowed '+fn.__name__)
    spans={8:[(1,10),(12,16)],17:[(16,20)]}; ix=group_geom(spans,{8,17});need(at(ix,9)==(1,10,8) and at(ix,10) is None and at(ix,16)==(16,20,17),'reverse label, gap, or half-open boundary'); reject(group_geom,{8:[(1,7)]},{8});reject(group_geom,{8:[(1,10)],9:[(9,12)]},{8,9});reject(group_geom,{8:[(7,10)]},{7});reject(group_geom,{8:[(15,17),(7,12)]},{8}); block=intervals([(0,12,0,'orphan_00000000'),(12,20,12,'fn_0000000c')]); own=intervals([(12,20,12)])
    need(fragment_cut(block,own,1,12)[0]==0,'exact subcut');reject(fragment_cut,block,own,11,13);reject(fragment_cut,block,own,12,15);reject(fragment_cut,block,intervals([(3,5,3)]),2,5)
    rec={1:(2,),3:(1,),4:(2,)};tile(1,6,[1,3,4],rec);reject(tile,1,6,[1,4],rec);reject(tile,1,5,[1,3,4],rec);reject(tile,1,6,[1,3,3,4],rec)
    label=('members',2,'Type','x','setter_diagnostic','0x8','0x10'); hold={('0x8','setter','0x10'):{'name':'x','owner':'0x44','reason':'missing_selector'}}; accepted={('0x8','setter','0x14'):{'owner':'0x46'}};need(role_match(label,accepted,hold)==('role-hold','0x44','missing_selector') and role_match((*label[:-1],'0x14'),accepted,hold)[0]=='anchor-only','shared VA absorbed a distinct held alias');reject(role_match,(*label[:-1],'0x16'),accepted,hold);reject(role_match,label,accepted|{next(iter(hold)):{'owner':'0x44'}},hold)
    w1={'map_anchor':'Type','name':'x','setter_evidence':'read_only_diagnostic','getter_va':'','setter_va':'0x08','setter_literal_va':'0x0010','method_va':''}; need(project_w1('members',w1,2)==[label],'diagnostic setter promoted'); reject(project_w1,'members',w1|{'setter_evidence':'other'},2)
    comment=b'// guest 0x8 size=3 ops=2 kind=stop'; l=[b'case 0x8:',comment,b'return stop(0x8,"CALL","x"); // []'];case_at(l,1,8,3,2,'CALL','stop','x');reject(case_at,l,2,8,3,2,'CALL','stop','x');reject(case_at,[*l[:2],b'return branch(0x0,0x1,0x2,false);'],1,8,3,2,'CALL','stop','x');reject(case_at,l,1,8,3,2,'CALL','stop','other');reject(case_at,[l[0],comment.replace(b'stop',b'native'),b'op_CALL(m,0x8);'],1,8,3,2,'CALL','native','')
    a={'files':{'labels.tsv':'a','query.py':'b'},'runtime_authority':False}; b={'files':a['files']|{'query.py':'c','orphans.tsv':'d','contacts.tsv':'e'},'runtime_authority':False};unchanged_metadata(a,b); reject(unchanged_metadata,a,b|{'runtime_authority':True});reject(unchanged_metadata,a,b|{'files':b['files']|{'labels.tsv':'bad'}});reject(unchanged_metadata,a,b|{'files':b['files']|{'more.tsv':'a'}})
    aliases=[label,('members',2,'Type','x','getter','0x20','0x21'),('members',3,'Other','x','getter','0x30','0x31')]; statuses={8:{'status':'unowned'},32:{'status':'entry'},48:{'status':'gap'}};need(name_statuses(aliases,statuses)=={'entry+unowned':1},'distinct role, name or scope status was collapsed')
    pieces=[(1,3,1,'fn'),(3,4,1,'part'),(4,5,4,'fn'),(5,6,0,'orphan'),(6,7,4,'part')];need(coalesce_owned(pieces)==([(1,4,1),(4,5,4),(6,7,4)],4),'physical owned pieces crossed another owner or vacant byte')
    spans=[(8,15)]; geo={'entry':'0x8','end_exclusive':'0xf'}; hold={'entry':'0x8','first_hold':'typed-reference'}
    need((history_state({},hold,spans,8),history_state(geo,{},spans,8))==('hold','geometry-only'),'old evaluations must not be merged to one verdict'); need(history_state({}, {},spans,8)=='not-reviewed','missing review converted to acceptance');reject(history_state,geo,hold,spans,8);reject(history_state,geo,{},[(8,16)],8);reject(history_state,geo,{},[(8,15),(17,18)],8)
    print(f'OK: {n} negative controls and independent positive shape/role/authority controls')

def main():
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,default=Path('.'));p.add_argument('--baseline',type=Path,default=Path('runs/sho-readable-913311e/project'));p.add_argument('--baseline-sha',default=BASE);p.add_argument('--trial',type=Path,default=Path('runs/sho-unowned-scopes-913311e/trial'));p.add_argument('--trial-sha',default=TRIAL);p.add_argument('--post',type=Path);p.add_argument('--post-sha');p.add_argument('--controls',action='store_true');p.add_argument('--emit',action='store_true'); args=p.parse_args();need(bool(args.post)==bool(args.post_sha),'post and post-sha must be paired');controls() if args.controls else verify(args)
if __name__=='__main__':main()
