"""W27 release-source windows. Compare fixed bytes, graph literals and metadata only."""
import argparse
from bisect import bisect_right
from collections import Counter, deque
from dataclasses import dataclass, replace
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct
import sys


A = 'runs/sho-allocation-sites-913311e/'
X = 'runs/sho-script-owners-913311e/export/'
L = 'runs/sho-lifetime-913311e/approved.tsv'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
IX = X+'indexed/'
GZ = IX+'sho.text.jsonl.gz'
SITES = A+'generated/sites.tsv'
SERVICES = A+'generated/services.tsv'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    L: '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    A+'approved.tsv': 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',
    A+'INDEX.json': 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',
    SITES: 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5',
    SERVICES: 'f36a16b910c371aa17bde818da40008fb4c3aefab56db3501acbaf4091a3cfee',
    X+'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    IX+'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    GZ: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    GZ+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    GZ+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    GZ+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
}
HEADER = 'pc owner resume target slot service push size cleanup'
WINDOW = 'pc source push'
GUARD = 'pc source test branch target push cleanup'
PROVIDERS = {0x694fc6: (0x8a46a0, 'release_new', '??3@YAXPAX@Z'),
             0x69501a: (0x8a4658, 'release_array', '??_V@YAXPAX@Z')}
HOLDS = {0x62216d, 0x65a235, 0x62310a, 0x5a744b, 0x6a3f34, 0x6a3f3f, 0x621368, 0x68aa7c}
REGS = 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()


def require(ok, why):
    if not ok:
        raise ValueError(why)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def read(root, path):
    data = (root/path).read_bytes()
    require(sha(data) == PINS[path], 'digest mismatch: '+path)
    return data


def rows(data, names):
    lines = iter(data.decode('ascii').splitlines())
    fields = names.split()
    require(next(lines, '').split('\t') == fields, 'wrong header: '+names)
    for line in lines:
        parts = line.split('\t')
        require(len(parts) == len(fields), 'wrong column count')
        yield parts


def render(header, records):
    return ('\t'.join(header.split())+'\n'+''.join('\t'.join(r)+'\n' for r in records)).encode('ascii')


def subset(data, digest, pool):
    require(sha(data) == digest, 'selection digest mismatch')
    ordered = list(rows(data, HEADER))
    require(render(HEADER, ordered) == data, 'not canonical ASCII/LF TSV')
    previous = -1
    for row in ordered:
        pc = int(row[0], 16)
        require(pc > previous and tuple(row) == pool.get(pc), f'not ordered unique exact local subset: {pc:#x}')
        previous = pc
    return [int(r[0],16) for r in ordered]


