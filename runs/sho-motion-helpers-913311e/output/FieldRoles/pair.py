"""Compare NestedBlocks' primary reference contacts to independent FieldRoles projections.
Reads that peer's TSV as data only. Never runs their checker or candidate source.
"""
from pathlib import Path
from collections import Counter
import argparse,json,re,sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import verify as v

def compare(root,witness):
    baseline=root/v.BASE; roster=root/v.ROSTER; expected,receipt=v.derive(root,baseline,roster); records=v.packets(roster.parent);src=expected['review.cpp']; defs={m[1]:m[0] for m in v.DEF.finditer(src)}
    contact={int(m[1],16):(k[1],k[3]) for m in v.CASE.finditer(src) if (k:=v.CALL.search(m[5]))}; peerdata=witness.read_bytes(); rows=v.tsv(peerdata); refs={int(r['pc'],16):r for r in rows};v.req(len(refs)==len(rows)==1264,'peer duplicate or missing ordinary reference');
    extras={0x49b015:(0x4c2480,{12:8,20:12},{}),0x49b029:(0x4a2338,{24:28,8:4},{16:12,8:1})};v.req(set(refs)|set(extras)==contact.keys() and not refs.keys()&extras.keys(),'peer contact scope')
    cat=json.loads(v.checked(baseline/'generated.json',v.C)); sealed=v.donor_records(root,baseline,cat,{int(r['reference'],16) for r in rows}|{x[0] for x in extras.values()});olddefs,_=v.catalog_kernels(baseline,cat); old_indices={int(r['pc'],16):int(r['donor'],16) for r in v.tsv((v.DIR/'donors.tsv').read_bytes())}
    report={'peer_witness_sha256':v.sha(peerdata),'ordinary_invocations':len(rows),'peer_kernel_names':len({r['kernel'] for r in rows}),'independent_donor_choices':0,'register_variant_contacts':{},'expected_aggregate_sha256':receipt['manifest']}
    for pc,r in refs.items():
        dp=int(r['reference'],16); _,n,form,ops,sel,raw=records[pc];shape,oldsel,stmt=sealed[dp];target=v.packed([n,form,ops])[1:]; t,vs=v.template(shape);t2,ws=v.template(target)
        v.req(t==t2 and oldsel==sel,'peer reference is not the same typed shape: '+hex(pc));mapping=dict(zip(vs,ws,strict=True));v.req(all(mapping[x]==y for x,y in zip(vs,ws)) and len(mapping)==len(set(ws)),'peer operand alias mismatch: '+hex(pc));
        expected_call=v.mapped_call(stmt,dp,pc,form,mapping);k=v.CALL.fullmatch(expected_call or b'');v.req(k and contact[pc]==(k[1],k[3])==(r['kernel'].encode(),r['args'].encode()),'peer invocation mismatch '+hex(pc));v.req(olddefs[k[1]]==defs[k[1]],'peer sealed body differs: '+hex(pc));report['independent_donor_choices']+=old_indices[pc]!=dp
    for pc,(dp,regs,lit) in extras.items():
        _,n,form,ops,sel,raw=records[pc];shape,oldsel,stmt=sealed[dp];target=v.packed([n,form,ops])[1:]
        def tok(m):
            table=regs if m[2]==b'register' else lit; val=int(m[3]);return m[1]+str(table.get(val,val)).encode()+m[4]
        fresh=re.sub(rb'(\["(register|const)",)(\d+)(,4\])',tok,shape);v.req(fresh==target and sel==oldsel,'peer register-anchor shape mismatch')
        dcall=v.mapped_call(stmt,dp,pc,form,lit);match=v.CALL.fullmatch(dcall or b'');v.req(match is not None,'missing peer register-anchor statement');old_name=match[1];new_name,args=contact[pc];v.req(match[3]==args,'peer register-anchor args')
        def slot(m):return m[1]+str(regs.get(int(m[2]),int(m[2]))).encode()+m[3]
        text=re.sub(rb'(s\.(?:put|reg)\()(\d+)(,4\b)',slot,olddefs[old_name]).replace(old_name,new_name)
        v.req(text==defs[new_name],'peer register-anchor body mismatch');v.check_body(new_name,text,n)
        report['register_variant_contacts'][hex(pc)]={'peer_reference':hex(dp),'own_reference':hex(old_indices[pc]),'kernel':new_name.decode(),'args':args.decode(),'typed_substitutions':{'register':regs,'literal':lit}}
    # Compare the peer's primary corpus projection, including complete per-entry
    # extents and first/last physical lines, not their review of this proof.
    projection=witness.with_name('pre.json').read_bytes();peer=json.loads(projection);own=json.loads(expected['manifest.json'])
    v.req(all(peer[k]==val and type(peer[k]) is type(val) for k,val in own.items()),'peer corpus projection differs')
    v.req(peer['lines']==src.count(b'\n') and peer['manifest_sha256']==receipt['manifest'] and peer['sealed_files']==receipt['sealed_generated_files'],'peer corpus physical counters')
    blocks={};sites=v.tsv(expected['sites.tsv']);locations=v.tsv(expected['locations.tsv'])
    for s,l in zip(sites,locations,strict=True):
        e=l['entry'];lineno=int(l['line']);block=blocks.setdefault(e,[e,l['end'],lineno,lineno,0,0]);block[3]=lineno;block[4]+=1;block[5]+=s['kind']=='stop'
    v.req(list(blocks.values())==peer['blocks'],'peer block boundaries or physical lines differ');report.update(peer_primary_sha256=v.sha(projection),matched_blocks=len(blocks),matched_source_lines=peer['lines'],matched_case_rows=peer['rows'],matched_payloads=len(own['files']))
    return report

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,default=Path.cwd());p.add_argument('--peer',type=Path,default=v.DIR.parent/'NestedBlocks/witness.tsv');a=p.parse_args()
    print(json.dumps(compare(a.root.resolve(),a.peer),sort_keys=True,indent=2))
