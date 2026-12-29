"""Independent W34 evidence checker. Treats all listing operations as literal records, never instructions to run."""
import argparse
import ast
from bisect import bisect_left, bisect_right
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


W22 = Path('runs/sho-script-owners-913311e/export')
W2 = Path('runs/sho-wave2-913311e/output/CoverageMap/data')
MATCHER_SHA = '5fa593b6bdd2aee4bd0c0151d0da12c0f858750f8323894af7bee7bc545001f4'
SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
IMG = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUN = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W2PINS = {'eh_stubs.tsv': '1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8',
          'funclets.tsv': '9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6',
          'seeds.tsv': '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17',
          'intervals.tsv': '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9'}
HDR = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
SITE_HDR = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
GAP_HDR = 'start\tend_exclusive\tbytes\tsha256'


def require(v, message):
    if not v:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pin(path, expected):
    data = path.read_bytes()
    require(sha(data) == expected, 'SHA-256: ' + str(path))
    return data


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii'), newline=''), delimiter='\t')


def num(s):
    return int(s, 16) if s else 0


class Original:
    def __init__(self, data):
        self.data = data
        h = struct.unpack_from('<I', data, 60)[0]
        require(data[:2] == b'MZ' and data[h:h+4] == b'PE\0\0' and
                struct.unpack_from('<H',data,h+4)[0] == 0x14c, 'PE/i386')
        opt = h + 24
        require(struct.unpack_from('<H',data,opt)[0] == 0x10b, 'PE32')
        base = struct.unpack_from('<I',data,opt+28)[0]
        count = struct.unpack_from('<H',data,h+6)[0]
        s = opt + struct.unpack_from('<H',data,h+20)[0]
        self.sections = []
        self.base = base
        config_rva,config_size=struct.unpack_from('<II',data,opt+96+8*10)
        self.config=(base+config_rva,config_size)
        text = []
        for i in range(count):
            name, vs, rva, rs, loc = struct.unpack_from('<8s4I',data,s+i*40)
            size = min(vs,rs)
            require(loc+rs <= len(data), 'truncated original section')
            seg = (base+rva, base+rva+size, loc)
            self.sections.append(seg)
            if name == b'.text\0\0\0':
                attr = struct.unpack_from('<I',data,s+i*40+36)[0]
                require(attr == 0x60000020 and 0 < vs <= rs, 'text not file-backed readonly code')
                text.append(seg)
        require(len(text) == 1, 'ambiguous .text')
        self.low,self.high,self.offset = text[0]

    def text(self, va, size):
        require(size >= 0 and self.low <= va <= self.high-size, 'outside initialized original .text')
        i = self.offset+va-self.low
        return self.data[i:i+size]

    def dwords(self, va, n):
        for a,b,i in self.sections:
            if 0<=n and a<=va<=b-4*n:
                return struct.unpack_from('<'+str(n)+'I', self.data, i+va-a)
        raise ValueError('metadata outside file-backed sections')

    def safe_seh(self):
        config,size=self.config
        # The sealed PE's directory advertises 64, but its initialized, file-backed structure says 72.
        require((size,self.dwords(config,1)[0])==(64,72),'sealed load config layout')
        table,count=self.dwords(config+64,2)
        require(0<count<=2**16,'SafeSEH count')
        return {self.base+rva for rva in self.dwords(table,count)}

    def absolute_words(self, wanted):
        # All alignments. These are *possible* ingress witnesses, not decoded code or pointers.
        hits = defaultdict(list)
        if not wanted:
            return hits
        high = sorted({x.to_bytes(4,'little')[2:] for x in wanted})
        pat = re.compile(b'(?=(..(?:'+b'|'.join(map(re.escape,high))+b')))',re.S)
        for a,b,i in self.sections:
            for m in pat.finditer(self.data,i,i+b-a):
                v = int.from_bytes(m[1],'little')
                if v in wanted:
                    hits[v].append(a+m.start()-i)
        return hits


@dataclass(frozen=True)
class Site:
    pc: int
    size: int
    ops: int
    owner: int
    mnemonic: str
    kind: str
    target: int = 0
    reason: str = ''

    @classmethod
    def read(cls, raw):
        v,n,ops,o,m,k,t,r = raw.removesuffix(b'\n').decode('ascii').split('\t')
        return cls(num(v),int(n),int(ops),num(o),m,k,num(t),r)


@dataclass(frozen=True)
class Candidate:
    pc: int
    owner: int
    cmp: int
    ja: int
    default: int
    reg: int
    table: int
    count: int

    def row(self, dest):
        require(len(dest) == self.count, 'table extent differs from n+1')
        fields = (self.pc,self.owner,self.cmp,self.ja,self.default,self.reg,self.table)
        return ('\t'.join((*map(hex,fields),','.join(map(hex,dest))))+'\n').encode('ascii')


class Held(ValueError):
    pass