class PE:
    def __init__(self, b):
        self.data = b
        nt, = struct.unpack_from('<I', b, 60)
        opt = nt+24
        require(b[:2] == b'MZ' and b[nt:nt+6] == b'PE\0\0L\x01' and b[opt:opt+2] == b'\x0b\x01', 'not PE32 i386')
        self.base, = struct.unpack_from('<I', b, opt+28)
        nsec, = struct.unpack_from('<H', b, nt+6)
        size, = struct.unpack_from('<H', b, nt+20)
        self.sections = []
        for off in range(opt+size, opt+size+40*nsec, 40):
            name, virtual, rv, raw, pos, perm = struct.unpack_from('<8sIIII12xI', b, off)
            self.sections.append((rv, rv+min(virtual,raw), pos, name.rstrip(b'\0'), perm>>29))
        def directory(i):
            return struct.unpack_from('<II', b, opt+96+i*8)
        require(self.base == 0x400000 and struct.unpack_from('<I', b, opt+92) == (16,) and
                directory(11) == directory(13) == (0,0), 'unexpected image, bound or delay table')
        self.imports = self.import_table(*directory(1), *directory(12))

    def get(self, rv, n, section=b'.rdata', access=2):
        matches = [(pos+rv-lo, name, perm) for lo,hi,pos,name,perm in self.sections if lo <= rv and rv+n <= hi]
        require(n > 0 and len(matches) == 1 and matches[0][1:] == (section,access), 'PE range/permissions')
        start = matches[0][0]
        require(start+n <= len(self.data), 'truncated PE range')
        return self.data[start:start+n]

    def text(self, pc, n):
        return self.get(pc-self.base, n, b'.text', 3)

    def import_table(self, first, length, iat, span):
        def name(rv):
            s = bytearray()
            for i in range(512):
                ch = self.get(rv+i,1)
                if ch == b'\0':
                    return s.decode('ascii')
                s.extend(ch)
            raise ValueError('unterminated name')
        result = {}
        require(length%20 == 0 and span%4 == 0, 'import extents')
        for desc in range(first, first+length, 20):
            ilt, stamp, chain, dll, ft = struct.unpack('<5I', self.get(desc,20))
            if not any((ilt,stamp,chain,dll,ft)):
                return result
            require(ilt and ft and dll and stamp == chain == 0 and iat <= ft and (ft-iat)%4 == 0, 'not ordinary import')
            module = name(dll)
            for off in range(0, iat+span-ft, 4):
                hint, = struct.unpack('<I', self.get(ilt+off,4))
                require(self.get(ft+off,4) == struct.pack('<I', hint), 'ILT/IAT disagreement')
                if not hint:
                    break
                slot = self.base+ft+off
                require(slot not in result, 'aliased IAT ownership')
                result[slot] = module, None if hint & 0x80000000 else name(hint+2)
            else:
                raise ValueError('unterminated IAT')
        raise ValueError('unterminated descriptors')


class Layout:
    def __init__(self, data):
        self.spans = []
        self.thunks = {}
        self.ordinary = set()
        self.entries = set()
        for va, name, thunk, _, count, ranges in rows(data, 'entry_va name thunk name_source body_byte_count inclusive_ranges'):
            owner = int(va,16)
            spans = [tuple(int(x,16) for x in s.split('-')) for s in ranges.split(';')]
            require(owner not in self.entries and any(a <= owner <= b for a,b in spans) and
                    all(a <= b for a,b in spans) and sum(b-a+1 for a,b in spans) == int(count), 'owner body')
            self.entries.add(owner)
            self.spans.extend((a,b+1,owner) for a,b in spans)
            if thunk == '1':
                self.thunks[owner] = spans
            elif thunk == '0' and name == f'FUN_{owner:08x}':
                self.ordinary.add(owner)
        self.spans.sort()
        require(all(a[1] <= b[0] for a,b in zip(self.spans,self.spans[1:])), 'overlapping owner bodies')
        self.starts = [s[0] for s in self.spans]

    def covers(self, owner, lo, end):
        i = bisect_right(self.starts, lo)-1
        return i >= 0 and lo < end <= self.spans[i][1] and self.spans[i][2] == owner


@dataclass(frozen=True)
class Site:
    pc: int
    code: bytes
    count: int
    owner: int
    name: str
    kind: str = 'native'
    target: int = 0
    reason: str = ''

    @property
    def end(self):
        return self.pc+len(self.code)


def site(line, pe):
    v,n,k,o,m,f,t,r = line.rstrip(b'\r\n').decode('ascii').split('\t')
    pc = int(v,16)
    return Site(pc,pe.text(pc,int(n)),int(k),int(o or '0',16),m,f,int(t or '0',16),r)


def baseline(root):
    index = json.loads(read(root,A+'INDEX.json'))
    require(index['input_sha256'] == PINS[IMAGE] and index['export']+'/' == X and
            all(index['integrity'][k[len(A):]] == PINS[k] for k in (SITES,SERVICES)), 'W25 identity')
    old = {int(r[0],16):r for k in (L,A+'approved.tsv') for r in rows(read(root,k),HEADER)}
    active = {int(p,16):(service,imp) for p,service,imp in rows(read(root,SERVICES),'va service import')}
    require(len(active) == 1902 and all(active[p][0] == r[5] for p,r in old.items()), 'legacy service set')
    releases = {}
    for pc,(service,imp) in active.items():
        if service.startswith('release_'):
            target = int(old[pc][3],16)
            slot, family, name = PROVIDERS[target]
            require((service,imp,old[pc][4]) == (family,'MSVCR80.dll!'+name,hex(slot)), 'legacy identity')
            releases[pc] = target
    require(set(releases) == {0x403b0a,0x605e7b,0x62236c}, 'legacy release set')
    return set(active) | set(old) | HOLDS, releases


