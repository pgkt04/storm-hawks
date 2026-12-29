"""Static-only W25 review. No decoding callbacks, game operations or P-code execution."""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from pathlib import Path

BASE, OWNER, FIRST, SECOND, THUNK, SLOT = 0x400000, 0x68b550, 0x68b59c, 0x68b5d2, 0x694fd8, 0x8a4690
SYMBOL = 'MSVCR80.dll!??2@YAPAXI@Z'
W23 = 'runs/sho-data-ops-913311e'
W22 = 'runs/sho-script-owners-913311e/export'
W18 = 'runs/sho-lifetime-913311e'
SITES_SHA = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
PINS = {
    'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    f'{W23}/INDEX.json': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    f'{W23}/checks/constructors.tsv': 'feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500',
    f'{W23}/source/tools/lift/whole/scale_storage.hpp': '2b1e115487618fb9220ad561060fa6364b497d502870abb3d9073b00d0814dca',
    f'{W23}/source/tools/lift/whole/allocation.hpp': 'b01b625adfe81d9bfcc0a6b001559b3b95aaf99197aaed477b2e9aa20ceec58d',
    f'{W23}/source/tools/lift/whole/service.cpp': 'a17a36d21d50ba6369cd8816272d671873e5b596e11ceea0339f3fce2a6a5df5',
    f'{W23}/source/tools/lift/whole/program.cpp': '54c6507209715197c719228d9cbd8d97f15e5d2f93698cc8f9b84a326f7112d2',
    f'{W23}/source/tools/lift/whole/program.hpp': '0305a0c4d24f24afebdf68e0add4a4c1950e5ecf6cf40558c54d37eae7522816',
    f'{W23}/source/tools/lift/integer/call_policy.hpp': '1fb829d82b1bc450682f1579964d604166fa9a897b97d59db5ad4d2a61631396',
    f'{W23}/source/tools/lift/guest_heap.hpp': '3a332727053fe3505a02dfb1eb4d3f5fc5f61630c1e74eff967eb0027ae0f0ad',
    f'{W22}/functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    f'{W22}/indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    f'{W22}/indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    f'{W22}/indexed/sho.text.jsonl.gz.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    f'{W22}/indexed/sho.text.jsonl.gz.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    f'{W18}/approved.tsv': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    f'{W18}/output/NewGuard/per_site.tsv': '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',
    f'{W18}/output/NewWitness/witness.tsv': 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',
}
HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
CTOR_GRAPH = '1434df3a8d823e7c2f4160f4dcf6a6f62d99e2e3f700a16389403be30cfca6fe'
RETIRED_KERNELS = '8690c33915d21307ae7975fbfffa02692f8f95ae764ad90e5e5c1ef42d473b4c'
CALLER_TRIPLES = '73c4d930b0f64e2160f5023fcbc098b1034bc4fe1fe9937a0b05d2dca6c398d7'
CTOR_WIDTHS = '0808040808080808080404040404040404040804080404040404040404040408040804040404040404040404040404040808080808'
EARLIER = {0x6903b0: 20, 0x6bd6d0: 126}
# E8 displacements and the one handler literal are compared separately, not mistaken for data pointers.
WRAP_PREFIX = bytes.fromhex('6aff680000000064a1000000005083ec0856a18841a10033c4508d44241064a3000000008bf18974240c8d44240b508d4c240f518bcee8000000008d4e28c744241800000000e800000000')
WRAP_ROWS = (0,2,7,13,14,17,18,23,25,26,30,36,38,42,46,47,51,52,54,59,62,70)

def need(v, why):
    if not v:
        raise ValueError(why)

def digest(b):
    return hashlib.sha256(b).hexdigest()

def pin(path, expected):
    with path.open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == expected, 'input digest: ' + str(path))

