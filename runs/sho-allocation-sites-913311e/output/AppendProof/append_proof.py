"""W25: static, one-site append allocation witness, not an authorization.
Compare literal metadata only. No guest instruction, P-code or lifted body is run.
"""
import argparse
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

BASE = 0x400000
ENTRY, END = 0x6234c0, 0x6235e8
PUSH, INC, SITE, RESUME, CLEAN, USE = 0x623507, 0x62350c, 0x62350f, 0x623514, 0x623516, 0x623519
TARGET, SLOT, FILL = 0x694fd8, 0x8a4690, 0x695020
W18 = 'runs/sho-lifetime-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W23 = 'runs/sho-data-ops-913311e/'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
CHECKPOINTS = 'tools/offline/checkpoints.tsv'
INDEXED = W22+'indexed/'
GZ = INDEXED+'sho.text.jsonl.gz'
GUARD = W18+'output/NewGuard/per_site.tsv'
WITNESS = W18+'output/NewWitness/witness.tsv'
OLD = W18+'approved.tsv'
SITES = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W22+'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    INDEXED+'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    GZ: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    GZ+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    GZ+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    GZ+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    OLD: '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    GUARD: '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',
    WITNESS: 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',
    W23+'INDEX.json': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    W23+'checks/constructors.tsv': 'feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500',
    CHECKPOINTS: '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}
FIELDS = 'pc owner resume target slot service push size cleanup'.split()
TUPLE = [hex(SITE),hex(ENTRY),hex(RESUME),hex(TARGET),hex(SLOT),'allocate_new',hex(PUSH),'0x200',hex(CLEAN)]
PROPOSAL = ('\t'.join(FIELDS)+'\n'+'\t'.join(TUPLE)+'\n').encode('ascii')


class Refused(ValueError): pass


def require(ok, reason):
    if not ok:
        raise Refused(reason)


def digest(data): return hashlib.sha256(data).hexdigest()


def checked(path, pin):
    raw = path.read_bytes()
    require(digest(raw) == pin, 'SHA-256: '+str(path))
    return raw


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii'), newline=''), delimiter='\t', quoting=csv.QUOTE_NONE)


def inside(addr): return ENTRY <= addr < END


def word(buf, i=0): return struct.unpack_from('<I',buf,i)[0]


def parse_image(raw):
    pe = word(raw,60)
    opt = pe+24
    require(raw[:2]==b'MZ' and raw[pe:pe+6]==b'PE\0\0L\x01' and raw[opt:opt+2]==b'\x0b\x01' and
            word(raw,opt+28)==BASE and word(raw,opt+16)==0x294faa, 'PE32 identity or entry')
    ns = struct.unpack_from('<H',raw,pe+6)[0]
    first = opt+struct.unpack_from('<H',raw,pe+20)[0]
    sections = []
    for off in range(first,first+40*ns,40):
        name,vs,rva,n,at = struct.unpack_from('<8sIIII',raw,off)
        sections.append((name.rstrip(b'\0'),BASE+rva,min(n,vs),at,word(raw,off+36)))
    require([s for s in sections if s[4]&0x20000000] == [(b'.text',0x401000,0x4a27f7,4096,0x60000020)], 'text layout')
    def take(pc,n):
        hits = [(at+pc-lo,flags) for _,lo,length,at,flags in sections if lo<=pc and pc+n<=lo+length]
        require(len(hits)==1, f'file mapping {pc:#x}')
        off,flags = hits[0]
        require(len(raw)>=off+n and not (pc in (SLOT,0x8a4638) and flags&0xa0000000), 'IAT permissions or raw extent')
        return raw[off:off+n]
    start,length = struct.unpack_from('<II',raw,opt+104)
    iat,iatlen = struct.unpack_from('<II',raw,opt+192)
    imports = {}
    for off in range(BASE+start,BASE+start+length,20):
        orig,time,forward,dll,thunks = struct.unpack('<IIIII',take(off,20))
        if not any((orig,time,forward,dll,thunks)):
            break
        if take(BASE+dll,12)!=b'MSVCR80.dll\0':
            continue
        require(off==0xa06d44 and orig==0x60730c and thunks==0x4a44c4 and not (time or forward), 'CRT descriptor')
        for slot,hn,name in [(SLOT,0x60ac82,b'??2@YAPAXI@Z'),(0x8a4638,0x60ad2a,b'memset')]:
            index=slot-BASE-thunks
            require(index>=0 and not index%4 and BASE+iat<=slot<=BASE+iat+iatlen-4, 'IAT index')
            require(all(word(take(BASE+orig+k,4)) for k in range(0,index,4)), 'early INT terminator')
            require(word(take(BASE+orig+index,4))==word(take(slot,4))==hn and
                    take(BASE+hn+2,len(name)+1)==name+b'\0', 'IAT/INT import identity')
            imports[hex(slot)] = [hex(off),hex(BASE+orig+index),hex(hn),'MSVCR80.dll!'+name.decode()]
    require(len(imports)==2,'missing CRT names')
    return take, imports


# A declarative vocabulary of exact varnodes and graph fragments, not an interpreter.
def r(i,w=4): return ['register',i,w]
def c(i,w=4): return ['const',i,w]
def u(i,w=4): return ['unique',i,w]
def addr(i): return ['ram',i,4]
def op(k,d,*src): return [k,d,list(src)]
def copy(d,s): return op('COPY',d,s)
def plus(d,a,b): return op('INT_ADD',d,a,b)
A,C,D,B,SP,BP,SI,DI = [r(i) for i in range(0,32,4)]
CF,PF,ZF,SF,OF = [r(i,1) for i in (512,514,518,519,523)]
SPACE = ['space','ram',0]


def status(x):
    w=x[2]
    return [op('INT_SLESS',SF,x,c(0,w)),op('INT_EQUAL',ZF,x,c(0,w)),
            op('INT_AND',u(301056,w),x,c(255,w)),op('POPCOUNT',u(301312,1),u(301056,w)),
            op('INT_AND',u(301568,1),u(301312,1),c(1,1)),op('INT_EQUAL',PF,u(301568,1),c(0,1))]


def arithmetic(x,y,sub=False,dst=None):
    dst = dst or x
    names = ('INT_LESS','INT_SBORROW','INT_SUB') if sub else ('INT_CARRY','INT_SCARRY','INT_ADD')
    return [op(k,d,x,y) for k,d in zip(names,(CF,OF,dst))]+status(dst)


def compare(a,b):
    x,z=(u(403200,1),u(403712,1)) if a[2]==1 else (u(404736),u(405248))
    return [copy(x,b)]+arithmetic(a,x,True,z)


