"""Independent W46 physical source projection. Reads inert signed data only; no translator imports."""
import argparse
from collections import Counter
from itertools import groupby
import json
from pathlib import Path
import re,sys
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import records as rec
import kernels, cuts
from records import need,sha,checked,tsv,pack

W45='ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
# Independently signed sibling roles own content derivation for these two payloads.
SIDECARS={'provenance.tsv':'cc5d78c6d6ecfc9bcc0c68d13d66e17b3121899cb303df6c50ae73b9eebfbecd','tables.tsv':'8ce3c653fdd2f7864b611895e8d5aec24b3f5915b1a70b69b113cb25e7a70965'}
BAND_HEADER=['#include "repe_cmpsb.hpp"','#include "string_step.hpp"','#include "service.hpp"','#include "text_calls.hpp"','namespace whole {']
SITE='va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
LOC='entry\tend\tpc\tline'
CASE='entry\tend\tpc\tline\tsize\tmnemonic\tkind\ttarget\treason\tlayer\tmode\tdonor\tkernel\targs\traw\twidths\tops_sha256\tstatement'
BLOCK=re.compile(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},$',re.M)

def text(lines):return ('\n'.join(lines)+'\n').encode('ascii')
def json_bytes(data):return (json.dumps(data,indent=2,sort_keys=True)+'\n').encode('ascii')
def tuples(buf,fields):
    got=list(tsv(buf));need(list(got[0])==fields,'wrong fields');return got

def statement(c,r,uses,stops):
    pc=r.pc;end=pc+r.size
    if pc in stops:
        _,_,to,why=stops[pc]
        if not why:
            need(r.form=='RET','return form');return 'ret','','',f'return ret(m,{pc:#x},{r.size},0);'
        need(r.form=='CALL' or (r.form=='JMP' and r.ops[-1][0]=='BRANCHIND'),'unexpected held class');return 'stop',to,why,f'return stop({pc:#x},"{r.form}","{why}"); // {pack(r.ops)}'
    name,args=uses[pc];call=f'{name.decode()}(m,{pc:#x}{args.decode()})';op,_,ins=r.ops[-1]
    if op in ('BRANCH','CBRANCH'):
        (space,to,width)=ins[0];need(space=='ram' and width==4 and to in c.rows and c.rows[to].entry==r.entry,'branch leaves orphan or misaligned');need(op=='BRANCH' or (end in c.rows and c.rows[end].entry==r.entry),'conditional continuation leaves orphan');return 'branch',hex(to),'',f'return branch(0x0,{to:#x},{end:#x},{call});'
    need(not r.form.startswith('J') and r.form not in ('CALL','RET'),'unbound transfer');return 'native','','',call+';'

