"""Independent W27 caller argument evidence, not a grant or an interpreter.

Only read pinned tables and the PE as inert bytes. Compare ordered, literal
operand graphs to byte-derived templates; never evaluate guest operations.
"""
import argparse
import bisect
from collections import Counter, defaultdict, deque
import csv
from dataclasses import dataclass
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

W25 = 'runs/sho-allocation-sites-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W18 = 'runs/sho-lifetime-913311e/'
PE = 'Storm Hawks Sky Race/dev/game/sho.exe'
INDEX, SITES, SERVICES = (W25 + s for s in ('INDEX.json','generated/sites.tsv','generated/services.tsv'))
OWNERS, BLOB = W22 + 'functions.tsv', W22+'indexed/sho.text.jsonl.gz'
PINS = {
    PE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    INDEX:'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',
    SITES:'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5',
    SERVICES:'f36a16b910c371aa17bde818da40008fb4c3aefab56db3501acbaf4091a3cfee',
    W18+'approved.tsv':'94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    W25+'approved.tsv':'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',
    OWNERS:'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    BLOB:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    BLOB+'.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    BLOB+'.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
}
BASE = 0x400000
PROVIDERS = {0x694fc6:(0x8a46a0,'release_new','??3@YAXPAX@Z','operator_delete'),
             0x69501a:(0x8a4658,'release_array','??_V@YAXPAX@Z','operator_delete[]')}
OLD_RELEASE = {0x403b0a:'release_new',0x62236c:'release_new',0x605e7b:'release_array'}
# 6a3f3f is the post-release self-XOR, not the E8. Preserve both names.
HOLDS = {0x62216d,0x65a235,0x62310a,0x5a744b,0x6a3f34,0x6a3f3f,0x621368}
TAIL_JMP = 0x68aa7c
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
WHEADER = b'pc\tsource\tpush\n'
GHEADER = b'pc\tsource\ttest\tbranch\ttarget\tpush\tcleanup\n'
SHEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
LIMIT = 32

class Hold(ValueError): pass

def need(yes, why):
    if not yes: raise Hold(why)

def sha(raw): return hashlib.sha256(raw).hexdigest()

def pinned(path, expected):
    data = path.read_bytes()
    need(sha(data) == expected, 'SHA-256 mismatch: '+str(path))
    return data

def table(b): return csv.DictReader(io.StringIO(b.decode('ascii'),newline=''),delimiter='\t',quoting=csv.QUOTE_NONE)
def u32(b,at=0): return struct.unpack_from('<I',b,at)[0]
def signed(b): return int.from_bytes(b,'little',signed=True)
def word(n): return n.to_bytes(4,'little')
def num(b): return int(b,16) if b else 0

def imports(image):
    # This pinned PE maps .text and .rdata raw offsets identically to RVAs.
    pe = u32(image,60); opt=pe+24
    need(image[:2]==b'MZ' and image[pe:pe+6]==b'PE\0\0L\x01' and image[opt:opt+2]==b'\x0b\x01'
         and u32(image,opt+28)==BASE,'not expected PE32')
    at=opt+struct.unpack_from('<H',image,pe+20)[0]
    for name,lo,n,rights in ((b'.text',0x1000,0x4a27f7,0x60000000),(b'.rdata',0x4a4000,0x168d02,0x40000000)):
        need(image[at:at+8].rstrip(b'\0')==name and u32(image,at+12)==u32(image,at+20)==lo and
             u32(image,at+8)==n<=u32(image,at+16) and u32(image,at+36)&0xe0000000==rights,'PE mapping')
        at+=40
    need(image[opt+184:opt+192]==image[opt+200:opt+208]==bytes(8),'bound/delay imports')
    iat,iat_bytes=struct.unpack_from('<II',image,opt+192)
    found=[]; strings=lambda n:image[n:image.index(0,n)]
    head,length=struct.unpack_from('<II',image,opt+104)
    for d in range(head,head+length,20):
        ilt,stamp,forward,dll,slot=struct.unpack_from('<5I',image,d)
        if not any((ilt,stamp,forward,dll,slot)):break
        module=strings(dll)
        while hn:=u32(image,ilt):
            symbol=strings(hn+2) if hn<0x80000000 else b''
            found.append((BASE+slot,module,symbol,stamp,forward,hn==u32(image,slot)))
            slot+=4;ilt+=4
    for target,(slot,_,name,_) in PROVIDERS.items():
        name=name.encode('ascii');matches=[r for r in found if r[0]==slot or r[2]==name]
        need(matches==[(slot,b'MSVCR80.dll',name,0,0,True)] and BASE+iat<=slot<=BASE+iat+iat_bytes-4,
             'PE import identity')
        need(image[target-BASE:target-BASE+6]==b'\xff\x25'+word(slot),'FF25 thunk')

