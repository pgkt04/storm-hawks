"""Direct typed operand/def-use evidence. No numeric evaluation of guest operations.

The carried object is a reaching-definition edge (register, originating literal,
next listing label). No abstract values, computed guest addresses, branch choice,
call-preservation assumption, or composition of two displacements is allowed.
"""
import bisect
from collections import Counter,defaultdict
import gzip
import io
import json
import re
from common import BASE,GPR,need,table,pin,tsv,vec,sha

LIST='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
RAM=['space','ram',0]

def register(x):return x and x[0]=='register' and x[2]==4 and x[1] in range(0,32,4)

def overlap(a,b):return a is not None and b is not None and a[0]==b[0] and a[1]<b[1]+b[2] and b[1]<a[1]+a[2]

def rows(e,g):
    selected={int(h['vector_load'],16) for h in e.historical};owners={g.owner[g.ident(p)] for p in selected}-{0}; spans=[]
    for r in e.functions:
        if int(r['entry_va'],16) in owners:
            for piece in r['inclusive_ranges'].split(';'):
                a,b=map(lambda x:int(x,16),piece.split('-'));spans.append((a,b+1))
    for p in selected:
        if not g.owner[g.ident(p)]:spans.append((p-32,p+100))
    spans.sort();starts=[a for a,b in spans]; d=e.base.parent/'export/indexed'; name='sho.text.jsonl.gz'; src=pin(d/name,LIST);parent=d.relative_to(e.root).as_posix()+'/'
    bands=table(e.compiled(parent+name+'.tsv'));width=e.compiled(parent+name+'.widths');out={}
    for band in bands:
        b=int(band['band_va'],16)
        if not any(a<b+65536 and z>b for a,z in spans):continue
        off,sz,w,end=map(int,[band['file_offset'],band['compressed_bytes'],band['widths_offset'],band['widths_bytes']]);wend=w+end
        for line in gzip.decompress(src[off:off+sz]).splitlines():
            p=int(line[1:line.index(b',')]);cnt=line.count(b'["space",');j=bisect.bisect_right(starts,p)-1
            if j>=0 and p<spans[j][1]:
                pc,n,form,ops=json.loads(line);ws=width[w:w+cnt];i=g.ident(pc);need(i and g.sz[i]==n,'active row mismatch');encoded=e.image[p-BASE:p-BASE+n];out[p]=(n,form,ops,ws,encoded)
                need(len(ws)==sum(1 for op,o,ins in ops if op in ('LOAD','STORE')),'unexpected RAM selector in field body')
            w+=cnt
        need(w==wend,'unused width bytes')
    return out