def table(path):
    with path.open('r', encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')

def row_for(pc):
    push = {FIRST: 0x68b595, SECOND: 0x68b5cd}[pc]
    return '\t'.join([hex(pc),hex(OWNER),hex(pc+5),hex(THUNK),hex(SLOT),'allocate_new',hex(push),'0x28',hex(pc+5)]) + '\n'

def pe_info(img):
    pe = struct.unpack_from('<I', img, 0x3c)[0]
    need(img[pe:pe+4] == b'PE\0\0', 'PE signature')
    machine, n = struct.unpack_from('<HH', img, pe+4)
    opt = pe + 24
    u32 = lambda i: struct.unpack_from('<I', img, i)[0]
    need(machine == 0x14c and img[opt:opt+2] == b'\x0b\x01' and u32(opt+28) == BASE, 'PE32 base')
    sec = opt + struct.unpack_from('<H', img, pe+20)[0]
    sections = {}
    for i in range(n):
        p = sec + 40*i
        name = img[p:p+8].rstrip(b'\0').decode('ascii')
        vs,rva,rawsize,off = struct.unpack_from('<IIII', img, p+8)
        sections[name] = (BASE+rva,BASE+rva+vs,off,rawsize,u32(p+36))
    text, rd, data = (sections[x] for x in ('.text','.rdata','.data'))
    need(text[0]==BASE+text[2] and rd[0]==BASE+rd[2] and data[0]==BASE+data[2] and
         text[4]==0x60000020 and rd[4]==0x40000040 and data[4]==0xc0000040, 'checked named sections')
    # The CRT descriptor is one member of the actual import directory, not a symbol-text occurrence.
    imp, extent = struct.unpack_from('<II', img, opt+104)
    desc = [(p,struct.unpack_from('<IIIII',img,p)) for p in range(imp,imp+extent-19,20)]
    hits=[]
    for p,(ilt,_,_,nm,iat) in desc:
        if not nm or img[nm:nm+12]!=b'MSVCR80.dll\0': continue
        k = SLOT-BASE-iat
        if k<0 or k%4: continue
        name = u32(ilt+k)
        if u32(iat+k)==name and img[name+2:name+15]==b'??2@YAPAXI@Z\0': hits.append((p,ilt+k,iat+k,name))
    need(hits==[(0x606d44,0x6074d8,0x4a4690,0x60ac82)] and img[THUNK-BASE:THUNK-BASE+6]==bytes.fromhex('ff2590468a00'), 'literal scalar provider')
    return text,rd,data

def raw_call(img, pc):
    off=pc-BASE
    need(img[off]==0xe8, 'near-direct E8 at '+hex(pc))
    return pc+5+struct.unpack_from('<i',img,off+1)[0]

def root_census(repo,img,text,rd,data):
    records = [x for x in table(repo/W23/'checks/constructors.tsv') if x['first_site']==hex(FIRST)]
    need(len(records)==146, '146 root records, not calls observed')
    bindings=[]
    for x in records:
        rt,slot=int(x['root'],16),int(x['slot_va'],16)
        a,leaf=(int(v,16) for v in x['call_path'].split('>'))
        wrapper=raw_call(img,a); obj=struct.unpack_from('<I',img,rt-BASE+1)[0]
        need(img[rt-BASE]==0xb9 and a==rt+5 and leaf==wrapper+0x46 and raw_call(img,leaf)==OWNER, 'root/wrapper/owner E8 identity')
        need(rd[0]<=slot<rd[1]-3 and slot==0x8a4a48+4*int(x['slot_index']) and struct.unpack_from('<I',img,slot-BASE)[0]==rt,'root slot value')
        # Includes zero-fill virtual tail. 0x28 is wrapper->member; last named field is member+0x28..+0x2b.
        need(obj%4==0 and data[0]+data[3]<=obj and obj+0x54<=data[1], 'writable image domain, nonwrapping full fields')
        need((x['class'],x['depth'],x['earlier_never_return'],x['earlier_optional'],x['first_owner'],x['first_mnemonic'],x['first_effect'])==
             ('blocked-unless-error','2','2','0',hex(OWNER),'CALL','import:'+SYMBOL),'root not unconditional')
        prefix=bytearray(img[wrapper-BASE:wrapper-BASE+75]); handler=struct.unpack_from('<I',prefix,3)[0]
        need(text[0]<=handler<text[1], 'handler literal is text, not root base')
        for o in (3,55,71):prefix[o:o+4]=b'\0'*4
        need(prefix==WRAP_PREFIX, 'changed caller stack prefix or intervening ESI assignment')
        helper=raw_call(img,wrapper+0x36); earlier=raw_call(img,helper+0x36); nested=raw_call(img,helper+0x58)
        error=raw_call(img,nested+0x4a); scaled=raw_call(img,nested+0x51)
        need(earlier in EARLIER and scaled==0x7b2480 and nested+0x51!=0x622119,'restricted earlier scaled caller')
        candidates=set(x['candidates'].split(';'))
        need(candidates=={f'{FIRST:x}:r',f'{error+0x2c:x}:n','7b24be:n'},'named graph candidates')
        need(raw_call(img,rt+15)==0x694c8c, 'later registration only')
        bindings.append((rt,wrapper,obj,slot,helper,earlier,nested,error))
    need(all(len({v[k] for v in bindings})==146 for k in (0,1,2,3,4,6)), 'one-to-one root bindings')
    need(collections.Counter(v[5] for v in bindings)==EARLIER,'split of earlier allocator helper families')
    # Census of raw near CALL/JMP opcodes, even unaligned, across the executable virtual range.
    wanted={OWNER,*[v[1] for v in bindings]}; actual=collections.defaultdict(list)
    for m in re.finditer(b'[\xe8\xe9]',img[text[2]:text[2]+text[1]-text[0]-4]):
        off=text[2]+m.start(); pc=text[0]+m.start(); target=pc+5+struct.unpack_from('<i',img,off+1)[0]
        if target in wanted: actual[target].append((pc,img[off]))
    for target,sources in [(OWNER,[v[1]+0x46 for v in bindings]),*((v[1],[v[0]+5]) for v in bindings)]:
        need(sorted(actual[target])==sorted((p,0xe8) for p in sources),'all-offset E8/E9 entry census at '+hex(target))
    return sorted(bindings)

def indexed(export,wanted):
    gz=export/'indexed/sho.text.jsonl.gz'; bands={pc & ~0xffff for pc in wanted}; got={}
    with gz.open('rb') as f, Path(str(gz)+'.widths').open('rb') as widths:
        for x in table(Path(str(gz)+'.tsv')):
            if int(x['band_va'],16) not in bands:continue
            f.seek(int(x['file_offset'])); widths.seek(int(x['widths_offset']))
            lines=gzip.decompress(f.read(int(x['compressed_bytes']))); side=widths.read(int(x['widths_bytes'])); w=0
            for line in io.BytesIO(lines):
                pc=int(line[1:line.index(b',')]); n=line.count(b'["space"')
                if pc in wanted:
                    need(pc not in got,'duplicate typed PC');got[pc]=(json.loads(line),side[w:w+n].hex(),line)
                w+=n
            need(w==len(side),'space sidecar framing')
    return got

# Compare concrete operands. Never evaluate the operations or produce register/memory states.
def R(x,n=4):return ['register',x,n]
def C(x,n=4):return ['const',x,n]
def U(x,n=4):return ['unique',x,n]
def M(x):return ['ram',x,4]
SPACE=['space','ram',0]
def op(name,out,*args):return [name,out,list(args)]
def copy(out,x):return op('COPY',out,x)
def store(addr,val):return op('STORE',None,SPACE,addr,val)

def check_typed(typed,img,bindings):
    def exact(pc,size,name,ops,widths):
        row,w,_=typed[pc]; need(row==[pc,size,name,ops] and w==widths, 'typed operand/width '+hex(pc))
    def e8(pc,target):
        need(raw_call(img,pc)==target,'raw E8 destination');exact(pc,5,'CALL',[op('INT_SUB',R(16),R(16),C(4)),store(R(16),C(pc+5)),op('CALL',None,M(target))],'08')
    def mem(base,disp,value,n):
        reg=base!=16; addr=U(26112 if reg else 30208); temp=U(41728 if n==4 else 41216,n)
        operands=(R(base),C(disp)) if reg else (C(disp),R(base))
        return [op('INT_ADD',addr,*operands),copy(temp,value),store(addr,temp)]
    for rt,wrap,obj,slot,helper,earlier,nested,error in bindings:
        exact(rt,5,'MOV',[copy(R(4),C(obj))],''); e8(rt+5,wrap); e8(wrap+0x46,OWNER)
        exact(wrap+0x24,2,'MOV',[copy(R(24),R(4))],'')
        exact(wrap+0x26,4,'MOV',mem(16,12,R(24),4),'04');e8(wrap+0x36,helper)
        exact(wrap+0x3b,3,'LEA',[op('INT_ADD',U(26112),R(24),C(40)),copy(R(4),U(26112))],'')
        exact(wrap+0x3e,8,'MOV',mem(16,24,C(0),4),'04');e8(helper+0x36,earlier);e8(helper+0x58,nested);e8(nested+0x4a,error);e8(nested+0x51,0x7b2480);e8(rt+15,0x694c8c)
        exact(helper+0x0f,1,'PUSH',[copy(U(267520),R(24)),op('INT_SUB',R(16),R(16),C(4)),store(R(16),U(267520))],'08')
        exact(helper+0x77,1,'POP',[copy(U(541440),C(0)),op('LOAD',U(541440),SPACE,R(16)),op('INT_ADD',R(16),R(16),C(4)),copy(R(24),U(541440))],'08')
        need(img[helper+0x7b-BASE:helper+0x7e-BASE]==bytes.fromhex('c20800') and typed[helper+0x7b][0][2]=='RET','callee cleanup (not proof of ESI value)')
    owner=[typed[p] for p in sorted(typed) if OWNER<=p<0x68b61e]
    need(len(owner)==71 and digest(b''.join(x[2] for x in owner))==CTOR_GRAPH and ''.join(x[1] for x in owner)==CTOR_WIDTHS,'complete 206-byte owner typed receipt')
    exact(THUNK,6,'JMP',[op('BRANCHIND',None,M(SLOT))],'')
    exact(0x68b574,2,'MOV',[copy(R(24),R(4))],'');exact(0x68b576,4,'MOV',mem(16,16,R(24),4),'04')
    exact(0x68b585,3,'LEA',[op('INT_ADD',U(26112),R(24),C(16)),copy(R(28),U(26112))],'')
    for p,pc,intervene in ((0x68b595,FIRST,0x68b597),(0x68b5cd,SECOND,0x68b5cf)):
        exact(p,2,'PUSH',[copy(U(543488),C(40)),op('INT_SUB',R(16),R(16),C(4)),store(R(16),U(543488))],'08'); e8(pc,THUNK)
        exact(intervene,5 if pc==FIRST else 3,'MOV',mem(16,32,C(1,1),1) if pc==FIRST else mem(24,32,R(0),4),'04')
        clean=typed[pc+5][0];cmp=typed[pc+8][0];branch=pc+10
        need(clean[1:3]==[3,'ADD'] and clean[3][2]==op('INT_ADD',R(16),R(16),C(4)), 'cdecl cleanup')
        need(cmp[1:3]==[2,'CMP'] and cmp[3][0]==copy(U(404736),R(12)) and cmp[3][3]==op('INT_SUB',U(405248),R(0),U(404736)), 'full EAX/EBX compare, not TEST or pointer dereference')
        exact(branch,2,'JZ',[op('CBRANCH',None,M(branch+37),R(518,1))],'')
        for off,disp,source,n in [(0,4,R(12),4),(3,8,R(12,1),1),(12,12,R(24 if pc==FIRST else 28),4),*((x,disp,R(12),4) for x,disp in zip(range(15,33,3),range(16,40,4)))]:
            exact(branch+2+off,3,'MOV',mem(0,disp,source,n),'04')
        exact(branch+8,6,'MOV',[copy(U(41728),C(0x8ac4b8)),store(R(0),U(41728))],'04')
    exact(0x68b603,3,'MOV',mem(24,36,R(0),4),'04')
    exact(0x68b606,3,'MOV',mem(24,40,R(12),4),'04');exact(0x68b609,2,'MOV',[copy(R(0),R(24))],'')
    for r,_,_ in owner:
        if FIRST+5<=r[0]<0x68b60b:
            need(not any(term[0]=='register' and 4<=term[1]<12 for _,_,args in r[3] for term in args),'stale volatile ECX/EDX input')
    # Structural path row counts only. Each listed positive arm has distinct operands at +0x0c.
    normal=[r[0][0] for r in owner if FIRST+5<=r[0][0]<SECOND and r[0][0]!=0x68b5cb]
    alternate=[FIRST+5,FIRST+8,FIRST+10,0x68b5cb,0x68b5cd,0x68b5cf]
    need(len(normal)==16 and set(alternate)<=set(typed),'producer-consumer interval shapes')
    return normal,alternate

def sealed_tables(baseline,bindings,sites):
    # Compare actual ordinary shadow edges, not just sites.tsv's target spelling.
    program=(baseline/'program.cpp').read_bytes(); pat=rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\r?\n(.*?)\r?\n\}\};'
    m=re.search(pat,program,re.S);need(m,'missing shadow-edge table'); lines=m[2].splitlines();need(len(lines)==int(m[1]),'edge count')
    edges={}; ordinary_target=collections.defaultdict(list)
    for line in lines:
        cells=line.decode('ascii').strip('{ },').split(','); pc,target,resume=(int(s,16) for s in cells[:3]);
        need(pc not in edges,'duplicate shadow edge'); edges[pc]=(target,resume,tuple(cells[3:]))
        if not cells[3:]:ordinary_target[target].append(pc)
    need(ordinary_target[OWNER]==sorted(v[1]+0x46 for v in bindings),'protected direct ctor callers')
    for rt,w,_,_,helper,early,nested,err in bindings:
        need(ordinary_target[w]==[rt+5], 'protected root/wrapper pairing')
        for p,t in ((rt+5,w),(w+0x36,helper),(w+0x46,OWNER),(helper+0x36,early),(helper+0x58,nested),(nested+0x4a,err),(nested+0x51,0x7b2480),(rt+15,0x694c8c)):
            need(edges.get(p)==(t,p+5,()),'ordinary protected call '+hex(p))
    need(not {FIRST,SECOND,0x694da1}&edges.keys(),'no grant to unbound caller/provider/CRT helper')
    services={int(r['va'],16):r for r in table(baseline/'services.tsv')}
    need(not {FIRST,SECOND,THUNK,0x694da1}&services.keys(),'no new installed service in baseline')
    for p in (0x6903b2,0x6bd6d2,0x7b2495):
        need((services[p]['service'],services[p]['import'])==('allocate_new',SYMBOL),'pre-existing helper binding')
    need((sites[THUNK]['kind'],sites[THUNK]['reason'])==('stop','indirect-or-local-branch'),'provider itself remains stopped')