class Layout:
    def __init__(self,b):
        intervals=[]; self.entries={}
        for row in table(b):
            o=num(row['entry_va']); ranges=tuple(tuple(map(num,r.split('-'))) for r in row['inclusive_ranges'].split(';'))
            need(o not in self.entries,'duplicate owner')
            self.entries[o]=(row['name'],row['thunk'],ranges)
            intervals.extend((lo,hi+1,o) for lo,hi in ranges)
        self.intervals=sorted(intervals);self.keys=[r[0] for r in self.intervals]
        need(all(a[1]<=b[0] for a,b in zip(self.intervals,self.intervals[1:])), 'overlapping owners')
        for t,(_,_,_,name) in PROVIDERS.items():
            need(self.entries.get(t)==(name,'1',((t,t+5),)), 'not unique six-byte thunk')
    def covers(self,owner,lo,end):
        i=bisect.bisect_right(self.keys,lo)-1
        return i>=0 and self.intervals[i][2]==owner and end<=self.intervals[i][1]

@dataclass(slots=True,frozen=True)
class Row:
    pc:int; raw:bytes; nops:int; owner:int; op:str; kind:str; target:int; reason:str
    @property
    def end(self): return self.pc+len(self.raw)
    def line(self):
        return ('\t'.join((hex(self.pc),str(len(self.raw)),str(self.nops),hex(self.owner) if self.owner else '',
                   self.op,self.kind,hex(self.target) if self.target else '',self.reason))+'\n').encode('ascii')

def decode(row,image):
    p,n,k,o,op,q,t,why=row.decode('ascii').removesuffix('\n').split('\t');p=num(p);n=int(n)
    need(0x401000<=p<p+n<=0x8a37f7,'row outside .text')
    return Row(p,image[p-BASE:p+n-BASE],int(k),num(o),op,q,num(t),why)

def scan(b,image,layout,prior):
    """Pinned global census. Keep the short lookback, never a 1.4M-row object map."""
    f=io.BytesIO(b); need(f.readline()==SHEADER,'site header')
    texts={hex(p).encode() for p in PROVIDERS};watched={hex(p).encode() for p in set(PROVIDERS)|HOLDS|set(OLD_RELEASE)|{TAIL_JMP}}
    records={};targets=defaultdict(set);hist=deque(maxlen=LIMIT+2);windows={};joint=set();counts=Counter();pending=None
    # Only branch destinations need their own W25 row (to rule out mid-instruction landings).
    branch_landings=set()
    for line in f:
        p,n,k,o,op,q,t,why=line[:-1].split(b'\t')
        if p in watched: records[num(p)]=decode(line,image)
        if t: targets[num(t)].add(num(p))
        if pending is not None:
            call,previous=pending;pending=None
            if p==hex(call.end).encode() and o==hex(call.owner).encode() and n==b'3' and op==b'ADD' and q==b'native' and not t and not why:
                clean=decode(line,image)
                if clean.raw==b'\x83\xc4\x04':
                    counts['owned_immediate_cleanup']+=1
                    push=decode(previous[-1],image)
                    if push.owner==call.owner and push.end==call.pc and push.op=='PUSH' and push.kind=='native' and len(push.raw)==1 and 0x50<=push.raw[0]<=0x57 and push.raw!=b'\x54':
                        counts['joint_register_push']+=1;joint.add(call.pc);reg=push.raw[0]-0x50
                        segment=[push,call,clean]
                        for old in reversed(previous[:-1]):
                            r=decode(old,image)
                            if r.owner!=call.owner or r.end!=segment[0].pc or r.kind not in ('branch','native'):break
                            segment.insert(0,r)
                            if r.op=='MOV' and (r.raw[0]==0xa1 and reg==0 or len(r.raw)>=2 and r.raw[0]==0x8b and r.raw[1]>>6!=3 and r.raw[1]>>3&7==reg):
                                windows[call.pc]=segment;branch_landings.update(a.target for a in segment if a.kind=='branch');break
        if op==b'CALL' and t in texts and q==b'stop' and why==b'call-thunk':
            call=decode(line,image);need(call.pc not in prior,'previously granted stop')
            need(call.raw==b'\xe8'+(call.target-call.end).to_bytes(4,'little',signed=True),'unqualified direct CALL')
            counts['ungranted_release_stops']+=1
            if call.owner and layout.covers(call.owner,call.pc,call.end) and layout.entries[call.owner][1]=='0':
                counts['owned_callers']+=1;pending=(call,list(hist))
        hist.append(line)
    counts['found_preceding_load']=len(windows)
    need((counts['ungranted_release_stops'],counts['owned_callers'],counts['owned_immediate_cleanup'],counts['joint_register_push'])==(4380,4243,2890,2830), 'W25 joint census')
    need(set(records)==set(PROVIDERS)|HOLDS|set(OLD_RELEASE)|{TAIL_JMP},'missing named controls')
    tail=records[TAIL_JMP]
    need((tail.op,tail.kind,tail.reason,tail.target)==('JMP','stop','out-of-body-branch',0x694fc6) and
         tail.raw==b'\xe9'+(tail.target-tail.end).to_bytes(4,'little',signed=True),'named scalar tail is not a call')
    for pc in HOLDS-{0x6a3f3f}:
        r=records[pc];need((r.op,r.kind,r.reason)==('CALL','stop','call-thunk') and r.target in PROVIDERS,'named call gate')
    need((records[0x6a3f3f].op,records[0x6a3f3f].kind,records[0x621368].owner)==('XOR','native',0),'named XOR / unowned controls')
    for pc,s in OLD_RELEASE.items():
        r=records[pc];need(r.kind=='service' and PROVIDERS[r.target][1]==s,'old release control')
    # Exactly identify the original exits of all eligible setup branches without
    # trusting layout ownership alone. Read key and remainder only for selected PCs.
    dest={};wanted={hex(p).encode() for p in branch_landings}
    for line in io.BytesIO(b):
        if line.partition(b'\t')[0] in wanted:
            r=decode(line,image);dest[r.pc]=r
    return windows,targets,records,dest,counts,joint

