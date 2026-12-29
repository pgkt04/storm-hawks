"""Compare immutable generated linked body spans, their branch tables and refusal-string references.
The old COFF files supply field coordinates, not authority: verify backing bytes, field form,
typed section, old signed PE targets and target identities. Never consult a post object file.
"""
import bisect, re, struct
from collections import defaultdict, Counter
from pathlib import Path
from physical import need, i32, u32, rel
from text_seal import seal
LINE=re.compile(rb'^([0-9a-f]+)\s+([0-9a-f]+)\s+\d+\s+(.+)$')
COFF=struct.Struct('<IIH'); SEC=struct.Struct('<8sIIIIIIHHI')

def mapdata(mp):
    parent=None;unit=None;occur=Counter();symbols={};byaddr=defaultdict(list);parts=defaultdict(list);files={}
    for l in mp.splitlines():
        m=LINE.fullmatch(l)
        if not m:continue
        a,n,s=int(m[1],16),int(m[2],16),m[3]
        if b':(' in s and s.endswith(b')'):
            file,section=s.rsplit(b':(',1); file=file.replace(b'\\',b'/');unit=file.partition(b'/generated/')[2];ident=(b'generated/'+unit) if unit else file;key=(ident,section[:-1]);parts[key].append((a,n));parent=(key,len(parts[key])-1)
            if unit:files[unit]=file.decode('ascii')
        elif s.startswith(b'.') and b' ' not in s:parent=None
        elif parent is not None:
            key=(parent,s);prior=symbols.get(key)
            if prior is None:symbols[key]=a;byaddr[a].append(key)
            elif prior!=a:
                occur[key]+=1;key=(*key,occur[key]);symbols[key]=a;byaddr[a].append(key)
    return symbols,byaddr,parts,files

def sections(b):
    m,n,_,so,ns,opt,_=struct.unpack_from('<HHIIIHH',b);need(m==0x8664 and opt==0 and 0<so<=len(b)-18*ns,'old COFF profile');out={}
    for j in range(n):
        s,_,_,size,fo,ro,_,nr,_,flags=SEC.unpack_from(b,20+j*40);s=s.rstrip(b'\0')
        if s not in (b'.text',b'.rdata') or s in out:continue
        start=0
        if flags&0x1000000:need(nr==0xffff,'invalid COFF overflow');nr=u32(b,ro);start=1
        need(fo+size<=len(b) and ro+nr*10<=len(b),'incomplete old COFF section');out[s]=(j+1,size,fo,ro+start*10,ro+nr*10)
    return out,so,ns

def same_bytes(x,y,p,q,n):
    need(x[p:p+n]==y[q:q+n],'immutable physical span changed')

def table_pair(old,new,oldbase,newbase,pc0,pc1,size,fields,unit0,obj,ofs,old_text,mark):
    im,im2=old,new;store=oldbase+ofs;i=bisect.bisect_left(fields,ofs);need(i<len(fields) and fields[i]==ofs,'missing table relocation');p=im.at(store,4);q=im2.at(newbase,4);count=0
    while i<len(fields) and fields[i]==ofs+count*4 and fields[i]<mark:
        delta=i32(im.b,p+4*count);dest=store+delta;raw=i32(obj,unit0+ofs+count*4);need(dest==old_text+raw-4*(count+1) and pc0<=dest<pc0+size,'unsigned or escaping old case arm');need(newbase+i32(im2.b,q+4*count)==pc1+dest-pc0,'new case table arm/default misbound');count+=1;i+=1
    need(count>0 and ofs+count*4==mark,'incomplete case table');im.at(store,4*count);im2.at(newbase,4*count);return count

PAD=tuple(bytes.fromhex(x) for x in ('','90','6690','0f1f00','0f1f4000','0f1f440000','660f1f440000','0f1f8000000000','0f1f840000000000','660f1f840000000000')+tuple('66'*(k-9)+'2e0f1f840000000000' for k in range(10,16)))

