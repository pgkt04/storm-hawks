"""Bind opaque host text and literal/typed relocation records. No target execution or instruction decoding."""
import bisect
import collections
import re
import struct


def need(c,msg):
    if not c:raise ValueError(msg)


def rel(blob,base,i):return base+i+4+struct.unpack_from('<i',blob,i)[0]

def u32(x):return struct.pack('<I',x)

def same_field(a,b,tag,x,y):
    """Change one identified dword field. Never mask an arbitrary unequal byte."""
    if x==y:return a==b
    old,new=tag+u32(x),tag+u32(y)
    return a.count(old)==b.count(new)==1 and a.replace(old,new,1)==b

def canon(path):
    return re.sub(r'/runs/(?:sho-gap-methods-913311e|sho-machine-fields-913311e|PREV)/','/runs/SEALED/',path)

class Linked:
    def __init__(self,api,build,pe):
        self.api=api; self.pe=pe; self.build=build; self.bounds=pe.unwind()
        self.names=api.ret.names_by_rva(build/'skyrace-offline.map');self.iat=api.kernels.import_slots(pe)
        pat=re.compile(rb'([0-9a-f]+) ([0-9a-f]+) +[0-9]+ +([^ ].*):\(([^()]+)\)');seg=[];self.primary={};self.methods={}
        with (build/'skyrace-offline.map').open('rb') as f:
            for line in f:
                m=pat.fullmatch(line.rstrip(b'\r\n'))
                if not m:continue
                va,sz=int(m[1],16),int(m[2],16);path=m[3].decode();section=m[4].decode();key=canon(path)
                if not sz:continue
                seg.append((va,va+sz,key,section))
                if section=='.text' and (re.fullmatch(r'CMakeFiles/skyrace-offline\.dir/whole/[^/]+\.cpp\.obj',path) or re.search(r'/generated/operations/[0-9a-f]\.cpp\.obj$',path)):
                    need(key not in self.primary,'duplicate runtime/operation TU');self.primary[key]=(va,sz,path,section)
                if section.startswith('.text$'):
                    self.methods.setdefault(section,[]).append((va,sz,path,section))
        self.seg=sorted(seg);self.starts=[a for a,b,p,s in self.seg];self.cache=(None,None)

    def tag(self,rva):
        return self.api.kernels.tag(rva,self.seg,self.starts,self.names,self.pe,self.iat)

    def input_bytes(self,path):
        if getattr(self,'last_object',None)!=path:
            p=(self.build/path).resolve();need(p.is_relative_to(self.build.resolve()),'COFF path escapes build');self.last_object=path;self.last_bytes=p.read_bytes()
        return self.last_bytes
    def object_section(self,info):
        base,size,path,section=info
        if self.cache[0]==info:return self.cache[1]
        b=self.input_bytes(path);mach,count,_,sy,nsy,opt,_=struct.unpack_from('<HHIIIHH',b);need((mach,opt)==(0x8664,0),'non-AMD64 COFF');st=sy+18*nsy;result=None
        for i in range(count):
            n,_,_,sz,raw,rp,_,nr,_,flags=struct.unpack_from('<8sIIIIIIHHI',b,20+40*i);n=n.rstrip(b'\0')
            if n.startswith(b'/'):
                q=st+int(n[1:]);n=b[q:b.index(b'\0',q)]
            if n.decode()!=section:continue
            need(result is None and sz==size and raw+sz<=len(b),'ambiguous/wrong COFF input extent');need(flags&0x20000000,'COFF section not executable')
            if nr==65535 and flags&0x1000000:nr=struct.unpack_from('<I',b,rp)[0]-1;rp+=10
            rr=list(struct.iter_unpack('<IIH',b[rp:rp+10*nr]));need(len(rr)==nr and all(a[0]+4<=z[0] for a,z in zip(rr,rr[1:])),'short/overlapping code relocation')
            result=(b,raw,rr,[x[0] for x in rr],i+1,sy,nsy,st)
        need(result is not None,'missing COFF input section');self.cache=info,result;return result

    def chunks(self,info,start,end,op=None):
        base,sz,_,_=info;need(base<=start<end<=base+sz,'wrong code interval');b,raw,rr,keys,sec,sy,nsy,st=self.object_section(info);lo=start-base;hi=end-base;last=lo;frags=[];z=self.pe.span(start,end-start,'.text')
        if op:
            # The input symbol, not just a linker label, must originate in this primary section.
            sym=b'_ZN5whole'+str(len(op)).encode()+op+b'ERNS_6ClientEj';at=b.find(sym,st);need(at>=st,'missing operation COFF symbol');needle=b'\0'*4+u32(at-st)+u32(lo)+struct.pack('<h',sec);place=b.find(needle,sy,st);need(place>=sy and (place-sy)%18==0,'wrong operation COFF origin')
        for at,j,t in rr[bisect.bisect_left(keys,lo):bisect.bisect_left(keys,hi)]:
            need(t==4 and lo<=at<=hi-4 and j<nsy,'unreviewed/partial text relocation');k=at-lo
            part=z[last-lo:k];need(part==b[raw+last:raw+at],'PE bytes differ from compiler object');coffname=b[sy+18*j:sy+18*j+8];val,secid=struct.unpack_from('<Ih',b,sy+18*j+8)
            if coffname[:4]==bytes(4):q=st+struct.unpack_from('<I',coffname,4)[0];coffname=b[q:b.index(b'\0',q)]
            else:coffname=coffname.rstrip(b'\0')
            add=struct.unpack_from('<i',b,raw+at)[0];target=self.tag(rel(z,start,k));frags.append((part,target,coffname,add));last=at+4
        tail=z[last-lo:];need(tail==b[raw+last:raw+hi],'PE code tail differs from COFF');return frags,tail


