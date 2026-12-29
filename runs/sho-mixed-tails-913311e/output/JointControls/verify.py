"""Independent W46 source-control projection; trusted static data and text only."""
import argparse
from pathlib import Path
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
from registry import *
import bundle


def contexts(labels,roots,wrappers,rows,sites):
    # Relational joins of signed metadata, not execution or inferred control paths.
    primary=[]; joins=[]; assigned=defaultdict(set)
    for address,group in labels.items():
        for q in group:
            if q['category']=='issued-ingress-owner':continue
            primary.append(q['row']); a=int(address,16)
            if a in roots:nexts=[(a,[])]
            else:nexts=[(int(w['target'],16),[w['pc']]) for w in wrappers.values() if w['entry']==address]
            for ent,literals in nexts:
                assigned[ent].add(q['row']);joins.append([q['row'],hex(ent),literals]);
    for a,src in rows.items():
        q=sites[a]
        if q[4]!='CALL' or not q[6] or int(q[6],16) not in roots:continue
        need(q[5]=='stop' and q[7]=='call-unresolved-entry' and src.raw[0]==0xe8,'review helper contact grants authority')
    # Only compose finite simple metadata chains; a root already in the path is not revisited.
    all_joins=[]
    for label,target,pcs in joins:
        front=[(int(target,16),pcs,())]
        while front:
            ent,path,anc=front.pop();need(ent not in anc,'metadata cycle');all_joins.append([label,hex(ent),path]);
            for p,q in sites.items():
                if rows[p].entry==ent and q[4]=='CALL' and q[6] and int(q[6],16) in roots:
                    front.append((int(q[6],16),path+[hex(p)],anc+(ent,)))
    need(len(primary)==7 and len(set(primary))==7 and set(x[1] for x in all_joins)==set(map(hex,roots)),'incomplete named metadata contexts')
    return sorted(all_joins)