def logic(x,xor=False):
    d = x if xor else u(673280)
    return [copy(CF,c(0,1)),copy(OF,c(0,1)),op('INT_XOR' if xor else 'INT_AND',d,x,x)]+status(d)


def sar(x,count):
    # All 40 nodes, including incoming flags on the masked-count selectors.
    n,old,t = u(627712),u(627968),u(314624,1)
    def f(i): return u(i,1)
    def selector(flag,cond,left,right):
        return [copy(f(0),cond),op('INT_MULT',f(256),f(0),left),op('BOOL_NEGATE',f(512),cond),copy(f(768),f(512)),
                op('INT_MULT',f(1024),f(768),right),op('INT_OR',flag,f(256),f(1024))]
    def suffix(flag,neg,lft,rgt,source):
        return [op('BOOL_NEGATE',f(neg),f(302336)),op('INT_AND',f(lft),f(neg),flag),
                op('INT_AND',f(rgt),f(302336),f(source)),op('INT_OR',flag,f(lft),f(rgt))]
    return ([op('INT_AND',n,c(count),c(31)),copy(old,x),op('INT_SRIGHT',x,x,n),op('INT_EQUAL',t,n,c(0)),
             op('INT_SUB',u(314880),n,c(1)),op('INT_SRIGHT',u(315136),old,u(314880)),
             op('INT_AND',u(315392),u(315136),c(1)),op('INT_NOTEQUAL',f(315648),u(315392),c(0))]
            +selector(CF,t,CF,f(315648))+[op('INT_EQUAL',f(315904),n,c(1))]+selector(OF,f(315904),c(0,1),OF)
            +[op('INT_NOTEQUAL',f(302336),n,c(0)),op('INT_SLESS',f(302848),x,c(0))]
            +suffix(SF,303104,303360,303616,302848)+[op('INT_EQUAL',f(304384),x,c(0))]
            +suffix(ZF,304640,304896,305152,304384)+[op('INT_AND',u(305664),x,c(255)),op('POPCOUNT',f(305920),u(305664)),
             op('INT_AND',f(306176),f(305920),c(1,1)),op('INT_EQUAL',f(306688),f(306176),c(0,1))]
            +suffix(PF,306944,307200,307456,306688))


def push(src,temp=267520):
    return [copy(u(temp),src),op('INT_SUB',SP,SP,c(4)),op('STORE',None,SPACE,SP,u(temp))]


def call(to,resume):
    return [op('INT_SUB',SP,SP,c(4)),op('STORE',None,SPACE,SP,c(resume)),op('CALL',None,addr(to))]


def pop(dst):
    return [copy(u(541440),c(0)),op('LOAD',u(541440),SPACE,SP),plus(SP,SP,c(4)),copy(dst,u(541440))]


def ea(base,disp):
    return plus(u(30208),c(disp),SP) if base==SP else plus(u(26112),base,c(disp))


def load(dst,src,disp=None):
    prefix = [] if disp is None else [ea(src,disp)]
    temp = u(94208,1) if dst[2]==1 else u(94720)
    return prefix+[op('LOAD',temp,SPACE,prefix[0][1] if prefix else src),copy(dst,temp)]


def store(dst,src,disp=None):
    prefix = [] if disp is None else [ea(dst,disp)]
    temp = u(41216,1) if src[2]==1 else u(41728)
    return prefix+[copy(temp,src),op('STORE',None,SPACE,prefix[0][1] if prefix else dst,temp)]


def submem(disp):
    g = arithmetic(D,u(94720),True)
    return [ea(SI,disp)]+[item for node in g[:3] for item in (op('LOAD',u(94720),SPACE,u(26112)),node)]+g[3:]


def addmem():
    z = u(41728)
    g = arithmetic(z,c(1))
    rd = op('LOAD',z,SPACE,u(30208))
    return [ea(SP,48),rd,g[0],rd,g[1],rd,g[2],op('STORE',None,SPACE,u(30208),z),rd,g[3],rd,g[4],rd]+g[5:]


def indexed(base,src):
    return [op('INT_MULT',u(27136),A,c(2)),plus(u(27648),base,u(27136)),copy(u(41472,2),src),
            op('STORE',None,SPACE,u(27648),u(41472,2))]


def br(dest,flag=None,neg=None):
    if flag is None: return [op('BRANCH',None,addr(dest))]
    if neg is None: return [op('CBRANCH',None,addr(dest),flag)]
    return [op('BOOL_NEGATE',u(neg,1),flag),op('CBRANCH',None,addr(dest),u(neg,1))]


