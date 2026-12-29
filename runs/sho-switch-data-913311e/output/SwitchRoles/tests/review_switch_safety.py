"""Cross-model regression probe. Only invented rows, arrays and adjacency; supplied peer file must match an independent digest."""
import argparse
from collections import defaultdict
from hashlib import sha256
import io
import json
from pathlib import Path
import runpy
from struct import pack_into
from types import SimpleNamespace


def require(ok, why):
    if not ok: raise ValueError(why)


def main():
    p=argparse.ArgumentParser(); p.add_argument('peer',type=Path); p.add_argument('peer_sha')
    p.add_argument('--witness',type=Path); p.add_argument('--witness-sha'); p.add_argument('--sites',type=Path); a=p.parse_args()
    require(sha256(a.peer.read_bytes()).hexdigest()==a.peer_sha,'wrong reviewed peer')
    api=runpy.run_path(str(a.peer)); graph=api['Graph'](300); candidate=api['Switch'](150,120,145,148,190,4,240,(160,170,160)); starts=bytearray(300)
    for address in (120,144,145,148,150,160,168,170,190): starts[address]=1
    graph.fall(144,145); graph.fall(145,148); graph.fall(148,150); graph.edge(148,190)
    graph.edge(160,168); graph.edge(168,190); graph.edge(170,190)
    graph.stops[150]='held-dispatch'; graph.stops[190]='held-default'
    checks=lambda:api['case_cut'](graph,candidate,lambda a:120,starts,set(candidate.guard()),set())
    require('not-default-denial' in checks()[2],'unrelated default stop accepted')
    graph.stops[190]='indirect-or-local-branch'
    region,ends,bad=checks(); require(region=={160,168,170,190} and ends=={190} and not bad,'isolated arms failed')
    graph.edge(168,160)
    require('case-cycle' in checks()[2],'cycle with an exit accepted')
    graph.edge(168,144)
    require({'case-guard','case-preguard'}<=checks()[2],'transitive preguard re-entry accepted')
    graph.project({150:candidate}); require(tuple(graph.successors(150))==(160,170),'incorrect overlay')
    graph.project({}); require(tuple(graph.successors(150))==() and graph.inc[160]==[168],'stale overlay predecessor')
    # The peer only scans literal numbers in its fixed address range. This byte vector is
    # constructed here, not obtained from any file. The first text-origin word is unaligned.
    base=api['BASE']; unrelated,case1,case2=base+0x1281,base+0x1285,base+0x1290
    cells=base+0x1024; image=bytearray(0x1300)
    for off,value in ((0x1013,unrelated),(0x1024,case1),(0x1028,case2)):
        pack_into('<I',image,off,value)
    sf=bytearray(case2+1)
    for q in (unrelated,case1,case2): sf[q]=1
    roles=defaultdict(set); tracker=SimpleNamespace(literal=defaultdict(list)); x=SimpleNamespace(table=cells,targets=(case1,case2))
    api['literal_roles'](image,SimpleNamespace(entries=set()),sf,{17:x},roles,tracker)
    require(roles['interior-address']=={unrelated} and tracker.literal[unrelated]==[base+0x1013],'text interior lost or own case cells misclassified')
    print('OK',a.peer_sha,'exact default denial; finite arm cut; all-path cycle; transitive guard; overlay rollback; unaligned text-origin interior; exact own-cell exception')
    if a.witness:
        witness=a.witness.read_bytes(); require(sha256(witness).hexdigest()==a.witness_sha,'wrong receipt')
        sites=a.sites.read_bytes(); require(sha256(sites).hexdigest()=='0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e','wrong sites')
        verify_witness(json.loads(witness)['replay'],sites)


def verify_witness(replay, sites):
    # Every claimed arm edge checked at its W32 record; every negative orphan contact checked
    # byte-for-byte, including source ownership, kind, target and open/closed adjacency.
    wanted=set(); supplied=set(); cuts=0
    for rec in replay.values():
        wanted.update(rec['cut']); wanted.update(rec['ingress']['callers'])
        wanted.update(rec['ingress']['contacts'])
        for evidence in rec['ingress']['contacts'].values():
            supplied.update(evidence['stopped_rows'])
            if 'adjacent_orphan_row' in evidence: supplied.add(evidence['adjacent_orphan_row'])
    wanted.update(line.split('\t',1)[0] for line in supplied)
    lines={}; key={a.encode('ascii') for a in wanted}; stream=io.BytesIO(sites); next(stream)
    for line in stream:
        first=line.split(b'\t',1)[0]
        if first in key: lines[first.decode('ascii')]=line[:-1].decode('ascii')
    require(len(lines)==len(wanted) and supplied<=set(lines.values()),'stale site witness')
    endpoints=set(); orphans=set()
    for rec in replay.values():
        for pc,dests in rec['cut'].items():
            a=int(pc,16); _,width,_,o,m,k,target,why=lines[pc].split('\t'); size=int(width)
            require(o==rec['owner'],'different case owner')
            if k=='native': expected={hex(a+size)}
            elif k=='branch': expected={target} | ({hex(a+size)} if m!='JMP' else set())
            else:
                require(k=='stop' and why=='indirect-or-local-branch' and pc in rec['denials'],'not existing default denial'); expected=set(); endpoints.add(pc)
            require(expected==set(dests) and expected<=rec['cut'].keys(),'different successor or open cut'); cuts+=1
        for pc,c in rec['ingress']['callers'].items():
            _,n,_,own,m,k,t,_=lines[pc].split('\t'); require(own==c['owner'] and c['target']==t and (k=='call' and c['resume']==hex(int(pc,16)+int(n)) or m=='JMP' and c['resume'] is None),'unmatched caller')
        for loc,c in rec['ingress']['contacts'].items():
            require(lines[loc].split('\t')[3]==c['owner'] and loc not in rec['reverse_labels'],'orphan reaches region')
            for line in c['stopped_rows']:
                addr,_,_,own,_,kind,t,why=line.split('\t'); require(not own and kind=='stop' and t==loc and why=='out-of-body-branch','not an orphan held transfer'); orphans.add(addr)
            if 'adjacent_orphan_row' in c:
                addr,width,_,own,_,k,_,_=c['adjacent_orphan_row'].split('\t')
                require(not own and k=='native' and hex(int(addr,16)+int(width))==loc and c['adjacent_successors']==[],'not a disconnected adjacency'); orphans.add(addr)
    print('OK W32 cross-check:',cuts,'exact arm successor sets;',len(endpoints),'unchanged denial terminals;',len(orphans),'distinct negative orphan contacts')


if __name__=='__main__': main()
