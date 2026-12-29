"""Read-only W30 aligned-literal collar checker. Compares bytes and typed syntax, never evaluates IR."""
import argparse
import bisect
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from collections import Counter, defaultdict, deque
from pathlib import Path
from typing import NamedTuple

W28 = Path('runs/sho-transcendentals-913311e')
X = Path('runs/sho-script-owners-913311e/export')
I = X/'indexed'
GZ = I/'sho.text.jsonl.gz'
EXE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    W28/'INDEX.json': '69af891e205bd663a8fb76f0f3d777b22e8b849d3bfa74ea6b9f20834d7edff4',
    W28/'generated/generated.json': '23fe5dcd456c40df6f88bffbb32dca73e116ee47e6954952d8350aefec7b8de1',
    W28/'generated/sites.tsv': 'f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93',
    W28/'checks/constructors.tsv': 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe',
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    X/'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    I/'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    GZ: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    Path(str(GZ)+'.widths'): 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    Path(str(GZ)+'.tsv'): '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    Path(str(GZ)+'.registers.tsv'): 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
}
BASE, SLOT = 0x400000, 0x8a4624
DLL, SYMBOL = 'MSVCR80.dll', '_aligned_malloc'
IMPORT = DLL+'!'+SYMBOL
STOP, VALUE = 'import:'+IMPORT, 'import-value:'+IMPORT
BOUND = 16 << 20
HEADER = b'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup\n'
SITES = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
SERVICES = b'va\tservice\timport\n'


def need(condition, message):
    if not condition:
        raise ValueError(message)


def digest(b):
    return hashlib.sha256(b).hexdigest()


def pinned(path, sha):
    b = path.read_bytes()
    need(digest(b) == sha, f'digest mismatch: {path}')
    return b


def tsv(b):
    return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')


def hx(n):
    return f'0x{n:x}'


class PE:
    """All accesses below are bounded reads from the file, not guest memory."""
    def __init__(self, b):
        self.b = b
        self.dword = lambda i: struct.unpack_from('<I', b, i)[0]
        self.word = lambda i: struct.unpack_from('<H', b, i)[0]
        pe = self.dword(60)
        need(b[:2] == b'MZ' and b[pe:pe+6] == b'PE\0\0L\x01' and self.word(pe+24) == 0x10b and self.dword(pe+52) == BASE, 'not the static i386 PE32 image')
        self.pe = pe
        sec = pe+24+self.word(pe+20)
        self.sections = []
        for i in range(self.word(pe+6)):
            j = sec+40*i
            size, rva, rawsize, raw = struct.unpack_from('<4I', b, j+8)
            need(raw+rawsize <= len(b), 'truncated section')
            self.sections.append((b[j:j+8].rstrip(b'\0'), BASE+rva, BASE+rva+min(size,rawsize), raw, self.dword(j+36)))
        text, rdata = self.sections[:2]
        need(text[0] == b'.text' and text[4] == 0x60000020 and rdata[0] == b'.rdata' and rdata[4] == 0x40000040, 'section identities')
        self.lo,self.hi = text[1:3]
        need([s for s in self.sections if s[4]&0x20000000]==[text],'unreviewed executable section')
        self.raw_text = memoryview(b)[text[3]:text[3]+self.dword(sec+16)]

    def span(self, name, va, size):
        matches = [raw+va-lo for n,lo,hi,raw,_ in self.sections if n == name and lo <= va <= va+size <= hi]
        need(len(matches) == 1, f'{name!r} mapping {va:#x}+{size}')
        return matches[0]

    def read(self, name, va, n):
        j = self.span(name, va, n)
        return self.b[j:j+n]

    def code(self, va, n):
        return self.read(b'.text', va, n)

    def d(self, va):
        return self.dword(self.span(b'.rdata', va, 4))

    def provider(self):
        rva, size = struct.unpack_from('<II', self.b, self.pe+128)
        start = BASE+rva
        self.span(b'.rdata', start, size)
        need(size % 20 == 0, 'import descriptors')
        matches = []
        for va in range(start, start+size, 20):
            ilt, stamp, chain, name, iat = struct.unpack('<5I',self.read(b'.rdata',va,20))
            if not any((ilt,stamp,chain,name,iat)):
                break
            if not ilt or BASE+iat > SLOT or (SLOT-BASE-iat)%4:
                continue
            n = (SLOT-BASE-iat)//4
            # No walking across the terminating lookup word into the next provider.
            if not all(self.d(BASE+iat+i*4) for i in range(n+1)):
                continue
            need(not stamp and not chain and self.read(b'.rdata',BASE+name,len(DLL)+1) == DLL.encode()+b'\0', 'wrong/bound provider')
            need(all(self.d(BASE+ilt+4*i) == self.d(BASE+iat+4*i) for i in range(n+1)), 'IAT != ILT')
            key = self.d(SLOT)
            need(not key & 0x80000000 and self.read(b'.rdata',BASE+key+2,len(SYMBOL)+1) == SYMBOL.encode()+b'\0', 'wrong name/ordinal')
            matches.append(dict(descriptor=hx(va), ilt=hx(BASE+ilt+4*n), iat=hx(SLOT), hint_name=hx(BASE+key), symbol=IMPORT))
        else:
            raise ValueError('unterminated import descriptor list')
        need(len(matches) == 1, 'nonunique provider')
        return matches[0]

    def roots(self):
        roots = [(BASE+self.dword(self.pe+40), 'PE entry point')]
        tls,size = struct.unpack_from('<II',self.b,self.pe+24+96+9*8)
        if tls:
            need(size >= 24,'TLS directory')
            callbacks = self.d(BASE+tls+12)
            if callbacks:
                while (target := self.d(callbacks)):
                    roots.append((target,'TLS table'))
                    callbacks += 4
        cfg,size = struct.unpack_from('<II',self.b,self.pe+24+96+10*8)
        if cfg:
            # This PE's legacy directory advertises the 64-byte prefix; the
            # file-backed IMAGE_LOAD_CONFIG_DIRECTORY32.Size is 72 bytes.
            length=self.d(BASE+cfg)
            need(64<=size<=length and length>=72,'PE32 load configuration')
            self.span(b'.rdata',BASE+cfg,length)
            table,n = self.d(BASE+cfg+64), self.d(BASE+cfg+68)
            self.span(b'.rdata',table,4*n)
            roots.extend((BASE+self.d(table+4*i),'SafeSEH RVA') for i in range(n))
        return roots


class Site(NamedTuple):
    va: int
    n: int
    ops: int
    owner: int
    name: str
    kind: str
    target: int
    reason: str


