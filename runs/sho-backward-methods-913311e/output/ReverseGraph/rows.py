"""Emit row-by-row control boundaries from the full inert projection."""
from pathlib import Path
import io,json,sys
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
from reverse import S, HEADER, pinned, need, num


def render(report,baseline):
    live={}; held=[HEADER]; calls=0
    for a,r in report['methods'].items():
        if r['hold']: held.append((r['row']+'\n').encode('ascii'))
        for span in r['row'].split('\t')[-1].split(';'):
            lo,hi=map(num,span.split('-'))
            for pc in range(lo,hi+1):
                need(pc not in live,'overlap')
                live[pc]=a
    columns='entry pc size mnemonic old_kind old_stop target to_owner to_kind post_stop own_resume old_callee_returnable matched loose first_effect returnable_in_trial'
    rows=[columns.replace(' ','\t')+'\n']
    source=io.BytesIO(baseline)
    keys=source.readline().decode('ascii').rstrip().split('\t')
    for line in source:
        pc=num(line[:line.index(b'\t')])
        if pc not in live: continue
        row=dict(zip(keys,line[:-1].decode('ascii').split('\t'),strict=True))
        label=row['va']
        a=live[pc]; r=report['methods'][a]; m=r['models']; c=r['calls'].get(label)
        for j in range(pc,pc+int(row['size'])): need(live.pop(j)==a,'body tiling')
        need(not row['owner'],'prior owned site')
        selected=a in report['selected']; change=c and selected
        if change: calls+=1
        state=[a,label,row['size'],row['mnemonic'],row['kind'],row['reason'],row['target'],a if selected else '',
               'call' if change else row['kind'],'' if change else row['reason'],c['resume'] if c else '',str(int(c['callee_may_return'])) if c else '']
        state.extend(str(int(label in m[k]['labels'])) for k in ('matched','loose','first_effect'))
        state.append(str(int(label in m['matched']['returnable'])))
        rows.append('\t'.join(state)+'\n')
        if not live: break
    need(not live and len(rows)==276 and calls==18 and len(held)==3,'dispositions')
    return ''.join(rows).encode('ascii'),b''.join(held)


if __name__=='__main__':
    report=json.loads((here/'pre.json').read_bytes())
    need(report['approval_sha']=='f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589' and report['baseline']==S,'full report required')
    sites=pinned(Path('runs/sho-string-sentinels-913311e/generated/sites.tsv'),S)
    rows,held=render(report,sites)
    (here/'dispositions.tsv').write_bytes(rows)
    (here/'held.tsv').write_bytes(held)