def arrival(refs, source, dest):
    # Keep the unique direct origin, or -1 for more than one. Duplicate
    # observations from W25 and the indexed graph are the same literal edge.
    if refs.setdefault(dest,source) != source:
        refs[dest] = -1


def guard_bytes(code, r):
    if code == bytes((0x85,0xc0+9*r)):
        return 'TEST'
    if len(code) == 2 and code[0] == 0x3b and code[1] >> 3 == 0x18+r and code[1]&7 not in (r,4):
        return 'CMP'
    return None


def census(root, pe, layout, denied, releases, refs):
    # Retain only the four preceding rows, CALL and its physical successor.
    seen = Counter()
    candidates, thunks, landings = {}, {}, {}
    known = {}
    recent = deque(maxlen=6)
    targets = tuple(b'\tCALL\t'+k+b'\t'+hex(t).encode()+b'\t' for k in (b'stop',b'service') for t in PROVIDERS)
    h = hashlib.sha256()
    with (root/SITES).open('rb') as stream:
        header = stream.readline()
        require(header.split() == b'va size ops owner mnemonic kind target reason'.split(), 'site header')
        h.update(header)
        previous_end = 0
        for line in stream:
            h.update(line)
            v,n,_ = line.split(b'\t',2)
            pc, width = int(v,16), int(n)
            require(previous_end <= pc and width > 0, 'overlapping W25 site')
            previous_end = pc+width
            if b'\t0x' in line:
                t = line.split(b'\t',7)[6]
                if t:
                    arrival(refs,pc,int(t,16))
            if pc in PROVIDERS:
                thunks[pc] = site(line,pe)
            if pc in landings:
                landings[pc] = site(line,pe)
            recent.append(line)
            if len(recent) < 6 or b'\tCALL\t' not in recent[-2] or not any(s in recent[-2] for s in targets):
                continue
            call = site(recent[-2],pe)
            require(call.code == b'\xe8'+struct.pack('<i',call.target-call.pc-5), 'not E8 rel32')
            if call.kind == 'service':
                known[call.pc] = call.target
                continue
            require(call.reason == 'call-thunk', 'unexpected direct disposition')
            seen['stopped'] += 1
            if not call.owner:
                continue
            seen['owned'] += 1
            clean = site(line,pe)
            if clean.pc != call.end or clean.code != b'\x83\xc4\x04':
                continue
            seen['immediate_cleanup'] += 1
            push = site(recent[-3],pe)
            if push.pc != call.pc-1 or len(push.code) != 1 or not 0x50 <= push.code[0] <= 0x57 or push.code == b'\x54':
                continue
            seen['joint'] += 1
            if call.pc in denied:
                seen['prior_or_veto'] += 1
                continue
            if call.owner not in layout.ordinary:
                seen['nonordinary'] += 1
                continue
            prefix = [site(b,pe) for b in list(recent)[:3]]
            if prefix[-1].name == 'MOV':
                prefix = prefix[-1:]
            elif prefix[0].name != 'MOV' or prefix[1].name not in ('TEST','CMP') or prefix[2].name != 'JZ':
                continue
            code = prefix[0].code
            reg = push.code[0]-0x50
            if not ((code[0] == 0xa1 and reg == 0) or (code[0] == 0x8b and len(code) >= 2 and
                     code[1] < 0xc0 and (code[1] >> 3 & 7) == reg)):
                continue
            if len(prefix) == 3:
                if guard_bytes(prefix[1].code,reg) != prefix[1].name or prefix[2].target != clean.end:
                    continue
                landings[prefix[2].target] = None
            candidates[call.pc] = prefix + [push,call,clean]
    require(h.hexdigest() == PINS[SITES], 'W25 site digest')
    require(known == releases and [seen[k] for k in ('stopped','owned','immediate_cleanup','joint')] ==
            [4380,4243,2890,2830], 'release census')
    require(set(thunks) == PROVIDERS.keys() and all(landings.values()), 'missing provider or branch landing')
    return candidates, thunks, landings, seen


