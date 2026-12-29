"""W42 negative screen; compares sealed byte fields, typed nodes and ownership only."""
import argparse
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX='91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACK='6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
SEEDS='77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
LIST='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
REGS='f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
W1={'members.tsv':'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397','slots.tsv':'74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5','protocols.tsv':'d8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c'}
LABEL='18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
LOC='185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'
GAPS='2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
BASES={'sho-backward-methods-913311e':('b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d','096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66','83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356','fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'),
       'sho-player-method-913311e':('237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915','3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068','6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb','662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c')}

def need(p,msg):
    if not p: raise ValueError(msg)
def sha(data):return hashlib.sha256(data).hexdigest()
def pinned(path,h):
    b=path.read_bytes();need(sha(b)==h,'seal: '+str(path));return b
def num(s):return int(s,16)
def tab(b):return csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t')
def u(b,k):return struct.unpack_from('<I',b,k)[0]
def rows(header,data):return ('\t'.join(header)+'\n'+''.join('\t'.join(map(str,r))+'\n' for r in data)).encode('ascii')
def lekeys(seq):
    h=hashlib.sha256()
    for key in sorted(seq):
        for v in key:h.update(struct.pack('<I',v))
    return h.hexdigest()
def roster(accepted,rs):return rows(('entry','ranges'),((hex(a),';'.join(f'{s:08x}-{e-1:08x}' for s,e in rs[a])) for a in sorted(accepted)))
def check_subset(raw,sig,eligible):
    need(sha(raw)==sig,'approval seal'); lines=raw.splitlines(keepends=True); allowed=eligible.splitlines(keepends=True)
    need(lines and lines[0]==allowed[0],'approval header');last=0; ords={l:i for i,l in enumerate(allowed)}
    for line in lines[1:]:
        k=ords.get(line,0);need(k>last,'held/unknown/altered/repeated/unsorted approval');last=k
    return len(lines)-1

class PE:
    def __init__(self,b):
        self.b=b;q=u(b,60);need(b[q:q+4]==b'PE\x00\x00','PE');opt=q+24;self.opt=opt;self.base=u(b,opt+28);self.seg=[]
        size=struct.unpack_from('<H',b,q+20)[0];n=struct.unpack_from('<H',b,q+6)[0];need(self.base==0x400000 and struct.unpack_from('<H',b,opt)[0]==0x10b,'PE32')
        self.seg.append(('headers',self.base,0,u(b,opt+60)))
        for j in range(n):
            name,vs,rva,fs,off=struct.unpack_from('<8sIIII',b,opt+size+40*j);self.seg.append((name.rstrip(b'\x00').decode(),self.base+rva,off,min(fs,vs)))
        self.text=next(s for s in self.seg if s[0]=='.text');self.rdata=next(s for s in self.seg if s[0]=='.rdata')
    def file(self,va,n):
        for name,v,o,size in self.seg:
            if v<=va and va+n<=v+size:return o+(va-v)
        raise ValueError('non-mapped address '+hex(va))
    def va(self,o,n):
        for name,v,k,size in self.seg:
            if k<=o and o+n<=k+size:return v+o-k,name
        return None,'file'
    def word(self,va):return u(self.b,self.file(va,4))
    def part(self,va):
        for name,v,_,n in self.seg:
            if v<=va<v+n:return name
        return None
    def directory(self,n):return self.base+u(self.b,self.opt+96+n*8)

class Metadata:
    def __init__(self):self.events=defaultdict(Counter)
    def mark(self,a,n,k):self.events[a][k]+=1;self.events[a+n][k]-=1
    def seal(self):
        self.starts=[];self.labels=[];self.bytes=0;active=Counter();previous=0
        for at,changes in sorted(self.events.items()):
            if active:self.bytes+=at-previous
            active.update(changes);active=+active;previous=at;labels=frozenset(active)
            if not self.labels or self.labels[-1]!=labels:self.starts.append(at);self.labels.append(labels)
        del self.events
    def get(self,a,default=()):
        i=bisect_right(self.starts,a)-1
        return self.labels[i] if i>=0 else default
    def intersect(self,a,width):
        labels=set(self.get(a));i=bisect_right(self.starts,a)
        while i<len(self.starts) and self.starts[i]<a+width:labels.update(self.labels[i]);i+=1
        return labels

