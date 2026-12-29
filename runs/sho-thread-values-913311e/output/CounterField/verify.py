"""Read-only CounterField evidence. Inspects original bytes and symbolic records; no guest evaluation.

Prints a scoped JSON report. --proposal emits the counter-only candidate manifest instead.
Never used by the service producer. Baseline and approved digests must be supplied out of band.
"""
import argparse
import bisect
import csv
import gzip
import hashlib
import io
import json
import struct
from pathlib import Path

CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
W34 = ('cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc',
       '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190')
W35 = ('11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51',
       '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95')
# Separate predecessor sites ceiling, not evidence that this successor was published.
W36_SITES = 'b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca'
BASES = ('switch-data', 'matrix-product', 'sync-roots')
HEADER = b'pc\towner\tresume\tslot\tservice\n'
THREAD_ROW = b'0x626a39\t0x626a30\t0x626a3f\t0x8a4078\tcurrent_thread\n'
INC, DEC = 0x8a413c, 0x8a4144
# pc, owner, pushed working register, its PUSH, register carrying p at [p+8],
# conditional target, protected contact, epilogue RET
CASES = (
    (0x74f4b6, 0x74f490, 28, 0x74f4b5, 28, 0x74f4dc, 0x74f4c6, 0x74f4eb),
    (0x74f581, 0x74f570, 24, 0x74f579, 24, 0x74f595, 0x74f58f, 0x74f596),
    (0x74f640, 0x74f5e0, 28, 0x74f638, 24, 0x74f654, 0x74f64e, 0x74f656),
    (0x74f781, 0x74f6f0, 0,  0x74f779, 28, 0x74f795, 0x74f78f, 0x74f79a),
    (0x74f88e, 0x74f810, 24, 0x74f886, 24, 0x74f8a2, 0x74f89c, 0x74f8a4),
)
FAMILIES = {r[1] for r in CASES} | {0x74f420, 0x74f510, 0x74f540, 0x74f6a0, 0x74f7a0, 0x74f7d0, 0x74f7f0, 0x78da50}
# Mutable pointer slots; initializer CALL, publication MOV. 75fa36 and 75fa3b lack owners.
PUBLISH = {0xa6cb90:(0x6f5c76,0x6f5c7d), 0xa6d260:(0x706b69,0x706b71),
           0xa6d66c:(0x7155de,0x7155e5), 0xa6e48c:(0x74f7a9,0x74f7ae),
           0xa6e548:(0x7558f2,0x7558f7), 0xa6e5c8:(0x75fa36,0x75fa3b)}
