"""W27 static arrival screen only. No code from the evidence is loaded or run."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass, field
import gzip
import hashlib
import io
from itertools import zip_longest
import json
from pathlib import Path
import re
import struct
import sys

W25 = 'runs/sho-allocation-sites-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
INDEX = W25+'INDEX.json'
OWNER = W22+'functions.tsv'
LIST = W22+'indexed/sho.text.jsonl.gz'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    INDEX:'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',
    IMAGE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    OWNER:'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    LIST:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LIST+'.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W25+'approved.tsv':'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',
    'runs/sho-lifetime-913311e/approved.tsv':'94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
}
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
BASE, LO, END = 0x400000, 0x401000, 0x8a37f7
FAMILIES = {0x694fc6:(0x8a46a0,'release_new'),0x69501a:(0x8a4658,'release_array')}
NAMED = {0x62216d,0x65a235,0x62310a,0x5a744b,0x6a3f21,0x6a3f34,0x6a3f3f,0x621368}
WH = b'pc\tsource\tend_exclusive\n'
AH = b'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
SH = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
GH = b'pc\tsource\ttest\tbranch\ttarget\tpush\tcleanup\n'
JH = b'pc\ttarget\tend_exclusive\n'
PAIR = {
    'DropSource/windows.tsv':'33021ecef172afcf71e5fee9df4f8d851f5db49504d45c358d13b84d38e44196',
    'DropWindows/windows.tsv':'98b15803929493d1b46845296f81fae2b6bc77ad1e8f508e468762387cbbe572',
    'DropVolatile/joins.tsv':'7c4dbe1c84bde65cac61d264f235ab9ee96c99f2d9982abdfdb1b234331f7e1a',
    'AfterDrop/after.tsv':'b350a78d2eed96ea8cbd46c72abc9c65e700b14c290cb676f32ba97709f26770',
    'DropSource/guards.tsv':'1b891ebd5947e7919cdcde9006529cbc4261f97cb2fb444e52019e44cb34540a',
    'DropWindows/guards.tsv':'ebd953dc8cb0567b3d8262ed5d221e10f42f0820b70fedd986f1f8a0f72d2582',
    'AfterDrop/joins.tsv':'7c4dbe1c84bde65cac61d264f235ab9ee96c99f2d9982abdfdb1b234331f7e1a',
    'AfterDrop/definitions.tsv':'9950bdb5a02ba79e089e3e31679f737db83d3d1c9aae3ca3327572a6c17376fa',
    'DropVolatile/definitions.tsv':'819d79e8ad536a59a9e6d3a4ddc5bfe250beb397178bf6d19f456dded4b4d190',
    'DropVolatile/after.tsv':'2f3e837a6b3389f676079b9796fc00bfe8ce97f7ed08f27bc21069553ab2f35f',
}
GUARD_CONTACTS = {'ledger.target':'branch','emitted.branch':'','raw.listed-target':'7409','typed.CBRANCH':'CBRANCH:0:1:ram:4'}


def need(ok, msg):
    if not ok:
        raise ValueError(msg)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pin(path, digest):
    data = path.read_bytes()
    need(sha(data)==digest, 'digest mismatch: '+str(path))
    return data


def hx(v):
    return int(v,16)


def canonical(data, header):
    need(data.startswith(header) and data.endswith(b'\n') and b'\r' not in data, 'LF TSV header or ending')
    last = 0
    for row in data[len(header):].split(b'\n')[:-1]:
        cells = row.decode('ascii').split('\t')
        pc = hx(cells[0])
        need(pc>last and len(cells)==header.count(b'\t')+1 and hex(pc)==cells[0], 'noncanonical, unordered or duplicate row')
        last = pc
        yield pc, cells


@dataclass
class Window:
    pc: int
    source: int
    end: int
    # instruction VA -> size, owner, form, class, target, stop reason
    tiles: dict = field(default_factory=dict)
    reasons: set = field(default_factory=set)
    owner: int = 0
    target: int = 0

    def line(self):
        return f'{self.pc:#x}\t{self.source:#x}\t{self.end:#x}\n'.encode()

    def proposal(self):
        slot, service = FAMILIES[self.target]
        return [hex(self.pc),hex(self.owner),hex(self.pc+5),hex(self.target),hex(slot),service,hex(self.pc-1),'',hex(self.pc+5)]


def windows(data):
    result = {}
    for pc, cells in canonical(data,WH):
        start, end = map(hx,cells[1:])
        need(cells[1:]==[hex(start),hex(end)] and LO<=start<pc-1 and pc+8<=end<=END, 'expected full source-through-cleanup span at '+hex(pc))
        result[pc] = Window(pc,start,end)
    return result


def subset(data, wins):
    count = 0
    for pc, row in canonical(data,AH):
        need(pc in wins and not wins[pc].reasons and wins[pc].proposal()==row, 'unknown, held or altered row: '+hex(pc))
        count += 1
    return count


def inventory(sites, image):
    # Diagnostic only. Widen the continuation to the entire first 16 native rows
    # (including ADD), stopping at the first boundary. No register proof here.
    result = {}
    pattern = re.compile(rb'^(0x[0-9a-f]+)\t5\t3\t(0x[0-9a-f]+)\tCALL\tstop\t0x(?:694fc6|69501a)\tcall-thunk\n',re.M)
    for m in pattern.finditer(sites):
        pc, owner = hx(m[1]), m[2]
        if image[pc-BASE+5:pc-BASE+8]!=b'\x83\xc4\x04': continue
        past = [r.split(b'\t') for r in sites[max(0,m.start()-1024):m.start()].splitlines()[-4:]]
        if past[-1][4]!=b'PUSH' or past[-1][1]!=b'1' or hx(past[-1][0])!=pc-1: continue
        j = -4 if past[-2][4]==b'JZ' and past[-3][4]==b'TEST' else -2
        if past[j][4]!=b'MOV' or past[j][3]!=owner: continue
        start = hx(past[j][0]); offset = start-BASE
        if not (image[offset]==0xa1 or image[offset]==0x8b and image[offset+1]<0xc0): continue
        end = pc+5
        for row in sites[m.end():m.end()+2048].splitlines()[:16]:
            r = row.split(b'\t')
            if hx(r[0])!=end or r[3]!=owner or r[5]!=b'native': break
            end += int(r[1])
        if end>=pc+8: result[pc]=Window(pc,start,end)
    # Earlier known bypass: corroborate the literal disqualifying edge independently.
    result[0x5a744b] = Window(0x5a744b,0x5a7437,0x5a7453)
    return WH+b''.join(result[p].line() for p in sorted(result))


class Screen:
    def __init__(self, wins):
        self.wins = wins
        self.at = defaultdict(list)
        self.contacts = []
        self.typed_jz = set()
        self.counts = Counter()
        for w in wins.values():
            for p in range(w.source,w.end): self.at[p].append(w)

    def hit(self, kind, src, dst, note='', overlap=False):
        for w in self.at.get(dst,()):
            if overlap:
                verdict = 'embedded-not-dispatchable'
            elif dst==w.source:
                verdict = 'source-start'
            elif kind in ('ledger.physical','emitted.next','emitted.branch-next') and src in w.tiles and src+w.tiles[src][0]==dst:
                verdict = 'adjacent'
            elif kind in ('ledger.resume','typed.resume','typed.own-store','raw.e8-resume') and src==w.pc and dst==src+5:
                verdict = 'own-return'
            else:
                verdict = 'hold'
                w.reasons.add(kind)
            self.counts[kind+'/'+verdict] += 1
            if verdict!='adjacent': self.contacts.append((w.pc,dst,src,kind,verdict,note))

    def conflict(self, kind, src, dst):
        for w in self.at.get(src,()): w.reasons.add(kind)
        self.hit(kind,src,dst)


def ownership(raw, screen):
    spans = []; thunks = set(); entries = set()
    for row in raw.splitlines()[1:]:
        e, _, thunk, _, _, ranges = row.split(b'\t'); e = hx(e)
        need(e not in entries, 'duplicate W22 owner')
        entries.add(e)
        if thunk==b'1': thunks.add(e)
        screen.hit('owner.entry',e,e)
        for r in ranges.split(b';'):
            l,h = map(hx,r.split(b'-')); spans.append((l,h+1,e))
            screen.hit('owner.range',l,l)
    spans.sort(); starts = [s[0] for s in spans]
    need(all(l<h and (not i or spans[i-1][1]<=l) for i,(l,h,_) in enumerate(spans)), 'W22 overlap')
    for w in screen.wins.values():
        i = bisect_right(starts,w.source)-1
        if i<0 or spans[i][1]<w.end or spans[i][2] in thunks:
            w.reasons.add('owner.split-or-thunk')
        else:
            w.owner = spans[i][2]
    return dict(entries=len(entries),ranges=len(spans),thunks=len(thunks))


def call_ops(pc,t):
    esp = ['register',16,4]
    return [['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['space','ram',0],esp,['const',pc+5,4]]],['CALL',None,[['ram',t,4]]]]


def typed(screen, p, n, ops, exact):
    for j,(op,out,args) in enumerate(ops):
        if op in ('CALL','CALLIND'): screen.hit('typed.resume',p,p+n)
        for k,node in enumerate([out,*args]):
            if not node or node[0] not in ('ram','const') or node[1] not in screen.at: continue
            kind = 'typed.'+op if k==1 and op in ('BRANCH','CBRANCH','CALL') and node[0]=='ram' else 'typed.operand'
            if exact and (j,k)==(1,3): kind = 'typed.own-store'
            screen.hit(kind,p,node[1],f'{op}:{j}:{k}:{node[0]}:{node[2]}')


PREFIX = re.compile(rb'^\[(\d+),(\d+),"([^"]+)",\[')
ADDRESS = re.compile(rb'\["(?:ram|const)",([1-9]\d{6}),\d+\]')
DIRECT = re.compile(rb'\["(?:CALL|BRANCH|CBRANCH)",null,\[\["ram",(\d+),\d+\]')
MASK = [bytes(range(1,n+1)) for n in range(16)]


def listing(sites, data, widths, image, screen):
    geom = bytearray(END-LO); lengths = bytearray(END-LO)
    ledger = io.BytesIO(sites); need(ledger.readline()==SH,'W25 sites header')
    end = LO; rows = ops_n = listed = selectors = typed_n = ledger_n = differences = 0
    direct = {}; narrow = screen.at
    with gzip.GzipFile(fileobj=io.BytesIO(data)) as listing_file:
        for row, line in zip_longest(ledger,listing_file):
            need(row and line,'W22/W25 lengths differ')
            p,n,k,o,m,kind,t,why = row[:-1].split(b'\t')
            p = hx(p); n = int(n); k = int(k); z = p+n
            h = PREFIX.match(line)
            need(h and (int(h[1]),int(h[2]),h[3])==(p,n,m) and end<=p and 1<=n<=15 and z<=END, 'W22/W25 tile mismatch')
            end = z; rows += 1; ops_n += k; listed += n
            lengths[p-LO] = n; geom[p-LO:z-LO] = MASK[n]
            before = selectors; selectors += line.count(b'["space",')
            target = hx(t) if t else 0
            if p in narrow:
                for w in narrow[p]:
                    w.tiles[p] = (n,hx(o) if o else 0,m,kind,target,why)
                    if p==w.pc: w.target = target
            if z in narrow:
                screen.hit('ledger.physical',p,z)
                if m==b'CALL': screen.hit('ledger.resume',p,z)
            if t:
                ledger_n += 1; direct[p] = target
                screen.hit('ledger.target',p,target,kind.decode())
            # Every direct RAM destination, including nonfinal operations in stopped rows.
            if t or b'"BRANCH"' in line or b'"CBRANCH"' in line or b'"CALL"' in line:
                actual = [int(v[1]) for v in DIRECT.finditer(line)]; typed_n += len(actual)
                if actual!=([target] if t else []):
                    differences += 1
                    for dst in set(actual)|({target} if t else set()): screen.conflict('transfer.disputed',p,dst)
            if p in narrow or z in narrow or any(int(v[1]) in narrow for v in ADDRESS.finditer(line)):
                p2,n2,m2,ops = json.loads(line)
                need((p2,n2,m2,len(ops))==(p,n,m.decode(),k),'selected typed row mismatch')
                exact = (p in screen.wins and (n,m,kind,why)==(5,b'CALL',b'stop',b'call-thunk') and target in FAMILIES
                         and image[p-BASE:p-BASE+5]==b'\xe8'+struct.pack('<i',target-z)
                         and ops==call_ops(p,target) and widths[before:selectors]==b'\x08')
                if p in screen.wins and not exact: screen.wins[p].reasons.add('call.graph-or-bytes')
                if (m,n,kind,why)==(b'JZ',2,b'branch',b'') and selectors==before and ops==[['CBRANCH',None,[['ram',target,4],['register',518,1]]]]:
                    screen.typed_jz.add((p,target))
                typed(screen,p,n,ops,exact)
    need((rows,ops_n,listed,selectors)==(1422697,6214283,4409493,len(widths)), 'incomplete W22 join')
    need(typed_n==216063, 'incomplete direct typed targets')
    return geom,lengths,direct,dict(rows=rows,operations=ops_n,listed_bytes=listed,selectors=selectors,typed_direct=typed_n,ledger_targets=ledger_n,disputed_rows=differences)


def validate(w, image, old):
    pc = w.pc; cursor = w.source; npost = 0
    if pc in old: w.reasons.add('prior-service')
    if NAMED.intersection(range(w.source,w.end)): w.reasons.add('legacy-veto')
    for p,(n,owner,m,kind,target,why) in w.tiles.items():
        if cursor!=p: w.reasons.add('physical.gap-or-split')
        cursor = p+n
        if owner!=w.owner or not owner: w.reasons.add('owner.ledger')
        if p==pc: continue
        if p>pc: npost += 1
        if kind==b'branch' and w.source<p<pc-1 and m!=b'JMP': continue
        if kind!=b'native' or target or why: w.reasons.add('physical.nonlocal')
    if cursor!=w.end or npost>16: w.reasons.add('physical.end-or-bound')
    if not {w.source,pc-1,pc,pc+5}.issubset(w.tiles):
        w.reasons.add('physical.missing-tile'); return
    s = w.source-BASE; i = pc-BASE; op = image[i-1]
    if w.tiles[pc-1][0]!=1 or w.tiles[pc-1][2]!=b'PUSH' or not 0x50<=op<=0x57 or op==0x54: w.reasons.add('push.shape')
    if w.tiles[pc+5][0]!=3 or w.tiles[pc+5][2]!=b'ADD' or image[i+5:i+8]!=b'\x83\xc4\x04': w.reasons.add('cleanup.shape')
    # Prevent a shortened window starting at a TEST, PUSH or unrelated later MOV.
    if w.tiles[w.source][2]!=b'MOV' or not (image[s]==0xa1 and op==0x50 or image[s]==0x8b and image[s+1]<0xc0 and (image[s+1]>>3)&7==op-0x50):
        w.reasons.add('source.shape')


BLOCK = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},')
EDGE = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},')
FUN = re.compile(rb'^Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n',re.M)
CASE = re.compile(rb'^case (0x[0-9a-f]+):\n// guest \1 size=(\d+) ops=\d+ kind=(\w+)\n',re.M)
CALL = re.compile(rb'return (?:call|initialize_c)\(m,(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)\);')
BRANCH = re.compile(rb'return branch\((0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),')
NEXT = {b'native',b'service',b'data',b'bind',b'invoke'}
DEFAULT = b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}'


def dispatch(gen, files, lengths, direct, screen):
    program = pin(gen/'program.cpp',files['program.cpp'])
    bb,ee = program.split(b'static constinit const Block blocks[] = {\n')[1].split(b'};\nstatic constinit const std::array<CallEdge,')
    count,ee = ee.split(b'> edges{{\n'); ee = ee.split(b'}};\n')[0]
    blocks = {}; edges = set(); cursor = LO
    for row in bb.splitlines():
        m = BLOCK.fullmatch(row); need(m,'block syntax')
        lo,hi,own = map(hx,m.groups()[:3]); need(cursor<=lo<hi and m[4] not in blocks,'partition order')
        blocks[m[4]] = (lo,hi,own); cursor = hi
        screen.hit('dispatch.partition',lo,lo,m[4].decode())
    for row in ee.splitlines():
        m = EDGE.fullmatch(row); need(m,'edge syntax'); p,t,z = map(hx,m.groups())
        edges.add((p,t,z)); screen.hit('program.call',p,t); screen.hit('program.resume',p,z)
    need(len(edges)==int(count),'edge count')
    bands = sorted(n for n in files if re.fullmatch(r'bands/[0-9a-f]{8}\.cpp',n)); need(len(bands)==75,'band count')
    labels = bytearray(len(lengths)); cases = Counter(); nblocks = len(blocks)
    spans = list(blocks.values()); starts = [b[0] for b in spans]
    for name in bands:
        data = pin(gen/name,files[name]); functions = list(FUN.finditer(data))
        need(len(functions)==data.count(b'switch(pc) {')==data.count(DEFAULT),'dispatch coverage')
        for j,m in enumerate(functions):
            lo,hi,own = blocks.pop(m[1]); cursor = lo; nc = 0
            end = functions[j+1].start() if j+1<len(functions) else len(data)
            cut = data.index(DEFAULT,m.end(),end)
            need(data.count(b'default:',m.end(),end)==1 and not data.count(b'case ',cut,end),'unexpected default')
            for c in CASE.finditer(data,m.end(),cut):
                p,n,kind = hx(c[1]),int(c[2]),c[3]; z = p+n; i = p-LO; nc += 1
                need(p==cursor and lengths[i]==n and not labels[i],'unaligned case or missing case')
                cursor = z; labels[i] = 1; cases[kind] += 1
                stop = data.index(b'\n',c.end(),cut)
                for w in screen.at.get(p,()):
                    if own!=w.owner or kind!=w.tiles[p][3]: w.reasons.add('dispatch.identity')
                if kind==b'branch':
                    b = BRANCH.match(data,c.end(),stop)
                    need(b and hx(b[3])==z,'branch geometry')
                    t = hx(b[2]); lo_t,hi_t,owner_t = spans[bisect_right(starts,t)-1]
                    need(lo_t<=t<hi_t and hx(b[1])==owner_t,'branch destination owner')
                    screen.hit('emitted.branch',p,t); screen.hit('emitted.branch-next',p,z)
                    if direct.get(p)!=t: screen.conflict('branch.disputed',p,t)
                elif kind in (b'call',b'initializer'):
                    b = CALL.fullmatch(data,c.end(),stop)
                    need(b and (hx(b[1]),hx(b[2]),hx(b[4]))==(own,p,z),'call geometry')
                    t = hx(b[3]); edges.remove((p,t,z)); screen.hit('emitted.call',p,t); screen.hit('emitted.resume',p,z)
                    if direct.get(p)!=t: screen.conflict('call.disputed',p,t)
                elif kind in NEXT:
                    need(not data.startswith(b'return ',c.end()),'terminal sequential case')
                    if z in screen.at: screen.hit('emitted.next',p,z)
                elif kind==b'stop': need(data.startswith(b'return stop(',c.end()),'non-stop')
                elif kind==b'ret': need(data.startswith(b'return ret(',c.end()),'non-ret')
                else: raise ValueError('unknown emitted case kind')
                if z==hi:
                    tail = f'return {{{own:#x},{z:#x}}};\n'.encode() if kind in NEXT else b''
                    need(data[stop+1:cut]==tail,'block exit changed')
                    if tail: screen.hit('dispatch.split-return',p,z)
            need(cursor==hi and nc==data.count(b'case ',m.end(),cut),'untiled block')
    need(not blocks and not edges and sum(cases.values())==1422697,'incomplete emitted program')
    return labels,dict(bands=len(bands),partitions=nblocks,edges=int(count),cases={k.decode():v for k,v in cases.items()})


def pe_roots(image,screen):
    def dword(i): return struct.unpack_from('<I',image,i)[0]
    nt = dword(60); opt = nt+24; dr = opt+96
    need(image[nt:nt+6]==b'PE\0\0L\x01' and dword(opt+28)==BASE,'PE32 geometry')
    sections = []; executable = []
    for j in range(struct.unpack_from('<H',image,nt+6)[0]):
        pos = opt+struct.unpack_from('<H',image,nt+20)[0]+40*j
        vs,rva,size,off = struct.unpack_from('<IIII',image,pos+8)
        sections.append((BASE+rva,BASE+rva+min(vs,size),off))
        if dword(pos+36)&0x20000000: executable.append((BASE+rva,BASE+rva+vs,off,size))
    need(len(executable)==1 and executable[0][:3]==(LO,END,LO-BASE),'unexpected executable section')
    def file_offset(addr):
        for l,h,off in sections:
            if l<=addr<=h-4: return off+addr-l
        raise ValueError('unmapped PE field')
    need(not dword(dr) and not dword(dr+24),'unreviewed PE directory')
    screen.hit('pe.entry',opt+16,BASE+dword(opt+16))
    ld = file_offset(BASE+dword(dr+80)); table = file_offset(dword(ld+64)); handlers = dword(ld+68)
    for j in range(handlers):
        pos = table+4*j; screen.hit('pe.handler',pos,BASE+dword(pos))
    tls = file_offset(BASE+dword(dr+72)); callbacks = dword(tls+12); n = 0
    if callbacks:
        while True:
            cell = file_offset(callbacks+n*4); dest = dword(cell)
            if not dest: break
            screen.hit('pe.callback',cell,dest); n += 1
    return executable[0][3],dict(entry=hex(BASE+dword(opt+16)),handlers=handlers,callbacks=n)


def words(image, targets):
    # Exact all-offset LE32 comparison. High halves only prefilter; allow overlaps.
    halves = sorted({t>>16 for t in targets})
    if not halves: return
    pat = re.compile(b'(?=(?:'+b'|'.join(re.escape(struct.pack('<H',h)) for h in halves)+b'))')
    for m in pat.finditer(image,2):
        off = m.start()-2; t = struct.unpack_from('<I',image,off)[0]
        if t in targets: yield off,t


REL = re.compile(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f(?=[\x80-\x8f])')


def relative(data, lo, hi, base):
    for m in REL.finditer(data,lo,hi):
        i = m.start(); op = data[i]; n = 6 if op==15 else 5 if op in (232,233) else 2
        if i+n>hi: continue
        disp = struct.unpack_from('<b' if n==2 else '<i',data,i+n-(1 if n==2 else 4))[0]
        p = base+i; yield p,(p+n+disp)&0xffffffff,n,op==232


def source_kind(i,geom,lengths,labels):
    if i>=len(geom) or not geom[i]:
        need(i>=len(labels) or not labels[i],'unexpected label in gap')
        return 'unlisted',i
    start = i+1-geom[i]
    need(0<=start<=i and geom[start]==1 and lengths[start]>i-start and labels[start] and (i==start or not labels[i]),'unproved containing dispatch tile')
    return ('listed' if start==i else 'embedded'),start


def raw(image, size, geom, lengths, labels, direct, screen):
    counts = Counter(); counts['le32-offsets'] = len(image)-3; counts['executable-bytes'] = size
    for off,dst in words(image,screen.at):
        counts['le32-matches'] += 1; screen.hit('pe.le32-file-offset',off,dst)
    for p,t,n,is_call in relative(image,LO-BASE,LO-BASE+size,BASE):
        counts['relative-patterns'] += 1
        if t not in screen.at and not (is_call and p+5 in screen.at) and p not in screen.at: continue
        k,base = source_kind(p-LO,geom,lengths,labels)
        if k=='listed' and (direct.get(p)!=t or lengths[base]!=n): screen.conflict('raw.disputed',p,t)
        note = image[p-BASE:p-BASE+n].hex()
        if k=='embedded': note += f':tile={LO+base:#x}+{lengths[base]}'
        if t in screen.at:
            counts[k+'-target'] += 1; screen.hit('raw.'+k+'-target',p,t,note,k=='embedded')
        if is_call and p+5 in screen.at:
            counts[k+'-return'] += 1; screen.hit('raw.e8-resume' if k=='listed' else 'raw.'+k+'-resume',p,p+5,note,k=='embedded')
    return dict(counts)


# This is the only explicit interior transfer that can be positively classified.
# The pair attests the exact full MOV, guard, stack argument, call and cleanup rows;
# the tail join starts independently at cleanup+3 with no inherited flags or GPRs.
def correlated(directory):
    def table(name, header):
        return dict(canonical(pin(directory/name,PAIR[name]),header))
    sh = b'pc\tsource\tpush\n'; ah = b'pc\tend_exclusive\n'
    starts = table('DropWindows/windows.tsv',sh); other = table('DropSource/windows.tsv',sh)
    a = table('DropSource/guards.tsv',GH); b = table('DropWindows/guards.tsv',GH)
    j = table('AfterDrop/joins.tsv',JH)
    need(j==table('DropVolatile/joins.tsv',JH),'post-cleanup restarts differ')
    x = table('AfterDrop/definitions.tsv',b'pc\teax\tecx\tedx\n')
    y = table('DropVolatile/definitions.tsv',b'pc\tend_exclusive\teax\tecx\tedx\trows\n')
    z = table('DropVolatile/after.tsv',ah); other_end = table('AfterDrop/after.tsv',ah)
    need(j.keys()==y.keys()==z.keys() and len(j)==281,'incomplete independently defined tails')
    proof = {}; spans = {}
    for p,row in j.items():
        need(row==[hex(p),hex(p+8),z[p][1]] and y[p][:2]==z[p]==other_end[p] and x[p][1:]==y[p][2:5], 'definition or boundary disagreement')
        if p not in starts or starts[p]!=other.get(p) or starts[p][2]!=hex(p-1): continue
        spans[p] = (hx(starts[p][1]),hx(row[2]))
        if p in a and a[p]==b.get(p):
            proof[p] = (tuple(map(hx,a[p])),hx(row[2]),tuple(map(hx,x[p][1:])),int(y[p][-1]))
    return spans,proof


def own_guard(w,receipt,typed_jz,image,events):
    p = w.pc; src = w.source; test = p-5; branch = p-3; target = p+8
    identity,end,defs,count = receipt
    if identity!=(p,src,test,branch,target,p-1,p+5) or end!=w.end or (branch,target) not in typed_jz: return False
    # A foreign source, even one naming this same post-cleanup byte, a second
    # reference from the branch, a split or any other hold keeps the whole veto.
    if w.reasons!=GUARD_CONTACTS.keys() or len(events)!=len(GUARD_CONTACTS): return False
    if set(events)!={(target,branch,k,note) for k,note in GUARD_CONTACTS.items()}: return False
    if list(w.tiles)[:7]!=[src,test,branch,p-1,p,p+5,target] or len(w.tiles)!=5+count: return False
    if not all(d in w.tiles and d>=target for d in defs) or max(defs)+w.tiles[max(defs)][0]!=end: return False
    if w.tiles[branch]!=(2,w.owner,b'JZ',b'branch',target,b'') or w.tiles[target][3]!=b'native': return False
    i = test-BASE; op,modrm,jz,delta,push = image[i:i+5]; r = push-0x50
    if (jz,delta)!=(0x74,9) or not 0<=r<8 or r==4: return False
    if op==0x85: return w.tiles[test][2]==b'TEST' and modrm==0xc0+9*r
    # A dword comparison against a distinct register is NOT evidence it is zero.
    return op==0x3b and w.tiles[test][2]==b'CMP' and modrm&0xf8==0xc0+8*r and modrm&7 not in (4,r)


def classify_guards(screen,proof,image):
    pending = defaultdict(list)
    for i,(pc,dst,src,k,v,note) in enumerate(screen.contacts):
        if v=='hold' and pc in proof: pending[pc].append((i,(dst,src,k,note)))
    matched = []
    for pc,group in sorted(pending.items()):
        w = screen.wins[pc]
        if not own_guard(w,proof[pc],screen.typed_jz,image,[event for _,event in group]): continue
        w.reasons.difference_update(GUARD_CONTACTS)
        for i,(dst,src,k,note) in group:
            screen.contacts[i] = (pc,dst,src,k,'paired-local-bypass',note)
            screen.counts[k+'/hold'] -= 1; screen.counts[k+'/paired-local-bypass'] += 1
        matched.append(hex(pc))
    return matched


def run(args):
    root = args.root; inp = {p:pin(root/p,s) for p,s in PINS.items()}
    gen = root/W25/'generated'; index = json.loads(inp[INDEX])['integrity']
    manifest = pin(gen/'generated.json',index['generated/generated.json']); files = json.loads(manifest)['files']
    need(files['sites.tsv']==SITES,'W25 manifest sites')
    sites = pin(gen/'sites.tsv',SITES); image = inp[IMAGE]
    services = pin(gen/'services.tsv',files['services.tsv']); old = {hx(row.split(b'\t',1)[0]) for row in services.splitlines()[1:]}
    need(len(old)==1902,'W25 services')
    for path in inp:
        if path.endswith('approved.tsv'):
            need({hx(line.split(b'\t',1)[0]) for line in inp[path].splitlines()[1:]}<=old,'prior rule without service')
    data = inventory(sites,image) if args.inventory else pin(args.windows,args.windows_sha)
    wins = windows(data); screen = Screen(wins)
    if args.paired:
        spans,proof = correlated(args.paired)
        for w in wins.values():
            if spans.get(w.pc)!=(w.source,w.end): w.reasons.add('pair.unproved-span')
    summary = dict(pins=PINS,manifest_sha256=sha(manifest),sites_sha256=SITES,windows_sha256=sha(data),scope=len(wins),diagnostic=args.inventory)
    summary['owners'] = ownership(inp[OWNER],screen)
    section_size, summary['pe'] = pe_roots(image,screen)
    geom,lengths,direct,summary['listing'] = listing(sites,inp[LIST],inp[LIST+'.widths'],image,screen)
    for w in wins.values(): validate(w,image,old)
    labels,summary['dispatch'] = dispatch(gen,files,lengths,direct,screen)
    summary['raw'] = raw(image,section_size,geom,lengths,labels,direct,screen)
    if args.paired:
        summary.update(paired_inputs=PAIR,paired_local_bypass=classify_guards(screen,proof,image),paired_candidates=len(proof),paired_spans=len(spans))
    summary['events'] = dict(screen.counts)
    if args.inventory:
        need(any((p,d,s,k,v)==(0x5a744b,0x5a743e,0x5a73e3,'typed.CBRANCH','hold') for p,d,s,k,v,_ in screen.contacts),'known W18 bypass missing')
    if args.approved:
        summary['subset'] = subset(pin(args.approved,args.approved_sha),wins)
        summary['approved_sha256'] = args.approved_sha
    held = [w for w in wins.values() if w.reasons]
    tiles = b'pc\tsource\tend_exclusive\towner\tbytes_by_tile\n'+b''.join(
        f'{w.pc:#x}\t{w.source:#x}\t{w.end:#x}\t{w.owner:#x}\t'.encode()+
        b' '.join(image[p-BASE:p-BASE+t[0]].hex().encode() for p,t in w.tiles.items())+b'\n' for w in wins.values())
    summary['tiles_sha256'] = sha(tiles)
    holds = b'pc\treason\n'+b''.join(f'{w.pc:#x}\t{";".join(sorted(w.reasons))}\n'.encode() for w in held)
    contacts = b'pc\tdestination\tsource_or_file_offset\tkind\tverdict\tevidence\n'+b''.join(f'{pc:#x}\t{d:#x}\t{s:#x}\t{k}\t{v}\t{note}\n'.encode() for pc,d,s,k,v,note in sorted(screen.contacts))
    summary.update(held=len(held),holds_sha256=sha(holds),contacts_sha256=sha(contacts),authority='none; arrival evidence only')
    if args.out:
        args.out.mkdir(parents=True,exist_ok=True)
        if args.inventory: (args.out/'inventory.tsv').write_bytes(data)
        (args.out/'holds.tsv').write_bytes(holds)
        (args.out/'contacts.tsv').write_bytes(contacts)
        (args.out/'tiles.tsv').write_bytes(tiles)
        (args.out/'summary.json').write_bytes((json.dumps(summary,indent=2,sort_keys=True)+'\n').encode())
    print(json.dumps(summary,sort_keys=True))


def controls():
    # Invented metadata only. Nothing is executed or simulated.
    pc = 0x512345; start = pc-4; end = pc+13
    w = Window(pc,start,end,{start:(3,),pc-1:(1,),pc:(5,),pc+5:(3,)},owner=start-16,target=0x694fc6)
    wins = {pc:w}; a = Screen(wins); passed = []
    def check(name,pred):
        need(pred,'control: '+name); passed.append(name)
    def rejected(name,fn,*args):
        try: fn(*args)
        except ValueError: passed.append(name); return
        raise ValueError('accepted invalid '+name)
    a.hit('ledger.target',1,start); a.hit('ledger.physical',start,pc-1)
    typed(a,pc,5,call_ops(pc,w.target),True)
    check('source start, physical and own-store',not w.reasons)
    for kind,src,dst in [('ledger.target',1,pc-1),('ledger.target',1,pc),('ledger.physical',start,pc),('ledger.resume',pc-2,pc+5),('pe.le32-file-offset',9,start+1),('dispatch.partition',pc,pc),('typed.operand',pc,pc+5),('typed.CBRANCH',start,end-1),('raw.unlisted-target',1,pc+1),('raw.unlisted-resume',1,pc+4),('owner.entry',pc,pc)]:
        w.reasons.clear(); a.hit(kind,src,dst); check(kind+':'+hex(dst),kind in w.reasons)
    w.reasons.clear(); a.hit('ledger.target',1,end); check('exclusive end',not w.reasons)
    typed(a,pc,5,call_ops(pc,w.target),False); check('unverified return store','typed.operand' in w.reasons)
    a.conflict('disputed',start,1); check('outbound dispute','disputed' in w.reasons)
    for k in range(4): check('LE32 phase '+str(k),list(words(b'X'*k+struct.pack('<I',pc),wins))==[(k,pc)])
    check('overlapping LE32',list(words(b'\1\2\3\4\5',{0x04030201,0x05040302}))==[(0,0x04030201),(1,0x05040302)])
    check('true gap',source_kind(0,b'\0',b'\0',b'\0')==('unlisted',0))
    check('proven mid-tile',source_kind(1,b'\1\2',b'\2\0',b'\1\0')==('embedded',0))
    rejected('independent embedded label',source_kind,1,b'\1\2',b'\2\0',b'\1\1')
    rejected('missing containing case',source_kind,1,b'\1\2',b'\2\0',b'\0\0')
    for code,d in [(b'\xeb\xfe',0),(b'\xe3\x02',4),(b'\x79\x80',-126),(b'\x0f\x85\xfc\xff\xff\xff',2),(b'\xe8\x01\0\0\0',6),(b'\xe9\xfe\xff\xff\xff',3)]:
        check('relative '+code.hex(),next(relative(code,0,len(code),pc))[1]==pc+d)
    check('canonical',windows(WH+w.line())[pc].end==end)
    for name,data in [('duplicate',WH+w.line()*2),('CRLF',WH+w.line().replace(b'\n',b'\r\n')),('shortened',WH+w.line().replace(hex(start).encode(),hex(pc-1).encode())),('padded',WH+w.line().replace(b'0x',b'0x0'))]: rejected(name,windows,data)
    row = AH+('\t'.join(w.proposal())+'\n').encode()
    rejected('held proposal',subset,row,wins); w.reasons.clear(); check('exact proposal',subset(row,wins)==1)
    rejected('changed family',subset,row.replace(b'release_new',b'release_array'),wins)
    # Only complete matching evidence may classify a local bypass; no branch condition is evaluated.
    p = BASE+16; target = p+8; s = p-8; t = p-5; b = p-3
    tiles = {s:(3,),t:(2,1,b'TEST'),b:(2,1,b'JZ',b'branch',target,b''),p-1:(1,),p:(5,),p+5:(3,),target:(2,1,b'MOV',b'native'),target+2:(2,),target+4:(2,)}
    guard = Window(p,s,p+14,tiles,set(GUARD_CONTACTS),owner=1)
    token = ((p,s,t,b,target,p-1,p+5),p+14,(target,target+2,target+4),4)
    contacts = [(target,b,k,note) for k,note in GUARD_CONTACTS.items()]
    def ok(token=token,typed={(b,target)},payload=b'\x85\xc0\x74\x09\x50',events=contacts):
        return own_guard(guard,token,typed,b'x'*11+payload,events)
    check('paired local bypass',ok())
    check('foreign branch to same landing',not ok(events=contacts+[(target,b-12,'ledger.target','branch')]))
    check('extra same-branch target',not ok(events=contacts+[(p,b,'ledger.target','branch')]))
    check('missing emitted arm',not ok(events=contacts[1:]))
    check('unverified typed JZ',not ok(typed=set()))
    check('wrong producer',not ok(token=((p,s+1,t,b,target,p-1,p+5),*token[1:])))
    check('different end',not ok(token=(token[0],p+12,*token[2:])))
    check('wrong TEST',not ok(payload=b'\x85\xc9\x74\x09\x50'))
    check('short bypass',not ok(payload=b'\x85\xc0\x74\x06\x50'))
    tiles[t] = (2,1,b'CMP')
    check('ordered CMP',ok(payload=b'\x3b\xc1\x74\x09\x50'))
    check('reversed CMP',not ok(payload=b'\x3b\xc8\x74\x09\x50'))
    guard.reasons.add('pe.le32-file-offset'); check('raw alias retained',not ok(payload=b'\x3b\xc1\x74\x09\x50'))
    print(json.dumps(dict(passed=len(passed),cases=passed)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.')); parser.add_argument('--out',type=Path)
    parser.add_argument('--paired',type=Path,help='root of pinned independent source / tail receipts; otherwise strict')
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument('--windows',type=Path); group.add_argument('--inventory',action='store_true'); group.add_argument('--controls',action='store_true')
    parser.add_argument('--windows-sha'); parser.add_argument('--approved',type=Path); parser.add_argument('--approved-sha')
    args = parser.parse_args()
    need(bool(args.windows)==bool(args.windows_sha),'--windows and --windows-sha required together')
    need(not args.paired or args.windows,'--paired requires explicit pinned --windows')
    need(bool(args.approved)==bool(args.approved_sha) and (not args.approved or args.windows),'approval requires pinned windows and pinned subset')
    if args.controls: controls()
    else: run(args)


if __name__=='__main__':
    try: main()
    except (OSError,ValueError,KeyError,IndexError,struct.error) as exc: sys.exit('REFUSED: '+str(exc))
