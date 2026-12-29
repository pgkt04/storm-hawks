"""Independent local cut for Main's named pair. Graph of immutable site labels only."""
import argparse
from collections import defaultdict, deque
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import sys

spec=importlib.util.spec_from_file_location('jump_layout',Path(__file__).with_name('layout.py'))
L=importlib.util.module_from_spec(spec); sys.modules[spec.name]=L; spec.loader.exec_module(L)
PAIR={0x72a846,0x72aad2}
PAIR_SHA='f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
LOCAL='72ee695022819a5a467d33b12aa95397669739ee00221e14a73dec38c5afb704'
WINDOWS='35c83ed9eea831461ce9ee355e61444debee75edbde5ef4214bbca869ca3f116'


def cut(nodes,starts,overlay):
    todo=deque(sorted(starts)); reached=set(); leaves=set(); outward=set(); edges={}
    while todo:
        p=todo.popleft()
        if p in reached: continue
        reached.add(p)
        if p not in nodes: outward.add(p); continue
        n,owner,m,k,t=nodes[p]; nxt=p+n
        if p in overlay: succ=overlay[p]
        elif k=='branch':
            L.need(t is not None and (m=='JMP' or m.startswith('J')),'unknown branch form')
            succ=(t,) if m=='JMP' else (t,nxt)
        elif k=='call':
            # Either call returns along its own continuation or control leaves this owner.
            # Include both; no matched stack, arguments or reachability assumptions are needed.
            L.need(t is not None,'call without target'); succ=(t,nxt)
        elif k in ('native','service','invoke','bind','data'): succ=(nxt,)
        elif k in ('ret','stop'): leaves.add(p); succ=()
        else: raise ValueError('unexpected site kind in target owner: '+k)
        edges[p]=tuple(succ); todo.extend(s for s in succ if s not in reached)
    return reached,leaves,outward,edges


def terminating(edges, terminal):
    # Universal, not existential: a reachable cycle plus a path to a stop is not a finite cut.
    done={terminal}
    while True:
        more={p for p,v in edges.items() if v and p not in done and all(q in done for q in v)}
        if not more: return done==edges.keys()
        done.update(more)


