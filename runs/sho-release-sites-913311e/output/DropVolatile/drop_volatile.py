"""Static W25 release-continuation witness. Byte and graph equality only; never executes guest code."""
import argparse
import gzip
import io
import json
import re
import struct
from collections import Counter
from dataclasses import dataclass, replace
from hashlib import sha256
from pathlib import Path

W25 = 'runs/sho-allocation-sites-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W18 = 'runs/sho-lifetime-913311e/'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
SITES, SERVICES = (W25 + 'generated/' + name + '.tsv' for name in ('sites','services'))
GZ = W22 + 'indexed/sho.text.jsonl.gz'
INDEX = W22 + 'indexed/index.json'
OWNERS = W22 + 'functions.tsv'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W25+'INDEX.json': 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',
    SITES: 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5',
    SERVICES: 'f36a16b910c371aa17bde818da40008fb4c3aefab56db3501acbaf4091a3cfee',
    W18+'approved.tsv': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    W25+'approved.tsv': 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',
    OWNERS: '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    INDEX: 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    GZ: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    GZ+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    GZ+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    GZ+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
}
PROVIDERS = {0x694fc6:(0x8a46a0, 'release_new', 'MSVCR80.dll!??3@YAXPAX@Z'),
             0x69501a:(0x8a4658, 'release_array', 'MSVCR80.dll!??_V@YAXPAX@Z')}
VETO = {0x62216d, 0x65a235, 0x62310a, 0x5a744b, 0x6a3f34, 0x6a3f3f, 0x621368}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
LIMIT = 16
NAMES = 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()


def require(ok, why):
    if not ok:
        raise ValueError(why)


def checked(path, digest):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == digest, 'digest: '+str(path))
    return data


def tab(line):
    return ('\t'.join(hex(i) if type(i) is int else i for i in line)+'\n').encode('ascii')


def text_reader(image):
    nt, = struct.unpack_from('<I', image, 60)
    section = nt+24+struct.unpack_from('<H',image,nt+20)[0]
    name,virtual,rva,raw,pos = struct.unpack_from('<8sIIII',image,section)
    base, = struct.unpack_from('<I',image,nt+52)
    require(image[nt:nt+6] == b'PE\0\0\x4c\x01' and name.rstrip(b'\0')==b'.text' and
            base==0x400000 and virtual<=raw and pos+raw<=len(image), 'PE32 text')
    def read(pc, n):
        offset = pc - base - rva
        require(0<=offset and 0<n<=15 and offset+n<=virtual, 'not text')
        return image[pos+offset:pos+offset+n]
    return read


def owners(data):
    entries, spans = {}, []
    for row in data.decode('ascii').splitlines()[1:]:
        pc,name,thunk,_,count,encoded = row.split('\t')
        owner = int(pc,16)
        parts = [tuple(int(v,16) for v in s.split('-')) for s in encoded.split(';')]
        require(owner not in entries and sum(b-a+1 for a,b in parts)==int(count),'owner span')
        spans.extend(parts)
        entries[owner] = (name,thunk,parts)
    spans.sort()
    require(all(a[1]<b[0] for a,b in zip(spans,spans[1:])), 'ambiguous owners')
    return entries


@dataclass(slots=True)
class Row:
    pc: int
    code: bytes
    owner: int
    form: str
    kind: str
    target: int
    reason: str
    count: int
    ops: list | None = None
    widths: bytes = b''

    @property
    def end(self):
        return self.pc+len(self.code)

    def native(self):
        return self.kind=='native' and not self.target and not self.reason


