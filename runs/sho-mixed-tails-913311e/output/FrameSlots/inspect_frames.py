"""Independent W42/W45 inert host record comparator. Never loads a binary. No --post mode."""
import argparse
import collections
import csv
from io import StringIO
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from records import PE, Map, digest, gather, need, one, signed, source
from geometry import STOPSTMT, bind_header, bound_arm, common, native, witness_form

BASE='sho-gap-methods-913311e'; W45='sho-machine-fields-913311e'
INDEX='33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CAT=('1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7','ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01')
EXE45='286c46db095f73952211fa89764fe3ab97acb15a690dda895e32b50bc0ef15f9'
MAP45='4f7312d313b9f5d8de111b9a6934fb8bf9045e9217dc04910496c8c647d1b7bf'
ROSTER='43347ebff667c64209a56a5e1ba1bbd4bd7f43f3870c628a9837e13d97484235'
MEMBERS=(b'fn_005e9760',b'orphan_007fa550')


def plans(old,new,tls):
    need(tuple(old)==tuple(new),'case labels or order changed')
    changed=set()
    for pc,v in new.items():
        prev=old[pc]; need(prev[:2]==v[:2],'source case instruction width/ops changed')
        moved=pc in tls
        if prev[2]==b'stop':
            m=STOPSTMT.fullmatch(prev[3]); need(m,'baseline stop grammar')
            moved |= (m[2], m[3]) == (b'MOVAPS', b'sse-packed-memory')
        if moved:
            nm,args=native(v[3],pc); need(v[2]==b'native' and prev!=v,'unchanged approved arm')
            if pc in tls:need(nm.startswith(b'op_MOV_') and not args,'unexpected TLS call shape')
            else:need(nm.startswith(b'op_MOVAPS_') and len(args)==1,'unexpected MOVAPS call shape')
            changed.add(pc)
        else:need(prev==v,f'unsigned arm/source delta: {pc:#x}')
    return changed


def key_sha(key):
    return digest(json.dumps(key,default=lambda b:{'bytes':b.hex()},separators=(',',':'),ensure_ascii=True).encode('ascii'))


def analyze(d):
    f=bind_header(d); ret=common(f,d['arms'][None]); need(d['end']-ret==len(f.reload()),'wrong common end')
    armkeys={}; widths={}; outgoing=0; refcounts=collections.Counter()
    for pc,v in d['src'].items():
        a=d['arms'][pc]; key,width,out=bound_arm(f,pc,v,a,ret); armkeys[pc]=key; widths[pc]=width; outgoing=max(outgoing,out)
    for a in [d['header'],*d['arms'].values()]:refcounts.update(r.kind for r in a.ref)
    need(sum(refcounts.values())==d['relocs'], 'member has unconsumed relocation')
    # Header and all arms are adjacent; there are no ignored suffixes or padding intervals.
    arms=list(d['arms'].values()); seq=[d['header'],*arms]; need(all(a.start+len(a.blob)==b.start for a,b in zip(seq,seq[1:])) and arms[-1].start+len(arms[-1].blob)==d['end'],'member byte coverage')
    extent=[d['header'].start,d['end']]; counts=collections.Counter(widths.values())
    report=dict(frame=f.size,client=f.client,pc=f.pc,result=f.result,selector=f.selector,outgoing_end=outgoing,
        extent=list(map(hex,extent)),bytes=extent[1]-extent[0],code_sha256=d['raw_sha'],
        object=d['object_path'],object_sha256=d['object_sha'],unwind_rva=hex(d['uw_rva']),unwind=d['unwind'].hex(),
        vector=hex(d['vector']),slots=d['slots'],hole_aliases=d['slots']-len(d['src']),labels=len(d['src']),
        first_arm=hex(arms[0].start),default=hex(d['default']),common_reload=hex(ret),reload_bytes=f.reload().hex(),
        terminal_REL8=counts[1],terminal_REL32=counts[4],header_bytes=d['header'].blob.hex(),relocations=dict(refcounts))
    return f,armkeys,widths,report


