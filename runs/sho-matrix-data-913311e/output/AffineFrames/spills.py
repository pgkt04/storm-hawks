"""Static second witness for the six affine windows surviving both negative ledgers.
Only stack offsets and register use/definition sets; no arithmetic result is computed.
"""
import json
from pathlib import Path
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
import audit as a

# In x,y,z order: spill, reload. Repeated source = one broadcast, not
# repeated arithmetic. EDI and the absolute address remain live memory.
PAIRS={
    0x49facb:((0x49fa90,0x49fac3),(0x49faa6,0x49fabb),(0x49fa96,0x49faaf)),
    0x502cb1:((None,0x502cab),(None,0x502ca4),(None,0x502c99)),
    0x528771:((0x52873d,0x528769),(0x528748,0x528761),(0x52874c,0x528755)),
    0x528f2b:((0x528f0e,0x528f14),)*3,
    0x528fbe:((0x528fac,0x528fb2),(0x528f9e,0x528fa4),(0x528f8c,0x528f92)),
    0x5b42e6:((None,0x5b42d0),)*3,
}


def same_disjoint(spill,remaining,reload,out):
    # S is the pre-E8 ESP. Before the last PUSH, ESP=S+4. An earlier
    # spill may precede some of the three outstanding cdecl pushes.
    start=spill+4+4*remaining
    a.require(start==reload+4 and start>=16 and (start+4<=out or out+64<=start),'spill correspondence or alias')
    return start


def spill(i):
    if i.code[0]!=0x89:return a.store(i)
    off=a.esp_disp(i.code,1); src=['register',((i.code[1]>>3)&7)*4,4]
    dst=a.addr(i.ops,off); temp=i.ops[1][1]
    a.require(i.widths==b'\x04' and i.ops[1:]==[['COPY',temp,[src]],['STORE',None,[a.RAM,dst,temp]]],'GPR spill')
    return off


def controls():
    a.require(same_disjoint(12,2,20,28)==24,'exact adjacent spill')
    for test in ((12,2,20,24),(12,2,20,26),(12,0,20,44),(4,0,4,44)):
        try:same_disjoint(*test)
        except ValueError:continue
        raise AssertionError('accepted malformed spill relation')


def prove(base):
    e=a.pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'),a.IMAGE)
    ledger=(base/'sites.tsv').read_bytes(); pin=a.digest(ledger)
    catalog=json.loads(a.pinned(base/'generated.json',a.CAT[pin]))
    root=Path(a.W22); _,raw=a.pe(e)
    rows,_,targets=a.partition(a.pinned(root/'functions.tsv',a.FUNCS),ledger,raw,a.pinned(base/'program.cpp',catalog['files']['program.cpp']))
    ir=a.typed(root,e,rows)
    services={int(l.split(b'\t')[0],16):l.split(b'\t',1)[1] for l in a.pinned(base/'services.tsv',catalog['files']['services.tsv']).splitlines()[1:]}
    evidence={}
    for pc,pairs in PAIRS.items():
        ev=a.frame(pc,rows,ir,targets,services); out=ev['delta']
        a.require(not ev['holds'] and ev['proof']['earlier_memset_lea'],'local only')
        memset=int(ev['reservation'][0],16)
        before=[v for v in range(a.START[pc],memset) if v in rows and rows[v].m=='PUSH']
        after=[v for v in range(memset+5,pc) if v in rows]
        a.require(len(before)==3 and a.push(ir[before[1]])==a.literal(0),'prior three pushes, zero fill')
        stale=set(a.CLOBBER); ordered=[]
        for v in after:
            a.require(rows[v].kind=='native','dynamic branch in producer')
            read,written=a.uses(ir[v].ops)
            a.require(not stale&read,'volatile input after earlier cdecl')
            stale-=written
            if rows[v].m in ('FLD','FST','FSTP'):ordered.append(rows[v].m)
        broadcast=len(set(pairs))==1
        a.require(ordered==(['FLD','FST','FST','FSTP'] if broadcast else ['FLD','FSTP']*3),'load/store pairing')
        words=[]
        for n,(w,r) in enumerate(pairs):
            dest=int(ev['words'][1+n][0],16)
            a.require(r<dest and max(v for v in after if rows[v].m=='FLD' and v<dest)==r,'first reaching FLD')
            a.require(a.store(ir[dest])==4*n,'scalar slot order')
            source=a.fld(ir[r])
            if w is not None:
                a.require(w<r and ir[r].code[0]==0xd9,'ordered spill')
                disp=same_disjoint(spill(ir[w]),sum(v>w for v in before),a.esp_disp(ir[r].code,1),out)
                source=f'S+{disp:#x}'
            words.append(dict(source=source,spill=None if w is None else hex(w),read=hex(r),store=hex(dest)))
        evidence[hex(pc)]=dict(source_words=words,prior_memset=hex(memset),out=ev['proof']['out'],broadcast=broadcast)
    a.require(evidence['0x528fbe']['out'][1]==evidence['0x528f2b']['out'][0],'adjacent paired locals')
    return evidence


if __name__=='__main__':
    controls()
    w30=prove(Path(a.W30));w31=prove(Path('runs/sho-mutex-issuance-913311e/generated'))
    a.require(w30==w31,'different predecessor apertures')
    print(json.dumps(w31,indent=2,sort_keys=True))