def site(line):
    va,n,ops,o,m,k,t,r = line.rstrip(b'\n').decode('ascii').split('\t')
    return Site(int(va,16),int(n),int(ops),int(o or '0',16),m,k,int(t or '0',16),r)


def generated(path, sites_sha, catalog_sha):
    cat = json.loads(pinned(path/'generated.json',catalog_sha))
    need(cat['inputs']['client']==PINS[EXE] and cat['inputs']['functions']==PINS[X/'functions.tsv'] and cat['inputs']['listing']==PINS[GZ], 'different guest or export')
    files = cat['files']
    need(files['sites.tsv']==sites_sha, 'sites digest not in catalog')
    return (*[pinned(path/name,files[name]) for name in ('sites.tsv','program.cpp','services.tsv')], files)


def census(raw, pe):
    # First enumerate the entire import-name surface, then read a bounded collar
    # and fill a compact start/interior map of the entire decoded listing.
    f=io.BytesIO(raw); need(f.readline()==SITES,'site columns')
    foreign_family={}
    contacts={}; details={}; starts=bytearray(pe.hi-pe.lo); ends={}; watch=set(); last=pe.lo
    for line in f:
        if line.endswith(b'\timport:MSVCR80.dll!malloc\n'):
            s=site(line)
            if (s.name,s.n,s.ops,s.kind,s.target)==('CALL',6,4,'stop',0) and s.owner:
                foreign_family[s.va]=(s.owner,pe.code(s.va-5,14))
        if SYMBOL.encode() in line:
            r=site(line);need(r.reason in (STOP,VALUE) and not r.target and r.kind=='stop' and r.va not in contacts,'unexpected aligned contact')
            contacts[r.va]=r
            watch.update(range(r.va-20,r.va+29))
    for lo,hi in [(0x89b560,0x89b5d6),(0x7f7330,0x7f73b6),(0x694c8c,0x694c9e),(0x694bed,0x694c83),(0x8a30d0,0x8a30f5),(0x694d6e,0x694da6),(0x69572e,0x69573a)]:
        watch.update(range(lo,hi))
    f.seek(len(SITES))
    for line in f:
        a,n,_ = line.split(b'\t',2); a=int(a,16); n=int(n)
        need(last<=a<a+n<=pe.hi and n<=15,'overlap, order or bad instruction width')
        last=a+n; j=a-pe.lo; starts[j]=n; starts[j+1:j+n]=bytes([0x80])*(n-1)
        if a in watch:
            details[a]=site(line); ends[a+n]=a
    slot=struct.pack('<I',SLOT); txt=pe.raw_text; offsets=[m.start() for m in re.finditer(re.escape(slot),txt)]
    direct={pc for pc,r in contacts.items() if r.reason==STOP}
    raw_calls={pe.lo+j-2 for j in offsets if j>=2 and txt[j-2:j]==b'\xff\x15'}
    need(direct <= raw_calls,'ledger does not name actual FF15')
    extra={}
    for pc in sorted(raw_calls-direct):
        state=starts[pc-pe.lo] if pc<pe.hi else 0;need(state==0 or state==0x80,'unaccounted listed FF15')
        extra[hx(pc)]='unlisted FF15; no call/owner' if state==0 else 'interior FF15 byte pattern, no call label'
    for pc,r in contacts.items():
        need(pe.code(pc,r.n)[-4:]==slot, 'named contact is not a direct slot reference')
    need(set(offsets)=={pc-pe.lo+2 for pc in raw_calls}|{pc-pe.lo+2 for pc,r in contacts.items() if r.reason==VALUE}, 'additional slot reference in .text')
    return contacts, details, ends, starts, extra, foreign_family


def cn(v,n=4): return ['const',v,n]
def rr(i,n=4): return ['register',i,n]
def un(i,n=4): return ['unique',i,n]
def op(name,dest,*args): return [name,dest,list(args)]
SP,EAX,RAM=rr(16),rr(0),['space','ram',0]
DOWN=op('INT_SUB',SP,SP,cn(4))


def flags(x):
    low,pop,bit=un(301056),un(301312,1),un(301568,1)
    return [op('INT_SLESS',rr(519,1),x,cn(0)),op('INT_EQUAL',rr(518,1),x,cn(0)),op('INT_AND',low,x,cn(255)),op('POPCOUNT',pop,low),op('INT_AND',bit,pop,cn(1,1)),op('INT_EQUAL',rr(514,1),bit,cn(0,1))]


def push(raw):
    need((raw[:1],len(raw)) in ((b'\x6a',2),(b'\x68',5)), 'not an immediate 32-bit stack PUSH')
    n=int.from_bytes(raw[1:],'little',signed=True)
    need(0<n<=BOUND, 'nonpositive sign-extended or over-budget extent')
    tmp=un(543488 if len(raw)==2 else 544512)
    return n,('PUSH',[op('COPY',tmp,cn(n)),DOWN,op('STORE',None,RAM,SP,tmp)],b'\x08')


def call(pc,code):
    need(code==b'\xff\x15'+struct.pack('<I',SLOT),'not exact FF15 aligned slot')
    callee=un(388864)
    return 'CALL',[op('COPY',callee,['ram',SLOT,4]),DOWN,op('STORE',None,RAM,SP,cn(pc+6)),op('CALLIND',None,callee)],b'\x08'


def clean(code):
    need(code in (bytes.fromhex('83c408'),bytes.fromhex('81c408000000')), 'not immediate ADD ESP,8 at return PC')
    return 'ADD',[op('INT_CARRY',rr(512,1),SP,cn(8)),op('INT_SCARRY',rr(523,1),SP,cn(8)),op('INT_ADD',SP,SP,cn(8)),*flags(SP)],b''


def use(code):
    if code==b'\x85\xc0':
        x=un(673280)
        return 'full EAX self-TEST',('TEST',[op('COPY',rr(512,1),cn(0,1)),op('COPY',rr(523,1),cn(0,1)),op('INT_AND',x,EAX,EAX),*flags(x)],b'')
    if code in tuple(bytes((0x3b,0xc0+i)) for i in (3,5,6,7)):
        other=code[1]&7; y,x=un(404736),un(405248)
        return 'full CMP EAX,nonvolatile',('CMP',[op('COPY',y,rr(4*other)),op('INT_LESS',rr(512,1),EAX,y),op('INT_SBORROW',rr(523,1),EAX,y),op('INT_SUB',x,EAX,y),*flags(x)],b'')
    need((len(code)==4 and code[:3]==b'\x89\x44\x24') or (len(code)==3 and code[:2]==b'\x89\x45'), 'not a full EAX store/self-TEST/independent compare')
    d=int.from_bytes(code[-1:],'little',signed=True); sp=len(code)==4
    need(d%4==0 and ((sp and d>=4) or (not sp and d<=-4)), 'not a separated aligned local-word address')
    addr,v=un(30208 if sp else 26112),un(41728); disp=cn(d & 0xffffffff)
    args=(disp,SP) if sp else (rr(20),disp)
    label=('full store [ESP%+d]' if sp else 'full store [EBP%+d]')%d
    return label,('MOV',[op('INT_ADD',addr,*args),op('COPY',v,EAX),op('STORE',None,RAM,addr,v)],b'\x04')


