"""A narrow per-record W41 -> signed W42 probe correspondence. No post required."""
import sys
from pathlib import Path
from collections import Counter, defaultdict
import json

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here))
import ledger as L

APPROVED='70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
OWNERS='bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'


def main(root):
    old = root / 'runs/sho-player-method-913311e/generated'
    cat, old_owners = L.baseline(root,old,L.W41[:3])
    program = (old/'program.cpp').read_bytes()
    old_edge_lines = program.split(b'> edges{{\n',1)[1].split(b'}};',1)[0].splitlines()
    old_incoming = Counter(int(line.split(b',')[1],16) for line in old_edge_lines)
    image = memoryview(L.pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',L.IMAGE))
    eligible, held, grouped, labels = L.forecast(root,image,old_owners,program)
    inbound, locations = L.old_contacts(old,labels,grouped)
    before = L.label_status(root,labels,locations,eligible.keys() | held.keys())
    for e in inbound:
        eligible.pop(e,None)
    selected = L.select(L.pinned(root/L.RUN/'proposed.tsv',APPROVED),eligible)
    wanted = L.pinned(root/L.RUN/'export/functions.tsv',OWNERS)
    expected, _ = L.functions(old_owners,(old/'functions.tsv').read_bytes(),selected,grouped)
    L.need(expected == wanted,'actual owner roster does not match prediction')
    proof, missing = L.witnesses(old,image,grouped,selected)
    L.need(not missing, 'unverified witness')
    entries = {int(line.partition(b'\t')[0],16) for line in old_owners.splitlines()[1:]}
    thunks = {int(r[0],16) for r in (l.split(b'\t') for l in old_owners.splitlines()[1:]) if r[2]==b'1'}
    calls, by_kind, bound, novel = Counter(), Counter(), Counter(), Counter()
    with (here/'trial-call-roles.tsv').open('w',encoding='ascii',newline='\n') as f:
        f.write('owner\tpc\ttyped_target\tprior_callers\tclassification\tprobe_disposition\n')
        for packet in L.pinned(root/L.RUN/'trial/packets.jsonl',L.PACKETS).splitlines():
            e,(pc,n,m,ops),_,_ = json.loads(packet)
            if m != 'CALL':
                continue
            target = ops[-1][2][0][1] if ops[-1][0]=='CALL' else None
            role = ('denied-indirect' if not target else 'withdrawn-unresolved' if target not in entries else
                    'withdrawn-thunk' if target in thunks else 'ordinary-shape')
            calls[role] += 1
            action = 'held'
            if e in selected:
                L.need(role=='ordinary-shape', 'unbound probe call')
                action = 'predicted-call'
                if not old_incoming[target]:
                    novel[target] += 1
            f.write(f'{e:#x}\t{pc:#x}\t{hex(target) if target else ""}\t{old_incoming[target] if target else ""}\t{role}\t{action}\n')
    rows = [r for e in selected for r in grouped[e]]
    with (here/'probe-cases.tsv').open('w',encoding='ascii',newline='\n') as f:
        f.write('entry\tpc\tn\tform\tops\tkind\ttarget\tcontrol_after\twitness\told_pc\told_operation\tcase_sha256\n')
        for r in rows:
            old_pc,name,kind = '', '', 'direct-control'
            if r.pc in proof:
                p,name,args = proof[r.pc]
                old_pc = hex(p)
                if r.kind=='branch':
                    kind='bound-branch'
                elif image[p-L.BASE:p-L.BASE+r.size] != image[r.pc-L.BASE:r.after-L.BASE]:
                    kind='bound-literal32'
                elif any(op==['COPY',['register',4268,4],[['const',r.pc,4]]] for op in r.ops):
                    kind='self-FIP'
                else:
                    kind='exact'
            bound[kind] += 1
            by_kind[r.kind] += 1
            after = hex(r.after) if r.kind in ('branch','call') else ''
            f.write(f'{r.owner:#x}\t{r.pc:#x}\t{r.size}\t{r.form}\t{len(r.ops)}\t{r.kind}\t{hex(r.target) if r.target else ""}\t{after}\t{kind}\t{old_pc}\t{name}\t{L.sha(L.expected_case(r,proof))}\n')
    by_band = defaultdict(list)
    for e in locations:
        by_band[e & ~65535].append(e)
    old_case = {}
    for band, group in by_band.items():
        data = (old/f'bands/{band:08x}.cpp').read_bytes()
        start = 0
        for e in sorted(group):
            mark = f'case {e:#x}:\n// guest {e:#x} '.encode()
            offset = data.index(mark,start)
            after = data.index(b'\n',data.index(b'\n',offset+len(mark))+1)+1
            old_case[e] = L.sha(data[offset:after])
            start = after
    after = Counter()
    with (here/'label-correspondence.tsv').open('w',encoding='utf-8',newline='\n') as f:
        f.write('target\tprior\tprojected\tprior_case_prefix_sha256\tprior_band\tlabel_count\n')
        for e in sorted(labels):
            prior = locations.get(e,'gap' if e in grouped or e in held else 'data')
            projected = 'entry' if e in selected else prior
            after[projected] += 1
            band = f'bands/{e & ~65535:08x}.cpp' if e in locations else ''
            f.write(f'{e:#x}\t{prior}\t{projected}\t{old_case.get(e,"")}\t{band}\t{len(labels[e])}\n')
    return dict(proposal=APPROVED,owners=OWNERS,prior_program=cat['files']['program.cpp'],
                selected=len(selected),cases=len(rows),sites_sha256=L.sites_projection(old,rows),
                controls=by_kind,witnesses=bound,trial_calls=calls,prior_edges=len(old_edge_lines),
                novel_incoming_records=sum(novel.values()),novel_destinations={hex(t):n for t,n in sorted(novel.items())},
                old_label_targets=before, old_source_cases=len(old_case),projected_label_targets=after,
                activation=False, actual_generated_post=False)


if __name__=='__main__':
    print(json.dumps(main(Path('.')),indent=2,sort_keys=True))
