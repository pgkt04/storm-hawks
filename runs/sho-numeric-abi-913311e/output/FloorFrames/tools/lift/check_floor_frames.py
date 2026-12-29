"""Static, read-only x86 floor/ceil frame proof. No generated operation is invoked."""
import argparse
from collections import defaultdict, deque
from contextlib import nullcontext
import csv
from dataclasses import dataclass
import gzip
from hashlib import sha256
from itertools import zip_longest
import json
from pathlib import Path
import re
from struct import unpack_from


W25 = Path('runs/sho-allocation-sites-913311e')
W22 = Path('runs/sho-script-owners-913311e/export')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'index': 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',
    'sites': 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5',
    'functions': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'listing': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'program': '5e5bdd59bda81c10abdcd0c8515f669f8996318fa0291b6e8fd19fab75fa0d62',
    'policy': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
    'ctors': 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe',
}
THUNK, FLOOR, CEIL = 0x69521e, 0x8a45f8, 0x8a45ac
PROPOSAL_SHA = '2919cc941f6639f52f6bc1937f22fcf00871cf7cf83f0ac3c0aaecbfdf2b0e55'
CASE_SHA = '1d8ef55ae61bb789f1fb1827248ea511a24574b86a577e10dd37c2dc2ce92f3b'
CANDIDATE = 'pc\towner\tresume\ttarget\tslot\tservice'
SITES = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
BASE, TEXT, END = 0x400000, 0x401000, 0x8a4000


class Refused(ValueError):
    pass


def need(condition, why):
    if not condition:
        raise Refused(why)


def digest(b):
    return sha256(b).hexdigest()


def pinned(path, expected):
    h = sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    need(h.hexdigest() == expected, f'wrong SHA-256: {path}')