TRANSFER = re.compile(rb'\["(?:CALL|BRANCH|CBRANCH)",null,\[\["ram",([0-9]+),')


def listing(root, wanted, refs):
    index = json.loads(read(root,IX+'index.json'))
    require((index['sha256'],index['language'],index['ram_id']) == (PINS[IMAGE],'x86:LE:32:default',417), 'index identity')
    for path in (GZ,GZ+'.widths',GZ+'.tsv',GZ+'.registers.tsv'):
        require(index['artifacts'][Path(path).name] == PINS[path], 'artifact digest')
    registers = {(int(off,16),int(n)):name for off,n,name in rows(read(root,GZ+'.registers.tsv'),'offset bytes name')}
    expected = {(i*4,4):name for i,name in enumerate(REGS)}
    expected.update({(512,1):'CF',(514,1):'PF',(518,1):'ZF',(519,1):'SF',(523,1):'OF'})
    require(expected.items() <= registers.items(), 'register selectors')
    blob, widths = read(root,GZ), read(root,GZ+'.widths')
    p = w = last = 0
    graph = {}
    for band,off,n,count,_,_,_,wo,wn in rows(read(root,GZ+'.tsv'),
            'band_va file_offset compressed_bytes instructions decoded_bytes ops empty_ops widths_offset widths_bytes'):
        require((p,w) == (int(off),int(wo)), 'index discontinuity')
        data = memoryview(blob)[p:p+int(n)]
        require(sha(data) == index['bands'][band], 'indexed band')
        lines = gzip.decompress(data).splitlines()
        require(len(lines) == int(count), 'index row count')
        for line in lines:
            first = line.index(b',')
            pc = int(line[1:first])
            length = int(line[first+1:line.index(b',',first+1)])
            require(last <= pc and length > 0, 'overlapping W22 instruction')
            last = pc+length
            start = w
            w += line.count(b'["space",')
            if b'[["ram",' in line:
                for edge in TRANSFER.finditer(line):
                    arrival(refs,pc,int(edge[1]))
            if pc in wanted:
                row = wanted[pc]
                va,size,name,ops = json.loads(line)
                require((va,size,name,len(ops)) == (pc,len(row.code),row.name,row.count), f'W22/W25 row {pc:#x}')
                graph[pc] = ops,widths[start:w]
        require(w == int(wo)+int(wn), 'selector band extent')
        p += int(n)
    require((p,w) == (len(blob),len(widths)) and graph.keys() == wanted.keys(), 'missing indexed rows/widths')
    return graph


# Static graph literals. These helpers construct selector tuples, never values of
# guest registers, flags, stack words, pointers or expressions.
def reg(i): return ['register',4*i,4]
def flag(i): return ['register',i,1]
def tmp(i,n=4): return ['unique',i,n]
def const(i,n=4): return ['const',i,n]
def ram(i): return ['ram',i,4]
def op(name,out,*args): return [name,out,list(args)]
SP = reg(4)
SPACE = ['space','ram',0]
DOWN = op('INT_SUB',SP,SP,const(4))


def status(x):
    a,b,c = tmp(301056),tmp(301312,1),tmp(301568,1)
    return [op('INT_SLESS',flag(519),x,const(0)), op('INT_EQUAL',flag(518),x,const(0)),
            op('INT_AND',a,x,const(255)), op('POPCOUNT',b,a), op('INT_AND',c,b,const(1,1)),
            op('INT_EQUAL',flag(514),c,const(0,1))]


