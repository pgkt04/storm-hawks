"""Check literal shape witnesses independently against W41 PE, typed listing and native ledger."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from activation import BASE,IMAGE,PREDECESSORS,Counter,json,number,require,pinned,sha,struct,tab,trial_data,subset
import gzip
import hashlib
import io

W41='sho-player-method-913311e'
TRIAL_DIR='sho-gap-methods-913311e'
APPROVED='70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
FULL='5cb6d0b4944b8a685d0c41f2543ada2b01bc266a0990dabd59bc1651ec11debb'
SOURCE='cb21cfd425abd6e43e465ea5ce5b5956ec4b62fff5f9ad9d412e151b27303461'
OLD='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
INDEX='5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS='dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'


def old_rows(base, pe, wanted):
    status={}
    packed={hex(p).encode():p for p in wanted}
    with (base/'generated/sites.tsv').open('rb') as src:
        require(hashlib.file_digest(src,'sha256').hexdigest()==PREDECESSORS[W41][0],'sites seal')
        src.seek(0)
        for line in src:
            x=packed.get(line.partition(b'\t')[0])
            if not x:continue
            _,n,count,owner,m,k,t,why=line[:-1].split(b'\t')
            require(owner and k in (b'native',b'branch') and not why,'denied old witness')
            status[x]=(int(n),int(count),m.decode(),k.decode(),number(t) if t else None)
    require(status.keys()==wanted,'missing old status')
    path=base/'export/indexed'
    widths=pinned(path/'sho.text.jsonl.gz.widths',WIDTHS)
    bands={p&-65536 for p in wanted}; found={}
    with (path/'sho.text.jsonl.gz').open('rb') as src:
        require(hashlib.file_digest(src,'sha256').hexdigest()==OLD,'old listing seal')
        for r in tab(pinned(path/'sho.text.jsonl.gz.tsv',INDEX)):
            if number(r['band_va']) not in bands:continue
            src.seek(int(r['file_offset']));cursor=int(r['widths_offset'])
            body=io.BytesIO(gzip.decompress(src.read(int(r['compressed_bytes']))))
            for line in body:
                p=int(line[1:line.index(b',')]);end=cursor+line.count(b'["space",')
                if p in wanted:
                    _,n,m,ops=json.loads(line);k=status[p]
                    require(k[:3]==(n,len(ops),m),'witness census')
                    found[p]=(n,m,ops,widths[cursor:end].hex(),pe[p-BASE:p-BASE+n],k[3],k[4])
                cursor=end
            require(cursor==int(r['widths_offset'])+int(r['widths_bytes']),'old selector boundary')
    require(found.keys()==wanted,'old listing missing witness')
    return found


def constant_witness(m,ops,raw):
    # Only declared inputs correspond to the trailing field. Equal constants in
    # other slots are fixed evidence and must survive the full comparison.
    field=int.from_bytes(raw[-4:],'little')
    slots={'PUSH':[(0,'COPY',0)],'MOV':[(0,'COPY',0)],'IMUL':[(1,'INT_SEXT',0)],'XOR':[(2,'INT_XOR',1)],
           'ADD':[(0,'INT_CARRY',1),(1,'INT_SCARRY',1),(2,'INT_ADD',1)]}
    require(m in slots and len(raw) in (5,6),'nonparameterized witness')
    seen=[]; result=[]
    for ordinal,(op,d,ins) in enumerate(ops):
        bound=[]
        for pos,value in enumerate(ins):
            if (ordinal,op,pos) in slots[m]:
                require(value==['const',field,4],'unbound immediate field')
                seen.append((ordinal,op,pos));bound.append('declared-literal')
            else:bound.append(value)
        result.append([op,d,bound])
    require(seen==slots[m],'unbound or multiple literals')
    return result


def evidence(root, here):
    opts={number(line.split(b'\t')[0]):line for line in pinned(here/'proposed.tsv',FULL).splitlines(keepends=True)[1:]}
    actual=set(subset(pinned(root/'runs'/TRIAL_DIR/'proposed.tsv',APPROVED),opts))
    pe=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    _,bodies,_,_,_,_=trial_data(root,pe)
    # Peer addresses are only search hints, not accepted annotations. Establish the old record independently.
    hints={}
    for r in tab(pinned(here.parent/'GapCensus/rows.tsv',SOURCE)):
        pc,e=map(number,(r['pc'],r['entry']))
        if e not in opts:continue
        row=bodies[e][pc]
        if row[1] in ('CALL','RET'):continue
        selected=[number(k.split('@')[1]) for k in r['exact_old_status_at'].split(';') if k.startswith(('native@','native-imm32@','old-branch-template@'))]
        require(selected and pc not in hints,'unsupported candidate')
        hints[pc]=(e,selected[0])
    old=old_rows(root/'runs'/W41,pe,{p for e,p in hints.values()})
    total=Counter();final=Counter();lines=['entry\tpc\told\tevidence\tselected']
    for e in opts:
        for pc,(n,m,ops,w,x) in bodies[e].items():
            if m in ('CALL','RET'):continue
            owner,q=hints[pc];sn,sm,sops,sw,sx,kind,target=old[q]
            require((sn,sm,sw,owner,len(sops))==(n,m,w,e,len(ops)),'shape head')
            if m.startswith('J'):
                field=1 if n==2 else 4
                require(kind=='branch' and x[:-field]==sx[:-field] and sops[:-1]==ops[:-1],'relative prefix')
                require(sops[-1][:2]==ops[-1][:2] and sops[-1][2][1:]==ops[-1][2][1:],'conditional identity')
                for p,bs,rec in ((pc,x,ops),(q,sx,sops)):
                    dst=p+n+int.from_bytes(bs[-field:],'little',signed=True)
                    require(rec[-1][2][0]==['ram',dst,4] and (p!=q or target==dst),'relative typed binding')
                label='direct-branch'
            else:
                require(kind=='native' and target is None,'native receipt')
                if x==sx:
                    require(ops==sops,'exact typed shape')
                    label='exact-native'
                else:
                    require(x[:-4]==sx[:-4] and constant_witness(m,ops,x)==constant_witness(sm,sops,sx),'typed literal binding')
                    label='native-single-field'
            total[label]+=1
            if e in actual:final[label]+=1
            lines.append(f'{e:#x}\t{pc:#x}\t{q:#x}\t{label}\t{int(e in actual)}')
    out=('\n'.join(lines)+'\n').encode('ascii')
    (here/'support.tsv').write_bytes(out)
    return dict(full=total,selected=final,distinct_witnesses=len(old),wire=APPROVED,proof_sha256=sha(out))


if __name__=='__main__':
    print(json.dumps(evidence(Path(sys.argv[1]),Path(__file__).resolve().parent),indent=2))