def dense(api,c,nm,source,st,ends,ln):
    end=ends[st];rt,sz,_=c.sections['.rdata'];tx=c.sections['.text'][0];ro,rr,rk=c.sec['.rdata'];of,tr,tk=c.sec['.text'];cs=list(api.CASE.finditer(source));pcs=[int(x[1],16) for x in cs];need(len(pcs)==len(set(pcs)) and pcs==sorted(pcs),'source switch keys');lo,hi=pcs[0],pcs[-1];ix=bisect.bisect_left(tk,st-tx);at,j,t=tr[ix];name,v,s=c.sym[j];need((name,v,t)==(b'.rdata',0,4) and c.secno.get(s)=='.rdata','no physical switch selector');ptr=struct.unpack_from('<i',c.b,of+at)[0];vec=rt+ptr;ix=bisect.bisect_left(rk,ptr);N=hi-lo+1;need(0<=ptr<=sz-4*N and ix+N<=len(rr),'switch vector extent');targets=[]
    for k,(p,j,t) in enumerate(rr[ix:ix+N]):
        sn,v,sec=c.sym[j];need(p==ptr+4*k and (sn,v,t)==(b'.text',0,4) and c.secno.get(sec)=='.text','switch vector relocation');field=struct.unpack('<i',c.pe.span(rt+p,4,'.rdata'))[0];orig=struct.unpack_from('<i',c.b,ro+p)[0];need(rt+p+4+field==tx+orig,'unbound switch vector record');target=vec+field;need(st<target<end,'out-of-member vector record');targets.append(target)
    known=set(pcs);holes={t for pc,t in enumerate(targets,lo) if pc not in known};need(len(holes)==1,'holes not one exact default');default=holes.pop();starts=[targets[pc-lo] for pc in pcs]+[default,end];need(starts==sorted(set(starts)),'aliased or reordered arms/default');d={};api.ret.initial(c)
    for i,pc in enumerate([*pcs,None]):
        start,stop=starts[i:i+2];raw=c.pe.span(start,stop-start,'.text');last=0;frags=[]
        for q,j,typ in tr[bisect.bisect_left(tk,start-tx):bisect.bisect_left(tk,stop-tx)]:
            k=tx+q-start;sn,v,sec=c.sym[j];need(typ==4 and k+4<=len(raw),'invalid case relocation');part=raw[last:k];need(part==c.b[of+start-tx+last:of+q],'case compiler-object text mismatch');dst=rel(raw,start,k);add=struct.unpack_from('<i',c.b,of+q)[0]
            if sn==b'.rdata' and c.secno.get(sec)=='.rdata':need(dst==rt+add,'wrong case data target');tag=api.ret.constant(c,add,st,end)
            else:need(dst in ln.names and add==0,'unknown case external reference');tag=(sn,ln.names[dst]);
            frags.append((part,tag));last=k+4
        tail=raw[last:];need(tail==c.b[of+start-tx+last:of+stop-tx],'changed case compiler tail');exit_ref=None
        # Only the terminal known relative record targeting the common old return tail may move.
        if pc is not None and len(tail)>=5 and tail[-5]==0xe9 and default<=rel(tail,stop-len(tail),len(tail)-4)<end:
            exit_ref=rel(tail,stop-len(tail),len(tail)-4)-end;tail=tail[:-4]
        elif pc is not None and len(tail)>=2 and tail[-2]==0xeb and default<=stop+struct.unpack('<b',tail[-1:])[0]<end:
            exit_ref=stop+struct.unpack('<b',tail[-1:])[0]-end;tail=tail[:-1]
        d[pc]=(frags,tail,exit_ref)
    need(len(tr[bisect.bisect_left(tk,st-tx):bisect.bisect_left(tk,starts[0]-tx)])==1 and rel(c.pe.span(st,starts[0]-st,'.text'),st,at+tx-st)==vec,'unbound selector prologue');key=api.phys.prefix_key(c.pe,st,starts[0],lo,hi-lo,vec,default)
    prefix=c.pe.span(st,starts[0]-st,'.text')
    fix=tx+at-st
    blob=c.b[of+st-tx:of+starts[0]-tx]
    need(prefix[:fix]==blob[:fix] and prefix[fix+4:]==blob[fix+4:],'selector differs from object beyond the vector relocation')
    return key,d,pcs