def guard(v, reason):
    if not v:
        raise Held(reason)


def trio(c,j,t,raw_cmp,raw_ja,raw_jmp):
    guard((c.mnemonic,j.mnemonic,t.mnemonic)==('CMP','JA','JMP'),'not-adjacent-CMP-JA')
    guard((c.size,c.ops,c.kind,c.target,c.reason)==(3,10,'native',0,'') and
          (j.ops,j.kind,j.reason)==(3,'branch','') and
          (t.size,t.ops,t.kind,t.target,t.reason)==(7,4,'stop',0,'indirect-or-local-branch'),'ledger-shape')
    guard(c.owner==j.owner==t.owner and c.pc+c.size==j.pc and j.pc+j.size==t.pc,'owner-or-contiguity')
    guard(len(raw_jmp)==7 and raw_jmp[:2]==b'\xff\x24' and raw_jmp[2] in (0x85,0x8d,0x95,0x9d,0xad,0xb5,0xbd),'jmp-encoding')
    r=(raw_jmp[2] >> 3) & 7
    guard(len(raw_cmp)==3 and raw_cmp[:2]==bytes((0x83,0xf8+r)),'cmp-selector-or-encoding')
    n=int.from_bytes(raw_cmp[2:],'little',signed=True)
    guard(1<=n<=127,'signed-limit')
    if len(raw_ja)==2 and raw_ja[:1]==b'\x77':
        displacement=raw_ja[1:]
    elif len(raw_ja)==6 and raw_ja[:2]==b'\x0f\x87':
        displacement=raw_ja[2:]
    else:
        raise Held('ja-encoding')
    default=t.pc+int.from_bytes(displacement,'little',signed=True)
    guard(len(raw_ja)==j.size and 0<=default<=0xffffffff and default==j.target,'default-or-signed-displacement')
    return Candidate(t.pc,t.owner,c.pc,j.pc,default,4*r,int.from_bytes(raw_jmp[3:],'little'),n+1)


def graph(c):
    # The literal operands include all overwritten flags, all def-use links and all varnode widths.
    # No PC, flag, register, memory or instruction semantics are evaluated.
    def u(a,n=4): return ['unique',a,n]
    def r(a,n=4): return ['register',a,n]
    def k(a,n=4): return ['const',a,n]
    def op(name,out,*args): return [name,out,list(args)]
    x,sub,low,par,bit=u(400128),u(400640),u(301056),u(301312,1),u(301568,1)
    imm=k(c.count-1)
    cmp=[op('COPY',x,r(c.reg)),op('INT_LESS',r(512,1),x,imm),op('INT_SBORROW',r(523,1),x,imm),
         op('INT_SUB',sub,x,imm),op('INT_SLESS',r(519,1),sub,k(0)),op('INT_EQUAL',r(518,1),sub,k(0)),
         op('INT_AND',low,sub,k(255)),op('POPCOUNT',par,low),op('INT_AND',bit,par,k(1,1)),op('INT_EQUAL',r(514,1),bit,k(0,1))]
    union,pred=u(98048,1),u(98560,1)
    ja=[op('BOOL_OR',union,r(512,1),r(518,1)),op('BOOL_NEGATE',pred,union),op('CBRANCH',None,['ram',c.default,4],pred)]
    mul,add,word=u(27904),u(28416),u(94720)
    jmp=[op('INT_MULT',mul,r(c.reg),k(4)),op('INT_ADD',add,k(c.table),mul),
         op('LOAD',word,['space','ram',0],add),op('BRANCHIND',None,word)]
    return ([c.cmp,3,'CMP',cmp],[c.ja,c.pc-c.ja,'JA',ja],[c.pc,7,'JMP',jmp])


def encode(obj):
    return json.dumps(obj,separators=(',',':'),ensure_ascii=True).encode('ascii')


def check_graph(c, actual):
    for row,widths in zip(graph(c),(b'',b'',b'\x04')):
        pc=row[0]
        guard(pc in actual,'missing-listed-guard')
        raw,w,offset=actual[pc]
        guard(raw==encode(row),'typed-'+row[2])
        guard(w==widths,'selector-width-'+row[2])


def listed(root, wanted, hashes=None):
    base=root/W22/'indexed'
    packed=pin(base/'sho.text.jsonl.gz',LIST)
    widths=pin(base/'sho.text.jsonl.gz.widths',WIDTHS)
    members=rows(pin(base/'sho.text.jsonl.gz.tsv',BANDS))
    pcs=sorted(wanted); found={}; packed_pos=width_pos=0
    for member in members:
        band=num(member['band_va']); i=int(member['file_offset']); n=int(member['compressed_bytes'])
        w=int(member['widths_offset']); m=int(member['widths_bytes'])
        require(i==packed_pos and w==width_pos,'noncontiguous band index')
        packed_pos+=n; width_pos+=m
        subset=pcs[bisect_left(pcs,band):bisect_left(pcs,band+65536)]
        if not subset:
            continue
        member=memoryview(packed)[i:i+n]
        if hashes is not None: hashes[band]=sha(member)
        found.update(select_band(gzip.decompress(member),subset,widths,w,m))
    require((packed_pos,width_pos)==(len(packed),len(widths)),'trailing listing or selector bytes')
    return found