def triple(p,h,src,g):
    o=g.owner[g.ident(p)];n,m,ops,ws,raw=src[p];v=GPR.index(h['destination'])*4;R=['register',v,4]
    need(raw.hex()==h['encoded'] and m=='MOV' and ws==b'\4' and len(ops)==3,'FS raw/width');(a,t,ins),(b,u,ins2),(c,r,ins3)=ops
    need(a=='INT_ADD' and ins==[['register',272,4],['const',44,4]] and b=='LOAD' and ins2==[RAM,t] and c=='COPY' and r==R and ins3==[u],'FS operands')
    window={q:row for q,row in src.items() if p-32<=q<=p+55 and g.owner[g.ident(q)]==o};index=[];slots=[]
    for q,(n,m,ops,ws,raw) in window.items():
        if m!='MOV':continue
        if len(ops)==1 and ops[0][0]=='COPY' and register(ops[0][1]) and ops[0][2]==[['ram',0xa6b0f4,4]] and not ws:
            dest=ops[0][1][1];ri=dest//4
            if raw in (b'\x8b'+bytes([5+ri*8])+b'\xf4\xb0\xa6\x00',b'\xa1\xf4\xb0\xa6\x00' if not ri else b''):index.append((q,dest))
        if q<=p or len(ops)!=4 or ws!=b'\4':continue
        (a,t,ins),(b,u,in2),(c,l,in3),(d,dst,in4)=ops
        if a=='INT_MULT' and len(ins)==2 and register(ins[0]) and ins[1]==['const',4,4] and b=='INT_ADD' and in2==[R,t] and c=='LOAD' and in3==[RAM,u] and d=='COPY' and in4==[l] and register(dst):
            ix=ins[0][1];br=dst[1];mod=0x40 if v==20 else 0
            need(raw==bytes([0x8b,mod+4+8*(br//4),0x80+8*(ix//4)+v//4])+(b'\0' if mod else b''),'slot bytes');slots.append((q,ix,br))
    triples=[(p,o,iq,sq,v,ix,br) for iq,ix in index for sq,ir,br in slots if ix==ir and iq<sq]
    if h['adjacent_index_load']!='-':
        triples=[t for t in triples if t[2:4]==(int(h['adjacent_index_load'],16),int(h['adjacent_slot_load'],16))]
    if len(triples)>1:raise ValueError('ambiguous TLS triple at '+hex(p))
    if not triples:return None,'ownerless' if not o else 'missing-local-triple'
    t=triples[0];_,_,iq,sq,_,ix,br=t
    if not o:return t,'ownerless'
    if h['adjacent_index_load']!='-':
        need((iq,sq,ix,br)==(int(h['adjacent_index_load'],16),int(h['adjacent_slot_load'],16),GPR.index(h['index_reg'])*4,GPR.index(h['block_reg'])*4),'prior triple mismatch');return t,'prior'
    q=min(iq,p);push=False;held=[]
    while q<sq:
        n,f,ops,ws,raw=src[q];need(g.owner[g.ident(q)]==o,'foreign window')
        if q not in (iq,p):
            if f=='PUSH' and len(raw)==1 and 0x50<=raw[0]<=0x57 and ws==b'\x08':
                r=['register',(raw[0]-0x50)*4,4];sp=['register',16,4];need(len(ops)==3 and ops[0][0]=='COPY' and ops[0][2]==[r] and ops[1]==['INT_SUB',sp,[sp,['const',4,4]]] and ops[2]==['STORE',None,[RAM,sp,ops[0][1]]],'PUSH operand graph');push=True
            elif f=='MOV' and len(ops)==1 and ops[0][0]=='COPY' and register(ops[0][1]) and len(ops[0][2])==1 and register(ops[0][2][0]) and not ws:pass
            elif f=='LEA' and len(ops)==2 and ops[0][0]=='INT_ADD' and ops[1][0]=='COPY' and ops[1][2]==[ops[0][1]] and register(ops[1][1]) and not ws:pass
            else:held.append(q)
            for _,dst,_ in ops:
                if (q>iq and overlap(dst,['register',ix,4])) or (q>p and overlap(dst,R)):held.append(q)
        q+=n
    need(q==sq,'window gap');return t,'interposed-unverified:'+vec(held) if held else 'sparse'

def address(origin,addr,ops,k):
    if addr==origin:return 0,set()
    for j in range(k-1,-1,-1):
        op,d,ins=ops[j]
        if not overlap(d,addr):continue
        if d==addr and d[0]=='unique' and d[2]==4 and op=='INT_ADD' and len(ins)==2 and origin in ins:
            other=ins[1-ins.index(origin)]
            if other[0]=='const' and other[2]==4:return other[1],{j}
        break
    return None,set()

def field_uses(fs,t,src,g):
    _,o,_,slot,_,_,br=t; start=slot+src[slot][0];events=set(); todo=[(start,br,0)];visited=set()
    def event(p,reg,kind,off,width,detail):events.add((p,reg,kind,off,width,detail))
    while todo:
        p,reg,origin=todo.pop();key=(p,reg,origin)
        if key in visited:continue
        visited.add(key);i=g.ident(p);R=['register',reg,4]
        if p not in src or not i or g.owner[i]!=o or not o:event(p,reg,'barrier',origin,0,'end-of-owned-slice');continue
        n,m,ops,ws,raw=src[p]; widths=iter(ws);account=set();kills=False;aliases=[]; mem=defaultdict(list)
        last=next((j for j,(_,d,_) in enumerate(ops) if overlap(d,R)),len(ops))
        for j,(op,d,ins) in enumerate(ops):
            if op in ('LOAD','STORE'):
                sel=next(widths);need(ins[0]==RAM,'non-RAM selector')
                if j>last:continue
                disp,idx=address(R,ins[1],ops,j)
                if disp is not None:
                    size=d[2] if op=='LOAD' else ins[2][2];account.update(idx)
                    if ins[1]==R:account.add(j)
                    if sel!=4 or (disp and origin):event(p,reg,'hold-address',origin,size,'compound offset or selector '+hex(sel));continue
                    off=origin or disp;mem[(off,size)].append(op)
            if j<=last and op=='COPY' and register(d) and len(ins)==1:
                disp,idx=address(R,ins[0],ops,j)
                if disp is not None and (m=='LEA' or (m=='MOV' and ins[0]==R)):
                    account.update(idx);account.add(j)
                    if origin and disp:event(p,reg,'hold-alias',origin,0,'two displacements');continue
                    off=origin or disp;aliases.append((d[1],off));event(p,reg,'address' if m=='LEA' else 'copy',off,0,'to '+GPR[d[1]//4])
            if overlap(d,R):kills=True
        for (off,size),kinds in mem.items():
            kind='read-write' if set(kinds)=={'LOAD','STORE'} else 'read' if kinds[0]=='LOAD' else 'write';bound='inside' if 0<=off and 0<size<=104-off else 'OUTSIDE-HOLD';event(p,reg,kind,off,size,bound+';'+','.join(kinds))
        unexpl=[j for j,(_,_,ins) in enumerate(ops) if j<=last and j not in account and any(overlap(s,R) for s in ins)]
        if unexpl:event(p,reg,'hold-use',origin,0,m+';op ordinals '+','.join(map(str,unexpl)))
        if kills:
            d=ops[last][1];full=d[1]<=reg and d[1]+d[2]>=reg+4
            event(p,reg,'kill' if full else 'hold-partial',origin,0,'full overwrite' if full else 'surviving original register bytes')
        # An instruction might be a stop even if its operand can be identified.
        if i in g.terminal or i in g.call or i in g.effects or m in ('CALL','RET','RETF'):
            event(p,reg,'barrier',origin,0,g.terminal.get(i) or (('CALL '+hex(g.edges[p][0])) if p in g.edges else m));continue
        after=[g.pc[q] for q in g.fork.get(i,()) if g.owner[q]==o]
        if g.linear[i]:after.append(p+n)
        if not after and not kills:event(p,reg,'barrier',origin,0,'no local successor')
        for q in after:
            if not kills:todo.append((q,reg,origin))
            todo.extend((q,r,off) for r,off in aliases)
    return sorted(events)

def reg_uses(fs,t,initial,reg,src,g):
    _,o,_,slot,_,_,_=t;todo=[(initial+src[initial][0],reg)]; seen=set();out=set()
    while todo:
        p,r=todo.pop();R=['register',r,4];i=g.ident(p)
        if (p,r) in seen:continue
        seen.add((p,r))
        if p not in src or not i or g.owner[i]!=o:out.add((p,r,'live-call/return','unowned/end'));continue
        n,m,ops,ws,raw=src[p];last=next((j for j,(_,d,_) in enumerate(ops) if overlap(d,R)),len(ops));uses=[j for j,(_,_,ins) in enumerate(ops) if j<=last and any(overlap(s,R) for s in ins)]
        if uses:out.add((p,r,'expected-slot' if p==slot else 'observed',m+';'+','.join(map(str,uses))))
        if last!=len(ops):
            d=ops[last][1];full=d[1]<=r and d[1]+d[2]>=r+4
            out.add((p,r,'kill' if full else 'hold-partial','register write '+str(last)))
        # A full MOV alias is a distinct reaching-definition edge; no expression evaluation.
        alias=None
        if m=='MOV' and len(ops)==1 and ops[0][0]=='COPY' and register(ops[0][1]) and ops[0][2]==[R]:
            alias=ops[0][1][1];out.add((p,r,'alias','to '+GPR[alias//4]))
        if p!=fs and i in g.terminal:out.add((p,r,'prior-stop',g.terminal[i]));continue
        if m in ('CALL','RET') or i in g.effects:out.add((p,r,'live-call/return',m));continue
        after=[g.pc[q] for q in g.fork.get(i,()) if g.owner[q]==o]
        if g.linear[i] or p==fs:after.append(p+n)
        for q in after:
            if last==len(ops):todo.append((q,r))
            if alias is not None:todo.append((q,alias))
    return sorted(out)

def audit(e,g):
    src=rows(e,g);candidate={};census=[];events=[];regrows=[];statuses=Counter();holds=defaultdict(set);coverage=defaultdict(set)
    for h in e.historical:
        fs=int(h['vector_load'],16);t,status=triple(fs,h,src,g);o=g.owner[g.ident(fs)];base=g.terminal.get(g.ident(fs),'native');statuses[status.split(':')[0]]+=1
        if t and status=='sparse':candidate[fs]=t
        need((base=='native')==(status=='prior') or not o,'W42 active classification')
        if t and o:
            ev=field_uses(fs,t,src,g)
            for p,r,k,off,size,info in ev:
                events.append((hex(fs),status,hex(o),hex(t[3]),hex(p),GPR[r//4],k,hex(off),size,info,src[p][4].hex() if p in src else '-'))
                if k in ('read','read-write','write') and info.startswith('inside;'):
                    for byte in range(off,off+size):coverage[(byte,k)].add((fs,p))
                if k.startswith('hold') or info.startswith('OUTSIDE') or k=='barrier' and g.ident(p) not in g.terminal:holds[fs].add((p,k,info))
            for role,initial,reg in (('vector',fs,t[4]),('index',t[2],t[5])):
                for p,r,k,detail in reg_uses(fs,t,initial,reg,src,g):
                    regrows.append((hex(fs),status,role,hex(initial),hex(p),GPR[r//4],k,detail))
                    if k in ('observed','live-call/return','alias','hold-partial'):holds[fs].add((p,role,k))
        census.append((hex(fs),hex(o) if o else '-',base,status,*(hex(t[k]) if t else '-' for k in (2,3,4,5,6))))
    need(len(e.historical)==55 and statuses['prior']==40 and statuses['sparse']==8 and all(e.rows[p]==candidate.get(p) for p in e.rows),'approval not proved among eight')
    tsv(e.out/'access.tsv','fs structural_status owner slot pc register evidence field_offset width detail bytes',events)
    tsv(e.out/'windows.tsv','fs owner baseline scope index slot vector_reg index_reg block_reg',census)
    tsv(e.out/'register-uses.tsv','fs scope role definition pc register kind detail',regrows)
    tsv(e.out/'block-coverage.tsv','byte read write read_write',((hex(b),*(';'.join(hex(fs)+':'+hex(p) for fs,p in sorted(coverage[b,k])) or '-' for k in ('read','write','read-write'))) for b in range(104)))
    tsv(e.out/'unresolved-uses.tsv','fs pc kind detail',((hex(fs),hex(p),k,v) for fs in sorted(holds) for p,k,v in sorted(holds[fs])))
    return candidate,[int(row[0],16) for row in census if row[1]!='-' and row[2]=='unknown-thread-field'],dict(statuses),holds