def grammar():
    # Every byte and every typed op of the complete owner, including bypass,
    # both continuations, the alternative stores, and the loop/reload edges.
    out = {}
    def row(pc,raw,m,g,widths='',owner=ENTRY,kind='native',target=0,reason=''):
        require(pc not in out, 'duplicate expected row')
        out[pc]=(bytes.fromhex(raw),m,g,bytes.fromhex(widths),owner,kind,target,reason)
    def branch(pc,raw,m,to,flag=None,neg=None):
        row(pc,raw,m,br(to,flag,neg),kind='branch',target=to)
    def e8(pc,raw,to,kind='call',owner=ENTRY):
        row(pc,raw,'CALL',call(to,pc+5),'08',owner,kind,to,'call-thunk' if kind=='stop' else '')
    row(0x6234c0,'83ec08','SUB',arithmetic(SP,c(8),True))
    row(0x6234c3,'8b442420','MOV',load(A,SP,32),'04')
    row(0x6234c7,'8b54241c','MOV',load(D,SP,28),'04')
    row(0x6234cb,'53','PUSH',push(B),'08')
    row(0x6234cc,'55','PUSH',push(BP),'08')
    row(0x6234cd,'56','PUSH',push(SI),'08')
    row(0x6234ce,'8bf1','MOV',[copy(SI,C)])
    row(0x6234d0,'8b4c2424','MOV',load(C,SP,36),'04')
    row(0x6234d4,'8b6e04','MOV',load(BP,SI,4),'04')
    row(0x6234d7,'8d1c01','LEA',[op('INT_MULT',u(27136),A,c(1)),plus(u(27648),C,u(27136)),copy(B,u(27648))])
    row(0x6234da,'8b4c2420','MOV',load(C,SP,32),'04')
    row(0x6234de,'57','PUSH',push(DI),'08')
    row(0x6234df,'8b3a','MOV',load(DI,D),'04')
    row(0x6234e1,'03f8','ADD',arithmetic(DI,A))
    row(0x6234e3,'0fbfc1','MOVSX',[op('INT_SEXT',A,r(4,2))])
    row(0x6234e6,'8b448500','MOV',[op('INT_MULT',u(30464),A,c(4)),plus(u(30976),BP,u(30464)),
                                   op('LOAD',u(94720),SPACE,u(30976)),copy(A,u(94720))],'04')
    row(0x6234ea,'895c2430','MOV',store(SP,B,48),'04')
    row(0x6234ee,'8a1b','MOV',load(r(12,1),B),'04')
    row(0x6234f0,'89442424','MOV',store(SP,A,36),'04')
    row(0x6234f4,'8a07','MOV',load(r(0,1),DI),'04')
    row(0x6234f6,'3ad8','CMP',compare(r(12,1),r(0,1)))
    row(0x6234f8,'885c2410','MOV',store(SP,r(12,1),16),'04')
    branch(0x6234fc,'0f85ab000000','JNZ',0x6235ad,ZF,97280)
    row(0x623502,'8344243001','ADD',addmem(),'04'*7)
    row(PUSH,'6800020000','PUSH',push(c(512),544512),'08')
    row(INC,'83c701','ADD',arithmetic(DI,c(1)))
    e8(SITE,'e8c41a0700',TARGET,'stop')
    row(RESUME,'8be8','MOV',[copy(BP,A)])
    row(CLEAN,'83c404','ADD',arithmetic(SP,c(4)))
    row(USE,'85ed','TEST',logic(BP))
    branch(0x62351b,'7412','JZ',0x62352f,ZF)
    row(0x62351d,'6800020000','PUSH',push(c(512),544512),'08')
    row(0x623522,'6a00','PUSH',push(c(0),543488),'08')
    row(0x623524,'55','PUSH',push(BP),'08')
    e8(0x623525,'e8f61a0700',FILL,'service')
    row(0x62352a,'83c40c','ADD',arithmetic(SP,c(12)))
    branch(0x62352d,'eb02','JMP',0x623531)
    row(0x62352f,'33ed','XOR',logic(BP,True))
    row(0x623531,'8b5604','MOV',load(D,SI,4),'04')
    row(0x623534,'85d2','TEST',logic(D))
    row(0x623536,'896c2414','MOV',store(SP,BP,20),'04')
    branch(0x62353a,'7504','JNZ',0x623540,ZF,97280)
    row(0x62353c,'33c9','XOR',logic(C,True))
    branch(0x62353e,'eb08','JMP',0x623548)
    row(0x623540,'8b4e08','MOV',load(C,SI,8),'04')
    row(0x623543,'2bca','SUB',arithmetic(C,D,True))
    row(0x623545,'c1f902','SAR',sar(C,2))
    row(0x623548,'85d2','TEST',logic(D))
    branch(0x62354a,'7419','JZ',0x623565,ZF)
    row(0x62354c,'8b460c','MOV',load(A,SI,12),'04')
    row(0x62354f,'2bc2','SUB',arithmetic(A,D,True))
    row(0x623551,'c1f802','SAR',sar(A,2))
    row(0x623554,'3bc8','CMP',compare(C,A))
    branch(0x623556,'730d','JNC',0x623565,CF,96768)
    row(0x623558,'8b4608','MOV',load(A,SI,8),'04')
    row(0x62355b,'8928','MOV',store(A,BP),'04')
    row(0x62355d,'83c004','ADD',arithmetic(A,c(4)))
    row(0x623560,'894608','MOV',store(SI,A,8),'04')
    branch(0x623563,'eb12','JMP',0x623577)
    row(0x623565,'8b4608','MOV',load(A,SI,8),'04')
    row(0x623568,'8d4c2414','LEA',[ea(SP,20),copy(C,u(30208))])
    row(0x62356c,'51','PUSH',push(C),'08')
    row(0x62356d,'6a01','PUSH',push(c(1),543488),'08')
    row(0x62356f,'50','PUSH',push(A),'08')
    row(0x623570,'8bce','MOV',[copy(C,SI)])
    e8(0x623572,'e8f9eaffff',0x622070)
    row(0x623577,'8b5608','MOV',load(D,SI,8),'04')
    row(0x62357a,'2b5604','SUB',submem(4),'04'*3)
    row(0x62357d,'0fb6c3','MOVZX',[op('INT_ZEXT',A,r(12,1))])
    row(0x623580,'83ea04','SUB',arithmetic(D,c(4),True))
    row(0x623583,'c1fa02','SAR',sar(D,2))
    row(0x623586,'0fb7ca','MOVZX',[op('INT_ZEXT',C,r(8,2))])
    row(0x623589,'8b542424','MOV',load(D,SP,36),'04')
    row(0x62358d,'66890c42','MOV',indexed(D,r(4,2)),'04')
    row(0x623591,'8b442430','MOV',load(A,SP,48),'04')
    row(0x623595,'8a18','MOV',load(r(12,1),A),'04')
    row(0x623597,'8a07','MOV',load(r(0,1),DI),'04')
    row(0x623599,'3ad8','CMP',compare(r(12,1),r(0,1)))
    row(0x62359b,'896c2424','MOV',store(SP,BP,36),'04')
    branch(0x62359f,'0f845dffffff','JZ',0x623502,ZF)
    row(0x6235a5,'8b54242c','MOV',load(D,SP,44),'04')
    row(0x6235a9,'885c2410','MOV',store(SP,r(12,1),16),'04')
    row(0x6235ad,'2b5614','SUB',submem(20),'04'*3)
    row(0x6235b0,'8b7c2424','MOV',load(DI,SP,36),'04')
    row(0x6235b4,'c1fa03','SAR',sar(D,3))
    row(0x6235b7,'0fb6c0','MOVZX',[op('INT_ZEXT',A,r(0,1))])
    row(0x6235ba,'f7d2','NOT',[op('INT_NEGATE',D,D)])
    row(0x6235bc,'66891447','MOV',indexed(DI,r(8,2)),'04')
    row(0x6235c0,'8b542410','MOV',load(D,SP,16),'04')
    row(0x6235c4,'8b442428','MOV',load(A,SP,40),'04')
    row(0x6235c8,'8b7c241c','MOV',load(DI,SP,28),'04')
    row(0x6235cc,'52','PUSH',push(D),'08')
    row(0x6235cd,'50','PUSH',push(A),'08')
    row(0x6235ce,'51','PUSH',push(C),'08')
    row(0x6235cf,'8b4c242c','MOV',load(C,SP,44),'04')
    row(0x6235d3,'51','PUSH',push(C),'08')
    row(0x6235d4,'57','PUSH',push(DI),'08')
    row(0x6235d5,'8bce','MOV',[copy(C,SI)])
    e8(0x6235d7,'e844feffff',0x623420)
    row(0x6235dc,'8bc7','MOV',[copy(A,DI)])
    for off,byte,reg in [(0,'5f',DI),(1,'5e',SI),(2,'5d',BP),(3,'5b',B)]:
        row(0x6235de+off,byte,'POP',pop(reg),'08')
    row(0x6235e2,'83c408','ADD',arithmetic(SP,c(8)))
    row(0x6235e5,'c21800','RET',[op('LOAD',r(644),SPACE,SP),plus(SP,SP,c(4)),plus(SP,SP,c(24)),op('RETURN',None,r(644))],'08',kind='ret')
    e8(0x6237e6,'e8d5fcffff',ENTRY,owner=0x6236e0)
    for pc,raw,slot in [(TARGET,'ff2590468a00',SLOT),(FILL,'ff2538468a00',0x8a4638)]:
        row(pc,raw,'JMP',[op('BRANCHIND',None,addr(slot))],owner=pc,kind='stop',reason='indirect-or-local-branch')
    return out