def exact(row,actual,wanted,kind='native',reason=''):
    name,ops,widths=wanted
    need((row.name,row.ops,row.kind,row.reason,row.target,actual)==(name,len(ops),kind,reason,0,(name,ops,widths)), f'typed graph, selector widths, roles or site mismatch {row.va:#x}')


def inspect_local(contacts,details,ends,code):
    windows={}; causes={}
    for pc,r in contacts.items():
        if r.reason==VALUE:
            causes[pc]='import value, not invocation';continue
        if pc not in ends or ends[pc] not in ends:
            causes[pc]='no adjacent argument producers';continue
        size=details[ends[pc]];align=details[ends[size.va]]
        try:
            n,sg=push(code(size.va,size.n));require_align,ag=push(code(align.va,align.n));need(require_align==16,'alignment is not 16')
            ret=pc+r.n;need(ret in details,'missing return instruction');c=details[ret];cg=clean(code(ret,c.n));u=details.get(ret+c.n);need(u is not None,'missing contiguous first use');label,ug=use(code(u.va,u.n));rows=[align,size,r,c,u];need(r.n==6 and r.owner and all(s.owner==r.owner for s in rows),'collar has mismatched owner/length');need(all(a.va+a.n==b.va for a,b in zip(rows,rows[1:])),'nonadjacent collar')
            graphs=[ag,sg,call(pc,code(pc,r.n)),cg,ug]
            windows[pc]=(rows,graphs,n,label)
        except ValueError as exc:
            causes[pc]=str(exc)
    return windows,causes


def watched(windows):
    keys={}
    for pc,(rows,*_) in windows.items():
        for v in range(rows[0].va,rows[-1].va+rows[-1].n):
            need(v not in keys,'overlapping collars');keys[v]=pc
    return keys


def listing(repo,details,watch):
    source=pinned(repo/GZ,PINS[GZ]); widths=pinned(repo/Path(str(GZ)+'.widths'),PINS[Path(str(GZ)+'.widths')]);bands=tsv(pinned(repo/Path(str(GZ)+'.tsv'),PINS[Path(str(GZ)+'.tsv')]))
    m=json.loads(pinned(repo/I/'index.json',PINS[I/'index.json'])); need(m['sha256']==PINS[EXE] and (m['language'],m['ram_id'])==('x86:LE:32:default',417),'listing encoding')
    regfile=Path(str(GZ)+'.registers.tsv'); regs={(int(r['offset'],16),int(r['bytes'])):r['name'] for r in tsv(pinned(repo/regfile,PINS[regfile]))}; need(all(regs[i*4,4]==n for i,n in enumerate('EAX ECX EDX EBX ESP EBP ESI EDI'.split())), 'GPR vocabulary')
    got={}; refs=[]; foff=woff=0;last=0;total=0;re_ref=re.compile(rb'\["(?:ram|const)",([4-9][0-9]{6}),')
    for band in bands:
        n=int(band['compressed_bytes']); k=int(band['widths_bytes']);need((foff,woff)==(int(band['file_offset']),int(band['widths_offset'])),'noncontiguous typed or selector band')
        blob=gzip.decompress(source[foff:foff+n]);foff+=n;lines=blob.splitlines();need(len(lines)==int(band['instructions']), 'typed band count')
        start=woff
        for line in lines:
            i=line.index(b','); j=line.index(b',',i+1); pc=int(line[1:i]);sz=int(line[i+1:j]);need(last<=pc<pc+sz, 'overlapping indexed start');last=pc+sz;cnt=line.count(b'["space",'); w=widths[woff:woff+cnt];woff+=cnt
            if pc in details:
                a,s,mn,ops=json.loads(line);r=details[pc];need((a,s,mn,len(ops))==(pc,r.n,r.name,r.ops),f'W22/W28 shape {pc:#x}');got[pc]=(mn,ops,w)
            for ref in re_ref.finditer(line):
                d=int(ref[1]);
                if d in watch:
                    # Record operand identity, not just instruction PC; only own
                    # CALL's saved-return operand is exempt from interior veto.
                    ops=got[pc][1] if pc in got else json.loads(line)[3]
                    for oi,(_,out,ins) in enumerate(ops):
                        for vi,v in enumerate([out,*ins]):
                            if v and v[0] in ('ram','const') and v[1] in watch: refs.append((pc,v[1],oi,vi))
                    break
        need(woff-start==k,'selector band extent');total+=len(lines)
    need(foff==len(source) and woff==len(widths) and got.keys()==details.keys() and total==m['export']['instructions'], 'full indexed extent')
    return got,refs


def aliases(pe,keys):
    view=memoryview(pe.b)
    for shift in range(4):
        limit=(len(view)-shift)//4*4
        for i,(val,) in enumerate(struct.iter_unpack('<I',view[shift:shift+limit])):
            if val in keys:yield shift+i*4,val


CASE=re.compile(rb'^case (0x[0-9a-f]+):\n// guest (0x[0-9a-f]+) size=(\d+) ops=(\d+) kind=(\w+)\n([^\n]*)',re.M)
BRANCH=re.compile(rb'return branch\(0x[0-9a-f]+,(0x[0-9a-f]+),(0x[0-9a-f]+),(?:op_\w+|compare_string_byte|(?:move|store)_string<[124]>)\(m,(0x[0-9a-f]+)(?:,[^()]*)?\)\);')
CALL=re.compile(rb'return (?:call|initialize_c)\(m,0x[0-9a-f]+,(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)\);')
EDGE=re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),\d+,(0x[0-9a-f]+),(0x[0-9a-f]+))?\},')
DEFAULT=b'default: return stop(pc,"dispatch","unaligned instruction");\n'