def native_template(api,new_arm,old_arm,nstmt,ostmt):
    """Exact whole arm equality to a prior native call after binding PC, argument and external relocation."""
    ma,mb=api.CALL.fullmatch(nstmt),api.CALL.fullmatch(ostmt)
    if ma is None or mb is None or new_arm[1:]!=(b'',None) or old_arm[1:]!=(b'',None) or len(new_arm[0])!=1 or len(old_arm[0])!=1:return False
    nregs,oregs=ma[3].split(b',')[1:],mb[3].split(b',')[1:]
    if len(nregs)!=len(oregs) or len(nregs)>1:return False
    (a,at),=new_arm[0];(b,bt),=old_arm[0]
    def bound(pair,name):
        if not isinstance(pair,tuple) or len(pair)!=2:return False
        m,dem=pair
        return isinstance(m,bytes) and m==b'_ZN5whole'+str(len(name)).encode()+name+b'ERNS_6ClientEj'+b'y'*len(nregs) and dem==b'whole::'+name+b'(whole::Client&, unsigned int'+b', unsigned long long'*len(nregs)+b')'
    if not(bound(at,ma[1]) and bound(bt,mb[1]) and a.endswith(b'\xe8') and b.endswith(b'\xe8')):return False
    pa,pb=int(ma[2],16),int(mb[2],16);tag=b'\xba';oa,nb=tag+u32(pb),tag+u32(pa)
    if b.count(oa)!=1 or a.count(nb)!=1:return False
    b=b.replace(oa,nb,1)
    if not nregs:return a==b
    x,y=int(oregs[0].rstrip(b'ul'),16),int(nregs[0].rstrip(b'ul'),16)
    return same_field(b,a,b'\x41\xb8',x,y)