def match(actual, expected, reason):
    require(actual == expected,reason)


def isolated_slots(roles):
    # Constant byte offsets relative to the pre-PUSH frame, not guest addresses.
    for j,(name,offset,width) in enumerate(roles):
        require(width>0 and all(offset+width<=a or a+n<=offset for _,a,n in roles[:j]),'overlapping '+name)


def local_shape(parts,first,size,target,zero_branch):
    # Seven consecutive records, each: PC, bytes, mnemonic, graph, selector bytes.
    call_pc=first+8;resume=call_pc+5
    require(len(parts)==7 and 0<size<=0x1000000,'local extent or shape')
    shapes=[('PUSH',b'\x68'+struct.pack('<I',size),push(c(size),544512),b'\x08'),
            ('ADD',b'\x83\xc7\x01',arithmetic(DI,c(1)),b''),
            ('CALL',b'\xe8'+struct.pack('<i',target-resume),call(target,resume),b'\x08'),
            ('MOV',b'\x8b\xe8',[copy(BP,A)],b''),
            ('ADD',b'\x83\xc4\x04',arithmetic(SP,c(4)),b''),
            ('TEST',b'\x85\xed',logic(BP),b''),
            ('JZ',b'\x74'+struct.pack('<b',zero_branch-resume-9),br(zero_branch,ZF),b'')]
    cursor=first
    for (pc,raw,mn,ops,ws),(wanted,encoding,graph,selector) in zip(parts,shapes):
        require(pc==cursor and (mn,raw,ops,ws)==(wanted,encoding,graph,selector),f'wrong local {wanted} record')
        cursor+=len(raw)
    g=parts[1][3]
    require([dst for _,dst,_ in g if dst and dst[0]=='register']==[CF,OF,DI,SF,ZF,PF], 'intervening destinations')
    require(all(k not in ('LOAD','STORE') and all(v[0] in ('const','unique') or v==DI for v in inputs)
                for k,_,inputs in g), 'intervening memory, ESP or flag input')


def typed_window(rows):
    local_shape([(p,*v) for p,v in rows.items() if PUSH<=p<0x62351d],PUSH,512,TARGET,0x62352f)
    # Fixed geometry: owner SUB 8 and four saved dwords precede this PUSH.
    isolated_slots([('call return',-8,4),('extent',-4,4),('saved GPRs',0,16),('payload local',20,4),
                    ('outer return',24,4),('loop store',48,4)])
    for pc in (RESUME,CLEAN,USE,0x62351b,0x62351d,0x623522,0x623524,0x62352f):
        for _,_,inputs in rows[pc][2]:
            require(not any(s=='register' and i<12 and i+w>4 for s,i,w in inputs), 'stale ECX/EDX input')
    uses = [pc for pc,record in rows.items() if inside(pc) and any(BP in inp for _,_,inp in record[2])]
    match(uses,[0x6234cc,0x6234e6,USE,0x623524,0x62352f,0x623536,0x62355b,0x62359b], 'EBP input roles')
    return [hex(x) for x in uses if x>=RESUME]


def expected_refs(rows):
    refs = []
    for pc,(raw,mn,ops,ws,owner,kind,target,reason) in rows.items():
        if inside(target): refs.append((pc,'ram',target,4))
        if mn=='CALL' and inside(pc+5): refs.append((pc,'const',pc+5,4))
    return sorted(refs)


def aliases(raw,lo,hi):
    # Inclusive of every unaligned offset, not just section cells or relocation records.
    require(lo>>16==(hi-1)>>16,'alias range crosses high word')
    tag = (lo>>16).to_bytes(2,'little')
    hits=[]; off=raw.find(tag,2)
    while off>=0:
        v=word(raw,off-2)
        if lo<=v<hi: hits.append((off-2,v))
        off=raw.find(tag,off+1)
    return hits


RAW_ONLY = {0x6234a1:(0x6234c7,0x62349f,'0fb67c2438'),0x6234b2:(0x623513,0x6234af,'66891478'),
            0x6235b1:(0x6235d7,0x6235b0,'8b7c2424'),0x62360a:(0x623597,0x623609,'7e7c')}