def emitted_receipt(baseline,normal):
    # One count per actual listed effect between retired producer and second CALL; neither
    # CALL is counted. JZ/JMP charge one Step each, not an additional dispatch/call debit.
    code=(baseline/'bands/00680000.cpp').read_bytes().split(b'Transfer fn_0068b550(')
    need(len(code)==2,'unique generated constructor body');fn=code[1].partition(b'\ndefault:')[0]; ops={}; kernels={}; h=hashlib.sha256()
    for pc in normal:
        marker=f'case {pc:#x}:'.encode(); need(fn.count(marker)==1,'generated path label')
        case=fn.split(marker,1)[1].partition(b'\ncase ')[0]; hit=re.findall(rb'\b(op_[A-Z]+_([0-9a-f]{16}))\(m,(0x[0-9a-f]+)',case)
        need(len(hit)==1 and int(hit[0][2],16)==pc,'one kernel in emitted case '+hex(pc)); name,key,_=hit[0]
        bucket=key[:1].decode()
        if bucket not in kernels:kernels[bucket]=(baseline/'operations'/(bucket+'.cpp')).read_bytes()
        if name not in ops:
            bodies=re.findall(rb'(?:void|bool) '+name+rb'\(Client& m,u32 pc[^)]*\) \{(.*?)\n\}',kernels[bucket],re.S)
            need(len(bodies)==1 and bodies[0].count(b's.retire();')==1 and b'Step s(m,pc,' in bodies[0] and b'.call(' not in bodies[0] and b'.ret(' not in bodies[0], 'kernel retirement '+name.decode());ops[name]=bodies[0]
        h.update(marker+b'\n'+case+b'\n'+name+b'\n'+ops[name]+b'\n')
    return h.hexdigest()