# Independent pointer source and actual PUSH for every published direct E8 to both ordinary wrappers.
# Sources are full guest dwords. Multiple entries are alternatives, not claims of dominance.
# slot==0: owner argument -> [outer+8]. A producer E8 yields an *unissued* candidate, not a pointer grant.
WRAPPERS = {
    0x6f5c9f:(0xa6cb90,(0x6f5c6d,0x6f5c76),0x6f5c9e,0x6f5c9c),
    0x6f5cbb:(0xa6cb90,(0x6f5cb3,),0x6f5cba,0x6f5cb8),
    0x706b76:(0xa6d260,(0x706b69,),0x706b70,0x706b6e),
    0x706bbe:(0xa6d260,(0x706bb6,),0x706bbd,0x706bbb),
    0x706c53:(0xa6d260,(0x706c4b,),0x706c52,0x706c50),
    0x708fc9:(0xa6d260,(0x708fc0,),0x708fc8,0x708fc6),
    0x715619:(0xa6d66c,(0x7155d5,0x7155de,0x7155f6),0x715600,0x7155fe),
    0x7157de:(0xa6d66c,(0x7157d6,),0x7157dd,0x7157db),
    0x715a7b:(0xa6d66c,(0x715a70,),0x715a7a,0x715a78),
    0x715be3:(0xa6d66c,(0x715bdb,),0x715be2,0x715be0),
    0x715ce4:(0xa6d66c,(0x715cdc,),0x715ce3,0x715ce1),
    0x75591d:(0xa6e548,(0x755915,),0x75591c,0x75591a),
    0x75f427:(0xa6e5c8,(0x75f41c,),0x75f424,0x75f422),
    0x75f622:(0xa6e5c8,(0x75f61a,),0x75f621,0x75f61f),
    0x78da5b:(0,(0x78da55,),0x78da5a,0x78da58),
    0x6f90e3:(0xa6cb90,(0x6f90bd,),0x6f90d8,None),
    0x706b96:(0xa6d260,(0x706b90,),0x706b95,None),
    0x706c08:(0xa6d260,(0x706bfe,),0x706c07,None),
    0x708fbb:(0xa6d260,(0x708fb5,),0x708fba,None),
    0x715632:(0xa6d66c,(0x715623,),0x71562b,None),
    0x715817:(0xa6d66c,(0x71580c,),0x715814,None),
    0x715aa6:(0xa6d66c,(0x715a9f,),0x715aa5,None),
    0x715c2a:(0xa6d66c,(0x715c1f,),0x715c27,None),
    0x715cf8:(0xa6d66c,(0x715cec,),0x715cf4,None),
    0x755981:(0xa6e548,(0x75597a,),0x755980,None),
    0x75f556:(0xa6e5c8,(0x75f54f,),0x75f555,None),
    0x75f73c:(0xa6e5c8,(0x75f735,),0x75f73b,None),
    0x78da64:(0,(0x78da60,),0x78da63,None),
}
STOP = {0x74f42e:'KERNEL32.dll!GetModuleHandleA', 0x74f43e:'KERNEL32.dll!GetProcAddress',
        0x74f471:'KERNEL32.dll!CreateEventA',0x74f4a2:None,0x74f51d:'KERNEL32.dll!CloseHandle',
        0x74f52b:'MSVCR80.dll!free',0x74f6b6:'MSVCR80.dll!malloc',0x74f6d3:'MSVCR80.dll!free',
        0x74f60c:'value:MSVCR80.dll!free',0x74f621:None,0x74f749:'MSVCR80.dll!malloc',0x74f879:'MSVCR80.dll!free'}


def need(cond, where):
    if not cond:
        raise ValueError(f'counter evidence mismatch: {where}')


def sha(b):
    return hashlib.sha256(b).hexdigest()


def pinned(path, want):
    data = path.read_bytes()
    need(sha(data) == want, str(path))
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')),delimiter='\t')


def section(img):
    nt = struct.unpack_from('<I',img,60)[0]
    need(img[nt:nt+4] == b'PE\0\0' and struct.unpack_from('<H',img,nt+24)[0] == 0x10b, 'PE32')
    base = struct.unpack_from('<I',img,nt+52)[0]
    so = nt+24+struct.unpack_from('<H',img,nt+20)[0]
    result = []
    for n in range(struct.unpack_from('<H',img,nt+6)[0]):
        i = so+n*40
        if img[i:i+8].rstrip(b'\0') == b'.text':
            length, rva, backed, offset = struct.unpack_from('<IIII',img,i+8)
            size = min(length,backed)
            need(offset+size <= len(img), 'text bounds')
            result.append((base+rva,img[offset:offset+size]))
    need(len(result)==1,'unique text')
    return result[0]


def pe_contracts(img):
    nt=struct.unpack_from('<I',img,60)[0]; opt=nt+24; base=struct.unpack_from('<I',img,opt+28)[0]
    so=opt+struct.unpack_from('<H',img,nt+20)[0]; sections=[]
    for i in range(struct.unpack_from('<H',img,nt+6)[0]):
        h=so+40*i; sections.append((img[h:h+8].rstrip(b'\0'),*struct.unpack_from('<IIII',img,h+8)))
    def raw(rva,n):
        mapped=[off+rva-lo for _,vs,lo,rs,off in sections if lo<=rva and rva+n<=lo+min(vs,rs)]
        need(len(mapped)==1,'file-backed RVA');return mapped[0]
    def name(rva):
        pos=raw(rva,1); end=img.index(0,pos)
        need(raw(rva,end-pos+1)==pos,'string bounds');return img[pos:end].decode('ascii')
    def word(rva):return struct.unpack_from('<I',img,raw(rva,4))[0]
    rva,size=struct.unpack_from('<II',img,opt+104); imports={}
    for p in range(rva,rva+size-19,20):
        ilt,tm,fwd,dll,iat=struct.unpack_from('<IIIII',img,raw(p,20))
        if not any((ilt,tm,fwd,dll,iat)):break
        if name(dll)!='KERNEL32.dll':continue
        need(ilt and iat,'separate ILT/IAT')
        n=0
        while word(ilt+4*n):
            entry=word(ilt+4*n); va=base+iat+4*n
            if va in (INC,DEC):
                need(word(iat+4*n)==entry and entry<0x80000000,'import name identity')
                imports[va]={'descriptor_rva':hex(p),'index':n,'hint':struct.unpack_from('<H',img,raw(entry,2))[0],
                             'name':name(entry+2),'name_rva':hex(entry),'ilt_rva':hex(ilt+4*n),'iat_rva':hex(iat+4*n)}
            n+=1
    need({k:v['name'] for k,v in imports.items()}=={INC:'InterlockedIncrement',DEC:'InterlockedDecrement'},'counter import names')
    zeros={}
    for pc in PUBLISH:
        rs=[(base+lo,rawsize,vs) for sect,vs,lo,rawsize,_ in sections if sect==b'.data' and base+lo+rawsize<=pc and pc+4<=base+lo+vs]
        need(len(rs)==1,'pointer slot not virtual-zero tail');zeros[hex(pc)]='virtual-zero .data tail, not a live allocation'
    return {hex(k):v for k,v in imports.items()},zeros