def physical(raw,take,rows):
    require(not aliases(raw,ENTRY,END),'absolute VA alias into owner')
    # The one numeric RVA coincidence is the rel32 field of an unrelated E8.
    match(aliases(raw,ENTRY-BASE,END-BASE),[(0x715cb,0x2235bf)],'unclassified numeric RVA')
    match(take(0x4715ca,5).hex(),'e8bf352200','RVA coincidence origin')
    # Whole executable section rel32; bounded rel8 including starts inside listed instructions.
    rel = []
    for pattern,size,fmt in [(rb'(?=[\xe8\xe9])',5,'<i'),(rb'(?=\x0f[\x80-\x8f])',6,'<i'),
                             (rb'(?=[\x70-\x7f\xe0-\xe3\xeb])',2,'<b')]:
        lo,hi=(ENTRY-BASE-130,END-BASE+128) if size==2 else (4096,0x4a37f7-size+1)
        for m in re.compile(pattern).finditer(raw,lo,hi):
            src=BASE+m.start()
            dst=src+size+struct.unpack_from(fmt,raw,m.start()+size-struct.calcsize(fmt))[0]
            if inside(dst): rel.append((src,dst))
    real=[(pc,record[6]) for pc,record in rows.items() if inside(record[6])]
    for src,(dst,cover,bytestr) in RAW_ONLY.items():
        require(cover<src<cover+len(bytestr)//2 and take(cover,len(bytestr)//2).hex()==bytestr, 'uncovered rel8')
    match(sorted(rel),sorted(real+[(src,spec[0]) for src,spec in RAW_ONLY.items()]),'unaccounted physical transfer')
    e8=[pc for pc in range(ENTRY-5,END-5) if raw[pc-BASE]==0xe8]
    match(e8,[SITE,0x623515,0x623525,0x623572,0x6235d7],'E8 return inventory')
    require(0x623515 not in rows and take(RESUME,2)==b'\x8b\xe8' and 0x62351a not in rows,'unaccounted E8 origin')
    return {'direct':len(real),'absolute_va_words':0,'rva_coincidence':'0x4715cb in 0x4715ca E8 -> 0x694b8e',
            'unlisted_E8':'0x623515 byte of 0x623514 MOV; 0x62351a inside TEST, not a resume',
            'rel8_nonstarts':{hex(x):[hex(y),hex(z),s] for x,(y,z,s) in RAW_ONLY.items()}}


def extents(data):
    overlap=[];providers=[];entries=set()
    for row in table(data):
        va=int(row['entry_va'],16)
        require(va not in entries, 'duplicate entry'); entries.add(va)
        for part in row['inclusive_ranges'].split(';'):
            lo,hi=map(lambda x:int(x,16),part.split('-'))
            if lo<END and ENTRY<=hi: overlap.append((va,lo,hi,row['thunk']))
            if lo<=TARGET<=hi or lo<=FILL<=hi:providers.append((va,lo,hi,row['thunk']))
    match(overlap,[(ENTRY,ENTRY,END-1,'0')],'unique non-thunk owner')
    match(providers,[(x,x,x+5,'1') for x in (TARGET,FILL)],'provider extents')
    require(len(entries)==34243 and {x for x in entries if inside(x)}=={ENTRY}, 'foreign owner entry')
    return entries


def listing(pin,take,rows):
    index=json.loads(pin(INDEXED+'index.json'))
    require(index['sha256']==PINS[IMAGE] and index['language']=='x86:LE:32:default' and index['ram_id']==417,'listing identity')
    regs={(int(row['offset'],16),int(row['bytes'])):row['name'] for row in table(pin(GZ+'.registers.tsv'))}
    match([regs[(i,4)] for i in range(0,32,4)],'EAX ECX EDX EBX ESP EBP ESI EDI'.split(),'register mapping')
    match([regs[(i,1)] for i in (512,514,516,518,519,523)],'CF PF AF ZF SF OF'.split(),'flag mapping')
    stream=io.BytesIO(pin(GZ)); widths=pin(GZ+'.widths');seen={};count=cur=0;refs=[];typed=hashlib.sha256()
    pat=re.compile(rb'\["(ram|const)",(643[56][0-9]{3}),([0-9]+)\]')
    for band in table(pin(GZ+'.tsv')):
        require(stream.tell()==int(band['file_offset']) and int(band['widths_offset'])==cur,'width/member cursor')
        buf=stream.read(int(band['compressed_bytes']))
        match(digest(buf),index['bands'][band['band_va']],'member SHA')
        data=gzip.decompress(buf); count+=data.count(b'\n')
        for m in pat.finditer(data):
            target=int(m[2])
            if inside(target):
                at=data.rfind(b'\n',0,m.start())+2
                refs.append((int(data[at:data.index(b',',at)]),m[1].decode(),target,int(m[3])))
        end=cur+int(band['widths_bytes'])
        require(data.count(b'["space",')==end-cur,'memory-space sidecar coverage')
        if int(band['band_va'],16) in (0x620000,0x690000):
            for line in io.BytesIO(data):
                pc=int(line[1:line.index(b',')]); n=line.count(b'["space",')
                if pc in rows or inside(pc):
                    require(pc in rows and pc not in seen,f'unexpected typed start {pc:#x}')
                    address,size,mn,ops=json.loads(line);ws=widths[cur:cur+n]
                    actual=(take(pc,size),mn,ops,ws)
                    match(actual,rows[pc][:4],f'raw/typed graph/selector {pc:#x}')
                    require(address==pc and sum(tag in ('LOAD','STORE') for tag,_,_ in ops)==n,'space join')
                    seen[pc]=actual
                    if inside(pc):typed.update(actual[0]);typed.update(line);typed.update(ws)
                cur+=n
        else:cur=end
        require(cur==end,'sidecar overrun')
    require(not stream.read(1) and cur==len(widths) and set(seen)==set(rows) and count==1422697,'listing coverage')
    match(sorted(refs),expected_refs(rows),'interior typed alias, direct ingress or foreign resume')
    return {'rows':count,'owner_sha_raw_line_width_per_row':typed.hexdigest(),'owner_ops':sum(len(v[2]) for p,v in seen.items() if inside(p)),
            'typed_refs':[[hex(s),k,hex(d),w] for s,k,d,w in refs],'post_copy_EBP_inputs':typed_window(seen)}


def history(pin,take,integrity,root):
    require(all(row['pc']!=hex(SITE) for row in table(pin(OLD))), 'already authorized in W18')
    guard,=[x for x in table(pin(GUARD)) if x['pc']==hex(SITE)]
    witness,=[x for x in table(pin(WITNESS)) if x['pc']==hex(SITE)]
    require([guard[k] for k in FIELDS[:6]]==TUPLE[:6] and [witness[k] for k in FIELDS[:4]]==TUPLE[:4] and
            guard['verdict']=='held' and guard['reason']=='0x62350c 83c701: unsupported or partial operand (ADD)' and
            witness['decision']=='unproved-intervening-operation:83c701','W18 refusal scope')
    for row in table(pin(CHECKPOINTS)):
        if row['image']=='sho':
            for s in [row['primary_va']]+row['additional_evidence_vas'].split():
                if re.fullmatch('[0-9a-fA-F]+',s): require(not inside(int(s,16)),'owner in policy')
    def sealed(key):return json.loads(checked(root/W23/key,integrity[key]))
    proof=sealed('checks/register-proof.json');binding=sealed('checks/service-bindings.json')
    app,=[x for x in sealed('checks/startup.json')['native_review'] if x['name']=='app']
    bind,=[x for x in app['first_stops'] if x['va']=='0x623e3e']
    require(app['review_only'] and app['entry']=='0x42f170' and bind['cause']=='wrong-parent' and
            bind['pending_resumes']==['0x42f1a8'], 'W23 isolated App review identity')
    require(proof['ok'] and len(proof['bindings'])==8 and not any(inside(int(r[k],16)) for r in proof['bindings'] for k in ('pc','owner','load')),
            'register seal intersects owner')
    require(binding['ok'] and binding['not_services'][hex(SITE)]=='call-thunk' and binding['callbacks']==['0x694ec8','0x6958aa']
            and binding['cpp_stopped']=='0x694da1' and binding['typed_edges']==16,'existing service/activation identity')
    start=0x8a4a48
    listed={int(x['slot_va'],16):int(x['root'],16) for x in table(pin(W23+'checks/constructors.tsv'))}
    raw={start+4*j:x for j,(x,) in enumerate(struct.iter_unpack('<I',take(start,0x8a68d0-start))) if x}
    require(len(raw)==1301 and raw==listed and not any(map(inside,raw.values())), 'constructor table')
    callbacks=[word(take(x,4)) for x in (0x8a68d8,0x8a68dc)]
    match(list(map(hex,callbacks)),binding['callbacks'],'fixed callbacks')
    require(word(take(0x992e74,4))==0x8a68e8 and word(take(0x8a68e8,4))==0,'TLS callback table')
    table_va,count=struct.unpack('<II',take(0x992e60,8))
    require(count==6870 and not any(inside(BASE+rva) for rva, in struct.iter_unpack('<I',take(table_va,4*count))), 'SafeSEH alias')
    return {'W18_holds':[guard['reason'],witness['decision']],'ctor_roots':len(raw),'sealed_register_sites':8,
            'callback_addresses':binding['callbacks'],'SafeSEH_entries':count,'typed_helper_edges':16,
            'W23_isolated_App_review_only':[app['entry'],bind['va'],bind['cause'],bind['pending_resumes']]}


HOLDS={0x895424:'call-thunk',0x5df29f:'call-thunk',0x897a23:'call-thunk',0x62216d:'call-thunk',
       0x50aac3:'import:MSVCR80.dll!memmove_s',0x694da1:'offline:crt.constructor_dispatch',
       0x623ea7:'call-thunk',0x62405c:'call-thunk',0x623f00:'not-near-direct-call',0x42f2ce:'offline:app.root_init'}


def context(records,incoming):
    # Registration-owner adjacency is a risk screen, not an allowed startup path.
    match(incoming,[0x6238f2,0x623950,0x623abf,0x623b02,0x623f8f,0x62409f,0x624202],'outer E8 callers')
    for pc,owner,target in [(0x401611,0x4014b0,0x42f170),(0x42f1a3,0x42f170,0x623e00),
                            (0x623f8f,0x623e00,0x6236e0),(0x62409f,0x623e00,0x6236e0),(0x6237e6,0x6236e0,ENTRY)]:
        match(records[pc][2:6],(owner,'CALL','call',target),f'outer caller {pc:#x}')
    match(records[0x623e3e][2:5],(0x623e00,'MOV','bind'),'App register bind')
    match(records[0x623e4f][2:5],(0x623e00,'CALL','invoke'),'App register invoke')
    edges={}
    for pc,(size,k,owner,mn,kind,target,why) in records.items():
        if owner!=0x623e00:continue
        edges[pc]=([target] if kind=='branch' else [])+([] if kind in ('ret','stop') or mn=='JMP' else [pc+size])
    callers={0x623f8f,0x62409f}
    require(callers<=graph_cut(edges,0x623e00,None),'missing conditional App adjacency')
    for barrier in (0x623e3e,0x623e4f):
        require(not callers & graph_cut(edges,0x623e00,barrier),'App bind/invoke bypass')
    return {'outer_6236e0_ledger_callers':list(map(hex,incoming)),
            'App_owner_only':'From 623e00 both 623f8f and 62409f require 623e3e/623e4f; no caller context or successful bind inferred.'}


def ledger(path,pin,take,rows):
    total=prev=0;selected={};arrivals=[];registered=[];last_push=None;interiors=set();resumes=[];h=hashlib.sha256()
    extras={0x62349f,0x6234af,0x6234b3,0x623609,0x4715ca,0x6237eb,0x7b2822,0x7b2495,0x62317e,0x62212f,
            0x401611,0x42f1a3,*HOLDS}
    incoming=[]
    with path.open('rb') as f:
        header=next(f);h.update(header)
        match(header.rstrip(),b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','sites schema')
        for line in f:
            h.update(line);total+=1
            va,n,k,o,m,kind,t,why=line.rstrip(b'\r\n').split(b'\t');pc=int(va,16);size=int(n)
            require(1<=size<=15 and pc>=prev,'physical overlap')
            prev=pc+size
            if m==b'PUSH': last_push=(o,pc,size)
            if t==b'0x694c8c' and m==b'CALL':
                require(last_push and last_push[0]==o and last_push[2]==5 and take(last_push[1],1)==b'\x68' and
                        kind==b'call' and size==5 and take(pc,1)==b'\xe8','registration literal inventory')
                registered.append(word(take(last_push[1]+1,4)))
            if t and inside(int(t,16)): arrivals.append((pc,int(t,16)))
            if m==b'CALL' and inside(prev):resumes.append((pc,prev))
            if inside(pc):interiors.add(pc)
            if t==b'0x6236e0' and m==b'CALL':incoming.append(pc)
            if pc in rows or pc in extras or o==b'0x623e00':
                selected[pc]=(size,int(k),int(o,16),m.decode(),kind.decode(),int(t,16) if t else 0,why.decode())
    match(h.hexdigest(),pin,'sites source SHA')
    require(total==1422697 and interiors=={p for p in rows if inside(p)},'partial or extra physical extent')
    match(arrivals,sorted((s,d) for s,k,d,w in expected_refs(rows) if k=='ram'),'ledger target arrival')
    match(resumes,sorted((s,d) for s,k,d,w in expected_refs(rows) if k=='const'),'ledger return arrival')
    require(len(registered)==1084 and len(set(registered))==1080 and not any(map(inside,registered)), 'registration alias')
    cursor=ENTRY
    for pc,(raw,mn,ops,ws,owner,kind,target,reason) in rows.items():
        match(selected[pc],(len(raw),len(ops),owner,mn,kind,target,reason),f'ledger mismatch {pc:#x}')
        if inside(pc):
            require(pc==cursor,'owner gap');cursor+=len(raw)
    require(cursor==END and len(interiors)==106,'owner tiling')
    for src,(_,cover,bs) in RAW_ONLY.items():
        require(selected[cover][0]==len(bs)//2 and cover<src<cover+selected[cover][0], 'raw transfer became a start')
    require(selected[0x4715ca][3:6]==('CALL','call',0x694b8e),'numeric RVA is an E8 displacement')
    for pc,why in HOLDS.items(): require(selected[pc][4]=='stop' and selected[pc][6]==why,'later stop drift')
    for pc,target in [(0x7b2495,TARGET),(0x62317e,TARGET),(0x7b2822,0)]:
        match(selected[pc][3:6],('CALL','service',target),f'existing service {pc:#x}')
    match(selected[0x62212f][3:6],('CALL','call',0x7b2800),'typed path unchanged')
    return {'sites_sha256':pin,'owner_starts':len(interiors),'registration_E8s':len(registered),'context':context(selected,incoming),
            'distinct_nearest_same_owner_literal_pushes':len(set(registered)),'holds':{hex(i):s for i,s in HOLDS.items()}}


KERNELS={
    'op_PUSH_d0c2eb326264bb66':'0c242e7cef73c950c9ab7fefa057806b18b1431ff32d95bda9c7980edd878799',
    'op_ADD_dfd62e4b60490364':'e59e1c1a80db41c252cbefcc7742c7fafecba1c38581ba26e72a5b7851a81f05',
    'op_MOV_86794c72352c632c':'cd8035467ca91101ca7b8578cfc80a4c4081774637ead646a099926a62f3b2e7',
    'op_ADD_550b8d89abd783d6':'f10d8cf84f5bf52d6484a540077a4182116f043b7fc4101e3b7be07adc01f805',
    'op_TEST_8879cb03e5f70394':'de801b0200e5be48f3cc0ce47c98b9d11bb58b43bfdb7c704a0da939838205e6',
    'op_XOR_988346022badd88f':'ff7f86f8e9825597dc8bb90fd9b36cc83ffa283c8512d41961851a00070a940c',
}


def dispatch(program,band,starts,lo,hi):
    rows=[]; edges=[]
    for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)([^}]*)\},$',program,re.M):
        a,b,d=(int(x,16) for x in m.groups()[:3]);tail=m[4]
        if tail.startswith(b',&'):
            if a<hi and b>lo:rows.append((a,b,d,tail))
        elif any(lo<=k<hi for k in (a,b,d)):
            edges.append((a,b,d,tail))
    prefix=f'Transfer fn_{lo:08x}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'.encode()
    require(band.count(prefix)==1,'dispatch declaration')
    body=band.split(prefix,1)[1].split(b'\n}\n}',1)[0]
    cases=[int(pc,16) for pc in re.findall(rb'^case (0x[0-9a-f]+):$',body,re.M)]
    default=b'default: return stop(pc,"dispatch","unaligned instruction");'
    dispatch_roles(lo,hi,starts,rows,cases,body.endswith(default))
    return edges,body[:-len(default)]


