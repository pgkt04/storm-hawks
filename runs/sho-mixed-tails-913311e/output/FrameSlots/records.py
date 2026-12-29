"""Read only signed text, PE section records, AMD64 COFF symbols and relocations. No loader."""
from bisect import bisect_left
from collections import defaultdict
from dataclasses import dataclass
from hashlib import sha256
from pathlib import Path
import json
import re
import struct


def need(ok, msg):
    if not ok:
        raise ValueError(msg)


def digest(b):
    return sha256(b).hexdigest()


def signed(path, seal):
    b = path.read_bytes()
    need(digest(b) == seal, f'seal mismatch: {path}')
    return b


def one(seq, msg):
    it = iter(seq); v = next(it, None)
    need(v is not None and next(it, None) is None, msg)
    return v


def get(fmt, b, off):
    need(0 <= off <= len(b) - struct.calcsize(fmt), 'short input record')
    return struct.unpack_from(fmt, b, off)


def sl(b, at, n):
    need(0 <= at and 0 <= n and at+n <= len(b), 'field outside record')
    return b[at:at+n]


class PE:
    def __init__(self, blob):
        self.b = blob
        nt, = get('<I', blob, 60)
        need(blob[:2] == b'MZ' and blob[nt:nt+4] == b'PE\0\0', 'PE header')
        machine, ns = get('<HH', blob, nt+4)
        osz, = get('<H', blob, nt+20); opt = nt+24
        need(machine == 0x8664 and get('<H', blob, opt) == (0x20b,), 'not PE32+ AMD64')
        self.sec = {}
        for i in range(ns):
            name, vs, rva, rs, pos, flags = get('<8sIIII12xI', blob, opt+osz+i*40)
            name = name.rstrip(b'\0')
            need(name not in self.sec and pos+rs <= len(blob), 'PE section backing')
            self.sec[name] = rva, min(rs, vs), pos, flags
        for name, acc in ((b'.text', 0x60000000), (b'.rdata', 0x40000000), (b'.pdata', 0x40000000)):
            need(self.sec[name][3] & 0xe0000000 == acc, 'PE section flags')
        rva, n = get('<II', blob, opt+112+3*8)
        self.bounds = {}; prev = 0
        for a, z, uw in struct.iter_unpack('<III', self.cut(b'.pdata', rva, n)):
            need(prev <= a < z, 'non-unique unwind extent'); prev = z
            self.bounds[a] = z, uw

    def cut(self, sec, addr, n):
        base, size, pos, _ = self.sec[sec]
        need(base <= addr <= addr+n <= base+size, f'unmapped {sec!r} at {addr:#x}')
        return sl(self.b, pos+addr-base, n)


@dataclass
class Section:
    name: bytes
    idx: int
    size: int
    raw: int
    rel: list
    places: list

    def between(self, lo, hi):
        i = bisect_left(self.places, lo); j = bisect_left(self.places, hi)
        need(0 <= lo <= hi <= self.size and (i == 0 or self.places[i-1]+4 <= lo) and (j == 0 or self.places[j-1]+4 <= hi), 'split relocation field')
        return self.rel[i:j]


class Object:
    def __init__(self, path):
        self.b = path.read_bytes(); b = self.b
        m, n, _, sym, ns, opt, _ = get('<HHIIIHH', b, 0)
        need((m, opt) == (0x8664, 0), 'not AMD64 COFF')
        st = sym+18*ns; slen, = get('<I', b, st)
        need(st+slen <= len(b), 'invalid COFF string pool')
        def string(p):
            need(4 <= p < slen, 'COFF string offset'); e = b.find(b'\0', st+p, st+slen)
            need(e != -1, 'COFF name terminator'); return b[st+p:e]
        self.sym = {}; i = 0
        while i < ns:
            name, v, sec, _, _, aux = get('<8sIhHBB', b, sym+18*i)
            name = string(get('<I', name, 4)[0]) if name[:4] == bytes(4) else name.rstrip(b'\0')
            self.sym[i] = name, v, sec; i += 1+aux
        need(i == ns, 'COFF aux symbol count')
        self.sec = {}; self.secname = {}
        for idx in range(1,n+1):
            name, _, _, sz, raw, rp, _, nr, _, flags = get('<8sIIIIIIHHI', b, 20+(idx-1)*40)
            name = name.rstrip(b'\0'); name = string(int(name[1:])) if name.startswith(b'/') else name
            self.secname[idx] = name
            if flags & 0x1000 or name not in (b'.text', b'.rdata', b'.xdata', b'.pdata'):
                continue
            if flags & 0x1000000:
                need(nr == 65535, 'COFF relocation overflow flag'); nr = get('<I', b, rp)[0]-1; rp += 10
            rows = list(struct.iter_unpack('<IIH', sl(b,rp,10*nr)))
            need(name not in self.sec and raw+sz <= len(b), 'COFF section ambiguity')
            places = [r[0] for r in rows]
            need(all(x+4 <= y for x,y in zip(places,places[1:])) and (not places or places[-1]+4 <= sz), 'COFF relocation overlap')
            self.sec[name] = Section(name, idx, sz, raw, rows, places)

    def field(self, sec, offset, fmt='<i'):
        s = self.sec[sec]; need(0 <= offset <= s.size-struct.calcsize(fmt),'COFF offset')
        return get(fmt,self.b,s.raw+offset)[0]

    def section_ref(self, row, pos, typ, sec):
        at, i, t = row
        need((at,t) == (pos,typ) and self.sym[i] == (sec,0,self.sec[sec].idx),'wrong section relocation')


