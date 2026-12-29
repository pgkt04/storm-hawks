"""Read-only static W18 operator-new site review. No recovered code is imported or run."""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import io
import json
from dataclasses import dataclass
from pathlib import Path
import re
import struct
import sys

W6 = 'runs/sho-init-913311e/export/indexed/'
W13 = 'runs/sho-methods-913311e/approved/export/'
W16 = 'runs/sho-machine-ops-913311e/'
PRIOR = 'runs/sho-libraries-913311e/output/HeapReview/evidence.json'
EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
LS = 'sho.text.jsonl.gz'
PIN = {EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
       PRIOR: '8c41f876ca55641ae609ad5bfd7c4ff32a58210874103e20dddfee46ce233b43',
       W13+'functions.tsv': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
       W16+'INDEX.json': '55d084c52340d9687bc8769161ab65a27972d835e10198adadbc895cae3906df',
       W16+'generated/sites.tsv': 'f0840ae302d126474ba7eb7bd94a0fe62f6f366d20f27198be79ff33eadf758a',
       W16+'checks/constructors.tsv': 'd87480441c9e6997c6bd29e8609c23e45c63f240ef2e89e4afad97c47c22d704',
       W16+'checks/startup.json': 'c4353d3b3d26cb825224e089fe09922aec5bbab0d784633b34c74dc7f1fac0dc'}