def dispatch_roles(lo,hi,starts,rows,cases,guarded):
    match(rows,[(lo,hi,lo,f',&fn_{lo:08x}'.encode())],'dispatch entry or partition')
    match(cases,starts,'switch entry set')
    require(guarded,'default unaligned refusal')


def generated(base,sites_sha,rows,manifest_sha=None):
    data=(base/'generated.json').read_bytes()
    if manifest_sha is not None:match(digest(data),manifest_sha,'W23 manifest seal')
    manifest=json.loads(data);files=manifest['files'];inputs=manifest['inputs']
    for k,path in [('client',IMAGE),('functions',W22+'functions.tsv'),('listing',GZ),('policy',CHECKPOINTS)]:
        match(inputs[k],PINS[path],f'baseline input {k}')
    match(inputs['compiler'][OLD],PINS[OLD],'baseline W18 identity')
    match(files['sites.tsv'],sites_sha,'baseline ledger pin')
    def read(k):return checked(base/k,files[k])
    services=read('services.tsv');program=read('program.cpp');band=read('bands/00620000.cpp')
    match(digest(services),'51e63c6f75f3d1b682541070ffeee385ed3f45eca55a18b723bc46e7d7d02f6e','baseline service roster')
    svc=[(r['va'],r['service'],r['import']) for r in table(services) if inside(int(r['va'],16))]
    match(svc,[('0x623525','memory_set','MSVCR80.dll!memset')],'existing service inside owner')
    starts=[pc for pc in rows if inside(pc)]
    edges,cases=dispatch(program,band,starts,ENTRY,END)
    match(edges,[(0x623572,0x622070,0x623577,b''),(0x6235d7,0x623420,0x6235dc,b''),
                 (0x6237e6,ENTRY,0x6237eb,b'')],'affected frame or edge identity')
    match(digest(cases),'ea2f44014a67125acaea5e4447bfc79793307063a6ded60239801a459da8efd2','pre-change owner body')
    for name,pin in KERNELS.items():
        body=read('operations/'+name[-16]+'.cpp');label=('void '+name+'(').encode()
        require(body.count(label)==1,'ambiguous kernel')
        start=body.index(label);source=body[start:body.index(b'\n}',start)+2]
        match(digest(source),pin,'pre-change kernel '+name)
        if name=='op_ADD_dfd62e4b60490364':
            match(re.findall(rb'\bs\.set_flag\((\d+),',source),[b'512',b'516',b'523',b'519',b'518',b'514'],'emitted ADD flags')
            require(set(re.findall(rb'\bs\.(?:put|reg)\((\d+),(\d+)',source))=={(b'28',b'4')} and
                    set(re.findall(rb'\bs\.(\w+)\(',source))=={b'put',b'reg',b'set_flag',b'retire'},'emitted ADD operands')
        if name=='op_XOR_988346022badd88f':
            require(source.index(b's.put(4,4,Word{0});')<source.index(b's.reg(4,4)'), 'later self-XOR textual ordering drift')
    return {'generated_sha':digest(data),'owner_cases_sha':digest(cases),'kernels':KERNELS,'existing_local_effects':svc,
            'ADD_typed_outputs':'CF OF EDI SF ZF PF','ADD_emitted_outputs':'CF AF OF EDI SF ZF PF',
            'later_62353c':'W22 ECX inputs; W23 emitted full ECX definition precedes any ECX read. Not part of the local qualification.'}