def mov(code, r):
    if code[:1] == b'\xa1':
        require(len(code) == 5 and r == 0, 'A1 dword destination')
        return [op('COPY',reg(0),ram(int.from_bytes(code[1:],'little')))], b''
    require(len(code) >= 2 and code[0] == 0x8b and code[1]>>3&7 == r and code[1] < 0xc0, 'not memory MOV to pushed GPR')
    mode,base = code[1]>>6, code[1]&7
    pre = []
    if mode == 0:
        if base == 4:
            require(len(code) == 3 and code[2]&7 != 5 and code[2]>>3&7 != 4, 'indexed SIB')
            addr = tmp(27648)
            pre = [op('INT_MULT',tmp(27136),reg(code[2]>>3&7),const(1 << (code[2]>>6))),
                   op('INT_ADD',addr,reg(code[2]&7),tmp(27136))]
        else:
            require(base != 5 and len(code) == 2, 'non-base MOV')
            addr = reg(base)
    else:
        sib = base == 4
        require(len(code) == 2+sib+(1 if mode == 1 else 4) and (not sib or code[2] == 0x24), 'displaced MOV extent/SIB')
        disp = const(int.from_bytes(code[2+sib:],'little',signed=True) & 0xffffffff)
        addr = tmp(((30208,32512) if sib else (26112,26624))[mode-1])
        pre = [op('INT_ADD',addr,*((disp,SP) if sib else (reg(base),disp)))]
    val = tmp(94720)
    return pre+[op('LOAD',val,SPACE,addr),op('COPY',reg(r),val)], b'\x04'


def exact(graph, row, name, code, ops, widths=b'', kind='native', target=0, reason=''):
    require((row.name,row.code,row.count,row.kind,row.target,row.reason) == (name,code,len(ops),kind,target,reason)
            and graph[row.pc] == (ops,widths), f'{name} literal mismatch at {row.pc:#x}')


def provider(pe, layout, graph, row):
    target = row.pc
    slot,_,symbol = PROVIDERS[target]
    require(layout.thunks.get(target) == [(target,target+5)] and row.owner == target, 'provider body')
    require([p for p,x in pe.imports.items() if x == ('MSVCR80.dll',symbol)] == [slot] and
            pe.data.count(struct.pack('<I',slot)) == 1, 'import identity or ambiguous slot reference')
    exact(graph,row,'JMP',b'\xff\x25'+struct.pack('<I',slot),[op('BRANCHIND',None,ram(slot))],
          kind='stop',reason='indirect-or-local-branch')


def prove(window, graph, layout, landings, denied):
    require(len(window) in (4,6), 'not contiguous source vocabulary')
    source = window[0]
    push,call,clean = window[-3:]
    pc,owner = call.pc,call.owner
    require(pc not in denied and call.target in PROVIDERS, 'prior, hold or unknown target')
    require(owner in layout.ordinary and layout.covers(owner,source.pc,clean.end) and
            all(s.owner == owner for s in window) and all(a.end == b.pc for a,b in zip(window,window[1:])), 'owner or gap')
    require(len(push.code) == 1 and 0x50 <= push.code[0] <= 0x57 and push.code != b'\x54', 'not single non-ESP PUSH')
    r = push.code[0]-0x50
    exact(graph,source,'MOV',source.code,*mov(source.code,r))
    if len(window) == 6:
        test,branch = window[1:3]
        guard = guard_bytes(test.code,r)
        require(guard, 'not full-register TEST self or CMP pushed,other')
        if guard == 'TEST':
            val = tmp(673280)
            graph_prefix = [op('COPY',flag(512),const(0,1)),op('COPY',flag(523),const(0,1)),
                            op('INT_AND',val,reg(r),reg(r))]
        else:
            other,val = tmp(404736),tmp(405248)
            graph_prefix = [op('COPY',other,reg(test.code[1]&7)), op('INT_LESS',flag(512),reg(r),other),
                            op('INT_SBORROW',flag(523),reg(r),other),op('INT_SUB',val,reg(r),other)]
        exact(graph,test,guard,test.code,graph_prefix+status(val))
        dest = branch.target
        landing = landings.get(dest)
        require(landing and landing.pc == dest == clean.end == branch.end+9 and landing.owner == owner and
                landing.kind == 'native' and layout.covers(owner,dest,landing.end), 'guard landing')
        exact(graph,branch,'JZ',b'\x74\x09',[op('CBRANCH',None,ram(dest),flag(518))],kind='branch',target=dest)
    arg = tmp(267520)
    exact(graph,push,'PUSH',bytes((0x50+r,)),[op('COPY',arg,reg(r)),DOWN,op('STORE',None,SPACE,SP,arg)],b'\x08')
    target = call.target
    resume = pc+5
    exact(graph,call,'CALL',b'\xe8'+struct.pack('<i',target-resume),[DOWN,op('STORE',None,SPACE,SP,const(resume)),
          op('CALL',None,ram(target))],b'\x08','stop',target,'call-thunk')
    exact(graph,clean,'ADD',b'\x83\xc4\x04',[op('INT_CARRY',flag(512),SP,const(4)),op('INT_SCARRY',flag(523),SP,const(4)),
          op('INT_ADD',SP,SP,const(4))]+status(SP))
    slot,family,_ = PROVIDERS[target]
    return (hex(pc),hex(owner),hex(resume),hex(target),hex(slot),family,hex(push.pc),'',hex(clean.pc))


