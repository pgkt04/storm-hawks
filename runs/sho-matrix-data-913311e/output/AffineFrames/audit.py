"""W32 affine static witness. Only PE bytes, owner/label partitions and typed operand graphs.
No generated body import, value propagation or execution. A local projection is NOT a grant.
"""
import argparse
from bisect import bisect_right
from collections import defaultdict, deque
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import unpack_from
import sys
from typing import NamedTuple

BASE = 0x400000
W22 = 'runs/sho-script-owners-913311e/export'
W30 = 'runs/sho-aligned-storage-913311e/generated'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
INDEX = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTH = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
REGS = 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
CAT = {
 'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380': 'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11',
 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1': '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6',
}
T, S, X = 0x696cfa, 0x696d18, 0x696d0c
FAMILIES = {T: (0x8a49c0, 'Translation'), S: (0x8a49ac, 'Scaling'), X: (0x8a49b4, 'Transpose')}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
DELTA = b'pc\tout_delta\tin_delta\n'
# Negative-only intersection published by MatrixRoles/veto.tsv on both inputs
# (1b3b0d2fc3722d7361ddf7acc9dea16d2abe8ab3d838909f781ba55cacb1fade).
NOT_VETOED = {0x49facb,0x4f0ec1,0x502cb1,0x51a208,0x528771,0x528f2b,0x528fbe,0x5b42e6,0x5e89e8,0x60dd8b}
# First reviewed setup node, not a slice of every dependency of its inputs.
START = {
 0x46a9f3:0x46a9ca, 0x47faec:0x47fad0, 0x49f996:0x49f92b, 0x49facb:0x49fa6b,
 0x49fc10:0x49fbe7, 0x4a28c5:0x4a2888, 0x4af60d:0x4af5d9, 0x4c7fdb:0x4c7fc0,
 0x4d05cb:0x4d05a1, 0x4f0ec1:0x4f0e8d, 0x4f0fdd:0x4f0faa, 0x5023f7:0x502380,
 0x502cb1:0x502c8b, 0x50cc7a:0x50cc15, 0x5181a9:0x518188, 0x5182a2:0x518188,
 0x51a208:0x51a1c5, 0x5226c1:0x52269a, 0x5226ee:0x5226d7, 0x52861d:0x528594,
 0x528771:0x52873b, 0x528f2b:0x528ee9, 0x528fbe:0x528f30, 0x5686e7:0x5686ae,
 0x5b42e6:0x5b42c2, 0x6bda07:0x6bd9d7, 0x6c2511:0x6c24e4, 0x6c25de:0x6c25bf,
 0x6c3f7f:0x6c3f33, 0x6c3fa4:0x6c3f33, 0x7ce938:0x7ce916, 0x7ce960:0x7ce916,
 0x7cedc3:0x7ced3f, 0x7dd065:0x7dd043, 0x81da54:0x81da25,
}
FORK = {0x5182a2:(0x51818e,0x518287),0x6c3fa4:(0x6c3f35,0x6c3f8c),0x7ce960:(0x7ce936,0x7ce960)}
# Address evidence, not execution or reachability through any retained stop.
USE = {
 0x46a9f3:(0x46aa21,'push EBX following retained rotation'), 0x47faec:(0x47fb2c,'local address following retained rotation'),
 0x49f996:(0x49f99f,'local address'), 0x49facb:(0x49fad4,'local address'), 0x49fc10:(0x49fc20,'local address after direct call'),
 0x4a28c5:(0x4a28f3,'local address following retained rotation'), 0x4af60d:(0x4af61a,'field write +0x14'),
 0x4c7fdb:(0x4c7fe0,'RET 12 forwards EAX, not a second release of service arguments'),
 0x4d05cb:(0x4d05d0,'local address'), 0x4f0ec1:(0x4f0ec6,'EAX overwritten; no stable local address'),
 0x4f0fdd:(0x4f0fe2,'next call, no EAX use or proven later object identity'),
 0x5023f7:(0x50245c,'field write [EDI+0x30]'),0x502cb1:(0x502cbe,'local address'),0x50cc7a:(0x50cc99,'local address after direct call'),
 0x5181a9:(0x5181e6,'field write +0x30'),0x5182a2:(0x5182df,'field write +0x30'),0x51a208:(0x51a20d,'field read +0x30 EBP-relative'),
 0x5226c1:(0x5226ca,'local address'),0x5226ee:(0x5226f7,'local address'),0x52861d:(0x528627,'local address'),
 0x528771:(0x528784,'conditional local address'),0x528f2b:(0x528fc3,'local address after second retained affine'),
 0x528fbe:(0x528fcb,'local address'),0x5686e7:(0x56871a,'local address following retained rotation'),
 0x5b42e6:(0x5b42f7,'local address following retained multiply'),0x6bda07:(0x6bda3f,'field write +0x30'),
 0x6c3f7f:(0x6c3f89,'RET 4 EAX forwarded'),0x6c3fa4:(0x6c3fae,'RET 4 EAX forwarded'),
 0x7ce938:(0x7ce947,'global address'),0x7ce960:(0x7ce965,'global EAX literal'),0x7cedc3:(0x7cedcd,'local address'),
 0x7dd065:(0x7dd11e,'conditional local address'),0x81da54:(0x81da59,'local address'),
}
HOLD = {0x51a208:'EBP-0x90, no proven ESP relation across 0x51a166 indirect call',
        0x81da54:'live-in x87 operand behind multi-source join and _CIpow stops',
        0x7ce938:'fixed global',0x7ce960:'fixed global',0x6c2511:'unowned',0x6c25de:'unowned'}
