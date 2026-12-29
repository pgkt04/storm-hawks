"""Inert typed-record, byte-field and table-coordinate comparisons. No generator import."""
from bisect import bisect_right
from collections import Counter
import csv
from dataclasses import dataclass
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct

W42='sho-gap-methods-913311e'
W43='sho-detached-methods-913311e'
W44='sho-motion-helpers-913311e'
W45='sho-machine-fields-913311e'
W46='sho-mixed-tails-913311e'
INDEX='33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CAT='1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES='771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CAT45='ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES45='50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
ROSTER='35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERS='bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
LABELS='18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
LISTING='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
LISTIX='5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS='dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
TRIALS=('91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a','035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3','ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4','bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500')
OLD_MANIFESTS={W43:'011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c',W44:'961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'}
SITE_FIELDS='va size ops owner mnemonic kind target reason'.split()
PROV_FIELDS='pc entry source origin bytes widths'.split()
TABLE_FIELDS='pc entry cmp ja default reg table targets'.split()

def need(ok, why):
    if not ok: raise ValueError(why)

def sha(b): return hashlib.sha256(b).hexdigest()
def pairs(items):
    obj=dict(items); need(len(items)==len(obj),'duplicate JSON key'); return obj

def obj(s): return json.loads(s,object_pairs_hook=pairs)
def read(p,pin=None):
    need(p.is_file() and p.absolute()==p.resolve(strict=True),'nonliteral path '+str(p)); b=p.read_bytes()
    if pin: need(sha(b)==pin,'bad digest '+str(p))
    return b

def records(b): return csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t')
def text(fields,rows):
    return ('\t'.join(fields)+'\n'+''.join('\t'.join(r)+'\n' for r in rows)).encode('ascii')
def hx(n): return '' if n is None else hex(n)
def integer(b): return int.from_bytes(b,'little')

class Image:
    """PE32 RVA/file coordinates and name pointers only; no loader or instruction reader."""
    def __init__(self,b):
        self.b=b; nt=integer(b[0x3c:0x40]); opt=nt+24
        need(b[:2]==b'MZ' and b[nt:nt+4]==b'PE\0\0' and integer(b[opt:opt+2])==0x10b,'not PE32')
        ns=integer(b[nt+6:nt+8]); sec=opt+integer(b[nt+20:nt+22]); self.base=integer(b[opt+28:opt+32]); self.sections=[]
        for i in range(ns):
            name,vs,rva,size,off=struct.unpack_from('<8sIIII',b,sec+40*i); self.sections.append((self.base+rva,size,off))
        iat={}; imp=integer(b[opt+104:opt+108]); di=self.offset(self.base+imp,20)
        def name(rva,skip=0):
            pos=self.offset(self.base+rva,skip+1)+skip; return b[pos:b.index(0,pos)].decode('ascii')
        while True:
            oft,stamp,chain,dll,first=struct.unpack_from('<5I',b,di); di+=20
            if (oft,stamp,chain,dll,first)==(0,0,0,0,0): break
            pos=self.offset(self.base+(oft or first),4); i=0
            while (v:=integer(b[pos+i*4:pos+i*4+4])):
                slot=self.base+first+i*4; need(slot not in iat,'duplicate IAT record'); iat[slot]=name(dll)+'!'+('#'+str(v&65535) if v>>31 else name(v,2)); i+=1
        self.iat=iat
    def offset(self,va,n):
        hits=[off+va-start for start,size,off in self.sections if start<=va and va+n<=start+size]
        need(len(hits)==1 and hits[0]+n<=len(self.b),'unmapped literal '+hex(va)); return hits[0]
    def field(self,va,n):
        off=self.offset(va,n); return self.b[off:off+n]

@dataclass(frozen=True)
class Row:
    pc:int; size:int; m:str; ops:list; entry:int; source:str; origin:int|None; raw:bytes; width:bytes
    def prov(self): return (hex(self.pc),hex(self.entry),self.source,hx(self.origin),self.raw.hex(),self.width.hex())

class Owners:
    def __init__(self,raw):
        self.entries={}; spans=[]
        for a in records(raw):
            ent=int(a['entry_va'],16); self.entries[ent]=a['thunk']=='1'
            for term in a['inclusive_ranges'].split(';'):
                lo,hi=(int(v,16) for v in term.split('-')); spans.append((lo,hi+1,ent))
        self.spans=sorted(spans); self.starts=[s[0] for s in self.spans]
        need(all(a[1]<=b[0] for a,b in zip(self.spans,self.spans[1:])),'overlapping owner ranges')
    def owner(self,pc):
        i=bisect_right(self.starts,pc)-1
        return self.spans[i][2] if i>=0 and pc<self.spans[i][1] else None