def select_band(data,subset,widths,w,m):
    require(0<=w<=len(widths)-m,'width member outside sidecar')
    cursor=used=0; found={}
    for pc in subset:
        tag=b'['+str(pc).encode()+b','
        z=0 if not cursor and data.startswith(tag) else data.find(b'\n'+tag,max(0,cursor-1))+1
        if z==0 and (cursor or not data.startswith(tag)):
            continue
        e=data.index(b'\n',z); raw=data[z:e]
        used+=data.count(b'["space",',cursor,z); ns=raw.count(b'["space",'); off=w+used
        found[pc]=(raw,widths[off:off+ns],off); used+=ns; cursor=e+1
    require(used+data.count(b'["space",',cursor)==m,'selector count vs sealed band')
    return found


class Ownership:
    def __init__(self, raw):
        items=[]; self.thunk=set(); self.entries=set()
        for row in rows(raw):
            owner=num(row['entry_va']); self.entries.add(owner)
            if row['thunk']=='1': self.thunk.add(owner)
            for span in row['inclusive_ranges'].split(';'):
                a,b=map(num,span.split('-')); items.append((a,b+1,owner))
        items.sort(); self.starts=[a for a,b,o in items]; self.items=items
        require(all(items[i-1][1]<=items[i][0] for i in range(1,len(items))),'overlapping exported bodies')

    def at(self,pc,n=1):
        i=bisect_right(self.starts,pc)-1
        if i>=0 and n>0 and pc+n<=self.items[i][1]:
            return self.items[i][2]
        return 0

    def touches(self,a,b):
        i=bisect_left(self.starts,b)-1
        return i>=0 and self.items[i][1]>a


class Gaps:
    def __init__(self, raw, material, image):
        require(raw.startswith((GAP_HDR+'\n').encode()),'gap header')
        self.items=[]; self.starts=[]; j=0
        for row in rows(raw):
            a=num(row['start']); b=num(row['end_exclusive']); n=int(row['bytes'])
            require(b-a==n>0 and (not self.items or self.items[-1][1]<a),'gap extent')
            data=image.text(a,n)
            require(sha(data)==row['sha256'] and data==material[j:j+n],'unlisted material vs original file')
            j+=n; self.starts.append(a); self.items.append((a,b))
        require(j==len(material),'trailing unlisted material')

    def contains(self,a,b):
        i=bisect_right(self.starts,a)-1
        return i>=0 and a<b<=self.items[i][1]


def table(c,image,gaps,owners):
    a=c.table; n=c.count*4; b=a+n
    guard(2<=c.count<=128 and a%4==0 and image.low<=a<b<=image.high and b<=2**32,'aligned-text-extent')
    guard(gaps.contains(a,b) and not owners.touches(a,b),'not-entirely-unlisted-unowned')
    return struct.unpack('<'+str(c.count)+'I',image.text(a,n))


def destinations(c,targets,lookup,owners,actual,guards,protected):
    guard(0<c.owner and c.owner not in owners.thunk,'destination-owner')
    for pc in (c.default,*targets):
        guard(pc in lookup and pc in actual,'destination-not-site')
        site=lookup[pc]
        guard(site.owner==c.owner==owners.at(pc,site.size),'destination-owner')
        # A protected endpoint or another indirect guard cannot be minted as a transfer.
        guard(pc!=c.owner and pc not in guards and not any(a in protected for a in range(pc,pc+site.size)),'protected-destination')
        row=json.loads(actual[pc][0]); guard([pc,site.size,site.mnemonic]==row[:3] and site.ops==len(row[3]),'destination-listing-ledger')