def eh(pe,frame_opens):
    """Inventory exact roles/metadata from PE records, not a guessed address band."""
    role=defaultdict(set); meta=Metadata(); b=pe.b
    def mark(a,n,k):
        pe.file(a,n);meta.mark(a,n,k)
    cfg=pe.directory(10); table=pe.word(cfg+64); count=pe.word(cfg+68);need(count==6870,'load-config length'); mark(table,4*count,'safe-rva-table')
    safe={pe.base+pe.word(table+4*i) for i in range(count)}
    for v in safe:role[v].add('safe-handler')
    _,v,k,n=pe.text;to=k+n
    ins={}
    for m in re.compile(rb'\x68....\x64\xa1\x00\x00\x00\x00',re.S).finditer(b,k,to):ins[v+m.start()-k]=u(b,m.start()+1)
    need(len(ins)==len(safe)==count and set(ins.values())==safe,'installer/lcfg mismatch')
    for a in ins:role[a].add('fs-installer')
    scopes={u(b,m.start()+3) for m in re.compile(rb'\x6a\xfe\x68....\x68....\x64\xa1\x00\x00\x00\x00',re.S).finditer(b,k,to)}
    for a in frame_opens:
        at=pe.file(a-5,5);need(b[at]==0x68,'frame scope field');scopes.add(u(b,at+1))
    sc=set()
    for a in scopes:
        j=0;mark(a,16,'eh4-header')
        while True:
            p=a+16+j*12; level,flt,body=struct.unpack_from('<III',b,pe.file(p,12));
            if not ((level==0xfffffffe or level<j) and v<=body<v+n and (not flt or v<=flt<v+n)):break
            mark(p,12,'eh4-scope')
            for x in (flt,body):
                if x:sc.add(x);role[x].add('eh4-target')
            j+=1
        need(j>0,'unresolved scope')
    _,rv,rd,rn=pe.rdata;nf=0;unwind=set();catch=set()
    for p in range(rd,rd+rn-3,4):
        if not 0x19930520<=u(b,p)<=0x19930522:continue
        nf+=1;a=rv+p-rd;mark(a,20,'funcinfo-header');cnt,um,nt,tb=struct.unpack_from('<4I',b,p+4)
        if cnt:mark(um,cnt*8,'unwind-record');unwind.update(pe.word(um+8*i+4) for i in range(cnt))
        if nt:mark(tb,20*nt,'try-record')
        for i in range(nt):
            nc,loc=struct.unpack_from('<II',b,pe.file(tb+20*i+12,8));mark(loc,nc*16,'catch-record');catch.update(pe.word(loc+16*i+12) for i in range(nc))
    unwind.discard(0)
    for a in catch:role[a].add('catch-target')
    for a in unwind:role[a].add('unwind-target')
    all_h=safe|sc|catch|unwind;need((nf,len(scopes),len(sc),len(unwind),len(catch),len(all_h))==(6869,9,16,14773,1457,23116),'exception record census')
    meta.seal()
    return role,meta,ins,{'safe_handlers':len(safe),'lcfg_table':hex(table),'fs_installers':len(ins),'exception_handlers':len(all_h),'eh4_scopes':len(scopes),'eh4_targets':len(sc),'funcinfo':nf,'catch_targets':len(catch),'unwind_targets':len(unwind),'metadata_bytes':meta.bytes,'handler_le32_sha':lekeys((v,) for v in all_h),'installer_le32_pairs_sha':lekeys(ins.items())}

def structural_rvas(pe):
    """Distinguish actual PE RVA fields from arbitrary integer + ImageBase equalities."""
    b=pe.b;fields={};base=pe.base
    def record(va,name):
        value=pe.word(va);dst=base+value if value else 0
        if dst:fields[pe.file(va,4)]=(dst,name)
        return dst
    opt=pe.opt+base;nd=pe.word(opt+92);need(nd==16,'data directory count')
    for off,name in ((16,'entry'),(20,'code-base'),(24,'data-base')):record(opt+off,name)
    for n in range(nd):record(opt+96+8*n,f'directory-{n}')
    q=u(b,60);hdr=q+24+struct.unpack_from('<H',b,q+20)[0]
    for j in range(struct.unpack_from('<H',b,q+6)[0]):record(base+hdr+40*j+12,'section-rva')
    import_dir=pe.directory(1);nr=0;names=0
    while True:
        desc=import_dir+20*nr;fs=struct.unpack_from('<5I',b,pe.file(desc,20))
        if not any(fs):break
        oft=record(desc,'import-ILT');record(desc+12,'import-DLL-name');ft=record(desc+16,'import-IAT');need(ft and fs[3],'import fields')
        for table,kind in ((oft,'ILT-name'),(ft,'IAT-name')):
            if not table:continue
            j=0
            while True:
                va=table+4*j;value=pe.word(va)
                if not value:break
                if not value & 0x80000000:
                    target=record(va,kind);pe.file(target,3);names+=1
                j+=1
        nr+=1
    root=pe.directory(2);seen=set();todo=[root];leaves=set()
    while todo:
        at=todo.pop()
        if at in seen:continue
        seen.add(at);n1,n2=struct.unpack_from('<HH',b,pe.file(at+12,4))
        for j in range(n1+n2):
            dest=pe.word(at+16+8*j+4)
            if dest & 0x80000000:todo.append(root+(dest&0x7fffffff));continue
            data=root+dest;payload=record(data,'resource-payload');size=pe.word(data+4);pe.file(payload,size);leaves.add(data)
    config=pe.directory(10);table=pe.word(config+64);count=pe.word(config+68)
    for j in range(count):record(table+4*j,'safe-handler')
    return fields,dict(fields=len(fields),import_descriptors=nr,import_name_fields=names,resource_directories=len(seen),resource_payloads=len(leaves))