def aliases(data, watched):
    # Every four-byte little-endian window, including unaligned file offsets.
    hit = set()
    view = memoryview(data)
    for shift in range(4):
        stop = len(data)-(len(data)-shift)%4
        hit.update(v for v, in struct.iter_unpack('<I',view[shift:stop]) if v in watched)
    return hit


def exposure(window, entries, refs, literals):
    source, clean = window[0], window[-1]
    for pc in range(source.pc+1,clean.end):
        if pc in entries or pc in refs:
            return 'entry_or_transfer'
        if pc in literals:
            return 'absolute_alias'
    if len(window) == 6:
        if clean.end in entries or clean.end in literals or refs.get(clean.end) != window[2].pc:
            return 'shared_guard_landing'
    return None


def review(root):
    denied, old = baseline(root)
    pe = PE(read(root,IMAGE))
    layout = Layout(read(root,X+'functions.tsv'))
    refs = {}
    candidates, thunks, landings, stats = census(root,pe,layout,denied,old,refs)
    wanted = {s.pc:s for window in candidates.values() for s in window}
    wanted.update(thunks)
    wanted.update(landings)
    graph = listing(root,wanted,refs)
    literals = aliases(pe.data,{v for w in candidates.values() for v in range(w[0].pc+1,w[-1].end+1)})
    for row in thunks.values():
        provider(pe,layout,graph,row)
    pool, windows, guards = {}, [], []
    for pc,window in candidates.items():
        row = prove(window,graph,layout,landings,denied)
        hold = exposure(window,layout.entries,refs,literals)
        if hold:
            stats[hold] += 1
            continue
        if len(window) == 6:
            source,test,branch,push,_,clean = window
            guards.append(tuple(map(hex,(pc,source.pc,test.pc,branch.pc,branch.target,push.pc,clean.pc))))
            stats[test.name] += 1
        pool[pc] = row
        windows.append((row[0],hex(window[0].pc),row[6]))
        stats[row[5]] += 1
        stats['adjacent' if len(window) == 4 else 'guarded'] += 1
    require(pool, 'empty argument inventory')
    return pool, windows, guards, stats