# Declarative templates. No state, execution, symbolic values, memory or IR evaluation.
def reg(n):return ['register',4*n,4]
def const(n,w=4):return ['const',n,w]
def tmp(n,w=4):return ['unique',n,w]
def ram(n):return ['ram',n,4]
def flag(n):return ['register',n,1]
def op(k,d,*args):return [k,d,list(args)]
def cp(d,x):return op('COPY',d,x)
SP=reg(4); SPACE=['space','ram',0]; FOUR=const(4);CF,PF,ZF,SF,OF=map(flag,(512,514,518,519,523))

def flags(x):
    return [op('INT_SLESS',SF,x,const(0)),op('INT_EQUAL',ZF,x,const(0)),op('INT_AND',tmp(301056),x,const(255)),
            op('POPCOUNT',tmp(301312,1),tmp(301056)),op('INT_AND',tmp(301568,1),tmp(301312,1),const(1,1)),
            op('INT_EQUAL',PF,tmp(301568,1),const(0,1))]

def arith(x,y,d,minus=False):
    a,b,c=('INT_LESS','INT_SBORROW','INT_SUB') if minus else ('INT_CARRY','INT_SCARRY','INT_ADD')
    return [op(a,CF,x,y),op(b,OF,x,y),op(c,d,x,y),*flags(d)]

def compare(x,y):
    return [cp(tmp(404736),y),*arith(x,tmp(404736),tmp(405248),True)]

def bitop(k,x,y,d):return [cp(CF,const(0,1)),cp(OF,const(0,1)),op(k,d,x,y),*flags(d)]

def sar(x,count):
    # Literal fixed opcode c1 /7. Compare the old-status operands too, even
    # though later TEST/CMP clobbers flags. This does not compute shift results.
    f=lambda n:tmp(n,1)
    n,old,zero=tmp(627712),tmp(627968),f(314624)
    def mux(out,c,a,b):
        return [cp(f(0),c),op('INT_MULT',f(256),f(0),a),op('BOOL_NEGATE',f(512),c),cp(f(768),f(512)),
                op('INT_MULT',f(1024),f(768),b),op('INT_OR',out,f(256),f(1024))]
    def keep(out,k,source):
        return [op('BOOL_NEGATE',f(k),f(302336)),op('INT_AND',f(k+256),f(k),out),
                op('INT_AND',f(k+512),f(302336),f(source)),op('INT_OR',out,f(k+256),f(k+512))]
    return [op('INT_AND',n,const(count),const(31)),cp(old,x),op('INT_SRIGHT',x,x,n),op('INT_EQUAL',zero,n,const(0)),
            op('INT_SUB',tmp(314880),n,const(1)),op('INT_SRIGHT',tmp(315136),old,tmp(314880)),
            op('INT_AND',tmp(315392),tmp(315136),const(1)),op('INT_NOTEQUAL',f(315648),tmp(315392),const(0)),
            *mux(CF,zero,CF,f(315648)),op('INT_EQUAL',f(315904),n,const(1)),*mux(OF,f(315904),const(0,1),OF),
            op('INT_NOTEQUAL',f(302336),n,const(0)),op('INT_SLESS',f(302848),x,const(0)),*keep(SF,303104,302848),
            op('INT_EQUAL',f(304384),x,const(0)),*keep(ZF,304640,304384),op('INT_AND',tmp(305664),x,const(255)),
            op('POPCOUNT',f(305920),tmp(305664)),op('INT_AND',f(306176),f(305920),const(1,1)),
            op('INT_EQUAL',f(306688),f(306176),const(0,1)),*keep(PF,306944,306688)]

