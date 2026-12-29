"""Signed source-text witnesses for RET, held CALL and indexed-JMP cases."""
from collections import defaultdict
import json
from kernels import scan_source,kernel_case
from records import pack,need,walk,checked,ANCESTORS,TRIALS

def key(c,pc,n,form,ops,w,raw):
    # Replace only direct target/resume coordinates and literal FF24 table VA.
    # Every other token and selector is kept. These are signed records, not operations to run.
    op,_,last=ops[-1]
    if form=='RET' and op=='RETURN' and raw==b'\xc3':return ('ret',raw,pack(ops),w),'', ''
    if form=='CALL' and op in ('CALL','CALLIND') and len(ops)>=3:
        if ops[-2]!=['STORE',None,[['space','ram',0],['register',16,4],['const',pc+n,4]]]:return None
        parts=ops[:-2]+[['STORE',None,[['space','ram',0],['register',16,4],['const','resume',4]]]]
        if op=='CALL' and raw[:1]==b'\xe8' and n==5 and len(last)==1 and last[0][0]=='ram' and last[0][2]==4:
            to=last[0][1];reason='call-unresolved-entry' if to not in c.owners else 'call-thunk' if c.owners[to] else 'call-unowned-resume'
            return (reason,raw[:1],pack(parts+[['CALL',None,[['ram','target',4]]]]),w),hex(to),reason
        if op=='CALLIND' and raw[:1]==b'\xff':
            return ('indirect',raw,pack(parts+[ops[-1]]),w),'',None
    if form=='JMP' and op=='BRANCHIND' and len(raw)==7 and raw[:2]==b'\xff\x24' and len(ops)==4 and ops[1][0]=='INT_ADD' and len(ops[1][2])==2:
        v=ops[1][2][0]
        if v!=['const',int.from_bytes(raw[3:],'little'),4]:return None
        parts=[ops[0],[ops[1][0],ops[1][1],[['const','table',4],ops[1][2][1]]],*ops[2:]]
        return ('indexed',raw[:3],pack(parts),w),'','indirect-or-local-branch'
    return None

def discover(c):
    wanted=defaultdict(list); out={}
    for r in c.rows.values():
        if kernel_case(r):continue
        result=key(c,r.pc,r.size,r.form,r.ops,r.widths,r.raw);need(result is not None,'unsupported cut '+hex(r.pc));k,to,reason=result;wanted[k].append((r.pc,to,reason))
    forms={r.form for r in c.rows.values() if not kernel_case(r)}
    def candidates():
        # Unresolved direct helper calls also have sealed unissued W43 examples.
        layer='sho-detached-methods-913311e';folder=c.root/'runs'/layer/'sources';manifest=json.loads(checked(folder/'manifest.json',ANCESTORS[layer]));src=scan_source(checked(folder/'review.cpp',manifest['files']['review.cpp']));ix=json.loads(checked(c.base.parent/'trial/index.json',TRIALS[0]));tape=checked(c.base.parent/'trial/packets.jsonl',ix['packets'])
        for line in tape.splitlines():
            origin,(d,n,f,ops),w,raw=json.loads(line);m=src.get(d)
            if m and d not in c.rows and b'"call-unresolved-entry"' in m[5]:
                need(c.raw(d,n).hex()==raw,'W43 unresolved witness bytes');yield 'w43',d,pack([n,f,ops]).encode()[1:],bytes.fromhex(w),m
        for b in sorted(c.bands):
            src=scan_source(c.payload(f'bands/{b:08x}.cpp'))
            for d,tail,w in walk(*c.band(b)):yield 'w42',d,tail,w,src.get(d)
    for layer,d,tail,w,m in candidates():
            if not m or m[4] not in (b'ret',b'stop'):continue
            a,form,_=tail.split(b',',2);form=form[1:-1].decode()
            if form not in forms:continue
            n=int(a); raw=c.raw(d,n);_,_,ops=json.loads(b'['+tail)
            item=key(c,d,n,form,ops,w,raw) if ops else None
            if item is None or item[0] not in wanted:continue
            k,_,expected=item;line=m[5].decode();reason=''
            if m[4]==b'ret':
                if form!='RET' or line!=f'return ret(m,{d:#x},{n},0);':continue
            else:
                head=f'return stop({d:#x},"{form}","';rest='"); // '+pack(ops)
                if not(line.startswith(head) and line.endswith(rest)):continue
                reason=line[len(head):-len(rest)]
                if expected is not None and reason!=expected:continue
                if expected is None and not(reason=='not-near-direct-call' or reason.startswith('import:')):continue
            for pc,to,pred in wanted.pop(k):
                need(pred is None or reason==pred,'stop witness reason');out[pc]=(layer,d,to,reason)
            if not wanted:break
    need(not wanted,'missing signed non-kernel template: '+str([(k[0],k[1].hex()) for k in wanted]));return out