def controls():
    """Invented addresses and literal records only; no evaluation or execution."""
    start = 0x401000
    layout_data = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n'
    ordinary = b'00401000\tFUN_00401000\t0\tDEFAULT\t64\t00401000-0040103f\n'
    layout = Layout(layout_data+ordinary)
    def fixture(target, guarded, cmp=False):
        window, graph = [], {}
        def add(name, raw, ops, widths=b'', kind='native', dest=0, reason=''):
            pc = window[-1].end if window else start
            window.append(Site(pc,raw,len(ops),start,name,kind,dest,reason))
            graph[pc] = ops,widths
        addr,val = tmp(26112),tmp(94720)
        add('MOV',b'\x8b\x4b\xfc',[op('INT_ADD',addr,reg(3),const(0xfffffffc)),op('LOAD',val,SPACE,addr),
             op('COPY',reg(1),val)],b'\x04')
        if cmp:
            v,t = tmp(405248),tmp(404736)
            add('CMP',b'\x3b\xcb',[op('COPY',t,reg(3)),op('INT_LESS',flag(512),reg(1),t),
                op('INT_SBORROW',flag(523),reg(1),t),op('INT_SUB',v,reg(1),t)]+status(v))
        elif guarded:
            v = tmp(673280)
            add('TEST',b'\x85\xc9',[op('COPY',flag(512),const(0,1)),op('COPY',flag(523),const(0,1)),
                op('INT_AND',v,reg(1),reg(1))]+status(v))
        if guarded:
            add('JZ',b'\x74\x09',[op('CBRANCH',None,ram(start+16),flag(518))],b'','branch',start+16)
        arg = tmp(267520)
        add('PUSH',b'\x51',[op('COPY',arg,reg(1)),DOWN,op('STORE',None,SPACE,SP,arg)],b'\x08')
        resume = window[-1].end+5
        add('CALL',b'\xe8'+struct.pack('<i',target-resume),[DOWN,op('STORE',None,SPACE,SP,const(resume)),
            op('CALL',None,ram(target))],b'\x08','stop',target,'call-thunk')
        add('ADD',b'\x83\xc4\x04',[op('INT_CARRY',flag(512),SP,const(4)),op('INT_SCARRY',flag(523),SP,const(4)),
            op('INT_ADD',SP,SP,const(4))]+status(SP))
        landing = Site(start+16,b'\x8b\xc0',1,start,'MOV')
        return window, graph, {landing.pc:landing}
    denied = []
    def refuse(label, fn, *args):
        try:
            fn(*args)
        except ValueError:
            denied.append(label)
        else:
            raise ValueError('accepted hostile control: '+label)
    pool = {}
    for guarded,target in enumerate(PROVIDERS):
        w, g, land = fixture(target,guarded)
        pool[w[-2].pc] = prove(w,g,layout,land,set())
    def change(label, idx, **kwargs):
        modified = list(w)
        modified[idx] = replace(w[idx],**kwargs)
        refuse(label,prove,modified,g,layout,land,set())
    for i,raw,label in [(0,'8b43fc','MOV wrong dest'),(0,'8b4b04','MOV disp'),(0,'8bc9fc','register copy'),
                        (0,'894bfc','store'),(1,'85c1','TEST wrong register'),(2,'7509','JNZ'),(2,'7408','JZ byte'),
                        (3,'54','ESP'),(3,'50','different PUSH'),(4,'e900000000','JMP'),(4,'e800000000','rel32'),
                        (5,'83c408','cleanup size'),(5,'83ec04','cleanup direction')]:
        change(label,i,code=bytes.fromhex(raw))
    change('changed family',4,target=0x694fc6)
    change('prior service',4,kind='service',reason='')
    change('stop reason',4,reason='policy')
    change('caller split',3,owner=start+8)
    change('PUSH gap',3,pc=w[3].pc-1)
    change('guard enters cleanup',2,target=w[-1].pc)
    change('unknown landing',2,target=start+17)
    refuse('prior pc',prove,w,g,layout,land,{w[-2].pc})
    refuse('extra row',prove,w[:2]+w[1:],g,layout,land,set())
    refuse('special owner',prove,w,g,Layout(layout_data+ordinary.replace(b'FUN_',b'Catch_All@')),land,set())
    refuse('thunk owner',prove,w,g,Layout(layout_data+ordinary.replace(b'\t0\t',b'\t1\t')),land,set())
    refuse('body overrun',prove,w,g,Layout(layout_data+ordinary.replace(b'64',b'15').replace(b'103f',b'100e')),land,set())
    refuse('overlapping owners',Layout,layout_data+ordinary+b'00401001\tFUN_00401001\t0\tDEFAULT\t1\t00401001-00401001\n')
    for i,row in enumerate(w):
        ops,width = g[row.pc]
        refuse(row.name+' selector',prove,w,{**g,row.pc:(ops,b'\x04' if width!=b'\x04' else b'\x08')},layout,land,set())
        for j,item in enumerate(ops):
            changed = list(ops)
            changed[j] = [item[0],item[1],item[2][:-1]+[const(0,2)]]
            refuse(f'{row.name} operand {j}',prove,w,{**g,row.pc:(changed,width)},layout,land,set())
    w,g,land = fixture(0x694fc6,True,True)
    prove(w,g,layout,land,set())
    change('CMP opposite operand',1,code=b'\x3b\xd9')
    change('CMP ESP',1,code=b'\x3b\xcc')
    change('CMP self',1,code=b'\x3b\xc9')
    change('CMP new right register',1,code=b'\x3b\xca')
    branch,landing = w[2].pc,w[-1].end
    refs = {}
    arrival(refs,branch,landing)
    arrival(refs,branch,landing)
    require(exposure(w,{start},refs,set()) is None,'qualified guard bypass')
    literal = aliases(b'xy'+struct.pack('<I',w[3].pc),{w[3].pc})
    for label,entries,edges,raw in [('external PUSH',set(),{**refs,w[3].pc:1},set()),
                                    ('absolute PUSH',set(),refs,literal),('external landing',set(),{landing:1},set()),
                                    ('missing guard edge',set(),{},set()),('absolute landing',set(),refs,{landing}),
                                    ('entry in E8',{w[4].pc+1},refs,set())]:
        require(exposure(w,entries,edges,raw), 'accepted '+label)
        denied.append(label)
    arrival(refs,1,landing)
    require(exposure(w,set(),refs,set()) == 'shared_guard_landing', 'accepted second guard origin')
    denied.append('shared guard origin')
    selected = list(pool.values())
    data = render(HEADER,selected[:1])
    require(subset(data,sha(data),pool) == [next(iter(pool))], 'proper subset')
    empty = render(HEADER,[])
    require(subset(empty,sha(empty),pool) == [],'header-only control')
    refuse('digest',subset,data,'0'*64,pool)
    for label,bad in [('duplicate',render(HEADER,selected*2)),('order',render(HEADER,reversed(selected))),
                      ('CRLF',data.replace(b'\n',b'\r\n')),('empty',b''),('truncated',data[:-1])]:
        refuse(label,subset,bad,sha(bad),pool)
    for i,key in enumerate(HEADER.split()):
        altered = list(selected[0])
        altered[i] = '0x1'
        bad = render(HEADER,[altered])
        refuse('selection '+key,subset,bad,sha(bad),pool)
    return {'positive_windows':len(pool)+1,'proper_subset':1,'empty_control':1,'refused':len(denied),'controls':denied}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,default=Path.cwd())
    p.add_argument('--out',type=Path)
    p.add_argument('--approved',type=Path)
    p.add_argument('--approved-sha')
    p.add_argument('--controls',action='store_true')
    args = p.parse_args()
    if (args.approved is None) != (args.approved_sha is None):
        p.error('selection requires both --approved and --approved-sha')
    if args.controls:
        print(json.dumps(controls(),sort_keys=True))
        if not args.out and not args.approved:
            return
    pool,windows,guards,stats = review(args.root)
    result = dict(stats)
    if args.approved:
        result['checked_subset'] = len(subset(args.approved.read_bytes(),args.approved_sha,pool))
        result['approved_sha'] = args.approved_sha
    for name,blob in [('proposed.tsv',render(HEADER,pool.values())),('windows.tsv',render(WINDOW,windows)),
                      ('guards.tsv',render(GUARD,guards))]:
        result[name] = sha(blob)
        if args.out:
            args.out.mkdir(parents=True,exist_ok=True)
            (args.out/name).write_bytes(blob)
    print(json.dumps(result,sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except (ValueError,KeyError,OSError,struct.error) as error:
        sys.exit('refused: '+str(error))