def main(a):
    L.need((a.baseline_sha,a.baseline_catalog_sha,a.requested_sha)==(L.PIN_SITES,L.PIN_CATALOG,PAIR_SHA),'independently pinned request')
    cat=json.loads(L.pinned(a.baseline/'generated.json',a.baseline_catalog_sha))['files']; L.need(cat['sites.tsv']==a.baseline_sha,'catalog pair')
    original=L.pinned(a.baseline/'sites.tsv',a.baseline_sha); program=L.blocks_from_program(L.pinned(a.baseline/'program.cpp',cat['program.cpp']))
    local=L.pinned(a.receipts/'proposed.tsv',LOCAL); raw=local.splitlines(keepends=True)
    selected=raw[0]+b''.join(l for l in raw[1:] if int(l.partition(b'\t')[0],16) in PAIR)
    L.need(hashlib.sha256(selected).hexdigest()==a.requested_sha,'requested two canonical rows')
    rows={int(r['pc'],16):r for r in L.tsv(selected)}; own={int(r['owner'],16) for r in rows.values()}
    by_owner=defaultdict(dict); nodes={}; wanted=set(); exemptions=set(); allguards=set()
    for r in L.tsv(L.pinned(a.receipts/'windows.tsv',WINDOWS)):
        allguards.update(range(int(r['cmp'],16),int(r['pc'],16)+7))
    for line in io.BytesIO(original):
        if line.startswith(b'va\t'): continue
        v,z,_,o,m,k,t,_=line.rstrip(b'\n').split(b'\t'); owner=int(o,16) if o else 0
        if owner not in own: continue
        p=int(v,16); row=(int(z),owner,m.decode(),k.decode(),int(t,16) if t else None)
        by_owner[owner][p]=row; nodes[p]=row; wanted.add(p)
    roots=defaultdict(set)
    def add(p,why):
        if p in nodes: roots[p].add(why)
    for owner in own: add(owner,'function-entry')
    for p,_,owner in program.rows:
        if owner in own: add(p,'block-start-overapprox')
    for line in io.BytesIO(original):
        if line.startswith(b'va\t'): continue
        v,z,_,o,m,k,t,_=line.rstrip(b'\n').split(b'\t'); p=int(v,16); nextpc=p+int(z); owner=int(o,16) if o else 0
        # Even a foreign/orphan stopped site with an explicit edge is counted. Likewise a
        # contiguous exterior byte successor, without guessing whether the original can fall through.
        if t:
            dest=int(t,16)
            if dest in nodes and nodes[dest][1]!=owner: add(dest,f'foreign-target@{p:#x}')
        if nextpc in nodes and nodes[nextpc][1]!=owner: add(nextpc,f'foreign-next@{p:#x}')
    allcases={}
    for p,r in rows.items():
        cases=tuple(int(x,16) for x in r['targets'].split(',')); allcases[p]=cases
        table=int(r['table'],16); exemptions.update((table+4*i,c) for i,c in enumerate(cases))
    image=L.Text(L.pinned(a.root/'Storm Hawks Sky Race/dev/game/sho.exe',L.PIN_IMAGE))
    for addr,p in image.literal_refs(wanted):
        if (addr,p) not in exemptions: add(p,f'possible-word@{addr:#x}')
    hist=a.root/'runs/sho-wave2-913311e/output/CoverageMap/data'
    for fn,keys in [('seeds.tsv',('va','redirect')),('funclets.tsv',('va',)),('eh_stubs.tsv',('stub',))]:
        for r in L.tsv(L.pinned(hist/fn,L.W2_PINS[fn])):
            for key in keys:
                if r[key]: add(int(r[key],16),fn)
    for r in L.tsv(L.pinned(a.root/'tools/offline/checkpoints.tsv',L.PIN_CHECKPOINT)):
        if r['image']=='sho':
            for x in [r['primary_va'],*r['additional_evidence_vas'].split()]:
                if x!='-': add(int(x,16),'checkpoint')
    out={}
    for p,r in rows.items():
        owner=int(r['owner'],16); localnodes=by_owner[owner]; localroots=set(localnodes)&roots.keys()
        cut0=cut(localnodes,localroots,{}); cut1=cut(localnodes,localroots,allcases)
        L.need(p not in cut0[0] and cut0==cut1,'enabled switch reachable from conservative root set')
        reached,stops,leaves,edges=cut(localnodes,allcases[p],allcases)
        default=int(r['default'],16)
        L.need(not reached&allguards and not (reached&cut0[0]) and not leaves,'case overlaps guard or reachable ingress, or reaches exterior')
        L.need(terminating(edges,default),'a case path may fail to terminate at the original default stop')
        L.need(stops=={default} and localnodes[default][2:4]==('JMP','stop'),'non-default terminal or changed default')
        L.need(all(localnodes[s][3] in ('native','branch','stop') for s in reached),'case reaches nonlocal authority')
        out[hex(p)]={'owner':hex(owner),'root_anchors':{hex(t):sorted(roots[t]) for t in sorted(localroots)},'baseline_and_projection_reached_in_owner':len(cut0[0]&localnodes.keys()),'cases':list(map(hex,allcases[p])),'new_arm_nodes':list(map(hex,sorted(reached))),'arm_edges':{hex(v):list(map(hex,edges[v])) for v in sorted(edges)},'all_paths_reach_only_stop':hex(default)}
    print(json.dumps(out,indent=2))


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('root','baseline','receipts'): p.add_argument('--'+k,required=True,type=Path)
    for k in ('baseline-sha','baseline-catalog-sha','requested-sha'): p.add_argument('--'+k,required=True)
    main(p.parse_args())