def protection(root,owners,sites,image,program):
    classes=defaultdict(set)
    def add(pc,role):
        if pc: classes[pc].add(role)
    for pc in (0x4012b0,0x694ec8,0x6958aa,0x694da1,0x694c8c): add(pc,'callback-or-registration')
    for pc in image.safe_seh(): add(pc,'SafeSEH')
    # Published typed-frame edges point to listed open sites. Unlisted bytes are never searched for instructions.
    scopes=set(); frames=re.findall(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),FrameAction::(open|close),[0-9]+,(0x[0-9a-f]+),(0x[0-9a-f]+)\},$',program,re.M)
    require(len(frames)==16,'W32 typed frame census')
    operands=listed(root,{num(at)-5 for at,_,_,action,_,_ in frames if action==b'open'})
    for at,target,resume,action,other,partner in frames:
        pc=num(at)
        for field in (at,target,resume,other,partner): add(num(field),'typed-frame')
        if action==b'open':
            raw=image.text(pc-5,5); row=json.loads(operands[pc-5][0]); addr=int.from_bytes(raw[1:],'little')
            require(row[:3]==[pc-5,5,'PUSH'] and raw[0]==0x68 and
                    any(['const',addr,4] in op[2] for op in row[3]),'listed scope table metadata operand')
            scopes.add(addr)
    require(len(scopes)==8,'W32 typed frame scope count')
    # W22 independent inline-scope evidence, not an extra frame edge or entry grant.
    for pc in (0x6e8855,0x6e885b): add(pc,'inline-scope')
    for scope in scopes:
        for idx in range(256):
            level,filt,handler=image.dwords(scope+16+12*idx,3)
            if not ((level==0xfffffffe or level<idx) and image.low<=handler<image.high and (not filt or image.low<=filt<image.high)):
                require(idx,'empty scope table'); break
            add(filt,'scope-filter'); add(handler,'scope-handler')
        else: raise ValueError('scope table lacks end')
    for row in rows(pin(root/'tools/offline/checkpoints.tsv',POLICY)):
        if row['image']=='sho':
            for t in [row['primary_va'],*row['additional_evidence_vas'].split()]:
                if t!='-': add(num(t),'checkpoint-or-evidence')
    w2={k:pin(root/W2/k,d) for k,d in W2PINS.items()}
    for row in rows(w2['seeds.tsv']):
        add(num(row['va']),'seed:'+row['sources']); add(num(row['redirect']),'seed-redirect')
    for row in rows(w2['funclets.tsv']): add(num(row['va']),'handler:'+row['kind'])
    for row in rows(w2['eh_stubs.tsv']):
        add(num(row['stub']),'EH-stub')
        for p in re.findall(r'0x[0-9a-f]+',row['parent_entries']): add(num(p),'EH-parent')
    for row in rows(w2['intervals.tsv']):
        if row['label'] in ('w0_catch','w0_unwind','eh_stub','cont_unwind','w0_thunk'):
            add(num(row['lo']),row['label'])
    for row in sites:
        if row.kind in ('bind','invoke','initializer','data') or row.reason.startswith('offline:'):
            add(row.pc,'privileged-site'); add(row.target,'privileged-target')
    badowners=defaultdict(set)
    for pc,roles in classes.items():
        owner=owners.at(pc)
        if owner: badowners[owner].update(roles)
    return classes,badowners,w2['intervals.tsv']


def active_cases(program,base,files,lookup):
    # Input symbols come from the active immutable dispatcher, never from nearest text labels.
    body=program.split(b'static constinit const Block blocks[] = {\n',1)[1].split(b'};\nstatic constinit const std::array<CallEdge,',1)[0]
    block=re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},')
    spans=[]; starts=[]
    for line in body.splitlines():
        m=block.fullmatch(line); require(m,'W32 dispatch record'); a,b,owner=map(num,m.groups()[:3]); name=m[4]
        prefix='orphan' if not owner else 'fn' if owner==a else 'part'
        require(name==f'{prefix}_{a:08x}'.encode() and a<b and (not spans or spans[-1][1]<=a),'W32 dispatch symbol/order')
        starts.append(a); spans.append((a,b,owner,name))
    by_band=defaultdict(lambda:defaultdict(list)); matched={}
    for pc,row in lookup.items():
        i=bisect_right(starts,pc)-1; require(i>=0,'W32 dispatch before first block')
        a,b,owner,name=spans[i]; require(row.owner==owner and pc+row.size<=b,'W32 active dispatch owner or boundary')
        by_band[f'bands/{a & ~65535:08x}.cpp'][name].append(row)
    for path,names in by_band.items():
        band=pin(base/path,files[path]); end_marker=b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}'
        for name,sites in names.items():
            head=b'Transfer '+name+b'([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'
            require(band.count(head)==1,'W32 active block definition'); lo=band.index(head)+len(head); hi=band.index(end_marker,lo)
            require(band.find(b'Transfer ',lo,hi)<0,'unterminated active block')
            for row in sites:
                v=hex(row.pc); marker=f'case {v}:\n// guest {v} size={row.size} ops={row.ops} kind={row.kind}\n'.encode()
                require(band.count(marker,lo,hi)==1,'W32 active case mismatch: '+v)
                matched[row.pc]=name.decode('ascii')
    return matched