def table(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def pe_imports(image):
    """Follow the on-disk PE32 original thunk table; never inspect loaded addresses."""
    pe = unpack_from('<I', image, 60)[0]
    opt = pe + 24
    need(image[pe:pe+4] == b'PE\0\0' and unpack_from('<H', image, opt)[0] == 0x10b
         and unpack_from('<I', image, opt+28)[0] == BASE, 'not the PE32 input')
    count = unpack_from('<H', image, pe+6)[0]
    start = opt + unpack_from('<H', image, pe+20)[0]
    sections = [unpack_from('<III', image, start + i*40 + 12) for i in range(count)]
    def offset(rva, size):
        match = [file + rva - a for a, n, file in sections if a <= rva and rva + size <= a+n]
        need(len(match) == 1, 'unmapped/overlapping import bytes')
        return match[0]
    need(offset(TEXT-BASE, END-TEXT) == TEXT-BASE, 'nonlinear .text')
    def word(rva):
        return unpack_from('<I', image, offset(rva, 4))[0]
    def name(rva):
        o = offset(rva, 1)
        return image[o:image.index(b'\0', o)].decode('ascii')
    rva, size = unpack_from('<II', image, opt+104)
    out = {}
    for i in range(0, size, 20):
        oft, _, _, module, ft = unpack_from('<5I', image, offset(rva+i, 20))
        if not any((oft, module, ft)):
            break
        for j in range(0, len(image), 4):
            item = word((oft or ft)+j)
            if not item:
                break
            slot = BASE+ft+j
            if slot in (FLOOR, CEIL):
                need(item < 1 << 31 and slot not in out, 'unnamed or repeated math slot')
                out[slot] = name(module) + '!' + name(item+2)
    need(out == {FLOOR:'MSVCR80.dll!floor', CEIL:'MSVCR80.dll!ceil'}, 'PE math IAT')
    return out


@dataclass(frozen=True)
class Site:
    pc: int
    size: int
    ops: int
    owner: int
    form: str
    kind: str
    target: int
    reason: str

    @property
    def end(self):
        return self.pc + self.size

    @classmethod
    def fields(cls, f):
        return cls(int(f[0],16), int(f[1]), int(f[2]), int(f[3] or b'0',16),
                   f[4].decode(), f[5].decode(), int(f[6] or b'0',16), f[7].decode())


def family(r):
    if (r.form, r.kind, r.target, r.reason) == ('CALL','stop',THUNK,'call-thunk'):
        return 'floor_value'
    if (r.form, r.kind, r.target, r.reason) == ('CALL','stop',0,'import:MSVCR80.dll!ceil'):
        return 'ceil_value'
    return None


def inventory(path):
    with path.open('rb') as f:
        need(next(f).rstrip(b'\r\n') == SITES, 'sites header')
        return {r.pc:r for line in f if b'\t0x69521e\tcall-thunk' in line or b'\timport:MSVCR80.dll!ceil' in line
                for r in [Site.fields(line.rstrip(b'\r\n').split(b'\t'))] if family(r)}


def unchanged_controls(a, b):
    if a == b:
        return
    need(len(a) == len(b) == 8 and a[:5] == b[:5] and a[6] == b[6], 'changed owner/control/extent')
    # Earlier provider-specific service or unsupported x87 operation only.
    # A guard, unknown indirect control, or bad call frame is not an import.
    provider_stop = a[4]==b'CALL' and (a[7]==b'call-thunk' or a[7].startswith(b'import:'))
    arithmetic_stop = a[4].startswith(b'F') and a[7]==b'instruction:'+a[4]
    need(a[5]==b'stop' and not b[7] and ((provider_stop and b[5]==b'service') or
         (arithmetic_stop and b[5]==b'native')), 'unexpected successor role change')


def static_rel(pc, raw):
    """Only rel8/16/32 x86 control encodings at already listed instruction starts."""
    i = 0
    while i < len(raw) and raw[i] in (0x26,0x2e,0x36,0x3e,0x64,0x65,0x66,0x67,0xf2,0xf3):
        i += 1
    tail = raw[i:]
    if len(tail)==2 and (tail[0] in (0xeb,0xe0,0xe1,0xe2,0xe3) or 0x70<=tail[0]<=0x7f):
        width, mask = 1, 0xffffffff
    elif tail[:1] in (b'\xe8',b'\xe9') or len(tail)>=2 and tail[0]==15 and 0x80<=tail[1]<=0x8f:
        width = 2 if 0x66 in raw[:i] else 4
        if len(tail) != width + (2 if tail[0]==15 else 1):
            return None
        mask = 0xffff if width==2 else 0xffffffff
    else:
        return None
    return (pc+len(raw)+int.from_bytes(raw[-width:],'little',signed=True)) & mask


def load_sites(path, originals, owners, successor, image):
    names = {hex(v).encode() for v in owners if v}
    by_owner = defaultdict(list)
    targets = set()
    foreign = {}
    with path.open('rb') as f, (successor.open('rb') if successor else nullcontext()) as g:
        need(next(f).rstrip(b'\r\n') == SITES, 'sites header')
        if g is not None:
            need(next(g).rstrip(b'\r\n') == SITES, 'successor sites header')
        rows = zip_longest(f,g) if g is not None else ((line,line) for line in f)
        for x,y in rows:
            need(x is not None and y is not None, 'changed site count')
            a = x.rstrip(b'\r\n').split(b'\t')
            if x != y:
                b = y.rstrip(b'\r\n').split(b'\t')
                unchanged_controls(a,b)
                if a[0] in originals:
                    raise Refused('numeric census must still be stopped')
            if a[6]:
                targets.add(int(a[6],16))
            if a[4]==b'CALL' or a[4].startswith((b'J',b'LOOP')):
                v=int(a[0],16); pos=v-BASE
                d=static_rel(v,image[pos:pos+int(a[1])])
                if d is not None: targets.add(d)
                # Mixed approval files must not smuggle an invented foreign PC
                # under a limits label. This is identity only, NOT a limits proof.
                if a[7].startswith(b'import:MSVCP80.dll!') and b'?$numeric_limits@M@std@@' in a[7]:
                    for word,slot in (('max',0x8a4284),('epsilon',0x8a42c8)):
                        reason=f'import:MSVCP80.dll!?{word}@?$numeric_limits@M@std@@SAMXZ'.encode()
                        if (a[7]==reason and a[1:3]==[b'6',b'4'] and a[3] and a[4:7]==[b'CALL',b'stop',b'']
                                and image[pos:pos+6]==b'\xff\x15'+slot.to_bytes(4,'little')):
                            foreign[v]=(hex(v),a[3].decode(),hex(v+6),'',hex(slot),'limits_'+word)
            if a[3] in names:
                r = Site.fields(a)
                by_owner[r.owner].append(r)
    return by_owner, targets, foreign


def owner_path(owner, start, rows, raw):
    """Existential structural path, not reachability of a caller or a branch outcome."""
    available = {r.pc:r for r in rows if r.owner == owner}
    todo, parents = deque([owner]), {owner:None}
    while todo:
        pc = todo.popleft()
        r = available.get(pc)
        if r is None:
            continue
        if pc == start:
            result = []
            while pc is not None:
                result.append(pc)
                pc = parents[pc]
            return tuple(reversed(result))
        if r.kind == 'native':
            dest = [r.end]
        elif r.kind == 'branch' and r.target and r.form.startswith('J') and static_rel(r.pc,raw(r)) == r.target:
            dest = [r.target] if r.form == 'JMP' else [r.target,r.end]
        else:
            continue  # never jump over a call, service, unsupported operation, RET or gap
        for d in dest:
            if d in available and d not in parents:
                parents[d] = pc
                todo.append(d)
    raise Refused('no native/direct-branch path from owner entry')


def enc(image, row):
    need(TEXT <= row.pc < row.end <= END, 'outside .text')
    return image[row.pc-BASE:row.end-BASE]


def extent(rows, call, raw):
    """Closed grammar from SUB ESP,8 to ADD ESP,8. Last store immediately precedes CALL."""
    ix = next((i for i,r in enumerate(rows) if r == call), -1)
    need(ix >= 2 and ix+2 < len(rows), 'no complete private caller frame')
    need(raw(rows[ix-1]) == b'\xdd\x1c\x24', 'missing adjacent m64real FSTP [ESP]')
    left = ix-2
    while left >= 0 and rows[left].form in ('FMUL','FDIV','FADD'):
        left -= 1
    need(left >= 0 and raw(rows[left]) == b'\x83\xec\x08', 'no private eight-byte reservation')
    need(rows[ix+1].form in ('FMUL','FDIV','FADD'), 'resume does not consume logical ST(0)')
    j = ix+2
    while j < len(rows) and rows[j].form in ('XORPS','MOVSS'):
        j += 1
    need(j < len(rows) and raw(rows[j]) == b'\x83\xc4\x08', 'no inline eight-byte caller cleanup')
    window = rows[left:j+1]
    need(all(r.owner == call.owner and r.owner and (r == call or r.kind == 'native' and not r.reason and not r.target)
             for r in window), 'foreign owner or non-native instruction in window')
    need(all(a.end == b.pc for a,b in zip(window,window[1:])), 'untiled window')
    return window


# Literal Ghidra graph constructors. They only compare exported structure.
def reg(n,w=4): return ['register',n,w]
def const(n,w=4): return ['const',n,w]
def unique(n,w=4): return ['unique',n,w]
def ram(n,w=4): return ['ram',n,w]
def st(i=0): return reg(4352+i*16,10)
def op(name,dst,*args): return [name,dst,list(args)]
ESP, FIP, SPACE = reg(16), reg(4268), ['space','ram',0]


def stack_adjust(sub):
    a,b = ('INT_LESS','INT_SBORROW') if sub else ('INT_CARRY','INT_SCARRY')
    return [op(a,reg(512,1),ESP,const(8)),op(b,reg(523,1),ESP,const(8)),
            op('INT_SUB' if sub else 'INT_ADD',ESP,ESP,const(8)),
            op('INT_SLESS',reg(519,1),ESP,const(0)),op('INT_EQUAL',reg(518,1),ESP,const(0)),
            op('INT_AND',unique(301056),ESP,const(255)),op('POPCOUNT',unique(301312,1),unique(301056)),
            op('INT_AND',unique(301568,1),unique(301312,1),const(1,1)),
            op('INT_EQUAL',reg(514,1),unique(301568,1),const(0,1))]


def graph(pc, raw, form):
    """Expected entire (ops, selector widths) pair, with address/size-bound operands."""
    if (raw,form) in ((b'\x83\xec\x08','SUB'),(b'\x83\xc4\x08','ADD')):
        return stack_adjust(form == 'SUB'), b''
    if raw == b'\xdd\x1c\x24' and form == 'FSTP':
        value = unique(43520,8)
        return [op('COPY',FIP,const(pc)),op('FLOAT2FLOAT',value,st()),op('STORE',None,SPACE,ESP,value),
                *(op('COPY',st(i),st(i+1)) for i in range(7))], b'\x04'
    if form == 'CALL':
        push = [op('INT_SUB',ESP,ESP,const(4)),op('STORE',None,SPACE,ESP,const(pc+len(raw)))]
        if len(raw) == 5 and raw[0] == 0xe8 and pc+5+int.from_bytes(raw[1:],'little',signed=True) == THUNK:
            return [*push,op('CALL',None,ram(THUNK))], b'\x08'
        if raw == b'\xff\x15' + CEIL.to_bytes(4,'little'):
            t = unique(388864)
            return [op('COPY',t,ram(CEIL)),*push,op('CALLIND',None,t)], b'\x08'
    if raw == b'\xff\x25' + FLOOR.to_bytes(4,'little') and form == 'JMP' and pc == THUNK:
        return [op('BRANCHIND',None,ram(FLOOR))], b''
    alu = {'FADD':(0,'FLOAT_ADD',693504), 'FMUL':(1,'FLOAT_MULT',726272), 'FDIV':(6,'FLOAT_DIV',703232)}
    if form in alu and len(raw) >= 2 and raw[0] == 0xd8:
        ext,code,tmp = alu[form]
        need((raw[1] >> 3) & 7 == ext, 'wrong x87 arithmetic direction')
        mode,rm = raw[1] >> 6, raw[1] & 7
        prefix = []
        load = []
        widths = b''
        if (mode,rm,len(raw)) == (0,5,6):
            operand = ram(int.from_bytes(raw[2:],'little'))
        elif mode == 1 and ((rm in (3,5,6,7) and len(raw) == 3) or (rm == 4 and len(raw)==4 and raw[2]==0x24)):
            displacement = int.from_bytes(raw[-1:],'little',signed=True) & 0xffffffff
            need(rm != 4 or 8 <= displacement < 128, 'argument slot used as arithmetic source')
            address = unique(30208 if rm == 4 else 26112)
            args = (const(displacement),ESP) if rm == 4 else (reg(4*rm),const(displacement))
            prefix.append(op('INT_ADD',address,*args))
            operand = unique(43264)
            load.append(op('LOAD',operand,SPACE,address))
            widths = b'\x04'
        else:
            raise Refused('unproved x87 memory operand')
        wide = unique(tmp,10)
        return [*prefix,op('COPY',FIP,const(pc)),*load,op('FLOAT2FLOAT',wide,operand),op(code,st(),st(),wide)], widths
    if form == 'XORPS' and len(raw)==3 and raw[:2]==b'\x0f\x57' and raw[2] >= 0xc0 and (raw[2]&7)==((raw[2]>>3)&7):
        base = 4608 + 64*(raw[2]&7)
        return [op('INT_XOR',reg(base+i),reg(base+i),reg(base+i)) for i in range(0,16,4)], b''
    if form == 'MOVSS' and len(raw)==5 and raw[:3]==b'\xf3\x0f\x10' and raw[3]>>6==1 and raw[3]&7 in (3,5,6,7):
        base = 4608 + 64*((raw[3]>>3)&7)
        disp = int.from_bytes(raw[4:5],'little',signed=True) & 0xffffffff
        t,s = unique(26112),unique(41728)
        return [op('INT_ADD',t,reg(4*(raw[3]&7)),const(disp)),op('LOAD',s,SPACE,t),op('COPY',reg(base),s),
                *(op('COPY',reg(base+i),const(0)) for i in (4,8,12))], b'\x04'
    raise Refused('bytes outside exact frame grammar')


def match(r, raw, record, widths):
    expected, sizes = graph(r.pc,raw,r.form)
    need(len(raw)==r.size and record[:3]==[r.pc,r.size,r.form] and r.ops==len(expected)
         and record[3]==expected and sizes==widths, 'typed record/selector/encoded frame mismatch')
    if r.form == 'CALL':
        need(family(r)==('floor_value' if raw[0]==0xe8 else 'ceil_value'), 'wrong call role')


def owner_intervals(export, windows):
    result = defaultdict(list)
    for f in table(export/'functions.tsv'):
        owner = int(f['entry_va'],16)
        ranges = [(int(a,16),int(b,16)+1) for a,b in (s.split('-') for s in f['inclusive_ranges'].split(';'))]
        if owner == THUNK:
            need(f['thunk']=='1' and f['name']=='floor' and ranges==[(THUNK,THUNK+6)], 'floor thunk ownership')
            result[THUNK].append((THUNK,THUNK+6,owner))
        for pc,win in windows.items():
            start,end = win[0].pc,win[-1].end
            for a,b in ranges:
                if a < end and start < b:
                    result[pc].append((a,b,owner if f['thunk']=='0' else 0))
    need(result[THUNK]==[(THUNK,THUNK+6,THUNK)], 'missing floor thunk')
    return result


def contained(intervals, start, end, owner):
    overlap = [(a,b,o) for a,b,o in intervals if a < end and start < b]
    return len(overlap)==1 and overlap[0][0]<=start<end<=overlap[0][1] and overlap[0][2]==owner


def blocks(path):
    data = path.read_bytes()
    head = b'static constinit const Block blocks[] = {'
    need(data.count(head)==1, 'ambiguous block table')
    rows = data.split(head,1)[1].split(b'};',1)[0].strip().splitlines()
    out = []
    for line in rows:
        m = re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+|0),&[a-zA-Z_0-9]+\},',line.strip())
        need(m is not None, 'malformed dispatch block')
        out.append(tuple(int(v,16) for v in m.groups()))
    return out