def run(a):
    root=a.root.resolve(strict=True);runs=root/'runs';base=runs/W42;gen=base/'generated'; roster=runs/W46/'inspection.tsv'
    need(a.baseline.absolute()==gen and a.roster.absolute()==roster and (a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==(SITES,CAT,INDEX,ROSTER),'wrong CLI origin or pin')
    ix=obj(read(base/'INDEX.json',INDEX));cat=obj(read(gen/'generated.json',CAT));need(ix['input_sha256']==IMAGE and ix['live_clearance'] is False and ix['observed_gameplay'] is False and ix['integrity']['generated/generated.json']==CAT and ix['integrity']['generated/sites.tsv']==SITES,'predecessor authority or digest')
    owners=Owners(read(base/'export/functions.tsv',OWNERS));im=Image(read(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)); rows,ends,sel,old=gather(root,read(roster,ROSTER),im,owners)
    policy={int(q['primary_va'],16):'offline:'+q['id'] for q in records(read(root/'tools/offline/checkpoints.tsv',cat['inputs']['policy'])) if q['image']=='sho' and q['if_presented'] in ('gated','unsupported')}
    need(not (set(policy)&set(sel)),'selected byte is a primary policy gate');sites={pc:classify(r,owners,policy,im.iat) for pc,r in rows.items()};tables=literal_tables(rows,sites,im)
    table_storage={p for t in tables for base_ in [int(t[6],16)] for p in range(base_,base_+4*len(t[7].split(',')))}
    orig,c42=published(gen,CAT,SITES,rows,sites,sel,table_storage);link,c45=published(runs/W45/'generated',CAT45,SITES45,rows,sites,sel,table_storage)
    need(orig==link and all(c42['files'][n]==c45['files'][n] for n in ('program.cpp','services.tsv','switches.tsv','sources.cmake')),'issued registry delta intersects review')
    for q in orig['incoming_stops']:
        p=int(q[0],16); src=int(q[3],16);need(owners.owner(p)==src and q[1:3]==('5','1'),'wrong existing ingress owner'); b=im.field(p,5);need(b[0]==0xe9,'unknown ingress diagnostic');relative(Row(p,5,q[4],[],src,'',None,b,b''),int(q[6],16))
    views,wrappers=old_views(runs,rows,sites,sel,old,im);labels=label_view(read(runs/'sho-source-labels-913311e/labels.tsv',LABELS),set(ends),wrappers,orig['incoming_stops'],im,owners)
    need(set(old)==set(wrappers),'other external trial reference to selected bytes');catalog_contacts={}
    for name in ('seeds.tsv','secondary.tsv','last.tsv'):
        for request in records(read(runs/W46/name)):
            entry=int(request['entry'],16);declared=request['cells'].split(','); contacts=sorted([p for p,q in sites.items() if q[6]==hex(entry)]+[pc for pc,w in wrappers.items() if w['target']==hex(entry)])
            need(declared==list(map(hex,contacts)) and entry not in catalog_contacts,'mismatched explicit request contacts');catalog_contacts[entry]=declared
    cut=references(rows,sites,owners,ends,tables); joined=contexts(labels,set(ends),wrappers,rows,sites)
    expected={'sites.tsv':text(SITE_FIELDS,sites.values()),'tables.tsv':text(TABLE_FIELDS,tables),'provenance.tsv':text(PROV_FIELDS,[r.prov() for r in rows.values()])}
    report=dict(scope='detached-static-only',runtime_authority=False,linked=False,source_pins={'W42_INDEX':INDEX,'W42_catalog':CAT,'W45_catalog':CAT45,'W39_labels':LABELS,'manifest_W43':OLD_MANIFESTS[W43],'manifest_W44':OLD_MANIFESTS[W44],'original':IMAGE,'roster':ROSTER,'trials':TRIALS},kinds=Counter(v[5] for v in sites.values()),stops=Counter(v[7] for v in sites.values() if v[7]),entries=len(ends),rows=len(rows),original_bytes=len(sel),expected={k:sha(v) for k,v in expected.items()},registrations_W42_W45=orig,previous_detached=views,wrappers=wrappers,labels=labels,named_metadata_joins=joined,tables=[dict(zip(TABLE_FIELDS,row,strict=True)) for row in tables],**cut)
    report['signed_request_contacts']={hex(k):v for k,v in catalog_contacts.items()}
    if a.post:
        need(a.post.absolute()==runs/W46/'sources' and a.post.absolute()==a.post.resolve(strict=True),'wrong post source directory'); fs={f.name:read(f) for f in a.post.iterdir()}; prologue,known,templates=bundle.witnesses(gen,cat,{r.m for r in rows.values()});report['post']=bundle.validate(fs,rows,ends,sites,expected,prologue,known,templates)
        need(report['post']['files']['manifest.json']=='a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1','immutable W46 publication seal')
    if a.emit:
        need(not a.post,'projection files only in pre mode');(HERE/'sites.tsv').write_bytes(expected['sites.tsv']);(HERE/'references.tsv').write_bytes(text(['pc','role','destination'],cut['references']));(HERE/'aliases.tsv').write_bytes(text(['row','category','source','line','scope','name','role','target','witness'],[tuple(str(q[k]) for k in ['row','category','source','line','scope','name','role','target','witness']) for q in sorted([q for g in labels.values() for q in g],key=lambda q:q['row'])]));
    return report

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True);p.add_argument('--roster',type=Path,required=True)
    for name in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','roster-sha'):p.add_argument('--'+name,required=True)
    p.add_argument('--post',type=Path);p.add_argument('--emit',action='store_true',help="write independent sites, references and alias evidence beside this script (pre only)"); a=p.parse_args()
    try:r=run(a)
    except (OSError,ValueError,KeyError,IndexError,TypeError) as ex:p.exit(1,'Rejected: '+str(ex)+'\n')
    print(json.dumps(r,sort_keys=True,indent=2))

if __name__=='__main__':main()