EXTERNAL = {0x46a9f3:'EBX from [EBP+16]',0x4c7fdb:'incoming ECX',0x4f0ec1:'indexed ECX',
            0x4f0fdd:'EAX+0x120',0x5023f7:'ESI+0xb0',0x6c3f7f:'EDX from [EBP+8]',0x6c3fa4:'EAX from [EBP+8]'}


def require(ok, why):
    if not ok:
        raise ValueError(why)


def digest(b):
    return sha256(b).hexdigest()


def pinned(path, h):
    b = path.read_bytes()
    require(digest(b) == h, str(path))
    return b


def table(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')


def row(pc, owner, t):
    slot, name = FAMILIES[t]
    return (f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t{t:#x}\t{slot:#x}\tmatrix_{name.lower()}\n').encode('ascii')


def selected(raw, pin, known):
    require(raw.startswith(HEADER) and digest(raw) == pin, 'selection header/pin')
    byline = {line:pc for pc,line in known.items()}
    result = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc = byline.get(line)
        require(pc is not None and (not result or result[-1] < pc), 'held, unknown or unordered selection')
        result.append(pc)
    return result


def pe(b):
    nt = unpack_from('<I',b,60)[0]
    require(b[nt:nt+4] == b'PE\0\0' and unpack_from('<H',b,nt+24)[0] == 0x10b and
            unpack_from('<I',b,nt+52)[0] == BASE, 'PE32')
    desc = unpack_from('<I',b,nt+128)[0]
    slots = {}
    while True:
        lookup,_,_,name,iat = unpack_from('<5I',b,desc)
        if not name: break
        if b[name:b.index(0,name)] == b'd3dx9_36.dll':
            for target,(slot,suffix) in FAMILIES.items():
                cell = lookup + slot - BASE - iat
                hint = unpack_from('<I',b,cell)[0]
                require(hint == unpack_from('<I',b,slot-BASE)[0] and
                        b[hint+2:b.index(0,hint+2)] == ('D3DXMatrix'+suffix).encode() and
                        b[target-BASE:target-BASE+6] == b'\xff\x25'+slot.to_bytes(4,'little'), 'import/thunk')
                slots[hex(target)] = list(map(hex,(desc+BASE,cell+BASE,hint+BASE,slot)))
        desc += 20
    require(len(slots)==3, 'missing DLL')
    raw = {}
    for m in re.finditer(b'\xe8',b[0x1000:0x4a37f3]):
        i = m.start()+0x1000
        t = i+BASE+5+unpack_from('<i',b,i+1)[0]
        if t in FAMILIES: raw[i+BASE] = t
    return slots,raw


class Site(NamedTuple):
    owner:int
    size:int
    m:str
    kind:str
    target:int
    reason:str
    ops:int


def partition(fn, data, wanted, program):
    spans = []
    for f in table(fn):
        for group in f['inclusive_ranges'].split(';'):
            start, last = map(lambda x:int(x,16),group.split('-'))
            spans.append((start,last,int(f['entry_va'],16)))
    spans.sort()
    def owner(pc):
        lo,hi,o = spans[bisect_right(spans,(pc,1<<32))-1]
        return o if lo<=pc<=hi else 0
    owners = {owner(p) for p in wanted} | {0x4d7b70,0x5a74f0,*FAMILIES}
    members = {hex(o).encode() for o in owners if o}
    rows, callers, targets = {}, defaultdict(list), defaultdict(list)
    edges = {}
    for line in program.splitlines():
        if not line.startswith(b'{0x'):continue
        fields=line[1:].split(b'}',1)[0].split(b',')
        if len(fields) not in (3,4) or (len(fields)==4 and not fields[-1].startswith(b'FrameAction::')):continue
        if not all(v.startswith(b'0x') for v in fields[:3]):continue
        pc,t,r = [int(v,16) for v in fields[:3]]
        edges[pc]=(t,r)
        if t in owners: callers[t].append(r)
    # Sparse table index for any nested direct-call suffix. No generated bodies.
    bands={}
    def add(fields):
        a,n,k,o,m,kind,t,z = fields
        va,size,own = int(a,16),int(n),int(o or b'0',16)
        require(owner(va)==own==owner(va+size-1),'owner boundary')
        rows[va] = Site(own,size,m.decode(),kind.decode(),int(t or b'0',16),z.decode(),int(k))
        return rows[va]
    pos=data.index(b'\n')+1
    for line in data.splitlines()[1:]:
        fields=line.split(b'\t');a,_,_,o,_,kind,t,_=fields
        bands.setdefault(a[:5],pos-1)
        pos+=len(line)+1
        if t:targets[int(t,16)].append(int(a,16))
        if o in members or (not o and (b'0x6c2400'<=a<=b'0x6c2600' or b'0x7fa700'<=a<=b'0x7fa800')):add(fields)
    def label(v):
        if v in rows:return rows[v]
        k=hex(v).encode(); start=data.index(b'\n'+k+b'\t',bands[k[:5]])+1
        return add(data[start:data.index(b'\n',start)].split(b'\t'))
    # Discover rows structurally first, so each compressed typing band is read only once.
    for pc in START:
        if not owner(pc):continue
        pending=[(pc+5,(),False)];seen=set()
        while pending:
            vertex=pending.pop()
            if vertex in seen:continue
            v,stack,outer = vertex; seen.add(vertex)
            require(len(seen)<65536 and len(stack)<24,f'unclosed suffix {pc:#x}')
            s=label(v);following=v+s.size
            if s.kind=='call':
                require(edges[v]==(s.target,following) and owner(following)==s.owner and owner(s.target)==s.target,'direct join')
                pending.append((s.target,stack+(following,),outer))
            elif s.kind=='ret':
                if stack: pending.append((stack[-1],stack[:-1],outer))
                elif not outer:
                    for r in callers[s.owner]:
                        require(label(r-5).kind=='call' and owner(r-5)==owner(r),'foreign resume')
                        pending.append((r,(),True))
            elif s.kind in ('native','branch'):
                if s.m!='JMP' and owner(following)==s.owner:pending.append((following,stack,outer))
                if s.kind=='branch' and owner(s.target)==s.owner:pending.append((s.target,stack,outer))
    return rows,callers,targets


class IR(NamedTuple):
    code:bytes
    ops:list
    widths:bytes
    listing:bytes


def typed(export, b, rows):
    p = export/'indexed'
    index = pinned(p/'sho.text.jsonl.gz.tsv',INDEX)
    listing = pinned(p/'sho.text.jsonl.gz',LIST)
    widths = pinned(p/'sho.text.jsonl.gz.widths',WIDTH)
    pinned(p/'sho.text.jsonl.gz.registers.tsv',REGS)
    bands = {pc&~65535 for pc in rows}
    ir = {}
    for item in table(index):
        if int(item['band_va'],16) not in bands: continue
        start = int(item['file_offset'])
        member = gzip.decompress(listing[start:start+int(item['compressed_bytes'])])
        wi = int(item['widths_offset'])
        for line in member.splitlines(keepends=True):
            va = int(line[1:line.index(b',')]); n = line.count(b'["space",')
            if va in rows:
                _,size,m,ops = json.loads(line)
                site = rows[va]
                require((size,m,len(ops))==(site.size,site.m,site.ops),'IR/partition mismatch')
                ir[va] = IR(b[va-BASE:va-BASE+size],ops,widths[wi:wi+n],line)
            wi += n
        require(wi==int(item['widths_offset'])+int(item['widths_bytes']),'selector partition')
    require(ir.keys()==rows.keys(),'missing typed rows')
    return ir


ESP = ['register',16,4]
RAM = ['space','ram',0]
ST = ['register',0x1100,10]


def literal(v):
    return ['const',v,4]


def check_call(va, t, i):
    require(i.code == b'\xe8'+(t-va-5).to_bytes(4,'little',signed=True) and i.widths==b'\x08' and
            i.ops==[['INT_SUB',ESP,[ESP,literal(4)]],['STORE',None,[RAM,ESP,literal(va+5)]],
                    ['CALL',None,[['ram',t,4]]]],'E8 graph')


def push(i):
    code = i.code
    if len(code)==1 and 0x50<=code[0]<=0x57:
        src = ['register',(code[0]-0x50)*4,4]
        value = ['unique',0x41500,4]
        copy = [['COPY',value,[src]]]
    else:
        require((code[0],len(code)) in ((0x6a,2),(0x68,5)), 'push bytes')
        src = literal(int.from_bytes(code[1:],'little',signed=True)&0xffffffff)
        value = ['unique',543488 if code[0]==0x6a else 544512,4]
        copy = [['COPY',value,[src]]]
    require(i.widths==b'\x08' and i.ops==copy+[['INT_SUB',ESP,[ESP,literal(4)]],
                                          ['STORE',None,[RAM,ESP,value]]],'push graph')
    return src


def esp_disp(code, at):
    mod = code[at] >> 6
    require(mod<3 and code[at]&7==4 and code[at+1]==0x24 and len(code)==at+2+(0,1,4)[mod],'esp addressing')
    return int.from_bytes(code[at+2:],'little',signed=True)


def addr(ops,disp):
    if not disp: return ESP
    name,d,src = ops[0]
    require(name=='INT_ADD' and d[0]=='unique' and d[2]==4 and src==[literal(disp),ESP],'address graph')
    return d


def lea(i, reg):
    require(i.code[0]==0x8d and reg==['register',((i.code[1]>>3)&7)*4,4] and not i.widths,'LEA result')
    disp = esp_disp(i.code,1)
    require(i.ops[-1]==['COPY',reg,[addr(i.ops,disp)]] and len(i.ops)==2,'LEA graph')
    return disp


def store(i):
    # Only D9 /2 or /3 m32real, or MOVSS m32,XMMn. No interpretation of bits.
    x87 = i.code[0]==0xd9
    if x87:
        ext = (i.code[1]>>3)&7
        require(ext in (2,3),'x87 store width')
        source,convert = ST,'FLOAT2FLOAT'
        pops = [['COPY',['register',0x1100+16*j,10],[['register',0x1110+16*j,10]]] for j in range(7)]
        require((i.ops[-7:]==pops) == (ext==3),'FST vs FSTP')
    else:
        require(i.code[:3]==b'\xf3\x0f\x11','MOVSS width')
        source,convert = ['register',0x1200+64*((i.code[3]>>3)&7),4],'COPY'
    off = esp_disp(i.code,1 if x87 else 3)
    indices = [j for j,op in enumerate(i.ops) if op[0]=='STORE']
    require(len(indices)==1 and indices[0]>=1,'single argument store')
    index=indices[0]
    dest = addr(i.ops,off)
    temp = i.ops[index-1][1]
    require(temp[0]=='unique' and temp[2]==4 and i.ops[index-1]==[convert,temp,[source]] and
            i.ops[index]==['STORE',None,[RAM,dest,temp]] and i.widths==b'\x04','m32 argument graph')
    return off


def regbytes(node):
    if not node or node[0]!='register': return set()
    return set(range(node[1],node[1]+node[2]))


FLAGS = {512,514,516,518,519,523}
COND = set(range(0x1090,0x1094))
CLOBBER = set(range(4,12)) | FLAGS | COND | {0x1200+64*x+y for x in range(8) for y in range(16)}


def uses(ops):
    seen,refs = set(),set()
    for _,d,src in ops:
        for arg in src:
            regs = regbytes(arg)
            if not regs.isdisjoint(range(0x280,0x284)): regs |= FLAGS
            if regs & {0x10a2,0x10a3}: regs |= COND
            refs |= regs-seen
        seen |= regbytes(d)
    return refs,seen


def suffix(start,rows,ir,callers):
    # Undefined byte reachability. Match nested E8/RET exactly and permit at most
    # one enclosing direct caller. Stops and services are never bypassed.
    q = deque([(start,(),False,CLOBBER|set(range(4)),())]); seen = defaultdict(set)
    hits,first,ends,joins = [],set(),set(),set()
    while q:
        v,stack,outer,left,path = q.popleft()
        live = left-seen[v,stack,outer]
        if not live: continue
        seen[v,stack,outer] |= live
        site = rows[v]
        if site.kind not in ('ret','native','branch','call'):
            ends.add((hex(v),site.kind,site.reason)); continue
        read,kill = uses(ir[v].ops)
        path = path+(hex(v),)
        if live & read & CLOBBER:
            hits.append(dict(path=path,bytes=list(map(hex,sorted(live&read&CLOBBER))),matched=outer))
        if live & (read|kill) & {0,1,2,3}:
            first.add((hex(v),'read' if live&read&{0,1,2,3} else 'overwrite'))
        left = live-(read|kill)
        if site.kind=='call':
            check_call(v,site.target,ir[v])
            joins.add((hex(v),hex(site.target),hex(v+5)))
            q.append((site.target,stack+(v+5,),outer,left,path))
        elif site.kind=='ret':
            if stack:
                q.append((stack[-1],stack[:-1],outer,left,path))
            elif not outer and callers[site.owner]:
                for addr in callers[site.owner]:
                    require(addr in rows and rows[addr].owner==rows[addr-5].owner and rows[addr-5].target==site.owner,'matched return')
                    check_call(addr-5,site.owner,ir[addr-5])
                    joins.add((hex(v),hex(addr-5),hex(addr)))
                    q.append((addr,(),True,left,path))
            else:ends.add((hex(v),site.kind,ir[v].code.hex()))
        else:
            todo = [] if site.m=='JMP' else [v+site.size]
            if site.kind=='branch': todo.append(site.target)
            for target in todo:
                if target in rows and rows[target].owner==site.owner:
                    q.append((target,stack,outer,left,path))
                else: ends.add((hex(v),'owner break',hex(target)))
    return dict(visited=len(seen),first_eax=sorted(first),cuts=sorted(ends),joins=sorted(joins),hazards=hits)


def ret_pop(i):
    require(i.code==b'\xc3' or (len(i.code)==3 and i.code[0]==0xc2),'near return')
    pop=int.from_bytes(i.code[1:],'little')
    eip=['register',0x284,4]
    adds=[['INT_ADD',ESP,[ESP,literal(n)]] for n in ([4,pop] if pop else [4])]
    require(i.ops==[['LOAD',eip,[RAM,ESP]]]+adds+[['RETURN',None,[eip]]],'RET does not release owner arguments')
    return pop


def bounds(owner,delta,rows,ir):
    # Structural local bounds under the owner's normal frame convention. Never
    # infer ESP from other, stopped calls. Runtime stack and FS checks mandatory.
    require(ir[owner].code==b'\x55' and ir[owner+1].code==b'\x8b\xec' and ir[owner+3].code==b'\x83\xe4\xf0','aligned prologue')
    reserve=next(v for v in range(owner+6,owner+24) if v in ir and ir[v].code[:2] in (b'\x81\xec',b'\x83\xec'))
    count=int.from_bytes(ir[reserve].code[2:],'little',signed=True)
    require(['INT_SUB',ESP,[ESP,literal(count)]] in ir[reserve].ops,'local allocation graph')
    # Pushes of callee-saved registers, then the SEH cookie where present.
    end={0x47f9f0:0x47fa08,0x49f8e0:0x49f8e9,0x49fa20:0x49fa29,0x49fb50:0x49fb68,
         0x4a2400:0x4a2417,0x4af2d0:0x4af2f4,0x4cf760:0x4cf784,0x502c60:0x502c70,
         0x50cae0:0x50cb04,0x5180f0:0x518103,0x5225c0:0x5225d5,0x528540:0x528554,
         0x528710:0x528719,0x528e50:0x528e65,0x568630:0x568645,0x5b4270:0x5b427c,
         0x6bd870:0x6bd891,0x7cec90:0x7cec9b,0x7dcf20:0x7dcf3f,0x81d740:reserve}[owner]
    saved=[v for v in range(reserve+1,end+1) if v in ir and 16 in uses(ir[v].ops)[1]]
    for v in saved:
        require(rows[v].m=='PUSH' and push(ir[v])[1] in (0,12,24,28),'saved word')
    lo=16+4*len(saved)
    require(lo<=delta and delta+64<=lo+count,'overlap with frame saves or ceiling')
    return dict(sub=hex(reserve),saved=list(map(hex,saved)),local=[hex(lo),hex(lo+count)],out=[hex(delta),hex(delta+64)])


def fld(i):
    # Memory-source certificate, not an x87 calculation. Register-copy FLD
    # and x87 constants are distinct forms and never guest memory reads.
    c=i.code
    if c==b'\xd9\xc0':
        require(i.ops[0][2]==[ST] and not i.widths,'ST0 copy')
        return 'ST0 copy'
    require(c[0]==0xd9 and (c[1]>>3)&7==0 and i.ops[-1][:2]==['FLOAT2FLOAT',ST],'m32real FLD')
    src=i.ops[-1][2][0]
    if c[1]==5:
        require(src==['ram',int.from_bytes(c[2:],'little'),4] and not i.widths,'absolute FLD')
        return f'[{src[1]:#x}]'
    base=(c[1]&7)*4; reg=['register',base,4]
    if base==16:
        disp=esp_disp(c,1); at=addr(i.ops,disp)
    else:
        disp=int.from_bytes(c[2:],'little',signed=True);at=reg
        if disp:
            at=i.ops[0][1]
            require(i.ops[0]==['INT_ADD',at,[reg,literal(disp & 0xffffffff)]],'base plus displacement')
    require(i.widths==b'\x04' and src[2]==4 and i.ops[-2]==['LOAD',src,[RAM,at]],'FLD source width')
    return '[%s+%#x]'%(('EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI')[base//4],disp)


def external(pc,src,seq,ir):
    # Last actual writer of the PUSH source, including aliases before SUB.
    defs=[v for v in seq if regbytes(src)&uses(ir[v].ops)[1]]
    if pc==0x4c7fdb:
        require(not defs and src==['register',4,4],'incoming ECX')
        return
    if pc==0x4f0ec1: return  # already vetoed by volatile input
    d=defs[-1];i=ir[d]
    if pc in (0x46a9f3,0x6c3f7f,0x6c3fa4):
        off=16 if pc==0x46a9f3 else 8
        require(i.code==bytes([0x8b,0x45+2*src[1],off]) and i.widths==b'\x04' and
                i.ops==[['INT_ADD',i.ops[0][1],[['register',20,4],literal(off)]],['LOAD',i.ops[1][1],[RAM,i.ops[0][1]]],
                        ['COPY',src,[i.ops[1][1]]]],'external argument via EBP')
    elif pc==0x5023f7:
        require(i.code==bytes.fromhex('8dbeb0000000') and i.ops==[['INT_ADD',i.ops[0][1],[['register',24,4],literal(176)]],
                ['COPY',src,[i.ops[0][1]]]],'external EDI')
    else:
        require(pc==0x4f0fdd and i.code==bytes.fromhex('0520010000') and ['INT_ADD',src,[src,literal(0x120)]] in i.ops,'external EAX')


def use_delta(pc,i,delta):
    # Number of still-pending later PUSH words at the consumer, not an
    # argument correction at this site. Later stopped calls stay stopped.
    if i.code[0]==0x8d:
        words=2 if pc==0x7dd065 else int(pc in {0x49f996,0x49facb,0x49fc10,0x50cc7a,0x5226c1,0x5226ee,0x52861d,0x528fbe,0x7cedc3})
        require(lea(i,i.ops[-1][1])+16-4*words==delta,'later local address')
        return words
    if i.code[0]==0x89:
        require(esp_disp(i.code,1)+16==delta+0x30,'field write')
    else:
        require(pc==0x4af60d and store(i)+16==delta+0x14,'field write MOVSS')
    return 0


def frame(pc,rows,ir,targets,services):
    owner = rows[pc].owner
    v = START[pc]; seq=[]
    while v<pc:
        require(rows[v].owner==owner and rows[v].kind in ('branch','native','service','call'), 'setup discontinuity')
        seq.append(v)
        if pc in FORK and v==FORK[pc][0]:
            require(rows[v].target==FORK[pc][1],'conditional fork')
            v = FORK[pc][1]
        else: v += rows[v].size
    require(v==pc and rows[pc+5].owner==owner,'resume owner')
    ingress = [(hex(src),hex(a)) for j,v in enumerate(seq+[pc]) for a in range(v,v+rows[v].size)
               if a!=seq[0] for src in targets[a] if src!=seq[j-1] or a!=v]
    held = [HOLD[pc]] if pc in HOLD else []
    if ingress: held.append('interior direct ingress')
    # A SUB of twelve or three still-outstanding cdecl argument pushes.
    reserved = [j for j,a in enumerate(seq) if ir[a].code==b'\x83\xec\x0c' or rows[a].kind=='service']
    require(len(reserved)==1,'ambiguous reservation')
    j = reserved[0]; alloc = seq[j]; ci = ir[alloc]
    if rows[alloc].kind=='service':
        require(services[alloc]==b'memory_set\tMSVCR80.dll!memset' and rows[alloc].target==0x695020,'cdecl identity')
        check_call(alloc,0x695020,ci)
        p = [a for a in seq[:j] if 16 in uses(ir[a].ops)[1]]
        require(len(p)==3 and push(ir[p[0]])==literal(64),'three live cdecl words')
        for a in p[1:]:push(ir[a])
        how = 'reuse cdecl '+','.join(map(hex,p))
    else:
        require(['INT_SUB',ESP,[ESP,literal(12)]] in ci.ops,'reservation graph')
        how = 'SUB ESP,12'
    body = seq[j+1:]
    pushed = [a for a in body if 16 in uses(ir[a].ops)[1]]
    require(len(pushed)==1 and rows[pushed[0]].m=='PUSH','ambiguous output push')
    arg = pushed[0]; src = push(ir[arg]); stores={}; loads=[]
    for a in body:
        node = ir[a]
        if a!=arg and any(op[0]=='STORE' for op in node.ops):
            off = store(node)
            if off<12:
                require(off in (0,4,8) and off not in stores and a<arg,'overlapping or misordered slot')
                stores[off] = a
        if rows[a].m in ('FLD','FLDZ','FLD1','MULSS','ADDSS','SUBSS','DIVSS','FDIV','FADD','FMUL','FABS','FSQRT'):
            loads.append(hex(a))
    require(set(stores)=={0,4,8},'incomplete scalar words')
    regdefs = [a for a in body if a<arg and regbytes(src)&uses(ir[a].ops)[1]]
    out,delta = '',0
    proof={}
    if pc in EXTERNAL:
        external(pc,src,seq,ir)
        out = EXTERNAL[pc]
    elif pc in HOLD and pc!=0x81da54: out = HOLD[pc]
    else:
        d = regdefs[-1]; delta = lea(ir[d],src)+4
        require(delta>=16 and delta%4==0 and delta+64<=0xffffffff,'stack range')
        out = f'ESP+{delta:#x} from {d:#x}'
        proof=bounds(owner,delta,rows,ir)
        if rows[alloc].kind=='service':
            reg=push(ir[p[2]])
            pre=next(a for a in reversed(seq[:j]) if a<p[2] and regbytes(reg)&uses(ir[a].ops)[1])
            earlier=lea(ir[pre],reg)+4+4*sum(a>pre for a in p)
            require(earlier==delta,'reused cdecl destination mismatch')
            proof['earlier_memset_lea']=hex(pre)
        proof['later_pending_words']=use_delta(pc,ir[USE[pc][0]],delta)
    proof['owner_ret_pop']={hex(a):ret_pop(ir[a]) for a,r in rows.items() if owner and r.owner==owner and r.kind=='ret'}
    proof['service_pop']=16
    proof['fld_inputs']={hex(a):fld(ir[a]) for a in (body if rows[alloc].kind=='service' else seq) if rows[a].m=='FLD'}
    # Emit *raw* and *typed* breadcrumbs separately: repeated FSTs do not
    # mean repeated arithmetic; the only ABI objects are the four stores.
    raw = b''.join(ir[a].code for a in seq+[pc,pc+5])
    graph = b''.join(ir[a].listing for a in seq+[pc,pc+5])
    use = None
    if pc in USE:
        a,what = USE[pc]; require(rows[a].owner==owner,'consumer owner')
        use = [hex(a),ir[a].code.hex(),rows[a].m,what]
    return dict(start=hex(seq[0]),jump=tuple(map(hex,FORK.get(pc,()))),reservation=[hex(alloc),how],
        scalar_inputs=loads, words=[[hex(a),rows[a].m,ir[a].code.hex()] for a in [arg,stores[0],stores[4],stores[8]]],
        out=out,delta=delta,consumer=use,raw=digest(raw),typed=digest(graph),selectors=b''.join(ir[a].widths for a in seq+[pc,pc+5]).hex(),
        ingress=ingress,proof=proof,holds=held)


def projection(data,svc,chosen,raw):
    # Project *only* substitutions, preserving every unrelated byte.
    idx=0; h=sha256(); services=svc.splitlines(keepends=True)
    for pc in chosen:
        site = hex(pc).encode()+b'\t5\t3\t'
        start=data.index(b'\n'+site,idx)+1
        at=data.index(b'\tCALL\t',start); end=data.index(b'\n',at)+1
        t=raw[pc]; name=FAMILIES[t][1]
        require(data[at:end]==f'\tCALL\tstop\t{t:#x}\tcall-thunk\n'.encode(),'wrong predecessor stop')
        h.update(memoryview(data)[idx:at]); h.update(f'\tCALL\tservice\t{t:#x}\t\n'.encode()); idx=end
        services.append(f'{pc:#x}\tmatrix_{name.lower()}\td3dx9_36.dll!D3DXMatrix{name}\n'.encode())
    h.update(memoryview(data)[idx:]); services[1:] = sorted(services[1:],key=lambda l:int(l.split(b'\t')[0],16))
    return h.hexdigest(),digest(b''.join(services))


def audit(a):
    repo = a.root; base = repo/a.baseline; export = repo/W22
    require(CAT.get(a.baseline_sha)==a.baseline_catalog_sha,'unsealed predecessor')
    catalog = json.loads(pinned(base/'generated.json',a.baseline_catalog_sha))
    require(catalog['files']['sites.tsv']==a.baseline_sha,'catalog/site mismatch')
    data = pinned(base/'sites.tsv',a.baseline_sha); svc = pinned(base/'services.tsv',catalog['files']['services.tsv'])
    services = {int(l.split(b'\t')[0],16):l.split(b'\t',1)[1] for l in svc.splitlines()[1:]}
    image = pinned(repo/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    pinned(repo/'tools/offline/checkpoints.tsv',POLICY)
    slots,raw = pe(image)
    gaps = pinned(base/'gaps.tsv',catalog['files']['gaps.tsv'])
    extra = {p for p,t in raw.items() if t!=X and p not in START}
    require(extra=={0x6600de,0x6601be},'unaccounted literal')
    gap_hits = {hex(p):r for r in table(gaps) for p in extra if int(r['start'],16)<=p and p+5<=int(r['end_exclusive'],16)}
    require(len(gap_hits)==2,'unlisted gap discrepancy')
    program=pinned(base/'program.cpp',catalog['files']['program.cpp'])
    rows,callers,targets=partition(pinned(export/'functions.tsv',FUNCS),data,raw,program)
    ir=typed(export,image,rows)
    for t,(slot,name) in FAMILIES.items():
        require(ir[t].ops==[['BRANCHIND',None,[['ram',slot,4]]]] and rows[t].kind=='stop' and rows[t].owner==t,'thunk graph')
        require(targets[t]==[p for p,v in raw.items() if p not in extra and v==t],'unexpected thunk edge')
    require(ir[0x4d7b89].code==bytes.fromhex('d9849198300000') and rows[0x4d7b89].m=='FLD' and
            rows[0x4d7b90].kind=='ret' and rows[0x52269a].target==0x4d7b70,'ST0 producer')
    # All overlapping LE32s, including byte-misaligned values. The top two
    # bytes of every text VA are in 0x0040..0x008a; filter only by that fact.
    words=defaultdict(list)
    for match in re.finditer(rb'[\x40-\x8a]\x00',image):
        offset=match.start()-2
        if offset>=0:words[unpack_from('<I',image,offset)[0]].append(offset)
    evidence={}; local={}; known={}; deltas={}
    for pc,t in raw.items():
        if pc in extra: continue
        site=rows[pc]; owner=site.owner
        require((site.m,site.target,site.kind,site.reason)==('CALL',t,'stop','call-thunk'),'affine stop')
        check_call(pc,t,ir[pc])
        line=row(pc,owner,t)
        if t==X:
            # Tuple binding only. No transpose approval or local semantics here.
            if owner and rows[pc+5].owner==owner:known[pc]=line
            continue
        result=frame(pc,rows,ir,targets,services)
        result.update(owner=hex(owner),target=hex(t),resume=hex(pc+5))
        addresses=list(range(START[pc]+1,pc+5+rows[pc+5].size))
        if pc in FORK:
            v,target=FORK[pc]; addresses=[a for a in addresses if a<v+rows[v].size or a>=target]
        result['absolute']=[(hex(off),hex(a)) for a in addresses for off in words.get(a,())]
        if result['absolute']:result['holds'].append('overlapping absolute word')
        if owner:
            result['suffix']=suffix(pc+5,rows,ir,callers)
            if result['suffix']['hazards']:result['holds'].append('volatile read before kill')
            controls=[hex(v) for v,s in rows.items() if s.owner==owner and s.m in ('FLDCW','LDMXCSR','FRSTOR','FXRSTOR','FINIT','FNINIT')]
            if controls:result['holds'].append('dynamic control '+','.join(controls))
        evidence[hex(pc)] = result
        if not result['holds']:
            local[pc]=known[pc]=line
            deltas[pc]=f"{pc:#x}\t{result['delta']:#x}\t0x0\n".encode()
    proposal=HEADER+b''.join(local.values()); offsets=DELTA+b''.join(deltas.values())
    report=dict(baseline=a.baseline_sha,catalog=a.baseline_catalog_sha,imports=slots,extra=gap_hits,
                proposed=digest(proposal),deltas=digest(offsets),eligible=list(map(hex,local)),affine=evidence)
    known={pc:line for pc,line in known.items() if pc in NOT_VETOED}
    review=HEADER+b''.join(known.values())
    report['after_veto_upper_bound']=digest(review)
    require(bool(a.approved)==bool(a.approved_sha) and (not a.post or a.approved),'approval inputs')
    if a.approved:
        chosen=selected((repo/a.approved).read_bytes(),a.approved_sha,known)
        hashes=projection(data,svc,chosen,raw)
        report.update(selected=list(map(hex,chosen)),approved_sha=a.approved_sha,projection=hashes)
        if a.post:
            post=repo/a.post; cat=json.loads((post/'generated.json').read_bytes())
            for path,h in zip(('sites.tsv','services.tsv'),hashes):
                require(cat['files'][path]==h,'post delta: '+path)
                pinned(post/path,h)
            for path,h in catalog['files'].items():
                if path=='program.cpp' or path.startswith('operations/'):
                    require(cat['files'][path]==h,'operation or dispatch drift')
                    pinned(post/path,h)
            if chosen:
                require(cat['inputs']['compiler']['runs/sho-matrix-data-913311e/approved.tsv']==a.approved_sha,'approval provenance')
            report['post']=hashes
    if a.format=='review':return review
    if a.format=='tsv':return proposal
    if a.format=='deltas':return offsets
    return (json.dumps(report,sort_keys=True,indent=2)+'\n').encode('ascii')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    parser.add_argument('--baseline',type=Path,default=Path(W30))
    parser.add_argument('--baseline-sha',default=next(iter(CAT)))
    parser.add_argument('--baseline-catalog-sha',default=next(iter(CAT.values())))
    parser.add_argument('--approved',type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--post',type=Path)
    parser.add_argument('--format',choices=('json','tsv','deltas','review'),default='json')
    sys.stdout.buffer.write(audit(parser.parse_args()))
