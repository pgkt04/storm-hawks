"""Read inert PE32 fields and physical address literals; never load a module or interpret an operation."""
from collections import Counter,defaultdict
import re
import struct
from numeric_gate_records import FAMILIES, need

LO,HI,BASE=0x401000,0x8a37f7,0x400000


class Image:
    def __init__(self,raw):
        self.raw=raw;nt=struct.unpack_from('<I',raw,60)[0];self.opt=nt+24
        need(raw[:2]==b'MZ' and raw[nt:nt+6]==b'PE\0\0L\x01' and raw[self.opt:self.opt+2]==b'\x0b\x01' and self.u32(self.opt+28)==BASE,'expected x86 fixed-base PE32')
        self.sections={};first=self.opt+struct.unpack_from('<H',raw,nt+20)[0]
        for i in range(struct.unpack_from('<H',raw,nt+6)[0]):
            name,vs,rva,rsize,off=struct.unpack_from('<8sIIII',raw,first+i*40);self.sections[name.rstrip(b'\0')]=(BASE+rva,min(vs,rsize),off)
        need(self.sections[b'.text']==(LO,HI-LO,LO-BASE),'.text identity')

    def u32(self,p):return struct.unpack_from('<I',self.raw,p)[0]
    def off(self,a,n):
        for start,size,offset in self.sections.values():
            if start<=a and a+n<=start+size: return offset+a-start
        raise ValueError(f'unbacked PE field: {a:#x}+{n}')
    def words(self,a,n):return struct.unpack_from(f'<{n}I',self.raw,self.off(a,4*n))
    def name(self,a):
        pos=self.off(a,1);end=self.raw.index(0,pos,pos+256);self.off(a,end-pos+1);return self.raw[pos:end].decode('ascii')
    def at(self,a,n):p=self.off(a,n);return self.raw[p:p+n]
    def directory(self,k):return self.u32(self.opt+96+8*k)

    def imports(self):
        out={};desc=BASE+self.directory(1)
        while True:
            orig,_,_,dll,iat=self.words(desc,5);desc+=20
            if not dll:break
            i=0;mod=self.name(BASE+dll)
            while (v:=self.words(BASE+(orig or iat)+4*i,1)[0]):
                slot=BASE+iat+4*i;name=f'#{v&65535}' if v>>31 else self.name(BASE+v+2)
                need(slot not in out,'duplicate IAT address');out[slot]=f'{mod}!{name}';i+=1
        for t,s,sym,_,_ in FAMILIES.values():
            need(out.get(s)==sym,'wrong numeric import identity');need(not t or self.at(t,6)==b'\xff\x25'+struct.pack('<I',s),'wrong floor provider bytes')
        return out

    def physical(self):
        candidates={};d=self.raw
        for fam,(t,s,_,_,_) in FAMILIES.items():
            if t:
                for m in re.compile(b'\xe8').finditer(d,LO-BASE,HI-BASE-4):
                    p=m.start();pc=BASE+p
                    if pc+5+struct.unpack_from('<i',d,p+1)[0]==t:candidates[pc]=fam
            else:
                pattern=b'\xff\x15'+struct.pack('<I',s)
                for m in re.compile(re.escape(pattern)).finditer(d,LO-BASE,HI-BASE):candidates[BASE+m.start()]=fam
        need(Counter(candidates.values())=={'limits_max':5,'limits_epsilon':2,'ceil_value':20,'floor_value':106},'physical census');return candidates

    def danger_roots(self,frames):
        roles=defaultdict(set);conf=BASE+self.directory(10);tab,n=self.words(conf+64,2)
        roles['safe-handler']={BASE+r for r in self.words(tab,n)}
        need(not self.directory(0) and not self.directory(3),'unexpected PE root directory')
        tls=BASE+self.directory(9);callbacks=self.words(tls+12,1)[0]
        while callbacks and (a:=self.words(callbacks,1)[0]):roles['tls-callback'].add(a);callbacks+=4
        scope=set();text=self.raw
        for m in re.compile(rb'\x68(....)\x64\xa1\0\0\0\0',re.S).finditer(text,LO-BASE,HI-BASE):
            p=m.start();roles['fs-handler'].add(int.from_bytes(m[1],'little'))
            if text[p-7:p-4]==b'\x6a\xfe\x68':scope.add(self.u32(p-4))
        for a in frames:
            if frames[a][0]=='open':
                need(self.at(a-5,1)==b'\x68','scope literal missing');scope.add(self.words(a-4,1)[0])
        for table in scope:
            j=0
            while True:
                level,filt,handler=self.words(table+16+12*j,3)
                if (level!=0xfffffffe and level>=j) or not LO<=handler<HI or (filt and not LO<=filt<HI):break
                roles['scope-handler'].add(handler)
                if filt:roles['scope-handler'].add(filt)
                j+=1
            need(j,'empty scope table')
        start,size,_=self.sections[b'.rdata']
        for i,tag in enumerate(self.words(start,size//4)):
            if not 0x19930520<=tag<=0x19930522:continue
            n,unwind,nt,tries=self.words(start+i*4+4,4)
            for j in range(n):
                a=self.words(unwind+8*j+4,1)[0]
                if a: roles['unwind-handler'].add(a)
            for j in range(nt):
                n2,p=self.words(tries+20*j+12,2)
                roles['catch-handler'].update(self.words(p+k*16+12,1)[0] for k in range(n2))
        for key,n in [('safe-handler',6870),('fs-handler',6870),('scope-handler',16),('unwind-handler',14773),('catch-handler',1457)]:need(len(roles[key])==n and all(LO<=v<HI for v in roles[key]),key+' census')
        need(len(scope)==9,'scope census');return roles

    def aliases(self,watch,geometry,entry):
        # PE-wide all offsets (including unaligned/cross-boundary). Absolute address-taken destinations
        # are a conservative superset of script protocol cells and property immediate witnesses.
        roots=set();raw=self.raw
        for m in re.compile(rb'[\x40-\x8a]\x00').finditer(raw,2):
            p=m.start()-2;v=self.u32(p)
            if v in entry: roots.add(v)
            if v in watch.at:watch.arrival(p,v,'image-absolute')
        for m in re.compile(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f(?=[\x80-\x8f])').finditer(raw,LO-BASE,HI-BASE):
            p=m.start();op=raw[p];n=6 if op==15 else 5 if op in (232,233) else 2
            if p+n>HI-BASE:continue
            src=BASE+p;v=src+n+struct.unpack_from('<b' if n==2 else '<i',raw,p+n-(1 if n==2 else 4))[0];g=geometry[src-LO]
            # Literal opcode-looking bytes inside an existing listed instruction cannot be dispatched as starts.
            if v in watch.at:watch.arrival(src,v,('unlisted','listed','inside')[min(g,2)]+'-relative',inside=g>1)
            if op==232 and src+n in watch.at:watch.arrival(src,src+n,'raw-call-resume',own=True,inside=g>1)
        return roots

    def slot_uses(self,physical):
        start,size,p=self.sections[b'.text']; uses={}
        for family,(t,s,_,_,_) in FAMILIES.items():
            records=[]
            for m in re.compile(re.escape(struct.pack('<I',s))).finditer(self.raw,p,p+size):
                a=start+m.start()-p
                if not t and physical.get(a-2)==family:role='FF15 call';src=a-2
                elif t and a==t+2 and self.at(t,2)==b'\xff\x25':role='FF25 stopped provider';src=t
                else:
                    src=a-1;need((family,src) in {('ceil_value',0x7a3560),('floor_value',0x7a3600)} and self.at(src,1)==b'\xa1','unclassified slot alias');role='A1 non-call in unlisted gap'
                records.append([hex(src),role])
            uses[family]=records
        return uses