def geometry(im,names,sy,start,size):
    pos=start
    for name in names:
        a=sy[name];gap=a-pos;need(0<=gap<16 and a%16==0 and im.b[pos-im.shift:a-im.shift]==PAD[gap],'hidden or changed symbol in generated contribution');pos=im.ends[a]
    need(pos==start+size,'unattributed generated tail')

def fixed_bodies(d,old,p,new,names,chosen):
    im,mp,sy=old;im2,mp2,sy2=new;om,oa,ot,files=mapdata(mp);nm,na,nt,_=mapdata(mp2) if mp2 is not mp else (om,oa,ot,files);host_seal=seal(old,new,(om,oa),(nm,na),ot,nt,chosen);summary=Counter();byunit=defaultdict(list);sealed={};same=im is im2
    for name in names:
        u=(b'operations/'+name[-16:-15]+b'.cpp.obj') if name.startswith(b'op_') else (b'bands/'+name[-8:-4]+b'0000.cpp.obj');byunit[u].append(name)
    for u,ns in sorted(byunit.items()):
        parts=Path(files[u]).parts;need(parts[0]=='CMakeFiles' and '..' not in parts,'COFF path out of scope');obj=(d.parent/'build'/files[u]).read_bytes();sec,so,nsym=sections(obj);ti,ts,to,rl,rh=sec[b'.text'];tk=(b'generated/'+u,b'.text');[(base,sz)]=ot[tk];need(sz==ts,'text backing size differs');[(base2,_)]=nt[tk];unames={};tf=[];tfpos=[];targets=set();rdpos=[];rdset=set();dfo=ds=rb=0;rk=(b'generated/'+u,b'.rdata')
        if b'.rdata' in sec:
            ri,ds,dfo,rr0,rr1=sec[b'.rdata'];rs=[v for v,n in ot.get(rk,()) if n==ds];rb=rs[0] if len(rs)==1 else 0
            if u.startswith(b'bands/'):
                need(rb,'unbound old band case section')
                for off,sym,t in COFF.iter_unpack(memoryview(obj)[rr0:rr1]):
                    spos=so+18*sym
                    if t==1:
                        need(sym<nsym and obj[spos:spos+8]==b'.rdata\0\0' and struct.unpack_from('<h',obj,spos+12)[0]==ri and off<=ds-16,'untyped absolute contribution');[rb2]=[v for v,n in nt[rk] if n==ds];ref,sz=struct.unpack_from('<QQ',obj,dfo+off)
                        need(0<=ref<ds and sz==40 and im.string(rb+ref)==im2.string(rb2+ref) and struct.unpack_from('<QQ',im.b,im.at(rb+off,16))==(im.base+rb+ref,sz) and struct.unpack_from('<QQ',im2.b,im2.at(rb2+off,16))==(im2.base+rb2+ref,sz),'detached linked data descriptor');summary['non_selector_abs64_records']+=1;continue
                    need(sym<nsym and t==4 and obj[spos:spos+8]==b'.text\0\0\0' and struct.unpack_from('<h',obj,spos+12)[0]==ti and off<=ds-4 and (not rdpos or rdpos[-1]<off),'untyped old selector entry');rdpos.append(off)
                rdset=set(rdpos)
        for off,sym,t in COFF.iter_unpack(memoryview(obj)[rl:rh]):
            need(t==4 and off<=ts-4 and (not tfpos or tfpos[-1]+4<=off) and sym<nsym,'unknown or overlapping REL32 record');sp=so+18*sym;isrd=obj[sp:sp+8]==b'.rdata\0\0';add=i32(obj,to+off)
            if isrd:
                need(rb and struct.unpack_from('<h',obj,sp+12)[0]==ri and 0<=add<ds,'detached old data contribution');targets.add(add)
            tfpos.append(off);tf.append((isrd,add))
        targets=sorted(targets|{ds});nextoff=dict(zip(targets,targets[1:]));objs=memoryview(obj);bo=memoryview(im.b);bn=memoryview(im2.b);skipranges=[];ptables={};pliterals=set();order=sorted(ns,key=lambda n:sy[n]);order2=[s for n in order for s in ((b'part_0043d3b0',b'fn_0043d430') if chosen and n==b'orphan_0043d3b0' else (n,))];geometry(im,order,sy,base,ts);geometry(im2,order2,sy2,base2,nt[tk][0][1]);summary['complete_padded_contributions']+=1
        if rdpos:need(rdpos[0]==0 and rdpos[-1]==4*(len(rdpos)-1) and all(k%4==0 for k in rdpos) and min(targets)==0,'incomplete old selector prefix')
        for name in order:
            a=sy[name];end=im.ends[a];size=end-a
            if chosen and name==b'orphan_0043d3b0':skipranges.append((a,end));continue
            v=sy2[name];need(im2.ends[v]-v==size,'immutable body extent changed '+repr(name));of=a-base;lf=im.at(a,size,b'.text');rf=im2.at(v,size,b'.text');j=bisect.bisect_left(tfpos,of);left=0;summary['body_symbols']+=1;summary['body_bytes']+=size
            while j<len(tfpos) and tfpos[j]<of+size:
                off=tfpos[j]-of;isrd,add=tf[j];j+=1;need(left<=off<=size-4,'body crosses relocation');same_bytes(objs,bo,to+of+left,lf+left,off-left)
                if not same:same_bytes(bo,bn,lf+left,rf+left,off-left)
                l,r=lf+off,rf+off;oldr=rel(im.b,l,im.shift);newr=rel(im2.b,r,im2.shift);left=off+4;summary['rel32_fields']+=1
                if isrd:
                    lead=im.b[l-3:l];need(oldr==rb+add and lead in (b'\x48\x8d\x05',b'\x48\x8d\x15',b'\x4c\x8d\x05'),'untyped literal/selector reference')
                    if lead==b'\x48\x8d\x05':
                        count=table_pair(im,im2,rb,newr,a,v,size,rdpos,dfo,obj,add,base,nextoff[add]);need(newr not in ptables,'aliased physical table');ptables[newr]=count;summary['selector_words']+=count;summary['selector_tables']+=1
                    else:
                        one=im.string(oldr);need(add not in rdset and add>=len(rdpos)*4 and one and one==im2.string(newr),'changed literal or unbacked refusal');pliterals.add(newr);summary['literal_refs']+=1
                else:
                    need(im.b[l-1]==0xe8 or im.b[l-3:l] in (b'\x48\x8d\x15',b'\x48\x8b\x0d') or im.b[l-2:l]==b'\x8a\x0d','untyped global reference');orig=oldr-add
                    if orig not in sealed:
                        newaddrs={nm[k] for k in oa.get(orig,()) if k in nm};need(len(newaddrs)==1,f'unsigned or ambiguous linked anchor {orig:#x} in {u!r}');sealed[orig]=newaddrs.pop()
                    need(newr==sealed[orig]+add,'changed external linked target');summary['symbol_refs']+=1
            same_bytes(objs,bo,to+of+left,lf+left,size-left)
            if not same:same_bytes(bo,bn,lf+left,rf+left,size-left)
        if skipranges:
            # New sparse wrapper has no table. Its dense lower part is independently verified by selector().
            va=sy2[b'part_0043d3b0'];lo=im2.at(va,96,b'.text');mark=im2.b.index(bytes.fromhex('48 63 0c 88 48 01 c8 ff e0'),lo,lo+96);need(im2.b[mark-7:mark-4]==b'\x48\x8d\x05','lower selector base operand');table=rel(im2.b,mark-4,im2.shift);need(table not in ptables,'shared lower selector');ptables[table]=0x43d42f-0x43d3b0+1
        if ptables:
            ordered=sorted(ptables);cursor=ordered[0];need(any(a==cursor for a,_ in nt[rk]),'new case vectors detached from mapped unit')
            for addr in ordered:need(addr==cursor,'overlapping, hidden, or missing case vector');cursor+=4*ptables[addr]
            need(cursor==min(pliterals),'case record prefix does not meet independent first bound string');summary['complete_case_sections']+=1
        summary['units']+=1
    need(summary['body_symbols']==len(names)-int(chosen) and summary['selector_tables'] and summary['literal_refs'],'incomplete immutable body universe');return {**summary,'linked_text':host_seal}
