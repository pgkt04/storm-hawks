"""Static W45 link proof against sealed W42. Reads generated source, map, PE, COFF only."""
import argparse
import bisect
import collections
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

BASE = 'sho-gap-methods-913311e'
POST = 'sho-machine-fields-913311e'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
GUEST = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GUARD = 'f02a878ad4d8887ea32273077b47162e29b69bf3c234bba18376aa0a8e3251d4'
TOOLS = {'physical.py':'5ebcfc6caeac2a5a7e7aa4224e364a01fc21dd46264e45694aa6fc333f84bb19', 'retained.py':'57e0ed1b1304233c5a4761090bde94ddc6f2013f067809be7098e5a06e0d4c9d','verify.py':'02ef159cdb8111176299398340cd23fad99e7465a2fe267a50edb7971c845c1f','kernels.py':'f56eb5da82928d911b96010880ff8f30de21f98a883759805c6c880bf787bac4','operands.py':'166e63c6fa2a5cbdf5c0988b550eea0b0122cac75155f95a19dadabda6eec318'}
HEADER = b'pc\towner\tindex\tslot\tvector_reg\tindex_reg\tblock_reg\n'
# These are ceilings, never grants. The separate signed roster supplies the subset.
TLS = {0x418a35,0x41e4a5,0x41e6b9,0x45d857,0x479340,0x5e8769,0x5e9769,0x5e9849,0x5eb3fb}
MOVAPS = (0x7fa999,0x7fa99c,0x7fa9a0,0x7fa9a4,0x7faa30)
HEX = rb'0x(?:0|[1-9a-f][0-9a-f]*)'
OP = rb'op_[A-Za-z0-9_]+_[0-9a-f]{16}'
CASE = re.compile(rb'^case ('+HEX+rb'):\n// guest \1 size=(\d+) ops=(\d+) kind=(\w+)\n([^\n]*)\n', re.M)
DEF = re.compile(rb'^(?:void|bool) ('+OP+rb')\(Client& m,u32 pc(?:,Word p\d+)*\) \{\n(?:    [^\n]*\n)+\}\n', re.M)
DECL = re.compile(rb'^(?:void|bool) ('+OP+rb')\(Client& m,u32 pc(?:,Word p\d+)*\);\n',re.M)
CALL = re.compile(rb'('+OP+rb')\(m,('+HEX+rb')((?:,'+HEX+rb'u(?:ll)?)*?)\);')

def need(ok,msg):
    if not ok: raise ValueError(msg)

def sha(p):
    with p.open('rb') as f: return hashlib.file_digest(f,'sha256').hexdigest()

def pin(p,d):
    have=sha(p); need(have==d,f'bad SHA {p}: {have}'); return have

def digest(b): return hashlib.sha256(b).hexdigest()

def load_tools(run):
    global phys,ret,old,kernels
    v=run/'verifiers/GapPhysical'
    for k,h in TOOLS.items(): pin(v/k,h)
    # Only reviewed local checker code is imported, never a candidate producer or artifact.
    sys.path.insert(0,str(v))
    import physical as phys, retained as ret, verify as old, kernels

def roster(b):
    need(b.startswith(HEADER) and b.endswith(b'\n') and b'\r' not in b,'approved TSV wire')
    out={}; rows=set(); prev=0
    for l in b[len(HEADER):].splitlines():
        f=l.split(b'\t'); need(len(f)==7 and all(re.fullmatch(HEX,x) for x in f),'approved columns')
        pc,ow,idx,slot,v,i,k=(int(x,16) for x in f)
        need(pc in TLS and pc>prev and 0<ow<=min(idx,pc)<slot<=0xffffffff and pc!=idx and max(idx,pc)<slot and not {pc,idx,slot}&rows and all(x in range(0,32,4) and x!=16 for x in (v,i,k)) and v!=i,'invalid sparse triple')
        prev=pc; rows.update((pc,idx,slot))
        for a,kind in ((pc,'vector'),(idx,'index'),(slot,'block')):out[a]=(kind,ow,v,i,k)
    return out

def op_source(n,form,body,params):
    name='op_'+form+'_'+digest(f'{n}:Step:{body}'.encode())[:16]; sig=f'void {name}(Client& m,u32 pc'+''.join(f',Word p{i}' for i in range(len(params)))+')'
    return name.encode(), (sig+' {\n'+f'    Step s(m,pc,{n});\n    '+body+'\n}\n').encode(),sig.encode()+b';\n'