def collect(data, read, prior):
    # Select from the pinned ledger, not from the proposal being checked. Record
    # adjacent starts even for refused windows; an omitted row cannot be skipped.
    require(data.startswith(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'),'ledger header')
    sites, windows = {}, {}
    def fetch(start):
        line = data[start:data.index(b'\n',start)]
        va,n,k,own,m,kind,target,why = line.decode('ascii').split('\t')
        pc = int(va,16)
        if pc not in sites:
            sites[pc] = Row(pc,read(pc,int(n)),int(own or '0',16),m,kind,int(target or '0',16),why,int(k))
        return sites[pc],start+len(line)+1
    for t in PROVIDERS:
        fetch(data.index(b'\n'+hex(t).encode()+b'\t')+1)
    census = Counter()
    for match in re.finditer(rb'\tCALL\tstop\t0x(?:694fc6|69501a)\tcall-thunk\n', data):
        census['ungranted']+=1
        start = data.rindex(b'\n',0,match.start())+1
        call,at = fetch(start)
        require(call.pc not in prior and call.code==b'\xe8'+struct.pack('<i',call.target-call.pc-5) and call.count==3,
                'prior rule or atypical E8')
        if not call.owner:
            continue
        census['owned']+=1
        if read(call.end,3)!=b'\x83\xc4\x04':
            continue
        census['immediate']+=1
        push,_ = fetch(data.rindex(b'\n',0,start-1)+1)
        if (push.end!=call.pc or push.owner!=call.owner or len(push.code)!=1 or
                not (0x50<=push.code[0]<=0x57) or push.code[0]==0x54):
            continue
        tail = []
        for _ in range(LIMIT):
            r,at = fetch(at)
            tail.append(r)
            if not r.native() or r.owner!=call.owner:
                break
        windows[call.pc] = push,call,tail
    census['joint']=len(windows)
    require(census==dict(ungranted=4380,owned=4243,immediate=2890,joint=2830),'W25 cohort disagreement')
    return sites,windows,census


def attach(sites, get):
    idx = json.loads(get(INDEX))
    require((idx['sha256'],idx['language'],idx['ram_id'])==(PINS[IMAGE],'x86:LE:32:default',417),'W22 identity')
    regs = {name:(int(off,16),int(n)) for off,n,name in
            (s.split('\t') for s in get(GZ+'.registers.tsv').decode('ascii').splitlines()[1:])}
    require([regs[k] for k in NAMES]==[(4*i,4) for i in range(8)] and
            [regs[k] for k in ('CF','PF','AF','ZF','SF','OF')]==[(i,1) for i in (512,514,516,518,519,523)],'selectors')
    packed,widths = memoryview(get(GZ)),get(GZ+'.widths')
    pos=off=0
    for row in get(GZ+'.tsv').decode('ascii').splitlines()[1:]:
        band,p,n,lines,_,_,_,w,l = row.split('\t')
        require((pos,off)==(int(p),int(w)),'band offset')
        part = packed[pos:pos+int(n)]
        require(sha256(part).hexdigest()==idx['bands'][band], 'band pin')
        rows = gzip.decompress(part).splitlines()
        require(len(rows)==int(lines),'band instructions')
        for line in rows:
            start = off
            off += line.count(b'["space",')
            r = sites.get(int(line[1:line.index(b',')]))
            if r is None:
                continue
            va,size,name,ops = json.loads(line)
            require(r.ops is None and (va,size,name,len(ops))==(r.pc,len(r.code),r.form,r.count),'W22/W25 join')
            r.ops,r.widths = ops,widths[start:off]
        require(off==int(w)+int(l),'selector extent')
        pos+=int(n)
    require((pos,off)==(len(packed),len(widths)) and all(r.ops is not None for r in sites.values()),'listing coverage')


# These constructors spell literal indexed records, not meanings of guest operations.
def reg(i): return ['register',4*i,4]
def flag(i): return ['register',i,1]
def tmp(i,n=4): return ['unique',i,n]
def const(i,n=4): return ['const',i,n]
def op(name,out,*ins): return [name,out,list(ins)]
SPACE = ['space','ram',0]
SP,FOUR = reg(4),const(4)
DOWN = op('INT_SUB',SP,SP,FOUR)


def arithmetic(d,s,sub=False):
    tags = ('INT_LESS','INT_SBORROW','INT_SUB') if sub else ('INT_CARRY','INT_SCARRY','INT_ADD')
    a,b,c = tmp(301056),tmp(301312,1),tmp(301568,1)
    return [op(tags[0],flag(512),d,s),op(tags[1],flag(523),d,s),op(tags[2],d,d,s),
            op('INT_SLESS',flag(519),d,const(0)),op('INT_EQUAL',flag(518),d,const(0)),
            op('INT_AND',a,d,const(255)),op('POPCOUNT',b,a),op('INT_AND',c,b,const(1,1)),
            op('INT_EQUAL',flag(514),c,const(0,1))]


def push_ops(i):
    saved = tmp(267520)
    return [op('COPY',saved,reg(i)),DOWN,op('STORE',None,SPACE,SP,saved)]


class Hold(Exception): pass


def demand(ok, reason):
    if not ok:
        raise Hold(reason)


def exact(row, name, ops, selectors=b''):
    demand((row.form,row.count,row.ops,row.widths)==(name,len(ops),ops,selectors),'byte-graph-disagreement')


def setup(push,call):
    demand(push.native() and push.owner==call.owner and push.end==call.pc and len(push.code)==1 and
           0x50<=push.code[0]<=0x57 and push.code[0]!=0x54,'push')
    exact(push,'PUSH',push_ops(push.code[0]-0x50),b'\x08')
    demand(call.kind=='stop' and call.reason=='call-thunk' and call.target in PROVIDERS and
           call.code==b'\xe8'+struct.pack('<i',call.target-call.pc-5),'E8')
    exact(call,'CALL',[DOWN,op('STORE',None,SPACE,SP,const(call.end)),op('CALL',None,['ram',call.target,4])],b'\x08')


def address(b, mode, base):
    if base!=4:
        if mode==0:
            demand(base!=5 and len(b)==2,'absolute-or-length')
            return [],reg(base)
        demand(mode in (1,2) and len(b)==(3 if mode==1 else 6),'address-length')
        disp = int.from_bytes(b[2:],'little',signed=True) & 0xffffffff
        if disp==0:
            return [],reg(base)
        a = tmp(26112 if mode==1 else 26624)
        return [op('INT_ADD',a,reg(base),const(disp))],a
    if mode==1 and len(b)==4 and b[2]==0x24:
        a = tmp(30208)
        return [op('INT_ADD',a,const(int.from_bytes(b[3:],'little',signed=True)&0xffffffff),SP)],a
    demand((mode==0 and len(b)>=3) or (mode==1 and len(b)==4 and b[3]==0),'sib-mode')
    scale,index,root = b[2]>>6,(b[2]>>3)&7,b[2]&7
    demand(index!=4,'sib-index')
    if mode==1:
        left,mul,ptr = reg(root),tmp(30464),tmp(30976)
    elif root==5:
        demand(len(b)==7,'sib-disp32')
        left,mul,ptr = const(int.from_bytes(b[3:],'little')),tmp(27904),tmp(28416)
    else:
        demand(len(b)==3,'sib-length')
        left,mul,ptr = reg(root),tmp(27136),tmp(27648)
    return [op('INT_MULT',mul,reg(index),const(1<<scale)),op('INT_ADD',ptr,left,mul)],ptr


def ordinary(r):
    b = r.code
    if len(b)==1 and 0x50<=b[0]<=0x5f:
        i = b[0]&7
        demand(i!=4,'stack-register')
        if b[0]<0x58:
            return exact(r,'PUSH',push_ops(i),b'\x08')
        v = tmp(541440)
        return exact(r,'POP',[op('COPY',v,const(0)),op('LOAD',v,SPACE,SP),
                              op('INT_ADD',SP,SP,FOUR),op('COPY',reg(i),v)],b'\x08')
    demand(len(b)>=2 and b[0] in (0x8b,0x89,0x8d,0x2b),'outside-dword-vocabulary')
    mode,i,base = b[1]>>6,(b[1]>>3)&7,b[1]&7
    d = reg(i)
    demand(i!=4,'stack-register')
    if mode==3:
        demand(len(b)==2 and b[0] in (0x8b,0x2b),'register-form')
        if b[0]==0x2b:
            return exact(r,'SUB',arithmetic(d,reg(base),True))
        return exact(r,'MOV',[op('COPY',d,reg(base))])
    demand(b[0]!=0x2b,'memory-sub')
    prefix,a = address(b,mode,base)
    if b[0]==0x8d:
        return exact(r,'LEA',prefix+[op('COPY',d,a)])
    if b[0]==0x89:
        v = tmp(41728)
        return exact(r,'MOV',prefix+[op('COPY',v,d),op('STORE',None,SPACE,a,v)],b'\x04')
    v = tmp(94720)
    exact(r,'MOV',prefix+[op('LOAD',v,SPACE,a),op('COPY',d,v)],b'\x04')


def ordered(r, first):
    # Never assign a value: check use/definition order of the listing operands.
    # Read all inputs before a destination, including memory addresses. A unique
    # operand cannot inherit a definition from the preceding instruction.
    demand(r.ops,'opaque')
    demand(r.form!='XOR','xor')
    temps = set()
    for _,dst,args in r.ops:
        for space,offset,width in args:
            if space=='unique':
                demand((offset,width) in temps,'uninitialized-temporary')
            elif space=='register':
                demand(offset<32,'status-or-special-input')
                demand(offset>=0 and offset%4==0 and width==4,'partial-input')
                demand(offset>=12 or offset in first,'stale-'+NAMES[offset//4])
        if dst:
            space,offset,width = dst
            if space=='unique':
                temps.difference_update([(a,n) for a,n in temps if a<offset+width and offset<a+n])
                temps.add((offset,width))
            elif space=='register' and offset<32:
                demand(offset>=0 and offset%4==0 and width==4,'partial-write')
                if offset<12:
                    first.setdefault(offset,r.pc)


def prove(window, layout):
    push,call,tail = window
    name,thunk,ranges = layout[call.owner]
    demand(name.startswith('FUN_') and thunk=='0','special-owner')
    setup(push,call)
    demand(tail,'missing-cleanup')
    clean = tail[0]
    demand(clean.pc==call.end and clean.native() and clean.owner==call.owner and clean.code==b'\x83\xc4\x04','cleanup')
    exact(clean,'ADD',arithmetic(SP,FOUR))
    # This exact ADD reads no volatile or flag and produces no volatile. Prove
    # the common suffix from its physical end with NO incoming status or
    # volatile inputs licensed, regardless of which arm entered the join.
    first = {}
    expected = clean.end
    for i in range(1,min(LIMIT,len(tail))):
        r = tail[i]
        demand(r.pc==expected and r.owner==call.owner and any(a<=push.pc and r.end<=b+1 for a,b in ranges),'gap-or-owner')
        demand(r.native(),'boundary-'+r.kind)
        ordered(r,first)
        ordinary(r)
        if len(first)==3:
            return (r.end,first[0],first[4],first[8],i+1)
        expected = r.end
    raise Hold('bound-or-truncated')


def grant(call):
    slot,service,_ = PROVIDERS[call.target]
    return tab((call.pc,call.owner,call.end,call.target,slot,service,call.pc-1,'',call.end))


def subset(data, accepted):
    # A signed header alone denotes zero additions, never an implicit wildcard.
    require(data.startswith(HEADER),'missing canonical header')
    pcs=[]
    for line in data[len(HEADER):].splitlines(keepends=True):
        p = int(line.partition(b'\t')[0],16)
        require(p not in VETO and p in accepted and (not pcs or p>pcs[-1]) and line==grant(accepted[p]),'unproved or noncanonical row: '+hex(p))
        pcs.append(p)
    return pcs


def candidate(site_stream, bindings, baseline, services, selected):
    # Compare every byte of the two ledgers, not just the new callers. Stream
    # the reference through SHA-256 to avoid an additional sites.tsv copy.
    expected = sha256()
    at = 0
    source = memoryview(baseline)
    lines = services.splitlines(keepends=True)
    for c in selected:
        old = tab((c.pc,'5','3',c.owner,'CALL','stop',c.target,'call-thunk'))
        start = baseline.index(old,at)
        expected.update(source[at:start])
        expected.update(tab((c.pc,'5','3',c.owner,'CALL','service',c.target,'')))
        at = start+len(old)
        _,svc,symbol = PROVIDERS[c.target]
        lines.append(tab((c.pc,svc,symbol)))
    expected.update(source[at:])
    actual = sha256()
    for block in iter(lambda:site_stream.read(1<<20),b''):
        actual.update(block)
    require(actual.digest()==expected.digest(),'candidate site delta')
    service_data = lines[0]+b''.join(sorted(lines[1:],key=lambda l:int(l.partition(b'\t')[0],16)))
    require(bindings==service_data,'candidate service delta')


def audit(args):
    def get(key): return checked(args.root/key,PINS[key])
    meta = json.loads(get(W25+'INDEX.json'))
    require(meta['input_sha256']==PINS[IMAGE] and meta['export']==W22.rstrip('/') and
            all(meta['integrity'][k[len(W25):]]==PINS[k] for k in (SITES,SERVICES)),'W25 lineage')
    read,layout = text_reader(get(IMAGE)),owners(get(OWNERS))
    prior = {int(line.partition(b'\t')[0],16) for w in (W18,W25) for line in get(w+'approved.tsv').splitlines()[1:]}
    ledger,services = get(SITES),get(SERVICES)
    prior.update(int(l.partition(b'\t')[0],16) for l in services.splitlines()[1:])
    sites,windows,counts = collect(ledger,read,prior)
    attach(sites,get)
    for target,(slot,service,symbol) in PROVIDERS.items():
        t = sites[target]
        require(layout[target][1:]==('1',[(target,target+5)]) and t.owner==target and
                t.code==b'\xff\x25'+struct.pack('<I',slot) and t.form=='JMP' and t.kind=='stop' and
                t.ops==[op('BRANCHIND',None,['ram',slot,4])] and not t.widths and
                tab(('',service,symbol)) in services,'provider identity')
    allowed,proofs,holds = {},{},{}
    for pc,w in windows.items():
        try:
            proof = prove(w,layout)
            demand(pc not in VETO,'named-veto')
        except Hold as e:
            holds[pc] = str(e)
        else:
            allowed[pc],proofs[pc] = w[1],proof
    after = b'pc\tend_exclusive\n'+b''.join(tab((p,v[0])) for p,v in proofs.items())
    joins = b'pc\ttarget\tend_exclusive\n'+b''.join(tab((p,windows[p][2][1].pc,v[0])) for p,v in proofs.items())
    if args.approved:
        selected = subset(checked(args.approved,args.approved_sha),allowed)
        counts['subset'] = len(selected)
        if args.candidate:
            with (args.candidate/'sites.tsv').open('rb') as stream:
                candidate(stream,(args.candidate/'services.tsv').read_bytes(),ledger,services,(allowed[p] for p in selected))
    if args.out:
        args.out.mkdir(parents=True,exist_ok=True)
        (args.out/'after.tsv').write_bytes(after)
        (args.out/'joins.tsv').write_bytes(joins)
        (args.out/'definitions.tsv').write_bytes(b'pc\tend_exclusive\teax\tecx\tedx\trows\n'+b''.join(
            tab((p,*v[:4],str(v[4]))) for p,v in proofs.items()))
        (args.out/'holds.tsv').write_bytes(b'pc\treason\n'+b''.join(tab(pair) for pair in holds.items()))
    return dict(census=counts,eligible=len(proofs),lengths=Counter(v[4] for v in proofs.values()),
                holds=Counter(holds.values()),families=Counter(PROVIDERS[c.target][1] for c in allowed.values()),
                after_sha256=sha256(after).hexdigest(),joins_sha256=sha256(joins).hexdigest(),candidate_checked=args.candidate is not None)


def controls():
    # Synthetic metadata only. No image, real listing, or guest values.
    p = 0x128001
    owner = p-1
    layout = {owner:('FUN_synthetic','0',[(owner,owner+160)])}
    def row(pc,b,name,ops,widths=b''):
        return Row(pc,b,owner,name,'native',0,'',len(ops),ops,widths)
    push = row(owner,b'\x53','PUSH',push_ops(3),b'\x08')
    t = 0x694fc6
    call = replace(row(p,b'\xe8'+struct.pack('<i',t-p-5),'CALL',
        [DOWN,op('STORE',None,SPACE,SP,const(p+5)),op('CALL',None,['ram',t,4])],b'\x08'),kind='stop',target=t,reason='call-thunk')
    clean = row(p+5,b'\x83\xc4\x04','ADD',arithmetic(SP,FOUR))
    def mov(pc,d,s):
        return row(pc,bytes((0x8b,0xc0+8*d+s)),'MOV',[op('COPY',reg(d),reg(s))])
    a = row(p+8,b'\x8b\x03','MOV',[op('LOAD',tmp(94720),SPACE,reg(3)),op('COPY',reg(0),tmp(94720))],b'\x04')
    b = mov(p+10,1,0)
    c = row(p+12,b'\x8d\x14\x88','LEA',[op('INT_MULT',tmp(27136),reg(1),const(4)),
        op('INT_ADD',tmp(27648),reg(0),tmp(27136)),op('COPY',reg(2),tmp(27648))])
    def test(tail,source=push,site=call,spans=layout): return prove((source,site,tail),spans)
    normal = [clean,a,b,c]
    require(test(normal)==(p+15,p+8,p+10,p+12,4),'first definitions')
    def long(n):
        return [clean,a,b]+[mov(p+12+2*i,3,5) for i in range(n)]+[replace(c,pc=p+12+2*n)]
    require(test(long(12))[-1]==16,'inclusive bound')
    refused=[]
    def negative(label,fn,*args):
        try:
            fn(*args)
        except (Hold,ValueError):
            refused.append(label)
        else:
            raise AssertionError(label)
    for label,index,mutant in [
        ('wrong-cleanup',0,replace(clean,code=b'\x83\xc4\x08')),
        ('stale-base',1,replace(a,code=b'\x8b\x02',ops=[op('LOAD',tmp(94720),SPACE,reg(2)),a.ops[1]])),
        ('stale-copy',2,mov(p+10,1,2)),('read-before-write',2,mov(p+10,1,1)),
        ('read-modify-write',2,row(p+10,b'\x2b\xc8','SUB',arithmetic(reg(1),reg(0),True))),
        ('byte-input',2,replace(b,ops=[op('COPY',reg(1),['register',1,1])])),
        ('word-output',2,replace(b,ops=[op('COPY',['register',4,2],reg(0))])),
        ('undefined-temp',1,replace(a,ops=a.ops[::-1])),('selector',1,replace(a,widths=b'\x08')),
        ('flag-input',2,replace(b,ops=[op('COPY',reg(1),flag(516))])),
        ('xor',2,row(p+10,b'\x33\xc9','XOR',[op('INT_XOR',reg(1),reg(1),reg(1))])),
        ('mismatched-sib',3,replace(c,code=b'\x8d\x14\x90')),('discontinuous',3,replace(c,pc=p+13)),
        ('stop',3,replace(c,kind='stop')),('branch',3,replace(c,kind='branch')),
        ('call',3,replace(c,kind='call')),('ret',3,replace(c,kind='ret')),('owner',3,replace(c,owner=p)),
        ('opaque',3,replace(c,ops=[])),('extra-op',3,replace(c,ops=c.ops+[op('BRANCHIND',None,reg(0))],count=4))]:
        tail = normal.copy()
        tail[index] = mutant
        negative(label,test,tail)
    negative('17 rows',test,long(13))
    negative('ESP push',test,normal,replace(push,code=b'\x54',ops=push_ops(4)))
    negative('E8 redirect',test,normal,push,replace(call,target=0x69501a))
    negative('thunk owner',test,normal,push,call,{owner:('FUN_x','1',[(owner,owner+160)])})
    negative('gap',test,normal,push,call,{owner:('FUN_x','0',[(owner,p+13)])})
    later = replace(call,pc=p+64,target=0x69501a)
    vetoed = replace(call,pc=0x5a744b)
    allowed = {r.pc:r for r in (call,later,vetoed)}
    one,two = grant(call),grant(later)
    require(subset(HEADER,allowed)==[],'header-only no-change')
    require(subset(HEADER+one,allowed)==[p],'canonical subset')
    require(subset(HEADER+one+two,allowed)==[p,later.pc],'sorted pair')
    for why,data in [('empty',b''),('duplicate',HEADER+one*2),('newline',HEADER+one.rstrip()),
                     ('reverse',HEADER+two+one),('named',HEADER+grant(vetoed)),
                     ('family',HEADER+one.replace(b'release_new',b'release_array')),
                     ('size',HEADER+one.replace(b'\t\t',b'\t0x4\t')),('CRLF',HEADER+one.replace(b'\n',b'\r\n'))]:
        negative(why,subset,data,allowed)
    old = tab((p,'5','3',owner,'CALL','stop',t,'call-thunk'))
    new = tab((p,'5','3',owner,'CALL','service',t,''))
    resume = tab((p+5,'3','9',owner,'ADD','native','',''))
    symbols = b'va\tservice\timport\n0x1070\tprior\tprovider\n'
    plus = symbols+tab((p,'release_new','MSVCR80.dll!??3@YAXPAX@Z'))
    def postflight(data,bindings):
        candidate(io.BytesIO(data),bindings,old+resume,symbols,[call])
    postflight(new+resume,plus)
    candidate(io.BytesIO(old+resume),symbols,old+resume,symbols,[])
    negative('unlisted-site-change',candidate,io.BytesIO(new+resume),symbols,old+resume,symbols,[])
    negative('unlisted-binding',candidate,io.BytesIO(old+resume),plus,old+resume,symbols,[])
    negative('still-stopped',postflight,old+resume,plus)
    negative('lost-cleanup',postflight,new,plus)
    negative('changed-resume',postflight,new+resume.replace(b'native',b'stop'),plus)
    negative('missing-binding',postflight,new+resume,symbols)
    negative('changed-prior',postflight,new+resume,plus.replace(b'prior',b'replaced'))
    negative('wrong-symbol',postflight,new+resume,plus.replace(b'??3',b'??_V'))
    return dict(positives=7,refusals=len(refused),controls=refused)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    parser.add_argument('--out',type=Path)
    parser.add_argument('--approved',type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--candidate',type=Path)
    parser.add_argument('--controls',action='store_true')
    args = parser.parse_args()
    if bool(args.approved)!=(args.approved_sha is not None) or (args.candidate and not args.approved):
        parser.error('use --approved FILE --approved-sha SHA [--candidate GENERATED_DIR]')
    if args.controls and (args.out or args.approved):
        parser.error('--controls is synthetic only')
    try:
        print(json.dumps(controls() if args.controls else audit(args),sort_keys=True))
    except (OSError,ValueError,KeyError,struct.error) as e:
        parser.exit(1,'refused: '+str(e)+'\n')


if __name__=='__main__':
    main()
