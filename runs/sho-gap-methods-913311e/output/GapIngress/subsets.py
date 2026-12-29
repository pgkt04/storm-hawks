"""Prove wire acceptance/refusal over every real singleton, no guest execution."""
from pathlib import Path
import argparse
import json
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import ingress as g


def test(root,report):
    here=Path(__file__).resolve().parent
    out=g.pinned(here/'proposed.tsv',report['proposed']);ix=json.loads(g.pinned(root/'runs/sho-gap-methods-913311e/trial/index.json',g.INDEX));r={int(k,16):v['ranges'] for k,v in ix['bodies'].items()};legal={int(v['entry'],16) for v in g.tab(out)};held={int(v['entry'],16) for v in g.tab(g.pinned(here/'held.tsv',report['held_sha']))};g.need(legal.isdisjoint(held) and legal|held==r.keys(),'partition')
    full=sorted(legal);checks=0
    for ks in [[],full,full[::2],full[1::2],*([e] for e in full)]:
        wire=g.roster(ks,r);g.need(g.check_subset(wire,g.sha(wire),out)==len(ks),'valid subset');checks+=1
    rejected=0
    for e in held:
        # Well-formed, correctly hashed *complete* held geometry: no textual reason for refusal.
        wire=g.roster({e},r)
        try:g.check_subset(wire,g.sha(wire),out)
        except ValueError:rejected+=1
        else:raise ValueError('held entry accepted '+hex(e))
    print(json.dumps({'valid_subsets':checks,'denied_exact_singletons':rejected,'empty_sha':g.sha(g.roster([],r)),'full_sha':g.sha(out),'evens_sha':g.sha(g.roster(full[::2],r)),'odds_sha':g.sha(g.roster(full[1::2],r))},sort_keys=True))

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,required=True);a=p.parse_args();test(a.root,json.loads((Path(__file__).resolve().parent/'counts.json').read_bytes()))