def metadata_origins(root,pe,seeds):
    """Descriptor data contacts, not a getter/callback/registration execution grant."""
    w=root/'runs/sho-wave1-913311e/output/EngineTypes';fields=defaultdict(set);verified={}; binding=defaultdict(set); reg_roles=defaultdict(set)
    def bind(a,cell,lo,width):
        binding[a].add(cell)
        for v in range(lo,lo+width):fields[v].add(a)
    def known(a,pc,target,k):
        need(pe.word(pc)==target,'known metadata field');verified[(a,pc,target)]=k
    def exact(va,buf):
        p=pe.file(va,len(buf));return pe.b[p:p+len(buf)]==buf
    def creator(pc):
        off=pe.file(pc,5);need(pe.b[off]==232 and pc+5+struct.unpack_from('<i',pe.b,off+1)[0]==0x6f94a0,'descriptor creator field')
    for rr in tab(pinned(w/'members.tsv',W1['members.tsv'])):
        for field in ('key_push_va','key_ctor_call_va','writer_va','writer_call_va','map_load_va','insert_call_va','getter_va','setter_va','diagnostic_va','method_creator_call_va'):
            if rr[field]:reg_roles[num(rr[field])].add(field)
        if not rr['method_va']:continue
        a=num(rr['method_va']);
        if a not in seeds:continue
        desc=num(rr['methoddef_va']);g=num(rr['getter_va']);m=num(rr['method_creator_call_va']); bind(a,desc+4,desc,16);prefix=m-5-g
        prefixes={3:bytes.fromhex('6a0051'),10:bytes.fromhex('85c974148d41046a0050')}
        need(prefix in prefixes and exact(g,prefixes[prefix]+b'\x68') and pe.word(desc+4)==a,'descriptor primary origin');known(a,m-4,desc,'getter-primary');creator(m)
        if prefix==10:
            need(exact(m+5,bytes.fromhex('83c40cc333c0505068')) and exact(g+38,bytes.fromhex('83c40cc3')),'paired getter record');known(a,g+29,desc,'getter-secondary');creator(g+33)
    for name in ('slots.tsv','protocols.tsv'):
        for rr in tab(pinned(w/name,W1[name])):
            a=num(rr['target_va']);
            if a not in seeds:continue
            cell=num(rr['cell_va']);bind(a,cell,cell,4);need(pe.word(cell)==a,'slot origin')
            if name=='protocols.tsv':
                table=num(rr['table_va']);fld={'tp_as_number':48,'tp_as_sequence':52,'tp_as_mapping':56}[rr['table_field']];ptr=num(rr['type_va'])+fld
                need(pe.word(ptr)==table,'protocol parent field');
                if table==cell:known(a,ptr,cell,'protocol-table-parent')
    need(binding==seeds,'typed origin cells');return fields,verified,reg_roles

def data_windows(b,targets):
    for p in range(len(b)-3):
        dst=u(b,p)
        if dst in targets:yield p,dst

def origin_ok(src,value,entry,cells):return src is not None and value==entry and src in cells