def emitted(gen,files,program,base,starts,windows,watch,details):
    """Cross-check explicit ingress, case boundaries and ordinary fallthrough.

    The generated table/arms are read as inert strings. No call, branch or
    service is assumed to have returned; a default cannot start an operand.
    """
    hits=[]; table_edges=set(); counts=Counter(); labels=bytearray(len(starts))
    def mark(k,s,d):
        if d in watch:hits.append((k,s,d))
    edge_start=re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n',program)
    need(edge_start is not None,'missing CallEdge table')
    end=program.index(b'}};',edge_start.end())
    for line in program[edge_start.end():end].splitlines():
        e=EDGE.fullmatch(line);need(e,'unknown CallEdge shape')
        s,t,r=(int(v,16) for v in e.groups()[:3]);table_edges.add((s,t,r));mark('published call target',s,t);mark('published call resume',s,r)
        if e[4]:
            mark('published frame terminal',s,int(e[4],16));mark('published frame partner',s,int(e[5],16))
    need(len(table_edges)==int(edge_start[1]),'call edges missing/duplicate');counts['call_edges']=len(table_edges)
    expected_next={r.va+r.n:r.va for rows,*_ in windows.values() for r in rows[:-1]}
    for name,h in sorted(files.items()):
        if not name.startswith('bands/'):continue
        need(re.fullmatch(r'bands/[a-f0-9]{8}\.cpp',name),'invalid band filename')
        b=pinned(gen/name,h);count=0
        for c in CASE.finditer(b):
            p=int(c[1],16);n=int(c[3]);k=c[5];body=c[6];z=p+n;i=p-base
            need(c[1]==c[2] and 0<=i<len(starts) and starts[i]==n and not labels[i], 'bad/extra/duplicate emitted instruction start')
            labels[i]=1;count+=1
            if k==b'branch':
                m=BRANCH.fullmatch(body);need(m and int(m[2],16)==z and int(m[3],16)==p,'unknown branch arm shape')
                mark('emitted branch target',p,int(m[1],16));mark('emitted branch alternate',p,z)
            elif k in (b'call',b'initializer'):
                m=CALL.fullmatch(body);need(m,'unknown call arm shape');s,t,r=(int(v,16) for v in m.groups())
                need(s==p and r==z and (s,t,r) in table_edges,'unpublished/mismatched call arm');table_edges.remove((s,t,r));mark('emitted call target',p,t);mark('emitted call resume',p,r)
            elif k==b'stop':need(body.startswith(b'return stop('),'unknown stop body')
            elif k==b'ret':need(body.startswith(b'return ret('),'unknown return body')
            else:
                need(k in (b'native',b'data',b'service',b'bind',b'invoke') and not body.startswith(b'return '),'unknown sequential/emitted role')
                if expected_next.get(z)!=p:mark('emitted fallthrough',p,z)
            if p in watch:
                s=details[p];need(k.decode()==s.kind and int(c[4])==s.ops,'emitted collar role drift')
                if k==b'stop':
                    need(body.startswith(f'return stop({p:#x},"CALL","{STOP}");'.encode()),'wrong emitted import stop')
                else:need(body.startswith(f'op_{s.name}_'.encode()) and f'(m,{p:#x},'.encode() in body,'noncanonical native collar arm')
        need(b.count(b'\ncase ')==count,'unreviewed switch label')
        for tail in re.finditer(rb'^return \{(0x[0-9a-f]+),(0x[0-9a-f]+)\};$',b,re.M):
            mark('emitted block continuation',int(tail[1],16),int(tail[2],16))
        need(b.count(b'\nswitch(pc) {\n')==b.count(DEFAULT),'nonclosing/default switch')
        counts['cases']+=count;counts['switches']+=b.count(DEFAULT);counts['bands']+=1
    need(not table_edges and counts['cases']==sum(starts.count(i) for i in range(1,16)) and counts['switches']==sum(1 for _ in BLOCK.finditer(program)), 'incomplete case/edge/partition coverage')
    return hits,dict(counts)


BLOCK=re.compile(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(?:fn|part|orphan)_[0-9a-f]+\},$',re.M)

def classify_arrivals(windows,watch,typed_refs,img_refs,ledger_refs,root_refs,extra_refs):
    # A transfer to the first PUSH does not skip either producer. The sole
    # interior exception is the exact saved resume on the already proven CALL.
    facts=defaultdict(list);veto=defaultdict(list)
    def add(k,src,d,ok=False):
        pc=watch[d]; start=windows[pc][0][0].va
        facts[pc].append((k,hx(src),hx(d)))
        if d!=start and not ok:veto[pc].append(f'{k} {src:#x}->{d:#x}')
    for src,d,oi,vi in typed_refs:
        add('typed operand',src,d,(src,d,oi,vi)==(watch[d],watch[d]+6,2,3))
    for src,d in img_refs:add('raw LE32 offset',src,d)
    for kind,src,d in ledger_refs:add(kind,src,d,kind=='listed CALL resume' and (src,d)==(watch[d],watch[d]+6))
    for d,why in root_refs:
        if d in watch:add(why,0,d)
    for why,s,d in extra_refs:add(why,s,d)
    return facts,veto


def edges(raw,keys):
    for line in io.BytesIO(raw[len(SITES):]):
        a,n,_,_,m,_,t,_=line.rstrip(b'\n').split(b'\t')
        if t:
            d=int(t,16)
            if d in keys:yield 'listed explicit target',int(a,16),d
        if m==b'CALL':
            pc=int(a,16);r=pc+int(n)
            if r in keys:yield 'listed CALL resume',pc,r


def raw_edges(pe,starts,watch):
    # Survey relative opcodes at every file-backed executable byte. Starts in
    # another listed instruction have no independent dispatch label. A raw-only
    # unlisted source into the collar is conservatively vetoed, not promoted.
    code=pe.raw_text; hits=[];noise=[]
    pattern=re.compile(b'[\x70-\x7f\xe0-\xe3\xe8\xe9\xeb\x0f]')
    for m in pattern.finditer(code):
        i=m.start(); k=code[i]; pc=pe.lo+i
        if k==15:
            if i+6>len(code) or not 0x80<=code[i+1]<=0x8f:continue
            n=6; delta=struct.unpack_from('<i',code,i+2)[0]
        elif k in (232,233):
            if i+5>len(code):continue
            n=5;delta=struct.unpack_from('<i',code,i+1)[0]
        else:
            if i+2>len(code):continue
            n=2;delta=struct.unpack_from('<b',code,i+1)[0]
        dests=[('relative byte target',pc+n+delta)]
        if k==232:dests.append(('E8 resume bytes',pc+n))
        for what,d in dests:
            if d not in watch:continue
            if i<len(starts) and starts[i]==0x80:noise.append((what,pc,d))
            else:hits.append((what,pc,d))
    return hits,noise


