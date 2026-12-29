"""Corroborate JoinedKernels' independent 169/170 trial-family observation and explicit opposite-order CMP body."""
from pathlib import Path
import sys,json
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import records as rec
import kernels as k
from verify import json_bytes

def cross(c,cases):
    _,baseline=k.definitions(c);lookup={r['kernel'].encode() for r in cases if r['kernel']};trial={r['kernel'].encode() for r in cases if r['kernel'] and c.rows[int(r['pc'],16)].layer!='w42-listed'};new=lookup-baseline.keys();rec.need(len(lookup)==185 and len(trial)==170 and len(trial&baseline.keys())==169 and len(new)==1 and new<=trial,'signed-family inventory')
    candidate,=new;target,=[r for r in cases if r['kernel'].encode()==candidate];pc=int(target['pc'],16);rr=c.rows[pc];rec.need(rr.form=='CMP' and rr.size==3,'unique new site')
    # This exact name, not our own selected donor, is the model-independent witness supplied on the board.
    name=b'op_CMP_01e21009067ad8d0';signed=baseline[name];rec.need(k.kernel_id(signed,rr.size)==name[-16:],'peer input body digest');match=None
    for b in sorted(c.bands):
        src=c.payload(f'bands/{b:08x}.cpp');i=src.find(name+b'(m,')
        if i<0:continue
        other=int(src[i:i+len(name)+24].split(b',')[1],16);m=k.scan_source(src)[other];tail,widths=next((t,w) for d,t,w in rec.walk(*c.band(b)) if d==other);raw=c.raw(other,rr.size);rec.need(widths==rr.widths,'peer selector witness');v=k.variant(tail,raw,other,m,rr)
        if v:
            (matched,args),mapping=v;rec.need(matched==name and args.decode()==target['args'],'peer argument witness');changed=k.BODYREG.sub(lambda m:m[1]+str(mapping.get(int(m[2]),int(m[2]))).encode()+m[3],signed);out=name[:-16]+k.kernel_id(changed,rr.size);rec.need(out==candidate,'peer and own body identity disagreement');newbody=changed.replace(name,out);match={'peer_source_donor':hex(other),'source_raw':raw.hex(),'peer_donor_symbol':name.decode(),'source_body_sha256':rec.sha(signed),'typed_register_changes':mapping,'projected_kernel':out.decode(),'projected_body_sha256':rec.sha(newbody),'target_raw':rr.raw.hex(),'target':hex(pc),'own_donor':target['donor']};break
    rec.need(match is not None and match['own_donor']!=match['peer_source_donor'],'independent donor absent')
    return {'all_families':len(lookup),'trial_only_selection_families':len(trial),'trial_existing_families':len(trial&baseline.keys()),'all_existing_families':len(lookup&baseline.keys()),'novel':match}

if __name__=='__main__':
    root=Path.cwd().resolve();c=rec.Corpus(root,root/'runs/sho-gap-methods-913311e/generated',root/'runs/sho-mixed-tails-913311e/inspection.tsv');sys.stdout.buffer.write(json_bytes(cross(c,list(rec.tsv((HERE/'cases.tsv').read_bytes())))))