def historical(repo):
    g,w=[{int(x['pc'],16):x for x in table(repo/W18/'output'/name)} for name in ('NewGuard/per_site.tsv','NewWitness/witness.tsv')]
    need(g[FIRST]['verdict']=='proved' and w[FIRST]['decision']=='outside-proposal-scope' and g[SECOND]['verdict']=='held' and w[SECOND]['decision']=='not-proven-disjoint-from-size:894620','W18 prior decision, not a grant')
    need(not {FIRST,SECOND}&{int(x['pc'],16) for x in table(repo/W18/'approved.tsv')}, 'not already approved')

def proof(repo,baseline,sites_sha):
    for name,d in PINS.items():pin(repo/name,d)
    img=(repo/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes();text,rd,data=pe_info(img);historical(repo)
    bs=root_census(repo,img,text,rd,data)
    selected={THUNK,0x694da1,0x7b2495,0x7b24be,0x694bff,0x694c05,0x6903b2,0x6bd6d2}; home={}
    for root,wrap,_,_,helper,early,nested,err in bs:
        for h,off in [(root,(0,5,15)),(wrap,WRAP_ROWS),(helper,(0x0f,0x36,0x58,0x77,0x7b)),(nested,(0x4a,0x51)),(err,(0x2c,))]:
            for o in off: selected.add(h+o);home[h+o]=h
    entries={v[0] for v in bs}|{v[1] for v in bs}|{OWNER}; incoming=collections.defaultdict(list); sites={}
    pinned=hashlib.sha256(); previous_end=0
    with (baseline/'sites.tsv').open('rb') as stream:
        def decoded():
            for line in stream:
                pinned.update(line);yield line.decode('ascii')
        reader=csv.DictReader(decoded(),delimiter='\t')
        need(reader.fieldnames=='va size ops owner mnemonic kind target reason'.split(),'baseline header')
        for x in reader:
            pc=int(x['va'],16);size=int(x['size']);trg=int(x['target'] or '0',16)
            need(previous_end<=pc and 0<size<=15 and pc+size<=1<<32,'overlapping or malformed ledger extent at '+hex(pc));previous_end=pc+size
            if pc in selected or OWNER<=pc<0x68b61e:sites[pc]=x
            if trg in entries or OWNER<=trg<0x68b61e: incoming[trg].append(pc)
    need(pinned.hexdigest()==sites_sha,'consumed site ledger digest')
    need(set(selected)<=set(sites), 'missing selected sites')
    # No listed control enters either interior; decoded branches at joins are not fallthrough grants.
    for _,wrap,*rest in bs:
        ends=(*WRAP_ROWS[1:],75)
        for start,end in zip(WRAP_ROWS,ends):
            x=sites[wrap+start]
            need(int(x['size'])==end-start and x['kind']==('call' if start in (54,70) else 'native'),'wrapper gap/extent/kind')
    known={0x68b5cb:[0x68b5a6],0x68b5cd:[0x68b5c9],0x68b601:[0x68b5dc],0x68b603:[0x68b5ff]}
    need({k:v for k,v in incoming.items() if OWNER<k<0x68b61e}==known, 'alternate listed constructor arrival')
    need(sorted(incoming[OWNER])==sorted(v[1]+0x46 for v in bs),'listed owner calls')
    for root,wrap,*_ in bs: need(incoming[wrap]==[root+5], 'listed wrapper call')
    need(all(sites[pc]['kind']=='stop' and sites[pc]['reason']=='call-thunk' and sites[pc]['target']==hex(THUNK) for pc in (FIRST,SECOND)), 'unbound stopped calls only')
    need(sites[0x694da1]['reason']=='offline:crt.constructor_dispatch' and sites[0x694c05]['reason']=='not-near-direct-call' and sites[0x694bff]['reason']=='import-value:MSVCR80.dll!_decode_pointer' and sites[0x7b24be]['kind']=='stop' and sites[0x7b2495]['kind']=='service','preserve existing barriers')
    need(all(sites[o+2]['kind']=='service' for o in EARLIER),'earlier services already exist')
    # Check every byte against W22 ownership (overlaps are not resolved by favoring an entry).
    allowed={pc:home.get(pc,int(x['owner'],16)) for pc,x in sites.items()}; points=sorted(allowed);hits=collections.defaultdict(list)
    for x in table(repo/W22/'functions.tsv'):
        h=int(x['entry_va'],16)
        for span in x['inclusive_ranges'].split(';'):
            a,b=(int(v,16) for v in span.split('-')); i=max(0,bisect.bisect_left(points,a)-1)
            while i<len(points) and points[i]<=b:
                p=points[i];end=p+int(sites[p]['size']);
                if end>a:hits[p].append((h,a<=p and end-1<=b,x['thunk']))
                i+=1
    for pc,x in sites.items():
        h=OWNER if OWNER<=pc<0x68b61e else allowed[pc]
        need(hits[pc]==[(h,True,'1' if pc==THUNK else '0')] and int(x['owner'],16)==h,'extent coverage '+hex(pc))
    typed=indexed(repo/W22,set(sites)); need(typed.keys()==sites.keys(),'typed coverage')
    for pc,x in sites.items():
        r=typed[pc][0]; need((r[1],r[2],len(r[3]))==(int(x['size']),x['mnemonic'],int(x['ops'])), 'W22/W23 ledger '+hex(pc))
        if OWNER<=pc<0x68b61e and pc not in (FIRST,SECOND):
            need(x['kind']==('branch' if r[2] in ('JZ','JMP') else 'ret' if r[2]=='RET' else 'native'), 'new owner effect '+hex(pc))
        if pc in home and r[2]=='CALL':
            if pc==home[pc]+0x2c:need(x['kind']=='stop' and x['reason'].startswith('import:MSVCP80.dll!'), 'error-arm stop')
            else:need(x['kind']=='call' and x['target']==hex(raw_call(img,pc)), 'listed direct caller')
    normal,alternate=check_typed(typed,img,bs)
    sealed_tables(baseline,bs,sites)
    emitted=emitted_receipt(baseline,normal)
    need(emitted==RETIRED_KERNELS,'changed receipt path kernels or operands')
    triples=sorted((w,rt,obj) for rt,w,obj,*rest in bs)
    need(digest(b''.join(struct.pack('<III',*t) for t in triples))==CALLER_TRIPLES,'changed source binding triples')
    # No absolute word into reviewed owner anywhere in file, aligned or unaligned (interior included).
    need(not any(struct.pack('<I',pc) in img for pc in range(OWNER,0x68b61e)), 'absolute owner word')
    interleaved=digest(b''.join(typed[pc][2]+bytes.fromhex(typed[pc][1]) for pc in sorted(typed) if OWNER<=pc<0x68b61e))
    return {'pins':PINS,'baseline_sites_sha256':sites_sha,'owner_graph_sha256':CTOR_GRAPH,'owner_widths':CTOR_WIDTHS,'normal_arm_emitted_digest':emitted,
            'first_positive_path_row_addresses':[hex(v) for v in normal],'structural_zero_arm_row_addresses':[hex(v) for v in alternate],
            'root_graph_records':len(bs),'source_triples_le32_sha256':CALLER_TRIPLES,'owner_graph_interleaved_sha256':interleaved,'earlier_helpers':{hex(k):v for k,v in EARLIER.items()},
            'root_static_domain':{'section':'.data (virtual zero-fill tail)','base_min':hex(min(v[2] for v in bs)),'base_max':hex(max(v[2] for v in bs)),
                                  'field_address':'root literal + 0x28 + 0x20','access_bytes':4,'evidence_of_traversal':False},
            'bindings':[{k:hex(n) for k,n in zip(('root','wrapper','object','slot','helper','earlier_allocator_owner','nested','error_owner'),v)} for v in bs],
            'first':'local literal candidate; no activation','second':'hold as ordinary literal; requires independently validated live receipt + operand guard before allocation'}

def peer_review(path,own):
    # Manually reviewed implementation snapshots. A new implementation needs new review, not just matching TSV rows.
    peer_pins={'ctor_receipt.hpp':'fb27cc3108b2a2b749b6559061fe411605d6fe61f2842abfd05110263e21f9e7',
               'ctor_storage.hpp':'baae4ff0a7a78db6d1b01d4b167b11adb3be7a3ca25daceff7169dbb44baad47',
               'integration.patch':'b0081388ac837dd9bcd1a6b3f628695455561e9e89d367053f554818cf7cdf68',
               'ctor_sources.hpp':'39208b8846f0c9a62b7fd4712cf8e5179b3bca5bc984d0bfbefe2d3f7399f73f'}
    for name,h in peer_pins.items():pin(path/name,h)
    expected=sorted((int(x['wrapper'],16),int(x['root'],16),int(x['object'],16),int(x['slot'],16)) for x in own['bindings'])
    src=(path/'ctor_sources.hpp').read_bytes()
    need(b'struct Source { pcode::u32 wrapper, root, base; };' in src,'wrong peer tuple order')
    rows=[tuple(int(v,16) for v in row) for row in re.findall(rb'^    \{(0x[0-9a-f]+), (0x[0-9a-f]+), (0x[0-9a-f]+)\},$',src,re.M)]
    need(rows==[t[:3] for t in expected],'peer data/triples mismatch')
    other=json.loads((path/'evidence.json').read_bytes());projection=digest(b''.join(struct.pack('<IIII',s,w,r,b) for w,r,b,s in expected))
    need(other['binding_tuple_sha']==projection and other['owner_jsonl_interleaved_widths_sha']==own['owner_graph_interleaved_sha256'] and other['retired_distance_rows']==own['first_positive_path_row_addresses'] and other['structural_other_rows']==own['structural_zero_arm_row_addresses'],'peer receipt interval or independent operands')
    need((path/'proposed.tsv').read_bytes()==(HEADER+row_for(SECOND)).encode('ascii'),'conditional consumer proposal only')
    return {'common_source_rows':len(rows),'peer_4word_projection_sha256':projection,'reviewed_implementation_pins':peer_pins,'peer_consumer_proposal_sha256':digest((path/'proposed.tsv').read_bytes())}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--repo',type=Path,default=Path.cwd());p.add_argument('--baseline',type=Path);p.add_argument('--baseline-sha');p.add_argument('--json',type=Path)
    p.add_argument('--check-proposal',type=Path,help='check this author proposal only, not an approved union')
    p.add_argument('--peer-dir',type=Path,help='compare specifically the CtorPair payload and named source snapshots')
    p.add_argument('--conditional-pair',action='store_true',help='compare two-row proposal ONLY; does not grant the second call or validate a runtime implementation')
    a=p.parse_args(); need(bool(a.baseline)==bool(a.baseline_sha),'explicit baseline needs explicit digest'); b=a.baseline or a.repo/W23/'generated';r=proof(a.repo,b,a.baseline_sha or SITES_SHA)
    if a.peer_dir:r['peer_review']=peer_review(a.peer_dir,r)
    if a.json:a.json.write_bytes((json.dumps(r,indent=2,sort_keys=True)+'\n').encode('ascii'))
    if a.check_proposal:
        expected=HEADER+row_for(FIRST)+(row_for(SECOND) if a.conditional_pair else '')
        need(a.check_proposal.read_bytes()==expected.encode('ascii'),'wrong author proposal, field/order/line ending')
    print(json.dumps({k:r[k] for k in ('baseline_sites_sha256','owner_graph_sha256','root_graph_records','earlier_helpers','first','second')},sort_keys=True))

if __name__=='__main__': main()