def pushed(r):return [cp(tmp(267520),reg(r)),op('INT_SUB',SP,SP,FOUR),op('STORE',None,SPACE,SP,tmp(267520))]

def called(t,n):return [op('INT_SUB',SP,SP,FOUR),op('STORE',None,SPACE,SP,const(n)),op('CALL',None,ram(t))]
CLEAN=arith(SP,FOUR,SP)

# Return exact graph for the encoded address. Choose sidecar width independently
# of the operand width: direct ram COPY has no selector, LOAD has selector 4.
def movement(code):
    need(len(code)>=2,'not memory MOV')
    if code[0]==0xa1:
        need(len(code)==5,'absolute MOV length');return 0,[cp(reg(0),ram(u32(code,1)))],b''
    need(code[0]==0x8b,'not memory MOV');m=code[1];mode=m>>6;d=m>>3&7;base=m&7
    need(mode!=3 and d!=4,'register source or ESP destination');prefix=[];off=2
    if base!=4:
        width=(4 if base==5 else 0,1,4)[mode];need(len(code)==off+width,'ModRM extent')
        if mode==0 and base==5:return d,[cp(reg(d),ram(u32(code,off)))],b''
        ptr=reg(base)
        if width:
            ptr=tmp(26112 if mode==1 else 26624);prefix=[op('INT_ADD',ptr,reg(base),const(signed(code[off:])&0xffffffff))]
    else:
        need(len(code)>=3,'missing SIB');sib=code[2];off=3;base=sib&7;idx=sib>>3&7;scale=1<<(sib>>6)
        width=(4 if base==5 else 0,1,4)[mode];need(len(code)==off+width,'SIB extent');disp=signed(code[off:]) if width else 0
        need(not (base==4 and (idx!=4 or disp<0)), 'ambiguous stack-relative source')
        if mode==0 and base==5:
            if idx==4:return d,[cp(reg(d),ram(u32(code,off)))],b''
            ptr=tmp(28416);prefix=[op('INT_MULT',tmp(27904),reg(idx),const(scale)),op('INT_ADD',ptr,const(disp&0xffffffff),tmp(27904))]
        elif idx==4:
            need(scale==1,'noncanonical SIB');ptr=reg(base)
            if width:
                ptr=tmp(30208 if mode==1 else 32512);prefix=[op('INT_ADD',ptr,const(disp&0xffffffff),reg(base))]
        elif mode==0:
            ptr=tmp(27648);prefix=[op('INT_MULT',tmp(27136),reg(idx),const(scale)),op('INT_ADD',ptr,reg(base),tmp(27136))]
        else:
            a,b,c=(28928,29184,29696) if mode==1 else (31232,31488,32000);ptr=tmp(c)
            prefix=[op('INT_ADD',tmp(a),const(disp&0xffffffff),reg(base)),op('INT_MULT',tmp(b),reg(idx),const(scale)),op('INT_ADD',ptr,tmp(a),tmp(b))]
    return d,[*prefix,op('LOAD',tmp(94720),SPACE,ptr),cp(reg(d),tmp(94720))],b'\x04'

def verify(r,rec,name,g,width=b'',kind='native',target=0,reason=''):
    need((r.op,r.kind,r.target,r.reason,r.nops)==(name,kind,target,reason,len(g)), 'ledger '+name)
    need(rec==([r.pc,len(r.raw),name,g],width), 'typed '+name)