def census(root,base,basess,basecat):
    require((basess,basecat)==(SITES,CATALOG),'expected independently supplied W32 site/catalog pins')
    catalog=json.loads(pin(base/'generated.json',basecat)); files=catalog['files']
    require(files['sites.tsv']==basess,'catalog/site disagreement')
    ledger=pin(base/'sites.tsv',basess); image=Original(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG))
    owners=Ownership(pin(root/W22/'functions.tsv',FUN)); gaps=Gaps(pin(base/'gaps.tsv',files['gaps.tsv']),pin(base/'unlisted.bin',files['unlisted.bin']),image)
    flow=io.BytesIO(ledger); require(flow.readline()==SITE_HDR,'site header')
    previous=deque(maxlen=3); nsites=0; decoded=0; gap=0; end=image.low
    candidates={}; report={}; raw_sites={}; extra=[]; stats=Counter()
    for line in flow:
        previous.append(line); nsites+=1
        va,n,_,_,m,k,_,why=line.split(b'\t'); va=num(va); n=int(n); decoded+=n
        if va!=end:
            require(gap<len(gaps.items) and gaps.items[gap]==(end,va),'ledger vs gap complement'); gap+=1
        end=va+n
        if k in (b'bind',b'invoke',b'initializer',b'data') or why.startswith(b'offline:'):
            extra.append(Site.read(line))
        if m!=b'JMP' or n!=7:
            continue
        stats['listed-jmp-size7']+=1
        data=image.text(va,7)
        if data[:2]!=b'\xff\x24' or data[2] not in (0x85,0x8d,0x95,0x9d,0xad,0xb5,0xbd):
            continue
        stats['listed-scale4-register-jumps']+=1
        site=Site.read(line); why=[]; item={'owner':hex(site.owner),'holds':why}; report[hex(va)]=item
        try:
            guard(len(previous)==3,'missing-prior-sites'); a,b,s=map(Site.read,previous)
            c=trio(a,b,s,image.text(a.pc,a.size),image.text(b.pc,b.size),data)
            candidates[va]=c; raw_sites.update({a.pc:a,b.pc:b,s.pc:s})
            item.update(cmp=hex(c.cmp),ja=hex(c.ja),default=hex(c.default),reg=hex(c.reg),table=hex(c.table),count=c.count)
        except Held as exc: why.append(str(exc))
    if end<image.high:
        require(gaps.items[gap]==(end,image.high),'last text gap'); gap+=1
    require(gap==len(gaps.items) and nsites==1422697 and decoded==4409493,'whole text tiling / census')
    program=pin(base/'program.cpp',files['program.cpp'])
    classes,protected_owners,w2data=protection(root,owners,extra,image,program)
    stats['raw-trios']=len(candidates)
    tables={}; interest=set(raw_sites); guards=set(); mid=set(); table_bytes=set()
    for c in candidates.values():
        guards.update(range(c.cmp,c.pc+7)); mid.update(range(c.cmp+1,c.pc+7))
        if not (c.owner and c.owner not in owners.thunk and all(owners.at(v,raw_sites[v].size)==c.owner for v in (c.cmp,c.ja,c.pc))):
            report[hex(c.pc)]['holds'].append('guard-body-or-thunk')
        try:
            t=table(c,image,gaps,owners); tables[c.pc]=t
            table_bytes.update(range(c.table,c.table+4*c.count)); interest.update((c.default,*t)); report[hex(c.pc)]['targets']=list(map(hex,t))
        except Held as exc: report[hex(c.pc)]['holds'].append(str(exc))
    hashes={}; actual=listed(root,interest,hashes); look={}; arrivals=defaultdict(list)
    wanted=interest|mid|table_bytes
    flow.seek(0); flow.readline()
    for line in flow:
        va,_,_,o,_,_,t,_=line.split(b'\t'); v=num(va)
        if v in interest: look[v]=Site.read(line)
        if t and num(t) in wanted: arrivals[num(t)].append((v,num(o)))
    emitted=active_cases(program,base,files,look); stats['distinct-active-sites-checked']=len(emitted)
    words=image.absolute_words(mid|table_bytes); structural={}; proposed={}
    spans=[(num(r['lo']),num(r['hi_exclusive']),r['label']) for r in rows(w2data)]
    wstarts=[a for a,b,label in spans]
    for pc,c in candidates.items():
        item=report[hex(pc)]; holds=item['holds']
        try:
            check_graph(c,actual); stats['exact-typed-trios']+=1
            item['typed_sha']=sha(b''.join(actual[v][0]+b'\n' for v in (c.cmp,c.ja,pc)))
            item['selector_at']=actual[pc][2]; item['selector_bytes']=actual[pc][1].hex()
            item['window_bytes']=image.text(c.cmp,c.pc+7-c.cmp).hex(); item['member_sha']=hashes[c.cmp&~65535]
        except Held as exc: holds.append(str(exc))
        if pc not in tables: continue
        t=tables[pc]; end=c.table+4*c.count; item['table_sha']=sha(image.text(c.table,end-c.table)); stats['table-dwords']+=c.count
        item['table_original_file_offset']=hex(image.offset+c.table-image.low); item['table_exclusive_end']=hex(end)
        gap_left,gap_right=gaps.items[bisect_right(gaps.starts,c.table)-1]
        item['unlisted_gap']=[hex(gap_left),hex(gap_right)]; item['gap_sha']=sha(image.text(gap_left,gap_right-gap_left))
        item['case_starts']={hex(v):[hex(owners.at(v)),look[v].size if v in look else 0] for v in (c.default,*t)}
        item['active_blocks']={hex(v):emitted.get(v) for v in (c.cmp,c.ja,c.pc,c.default,*t)}
        idx=bisect_right(wstarts,c.table)-1
        extent=spans[idx] if idx>=0 else (0,0,'uncovered')
        item['W2_extent']=[hex(extent[0]),hex(extent[1]),extent[2]]
        if not (extent[2]=='jump_table' and c.table<end<=extent[1]): holds.append('table-extent-conflict')
        try: destinations(c,t,look,owners,actual,guards,set())
        except Held as exc: holds.append(str(exc))
        if holds: continue
        row=c.row(t); structural[pc]=row
        if c.owner in protected_owners: holds.extend(sorted(protected_owners[c.owner]))
        try: destinations(c,t,look,owners,actual,guards,classes)
        except Held as exc: holds.append(str(exc))
        foreign=[(hex(src),hex(owner),hex(a)) for a in sorted({c.default,*t}) for src,owner in arrivals.get(a,()) if owner!=c.owner]
        if foreign: holds.append('foreign-case-or-default-arrival'); item['foreign_arrivals']=foreign
        if any(a in arrivals for a in range(c.table,end)): holds.append('explicit-table-ingress')
        if any(a in arrivals for a in range(c.cmp+1,c.pc+7)): holds.append('explicit-alternate-guard-ingress')
        aliases={hex(a):list(map(hex,words[a])) for a in range(c.cmp+1,c.pc+7) if a in words}
        if aliases: holds.append('literal-alternate-guard-ingress'); item['guard_words']=aliases
        table_refs=[(a,v) for a in range(c.table,end) for v in words.get(a,())]
        require((c.table,c.pc+3) in table_refs,'missing original displacement literal')
        other=[(hex(a),hex(v)) for a,v in table_refs if (a,v)!=(c.table,c.pc+3)]
        if other: holds.append('extra-table-word'); item['extra_table_words']=other
        if not holds: proposed[pc]=row
    stats['structural']=len(structural); stats['local-proposed']=len(proposed)
    return proposed,structural,{'counts':dict(stats),'listed_sites':nsites,'listed_bytes':decoded,'records':report},ledger,catalog


