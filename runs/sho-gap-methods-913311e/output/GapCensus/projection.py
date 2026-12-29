"""Expected control-label projection only, not source generation or activation."""
from pathlib import Path
import hashlib
import json
from prior import HDR,PINS,n,ok,pin,program
KINDS={'noncontrol':'native','local-jump':'branch','local-conditional':'branch','ordinary-triple':'call','near-return':'ret'}

def additions(rows,selected):
    selected=set(selected);out={};calls={}
    for entry,va,size,ops,m,w,disposition,t,support,wit in rows:
        if n(entry) not in selected:continue
        kind=KINDS.get(disposition);ok(kind and support in ('control-template','exact-native-witness','one-bound-imm32-witness'),'held or unconfirmed disposition in projection');pc=n(va);ok(pc not in out,'duplicate W42 label')
        need_target=kind in ('branch','call');ok(bool(t)==need_target,'projected target field');out[pc]=f'{va}\t{size}\t{ops}\t{entry}\t{m}\t{kind}\t{t}\t\n'.encode('ascii')
        if kind=='call':calls[pc]=(n(t),pc+size)
    return out,calls

def weave(old,old_sha,added):
    stripped=hashlib.sha256();full=hashlib.sha256();hdr=next(old,b'');ok(hdr==HDR,'site header');stripped.update(hdr);full.update(hdr);queue=iter(sorted(added));nxt=next(queue,None);last=-1
    for line in old:
        a=n(line[:line.index(b'\t')]);ok(a>last,'invalid old label order');last=a
        while nxt is not None and nxt<a:full.update(added[nxt]);nxt=next(queue,None)
        ok(nxt!=a,'candidate collides with old label');stripped.update(line);full.update(line)
    while nxt is not None:full.update(added[nxt]);nxt=next(queue,None)
    ok(stripped.hexdigest()==old_sha,'residual old site labels altered');return full.hexdigest()

def compare_edges(before,bframes,calls,after,aframes):
    ok(calls.keys().isdisjoint(before) and after==before|calls and aframes==bframes,'old/new edge or frame semantics changed')

def project(root,name,rows,selected,post=None,post_sha=None):
    p=root/'runs'/name/'generated';S,C,_,_=PINS[name];add,calls=additions(rows,selected)
    with (p/'sites.tsv').open('rb') as f:expected=weave(f,S,add)
    receipt={'sites_sha256':expected,'additions':len(add),'ordinary_triples':len(calls),'new_handler_calls':0,'new_service_sites':0,'new_indirect_edges':0,'new_root_permissions':0,'post_checked':False}
    if post is not None:
        old=json.loads(pin(p/'generated.json',C))['files'];f=json.loads(pin(post/'generated.json',post_sha))['files'];ok(f['sites.tsv']==expected,'unexpected emitted control label table')
        with (post/'sites.tsv').open('rb') as src:ok(hashlib.file_digest(src,'sha256').hexdigest()==expected,'stale post sites')
        for k in ('services.tsv','switches.tsv'):
            ok(f[k]==old[k],k+' changed');pin(post/k,old[k])
        before,bframes=program(pin(p/'program.cpp',old['program.cpp']));after,aframes=program(pin(post/'program.cpp',f['program.cpp']));compare_edges(before,bframes,calls,after,aframes);receipt['post_checked']=True
    return receipt
