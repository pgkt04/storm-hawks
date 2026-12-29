"""Independent static W42 readback only: exercise selector and operation evidence without a W45 build."""
import argparse
import json
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import machine_link as api
import bound_code as bound


def run(root,approved):
    run=root/'runs'/api.BASE;gen=run/'generated';build=run/'build';idx=api.keys_json((run/'INDEX.json').read_bytes());api.pin(run/'INDEX.json',api.INDEX);api.pin(gen/'generated.json',api.CAT);api.pin(build/'skyrace-offline.map',idx['integrity']['build/skyrace-offline.map']);api.pin(build/'skyrace-offline.exe',idx['link']['sha256']);api.load_tools(run);pe=api.phys.Image((build/'skyrace-offline.exe').read_bytes());arr=bound.Linked(api,build,pe);data=api.catalog(root,gen);site,mem,sec=api.phys.symbols(build/'skyrace-offline.map');_,blocks,edges=api.old.program((gen/'program.cpp').read_bytes());api.phys.table(pe,site,mem,blocks,edges);roles=api.roster(approved.read_bytes());roles.update((pc,('aligned',0)) for pc in api.MOVAPS);raw=root/'Storm Hawks Sky Race/dev/game/sho.exe';api.pin(raw,api.GUEST);parts,plans,ops,new,_=api.source_projection(gen,None,blocks,api.phys.Image(raw.read_bytes(),0x14c),roles);h={};kernels={};tu={};cs=0
    controls=bound.image_controls(arr);want_tls={p[0] for p in plans.values()}-new.keys();tls={}
    for name,(src,_) in parts.items():
        key=f'{int(name.rsplit("_",1)[-1],16)&~65535:08x}.cpp.obj';c=api.phys.Coff(build,sec,key,pe);prefix,arms,pcs=bound.dense(api,c,name,src,mem[name],arr.bounds,arr);api.need(not bound.compare_arms(api,arms,arms,pcs,src,src,{}),'unexpected mutation');h[name]={'cases':len(pcs),'header':api.digest(prefix),'default':True};cs+=len(pcs)
    for key,info in arr.primary.items():
        match=bound.re.search(r'/operations/([0-9a-f])\.cpp\.obj$',key)
        if not match:
            fs,tail=arr.chunks(info,info[0],info[0]+info[1]);tu[key]={'primary_text':info[1],'relocations':len(fs)};continue
        names=[n for n in ops if n[-16:-15].decode()==match[1]];endlist=[]
        for nm in names:
            s=site['whole::'+nm.decode()];en=arr.bounds[s];endlist.append((s,en))
            fs,tail=arr.chunks(info,s,en,nm);fld=bound.kernel_fields(ops[nm]);
            if fld:kernels[nm.decode()]={'fields':fld,'relocations':[x[1].decode() for x in fs]}
            if nm in want_tls:tls[nm.decode()]=bound.tls_evidence(ops[nm],(fs,tail))
        prev=info[0]
        for a,b in sorted(endlist):api.need(0<=a-prev<=15,'operation intersymbol interval');prev=b
        api.need(info[1]==prev-info[0],'operation shard tail')
    return {'mode':'sealed_history_only','sha256':idx['link']['sha256'],'members':h,'covered_cases':cs,'bound_prior_operations':len(ops),'aligned_family':kernels,'runtime_TUs':tu,'TLS_kernels':tls,'loader_controls':{'crt_inputs':controls[0],'tls_template_bytes':len(controls[1]),'IAT_bytes':controls[-1]},**bound.retained_methods(arr,arr,[])}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,required=True);p.add_argument('--approved',type=Path,required=True);o=p.parse_args();print(json.dumps(run(o.root.resolve(),o.approved.resolve()),indent=2))