def gather(root,roster,im,owners):
    runs=root/'runs'; w42=runs/W42; w46=runs/W46; selected={}; ends={}
    for a in records(roster):
        ent=int(a['entry'],16); lo,hi=(int(v,16) for v in a['ranges'].split('-')); need(ent==lo and lo<=hi and (not ends or lo>max(ends.values())-1),'invalid roster')
        ends[ent]=hi+1
        for n in range(lo,hi+1):
            need(owners.owner(n) is None,'real owner in review'); selected[n]=ent
    rows={};old={}
    def add(row,src,origin,w,b):
        pc,n,m,ops=row; need(pc not in rows and pc+n<=ends[selected[pc]] and n>0,'duplicate or crossing record')
        need(im.field(pc,n)==b and len(w)==sum(q[0] in ('LOAD','STORE') for q in ops),'raw/width mismatch '+hex(pc))
        rows[pc]=Row(pc,n,m,ops,selected[pc],src,origin,b,w)
    for (d,sub,source,seeds),pin in zip(((w42,'trial','w42-trial','seeds.tsv'),(w46,'trial','w46-trial','seeds.tsv'),(w46,'second','w46-second','secondary.tsv'),(w46,'last','w46-last','last.tsv')),TRIALS,strict=True):
        ix=obj(read(d/sub/'index.json',pin)); need(ix['authorized'] is False and ix['rollback_verified'] is True and ix['image']==IMAGE,'original trial changed'); read(d/seeds,ix['seeds']); raw=read(d/sub/'packets.jsonl',ix['packets']).splitlines(); need(len(raw)==ix['rows'],'truncated packet inventory')
        for l in raw:
            origin,row,wt,bt=obj(l); pc=row[0]
            if pc not in selected and row[3]:
                tag,out,args=row[3][-1]
                if tag in ('BRANCH','CBRANCH','CALL') and args[0][0]=='ram' and args[0][1] in selected:
                    raw_bytes=bytes.fromhex(bt); need(pc not in old and im.field(pc,row[1])==raw_bytes,'outside packet source conflict'); relative(Row(pc,row[1],row[2],row[3],origin,source,origin,raw_bytes,bytes.fromhex(wt)),args[0][1]);old[pc]=(origin,row,raw_bytes)
            if pc in selected:
                need(any(a<=pc and pc+row[1]<=b for a,b in ix['bodies'][hex(origin)]['ranges']),'detached packet outside original ranges')
                add(row,source,origin,bytes.fromhex(wt),bytes.fromhex(bt))
    d=w42/'export/indexed'; z=read(d/'sho.text.jsonl.gz',LISTING); tape=read(d/'sho.text.jsonl.gz.widths',WIDTHS); bands={pc&~65535 for pc in selected}
    for r in records(read(d/'sho.text.jsonl.gz.tsv',LISTIX)):
        if int(r['band_va'],16) not in bands:continue
        off=int(r['file_offset']); cursor=int(r['widths_offset']); begin=cursor
        for line in gzip.decompress(z[off:off+int(r['compressed_bytes'])]).splitlines():
            pc=int(line[1:line.index(b',')]); count=line.count(b'["LOAD",')+line.count(b'["STORE",')
            if pc in selected:
                row=obj(line); add(row,'w42-listed',None,tape[cursor:cursor+count],im.field(pc,row[1]))
            cursor+=count
        need(cursor-begin==int(r['widths_bytes']),'bad tape boundary')
    pos={}
    for r in sorted(rows.values(),key=lambda r:r.pc):
        need(r.pc==pos.get(r.entry,r.entry),'gap inside required span'); pos[r.entry]=r.pc+r.size
    need(pos==ends and len(rows)==805 and len(selected)==2086,'incomplete union')
    need(Counter(r.source for r in rows.values())=={'w42-listed':134,'w42-trial':198,'w46-trial':343,'w46-second':124,'w46-last':6},'source population')
    return dict(sorted(rows.items())),ends,selected,old

# Literal field width and tag agreement, not a guest instruction/state model.
def relative(r,dst):
    b=r.raw; n=r.size
    cond=('JO','JNO','JC','JNC','JZ','JNZ','JBE','JA','JS','JNS','JP','JNP','JL','JGE','JLE','JG')
    if n==2 and b[0]==0xeb: mnemonic,field='JMP',b[1:]
    elif n==2 and 0x70<=b[0]<=0x7f: mnemonic,field=cond[b[0]-0x70],b[1:]
    elif n==5 and b[0] in (0xe8,0xe9): mnemonic,field=('CALL' if b[0]==0xe8 else 'JMP'),b[1:]
    elif n==6 and b[0]==15 and 0x80<=b[1]<=0x8f: mnemonic,field=cond[b[1]-0x80],b[2:]
    else: raise ValueError('unknown relative record '+hex(r.pc))
    need(len(b)==n and mnemonic==r.m and r.pc+n+int.from_bytes(field,'little',signed=True)==dst,'relative destination/condition at '+hex(r.pc))