MAPSEC = re.compile(rb'([0-9a-f]+) ([0-9a-f]+) +\d+ +([^ ]+/bands/([0-9a-f]{8}\.cpp\.obj)):\((\.text|\.rdata|\.xdata|\.pdata)\)')
MAPNAME = re.compile(rb'([0-9a-f]+) 00000000 +0 +([^ ].*)')


class Map:
    def __init__(self, blob, stems):
        self.sec = {}; self.labels = defaultdict(set); self.rvas = defaultdict(set)
        for s in blob.splitlines():
            if b':(' in s:
                m = MAPSEC.fullmatch(s)
                if m and m[4] in stems:
                    key = m[4], m[5]; need(key not in self.sec, 'ambiguous map section')
                    self.sec[key] = int(m[1],16), int(m[2],16), m[3].decode('ascii')
            elif (m := MAPNAME.fullmatch(s)):
                n = m[2]; a = int(m[1],16)
                self.labels[a].add(n)
                if n.startswith(b'whole::') or n.startswith(b'bool whole::'):
                    self.rvas[n].add(a)


@dataclass(frozen=True)
class Ref:
    pos: int
    target: int
    kind: str
    # Structural identity independent of relayout. Full external signature or literal contents.
    value: tuple


@dataclass
class Arm:
    start: int
    blob: bytes
    ref: tuple

    def pieces(self):
        out = []; pos = self.start
        for r in self.ref:
            out.append((self.blob[pos-self.start:r.pos-self.start],r.value)); pos = r.pos+4
        return out, self.blob[pos-self.start:]


CASE = re.compile(rb'case (0x[0-9a-f]+):\n// guest \1 size=(\d+) ops=(\d+) kind=(\w+)\n([^\n]+)\n')
DEFAULT = b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'


def source(blob, member):
    head = b'Transfer '+member+b'([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'
    need(blob.count(head) == 1,'member source identity'); pos = blob.index(head)+len(head)
    rows = {}
    while (m := CASE.match(blob,pos)):
        pc = int(m[1],16); need(not rows or pc > prev, 'non-increasing source switch'); prev = pc
        rows[pc] = int(m[2]), int(m[3]), m[4], m[5]; pos = m.end()
    need(rows and blob.startswith(DEFAULT,pos), 'unsupported source case/default')
    return rows


def bind_vector(targets, pcs, start, end):
    keys = list(pcs); low, high = keys[0], keys[-1]
    need(len(targets) == high-low+1, 'dense vector width')
    default = one({t for k,t in enumerate(targets,low) if k not in pcs}, 'different hole labels')
    starts = [targets[k-low] for k in keys] + [default,end]
    need(start < starts[0] and all(a<b for a,b in zip(starts,starts[1:])), 'duplicated, permuted or escaped arm/default')
    return default, starts


def decorate(name,nargs):
    return (b'_ZN5whole'+str(len(name)).encode()+name+b'ERNS_6ClientEj'+b'y'*nargs,
            b'whole::'+name+b'(whole::Client&, unsigned int'+b', unsigned long long'*nargs+b')')


SPECIAL = {
    b'_ZN5whole4stopEjPKcS1_': b'whole::stop(unsigned int, char const*, char const*)',
    b'_ZN5whole6branchEjjjb': b'whole::branch(unsigned int, unsigned int, unsigned int, bool)',
    b'_ZN5whole3retERNS_6ClientEjhj': b'whole::ret(whole::Client&, unsigned int, unsigned char, unsigned int)',
    b'_ZN5whole11move_stringILj4EQooeqT_Li1EeqT_Li4EEEbRN5pcode7integer7MachineEj': b'bool whole::move_string<4u>(pcode::integer::Machine&, unsigned int)',
}


def external(sn):
    if sn in SPECIAL: return SPECIAL[sn]
    m = re.fullmatch(rb'_ZN5whole\d+(op_\w+_[0-9a-f]{16})ERNS_6ClientEj(y*)',sn)
    need(m is not None, f'unrecognized external {sn!r}')
    cof, label = decorate(m[1],len(m[2])); need(cof == sn,'external signature'); return label