def geometry(c,header,defs,uses,details,stops):
    source=[];sites=[SITE];locations=[LOC];cases=[CASE];counts=Counter();reasons=Counter();blocks=[];statements={};site_dict={}
    for band,g in groupby(c.rows.values(),lambda r:r.pc>>16):
        rr=list(g);names={uses[r.pc][0] for r in rr if r.pc in uses};source+=BAND_HEADER
        source.extend(defs[n].split(b' {\n')[0].decode()+';' for n in sorted(names))
        for entry,group in groupby(rr,lambda r:r.entry):
            source += [f'Transfer orphan_{entry:08x}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {'];first=len(source)+1;tally=Counter()
            for r in group:
                pc=r.pc;kind,target,reason,line=statement(c,r,uses,stops);nline=len(source)+1;end=c.spans[entry];counts[kind]+=1;tally[kind]+=1
                if reason:reasons[reason]+=1
                site=f'{pc:#x}\t{r.size}\t{len(r.ops)}\t\t{r.form}\t{kind}\t{target}\t{reason}';sites.append(site);site_dict[pc]=site
                locations.append(f'{entry:#x}\t{end:#x}\t{pc:#x}\t{nline}');source.extend([f'case {pc:#x}:',f'// guest {pc:#x} size={r.size} ops={len(r.ops)} kind={kind}',line]);statements[pc]=line
                if pc in uses:name,args=uses[pc];mode,d,_=details[pc];layer='w42'
                else:name,args=b'',b'';layer,d,*_=stops[pc];mode='cut' if kind=='stop' else 'ret'
                cases.append('\t'.join([hex(entry),hex(end),hex(pc),str(nline),str(r.size),r.form,kind,target,reason,layer,mode,hex(d),name.decode(),args.decode(),r.raw.hex(),r.widths.hex(),sha(pack(r.ops).encode()),line]))
            need(kind in ('ret','branch','stop') and pc+r.size==c.spans[entry],'unclosed orphan')
            blocks.append([hex(entry),hex(end),first,len(source)-2,sum(tally.values()),tally['stop']]);source+=['default: return stop(pc,"dispatch","unaligned instruction");','}','}']
        source+=['}']
    for bucket,g in groupby(sorted(defs,key=lambda k:(k[-16],k)),lambda k:k[-16]):
        source+=header.decode().splitlines()
        for n in g:source+=defs[n].decode().splitlines()
        source+=['}']
    data={'review.cpp':text(source),'locations.tsv':text(locations),'sites.tsv':text(sites)}
    files={**{k:sha(v) for k,v in data.items()},**SIDECARS};manifest=dict(schema=1,entries=len(blocks),rows=len(c.rows),kernels=len(defs),scope='detached-mixed-only',runtime_authority=False,linked=False,predecessor_index=rec.INDEX,roster=rec.ROSTER,owners=rec.OWN,trials=rec.TRIALS,kinds=counts,stops=reasons,files=files);data['manifest.json']=json_bytes(manifest)
    report=dict(manifest,blocks=blocks,physical_lines=len(source),manifest_sha256=sha(data['manifest.json']),case_sha256=sha(text(cases)),cut_donors=len({(q[0],q[1]) for q in stops.values()}),kernel_donors=len({x[1] for x in details.values()}),witness_classes=Counter(x[0] for x in details.values()))
    return data,text(cases),report,statements,site_dict

def prior(c,statements,site_dict):
    info=c.isolation();w45=c.root/'runs/sho-machine-fields-913311e/generated';manifest=json.loads(checked(w45/'generated.json',W45));need(manifest['inputs']['functions']==rec.OWN and manifest['inputs']['listing']==rec.LIST,'W45 inputs');unchanged={}
    for f in ('program.cpp','sources.cmake','services.tsv','switches.tsv'):
        need(manifest['files'][f]==c.files[f],'registration delta '+f);checked(w45/f,c.files[f]);unchanged[f]=c.files[f]
    p=json.loads(checked(w45/'program.json',manifest['files']['program.json']));q=json.loads(c.payload('program.json'))
    for k in ('sources','functions','blocks','entry','local_effects','instructions'):need(p[k]==q[k], 'W45 registration '+k)
    blocks=[]; pcs=set();prog=c.payload('program.cpp')
    for m in BLOCK.finditer(prog):
        a,b,o=[int(v,16) for v in m.group(1,2,3)]
        if not any(a<d and s<b for s,d in c.spans.items()):continue
        need(o==0 and m[4]==f'orphan_{a:08x}'.encode(),'registered mixed extent is not orphan');cur=a
        while cur<b:
            need(cur in c.rows and c.rows[cur].layer=='w42-listed','nonlisted byte in registered slice');pcs.add(cur);cur+=c.rows[cur].size
        need(cur==b,'registration cut split');blocks.append([hex(a),hex(b)])
    need(pcs=={pc for pc,r in c.rows.items() if r.layer=='w42-listed'},'borrowed slices do not explain all overlap'); seen=set()
    for line in c.payload('sites.tsv').splitlines()[1:]:
        a=int(line[:line.index(b'\t')],16)
        if a in c.rows:need(a not in seen and line.decode()==site_dict[a],'changed previous issued ledger');seen.add(a)
    need(seen==pcs,'missing or extra old case');
    for b,gg in groupby(sorted(pcs),lambda a:a&~65535):
        src=kernels.scan_source(c.payload(f'bands/{b:08x}.cpp'))
        for pc in gg:need(src[pc][5].decode()==statements[pc],'W42 original statement mismatch '+hex(pc))
    overlaps={}
    for parent,h in rec.ANCESTORS.items():
        d=c.root/'runs'/parent/'sources';m=json.loads(checked(d/'manifest.json',h));src=kernels.scan_source(checked(d/'review.cpp',m['files']['review.cpp']));n=0
        for line in checked(d/'sites.tsv',m['files']['sites.tsv']).splitlines()[1:]:
            a=int(line.split(b'\t',1)[0],16)
            if a in c.rows:need(line.decode()==site_dict[a] and src[a][5].decode()==statements[a],'changed prior unissued case '+hex(a));n+=1
        overlaps[parent]=n
    return dict(info,w45_catalog=W45,unchanged=unchanged,registered_overlaps=blocks,w42_overlap_cases=len(pcs),unissued_overlap_cases=overlaps)

