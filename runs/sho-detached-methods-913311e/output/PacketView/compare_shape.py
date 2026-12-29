"""Compare ViewShape's data (not code) against independently recomputed wire projections."""
import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path

W=Path(__file__).resolve().parents[2]


def need(x,m):
    if not x: raise ValueError(m)


def sealed(path,digest):
    blob=path.read_bytes();need(sha256(blob).hexdigest()==digest,'input seal: '+str(path));return blob


def compact(x):return json.dumps(x,separators=(',',':')).encode('ascii')


def expected(root):
    log=W/'logs/PacketView'
    pub=json.loads(sealed(log/'post.json','92d10f09c61ccd81c3fdaa0a4f8b49080e44b1c5b1912e2df8285cf598e12097'))
    post=pub.pop('post')
    need(pub==json.loads(sealed(log/'pre.json','7cd161735e5ffdd711ee1fde3d8876c7996d31a6a40de840bf4660a253ff1540')),'pre/post common ledger')
    pins=pub['inputs']; base=root/'runs/sho-gap-methods-913311e'; old=root/'runs/sho-player-method-913311e'
    w41='6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb'
    idx=json.loads(sealed(old/'INDEX.json',w41));cat=json.loads(sealed(old/'generated/generated.json',idx['integrity']['generated/generated.json']))
    need(cat['files']['gaps.tsv']==pins['original_gaps'],'W41 active gaps origin')
    sealed(old/'generated/gaps.tsv',pins['original_gaps'])
    selected=set(pub['inspection_bodies']); trial=json.loads(sealed(base/'trial/index.json',pins['trial/index.json'])); held=set(pub['trial']['incomplete']);
    sums={k:{'entries':set(),'rows':0,'bytes':0,'ops':0,'widths':Counter(),**{name:sha256() for name in ('listing_sha','widths_sha','raw_sha','joined_sha')}} for k in ('trial','published','inspection','held_prefix')}
    bands=set();selector_count=calls=0
    for line in sealed(base/'trial/packets.jsonl',pins['trial/packets.jsonl']).splitlines():
        e,r,w,h=json.loads(line); pc,n,m,ops=r;s=bytes.fromhex(w);raw=bytes.fromhex(h)
        category='inspection' if hex(e) in selected else 'held_prefix' if hex(e) in held else 'published'
        if category=='inspection':
            bands.add(pc>>16);calls+=(m=='CALL')
        # On this signed corpus only, compare the typed field/sidecar result to the peer's vocabulary refinement.
        mem=[o for o in ops if o[0] in ('LOAD','STORE')]
        need(len(mem)==len(s) and all(type(o[2][0][2]) is int and o[2][0]==['space','ram',0] for o in mem),'typed selectors')
        need(s==bytes([8 if m in ('PUSH','POP','CALL','RET') else 4])*len(mem),'fixed-corpus vocabulary discrepancy')
        selector_count+=len(s)
        for k in (category,'trial'):
            t=sums[k];t['entries'].add(e);t['rows']+=1;t['bytes']+=n;t['ops']+=len(ops);t['widths'].update(s)
            t['listing_sha'].update(compact(r)+b'\n');t['widths_sha'].update(s);t['raw_sha'].update(raw);t['joined_sha'].update(compact([e,r,w])+b'\n')
    for t in sums.values():
        t['entries']=len(t['entries']);t['widths']={str(w):v for w,v in t['widths'].items()}
        for k in ('listing_sha','widths_sha','raw_sha','joined_sha'):t[k]=t[k].hexdigest()
    holes={e:[[hex(a[1]),hex(b[0])] for a,b in zip(d['ranges'],d['ranges'][1:])] for e,d in trial['bodies'].items() if len(d['ranges'])>1}
    ex=pub['external_island_published_sites']; outside=[(v['pc'],v['end']) for rows in ex.values() for v in rows]
    base_keys={'baseline':[pins['published_sites'],pins['generated.json'],pins['publication']],
               'origins':pub['trial']['cells'],'active_sites':pub['counts']['active_site_count'],
               'predecessor_gaps':pub['active_gap_subtraction']['original_gaps'],'active_gaps':pub['active_gap_subtraction']['remaining_gaps'],
               'body_holes':holes, 'unaccounted_clipping':0,
               'held_missing':{e:[v['signed_half_open'][-1]] for e,v in pub['trial']['incomplete'].items()},
               'held_existing_orphans':list(map(list,outside)),'complete':len(trial['bodies'])-len(held),'bands':len(bands),**sums}
    src=sealed(root/'runs/sho-detached-methods-913311e/sources/review.cpp',post['review.cpp'])
    peer_post={'manifest':post['manifest.json'],'files':{k:post[k] for k in ('locations.tsv','sites.tsv','review.cpp')},
               'kinds':post['kinds'],'stops':post['stops'],'kernels':post['kernels'],'calls_denied':calls,
               'blocks':sum(s.startswith(b'Transfer orphan_') and s.endswith(b' {') for s in src.splitlines()),
               'bands':len(bands),'coordinates':post['rows']}
    return base_keys, selector_count, peer_post


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,required=True);p.add_argument('--peer',type=Path,required=True);a=p.parse_args()
    wanted,n,post=expected(a.root.resolve());path=a.peer.resolve(strict=True)
    need(path.parent in ((W/'output/ViewShape').resolve(),(W/'logs/ViewShape').resolve()) or
         path==(W/'logs/PacketView/viewshape-post.json').resolve(), 'unexpected counterpart receipt path')
    blob=path.read_bytes();actual=json.loads(blob)
    need(actual['post']==post,'counterpart post geometry/digest mismatch')
    for k,v in wanted.items():
        need(actual[k]==v,'counterpart value differs: '+k)
    print(json.dumps({'peer_record':path.name,'peer_sha256':sha256(blob).hexdigest(),'metadata_and_partition_keys':sorted(wanted),
                      'input_origins':wanted['origins'],'inspected':wanted['inspection'],'typed_widths_compared':n,
                      'matching_digests':16,'held_gap_sites':len(wanted['held_existing_orphans']),
                      'post':post},indent=2,sort_keys=True))


if __name__=='__main__':main()