NODES = re.compile(rb'\["(?:ram|const)",([4-9][0-9]{6}),[0-9]+\]')


def foreign_operand(pc, row, value, own_call):
    for code,out,args in row[3]:
        for ix,node in enumerate([out,*args]):
            if not node or node[0] not in ('const','ram') or node[1]!=value:
                continue
            if ix==1 and op(code,out,*args)==op('COPY',FIP,const(pc)) and value==pc:
                continue
            if ix==3 and pc==own_call and op(code,out,*args)==op('STORE',None,SPACE,ESP,const(pc+row[1])):
                continue
            return True
    return False


def typed_data(listing, widths, windows):
    needed = {r.pc for win in windows.values() for r in win} | {THUNK}
    interior = defaultdict(set)
    for pc,win in windows.items():
        for byte in range(win[0].pc+1,win[-1].end):
            interior[byte].add(pc)
    denied, records = {}, {}
    prefixes = tuple(('['+str(v)+',').encode() for v in sorted(needed))
    cursor = 0
    with gzip.open(listing,'rb') as f:
        for line in f:
            n = line.count(b'["space",')
            touched = {v for m in NODES.finditer(line) if (v:=int(m[1])) in interior}
            if touched or line.startswith(prefixes):
                row = json.loads(line)
                pc = row[0]
                if pc in needed:
                    need(pc not in records, 'duplicate typed PC')
                    records[pc] = (row,widths[cursor:cursor+n],digest(line))
                for v in touched:
                    for own in interior[v]:
                        if foreign_operand(pc,row,v,own):
                            denied[own] = f'typed reference {pc:#x} -> {v:#x}'
            cursor += n
    need(cursor==len(widths) and set(records)==needed, 'typed listing/width coverage')
    return records,denied