PAT=re.compile(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f(?=[\x80-\x8f])')
def relative(b,k,end,va):
    for m in PAT.finditer(b,k,end):
        p=m.start();op=b[p];n=6 if op==15 else 5 if op in (232,233) else 2
        if p+n>end:continue
        disp=struct.unpack_from('<b' if n==2 else '<i',b,p+n-(1 if n==2 else 4))[0]
        src=va+p-k;yield src,n,src+n+disp

def fieldrole(op,ix,out,ins,pc,size,owner,target,body,starts,ops,mnemonic):
    """Only typed same-owner fields with exact source/target provenance are non-aliases."""
    if owner!=body:return None
    if ix==0 and op in ('BRANCH','CBRANCH') and out is None and ins[0]==['ram',target,4] and target in starts:return 'local-control'
    if op=='COPY' and mnemonic.startswith('F') and out==['register',4268,4] and ix==0 and ins==[['const',pc,4]] and target==pc and pc in starts:return 'self-fip'
    if op=='STORE' and ix==2 and out is None and ins==[['space','ram',0],['register',16,4],['const',pc+size,4]] and target==pc+size and target in starts and mnemonic=='CALL' and ops[-1][0] in ('CALL','CALLIND'):return 'own-call-continuation-field'
    return None

def window_role(src,end,old,trial,body,dst,typed):
    if old:
        pc,extent,owner=old
        if pc<src<pc+extent and owner:return 'embedded-old-owned'
        return 'prior-listed-start' if pc==src else 'embedded-old-unowned'
    if trial:
        pc,extent,owner=trial
        if owner==body and pc<src<pc+extent:return 'embedded-own-packet'
        if owner==body and src==pc and src+extent==end and dst in typed:return 'matched-local-control'
        return 'foreign-packet-carrier' if owner!=body else 'unresolved-own-boundary'
    return 'unlisted-source'

def run(args):
    root=args.root.resolve();r=root/'runs'; base=args.baseline.resolve(); need(base.name=='generated' and base.parent.parent==r and base.parent.name in BASES,'unsealed baseline')
    s,c,i,own=BASES[base.parent.name];need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha)==(s,c,i),'baseline identity');tr=r/'sho-gap-methods-913311e';ix=json.loads(pinned(tr/'trial/index.json',INDEX));need(ix['authorized'] is False and ix['rollback_verified'] is True and (ix['packets'],ix['seeds'],ix['image'],ix['gaps'])==(PACK,SEEDS,IMAGE,GAPS),'trial identity');idx=json.loads(pinned(base.parent/'INDEX.json',i));cat=json.loads(pinned(base/'generated.json',c));need(idx['integrity']['generated/generated.json']==c and (cat['files']['sites.tsv'],cat['inputs']['functions'],cat['inputs']['listing'])==(s,own,LIST),'catalog linkage');pe=PE(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)); b=pe.b
    def gen(k):return pinned(base/k,cat['files'][k])
    rs={num(a):d['ranges'] for a,d in ix['bodies'].items()}; zone=defaultdict(set)
    for a,ranges in rs.items():
        for lo,end in ranges:
            for v in range(lo,end):zone[v].add(a)
    seeds={num(r['entry']):set(map(num,r['cells'].split(','))) for r in tab(pinned(tr/'seeds.tsv',SEEDS))};need(seeds.keys()==rs.keys(),'seed/index partition');events=set()
    def emit(e,k,src,dst,decision,detail='-'):events.add((e,k,src,dst,decision,detail))
    for v,es in zone.items():
        if len(es)>1:
            for a in es:emit(a,'overlapping-bodies',v,v,'hold')
    for a,desc in ix['bodies'].items():
        if not (desc['complete'] and desc['contained']):emit(num(a),'incomplete-or-escaping',num(a),num(a),'hold')
    pk=defaultdict(dict); occupied=defaultdict(list);ctrl=defaultdict(set);starts=defaultdict(set)
    for line in pinned(tr/'trial/packets.jsonl',PACK).splitlines():
        a,(pc,size,m,ops),sel,h=json.loads(line);raw=bytes.fromhex(h);off=pe.file(pc,size);need(b[off:off+size]==raw and size==len(raw),'packet bytes');pk[a][pc]=(size,m,ops);starts[a].add(pc)
        for v in range(pc,pc+size):occupied[v].append((pc,size,a))
        for op,out,ins in ops:
            if op in ('BRANCH','CBRANCH','CALL') and ins and ins[0][0]=='ram':ctrl[pc].add(ins[0][1])
    need(sum(map(len,pk.values()))==ix['rows'],'packet count')
    for a,ranges in rs.items():
        if ix['bodies'][hex(a)]['complete']:need({x for pc,(n,_,_) in pk[a].items() for x in range(pc,pc+n)}=={x for lo,end in ranges for x in range(lo,end)},'packet/geometry')
    # Independent W39 label witness / seed cell binding (no privilege inferred).
    labels=defaultdict(set)
    for rr in tab(pinned(r/'sho-source-labels-913311e/labels.tsv',LABEL)):
        a=num(rr['target']);w=num(rr['witness']);k=(rr['source'],rr['role']);
        for e in zone.get(w,()):emit(e,'W39-witness-in-body',w,a,'hold','/'.join(k))
        for e in zone.get(a,()):
            if e==a and k in {('members','method'),('slots','slot'),('protocols','protocol')}:labels[a].add(w+4 if k==('members','method') else w)
            else:emit(e,'W39-other-label',w,a,'hold','/'.join(k))
    loc={num(rr['target']):rr['status'] for rr in tab(pinned(r/'sho-source-labels-913311e/checks/locations38.tsv',LOC))};need(all(loc.get(a)=='gap' for a in seeds),'W39 location')
    for a,cells in seeds.items():
        if cells!=labels[a]:emit(a,'registration-witness',a,a,'hold',','.join(map(hex,sorted(labels[a]))))
        for cell in cells:need(pe.word(cell)==a,'seed bytes');
    fields,verified,reg_roles=metadata_origins(root,pe,seeds);program=gen('program.cpp');ed=re.search(rb'std::array<CallEdge,(\d+)> edges\{\{\n(.*?)\}\};\n',program,re.S);need(ed,'call table');opens=[];nel=0;frames=set()
    for line in ed[2].splitlines():
        vals=line[1:-2].decode('ascii').split(',');pc,dst,resume=map(num,vals[:3]);nel+=1
        for kind,v in [('old-edge',pc),('old-callee',dst),('old-resume',resume)]+([('old-frame-limit',num(vals[5])),('old-frame-partner',num(vals[6]))] if len(vals)>3 else []):
            for a in zone.get(v,()):emit(a,kind,pc,v,'hold')
        if len(vals)>3:
            frames.update((pc,dst,resume,num(vals[5]),num(vals[6])))
            if vals[3]=='FrameAction::open':opens.append(pc)
    need(nel==int(ed[1]),'edge count'); role,meta,install,eh_stats=eh(pe,opens)
    for v in frames:role[v].add('typed-frame-field')
    for v,classes in reg_roles.items():role[v].update('registration-'+k for k in classes)
    # Separately bound process entry, zero TLS callback vector, both C init slots,
    # complete signed C++ constructor range, and each present PE directory (all inert).
    dirs={n:(u(b,pe.opt+96+8*n),u(b,pe.opt+100+8*n)) for n in range(16)}
    need({n for n,(v,z) in dirs.items() if v or z}=={1,2,9,10,12},'unknown PE directory')
    for n,(v,z) in dirs.items():
        if not v:continue
        address=pe.base+v;pe.file(address,z)
        for t in zone:
            if address<=t<address+z:
                for a in zone[t]:emit(a,'PE-directory-extent',address,t,'hold',str(n))
    pe_entry=pe.base+u(b,pe.opt+16);role[pe_entry].add('image-entry');tls=pe.directory(9);tv=pe.word(tls+12);need(pe.word(tv)==0,'TLS callback set')
    ctor={pe.word(v) for v in range(0x8a4a48,0x8a68d0,4)}-{0};need(len(ctor)==1301,'constructor roots');init=tuple(pe.word(v) for v in range(0x8a68d4,0x8a68e0,4));need(init==(0,0x694ec8,0x6958aa),'initializer fields')
    for v in ctor:role[v].add('constructor')
    for v in init[1:]:role[v].add('C-initializer')
    for rr in tab(gen('switches.tsv')):
        pc=num(rr['pc']);targets=list(map(num,rr['targets'].split(',')));targets.extend(num(rr[k]) for k in ['pc','cmp','ja','default','owner','table']);
        for v in targets:
            for a in zone.get(v,()):emit(a,'old-switch-field',pc,v,'hold')
    for a in zone:
        for k in sorted(set(role.get(a,())).union(meta.get(a,()))):
            for entry in zone[a]:emit(entry,'old-role',a,a,'hold',k)
    # Signed owner ranges distinguish listed bytes from a proven enclosing owner.
    owner_export=pinned(base.parent/'export/functions.tsv',own);og={};old_covered={};interest=sorted(zone);ext=sorted({n[1] for body in pk.values() for _,_,ops in body.values() for _,out,ins in ops for n in [out,*ins] if n and n[0] in ('const','ram') and pe.part(n[1])=='.text' and n[1] not in zone});external_owner=defaultdict(set)
    for rr in tab(owner_export):
        entry=num(rr['entry_va']);og[entry]=rr['thunk']=='1'
        for span in rr['inclusive_ranges'].split(';'):
            lo,hi=map(num,span.split('-'));p=bisect_left(interest,lo)
            while p<len(interest) and interest[p]<=hi:
                old_covered[interest[p]]=entry;p+=1
            p=bisect_left(ext,lo)
            while p<len(ext) and ext[p]<=hi:external_owner[ext[p]].add(entry);p+=1
    for v,owner in old_covered.items():
        for a in zone[v]:emit(a,'existing-owner-byte',owner,v,'hold')
    # Every file-offset LE32 window, without alignment, section or pointer heuristics.
    rva_fields,rva_stats=structural_rvas(pe);rva_words=[];seen=defaultdict(set); wordcount=0;seen_metadata=set()
    for p,dst in data_windows(b,zone.keys()|fields.keys()|{v-pe.base for v in zone}):
        addr,sec=pe.va(p,4);src=p if addr is None else addr
        if dst+pe.base in zone:
            typed=rva_fields.get(p)
            if typed:need(typed[0]==dst+pe.base,'PE RVA field identity')
            for a in zone[dst+pe.base]:
                rva_words.append((a,p,src,sec,dst,dst+pe.base,typed[1] if typed else 'numeric-only'))
                if typed:emit(a,'typed-RVA',src,dst+pe.base,'hold',typed[1])
        for a in fields.get(dst,()):
            kind=verified.get((a,addr,dst));emit(a,'registration-metadata-word',src,dst,'observed' if kind else 'hold',(kind or 'unbound')+';'+sec+'@file:'+hex(p))
            if kind:seen_metadata.add((a,addr,dst))
        for a in zone.get(dst,()):
            good=origin_ok(addr,dst,a,seeds[a]);detail=sec+'@file:'+hex(p)
            if 'safe-rva-table' in meta.get(src,()) and src%4==0:detail+=';rva-handler:'+hex(pe.base+dst);need('safe-handler' in role.get(pe.base+dst,()),'rva meaning')
            emit(a,'absolute-word',src,dst,'allowed' if good else 'hold',detail)
            if good:seen[a].add(src)
            wordcount+=1
    need(seen==seeds and seen_metadata==verified.keys(),'missing raw registration input')
    _,text,k,n=pe.text;windows=[(src,sz,dst) for src,sz,dst in relative(b,k,k+n,text) if dst in zone];interesting=sorted({v for src,sz,_ in windows for v in range(src,src+sz)}|set(install));old_sources={};iown=defaultdict(list);old_rows=0;prior_gaps=gen('gaps.tsv');need(sha(prior_gaps)==GAPS,'gaps identity');gaprec={(num(rr['start']),num(rr['end_exclusive'])):rr['sha256'] for rr in tab(prior_gaps)}
    for rr in tab(pinned(tr/'seeds.tsv',SEEDS)):
        a=num(rr['entry']);lo=num(rr['gap']);en=num(rr['end']);need((lo,en) in gaprec and sha(b[pe.file(lo,en-lo):pe.file(lo,en-lo)+en-lo])==gaprec[lo,en],'old gap bytes')
    # Signed old site plus byte container for each source / installer.
    sitepath=base/'sites.tsv';h=hashlib.sha256();krow=0;sorted_z=sorted(zone)
    with sitepath.open('rb') as f:
        hdr=f.readline();h.update(hdr);need(hdr==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','site schema')
        zix=0
        for line in f:
            h.update(line);old_rows+=1;va,nn,no,ownr,m,kind,tgt,reason=line.rstrip(b'\n').split(b'\t');pc=num(va);size=int(nn);end=pc+size
            if tgt and tgt.startswith(b'0x'):
                dest=num(tgt)
                for a in zone.get(dest,()):emit(a,'old-site-target',pc,dest,'hold',kind.decode())
            if end in zone:
                genuine_cut=(kind,m)==(b'ret',b'RET')
                for a in zone[end]:emit(a,'old-boundary',pc,end,'observed' if genuine_cut else 'hold',m.decode()+':'+kind.decode())
            while zix<len(sorted_z) and sorted_z[zix]<end:
                v=sorted_z[zix];zix+=1
                if v>=pc:
                    for a in zone[v]:emit(a,'listed-byte',pc,v,'hold')
            while krow<len(interesting) and interesting[krow]<end:
                q=interesting[krow];krow+=1
                if q>=pc:
                    owner=num(ownr) if ownr else 0;old_sources[q]=(pc,size,owner)
                    if q in install and owner:iown[owner].append(q)
    need(h.hexdigest()==s and old_rows==1422697,'sites seal/census')
    # Each trusted carrier must fit a signed owner range in its entirety;
    # a listed-but-unowned row or an ignored foreign packet is not such a carrier.
    byowner=defaultdict(set)
    for src,(pc,width,owner) in old_sources.items():
        if owner:byowner[owner].add((pc,pc+width-1))
    for rr in tab(owner_export):
        owner=num(rr['entry_va'])
        if owner not in byowner:continue
        ranges=[tuple(map(num,pair.split('-'))) for pair in rr['inclusive_ranges'].split(';')]
        for l,h in byowner.pop(owner):need(any(x<=l<=h<=y for x,y in ranges),'unbound prior owner carrier')
    need(not byowner,'missing carrier owner')
    for src,sz,dst in windows:
        for a in zone[dst]:
            ts=occupied.get(src,());cls=window_role(src,src+sz,old_sources.get(src),ts[0] if len(ts)==1 else None,a,dst,ctrl.get(src,set()) & starts[a]);decision='observed' if cls in ('embedded-old-owned','embedded-own-packet','matched-local-control') else 'hold'
            carrier=old_sources.get(src) or (ts[0] if len(ts)==1 else None)
            if cls=='embedded-old-owned' and not all(v in old_sources and old_sources[v][2]==carrier[2] for v in range(src,src+sz)):cls='crosses-prior-owner-boundary';decision='hold'
            if cls=='embedded-own-packet' and not all(len(occupied.get(v,()))==1 and occupied[v][0][2]==a for v in range(src,src+sz)):cls='crosses-packet-boundary';decision='hold'
            extra=';'.join(map(hex,carrier)) if carrier else '-';p=pe.file(src,sz);emit(a,'relative-window',src,dst,decision,cls+';'+extra+';raw='+b[p:p+sz].hex())
    regfile=base.parent/'export/indexed/sho.text.jsonl.gz.registers.tsv';reg={r['name']:(num(r['offset']),int(r['bytes'])) for r in tab(pinned(regfile,REGS))};need(reg['FPUInstructionPointer']==(4268,4) and reg['ESP']==(16,4),'register identity')
    # Exact range intersection for RAM spans as opposed to constants (not byte spans).
    sorted_fields=sorted(fields)
    def hits(space,v,width,table,keys):
        found=set(table.get(v,()))
        if space=='ram' and width>1:
            ix=bisect_left(keys,v+1)
            while ix<len(keys) and keys[ix]<v+width:found.update(table[keys[ix]]);ix+=1
        return found
    fip_refs={}
    def nodes(pc,size,ops,source,mnemonic):
        for ordinal,(op,out,ins) in enumerate(ops):
            if source and op in ('CALLIND','BRANCHIND'):emit(source,'indirect-transfer',pc,pc,'hold',op)
            for idx,node in [(-1,out),*enumerate(ins)]:
                if not node or node[0] not in ('const','ram'):continue
                space,v,width=node
                span=1 if idx==0 and op in ('BRANCH','CBRANCH','CALL') else width
                for a in hits(space,v,span,fields,sorted_fields):
                    relation=verified.get((a,pc+1,v))
                    known=bool(not source and relation in ('getter-primary','getter-secondary') and mnemonic=='PUSH' and size==5 and ordinal==idx==0 and out and out[0]=='unique' and out[2]==4 and ops==[['COPY',out,[['const',v,4]]],['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],['STORE',None,[['space','ram',0],['register',16,4],out]]])
                    emit(a,'typed-registration-metadata',pc,v,'observed' if known else 'hold',(relation if known else 'unbound')+f';{op}:{idx}:{space}:{width};ord={ordinal}')
                for a in hits(space,v,span,zone,sorted_z):
                    f=fieldrole(op,idx,out,ins,pc,size,source,v,a,starts[a],ops,mnemonic);extra=''
                    if f=='self-fip':
                        witness=fip_refs.get((mnemonic,size,ordinal))
                        if witness is None:f=None
                        else:extra=';old-self-template='+hex(witness)
                    if f=='own-call-continuation-field':
                        if ordinal!=len(ops)-2:f=None
                        else:extra=';tail='+ops[-1][0]
                    emit(a,'typed-body',pc,v,'observed' if f else 'hold',f'{f or "other-contact"};{op}:{idx}:{space}:{width};src={hex(source) if source else "prior"};ord={ordinal}'+extra)
                if source:
                    direct=op=='CALL' and idx==0 and space=='ram';branch=op in ('BRANCH','CBRANCH') and idx==0 and space=='ram';localresume=op=='STORE' and idx==2 and v==pc+size and source in zone.get(v,());span=width if space=='ram' and not (direct or branch) else 1
                    kinds=set(role.get(v,()));mroles=meta.intersect(v,span)
                    if branch and v not in starts[source]:emit(source,'external-branch',pc,v,'hold',op)
                    if kinds:emit(source,'out-role',pc,v,'hold',','.join(sorted(kinds))+';'+op)
                    if mroles:emit(source,'out-eh-metadata',pc,v,'hold',','.join(sorted(mroles))+';'+op)
                    for owner in external_owner.get(v,()):
                        if owner in iown:emit(source,'callee-installer-owner' if direct and owner==v else 'other-installer-owner-contact',pc,v,'hold',op+';owner='+hex(owner)+';owned-installers:'+','.join(hex(x) for x in iown[owner]))
                    if direct and v not in og:emit(source,'nonentry-call',pc,v,'hold')
                    if direct and og.get(v):emit(source,'thunk-call',pc,v,'hold')
                    if direct and v in og and not og[v]:emit(source,'prior-nonthunk-call-field',pc,v,'observed','outgoing-only')
                    part=pe.part(v)
                    if part and part!='.text':emit(source,'mapped-nontext-operand',pc,v,'observed',part+';'+op+':'+str(idx)+':'+space+':'+str(width))
                    if text<=v<text+n and v not in zone and not (op in ('BRANCH','CBRANCH','CALL') and idx==0 and space=='ram') and not localresume:emit(source,'out-text-data',pc,v,'hold',op+':'+space)
    # SHA-bound compact lines. Parse only lines with at least one matching numeric typed
    # address or a ram span intersecting a candidate; the regex never authorizes a row.
    # Match exact field starts. A crossing RAM width is examined regardless of address.
    listing=base.parent/'export/indexed/sho.text.jsonl.gz';lh=hashlib.sha256();
    with listing.open('rb') as f:
        for chunk in iter(lambda:f.read(1024*1024),b''):lh.update(chunk)
    need(lh.hexdigest()==LIST,'listing seal');zc={str(v).encode() for v in zone.keys()|fields.keys()};pattern=re.compile(rb'\["(const|ram)",(\d+),(\d+)\]');old_typed=0;old_matches=0
    with gzip.open(listing,'rb') as f:
        for line in f:
            old_typed+=1
            if b'["COPY",["register",4268,4],[["const",' in line:
                pc,sz,m,ops=json.loads(line)
                for j,op in enumerate(ops):
                    if op==['COPY',['register',4268,4],[['const',pc,4]]]:fip_refs.setdefault((m,sz,j),pc)
            for mt in pattern.finditer(line):
                if mt[2] in zc or (mt[1]==b'ram' and mt[3]!=b'1' and (hits('ram',int(mt[2]),int(mt[3]),zone,sorted_z) or hits('ram',int(mt[2]),int(mt[3]),fields,sorted_fields))):
                    pc,size,m,ops=json.loads(line);nodes(pc,size,ops,None,m);old_matches+=1;break
    need(old_typed==old_rows,'listing census')
    for a,body in pk.items():
        for pc,(sz,m,ops) in body.items():nodes(pc,sz,ops,a,m)
    ev=sorted(events);held=defaultdict(set)
    for a,k,src,dst,ver,det in ev:
        if ver=='hold':held[a].add(k)
    possible=seeds.keys()-held.keys();out=roster(possible,rs);report={'authority':'no activation; candidate-side negative screen only','baseline':s,'catalog':c,'index':i,'trial_index':INDEX,'packets':PACK,'seeds':SEEDS,'image':IMAGE,'listing':LIST,'prior_gaps':GAPS,'owners':own,'label':LABEL,'registers':REGS,'pe_bytes':len(b),'absolute_windows':len(b)-3,'relative_windows_into_body':len(windows),'word_hits':wordcount,'typed_old_rows':old_typed,'typed_old_matching_rows':old_matches,'old_edges':nel,'trial_rows':ix['rows'],'source_entries':len(seeds),'signed_cells':sum(map(len,seeds.values())),'candidate_body_bytes':len(zone),'installer_owners':len(iown),'old_owned_installer_sites':sum(map(len,iown.values())),'standalone_candidate_pcs':len(possible),'held':len(held),'proposed':sha(out),'eh':eh_stats,'events':dict(sorted(Counter((k+'/'+ver) for _,k,_,_,ver,_ in ev).items()))}
    report['pe_directories']={str(n):[hex(pe.base+v),z] for n,(v,z) in dirs.items() if v};report['process_entry']=hex(pe_entry);report['tls_empty_vector']=hex(tv);report['constructor_roots']=len(ctor);report['typed_frame_role_addresses']=len(frames);report['w1_pins']=W1
    numeric=rows(('entry','file_offset','source','section','raw','plus_base','field'),((hex(a),hex(p),hex(v),sec,hex(raw),hex(t),kind) for a,p,v,sec,raw,t,kind in sorted(rva_words)));report['numeric_rva_count']=len(rva_words);report['numeric_rva_sha']=sha(numeric);report['structural_rvas']=rva_stats
    report['W39_locations']=LOC
    report['installer_owner_pairs_le32_sha']=lekeys((pc,old_sources.get(pc,(0,0,0))[2]) for pc in install);report['nonowned_installers']={hex(pc):{'handler':hex(h),'prior_listed':pc in old_sources,'old_pc':hex(old_sources[pc][0]) if pc in old_sources else None} for pc,h in install.items() if pc not in old_sources or not old_sources[pc][2]}
    if args.approved is not None:report['selected']=check_subset(args.approved.read_bytes(),args.approved_sha,out)
    evidence=rows(('entry','class','source','value','decision','details'),((hex(a),k,hex(src),hex(dst),ver,det) for a,k,src,dst,ver,det in ev));summary=rows(('entry','status','hold_reasons'),((hex(a),'hold' if a in held else 'candidate',';'.join(sorted(held.get(a,())))) for a in sorted(seeds)));report['evidence_sha']=sha(evidence);report['dispositions_sha']=sha(summary)
    holds=rows(('entry','reasons'),((hex(a),';'.join(sorted(held[a]))) for a in sorted(held)));report['held_sha']=sha(holds)
    if args.emit:
        dest=Path(__file__).resolve().parent
        for name,data in [('proposed.tsv',out),('contacts.tsv',evidence),('dispositions.tsv',summary),('held.tsv',holds),('numeric-rva.tsv',numeric),('counts.json',(json.dumps(report,indent=2,sort_keys=True)+'\n').encode('ascii'))]:
            path=dest/name
            if not path.exists() or path.read_bytes()!=data:path.write_bytes(data)
    print(json.dumps(report,sort_keys=True))

if __name__=='__main__':
    p=argparse.ArgumentParser(allow_abbrev=False);p.add_argument('--root',required=True,type=Path);p.add_argument('--baseline',required=True,type=Path)
    for a in ['baseline-sha','baseline-catalog-sha','baseline-index-sha']:p.add_argument('--'+a,required=True)
    p.add_argument('--approved',type=Path);p.add_argument('--approved-sha');p.add_argument('--emit',action='store_true');a=p.parse_args()
    try:need((a.approved is None)==(a.approved_sha is None),'incomplete approval');run(a)
    except (OSError,ValueError,KeyError,struct.error) as e:print('REFUSED:',e,file=sys.stderr);sys.exit(2)