def layout(raw,program,windows,watch):
    addresses=sorted(watch);claims=defaultdict(list);entries=[];partitions=defaultdict(list)
    for r in tsv(raw):
        entry=int(r['entry_va'],16)
        if entry in watch:entries.append((entry,'W22 entry'))
        for span in r['inclusive_ranges'].split(';'):
            lo,hi=(int(x,16) for x in span.split('-'));a=bisect.bisect_left(addresses,lo);b=bisect.bisect_right(addresses,hi)
            for d in addresses[a:b]:claims[d].append((entry,r['thunk']))
    n=0
    for m in BLOCK.finditer(program):
        lo,hi,o=(int(x,16) for x in m.groups());need(lo<hi,'malformed dispatch interval');n+=1
        if lo in watch:entries.append((lo,'generated dispatch partition'))
        a=bisect.bisect_left(addresses,lo);b=bisect.bisect_left(addresses,hi)
        for d in addresses[a:b]:partitions[d].append((lo,hi,o))
    issue=defaultdict(list)
    for pc,(rows,*_) in windows.items():
        o=rows[2].owner;lo=rows[0].va;hi=rows[-1].va+rows[-1].n
        if any(claims[d]!=[(o,'0')] for d in range(lo,hi)):
            issue[pc].append('missing/overlapping/thunk/foreign W22 owner')
        if not all(len(partitions[d])==1 and partitions[d][0][2]==o for d in range(lo,hi)):
            issue[pc].append('foreign/missing generated partition coverage')
    need(n>0,'missing dispatch table');return entries,issue


def table(rows):
    return HEADER+b''.join(('\t'.join(rows[p])+'\n').encode('ascii') for p in sorted(rows))


def emit_window(pc,e,pe,typed):
    rows,_,n,label=e
    items=[dict(pc=hx(r.va),owner=hx(r.owner),bytes=pe.code(r.va,r.n).hex(),mnemonic=r.name,width_selectors=typed[r.va][2].hex(),graph=typed[r.va][1]) for r in rows]
    result=tuple(hx(x) for x in (pc,rows[2].owner,rows[3].va,SLOT))+('aligned_allocate',hx(rows[1].va),hx(n),'0x10',hx(rows[3].va))
    return result,dict(items=items,first_use=label,size=n,align=16,end=hx(rows[-1].va+rows[-1].n))


# This is a separate NEGATIVE screen, not part of the local proposal. Treat both
# listed branch arms as alternatives (an unconditional JMP has only its target).
# No expression, flags, values, guest call, or stack is evaluated.
SUFFIX_LIMIT=8192


def suffix_geometry(raw,program,windows):
    owners={rows[2].owner for rows,*_ in windows.values()}
    by_call={};calls=defaultdict(list)
    for m in re.finditer(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::[^}]+)?\},$',program,re.M):
        pc,t,z=(int(v,16) for v in m.groups())
        if t in owners:by_call[pc]=(t,z)
    wanted={hx(pc).encode():pc for pc in by_call}; owner_names={hx(o).encode() for o in owners}
    for line in io.BytesIO(raw):
        if (src:=wanted.get(line.partition(b'\t')[0])) is None:continue
        r=site(line);target,z=by_call[src]
        need(r.kind=='call' and r.name=='CALL' and r.target==target and r.va+r.n==z,'foreign or unlisted matched return')
        if r.owner:
            calls[target].append((src,r.owner,z));owner_names.add(hx(r.owner).encode())
    local={}
    for line in io.BytesIO(raw):
        if line.split(b'\t',4)[3] in owner_names:
            r=site(line);local[r.va]=r
    needed={}
    for pc,(rows,*_) in windows.items():
        origin=rows[2].owner;todo=[(origin,pc+6,False)];seen=set()
        while todo:
            o,va,returned=todo.pop()
            if (o,va,returned) in seen:continue
            seen.add((o,va,returned));need(len(seen)<=SUFFIX_LIMIT,f'geometry budget {pc:#x}')
            r=local.get(va)
            if r is None or r.owner!=o:continue
            needed[va]=r
            if r.kind=='ret' and not returned:
                todo.extend((caller,z,True) for _,caller,z in calls[origin])
            elif r.kind=='branch':
                todo.append((o,r.target,returned))
                if r.name!='JMP':todo.append((o,va+r.n,returned))
            elif r.kind=='native':todo.append((o,va+r.n,returned))
    needed.update((s,local[s]) for triples in calls.values() for s,_,_ in triples)
    return needed,calls


def suffix_transfers(needed,calls,got,pe):
    for target,triples in calls.items():
        for p,owner,z in triples:
            s=needed[p]
            need(s.owner==owner and pe.code(p,s.n)==b'\xe8'+struct.pack('<i',target-z) and z==p+5 and not s.reason,'matched E8 geometry')
            expected=[DOWN,op('STORE',None,RAM,SP,cn(z)),op('CALL',None,['ram',target,4])]
            need(got[p]==('CALL',expected,b'\x08'),'matched E8 graph/selector')
    for p,s in needed.items():
        if s.kind=='ret':
            code=pe.code(p,s.n);need(code==b'\xc3' or (len(code)==3 and code[0]==0xc2),'near return bytes')
            ir=[op('LOAD',rr(644),RAM,SP),op('INT_ADD',SP,SP,cn(4))]
            if len(code)==3:ir.append(op('INT_ADD',SP,SP,cn(int.from_bytes(code[1:],'little'))))
            need(got[p]==('RET',ir+[op('RETURN',None,rr(644))],b'\x08'),'near return graph/selector')
        if s.kind=='branch':
            need(any(k in ('BRANCH','CBRANCH') and ins and ins[0]==['ram',s.target,4] for k,_,ins in got[p][1]),'indexed branch has no matching static target')


# stage_external_clobbers invalidates these byte/flag identities. EAX is the
# explicitly defined successful result, not a general clobber exemption.
FLAG_OFF=(512,514,516,518,519,523)
FPCOND_OFF=tuple(range(0x1090,0x1094))
VOLATILE=(*range(4,12),*FLAG_OFF,*FPCOND_OFF,*(0x1200+64*r+i for r in range(8) for i in range(16)))
BIT={offset:1<<i for i,offset in enumerate(VOLATILE)}
EXTERNAL=(1<<len(BIT))-1


def volatile_mask(node,read=False):
    if not node or node[0]!='register':return 0
    start=node[1];end=start+node[2];bits=sum(BIT.get(i,0) for i in range(start,end))
    if read and start<0x284 and 0x280<end:bits|=sum(BIT[i] for i in FLAG_OFF)
    if read and start<0x10a4 and 0x10a2<end:bits|=sum(BIT[i] for i in FPCOND_OFF)
    return bits


def volatile_roles(ops):
    # Per-byte use-before-def, preserving operation order. Intra-instruction
    # jumps to p-code offsets never justify definite writes in this screen.
    internal=any(k in ('BRANCH','CBRANCH') and ins and ins[0][0]=='const' for k,_,ins in ops)
    defined=0;uses=[]
    for i,(k,out,ins) in enumerate(ops):
        for j,v in enumerate(ins):
            if (bits:=volatile_mask(v,read=True)&~defined):uses.append((i,j,v[1],v[2],bits))
        if not internal:defined |= volatile_mask(out)
    return defined,uses