def body(r,rec,protected):
    """A strict positive vocabulary; complete graph equality, no register or
    memory writes except named *other* registers, status flags and temporaries.
    Includes repeated comparisons / guard arms. No stack mutation or store.
    """
    b=r.raw
    if r.kind=='branch':
        short=len(b)==2 and b[0] in (0x74,0x75,0xeb)
        near=len(b)==6 and b[:2] in (b'\x0f\x84',b'\x0f\x85') or len(b)==5 and b[0]==0xe9
        need(short or near,'unqualified branch')
        code=b[0] if short or b[0]==0xe9 else b[1];dest=r.end+signed(b[-1:] if short else b[-4:])
        if code in (0xeb,0xe9):name='JMP';g=[op('BRANCH',None,ram(dest))]
        elif code in (0x74,0x84):name='JZ';g=[op('CBRANCH',None,ram(dest),ZF)]
        else:name='JNZ';g=[op('BOOL_NEGATE',tmp(97280,1),ZF),op('CBRANCH',None,ram(dest),tmp(97280,1))]
        verify(r,rec,name,g,kind='branch',target=dest);return
    if b[0] in (0xa1,0x8b) and not (b[0]==0x8b and len(b)>=2 and b[1]>=0xc0):
        d,g,w=movement(b);need(d!=protected,'overwritten pointer');verify(r,rec,'MOV',g,w);return
    if len(b)==2 and b[1]>=0xc0:
        dst,src=b[1]>>3&7,b[1]&7;x,y=reg(dst),reg(src)
        if b[0]==0x85:verify(r,rec,'TEST',bitop('INT_AND',y,x,tmp(673280)));return
        if b[0]==0x3b:verify(r,rec,'CMP',compare(x,y));return
        need(dst not in (4,protected),'argument/stack register clobber')
        if b[0]==0x8b:verify(r,rec,'MOV',[cp(x,y)]);return
        if b[0] in (0x2b,0x03):verify(r,rec,'SUB' if b[0]==0x2b else 'ADD',arith(x,y,x,b[0]==0x2b));return
        if b[0]==0x33:verify(r,rec,'XOR',bitop('INT_XOR',x,y,x));return
    if len(b)==5 and 0xb8<=b[0]<=0xbf:
        d=b[0]-0xb8;need(d not in (4,protected),'literal clobber');verify(r,rec,'MOV',[cp(reg(d),const(u32(b,1)))]);return
    if len(b)==3 and b[0]==0xc1 and b[1]&0xf8==0xf8:
        d=b[1]&7;need(d not in (4,protected),'shifted argument or stack');verify(r,rec,'SAR',sar(reg(d),b[2]));return
    if len(b)==3 and b[0]==0x83 and b[1]>>6==3 and (b[1]>>3&7) in (0,5):
        d=b[1]&7;minus=b[1]>>3&7==5;need(d not in (4,protected),'immediate clobber')
        verify(r,rec,'SUB' if minus else 'ADD',arith(reg(d),const(signed(b[2:])&0xffffffff),reg(d),minus));return
    raise Hold('unsupported setup '+r.op)

CTRL=re.compile(rb'\["(?:CALL|C?BRANCH)",null,\[\["ram",([0-9]+),')

def listing(pin,needed,interiors,targets):
    blob=pin(BLOB);widths=pin(BLOB+'.widths');off=0;woff=0;seen={};lines=0
    for b in table(pin(BLOB+'.tsv')):
        n=int(b['compressed_bytes']);wn=int(b['widths_bytes']);need(off==int(b['file_offset']) and woff==int(b['widths_offset']),'band offsets')
        raw=gzip.decompress(blob[off:off+n]);off+=n;cursor=woff
        for line in raw.splitlines():
            pc=int(line[1:line.index(b',')]);w=line.count(b'["space",');lines+=1
            if pc in needed:
                need(pc not in seen,'duplicate typed row');seen[pc]=json.loads(line),widths[cursor:cursor+w]
            cursor+=w
            if b'[["ram",' in line:
                for m in CTRL.finditer(line):
                    dest=int(m[1]);
                    if dest in interiors: targets[dest].add(pc)
        woff+=wn;need(cursor==woff,'width band')
    need(set(seen)==needed and len(blob)==off and len(widths)==woff and lines==1422697,'incomplete listing')
    return seen

