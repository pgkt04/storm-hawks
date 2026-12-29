"""Static W22 property-anchor verifier. Compares metadata/bytes; never executes a guest op."""
import argparse
import bisect
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
W6 = 'runs/sho-init-913311e/export/indexed/'
W17 = 'runs/sho-shutdown-913311e/export/functions.tsv'
W20 = 'runs/sho-window-contracts-913311e/'
EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
IR = 'sho.text.jsonl.gz'
PINS = {
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W1+'members.tsv':'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    W1+'registry-parents.tsv':'b791cf9d64a2101e5e3284da9400c8d66fbc0a1e3cf1ba4c511ae8632aa58a5a',
    W1+'dispatch.tsv':'5701f8fc2da3a532c8722fd0dcc84928cc829fa8ec4dc03d82b8190e008608aa',
    W1+'types.tsv':'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    W1+'slots.tsv':'74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
    W1+'protocols.tsv':'d8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
    W6+'index.json':'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    W6+IR:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W6+IR+'.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    W6+IR+'.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W6+IR+'.registers.tsv':'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    W17:'77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    W20+'INDEX.json':'287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e',
    W20+'generated/sites.tsv':'6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7',
    W20+'checks/constructors.tsv':'88ebe7899bf354ab407738fa284f48624ead7dc88ab54b7e9b99236e4c663377',
}
class Hold(ValueError): pass

def need(ok, why):
    if not ok: raise Hold(why)

def pinned(repo, key):
    b=(repo/key).read_bytes(); need(hashlib.sha256(b).hexdigest()==PINS[key], 'source seal: '+key); return b

def rows(b):
    return csv.DictReader(io.StringIO(b.decode('utf-8'), newline=''), delimiter='\t', strict=True)

def A(r,k): return int(r[k],16)

def u(b): return int.from_bytes(b,'little')

def s(b): return int.from_bytes(b,'little',signed=True)

class Image:
    def __init__(self,b):
        self.b=b; h=u(b[60:64]); need(b[:2]==b'MZ' and b[h:h+6]==b'PE\0\0\x4c\x01', 'PE32 x86 header'); q=h+24
        need(u(b[q:q+2])==0x10b,'optional header'); self.base=u(b[q+28:q+32]); n=u(b[h+6:h+8]); o=q+u(b[h+20:h+22]); self.sections=[]
        for i in range(n):
            p=o+40*i; vs,rva,rs,raw=struct.unpack_from('<4I',b,p+8); fl=u(b[p+36:p+40]); name=b[p:p+8].rstrip(b'\0')
            self.sections.append((self.base+rva,vs,raw,rs,name,fl))
        rva,size=struct.unpack_from('<II',b,q+104); self.imports={}
        for off in range(0,size-19,20):
            desc=self.data(self.base+rva+off,20); oft,_,_,dll,ft=struct.unpack('<5I',desc)
            if not any(desc):break
            module=self.string(self.base+dll)
            for i in range(65536):
                hint=u(self.data(self.base+(oft or ft)+4*i,4))
                if not hint:break
                if hint<0x80000000:self.imports[self.base+ft+4*i]=(module,self.string(self.base+hint+2))
            else:raise Hold('unterminated import')
    def region(self,va,n,name=None,raw=True):
        matches=[(o+va-a,fl) for a,vs,o,rs,sec,fl in self.sections if (name is None or name==sec) and a<=va and va+n<=a+(min(vs,rs) if raw else vs) and n>0]
        need(len(matches)==1,'unmapped/ambiguous PE interval'); return matches[0]
    def data(self,va,n,name=None):
        o,_=self.region(va,n,name); b=self.b[o:o+n]; need(len(b)==n,'short PE range');return b
    def string(self,v):
        o,_=self.region(v,1); end=self.b.index(0,o,o+512);return self.data(v,end-o+1)[:-1]

class Owners:
    def __init__(self,b):
        self.entries={}; allspans=[]
        for r in rows(b):
            entry=A(r,'entry_va'); spans=[tuple(int(p,16) for p in q.split('-')) for q in r['inclusive_ranges'].split(';')]; self.entries[entry]=(spans,r['thunk']=='1');allspans.extend((a,z,entry) for a,z in spans)
        self.all=sorted(allspans); self.lows=[x[0] for x in self.all]; need(all(a[1]<b[0] for a,b in zip(self.all,self.all[1:])),'overlapping W17 owners')
    def owner(self,v,n=1):
        i=bisect.bisect_right(self.lows,v)-1
        if i>=0 and v<=self.all[i][1]:
            need(v+n<=self.all[i][1]+1,'W17 range cut');return self.all[i][2]
        need(i+1==len(self.all) or v+n<=self.lows[i+1],'W17 interior overlap');return None

# An exact IR matcher, not an interpreter. Unique-space variables bind only within
# ONE instruction. Repeated variable = identical node; distinct scratch variables
# must have disjoint storage. All op rows, inputs, outputs and widths are consumed.
def R(i):return ['register',i*4,4]
def C(n,w=4):return ['const',n,w]
def M(n):return ['ram',n,4]
RAM=['space','ram',0]
def U(key,w=4):return ('tmp',key,w)
def op(tag,out,*args):return [tag,out,list(args)]

def matches(actual,expected):
    tmp={}
    def walk(a,e):
        if type(e) is tuple:
            _,key,w=e
            if type(a) is not list or len(a)!=3 or a[0]!='unique' or type(a[1]) is not int or a[1]<0 or type(a[2]) is not int or a[2]!=w:return False
            if key in tmp:return tmp[key]==a
            if any(v[1]<a[1]+w and a[1]<v[1]+v[2] for v in tmp.values()):return False
            tmp[key]=a;return True
        if type(a) is not type(e):return False
        return len(a)==len(e) and all(walk(v,t) for v,t in zip(a,e)) if type(e) is list else a==e
    return walk(actual,expected)

@dataclass(frozen=True)
class Token:
    tag:str
    va:int
    reg:int=-1
    value:int=-1
    base:int=-1
    disp:int=0

