"""Static literal COFF/PE evidence. No target code is loaded or interpreted."""
import bisect
import collections
import re
import struct
from pathlib import Path


def need(condition, message):
    if not condition:
        raise ValueError(message)


def unique(d, key, val):
    need(key not in d or d[key] == val, f'ambiguous symbol {key!r}')
    d[key] = val


class Image:
    def __init__(self, data, machine=0x8664):
        self.buf = data
        u16 = lambda p: struct.unpack_from('<H', data, p)[0]
        u32 = lambda p: struct.unpack_from('<I', data, p)[0]
        need(data[:2] == b'MZ', 'DOS header')
        nt = u32(60)
        need(data[nt:nt+4] == b'PE\0\0' and u16(nt+4) == machine, 'machine')
        opt = nt+24
        wide = machine == 0x8664
        need(u16(opt) == (0x20b if wide else 0x10b), 'optional header')
        self.base = struct.unpack_from('<Q',data,opt+24)[0] if wide else u32(opt+28)
        doff = opt+(112 if wide else 96)
        n = u32(doff-4)
        self.dirs = [struct.unpack_from('<II',data,doff+8*i) for i in range(n)]
        addr = opt+u16(nt+20)
        need(doff+8*n <= addr, 'overlapping directories')
        self.secs = {}
        for i in range(u16(nt+6)):
            name, size, rva, rawsize, raw, flags = struct.unpack_from('<8sIIII12xI',data,addr+40*i)
            name = name.rstrip(b'\0').decode('ascii')
            nbytes = min(size,rawsize)
            need(name not in self.secs and raw+rawsize <= len(data),'section backing')
            need(not any(rva < hi and a < rva+nbytes for a,hi,_,_ in self.secs.values()),'overlapping sections')
            self.secs[name] = rva,rva+nbytes,raw,flags

    def span(self, rva, n, name):
        a,b,p,flags = self.secs[name]
        need(n >= 0 and a <= rva and rva+n <= b,f'unmapped {name} span {rva:#x}+{n}')
        return self.buf[p+rva-a:p+rva-a+n]

    def records(self, rva, n, fmt, name='.rdata'):
        rec = struct.Struct(fmt)
        return rec.iter_unpack(self.span(rva,rec.size*n,name))

    def readonly(self):
        for key in ['.rdata','.pdata']:
            need(self.secs[key][3]&0xe0000000 == 0x40000000, 'writable/executable immutable data')
        need(self.secs['.text'][3]&0xe0000000 == 0x60000000,'text protection')

    def cstr(self,rva):
        a,b,p,_ = self.secs['.rdata']
        need(a <= rva < b,'import name unmapped')
        i=p+rva-a
        end=self.buf.find(b'\0',i,min(p+b-a,i+2048))
        need(end>i,'empty/unterminated name')
        return self.buf[i:end].decode('ascii')

    def imports(self):
        out={}
        rva,n=self.dirs[1]
        need(n>=20,'missing imports')
        for i in range(n//20):
            lookup,time,forward,dll,iat=next(self.records(rva+20*i,1,'<IIIII'))
            if not any((lookup,time,forward,dll,iat)):
                return out
            need(lookup and iat and not time and not forward,'unexpected bound import')
            dll=self.cstr(dll)
            need(dll not in out,'duplicate DLL')
            symbols=[]
            for j in range(65536):
                v,=next(self.records(lookup+8*j,1,'<Q'))
                iv,=next(self.records(iat+8*j,1,'<Q'))
                need(v==iv,'unbound IAT identity')
                if not v: break
                need(v < 1<<32,'ordinal import')
                sym=self.cstr(v+2)
                need(sym not in symbols,'duplicate import')
                symbols.append(sym)
            else: raise ValueError('unterminated lookup')
            out[dll]=symbols
        raise ValueError('unterminated imports')

    def unwind(self):
        start,sz=self.dirs[3]
        need(sz and sz%12 == 0,'invalid .pdata size')
        ends={}; prev=0
        for a,b,u in self.records(start,sz//12,'<III','.pdata'):
            need(prev<=a<b,'ambiguous physical function domain')
            prev=b; ends[a]=b
        return ends


def symbols(path):
    members={}; names={}; sects={}
    symbol=re.compile(rb'^([0-9a-f]+) 00000000 +0 +(.*)$')
    part=re.compile(rb'^([0-9a-f]+) ([0-9a-f]+) +[0-9]+ +([^ ].*?/bands/([0-9a-f]{8}\.cpp\.obj)):\((\.text|\.rdata)\)$')
    member=re.compile(rb'whole::((?:fn|part|orphan)_[0-9a-f]{8})\(whole::Client&, unsigned int\)')
    for raw in path.open('rb'):
        line=raw.rstrip(b'\r\n')
        m=part.fullmatch(line)
        if m:
            r,n,p,obj,sec=m.groups();unique(sects,(obj.decode(),sec.decode()),(int(r,16),int(n,16),p.decode()));continue
        m=symbol.fullmatch(line)
        if not m: continue
        r=int(m[1],16); nm=m[2]
        m=member.fullmatch(nm)
        if m: unique(members,m[1].decode(),r);continue
        if nm==b'whole::image_detail::(anonymous namespace)::records':unique(names,'pages',r);continue
        if nm in (b'whole::blocks',b'whole::edges',b'whole::client',b'whole::storage_rules()::rules',b'main',b'whole::program()',b'whole::dispatch(whole::Program const&, whole::Client&, pcode::integer::Transfer)') or re.fullmatch(rb'whole::(?:stop|ret|call|branch|op_[A-Za-z0-9_]+)\([^()]*\)',nm):
            key=nm.decode().partition('(')[0] if nm!=b'whole::storage_rules()::rules' else nm.decode(); unique(names,key,r)
    return names,members,sects


def table(pe,names,members,expected_blocks,expected_edges):
    pe.readonly()
    cl=names['whole::client']; bl=names['whole::blocks']; ed=names['whole::edges']; fn=names['whole::program']
    descriptor=struct.pack('<5Q',0x694faa,pe.base+bl,len(expected_blocks),pe.base+ed,len(expected_edges))
    need(pe.span(cl,len(descriptor),'.rdata')==descriptor,'PE Program does not bind exact ordered spans')
    # Strict literal, from the sealed predecessor; only the bound RVA field varies.
    need(pe.span(fn,8,'.text')==b'\x48\x8d\x05'+struct.pack('<i',cl-(fn+7))+b'\xc3','unbound Program accessor')
    need(set(members)=={b[3] for b in expected_blocks} and len(set(members.values()))==len(members),'extra, aliased or missing physical member')
    for (lo,hi,ow,nm),physical in zip(expected_blocks,pe.records(bl,len(expected_blocks),'<IIIIQ')):
        need(physical==(lo,hi,ow,0,pe.base+members[nm]),f'PE block mismatch {nm}')
        pe.span(members[nm],1,'.text')
    for e,physical in zip(expected_edges,pe.records(ed,len(expected_edges),'<7Q')):
        need(e==physical,f'PE edge mismatch at {e[0]:#x}')


def relative(code,base,pos):
    return struct.unpack_from('<i',code,pos)[0]+base+pos+4


def gate(pe,names):
    addr=names['whole::dispatch']; code=bytearray(pe.span(addr,461,'.text')); a,b,_,_=pe.secs['.rdata']; stop=names['whole::stop']
    why=(b'unmapped address',b'unlisted bytes',b'orphan or cross-owner jump',b'opaque register crossed its defining owner')
    for i,msg in zip([202,288,342,406],why):
        need(code[i]==0xe8 and relative(code,addr,i+1)==stop,'lost physical dispatch stop')
        need(pe.span(relative(code,addr,i-4),len(msg)+1,'.rdata')==msg+b'\0','dispatch diagnostic changed')
    for i in range(len(code)-3):
        r=relative(code,addr,i)
        if a<=r<b and any(pe.span(r,len(z)+1,'.rdata')==z+b'\0' for z in (*why,b'dispatch')):
            code[i:i+4]=b'\0'*4
    main=names['main']; blob=pe.span(main,516,'.text')
    for i,n in [(37,'whole::program'),(511,'whole::dispatch')]:
        need(blob[i]==0xe8 and relative(blob,main,i+1)==names[n],'unbound top-level dispatch consumer')
    return bytes(code)



def pages(pe,origin,info,s):
    need(info['pages']==469 and info['iat']=={'bytes':2632,'policy':'zeroed, read-only','va':'0x8a4000'},'unexpected embedded page contract')
    table=iter(pe.records(s['pages'],469,'<IIQQ'));span_count=0;kept=0
    for section in sorted(info['sections'],key=lambda k:int(k['va'],16)):
        name=section['name'];va=int(section['va'],16);size=section['virtual_size'];init=section['initialized_bytes'];rights={'read':1,'read_write':3}[section['rights']];
        for o in range(0,size,4096):
            page=va+o;prefix=origin.span(page-origin.base,min(4096,max(0,init-o)),name) if o<init else b''
            if page==0x8a4000:prefix=bytes(2632)+prefix[2632:]
            expected=prefix.rstrip(b'\0');v,mode,p,n=next(table);need((v,mode,n)==(page,rights,len(expected)),'guest page span/permissions changed')
            if n:need(pe.span(p-pe.base,n,'.rdata')==expected,'mapped guest page payload changed');span_count+=1;kept+=n
            else:need(p==0,'non-null empty guest page')
    need(next(table,None) is None,'orphan page span');return {'pages':469,'nonempty':span_count,'literal_bytes':kept,'readonly_zero_iat_bytes':2632}

class Coff:
    """Corroborate exact bounded PE member with compiler-object static relocations."""
    def __init__(self,build,sections,stem,pe):
        self.sections={k:sections[(stem,k)] for k in ('.text','.rdata')}
        path=(build/self.sections['.text'][2]).resolve()
        need(path.is_relative_to(build.resolve()) and path.name==stem,'COFF path escaped build')
        self.b=path.read_bytes();self.pe=pe
        machine,n,_,sym,count,op,_=struct.unpack_from('<HHIIIHH',self.b)
        need((machine,op)==(0x8664,0),'not AMD64 COFF')
        self.names={};self.secno={};self.sec={};self.sym={};st=sym+18*count
        for k in range(n):
            nm,_,_,sz,off,rel,_,nr,_,flags=struct.unpack_from('<8sIIIIIIHHI',self.b,20+40*k)
            nm=nm.rstrip(b'\0').decode()
            if nm in self.sections and not (flags&0x1000):
                need(nm not in self.sec and self.sections[nm][1]==sz,'object/map section bounds')
                self.secno[k+1]=nm
                if flags&0x1000000:
                    need(nr==65535,'extended reloc count');nr=struct.unpack_from('<I',self.b,rel)[0]-1;rel+=10
                rows=list(struct.iter_unpack('<IIH',self.b[rel:rel+10*nr]));need(len(rows)==nr,'short relocation table')
                need(all(x[0]+4<=y[0] for x,y in zip(rows,rows[1:])),'overlapping relocations')
                self.sec[nm]=(off,rows,[r[0] for r in rows]);need(off+sz<=len(self.b),'short COFF section')
        j=0
        while j<count:
            nm,v,sec,_,_,aux=struct.unpack_from('<8sIhHBB',self.b,sym+18*j)
            if nm[:4]==b'\0'*4:
                ptr=st+struct.unpack_from('<I',nm,4)[0]; nm=self.b[ptr:self.b.index(b'\0',ptr)]
            else:nm=nm.rstrip(b'\0')
            self.sym[j]=nm,v,sec
            if sec==1 and (m:=re.fullmatch(rb'_ZN5whole[0-9]+((?:fn|part|orphan)_[0-9a-f]{8})ERNS_6ClientEj',nm)):
                unique(self.names,m[1].decode(),v)
            j+=1+aux
        need(j==count,'malformed COFF strings')

    def prove(self,nm,start,end,names,calls):
        rva=self.sections['.text'][0];lo=start-rva; hi=end-rva
        need(nm in self.names and self.names[nm]==lo and lo<hi<=self.sections['.text'][1],'COFF member origin or extent')
        off,rows,keys=self.sec['.text']; blob=self.pe.span(start,hi-lo,'.text');pos=0; extern=[]; refs=[]; places=[]
        for at,j,t in rows[bisect.bisect_left(keys,lo):bisect.bisect_left(keys,hi)]:
            k=at-lo;need(t==4 and at+4<=hi and blob[pos:k]==self.b[off+lo+pos:off+at],'member nonrelocated text differs')
            name,v,sec=self.sym[j]; add=struct.unpack_from('<i',self.b,off+at)[0]; resolved=relative(blob,start,k)
            if sec==0:
                m=re.match(rb'_ZN5whole([0-9]+)',name);need(m,'unreviewed member namespace');p=m.end();q=p+int(m[1]);need(name[q:q+1]==b'E' and re.fullmatch(rb'[A-Za-z_][A-Za-z0-9_]*',name[p:q]),'unreviewed member callee')
                callee=name[p:q].decode();need(add==0 and names.get('whole::'+callee)==resolved,'wrong physical call target');extern.append(callee);places.append(start+k)
            else:
                area=self.secno.get(sec);need(area=='.rdata' and name==b'.rdata' and v==0,'unexpected member local relocation')
                ar,sz,_=self.sections[area];need(0<=add<sz and ar+add==resolved,'unbound member constant');refs.append(add)
            pos=k+4
        need(blob[pos:]==self.b[off+lo+pos:off+hi],'member nonrelocated tail differs')
        need(extern==calls,f'{nm}: physical callees differ from signed case order')
        return refs,places

    def constants(self,refs,cases,start,end,places,heads):
        """Bind literal strings and any compiler-emitted jump-table records, not x86."""
        off,rows,keys=self.sec['.rdata']; ar,sz,_=self.sections['.rdata']; text=self.sections['.text'][0]; found=set(); nt=0; strings=[];domains=cases[-1][0]-cases[0][0]+1
        for r in sorted(set(refs)):
            i=bisect.bisect_left(keys,r)
            if i<len(rows) and rows[i][0]==r:
                # Offsets are COFF REL32-to-.text relative to first table slot.
                dest=[]
                for k in range(domains):
                    need(i+k<len(rows),'short jump vector');slot,sym,typ=rows[i+k];need(slot==r+4*k and typ==4,'sparse/unbound jump vector')
                    nm,v,s=self.sym[sym];need(nm==b'.text' and self.secno.get(s)=='.text' and v==0,'jump table not local .text')
                    obj=struct.unpack_from('<i',self.b,off+slot)[0];raw=self.pe.span(ar+slot,4,'.rdata');target=relative(raw,ar+slot,0)
                    need(target==text+obj,'wrong physical jump vector relocation');dest.append(ar+r+struct.unpack('<i',raw)[0]);
                need(all(start<=x<end for x in dest),'PE jump table escapes member');nt+=1;found.update(dest)
                default=domain(dest,cases,places,self.pe,start)
                shape=prefix_key(self.pe,start,dest[0],cases[0][0],domains-1,ar+r,default)
                need(shape in heads,'new selector header not in sealed predecessor family')
            else:
                stop=self.b.find(b'\0',off+r,min(off+sz,off+r+2048));need(stop>off+r,'unterminated member constant')
                z=self.b[off+r:stop+1];need(self.pe.span(ar+r,len(z),'.rdata')==z,'member literal differs');strings.append(z[:-1].decode('ascii'))
        need(nt==1 and {'dispatch','unaligned instruction'}.issubset(strings),'new member lacks a single bounded dense selector and unchanged refusal constants')
        return nt, len(found), strings, dest


def domain(dest,cases,places,pe,start):
    lo=cases[0][0];ordered={pc for pc,n in cases};need(len(dest)==cases[-1][0]-lo+1,'inexact selector span');holes={v for i,v in enumerate(dest) if i+lo not in ordered}
    need(len(holes)==1,'hole aliases not uniquely default');default=holes.pop();need(places[-2]+4<=default<=places[-1],'hole does not map to refusal');last=start;pos=0
    for pc,n in cases:
        arm=dest[pc-lo];first=places[pos];need(last<=arm<=first and arm<default,'wrong or aliased case target')
        need(struct.pack('<I',pc) in pe.span(arm,first-arm,'.text'),'case arm lacks its own signed guest pc')
        pos+=n;last=places[pos-1]+4
    need(pos==len(places)-1,'unbound external action');return default


def prefix_key(pe,start,first,pc,high,vector,default):
    # Compare opaque literal prefixes under exactly four bound control-record fields.
    # Do not disassemble, calculate machine state or generalize a new instruction.
    need(32<=first-start<=128,'unreviewed selector prefix');z=bytearray(pe.span(start,first-start,'.text')); word=struct.pack('<i',-pc)
    need(z.count(word)==1,'missing exact selector minimum');k=z.index(word);z[k:k+4]=bytes(4)
    up=[]
    if high<128:up.extend((i+2,1) for i in range(k+4,len(z)-2) if z[i:i+3]==b'\x83\xe8'+bytes([high]))
    up.extend((i+1,4) for i in range(k+4,len(z)-4) if z[i:i+5]==b'\x2d'+struct.pack('<I',high))
    need(len(up)==1,'missing exact selector maximum');i,w=up[0];z[i:i+w]=bytes(w)
    v=[j for j in range(i+w,len(z)-3) if relative(z,start,j)==vector];need(len(v)==1,'unbound selector vector');v=v[0];z[v:v+4]=bytes(4)
    d=[(j,4) for j in range(i+w,v-3) if relative(z,start,j)==default and z[j-2:j]==b'\x0f\x87'];d += [(j,1) for j in range(i+w,v) if start+j+1+struct.unpack_from('<b',z,j)[0]==default and z[j-1:j]==b'\x77']
    need(len(d)==1,'no exact default bound in selector header');j,w=d[0];z[j:j+w]=bytes(w);return bytes(z)


def prior_headers(pe,ms,build,sections,generated):
    """Mine closed, independently bounded selector header witnesses only from pinned old artifacts."""
    templates=set()
    from verify import MEMBER
    for rel in ('00400000','00660000','00730000'):
        c=Coff(build,sections,rel+'.cpp.obj',pe);toff,tr,keys=c.sec['.text'];ro,rr,rk=c.sec['.rdata'];base=c.sections['.text'][0];rb=c.sections['.rdata'][0]
        for m in MEMBER.finditer((generated/'bands'/(rel+'.cpp')).read_bytes()):
            name=m[1].decode();pcs=[int(x,16) for x in re.findall(rb'^case (0x[0-9a-f]+):',m[0],re.M)];start=ms[name];i=bisect.bisect_left(keys,start-base)
            if i>=len(tr) or tr[i][0]+base>=start+110:continue
            at,sym,typ=tr[i];sn,_,s=c.sym[sym]
            if sn!=b'.rdata' or typ!=4 or c.secno.get(s)!='.rdata':continue
            vec=struct.unpack_from('<i',c.b,toff+at)[0];j=bisect.bisect_left(rk,vec);n=pcs[-1]-pcs[0]+1
            if j+n>len(rr) or rr[j][0]!=vec or rr[j+n-1][0]!=vec+4*(n-1) or n==len(pcs):continue
            data=pe.span(rb+vec,4*n,'.rdata');dests=[rb+vec+a for a, in struct.iter_unpack('<i',data)];keys0=set(pcs);holes={v for k,v in enumerate(dests,pcs[0]) if k not in keys0}
            if len(holes)!=1 or not start<dests[0]<=start+128:continue
            try: templates.add(prefix_key(pe,start,dests[0],pcs[0],n-1,rb+vec,holes.pop()))
            except ValueError: continue  # Unsupported old header is not a witness for any new member.
    need(bool(templates),'no prior selector templates');return templates