def case_record(data,r):
    key = f'\ncase {r.pc:#x}:\n'.encode()
    need(data.count(key)==1, 'ambiguous generated case')
    start = data.index(key)+len(key)
    end = data.index(b'\n',data.index(b'\n',start)+1)
    marker,line = data[start:end].split(b'\n')
    need(marker==f'// guest {r.pc:#x} size={r.size} ops={r.ops} kind={r.kind}'.encode(), 'generated site marker')
    need(data.startswith(f'\ncase {r.end:#x}:\n'.encode(),end), 'case has extra statements or misplaced successor')
    return marker,line


def readbacks(generated, rows, frame_sites, manifest=None):
    def source(name):
        raw = (generated/name).read_bytes()
        if manifest is not None:
            need(digest(raw)==manifest.get(name), 'unsealed W25 source '+name)
        return raw.replace(b'\r\n',b'\n')
    by_band = defaultdict(list)
    for r in rows.values():
        by_band[r.pc & ~65535].append(r)
    out = {}
    kernels = {}
    for band,items in by_band.items():
        data = source(f'bands/{band:08x}.cpp')
        for r in items:
            marker,line = case_record(data,r)
            if r.kind=='stop':
                need(line.startswith(f'return stop({r.pc:#x},"CALL","{r.reason}"); // '.encode()), 'wrong baseline stop')
            else:
                call=rb'(op_'+r.form.encode()+rb'_([a-f0-9]{16}))\(m,'+hex(r.pc).encode()+rb'(?:,0x[a-f0-9]+u(?:ll)?)*\)'
                if r.kind=='branch':
                    prefix=f'return branch({r.owner:#x},{r.target:#x},{r.end:#x},'.encode()
                    m=re.fullmatch(re.escape(prefix)+call+rb'\);',line)
                else:
                    m=re.fullmatch(call+b';',line)
                need(m is not None, 'non-native generated statement')
                stem = m[2][:1].decode()
                if stem not in kernels:
                    kernels[stem]=source(f'operations/{stem}.cpp')
                code=kernels[stem]
                key=(b'\nbool ' if r.kind=='branch' else b'\nvoid ')+m[1]+b'('
                need(code.count(key)==1, 'ambiguous native operation')
                begin=code.index(key)+1
                body=code[begin:code.index(b'\n}',begin)+2]
                # Some sealed prefix kernels delegate retirement (COMISS to
                # cmp32::reg). The full kernel identity, not a substring that
                # looks like a commit, binds W25 and the successor.
                need(b'return stop(' not in body, 'explicit stop in native kernel')
                if r.pc in frame_sites and r.form=='XORPS':
                    need(b'=xmm_zero;' in body and b'xmm_xor(' not in body, 'opaque XMM source read')
                if r.pc in frame_sites and r.form=='FSTP':
                    need(b'.fstp_m64(' in body, 'wrong native producer width')
                line+=b'\n'+body
            out[r.pc]=digest(marker+b'\n'+line)
    return out