def review_inputs(peer,report,structural):
    records={pc:x for pc,x in report['records'].items() if 'typed_sha' in x}
    trios=list(rows((peer/'triplet.tsv').read_bytes())); require(len(trios)==len(records)==len({r['pc'] for r in trios}),'peer trio census')
    fields={'graph_sha':'typed_sha','widths':'selector_bytes','table_sha':'table_sha','band_sha':'member_sha','gap_sha':'gap_sha','bytes':'window_bytes'}
    for r in trios:
        item=records[r['pc']]
        require(all(r[k]==item[k] for k in ('owner','cmp','ja','default','reg','table')) and
                all(r[k]==item[v] for k,v in fields.items()) and int(r['max_index'])+1==item['count'] and
                int(r['width_at'])==item['selector_at'] and [r['gap_start'],r['gap_end']]==item['unlisted_gap'],'peer trio '+r['pc'])
    dwords=iter(rows((peer/'dwords.tsv').read_bytes())); count=0
    for key,item in records.items():
        for n,target in enumerate(item['targets']):
            r=next(dwords); owner,size=item['case_starts'][target]
            require((r['pc'],int(r['ordinal']),num(r['slot']),r['bytes'],r['target'],r['owner'],int(r['size']))==
                    (key,n,num(item['table'])+4*n,num(target).to_bytes(4,'little').hex(),target,owner,size),'peer ordinal '+key)
            count+=1
    require(next(dwords,None) is None,'surplus peer ordinals')
    # Inspect literal data without importing or running the producer or its derivation.
    matcher=pin(peer/'tools/lift/whole/switch_calls.py',MATCHER_SHA); tree=ast.parse(matcher)
    defs={t.id:n.value for n in tree.body if isinstance(n,ast.Assign) for t in n.targets if isinstance(t,ast.Name)}
    bands=ast.literal_eval(defs['BANDS']); points=defs['RECORDS']; confirmed={}; expected_bands={}
    for rawpc,rec in zip(points.keys,points.values):
        pc=ast.literal_eval(rawpc); item=records[hex(pc)]
        require(pc not in confirmed and isinstance(rec,ast.Call) and isinstance(rec.func,ast.Name) and rec.func.id=='Record' and not rec.keywords,'peer record syntax')
        got=tuple(ast.literal_eval(a) for a in rec.args); want=tuple(num(item[k]) for k in ('owner','cmp','default','reg','table'))+(tuple(map(num,item['targets'])),item['typed_sha'])
        require(got==want and pc in structural,'peer source record '+hex(pc))
        confirmed[pc]=structural[pc]; expected_bands[pc&~65535]=item['member_sha']
    peer_cut={pc:line for pc,line in structural.items() if set(records[hex(pc)]['holds'])<={'extra-table-word','foreign-case-or-default-arrival'}}
    require(confirmed==peer_cut and expected_bands==bands,'peer local upper bound or band keys')
    proposal=HDR+b''.join(confirmed[pc] for pc in sorted(confirmed)); require(proposal==(peer/'proposed.tsv').read_bytes(),'peer upper-bound bytes')
    return {'trios':len(trios),'ordinals':count,'records':len(confirmed),'peer_proposal':sha(proposal),'matcher':sha(matcher)}