# GP registers are encoded by x86 register number. 'value' is an encoded
# immediate or a register number, never a simulated register or memory value.
def form(va,b,mn,ops):
    def done(m,tag,graph,reg=-1,value=-1,base=-1,disp=0):
        need(mn==m and matches(ops,graph),'PE/closed typed graph mismatch at '+hex(va)); return Token(tag,va,reg,value,base,disp)
    z=b[0];w=len(b); esp=R(4); dec=op('INT_SUB',esp,esp,C(4));ret=op('STORE',None,RAM,esp,C(va+w));a=U('addr');v=U('value');t=U('callee')
    if 0xb8<=z<=0xbf and w==5:
        reg=z-0xb8;val=u(b[1:]);return done('MOV','lit',[op('COPY',R(reg),C(val))],reg,val)
    if z==0x68 and w==5 or z==0x6a and w==2 or 0x50<=z<=0x57 and w==1:
        isreg=w==1;val=z-0x50 if isreg else (s(b[1:])&0xffffffff if w==2 else u(b[1:]));return done('PUSH','push_reg' if isreg else 'push_val',[op('COPY',v,R(val) if isreg else C(val)),dec,op('STORE',None,RAM,esp,v)],value=val)
    if z==0xe8 and w==5:
        dest=va+w+s(b[1:]);return done('CALL','direct',[dec,ret,op('CALL',None,M(dest))],value=dest)
    if z==0xff and (w==6 and b[1]==0x15 or w==2 and 0xd0<=b[1]<=0xd7):
        isreg=w==2; val=b[1]-0xd0 if isreg else u(b[2:]);return done('CALL','call_reg' if isreg else 'iat',[op('COPY',t,R(val) if isreg else M(val)),dec,ret,op('CALLIND',None,t)],value=val)
    if z==0x74 and w==2:
        dest=va+w+s(b[1:]);return done('JZ','jz',[op('CBRANCH',None,M(dest),['register',518,1])],value=dest)
    if z==0x8d and w==3 and b[1]==0x0c and b[2] in (0x18,0x30,0x38):
        ix=(b[2]>>3)&7;return done('LEA','index_lea',[op('INT_MULT',v,R(ix),C(1)),op('INT_ADD',a,R(0),v),op('COPY',R(1),a)],reg=1,value=ix,base=0)
    if z in (0x89,0x8b,0x8d,0xc7) and w>=2:
        mod=b[1]>>6;reg=(b[1]>>3)&7;base=b[1]&7
        if z==0x8b and mod==3 and w==2:return done('MOV','copy',[op('COPY',R(reg),R(base))],reg,base)
        if mod in (0,1,2) and not(mod==0 and base==5):
            p=2; addr=R(base); pre=[]; d=0
            if base==4:
                need(w>=3 and b[2]==0x24,'unsupported indexed address');p+=1
            if mod:
                n=1 if mod==1 else 4;d=s(b[p:p+n]);p+=n;args=[C(d&0xffffffff),R(base)] if base==4 else [R(base),C(d&0xffffffff)];pre=[op('INT_ADD',a,*args)];addr=a
            if z==0x8b and p==w:return done('MOV','load',pre+[op('LOAD',v,RAM,addr),op('COPY',R(reg),v)],reg,base=base,disp=d)
            if z==0x8d and p==w:return done('LEA','lea',pre+[op('COPY',R(reg),addr)],reg,base=base,disp=d)
            if z==0x89 and p==w:return done('MOV','store',pre+[op('COPY',v,R(reg)),op('STORE',None,RAM,addr,v)],value=reg,base=base,disp=d)
            if z==0xc7 and reg==0 and p+4==w:return done('MOV','store_val',pre+[op('COPY',v,C(u(b[p:]))),op('STORE',None,RAM,addr,v)],value=u(b[p:]),base=base,disp=d)
    flag=lambda n:['register',n,1]
    def parity(dst):return [op('INT_AND',U('low'),dst,C(255)),op('POPCOUNT',U('cnt',1),U('low')),op('INT_AND',U('bit',1),U('cnt',1),C(1,1)),op('INT_EQUAL',flag(514),U('bit',1),C(0,1))]
    if z==0x33 and w==2 and b[1]>>6==3 and (b[1]>>3)&7==b[1]&7:
        reg=b[1]&7;r=R(reg);return done('XOR','selfxor',[op('COPY',flag(512),C(0,1)),op('COPY',flag(523),C(0,1)),op('INT_XOR',r,r,r),op('INT_SLESS',flag(519),r,C(0)),op('INT_EQUAL',flag(518),r,C(0))]+parity(r),reg)
    if b==bytes.fromhex('83cdff'):
        r=R(5);return done('OR','other_reg',[op('COPY',flag(512),C(0,1)),op('COPY',flag(523),C(0,1)),op('INT_OR',r,r,C(0xffffffff)),op('INT_SLESS',flag(519),r,C(0)),op('INT_EQUAL',flag(518),r,C(0))]+parity(r),reg=5)
    if z==0x3b and w==6 and b[1]==5:
        r=R(0);d=U('sub');val=u(b[2:]);return done('CMP','sentinel',[op('COPY',v,M(val)),op('INT_LESS',flag(512),r,v),op('INT_SBORROW',flag(523),r,v),op('INT_SUB',d,r,v),op('INT_SLESS',flag(519),d,C(0)),op('INT_EQUAL',flag(518),d,C(0))]+parity(d),value=val)
    raise Hold('outside closed instruction form at '+hex(va))

CTYPE=b'??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z'
CCOPY=b'??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z'