IPIN = {'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
        LS: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        LS+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
        LS+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
        LS+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'}
for path in (W6, W13+'indexed/'):
    PIN.update({path+k:v for k,v in IPIN.items()})
SCALAR, ARRAY, SLOT = 0x694fd8, 0x694b89, 0x8a4690
FAMILIES = {SCALAR:'allocate_new', ARRAY:'allocate_array'}
HEAD = 'pc owner resume target slot service'.split()
SPACE = ['space','ram',0]

def reg(n): return ['register', n*4, 4]
def con(n, width=4): return ['const', n, width]
def uni(n, width=4): return ['unique', n, width]
def ram(n): return ['ram',n,4]
def op(name, output, *inputs): return [name,output,list(inputs)]
def u32(b): return int.from_bytes(b, 'little')
def signed(b): return int.from_bytes(b, 'little', signed=True)
def ptr(n): return (n & 0xffffffff).to_bytes(4, 'little')
def sha(b): return hashlib.sha256(b).hexdigest()
def num(v): return int(v,16)

class Refusal(ValueError): pass

def need(ok, why):
    if not ok: raise Refusal(why)

def tab(b):
    return csv.DictReader(io.StringIO(b.decode('ascii'),newline=''),delimiter='\t',quoting=csv.QUOTE_NONE)

def bound(repo,path):
    b=(repo/path).read_bytes();need(sha(b)==PIN[path],'provenance mismatch: '+path);return b


def bound_lines(repo,path):
    h=hashlib.sha256()
    with (repo/path).open('rb') as f:
        for line in f:
            h.update(line);yield line
    need(h.hexdigest()==PIN[path],'provenance mismatch: '+path)


def check_inputs(repo):
    # The W6 artifacts corroborate W13's listing bytes; none of those W6
    # streams are reopened as an unverified data source. The rest of the files
    # are hashed on the exact buffer (or complete stream) the reader consumes.
    for path in [W6+name for name in IPIN]+[W13+'indexed/'+LS+'.registers.tsv']:
        with (repo/path).open('rb') as f:
            need(hashlib.file_digest(f,'sha256').hexdigest() == PIN[path],'provenance mismatch: '+path)
    ix=json.loads(bound(repo,W16+'INDEX.json'))
    need(ix['input_sha256']==PIN[EXE] and ix['export']==W13.rstrip('/') and
         ix['integrity']['generated/sites.tsv']==PIN[W16+'generated/sites.tsv'] and
         ix['integrity']['checks/startup.json']==PIN[W16+'checks/startup.json'],'W16 INDEX joins')

class PE:
    def __init__(self,b):
        self.b=b
        def field(fmt,p): return struct.unpack_from('<'+fmt,b,p)[0]
        nt=field('I',60); opt=nt+24
        need(b[:2]==b'MZ' and b[nt:nt+4]==b'PE\0\0' and field('H',nt+4)==0x14c and field('H',opt)==267,'not x86 PE32')
        self.base=field('I',opt+28); self.sections=[]
        p=opt+field('H',nt+20)
        for _ in range(field('H',nt+6)):
            vs,va,rs,off=struct.unpack_from('<4I',b,p+8)
            need(off+rs<=len(b),'section exceeds raw file')
            self.sections.append((self.base+va,min(vs,rs),off,field('I',p+36),b[p:p+8].rstrip(b'\0'))); p+=40
        text=[s for s in self.sections if s[4]==b'.text' and s[3]&0x20000000]
        need(len(text)==1,'executable .text identity'); self.text=text[0]
        rv,sz=struct.unpack_from('<II',b,opt+104)
        self.imports={}; self.descriptors={}
        for off in range(0,sz-19,20):
            oft,stamp,chain,nr,ft=struct.unpack('<5I',self.take(self.base+rv+off,20))
            if not any((oft,stamp,chain,nr,ft)): break
            dll=self.name(nr); need(oft and ft,'unreviewed import descriptor')
            for i in range(1<<16):
                ent=u32(self.take(self.base+oft+i*4,4)); slot=self.base+ft+i*4
                if not ent: break
                symbol='#'+str(ent&0xffff) if ent&0x80000000 else self.name(ent+2)
                need(slot not in self.imports,'duplicate import slot'); self.imports[slot]=(dll,symbol)
                self.descriptors[slot]=(self.base+rv+off,self.base+oft+i*4,ent)
            else: raise Refusal('unterminated import name table')
        else: raise Refusal('unterminated import descriptors')

    def take(self,va,n):
        hits=[s for s in self.sections if 0<=va-s[0]<=s[1]-n]
        need(n>0 and len(hits)==1,f'not uniquely file-backed: {va:#x}+{n}')
        a,_,p,_,_=hits[0];return self.b[p+va-a:p+va-a+n]

    def name(self,rva):
        v=self.base+rva
        for a,n,p,_,_ in self.sections:
            if a<=v<a+n:
                start=p+v-a; end=self.b.find(b'\0',start,p+n)
                need(end>start,'invalid import string');return self.b[start:end].decode('ascii')
        raise Refusal('import name outside image')

class Layout:
    def __init__(self,b):
        self.extents={}; spans=[];self.thunks=set()
        for r in tab(b):
            e=num(r['entry_va']);rng=[tuple(map(num,p.split('-'))) for p in r['inclusive_ranges'].split(';')]
            need(e not in self.extents and any(a<=e<=z for a,z in rng) and
                 sum(z-a+1 for a,z in rng)==int(r['body_byte_count']),'ambiguous owner geometry')
            self.extents[e]=rng
            if r['thunk']=='1': self.thunks.add(e)
            spans.extend((a,z,e) for a,z in rng)
        self.spans=sorted(spans);self.starts=[a for a,_,_ in self.spans]
        need(all(x[1]<y[0] for x,y in zip(self.spans,self.spans[1:])), 'overlapping W13 owner ranges')

    def owner(self,va,n):
        i=bisect.bisect_right(self.starts,va)-1
        if i>=0:
            a,z,e=self.spans[i];
            if a<=va and va+n-1<=z:return e
        return 0

@dataclass(frozen=True)
class Site:
    pc:int; n:int; k:int; owner:int; form:str; kind:str; target:int; reason:str

@dataclass(frozen=True)
class Row:
    pc:int; n:int; form:str; ops:list; widths:bytes; b:bytes

REFTOK=re.compile(rb'\["(ram|const)",([4-9][0-9]{6}),[0-9]+\]')
DIRECT_PREFIXES=tuple((b'["'+opname.encode('ascii')+b'",null,[','direct-'+opname) for opname in ('BRANCH','CBRANCH','CALL'))

def load(repo):
    check_inputs(repo);pe=PE(bound(repo,EXE)); layout=Layout(bound(repo,W13+'functions.tsv'))
    old=json.loads(bound(repo,PRIOR));prior={num(r['pc']) for r in old['sites']};imp=old['import']
    need((num(imp['thunk']),num(imp['new[] stub']),num(imp['slot']),imp['symbol'])==(SCALAR,ARRAY,SLOT,'??2@YAPAXI@Z'),'reviewed scalar/array route differs')
    rows=list(tab(bound(repo,W16+'checks/constructors.tsv')));roots={num(r['root']): (num(r['slot_va']),r['class']) for r in rows}
    bases={num(r['slot_va'])-int(r['slot_index'])*4 for r in rows};need(len(bases)==1 and len(roots)==len(rows),'C++ initializer slot indices/duplicate root')
    base=bases.pop();last=max(int(r['slot_index']) for r in rows)+1
    raw=pe.take(base,4*(last+1));nonzero={base+i*4:v for i,(v,) in enumerate(struct.iter_unpack('<I',raw)) if v}
    need(nonzero=={slot:root for root,(slot,_) in roots.items()},'C++ slot word inventory mismatch')
    ledger=W16+'generated/sites.tsv';endings=tuple(f'\t{t:#x}\t'.encode() for t in FAMILIES);candidates=[]
    lines=bound_lines(repo,ledger)
    need(next(lines).rstrip(b'\r\n')==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','unexpected W16 ledger schema')
    for l in lines:
        if b'\tCALL\t' in l and any(s in l for s in endings):candidates.append(num(l.split(b'\t',1)[0]))
    need(candidates==sorted(set(candidates)) and set(candidates)>=prior,'missing/duplicate ledger CALL')
    near={q for pc in candidates for q in range(pc-40,pc+81)}|{*FAMILIES}
    sites={}; refs=collections.defaultdict(set); ends=collections.defaultdict(set)
    lines=bound_lines(repo,ledger);next(lines)
    for l in lines:
        pc=num(l.split(b'\t',1)[0]);
        if pc not in near:continue
        va,n,k,e,m,kind,t,why=l.rstrip(b'\r\n').decode('ascii').split('\t')
        sites[pc]=Site(pc,int(n),int(k),num(e) if e else 0,m,kind,num(t) if t else 0,why)
    # Every aligned and unaligned raw absolute dword in every file-backed section, not just owner entries.
    for a,n,p,_,name in pe.sections:
        for start in range(4):
            stop=p+start+max(0,((n-start)//4)*4)
            for i,(dest,) in enumerate(struct.iter_unpack('<I',memoryview(pe.b)[p+start:stop])):
                if dest in near:refs[dest].add((a+start+4*i,'raw-dword:'+name.decode('ascii')))
    for entry in layout.extents:
        if entry in near:refs[entry].add((entry,'W13-owner-entry'))
    indexed=W13+'indexed/'; idx=json.loads(bound(repo,indexed+'index.json')); data=bound(repo,indexed+LS); widths=bound(repo,indexed+LS+'.widths')
    need(idx['sha256']==PIN[EXE] and idx['language']=='x86:LE:32:default' and idx['ram_id']==417,'W13 listing format')
    ir={};wcur=0;fcur=0;count=0
    for block in tab(bound(repo,indexed+LS+'.tsv')):
        need(int(block['widths_offset'])==wcur and int(block['file_offset'])==fcur,'band offsets mismatch')
        nn=int(block['compressed_bytes']); packet=data[fcur:fcur+nn];fcur+=nn
        need(sha(packet)==idx['bands'][block['band_va']], 'band digest mismatch')
        rows=gzip.decompress(packet).splitlines(); need(len(rows)==int(block['instructions']), 'band row count'); count+=len(rows)
        wend=wcur+int(block['widths_bytes'])
        for line in rows:
            a=line.index(b','); b=line.index(b',',a+1);pc=int(line[1:a]);n=int(line[a+1:b]); nw=line.count(b'["space",')
            if pc+n in near:ends[pc+n].add(pc)
            for g in REFTOK.finditer(line):
                target=int(g[2]);
                if target in near:
                    kind='IR-'+g[1].decode('ascii')
                    for prefix,tag in DIRECT_PREFIXES:
                        if line.endswith(prefix,0,g.start()):kind=tag;break
                    refs[target].add((pc,kind))
            if pc in near:
                p,w,m,ops=json.loads(line); need(p==pc and w==n and pc not in ir,'ambiguous row')
                spaces=bytes(widths[wcur:wcur+nw]);
                need(sum(x[0] in ('LOAD','STORE') for x in ops)==nw and all(x[2][0]==SPACE for x in ops if x[0] in ('LOAD','STORE')),'IR/width cursor mismatch')
                need(0<=pc-pe.text[0]<=pe.text[1]-n,'listing row outside raw executable .text')
                ir[pc]=Row(pc,n,m,ops,spaces,pe.take(pc,n))
            wcur+=nw
        need(wcur==wend,'band width count')
    need(fcur==len(data) and wcur==len(widths) and count==idx['export']['instructions'],'truncated listing')
    for old_row in old['sites']:
        pc=num(old_row['pc']);owner=num(old_row['owner']);t=ARRAY if old_row['operation']=='new[]' else SCALAR
        need(old_row['operation'] in ('new','new[]') and num(old_row['resume'])==pc+5 and layout.owner(pc,6)==owner and
             sites[pc]==Site(pc,5,3,owner,'CALL','service',t,'') and
             ir[pc]==Row(pc,5,'CALL',call_ops(pc,t),b'\x08',b'\xe8'+ptr(t-pc-5)),f'prior W10 service row changed: {pc:#x}')
    return pe,layout,sites,ir,refs,ends,candidates,prior,roots


def provider(pe,layout,sites,ir):
    need(pe.imports.get(SLOT)==('MSVCR80.dll','??2@YAPAXI@Z'),'scalar new import identity')
    need(any(0<=SLOT-start<=n-4 and flags&0x40000000 and not flags&0xa0000000 and name==b'.rdata'
             for start,n,_,flags,name in pe.sections),'IAT slot not in read-only non-executable .rdata')
    # IAT and name thunk have the same raw hint/name RVA on this unbound image.
    desc,int_va,hint=pe.descriptors[SLOT]
    need(pe.take(SLOT,4)==ptr(hint) and pe.take(int_va,4)==ptr(hint),'IAT / name thunk mismatch')
    for pc,raw,ops,route in ((SCALAR,b'\xff\x25'+ptr(SLOT),[op('BRANCHIND',None,ram(SLOT))],0),
                             (ARRAY,b'\xe9'+ptr(SCALAR-ARRAY-5),[op('BRANCH',None,ram(SCALAR))],SCALAR)):
        need(layout.extents.get(pc)==[(pc,pc+len(raw)-1)] and pc in layout.thunks,'provider extent')
        need(pe.take(pc,len(raw))==raw and ir[pc]==Row(pc,len(raw),'JMP',ops,b'',raw),'provider bytes / IR')
        need(sites[pc]==Site(pc,len(raw),1,pc,'JMP','stop',route,
                            'out-of-body-branch' if route else 'indirect-or-local-branch'),'provider W16 stop')
    return {'import_descriptor':hex(desc),'name_thunk':hex(int_va),'hint_name_rva':hex(hint)}


def call_ops(pc,target):
    return [op('INT_SUB',reg(4),reg(4),con(4)),op('STORE',None,SPACE,reg(4),con(pc+5)),op('CALL',None,ram(target))]


def push_ops(src,tmp):
    return [op('COPY',tmp,src),op('INT_SUB',reg(4),reg(4),con(4)),op('STORE',None,SPACE,reg(4),tmp)]


def flag(off): return ['register',off,1]

def flag_tail(value):
    return [op('INT_SLESS',flag(519),value,con(0)),op('INT_EQUAL',flag(518),value,con(0)),
            op('INT_AND',uni(301056),value,con(255)),op('POPCOUNT',uni(301312,1),uni(301056)),
            op('INT_AND',uni(301568,1),uni(301312,1),con(1,1)),op('INT_EQUAL',flag(514),uni(301568,1),con(0,1))]


def add_sp_ops():
    return [op('INT_CARRY',flag(512),reg(4),con(4)),op('INT_SCARRY',flag(523),reg(4),con(4)),
            op('INT_ADD',reg(4),reg(4),con(4))]+flag_tail(reg(4))

@dataclass(frozen=True)
class Shape:
    kind:str; src:int=-1; dst:int=-1; base:int=-1; index:int=-1; disp:int=0; size:int=4; imm:int|None=None


def exact(row,form,pcode,widths,shape):
    need((row.form,row.ops,row.widths)==(form,pcode,widths),f'{row.pc:#x} {row.b.hex()}: {form} IR or memory-space widths differ')
    return shape


def shape(row):
    """A whitelist of literal complete byte/operation templates. No operation is executed."""
    b=row.b; code=b[0];n=len(b)
    need(row.n==n,'physical row length')
    if code in (0x68,0x6a) and n==(5 if code==0x68 else 2):
        size=(signed(b[1:])&0xffffffff) if code==0x6a else u32(b[1:]); t=uni(544512 if code==0x68 else 543488)
        return exact(row,'PUSH',push_ops(con(size),t),b'\x08',Shape('push-literal',imm=size))
    if 0x50<=code<=0x57 and n==1:
        src=code-0x50;return exact(row,'PUSH',push_ops(reg(src),uni(267520)),b'\x08',Shape('push-register',src=src))
    if b==b'\x83\xc4\x04':return exact(row,'ADD',add_sp_ops(),b'',Shape('cdecl-cleanup'))
    if 0xb8<=code<=0xbf and n==5:
        d=code-0xb8;i=u32(b[1:]);return exact(row,'MOV',[op('COPY',reg(d),con(i))],b'',Shape('mov-immediate',dst=d,imm=i))
    if code==0xa3 and n==5:
        a=u32(b[1:]); return exact(row,'MOV',[op('COPY',ram(a),reg(0))],b'',Shape('store',src=0,disp=a))
    if code==0x64 and n==7 and b[1]==0x8b and b[2]&0xc7==5:
        d=(b[2]>>3)&7; a=u32(b[3:]); addr=uni(40192); tmp=uni(94720)
        ops=[op('INT_ADD',addr,['register',272,4],con(a)),op('LOAD',tmp,SPACE,addr),op('COPY',reg(d),tmp)]
        return exact(row,'MOV',ops,b'\x04',Shape('load-FS',dst=d,disp=a))
    need(n>=2,f'{row.pc:#x} {b.hex()}: unmodeled single-byte instruction')
    mod,gr,rm=b[1]>>6,(b[1]>>3)&7,b[1]&7
    if mod==3 and n==2:
        if code in (0x8b,0x89):
            d,s=(gr,rm) if code==0x8b else (rm,gr)
            return exact(row,'MOV',[op('COPY',reg(d),reg(s))],b'',Shape('copy',src=s,dst=d))
        if code==0x85 and rm==gr:
            t=uni(673280);ops=[op('COPY',flag(512),con(0,1)),op('COPY',flag(523),con(0,1)),op('INT_AND',t,reg(rm),reg(rm))]+flag_tail(t)
            return exact(row,'TEST',ops,b'',Shape('full-self-test',src=rm))
        if code==0x3b:
            v=uni(404736);t=uni(405248)
            ops=[op('COPY',v,reg(rm)),op('INT_LESS',flag(512),reg(gr),v),op('INT_SBORROW',flag(523),reg(gr),v),op('INT_SUB',t,reg(gr),v)]+flag_tail(t)
            return exact(row,'CMP',ops,b'',Shape('full-compare',src=gr,index=rm))
    need(mod<3 and code in (0x8d,0x8b,0x89,0xc6,0xc7,0x88),f'{row.pc:#x} {b.hex()}: unsupported or partial operand ({row.form})')
    pos=2; base=rm; index=-1; prefix=[]; absolute=False; width=1 if code in (0xc6,0x88) else 4
    if rm==4:
        need(n>pos,'missing SIB');sib=b[pos]; pos+=1;base=sib&7;index=(sib>>3)&7
        if index==4:index=-1
        if index>=0:
            need(mod==0 and base!=5 and sib>>6!=0, f'{row.pc:#x}: unsupported indexed displacement')
            mul=uni(27136);addr=uni(27648)
            prefix=[op('INT_MULT',mul,reg(index),con(1<<(sib>>6))),op('INT_ADD',addr,reg(base),mul)]
    disp=0
    if mod==0 and base==5:
        need(rm!=4 and n>=pos+4,'unsupported absolute SIB or truncated disp32');absolute=True;base=-1;disp=u32(b[pos:pos+4]);pos+=4;addr=ram(disp)
    elif mod:
        d=1 if mod==1 else 4;need(n>=pos+d,'truncated displacement');disp=signed(b[pos:pos+d]);pos+=d
        addr=uni((30208 if mod==1 else 32512) if rm==4 else (26112 if mod==1 else 26624)); lit=con(disp&0xffffffff)
        prefix=[op('INT_ADD',addr,*( (lit,reg(base)) if rm==4 else (reg(base),lit) ))]
    elif not prefix:addr=reg(base)
    imm_count=width if code in (0xc6,0xc7) else 0
    need(n==pos+imm_count and (not imm_count or gr==0),f'{row.pc:#x} {b.hex()}: trailing bits or wrong operand')
    if code==0x8d:
        need(not absolute,'unsupported absolute LEA');return exact(row,'LEA',prefix+[op('COPY',reg(gr),addr)],b'',Shape('address',dst=gr,base=base,index=index,disp=disp))
    if code==0x8b:
        ops=[op('COPY',reg(gr),addr)] if absolute else prefix+[op('LOAD',uni(94720),SPACE,addr),op('COPY',reg(gr),uni(94720))]
        return exact(row,'MOV',ops,b'' if absolute else b'\x04',Shape('load',dst=gr,base=base,index=index,disp=disp))
    if imm_count:
        i=u32(b[pos:]);v=con(i,width);s=-1
    else:
        i=None;s=gr if width==4 or gr<4 else gr-4
        v=reg(s) if width==4 else ['register',s*4+int(gr>=4),1]
    tmp=uni(41728 if width==4 else 41216,width)
    if absolute:
        ops=[op('COPY',['ram',disp,width],v)];ws=b''
    else:
        ops=prefix+[op('COPY',tmp,v),op('STORE',None,SPACE,addr,tmp)];ws=b'\x04'
    return exact(row,'MOV',ops,ws,Shape('store',src=s,base=base,index=index,disp=disp,size=width,imm=i))


def closed(start,end,call,visited,refs,ends):
    # Start itself is allowed to be a branch, return or callback target because
    # its complete PUSH establishes the size. No other interior byte is one.
    prev={r.pc+r.n:r.pc for r in visited}; resume=call+5
    for dest in range(start+1,end):
        for source,reason in sorted(refs.get(dest,())):
            if (dest,source,reason)==(resume,call,'IR-const'):continue  # own fixed return word
            raise Refusal(f'alternate reference {reason} {source:#x}->{dest:#x}')
        for source in sorted(ends.get(dest,())):
            need(prev.get(dest)==source,f'implicit fallthrough/return {source:#x}->{dest:#x} outside linear witness')


def prove(pc,layout,sites,ir,refs,ends,prior,receipt):
    site=sites[pc]; owner=site.owner; t=site.target
    receipt['call_refs']=';'.join(f'{why}@{src:#x}' for src,why in sorted(refs.get(pc,())))
    need(pc not in prior,'prior W10 service kept unchanged')
    need(t in FAMILIES and site==Site(pc,5,3,owner,'CALL','stop',t,'call-thunk'),'not an exact W16 E8 call-thunk stop')
    need(owner and owner not in layout.thunks and layout.owner(pc,6)==owner,'call or continuation lacks unique non-thunk W13 owner')
    need(ir.get(pc)==Row(pc,5,'CALL',call_ops(pc,t),b'\x08',b'\xe8'+ptr(t-pc-5)), 'E8 target / cdecl return push / 8-byte space-id width does not join')
    for source,kind in sorted(refs.get(pc,())):
        need(not kind.startswith('direct-'), f'{kind} {source:#x}->{pc:#x} can arrive at CALL without its local PUSH')
    def native(v):
        r=ir.get(v); s=sites.get(v);need(r is not None and s is not None,f'{v:#x}: missing row in ledger or listing')
        need(s==Site(v,r.n,len(r.ops),owner,r.form,'native',0,'') and layout.owner(v,r.n)==owner,f'{v:#x}: not same-owner W16 native complete instruction')
        return r
    pre=[];at=pc
    for _ in range(5):
        preds=ends.get(at,set());need(len(preds)==1,f'{at:#x}: no unique physical predecessor ({len(preds)})')
        at=next(iter(preds));r=native(at);s=shape(r);pre.append(r)
        if s.kind=='push-literal':break
        if s.kind=='push-register':
            # Diagnostic provenance only. A byte/word output is not a dword
            # definition; a dword *computed* output is not a literal size.
            # Never synthesize a value by applying any of these operations.
            defs=[];cursor=at
            for _ in range(10):
                arrivals=ends.get(cursor,set())
                if len(arrivals)!=1:break
                v=next(iter(arrivals));prev=ir.get(v)
                if not prev or layout.owner(v,prev.n)!=owner:break
                defs.extend(f'{v:#x}:{prev.form}/{tag}:{out[1]}+{out[2]}' for tag,out,_ in prev.ops if out and out[0]=='register' and out[1]<s.src*4+4 and s.src*4<out[1]+out[2])
                cursor=v
            receipt['arg_defs']=';'.join(defs)
        need(s.kind=='store' and s.base==4 and s.index<0 and 4<=s.disp<=0x7fffffff-s.size,
             f'{at:#x} {r.b.hex()}: no full literal size; intervening {s.kind} not a disjoint fixed ESP store')
    else:raise Refusal('no bounded literal PUSH producer')
    size=s.imm; need(size is not None and 0<size<=16<<20,f'{at:#x}: literal {size!r} outside nonzero offline arena cap')
    receipt.update(size_pc=hex(at),size=hex(size),pre=' '.join(f'{r.pc:#x}:{r.b.hex()}' for r in reversed(pre)))
    # Do not infer values, conditions, pointers or flags. Track only literal
    # full-width COPY def/use links and whether a complete volatile definition
    # precedes every volatile read within this local witness.
    aliases={0};known={0,3,4,5,6,7};cleanup=first=use=0; post=[];at=pc+5
    for _ in range(14):
        r=native(at)
        try:s=shape(r)
        except Refusal as err:
            # Explain scope failures involving partial or stale values without
            # attempting to execute even an otherwise familiar arithmetic row.
            defined_here=set()
            for tag,out,inputs in r.ops:
                for v in inputs:
                    if v[0]!='register':continue
                    for vreg in (1,2):
                        if vreg not in known|defined_here and v[1]<4*vreg+4 and 4*vreg<v[1]+v[2]:
                            raise Refusal(f'{at:#x} {r.b.hex()}: {tag} reads stale volatile {("EAX","ECX","EDX")[vreg]} ({v[2]} byte(s)) before any full definition') from err
                if out and out in (reg(1),reg(2)):defined_here.add(out[1]//4)
            raise
        post.append(r)
        reads={v for v in (s.src,s.base,s.index) if v>=0};
        need(reads<=known, f'{at:#x} {r.b.hex()}: reads not-yet-redefined volatile {sorted(reads-known)}')
        need(s.dst!=4,f'{at:#x}: non-cdecl write to ESP')
        if s.kind.startswith('push-'):need(cleanup,f'{at:#x}: additional PUSH before one-argument cleanup')
        if s.kind=='cdecl-cleanup':
            need(not cleanup,f'{at:#x}: repeated cleanup before first use');cleanup=at;receipt['cleanup']=hex(at)
        if reads&aliases:
            need(s.size==4,f'{at:#x} {r.b.hex()}: partial result use')
            if not first:first=at;receipt.update(first=hex(at),first_kind=s.kind,first_operands=operands(s,r))
            if not use:
                if s.kind=='copy':
                    need(s.dst!=s.src,f'{at:#x}: redundant alias copy');aliases.add(s.dst)
                elif (s.kind=='store' and s.src in aliases and s.base not in aliases and s.index not in aliases):
                    use=at;role='pointer-word-store'
                elif s.kind in ('full-self-test','full-compare'):
                    use=at;role=s.kind
                elif s.kind in ('store','load') and s.base in aliases and s.index==-1 and 0<=s.disp<=size-s.size:
                    use=at;role='bounded-dword-'+s.kind
                else:raise Refusal(f'{at:#x} {r.b.hex()}: unmodeled first complete pointer use {s.kind}')
                if use:receipt.update(use=hex(use),use_kind=role,use_operands=operands(s,r))
        elif s.dst in aliases:
            raise Refusal(f'{at:#x} {r.b.hex()}: result/alias overwritten before completed witness')
        if s.dst>=0:known.add(s.dst)
        if cleanup and use:
            visited=list(reversed(pre))+[ir[pc]]+post
            need(all(a.pc+a.n==b.pc for a,b in zip(visited,visited[1:])), 'gapped witness')
            receipt['post']=' '.join(f'{a.pc:#x}:{a.b.hex()}' for a in post)
            closed(visited[0].pc,r.pc+r.n,pc,visited,refs,ends)
            return tuple(map(hex,(pc,owner,pc+5,t,SLOT)))+(FAMILIES[t],)
        at+=r.n
    raise Refusal('no full-pointer use plus cdecl cleanup in bounded straight-line window')


def operands(s,r):
    names=('EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI');regname=lambda n:names[n] if n>=0 else '-'
    if s.kind=='copy':return f'{regname(s.dst)} <- {regname(s.src)}'
    if s.kind=='full-self-test':return f'TEST {regname(s.src)},{regname(s.src)}'
    if s.kind=='full-compare':return f'CMP {regname(s.src)},{regname(s.index)}'
    terms=[names[s.base]] if s.base>=0 else []
    if s.index>=0:terms.append(f'{names[s.index]}*{1<<(r.b[2]>>6)}')
    addr='+'.join(terms)+(f'{s.disp:+#x}' if terms else hex(s.disp));mem=f'[{addr}]:{s.size}B'
    if s.kind=='store':return f'{mem} <- '+(hex(s.imm) if s.imm is not None else regname(s.src))
    if s.kind=='load':return f'{regname(s.dst)} <- {mem}'
    return s.kind


def grant_bytes(rows):
    return ('\t'.join(HEAD)+'\n'+''.join('\t'.join(row)+'\n' for row in rows)).encode('ascii')


def classify_grants(buf,safe,reasons):
    # Accept LF/CRLF, not whitespace-normalized, reordered or ambiguous rows.
    lines=buf.replace(b'\r\n',b'\n').decode('ascii').split('\n')
    need(len(lines)>=3 and lines[-1]=='' and lines[0]=='\t'.join(HEAD),'invalid or empty grant TSV')
    last=-1; accepted=[];problems=[]
    for ln,line in enumerate(lines[1:-1],2):
        row=tuple(line.split('\t'))
        need(len(row)==6 and all(re.fullmatch(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})',v) for v in row[:5]) and
             row[5] in FAMILIES.values(),f'line {ln}: invalid grant fields')
        pc=num(row[0]);need(pc>last,f'line {ln}: duplicate or unsorted PC {pc:#x}');last=pc
        if pc not in safe:problems.append(f'{pc:#x}: '+reasons.get(pc,'not a scalar/array E8 candidate'))
        elif row!=safe[pc]:
            diff=[f'{k} {v} != {x}' for k,v,x in zip(HEAD,row,safe[pc]) if v!=x];problems.append(f'{pc:#x}: '+', '.join(diff))
        else:accepted.append(row)
    return accepted,problems


def check_grants(buf,safe,reasons):
    accepted,problems=classify_grants(buf,safe,reasons)
    need(not problems,'unsafe proposed grant(s):\n'+'\n'.join(problems));return len(accepted)


def controls():
    from dataclasses import replace
    def fixture(target=SCALAR,interposed=False):
        a=0x12000; site=a+2+(4 if interposed else 0);z=site+5;raw=[]
        raw.append(Row(a,2,'PUSH',push_ops(con(36),uni(543488)),b'\x08',b'\x6a\x24'))
        if interposed:
            r=Row(a+2,4,'MOV',[op('INT_ADD',uni(30208),con(12),reg(4)),op('COPY',uni(41728),reg(7)),op('STORE',None,SPACE,uni(30208),uni(41728))],b'\x04',bytes.fromhex('897c240c'));raw.append(r)
        raw.extend([Row(site,5,'CALL',call_ops(site,target),b'\x08',b'\xe8'+ptr(target-z)),
                    Row(z,2,'MOV',[op('COPY',reg(6),reg(0))],b'',bytes.fromhex('8bf0')),
                    Row(z+2,3,'ADD',add_sp_ops(),b'',bytes.fromhex('83c404')),
                    Row(z+5,3,'MOV',[op('INT_ADD',uni(26112),reg(7),con(20)),op('COPY',uni(41728),reg(6)),op('STORE',None,SPACE,uni(26112),uni(41728))],b'\x04',bytes.fromhex('897714'))])
        ir={r.pc:r for r in raw}; sites={r.pc:Site(r.pc,r.n,len(r.ops),a,r.form,'native',0,'') for r in raw};sites[site]=Site(site,5,3,a,'CALL','stop',target,'call-thunk')
        layout=Layout(f'entry_va\tname\tthunk\tbody_byte_count\tinclusive_ranges\n{a:x}\tsynth\t0\t{z+8-a}\t{a:x}-{z+7:x}\n'.encode('ascii'))
        refs=collections.defaultdict(set,{a:{(a-40,'IR-ram')},z:{(site,'IR-const')}}); ends=collections.defaultdict(set)
        for r in raw:ends[r.pc+r.n].add(r.pc)
        return site,layout,sites,ir,refs,ends,set(),{}
    ok=0;denied=0
    def reject(func,why):
        nonlocal denied
        try:func()
        except Refusal as bad:need(why in str(bad),f'synthetic wrong refusal: expected {why!r}: {bad}');denied+=1
        else:raise AssertionError('expected refusal: '+why)
    def provider_fixture():
        # Artificial metadata only. No PE is mapped and no instruction executes.
        from types import SimpleNamespace
        hint=0x410; nt=0x22200; desc=0x22000
        spans={SLOT:ptr(hint),nt:ptr(hint),SCALAR:b'\xff\x25'+ptr(SLOT),ARRAY:b'\xe9'+ptr(SCALAR-ARRAY-5)}
        def take(v,n):
            b=spans[v];need(len(b)==n,'synthetic operand span');return b
        model=SimpleNamespace(imports={SLOT:('MSVCR80.dll','??2@YAPAXI@Z')},descriptors={SLOT:(desc,nt,hint)},
                              sections=[(SLOT,4,0,0x40000040,b'.rdata')],take=take)
        lay=SimpleNamespace(extents={t:[(t,t+len(spans[t])-1)] for t in FAMILIES},thunks=set(FAMILIES))
        catalog={SCALAR:Site(SCALAR,6,1,SCALAR,'JMP','stop',0,'indirect-or-local-branch'),
                 ARRAY:Site(ARRAY,5,1,ARRAY,'JMP','stop',SCALAR,'out-of-body-branch')}
        listing={SCALAR:Row(SCALAR,6,'JMP',[op('BRANCHIND',None,ram(SLOT))],b'',spans[SCALAR]),
                 ARRAY:Row(ARRAY,5,'JMP',[op('BRANCH',None,ram(SCALAR))],b'',spans[ARRAY])}
        return model,lay,catalog,listing,spans
    m,lay,cat,listing,spans=provider_fixture();need(provider(m,lay,cat,listing)['name_thunk']=='0x22200','synthetic name thunk join');ok+=1
    def bad_provider(which):
        m,lay,cat,listing,spans=provider_fixture()
        if which=='dll':m.imports[SLOT]=('OTHER.dll','??2@YAPAXI@Z')
        if which=='symbol':m.imports[SLOT]=('MSVCR80.dll','#2')
        if which=='slot':spans[SLOT]=ptr(0x412)
        if which=='rights':m.sections=[(SLOT,4,0,0xc0000040,b'.rdata')]
        if which=='pad':lay.extents[ARRAY]=[(ARRAY,ARRAY+5)]
        if which=='chain':spans[ARRAY]=b'\xe9'+ptr(SCALAR-ARRAY-4)
        if which=='branchind':listing[SCALAR]=replace(listing[SCALAR],ops=[op('BRANCHIND',None,ram(SLOT+4))])
        if which=='ledger':cat[SCALAR]=replace(cat[SCALAR],kind='service')
        return provider(m,lay,cat,listing)
    for name,why in {'dll':'identity','symbol':'identity','slot':'name thunk mismatch','rights':'non-executable','pad':'extent',
                     'chain':'provider bytes','branchind':'provider bytes','ledger':'provider W16 stop'}.items():reject(lambda:bad_provider(name),why)
    for t in FAMILIES:
        for interposed in (False,True):
            args=fixture(t,interposed);out=prove(*args);rec=args[-1]
            need(out[-1]==FAMILIES[t] and rec['size']=='0x24' and rec['first_kind']=='copy' and rec['use_kind']=='pointer-word-store','synthetic proof fact mismatch');ok+=1
    def mutation(which):
        args=fixture(interposed=True); pc,layout,sites,ir,refs,ends,prior,_=args;a=pc-6;z=pc+5
        if which=='unowned':sites[pc]=replace(sites[pc],owner=0)
        if which=='thunk':layout.thunks.add(a)
        if which=='stale-ledger':sites[pc]=replace(sites[pc],reason='')
        if which=='wrong-thunk':ir[pc]=replace(ir[pc],b=b'\xe8'+ptr(ARRAY-z))
        if which=='wrong-return':ir[pc]=replace(ir[pc],ops=call_ops(pc+1,SCALAR))
        if which=='space-width':ir[a]=replace(ir[a],widths=b'\x04')
        if which=='call-width':ir[pc]=replace(ir[pc],widths=b'\x04')
        if which=='negative-size':ir[a]=replace(ir[a],b=b'\x6a\xff',ops=push_ops(con(0xffffffff),uni(543488)))
        if which=='partial-value':ir[a]=replace(ir[a],b=b'\x66\x50',ops=[]);sites[a]=replace(sites[a],k=0)
        if which=='overwrite-size':
            ops=[op('INT_ADD',uni(30208),con(3),reg(4)),op('COPY',uni(41728),reg(7)),op('STORE',None,SPACE,uni(30208),uni(41728))]
            ir[a+2]=replace(ir[a+2],b=bytes.fromhex('897c2403'),ops=ops)
        if which=='bypass':refs[pc].add((a-400,'IR-ram'))
        if which=='direct-call-bypass':refs[pc].add((a-401,'direct-CBRANCH'))
        if which=='middle':refs[a+1].add((0x90000,'raw-dword:.rdata'))
        if which=='callback':refs[a+2].add((a+2,'W13-owner-entry'))
        if which=='other-return':refs[z].add((z-40,'IR-const'))
        if which=='fallthrough':ends[z+1].add(a-1)
        if which=='prior':prior.add(pc)
        if which=='bad-cleanup':ir[z+2]=replace(ir[z+2],b=bytes.fromhex('83c408'))
        if which=='bad-first':ir[z]=replace(ir[z],b=bytes.fromhex('8bf2'),ops=[op('COPY',reg(6),reg(2))])
        if which=='partial-first':ir[z]=replace(ir[z],b=bytes.fromhex('84c0'),form='TEST',ops=[]); sites[z]=replace(sites[z],form='TEST',k=0)
        if which=='zero-idiom':
            ops=[op('INT_XOR',reg(1),reg(1),reg(1))];ir[z]=replace(ir[z],b=bytes.fromhex('33c9'),form='XOR',ops=ops);sites[z]=replace(sites[z],form='XOR',k=1)
        if which=='unknown-destination':
            ops=[op('INT_ADD',uni(26112),reg(1),con(20)),op('COPY',uni(41728),reg(6)),op('STORE',None,SPACE,uni(26112),uni(41728))]
            ir[z+5]=replace(ir[z+5],b=bytes.fromhex('897114'),ops=ops)
        if which=='wrong-spill-width':ir[z+5]=replace(ir[z+5],widths=b'\x08')
        return prove(*args)
    for name,why in {'unowned':'lacks unique','thunk':'lacks unique','stale-ledger':'W16 E8','wrong-thunk':'E8 target','wrong-return':'E8 target',
                     'space-width':'memory-space widths','call-width':'E8 target','negative-size':'arena cap','partial-value':'unsupported','overwrite-size':'disjoint fixed',
                     'bypass':'alternate reference','direct-call-bypass':'without its local PUSH','middle':'alternate reference','callback':'alternate reference','other-return':'alternate reference','fallthrough':'implicit fallthrough','zero-idiom':'stale volatile ECX',
                     'prior':'prior W10','bad-cleanup':'unsupported','bad-first':'volatile','partial-first':'partial operand','unknown-destination':'volatile','wrong-spill-width':'memory-space widths'}.items():
        reject(lambda:mutation(name),why)
    a=prove(*fixture());b=prove(*fixture(ARRAY,True));safe={num(v[0]):v for v in (a,b)}
    need(check_grants(grant_bytes([b]),safe,{})==1,'subset refused');ok+=1
    wrong=b[:4]+('0x7',b[5]);accepted,problems=classify_grants(grant_bytes([a,wrong]),safe,{})
    need(accepted==[a] and len(problems)==1 and 'slot' in problems[0],'intersection silently corrected a conflicting row');ok+=1
    for rows,why in (([],'empty'),([a,a],'duplicate'),([b,a],'unsorted'),([a[:4]+('0x5',a[5])],'slot'),([a[:5]+('allocate_array',)],'service'),
                     ([('0x0200',)+a[1:]],'invalid grant'),([('0x201',)+a[1:]],'not a scalar/array')):
        reject(lambda:check_grants(grant_bytes(rows),safe,{}),why)
    return {'positive_controls':ok,'negative_controls':denied}


def frontier_rows(repo,records,ir,ends,prior):
    """Select the named review scope, *not* new authorization by cohort."""
    selectors=collections.defaultdict(list);root_slots=collections.defaultdict(list)
    ledger={num(r['pc']):r for r in records}
    for r in tab(bound(repo,W16+'checks/constructors.tsv')):
        if r['first_site'] and (pc:=num(r['first_site'])) in ledger:
            root_slots[pc].append(r['slot_index'])
    for pc in root_slots:selectors[pc].append('W16-cxx-first-site')
    app=[n for n in json.loads(bound(repo,W16+'checks/startup.json'))['native_review'] if n['name']=='app']
    need(len(app)==1,'missing or ambiguous app stage')
    for r in app[0]['first_stops']:
        pc=num(r['va'])
        if pc in ledger:selectors[pc].append('W16-app-first-stop-rank-'+str(r['rank']))
    for pc,r in ledger.items():
        if pc in prior or r['service']!='allocate_array' or len(ends.get(pc,()))!=1:continue
        pre=ir.get(next(iter(ends[pc])));post=ir.get(pc+5)
        if not pre or not post:continue
        try:
            a,b=shape(pre),shape(post)
        except Refusal:continue
        if a.kind=='push-literal' and 0<a.imm<=16<<20 and b.kind=='cdecl-cleanup':selectors[pc].append('array-adjacent-immediate-and-early-cleanup')
    return [dict(ledger[pc],scope=';'.join(selectors[pc]),root_slots=','.join(root_slots[pc])) for pc in sorted(selectors)]


def write_reasons(path,rows):
    keys='pc owner resume target slot service verdict reason initializer_slot size_pc size cleanup first first_kind first_operands use use_kind use_operands pre post call_refs arg_defs'.split()
    with path.open('w',encoding='ascii',newline='') as f:
        w=csv.DictWriter(f,fieldnames=keys,delimiter='\t',lineterminator='\n');w.writeheader();w.writerows(rows)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo',type=Path,default=Path.cwd());p.add_argument('--self-test',action='store_true')
    mode=p.add_mutually_exclusive_group()
    mode.add_argument('--grants',type=Path,help='strictly validate every proposed row (nonempty canonical subset)')
    mode.add_argument('--intersect',type=Path,help='intersect a canonical proposal with local proofs; report all held rows; requires --emit')
    mode.add_argument('--frontier',type=Path,metavar='REPORT.tsv',help='review W16 constructor first sites, app first stops and adjacent-immediate early-cleanup array calls; write this scoped report and emit only local corroborations')
    p.add_argument('--emit',type=Path,help='write only the selected canonical set; without proposal this is the entire local review inventory')
    p.add_argument('--frontier-only',action='store_true',help='with --grants, additionally reject local storage proofs outside the named frontier proposal')
    p.add_argument('--reasons',type=Path,help='write every candidate and proof/refusal reason');args=p.parse_args()
    if args.frontier_only and not args.grants:p.error('--frontier-only requires --grants')
    if (args.intersect or args.frontier) and not args.emit:p.error('--intersect/--frontier requires --emit')
    if args.self_test:
        print(json.dumps(controls(),sort_keys=True))
        if not (args.grants or args.intersect or args.emit or args.reasons):return
    pe,layout,sites,ir,refs,ends,candidates,prior,roots=load(args.repo)
    witness=provider(pe,layout,sites,ir);safe={};reasons={};counts=collections.Counter();out=[]
    for pc in candidates:
        s=sites[pc];rec=dict(zip(HEAD,tuple(map(hex,(pc,s.owner,pc+5,s.target,SLOT)))+(FAMILIES[s.target],)))
        if s.owner in roots:rec['initializer_slot']=hex(roots[s.owner][0])
        try:
            result=prove(pc,layout,sites,ir,refs,ends,prior,rec);safe[pc]=result;rec['verdict']='proved';rec['reason']='closed literal-size storage witness only'
        except Refusal as bad:
            reasons[pc]=str(bad);rec['verdict']='prior' if pc in prior else 'held';rec['reason']=reasons[pc]
        out.append(rec);counts[rec['service']+':'+rec['verdict']]+=1
    proposal=args.grants or args.intersect;selected=safe.values();problems=[];scoped=None
    if args.frontier:
        scoped=frontier_rows(args.repo,out,ir,ends,prior)
        proposed=grant_bytes(tuple(r[k] for k in HEAD) for r in scoped)
        selected,problems=classify_grants(proposed,safe,reasons)
        need(selected,'empty frontier corroboration')
        cols='pc owner resume target slot service scope root_slots verdict reason size first first_operands cleanup use use_operands call_refs'.split()
        with args.frontier.open('w',encoding='ascii',newline='') as f:
            writer=csv.DictWriter(f,fieldnames=cols,extrasaction='ignore',delimiter='\t',lineterminator='\n');writer.writeheader();writer.writerows(scoped)
    elif proposal:
        if args.frontier_only:
            scoped=frontier_rows(args.repo,out,ir,ends,prior);named={num(r['pc']) for r in scoped}
            for pc in safe.keys()-named:reasons[pc]='local storage proof outside the named frontier proposal'
            safe_subset={pc:r for pc,r in safe.items() if pc in named}
        else:safe_subset=safe
        selected,problems=classify_grants(proposal.read_bytes(),safe_subset,reasons)
        if args.grants:need(not problems,'unsafe proposed grant(s):\n'+'\n'.join(problems))
        need(selected,'no corroborated rows: '+'; '.join(problems))
    if args.emit:args.emit.write_bytes(grant_bytes(selected))
    if args.reasons:write_reasons(args.reasons,out)
    print(json.dumps(dict(witness=witness,counts=counts,local_proved=len(safe),accepted_subset=len(selected) if proposal or args.frontier else None,
                          frontier_considered=len(scoped) if scoped is not None else None,
                          excluded=problems,initializer_local_proved=sum(bool(r.get('initializer_slot')) and r['verdict']=='proved' for r in out)),sort_keys=True))

if __name__=='__main__':
    try:main()
    except (OSError,UnicodeError,ValueError,KeyError) as err:print(str(err),file=sys.stderr);sys.exit(1)