def graph_cut(graph,root,cut):
    # Static reachability over literal labels only. All call resumes are alternatives.
    marked=set(); pending=[root]
    while pending:
        v=pending.pop()
        if v==cut or v in marked: continue
        require(v in graph,'edge outside owner');marked.add(v);pending.extend(graph[v])
    return marked


def graph_roles(rows):
    graph={}
    for pc,(raw,mn,ops,ws,owner,kind,target,reason) in rows.items():
        if not inside(pc):continue
        graph[pc]=([target] if kind=='branch' else [])+([] if mn in ('RET','JMP') else [pc+len(raw)])
    def preds(dst):return sorted(a for a,b in graph.items() if dst in b)
    match(preds(0x623502),[0x6234fc,0x62359f],'loop/fallthrough ingress')
    seq=[0x623502,PUSH,INC,SITE,RESUME,CLEAN,USE,0x62351b]
    for a,b in zip(seq,seq[1:]):match(preds(b),[a],'bypass of literal, result or cleanup')
    full=graph_cut(graph,ENTRY,None);without=graph_cut(graph,ENTRY,SITE)
    require(len(full)==106 and len(without)==50 and 0x623572 not in without,'append structural dominance')
    require(0x623572 not in graph_cut(graph,ENTRY,0x623536),'publication bypass')
    return {'structural_nodes':len(full),'cut_at_site':len(without),'new_dominates_623572_from_entry':True,
            'equivalent_arms_not_assumed':{hex(pc):list(map(hex,graph[pc])) for pc in graph if len(graph[pc])>1},
            'boundaries':'all call returns and both branch labels admitted only in this graph; no runtime path established'}