# Exact full COPY identities only: no memory content, guest address arithmetic,
# vtable or symbolic control target is reconstructed or evaluated.
def result_roles(ops,aliases):
    temps=set();bad=[]
    internal=any(k in ('BRANCH','CBRANCH') and ins and ins[0][0]=='const' for k,_,ins in ops)
    def is_result(v):
        return v and v[2]==4 and ((v[0]=='register' and v[1] in range(0,32,4) and aliases&(1<<(v[1]//4))) or (v[0]=='unique' and v[1] in temps))
    for i,(k,out,ins) in enumerate(ops):
        if k in ('CALLIND','BRANCHIND','RETURN') and ins and is_result(ins[0]):bad.append(i)
        copy=k=='COPY' and len(ins)==1 and bool(is_result(ins[0]))
        if not out:continue
        space,a,n=out
        if space=='register':
            if not internal:
                for g in range(8):
                    if a<4*g+4 and 4*g<a+n:aliases &= ~(1<<g)
            if copy and n==4 and a in range(0,32,4):aliases|=1<<(a//4)
        elif space=='unique':
            if not internal:temps={q for q in temps if q+4<=a or a+n<=q}
            if copy and n==4:temps.add(a)
    return aliases,bad


def suffixes(windows,needed,calls,typed):
    roles={v:volatile_roles(typed[v][1]) for v in needed};results={};denied=set()
    for pc,(rows,*_) in windows.items():
        origin=rows[2].owner
        # Worklist enumerates static references, not guest runs. The edge after
        # a RET must be a published caller of THIS origin, then at most one
        # return is crossed. At the next CALL/service/stop no callee behavior,
        # hidden inputs or return is inferred. Exact COPY-to-control is a veto
        # even at a stopped indirect instruction; no target is ever followed.
        begin=(origin,pc+6,False,EXTERNAL,1);todo=deque([begin]);prev={begin:None};edge={};bounds=Counter();contacts=[];seen_contact=set()
        def add(state,parent,via=None):
            if state not in prev:prev[state]=parent;edge[state]=via;todo.append(state)
        while todo:
            state=todo.popleft();o,va,returned,mask,tags=state
            if len(prev)>SUFFIX_LIMIT:
                denied.add(pc);bounds['unresolved budget']+=1;break
            r=needed.get(va)
            if not r or r.owner!=o:bounds['owner end or gap']+=1;continue
            next_tags,control=result_roles(typed[va][1],tags)
            defined,uses=roles[va]
            active=r.kind in ('native','branch','ret')
            hits=[(i,j,off,width,hx(bits&mask)) for i,j,off,width,bits in uses if active and bits&mask]
            if hits or control:
                denied.add(pc);key=(va,mask,tags,returned)
                if key not in seen_contact:
                    path=[];s=state;match=None
                    while s is not None:
                        path.append(hx(s[1]));match=edge.get(s) or match;s=prev[s]
                    contacts.append(dict(pc=hx(va),owner=hx(o),after_matched_return=returned,matched_call=hx(match) if match else '',syntax=hits,exact_result_as_control=control,path=path[::-1]));seen_contact.add(key)
                continue
            if not active:bounds['cut:'+r.kind]+=1;continue
            mask &= ~defined;tags=next_tags
            if not mask and not tags:bounds['counted bytes overwritten, exact copies killed']+=1;continue
            if r.kind=='ret':
                if returned or not calls[origin]:bounds['return cut']+=1
                else:
                    for s,caller,z in calls[origin]:add((caller,z,True,mask,tags),state,s)
            else:
                if r.kind=='branch':add((o,r.target,returned,mask,tags),state)
                if r.kind!='branch' or r.name!='JMP':add((o,va+r.n,returned,mask,tags),state)
        results[hx(pc)]=dict(states=len(prev),published_callers=len(calls[origin]),cut_reasons=dict(bounds),unsafe_input=contacts)
    return results,denied


def initializer(program,details,ctor,pe):
    # Record static downstream obligations even when the caller-local tuple is
    # eligible. No graph walk, branch outcome, call return or execution claim.
    rows=[r for r in tsv(ctor) if r['root']=='0x89b560'];need(len(rows)==1,'initializer identity');r=rows[0]
    need((r['slot_va'],r['slot_index'],r['first_site'],r['class'],r['first_effect'])==('0x8a6660','1798','0x89b588','blocked-certain',STOP) and pe.d(0x8a6660)==0x89b560,'W28 initializer slot')
    root=0x89b560;begin,end=0x8a4a48,0x8a68d0
    slots=[x[0] for x in struct.iter_unpack('<I',pe.read(b'.rdata',begin,end-begin))]
    references=[m.start() for m in re.finditer(re.escape(struct.pack('<I',root)),pe.b)]
    need(slots.count(root)==1 and begin+slots.index(root)*4==0x8a6660 and sum(map(bool,slots))==1301 and references==[pe.span(b'.rdata',0x8a6660,4)],'C++ initializer table/whole-file reference identity')
    need((details[0x694da1].kind,details[0x694da1].target,details[0x694da1].reason)==('stop',0x69572e,'offline:crt.constructor_dispatch') and (details[0x694d78].kind,details[0x694d78].target)==('initializer',0x695734),'constructor versus C initializer gate')
    need(pe.code(0x694d97,10)==b'\x68'+struct.pack('<I',end)+b'\x68'+struct.pack('<I',begin),'constructor table bounds PUSHes')
    for p in (0x69572e,0x695734):need((details[p].kind,details[p].reason)==('stop','indirect-or-local-branch'),'initializer thunk boundary')
    frame_pair=[b'{0x694bf4,0x69557c,0x694bf9,FrameAction::open,20,0x6955c0,0x694c7d},',b'{0x694c7d,0x6955c1,0x694c82,FrameAction::close,20,0x6955d4,0x694bf4},']
    need(all(program.count(line+b'\n')==1 for line in frame_pair),'registration frame pair')
    pcs=[0x694d78,0x694d97,0x694d9c,0x694da1,0x69572e,0x695734,0x89b562,0x89b57b,0x89b595,0x89b597,0x89b59f,0x89b5a1,0x89b5a3,0x89b5a8,0x89b5aa,0x89b5ac,0x89b5ae,0x89b5b3,0x89b5b5,0x89b5b9,0x89b5be,0x89b5c3,0x89b5ca,0x89b5d5,0x694c90,0x694bf4,0x694bff,0x694c05,0x694c13,0x694c54,0x694c7d,0x7f738c,0x7f739d,0x8a30d0,0x8a30ed]
    for pc,t in [(0x89b59f,0x89b5aa),(0x89b5a3,0x7f7330),(0x89b5a8,0x89b5ac),(0x89b5b3,0x89b5b9),(0x89b5be,0x694c8c),(0x694c90,0x694bed)]:need(details[pc].target==t,'changed downstream edge')
    need(pe.code(0x89b5b9,5)==bytes.fromhex('68d0308a00') and details[0x8a30d0].owner==0 and (details[0x8a30ed].owner,details[0x8a30ed].kind,details[0x8a30ed].reason)==(0,'stop','not-near-direct-call'),'lexical exit literal/owner/indirect stop')
    for pc,v in [(0x694bff,'import-value:MSVCR80.dll!_decode_pointer'),(0x694c05,'not-near-direct-call'),(0x694c13,'import:MSVCR80.dll!_onexit'),(0x694c54,'import-value:MSVCR80.dll!_encode_pointer')]:need((details[pc].kind,details[pc].reason)==('stop',v),'registration boundary changed')
    return dict(w28_constructor_entry=r,table=[hx(begin),hx(end)],slot_count=len(slots),nonzero=sum(map(bool,slots)),root_references_file_offsets=list(map(hx,references)),registration_frame_pair=[s.decode() for s in frame_pair],downstream=[dict(pc=hx(p),bytes=pe.code(p,details[p].n).hex(),owner=hx(details[p].owner),kind=details[p].kind,target=hx(details[p].target) if details[p].target else '',reason=details[p].reason) for p in pcs],traversal_assumed=False)


def analyze(repo,gen,sites_sha,cat_sha):
    inputs={str(p).replace('\\','/'):h for p,h in PINS.items()};idx=json.loads(pinned(repo/W28/'INDEX.json',PINS[W28/'INDEX.json']));need(idx['integrity']['generated/sites.tsv']==PINS[W28/'generated/sites.tsv'] and idx['integrity']['generated/generated.json']==PINS[W28/'generated/generated.json'],'W28 index')
    raw,program,sv,files=generated(gen,sites_sha,cat_sha);pe=PE(pinned(repo/EXE,PINS[EXE]));provider=pe.provider();contacts,details,ends,starts,extra,plain=census(raw,pe);windows,causes=inspect_local(contacts,details,ends,pe.code);watch=watched(windows)
    need(sv.startswith(SERVICES) and IMPORT.encode() not in sv and b'\taligned_allocate\t' not in sv, 'unexpected baseline aligned service binding')
    suffix_rows,callers=suffix_geometry(raw,program,windows)
    details.update(suffix_rows)
    got,typed_refs=listing(repo,details,watch)
    for pc,r in contacts.items():
        if r.reason==STOP:exact(r,got[pc],call(pc,pe.code(pc,r.n)),'stop',STOP)
        else:
            c=pe.code(pc,r.n);need(len(c)==6 and c[0]==0x8b and c[1]&0xc7==5, 'nonabsolute import-value load');exact(r,got[pc],('MOV',[op('COPY',rr(4*((c[1]>>3)&7)),['ram',SLOT,4])],b''),'stop',VALUE)
    for pc,(rows,graphs,_,_) in windows.items():
        for r,graph in zip(rows,graphs):exact(r,got[r.va],graph,'stop' if r.va==pc else 'native',STOP if r.va==pc else '')
    entry,partition=layout(pinned(repo/X/'functions.tsv',PINS[X/'functions.tsv']),program,windows,watch);roots=pe.roots();hits,noise=raw_edges(pe,starts,watch)
    emitted_refs,coverage=emitted(gen,files,program,pe.lo,starts,windows,watch,details)
    refs,veto=classify_arrivals(windows,watch,typed_refs,aliases(pe,watch),edges(raw,watch),entry+roots,hits+emitted_refs)
    tuples={};proofs={}
    for pc,e in windows.items():
        t,proof=emit_window(pc,e,pe,got);why=sorted(set(partition[pc]+veto[pc]));proof.update(arrivals=refs[pc],veto=why);proofs[hx(pc)]=proof
        if why:causes[pc]='; '.join(why)
        else:tuples[pc]=t
    need(set(tuples).isdisjoint(causes) and set(tuples)|set(causes)==contacts.keys(),'inventory partition')
    frozen=gen.resolve()==(repo/W28/'generated').resolve()
    if frozen:need(len(contacts)==99 and sum(r.reason==STOP for r in contacts.values())==97 and len(windows)==42,'W28 named/shape census')
    report=dict(inputs=inputs,baseline_sites=sites_sha,baseline_catalog=cat_sha,provider=provider,named=len(contacts),direct=sum(r.reason==STOP for r in contacts.values()),local=len(windows),eligible=len(tuples),extra_ff15=extra,raw_only_relative_patterns_inside_listed_instructions=[(kind,hx(a),hx(b)) for kind,a,b in noise],pe_root_cells=len(roots),collars=proofs,holds={hx(pc):dict(reason=why,site=contacts[pc]._asdict(),actual_bytes=pe.code(pc,contacts[pc].n).hex(),before=[dict(pc=hx(v),mnemonic=details[v].name,bytes=pe.code(v,details[v].n).hex()) for v in sorted(details) if pc-13<=v<pc],resume_bytes=pe.code(pc+contacts[pc].n,details[pc+contacts[pc].n].n).hex() if pc+contacts[pc].n in details else '') for pc,why in sorted(causes.items())},initializer=initializer(program,details,pinned(repo/W28/'checks/constructors.tsv',PINS[W28/'checks/constructors.tsv']),pe),proposed_sha256=digest(table(tuples)))
    report['emitted_coverage']=coverage
    report['suffix_transfers']=dict(unique_matched_calls=sum(map(len,callers.values())),unique_ret=sum(r.kind=='ret' for r in suffix_rows.values()),register_bit_offsets=list(VOLATILE))
    suffix_transfers(suffix_rows,callers,got,pe)
    suffix,denied=suffixes(windows,suffix_rows,callers,got)
    report['continuations']=suffix
    report['continuation_holds']=list(map(hx,sorted(denied)))
    return tuples,report,raw,sv,plain


def canonical(word):
    need(re.fullmatch(r'0x[1-9a-f][0-9a-f]{0,7}',word),'noncanonical positive u32');return int(word,16)


def selection(data,sha,pool,plain):
    need(sha==digest(data) and data.startswith(HEADER) and data.endswith(b'\n') and b'\r' not in data,'unbound digest/TSV/LF');last=0;result={}
    for l in data[len(HEADER):].splitlines():
        rec=tuple(l.decode('ascii').split('\t'));need(len(rec)==9,'approval columns');a,o,r,s,f,p,n,al,c=rec;pc=canonical(a);need(pc>last,'unsorted or duplicate selection');last=pc
        own,res,slot,pushpc,extent,cleanpc=map(canonical,(o,r,s,p,n,c));need(res==pc+6==cleanpc and pushpc<pc and extent<=BOUND,'bad selection fields')
        if f=='aligned_allocate':need(pool.get(pc)==rec,'aligned tuple missing/mismatched/held')
        else:
            need(f=='c_allocate' and slot==0x8a45bc and al=='' and pc in plain,'unknown service or plain contact')
            actual_owner,raw=plain[pc];delta=pc-pushpc
            need(delta in (2,5) and actual_owner==own and raw[5:]==bytes.fromhex('ff15bc458a0083c404') and push(raw[5-delta:5])[0]==extent,'wrong plain owner, producer or cleanup')
        result[pc]=rec
    return result


def post(gen,raw,sv,approved,baseline_catalog):
    # Whole sites/services text projection. The plain rows are checked as
    # inventory deltas only; their semantic verifier is independent and mandatory.
    catalog=(gen/'generated.json').read_bytes();cat=json.loads(catalog)
    need(cat['inputs']['client']==PINS[EXE] and cat['inputs']['listing']==PINS[GZ] and cat['inputs']['functions']==PINS[X/'functions.tsv'],'different post identity')
    f=cat['files'];actual=pinned(gen/'sites.tsv',f['sites.tsv']);services=pinned(gen/'services.tsv',f['services.tsv'])
    return check_post(raw,sv,approved,cat,actual,services,unchanged_catalog=digest(catalog)==baseline_catalog)


def check_post(raw,sv,approved,cat,actual,services,*,unchanged_catalog=False):
    h=hashlib.sha256();seen=set()
    need((not approved and unchanged_catalog) or cat['inputs']['compiler'].get('runs/sho-aligned-storage-913311e/approved.tsv')==digest(table(approved)), 'post not bound to the exact separate approval file')
    for line in io.BytesIO(raw):
        if (a:=line.partition(b'\t')[0]) != b'va' and (pc:=int(a,16)) in approved:
            t=approved[pc];s=site(line);sym=IMPORT if t[4]=='aligned_allocate' else DLL+'!malloc';need((s.va,s.n,s.ops,s.owner,s.name,s.kind,s.target,s.reason)==(pc,6,4,int(t[1],16),'CALL','stop',0,'import:'+sym),'post source not an exact stopped contact');line=line.replace(b'\tstop\t\timport:'+sym.encode()+b'\n',b'\tservice\t\t\n');seen.add(pc)
        h.update(line)
    need(seen==approved.keys() and h.hexdigest()==digest(actual),'post not exact approved-only site delta');need(sv.startswith(SERVICES),'service columns');old=sv[len(SERVICES):].splitlines(keepends=True);by={int(l.split(b'\t',1)[0],16):l for l in old};need(len(by)==len(old) and not (by.keys() & approved.keys()),'duplicate existing service')
    for pc,t in approved.items():by[pc]=f'{pc:#x}\t{t[4]}\t{IMPORT if t[4]=="aligned_allocate" else DLL+"!malloc"}\n'.encode()
    need(services==SERVICES+b''.join(by[p] for p in sorted(by)),'post services do not match exact selection');return dict(sites_sha=digest(actual),services_sha=digest(services),scope='sites/services delta; no linked-code or traversal assertion')


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--repo',type=Path,default=Path('.'));ap.add_argument('--emit',action='store_true');ap.add_argument('--approved',type=Path);ap.add_argument('--approved-sha');ap.add_argument('--baseline',type=Path);ap.add_argument('--baseline-sha');ap.add_argument('--baseline-catalog-sha');ap.add_argument('--post',type=Path);ap.add_argument('--peer',type=Path);a=ap.parse_args()
    need(bool(a.approved)==bool(a.approved_sha) and bool(a.baseline)==bool(a.baseline_sha)==bool(a.baseline_catalog_sha) and (not a.post or a.approved) and (not a.emit or not any([a.approved,a.post,a.baseline,a.peer])),'incomplete pins or read-only mode')
    base=a.repo/W28/'generated';g=a.baseline or base
    rows,report,raw,sv,plain=analyze(a.repo,g,a.baseline_sha or PINS[W28/'generated/sites.tsv'],a.baseline_catalog_sha or PINS[W28/'generated/generated.json']);table_b=table(rows)
    if a.baseline:
        frozen,old_report,*_=analyze(a.repo,base,PINS[W28/'generated/sites.tsv'],PINS[W28/'generated/generated.json'])
        need(all(frozen.get(p)==r for p,r in rows.items()),'successor expands/changes frozen proposal')
        report['continuation_holds']=sorted(set(report['continuation_holds'])|set(old_report['continuation_holds']),key=lambda v:int(v,16))
    result={k:report[k] for k in ('local','named','direct','eligible','proposed_sha256','extra_ff15','continuation_holds')};result['held']=len(report['holds'])
    if a.approved:
        need(a.approved.name.lower()!='proposed.tsv' and a.approved.resolve()!=(Path(__file__).parent/'proposed.tsv').resolve(),'proposal is not an approval file')
        approved=selection(a.approved.read_bytes(),a.approved_sha,rows,plain);result['aligned_selected']=sum(t[4]=='aligned_allocate' for t in approved.values());result['plain_semantics_not_checked']=len(approved)-result['aligned_selected']
        need(not ({int(k,16) for k in report['continuation_holds']} & approved.keys()),'approved includes an old-volatile/unresolved continuation hold')
        if a.post:result['post']=post(a.post,raw,sv,approved,report['baseline_catalog'])
    if a.peer:
        b=a.peer.read_bytes();need(b==table_b,'peer proposal differs');result['peer_exact_sha']=digest(b)
    if a.emit:
        out=Path(__file__).parent
        (out/'proposed.tsv').write_bytes(table_b)
        (out/'receipt.json').write_bytes((json.dumps(report,indent=2,sort_keys=True)+'\n').encode('ascii'))
        (out/'continuation_holds.tsv').write_bytes(table({int(v,16):rows[int(v,16)] for v in report['continuation_holds'] if int(v,16) in rows}))
        holds={int(k,16):(hx(v['site']['owner']),v['reason']) for k,v in report['holds'].items()}
        holds.update({int(k,16):('',why) for k,why in report['extra_ff15'].items()})
        (out/'holds.tsv').write_bytes(('pc\towner\treason\n'+''.join(f'{p:#x}\t{o}\t{why}\n' for p,(o,why) in sorted(holds.items()))).encode('ascii'))
    print(json.dumps(result,sort_keys=True))


if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,OSError,struct.error) as e:raise SystemExit(f'refused: {e}')