def compare_arms(api,old_case,new_case,pcs,oldsrc,newsrc,plans):
    os={int(c[1],16):c[5] for c in api.CASE.finditer(oldsrc)};ns={int(c[1],16):c[5] for c in api.CASE.finditer(newsrc)};receipts={}
    for pc in [*pcs,None]:
        if pc not in plans:
            need(old_case[pc]==new_case[pc],f'old PE arm/default changed {pc!r}');continue
        need(plans[pc][1]==ns[pc],'projected physical statement');witness=next((q for q in pcs if native_template(api,new_case[pc],old_case[q],ns[pc],os[q])),None);need(witness is not None,f'no identical bound W42 native call arm {pc:#x}');receipts[hex(pc)]=hex(witness)
    return receipts


def kernel_fields(source):
    m=re.search(rb'Step s\(m,pc,(\d+)\);\n    packed_move::(?:load|load_aligned)\(m,s,pc,(\d+),u32\(p0\+s\.reg\((\d+),4\)\)\);',source)
    return tuple(map(int,m.groups())) if m else None


def aligned_kernel(result,fields,prior):
    frags,tail=result;size,dst,base=fields
    need(len(frags)==3 and all(isinstance(ref,bytes) for b,ref,s,a in frags),'unexpected aligned kernel graph');used=[]
    for k,want,var,tag in [(0,b'pcode::integer::Step::Step(',size,b'\x41\xb9'),(1,b'pcode::integer::Step::reg(',base,b'\xba'),(2,b'whole::packed_move::load_aligned(',dst,b'\x41\xb9')]:
        b,ref,sym,add=frags[k];need(ref.startswith(want) and not add and b.endswith(b'\xe8'),'unexpected aligned action/call');found=None
        for nm,of,(ofs,otail) in prior:
            opart,oldref,olds,oldadd=ofs[k];oldarg=of[(0,2,1)[k]]
            if oldref.replace(b'packed_move::load(',b'packed_move::load_aligned(')!=ref or oldadd!=add:continue
            if k<2 and olds!=sym:continue
            if k==2 and olds.replace(b'4loadE',b'12load_alignedE')!=sym:continue
            if otail==tail and same_field(opart,b,tag,oldarg,var):found=nm;break
        need(found is not None,'no authenticated W42 linked argument chunk '+str(k));used.append(found.decode())
    return used


def keyed_guard(frags,tail,mask_witness,throw_record):
    """Compare complete opaque Win64 wrapper layout with fixed bound argument and refusal records."""
    before=frags[0][0];refusal=frags[1][0];after=frags[3][0];need(len(frags)==4 and frags[2][0]==throw_record,'throw binding')
    # This exact mask/compare record occurs in authenticated packed_math::mem.
    predicate=bytes.fromhex('4883e00f4883f80074');need(mask_witness.count(predicate)==1 and before.count(predicate)==1,'missing sealed low-nibble predicate');prefix,cond=before.split(predicate);need(len(cond)==7 and cond[1:]==bytes.fromhex('b910000000e8'),'unaligned path does not allocate the reviewed Fault');need(cond[0]==len(cond)-1+4+len(refusal)+4+len(throw_record)+4,'alignment branch does not skip exactly the refusal')
    def slot(pre,n):
        short,long=pre;return bytes.fromhex(short)+bytes([n]) if n<128 else bytes.fromhex(long)+u32(n)
    ax=('488b4424','488b8424'); body=prefix;need(body[:3]==b'\x48\x83\xec' and len(body)>4,'unreviewed guard frame');frame=body[3];need(0x38<=frame<=0x78 and frame%16==8,'guard frame layout');ea=frame+40;arg=slot(ax,ea);need(body.startswith(arg,4),'unbound fifth pointer/aliased argument slot');body=body[4+len(arg):];slots=[]
    for op in ('48894c24','48895424','44894424','44894c24'):
        key=bytes.fromhex(op);need(body.startswith(key) and len(body)>len(key),'guard input binding');slots.append(body[len(key)]);body=body[len(key)+1:]
    m,s,pc,dst=slots;need(40<=dst and dst+4<=pc and pc+4<=s and s+8<=m and m+8<=frame and body==arg,'guard local slots overlap or test uses a different source');need(refusal==bytes.fromhex('4889c1c701060000008b4424')+bytes([pc])+bytes.fromhex('894104c7410800000000c7410c00000000488d15'),'fault kind, PC, detail or status changed')
    # Success must forward all four preserved parameters and the *full*, unmodified fifth Word.
    terms=[bytes.fromhex(tag)+bytes([v]) for tag,v in [('488b4c24',m),('488b5424',s),('448b4424',pc),('448b4c24',dst)]];terms.append(arg)
    from itertools import permutations
    need(any(after==b''.join(t)+bytes.fromhex('4889442420e8') for t in permutations(terms)),'aligned path did not forward the full original arguments');need(tail in (bytes.fromhex('904883c4')+bytes([frame])+b'\xc3',bytes.fromhex('4883c4')+bytes([frame])+b'\xc3'),'extra action after load')

