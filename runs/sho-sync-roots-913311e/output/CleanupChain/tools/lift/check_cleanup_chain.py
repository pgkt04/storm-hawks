"""Static graph/byte joins for the two W31 long-exit holds. No guest evaluation."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass, replace
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

W22 = 'runs/sho-script-owners-913311e/export'
W31 = 'runs/sho-mutex-issuance-913311e'
W34 = 'runs/sho-switch-data-913311e'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PINS = {'functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
        'indexed/sho.text.jsonl.gz':'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        'indexed/sho.text.jsonl.gz.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
        'indexed/sho.text.jsonl.gz.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'}
OLD = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
INDEX = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
CTORS = '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16'
BASE_SITES = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
BASE_CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
IMG_JSON = 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
HEAD = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
CREATE, CLOSE, WAIT, RELEASE = 0x8a40fc, 0x8a40f8, 0x8a40f4, 0x8a40f0
REGISTER, ONEXIT, DECODER, PROLOG, DELETE, DELETE_SLOT = 0x694c8c,0x694bed,0x8a4564,0x69557c,0x69501a,0x8a4658
IAT = {CREATE:'KERNEL32.dll!CreateMutexA', CLOSE:'KERNEL32.dll!CloseHandle',
       WAIT:'KERNEL32.dll!WaitForSingleObject', RELEASE:'KERNEL32.dll!ReleaseMutex',
       DECODER:'MSVCR80.dll!_decode_pointer',DELETE_SLOT:'MSVCR80.dll!??_V@YAXPAX@Z'}
LANES = ((1641,0x89a350,0xa6ecd0,0x8a2b40),(1643,0x89a390,0xa6ed38,0x8a2b80))
ALIASES = ((0x5b62a0,0x5b631f,0x5b6331,0x5b6391),(0x5bf4a0,0x5bf50a,0x5bf513,0x5bf564))
# Co-reviewed semaphore identities are eligible only for preserving an exact combined post delta.
# They are not graph certificates or proposals from this prover.
OTHER = [(r+11,r,r+17,0x8a40b0,'semaphore_create',r+22,c,r+27,x,x+6)
         for r,c,x in ((0x897250,0xa67558,0x8a1340),(0x897280,0xa6755c,0x8a1350))]


def need(ok, why):
    if not ok: raise ValueError(why)


def digest(data): return sha256(data).hexdigest()
def seal(path, pin):
    data = path.read_bytes()
    need(digest(data)==pin, f'seal: {path}')
    return data


def tsv(data): return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')
def word(v): return struct.pack('<I',v)
def word_at(raw,p=0): return struct.unpack_from('<I',raw,p)[0]
def literal(value): return json.dumps(value,separators=(',',':')).encode('ascii')


class Image:
    def __init__(self, data):
        self.data=data
        nt=word_at(data,60); opt=nt+24
        need(data[nt:nt+4]==b'PE\0\0' and struct.unpack_from('<H',data,opt)==(0x10b,) and word_at(data,opt+28)==0x400000,'PE32 mapping')
        n,so=struct.unpack_from('<H12xH',data,nt+6); self.sections={}
        for i in range(n):
            name,size,rva,disk,off,rights=struct.unpack_from('<8sIIII12xI',data,opt+so+i*40)
            self.sections[name.rstrip(b'\0').decode()] = (rva+0x400000,size,disk,off,rights)
        descriptors,extent=struct.unpack_from('<II',data,opt+104); names={}
        for i in range(0,extent-19,20):
            oft,_,_,module,iat=struct.unpack('<5I',self.at(descriptors+0x400000+i,20))
            if not (oft or module or iat): break
            need(oft and module and iat,'unbound import table'); name=self.string(module+0x400000)
            for j in range(16384):
                sym=word_at(self.at(oft+0x400000+4*j,4))
                if not sym: break
                slot=iat+0x400000+4*j
                if slot in IAT:
                    need(sym<2**31 and slot not in names,'ordinal/aliased provider')
                    names[slot]=name+'!'+self.string(sym+0x400002)
            else: raise ValueError('unterminated ILT')
        need(names==IAT,'named provider/slot mismatch')

    def location(self,a,n):
        for base,size,disk,off,_ in self.sections.values():
            if base<=a and a+n<=base+min(size,disk): return off+a-base,off+min(size,disk)
        raise ValueError(f'not file-backed: {a:#x}')

    def at(self,a,n):
        i,_=self.location(a,n); return self.data[i:i+n]

    def string(self,a):
        i,end=self.location(a,1); return self.data[i:self.data.index(0,i,end)].decode('ascii')


class Listing:
    def __init__(self, root):
        blob={k:seal(root/k,p) for k,p in PINS.items()}; stem='indexed/sho.text.jsonl.gz'
        self.packed,self.widths=blob[stem],blob[stem+'.widths']; self.bands={int(r['band_va'],16):r for r in tsv(blob[stem+'.tsv'])}
        self.layout={int(r['entry_va'],16):r for r in tsv(blob['functions.tsv'])}; self.intervals=sorted((int(lo,16),int(hi,16)+1,o) for o,r in self.layout.items() for span in r['inclusive_ranges'].split(';') for lo,hi in [span.split('-')]); self.starts=[a for a,_,_ in self.intervals]
        need(all(p[1]<=q[0] for p,q in zip(self.intervals,self.intervals[1:])), 'overlapping ownership')
        self.cache={}

    def owner(self,a):
        i=bisect_right(self.starts,a)-1
        return self.intervals[i][2] if i>=0 and a<self.intervals[i][1] else None

    def body(self,a,n,thunk=False):
        r=self.layout[a]; need(r['inclusive_ranges']==f'{a:08x}-{a+n-1:08x}' and int(r['body_byte_count'])==n and r['thunk']==str(int(thunk)),f'owner {a:#x}')

    def band(self,base):
        r=self.bands[base]; off=int(r['file_offset']); return gzip.decompress(self.packed[off:off+int(r['compressed_bytes'])])

    def rows(self,a,n):
        base=a&~65535
        if base not in self.cache:self.cache[base]=self.band(base)
        data=self.cache[base]; token=f'[{a},'.encode(); start=0 if data.startswith(token) else data.index(b'\n'+token)+1
        w=int(self.bands[base]['widths_offset'])+data.count(b'["space",',0,start); pc=a; out=[]
        while pc<a+n:
            stop=data.index(b'\n',start); line=data[start:stop]; row=json.loads(line); num=line.count(b'["space",')
            need(row[0]==pc and row[1]>0 and pc+row[1]<=a+n,'row boundary'); out.append((line,self.widths[w:w+num])); pc+=row[1]; start=stop+1; w+=num
        return out


# These are graph tokens, never executable operations. Compare serialized operands and
# selectors exactly (even numeric JSON types); no operand values are propagated.
def c(i,n=4): return ['const',i,n]
def r(i,n=4): return ['register',i,n]
def u(i,n=4): return ['unique',i,n]
def m(i,n=4): return ['ram',i,n]
def op(tag,out,*ins): return [tag,out,list(ins)]
def cp(out,src): return op('COPY',out,src)
EAX,ECX,EBX,ESP,EBP,ESI,IP = map(r,(0,4,12,16,20,24,644))
ZF,CF,OF,SF,PF=(r(i,1) for i in (518,512,523,519,514)); RAM=['space','ram',0]
UP=op('INT_ADD',ESP,ESP,c(4)); DOWN=op('INT_SUB',ESP,ESP,c(4))

def stack(src): return [DOWN,op('STORE',None,RAM,ESP,src)]
def push(src,tmp): return [cp(u(tmp),src),*stack(u(tmp))]
def pop(dst): return [cp(u(541440),c(0)),op('LOAD',u(541440),RAM,ESP),UP,cp(dst,u(541440))]
def direct(pc,dest): return [*stack(c(pc+5)),op('CALL',None,m(dest))]
def indirect(pc,src,n=6): return [cp(u(388864),src),*stack(c(pc+n)),op('CALLIND',None,u(388864))]
def flags(v): return [op('INT_SLESS',SF,v,c(0)),op('INT_EQUAL',ZF,v,c(0)),op('INT_AND',u(301056),v,c(255)),op('POPCOUNT',u(301312,1),u(301056)),op('INT_AND',u(301568,1),u(301312,1),c(1,1)),op('INT_EQUAL',PF,u(301568,1),c(0,1))]
def test(reg): return [cp(CF,c(0,1)),cp(OF,c(0,1)),op('INT_AND',u(673280),reg,reg),*flags(u(673280))]
RET=[op('LOAD',IP,RAM,ESP),UP,op('RETURN',None,IP)]

def relative(a,to): return b'\xe8'+struct.pack('<i',to-(a+5))

@dataclass(frozen=True)
class Expect:
    pc:int
    raw:bytes
    name:str
    graph:list
    widths:bytes
    kind:str
    dest:int=0
    reason:str=''

    def line(self): return literal([self.pc,len(self.raw),self.name,self.graph])
    def ledger(self,owner): return (len(self.raw),len(self.graph),owner,self.name,self.kind,hex(self.dest) if self.dest else '',self.reason)


def row(pc,raw,name,graph,widths='',kind='native',dest=0,reason=''):
    return Expect(pc,bytes.fromhex(raw) if isinstance(raw,str) else raw,name,graph,bytes.fromhex(widths),kind,dest,reason)


def witnesses(owner,cell,x):
    f=owner; h=cell-8
    root=[row(f+i,'6a00','PUSH',push(c(0),543488),'08') for i in (0,2,4)]
    root += [row(f+6,b'\xff\x15'+word(CREATE),'CALL',indirect(f+6,m(CREATE)),'08','stop',reason='import:'+IAT[CREATE]),
             row(f+12,b'\x68'+word(x),'PUSH',push(c(x),544512),'08'),
             row(f+17,b'\xa3'+word(cell),'MOV',[cp(m(cell),EAX)]),
             row(f+22,b'\xc6\x05'+word(cell+4)+b'\0','MOV',[cp(m(cell+4,1),c(0,1))]),
             row(f+29,relative(f+29,REGISTER),'CALL',direct(f+29,REGISTER),'08','call',REGISTER),
             row(f+34,'59','POP',pop(ECX),'08'),row(f+35,'c3','RET',RET,'08','ret')]
    body=[row(x,b'\xa1'+word(h),'MOV',[cp(EAX,m(h))]),row(x+5,'85c0','TEST',test(EAX)),
          row(x+7,'741e','JZ',[op('CBRANCH',None,m(x+39),ZF)],kind='branch',dest=x+39),
          row(x+9,'56','PUSH',push(ESI,267520),'08'),row(x+10,'8d9b00000000','LEA',[cp(EBX,EBX)]),
          row(x+16,'8b30','MOV',[op('LOAD',u(94720),RAM,EAX),cp(ESI,u(94720))],'04'),
          row(x+18,'50','PUSH',push(EAX,267520),'08'),
          row(x+19,relative(x+19,DELETE),'CALL',direct(x+19,DELETE),'08','stop',DELETE,'call-thunk'),
          row(x+24,'83c404','ADD',[op('INT_CARRY',CF,ESP,c(4)),op('INT_SCARRY',OF,ESP,c(4)),UP,*flags(ESP)]),
          row(x+27,'85f6','TEST',test(ESI)),row(x+29,'8bc6','MOV',[cp(EAX,ESI)]),
          row(x+31,b'\xa3'+word(h),'MOV',[cp(m(h),EAX)]),
          row(x+36,'75ea','JNZ',[op('BOOL_NEGATE',u(97280,1),ZF),op('CBRANCH',None,m(x+16),u(97280,1))],kind='branch',dest=x+16),
          row(x+38,'5e','POP',pop(ESI),'08'),row(x+39,b'\xa1'+word(cell),'MOV',[cp(EAX,m(cell))]),
          row(x+44,'50','PUSH',push(EAX,267520),'08'),row(x+45,b'\xff\x15'+word(CLOSE),'CALL',indirect(x+45,m(CLOSE)),'08','stop',reason='import:'+IAT[CLOSE]),row(x+51,'c3','RET',RET,'08','ret')]
    return root,body


def nested():
    a=REGISTER; b=ONEXIT
    forward=[op('INT_ADD',u(30208),c(4),ESP),op('LOAD',u(94720),RAM,u(30208)),*push(u(94720),267520)]
    return [(a,[row(a,'ff742404','PUSH',forward,'0408'),row(a+4,relative(a+4,b),'CALL',direct(a+4,b),'08','call',b)]),
            (b,[row(b,'6a14','PUSH',push(c(20),543488),'08'),row(b+2,'6858f09e00','PUSH',push(c(0x9ef058),544512),'08'),
                row(b+7,relative(b+7,PROLOG),'CALL',direct(b+7,PROLOG),'08','call',PROLOG),
                row(b+12,'ff35204ba700','PUSH',push(m(0xa74b20),267520),'08'),row(b+18,b'\x8b\x35'+word(DECODER),'MOV',[cp(ESI,m(DECODER))],kind='stop',reason='import-value:'+IAT[DECODER])]),
            (DELETE,[row(DELETE,b'\xff\x25'+word(DELETE_SLOT),'JMP',[op('BRANCHIND',None,m(DELETE_SLOT))],kind='stop',reason='indirect-or-local-branch')])]


def compare(e,raw,pair):
    need(raw==e.raw and pair==(e.line(),e.widths),f'byte/typed graph/selector {e.pc:#x}')


def capture(image,listing,owner,entries,ledger):
    first=entries[0].pc; n=sum(len(e.raw) for e in entries); records=listing.rows(first,n)
    need(len(records)==len(entries),'row count'); cursor=first
    for e,pair in zip(entries,records):
        need(e.pc==cursor and listing.owner(e.pc)==owner and listing.owner(e.pc+len(e.raw)-1)==owner,'contiguous owner'); cursor+=len(e.raw)
        compare(e,image.at(e.pc,len(e.raw)),pair); ledger[e.pc]=e.ledger(owner)


def approval_bytes(rows):
    return HEAD+b''.join(('\t'.join(hex(i) if type(i) is int else i for i in row)+'\n').encode('ascii') for row in sorted(rows))


def approval(raw,pin,universe):
    need(digest(raw)==pin,'approval SHA'); lines=raw.splitlines(keepends=True);need(lines and lines[0]==HEAD,'approval schema')
    known={approval_bytes([r])[len(HEAD):]:r for r in universe}
    need(all(line in known for line in lines[1:]),'not an exact tuple'); rows=[known[line] for line in lines[1:]]
    need(rows==sorted(set(rows)) and len({r[0] for r in rows})==len(rows),'duplicate or unsorted approval');return rows


def scan_aliases(listing, image, cells):
    """All W22 absolute RAM operands, including overlaps from below; interior constants too."""
    keys=sorted({v for cell in cells for v in (cell-8,cell)}); occurrences=defaultdict(list); literal_hits={}
    code={pc for _,f,_,x in LANES for start,n in ((f,36),(x,52)) for pc in range(start,start+n)}
    code_refs=[]
    candidates=b'|'.join(str(n).encode() for n in sorted(code|{n for k in keys for n in range(k,k+4)}))
    pattern=re.compile(rb'\["ram",(\d+),(\d+)\]|\["const",('+candidates+rb'),\d+\]')
    for band in listing.bands:
        data=listing.band(band); seen=-1
        for hit in pattern.finditer(data):
            if hit.start()<seen:continue
            addr=int(hit[1] or hit[3]);width=int(hit[2]) if hit[1] else 1
            if addr not in code and (addr+width<=keys[0] or addr>=keys[-1]+4 or not any(addr<v+4 and addr+width>v for v in keys)):continue
            start=data.rfind(b'\n',0,hit.start())+1; seen=data.index(b'\n',hit.end())+1
            pc,size,name,ops=json.loads(data[start:seen])
            for tag,out,args in ops:
                for role,node in [('write',out),*(('read',arg) for arg in args)]:
                    if not node or node[0] not in ('const','ram'):continue
                    space,at,n=node
                    if at in code:code_refs.append((pc,name,tag,role,space,at,n))
                    for key in keys:
                        if (key<=at<key+4 if space=='const' else at<key+4 and at+n>key):
                            occurrences[key].append((pc,size,hex(listing.owner(pc)),name,tag,role if space=='ram' else 'address',at,n))
    # Explicit cells can and do have multiple consumers; head accesses are distinct.
    for _,f,c0,_ in LANES:
        writes=[(pc,tag,a,n) for pc,_,_,_,tag,role,a,n in occurrences[c0] if role=='write']
        need(writes==[(f+17,'COPY',c0,4)],'unexpected explicit overlapping save')
    for key in keys:
        spans=[(pc,pc+size,at) for pc,size,_,_,_,_,at,_ in occurrences[key]]
        hits=[]
        for name in ('.text','.rdata','.data','.tls'):
            base,n,k,off,_=image.sections[name]; stop=off+min(n,k)
            for addr in range(key,key+4):
                at=off-1; needle=word(addr)
                while (at:=image.data.find(needle,at+1,stop))!=-1:
                    va=base+at-off; need(name=='.text' and any(p<=va and va+4<=q and v==addr for p,q,v in spans),'unattributed raw cell literal'); hits.append((hex(va),hex(addr)))
        literal_hits[hex(key)] = hits
    expected=[]
    for _,f,_,x in LANES:
        expected.extend((a,'CALL','STORE','read','const',cont,4) for a,cont in ((f+6,f+12),(f+29,f+34),(x+19,x+24),(x+45,x+51)))
        expected.extend([(f+12,'PUSH','COPY','read','const',x,4),(x+7,'JZ','CBRANCH','read','ram',x+39,4),(x+36,'JNZ','CBRANCH','read','ram',x+16,4)])
    need(sorted(code_refs)==sorted(expected),'unlisted operand referring into root/exit')
    return {hex(k):v for k,v in occurrences.items()},literal_hits,code_refs


def roots(image,listing,sealed):
    index=json.loads(seal(sealed/'INDEX.json',INDEX)); need(index['input_sha256']==IMAGE,'W34 source'); before=json.loads(seal(sealed/'checks/constructors.json',index['integrity']['checks/constructors.json']))
    need(before['authorized'] is False and before['roots']==1301 and before['dispatch_gate']=={'site':'0x694da1','reason':'offline:crt.constructor_dispatch'} and before['sites_sha256']==BASE_SITES,'W34 unauthorized inventory')
    table={int(r['slot_index']):r for r in tsv(seal(sealed/'checks/constructors.tsv',CTORS))}; low,high=0x8a4a48,0x8a68d0
    need(image.at(0x694d97,15)==b'\x68'+word(high)+b'\x68'+word(low)+relative(0x694da1,0x69572e),'constructor table literal')
    dwords=struct.unpack('<1954I',image.at(low,high-low)); live={i:v for i,v in enumerate(dwords) if v}
    need(len(live)==len(set(live.values()))==1301 and {i:int(r['root'],16) for i,r in table.items()}==live,'whole roster')
    evidence={}; rules=[]; recorded={}
    for i,f,cell,x in LANES:
        t=table[i]; need((int(t['slot_va'],16),live[i],t['class'],t['first_site'],t['first_effect'],t['depth'],t['earlier_optional'])==(low+4*i,f,'blocked-certain',hex(f+6),'import:'+IAT[CREATE],'0','0'),'table/first blocked effect')
        listing.body(f,36);listing.body(x,52); body,cleanup=witnesses(f,cell,x)
        capture(image,listing,f,body,recorded);capture(image,listing,x,cleanup,recorded)
        rules.append((f+6,f,f+12,CREATE,'mutex_create',f+17,cell,f+29,x,x+45))
        evidence[hex(f)]={'index':i,'cell':hex(cell),'other_head':hex(cell-8),'byte_store':hex(cell+4),'registered_literal':hex(x),'zero_edge':[hex(x+7),hex(x+39)],'delete_stop':hex(x+19),'backedge':[hex(x+36),hex(x+16)],'conditional_close_stop':hex(x+45)}
    for a,n,thunk in ((REGISTER,18,False),(ONEXIT,150,False),(PROLOG,69,False),(DELETE,6,True)):
        listing.body(a,n,thunk)
    for o,entries in nested():capture(image,listing,o,entries,recorded)
    helper=listing.rows(PROLOG,69); need(digest(b''.join(line+b'\n' for line,_ in helper))=='864a14c93655e378d14c7cae7808e53c7fd8f2505be7d93213980ea1a7879c8d' and len(helper)==21,'unaltered straight-line prologue window')
    for line,width in helper:
        pc,n,opname,ops=json.loads(line); end=pc+n==PROLOG+69
        need(opname in ('PUSH','MOV','LEA','SUB','XOR') if not end else opname=='RET','nested helper contains a control edge'); recorded[pc]=(n,len(ops),PROLOG,opname,'ret' if end else 'native','','')
    for o,load,*calls in ALIASES:
        capture(image,listing,o,[row(load,b'\x8b\x2d'+word(CREATE),'MOV',[cp(EBP,m(CREATE))],kind='stop',reason='import-value:'+IAT[CREATE])],recorded)
        for pc in calls:capture(image,listing,o,[row(pc,'ffd5','CALL',indirect(pc,EBP,2),'08','stop',reason='not-near-direct-call')],recorded)
    raw_refs=[]
    for i,f,_,x in LANES:
        for start,length,role,expected in ((f,36,'.rdata',low+4*i),(x,52,'.text',f+13)):
            hits=[]
            for name in ('.text','.rdata','.data','.tls'):
                base,n,k,off,_=image.sections[name];stop=off+min(n,k)
                for addr in range(start,start+length):
                    p=off-1;needle=word(addr)
                    while (p:=image.data.find(needle,p+1,stop))!=-1:hits.append((name,base+p-off,addr))
            need(hits==[(role,expected,start)],'additional raw root/body pointer');raw_refs+=hits
    return rules,recorded,evidence,raw_refs


# Static intra-owner edge labels: a stop has no authorized successor. This is a graph
# check only. It does not invoke a callback, infer a list value or resume deletion.
def protected_spans(): return sorted((p,p+n) for _,f,_,x in LANES for p,n in ((f,36),(x,52)))

def ingress(source_owner,target,spans):
    for lo,hi in spans:
        need(not lo<=target<hi or source_owner==lo, f'foreign edge {source_owner:#x} -> {target:#x}')


def adjacent(kind,name):
    # A switch is not a fallthrough jump. Stopped CALLs cannot return via this
    # ledger; still refuse foreign physically adjacent CALL/conditional encodings.
    return kind not in ('ret','switch') and name not in ('JMP','RET')


def static_graph(ledger,x):
    # Edges are just records; the nonzero arm is preserved but the stopped call
    # is terminal. Its nominal resume/backedge is NOT an authorized traversal.
    def successors(pc):
        n,_,o,name,k,dst,_=ledger[pc]; need(o==x,'exit split across owners')
        if k in ('ret','stop'):return ()
        if k=='branch':
            need(name in ('JZ','JNZ'),'unconditional or inverted branch')
            return (int(dst,16),pc+n)
        need(k=='native' and not dst,'unexpected exit edge kind');return (pc+n,)
    need(ledger[x+7][3]=='JZ' and ledger[x+36][3]=='JNZ' and successors(x)==(x+5,) and successors(x+5)==(x+7,) and successors(x+7)==(x+39,x+9),'wrong list-zero split')
    need(all(successors(x+a)==(x+b,) for a,b in ((9,10),(10,16),(16,18),(18,19))), 'extra path before deletion')
    need(successors(x+19)==() and ledger[x+19][5:]==(hex(DELETE),'call-thunk'),'array deletion no longer a terminal hold')
    need(all(successors(x+a)==(x+b,) for a,b in ((24,27),(27,29),(29,31),(31,36),(38,39))) and successors(x+36)==(x+16,x+38),'lost or redirected nominal loop')
    need(successors(x+39)==(x+44,) and successors(x+44)==(x+45,) and successors(x+45)==() and ledger[x+45][6]=='import:'+IAT[CLOSE],'conditional close is not a stop')


def site_expected(line):
    a,n,k,o,name,kind,dest,why=line.rstrip(b'\n').split(b'\t'); return (int(n),int(k),int(o,16),name.decode(),kind.decode(),dest.decode(),why.decode())


def service_delta(raw,rows):
    lines=raw.splitlines(keepends=True);need(lines and lines[0]==b'va\tservice\timport\n','manifest header')
    d={int(line.split(b'\t')[0],16):line for line in lines[1:]};need(len(d)==len(lines)-1 and list(d)==sorted(d),'unsorted/duplicate old service')
    for pc,_,_,_,svc,*_ in rows:
        name=IAT[CREATE] if svc=='mutex_create' else 'KERNEL32.dll!CreateSemaphoreA'
        need(pc not in d,'already registered');d[pc]=f'{pc:#x}\t{svc}\t{name}\n'.encode()
    return lines[0]+b''.join(d[pc] for pc in sorted(d))


def sites_delta(original,rows):
    h=sha256(); p=0
    for pc,owner,_,_,svc,*_ in sorted(rows):
        name=IAT[CREATE] if svc=='mutex_create' else 'KERNEL32.dll!CreateSemaphoreA'; key=f'{pc:#x}\t6\t4\t{owner:#x}\tCALL\t'.encode()
        expected=key+b'stop\t\timport:'+name.encode()+b'\n'; start=original.index(b'\n'+expected,p)+1;h.update(memoryview(original)[p:start]);h.update(key+b'service\t\t\n');p=start+len(expected)
    h.update(memoryview(original)[p:]);return h.hexdigest()


def catalog(folder,pin=None):
    raw=(folder/'generated.json').read_bytes();need(pin is None or digest(raw)==pin,'catalog SHA');return json.loads(raw)['files']


def read_sites(folder,pin,catalog_pin,old,recorded,rows,aliases,image):
    files=catalog(folder,catalog_pin);need(files['sites.tsv']==pin and files['switches.tsv']==SWITCHES and files['image_data.json']==IMG_JSON,'site, switch or data catalog')
    data=seal(folder/'sites.tsv',pin);services=seal(folder/'services.tsv',files['services.tsv']);switches=seal(folder/'switches.tsv',SWITCHES);meta=json.loads(seal(folder/'image_data.json',IMG_JSON)); section,= [m for m in meta['sections'] if m['name']=='.data'];base,n,k,off,rights=image.sections['.data']
    need(meta['image_sha256']==IMAGE and rights==0xc0000040 and section['rights']=='read_write' and int(section['va'],16)==base and section['initialized_bytes']==k and section['virtual_size']==n and section['zero_fill_bytes']==n-k and section['initialized_sha256']==digest(memoryview(image.data)[off:off+k]),'file-backed/zero-fill plot')
    for _,_,cell,_ in LANES:
        need(cell%4==0 and base+k<=cell-8 and cell+5<=base+n,'unaligned, initialized or non-RW evidence')
    old_rows={int(r['pc'],16):r for r in tsv(old)};old_sites=set(old_rows);need(len(old_rows)==17,'W31 receipt count')
    for p,r0 in old_rows.items():recorded[p]=(6,4,int(r0['owner'],16),'CALL','service','','')
    recorded[0x694da1]=(5,3,0x694ce9,'CALL','stop','0x69572e','offline:crt.constructor_dispatch')
    for s,o,n in ((0x88e82a,0x88e820,'??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z'),(0x88e845,0x88e840,'??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ')):
        recorded[s]=(6,4,o,'CALL','stop','','import:MSVCP80.dll!'+n)
    switch_rows=list(tsv(switches));need(len(switch_rows)==2,'guarded switch count');spans=protected_spans()
    for s in switch_rows:
        o=int(s['owner'],16);pc=int(s['pc'],16);recorded[pc]=(7,4,o,'JMP','switch','','')
        for to in [s['default'],*s['targets'].split(',')]:ingress(o,int(to,16),spans)
    syncnames={IAT[i] for i in (WAIT,CREATE,RELEASE,CLOSE)}|{'KERNEL32.dll!ReleaseSemaphore','KERNEL32.dll!CreateSemaphoreA'}
    for r0 in tsv(services):
        p=int(r0['va'],16)
        if r0['import'] in syncnames or r0['service'] in ('mutex_create','semaphore_create'):
            need(p in old_sites and r0['service']=='mutex_create' and r0['import']==IAT[CREATE],'prior unauthorized synchronization grant');old_sites.remove(p)
    need(not old_sites,'missing old W31 service')
    aliases_owners={item[2] for k,refs in aliases.items() for item in refs}; encoded_owners={s.encode() for s in aliases_owners}; counts=Counter(); consumer=[]; nextpc=0; prev=None; watches={hex(pc).encode():pc for pc in recorded}; seen=set(); local={}; low_bytes={hex(lo).encode() for lo,_ in spans}; target_range={hex(pc).encode() for lo,hi in spans for pc in range(lo,hi)}
    # Walk all ledger identities without retaining 1.4M split records.
    hdr=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n';need(data.startswith(hdr),'sites header');p=len(hdr)
    reasons={kind+b':'+name.encode() for name in syncnames for kind in (b'import',b'import-value')}
    while p<len(data):
        end=data.index(b'\n',p); line=data[p:end+1];a,size,ops,o,name,kind,target,why=line[:-1].split(b'\t');p=end+1
        if a in low_bytes and prev is not None:
            prev_a,prev_sz,prev_o,prev_name,prev_kind=prev
            if prev_o!=o and int(prev_a,16)+int(prev_sz)==int(a,16):need(not adjacent(prev_kind.decode(),prev_name.decode()),'cross-owner fallthrough')
        if target in target_range:ingress(int(o,16),int(target,16),spans)
        if a in watches:
            va=watches[a];record=site_expected(line);need(va not in seen and record==recorded[va],f'protected ledger {va:#x}'); seen.add(va);local[va]=record
        if why in reasons:
            need(kind==b'stop','active import or imported value'); counts[why.decode()]+=1
            if o in encoded_owners and why in {b'import:KERNEL32.dll!ReleaseMutex',b'import:KERNEL32.dll!WaitForSingleObject'}:consumer.append([a.decode(),o.decode(),why.decode()])
        prev=(a,size,o,name,kind)
    need(seen==set(recorded),'missing protected sites');
    for _,_,_,x in LANES:static_graph(local,x)
    need(counts=={'import:KERNEL32.dll!CreateMutexA':20,'import:KERNEL32.dll!CloseHandle':50,'import:KERNEL32.dll!ReleaseMutex':156,'import:KERNEL32.dll!WaitForSingleObject':133,'import-value:KERNEL32.dll!ReleaseSemaphore':1,'import:KERNEL32.dll!ReleaseSemaphore':11,'import:KERNEL32.dll!CreateSemaphoreA':8,'import-value:KERNEL32.dll!WaitForSingleObject':15,'import-value:KERNEL32.dll!ReleaseMutex':10,'import-value:KERNEL32.dll!CloseHandle':6,'import-value:KERNEL32.dll!CreateMutexA':2},'unexplained sync import changes')
    need(len(consumer)==16,'wait/release consumer census');return sites_delta(data,rows),service_delta(services,rows),counts,consumer


def post(folder,sites,services):
    files=catalog(folder);need(files['sites.tsv']==sites and files['services.tsv']==digest(services) and files['switches.tsv']==SWITCHES and files['image_data.json']==IMG_JSON,'post catalog not exact projected delta')
    for file,pin in (('sites.tsv',sites),('services.tsv',digest(services)),('switches.tsv',SWITCHES),('image_data.json',IMG_JSON)):seal(folder/file,pin)


def consumer_windows(image,listing,aliases,stops):
    out=[]; stopped={int(s[0],16):(int(s[1],16),s[2]) for s in stops}; ends=set()
    for _,_,cell,x in LANES:
        for pc,_,owner,_,_,role,_,_ in aliases[hex(cell)]:
            if role!='read' or pc==x+39: continue
            owner=int(owner,16); matching=sorted(a for a,(o,_) in stopped.items() if o==owner and a>=pc);need(matching,'cell read without a known stop'); end=matching[0];o,reason=stopped[end];rows=listing.rows(pc,end+6-pc)
            decoded=[json.loads(line) for line,w in rows]; reg=decoded[0][3][0][1];need(reg[0]=='register' and reg[2]==4 and decoded[0][3]==[cp(reg,m(cell))],'external cell source')
            last=decoded[-1];slot=WAIT if reason=='import:'+IAT[WAIT] else RELEASE
            compare(row(end,b'\xff\x15'+word(slot),'CALL',indirect(end,m(slot)),'08'),image.at(end,6),rows[-1]);need(last[0]==end and len(rows)>=3,'consumer call placement')
            # Check literal register identity before the one handle PUSH; no inference of
            # register values, call execution, aliases via arithmetic, or host behavior.
            pushes=[]
            for j,(_,size,mn,ops) in enumerate(decoded[1:-1],1):
                need(mn in ('MOV','PUSH','LEA','ADD') and all(e[0] not in ('CALL','CALLIND','BRANCH','BRANCHIND','CBRANCH','RETURN') for e in ops),'intervening edge before held use')
                if mn=='PUSH' and ops==push(reg,267520):pushes.append(j)
            need(len(pushes)==1,'missing same-register handle push');j=pushes[0]
            for _,_,_,ops in decoded[1:j]:
                need(all(not e[1] or e[1][0]!='register' or not(e[1][1]<reg[1]+4 and reg[1]<e[1][1]+e[1][2]) for e in ops),'handle register overwritten before push')
            need(all(mn!='PUSH' for _,_,mn,_ in decoded[j+1:-1]),'later PUSH above handle');need(end not in ends,'aliased stop attribution');ends.add(end)
            out.append({'cell':hex(cell),'owner':hex(o),'read':hex(pc),'push':hex(decoded[j][0]),'register':reg,'stop':hex(end),'reason':reason})
    need(ends==set(stopped),'unattributed external stop');return out


def additional_cuts(root,image,listing,baseline,catalog_pin):
    spans=protected_spans();codes={p for lo,hi in spans for p in range(lo,hi)};slots={0x8a4a48+4*i+j for i,_,_,_ in LANES for j in range(4)}
    # Raw relative windows only, not a disassembly. A near or unlisted short match
    # requires independent disposition rather than being treated as an edge.
    code_start,n,k,off,_=image.sections['.text'];end=off+min(n,k);dat=image.data
    for hit in re.compile(rb'(?=(\xe8|\xe9|\x0f[\x80-\x8f]))').finditer(dat,off,end):
        q=hit.end(1)
        if q+4<=end:need((code_start-off+q+4+word_at(dat,q))&0xffffffff not in codes,'raw near-target candidate')
    short={}
    for lo,hi in spans:
        for hit in re.compile(rb'[\x70-\x7f\xe0-\xe3\xeb]').finditer(dat,off+lo-130-code_start,off+hi+128-code_start):
            p=code_start-off+hit.start();dest=p+2+struct.unpack_from('<b',dat,hit.end())[0]
            if dest in codes:short[p]=dest
    need(short=={p:t for _,_,_,x in LANES for p,t in ((x+7,x+39),(x+36,x+16))},'raw short-target candidate not an expected owner-local edge')
    # Include headers and file padding, excluding resources. Only rodata slot
    # words and exit PUSH immediates may name the protected intervals.
    seen=[]; expected=sorted((at,to) for i,f,_,x in LANES for at,to in ((f+13,x),(0x8a4a48+4*i,f)))
    bounds=[(0,off,0x400000)]+[(file_off,file_off+raw,base) for name,(base,_,raw,file_off,_) in image.sections.items() if name!='.rsrc']
    for lo,hi,va in bounds:
        for hit in re.compile(rb'(?=..[\x89\x8a]\x00)',re.S).finditer(dat,lo,hi):
            ptr=word_at(dat,hit.start());need(ptr not in slots,'slot-address literal')
            if ptr in codes:seen.append((va+hit.start()-lo,ptr))
    need(sorted(seen)==expected,'unknown raw code pointer including PE padding')
    policy=seal(root/'tools/offline/checkpoints.tsv',POLICY);policy_refs=set()
    for r0 in tsv(policy):
        if r0['image']=='sho':
            for field in ('primary_va','additional_evidence_vas'):
                policy_refs.update(int(s,16) for s in re.findall(r'\b(?:0x)?[\da-fA-F]{6,8}\b',r0[field]))
    need(policy_refs and not policy_refs.intersection(codes|slots),'checkpoint collision')
    cat=catalog(baseline,catalog_pin);program=seal(baseline/'program.cpp',cat['program.cpp']);text=re.search(rb'^static constinit const std::array<CallEdge,(\d+)> edges\{\{\n(.*?)\n\}\};$',program,re.M|re.S)
    need(text is not None,'call edge definitions missing');edges=text[2].splitlines();need(int(text[1])==len(edges),'edge table length')
    relevant={};seen_edges=set()
    for line in edges:
        g=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(,(?:FrameAction::(?:open|close)),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},',line)
        need(g is not None,'unexpected call edge encoding');src,dest,res=(int(g[i],16) for i in (1,2,3)); need(src not in seen_edges,'duplicate call edge');seen_edges.add(src)
        if dest in codes:ingress(listing.owner(src) or 0,dest,spans)
        if res in codes:ingress(listing.owner(src) or 0,res,spans)
        if src in codes or src in (0x694ca3,REGISTER+4,ONEXIT+7,0x694c7d):relevant[src]=line.decode()
    want={0x694ca3:'{0x694ca3,0x694c8c,0x694ca8},',REGISTER+4:'{0x694c90,0x694bed,0x694c95},',ONEXIT+7:'{0x694bf4,0x69557c,0x694bf9,FrameAction::open,20,0x6955c0,0x694c7d},',0x694c7d:'{0x694c7d,0x6955c1,0x694c82,FrameAction::close,20,0x6955d4,0x694bf4},'}
    want.update({f+29:f'{{{f+29:#x},0x694c8c,{f+34:#x}}},' for _,f,_,_ in LANES});need(relevant==want,'mismatched nested return edge/open-close pair or extra exit edge')
    return {'raw_rel32_entering':0,'raw_rel8_entering':{hex(k):hex(v) for k,v in short.items()},'header_padding_code_pointers':[(hex(a),hex(v)) for a,v in sorted(seen)],'checkpoint_reference_count':len(policy_refs),'policy_sha256':POLICY,'program_sha256':cat['program.cpp'],'all_call_edges':len(edges),'relevant_edges':list(relevant.values())}


def controls():
    # All inputs here consist of synthetic metadata; compare() never evaluates any row.
    x,f,cell=0x3100,0x1200,0x8400; ctor,exit_=witnesses(f,cell,x); allrows=ctor+exit_; labels=[]
    def rejected(label,fn,*args):
        try:fn(*args)
        except ValueError:labels.append(label);return
        raise AssertionError('control accepted: '+label)
    for idx,e in enumerate(allrows):
        compare(e,e.raw,(e.line(),e.widths))
        rejected(f'byte_{idx}',compare,e,e.raw+b'\0',(e.line(),e.widths)); rejected(f'selector_{idx}',compare,e,e.raw,(e.line(),e.widths+b'\4'))
    sensitive=[('literal_arg',ctor[0],push(c(1),543488)),('wrong_iat',ctor[3],indirect(f+6,m(CLOSE))),('wrong_resume',ctor[3],indirect(f+7,m(CREATE))),('literal_exit',ctor[4],push(c(x+39),544512)),('narrow_save',ctor[5],[cp(m(cell,2),r(0,2))]),('other_save',ctor[5],[cp(m(cell-8),EAX)]),('bad_neighbor_write',ctor[6],[cp(m(cell+3,1),c(0,1))]),('wrong_registration',ctor[7],direct(f+29,ONEXIT)),('earlier_close',exit_[0],[cp(EAX,m(cell))]),('wrong_initial_test',exit_[1],test(ESI)),('zero_to_close',exit_[2],[op('CBRANCH',None,m(x+45),ZF)]),('bad_next_source',exit_[5],[op('LOAD',u(94720),RAM,ESI),cp(ESI,u(94720))]),('delete_arg_from_saved_word',exit_[6],push(ESI,267520)),('delete_swap',exit_[7],direct(x+19,REGISTER)),('bad_test',exit_[9],test(EAX)),('wrong_back_store',exit_[11],[cp(m(cell),EAX)]),('backedge_to_zero',exit_[12],[op('BOOL_NEGATE',u(97280,1),ZF),op('CBRANCH',None,m(x+39),u(97280,1))]),('wrong_close_source',exit_[14],[cp(EAX,m(cell-8))]),('wrong_close_arg',exit_[15],push(ESI,267520)),('release_substitution',exit_[16],indirect(x+45,m(RELEASE))),('return_from_other_reg',exit_[17],[*RET[:2],op('RETURN',None,EAX)])]
    for label,e,bad in sensitive:rejected(label,compare,e,e.raw,(replace(e,graph=bad).line(),e.widths))
    nested_witness=nested();e=nested_witness[0][1][0];rejected('nested_arg_width',compare,e,e.raw,(e.line(),b'\x08\x08'))
    e=nested_witness[1][1][-1];rejected('wrong_nested_stop_provider',compare,e,e.raw,(replace(e,graph=[cp(ESI,m(CREATE))]).line(),e.widths))
    ledger={e.pc:e.ledger(x) for e in exit_};static_graph(ledger,x)
    for label,pos,k,val in [('zero_bypass',7,5,hex(x+44)),('reverse_zero',7,3,'JNZ'),('grant_delete',19,4,'call'),('wrong_delete_target',19,5,hex(REGISTER)),('backedge_to_exit',36,5,hex(x+39)),('unconditional_loop',36,3,'JMP'),('lose_backedge',36,4,'native'),('close_activated',45,4,'service'),('close_provider',45,6,'import:'+IAT[RELEASE]),('loop_fall_into_saved_cell',38,0,7),('extra_entry',16,2,x+16)]:
        changed=list(ledger[x+pos]);changed[k]=val;rejected(label,static_graph,dict(ledger)|{x+pos:tuple(changed)},x)
    rejected('foreign_root_edge',ingress,f+16,f+1,[(f,f+36),(x,x+52)]);rejected('foreign_case_to_close',ingress,f,x+44,[(f,f+36),(x,x+52)]);ingress(x,x+39,[(x,x+52)]);need(not adjacent('switch','JMP') and not adjacent('ret','RET') and adjacent('branch','JZ'),'synthetic fallthrough model')
    r0=(f+6,f,f+12,CREATE,'mutex_create',f+17,cell,f+29,x,x+45); r1=(f+70,f+64,f+76,CREATE,'mutex_create',f+81,cell+256,f+93,x+64,x+109);universe=[r0,r1];good=approval_bytes(universe)
    for permits in ([],[r0],[r1],universe):
        data=approval_bytes(permits);need(approval(data,digest(data),universe)==permits,'projection control')
    for col in range(10):
        bad=list(r0);bad[col]=bad[col]+1 if type(bad[col]) is int else 'semaphore_create';data=approval_bytes([tuple(bad)]);rejected(f'approval_field_{col}',approval,data,digest(data),universe)
    lines=good.splitlines(keepends=True)
    for label,data in [('repeat',good+lines[2]),('unsorted',lines[0]+lines[2]+lines[1]),('missing_lf',good[:-1]),('blank',good+b'\n'),('empty',b''),('crlf',good.replace(b'\n',b'\r\n'))]:rejected(label,approval,data,digest(data),universe)
    rejected('untrusted_approval_sha',approval,good,'0'*64,universe)
    hdr=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n';old=f'{f+6:#x}\t6\t4\t{f:#x}\tCALL\tstop\t\timport:{IAT[CREATE]}\n'.encode();hold=f'{x+45:#x}\t6\t4\t{x:#x}\tCALL\tstop\t\timport:{IAT[CLOSE]}\n'.encode();
    after=old.split(b'\tstop')[0]+b'\tservice\t\t\n';need(sites_delta(hdr+old+hold,[r0])==digest(hdr+after+hold) and sites_delta(hdr+old+hold,[])==digest(hdr+old+hold),'synthetic delta');rejected('service_as_pre',sites_delta,hdr+after+hold,[r0]);rejected('wrong_provider_as_pre',sites_delta,hdr+old.replace(b'CreateMutexA',b'CloseHandle')+hold,[r0]);need(sites_delta(hdr+old+hold,[r0])!=digest(hdr+after+hold.replace(b'stop',b'call')),'unrelated post grant')
    return labels


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    for key in ('root','baseline'):cli.add_argument('--'+key,type=Path,required=True)
    for key in ('baseline-sha','baseline-catalog-sha'):cli.add_argument('--'+key,required=True)
    for key in ('approved','post','propose','evidence'):cli.add_argument('--'+key,type=Path)
    cli.add_argument('--approved-sha');cli.add_argument('--controls',action='store_true');args=cli.parse_args();
    if bool(args.approved)!=bool(args.approved_sha) or args.post and not args.approved:cli.error('explicit approval + independent SHA required together and for post')
    image=Image(seal(args.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE));listing=Listing(args.root/W22);old=seal(args.root/W31/'approved.tsv',OLD)
    rules,recorded,topology,pointers=roots(image,listing,args.root/W34);proposal=approval_bytes(rules)
    rows=approval(args.approved.read_bytes(),args.approved_sha,rules+OTHER) if args.approved else []
    aliases,raw_cells,operand_refs=scan_aliases(listing,image,[r[6] for r in rules]);sites,services,counts,stops=read_sites(args.baseline,args.baseline_sha,args.baseline_catalog_sha,old,recorded,rows,aliases,image)
    consumers=consumer_windows(image,listing,aliases,stops)
    cut=additional_cuts(args.root,image,listing,args.baseline,args.baseline_catalog_sha)
    if args.post:
        post(args.post,sites,services)
        files=catalog(args.post);need(files['program.cpp']==cut['program_sha256'],'changed program edge table');seal(args.post/'program.cpp',cut['program_sha256'])
    refused=controls() if args.controls else []
    summary={'derived':len(rules),'proposed_sha256':digest(proposal),'baseline_sites_sha256':args.baseline_sha,'baseline_catalog_sha256':args.baseline_catalog_sha,'supplied_approval_sha256':args.approved_sha,'checked_approval_rows':len(rows),'expected_post_sites_sha256':sites,'expected_post_services_sha256':digest(services),'post_checked':bool(args.post),'protected_ledger_rows':len(recorded),'synthetic_refusals':len(refused),'activated':False}
    if args.evidence:
        evidence=summary|{'topology':topology,'nested':{'registration':hex(REGISTER),'forward':hex(REGISTER+4),'target':hex(ONEXIT),'plain_helper_call':hex(ONEXIT+7),'helper':hex(PROLOG),'helper_ret':hex(PROLOG+68),'terminal_import_value':hex(ONEXIT+18)},'alias_sources':aliases,'cell_pointer_literals':raw_cells,'code_operands':operand_refs,'raw_entry_literals':pointers,'external_reads_to_stops':consumers,'blocked_import_census':counts,'synthetic_refusal_labels':refused,'W22_pins':PINS,'inert_image_sha256':IMAGE,'old_receipt_sha256':OLD,'W34_index_sha256':INDEX,'W34_switch_sha256':SWITCHES}
        evidence['additional_cuts']=cut
        args.evidence.write_bytes((json.dumps(evidence,sort_keys=True,indent=2)+'\n').encode('ascii'))
    if args.propose:args.propose.write_bytes(proposal)
    print(json.dumps(summary,sort_keys=True))


if __name__=='__main__':main()