def occurrences(blob, pattern):
    i = blob.find(pattern)
    while i >= 0:
        yield i
        i = blob.find(pattern, i+1)


def direct_edges(base, text, targets):
    out = {}
    for code in (b'\xe8', b'\xe9'):
        for i in occurrences(text,code):
            if i+5 <= len(text):
                pc = base+i
                dst = (pc+5+struct.unpack_from('<i',text,i+1)[0]) & 0xffffffff
                if dst in targets:
                    out[pc] = dst
    return out


def read_scoped_sites(data, wanted):
    rows = {}
    owned = {hex(x).encode() for x in FAMILIES | {0x6f5c60,0x6f9090,0x706b60,0x706b90,0x706ba0,0x706be0,0x706c20,0x708dc0,0x7155c0,0x7157b0,0x715a70,0x715bd0,0x715c40,0x7558b0,0x75f3b0,0x75f5c0}}
    named = {hex(x).encode() for x in wanted}
    stream = io.BytesIO(data)
    need(next(stream).rstrip(b'\r\n') == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','site header')
    for line in stream:
        cols = line.rstrip(b'\r\n').split(b'\t')
        if cols[0] not in named and cols[3] not in owned:
            continue
        va,sz,num,own,mn,kind,tgt,why = (v.decode('ascii') for v in cols)
        pc = int(va,16)
        need(pc not in rows, va)
        rows[pc] = (int(sz),int(num),int(own,16) if own else None,mn,kind,int(tgt,16) if tgt else None,why)
    return rows


def load_listing(export, wanted):
    idx = export/'indexed'
    gz = pinned(idx/'sho.text.jsonl.gz',LISTING)
    pinned(idx/'sho.text.jsonl.gz.widths',WIDTHS)
    bands = {pc & ~0xffff for pc in wanted}
    result = {}
    for row in table(pinned(idx/'sho.text.jsonl.gz.tsv',BANDS)):
        if int(row['band_va'],16) not in bands:
            continue
        pos,n = int(row['file_offset']),int(row['compressed_bytes'])
        for line in gzip.decompress(gz[pos:pos+n]).splitlines():
            pc = int(line[1:line.index(b',')]);
            if pc in wanted:
                need(pc not in result, hex(pc)); result[pc] = json.loads(line)
    return result


def owners_at(funcs,pcs,listing):
    found = {pc:[] for pc in pcs}; ordered = sorted(pcs)
    for row in table(funcs):
        for pair in row['inclusive_ranges'].split(';'):
            lo, hi = (int(x,16) for x in pair.split('-'))
            for i in range(bisect.bisect_left(ordered,lo),bisect.bisect_right(ordered,hi)):
                pc = ordered[i]; width = listing[pc][1]
                need(pc+width-1 <= hi,'owner cuts instruction')
                found[pc].append(int(row['entry_va'],16))
    return found


def V(s,i,n=4): return [s,i,n]
def R(i): return V('register',i)
def K(i): return V('const',i)
def A(i): return V('ram',i)
SP, MEM = R(16), ['space','ram',0]
SUBSP = ['INT_SUB',SP,[SP,K(4)]]

def temp(v,n=4):
    return isinstance(v,list) and len(v)==3 and v[0]=='unique' and v[2]==n


def typed_call(row, data, target, indirect):
    pc, size, mn, ops = row
    n = 6 if indirect else 5
    if size!=n or mn!='CALL': return False
    if indirect:
        if data != b'\xff\x15'+struct.pack('<I',target) or len(ops)!=4: return False
        load,tmp,ins = ops[0]
        if load!='COPY' or not temp(tmp) or ins!=[A(target)]: return False
        terminal = ['CALLIND',None,[tmp]]
    else:
        if data != b'\xe8'+struct.pack('<I',(target-pc-5)&0xffffffff): return False
        terminal = ['CALL',None,[A(target)]]
    return ops[int(indirect):] == [SUBSP,['STORE',None,[MEM,SP,K(pc+n)]],terminal]


def pushed(row):
    pc,_,mn,ops = row
    need(mn=='PUSH' and len(ops)==3,hex(pc))
    op,t,arg = ops[0]
    need(op=='COPY' and temp(t) and len(arg)==1 and arg[0][2]==4 and
         ops[1:]==[SUBSP,['STORE',None,[MEM,SP,t]]],hex(pc))
    return arg[0]


def ref(row, base, offset, value, store):
    pc,_,mn,ops = row
    if mn!='MOV':return False
    if offset:
        if len(ops)!=3:return False
        op,ea,src=ops[0]
        if op!='INT_ADD' or not temp(ea) or src not in ([base,K(offset)],[K(offset),base]):return False
        ops=ops[1:]
    else: ea=base
    if len(ops)!=2:return False
    t=ops[0][1]
    if not temp(t):return False
    return ops == ([['COPY',t,[value]],['STORE',None,[MEM,ea,t]]] if store else
                   [['LOAD',t,[MEM,ea]],['COPY',value,[t]]])


def branch_value(rows,pc,positive):
    # TEST EAX,EAX produces ZF/SF and clears OF. JZ is equality to zero; JL is SF != OF.
    ops=rows[pc][3]; z,s,o=[V('register',i,1) for i in (518,519,523)]
    an=[out for op,out,ins in ops if op=='INT_AND' and ins==[R(0),R(0)]]
    if rows[pc][2]!='TEST' or len(an)!=1 or not temp(an[0]):return False
    if any(x not in ops for x in (['COPY',o,[V('const',0,1)]],['INT_EQUAL',z,[an[0],K(0)]],['INT_SLESS',s,[an[0],K(0)]])):return False
    br=rows[pc+rows[pc][1]]; tail=br[3]
    if br[2]=='JZ' and positive:
        return tail==[['CBRANCH',None,[A(positive),z]]]
    if br[2]!='JL' or len(tail)!=2:return False
    t=tail[0][1]
    return temp(t,1) and tail==[['INT_NOTEQUAL',t,[o,s]],['CBRANCH',None,[A(positive),t]]]


def cuts(rows,start,owner):
    todo=[start]; seen=set(); end=[]; services=[]
    while todo:
        pc=todo.pop()
        if pc in seen:continue
        seen.add(pc)
        size,_,own,mn,k,dst,why=rows[pc]
        need(own==owner,'post-use ownership')
        if k in {'stop','ret'}:
            end.append([hex(pc),k,why]); continue
        if k=='branch':
            todo.append(dst)
            if mn=='JMP':continue
        else:
            need(k in {'service','native'},'unknown post-use contact')
            if k=='service':services.append(hex(pc))
        todo.append(pc+size)
    return sorted(end),sorted(services)


def predecessors(rows):
    pred={pc:set() for pc in rows}
    for pc,(width,_,owner,mn,kind,target,_) in rows.items():
        # Structural reference only. An ordinary E8 resume is not proof of a return.
        dst=[]
        if kind=='branch':dst.append(target)
        if kind in ('native','service','call') or (kind=='branch' and mn!='JMP'):dst.append(pc+width)
        for q in dst:
            if q in rows and rows[q][2]==owner:pred[q].add(pc)
    return pred


def origins(use,reg,pred,listing,rows,blocked=None):
    # Backward first definitions in the fixed owner; stops have no continuation.
    # An ordinary call boundary is an unknown potential EAX/ECX/EDX definition,
    # independently of whether its target can run. No value is evaluated.
    seen=set();todo=list(pred[use]);sources=set()
    while todo:
        pc=todo.pop()
        if pc in seen:continue
        seen.add(pc)
        writes=[out for _,out,_ in listing[pc][3] if out is not None and out[0]=='register' and out[1]<reg[1]+reg[2] and reg[1]<out[1]+out[2]]
        if writes:
            need(all(out==reg for out in writes),'partial register producer');sources.add(pc)
        elif listing[pc][2]=='CALL' and reg[1] in (0,4,8):sources.add(pc)
        elif pred[pc] and rows[pc][2]!=pc:todo.extend(pred[pc])
        else:
            # A stopped call/import-value is NOT an ordinary predecessor. A
            # subsequent fragment may still rejoin the local block physically.
            cuts=[p for p,r in rows.items() if r[2]==rows[pc][2] and r[4]=='stop' and p+r[0]==pc]
            need(blocked is not None and len(cuts)==1 and rows[pc][2]!=pc,f'unconstrained backward origin {pc:x}')
            blocked.add(cuts[0])
    return sources


def catalog(path,site_sha,catalog_sha,wanted):
    blob=pinned(path/'generated.json',catalog_sha) if catalog_sha else (path/'generated.json').read_bytes()
    cat=json.loads(blob); files=cat['files']
    need(all(cat['inputs'][k]==v for k,v in {'client':CLIENT,'functions':FUNCS,'listing':LISTING}.items()),'catalog inputs')
    need(not site_sha or files['sites.tsv']==site_sha,'catalog sites')
    pinned(path/'switches.tsv',SWITCHES); need(files['switches.tsv']==SWITCHES,'catalog switches')
    rows=read_scoped_sites(pinned(path/'sites.tsv',files['sites.tsv']),wanted)
    svc={}
    for x in table(pinned(path/'services.tsv',files['services.tsv'])):
        pc=int(x['va'],16);need(pc not in svc,f'duplicate service {pc:x}');svc[pc]=(x['service'],x['import'])
    need(not any(name in ('counter_increment','counter_decrement') or imp in ('KERNEL32.dll!InterlockedIncrement','KERNEL32.dll!InterlockedDecrement') for name,imp in svc.values()),'catalog counter grant')
    return rows,svc,sha(blob)


def verify(cli):
    root=cli.root.resolve(); base_dir=cli.baseline.resolve(); dirs=[root/'runs'/f'sho-{tag}-913311e'/'generated' for tag in BASES]
    need(base_dir in dirs,'canonical predecessor'); w=dirs.index(base_dir)
    if w==0:need((cli.baseline_sha,cli.baseline_catalog_sha)==W34,'W34 pins')
    elif w==1:need((cli.baseline_sha,cli.baseline_catalog_sha)==W35,'W35 pins')
    else:need(cli.baseline_sha==W36_SITES,'W36 sites ceiling')
    seal=base_dir.parent/'INDEX.json'
    known_indexes=('66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0','a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4')
    sealed=json.loads(pinned(seal,known_indexes[w]) if w<2 else seal.read_bytes())
    need(sealed['input_sha256']==CLIENT and sealed['live_clearance'] is False and sealed['observed_gameplay'] is False,'release scope')
    for key,val in (('generated/generated.json',cli.baseline_catalog_sha),('generated/sites.tsv',cli.baseline_sha),('generated/switches.tsv',SWITCHES)):
        need(sealed['integrity'][key]==val,'release index mismatch '+key)
    overlays=(SWITCHES,'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8','72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2')
    pinned(base_dir.parent/'approved.tsv',overlays[w])
    approved=pinned(cli.approved,cli.approved_sha)
    need(approved in (HEADER,HEADER+THREAD_ROW),'manifest contains a counter or unknown role')
    export=root/'runs/sho-script-owners-913311e/export'
    img=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',CLIENT); start,code=section(img)
    raw=direct_edges(start,code,FAMILIES); imports,origins_on_disk=pe_contracts(img)
    slot_literals={slot:[start+pos for pos in occurrences(code,struct.pack('<I',slot))] for slot in PUBLISH}
    scanned={slot:[start+i for i in occurrences(code,b'\xff\x15'+struct.pack('<I',slot))] for slot in (INC,DEC)}
    need(scanned=={INC:[CASES[0][0]], DEC:[r[0] for r in CASES[1:]]},'physical direct counter calls')
    wanted=set(raw)|set(STOP)|{x for lo,hi in PUBLISH.values() for x in range(lo,hi+1)}
    wanted.update(pc for points in slot_literals.values() for at in points for pc in range(at-11,at+1))
    for pc,(slot,src,push,mode) in WRAPPERS.items():
        wanted.update((pc,push,*src));
        if mode is not None:wanted.add(mode)
    rows,services,_=catalog(base_dir,cli.baseline_sha,cli.baseline_catalog_sha,wanted)
    if w:
        original,prior,_=catalog(dirs[0],*W34,wanted)
        need(rows==original and all(services.get(pc)==prior.get(pc) for pc in rows),'changed counter neighborhood')
    if cli.post:
        post,post_svc,_=catalog(cli.post,None,None,wanted)
        expected_services=services if approved==HEADER else services|{0x626a39:('current_thread','KERNEL32.dll!GetCurrentThread')}
        need(post==rows and post_svc==expected_services,'post changed counter scope or global service membership')
    listing=load_listing(export,set(rows)|set(raw)); owners=owners_at(pinned(export/'functions.tsv',FUNCS),listing,listing)
    def bytes_at(pc):return code[pc-start:pc-start+listing[pc][1]]
    for pc,r in rows.items():
        need(pc in listing and r[:2]==(listing[pc][1],len(listing[pc][3])) and r[3]==listing[pc][2],hex(pc))
        need(owners[pc]==([r[2]] if r[2] is not None else []),f'owner {pc:x}')
    def check_call(pc,dst,i=False):need(typed_call(listing[pc],bytes_at(pc),dst,i),f'call {pc:x}')
    def check_ref(pc,reg,offset,value,store):need(ref(listing[pc],R(reg),offset,value,store),f'field {pc:x}')
    def chk_copy(pc,out,inp):need(listing[pc][3]==[['COPY',out,[inp]]],f'copy {pc:x}')
    contacts={}
    for dst in sorted(FAMILIES):
        part={}
        for pc,end in raw.items():
            if end!=dst:continue
            # Raw signatures outside the joined decode are observations, never caller edges.
            if pc in rows:
                check_call(pc,dst)
                level='owned' if rows[pc][2] is not None else 'ownerless'
                need(rows[pc][4:6]==('call',dst) if level=='owned' else rows[pc][4:]==('stop',dst,'call-unowned-resume'),hex(pc))
            else:
                need(pc not in listing, f'unjoined listing {pc:x}'); level='unlisted'
            part.setdefault(level,[]).append(hex(pc))
        contacts[hex(dst)]=part
    compared={pc for pc,dst in raw.items() if dst in (0x74f540,0x74f570) and pc in rows and rows[pc][2]}
    need(set(WRAPPERS)==compared,'owned wrapper census')
    publishers={}
    for slot,(call,store) in PUBLISH.items():
        check_call(call,0x74f6a0); chk_copy(store,A(slot),R(0))
        need(call<store and rows[store][2]==rows[call][2],hex(store))
        cursor=call+5
        while cursor<store:
            _,sz,mn,ops=listing[cursor]; need(mn in ('PUSH','CMP','TEST') and all(out!=R(0) for _,out,_ in ops),hex(cursor)); cursor+=sz
        need(cursor==store,hex(store));publishers[hex(slot)]=[hex(call),hex(store),hex(rows[call][2]) if rows[call][2] else None]
    literal_refs={}
    keys=sorted(listing)
    for slot,at in slot_literals.items():
        refs=[]
        for pos in at:
            j=bisect.bisect_right(keys,pos)-1
            pc=keys[j] if j>=0 else None
            if pc is None or pos+4>pc+listing[pc][1]:refs.append([hex(pos),'unjoined-literal']);continue
            ops=listing[pc][3]
            tag='write' if any(out==A(slot) for _,out,_ in ops) else 'read' if any(A(slot) in ins for _,_,ins in ops) else 'literal'
            refs.append([hex(pc),tag])
        need([int(pc,16) for pc,k in refs if k=='write']==[PUBLISH[slot][1]],f'absolute writer {slot:x}')
        literal_refs[hex(slot)]=refs
    observed=[]
    pred=predecessors(rows)
    for pc,(slot,src,push,mode) in sorted(WRAPPERS.items()):
        v=pushed(listing[push]); need(v[0]=='register' and rows[push][2]==rows[pc][2],hex(push))
        need(origins(push,v,pred,listing,rows)==set(src),f'first-definition set {pc:x}')
        for at in src:
            if at in raw:
                check_call(at,0x74f6a0); need(v==R(0),hex(at))
            elif slot:chk_copy(at,v,A(slot))
            else:check_ref(at,24,8,v,False)
        m=None if mode is None else pushed(listing[mode]); need(m in (None,K(0),K(1)),hex(pc))
        between=[]; prev=push; pos=push+listing[push][1]
        while pos<pc:
            need(rows[pos][2]==rows[pc][2] and rows[pos][4]=='native' and all(out!=SP for _,out,_ in listing[pos][3]),f'pending argument {pos:x}')
            if any(op=='STORE' or (out and out[0]=='ram') for op,out,_ in listing[pos][3]):between.append(hex(pos))
            need(pred[pos]=={prev},f'nonlocal pending argument arrival {pos:x}')
            prev,pos=pos,pos+listing[pos][1]
        need(pos==pc and pred[pc]=={prev},f'caller arrival {pc:x}')
        observed.append(dict(call=hex(pc),owner=hex(rows[pc][2]),to=hex(raw[pc]),origin=(hex(slot) if slot else '[outer+8]'),source=[hex(j) for j in src],push=hex(push),stores_while_pointer_pending=between,mode=m[1] if m else None))
    # Ctor, cleanup and the internal register redirections. These facts describe intent, not a live issuer.
    need(pushed(listing[0x74f6b4])==K(12),'allocator requested size')
    check_call(0x74f6c6,0x74f420); chk_copy(0x74f6bc,R(24),R(0)); need(pushed(listing[0x74f6c5])==R(24),'ctor arg')
    check_ref(0x74f458,16,8,R(24),False);check_ref(0x74f464,24,0,K(0xffffffff),True);check_ref(0x74f46a,24,4,K(0),True)
    check_ref(0x74f47e,24,8,R(0),True); chk_copy(0x74f6e0,R(0),R(24));check_ref(0x74f524,24,8,K(0),True)
    check_ref(0x74f497,16,12,R(28),False); check_ref(0x74f571,16,8,R(24),False)
    check_ref(0x74f540,16,4,R(0),False);need(pushed(listing[0x74f551])==R(0),'wrapper saved pointer')
    for pc,reg in ((0x74f5e2,28),(0x74f5f4,28),(0x74f711,0),(0x74f76e,0),(0x74f82b,24),(0x74f83f,24)):
        chk_copy(pc,R(reg),A(0xa6e48c))
    for pc,out,source in ((0x74f634,24,28),(0x74f775,28,0),(0x74f795,0,24),(0x74f4e8,0,24)):
        chk_copy(pc,R(out),R(source))
    for pc,reg,srcs in ((0x74f552,0,{0x74f540}),(0x74f5ef,28,{0x74f5e2}),
                        (0x74f721,0,{0x74f711}),(0x74f83a,24,{0x74f82b})):
        push=pc-1;need(pushed(listing[push])==R(reg) and origins(push,R(reg),pred,listing,rows)==srcs,hex(pc))
    for at in (0x74f5ec,0x74f71e,0x74f837):need(pushed(listing[at])==K(0xffffffff),'nested acquisition mode')
    check_ref(0x78da51,16,8,R(24),False); check_ref(0x78da69,24,8,R(8),False)
    need(pushed(listing[0x78da6c])==R(8),'teardown operand');check_call(0x78da6d,0x74f510)
    # Raw-only candidate correspondence, never an entry, CFG edge or typed pointer origin.
    need(0x78e2e6 not in listing and raw[0x78e2e6]==0x74f6a0 and code[0x78e2eb-start:0x78e2f0-start]==b'\x85\xc0\x89\x46\x08','unjoined constructor-shaped bytes')
    # The &node link, [node+4,+8,+12], and deletion concern OTHER allocations, not this counter origin.
    need(pushed(listing[0x74f747])==K(16),'separate list allocation')
    for at,why in STOP.items():
        reason='not-near-direct-call' if why is None else 'import-'+why if why.startswith('value:') else 'import:'+why
        need(rows[at][4]=='stop' and rows[at][6]==reason and at not in services,hex(at))
    reports=[]
    for pc,owner,arg,pp,through,br,cut,ret in CASES:
        up=(pc==CASES[0][0]); slot=INC if up else DEC; suffix='Increment' if up else 'Decrement'
        check_call(pc,slot,True);need(rows[pc][2]==owner and rows[pc][4]=='stop' and rows[pc][6]=='import:KERNEL32.dll!Interlocked'+suffix and pc not in services,hex(pc))
        blocked=set();origin=origins(pp,R(arg),pred,listing,rows,blocked)
        expected={0x74f4b6:{0x74f497},0x74f581:{0x74f571},0x74f640:{0x74f5e2,0x74f5f4},0x74f781:{0x74f76e},0x74f88e:{0x74f82b,0x74f83f}}[pc]
        need(origin==expected,f'local reaching definition {pc:x}')
        need(pushed(listing[pp])==R(arg),hex(pp)); pre=pp+listing[pp][1]
        if up:need(pre==pc,hex(pre))
        else:check_ref(pre,arg,4,K(0),True);need(pre+listing[pre][1]==pc,hex(pre))
        resume=pc+6; branch=resume+listing[resume][1]; need(listing[branch][2]==('JZ' if up else 'JL') and branch_value(listing,resume,br),hex(branch))
        fall=branch+listing[branch][1]; handle=list(pushed(listing[cut-1])); check_ref(fall,through,8,handle,False)
        left,ls=cuts(rows,br,owner); right,rs=cuts(rows,fall,owner)
        need(left==[[hex(ret),'ret','']] and right==[[hex(cut),'stop','import:KERNEL32.dll!'+('WaitForSingleObject' if up else 'SetEvent')]],hex(cut))
        if up:
            need(ls==['0x74f4de'] and services[0x74f4de][1]=='KERNEL32.dll!GetCurrentThreadId','zero path thread ID');check_ref(0x74f4e4,28,4,R(0),True)
        else:
            need(not ls,'unexpected taken service');pos=br;writers=[]
            while pos<ret:
                need(rows[pos][4]=='native','negative epilogue control')
                if any(out and out[0]=='register' and out[1]<4 and out[1]+out[2]>0 for _,out,_ in listing[pos][3]):writers.append(pos)
                pos+=listing[pos][1]
            need(pos==ret and writers==([0x74f795] if pc==0x74f781 else []),'negative return surface')
        ip=V('register',644)
        need(listing[ret][3]==[['LOAD',ip,[MEM,SP]],['INT_ADD',SP,[SP,K(4)]],['RETURN',None,[ip]]],'ordinary return record')
        need(not rs,'intervening service')
        reports.append(dict(pc=hex(pc),owner=hex(owner),resume=hex(resume),slot=hex(slot),candidate='counter_'+suffix.lower(),pushed_register=arg,register_definitions=[hex(x) for x in sorted(origin)],stopped_predecessor_frontiers=[hex(x) for x in sorted(blocked)],pre_store=(None if up else hex(pre)),branch=hex(branch),taken=left,fallthrough=right,conditional_services=ls,verdict='HOLD'))
    # An explicitly stopped issue and an explicitly stopped field initialiser are vetoes, not negative searches.
    # If the issuer or its scope changes, the script fails instead of silently certifying an alternate policy.
    return dict(baseline=str(base_dir),sites_sha=cli.baseline_sha,catalog_sha=cli.baseline_catalog_sha,switches_sha=SWITCHES,approved_sha=cli.approved_sha,post=str(cli.post) if cli.post else None,all_counter_sites=reports,direct_contacts=contacts,publications=publishers,absolute_pointer_literals=literal_refs,initial_pointer_slots=origins_on_disk,pe_imports=imports,ordinary_wrapper_sources=observed,blocked_pre_and_teardown={hex(pc):rows[pc][6] for pc in STOP},proposed=HEADER.decode())


def main():
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('root','baseline','approved'):p.add_argument('--'+n,required=True,type=Path)
    for n in ('baseline-sha','baseline-catalog-sha','approved-sha'):p.add_argument('--'+n,required=True)
    p.add_argument('--post',type=Path);p.add_argument('--proposal',action='store_true');cli=p.parse_args()
    result=verify(cli)
    if cli.proposal:
        import sys
        sys.stdout.buffer.write(result['proposed'].encode('ascii'))
    else:print(json.dumps(result,indent=2,sort_keys=True))


if __name__=='__main__':main()