def linked_guard(old,new,counts):
    p='.text$_ZN5whole11packed_move4load';prev=next(k for k in old.methods if k.startswith(p));newk=prev.replace('4loadE','12load_alignedE');need(len(old.methods[prev])==len(new.methods[prev])==len(new.methods.get(newk,()))==1,'missing or aliased guard/load');oi,ni,gi=old.methods[prev][0],new.methods[prev][0],new.methods[newk][0]
    a=old.chunks(oi,oi[0],oi[0]+oi[1]);b=new.chunks(ni,ni[0],ni[0]+ni[1]);need(a==b,'old 16-byte load/retire/publication changed');frags,tail=new.chunks(gi,gi[0],gi[0]+gi[1]);need(len(frags)==4 and new.bounds[gi[0]]==gi[0]+gi[1],'unexpected guard size/call count');oldacts=a[0];need([x[1:] for x in frags[:3]]==[x[1:] for x in oldacts[:3]],'alignment refusal does not use same exact fault machinery');need(frags[3][1]==new.names[ni[0]] and frags[3][2]==prev[len('.text$'):].encode() and frags[3][3]==0,'aligned guard does not invoke same physical load');w=[v for k,v in old.methods.items() if k.startswith('.text$_ZN5whole11packed_math3memE')];need(len(w)==len(w[0])==1,'sealed predicate witness');wi=w[0][0];wf,_=old.chunks(wi,wi[0],wi[0]+wi[1]);keyed_guard(frags,tail,wf[0][0],oldacts[2][0]);return {'old_load_RVA':hex(oi[0]),'load_RVA':hex(ni[0]),'guard_RVA':hex(gi[0]),'guard_bytes':gi[1],'mask_witness_RVA':hex(wi[0]),'bound_guard_relocations':len(frags)}


def retained_methods(old,new,extra):
    # Compare every selected guarded-client/machine COMDAT, even inline helpers
    # whose relative position or emitting operation shard may legitimately move.
    def selected(x):return {k for k in x.methods if '5whole' in k or '5pcode' in k}
    before=selected(old);after=selected(new);need(after==before|set(extra),'changed auxiliary machine/client code roster');count=total=refs=0
    for k in sorted(before,key=lambda k:old.methods[k][0][2]):
        aa,bb=old.methods[k],new.methods[k];need(len(aa)==len(bb)==1,'ambiguous machine helper '+k);a,b=aa[0],bb[0];need(a[1]==b[1],'changed machine helper extent '+k);left=old.chunks(a,a[0],a[0]+a[1]);right=new.chunks(b,b[0],b[0]+b[1]);need(left==right,'changed machine helper body/authority '+k);total+=a[1];refs+=len(left[0]);count+=1
    return {'retained_client_machine_COMDATs':count,'retained_COMDAT_bytes':total,'retained_COMDAT_relocations':refs}