def plan(pc,n,raw,role):
    if role[0]=='aligned':
        need(raw[:2]==b'\x0f\x28' and len(raw) in (3,4),'original MOVAPS opcode');m=raw[2];mod=m>>6;dst=m>>3&7;base=m&7
        need((mod==0 and base in (0,6) and n==3) or (mod==1 and base==6 and n==4),'original aligned address');disp=(int.from_bytes(raw[3:],'little',signed=True)&0xffffffff) if n==4 else 0
        args=(disp,);body=f'packed_move::load_aligned(m,s,pc,{dst},u32(p0+s.reg({4*base},4)));';form='MOVAPS'
    else:
        kind,owner,v,i,k=role; args=();form='MOV'
        if kind=='vector':need(raw==b'\x64\xa1\x2c\x00\x00\x00' and v==0 or raw==bytes((0x64,0x8b,0x05+(v//4)*8,0x2c,0,0,0)),'FS pointer operand');action=f's.put({v},4,tls_vector(s,pc));'
        elif kind=='index':need(raw==b'\xa1\xf4\xb0\xa6\x00' and i==0 or raw==bytes((0x8b,0x05+(i//4)*8,0xf4,0xb0,0xa6,0)),'absolute TLS index operand');action=f's.put({i},4,tls_index(s,pc));'
        else:
            need(raw==bytes((0x8b,4+(k//4)*8,0x80+(i//4)*8+v//4)) or (v==20 and raw==bytes((0x8b,0x44+(k//4)*8,0x80+(i//4)*8+v//4,0))),'TLS slot operand');action=f's.put({k},4,tls_block(s,pc,s.reg({v},4),s.reg({i},4)));'
        body=action+'\n    s.retire();'
    name,code,decl=op_source(n,form,body,args);stmt=name+b'(m,'+hex(pc).encode()+b''.join(f',{a:#x}u'.encode() for a in args)+b');'; return name,stmt,code,decl

def source_projection(base,post,blocks,pe,roles):
    """Only remove old cases at signed PCs, and replace them with their exact typed call."""
    starts=[b[0] for b in blocks]; groups=collections.defaultdict(dict);plans={};members={};changed={};kernels_src={}
    for pc,r in roles.items():
        lo,hi,ow,name=blocks[bisect.bisect_right(starts,pc)-1];need(lo<=pc<hi and ow==r[1],'selected PC outside signed block owner');groups[f'bands/{lo&~65535:08x}.cpp'][pc]=name
    with (base/'sites.tsv').open('rb') as f:
        next(f)
        for line in f:
            a=line.partition(b'\t')[0]; pc=int(a,16)
            if pc not in roles:continue
            _,sz,_,ow,mn,kind,target,reason=line.rstrip(b'\n').split(b'\t'); n=int(sz);role=roles[pc];expected=(b'MOVAPS',b'stop',b'sse-packed-memory') if role[0]=='aligned' else ((b'MOV',b'stop',b'unknown-thread-field') if role[0]=='vector' else (b'MOV',b'native',b''));need((mn,kind,reason)==expected and not target,'W42 active kind or prior withdrawal'); plans[pc]=plan(pc,n,pe.span(pc-pe.base,n,'.text'),role)
    need(plans.keys()==roles.keys(),'unlisted selected site')
    for rel,pcs in groups.items():
        src=(base/rel).read_bytes();seen=set(); bodies={}
        for m in old.MEMBER.finditer(src):
            name=m[1].decode()
            if name not in pcs.values():continue
            def replace(c):
                pc=int(c[1],16)
                if pc not in pcs:return c[0]
                need(pcs[pc]==name and pc not in seen,'member/case mismatch');seen.add(pc);sym,stmt,code,decl=plans[pc];kernels_src[sym]=code
                return b'case '+c[1]+b':\n// guest '+c[1]+b' size='+c[2]+b' ops='+c[3]+b' kind=native\n'+stmt+b'\n'
            replacement=CASE.sub(replace,m[0]); bodies[name]=(m[0],replacement);src=src.replace(m[0],replacement,1)
        need(seen==set(pcs),'source case missing');members.update(bodies)
        decls={m[1]:m[0] for m in DECL.finditer(src)};body=DECL.sub(b'',src);used=set(re.findall(rb'\b('+OP+rb')\(m,',body));decls.update((plans[p][0],plans[p][3]) for p in pcs);prefix=b'namespace whole {\n';head,sep,rest=body.partition(prefix);need(sep and used<=decls.keys(),'missing operation declaration');projected=head+sep+b''.join(decls[k] for k in sorted(used))+rest
        changed[rel]=digest(projected)
        if post:pin(post/rel,changed[rel])
    opbodies={};new={};allops={}
    for path in sorted((base/'operations').glob('*.cpp')):
        src=path.read_bytes();matches=list(DEF.finditer(src));need(matches and b''.join(m[0] for m in matches)==src[matches[0].start():-2] and src.endswith(b'}\n'),'operation shard grammar');olddefs={m[1]:m[0] for m in matches};allops.update(olddefs)
        ds=dict(olddefs)
        for nm,code in kernels_src.items():
            if nm[-16:-15].decode()!=path.stem:continue
            if nm in ds:need(ds[nm]==code,'operation hash collision')
            else:new[nm]=code;ds[nm]=code
        projected=src[:matches[0].start()]+b''.join(ds[k] for k in sorted(ds))+b'}\n';rel='operations/'+path.name
        if post:pin(post/rel,digest(projected))
        changed[rel]=digest(projected)
    need(len(new)==5 and all(n.startswith(b'op_MOVAPS_') for n in new),'TLS kernel not already present in sealed W42 or aligned kernel disappeared')
    return members,plans,allops,new,changed

def keys_json(b):
    def no_dups(pairs):
        out=dict(pairs);need(len(pairs)==len(out),'duplicate JSON field');return out
    return json.loads(b,object_pairs_hook=no_dups)

def catalog(root,gen):
    cat=keys_json((gen/'generated.json').read_bytes());files=cat['files'];names=set()
    for p in gen.rglob('*'):
        need(not p.is_symlink() and p.resolve().is_relative_to(gen.resolve()),'escaped generated item');
        if p.is_file():names.add(p.relative_to(gen).as_posix())
    need(set(files)|{'generated.json'}==names,'unlisted or missing generated file')
    for k,h in files.items():pin(gen/k,h)
    return cat

def catalog_delta(b,c,o,root,base,post,changed):
    need(set(b)==set(c) and {k:v for k,v in b.items() if k not in ('files','inputs')}=={k:v for k,v in c.items() if k not in ('files','inputs')},'catalog scope');bi=b['inputs'];ci=c['inputs'];need({k:v for k,v in bi.items() if k!='compiler'}=={k:v for k,v in ci.items() if k!='compiler'},'authority changed');comp=dict(bi['compiler']);changed_inputs={'tools/lift/whole/generate.py':o.generator_sha,'tools/lift/whole/sparse_tls.py':o.producer_sha,'tools/lift/whole/aligned_move.py':o.aligned_sha, f'runs/{POST}/approved.tsv':o.approved_sha}
    comp.update(changed_inputs)
    for k,h in comp.items():pin(root/k,h)
    need(ci['compiler']==comp,'changed or extraneous generator inputs');need(set(b['files'])==set(c['files']),'generated file-set changed')
    for k,h in b['files'].items():need(c['files'][k]==changed.get(k,h),'prior or projected generated artifact changed: '+k)

def run(o):
    root=o.root.resolve();base=(root/o.baseline).resolve();run=base.parent
    need(base==root/'runs'/BASE/'generated' and (o.baseline_sha,o.baseline_catalog_sha,o.baseline_index_sha)==(SITES,CAT,INDEX),'expected sealed W42 baseline');pin(run/'INDEX.json',INDEX);pin(base/'generated.json',CAT);pin(base/'sites.tsv',SITES);idx=keys_json((run/'INDEX.json').read_bytes());need(idx['integrity']['generated/sites.tsv']==SITES and idx['integrity']['generated/generated.json']==CAT,'index closure');bc=catalog(root,base);pin(run/'export/functions.tsv',bc['inputs']['functions']);ap=(root/o.approved).resolve();pin(ap,o.approved_sha);roles=roster(ap.read_bytes());roles.update((pc,('aligned',0)) for pc in MOVAPS)
    guest=root/'Storm Hawks Sky Race/dev/game/sho.exe';pin(guest,GUEST);load_tools(run);gp=phys.Image(guest.read_bytes(),0x14c);pre,blocks,edges=old.program((base/'program.cpp').read_bytes());ob=run/'build';mp=ob/'skyrace-offline.map';ex=ob/'skyrace-offline.exe';pin(mp,idx['integrity']['build/skyrace-offline.map']);pin(ex,idx['link']['sha256']);op=phys.Image(ex.read_bytes());os,om,osec=phys.symbols(mp);phys.table(op,os,om,blocks,edges);gate=phys.gate(op,os);imports=op.imports();need(idx['link']['imports']==imports,'prior imports');pageinfo=keys_json((base/'image_data.json').read_bytes());pages=phys.pages(op,gp,pageinfo,os);stored=op.span(os['whole::storage_rules()::rules'],pre.count(b'Service::')*12,'.rdata');need(stored,'missing storage rules')
    post=(root/o.post).resolve() if o.post else None
    if post:need(post==root/'runs'/POST/'generated' and (root/o.build).resolve()==post.parent/'build' and (root/o.lift).resolve()==root/'tools/lift','post path mismatch')
    members,plans,allops,new,changed=source_projection(base,post,blocks,gp,roles)
    sys.path.insert(0,str(Path(__file__).resolve().parent));import ledger_checks
    meta,st,held=ledger_checks.metadata(sys.modules[__name__],base,blocks,roles,allops,new);changed.update(meta)
    result={'mode':'pre','approved_sha256':o.approved_sha,'baseline_index':INDEX,'baseline_map':idx['integrity']['build/skyrace-offline.map'],'baseline_exe':idx['link']['sha256'],'permission':False,'blocks':len(blocks),'edges':len(edges),'frame_edges':sum(e[3]!=0 for e in edges),'host_imports':sum(map(len,imports.values())),'guest_pages':pages,'gate_sha256':digest(gate),'operations':len(allops),'selected':{hex(pc):[role[0],plans[pc][0].decode()] for pc,role in sorted(roles.items())},'new_operations':sorted(k.decode() for k in new),'changed_members':sorted(members)}
    result.update(changed_files={k:h for k,h in sorted(changed.items()) if bc['files'][k]!=h},projected_calls={hex(k):p[1].decode() for k,p in sorted(plans.items())},held_thread_fields=held,functions_with_stops=st['functions_with_stops'],kinds=st['kinds'])
    if not post:return result
    pc=catalog(root,post);catalog_delta(bc,pc,o,root,base,post,changed);nb=post.parent/'build';ns,nm,nsec=phys.symbols(nb/'skyrace-offline.map');np=phys.Image((nb/'skyrace-offline.exe').read_bytes());phys.table(np,ns,nm,blocks,edges);need(phys.gate(np,ns)==gate and np.imports()==imports,'gate or import table differs');need(set(op.secs)==set(np.secs) and all(op.secs[k][3]==np.secs[k][3] for k in op.secs),'PE section policy differs');need(phys.pages(np,gp,pageinfo,ns)==pages and np.span(ns['whole::storage_rules()::rules'],len(stored),'.rdata')==stored,'storage/page permission differs');need(set(ns)==set(os)|{'whole::'+k.decode() for k in new},'extra or removed mapped generated kernel');need(set(ns)&{'whole::'+k.decode() for k in allops}=={'whole::'+k.decode() for k in allops},'prior kernel absent')
    for k,h in idx['source_snapshot'].items():
        if k.startswith('tools/lift/') and Path(k).suffix in ('.hpp','.cpp'):pin(root/k,GUARD if k=='tools/lift/whole/packed_move.hpp' else h)
    sys.path.insert(0,str(Path(__file__).resolve().parent));import bound_code
    result['retained_members']=ret.projection(ob,nb,op,np,osec,nsec,om,nm,skip=members);need(result['retained_members']['members']+len(members)==len(blocks),'missing retained physical member')
    result['changed_member_readback'],result['kernels_runtime']=bound_code.prove(sys.modules[__name__],ob,nb,op,np,os,ns,om,nm,osec,nsec,members,plans,allops,new)
    result.update(mode='post',map_sha256=sha(nb/'skyrace-offline.map'),exe_sha256=sha(nb/'skyrace-offline.exe'),guard_sha256=GUARD);return result

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('root','baseline','approved','post','build','lift'):p.add_argument('--'+k,type=Path,required=k in ('root','baseline','approved'))
    for k in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','generator-sha','producer-sha','aligned-sha'):p.add_argument('--'+k,required=k.startswith(('baseline','approved')))
    o=p.parse_args();need(not o.post or all((o.build,o.lift,o.generator_sha,o.producer_sha,o.aligned_sha)),'post requires build, lift and producer hashes');print(json.dumps(run(o),indent=2))
if __name__=='__main__':main()