def origin(rows,typed,layout,targets,literals,landings):
    source,*gap,push,call,clean=rows;owner=call.owner;pc=call.pc
    need(pc not in HOLDS,'named hold')
    need(owner and layout.entries[owner][:2]==(f'FUN_{owner:08x}','0'),'not ordinary non-thunk owner')
    need(layout.covers(owner,source.pc,clean.end) and all(r.owner==owner for r in rows) and
         all(a.end==b.pc for a,b in zip(rows,rows[1:])), 'gap/ownership')
    need(len(push.raw)==1 and 0x50<=push.raw[0]<=0x57 and push.raw!=b'\x54','non-register PUSH')
    a=push.raw[0]-0x50;d,g,w=movement(source.raw);need(d==a,'wrong loaded register');verify(source,typed[source.pc],'MOV',g,w)
    need(call.target in PROVIDERS and call.raw==b'\xe8'+(call.target-(pc+5)).to_bytes(4,'little',signed=True), 'incorrect E8')
    verify(push,typed[push.pc],'PUSH',pushed(a),b'\x08')
    verify(call,typed[pc],'CALL',called(call.target,pc+5),b'\x08','stop',call.target,'call-thunk')
    need(clean.raw==b'\x83\xc4\x04' and clean.pc==pc+5,'immediate caller cleanup');verify(clean,typed[clean.pc],'ADD',CLEAN)
    declared=defaultdict(set);inside={r.pc for r in gap}|{push.pc}
    for r in gap:
        body(r,typed[r.pc],a)
        if r.kind=='branch':
            need(r.target>r.pc,'back edge')
            if r.target<=push.pc:need(r.target in inside,'branch into nonstart')
            else:
                # An ordinary conditional may bypass the entire call; do not
                # simplify it, assert its direction, or reinterpret its inputs.
                need(r.op!='JMP' and r.target>=clean.end and r.target in landings and landings[r.target].owner==owner and
                     layout.covers(owner,r.target,landings[r.target].end),'branch past call is not a same-owner exit')
            declared[r.target].add(r.pc)
    for v in range(source.pc+1,clean.end):
        need(v not in layout.entries and not (targets.get(v,set())-declared.get(v,set())),'outside ingress')
        need(v not in literals,'absolute address in interior')
    # Forward-only literal edges. A conditional's flags must come from a full
    # in-window TEST/CMP of the pushed register on *every* path to it. Neutral
    # MOV/Jcc/JMP preserve that witness. Never evaluate either the condition
    # or its inputs, including registers compared against a supposed sentinel.
    # Both conditional arms remain; an admitted window has no dead gap rows.
    reaching={source.pc:False}
    def edge(to,has_guard): reaching[to]=reaching.get(to,True) and has_guard
    for r in rows[:-3]:
        need(r.pc in reaching,'unreachable setup instruction')
        witness=reaching[r.pc]
        if r.op in ('TEST','CMP'):
            witness=a in ((r.raw[1]>>3)&7,r.raw[1]&7)
        elif r.op in ('JZ','JNZ'):
            need(witness,'unproved guard flags')
        elif r.op not in ('MOV','JMP'):
            witness=False
        if r.op!='JMP':edge(r.end,witness)
        if r.kind=='branch':edge(r.target,witness)
    need(push.pc in reaching,'unreachable push from source')
    slot,name,_,_=PROVIDERS[call.target]
    line=f'{pc:#x}\t{owner:#x}\t{clean.pc:#x}\t{call.target:#x}\t{slot:#x}\t{name}\t{push.pc:#x}\t\t{clean.pc:#x}\n'.encode('ascii')
    return line, f'{pc:#x}\t{source.pc:#x}\t{push.pc:#x}\n'.encode('ascii')

def bypass(rows,typed,landings):
    """Conditional receipt only. Must be joined to an independent identical
    branch witness plus independent strict post-cleanup/arrival/role screens.
    An earlier/outside guard, a second arm, or a later tail landing never fits.
    """
    need(len(rows)==6,'not one immediate origin guard')
    load,test,jump,push,call,clean=rows
    need(0x50<=push.raw[0]<=0x57 and push.raw!=b'\x54','guard push')
    a=push.raw[0]-0x50
    need(test.raw==bytes((0x85,0xc0+9*a)) or (len(test.raw)==2 and test.raw[0]==0x3b and
         test.raw[1]&0xf8==0xc0+8*a and test.raw[1]&7 not in (4,a)), 'not exact dword pointer guard')
    need(jump.raw==b'\x74\x09' and jump.target==clean.end and jump.end==push.pc and push.end==call.pc and
         call.end==clean.pc and load.end==test.pc and test.end==jump.pc, 'not exact whole-call bypass')
    body(test,typed[test.pc],a)
    verify(jump,typed[jump.pc],'JZ',[op('CBRANCH',None,ram(clean.end),ZF)],kind='branch',target=clean.end)
    need(clean.end in landings and landings[clean.end].owner==call.owner and landings[clean.end].kind=='native',
         'bypass landing is not same-owner native start')
    return ('\t'.join(hex(v) for v in (call.pc,load.pc,test.pc,jump.pc,clean.end,push.pc,clean.pc))+'\n').encode('ascii')