def tls_evidence(src,chunks):
    size=re.search(rb'Step s\(m,pc,(\d+)\);',src);r=re.search(rb's.put\((\d+),4,tls_(index|vector|block)\(s,pc((?:,s.reg\(\d+,4\))*)\)\);\n    s.retire\(\);',src);need(size and r,'unrecognized TLS operation');n=int(size[1]);dst=int(r[1]);kind=r[2];regs=[int(v) for v in re.findall(rb's.reg\((\d+),4\)',r[3])];want=[b'pcode::integer::Step::Step']+[b'pcode::integer::Step::reg']*len(regs)+[b'whole::tls_'+kind,b'pcode::integer::Step::put',b'pcode::integer::Step::retire'];frags,tail=chunks;need(len(regs)==(2 if kind==b'block' else 0) and [target.split(b'(',1)[0] for _,target,_,_ in frags]==want,'TLS operation failed to bind observed W42 helper calls');need(all(add==0 and b.endswith(b'\xe8') for b,target,s,add in frags) and frags[0][0].endswith(b'\x41\xb9'+u32(n)+b'\xe8'),'wrong TLS instruction width/call relocation')
    for (b,_,_,_),reg in zip([*frags[1:1+len(regs)],frags[-2]],[*regs,dst]):
        arg=(b'\x31\xd2\x41\xb8'+u32(4)) if reg==0 else (b'\x41\xb8'+u32(4)+b'\x44\x89\xc2') if reg==4 else b'\xba'+u32(reg)+b'\x41\xb8'+u32(4);need(b.endswith(arg+b'\xe8'),'wrong TLS register/width literal')
    return {'step_bytes':n,'helper':'tls_'+kind.decode(),'source_register_offsets':regs,'destination_register_offset':dst,'ordered_calls':[k.decode() for k in want]}

def primary(api,old,new,os,ns,allops,added,want_tls):
    need(set(old.primary)==set(new.primary),'runtime/primary operation object roster');counts=collections.Counter();witness=[];fresh=[];evidence={};tls={}
    for key,oi in sorted(old.primary.items()):
        ni=new.primary[key];m=re.search(r'/operations/([0-9a-f])\.cpp\.obj$',key)
        if m:
            names=[n for n in allops if n[-16:-15].decode()==m[1]];total=[]
            for nm in names:
                sym='whole::'+nm.decode();st=os[sym];nt=ns[sym];end=old.bounds[st];ne=new.bounds[nt];a=old.chunks(oi,st,end,nm);b=new.chunks(ni,nt,ne,nm);need(a==b,f'old operation text, target or operand changed {sym}');fld=kernel_fields(allops[nm]);
                if fld:witness.append((nm,fld,a))
                if nm in want_tls:tls[nm.decode()]=tls_evidence(allops[nm],a)
                counts['prior_operation_bytes']+=end-st;counts['prior_operations']+=1;counts['prior_operation_relocations']+=len(a[0]);total.append((nt,ne))
            for nm,src in added.items():
                if nm[-16:-15].decode()!=m[1]:continue
                st=ns['whole::'+nm.decode()];en=new.bounds[st];chunks=new.chunks(ni,st,en,nm);fld=kernel_fields(src);need(fld and b'packed_move::load_aligned(' in src,'new non-aligned kernel');fresh.append((nm,fld,chunks));total.append((st,en))
            # Every exported primary operation bounded and distinct; uncovered inter-symbol bytes must be linker/compiler padding.
            prev=ni[0]; obj,raw,*_=new.object_section(ni)
            for a,b in sorted(total):
                need(prev<=a<b,'overlapping operation extents');pad=obj[raw+prev-ni[0]:raw+a-ni[0]];need(a-prev<=15 and pad==new.pe.span(prev,a-prev,'.text'),'unbound padding or undeclared primary routine');prev=b
            need(ni[0]+ni[1]==prev,'unbound operation shard tail')
        else:
            need(oi[1]==ni[1],'handwritten runtime extent');a=old.chunks(oi,oi[0],oi[0]+oi[1]);b=new.chunks(ni,ni[0],ni[0]+ni[1]);need(a==b,'handwritten runtime bytes or bound target changed '+key);counts['runtime_TUs']+=1;counts['runtime_bytes']+=oi[1];counts['runtime_relocations']+=len(a[0])
    for nm,fld,chunks in fresh:evidence[nm.decode()]=aligned_kernel(chunks,fld,witness)
    extra=[k for k in new.methods if k.startswith('.text$_ZN5whole11packed_move12load_alignedE')];need(len(extra)==1 and len(tls)==len(want_tls),'unreviewed aligned/TLS helper');return {**counts,**retained_methods(old,new,extra),'new_kernel_chunk_witnesses':evidence,'prior_TLS_kernel_receipts':tls,'alignment_helper':linked_guard(old,new,counts)}