class Evidence:
    def __init__(self,repo):
        self.repo=repo; self.img=Image(pinned(repo,EXE)); self.owners=Owners(pinned(repo,W17)); self.members=list(rows(pinned(repo,W1+'members.tsv')))
        self.parents={A(x,'map_va'):x for x in rows(pinned(repo,W1+'registry-parents.tsv'))};self.disp=list(rows(pinned(repo,W1+'dispatch.tsv')))
        self.types={A(x,'type_va'):x for x in rows(pinned(repo,W1+'types.tsv'))};self.slots={(A(x,'type_va'),x['slot']):x for x in rows(pinned(repo,W1+'slots.tsv'))};self.protocols={(A(x,'target_va'),'protocol',A(x,'cell_va'),A(x,'type_va')) for x in rows(pinned(repo,W1+'protocols.tsv'))}
        pinned(repo,W20+'INDEX.json'); cfg=json.loads(pinned(repo,W6+'index.json'));need(cfg['sha256']==PINS[EXE] and cfg['language']=='x86:LE:32:default' and cfg['compiler']=='windows','IR image/ABI')
        self.crt={(A(r,'slot_va'),A(r,'root')) for r in rows(pinned(repo,W20+'checks/constructors.tsv'))};self.graphs={};self.straight=set()
        need(len(self.members)==len({(A(m,'map_va'),m['name']) for m in self.members}),'duplicate map key');need(all(int(p['observed_writer_count'])==len({A(m,'writer_va') for m in self.members if A(m,'map_va')==v}) for v,p in self.parents.items()),'unclosed writer set')
        need(all((fl&0xe0000000)==on for n,on in [(b'.text',0x60000000),(b'.rdata',0x40000000),(b'.data',0xc0000000)] for _,_,_,_,sname,fl in self.img.sections if sname==n),'section protection class')
        pinned(repo,W6+IR+'.widths'); regs={(int(x['offset'],16),int(x['bytes'])):x['name'] for x in rows(pinned(repo,W6+IR+'.registers.tsv'))}; need([regs[i*4,4] for i in range(8)]==['EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI'],'register map')
        want=set(); self.kplans={}; self.kernel_errors={}
        def whole(v):
            if v in self.owners.entries:
                for lo,hi in self.owners.entries[v][0]:want.update(range(lo,hi+1))
            else:want.add(v)
        for m in self.members:
            for k in ('writer_va','insert_target_va'):whole(A(m,k))
            for k in ('getter_va','setter_va','writer_call_va'):want.add(A(m,k))
        for parent in self.parents.values():
            whole(A(parent,'initializer_va'));whole(A(parent,'constructor_va'))
        for m in self.disp:
            if not m['map_va']:continue
            whole(A(m,'wrapper_va'));target=A(m,'target_va');whole(target)
            if m['tail_target_va']:want.update(range(target,target+12));whole(A(m,'tail_target_va'))
            for x in m['vptr_path'].split(' > ') if m['vptr_path'] else ():want.add(int(x,16))
        for v,_,_,_ in self.protocols:want.add(v)
        for v in sorted({A(m,'insert_target_va') for m in self.members}):
            try:
                # Unique bounded source-to-node constructor and nested copy call signatures,
                # not fixed code addresses, file offsets or a scan for any E8.
                arg=self.find_in(v,bytes.fromhex('8b5c2430')); gc=self.find_in(v,bytes.fromhex('8b4f0453518d6e04578bcd'))+11
                alloc=self.raw_direct(gc);ac=self.find_in(alloc,bytes.fromhex('8b5510528d460850'))+8;cp=self.raw_direct(ac)
                self.kplans[v]=(arg,gc,alloc,ac,cp);whole(alloc);whole(cp)
            except Hold as e:self.kernel_errors[v]=str(e)
        self.site={};self.incoming=defaultdict(set);sitebytes=pinned(repo,W20+'generated/sites.tsv'); stream=io.BytesIO(sitebytes); need(stream.readline().rstrip(b'\r\n')==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','W20 schema')
        for ln in stream:
            v=int(ln[:ln.index(b'\t')],16);target=ln.rsplit(b'\t',2)[1]
            if target and (target_va:=int(target,16)) in want:self.incoming[target_va].add(v)
            if v in want:
                _,n,q,o,m,k,t,r=ln.rstrip(b'\r\n').decode('ascii').split('\t'); need(v not in self.site,'duplicate W20 VA');self.site[v]=(int(n),int(q),int(o,16) if o else None,m,k,int(t,16) if t else None,r)
        del sitebytes, stream
        self.ir={}; compressed=pinned(repo,W6+IR);bands={x&~65535 for x in want}
        for x in rows(pinned(repo,W6+IR+'.tsv')):
            if A(x,'band_va') not in bands:continue
            start=int(x['file_offset']); b=gzip.decompress(compressed[start:start+int(x['compressed_bytes'])]);
            for line in b.splitlines():
                v=int(line[1:line.index(b',')]);
                if v in want:
                    obj=json.loads(line);need(v not in self.ir and obj[0]==v,'duplicate W6 VA');self.ir[v]=obj
        self.tokens={}
    def find_in(self,owner,needle):
        need(owner in self.owners.entries,'no W17 owner for structural corridor'); positions=[]
        for a,z in self.owners.entries[owner][0]:
            slab=self.img.data(a,z-a+1,b'.text');positions.extend(a+m.start() for m in re.finditer(re.escape(needle),slab))
        need(len(positions)==1,'missing or ambiguous materialization corridor');return positions[0]
    def raw_direct(self,v):
        b=self.img.data(v,5,b'.text');need(b[0]==0xe8,'not rel32');return v+5+s(b[1:])
    def listed(self,v,owner):
        need(v in self.site and v in self.ir,'not jointly listed: '+hex(v)); n,q,o,m,*_=self.site[v];w=self.ir[v]
        need(w[1]==n and w[2]==m and len(w[3])==q and 0<n<=15,'listing geometry mismatch');need(self.owners.owner(v,n)==o==owner,'wrong W17/W20 owner: '+hex(v));return self.img.data(v,n,b'.text')
    def token(self,v,owner):
        b=self.listed(v,owner)
        if v not in self.tokens:self.tokens[v]=form(v,b,self.ir[v][2],self.ir[v][3])
        t=self.tokens[v]
        if t.tag in ('direct','jz'):need(self.site[v][5]==t.value,'wrong W20 edge')
        return t
    def seq(self,start,last,owner):
        v=start; out=[]
        while v<=last:
            out.append(self.token(v,owner));v+=self.site[v][0]
        need(out and out[-1].va==last,'unlisted sequence boundary');return out
    def entry(self,v):
        need(v in self.owners.entries and not self.owners.entries[v][1], 'absent or thunk W17 entry');self.listed(v,v)
    def check_import(self,t,symbol):
        need(t.tag=='iat' and self.img.imports.get(t.value)==(b'MSVCP80.dll',symbol),'wrong named IAT slot')
    def cfg(self,owner):
        # Static predecessor relation, deliberately with both successors for
        # conditional edges. No predicates are evaluated. A call has only the
        # ordinary resume edge; this proves syntactic/ABI associations, not return.
        if owner in self.graphs:return self.graphs[owner]
        nodes=[]
        for a,z in self.owners.entries[owner][0]:
            v=a
            while v<=z:
                self.listed(v,owner);nodes.append(v);v+=self.site[v][0]
            need(v==z+1,'owner not tiled by W6 and W20')
        node_set=set(nodes);pred={v:self.incoming.get(v,set())-node_set for v in nodes};pred[owner].add(-1)
        for v in nodes:
            n,_,_,mn,kind,to,_=self.site[v];ops=self.ir[v][3]; tags=[op[0] for op in ops];raw=self.img.data(v,n,b'.text')
            if mn=='RET':
                need(kind=='ret' and tags[-1:] == ['RETURN'],'unexpected return graph');continue
            if mn=='CALL':
                t=self.token(v,owner);need(t.tag=='direct' and t.value in self.owners.entries or t.tag=='iat' and t.value in self.img.imports,'untyped intermediary call')
            elif mn.startswith('J'):
                direct=mn=='JMP';rel=raw[1:] if len(raw)==2 and (0x70<=raw[0]<=0x7f or raw[0]==0xeb) or len(raw)==5 and raw[0]==0xe9 else raw[2:] if len(raw)==6 and raw[0]==0x0f and 0x80<=raw[1]<=0x8f else None
                need(rel is not None and to==v+n+s(rel) and to in node_set and kind=='branch' and ops[-1][0]==('BRANCH' if direct else 'CBRANCH') and ops[-1][2][0]==M(to),'unclosed direct branch edge');pred[to].add(v)
                if direct:continue
            else:need(not any(x in ('RETURN','CALL','CALLIND','BRANCHIND') or x in ('BRANCH','CBRANCH') and ins[0][0]!='const' for x,_,ins in ops),'unclassified external transfer')
            need(v+n in node_set,'unlisted graph successor');pred[v+n].add(v)
        self.graphs[owner]=pred;return pred
    def straight_writer(self,owner):
        if owner in self.straight:return
        graph=self.cfg(owner);order=sorted(graph);need(order[0]==owner and all(graph[v]=={p} and p+self.site[p][0]==v for p,v in zip(order,order[1:])),'external/branch ingress inside writer');self.straight.add(owner)
    def reg_cut(self,owner,origin,use,reg):
        def overlaps(v):
            return any(isinstance(o,list) and o[0]=='register' and o[1]<4*reg+4 and o[1]+o[2]>4*reg for _,o,_ in self.ir[v][3])
        require_cut(self.cfg(owner),origin,use,overlaps)

def require_cut(pred,origin,use,clobbered):
    need(origin in pred and use in pred and origin!=use,'no closed register domain');seen=set();todo=list(pred[use])
    while todo:
        v=todo.pop()
        if v in seen:continue
        seen.add(v)
        if v==origin:continue
        need(v in pred and pred[v],'register source bypassed');need(not clobbered(v),'competing register definition on predecessor graph');todo.extend(pred[v])
    need(origin in seen,'register source absent on predecessor graph')

def one(items,why):
    xs=list(items);need(len(xs)==1,why);return xs[0]

def is_token(t,tag,reg=None,value=None,base=None,disp=None):
    return t.tag==tag and all(b is None or a==b for a,b in [(t.reg,reg),(t.value,value),(t.base,base),(t.disp,disp)])

def def_before(tokens,at,reg):
    return next((t for t in reversed(tokens) if t.va<at and t.reg==reg),None)

def literal_edge(tokens,site,lit,ctor):
    need(site.tag=='store' and site.base==4 and site.value in (3,5,6,7),'not an ABI-preserved register at record store')
    prev=def_before(tokens,site.va,site.value);need(prev is not None and prev.va<ctor,'missing or clobbered field source')
    if prev.tag=='copy':
        prev=def_before(tokens,prev.va,prev.value)
    need(prev==lit and prev.tag=='lit','field is not from exact role literal');return True

def materialization(e,insert,kind):
    need(insert in e.kplans,e.kernel_errors.get(insert,'no materialization plan')); arg,gc,alloc,ac,cp=e.kplans[insert];adj=kind=='pointer_with_adjustment'; field=0x20 if adj else 0x1c; nsize=0x38 if adj else 0x2c
    for owner in (insert,alloc,cp):e.entry(owner)
    # Compiler frame signature: 24-byte locals, four saves, record in argument 2.
    need(e.img.data(insert,15,b'.text')==bytes.fromhex('83ec185355568bf18b460c578b7e24'),'insert argument frame');need(is_token(e.token(arg,insert),'load',reg=3,base=4,disp=48),'insert source argument')
    need(arg<gc,'allocator call before record load'); src=e.seq(gc-11,gc,insert)
    expected=[('load',1,-1,7,4),('push_reg',-1,3,-1,0),('push_reg',-1,1,-1,0),('lea',5,-1,6,4),('push_reg',-1,7,-1,0),('copy',1,5,-1,0),('direct',-1,alloc,-1,0)]
    need([(x.tag,x.reg,x.value,x.base,x.disp) for x in src]==expected,'allocator argument roles')
    # Structural exclusion of another EBX definition between the record argument
    # load and allocator handoff, inside this insert's own W17 listing only.
    e.reg_cut(insert,arg,src[1].va,3)
    sz=e.find_in(alloc,b'\x6a'+bytes([nsize])+b'\xe8'); t=e.token(sz,alloc);need(is_token(t,'push_val',value=nsize) and e.token(sz+2,alloc).tag=='direct' and is_token(e.token(sz+7,alloc),'copy',reg=6,value=0),'node size/return register')
    a=e.seq(ac-8,ac,alloc);need([(x.tag,x.reg,x.value,x.base,x.disp) for x in a]==[('load',2,-1,5,16),('push_reg',-1,2,-1,0),('lea',0,-1,6,8),('push_reg',-1,0,-1,0),('direct',-1,cp,-1,0)],'node +8 and source argument positions')
    start=e.find_in(cp,bytes.fromhex('8b7c2424578bceff15')); t=e.seq(start,start+7,cp);need(is_token(t[0],'load',reg=7,base=4,disp=36) and is_token(t[1],'push_reg',value=7) and is_token(t[2],'copy',reg=1,value=6),'copy key source');e.check_import(t[3],CCOPY); dest=e.find_in(cp,bytes.fromhex('8b74242089742420'));need(is_token(e.token(dest,cp),'load',reg=6,base=4,disp=32) and dest<start,'copy destination')
    first=start+13
    e.reg_cut(alloc,sz+7,ac-4,6);e.reg_cut(cp,dest,first,6);e.reg_cut(cp,start,first,7)
    if not adj:
        ts=e.seq(first,first+9,cp); exp=[('load',0,-1,7,field),('store',-1,0,6,field),('load',1,-1,7,field+4),('store',-1,1,6,field+4)]
    else:
        ts=e.seq(first,first+26,cp); exp=[('load',2,-1,7,field),('lea',0,-1,7,field),('lea',1,-1,6,field),('store',-1,2,1,0),('load',2,-1,0,4),('store',-1,2,1,4),('load',2,-1,0,8),('store',-1,2,1,8),('load',0,-1,0,12),('store',-1,0,1,12)]
    need([(x.tag,x.reg,x.value,x.base,x.disp) for x in ts]==exp,'source/destination field copy graph');return (field,arg,gc,alloc,ac,cp,first)


def previous(e,v,owner):
    return one((p for p in range(v-15,v) if p in e.site and e.site[p][2]==owner and p+e.site[p][0]==v),'ambiguous predecessor boundary')

def route(e,d):
    typeva=A(d,'type_va');opname=d['operation'];need(opname in ('get','set'),'unknown operation');slot='tp_'+opname+'attro'; table=e.types[typeva]; srow=e.slots[typeva,slot];wrap=A(d,'wrapper_va');cell=A(d,'slot_cell_va');dest=A(d,'target_va');transfer=A(d,'first_transfer_va');off=0x48 if opname=='get' else 0x4c
    need(d['type']==table['type']==srow['type'] and table['focus']=='1','wrong W1 type');need(u(e.img.data(typeva+12,4,b'.data'))==A(table,'name_va') and e.img.string(A(table,'name_va'))==table['type'].encode('ascii'),'wrong type name')
    need(cell==typeva+off==A(srow,'cell_va') and A(srow,'offset')==off and e.img.region(cell,4,b'.data')[0]==A(srow,'cell_file_offset'),'wrong type slot geometry');need(u(e.img.data(cell,4,b'.data'))==wrap==A(table,slot)==A(srow,'target_va'),'wrong occupied type slot'); e.entry(wrap)
    if d['route']=='direct':
        need(is_token(e.token(transfer,wrap),'direct',value=dest),'wrong direct wrapper transfer')
    else:
        need(d['route']=='vtable','unresolved wrapper'); vt=A(d,'vtable_va');vtoff=A(d,'vtable_slot_offset');vtcell=A(d,'vtable_cell_va');need(vtoff%4==0 and vtcell==vt+vtoff and u(e.img.data(vtcell,4,b'.rdata'))==dest,'wrong vtable cell')
        path=[int(v,16) for v in d['vptr_path'].split(' > ')];need(len(path)>=2 and len(path)%2==0,'not a closed static constructor path'); owner=e.owners.owner(path[0]);need(owner is not None,'no known vptr writer scope')
        if d['vptr_witness_kind']=='typed_site_path':need(is_token(e.token(path[0],owner),'push_val',value=typeva),'no literal typed site')
        elif d['vptr_witness_kind']=='tp_new_path':
            need(owner==path[0]==A(table,'tp_new')==u(e.img.data(typeva+0x9c,4,b'.data')),'wrong tp_new anchor');e.entry(owner)
        else:raise Hold('untyped constructor path')
        for j in range(1,len(path)-1,2):
            need(path[j]>=path[j-1] and is_token(e.token(path[j],owner),'direct',value=path[j+1]),'constructor call edge');owner=path[j+1];e.entry(owner)
        vst=e.token(path[-1],owner);need(path[-1]>=path[-2] and is_token(vst,'store_val',value=vt,disp=0) and vst.base in (3,6,7),'missing literal vptr store')
        # A read of a literal slot offset must feed this precise indirect call, not
        # just coexist in the wrapper. No live object or vptr value is inferred.
        need(is_token(e.token(transfer,wrap),'call_reg',value=0),'wrong wrapper selector register'); candidates=[]
        for v in range(max(wrap,transfer-20),transfer):
            if v not in e.site:continue
            raw=e.listed(v,wrap)
            if len(raw)==3 and raw[0]==0x8b and raw[1] in (0x40,0x46) and raw[2]==vtoff:candidates.append(v)
        ptr=one(candidates,'ambiguous virtual selector'); sel=e.token(ptr,wrap);need(is_token(sel,'load',reg=0,disp=vtoff) and sel.base in (0,6),'wrong slot operand')
        pre=[]
        for v in range(wrap,ptr):
            if v not in e.ir:continue
            writes=any(isinstance(o,list) and o[0]=='register' and o[1]<sel.base*4+4 and o[1]+o[2]>sel.base*4 for _,o,_ in e.ir[v][3]);
            if writes:pre.append(v)
        need(pre,'no wrapper vptr load');load=e.token(pre[-1],wrap);need(load.tag=='load' and load.reg==sel.base and load.base==1 and load.disp in (0,-4),'no wrapper vptr definition')
        for v in range(ptr+e.site[ptr][0],transfer):
            if v in e.ir:
                need(not any(isinstance(o,list) and o[0]=='register' and o[1]<4 for _,o,_ in e.ir[v][3]) and not any(tag in ('CALL','CALLIND','BRANCH','BRANCHIND','CBRANCH','RETURN') for tag,_,_ in e.ir[v][3]),'selector clobber/transfer')
    if d['tail_target_va']:
        # The tail corridor is independently listed but has no W17 owner in
        # this data. Do not silently supply one merely because it looks small.
        raise Hold('ownerless intermediate selector tail')
    e.entry(dest);return dest


def consumer(e,d):
    dest=route(e,d); mp=A(d,'map_va');mapload=A(d,'map_load_va');lookup=A(d,'lookup_call_va');cmp=A(d,'sentinel_cmp_va');field=A(d,'node_field_load_va');call=A(d,'indirect_call_va')
    start=mapload
    for _ in range(5):start=previous(e,start,dest)
    t=e.seq(start,cmp,dest);e.check_import(t[0],CTYPE);k1,p1,k2,p2,receiver=t[1:6]
    need(k1.tag==k2.tag=='lea' and k1.base==k2.base==4 and is_token(p1,'push_reg',value=k1.reg) and is_token(p2,'push_reg',value=k2.reg) and receiver.va==mapload and is_token(receiver,'lit',reg=1,value=mp),'lookup arguments/map')
    need(t[6].tag in ('store','store_val') and t[6].base==4 and t[7].va==lookup and t[7].tag=='direct','wrong lookup call');need(t[7].value in e.owners.entries,'unlisted lookup target'); after=t[8:];
    if after and after[0].tag=='other_reg':after=after[1:]
    need(len(after)==5 and is_token(after[0],'lea',reg=1,base=4,disp=k1.disp) and after[1].tag in ('store','store_val') and after[1].base==4,'lookup temporary corridor');e.check_import(after[2],b'??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ');need(is_token(after[3],'load',reg=0,base=4,disp=k2.disp-4) and is_token(after[4],'sentinel',value=mp+8),'result/sentinel map mismatch')
    tokens=e.seq(cmp,call,dest); branch=one((x for x in tokens if x.tag=='jz'),'missing/ambiguous sentinel guard');need(cmp<branch.va<field and branch.value>call,'wrong selector guard'); node=one((x for x in tokens if x.va==field),'missing field load');need(node.tag=='load' and node.base==0 and node.disp==A(d,'node_field_offset'),'wrong node field')
    selector_edge(tokens,node,call);need(all(x.tag in ('copy','jz','load') and (x.reg!=0 or x.va==field) for x in tokens[1:] if x.va<field),'clobbered result pointer');need(not any(e.incoming.get(v) for v in range(start+1,call+1)),'interior ingress into selector corridor')
    pushes=[x for x in tokens if x.tag=='push_reg']; need(len(pushes)==(d['operation']=='set'),'selector arity shape')
    if pushes:
        source=def_before(tokens,pushes[0].va,pushes[0].value);need(source and source.tag=='load' and source.base==4,'setter push not from argument load')
    need(all(x.tag in ('sentinel','jz','load','copy','push_reg','index_lea','call_reg') for x in tokens),'unclosed selector corridor');return (node.disp,dest,start,lookup,cmp,field,call,A(d,'slot_cell_va'),A(d,'wrapper_va'))

def selector_edge(tokens,node,call):
    need(tokens[-1].va==call and [x for x in tokens if x.tag=='call_reg']==[tokens[-1]] and tokens[-1].value==node.reg and def_before(tokens,call,node.reg)==node,'wrong indirection source')

def caller_chain(receiver,to_constructor,to_writer,mp,constructor,writer):
    need(is_token(receiver,'lit',reg=1,value=mp) and is_token(to_constructor,'direct',value=constructor) and is_token(to_writer,'direct',value=writer),'initializer / map ctor / writer chain')

def key_bytes(raw,name):
    need(name and '\0' not in name and raw==name.encode('ascii')+b'\0','key spelling mismatch')


def registration(e,m,parent,layout):
    W=A(m,'writer_va');Wcall=A(m,'writer_call_va');P=A(m,'map_va');N=A(m,'name_va'); key=A(m,'key_push_va');ctor=A(m,'key_ctor_call_va');mica=A(m,'map_load_va');ic=A(m,'insert_call_va');ins=A(m,'insert_target_va');init=A(parent,'initializer_va');holder=A(parent,'constructor_va');crt=A(parent,'crt_cell_va')
    need(P==A(parent,'map_va') and m['map_anchor']==parent['map_anchor'],'wrong map ledger');e.img.region(P,4,b'.data',raw=False); need((crt,init) in e.crt and u(e.img.data(crt,4,b'.rdata'))==init and crt%4==0,'W20/PE CRT initializer cell');e.straight_writer(W)
    for v in (W,init,holder,ins):e.entry(v)
    caller_chain(e.token(init,init),e.token(init+e.site[init][0],init),e.token(Wcall,holder),P,holder,W)
    key_bytes(e.img.data(N,len(m['name'])+1,b'.rdata'),m['name'])
    gl,sl,gs,ss=[A(m,k) for k in ('getter_literal_va','setter_literal_va','getter_pair_store_va','setter_pair_store_va')];adj=m['pair_kind']=='pointer_with_adjustment';need(adj or m['pair_kind']=='plain_pointer','unknown registration layout');lo=min(key,gl,sl,A(m,'set_adjustment_source_va') if adj else key)
    seq=e.seq(lo,ic,W); byva={x.va:x for x in seq};required=[key,ctor,mica,ic,gl,sl,gs,ss];need(len(set(required))==len(required) and all(v in byva for v in required),'distinct listed record sites');G,S,GS,SS=[byva[v] for v in (gl,sl,gs,ss)];
    need(G.tag==S.tag=='lit' and G.value==A(m,'getter_va') and S.value==A(m,'setter_va') and G.reg!=S.reg,'literal PE operand vs W1 role'); need(max(gl,sl,key)<ctor<gs<ss<mica<ic,'role/call ordering');need(is_token(byva[key],'push_val',value=N) and is_token(byva[mica],'lit',reg=1,value=P) and is_token(byva[ic],'direct',value=ins),'key, receiver or insert target');e.check_import(byva[ctor],CTYPE)
    need([x.va for x in seq if x.tag in ('iat','direct','call_reg')]==[ctor,ic],'unrecognized call in record'); pushes=[x for x in seq if x.tag.startswith('push')];need(len(pushes)==3 and pushes[0].va==key and pushes[1].tag==pushes[2].tag=='push_reg' and ss<pushes[1].va<pushes[2].va<mica,'wrong record call arguments')
    obj=def_before(seq,pushes[1].va,pushes[1].value);res=def_before(seq,pushes[2].va,pushes[2].value);kobj=def_before(seq,ctor,1)
    need(all(x is not None and is_token(x,'lea',base=4) for x in (obj,res,kobj)) and key<kobj.va<ctor and ss<obj.va<pushes[1].va and ss<res.va<pushes[2].va and kobj.disp==obj.disp+4,'record pointer and typed key ctor object');need(res.disp+4<=obj.disp+4*(res.va>pushes[1].va),'result overlaps record start')
    need(def_before(seq,ic,1)==byva[mica],'map register clobber');need(GS.tag==SS.tag=='store' and GS.value!=SS.value and GS.base==SS.base==4 and GS.disp==obj.disp+layout[0] and SS.disp==GS.disp+(8 if adj else 4),'record field geometry');literal_edge(seq,GS,G,ctor);literal_edge(seq,SS,S,ctor)
    record_offsets=[GS.disp,SS.disp] if not adj else [GS.disp,GS.disp+4,SS.disp,SS.disp+4]; records=[]
    for x in seq:
        if x.va<=ctor or x.tag not in ('store','store_val'):continue
        need(x.base==4,'unknown alias after key ctor')
        if x.disp in record_offsets:
            need(x.tag=='store' and x.va<obj.va and x.va<pushes[1].va,'record overwrite or shifted slot'); records.append(x)
        else:need(x.disp>=max(record_offsets)+12,'store may alias key/record')
    need([x.disp for x in records]==record_offsets,'incomplete or conflicting record');need(set(x.tag for x in seq)<={'lit','copy','load','lea','push_reg','push_val','iat','direct','selfxor','store','store_val'},'unexpected record operation');need(all(x.reg!=4 for x in seq),'stack pointer redefinition')
    if adj:
        a,b=(A(m,k) for k in ('get_adjustment_source_va','set_adjustment_source_va'));ga=e.token(a,W);sa=e.token(b,W);gb,sb=records[1],records[3];need(ga.tag==sa.tag=='selfxor' and ga.reg==gb.value and a<gb.va and b<ctor and m['get_this_adjustment']==m['set_this_adjustment']=='0','nominal adjustment witnesses');need(ga.reg in (3,5,6,7),'adjustment source is caller-saved');
        # Check an actual typed defining site, including across adjacent registrar
        # windows. A zero receiver bias is NOT interpreted from this structure.
        need(not any(isinstance(o,list) and o[0]=='register' and o[1]<ga.reg*4+4 and o[1]+o[2]>ga.reg*4 for v in range(a+e.site[a][0],gb.va) if v in e.ir and e.owners.owner(v)==W for _,o,_ in e.ir[v][3]),'clobbered getter adjustment')
        orig=def_before(seq,sb.va,sb.value);need(orig is not None,'missing setter adjustment source')
        if orig.tag=='copy':link=def_before(seq,orig.va,orig.value);need(orig.va<ctor and orig.reg in (3,5,6,7),'volatile setter adjustment')
        elif orig.tag=='load':
            need(ctor<orig.va and orig.base==4,'unknown setter adjustment reload');spill=one((x for x in seq if x.tag=='store' and x.base==4 and x.disp==orig.disp and x.va<key),'ambiguous/missing adjustment spill');need(spill.disp+4<=obj.disp,'adjustment spill aliases record');link=def_before(seq,spill.va,spill.value)
        else:raise Hold('computed setter adjustment')
        need(link==sa,'wrong setter adjustment witness')
    else:need(not any(m[k] for k in ('get_adjustment_source_va','set_adjustment_source_va','get_this_adjustment','set_this_adjustment')),'plain pointer with adjustment evidence')
    helper=0
    if m['registry_class']=='no_duplicate_name_witness':need(m['name'] in ('__members__','__methods__') and not m['name_helper_call_va'],'unknown uncorroborated name')
    else:
        h=A(m,'name_helper_call_va');t=e.seq(h-10,h,W);need(ic<h and len(t)==3 and is_token(t[0],'push_val',value=N) and is_token(t[1],'lit',reg=1,value=A(parent,'name_registry_va')) and A(parent,'name_registry_va')==P+40 and t[2].tag=='direct' and t[2].value in e.owners.entries and m['registry_class'] in ('attribute_registry','method_registry'),'name-list witness mismatch');helper=t[2].value
    return (crt,init,holder,Wcall,key,ctor,GS.va,SS.va,obj.va,mica,ic,ins,helper)


ANCHOR_HEADER='entry\trole\twitness\towner'
PROPOSED_HEADER='entry\tend_exclusive\trole\twitness\towner'
SOURCE_HEADER=ANCHOR_HEADER+'\tmap_anchor\tkey\tmap_va\tname_va\tpair_kind\tgetter_literal\tsetter_literal\tget_adjustment_source\tset_adjustment_source\tname_list_call\tliteral_bytes\tfield_store_bytes\tcrt_cell\tinitializer\tmap_constructor\twriter_call\tname_push\tkey_ctor\tgetter_store\tsetter_store\trecord_lea\tmap_literal\tinsert_call\tinsert_target\tname_list_target\trecord_first_callback_offset\tinsert_arg\tallocator_call\tallocator_owner\tcopy_call\tcopy_owner\tfirst_field_copy\tnode_field_offset\tselector_owner\tlookup_key_ctor\tlookup_call\tsentinel\tnode_load\tselector_call\ttype_slot\tpython_wrapper'

def ordering(a):return (a[0],a[2],a[3],a[1])
def anchor_line(a):return '\t'.join((hex(a[0]),a[1],hex(a[2]),hex(a[3])))

def collect(e):
    consumers=defaultdict(list); failures={};layouts={};mats={}; pairs=[];checks=Counter();rejected=[]
    for d in e.disp:
        if not d['map_va']:continue
        key=A(d,'map_va'),d['operation']; label=d['type']+'/'+d['operation']
        try: consumers[key].append(consumer(e,d));checks['typed_selectors']+=1
        except Hold as x:failures[label]=str(x)
    for m in e.members:
        ik=A(m,'insert_target_va'),m['pair_kind']
        if ik not in mats and ik not in layouts:
            try:layouts[ik]=materialization(e,*ik)
            except Hold as x:mats[ik]=str(x)
    helpers=defaultdict(set)
    for m in e.members:
        ik=A(m,'insert_target_va'),m['pair_kind']; P=A(m,'map_va');r=None;p=e.parents.get(P);why='';layout=layouts.get(ik)
        try:
            need(p is not None,'absent parent registry record');need(layout is not None,mats.get(ik,'missing layout')); r=registration(e,m,p,layout);checks['registration_pairs']+=1
            if r[-1]:helpers[m['registry_class']].add(r[-1])
        except Hold as x:why=str(x)
        pairs.append((m,layout,r,why))
    if helpers:need(all(len(v)==1 for v in helpers.values()) and len({next(iter(v)) for v in helpers.values()})==len(helpers),'ambiguous second-name recipients')
    anchors={}; candidates=set();byrole=Counter()
    for m,layout,r,why in pairs:
        P=A(m,'map_va');W=A(m,'writer_va'); adj=m['pair_kind']=='pointer_with_adjustment'
        for role,operation in [('getter','get'),('setter','set')]:
            entry=A(m,role+'_va');w=A(m,role+'_literal_va');a=entry,role,w,W
            if entry not in e.site or e.site[entry][2] is not None:
                checks['not_W20_ownerless']+=1;continue
            candidates.add(entry);byrole[role]+=1
            try:
                e.listed(entry,None);need(not why,why);field=layout[0]+8+((8 if adj else 4) if role=='setter' else 0)
                options=consumers[P,operation];need(options,'no independently closed '+operation+' selector for map');need(all(c[0]==field for c in options),'selector does not agree with copied record field');c=min(options,key=lambda z:(z[7],z[5],z[6]));need(a not in anchors,'duplicate anchor')
                extra=[hex(A(m,k)) if m[k] else '' for k in ('getter_literal_va','setter_literal_va','get_adjustment_source_va','set_adjustment_source_va','name_helper_call_va')];extra.extend((e.listed(w,W).hex(),e.listed(A(m,role+'_pair_store_va'),W).hex()))
                anchors[a]=(m['map_anchor'],m['name'],hex(P),hex(A(m,'name_va')),m['pair_kind'],*extra,*(hex(v) if v else '' for v in (*r,*layout,*c)))
            except Hold as x:rejected.append((a,m['map_anchor'],m['name'],str(x)))
    summary={'candidate_entries':len(candidates),'candidate_rows':dict(sorted(byrole.items())),'materialization_kernels':len(layouts),'materialization_holds':{hex(k[0]):v for k,v in mats.items()},'typed_selector_holds':failures,**checks,'anchors':len(anchors),'entries':len({a[0] for a in anchors}),'anchors_by_role':dict(Counter(x[1] for x in anchors)),'held_rows':len(rejected),'holds':dict(Counter(x[-1] for x in rejected)),'name_list_recipients':{k:hex(next(iter(v))) for k,v in helpers.items()}}
    summary.update({'status':'STATIC_PROPERTY_WITNESSES_ONLY','authorization':'none','straight_writers':len(e.straight),'unresolved_W1_dispatch_rows':sum(not x['map_va'] for x in e.disp)})
    return anchors,rejected,summary

def parsed_va(s):
    need(re.fullmatch(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})',s),'noncanonical or oversized VA');return int(s,16)

def check_proposed(raw,anchors,protocol,qualify=None):
    need(raw.endswith(b'\n') and b'\r' not in raw and b'\0' not in raw,'proposal must use LF, no NUL');lines=raw.decode('utf-8').split('\n'); need(lines[0]==PROPOSED_HEADER,'proposal header'); counts=Counter();prev=None
    for line in lines[1:-1]:
        cols=line.split('\t');need(len(cols)==5,'proposal width');a,b,role,w,o=cols;v,z,lit,owner=map(parsed_va,(a,b,w,o));need(v<z and (prev is None or v>=prev),'unordered, duplicate, invalid or overlapping proposed interval');prev=z;row=v,role,lit,owner
        if role=='protocol':need(row in protocol,'unlisted W1 protocol source')
        else:need(role in ('getter','setter') and row in anchors,'unproven property anchor or wrong source field')
        if qualify:qualify(v,z)
        counts[role]+=1
    return {'status':'PASS_PROPERTY_ANCHOR_SUBSET_ONLY','property_rows':counts['getter']+counts['setter'],'protocol_W1_rows_delegated':counts['protocol'],'extent_or_permission_grant':False}

def controls():
    refused=[]
    def reject(label,f):
        try:f()
        except Hold:refused.append(label);return
        raise RuntimeError('control accepted: '+label)
    def verdict(ok):need(ok,'synthetic mismatch')
    # Original abstract fixture values. These are equality/shape controls only.
    p=0x101; n=0x858; imm=bytes([0xbb])+n.to_bytes(4,'little');base=[op('COPY',R(3),C(n))];form(p,imm,'MOV',base)
    reject('different PE immediate',lambda:form(p,imm,'MOV',[op('COPY',R(3),C(n+1))]))
    reject('literal in register space',lambda:form(p,imm,'MOV',[op('COPY',R(3),M(n))]))
    reject('three-byte source',lambda:form(p,imm,'MOV',[op('COPY',R(3),C(n,3))]))
    reject('extra side effect',lambda:form(p,imm,'MOV',base+[op('COPY',R(0),C(n))]))
    reject('computed literal',lambda:form(p,imm,'MOV',[op('INT_ADD',R(3),C(n-1),C(1))]))
    reject('boolean matches integer',lambda:verdict(matches([False],[0])))
    b=bytes.fromhex('895c2424');ua=['unique',128,4];uv=['unique',160,4];g=[op('INT_ADD',ua,C(36),R(4)),op('COPY',uv,R(3)),op('STORE',None,RAM,ua,uv)];form(p,b,'MOV',g)
    reject('literal as destination instead of field value',lambda:form(p,b,'MOV',g[:2]+[op('STORE',None,RAM,uv,ua)]))
    reject('temporary collision',lambda:form(p,b,'MOV',[g[0],op('COPY',ua,R(3)),op('STORE',None,RAM,ua,ua)]))
    reject('wrong stack field displacement',lambda:form(p,b,'MOV',[op('INT_ADD',ua,C(40),R(4)),*g[1:]]))
    G=Token('lit',10,reg=0,value=0x900); S=Token('lit',15,reg=2,value=0x930); c=Token('copy',20,reg=3,value=0); k=Token('iat',28,value=0x700); t=Token('store',36,value=3,base=4,disp=52);seq=[G,S,c,k,t];literal_edge(seq,t,G,28)
    reject('getter and setter crossed',lambda:literal_edge(seq,t,S,28));reject('post-ctor clobber',lambda:literal_edge(seq[:-1]+[Token('copy',34,reg=3,value=2),t],t,G,28));reject('cross-call volatile register',lambda:literal_edge(seq,Token('store',36,value=0,base=4,disp=52),G,28));reject('computed setter selector',lambda:literal_edge([G,S,Token('index_lea',20,reg=3,value=0),k,t],t,G,28))
    cut={1:{-1},2:{1},3:{1},4:{2,3}};require_cut(cut,1,4,set().__contains__)
    reject('branched source bypass',lambda:require_cut({**cut,3:{1,-1}},1,4,set().__contains__))
    reject('one-path register clobber',lambda:require_cut(cut,1,4,{3}.__contains__))
    node=Token('load',30,reg=2,base=0,disp=24);call=Token('call_reg',38,value=2);selector_edge([node,call],node,38)
    reject('selector register substituted',lambda:selector_edge([node,Token('call_reg',38,value=1)],node,38))
    reject('selector clobbered by intervening load',lambda:selector_edge([node,Token('load',33,reg=2,base=0,disp=28),call],node,38))
    reject('second indirect call in corridor',lambda:selector_edge([node,Token('call_reg',34,value=2),call],node,38))
    receiver=Token('lit',1,reg=1,value=256);ic=Token('direct',6,value=80);wc=Token('direct',90,value=112);caller_chain(receiver,ic,wc,256,80,112)
    reject('adjacent map receiver',lambda:caller_chain(receiver,ic,wc,260,80,112));reject('neighboring writer callback',lambda:caller_chain(receiver,ic,wc,256,80,116));reject('indirect call mistaken for writer reference',lambda:caller_chain(receiver,ic,Token('iat',90,value=112),256,80,112))
    key_bytes(b'widget\0','widget');reject('prefix-only key spelling',lambda:key_bytes(b'widgets\0','widget'));reject('unterminated key',lambda:key_bytes(b'widget','widget'));reject('embedded NUL alias',lambda:key_bytes(b'widget\0x\0','widget\0x'))
    anchor={(0x900,'getter',0x110,0x100)}; proto={(0xa00,'protocol',0x220,0x200)};line='0x900\t0x910\tgetter\t0x110\t0x100';pl='0xa00\t0xa04\tprotocol\t0x220\t0x200'
    def proposed(*lines):return check_proposed((PROPOSED_HEADER+'\n'+''.join(x+'\n' for x in lines)).encode(),anchor,proto)
    proposed(line,pl);proposed()
    for label,ls in [('wrong role',[line.replace('getter','setter')]),('duplicate entry',[line,line]),('reordered source',[pl,line]),('wrong witness',[line.replace('0x110','0x111')]),('wrong owner',[line.replace('0x100','0x101')]),('unknown field alias',[line.replace('getter','method')]),('borrowed protocol',[line.replace('getter','protocol')]),('zero extent',[line.replace('0x910','0x900')]),('interior overlap',[line.replace('0x910','0xa02'),pl]),('alternate spelling',[line.replace('0x110','0x0110')])]:reject(label,lambda:proposed(*ls))
    return refused

def write_lf(file,header,lines):
    body=(header+'\n'+''.join(x+'\n' for x in lines)).encode('utf-8');file.write_bytes(body);return hashlib.sha256(body).hexdigest()

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--repo',type=Path,default=Path.cwd());p.add_argument('--emit',action='store_true',help='write anchors.tsv, sources.tsv and holds.tsv beside this verifier');p.add_argument('--check',action='store_true',help='also compare recomputation against published anchors.tsv');p.add_argument('--controls',action='store_true');p.add_argument('--controls-only',action='store_true');p.add_argument('--proposed',type=Path);p.add_argument('--proposal-sha256');args=p.parse_args()
    need(not(args.emit and args.check),'cannot check and overwrite in the same run')
    if args.controls_only:
        need(not(args.proposed or args.emit or args.check or args.proposal_sha256),'controls-only is not an evidence check');print(json.dumps({'synthetic_refusals':controls()},sort_keys=True));return
    need(args.proposed or args.proposal_sha256 is None,'no proposal to pin');e=Evidence(args.repo);anchors,rejected,summary=collect(e)
    if args.controls:summary['synthetic_refusals']=controls()
    if args.proposed:
        proposal=args.proposed.read_bytes();sha=hashlib.sha256(proposal).hexdigest();need(args.proposal_sha256 is None or args.proposal_sha256==sha,'proposal seal mismatch')
        def vacant(v,z):
            first=e.listed(v,None);need(z-v>=len(first),'truncated first listed instruction');e.img.region(v,z-v,b'.text');need(e.owners.owner(v,z-v) is None,'proposed W17 owner overlap')
        summary['proposed_sha256']=sha;summary['proposed']=check_proposed(proposal,anchors,e.protocols,vacant)
    if args.emit:
        out=Path(__file__).resolve().parent;order=sorted(anchors,key=ordering);summary['anchors_sha256']=write_lf(out/'anchors.tsv',ANCHOR_HEADER,(anchor_line(a) for a in order));summary['sources_sha256']=write_lf(out/'sources.tsv',SOURCE_HEADER,(anchor_line(a)+'\t'+'\t'.join(anchors[a]) for a in order));summary['holds_sha256']=write_lf(out/'holds.tsv',ANCHOR_HEADER+'\tmap_anchor\tname\treason',(anchor_line(a)+'\t'+'\t'.join((mp,n,r)) for a,mp,n,r in sorted(rejected,key=lambda rr:ordering(rr[0]))))
    if args.check:
        order=sorted(anchors,key=ordering); expected=(ANCHOR_HEADER+'\n'+''.join(anchor_line(a)+'\n' for a in order)).encode('ascii')
        need((Path(__file__).resolve().parent/'anchors.tsv').read_bytes()==expected,'published anchor table differs from independent recomputation');summary['checked_anchors_sha256']=hashlib.sha256(expected).hexdigest()
    print(json.dumps(summary,sort_keys=True))

if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,UnicodeError,OSError,struct.error) as error:
        print('REFUSED: '+str(error),file=sys.stderr);sys.exit(1)