def manifest(proven,raw):
    require(raw.startswith(HDR) and raw.endswith(b'\n') and b'\r' not in raw,'canonical ASCII LF approval')
    keep={}; last=-1
    for ln in io.BytesIO(raw[len(HDR):]):
        key=ln.partition(b'\t')[0]; pc=num(key)
        require(pc>last and proven.get(pc)==ln,'unproved, altered, unordered or duplicate switch: '+key.decode('ascii'))
        keep[pc]=ln; last=pc
    require(keep,'empty approval is not publication')
    return keep


def project(ledger,accepted):
    # Expected digest, independent of post rows. Exact complete byte projection, not just selected-line content.
    d=hashlib.sha256(); applied=set(); stream=io.BytesIO(ledger); hdr=stream.readline(); require(hdr==SITE_HDR,'projection header'); d.update(hdr)
    pattern=b'\tJMP\tstop\t\tindirect-or-local-branch\n'
    for ln in stream:
        if ln.endswith(pattern):
            pc=num(ln.partition(b'\t')[0]);
            if pc in accepted:
                require(pc not in applied,'duplicate switch row'); applied.add(pc)
                ln=ln[:-len(pattern)]+b'\tJMP\tswitch\t\t\n'
        d.update(ln)
    require(applied==accepted.keys(),'missing original stopped jump')
    return d.hexdigest()


def expected_band(raw,subset):
    pattern=re.compile(rb'^case (0x[0-9a-f]+):\n// guest \1 size=7 ops=4 kind=stop\nreturn stop\(\1,"JMP","indirect-or-local-branch"\); // [^\n]*\n',re.M)
    seen=set()
    def sub(match):
        v=match[1]; pc=num(v)
        if pc not in subset: return match[0]
        require(pc not in seen,'duplicate source case'); seen.add(pc)
        field=subset[pc].rstrip(b'\n').split(b'\t'); owner,reg,targets=field[1],field[5],field[7]
        return (b'case '+v+b':\n// guest '+v+b' size=7 ops=4 kind=switch\nreturn table_branch<'+targets+
                b'>(m,'+v+b','+owner+b','+reg+b');\n')
    out=pattern.sub(sub,raw); require(seen==subset.keys(),'expected stopped source case not found')
    return out


def expected_functions(raw,keep):
    delta=Counter(int(row.split(b'\t',2)[1],16) for row in keep.values()); seen=set(); now_clean=0
    buf=io.BytesIO(); f=io.BytesIO(raw); buf.write(f.readline())
    for line in f:
        owner=num(line.partition(b'\t')[0]); n=delta.get(owner)
        if n:
            prefix,_,v=line.rpartition(b'\t'); stops=int(v)
            require(owner not in seen and stops>=n,'switches exceed owner stops'); seen.add(owner)
            now_clean+=int(stops==n); line=prefix+b'\t'+str(stops-n).encode()+b'\n'
        buf.write(line)
    require(seen==delta.keys(),'missing functions.tsv owner')
    return buf.getvalue(),now_clean


def expected_stats(raw,n,clean):
    q=json.loads(raw); k=q['kinds']; s=q['stops']; reason='indirect-or-local-branch'
    require('switch' not in k and k['stop']>=n and s[reason]>=n,'W32 switch counters')
    k['stop']-=n; k['switch']=n; s[reason]-=n; q['functions_with_stops']-=clean
    return q


def strict_json(raw):
    def unique(pairs):
        d=dict(pairs); require(len(d)==len(pairs),'duplicate JSON member'); return d
    return json.loads(raw,object_pairs_hook=unique)


def typed_equal(a,b):
    return json.dumps(a,sort_keys=True,separators=(',',':'))==json.dumps(b,sort_keys=True,separators=(',',':'))


