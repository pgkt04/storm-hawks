"""Independent W49 static path proof. No kit code is imported or run."""
from pathlib import Path
import sys, argparse, json
sys.path.insert(0,str(Path(__file__).resolve().parent))
from physical import digest,checked,require,rows,physical,I45,H48,G45

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    for arg in ('root','snapshot','snapshot-sha','baseline','baseline-sha','post','post-sha'):
        parser.add_argument('--'+arg,required=not arg.startswith('post'))
    a=parser.parse_args(); root=Path(a.root); snap=root/a.snapshot; base=root/a.baseline
    require(a.snapshot_sha==I45 and a.baseline_sha==H48 and bool(a.post)==bool(a.post_sha),'anchors')
    index=json.loads(checked(snap/'INDEX.json',I45))['integrity']
    require(index['generated/generated.json']==G45,'generated index')
    gen=json.loads(checked(snap/'generated/generated.json',G45))['files']
    checked(snap/'source/tools/lift/startup.py','3cd4b5814f2fc99faf08216fca308a83910ca3cc790d77d04332f3a44818353f')
    policies=checked(snap/'source/tools/offline/checkpoints.tsv','9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc')
    policy={int(r['primary_va'],16):(r['id'],r['if_presented']) for r in rows(policies) if r['image']=='sho'}
    catalog=json.loads(checked(base/'review/catalog.json',H48))
    sources=json.loads(checked(base/'source-manifest.json',catalog['source_manifest']))
    require(catalog['linked_index']==sources['snapshot_index_sha256']==I45,'link')
    files=sources['files']|{'review/'+k:v for k,v in catalog['files'].items()}
    if a.post:
        post=root/a.post
        updated=json.loads(checked(post/'review/catalog.json',a.post_sha))
        prior={k:v for k,v in catalog['files'].items() if k!='query.py'}
        require(updated['files'].keys()==catalog['files'].keys()|{'frontiers.json'} and
                prior.items()<=updated['files'].items() and updated['source_manifest']==catalog['source_manifest']
                and updated['linked_index']==I45 and updated['observed_gameplay'] is False and
                updated['runtime_authority'] is False,'post provenance')
        checked(post/'source-manifest.json',catalog['source_manifest'])
    def read(rel):
        if a.post: checked(post/rel,files[rel])
        return checked(base/rel,files[rel])
    labels={r['target']:r for r in rows(read('review/targets.tsv'))}
    roots={k:int(r['active']) for k,r in labels.items() if r['status']=='entry'}
    require(len(labels)==1843 and len(roots)==997 and all(labels[k]['owner']==k for k in roots),'targets')
    sites=checked(snap/'generated/sites.tsv',gen['sites.tsv'])
    switches=checked(snap/'generated/switches.tsv',gen['switches.tsv'])
    require(read('review/switches.tsv')==switches,'tables')
    tables={t['pc']:t for t in rows(switches)}
    from graph import prove, adverse
    expected,proof,wanted=prove(sites,tables,policy,roots)
    stats,entries=physical(read,files,gen,sites,roots,tables,wanted)
    require(entries & labels.keys()==roots.keys(),'entry eligibility')
    if a.post:
        actual=checked(post/'review/frontiers.json',updated['files']['frontiers.json'])
        require(actual==expected,'ordered canonical graph, paths or cuts differ')
    print(json.dumps(dict(physical=stats,graph=proof,sha256=digest(expected),bytes=len(expected),controls=adverse(),
                          mode='post' if a.post else 'pre'),sort_keys=True))

if __name__=='__main__':
    main()
