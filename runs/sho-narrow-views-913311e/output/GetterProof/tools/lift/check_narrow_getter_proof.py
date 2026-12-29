"""Static caller proof only. Reads pinned PE, IR, scope maps and generated ledgers; executes none."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

BASE = 0x400000
SINK = 0x520c80
SLOT = 0x8a4354
W31 = 'runs/sho-mutex-issuance-913311e'
W32 = 'runs/sho-matrix-data-913311e'
W22 = 'runs/sho-script-owners-913311e/export'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
MAP = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
IR = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
SITES = 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'
CAT = '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'
INDEX = '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'
MATRIX_APPROVAL = '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'
MATRIX_CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
MATRIX_INDEX = '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'
MATRIX_SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
MATRIX_SERVICES = '97c550ea44dd7d19e682c2174114e22abff3f7d84d4d04a33786191015b2603a'
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'
STRING = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
SYMBOL = {SLOT:'?c_str@'+STRING+'QBEPBDXZ',0x8a4334:'??0'+STRING+'QAE@PBD@Z',0x8a4338:'??1'+STRING+'QAE@XZ',
          0x8a4470:'??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@PBDABV10@@Z'}
SYMBOL = {k:'MSVCP80.dll!'+v for k,v in SYMBOL.items()}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def locked(p, pin):
    data = p.read_bytes()
    need(digest(data) == pin, 'pin: '+str(p))
    return data


def unique(pairs):
    d = dict(pairs)
    need(len(d) == len(pairs), 'duplicate JSON key')
    return d


def table(raw):
    return csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t')


def u32(b, off=0):
    return struct.unpack_from('<I',b,off)[0]


class Image:
    def __init__(self, raw):
        self.raw = raw
        nt = u32(raw,60); oh = nt+24
        need(raw[nt:nt+6]==b'PE\0\0L\x01' and u32(raw,oh+28)==BASE and raw[oh:oh+2]==b'\x0b\x01','PE identity')
        self.sections = {}
        st = oh+int.from_bytes(raw[nt+20:nt+22],'little')
        for n in range(int.from_bytes(raw[nt+6:nt+8],'little')):
            i = st+40*n; name = raw[i:i+8].rstrip(b'\0').decode('ascii')
            vsize,rva,rs,off = struct.unpack_from('<4I',raw,i+8)
            self.sections[name] = (BASE+rva,min(vsize,rs),off,u32(raw,i+36))
        self.imports = {}
        desc = BASE + u32(raw,oh+104)
        while True:
            orig,tm,fc,dll,thunk = struct.unpack('<5I',self.at(desc,20)); desc+=20
            if not (orig or tm or fc or dll or thunk): break
            lib = self.cstr(BASE+dll).decode('ascii'); j = 0
            while (rva:=u32(self.at(BASE+orig+j,4))):
                if not (rva & 0x80000000):
                    self.imports[BASE+thunk+j] = lib+'!'+self.cstr(BASE+rva+2).decode('ascii')
                j+=4

    def locate(self,va,n,section=None):
        for name,(lo,size,off,_) in self.sections.items():
            if (section is None or section==name) and lo<=va<=va+n<=lo+size:
                return off+va-lo,off+size
        raise ValueError(f'unmapped {va:#x}+{n}')

    def at(self,va,n,section=None):
        i,_=self.locate(va,n,section)
        return self.raw[i:i+n]

    def cstr(self,va,section=None):
        i,end=self.locate(va,1,section)
        return self.raw[i:self.raw.index(0,i,end)]


@dataclass(frozen=True)
class Site:
    pc:int
    size:int
    ops:int
    owner:int
    mn:str
    kind:str
    target:int
    reason:str


def sites(raw):
    lines=io.BytesIO(raw)
    need(next(lines)==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','site schema')
    return lines


def parse(line):
    a,s,n,o,m,k,t,r=line.rstrip(b'\n').decode('ascii').split('\t')
    return Site(int(a,16),int(s),int(n),int(o or '0',16),m,k,int(t or '0',16),r)


def displacement(x):
    if (len(x)==4 and x[:3]==bytes.fromhex('8d4c24')) or (len(x)==7 and x[:3]==bytes.fromhex('8d8c24')):
        return int.from_bytes(x[3:],'little',signed=True)
    return 0 if x==bytes.fromhex('8d0c24') else None


def rel(pc,x):
    return pc+len(x)+int.from_bytes(x[1:],'little',signed=True)


def scan(image,raw):
    get=b'import:'+SYMBOL[SLOT].encode()+b'\n'; ff=b'\xff\x15'+struct.pack('<I',SLOT)
    direct=locals_=unowned=0; pcset=set(); pool={}; prev=None
    for line in sites(raw):
        if line.endswith(get):
            r=parse(line); p=r.pc
            need((r.size,r.ops,r.mn,r.kind,r.target)==(6,4,'CALL','stop',0) and image.at(p,6,'.text')==ff,'wrong getter stop')
            direct+=1; unowned+=not r.owner; pcset.add(p); z=parse(prev)
            d=displacement(image.at(z.pc,z.size,'.text')) if z.pc+z.size==p and z.mn=='LEA' and z.owner==r.owner and r.owner else None
            if d is not None:
                locals_+=1; x=image.at(p+6,11,'.text')
                if x[:2]==b'\x50\x68' and x[6]==0xe8 and rel(p+12,x[6:])==SINK:
                    pool[p]=(r.owner,z.pc,d,u32(x,2))
        prev=line
    lo,size,off,_=image.sections['.text']; raw_starts=set(); i=off
    while (i:=image.raw.find(ff,i,off+size))>=0:
        raw_starts.add(lo+i-off); i+=1
    need((direct,unowned,locals_,len(pool))==(801,7,144,60) and pcset<=raw_starts and len(raw_starts)==809,'direct/stack/log census')
    return pool,sorted(raw_starts-pcset)


def selected_graph(raw, owners, spans):
    out={}; targets=defaultdict(set); protected={p for lo,hi in spans for p in range(lo,hi)}
    encoded={hex(p).encode():p for p in protected}; want={hex(o).encode() for o in owners}
    for line in sites(raw):
        a,_,_,o,_,_,t,_=line.split(b'\t',7)
        if o in want:
            s=parse(line);out[s.pc]=s
        if t in encoded:targets[encoded[t]].add(int(a,16))
    return out,targets


def aligned_data_refs(image, interesting):
    hits=set()
    for section in ('.rdata','.data'):
        va,size,off,_=image.sections[section]
        need(va%4==0,'unaligned section')
        view=memoryview(image.raw)[off:off+size-size%4]
        for i,(v,) in enumerate(struct.iter_unpack('<I',view)):
            if v in interesting:hits.add((va+i*4,v))
    return hits


def reachable(rows, owner, barriers=()):
    """Overapproximate intra-owner normal successors. No game op evaluation or assumed branch values."""
    work=[owner]; seen=set(); frontier=set()
    while work:
        p=work.pop(); s=rows.get(p)
        if p in seen or s is None or s.owner!=owner:continue
        seen.add(p)
        if s.kind=='stop' or p in barriers:frontier.add(p);continue
        if s.kind=='ret':continue
        if s.kind=='branch':
            work.append(s.target)
            if s.mn=='JMP':continue
        work.append(p+s.size)
    return seen,sorted(frontier)


def load_ir(root, want):
    path=root/W22/'indexed'; z=locked(path/'sho.text.jsonl.gz',IR);locked(path/'sho.text.jsonl.gz.widths',WIDTHS)
    bands={p&~65535 for p in want}; out={}; arrivals=set(); addresses={p for a,b in CORRIDORS for p in range(a,b)}
    refs=re.compile(rb'\["(?:ram|const)",(?:'+b'|'.join(str(p).encode() for p in sorted(addresses))+rb'),[0-9]+\]')
    for r in table(locked(path/'sho.text.jsonl.gz.tsv',BANDS)):
        i,n=int(r['file_offset']),int(r['compressed_bytes']);member=gzip.decompress(z[i:i+n])
        # Undecoded bytes cannot certify an edge. Scan EVERY exported band for
        # address-taking or direct control transfers; the W31 target column alone
        # may omit a target on rows that stopped during lowering.
        seen_line=-1
        for hit in refs.finditer(member):
            if hit.start()<seen_line:continue
            start=member.rfind(b'\n',0,hit.start())+1;seen_line=member.index(b'\n',hit.end())
            p,size,mn,ops=json.loads(member[start:seen_line]);check_contacts(p,size,mn,ops,addresses,arrivals)
        if int(r['band_va'],16) in bands:
            for line in io.BytesIO(member):
                p=int(line[1:line.index(b',')]);
                if p in want:
                    need(p not in out,'duplicate IR start');out[p]=json.loads(line)
    need(out.keys()==want and arrivals==ARRIVALS,'missing IR or alternate typed arrival');return out


def check_contacts(p,size,mn,ops,addresses,arrivals):
    for opcode,dst,ins in ops:
        nodes=([dst] if dst else [])+ins
        for v in nodes:
            if v[0] not in ('ram','const') or v[1] not in addresses:continue
            if v[0]=='ram' and v==ins[0] and opcode in ('CALL','BRANCH','CBRANCH'):
                arrivals.add((p,v[1]));continue
            need(p in addresses and mn=='CALL' and opcode=='STORE' and ins==[SPACE,ESP,const(p+size)] and v==ins[2],f'address-taken caller interior {p:#x} -> {v[1]:#x}')


def reg(i,w=4):return ['register',i,w]
def const(i,w=4):return ['const',i,w]
def tmp(i,w=4):return ['unique',i,w]
def ram(i):return ['ram',i,4]
SPACE=['space','ram',0]; ESP=reg(16); EAX=reg(0); ECX=reg(4); EDX=reg(8); EDI=reg(28)
def op(n,o,*ins):return [n,o,list(ins)]
def sub4():return op('INT_SUB',ESP,ESP,const(4))
def store(v):return op('STORE',None,SPACE,ESP,v)
def push(v):return [op('COPY',tmp(0),v),sub4(),store(tmp(0))]
def indirect(p,slot):return [op('COPY',tmp(0),ram(slot)),sub4(),store(const(p+6)),op('CALLIND',None,tmp(0))]
def call(p,target):return [sub4(),store(const(p+5)),op('CALL',None,ram(target))]
def lea(d,dst=ECX):return [op('INT_ADD',tmp(0),const(d),ESP),op('COPY',dst,tmp(0))]
def ret():return [op('LOAD',reg(644),SPACE,ESP),op('INT_ADD',ESP,ESP,const(4)),op('RETURN',None,reg(644))]
def add_sp(n):
    return [op('INT_CARRY',reg(512,1),ESP,const(n)),op('INT_SCARRY',reg(523,1),ESP,const(n)),op('INT_ADD',ESP,ESP,const(n)),op('INT_SLESS',reg(519,1),ESP,const(0)),op('INT_EQUAL',reg(518,1),ESP,const(0)),op('INT_AND',tmp(0),ESP,const(255)),op('POPCOUNT',tmp(1,1),tmp(0)),op('INT_AND',tmp(2,1),tmp(1,1),const(1,1)),op('INT_EQUAL',reg(514,1),tmp(2,1),const(0,1))]


def no_stale(sequence, first_spill):
    # Def/use only. After its PUSH, even EAX is unavailable until a fresh write.
    unavailable=set(range(4,12))|{512,514,516,518,519,523}
    for p,ops in sequence:
        for _,out,ins in ops:
            for space,offset,width in ins:
                if space=='register':
                    need(unavailable.isdisjoint(range(offset,offset+width)),f'stale register/flag read at {p:#x}')
            if out and out[0]=='register':unavailable.difference_update(range(out[1],out[1]+out[2]))
        if p==first_spill:unavailable.update(range(4))


def alpha(ops):
    names={}
    def node(v):
        if v is None:return None
        need(isinstance(v,list) and len(v)==3 and type(v[2]) is int and
             ((v[0]=='space' and isinstance(v[1],str)) or (v[0]!='space' and type(v[1]) is int)), 'malformed typed operand')
        if v[0]!='unique':return v
        return tmp(names.setdefault(v[1],len(names)),v[2])
    return [[n,node(out),[node(x) for x in ins]] for n,out,ins in ops]


def graph(ir, rows, p, owner, mnemonic, ops):
    site=rows[p]; r=ir[p]
    need((site.owner,site.mn,r[:3],site.ops)==(owner,mnemonic,[p,site.size,mnemonic],len(ops)) and alpha(r[3])==alpha(ops),f'typed graph {p:#x}')


def ingress(targets,lo,hi):
    return sorted((src,p) for p in range(lo,hi) for src in targets.get(p,()))


def disjoint(a,n,b,m):return a+n<=b or b+m<=a


def local_extent(d,local_hi,low=20):
    # Four nonvolatile saves and the secondary cookie below locals, primary cookie above.
    return d>=low and d%4==0 and d+28<=local_hi


def shape(image,ir,rows,p,item,targets,*,slot=SLOT,logger=SINK,symbol=SYMBOL[SLOT]):
    owner,at,d,literal=item;sink=p+12;clean=sink+5
    spine=[(at,'LEA',lea(d)),(p,'CALL',indirect(p,slot)),(p+6,'PUSH',push(EAX)),(p+7,'PUSH',push(const(literal))),(sink,'CALL',call(sink,logger))]
    end=p+17
    for j,(q,m,ops) in enumerate(spine):
        graph(ir,rows,q,owner,m,ops)
        need(q+rows[q].size==(spine[j+1][0] if j+1<len(spine) else end),'gapped/overlapping caller window')
    need(displacement(image.at(at,p-at,'.text'))==d,'receiver LEA')
    need(image.at(p,8,'.text')==b'\xff\x15'+struct.pack('<I',slot)+b'\x50\x68' and
         image.at(p+8,4,'.text')==struct.pack('<I',literal) and image.at(sink,1,'.text')==b'\xe8' and
         rel(sink,image.at(sink,5,'.text'))==logger,'receiver/spill/literal/RET call bytes')
    need(rows[sink].kind=='call' and rows[sink].target==logger and rows[p].kind=='stop' and rows[p].reason=='import:'+symbol,'dispatch mismatch')
    for q,_,_ in spine:
        if q!=p and q!=sink:need(rows[q].kind=='native',f'not native {q:#x}')
    delayed=False
    if image.at(clean,3)==bytes.fromhex('83c408'):pass
    elif p==0x404382:
        need(image.at(clean,8)==bytes.fromhex('8b4f0c8b118b5210'),'delayed cleanup loads')
        for q,base,disp,dst in [(clean,EDI,12,ECX),(clean+3,ECX,0,EDX),(clean+5,EDX,16,EDX)]:
            ops=([op('INT_ADD',tmp(0),base,const(disp)),op('LOAD',tmp(1),SPACE,tmp(0)),op('COPY',dst,tmp(1))] if disp else [op('LOAD',tmp(0),SPACE,base),op('COPY',dst,tmp(0))]);graph(ir,rows,q,owner,'MOV',ops)
        delayed=True;clean+=8
    else:return None,False,[],None
    need(image.at(clean,3)==bytes.fromhex('83c408') and rows[clean].kind=='native','cleanup != ADD ESP,8');graph(ir,rows,clean,owner,'ADD',add_sp(8))
    q=p+6;sequence=[]
    while q<=clean:
        sequence.append((q,ir[q][3]));q+=rows[q].size
    need(q==clean+3,'cleanup end');no_stale(sequence,p+6)
    fmt=image.cstr(literal,'.rdata');need(fmt.count(b'%s')==1 and fmt.count(b'%')==1,'not one literal string placeholder')
    bad=ingress(targets,at+1,clean+3)
    return clean,delayed,bad,fmt


def matrix_baseline(args,image,files):
    # Do not accept an arbitrary catalog with a caller-supplied SHA. Bind it to
    # the designated W32 publication AND the independently projected fixed ledgers.
    canonical=args.root/W32/'generated'
    locked(args.root/W32/'INDEX.json',MATRIX_INDEX)
    locked(canonical/'generated.json',args.baseline_catalog_sha)
    need(files['sites.tsv']==MATRIX_SITES and files['services.tsv']==MATRIX_SERVICES,'not the W32 eight-site projection')
    prior=seal(args.root/W31/'generated',(SITES,CAT))
    for name in ('program.cpp','gaps.tsv'):
        need(files[name]==prior[name],'matrix predecessor dispatch or gap drift')
    roles={0x696cfa:(0x8a49c0,'matrix_translation','D3DXMatrixTranslation'),
           0x696d18:(0x8a49ac,'matrix_scaling','D3DXMatrixScaling'),
           0x696d0c:(0x8a49b4,'matrix_transpose','D3DXMatrixTranspose')}
    for row in table(locked(args.root/W32/'approved.tsv',MATRIX_APPROVAL)):
        p,t=int(row['pc'],16),int(row['target'],16);slot,service,sym=roles[t]
        x=image.at(p,5,'.text')
        need(x[0]==0xe8 and rel(p,x)==t and int(row['resume'],16)==p+5 and
             image.at(t,6,'.text')==b'\xff\x25'+struct.pack('<I',slot) and
             int(row['slot'],16)==slot and row['service']==service and
             image.imports[slot]=='d3dx9_36.dll!'+sym,'matrix predecessor transfer')


# Independent role receipts. Hex spans tie all intervening effects, including pushes,
# allocation cookies, conditional selection and exact non-observing consumer.
SPANS={
 0x581df0:'6aff689072850064a1000000005083ec78a18841a10033c48944247453555657a18841a10033c4508d84248c00000064a300000000',
 0x582024:'8b8c248c00000064890d00000000595f5e5d5b8b4c247433cce84c2b110081c484000000c20c00',
 0x5860a0:'6aff683b79850064a1000000005081ecec000000a18841a10033c4898424e800000053555657a18841a10033c4508d84240001000064a300000000',
 0x5864af:'8b8c240001000064890d00000000595f5e5d5b8b8c24e800000033cce8bee6100081c4f8000000c20c00',
 0x581f52:'8d44246c508d4c245468ace98b0051ff1570448a0083c40c85dbc684249400000008740f',
 0x581f85:'8d4c2450ff1554438a0050685c6d8a00e8e6ecf9ff83c4088d4c2450c684249400000005ff1538438a00',
 0x586195:'6868ec8b008d8c24e4000000ff1534438a0085edc6842408010000020f8451010000',
 0x586308:'8d8c24e0000000ff1554438a00506838ec8b00e860a9f9ff83c4088d8c24e0000000c684240801000000ff1538438a00',
 0x5863d1:'6a00508d442424508d4c2444518bcec68424180100000ce8538de8ff508d9424c80000006814ec8b0052c68424140100000dff1570448a0083c40c8d4c2438c68424080100000fff1538438a008d4c2454c684240801000010ff1538438a008d4c241cc684240801000011ff1538438a0085ed741c',
 0x586462:'8d8c24c4000000ff1554438a00506838ec8b00e806a8f9ff83c4088d8c24c4000000e9a1feffff',
 0x40f140:'6aff6832d1820064a10000000050515556a18841a10033c4508d44241064a300000000',
 0x40f182:'8b6c2420', 0x40f1dc:'8bc58b4c241064890d00000000595e5d83c410c21000',
 0x40433d:'68386c8a008d4c2474518d94249400000052ff15d4438a0083c40c8b4f0c8b018b4004558d94249000000052c68424d800000005ffd085c00f84740200008d8c248c000000ff1554438a005068286c8a00e8edc811008b4f0c8b118b521083c408',
 0x40439e:'8d84248c000000508d44241850ffd2',
 0x4040f7:'8b542418528d4c2444ff1554438a005068086b8a00e86fcb110083c40c',
 0x7c1550:'6aff68491d880064a100000000505156a18841a10033c4508d44240c64a300000000',
 0x7c15ee:'c21c00',0x62adfb:'8d4c2434e8ac720000',0x6320d2:'8bf1ff15b0438a00',
}
# protected source/caller ranges; edges into shared destructor tails are not getter entries.
CORRIDORS=((0x581f52,0x581f76),(0x581f85,0x581faf),(0x586195,0x5861b7),(0x586308,0x586338),(0x5863d1,0x586446),(0x586462,0x586489))
ARRIVALS={(0x581f74,0x581f85),(0x581f83,0x581f9d),(0x5861b1,0x586308),(0x586306,0x586323),(0x586444,0x586462),(0x58645d,0x58632a),(0x586484,0x58632a)}
# pc: (producer, typed slot, literal operand, matched dtor PC, numeric caller ESP displacement)
ROLES={0x581f89:(0x581f61,0x8a4470,0x8be9ac,0x581fa9,0x50),0x58630f:(0x5861a1,0x8a4334,0x8bec68,0x586332,0xe0),0x586469:(0x586403,0x8a4470,0x8bec14,0x586332,0xc4)}


def producer_roles(ir,rows,p,owner,d,prod,prefix,dt):
    # Bind caller-side hidden destination, literal and source to actual push order.
    if p==0x581f89:
        checks=[(0x581f52,'LEA',lea(0x6c,EAX)),(0x581f56,'PUSH',push(EAX)),
                (0x581f57,'LEA',lea(d+4)),(0x581f5b,'PUSH',push(const(prefix))),
                (0x581f60,'PUSH',push(ECX)),(prod+6,'ADD',add_sp(12)),(0x581f9d,'LEA',lea(d))]
    elif p==0x58630f:
        checks=[(0x586195,'PUSH',push(const(prefix))),(0x58619a,'LEA',lea(d+4)),(0x586323,'LEA',lea(d))]
    elif p==0x586469:
        checks=[(0x5863d9,'LEA',lea(0x38+12)),(0x5863dd,'PUSH',push(ECX)),(0x5863ed,'PUSH',push(EAX)),
                (0x5863ee,'LEA',lea(d+4,EDX)),(0x5863f5,'PUSH',push(const(prefix))),(0x5863fa,'PUSH',push(EDX)),
                (prod+6,'ADD',add_sp(12)),(0x58647d,'LEA',lea(d)),(0x586484,'JMP',[op('BRANCH',None,ram(0x58632a))])]
        for q,other,drop in [(0x58640c,0x38,0x586418),(0x58641e,0x54,0x58642a),(0x586430,0x1c,0x58643c)]:
            need(disjoint(d,28,other,28) and rows[drop].reason=='import:'+SYMBOL[0x8a4338],'destructor alias/identity')
            checks.extend([(q,'LEA',lea(other)),(drop,'CALL',indirect(drop,0x8a4338))])
        helper=0x40f140;ebp=reg(20)
        graph(ir,rows,0x40f182,helper,'MOV',[op('INT_ADD',tmp(0),const(32),ESP),op('LOAD',tmp(1),SPACE,tmp(0)),op('COPY',ebp,tmp(1))])
        graph(ir,rows,0x40f1dc,helper,'MOV',[op('COPY',EAX,ebp)])
        for q in ir:
            if 0x40f182<q<0x40f1dc:
                need(all(not dst or dst[0]!='register' or disjoint(dst[1],dst[2],20,4) for _,dst,_ in ir[q][3]),'hidden-result base overwritten')
    else:raise ValueError('unknown producer')
    for q,m,ops in checks:graph(ir,rows,q,owner,m,ops)
    # Do not use the spent EAX or undefined volatile inputs through the dtor barrier.
    sequence=[];seen=set();q=p+6
    while q!=dt:
        r=rows[q];need(r.owner==owner and q not in seen,'consumer loop or escape');seen.add(q)
        need(r.kind=='native' or (q==p+12 and r.kind=='call' and r.target==SINK) or (p==0x586469 and q==0x586484),'unreviewed post-call effect')
        sequence.append((q,ir[q][3]));q=r.target if r.mn=='JMP' else q+r.size
    no_stale(sequence,p+6)


def contract(raw, pool):
    need(raw.startswith(HEADER) and raw.endswith(b'\n') and b'\r' not in raw,'approval schema/line endings')
    selected=[]
    for row in raw[len(HEADER):].splitlines():
        cells=row.decode('ascii').split('\t');need(len(cells)==9,'approval columns')
        pc=int(cells[0],16);need(pc in pool and row==pool[pc], 'unproved or noncanonical row');selected.append(pc)
    need(selected==sorted(set(selected)),'order/duplicate');return selected


def approve(raw,structural):
    selected=contract(raw,structural)
    need(not selected,'no independently certified inline lifetime: conditional proposals cannot authorize any grant')
    return selected


def seal(folder,pins=None):
    raw=(folder/'generated.json').read_bytes(); cat=json.loads(raw,object_pairs_hook=unique)
    need(all(cat['inputs'].get(k)==v for k,v in [('client',IMAGE),('functions',MAP),('listing',IR)]),'catalog inputs')
    files=cat['files'];need(pins is None or (files['sites.tsv'],digest(raw))==pins,'baseline catalog/sites pins')
    return files


def same_post(baseline,post,fields):
    before=seal(baseline); after=seal(post)
    for name in fields:
        need(before[name]==after[name],'unapproved post delta: '+name)
        locked(post/name,after[name])


def body_bounds(raw):
    out={}
    for r in table(raw):
        o=int(r['entry_va'],16);out[o]=[tuple(int(x,16) for x in s.split('-')) for s in r['inclusive_ranges'].split(';')]
    return out


def check_arrivals(targets):
    observed={edge for a,z in CORRIDORS for edge in ingress(targets,a,z)}
    need(observed==ARRIVALS,'unexpected producer/consumer ingress')


def case_bodies(raw, pcs):
    cases={}; previous=None; start=0
    for m in re.finditer(rb'^(?:case (0x[0-9a-f]+):|default:)',raw,re.M):
        if previous in pcs:cases[previous]=raw[start:m.start()]
        previous=int(m[1],16) if m[1] is not None else None
        need(previous not in cases,'duplicate selected case');start=m.start()
    need(cases.keys()==pcs,'missing selected case or default');return cases


def unchanged_cases(before,after,pcs):
    need(case_bodies(before,pcs)==case_bodies(after,pcs),'caller case body drift')


def scoped_code(original,generated,base_files,new_files,pcs):
    by_band=defaultdict(set)
    for p in pcs:by_band[p&~65535].add(p)
    for band,group in by_band.items():
        name=f'bands/{band:08x}.cpp'; current=locked(generated/name,new_files[name])
        if base_files[name]!=new_files[name]:
            unchanged_cases(locked(original/name,base_files[name]),current,group)


def call_edges(raw):
    m=re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n(.*?)\}\};',raw,re.S)
    need(m is not None,'missing return edges');edges=set()
    for line in io.BytesIO(m[2]):
        e=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},\n',line)
        need(e is not None,'edge encoding');edges.add(tuple(int(a,16) for a in e.groups()))
    need(len(edges)==int(m[1]),'edge count');return edges


def run(args):
    root=args.root;locked(root/W31/'INDEX.json',INDEX)
    image=Image(locked(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE))
    need(all(image.imports.get(k)==v for k,v in SYMBOL.items()),'IAT import identity')
    need(image.sections['.rdata'][3]&0xe0000000==0x40000000,'literal section permissions')
    bounds=body_bounds(locked(root/W22/'functions.tsv',MAP));need(len(bounds)==34243 and bounds[SINK]==[(SINK,SINK)],'owner set/RET extent')
    pins=(args.baseline_sha,args.baseline_catalog_sha);files=seal(args.baseline,pins)
    if pins!=(SITES,CAT):
        need(pins==(MATRIX_SITES,MATRIX_CATALOG),'not W31 or published W32');matrix_baseline(args,image,files)
    raw=locked(args.baseline/'sites.tsv',files['sites.tsv']);sv=locked(args.baseline/'services.tsv',files['services.tsv']);need(b'narrow_view' not in sv,'preexisting narrow view')
    pool,unsited=scan(image,raw);owners={o for o,_,_,_ in pool.values()}|{SINK,0x40f140,0x6320b0}
    spans=[(a,p+30) for p,(_,a,_,_) in pool.items()]+list(CORRIDORS)
    rows,targets=selected_graph(raw,owners,spans)
    want={SINK}|{p for p in rows if any(a<=p<z for a,z in spans)}|{q for v in ROLES.values() for q in (v[0],v[3])}
    want.update(q for q in rows if 0x40f182<=q<=0x40f1dc)
    ir=load_ir(root,want);graph(ir,rows,SINK,SINK,'RET',ret());need(image.at(SINK,1)==b'\xc3' and rows[SINK].kind=='ret','effectful sink')
    for a,h in SPANS.items():
        x=bytes.fromhex(h);need(image.at(a,len(x),'.text')==x,f'role bytes {a:#x}')
        end=a+len(x);o=rows[a].owner;need(any(lo<=a<end<=hi+1 for lo,hi in bounds[o]),'scope span')
        while a<end:
            need(rows[a].owner==o,'mixed owner');a+=rows[a].size
        need(a==end,'cut instruction')
    check_arrivals(targets);edges=call_edges(locked(args.baseline/'program.cpp',files['program.cpp']))
    for src,to,resume in edges:
        for lo,hi in CORRIDORS:
            need(not lo<=to<hi and (not lo<=resume<hi or (lo<=src<hi and resume==src+rows[src].size)), 'foreign call/return arrival')
    frame_addresses={q for pc,(_,lea_pc,_,_) in pool.items() if image.at(pc+17,3)==bytes.fromhex('83c408') or pc==0x404382
                     for q in range(lea_pc,pc+(28 if pc==0x404382 else 20))}
    data_refs=aligned_data_refs(image,frame_addresses|{q for a,z in CORRIDORS for q in range(a,z)})
    need(data_refs=={(0x998838,0x47d7e3)},'unexpected aligned image pointer into reviewed windows')
    held=Counter(); records=[];structural={}; cuts={o:reachable(rows,o) for o in owners}; eligible_syntax=set()
    for pc,(o,a,d,lit) in sorted(pool.items()):
        clean,late,bad,_=shape(image,ir,rows,pc,pool[pc],targets);cause='cleanup-not-exact-eight'
        if clean is not None:
            eligible_syntax.add(pc)
            if bad:cause='alternate-entry-inside-consumer'
            elif any(a<=to<clean+3 for _,to in data_refs):cause='aligned-image-word-targets-sink-not-an-admitted-edge'
            elif pc==0x404382:cause='receiver-passed-to-unresolved-indirect-prior-call'
            elif pc==0x7c15b8:cause='caller-owned-by-value-above-entry-SP'
            elif pc in ROLES:
                prod,slot,prefix,dt,disp=ROLES[pc];local_hi={0x581df0:0x88,0x5860a0:0xfc}[o]
                need(d==disp and local_extent(d,local_hi) and (pc+12,SINK,pc+17) in edges,'local envelope/return edge')
                producer_roles(ir,rows,pc,o,d,prod,prefix,dt)
                for q,s in [(prod,slot),(dt,0x8a4338)]:
                    need(rows[q].kind=='stop' and rows[q].reason=='import:'+SYMBOL[s], 'producer/dtor not denied');graph(ir,rows,q,o,'CALL',indirect(q,s))
                need(len(image.cstr(prefix,'.rdata'))>15 and pc not in cuts[o][0],'short prefix or entry-cut drift')
                if pc==0x581f89:need(disjoint(d,28,0x6c,28),'operand alias')
                structural[pc]='\t'.join([hex(pc),hex(o),hex(pc+6),hex(SLOT),'narrow_view',hex(a),hex(d),hex(pc+12),hex(clean)]).encode()
                cause='conditional-roles-only:denied-producer;literal-over-15'
            elif pc in {0x62afa0,0x62af2c}:cause='mandatory-nested-default-ctor'
            else:cause='no-certified-live-typed-producer-path'
        held[cause]+=1; records.append([hex(pc),hex(o),hex(a),hex(d),hex(lit),hex(pc+12),hex(clean) if clean else '-',','.join(f'{s:#x}>{t:#x}' for s,t in bad) or '-',str(pc in cuts[o][0]).lower(),cause])
    need(len(eligible_syntax)==32 and structural.keys()==ROLES.keys(),'structural proof set')
    need(all(rows[q].kind=='stop' and rows[q].reason=='not-near-direct-call' for q in (0x404371,0x4043ab)),'escaped receiver call')
    need(rows[0x6320d4].kind=='stop' and rows[0x6320d4].reason.startswith('import:MSVCP80.dll!??0'+STRING) and reachable(rows,0x6320b0)[1]==[0x6320d4],'nested ctor cut')
    need(not ({0x62af2c,0x62afa0}&reachable(rows,0x62ad30,{0x62adff})[0]),'nested ctor bypass')
    need({p for p in eligible_syntax if p in cuts[pool[p][0]][0]}=={0x62af2c,0x62afa0,0x7c15b8},'unexpected entry path')
    approved=approve(locked(args.approved,args.approved_sha),structural)
    # Verify the emitted cases as inert text, including actual upstream refusals;
    # no case is run. A forged site row does not stand in for the code body.
    scoped=want|{q for a,x in SPANS.items() for q in range(a,a+len(bytes.fromhex(x))) if q in rows}
    if pins[0]==MATRIX_SITES:
        prior=root/W31/'generated';scoped_code(prior,args.baseline,seal(prior,(SITES,CAT)),files,scoped)
    if args.post:
        same_post(args.baseline,args.post,('sites.tsv','services.tsv','functions.tsv','gaps.tsv','program.cpp'))
        scoped_code(args.baseline,args.post,files,seal(args.post),scoped)
    if args.proposals:sys.stdout.buffer.write(HEADER+b''.join(row+b'\n' for row in structural.values()))
    elif args.windows:
        sys.stdout.buffer.write(('pc\towner\tlea\tdelta\tliteral\tsink\tcleanup\tinterior_edges\tentry_to_getter_optimistic\thold\n'+''.join('\t'.join(r)+'\n' for r in records)).encode())
    else:
        print(json.dumps({'baseline_sites':pins[0],'baseline_catalog':pins[1],'approved_sha':args.approved_sha,'mode':'post' if args.post else 'pre','pe_byte_hits':809,'unsited':list(map(hex,unsited)),'indexed_direct':801,'ecx_esp':144,'consumer_pool':60,'immediate_add8':31,'delayed_add8':['0x404382'],'holds':dict(held),'conditional_role_proposals':list(map(hex,structural)),'grants':approved,'owner_entry_stop_frontier':{hex(o):[hex(q) for q in cuts[o][1]] for o in sorted({pool[p][0] for p in eligible_syntax})}},sort_keys=True))


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--root',type=Path,default=Path('.'))
    for k in ('baseline','approved'):
        ap.add_argument('--'+k,type=Path,required=True);ap.add_argument('--'+k+'-sha',required=True)
    ap.add_argument('--baseline-catalog-sha',required=True);ap.add_argument('--post',type=Path)
    group=ap.add_mutually_exclusive_group();group.add_argument('--windows',action='store_true');group.add_argument('--proposals',action='store_true')
    try:run(ap.parse_args())
    except (OSError,ValueError,KeyError,IndexError,TypeError,struct.error) as e:sys.exit('narrow caller proof refused: '+str(e))

if __name__=='__main__':main()