def proof(root):
    pin=lambda p:pinned(root/p,PINS[p]);img=pin(PE);imports(img);manifest=json.loads(pin(INDEX))
    need(manifest['input_sha256']==PINS[PE] and all(manifest['integrity'][p[len(W25):]]==PINS[p] for p in (SITES,SERVICES)), 'W25 manifest binding')
    prior={num(r['pc']) for f in (W18+'approved.tsv',W25+'approved.tsv') for r in table(pin(f))}
    services={num(r['va']):r['service'] for r in table(pin(SERVICES))};need(len(services)==1902 and
         {p:s for p,s in services.items() if s.startswith('release_')}==OLD_RELEASE, 'changed legacy services')
    layout=Layout(pin(OWNERS));windows,targets,records,landings,counts,joint=scan(pin(SITES),img,layout,prior|services.keys())
    needed={r.pc for rows in windows.values() for r in rows}|set(PROVIDERS)
    interiors={v for rows in windows.values() for v in range(rows[0].pc+1,rows[-1].end)}
    typed=listing(pin,needed,interiors,targets)
    for t,(slot,_,_,_) in PROVIDERS.items():
        verify(records[t],typed[t],'JMP',[op('BRANCHIND',None,ram(slot))],kind='stop',reason='indirect-or-local-branch')
    literals={v for m in re.finditer(rb'(?=(..[\x40-\x8a]\x00))',img,re.DOTALL) if (v:=u32(m[1])) in interiors}
    outputs={};holds={p:'no matched dword MOV in bounded uninterrupted prefix' for p in joint-windows.keys()}
    for pc,rows in windows.items():
        try: outputs[pc]=origin(rows,typed,layout,targets,literals,landings)
        except Hold as e: holds[pc]=str(e)
    need(not (set(outputs)&(prior|services.keys()|HOLDS)) and (set(outputs)|holds.keys())==joint,'prior/held or incomplete census')
    for pc in HOLDS-{0x6a3f3f}:holds[pc]='prior named hold'+(' (post-release XOR at 0x6a3f3f)' if pc==0x6a3f34 else '')
    guards={}
    for pc in outputs:
        try:guards[pc]=bypass(windows[pc],typed,landings)
        except Hold:pass # A source certificate is not necessarily a bypass certificate.
    return outputs,windows,records,holds,guards,{'census':counts,'local':len(outputs),'guard_receipts':len(guards),
                                               'local_reasons':dict(sorted(Counter(holds.values()).items()))}

def subset(raw,outputs):
    need(raw.startswith(HEADER) and raw.endswith(b'\n'),'missing canonical manifest header or LF')
    keys=[]
    for line in raw[len(HEADER):].splitlines(keepends=True):
        head=line.partition(b'\t')[0];need(re.fullmatch(b'0x[0-9a-f]+',head),'malformed pc');pc=num(head)
        need(pc in outputs and outputs[pc][0]==line and (not keys or keys[-1]<pc),'unproved or noncanonical row');keys.append(pc)
    return keys

def corroborate(directory,pins,outputs,guards,opposed):
    # Independent files are evidence to compare, never inputs to proof().
    # A peer with a narrower domain may have missing positive or guard rows.
    def load(name,header,pin,fields):
        raw=pinned(directory/name,pin);need(raw.startswith(header) and raw.endswith(b'\n'),'peer schema')
        found={};last=-1
        for row in raw[len(header):].splitlines(keepends=True):
            cells=row[:-1].split(b'\t');need(len(cells)==fields,'peer field count')
            nums=range(fields) if fields!=9 else (0,1,2,3,4,6,8)
            for i in nums:need(re.fullmatch(rb'0x(?:0|[1-9a-f][0-9a-f]*)',cells[i]),'peer number not canonical')
            if fields==9:need(cells[7]==b'' and cells[5] in (b'release_new',b'release_array'),'peer release fields')
            pc=num(cells[0]);need(last<pc,'peer order or duplicate');last=pc;found[pc]=row
        return found
    pc=load('proposed.tsv',HEADER,pins[0],9);src=load('windows.tsv',WHEADER,pins[1],3);bg=load('guards.tsv',GHEADER,pins[2],7)
    need(pc.keys()==src.keys() and bg.keys()<=pc.keys() and not ((HOLDS|set(PROVIDERS)|{TAIL_JMP})&pc.keys()),'peer evidence domain')
    common=sorted(pc.keys()&outputs.keys());guarded=sorted(bg.keys()&guards.keys())
    need(all(pc[k]==outputs[k][0] and src[k]==outputs[k][1] for k in common),'peer tuple/source disagreement')
    need(all(bg[k]==guards[k] for k in guarded),'peer guard disagreement')
    return {'peer_rows':len(pc),'exact_common_rows':len(common),'common_sha256':sha(HEADER+b''.join(pc[k] for k in common)),
            'peer_only_reasons':dict(sorted(Counter(opposed.get(k,'outside census') for k in pc.keys()-outputs.keys()).items())),
            'peer_guard_rows':len(bg),'exact_common_guards':len(guarded),'common_guards_sha256':sha(GHEADER+b''.join(bg[k] for k in guarded))}

