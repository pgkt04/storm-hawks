"""Paired old/new actual host member bytes under bound COFF relocation records."""
import bisect
import collections
import re
import struct
from physical import Coff,need,relative


def names_by_rva(path):
    out={}
    pat=re.compile(rb'([0-9a-f]+) 00000000 +0 +([^ ].*)')
    for line in path.open('rb'):
        m=pat.fullmatch(line.rstrip(b'\r\n'))
        if m:
            r=int(m[1],16)
            if r not in out:out[r]=m[2]
            elif out[r]!=m[2]:
                prev=out[r];out[r]=frozenset([prev,m[2]]) if isinstance(prev,bytes) else prev|{m[2]}
    return out


def entries(c,name):
    r=c.sections['.text'][0];s=c.names[name];rs=c.sec['.text'];return r+s,s,rs[1],rs[2]


def initial(c):
    off,rs,keys=c.sec['.text'];c.refs=sorted({struct.unpack_from('<i',c.b,off+p)[0] for p,j,t in rs if c.sym[j][0]==b'.rdata' and c.secno.get(c.sym[j][2])=='.rdata'}|{c.sections['.rdata'][1]})
    c.const_cache={}


def constant(c,ptr,start,end):
    if ptr in c.const_cache:return c.const_cache[ptr]
    off,rs,keys=c.sec['.rdata'];rb,sz,_=c.sections['.rdata'];rv=rb+ptr;i=bisect.bisect_left(keys,ptr)
    need(0<=ptr<sz,'old constant unmapped');lim=c.refs[bisect.bisect_right(c.refs,ptr)]
    if i<len(keys) and keys[i]==ptr and rs[i][2]==4 and c.sym[rs[i][1]][0]==b'.text':
        result=[];tbase=c.sections['.text'][0];pos=ptr
        while pos<lim and i<len(rs) and rs[i][0]==pos and rs[i][2]==4 and c.sym[rs[i][1]][0]==b'.text':
            raw=c.pe.span(rb+pos,4,'.rdata');signed=struct.unpack('<i',raw)[0];a=struct.unpack_from('<i',c.b,off+pos)[0];need(rb+pos+4+signed==tbase+a,'old bound COFF vector relocation');target=rv+signed
            need(start<=target<end,'old selector escapes member');result.append(target-start);pos+=4;i+=1
        # Vectors are member-local. A second owner cannot reuse this dispatch data.
        return 'offsets', tuple(result)
    raw=c.pe.span(rv,lim-ptr,'.rdata');coff=c.b[off+ptr:off+lim]
    if i>=len(rs) or keys[i]>=lim:
        z=raw.find(0);printable=z>0 and all(32<=v<=126 for v in raw[:z]);k=z+1 if printable else len(raw)
        need(raw[:k]==coff[:k],'old physical data bytes differ from object');answer=('literal',raw[:k])
    else:
        # Bound aggregate literals with AMD64 ADDR64 self-section fields to the
        # exact referent. Nonrelocated descriptor bytes before/between/after remain.
        result=[];p=0
        while i<len(rs) and keys[i]<lim:
            slot,j,t=rs[i];k=slot-ptr;nm,v,sec=c.sym[j];need(t==1 and c.secno.get(sec)=='.rdata' and v==0,'unknown prior descriptor relocation')
            result.append(raw[p:k]);need(raw[p:k]==coff[p:k],'physical descriptor bytes changed');a=struct.unpack_from('<Q',coff,k)[0];need(struct.unpack_from('<Q',raw,k)[0]==c.pe.base+rb+a,'unbound native descriptor');result.append(c.pe.cstr(rb+a));p=k+8;i+=1
        result.append(raw[p:]);need(raw[p:]==coff[p:],'physical descriptor tail changed');answer=('aggregate',tuple(result))
    c.const_cache[ptr]=answer;return answer


def paired(old,new,names,old_bounds,new_bounds,old_symbols,new_symbols):
    initial(old);initial(new);counts=collections.Counter()
    for nm in names:
        oa,ox,orr,ok=entries(old,nm);na,nx,nrr,nk=entries(new,nm)
        oe=old_bounds[oa];ne=new_bounds[na];length=oe-oa;need(ne-na==length,f'old member size changed {nm}')
        ob=old.pe.span(oa,length,'.text');nb=new.pe.span(na,length,'.text');orows=orr[bisect.bisect_left(ok,ox):bisect.bisect_left(ok,ox+length)];nrows=nrr[bisect.bisect_left(nk,nx):bisect.bisect_left(nk,nx+length)]
        need(len(orows)==len(nrows),'old relocation count changed '+nm);last=0
        for (a,ij,t),(b,jj,u) in zip(orows,nrows):
            k=a-ox;need(k==b-nx and t==u==4 and k+4<=length,'old relocation place/type changed')
            need(ob[last:k]==nb[last:k],'old nonrelocated code changed '+nm)
            os,ov,oi=old.sym[ij];ns,nv,ni=new.sym[jj];need(os==ns,'old symbol reference changed '+nm);od=relative(ob,oa,k);nd=relative(nb,na,k)
            if os==b'.rdata' and old.secno.get(oi)==new.secno.get(ni)=='.rdata':
                pa=struct.unpack_from('<i',old.b,old.sec['.text'][0]+a)[0];pb=struct.unpack_from('<i',new.b,new.sec['.text'][0]+b)[0]
                need(od==old.sections['.rdata'][0]+pa and nd==new.sections['.rdata'][0]+pb,'old rodata target changed '+nm)
                x=constant(old,pa,oa,oe);y=constant(new,pb,na,ne);need(x==y,'old selector/string/descriptor content changed '+nm);counts[x[0]]+=1
            else:
                need(od in old_symbols and nd in new_symbols and old_symbols[od]==new_symbols[nd],'mapped old callee/guard target changed '+nm);counts['named_symbol']+=1
            last=k+4
        need(ob[last:]==nb[last:],'old nonrelocated tail changed '+nm);counts['members']+=1;counts['code_bytes']+=length
    return counts


def projection(baseline,newbuild,oldpe,newpe,oldsec,newsec,oldmem,newmem,bands=None,skip=()):
    ob=oldpe.unwind();nb=newpe.unwind();old_symbols=names_by_rva(baseline/'skyrace-offline.map');new_symbols=names_by_rva(newbuild/'skyrace-offline.map');groups=collections.defaultdict(list)
    for nm in oldmem:
        k=int(nm.rsplit('_',1)[1],16)&~65535
        if (bands is None or k in bands) and nm not in skip:groups[k].append(nm)
    counts=collections.Counter()
    for k,names in groups.items():
        stem=f'{k:08x}.cpp.obj';a=Coff(baseline,oldsec,stem,oldpe);b=Coff(newbuild,newsec,stem,newpe)
        need(all(oldmem[n]==a.sections['.text'][0]+a.names[n] and newmem.get(n)==b.sections['.text'][0]+b.names[n] for n in names),'old member COFF origin')
        counts.update(paired(a,b,names,ob,nb,old_symbols,new_symbols))
    return dict(counts)