def classify(r,owners,policy,iat):
    tag,out,args=r.ops[-1]; dst=None; why=policy.get(r.pc,''); kind='native'; n=r.size; pc=r.pc
    if tag in ('BRANCH','CBRANCH','CALL'):
        need(out is None and args[0][0]=='ram' and args[0][2]==4,'untyped direct operand'); dst=args[0][1]; relative(r,dst)
    if r.m=='CALL':
        need(not why and out is None and r.ops[-2]==['STORE',None,[['space','ram',0],['register',16,4],['const',pc+n,4]]] and r.width==b'\x08','unbound CALL diagnostic return literal')
        if tag=='CALL':
            need(r.raw[:1]==b'\xe8' and n==5,'unexpected direct CALL encoding'); why=('call-unresolved-entry' if dst not in owners.entries else 'call-offline-boundary' if dst in policy else 'call-thunk' if owners.entries[dst] else 'call-unowned-resume')
        elif tag=='CALLIND':
            need(r.raw[:1]==b'\xff' and args[0][0]=='unique' and args[0][2]==4,'unexpected indirect CALL form'); why='not-near-direct-call'
            if r.raw[:2]==b'\xff\x15':
                cell=integer(r.raw[2:]); need(n==6 and r.ops[0]==['COPY',args[0],[['ram',cell,4]]],'unbound import cell')
                if cell in iat: why='import:'+iat[cell]
            else:
                need(n==2 and 0xd0<=r.raw[1]<=0xd7 and r.ops[0]==['COPY',args[0],[['register',4*(r.raw[1]-0xd0),4]]],'unbound indirect register operand')
        else: raise ValueError('CALL missing held record')
    elif tag=='BRANCHIND':
        need(r.m=='JMP' and r.raw[:2]==b'\xff\x24' and n==7,'unexpected indirect branch'); why='indirect-or-local-branch'
    elif tag in ('BRANCH','CBRANCH'):
        need(tag==('BRANCH' if r.m=='JMP' else 'CBRANCH') and len(args)==(1 if tag=='BRANCH' else 2),'unexpected branch operand tag'); kind='branch'
        if owners.owner(dst) is not None: why='out-of-body-branch'
    elif tag=='RETURN':
        need(r.m=='RET' and r.raw==b'\xc3','unknown return spelling'); kind='ret'
    else: need(not r.m.startswith('J') and r.m not in ('RET','CALL'),'unclassified transfer')
    if why:kind='stop'
    return (hex(pc),str(n),str(len(r.ops)),'',r.m,kind,hx(dst),why)

def literal_tables(rows,sites,im):
    ordered=list(rows.values()); tables=[]
    for i,r in enumerate(ordered):
        if r.ops[-1][0]!='BRANCHIND': continue
        need(i>=2,'missing guard records'); j=ordered[i-1]; c=ordered[i-2];cmp_end=j.pc
        if c.m=='POP':
            need(i>=3 and c.pc+c.size==j.pc and c.entry==r.entry and c.raw==b'\x5b' and c.width==b'\x08' and [q[0] for q in c.ops]==['COPY','LOAD','INT_ADD','COPY'] and c.ops[-1]==['COPY',['register',12,4],[c.ops[1][1]]] and c.ops[2][1]==['register',16,4],'unverified guard spacer');cmp_end=c.pc;c=ordered[i-3]
        need(c.m=='CMP' and c.pc+c.size==cmp_end and j.m=='JA' and j.pc+j.size==r.pc and c.entry==j.entry==r.entry,'table guard record order')
        a,b,load,branch=r.ops; reg=a[2][0]; cell=integer(r.raw[3:]); modrm=r.raw[2]
        need(a[0]=='INT_MULT' and reg[0]=='register' and reg[2]==4 and a[2][1]==['const',4,4] and modrm&0xc7==0x85 and (modrm>>3)&7!=4 and reg[1]==4*((modrm>>3)&7),'table selector')
        need(b[0]=='INT_ADD' and b[2]==[['const',cell,4],a[1]] and load[0]=='LOAD' and load[2]==[['space','ram',0],b[1]] and branch==['BRANCHIND',None,[load[1]]] and r.width==b'\x04','table record chain')
        copied=c.ops[0]; operands=[copied[1],['const',5,4]]
        need(c.raw==bytes([0x83,0xf8+reg[1]//4,5]) and copied[0]=='COPY' and copied[2]==[reg] and c.ops[1]==['INT_LESS',['register',512,1],operands] and c.ops[3][0]=='INT_SUB' and c.ops[3][2]==operands and c.ops[5]==['INT_EQUAL',['register',518,1],[c.ops[3][1],['const',0,4]]],'table CMP selector')
        flags,neg,cb=j.ops
        need(flags[0]=='BOOL_OR' and flags[2]==[c.ops[1][1],c.ops[5][1]] and neg[0]=='BOOL_NEGATE' and neg[2]==[flags[1]] and cb[0]=='CBRANCH' and cb[2][1]==neg[1],'table JA flag linkage')
        default=int(sites[j.pc][6],16); arms=struct.unpack('<6I',im.field(cell,24)); need(all(t in rows and rows[t].entry==r.entry for t in (*arms,default)),'reference not a same-span PC')
        need(sites[r.pc][5:] == ('stop','','indirect-or-local-branch'),'table registered as edge')
        tables.append((hex(r.pc),hex(r.entry),hex(c.pc),hex(j.pc),hex(default),hex(reg[1]),hex(cell),','.join(map(hex,arms))))
    return tables