def gather(build, mp, pe, stem, member, src):
    coords = {k:mp.sec[(stem,k)] for k in (b'.text',b'.rdata',b'.xdata',b'.pdata')}
    path = one({p for _,_,p in coords.values()}, 'mixed COFF objects')
    objpath = (build/path).resolve(); need(objpath.is_relative_to(build.resolve()) and objpath.name.encode()==stem, 'COFF object origin')
    c = Object(objpath); tx = c.sec[b'.text']; rd = c.sec[b'.rdata']; tb, rb, xb = [coords[k][0] for k in (b'.text',b'.rdata',b'.xdata')]
    need(all(c.sec[k].size == coords[k][1] for k in coords),'COFF/map input bounds')
    sym, dem = decorate(member,0); origin = one((v for s,v,sec in c.sym.values() if s==sym and sec==tx.idx), 'member COFF symbol'); start = tb+origin
    need(mp.rvas[dem]=={start} and mp.labels[start]=={dem}, 'member linker label')
    end, uw = pe.bounds[start]; stop = end-tb; who = pe.cut(b'.text',start,end-start)
    # Exact .pdata triple and its three AMD64 ADDR32NB section identities, then complete 8-byte UNWIND_INFO.
    pd = c.sec[b'.pdata']; x = c.sec[b'.xdata']; rec = one(((k,z,w) for k,(a,z,w) in enumerate(struct.iter_unpack('<III',sl(c.b,pd.raw,pd.size))) if a==origin), 'member COFF runtime record')
    k,z,w = rec; need((tb+z,xb+w)==(end,uw) and w+8 <= x.size,'COFF/PE extent or unwind pointer')
    for d,s in enumerate((b'.text',b'.text',b'.xdata')):
        field = k*12+d*4; c.section_ref(one(pd.between(field,field+4),'COFF runtime field'),field,3,s)
    unwind = pe.cut(b'.rdata',uw,8); need(not x.between(w,w+8) and unwind==sl(c.b,x.raw+w,8),'COFF/PE UNWIND_INFO')
    objtext = sl(c.b,tx.raw+origin,end-start); rels = tx.between(origin,stop); refs = []; prev = 0
    for i,(p,j,t) in enumerate(rels):
        q=p-origin; need(t==4 and who[prev:q]==objtext[prev:q], 'COFF/PE opaque span or REL32 type'); prev=q+4
        dest=tb+p+4+get('<i',who,q)[0]; add=c.field(b'.text',p); sn,v,sc=c.sym[j]
        if sn==b'.rdata':
            c.section_ref((p,j,t),p,4,b'.rdata'); need(0<=add<rd.size and dest==rb+add,'rodata REL32 target')
            if i==0:
                vector=dest; ptr=add; kind='vector'; value=('vector',)
            else:
                nul = c.b.find(b'\0',rd.raw+add, min(rd.raw+rd.size,rd.raw+add+1024)); need(nul>rd.raw+add,'literal terminator')
                literal = c.b[rd.raw+add:nul+1]; need(not rd.between(add,add+len(literal)) and literal==pe.cut(b'.rdata',dest,len(literal)) and all(32<=h<127 for h in literal[:-1]),'typed constant is not a bound literal'); kind='str'; value=('str',literal[:-1])
        else:
            expect=external(sn); need(i>0 and add==v==0 and mp.labels[dest]=={expect} and mp.rvas[expect]=={dest},'wrong call destination or alias')
            need(sc==0 or c.secname[sc]==b'.text$'+sn, 'wrong COFF external section'); kind='call'; value=('call',sn,expect)
        refs.append(Ref(tb+p,dest,kind,value))
    need(who[prev:]==objtext[prev:] and refs and refs[0].kind=='vector','incomplete compiler-text proof')
    low,high = next(iter(src)), next(reversed(src)); count=high-low+1; vecrows = rd.between(ptr,ptr+4*count); need(len(vecrows)==count,'vector relocations missing')
    targets = []
    for k,row in enumerate(vecrows):
        pos=ptr+4*k; c.section_ref(row,pos,4,b'.text'); v=get('<i',pe.cut(b'.rdata',rb+pos,4),0)[0]
        need(tb+c.field(b'.rdata',pos)==rb+pos+4+v,'unbound vector slot'); targets.append(vector+v)
    default, starts=bind_vector(targets,src,start,end); idx=[r.pos for r in refs]; arms={}
    def arm(a,b):
        rr=tuple(refs[bisect_left(idx,a):bisect_left(idx,b)]); need(all(r.pos+4<=b for r in rr),'partial arm relocation'); return Arm(a,who[a-start:b-start],rr)
    header=arm(start,starts[0]); need(header.ref==(refs[0],),'unexpected prefix relocation count')
    for key,a,b in zip([*src,None],starts,starts[1:]): arms[key]=arm(a,b)
    return dict(header=header,arms=arms,unwind=unwind,src=src,low=low,high=high,vector=vector,default=default,end=end,
                raw_sha=digest(who),object_sha=digest(c.b),object_path=path,slots=count,relocs=len(refs),uw_rva=uw)