def candidate(root,selected,windows,records):
    wanted={p:r.line() for p,r in records.items()};symbols={}
    for pc,s in OLD_RELEASE.items():
        _,name,symbol,_=PROVIDERS[records[pc].target]
        need(s==name,'legacy release binding');symbols[pc]=f'{pc:#x}\t{name}\tMSVCR80.dll!{symbol}\n'.encode()
    for pc in selected:
        for r in windows[pc]:
            expected=r.line()
            if r.pc in selected: expected=expected.replace(b'\tstop\t',b'\tservice\t').replace(b'\tcall-thunk\n',b'\t\n')
            need(r.pc not in wanted or expected==wanted[r.pc],'candidate span overlap');wanted[r.pc]=expected
        c=windows[pc][-2];_,name,symbol,_=PROVIDERS[c.target]
        symbols[pc]=f'{pc:#x}\t{name}\tMSVCR80.dll!{symbol}\n'.encode()
    def compare(path,header,wanted,forbidden=()):
        todo={hex(k).encode():v for k,v in wanted.items()};seen=set();denied={hex(k).encode() for k in forbidden}
        with path.open('rb') as f:
            need(f.readline()==header,'candidate table header')
            for line in f:
                p=line.partition(b'\t')[0]
                need(p not in denied,'named hold published as service')
                if forbidden and (b'\trelease_new\t' in line or b'\trelease_array\t' in line):
                    need(p in todo,'unapproved release service in candidate')
                if p in todo:need(p not in seen and todo[p]==line,'candidate source projection');seen.add(p)
        need(seen==todo.keys(),'candidate missing selected row')
    compare(root/'sites.tsv',SHEADER,wanted);compare(root/'services.tsv',b'va\tservice\timport\n',symbols,HOLDS|set(PROVIDERS)|{TAIL_JMP})

def main():
    cli=argparse.ArgumentParser(description=__doc__);cli.add_argument('--root',type=Path,default=Path('.'));cli.add_argument('--out',type=Path)
    cli.add_argument('--approved',type=Path);cli.add_argument('--approved-sha');cli.add_argument('--candidate',type=Path)
    cli.add_argument('--peer',type=Path);cli.add_argument('--peer-shas',nargs=3,metavar=('PROPOSED','WINDOWS','GUARDS'))
    args=cli.parse_args();need(bool(args.approved)==bool(args.approved_sha) and (not args.candidate or args.approved),'incomplete approval parameters')
    need(bool(args.peer)==bool(args.peer_shas),'incomplete peer parameters')
    request=pinned(args.approved,args.approved_sha) if args.approved else None
    outputs,windows,records,opposed,guards,report=proof(args.root)
    if args.peer:report['peer']=corroborate(args.peer,args.peer_shas,outputs,guards,opposed)
    if request is not None:
        selected=subset(request,outputs);report['approved_subset']=len(selected)
        if args.candidate:candidate(args.candidate,set(selected),windows,records);report['candidate_projection']=len(selected)
    data=HEADER+b''.join(outputs[p][0] for p in sorted(outputs));w=WHEADER+b''.join(outputs[p][1] for p in sorted(outputs))
    h=b'pc\treason\n'+b''.join(f'{pc:#x}\t{opposed[pc]}\n'.encode('ascii') for pc in sorted(opposed))
    g=GHEADER+b''.join(guards[p] for p in sorted(guards))
    if args.out:
        args.out.mkdir(parents=True,exist_ok=True)
        for name,raw in [('proposed.tsv',data),('windows.tsv',w),('holds.tsv',h),('guards.tsv',g)]:
            (args.out/name).write_bytes(raw)
    report.update(proposed_sha256=sha(data),windows_sha256=sha(w),holds_sha256=sha(h),guards_sha256=sha(g));print(json.dumps(report,sort_keys=True))

if __name__=='__main__':
    try:main()
    except (OSError,KeyError,ValueError,struct.error) as e:sys.exit('HOLD: '+str(e))
