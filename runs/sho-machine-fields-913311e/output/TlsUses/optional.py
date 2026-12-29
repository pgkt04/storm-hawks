"""Detached constructor PLANNING scope only, not a predecessor in the active graph.

Indexes the original-body topology used by W42 constructors.json. Labels after
unprovided effects exist in this *inventory*; no stop gets an active continuation.
"""
from collections import defaultdict,deque
import io
import struct
from common import BASE,need,word,vec,tsv

GONE={'_CxxThrowException','abort','exit','_exit','_invoke_watson','_amsg_exit','longjmp','_endthread','_endthreadex','?terminate@@YAXXZ','ExitProcess','ExitThread','?_Xlen@_String_base@std@@SAXXZ','?_Xran@_String_base@std@@SAXXZ'}

def imports(raw):
    nt=word(raw,BASE+60);op=nt+24;rva,sz=struct.unpack_from('<II',raw,op+104);parts=[struct.unpack_from('<4I',raw,op+224+i*40+8) for i in range(struct.unpack_from('<H',raw,nt+6)[0])]
    def offset(rv):
        for v,a,s,f in parts:
            if a<=rv<a+min(s,v):return f+rv-a
        raise ValueError('import offset')
    def text(rv):
        p=offset(rv);return raw[p:raw.index(b'\0',p)].decode('ascii')
    out={}
    for p in range(offset(rva),offset(rva)+sz,20):
        orig,_,_,dll,first=struct.unpack_from('<5I',raw,p)
        if not dll:break
        for i in range(65536):
            names=orig or first;w=struct.unpack_from('<I',raw,offset(names+4*i))[0]
            if not w:break
            out[BASE+first+i*4]=text(dll)+'!'+(('#'+str(w&0xffff)) if w>>31 else text(w+2))
    return out

def detached(e,g,fs,ctab):
    imp=imports(e.image);thunks={};f=io.BytesIO(e.sites);next(f);fields={}; ownset=g.roles['owner-entry']; ret=set(g.ret);stopinfo={}
    for line in f:
        if b'\tstop\t' not in line:continue
        vs,n,_,ow,m,k,ts,w=line[:-1].split(b'\t');p=int(vs,16);i=g.ident(p);t=int(ts,16) if ts else 0
        if not ow:continue
        stopinfo[i]=(m.decode(),w.decode(),t)
        if m==b'JMP' and p==int(ow,16) and int(n)==6:
            raw=e.image[p-BASE:p-BASE+6]
            if raw[:2]==b'\xff\x25' and (slot:=int.from_bytes(raw[2:],'little')) in imp:thunks[p]=imp[slot]
    seen=set();rev=defaultdict(list);work=[g.ident(int(r['root'],16)) for r in ctab];owners=set();orig_calls=set();stop_sites=set();joins=0
    while work:
        i=work.pop()
        if not i or i in seen:continue
        seen.add(i);p=g.pc[i];o=g.owner[i];owners.add(o);q=p+g.sz[i];after=i+1 if i+1<len(g.pc) and q==g.pc[i+1] and g.owner[i+1]==o else 0
        ts=[]
        if i in stopinfo:
            m,w,t=stopinfo[i];stop_sites.add(i);ti=g.ident(t); ext=thunks.get(t if w=='call-thunk' else p)
            if ext and w in ('call-thunk','indirect-or-local-branch'):w='import:'+ext
            if m in ('INT3','HLT','UD2','RET'):pass
            elif m in ('JMP','CALL'):
                if w.startswith(('import:','import-noreturn:')):
                    if m=='CALL' and not (w.startswith('import-noreturn:') or w.rpartition('!')[2] in GONE):ts.append(after)
                else:
                    if t in ownset and (m=='CALL' or t!=o):ts.append(ti);orig_calls.add(i)
                    elif m=='JMP' and ti and g.owner[ti]==o:ts.append(ti)
                    if m=='CALL':ts.append(after)
            else:
                ts.append(after)
                if m.startswith(('J','LOOP')) and ti and g.owner[ti]==o:ts.append(ti)
        elif i in g.call:
            if p!=0x694d78:ts.extend(g.call[i]);orig_calls.add(i)
            ts.append(after)
        elif i not in ret:
            ts.extend(g.fork.get(i,()))
            if g.linear[i]:ts.append(after)
        for t in set(ts):
            if t:rev[t].append(i);work.append(t)
    roots=[int(r['root'],16) for r in ctab]; marked={};q=deque()
    for j,p in enumerate(fs):
        i=g.ident(p)
        if i in seen:marked[i]=1<<j;q.append(i)
    while q:
        t=q.popleft();b=marked[t]
        for i in rev.get(t,()):
            if b&~marked.get(i,0):marked[i]=marked.get(i,0)|b;q.append(i)
    hits={p:[fs[j] for j in range(len(fs)) if marked.get(g.ident(p),0)>>j&1] for p in roots}
    tsv(e.out/'optional-constructors.tsv','slot_index cell root sealed_class after_missing_effect_fs',((r['slot_index'],r['slot_va'],r['root'],r['class'],vec(hits[int(r['root'],16)])) for r in ctab))
    baseline=e.checked('constructors');need(len(owners)==baseline['functions_in_original_closure'] and len(seen)==baseline['visited_sites_matching_bytes'],'original-closure projection '+str((len(owners),len(seen))))
    changed={p for t in e.rows.values() for p in (t[0],t[2],t[3])};selected_owners={t[1] for t in e.rows.values()}
    return dict(owners=len(owners),sites=len(seen),prior_barriers=len(stop_sites),ctor_slots_with_field_contact=sum(bool(v) for v in hits.values()),detached_original={hex(p):sum(p in v for v in hits.values()) for p in fs},selected_windows_in_original=[hex(p) for p in sorted(changed) if g.ident(p) in seen],selected_owners_in_original=[hex(p) for p in sorted(selected_owners & owners)])