def image_controls(link):
    p=link.pe;dirs=p.dirs;need(len(dirs)==16 and {i for i,v in enumerate(dirs) if v!=(0,0)}=={1,3,5,6,9,10,12},'unreviewed PE loader directories');nt=struct.unpack_from('<I',p.buf,60)[0];opt=nt+24;entry=struct.unpack_from('<I',p.buf,opt+16)[0];need(link.tag(entry)==b'mainCRTStartup','PE entry callback differs');physical_tls=dirs[9];need(physical_tls[1]==40,'TLS descriptor size');a,b,i,cb,z,flags=next(p.records(physical_tls[0],1,'<QQQQII'));need(tuple(link.tag(v-p.base) for v in (a,b,i,cb))==(b'_tls_start',b'_tls_end',b'_tls_index',b'__xl_z'),'host TLS slot/template/callback identity');need(p.span(cb-p.base,8,'.rdata')==bytes(8),'host TLS callback added');crt=[]
    for start,end,src,sec in link.seg:
        if sec.startswith('.CRT$'):
            crt.append((src,sec,end-start))
            if sec!='.CRT$XLZZ':need(p.span(start,end-start,'.rdata')==bytes(end-start),'host initializer or callback added')
            else:need(start==physical_tls[0] and end-start==40,'TLS descriptor outside reviewed CRT slot')
    cfg,n=dirs[10];need(n==312,'load-configuration size');fields=bytearray(p.span(cfg,n,'.rdata'));refs=[]
    for at in (112,120):
        q=struct.unpack_from('<Q',fields,at)[0]-p.base;refs.append(link.tag(q));fn=struct.unpack('<Q',p.span(q,8,'.rdata'))[0];refs.append(link.tag(fn-p.base) if fn else None);fields[at:at+8]=bytes(8)
    return tuple(crt),p.span(a-p.base,b-a,'.tls'),(z,flags),p.buf[nt+22:nt+24],p.buf[opt+68:opt+72],bytes(fields),tuple(refs),dirs[12][1]

def prove(api,ob,nb,op,np,os,ns,om,nm,osec,nsec,bodies,plans,allops,new):
    old=Linked(api,ob,op);post=Linked(api,nb,np);reports={};need(image_controls(old)==image_controls(post),'PE main/TLS/CRT/loader-guard control changed');need(len(post.bounds)==len(old.bounds)+len(new)+1,'unexpected executable unwind domain');
    for member,(before,after) in bodies.items():
        import frame_slots
        key=f'{int(member.rsplit("_",1)[-1],16)&~65535:08x}.cpp.obj'
        a=api.phys.Coff(ob,osec,key,op); b=api.phys.Coff(nb,nsec,key,np)
        need(om[member]==a.sections['.text'][0]+a.names[member] and nm[member]==b.sections['.text'][0]+b.names[member],'COFF member origin')
        h,oldcase,pcs=dense(api,a,member,before,om[member],old.bounds,old)
        hh,newcase,pp=dense(api,b,member,after,nm[member],post.bounds,post)
        need(pcs==pp,'changed selector keys or bounds')
        left=frame_slots.record(op,om[member],old.bounds[om[member]])
        right=frame_slots.record(np,nm[member],post.bounds[nm[member]])
        oldcase,previous=frame_slots.normalize(h,left,oldcase)
        newcase,current=frame_slots.normalize(hh,right,newcase)
        receipts=compare_arms(api,oldcase,newcase,pcs,before,after,plans)
        reports[member]={'cases':len(pcs),'rva':hex(nm[member]),'end':hex(post.bounds[nm[member]]),
                         'prior_frame':previous,'current_frame':current,
                         'native_arm_witnesses':receipts,'default_readback':True}
    return reports,primary(api,old,post,os,ns,allops,new,{p[0] for p in plans.values()}-new.keys())
