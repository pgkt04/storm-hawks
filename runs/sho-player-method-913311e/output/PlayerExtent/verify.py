"""W41 static attribution reader; it compares bytes and archived records, never instruction effects."""
import argparse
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

PE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTH = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
IDX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
BIND = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
USE = 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'
LAB = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
REF = '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'
LOC = '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'
W38 = ('8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26','6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64','808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5','42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
W40_S='b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'
W40_O='fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
W40_C='096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66'
W40_I='83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356'
W1='runs/sho-wave1-913311e/output'; W22='runs/sho-script-owners-913311e/export'; W39='runs/sho-source-labels-913311e'
H=b'entry\tname\tregistration\tslot\tdestination\tranges\n'
P=0x43d430; K=0x44ff10
# Source identities and observed bounds are verification anchors, not routing tables.
M={P:('player',0x88f750,0x8a4ee8,0x43d3b0,0x43d3a6,0x43d440,118,158),K:('cancelCallback',0x890070,0x8a5018,0x44fe20,0x44fe18,0x44ff20,59,99)}
COLLISIONS={0x687338:0x43d3e8,0x994348:0x43d3c9,0x99434c:0x43d3f9,0x994350:0x43d429,0x9956a8:0x44fe40,0x9956ac:0x44fe6b}
RESOLVED={0x994348:0x4a1602,0x99434c:0x4a1662,0x994350:0x4a16c2,0x9956a8:0x5462c2,0x9956ac:0x546372}
D=lambda x:hashlib.sha256(x).hexdigest()
h=lambda x:int(x,16)
u32=lambda b,i:struct.unpack_from('<I',b,i)[0]
SPACE=['space','ram',0]; SP=['register',16,4]; R=lambda n:['register',n,4]; C=lambda n:['const',n,4]; RAM=lambda n:['ram',n,4]

def need(v,msg):
    if not v: raise ValueError(msg)

def pin(path,sha):
    data=path.read_bytes(); need(D(data)==sha,'bad external digest '+str(path));return data

def tab(data): return list(csv.DictReader(io.StringIO(data.decode('ascii'),newline=''),delimiter='\t'))
def tsv(header,rows): return ('\t'.join(header.split())+'\n'+''.join('\t'.join(map(str,r))+'\n' for r in rows)).encode('ascii')
def approval(data,row):
    need(data in (H,H+row),'approval not an exact canonical empty/player subset');return data!=H

def canonical(e):
    n,r,s,d,*_=M[e];return f'{e:#x}\t{n}\t{r:#x}\t{s:#x}\t{d:#x}\t{d:08x}-{e+8:08x}\n'.encode('ascii')

class Image:
    def __init__(self,data):
        self.data=data;q=u32(data,60);need(data[:2]==b'MZ' and data[q:q+6]==b'PE\0\0L\x01','PE32 i386');opt=q+24;need(struct.unpack_from('<H',data,opt)[0]==267,'PE32 header');self.base=u32(data,opt+28);off=opt+struct.unpack_from('<H',data,q+20)[0];self.sections=[]
        for i in range(struct.unpack_from('<H',data,q+6)[0]):
            j=off+40*i;vs,rva,n,f=struct.unpack_from('<4I',data,j+8);self.sections.append((data[j:j+8].rstrip(b'\0').decode('ascii'),self.base+rva,vs,f,n))
    def raw(self,va,n,section):
        matches=[f+va-a for sec,a,vs,f,fs in self.sections if sec==section and a<=va and va+n<=a+min(vs,fs)];need(len(matches)==1,f'no unique backed {section} {va:#x}');p=matches[0];return self.data[p:p+n]
    def location(self,off):
        rows=[(sec,a+off-f) for sec,a,vs,f,fs in self.sections if f<=off<f+fs]; return rows[0] if len(rows)==1 else ('headers/unmapped',None)
    def word(self,va,sec): return u32(self.raw(va,4,sec),0)

def rel(raw,pc,n): return pc+len(raw)+int.from_bytes(raw[-n:],'little',signed=True)
def direct_call(pc,raw,ops):
    need(len(raw)==5 and raw[0]==232,'ordinary rel32 call literal');t=rel(raw,pc,4)
    need(ops==[['INT_SUB',SP,[SP,C(4)]],['STORE',None,[SPACE,SP,C(pc+5)]],['CALL',None,[RAM(t)]]],'CALL target, stored successor or role differs');return t

def push(pc,raw,ops,value):
    need(raw==b'\x68'+struct.pack('<I',value),'immediate PUSH bytes');tmp=ops[0][1];need(tmp[0]=='unique' and tmp[2]==4 and ops==[['COPY',tmp,[C(value)]],['INT_SUB',SP,[SP,C(4)]],['STORE',None,[SPACE,SP,tmp]]],'immediate PUSH role')

def allwords(im,allowed):
    hits=[]
    for hi in {struct.pack('<I',v)[2:] for v in allowed}:
        p=im.data.find(hi,2)
        while p>=0:
            v=u32(im.data,p-2)
            if v in allowed:
                sec,va=im.location(p-2);hits.append((p-2,sec,va,v))
            p=im.data.find(hi,p+1)
    return sorted(hits)

def register(im,e):
    n,r,s,d,lo,hi,*_=M[e];raw=im.raw(r,37,'.text');need(im.word(s,'.rdata')==r and 0x8a4a48<=s<0x8a68d0 and (s-0x8a4a48)%4==0,'CRT word');need(raw[0:16:5]==b'\x68\x68\x68\xb9' and raw[20:31:5]==b'\xe8\x68\xe8' and raw[35:]==b'\x59\xc3','root literal field order');ev,member,mod,obj,z=[u32(raw,i) for i in (1,6,11,16,26)];need(ev==e and im.raw(member,len(n)+1,'.rdata')==n.encode()+b'\0' and im.raw(mod,9,'.rdata')==b'BigWorld\0','module, member, wrapper');need(rel(raw[20:25],r+20,4)==0x65a6a0 and rel(raw[30:35],r+30,4)==0x694c8c,'two separate call fields');need(any(a+fs<=obj and obj+44<=a+vs for sec,a,vs,f,fs in im.sections if sec=='.data'),'receiver is not 44 zero-fill bytes');dead=im.raw(z,10,'.text');need(dead[:1]==b'\xb9' and u32(dead,1)==obj and dead[5]==233 and rel(dead[5:],z+5,4)==0x657370,'distinct cleanup');wrap=im.raw(e,9,'.text');need(wrap[:4] in (bytes.fromhex('8b442408'),bytes.fromhex('8b4c2408')) and wrap[4]==233 and rel(wrap[4:],e+4,4)==d,'backward wrapper');return member,mod,obj,z

def raw_calls_to(im,target):
    rows=[x for x in im.sections if x[0]=='.text'];need(len(rows)==1,'text section');sec,base,vs,off,size=rows[0];end=off+min(size,vs);p=off;found=set()
    while True:
        p=im.data.find(b'\xe8',p,end-4)
        if p<0:break
        va=base+p-off
        if rel(im.data[p:p+5],va,4)==target:found.add(va)
        p+=1
    return found

def exactly_one(callers,roots,where):
    need(len(set(roots))==len(roots) and set(roots)==callers,where+' calling-field set differs')

def family(im,root,fields,rows,ledger,typed):
    methods=[(i,x) for i,x in enumerate(tab(pin(root/W1/'BindingIndex/bindings_ext.tsv',BIND)),2) if x['kind']=='method'];bycall={h(x['registration_va'])+20:(i,x) for i,x in methods};exactly_one(fields,[h(x['registration_va'])+20 for _,x in methods],'W1');exactly_one(fields,ledger,'site ledger');exactly_one(fields,typed,'typed CALL token');result=[]
    for pc in sorted(fields):
        i,x=bycall[pc];r=pc-20;slot=h(x['crt_slot_va']);need(im.word(slot,'.rdata')==r,'family CRT root');raw=im.raw(r,37,'.text');need(raw[0:16:5]==b'\x68\x68\x68\xb9' and raw[20:31:5]==b'\xe8\x68\xe8' and raw[35:]==b'\x59\xc3','family literal order');t,member,module,obj,cleanup=[u32(raw,j) for j in (1,6,11,16,26)];need(t==h(x['target_va']) and im.raw(member,len(x['member'])+1,'.rdata')==x['member'].encode()+b'\0' and im.raw(module,len(x['module'])+1,'.rdata')==x['module'].encode()+b'\0','family name/module/entry');w,m,o,ws,sha=rows[pc];need(m=='CALL' and w==5 and direct_call(pc,raw[20:25],o)==h(x['registrar_va'])==0x65a6a0,'family call role');cl=im.raw(cleanup,10,'.text');need(rel(raw[30:35],r+30,4)==0x694c8c and cl[:1]==b'\xb9' and u32(cl,1)==obj and cl[5]==233 and rel(cl[5:],cleanup+5,4)==0x657370,'family cleanup shape');result.append((i,x['module'],x['member'],hex(slot),hex(r),hex(t),hex(member),hex(module),hex(obj),hex(cleanup),hex(pc),sha))
    return result

def spellings(im):
    sec,base,vs,off,fs=next(x for x in im.sections if x[0]=='.rdata');out={}
    for e,(n,*_) in M.items():
        p=off;needle=n.encode()+b'\0'
        while True:
            p=im.data.find(needle,p,off+min(vs,fs))
            if p<0:break
            out[base+p-off]=e;p+=1
    return out

def extra_descriptor(im,rows,gaps):
    out=[]
    for pc,dst,offset in ((0x65a6ac,0,12),(0x65a6b0,4,20),(0x65a6b7,0,16)):
        w,m,o,ws,sha=rows[pc];a=o[0][1];val=o[1][1];need(m=='MOV' and a[0]==val[0]=='unique' and o==[['INT_ADD',a,[C(offset),SP]],['LOAD',val,[SPACE,a]],['COPY',R(dst),[val]]],'descriptor field-source coordinate');out.append((hex(pc),'listed stack-displacement field',f'SP+{offset} -> {"EAX" if dst==0 else "ECX"}',im.raw(pc,w,'.text').hex(),sha))
    for pc,label,text in [(0x43d403,'member diagnostic',b'BigWorld.player: Expected an entity\n\0'),(0x44fe25,'format word',b'i\0'),(0x44fe3d,'control diagnostic',b'py_cancelCallback: Argument parsing error.\0')]:
        w,m,o,ws,sha=rows[pc];raw=im.raw(pc,w,'.text');v=u32(raw,1);push(pc,raw,o,v);need(m=='PUSH' and im.raw(v,len(text),'.rdata')==text,'method-specific rdata literal');out.append((hex(pc),label,hex(v),raw.hex(),sha));out.append((hex(v),label+' bytes',repr(text),text.hex(),D(text)))
    for pc,n,sec,role,value in [(0x8cabd8,4,'.rdata','descriptor first cell','0x65a750'),(0x8cabdc,4,'.rdata','descriptor second cell','0x6564c0'),(0x6564c0,17,'.text','unlisted literal prefix','API=0x3f5; +4 definition; +0x24 module'),(0x6564d1,5,'.text','unlisted direct field','0x6e9610')]:
        raw=im.raw(pc,n,sec);out.append((hex(pc),role,value,raw.hex(),D(raw)))
    for lo in (0x6564b6,*(v[4] for v in M.values()),*(e+9 for e in M)):
        g=gaps[lo];out.append((hex(lo),'unlisted interval (exclusive end)',g['end_exclusive'],'',g['sha256']))
    return out

def listing(root,watched,selected):
    folder=root/W22/'indexed';meta=json.loads(pin(folder/'index.json',IDX));need(meta['sha256']==PE and meta['language']=='x86:LE:32:default','export dialect');f='sho.text.jsonl.gz';files={k:pin(folder/k,v) for k,v in meta['artifacts'].items()};need(meta['artifacts'][f]==LIST and meta['artifacts'][f+'.widths']==WIDTH,'archived producer/selector digest');regs={(h(row['offset']),int(row['bytes'])):row['name'] for row in tab(files[f+'.registers.tsv'])};need([regs[k,4] for k in (0,4,8,16,24,644)]==['EAX','ECX','EDX','ESP','ESI','EIP'],'typed register roles');
    prefixes=b'|'.join(str(x).encode() for x in sorted({v//1000 for v in watched}));operand=re.compile(rb'\["(?:ram|const)",(?:'+prefixes+rb')\d{3},'); rows={};contacts=[];wx=0;cx=0;total=0
    for rec in tab(files[f+'.tsv']):
        base=h(rec['band_va']);a=int(rec['file_offset']);z=a+int(rec['compressed_bytes']);need(a==cx and int(rec['widths_offset'])==wx,'band offsets');part=files[f][a:z];need(D(part)==meta['bands'][rec['band_va']],'compressed band');data=gzip.decompress(part);count=data.count(b'\n');need(count==int(rec['instructions']),'listing cardinality');total+=count;w=int(rec['widths_bytes']);need(w==data.count(b'["space",'),'width selector density');starts=set()
        for v in selected:
            if v&~65535!=base:continue
            pat=f'[{v},'.encode();p=0 if data.startswith(pat) else data.find(b'\n'+pat)+1
            if p or data.startswith(pat):starts.add(p)
        for match in operand.finditer(data):starts.add(data.rfind(b'\n',0,match.start())+1)
        last=0; local=0
        for st in sorted(starts):
            en=data.index(b'\n',st)+1;line=data[st:en];pc,size,mn,ops=json.loads(line); local+=data.count(b'["space",',last,st);nw=line.count(b'["space",');ws=files[f+'.widths'][wx+local:wx+local+nw];last=en;local+=nw
            if pc in selected:need(pc not in rows,'repeated producer PC');rows[pc]=(size,mn,ops,ws.hex(),D(line))
            for j,(op,out,inputs) in enumerate(ops):
                for label,node in [('out',out)]+[(f'in{k}',v) for k,v in enumerate(inputs)]:
                    if node and node[0] in ('const','ram') and node[1] in watched:contacts.append((pc,j,op,label,*node))
        cx=z;wx+=w
    need(cx==len(files[f]) and wx==len(files[f+'.widths']) and total==1422697,'export tails');return rows,contacts

def registrar(im,rows,registers):
    evidence=[]
    for e,(member,mod,obj,z) in registers.items():
        n,r,s,d,*_=M[e]
        for a,role,v in [(r,'method',e),(r+5,'name',member),(r+10,'module',mod),(r+15,'receiver',obj),(r+20,'registrar',0x65a6a0),(r+25,'cleanup-target',z),(r+30,'separate-exit',0x694c8c),(z,'cleanup-receiver',obj),(z+5,'cleanup-jump',0x657370)]:
            w,m,o,ws,sha=rows[a];raw=im.raw(a,w,'.text');
            if role in ('method','name','module','cleanup-target'):need(m=='PUSH','root PUSH');push(a,raw,o,v)
            elif role.endswith('receiver'):need(m=='MOV' and raw==b'\xb9'+struct.pack('<I',v) and o==[['COPY',R(4),[C(v)]]],'receiver typed literal')
            elif role.endswith('jump'):need(m=='JMP' and len(raw)==5 and raw[0]==233 and rel(raw,a,4)==v and o==[['BRANCH',None,[RAM(v)]]],'cleanup jump literal')
            else:need(m=='CALL' and direct_call(a,raw,o)==v,'registration call')
            evidence.append((hex(e),hex(a),role,hex(v),raw.hex(),ws,sha))
    # Check the published typed *field syntax*, without any propagation through the calls.
    for a,by,offset,node,role in [(0x65a6b4,'894624',36,R(0),'module-field'),(0x65a6ca,'894628',40,R(0),'member-aux'),(0x65a6cd,'894604',4,R(0),'definition-name'),(0x65a6d7,'894e08',8,R(4),'definition-function'),(0x65a6da,'c7460c01000000',12,C(1),'definition-flags')]:
        w,m,o,ws,sha=rows[a];raw=im.raw(a,w,'.text');need(m=='MOV' and raw.hex()==by,'descriptor field bytes');addr=o[0][1];value=o[1][1];need(addr[0]==value[0]=='unique' and o==[['INT_ADD',addr,[R(24),C(offset)]],['COPY',value,[node]],['STORE',None,[SPACE,addr,value]]],'descriptor field typed operand');evidence.append(('',hex(a),role,hex(offset),raw.hex(),ws,sha))
    a=0x65a6d1;w,m,o,ws,sha=rows[a];raw=im.raw(a,w,'.text');tmp=o[0][1];v=u32(raw,2);need(raw[:2]==b'\xc7\x06' and m=='MOV' and len(raw)==6 and v==0x8cabd8 and o==[['COPY',tmp,[C(v)]],['STORE',None,[SPACE,R(24),tmp]]],'descriptor table word');evidence.append(('',hex(a),'descriptor-table',hex(v),raw.hex(),ws,sha));need(im.word(v,'.rdata')==0x65a750 and im.word(v+4,'.rdata')==0x6564c0,'descriptor table header/initializer');need(im.raw(0x6564c0,17,'.text')==bytes.fromhex('68f50300006a008d41048b49246a005051'),'init API 1013/definition/module fields');raw=im.raw(0x6564d1,5,'.text');need(raw[0]==232 and rel(raw,0x6564d1,4)==0x6e9610,'raw-only init call');return evidence

def graph(entry,rows,ledger,im):
    n,r,s,d,lo,hi,_,_=M[entry];out={};calls=[];stats=Counter();links={};details=[];exits=set();expected=range(d,entry+9)
    for pc in expected:
        if pc not in rows:continue
        w,m,o,ws,sha=rows[pc]; raw=im.raw(pc,w,'.text');sr=ledger[pc];need((sr[1],sr[2],sr[3],sr[4])==(str(w),str(len(o)),'',m),'baseline row/ownership differs');end=pc+w;flow=[v for v in o if v[0] in ('CALL','CALLIND','BRANCH','CBRANCH','BRANCHIND','RETURN','CALLOTHER')];t=None
        if not flow:
            need(sr[5:]==['native','',''],'nonordinary site');kind='next';succ=(end,)
        else:
            need(len(flow)==1 and o[-1]==flow[0],'nested transfer');op,output,nodes=flow[0];need(output is None,'transfer output')
            if op=='CALL':
                t=direct_call(pc,raw,o);need(m=='CALL' and sr[5:]==['stop',hex(t),'call-unowned-resume'],'ordinary call must retain target/old hold');kind='call';succ=(end,);calls.append((pc,t,end))
            elif op=='CALLIND':
                need(entry==K and m=='CALL' and raw==b'\xff\xd2' and nodes==[o[0][1]] and o[0]==['COPY',nodes[0],[R(8)]] and o[-2]==['STORE',None,[SPACE,SP,C(end)]] and sr[5]=='stop' and not sr[6] and sr[7]=='not-near-direct-call','computed call must stay unresolved');kind='callind-held';succ=();exits.add(pc)
            elif op in ('BRANCH','CBRANCH'):
                short=len(raw)==2 and (raw[0]==235 or 112<=raw[0]<=127);near=len(raw)==5 and raw[0]==233 or len(raw)==6 and raw[0]==15 and 128<=raw[1]<=143;need(short or near,'listed branch without literal field');t=rel(raw,pc,1 if short else 4);need(nodes[0]==RAM(t) and sr[5:]==['branch',hex(t),''],'branch type or numeric target');kind='jmp' if op=='BRANCH' else 'conditional';succ=(t,) if op=='BRANCH' else (end,t)
            else:
                need(op=='RETURN' and m=='RET' and raw==b'\xc3' and nodes==[R(644)] and sr[5:]==['ret','',''],'unknown terminal');kind='return';succ=();exits.add(pc)
        stats[kind]+=1;out[pc]=(w,len(o));links[pc]=succ;details.append((hex(entry),hex(pc),w,m,len(o),raw.hex(),ws,sha,kind,hex(t) if t is not None else '',','.join(map(hex,succ)),sr[5],sr[7]))
    pos=d
    for pc,(w,opcount) in out.items():need(pc==pos,'clipped/overlap/gap in body');pos+=w
    need(pos==entry+9 and out[entry][0]==4 and links[entry]==(entry+4,) and links[entry+4]==(d,),'not a complete backward body');missing={pc+out[pc][0] for pc in out if rows[pc][2][-1][0]=='CALLIND'};need(missing==(set() if entry==P else {0x44fe99,0x44feb3}),'unexpected held geometry');check_graph(entry,links,exits,missing);need([(pc,t) for pc,ss in links.items() for t in ss if t in (entry,d)]==[(entry+4,d)],'alternate lower/true entry');need(rows[lo-1][1]=='RET' and rows[lo-1][0]==1 and hi in rows,'outer fenced neighbors');return out,calls,stats,details

def check_graph(e,links,exits,expected_unreached=frozenset()):
    def closure(seeds,edges):
        todo=list(seeds);seen=set()
        while todo:
            a=todo.pop()
            if a in seen:continue
            need(a in links,'edge target is offcut or outside');seen.add(a);todo.extend(edges.get(a,()))
        return seen
    back=defaultdict(list)
    for src,ss in links.items():
        for t in ss:back[t].append(src)
    reached=closure([e],links);need(set(links)-reached==set(expected_unreached) and reached<=closure(exits,back),'stranded rows or no path to a structural terminal');return reached

def edge_records(program):
    matches=re.finditer(rb'^static constinit const std::array<CallEdge,([0-9]+)> edges\{\{\n(.*?)^\}\};$',program,re.M|re.S);m=next(matches,None);need(m is not None and next(matches,None) is None,'missing/duplicate edge roster');result={};last=-1
    for b in m[2].splitlines():
        edge=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(,FrameAction::[a-z_]+,[0-9]+,0x[0-9a-f]+,0x[0-9a-f]+)?\},',b);need(edge is not None,'unrecognized edge data row');pc,t,k=[int(x,16) for x in edge.groups()[:3]];need(pc>last,'duplicate or unsorted call site');last=pc;result[pc]=(t,k,edge[4] or b'')
    need(len(result)==int(m[1]),'declared call edge count');return result

def focal_edges(edges,watch,wanted):
    observed={pc:row for pc,row in edges.items() if pc in watch or row[0] in watch or row[1] in watch};need(observed==wanted,'unexpected call-edge source/target/resume in fenced region');return observed

def constructor_origins(root,im):
    base=root/'runs/sho-string-sentinels-913311e';index=json.loads(pin(base/'INDEX.json',W38[2]));facts=json.loads(pin(base/'checks/constructors.json',index['integrity']['checks/constructors.json']));need(facts['image']==PE and facts['sites_sha256']==W38[0] and facts['authorized'] is False and facts['dispatch_gate']=={'site':'0x694da1','reason':'offline:crt.constructor_dispatch'},'historical constructor gate');original=tab(pin(base/'checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'));out=[]
    for e,(n,r,s,*_) in M.items():
        ordinal=(s-0x8a4a48)//4;matches=[x for x in original if h(x['slot_va'])==s or h(x['root'])==r];need(len(matches)==1,'ambiguous constructor classification');row=matches[0];need(h(row['slot_va'])==s and h(row['root'])==im.word(s,'.rdata')==r and int(row['slot_index'])==ordinal and row['class']=='blocked-after-optional' and row['first_site']=='0x694bff','slot classification or first refusal');out.append((hex(e),ordinal,hex(s),hex(r),row['class'],row['first_site'],row['first_effect'],facts['dispatch_gate']['site'],facts['dispatch_gate']['reason']))
    return out

def source(root):
    exports=tab(pin(root/W1/'BindingIndex/bindings_ext.tsv',BIND));uses=tab(pin(root/W1/'ApiReach/sites.tsv',USE));labels=tab(pin(root/W39/'labels.tsv',LAB));refs=tab(pin(root/W39/'refs.tsv',REF));out=[];need(len(uses)==len(refs),'source link lengths')
    for e,(n,r,s,d,lo,hi,L,J) in M.items():
        matches=[(i,x) for i,x in enumerate(exports,2) if (x['module'],x['member'])==('BigWorld',n) or x['target_va']==hex(e)];need(len(matches)==1 and matches[0][0]==L,'one named registration');b=matches[0][1];need([b[x] for x in ('module','member','kind','target_va','registration_va','registrar_va','crt_slot_va','tp_new')]==['BigWorld',n,'method',hex(e),hex(r),'0x65a6a0',hex(s),''],'registration/export identity');labs=[(i,x) for i,x in enumerate(labels,2) if lo<=h(x['target'])<hi or x['scope']=='BigWorld' and x['name']==n];need(labs==[(J,{'source':'exports','line':str(L),'scope':'BigWorld','name':n,'role':'method','target':hex(e),'witness':hex(r)})],'competing/missing source label');seen=set();hist=Counter()
        for i,(x,ref) in enumerate(zip(uses,refs,strict=True),2):
            need(ref['source_line']==str(i),'W39 physical link skew');isname=(x['module'],x['member'])==('BigWorld',n);need(isname==(ref['export_line']==str(L))==(x['extended_target_va']==hex(e)),'name/target/source link disagreement');
            if not isname:continue
            need([x[k] for k in ('extended_kind','registration_va','W0_role','W0_candidate_va','W0_registrar_va')]==['method',hex(r),'method',hex(e),'0x65a6a0'],'source registration role');origin=x['origin'];hist[origin]+=1;need((origin=='W0' and x['spelling']=='BigWorld.'+n and int(x['member_offset'])==int(x['load_offset'])+3) or (origin=='dynamic_import' and x['spelling']=='__import__().'+n and int(x['member_offset'])==int(x['load_offset'])+9),'source spelling/coordinate');identity=tuple(x[k] for k in ('script','record_file_offset','member_offset'));need(identity not in seen,'duplicate source coordinate');seen.add(identity);out.append((hex(e),L,J,i,*[x[k] for k in ('script','record_file_offset','qualified_scope','candidate_phases','line','load_offset','member_offset','call_offset','origin','spelling')]))
        need(hist['W0']==int(b['direct_script_sites']) and hist==({'W0':119,'dynamic_import':1} if e==P else {'W0':6}),'direct/extended source counts')
    unknown=[];linked=[];byname={(r['module'],r['member']):(i,r) for i,r in enumerate(exports,2)};need(len(byname)==len(exports),'duplicate source binding key')
    for i,(x,ref) in enumerate(zip(uses,refs,strict=True),2):
        rec=byname.get((x['module'],x['member']));need(ref['export_line']==(str(rec[0]) if rec else ''),'nonfocal historical source misjoin')
        if rec:
            _,b=rec;need([b[k] for k in ('kind','target_va','tp_new','registration_va')]==[x[k] for k in ('extended_kind','extended_target_va','tp_new','registration_va')],'joined source roles differ');linked.append((b['kind'],h(b['target_va'])))
        else:
            need(x['extended_kind']==x['W0_role']=='unknown' and not any(x[k] for k in ('extended_target_va','registration_va','tp_new','W0_registrar_va','W0_candidate_va')),'unresolved source silently rebound');unknown.append((i,x['script'],x['qualified_scope'],x['line'],x['spelling'],x['extended_kind']));linked.append(('unknown',None))
    need(len(unknown)==1,'unresolved source cardinality');return labels,out,unknown,linked


def source_impact(linked,owners,selected):
    def status(role,v):
        if role=='unknown':return 'unresolved'
        if role=='type':return 'data'
        return 'entry' if v in owners or (selected and v==P) else 'not_entry'
    return {'reference_counts':dict(Counter(status(k,v) for k,v in linked)),'method_reference_counts':dict(Counter(status(k,v) for k,v in linked if k=='method'))}


def label_counts(oldloc,labels,owners,selected):
    base=Counter();forecast=Counter();keys=defaultdict(list)
    for x in labels:keys[h(x['target'])].append(x)
    need(set(oldloc)==set(keys),'location/label target domain')
    for v,loc in oldloc.items():
        historical=loc['status'];status='entry' if v in owners else historical
        need(historical not in ('entry','thunk') or v in owners,'historic label owner lost')
        new='entry' if selected and v==P else status
        for where,s in ((base,status),(forecast,new)):
            where['distinct-'+s]+=1;where['label-rows-'+s]+=len(keys[v])
            for x in keys[v]:where['role-'+x['source']+'-'+x['role']+'-'+s]+=1
    return {'base':dict(base),'projection':dict(forecast),'labels':len(labels),'targets':len(oldloc),'new_entry_labels':int(selected)}

def locations(band,targets):
    cases={};sym=None;inside=False;marker=None
    decl=re.compile(rb'Transfer ((?:orphan|fn|part)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\n')
    for lineno,line in enumerate(io.BytesIO(band),1):
        if marker is not None:
            need(re.fullmatch(rb'// guest '+hex(marker).encode()+rb' size=[0-9]+ ops=[0-9]+ kind=[a-z_]+\n',line) is not None,'case lacks matching guest marker');marker=None
        if line.startswith(b'Transfer '):
            m=decl.fullmatch(line);need(m and not inside,'invalid/overlapping physical body');sym=m[1].decode();continue
        if sym and not inside:
            need(line==b'switch(pc) {\n','missing switch');inside=True;continue
        if line==b'default: return stop(pc,"dispatch","unaligned instruction");\n':
            need(inside,'default outside switch');inside=False;sym=None;continue
        if line.startswith(b'case 0x') and line.endswith(b':\n'):
            v=int(line[5:-2],16)
            if v in targets:need(v not in cases and inside,'ambiguous physical case');cases[v]=(lineno,sym);marker=v
    need(marker is None and not inside and cases.keys()==targets,'missing physical cases or unclosed body');return cases


def block_fields(program,lo,hi,expected):
    arrays=re.finditer(rb'^static constinit const Block blocks\[\] = \{\n(.*?)^\};$',program,re.M|re.S);roster=next(arrays,None);need(roster is not None and next(arrays,None) is None,'missing/duplicate block roster');pat=re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},');actual=[];end=0
    for row in roster[1].splitlines():
        m=pat.fullmatch(row);need(m is not None,'unrecognized block record');a,b,o=map(lambda x:int(x,16),m.groups()[:3]);sym=m[4];need(end<=a<b,'unordered/overlapping blocks');end=b
        if a<hi and b>lo:actual.append((a,b,o,sym.decode()))
    need(actual==expected,'program block coverage/owner/true entry');return actual

def baseline(a,root):
    g=(root/a.baseline).resolve();s,c,i=a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha
    if s==W38[0]:need((s,c,i)==W38[:3] and g==(root/'runs/sho-string-sentinels-913311e/generated').resolve(),'not sealed W38');own=W38[3]
    else:need((s,c,i)==(W40_S,W40_C,W40_I) and g==(root/'runs/sho-backward-methods-913311e/generated').resolve(),'not named sealed W40');own=W40_O
    index=json.loads(pin(g.parent/'INDEX.json',i));catalog=json.loads(pin(g/'generated.json',c));files=catalog['files'];anchors=index['integrity'];need(anchors['generated/generated.json']==c and anchors['generated/sites.tsv']==files['sites.tsv']==s and [catalog['inputs'][k] for k in ('client','listing','functions')]==[PE,LIST,own],'baseline chain');need(index['input_sha256']==index['program']['image']==PE and index['program']['listing']==LIST and index['live_clearance'] is False,'wrong sealed original or clearance');return g,files,own

def static_inspect(a):
    root=a.root.resolve();g,files,own=baseline(a,root);image=Image(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',PE));approved=approval(pin(root/a.approved,a.approved_sha),canonical(P));registers={e:register(image,e) for e in M};labels,uses,unknown,linked=source(root);watched=set();selected=set();domains={};
    for e,(_,r,s,d,lo,hi,_,_) in M.items():
        watched.update(range(lo,hi));selected.update(range(lo-1,hi+1));member,mod,obj,z=registers[e];selected.update(range(r,r+37));selected.update([z,z+5]);
        for start,n,name in [(lo,hi-lo,'fenced-body'),(r,37,'registration'),(s,4,'slot'),(member,len(M[e][0])+1,'member'),(obj,44,'receiver'),(z,10,'cleanup')]:
            for v in range(start,start+n):domains[v]=(e,name)
    selected.update([0x687338,*range(0x65a6a0,0x65a6e7),*RESOLVED.values()]);selected.update(image.base+COLLISIONS[v] for v in RESOLVED)
    calls_to_registrar=raw_calls_to(image,0x65a6a0);selected.update(calls_to_registrar);spell=spellings(image);rows,allcontacts=listing(root,watched|set(spell)|{0x65a6a0},selected);contacts=[x for x in allcontacts if x[-2] in watched];typed_reg=[pc for pc,j,op,field,sp,val,w in allcontacts if val==0x65a6a0 and (op,field,sp,w)==('CALL','in0','ram',4)];names=[]
    spellrefs=allwords(image,set(spell));
    for va,e in sorted(spell.items()):
        member=registers[e][0];registered=va==member;r=M[e][1];wr=[where for off,sec,where,val in spellrefs if val==va];tr=[(pc,j,op,field,sp,w) for pc,j,op,field,sp,val,w in allcontacts if val==va];need(wr==([r+6] if registered else []) and tr==([(r+5,0,'COPY','in0','const',4)] if registered else []),'unbound competing spelling or altered reference');names.append((hex(e),hex(va),'registered spelling' if registered else 'suffix without observed reference',','.join(map(hex,wr)),','.join(hex(t[0]) for t in tr)))
    reg=registrar(image,rows,registers);hits=allwords(image,set(domains));bodyhits={(v,val) for _,sec,v,val in hits if domains[val][1]=='fenced-body'};need(bodyhits==set(COLLISIONS.items())|{(M[e][1]+1,e) for e in M},'foreign/missing raw body/fence contact');aliases=[]
    for off,sec,where,val in hits:
        e,role=domains[val];detail='raw metadata observation';res='';witness='';
        if role=='fenced-body' and where in COLLISIONS:
            if where==0x687338:
                w,m,o,ws,sha=rows[where];raw=image.raw(where,w,'.text');t=direct_call(where,raw,o);need(m=='CALL' and u32(raw,0)==val and t!=val,'overlapped call');detail='overlapping CALL encoding, not its target';witness=hex(t)
            else:
                resolved=image.base+val;src=RESOLVED[where];w,m,o,ws,sha=rows[src];need(m=='PUSH' and resolved in rows,'independent resolved-VA listed witness');push(src,image.raw(src,w,'.text'),o,resolved);detail='preserved data equality and separate resolved-VA literal; table role independently reviewed';res=hex(resolved);witness=hex(src)
        elif role=='fenced-body':detail='registration operand'
        aliases.append((hex(e),role,hex(off),sec,hex(where) if where is not None else '',hex(val),res,witness,detail))
    for e,(name,r,s,d,lo,hi,*_) in M.items():
        member,mod,obj,z=registers[e];expect={(s,r),(r+6,member),(r+16,obj),(z+1,obj),(r+26,z)};
        if e==K:expect.add((0x696532,0x89008c))
        need({(v,val) for _,sec,v,val in hits if domains[val][0]==e and domains[val][1]!='fenced-body'}==expect,'other incoming metadata word');
    sites=pin(g/'sites.tsv',files['sites.tsv']);ledger={};inbound=[];needed=set(rows)
    for e,(_,r,s,d,lo,hi,*_) in M.items():
        for pc in range(d,e+9):
            if pc in rows and rows[pc][1]=='CALL' and rows[pc][2][-1][0]=='CALL':needed.add(rows[pc][2][-1][2][0][1])
    player_targets={rec[2][-1][2][0][1] for pc,rec in rows.items() if M[P][3]<=pc<P+9 and rec[2][-1][0]=='CALL'};existing_calls={};ledger_reg=[]
    for b in io.BytesIO(sites):
        if not b.startswith(b'0x'):continue
        vals=b.rstrip(b'\n').split(b'\t');v=int(vals[0],16)
        if v in needed:need(v not in ledger,'duplicate site');ledger[v]=[x.decode() for x in vals]
        if vals[6] and int(vals[6],16) in watched:inbound.append((v,int(vals[6],16)))
        if vals[6]==b'0x65a6a0':need(vals[4:6]==[b'CALL',b'call'],'nonordinary registrar contact');ledger_reg.append(v)
        if vals[6] and int(vals[6],16) in player_targets and vals[5]==b'call':
            t=int(vals[6],16);need(vals[4]==b'CALL' and vals[3] and not vals[7] and int(vals[1])==5,'existing direct-call label');raw=image.raw(v,5,'.text');need(raw[0]==232 and rel(raw,v,4)==t,'existing direct-call relative field');existing_calls[v]=(t,v+5,int(vals[3],16))
    family_rows=family(image,root,calls_to_registrar,rows,ledger_reg,typed_reg)
    gapbytes=pin(g/'gaps.tsv',files['gaps.tsv']);gaps={h(x['start']):x for x in tab(gapbytes)}
    for lo,hi in [(0x6564b6,0x656560)]+[(lo,d) for n,r,s,d,lo,hi,*_ in M.values()]+[(e+9,v[5]) for e,v in M.items()]:
        gap=gaps[lo];raw=image.raw(lo,hi-lo,'.text');need(h(gap['end_exclusive'])==hi and int(gap['bytes'])==len(raw) and gap['sha256']==D(raw),'fence/descriptor-init gap changed')
        if lo!=0x6564b6:need(raw==b'\xcc'*(hi-lo),'padding bytes');
    detail=[];callsout=[];summ={};allbody={};callmap={};regv={r:e for e,(n,r,*_) in M.items()};refs=[];allowed_inbound=[]
    fields=pin(g/'functions.tsv',files['functions.tsv']);fnrows=tab(fields);owners={h(x['entry_va']):x for x in fnrows};export=tsv('entry_va name thunk name_source body_byte_count inclusive_ranges',([x[k] for k in ('entry_va','name','thunk','name_source','body_byte_count','inclusive_ranges')] for x in fnrows));need(D(export)==own,'physical baseline owner first six columns');
    for x in fnrows:
        for rg in x['inclusive_ranges'].split(';'):
            l,z=map(h,rg.split('-'));need(all(z<lo or l>=hi for n,r,s,d,lo,hi,*_ in M.values()),'pre-existing owner intersects fenced range')
    for e in M:
        body,calls,stats,ev=graph(e,rows,ledger,image);detail.extend(ev);allbody[e]=body;callmap[e]=dict((pc,t) for pc,t,k in calls);ops=sum(x[1] for x in body.values());size=sum(x[0] for x in body.values());need((len(body),ops,size)==((48,206,137) if e==P else (83,452,249)),'rows/bytes/ops');summ[hex(e)]={'rows':len(body),'ops':ops,'bytes':size,'roles':dict(stats),'body_sha256':D(image.raw(M[e][3],size,'.text'))};
        for pc,t,k in calls:
            need(t in owners and ledger[t][3]==hex(t) and k in body and pc in body and (e!=P or owners[t]['thunk']=='0'),'ordinary target/resume is not established');callsout.append((hex(e),hex(pc),hex(t),hex(k),owners[t]['name'],owners[t]['thunk'],ledger[pc][5],ledger[pc][7],rows[pc][4]));
    fossil=[]
    for store,numeric in COLLISIONS.items():
        e=domains[numeric][0];containing=[pc for pc,(w,k) in allbody[e].items() if pc<=numeric<pc+w];need(len(containing)==1,'unassigned fossil');pc=containing[0];sec='.rdata' if store in RESOLVED else '.text';obs=image.raw(store,4,sec)
        if store in RESOLVED:
            src=RESOLVED[store];resolution=image.base+numeric;row=rows[resolution];need(ledger[resolution][3]=='' and ledger[resolution][4]==row[1],'resolved label not a baseline unowned site');proof=f'{row[1]};prior-owner=blank';role='separate image-relative data witness';record_index=(store-0x993040)//4
        else:
            src=store;resolution=direct_call(store,image.raw(store,5,'.text'),rows[store][2]);proof='ordinary direct target, not four-byte word';role='opcode plus low three displacement bytes';record_index=''
        fossil.append((hex(e),hex(store),sec,obs.hex(),hex(numeric),hex(pc),numeric-pc,rows[pc][1],role,record_index,hex(resolution),proof,hex(src),image.raw(src,rows[src][0],'.text').hex(),rows[src][4]))
    for src,j,op,field,space,val,w in contacts:
        e=domains[val][0];body=allbody[e];m=rows[src][1] if src in rows else ''
        if src in body and field=='in0' and space=='ram' and w==4 and op in ('BRANCH','CBRANCH') and val in body:
            role='internal-edge';allowed_inbound.append((src,val))
        elif src in body and m=='CALL' and field=='in2' and op=='STORE' and space=='const' and w==4 and val==src+body[src][0] and val in body:role='stored-successor-coordinate'
        elif src in regv and regv[src]==val and field=='in0' and op=='COPY' and space=='const' and w==4:role='registered-target-literal'
        else:raise ValueError(f'unclassified typed contact at {src:#x} -> {val:#x}')
        refs.append((hex(e),hex(src),j,op,field,space,hex(val),w,role))
    need(sorted(allowed_inbound)==sorted(inbound),'baseline/producer direct-contact difference');
    # Every source identity in the complete W39 table is retained. Forecast only rows with possible changes in bands 43/44.
    oldloc={h(x['target']):x for x in tab(pin(root/W39/'checks/locations38.tsv',LOC))};scope={v for v,x in oldloc.items() if x['line'] and v>>16 in (0x43,0x44)};scope.update(set().union(*(b.keys() for b in allbody.values())));case_rows=[];case_map={};prog=pin(g/'program.cpp',files['program.cpp']);
    for e in M:
        band=f'bands/{e&~65535:08x}.cpp';near={v for v in scope if v>>16==e>>16};lookup=locations(pin(g/band,files[band]),near);body=allbody[e];d=M[e][3];old=f'orphan_{d:08x}';block_fields(prog,M[e][4],M[e][5],[(d,e+9,0,old)]);
        for v,(line,sym) in sorted(lookup.items()):
            if v in body:need(sym==old,'not enclosed by exact orphan');
            if v in oldloc:need((oldloc[v]['band'],oldloc[v]['line'])==(band,str(line)),'historical symbolic location moved in scoped band')
            nline=line;nsym=sym
            if approved and e==P:
                nline+=int(v>=d)+6*int(v>=e)
                if v in body:nsym=f'part_{d:08x}' if v<e else f'fn_{e:08x}'
            case_map[v]=(nline,nsym);case_rows.append((hex(v),band,line,sym,nline,nsym,';'.join(f"{x['source']}:{x['line']}:{x['role']}" for x in labels if h(x['target'])==v)))
    prior_edges=edge_records(prog);focal_edges(prior_edges,watched,{});need(prior_edges.get(0x687338)==(0x68b710,0x68733d,b''),'overlapped CALL is not a literal old ordinary triple');prior_by_target=defaultdict(list);old_to_targets={pc:(t,k,b'') for pc,(t,k,o) in existing_calls.items()};need(old_to_targets=={pc:row for pc,row in prior_edges.items() if row[0] in player_targets},'prior ordinary triple set differs');
    for pc,(t,k,o) in existing_calls.items():prior_by_target[t].append((pc,k,o))
    published=[]
    for t in sorted(player_targets):
        origins=prior_by_target[t];need(origins and all(o in owners for pc,k,o in origins),'no existing named ordinary caller');published.append((hex(t),len(origins),len({o for pc,k,o in origins}),hex(origins[0][0]),hex(origins[0][1]),hex(origins[0][2]),D(tsv('pc resume owner',((hex(pc),hex(k),hex(o)) for pc,k,o in origins)))))
    totals=label_counts(oldloc,labels,owners,approved);add=b'';gfadd=b''
    if approved:
        # Compare old ... new complete rows, not a permissive per-field delta.
        parts=[];p=0
        for v in allbody[P]:
            r=ledger[v].copy();orig=('\t'.join(r)+'\n').encode();i=sites.index(orig,p);need(i>0 and sites[i-1]==10,'baseline row boundary');parts.extend([memoryview(sites)[p:i]]);r[3]=hex(P)
            if v in callmap[P]:r[5],r[7]='call',''
            parts.append(('\t'.join(r)+'\n').encode());p=i+len(orig)
        parts.append(memoryview(sites)[p:]);expectsha=hashlib.sha256()
        for x in parts:expectsha.update(x)
        sitesha=expectsha.hexdigest();add=f'{P:08x}\tFUN_{P:08x}\t0\tDEFAULT\t137\t{M[P][3]:08x}-{P+8:08x}\n'.encode();gfadd=add[:-1]+b'\t48\t206\t0\n'
    else:sitesha=D(sites)
    def inserted(b,extra):
        if not extra:return b
        lines=b.splitlines(keepends=True);idx=next(i for i,row in enumerate(lines[1:],1) if row[:8]>extra[:8]);lines.insert(idx,extra);return b''.join(lines)
    expectown=inserted(export,add);expectgen=inserted(fields,gfadd)
    if a.post:
        need(own==W40_O,'an active post requires actual W40; W38 is preview only');post=(root/a.post).resolve();owners_path=(root/a.owners).resolve();actual=(root/'runs/sho-player-method-913311e').resolve();identity=(post==g and not approved and owners_path==g.parent/'export/functions.tsv');candidate=(post==actual/'generated' and owners_path==actual/'export/functions.tsv');need(identity or candidate,'post must be actual W41 or empty actual W40 identity');need(pin(owners_path,a.owners_sha)==expectown,'post export not exact baseline plus approved');need(pin(post/'sites.tsv',sitesha) and pin(post/'functions.tsv',D(expectgen))==expectgen,'post ledger or functions');need(pin(post/'gaps.tsv',D(gapbytes))==gapbytes,'changed gap map');
        postprog=(post/'program.cpp').read_bytes()
        actual_edges=edge_records(postprog);selected_edges={pc:(t,pc+5,b'') for pc,t in callmap[P].items()} if approved else {};focal_edges(actual_edges,watched,selected_edges);need(actual_edges==prior_edges|selected_edges,'nonfocal published call edge changed')
        for e in M:
            d=M[e][3];blocks=([(d,e,e,f'part_{d:08x}'),(e,e+9,e,f'fn_{e:08x}')] if approved and e==P else [(d,e+9,0,f'orphan_{d:08x}')]);block_fields(postprog,M[e][4],M[e][5],blocks)
            selectedcases={v:x for v,x in case_map.items() if v>>16==e>>16};band=f'bands/{e&~65535:08x}.cpp';need(locations((post/band).read_bytes(),set(selectedcases))==selectedcases,'post case or line forecast mismatch')
    reports={
        'body.tsv':tsv('entry pc size mnemonic ops bytes selector_widths_hex producer_line_sha256 role direct_target local_successors old_kind old_reason',detail),
        'registration.tsv':tsv('entry pc role value_or_offset bytes selector_widths_hex producer_line_sha256',reg),
        'descriptor.tsv':tsv('address role literal_or_coordinate bytes sha256',extra_descriptor(image,rows,gaps)),
        'historic-slots.tsv':tsv('entry ordinal slot registration W38_class W38_first_site W38_first_effect W38_gate W38_reason',constructor_origins(root,image)),
        'family.tsv':tsv('export_line module member slot root target name_va module_va receiver cleanup registrar_call producer_line_sha256',family_rows),
        'spellings.tsv':tsv('entry spelling_va class absolute_word_storages typed_source_starts',names),
        'uses.tsv':tsv('entry export_line label_physical_line source_line script record_file_offset scope candidate_phases script_line load_offset member_offset call_offset origin spelling',uses),
        'unresolved.tsv':tsv('source_line script scope script_line spelling role',unknown),
        'calls.tsv':tsv('entry pc t published_successor target_owner thunk baseline_kind baseline_reason producer_line_sha256',callsout),
        'qualified-callees.tsv':tsv('target prior_ordinary_sites prior_distinct_owners first_site first_resume first_owner ordered_caller_triples_sha256',published),
        'typed-contacts.tsv':tsv('entry source ordinal operation field space observed width role',refs),
        'raw-contacts.tsv':tsv('entry domain file_offset section storage_va exact_word separate_resolved_va corroborating_field_or_call_target observation',aliases),
        'collisions.tsv':tsv('entry storage_va section raw_4_bytes numeric_word containing_body_site offset_in_site containing_mnemonic field_role index_from_993040 distinct_address distinct_address_role witness_site witness_bytes witness_producer_sha256',fossil),
        'cases.tsv':tsv('va band baseline_line baseline_symbol projected_line projected_symbol source_keys',case_rows)}
    return reports,dict(baseline_sites=D(sites),baseline_owners=D(export),owner_sha256=D(expectown),generated_functions_sha256=D(expectgen),sites_sha256=sitesha,methods=summ,approval_rows=int(approved),labels=totals,source_links_before=source_impact(linked,owners,False),source_links_after=source_impact(linked,owners,approved),registrar_fields=len(family_rows),post_checked=bool(a.post),runtime_authorized=False)

def main():
    p=argparse.ArgumentParser(allow_abbrev=False,description=__doc__)
    for key in ('root','baseline','approved'):p.add_argument('--'+key,required=True,type=Path)
    for key in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):p.add_argument('--'+key,required=True)
    for key in ('post','owners'):p.add_argument('--'+key,type=Path)
    p.add_argument('--owners-sha');p.add_argument('--emit',type=Path);p.add_argument('--compare',type=Path);p.add_argument('--table');a=p.parse_args();need(all((a.post,a.owners,a.owners_sha)) or not any((a.post,a.owners,a.owners_sha)),'partial post tuple');art,summary=static_inspect(a);summary['evidence_sha256']={k:D(v) for k,v in art.items()};
    if a.table:
        need(not a.emit and not a.compare,'a single table cannot also emit or compare the full packet');sys.stdout.buffer.write(art[a.table]);return
    def artifact_name(k):
        if k=='qualified-callees.tsv':return 'qualified-callees-W40.tsv' if a.baseline_sha==W40_S else 'qualified-callees.tsv'
        if k=='cases.tsv' and not summary['approval_rows']:return 'cases-empty.tsv'
        return k
    if a.emit:
        for k,v in art.items():
            path=a.emit/artifact_name(k)
            if path.exists():need(path.read_bytes()==v,'refusing to overwrite existing differing evidence: '+k)
            else:
                with path.open('xb') as f:f.write(v)
    if a.compare:
        for k,v in art.items():need((a.compare/artifact_name(k)).read_bytes()==v,'evidence changed: '+k)
    print(json.dumps(summary,sort_keys=True,indent=2))

if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,OSError,IndexError,StopIteration,struct.error) as ex:sys.exit('REFUSE: '+str(ex))