def identical(name,actual,expect):
    if actual==expect:return
    i=next((i for i,(a,b) in enumerate(zip(actual,expect)) if a!=b),min(len(actual),len(expect)))
    raise ValueError(f'{name}: byte {i}, physical line {expect.count(bytes([10]),0,i)+1}')

def post(path,data):
    files=set(data)|set(SIDECARS);need(path.is_dir() and not path.is_symlink() and {p.name for p in path.iterdir()}==files,'post scope must contain exactly six expected files')
    for name in files:
        p=path/name;need(not p.is_symlink() and p.is_file(),'post payload must be ordinary file');a=p.read_bytes()
        if name in data:identical(name,a,data[name])
        else:need(sha(a)==SIDECARS[name], 'sidecar digest '+name)

def get_args():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--root',type=Path,default=Path.cwd());ap.add_argument('--baseline',type=Path,default=Path('runs/sho-gap-methods-913311e/generated'));ap.add_argument('--roster',type=Path,default=Path('runs/sho-mixed-tails-913311e/inspection.tsv'));ap.add_argument('--baseline-sha',default=rec.SITES);ap.add_argument('--baseline-catalog-sha',default=rec.CAT);ap.add_argument('--baseline-index-sha',default=rec.INDEX);ap.add_argument('--roster-sha',default=rec.ROSTER);ap.add_argument('--post',type=Path)
    g=ap.add_mutually_exclusive_group();g.add_argument('--cases',action='store_true');g.add_argument('--discover',action='store_true');g.add_argument('--controls',action='store_true');return ap.parse_args()

def main():
    a=get_args();need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==(rec.SITES,rec.CAT,rec.INDEX,rec.ROSTER),'wrong supplied pin')
    import controls
    if a.controls:sys.stdout.buffer.write(json_bytes(controls.run()));return
    root=a.root.resolve();c=rec.Corpus(root,root/a.baseline,root/a.roster)
    if a.discover:
        donors,missing=kernels.discover(c);need(not missing,'missing typed witness');sys.stdout.buffer.write(text(['pc\tdonor']+[f'{p:#x}\t{d:#x}' for p,d in sorted(donors.items())]));return
    rejected=controls.run()
    drows=tuples((HERE/'donors.tsv').read_bytes(),['pc','donor']);donors={int(r['pc'],16):int(r['donor'],16) for r in drows};need(len(drows)==len(donors),'duplicate witness');h,b,u,detail=kernels.rejoin(c,donors);stops=cuts.discover(c);data,cases,report,statements,sites=geometry(c,h,b,u,detail,stops);report['isolation']=prior(c,statements,sites);report['synthetic_rejections']=rejected
    if a.post is not None:post(root/a.post,data);report['post']='matched'
    sys.stdout.buffer.write(cases if a.cases else json_bytes(report))

if __name__=='__main__':main()