def compare_member(n,a,b,tls,ledger):
    changed=plans(a['src'],b['src'],tls); f,ka,wa,ra=analyze(a); g,kb,wb,rb=analyze(b)
    witnesses={}; old_family=collections.defaultdict(list)
    for pc,src in a['src'].items():
        family=witness_form(f,pc,src,a['arms'][pc]);
        if family is not None and pc not in changed:old_family[family].append(pc)
    for pc in a['src']:
        if pc in changed:
            family=witness_form(g,pc,b['src'][pc],b['arms'][pc]); need(family is not None and old_family[family],f'missing complete predecessor call template {pc:#x}')
            w=old_family[family][0]; witnesses[hex(pc)]=dict(family=family,w42_pc=hex(w),w42_statement=a['src'][w][3].decode(),w45_statement=b['src'][pc][3].decode(),w45_target=hex(b['arms'][pc].ref[0].target)); status='changed:'+hex(w)
        else:
            need(ka[pc]==kb[pc],f'unchanged arm differs after binding fields: {pc:#x}'); status='unchanged'
        ia,ib=a['arms'][pc],b['arms'][pc]; ledger.append((n.decode(),hex(pc),status,hex(ia.start),len(ia.blob),hex(ib.start),len(ib.blob),wa[pc],wb[pc],len(ia.ref),len(ib.ref),digest(ia.blob),digest(ib.blob),key_sha(ka[pc]),key_sha(kb[pc])))
    for member,report in ((a['arms'][None],ra),(b['arms'][None],rb)):
        report['default_sha256']=digest(member.blob);report['default_bytes']=member.blob.hex()
    # Equal literal contents alone must not authorize merging or splitting distinct constant labels.
    forward={}; reverse={}; uses=collections.Counter()
    for pc in [*a['src'],None]:
        if pc in changed:continue
        oldrefs,newrefs=a['arms'][pc].ref,b['arms'][pc].ref
        need(len(oldrefs)==len(newrefs),'unchanged reference count')
        for x,y in zip(oldrefs,newrefs):
            need(x.value==y.value,'unchanged reference identity')
            old_label=(x.kind,x.target);new_label=(y.kind,y.target)
            need(forward.setdefault(old_label,new_label)==new_label, 'unchanged relocation label split')
            need(reverse.setdefault(new_label,old_label)==old_label, 'unchanged relocation label merged')
            uses[x.kind]+=1
    bindings=dict(occurrences=dict(uses),distinct=dict(collections.Counter(kind for kind,_ in forward)),
                  paired_sha256=key_sha(sorted(forward.items())))
    return dict(W42=ra,W45=rb,unplanned=len(ka)-len(changed),changed=len(changed),changed_witnesses=witnesses,defaults_compared=1,unchanged_reference_pairs=bindings),changed


def snapshots(root):
    runs=root/'runs'; index=json.loads(signed(runs/BASE/'INDEX.json',INDEX)); exes=(index['link']['sha256'],EXE45); maps=(index['integrity']['build/skyrace-offline.map'],MAP45)
    txt=signed(runs/W45/'approved.tsv',ROSTER).decode('ascii'); row=one(csv.DictReader(StringIO(txt),delimiter='\t'),'not the signed singleton input'); tls={int(row[c],16) for c in ('pc','index','slot')}; need(len(tls)==3,'TLS case domain')
    stems={n:(n.split(b'_')[1][:4]+b'0000.cpp.obj') for n in MEMBERS}; records=[]
    for i,run in enumerate((BASE,W45)):
        r=runs/run; b=r/'build'; g=r/'generated'; cat=json.loads(signed(g/'generated.json',CAT[i])); pe=PE(signed(b/'skyrace-offline.exe',exes[i])); mp=Map(signed(b/'skyrace-offline.map',maps[i]),set(stems.values())); rows={}
        for n,stem in stems.items():
            rel='bands/'+stem.decode().removesuffix('.obj'); src=source(signed(g/rel,cat['files'][rel]),n)
            rows[n]=gather(b,mp,pe,stem,n,src)
        records.append(rows)
    return records,tls,exes,maps


def inspect(root):
    records,tls,exes,maps=snapshots(root)
    ledger=[]; members={}; allchanges=set()
    for n in MEMBERS:
        rec,changed=compare_member(n,records[0][n],records[1][n],tls,ledger)
        need(changed.isdisjoint(allchanges),'duplicate changed case'); allchanges.update(changed); members[n.decode()]=rec
    need(tls<=allchanges and len(allchanges-tls)==5,'approved frame comparison domain')
    header=('member','pc','projection','w42_rva','w42_size','w45_rva','w45_size','w42_exit_width','w45_exit_width','w42_refs','w45_refs','w42_raw_sha256','w45_raw_sha256','w42_bound_sha256','w45_bound_sha256')
    table=''.join('\t'.join(map(str,row))+'\n' for row in [header,*ledger]).encode('ascii')
    return dict(scope='two host compiler members only; no runtime authority',W42_index=INDEX,catalogs=CAT,executables=exes,maps=maps,approved=ROSTER,members=members,arm_rows=len(ledger),arms_sha256=digest(table)),table


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',required=True,type=Path);p.add_argument('--arms',type=Path);o=p.parse_args()
    report,table=inspect(o.root.resolve());
    if o.arms is not None:o.arms.write_bytes(table)
    print(json.dumps(report,indent=2,sort_keys=True))