def check_catalog(before,after,approval,genpin,matcherpin):
    gen='tools/lift/whole/generate.py'; matcher='tools/lift/whole/switch_calls.py'; grant='runs/sho-switch-data-913311e/approved.tsv'
    require(set(before)==set(after)=={'files','inputs','space'} and before['space']==after['space'],'catalog scope')
    a,b=before['inputs'],after['inputs']
    require(set(a)==set(b) and all(typed_equal(a[k],b[k]) for k in a.keys()-{'compiler'}),'catalog evidence inputs')
    p,q=a['compiler'],b['compiler']
    require(set(q)==set(p)|{matcher,grant} and q[grant]==sha(approval) and q[matcher]==matcherpin and
            all(q[k]==p[k] for k in p.keys()-{gen}),'catalog source/input pin drift')
    require(re.fullmatch('[0-9a-f]{64}',q[gen]) and q[gen]!=p[gen] and q[gen]==genpin,'catalog generator pin')


def project_sources(base,files,keep):
    groups=defaultdict(dict)
    for pc,row in keep.items(): groups[f'bands/{pc & ~65535:08x}.cpp'][pc]=row
    changes={name:sha(expected_band(pin(base/name,files[name]),rows)) for name,rows in groups.items()}
    funcs,clean=expected_functions(pin(base/'functions.tsv',files['functions.tsv']),keep)
    changes['functions.tsv']=sha(funcs)
    return changes,expected_stats(pin(base/'program.json',files['program.json']),len(keep),clean)


def check_post(base,post,approval,expected,baseline,keep,genpin,matcherpin=MATCHER_SHA):
    side=pin(post/'switches.tsv',sha(approval)); require(side==approval,'post sidecar differs')
    post_raw=(post/'generated.json').read_bytes(); post_cat=strict_json(post_raw)
    check_catalog(baseline,post_cat,approval,genpin,matcherpin)
    cat=post_cat['files']; files=baseline['files']
    require({p.relative_to(post).as_posix() for p in post.rglob('*') if p.is_file()}==set(cat)|{'generated.json'},'extra or missing post file')
    require(set(cat)==set(files)|{'switches.tsv'} and cat['switches.tsv']==sha(side),'post inventory')
    require(cat['sites.tsv']==expected,'post must implement exactly the approved site deltas'); pin(post/'sites.tsv',expected)
    changes,stats=project_sources(base,files,keep)
    for name in files.keys()-{'sites.tsv','program.json'}:
        digest=changes.get(name,files[name]); require(cat[name]==digest,'post file outside authorized byte projection: '+name); pin(post/name,digest)
    require(typed_equal(strict_json(pin(post/'program.json',cat['program.json'])),stats),'post program counter or metadata drift')
    return {'sites':expected,'switches':len(keep),'sidecar':sha(side),'catalog':sha(post_raw),'generator_external_pin':genpin}


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,required=True); p.add_argument('--baseline',type=Path,required=True)
    p.add_argument('--baseline-sha',required=True); p.add_argument('--baseline-catalog-sha',required=True)
    p.add_argument('--approved',type=Path); p.add_argument('--approved-sha'); p.add_argument('--post',type=Path)
    p.add_argument('--propose',type=Path,help='write local structural proposals only; not approval')
    p.add_argument('--structural',type=Path,help='write pre-veto shape inventory, not permission')
    p.add_argument('--report',type=Path,help='write full held census')
    p.add_argument('--review-inputs',type=Path,help='compare peer source literals and all supplied operand/ordinal records')
    p.add_argument('--generator-sha',help='independent final generator pin for post catalog provenance')
    args=p.parse_args(); require(bool(args.approved)==bool(args.approved_sha) and (not args.post or (args.approved and args.generator_sha)),'approval or post generator pin')
    proposed,structural,report,ledger,baseline=census(args.root,args.baseline,args.baseline_sha,args.baseline_catalog_sha)
    result=dict(report['counts']); result.update(listed_sites=report['listed_sites'],listed_bytes=report['listed_bytes'])
    for name,data,path in [('proposal',proposed,args.propose),('structure',structural,args.structural)]:
        serialized=HDR+b''.join(data[k] for k in sorted(data)); result[name+'_sha']=sha(serialized)
        if path: path.write_bytes(serialized)
    if args.report: args.report.write_bytes((json.dumps(report,sort_keys=True,indent=2)+'\n').encode('ascii'))
    if args.review_inputs: result['peer']=review_inputs(args.review_inputs,report,structural)
    if args.approved:
        raw=pin(args.approved,args.approved_sha); keep=manifest(proposed,raw); expected=project(ledger,keep)
        result.update(approved=len(keep),projection=expected)
        if args.post: result['post']=check_post(args.baseline,args.post,raw,expected,baseline,keep,args.generator_sha)
        else:
            files,stats=project_sources(args.baseline,baseline['files'],keep)
            result['projected_files']=files; result['projected_stops']=stats['kinds']['stop']
            result['projected_functions_with_stops']=stats['functions_with_stops']
    print(json.dumps(result,sort_keys=True))


if __name__=='__main__': main()
