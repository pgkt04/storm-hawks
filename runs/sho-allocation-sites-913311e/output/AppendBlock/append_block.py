"""Read-only W25 append-site proof: inert PE bytes, listing shapes and graph edges only."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from dataclasses import dataclass, replace
from pathlib import Path


IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
EXP = 'runs/sho-script-owners-913311e/export/'
INDEXED = EXP + 'indexed/sho.text.jsonl.gz'
W18 = 'runs/sho-lifetime-913311e/'
W21 = 'runs/sho-app-edges-913311e/output/'
W23 = 'runs/sho-data-ops-913311e/'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    EXP+'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    INDEXED: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    INDEXED+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    INDEXED+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    INDEXED+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    W18+'approved.tsv': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    W18+'output/NewGuard/per_site.tsv': '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',
    W18+'output/NewWitness/witness.tsv': 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',
    W21+'VectorFrame/Result.md': '09c5d83592fba8f75cba74a4d919946ebc839cc1e1d04bed469e781c56a4a7e9',
    W21+'VectorReview/Result.md': '4260a3bbe6bc88e0e7453bd13319867a9a345ab311068b0da54ac2d84be9bba8',
    W23+'INDEX.json': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    W23+'generated/sites.tsv': '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
    W23+'generated/services.tsv': '51e63c6f75f3d1b682541070ffeee385ed3f45eca55a18b723bc46e7d7d02f6e',
    W23+'checks/constructors.json': 'e3640fc9e4940c526431d8a7844a18b1221f6019bd426b4e09328b851122aaf7',
    W23+'checks/constructors.tsv': 'feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500',
    W23+'checks/startup.json': 'ea621e0f7be864224e45995c2e02ec576ded760b82a49748c0359208a52cf225',
    W23+'source/tools/lift/whole/vector_frame.hpp': 'f38422e12051ada706951825917a969af02ee5c1af4bcc6f56cf099c911182e9',
    W23+'generated/bands/00620000.cpp': '1f5b302a1447f722be6467d7b28748e5678679aaf4e2df63fc1445378e87fad4',
    W23+'generated/program.cpp': '127323c3f45de152c090d31100f75ee096090e5f11790367d0247b9d226fa67c',
    W23+'generated/operations/d.cpp': '740c96a830a9a326db0a3ca87271e0058671db4c140e08a964bf960aa2510b1a',
    W23+'generated/operations/5.cpp': 'b0be7f9b05d84db46cd5c1f3638497c8dc6c9b338731639cd644670ca1d1432a',
    W23+'generated/operations/8.cpp': 'cc380b56abf01ae98bd5651e62160c6e32d9d08b7a02b24c88d4f87bfe0c401c',
    'tools/offline/checkpoints.tsv': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}
OWNER, END = 0x6234c0, 0x6235e8
PUSH, CALL, RESUME, CLEAN, TEST, END_WINDOW = 0x623507, 0x62350f, 0x623514, 0x623516, 0x623519, 0x62351d
PROVIDER, SLOT, SIZE = 0x694fd8, 0x8a4690, 0x200
HOLDS = (0x895424, 0x5df29f, 0x897a23)
NAME = 'MSVCR80.dll!??2@YAPAXI@Z'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
DIRECT = re.compile(rb'\["(CALL|BRANCH|CBRANCH)",null,\[\["ram",([0-9]+),4\]')


class Rejected(ValueError):
    pass


def need(ok, why):
    if not ok:
        raise Rejected(why)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def pinned(root, name):
    data = (root/name).read_bytes()
    need(sha(data) == PINS[name], 'input digest: '+name)
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t', quoting=csv.QUOTE_NONE)


class Image:
    """File-backed section mapping; no loader, relocations, calls or DLLs."""
    def __init__(self, data):
        self.data = data
        h = struct.unpack_from('<I', data, 60)[0]
        o = h + 24
        need(data[:2] == b'MZ' and data[h:h+6] == b'PE\0\0\x4c\x01' and data[o:o+2] == b'\x0b\x01', 'PE32 i386')
        self.base = struct.unpack_from('<I', data, o+28)[0]
        need(self.base == 0x400000, 'base')
        n = struct.unpack_from('<H', data, h+6)[0]
        sec = o + struct.unpack_from('<H', data, h+20)[0]
        self.sections = []
        for i in range(n):
            s = sec+40*i
            virt, rva, raw, off = struct.unpack_from('<4I', data, s+8)
            self.sections.append((data[s:s+8].rstrip(b'\0'), rva, min(virt,raw), off, struct.unpack_from('<I', data,s+36)[0]))
        self.imp = struct.unpack_from('<II', data, o+104)
        need(struct.unpack_from('<II', data,o+184) == (0,0) and struct.unpack_from('<II',data,o+200) == (0,0), 'bound/delay directory')

    def at(self, va, n):
        rva = va-self.base
        found = [off+rva-lo for _,lo,size,off,_ in self.sections if lo<=rva and rva+n<=lo+size]
        need(len(found)==1 and found[0]+n<=len(self.data), 'missing/ambiguous file bytes '+hex(va))
        return self.data[found[0]:found[0]+n]

    def provider(self):
        addr, size = self.imp
        matches = []
        for i in range(0,size,20):
            ilt,stamp,forward,name,iat = struct.unpack('<5I', self.at(self.base+addr+i,20))
            if not any((ilt,stamp,forward,name,iat)):
                break
            if self.at(self.base+name,12) != b'MSVCR80.dll\0':
                continue
            need(ilt and iat and not stamp and not forward, 'unbound ordinary import')
            for j in range(65536):
                ref = int.from_bytes(self.at(self.base+ilt+j*4,4),'little')
                if not ref:
                    break
                if self.base+iat+j*4 == SLOT:
                    need(ref < 1<<31 and self.at(SLOT,4)==struct.pack('<I',ref), 'named ILT/IAT agreement')
                    symbol = b'??2@YAPAXI@Z\0'
                    need(self.at(self.base+ref+2,len(symbol))==symbol, 'scalar ordinary new name')
                    matches.append({'import':NAME,'slot':hex(SLOT),'descriptor_rva':hex(addr+i),
                                    'ilt_entry_rva':hex(ilt+j*4),'hint_name_rva':hex(ref)})
        need(len(matches)==1 and self.at(PROVIDER,6)==b'\xff\x25'+struct.pack('<I',SLOT), 'single direct provider')
        return matches[0]


@dataclass(frozen=True)
class Row:
    pc: int
    raw: bytes
    mnemonic: str
    ops: list
    widths: bytes


def reg(n,w=4): return ['register',n,w]
def tmp(n,w=4): return ['unique',n,w]
def const(n,w=4): return ['const',n,w]
def op(tag,dest,*args): return [tag,dest,list(args)]
RAM = ['space','ram',0]
EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI = map(reg,range(0,32,4))
DOWN = op('INT_SUB',ESP,ESP,const(4))


def flags(v):
    p,q,r = tmp(301056),tmp(301312,1),tmp(301568,1)
    return [op('INT_SLESS',reg(519,1),v,const(0)),op('INT_EQUAL',reg(518,1),v,const(0)),
            op('INT_AND',p,v,const(255)),op('POPCOUNT',q,p),op('INT_AND',r,q,const(1,1)),
            op('INT_EQUAL',reg(514,1),r,const(0,1))]


def add(dst,n):
    c = const(n)
    return [op('INT_CARRY',reg(512,1),dst,c),op('INT_SCARRY',reg(523,1),dst,c),op('INT_ADD',dst,dst,c)]+flags(dst)


def pushed(src,dst):
    return [op('COPY',dst,src),DOWN,op('STORE',None,RAM,ESP,dst)]


def direct(pc,target):
    return [DOWN,op('STORE',None,RAM,ESP,const(pc+5)),op('CALL',None,['ram',target,4])]


def rowspec(row,raw,mn,ops,side=b''):
    need((row.raw,row.mnemonic,row.ops,row.widths)==(raw,mn,ops,side),'bytes/typed graph/selectors '+hex(row.pc))


def witness_shape(start, target, size, jz):
    # These are literal records only; the arithmetic below is address/encoding arithmetic.
    c = start+8
    return [Row(start,b'\x68'+struct.pack('<I',size),'PUSH',pushed(const(size),tmp(544512)),b'\x08'),
            Row(start+5,b'\x83\xc7\x01','ADD',add(EDI,1),b''),
            Row(c,b'\xe8'+struct.pack('<i',target-(c+5)),'CALL',direct(c,target),b'\x08'),
            Row(c+5,b'\x8b\xe8','MOV',[op('COPY',EBP,EAX)],b''),
            Row(c+7,b'\x83\xc4\x04','ADD',add(ESP,4),b''),
            Row(c+10,b'\x85\xed','TEST',[op('COPY',reg(512,1),const(0,1)),op('COPY',reg(523,1),const(0,1)),
                 op('INT_AND',tmp(673280),EBP,EBP)]+flags(tmp(673280)),b''),
            Row(c+12,b'\x74'+struct.pack('<b',jz-(c+14)),'JZ',[op('CBRANCH',None,['ram',jz,4],reg(518,1))],b'')]


def witness(rows, start, target, size, jz):
    expect=witness_shape(start,target,size,jz)
    need(rows==expect,'push -> flag/EDI-only ADD -> E8 -> full EAX alias -> exact caller cleanup -> full alias TEST/JZ')
    return expect


def arrivals(start,end,call,resume,entries,targets,returns,words):
    need(not any(start<=a<end for a in entries),'owner ingress')
    need(not any(start<=d<end for _,d in targets),'literal target ingress')
    need(sorted((s,d) for s,d in returns if start<=d<end)==[(call,resume)],'foreign/missing protected resume')
    need(not words,'absolute VA dword at arbitrary byte offset')


def raw_rel(image,start,end):
    hits=[]
    for _,rva,size,off,ch in image.sections:
        if not ch & 0x20000000: continue
        va=image.base+rva
        for pattern,n,d in [(rb'(?=[\xe8\xe9])',5,4),(rb'(?=\x0f[\x80-\x8f])',6,4),(rb'(?=[\x70-\x7f\xe0-\xe3\xeb])',2,1)]:
            lo,hi=off,off+size-n+1
            if d==1: lo=max(lo,off+start-va-130);hi=min(hi,off+end-va+128)
            for m in re.compile(pattern).finditer(image.data,lo,hi):
                j=m.start(); pc=va+j-off
                target=pc+n+int.from_bytes(image.data[j+n-d:j+n],'little',signed=True)
                if start<=target<end: hits.append((pc,image.data[j:j+n],target))
    return hits


PATH_CALLS={0x6237e6:(0x6236e0,OWNER),0x623572:(OWNER,0x622070),0x6231f3:(0x623130,0x622070),
            0x622119:(0x622070,0x7b2480),0x62212f:(0x622070,0x7b2800),0x62214e:(0x622070,0x7b2800),
            0x6221b1:(0x622070,0x7b2800),0x6221f9:(0x622070,0x7b2800),0x622204:(0x622070,0x50aaa0)}
ROLE_SITES=set(PATH_CALLS)|{0x7b2495,0x7b2822,0x50aac3,0x62216d,0x62236c,0x62317e,0x623193,0x6231a4,
                          0x6234af,0x6234b3,PROVIDER,0x694fc6,*HOLDS,0x694da1,0x623e3e}
EXTRA_ROWS=ROLE_SITES|{0x62315c,0x62315e,0x623161,0x623164,0x623174,0x623183,0x6231e6,0x6231e9,0x6231ed,
                       0x6231ee,0x6231f0,0x6231f1,0x622153,0x622168,0x62216a,0x62216c,0x622172,0x622175,0x622179,0x62218a}


def owner_check(data):
    records=[]; intersect=[]; entries=[]
    for r in table(data):
        addr=int(r['entry_va'],16);entries.append(addr)
        if addr in (OWNER,PROVIDER): records.append((addr,r['thunk'],r['inclusive_ranges']))
        for part in r['inclusive_ranges'].split(';'):
            a,b=(int(x,16) for x in part.split('-'))
            if a<END and b>=OWNER:intersect.append((addr,a,b))
    need(intersect==[(OWNER,OWNER,END-1)] and records==[(OWNER,'0','006234c0-006235e7'),(PROVIDER,'1','00694fd8-00694fdd')],
         'overlapping/changed owner extent or provider thunk')
    return entries


def listing(root,image):
    widths=pinned(root,INDEXED+'.widths'); index=table(pinned(root,INDEXED+'.tsv'))
    regs={(int(r['offset'],16),int(r['bytes'])):r['name'] for r in table(pinned(root,INDEXED+'.registers.tsv'))}
    need([regs[(n,4)] for n in range(0,32,4)]=='EAX ECX EDX EBX ESP EBP ESI EDI'.split() and
         [regs[(x,1)] for x in (512,514,518,519,523)]==['CF','PF','ZF','SF','OF'], 'register identities')
    bands_needed={a & ~0xffff for a in EXTRA_ROWS|{OWNER}}
    addresses=re.compile(rb'\["(const|ram)",('+b'|'.join(str(a).encode() for a in range(PUSH,END_WINDOW))+rb'),([0-9]+)\]')
    refs=[];rows={};edges=[];length=0;packed_digest=hashlib.sha256();body=bytearray();side=bytearray();total=0
    with (root/INDEXED).open('rb') as f:
        for band in index:
            need(f.tell()==int(band['file_offset']) and length==int(band['widths_offset']),'noncontiguous indexed band')
            packed=f.read(int(band['compressed_bytes']));packed_digest.update(packed)
            data=gzip.decompress(packed);band_va=int(band['band_va'],16);w=length
            for m in DIRECT.finditer(data):
                total+=1;d=int(m[2]);
                if OWNER<=d<END or d==0x622070:
                    pos=data.rfind(b'\n',0,m.start())+2;pc=int(data[pos:data.index(b',',pos)])
                    edges.append((pc,m[1].decode('ascii'),d))
            for m in addresses.finditer(data):
                pos=data.rfind(b'\n',0,m.start())+2
                refs.append((int(data[pos:data.index(b',',pos)]),m[1].decode(),int(m[2]),int(m[3])))
            length+=int(band['widths_bytes'])
            if band_va not in bands_needed:continue
            for line in io.BytesIO(data):
                pc=int(line[1:line.index(b',')]);nw=line.count(b'["space",');ws=widths[w:w+nw];w+=nw
                if OWNER<=pc<END or pc in EXTRA_ROWS:
                    a,n,mn,ops=json.loads(line);need(pc not in rows and a==pc,'duplicate listing PC')
                    rows[pc]=Row(pc,image.at(pc,n),mn,ops,ws)
                    if OWNER<=pc<END: body.extend(line);side.extend(ws)
            need(w==length,'selector join')
        need(not f.read(1) and packed_digest.hexdigest()==PINS[INDEXED] and length==len(widths),'complete sealed listing')
    owner_sha=sha(image.at(OWNER,END-OWNER)+body+side)
    need(owner_sha=='a5bb8a74afc0e233748ba186b922a32788709e1e6a48e031bc4ee654cca77e1e' and total==216063,'W21 complete owner/typed control census')
    need(sorted((s,k) for s,k,d in edges if d==0x622070)==[(0x6231f3,'CALL'),(0x623572,'CALL')], 'append parent set')
    need(not any(OWNER<d<END and (not OWNER<=s<END or k=='CALL') for s,k,d in edges),'literal external owner-interior ingress')
    require_single_stored_resume(refs,CALL,RESUME)
    return rows,[(s,d) for s,k,d in edges],total,owner_sha


def require_single_stored_resume(refs,call,resume):
    need(refs==[(call,'const',resume,4)],'additional RAM/const address or missing resume word')


def ledger(path,digest,rows):
    found={};targets=[];returns=[];h=hashlib.sha256();previous=0
    with path.open('rb') as f:
        hdr=next(f);h.update(hdr);need(hdr.rstrip()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','ledger schema')
        for l in f:
            h.update(l);v,n,ct,o,m,k,d,why=l.rstrip(b'\r\n').split(b'\t');pc=int(v,16);length=int(n)
            need(pc>=previous and 1<=length<=15,'physical overlap or bad length');previous=pc+length
            if m==b'CALL' and PUSH<=previous<END_WINDOW:returns.append((pc,previous))
            if d and OWNER<=int(d,16)<END:targets.append((pc,int(d,16)))
            if pc not in rows: continue
            r=rows[pc];need((length,int(ct),m.decode())==(len(r.raw),len(r.ops),r.mnemonic),'physical/typed disagreement '+hex(pc))
            found[pc]=(int(o,16) if o else 0,k.decode(),int(d,16) if d else 0,why.decode())
    need(h.hexdigest()==digest and found.keys()==rows.keys(),'baseline digest or missing joined rows')
    cursor=OWNER
    for a in sorted(a for a in rows if OWNER<=a<END):
        need(a==cursor and found[a][0]==OWNER,'complete non-thunk ordinary owner');cursor+=len(rows[a].raw)
    need(cursor==END,'owner byte coverage')
    for r in witness_shape(PUSH,PROVIDER,SIZE,0x62352f):
        exp=('stop',PROVIDER,'call-thunk') if r.pc==CALL else ('branch',0x62352f,'') if r.pc==TEST+2 else ('native',0,'')
        need(found[r.pc]==(OWNER,*exp),'window classification '+hex(r.pc))
    need(found[PROVIDER]==(PROVIDER,'stop',0,'indirect-or-local-branch'),'import thunk not a grant')
    need(not any(OWNER<d<END and not OWNER<=s<END for s,d in targets),'foreign baseline owner-interior target')
    return found, targets, returns


def physical_switch(program,band,owner,start,end,starts):
    # A generated dispatch partition start is not an original direct branch. Refuse it
    # independently if a second partition could begin inside the witness.
    rx=rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&fn_([0-9a-f]+)\},$'
    cover=[]
    for m in re.finditer(rx,program,re.M):
        lo,hi,who,fn=(int(v,16) for v in m.groups())
        if lo<end and hi>start:cover.append((lo,hi,who,fn))
    need(cover==[(start,end,owner,owner)],'unexpected physical partition boundary')
    signature=('Transfer fn_%08x([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'%owner).encode()
    need(band.count(signature)==1,'unique generated dispatch function')
    block=band.split(signature,1)[1].split(b'\n}\n}',1)[0]
    switches=[int(pc,16) for pc in re.findall(rb'^case (0x[0-9a-f]+):$',block,re.M)]
    need(switches==starts and block.endswith(b'default: return stop(pc,"dispatch","unaligned instruction");'), 'dispatch starts/default')
    return block


def native_footprints(root,block):
    # Textual readback only. W23 supplements the W22 ADD graphs with an explicit AF write.
    src={c:pinned(root,W23+'generated/operations/'+c+'.cpp') for c in 'd58'}
    arith_flags={512,516,523,519,518,514}
    kernels=[(PUSH,'PUSH_d0c2eb326264bb66','0x200u,0x4u',{(16,4)},{(16,4)},set(),set(),{'store'}),
             (PUSH+5,'ADD_dfd62e4b60490364','0x1u,0x0u,0xffu',{(28,4)},{(28,4)},arith_flags,set(),set()),
             (RESUME,'MOV_86794c72352c632c','',{(0,4)},{(20,4)},set(),set(),set()),
             (CLEAN,'ADD_550b8d89abd783d6','0x4u,0x0u,0xffu,0x1u',{(16,4)},{(16,4)},arith_flags,set(),set()),
             (TEST,'TEST_8879cb03e5f70394','0x0u,0xffu,0x1u',{(20,4)},set(),arith_flags-{516},{516},set())]
    for a,name,args,reads,writes,flags,invalid,extra in kernels:
        line=('op_'+name+'(m,'+hex(a)+(','+args if args else '')+');').encode();need(block.count(line)==1,'W23 dispatch and actual operands')
        label=('void op_'+name+'(').encode();file=src[name.split('_')[1][0]];need(file.count(label)==1,'W23 kernel definition')
        body=file.split(label,1)[1].split(b'\n}',1)[0]
        gprs=lambda verb: {(int(n),int(w)) for n,w in re.findall(rb'\bs\.'+verb+rb'\(([0-9]+),([0-9]+)',body)}
        status=lambda verb: {int(n) for n in re.findall(rb'\bs\.'+verb+rb'\(([0-9]+)',body)}
        members={s.decode() for s in re.findall(rb'\bs\.([a-z_]+)\(',body)}
        need((gprs(b'reg'),gprs(b'put'),status(b'set_flag'),status(b'invalidate'))==(reads,writes,flags,invalid) and
             members==({'reg','retire'}|({'put'} if writes else set())|({'set_flag'} if flags else set())|({'invalidate'} if invalid else set())|extra),
             'emitted register/flag/RAM footprint '+hex(a))
        if a==PUSH:need(b's.store(s.reg(16,4),4,t0);' in body and b'const Word t0=p0;' in body,'W23 dword stack store')


def reachable(graph,start,cut=None):
    # Unlabelled graph only; no register values or branch predicates. Calls may return.
    seen=set();todo=[start]
    while todo:
        a=todo.pop()
        if a==cut or a in seen:continue
        need(a in graph,'noninstruction successor');seen.add(a);todo.extend(graph[a])
    return seen


def roles(rows,sites):
    graph={}
    for a,r in rows.items():
        if not OWNER<=a<END:continue
        tag,_,ins=r.ops[-1];out=[];owner,kind,target,why=sites[a]
        if tag in ('CBRANCH','BRANCH'):
            need(ins[0][0]=='ram' and ins[0][2]==4 and kind=='branch' and target==ins[0][1],'owner direct edge')
            out.append(target)
        if tag not in ('BRANCH','RETURN'):
            need(tag not in ('CALLIND','BRANCHIND') and (kind in ('branch','native','service','call') or a==CALL), 'unreviewed control/stop')
            out.append(a+len(r.raw))
        graph[a]=out
    all_nodes=reachable(graph,OWNER); frozen=reachable(graph,OWNER,CALL)
    need(CALL in all_nodes and 0x623572 in all_nodes and 0x623572 not in frozen,'allocation dominates old append call')
    need([(p,graph[p]) for p in (0x6234fc,0x62359f)]==[(0x6234fc,[0x6235ad,0x623502]),(0x62359f,[0x623502,0x6235a5])],'both incoming loop paths restart before PUSH')
    for pc,(own,target) in PATH_CALLS.items():
        need(sites[pc]==(own,'call',target,''),'typed path call class')
        rowspec(rows[pc],b'\xe8'+struct.pack('<i',target-(pc+5)),'CALL',direct(pc,target),b'\x08')
    for first,ofs in [(0x623565,20),(0x6231e6,16)]:
        a=first;addr=tmp(26112);x=tmp(94720);loc=tmp(30208)
        expect=[(b'\x8b\x46\x08','MOV',[op('INT_ADD',addr,ESI,const(8)),op('LOAD',x,RAM,addr),op('COPY',EAX,x)],b'\x04'),
                (bytes([0x8d,0x4c,0x24,ofs]),'LEA',[op('INT_ADD',loc,const(ofs),ESP),op('COPY',ECX,loc)],b''),
                (b'\x51','PUSH',pushed(ECX,tmp(267520)),b'\x08'),(b'\x6a\x01','PUSH',pushed(const(1),tmp(543488)),b'\x08'),
                (b'\x50','PUSH',pushed(EAX,tmp(267520)),b'\x08'),(b'\x8b\xce','MOV',[op('COPY',ECX,ESI)],b'')]
        for raw,mn,ops,ws in expect:rowspec(rows[a],raw,mn,ops,ws);a+=len(raw)
    # The second 0x200 push is the ordinary memset count, not another allocation or proof of initialization.
    rowspec(rows[0x62351d],b'\x68\x00\x02\x00\x00','PUSH',pushed(const(0x200),tmp(544512)),b'\x08')
    rowspec(rows[0x623522],b'\x6a\x00','PUSH',pushed(const(0),tmp(543488)),b'\x08')
    rowspec(rows[0x623524],b'\x55','PUSH',pushed(EBP,tmp(267520)),b'\x08')
    rowspec(rows[0x623525],bytes.fromhex('e8f61a0700'),'CALL',direct(0x623525,0x695020),b'\x08')
    rowspec(rows[0x623536],bytes.fromhex('896c2414'),'MOV',[op('INT_ADD',tmp(30208),const(20),ESP),op('COPY',tmp(41728),EBP),op('STORE',None,RAM,tmp(30208),tmp(41728))],b'\x04')
    for a,d in ((0x62315e,4),(0x623161,8),(0x623164,12)):
        rowspec(rows[a],bytes((0x89,0x5e,d)),'MOV',[op('INT_ADD',tmp(26112),ESI,const(d)),op('COPY',tmp(41728),EBX),op('STORE',None,RAM,tmp(26112),tmp(41728))],b'\x04')
    need(rows[0x62315c].raw==b'\x33\xdb' and op('INT_XOR',EBX,EBX,EBX) in rows[0x62315c].ops,'separate descriptor zero producer')
    rowspec(rows[0x623174],bytes.fromhex('6800020000'),'PUSH',pushed(const(SIZE),tmp(544512)),b'\x08')
    rowspec(rows[0x623183],b'\x8b\xf8','MOV',[op('COPY',EDI,EAX)])
    rowspec(rows[0x6231a4],bytes.fromhex('897c2410'),'MOV',[op('INT_ADD',tmp(30208),const(16),ESP),op('COPY',tmp(41728),EDI),op('STORE',None,RAM,tmp(30208),tmp(41728))],b'\x04')
    need(sites[0x7b2822]==(0x7b2800,'service',0,'') and sites[0x50aac3]==(0x50aaa0,'stop',0,'import:MSVCR80.dll!memmove_s') and
         sites[0x62216d]==(0x622070,'stop',0x694fc6,'call-thunk') and sites[0x62236c][1:]==('service',0x694fc6,''), 'release/forward-only roles')
    rowspec(rows[0x62216d],bytes.fromhex('e8542e0700'),'CALL',direct(0x62216d,0x694fc6),b'\x08')
    rowspec(rows[0x694fc6],bytes.fromhex('ff25a0468a00'),'JMP',[op('BRANCHIND',None,['ram',0x8a46a0,4])])
    need([rows[a].raw.hex() for a in (0x622153,0x622168,0x62216a,0x62216c,0x622172,0x622175,0x622179,0x62218a)]==
         ['8b4604','85c0','7409','50','83c404','8d54bd00','8d449d00','c20c00'], 'separate old-storage release path')
    return {'owner_instructions':len(graph),'nodes_with_calls_assumed_returning':len(all_nodes),'nodes_when_allocation_cut':len(frozen),
            'structural_dominance':'0x62350f dominates 0x623572 from 0x6234c0; no branch outcome or runtime reach inferred',
            'only_conditional_forward_role':['0x6237e6','0x623572','0x62212f','0x7b2822'],
            'independent_scaled_backing_producer':['0x622119','0x7b2495'],'other_parent_roles_unchanged':['0x62214e','0x6221b1','0x6221f9','0x622204'],
            'stopped_old_release':'0x62216d','distinct_existing_release':'0x62236c','stopped_backward':'0x50aac3'}


def historical(root,sites):
    data=pinned(root,W18+'approved.tsv');need(data.startswith(HEADER) and hex(CALL).encode()+b'\t' not in data,'already approved')
    def hist(name):return next(r for r in table(pinned(root,W18+'output/'+name)) if r['pc']==hex(CALL))
    g=hist('NewGuard/per_site.tsv');w=hist('NewWitness/witness.tsv')
    need(g['verdict']=='held' and g['reason']=='0x62350c 83c701: unsupported or partial operand (ADD)' and
         w['decision']=='unproved-intervening-operation:83c701','historical independent holds')
    idx=json.loads(pinned(root,W23+'INDEX.json'));need(idx['integrity']['generated/sites.tsv']==PINS[W23+'generated/sites.tsv'],'W23 sites binding')
    for p in ('VectorReview/Result.md','VectorFrame/Result.md'):pinned(root,W21+p)
    pinned(root,W23+'source/tools/lift/whole/vector_frame.hpp')
    sv={int(r['va'],16):r['service'] for r in table(pinned(root,W23+'generated/services.tsv'))}
    expect={0x7b2822:'move_secure',0x7b2495:'allocate_new',0x623525:'memory_set',0x62317e:'allocate_new',0x623193:'memory_set',0x62236c:'release_new'}
    need(all(sv.get(a)==s and sites[a][1]=='service' for a,s in expect.items()) and not set((CALL,0x62216d,0x50aac3,*HOLDS))&sv.keys(),'service census roles')
    need(all(sites[a][1:]==('stop',PROVIDER,'call-thunk') for a in HOLDS),'constructor held sites')
    ctor=json.loads(pinned(root,W23+'checks/constructors.json'));need(ctor['authorized'] is False and ctor['dispatch_gate']['site']=='0x694da1' and sites[0x694da1][1]=='stop','constructor activation denied')
    fst={a:[] for a in (CALL,*HOLDS)}
    for row in table(pinned(root,W23+'checks/constructors.tsv')):
        for a in fst:
            if row['first_site']==hex(a):fst[a].append(int(row['slot_index']))
    need(fst=={CALL:[],0x895424:[1068],0x5df29f:[1797],0x897a23:[1251]},'W23 first-site incidence, not constructor coverage')
    app=next(r for r in json.loads(pinned(root,W23+'checks/startup.json'))['native_review'] if r['name']=='app')
    sel={int(r['va'],16):[r['cause'],r['pending_resumes'][-1:]] for r in app['first_stops'] if int(r['va'],16) in (CALL,0x623e3e,0x7b2822,0x50aac3,0x62216d)}
    need(app['review_only'] is True and sel=={0x623e3e:['wrong-parent',['0x42f1a8']],0x7b2822:['wrong-parent',['0x6221b6']],
         0x50aac3:['emitted-stop',['0x622209']],0x62216d:['emitted-stop',['0x6231f8']]},'review graph not dynamic activation')
    cps=table(pinned(root,'tools/offline/checkpoints.tsv'))
    for c in cps:
        for a in [c['primary_va'],*c['additional_evidence_vas'].split()]:
            if re.fullmatch('[0-9a-fA-F]+',a):need(not PUSH<=int(a,16)<END_WINDOW,'policy evidence in witness')
    return {'W18_holds':[g['reason'],w['decision']],'W23_only_constructor_first_slots':{hex(a):v for a,v in fst.items()},
            'W23_only_app_review_alternatives':{hex(a):v for a,v in sel.items()},'dispatch_authorized':False}


def controls():
    # Invented record addresses and size; all controls compare metadata, never operate a CPU or a guest heap.
    a,t,size,j=0x14000,0x18240,0x174,0x14032;c=a+8;rs=witness_shape(a,t,size,j);witness(rs,a,t,size,j)
    denied=[]
    def refuse(name,fn,*args):
        try:fn(*args)
        except Rejected:denied.append(name)
        else:raise AssertionError('accepted '+name)
    def bad(name,index,**attrs):
        x=list(rs);x[index]=replace(x[index],**attrs);refuse(name,witness,x,a,t,size,j)
    bad('gap before argument',0,pc=a-1);bad('changed high literal byte',0,raw=b'\x68\x74\x01\x00\x01')
    bad('short immediate instead of dword',0,raw=b'\x6a\x74');bad('stack argument width 16',0,ops=pushed(const(size,2),tmp(544512,2)))
    bad('selector width discarded',0,widths=b'\x04');bad('intervening writes ESP',1,ops=add(ESP,1));bad('intervening writes DI only',1,ops=add(reg(28,2),1))
    bad('intervening RAM alias',1,ops=rs[1].ops+[op('STORE',None,RAM,ESP,EAX)]);bad('intervening read of flag',1,ops=[op('COPY',tmp(120,1),reg(512,1))]+rs[1].ops)
    bad('indirect call encoding',2,raw=b'\xff\x15\x04\x03\x02\x01');bad('E8 wrong target',2,ops=direct(c,t+1));bad('different resume literal',2,ops=direct(c+1,t))
    bad('copy is partial',3,ops=[op('COPY',reg(20,2),reg(0,2))]);bad('reads invalid ECX',3,ops=[op('COPY',EBP,ECX)])
    bad('reads invalid EDX',3,ops=[op('COPY',EBP,EDX)]);bad('residual cleanup',4,ops=add(ESP,8));bad('cleanup after test',4,pc=c+12)
    bad('test wrong alias',5,raw=b'\x85\xdb');bad('overwritten alias',5,ops=[op('COPY',EBP,ECX)]+rs[5].ops);bad('branch wrong flag',6,ops=[op('CBRANCH',None,['ram',j,4],reg(512,1))])
    args=[a,c+14,c,c+5,[],[],[(c,c+5)],[]];arrivals(*args)
    for i,x,name in [(4,[a+3],'owner begins mid-immediate'),(5,[(t,c)],'direct edge bypasses push'),(5,[(t,c+4)],'target inside displacement'),
                     (6,[(c,c+5),(t,c+7)],'foreign caller resume'),(6,[],'missing own resume'),(7,[(11,c+2)],'unaligned raw VA word')]:
        z=list(args);z[i]=x;refuse(name,arrivals,*z)
    require_single_stored_resume([(c,'const',c+5,4)],c,c+5)
    refuse('embedded address literal outside branch',require_single_stored_resume,[(c,'const',c+5,4),(t,'const',c+2,4)],c,c+5)
    prog=b'{0x170,0x180,0x170,&fn_00000170},\n'
    band=b'Transfer fn_00000170([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\ncase 0x170:\ncase 0x178:\ndefault: return stop(pc,"dispatch","unaligned instruction");\n}\n}'
    pargs=(0x170,0x170,0x180,[0x170,0x178]);physical_switch(prog,band,*pargs)
    refuse('interior generated partition',physical_switch,prog+b'{0x175,0x180,0x170,&fn_00000170},\n',band,*pargs)
    refuse('extra interior switch case',physical_switch,prog,band.replace(b'case 0x178:',b'case 0x176:\ncase 0x178:'),*pargs)
    refuse('no unaligned dispatch refusal',physical_switch,prog,band.replace(b'unaligned instruction',b'continue'),*pargs)
    g={7:[10,20],10:[15],15:[40],20:[],40:[]};need(40 not in reachable(g,7,10) and 40 in reachable(g,7),'synthetic graph cut')
    def dominates(graph):need(40 in reachable(graph,7) and 40 not in reachable(graph,7,10),'synthetic dominance')
    refuse('alternate branch invalidates dominance',dominates,g|{20:[40]})
    return {'invented_refusals':denied,'count':len(denied)}


def prove(root,base,digest,proposal):
    image=Image(pinned(root,IMAGE));ident=image.provider();entries=owner_check(pinned(root,EXP+'functions.tsv'))
    rows,typed,total,owner_sha=listing(root,image)
    default=(root/W23/'generated').resolve();w23=PINS[W23+'generated/sites.tsv']
    orig,initial_targets,initial_returns=ledger(default/'sites.tsv',w23,rows)
    if base==default:
        need(digest==w23,'the W23 baseline cannot be repinned');sites,targets,returns=orig,initial_targets,initial_returns
    else:
        sites,targets,returns=ledger(base/'sites.tsv',digest,rows)
        arrivals(PUSH,END_WINDOW,CALL,RESUME,entries,initial_targets+typed,initial_returns,[])
        need(sites==orig,'changed append role or local classification in successor')
    block=physical_switch(pinned(root,W23+'generated/program.cpp'),pinned(root,W23+'generated/bands/00620000.cpp'),
                          OWNER,OWNER,END,sorted(a for a in rows if OWNER<=a<END))
    native_footprints(root,block)
    witness([rows[a] for a in (PUSH,PUSH+5,CALL,RESUME,CLEAN,TEST,TEST+2)],PUSH,PROVIDER,SIZE,0x62352f)
    rowspec(rows[PROVIDER],bytes.fromhex('ff2590468a00'),'JMP',[op('BRANCHIND',None,['ram',SLOT,4])])
    words=[(a,image.data.find(struct.pack('<I',a))) for a in range(PUSH,END_WINDOW) if struct.pack('<I',a) in image.data]
    arrivals(PUSH,END_WINDOW,CALL,RESUME,entries,targets+typed,returns,words)
    raw=raw_rel(image,PUSH,END_WINDOW)
    need(raw==[(0x6234b2,b'\x78\x5f',0x623513)] and rows[0x6234af].raw==bytes.fromhex('66891478') and rows[0x6234b3].raw==b'\x5f' and
         sites[0x6234af]==(0x623420,'native',0,'') and sites[0x6234b3]==(0x623420,'native',0,'') and rows[0x6234af].mnemonic=='MOV' and rows[0x6234b3].mnemonic=='POP', 'raw-only candidate vs physical origins')
    role=roles(rows,sites);hist=historical(root,orig)
    line='\t'.join([*map(hex,(CALL,OWNER,RESUME,PROVIDER,SLOT)),'allocate_new',*map(hex,(PUSH,SIZE,CLEAN))])+'\n';out=HEADER+line.encode('ascii')
    if proposal is not None:need(proposal.read_bytes()==out,'proposal bytes, fields, canonical order or scope')
    return {'decision':'single site locally qualified, pending independent corroboration; no grant or activation','proposed_line':line.rstrip(),
            'proposal_sha256':sha(out),'provider':ident,'baseline_sites_sha256':digest,'immutable_inputs':PINS,'joint_owner_sha256':owner_sha,
            'literal_typed_transfers_scanned':total,'protected_resume':[[hex(s),hex(d)] for s,d in returns],
            'all_typed_const_ram_hits':[[hex(CALL),'const',hex(RESUME),4]],'W23_switch_extent':[hex(OWNER),hex(END)],
            'W22_ADD_0x62350c_listed_outputs':['CF','OF','EDI','SF','ZF','PF'],
            'W23_ADD_0x62350c_emitted_outputs':['CF','AF','OF','EDI','SF','ZF','PF'],
            'first_full_read':'0x623514 MOV EBP,EAX','first_full_consumption':'0x623519 TEST EBP,EBP',
            'covered_half_open':[hex(PUSH),hex(END_WINDOW)],'raw_only':{'0x6234b2:785f->0x623513':'inside 0x6234af MOV then 0x6234b3 POP; not a listed branch'},
            'window':[{'pc':hex(a),'bytes':rows[a].raw.hex(),'mnemonic':rows[a].mnemonic,'ops':len(rows[a].ops),'selector_bytes':rows[a].widths.hex()} for a in sorted(rows) if PUSH<=a<END_WINDOW],
            'excluded':'No computed-transfer completeness claim; unchanged lookup, policy, protected returns, callbacks, frames, base imports and register-definedness required.',
            'append':role,'history':hist,'synthetic':controls()}


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,default=Path.cwd());p.add_argument('--baseline',type=Path);p.add_argument('--baseline-sha');p.add_argument('--proposal',type=Path)
    a=p.parse_args();root=a.root.resolve();default=root/W23/'generated';base=(a.baseline or default).resolve();digest=a.baseline_sha or PINS[W23+'generated/sites.tsv']
    if base!=default.resolve() and not a.baseline_sha:p.error('a successor generated directory needs an explicit --baseline-sha')
    need(re.fullmatch('[0-9a-f]{64}',digest),'baseline SHA format')
    print(json.dumps(prove(root,base,digest,a.proposal),indent=2,sort_keys=True))