def controls():
    # Invented metadata and addresses. No actual or synthetic CPU/heap operation is evaluated.
    negative=[]
    def deny(label,fn,*args):
        try:fn(*args)
        except Refused:negative.append(label)
        else:raise Refused('negative accepted: '+label)
    a,extent,t,z=0x2174,76,0x3100,0x21a8
    parts=[(a,bytes.fromhex('684c000000'),'PUSH',push(c(76),544512),b'\x08'),
           (a+5,bytes.fromhex('83c701'),'ADD',arithmetic(DI,c(1)),b''),
           (a+8,bytes.fromhex('e87f0f0000'),'CALL',call(t,0x2181),b'\x08'),
           (a+13,b'\x8b\xe8','MOV',[copy(BP,A)],b''),
           (a+15,b'\x83\xc4\x04','ADD',arithmetic(SP,c(4)),b''),
           (a+18,b'\x85\xed','TEST',logic(BP),b''),
           (a+20,b'\x74\x1e','JZ',br(z,ZF),b'')]
    local_shape(parts,a,extent,t,z)
    def altered(label,index,column,value):
        piece=list(parts[index]);piece[column]=value
        denied=parts[:index]+[tuple(piece)]+parts[index+1:]
        deny(label,local_shape,denied,a,extent,t,z)
    g=parts[1][3]
    for label,bad in [('changes ESP',arithmetic(SP,c(1))),('partial DI',arithmetic(r(28,2),c(1,2))),
                      ('changed literal',arithmetic(DI,c(7))),('lost parity tail',g[:-1]),
                      ('inserted load',g+[op('LOAD',A,SPACE,SP)]),('store over size',g+[op('STORE',None,SPACE,SP,A)]),
                      ('incoming carry',g+[copy(u(45,1),CF)]),('lost carry output',g[1:]),
                      ('partial flag',g[:-1]+[copy(r(514,2),c(0,2))])]:altered(label,1,3,bad)
    altered('selector injection',1,4,b'\x04');altered('encoding drift',1,1,b'\x83\xc4\x01')
    altered('short extent',0,3,push(c(76,2),544512)); altered('argument width metadata',0,4,b'\x04')
    altered('foreign return',2,3,call(t,0x2182)); altered('wrong thunk',2,3,call(t+16,0x2181))
    altered('foreign restart',3,0,a+14);altered('indirect encoding',2,1,b'\xff\x15\x00\x25\x00\x00')
    altered('volatile ECX',3,3,[copy(BP,C)]);altered('volatile EDX',3,3,[copy(BP,D)])
    altered('short alias',3,3,[copy(r(20,2),r(0,2))]);altered('combined cleanup',4,3,arithmetic(SP,c(12)))
    altered('different consumer',5,3,logic(B));altered('wrong condition flag',6,3,br(z,PF))
    deny('overlap on one byte',isolated_slots,[('left',-16,4),('right',-13,4)])
    deny('overlap on full word',isolated_slots,[('left',32,4),('right',32,4)])
    lo,hi=0x2150,0x2158
    part=[(lo,hi,lo,b',&fn_00002150')]; starts=[lo,lo+3]
    dispatch_roles(lo,hi,starts,part,starts,True)
    deny('extra partition',dispatch_roles,lo,hi,starts,part+[(lo+3,hi,lo,b',&part_00002153')],starts,True)
    deny('extra case',dispatch_roles,lo,hi,starts,part,[lo,lo+2,lo+3],True)
    deny('missing default guard',dispatch_roles,lo,hi,starts,part,starts,False)
    match(aliases(b'\xff\x53\x21\x00\x00\x11',lo,hi),[(1,lo+3)],'unaligned dword detection')
    g={10:[15,20],15:[25],20:[],25:[30],30:[]}
    def require_cut(g):require(30 in graph_cut(g,10,None) and 30 not in graph_cut(g,10,15),'dominance')
    require_cut(g);deny('bypassing branch',require_cut,g|{20:[30]});deny('foreign target',require_cut,g|{20:[73]})
    return {'refusals':negative,'refused':len(negative)}


def proof(args):
    root=args.root.resolve()
    def pin(name):return checked(root/name,PINS[name])
    idx=json.loads(pin(W23+'INDEX.json'))['integrity']
    match(idx['generated/sites.tsv'],SITES,'W23 ledger seal')
    pe=pin(IMAGE);take,imports=parse_image(pe);rows=grammar();extents(pin(W22+'functions.tsv'))
    report={'scope':'local proposal only; no registration, callback, invocation, history, initialization, release, or activation grant',
            'inputs':PINS,'import_names':imports,'history':history(pin,take,idx,root),
            'arrivals':physical(pe,take,rows),'listing':listing(pin,take,rows),'roles':graph_roles(rows)}
    original=(root/W23/'generated').resolve()
    def baseline(directory,sha,manifest_pin=None):
        return {'ledger':ledger(directory/'sites.tsv',sha,take,rows),'generated':generated(directory,sha,rows,manifest_pin)}
    report['W23']=baseline(original,SITES,idx['generated/generated.json'])
    if args.baseline:
        current=args.baseline.resolve()
        if current==original:match(args.baseline_sha,SITES,'W23 cannot be repinned')
        else:report['successor']=baseline(current,args.baseline_sha)
    if args.proposal:match(args.proposal.read_bytes(),PROPOSAL,'canonical single-site proposal mismatch')
    report['proposal']=dict(zip(FIELDS,TUPLE));report['proposal_sha256']=digest(PROPOSAL)
    report['controls']=controls()
    report['validator_sha256']=digest(Path(__file__).read_bytes())
    if args.emit:
        path=Path(__file__).with_name('proposed.tsv')
        if path.exists():match(path.read_bytes(),PROPOSAL,'conflicting proposal')
        else:path.write_bytes(PROPOSAL)
    return report


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,default=Path.cwd())
    p.add_argument('--baseline',type=Path);p.add_argument('--baseline-sha')
    p.add_argument('--proposal',type=Path,help='Require exact LF, single-row proposal from either independent reviewer')
    p.add_argument('--emit',action='store_true',help='After proof only: write proposed.tsv alongside this validator')
    args=p.parse_args()
    if (args.baseline is None)!=(args.baseline_sha is None) or (args.baseline_sha and not re.fullmatch('[a-f0-9]{64}',args.baseline_sha)):
        p.error('supply --baseline generated_dir and --baseline-sha <sites.tsv SHA-256> together')
    print(json.dumps(proof(args),indent=2,sort_keys=True))


if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,OSError,struct.error) as e:
        sys.exit('HOLD 0x62350f: '+str(e))
