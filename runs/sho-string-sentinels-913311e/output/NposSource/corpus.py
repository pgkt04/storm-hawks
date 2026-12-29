"""Generate the W38 literal/typed census and the narrowed proposed ledger. No guest evaluation."""
from collections import Counter
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from evidence import OUT, gather

FIRST = {0x401750: (0x401751,0x40176e), 0x4017c0:(0x4017c1,0x4017de), 0x401820:(0x401821,0x40183d)}
HEADER = 'pc\towner\tresume\tslot\treg'

def write_table(name, header, records):
    (OUT/name).write_bytes(('\n'.join([header,*['\t'.join(row) for row in records]])+'\n').encode('ascii'))

def corpus():
    census=[]; proposed=[]; held=[]; counts=Counter()
    for item in gather():
        pc,owner,slot,reg,rows=(item[k] for k in ('pc','owner','slot','reg','rows'))
        addr,code,widths,form,ops=rows[0]
        size=len(bytes.fromhex(code));register=['register',reg,4];assert int(addr,0)==pc
        assert code=={0:'a1',4:'8b0d',8:'8b15'}[reg]+slot.to_bytes(4,'little').hex()
        assert form=='MOV' and widths=='' and ops==[['COPY',register,[['ram',slot,4]]]]
        use=next((r for r in rows[1:] if any(op=='LOAD' and out[2]==4 and ins==[['space','ram',0],register] for op,out,ins in r[4])),None)
        assert use and use[2]=='04'
        i=rows.index(use)
        shape='adjacent' if i==1 else 'branch-before-use' if any(r[3].startswith('J') for r in rows[1:i]) else 'delayed'
        row=[hex(n) for n in (pc,owner,pc+size,slot,reg)]
        if owner in FIRST and pc==FIRST[owner][0]:
            # The terminal identifies the slice but grants no CALL behavior.
            terminal=next(r for r in rows if r[3]=='CALL');assert int(terminal[0],0)==FIRST[owner][1]
            assert terminal[4][0][2]==[['ram',0x8a4348,4]]
            assert use[4][1][1]==['register',4,4] and any(r[3]=='PUSH' and r[4][0][2]==[['register',4,4]] for r in rows[2:rows.index(terminal)])
            status='propose-app-first-effect'
        elif pc==owner==0x8974b0:
            assert use[4][1][1]==['register',4,4] and rows[2][4]==[['COPY',['ram',0xa67b80,4],[['register',4,4]]]] and rows[3][3]=='RET'
            status='propose-dormant-data-only'
        elif not owner: status='hold-no-owner'
        elif owner in FIRST:
            assert pc>=FIRST[owner][1]+6
            status='hold-after-first-retained-call'
        else: status='hold-outside-four-first-effect-owners'
        census.append([*row,code,shape,use[0],use[1],use[2],use[3],status]);counts[status]+=1
        if status.startswith('propose-'): proposed.append(row)
        else: held.append([*row,status])
    assert len(census)==84 and len(proposed)==4 and len(held)==80
    write_table('corpus.tsv',HEADER+'\tbytes\tderef_shape\tderef_pc\tderef_bytes\tselector\tderef_form\tdecision',census)
    write_table('proposed.tsv',HEADER,proposed)
    write_table('held.tsv',HEADER+'\treason',held)
    print(dict(counts))

if __name__=='__main__': corpus()