def tsv(header, rows):
    return (header+'\n'+''.join('\t'.join(r)+'\n' for r in rows)).encode('ascii')


def selection(data, allowed, foreign):
    need(data.endswith(b'\n') and b'\r' not in data and data.isascii(), 'noncanonical approval bytes')
    header,*rows=data[:-1].decode('ascii').split('\n')
    need(header==CANDIDATE,'wrong approval header')
    last=0
    count=0
    for row in rows:
        f=row.split('\t')
        need(len(f)==6,'wrong approval column count')
        for i,v in enumerate(f[:5]):
            need(i==3 and not v or re.fullmatch(r'0x[1-9a-f][0-9a-f]{0,7}',v), 'noncanonical address')
        pc=int(f[0],16)
        need(pc>last,'unsorted or repeated approval')
        last=pc
        if f[5] in ('floor_value','ceil_value'):
            need(tuple(f)==allowed.get(pc),'unproved numeric tuple '+f[0]); count+=1
        else:
            need(tuple(f)==foreign.get(pc), 'unknown foreign tuple '+f[0])
    return count


def run(root, baseline, baseline_sha):
    run25=root/W25; gen=run25/'generated'; export=root/W22
    listing=export/'indexed/sho.text.jsonl.gz'; width_file=listing.with_suffix('.gz.widths')
    files={'image':root/IMAGE,'index':run25/'INDEX.json','sites':gen/'sites.tsv','functions':export/'functions.tsv',
           'listing':listing,'widths':width_file,'program':gen/'program.cpp','policy':root/'tools/offline/checkpoints.tsv',
           'ctors':run25/'checks/constructors.tsv'}
    for k,p in files.items(): pinned(p,PINS[k])
    if baseline:
        pinned(baseline/'sites.tsv',baseline_sha)
    image=files['image'].read_bytes(); pe_imports(image)
    calls=inventory(files['sites']); original={hex(v).encode() for v in calls}
    owners={r.owner for r in calls.values()}|{THUNK}
    rows,targets,foreign_calls=load_sites(files['sites'],original,owners,baseline/'sites.tsv' if baseline else None,image)
    by_pc={r.pc:r for v in rows.values() for r in v}
    thunk=by_pc[THUNK]
    need(thunk==Site(THUNK,6,1,THUNK,'JMP','stop',0,'indirect-or-local-branch'), 'floor thunk must stay stopped')
    guarded={int(x,16) for r in table(files['policy']) if r['image']=='sho' for x in [r['primary_va'],*r['additional_evidence_vas'].split()] if x!='-'}
    ctors={int(r['root'],16) for r in table(files['ctors']) if r['root']}
    windows,holds,paths={},{},{}
    for pc,call in calls.items():
        try:
            need(call.owner and call.owner not in ctors,'orphan/initializer owner')
            win=extent(rows[call.owner],call,lambda r:enc(image,r))
            for r in win: graph(r.pc,enc(image,r),r.form)
            start,end=win[0].pc,win[-1].end
            need(not any(start<v<end for v in targets), 'explicit interior control target')
            need(not any(start<=v<end or v==call.owner for v in guarded), 'checkpoint contact')
            for v in range(start+1,end):
                need(v.to_bytes(4,'little') not in image, f'on-disk interior absolute reference {v:#x}')
            paths[pc]=owner_path(call.owner,start,rows[call.owner],lambda r:enc(image,r)); windows[pc]=win
        except Refused as e: holds[pc]=str(e)
    intervals=owner_intervals(export,windows)
    dispatch=blocks(files['program']); later=blocks(baseline/'program.cpp') if baseline else dispatch
    records,foreign=typed_data(listing,width_file.read_bytes(),windows)
    match(thunk,enc(image,thunk),*records[THUNK][:2])
    for pc,win in tuple(windows.items()):
        try:
            start,end,owner=win[0].pc,win[-1].end,calls[pc].owner
            for intervals_ in (intervals[pc], dispatch, later):
                need(contained(intervals_,start,end,owner), 'overlap/split/foreign owner')
            need(pc not in foreign,foreign.get(pc))
            for r in win: match(r,enc(image,r),*records[r.pc][:2])
        except Refused as e:
            holds[pc]=str(e); del windows[pc]
    manifest_path=gen/'generated.json'
    pinned(manifest_path,json.loads(files['index'].read_bytes())['integrity']['generated/generated.json'])
    manifest=json.loads(manifest_path.read_bytes())['files']
    frame_sites={r.pc:r for win in windows.values() for r in win}
    all_sites={p:by_pc[p] for pc in windows for p in paths[pc]} | frame_sites
    readback=readbacks(gen,all_sites,frame_sites,manifest)
    receipts=''.join(f'{p:#x}\t{readback[p]}\n' for p in sorted(frame_sites)).encode('ascii')
    need(digest(receipts)==CASE_SHA, 'W25 frame/case/kernel receipt mismatch')
    if baseline: need(readbacks(baseline,all_sites,frame_sites)==readback, 'changed selected path/case/kernel')
    allowed,env,evidence={},{},{}
    for pc,win in sorted(windows.items()):
        r=calls[pc]; name=family(r)
        allowed[pc]=(hex(pc),hex(r.owner),hex(r.end),hex(r.target) if r.target else '',hex(FLOOR if r.target else CEIL),name)
        env[pc]=tuple(map(hex,(pc,win[0].pc,pc-3,r.end,win[-1].pc,win[-1].end)))
        evidence[hex(pc)]={'owner_entry_path_to_reservation':[hex(p) for p in paths[pc]],
            'window':[{'pc':hex(s.pc),'bytes':enc(image,s).hex(),'form':s.form,'typed_line_sha':records[s.pc][2],
                       'selector_widths':records[s.pc][1].hex(),'case_and_kernel_sha':readback[s.pc]} for s in win]}
    return calls,allowed,holds,env,evidence,foreign_calls


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root','--repo',type=Path,default=Path.cwd()); cli.add_argument('--baseline',type=Path)
    cli.add_argument('--baseline-sha'); cli.add_argument('--approved',type=Path); cli.add_argument('--approved-sha')
    cli.add_argument('--emit-dir',type=Path,help='write candidate evidence here, not approval')
    a=cli.parse_args()
    need(bool(a.approved)==bool(a.approved_sha) and bool(a.baseline)==bool(a.baseline_sha),'file and SHA required together')
    calls,allowed,holds,env,evidence,foreign=run(a.root,a.baseline,a.baseline_sha)
    proposal=tsv(CANDIDATE,allowed.values())
    need(digest(proposal)==PROPOSAL_SHA, 'closed frame census changed')
    count=None
    if a.approved:
        data=a.approved.read_bytes(); need(digest(data)==a.approved_sha,'wrong approved SHA'); count=selection(data,allowed,foreign)
    report={'pins':PINS,'baseline_sites':a.baseline_sha or PINS['sites'],'census':len(calls),'holds':len(holds),
            'floor':sum(t[-1]=='floor_value' for t in allowed.values()),'ceil':sum(t[-1]=='ceil_value' for t in allowed.values()),
            'proposal_sha':digest(proposal),'approved_round_rows':count}
    if a.emit_dir:
        a.emit_dir.mkdir(parents=True,exist_ok=True)
        outputs={'proposed.tsv':proposal,'envelopes.tsv':tsv('pc\tstart\tproducer\tconsume\tcleanup\tend',env.values()),
                 'holds.tsv':tsv('pc\towner\tservice\treason',((hex(pc),hex(calls[pc].owner),family(calls[pc]),holds[pc]) for pc in sorted(holds))),
                 'evidence.json':(json.dumps({'summary':report,'frames':evidence},indent=2)+'\n').encode()}
        for k,b in outputs.items(): (a.emit_dir/k).write_bytes(b)
    print(json.dumps(report,sort_keys=True))


if __name__=='__main__':
    try: main()
    except (Refused,OSError,KeyError,IndexError) as exc: raise SystemExit(f'floor-frames: {exc}')
