"""Static period witness. Read bytes, metadata and graphs only. No guest operation is evaluated.

    python -I -B check_period.py --root REPO [--controls] [--generated NEW/generated]
                                [--service-cpp NEW/source/tools/lift/whole/service.cpp]

Only this submission and the SHA-pinned, read-only typed_windows.py helper are imported.
The independent semantic checks below do not use the generator's behavior as their oracle.
"""
from argparse import ArgumentParser
from collections import Counter
from dataclasses import dataclass, replace
from gzip import decompress
from hashlib import sha256
import csv
import io
import json
from pathlib import Path
import re
import struct
import sys


BASE, WINMAIN, CONFIG, CRT = 0x400000, 0x4014b0, 0x42b310, 0x694ce9
SLOTS = {0x8a48d8: 'timeBeginPeriod', 0x8a48dc: 'timeEndPeriod', 0x8a48e0: 'timeGetTime'}
# pc -> owner, period-push, IAT, service. These are independent of the module under test.
SITES = {
    0x4015e8: (WINMAIN, 0x4015e6, 0x8a48d8, 'period_begin'),
    0x4016c4: (WINMAIN, 0x4016c2, 0x8a48dc, 'period_end'),
    0x42b3c5: (CONFIG, 0x42b3b3, 0x8a48d8, 'period_begin'),
}
LIST = 'sho.text.jsonl.gz'
INDEX = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
LIST_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
FUNCTIONS = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W20_INDEX = '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e'
HELPER = '983281f071073752ee62af2797370254d1011272e9d032144000e8f05ff76b0e'
EXTENTS = {WINMAIN: ((WINMAIN, 0x40165a), (0x401660, 0x4016e3)), CONFIG: ((CONFIG, 0x42b6d8),),
           CRT: ((CRT, 0x694e63), (0x694e92, 0x694eaf), (0x694eb6, 0x694ec8)),
           0x42a250: ((0x42a250, 0x42a2f4),), 0x42f170: ((0x42f170, 0x42f344),),
           0x811b80: ((0x811b80, 0x811bb7),)}
# All reviewed rows including both discontinuous WinMain spans (no padding row),
# complete prefix before the constructor call and balanced helper/return sites.
WINDOWS = ((0x694e1b, 0x694e29), *EXTENTS[WINMAIN], (CONFIG, 0x42b3d7), (0x42b68d, 0x42b6a5),
           (0x811b80, 0x811bb7), (0x42a250, 0x42a2f4), (0x42aff5, 0x42aff8), (0x42f341, 0x42f344))


class Refused(ValueError):
    pass


def require(condition, reason):
    if not condition:
        raise Refused(reason)


def sealed(path, digest):
    b = path.read_bytes()
    require(sha256(b).hexdigest() == digest, f'input seal: {path}')
    return b


def tsv(b):
    return csv.DictReader(io.StringIO(b.decode('utf-8')), delimiter='\t')


def u32(b, offset):
    return struct.unpack_from('<I', b, offset)[0]


def identity(img):
    pe = u32(img, 60)
    opt = pe+24
    require(img[:2] == b'MZ' and img[pe:pe+6] == b'PE\0\0L\x01' and
            img[opt:opt+2] == b'\x0b\x01' and u32(img, opt+28) == BASE, 'PE32 identity')
    table = opt+struct.unpack_from('<H', img, pe+20)[0]
    text, ro = (struct.unpack_from('<8sIIII12xI', img, table+i*40) for i in range(2))
    require((text[0].rstrip(b'\0'), text[2], text[3], text[4], text[5]) ==
            (b'.text', 0x1000, 0x4a3000, 0x1000, 0x60000020) and
            ro[0].rstrip(b'\0') == b'.rdata' and ro[2] == ro[4] and ro[5] == 0x40000040,
            'file-backed section spans')
    imports, ndesc = struct.unpack_from('<II', img, opt+104)
    iat, nbytes = struct.unpack_from('<II', img, opt+192)
    require((imports, ndesc, iat, nbytes) == (0x606d08, 0x140, ro[2], 2632), 'directory bounds')
    descriptors = [struct.unpack_from('<IIIII', img, p) for p in range(imports, imports+ndesc, 20)]
    desc = [d for d in descriptors[:-1] if img[d[3]:d[3]+10] == b'WINMM.dll\0']
    require(descriptors[-1] == (0,)*5 and desc == [(0x607720, 0, 0, 0x6078b2, 0x4a48d8)],
            'unique WINMM descriptor')
    ilt, _, _, _, first = desc[0]
    names = {}
    for i, ((slot, symbol), hint) in enumerate(zip(SLOTS.items(), (159, 160, 163), strict=True)):
        ref = u32(img, ilt+4*i)
        require(slot-BASE == first+4*i and iat <= first+4*i <= iat+nbytes-4 and
                ref == u32(img, first+4*i) and ro[2] <= ref < ro[2]+ro[1] and
                img[ref:ref+3+len(symbol)] == struct.pack('<H', hint)+symbol.encode()+b'\0', 'ILT/IAT name')
        names[slot] = 'WINMM.dll!' + symbol
    require(u32(img, ilt+12) == u32(img, first+12) == 0, 'WINMM table terminators')
    for slot in (0x8a48d8, 0x8a48dc):
        uses = [m.start()+BASE-2 for m in re.compile(re.escape(struct.pack('<I', slot))).finditer(
            img, text[4], text[4]+text[3])]
        require(uses == [pc for pc, (_, _, s, _) in SITES.items() if s == slot], 'raw literal census')
    return names


class Layout:
    """Focus-only independent view of sealed function-map extents."""
    def __init__(self, records):
        self.rows = {}
        self.thunks = set()
        self.intervals = []
        for r in records:
            o = int(r['entry_va'], 16)
            if o not in EXTENTS and o != 0x42acf0:
                continue
            spans = tuple((int(v.split('-')[0], 16), int(v.split('-')[1], 16)+1)
                          for v in r['inclusive_ranges'].split(';'))
            require(o not in self.rows and r['thunk'] == '0' and
                    sum(b-a for a,b in spans) == int(r['body_byte_count']) and
                    (o not in EXTENTS or spans == EXTENTS[o]), 'function bounds')
            self.rows[o] = r
            self.intervals.extend((a,b,o) for a,b in spans)
        require(set(self.rows) == {*EXTENTS, 0x42acf0}, 'missing owner')

    def owner(self, pc):
        return next((o for a,b,o in self.intervals if a <= pc < b), 0)


@dataclass(frozen=True)
class Row:
    pc: int
    raw: bytes
    mnem: str
    ops: list
    widths: bytes
    owner: int

    def instruction(self):
        return self.pc, len(self.raw), self.mnem, self.ops


def read_listing(directory, image, layout):
    index = list(tsv(sealed(directory/(LIST+'.tsv'), INDEX)))
    widths = sealed(directory/(LIST+'.widths'), WIDTHS)
    listing = sealed(directory/LIST, LIST_SHA)
    rows, refs, entries = {}, [], []
    # Whole-listing census without decoding or emulating an instruction: lexical
    # match of the exporter grammar for direct ram operands; check all members.
    direct = re.compile(rb'\["(?:C?BRANCH|CALL)",null,\[\["ram",(\d+),4\]')
    operand = re.compile(rb'\["(?:ram|const)",('+str(0x8a48d8).encode()+b'|'+str(0x8a48dc).encode()+rb'),4\]')
    for band in index:
        address = int(band['band_va'], 16)
        pos = int(band['file_offset'])
        data = decompress(memoryview(listing)[pos:pos+int(band['compressed_bytes'])])
        def pc_at(hit):
            start = data.rfind(b'\n', 0, hit)+1
            return int(data[start+1:data.index(b',', start)])
        for hit in direct.finditer(data):
            dst = int(hit[1])
            if WINMAIN <= dst < 0x4016e3 or CONFIG <= dst < 0x42b6d8:
                pc = pc_at(hit.start())
                # Also retain any transfer from later in config back into its
                # constructor prefix. A loop there could repeat the inner Begin.
                if (layout.owner(pc) != layout.owner(dst) or layout.owner(dst) == 0 or
                        pc >= 0x42b3d7 and CONFIG <= dst < 0x42b3d7):
                    entries.append((pc, dst))
        refs.extend((pc_at(hit.start()), int(hit[1])) for hit in operand.finditer(data))
        for lo, hi in WINDOWS:
            if lo & ~0xffff != address:
                continue
            start = data.index(f'\n[{lo},'.encode())+1
            cursor = int(band['widths_offset'])+data.count(b'["space",', 0, start)
            p = lo
            while p < hi:
                end = data.index(b'\n', start)+1
                line = data[start:end]
                pc, n, m, ops = json.loads(line)
                k = line.count(b'["space",')
                require(pc == p and pc not in rows and n > 0 and pc+n <= hi and
                        layout.owner(pc) == layout.owner(pc+n-1) != 0, 'row span/owner')
                rows[pc] = Row(pc, image[pc-BASE:pc-BASE+n], m, ops, widths[cursor:cursor+k], layout.owner(pc))
                p += n
                cursor += k
                start = end
    return rows, refs, entries


def census(refs, entries):
    require(Counter(refs) == Counter((pc, s) for pc, (_,_,s,_) in SITES.items()), 'listing slot census')
    require(Counter(entries) == Counter(((0x401600, CONFIG), (0x694e24, WINMAIN))), 'cross-owner entries')


# Templates are equality patterns over serialized nodes. No arithmetic opcode is applied.
def r(n, size=4): return ['register', n, size]
def k(n, size=4): return ['const', n, size]
def u(n, size=4): return ['unique', n, size]
def ref(n): return ['ram', n, 4]
def op(name, dest, *args): return [name, dest, list(args)]
def cp(dest, src): return op('COPY', dest, src)
SP, EIP, Z, SPACE = r(16), r(644), r(518,1), ['space','ram',0]
SUB = op('INT_SUB', SP, SP, k(4))


def exact(row, encoding, name, graph, widths):
    require(row.raw == encoding, f'{row.pc:x} encoding')
    require(row.mnem == name and row.ops == graph, f'{row.pc:x} typed graph')
    require(row.widths == widths, f'{row.pc:x} selector')


def push(row, raw, data, temp):
    exact(row, bytes.fromhex(raw), 'PUSH', [cp(temp, data), SUB, op('STORE', None, SPACE, SP, temp)], b'\x08')


def call(row, target, direct=False):
    if direct:
        raw = b'\xe8' + struct.pack('<i', target-row.pc-5)
        pre, transfer = [], op('CALL', None, ref(target))
    else:
        raw = b'\xff\x15'+struct.pack('<I', target)
        t = u(388864)
        pre, transfer = [cp(t, ref(target))], op('CALLIND', None, t)
    exact(row, raw, 'CALL', [*pre, SUB, op('STORE', None, SPACE, SP, k(row.pc+len(raw))), transfer], b'\x08')


def ret(row, cleanup):
    raw = b'\xc2'+struct.pack('<H', cleanup) if cleanup else b'\xc3'
    extra = [op('INT_ADD', SP, SP, k(cleanup))] if cleanup else []
    exact(row, raw, 'RET', [op('LOAD', EIP, SPACE, SP), op('INT_ADD', SP, SP, k(4)),
                           *extra, op('RETURN', None, EIP)], b'\x08')


BRANCHES = {0x4014ec: ('JZ',0x401630), 0x40153a: ('JZ',0x401630), 0x4015b8: ('JZ',0x4015e6),
            0x4015e4: ('JNZ',0x4015c0), 0x401618: ('JNZ',0x401646), 0x401658: ('JMP',0x401660),
            0x401667: ('JNZ',0x4016b3), 0x401679: ('JZ',0x401696), 0x40167e: ('JZ',0x4016b3),
            0x401694: ('JMP',0x401660), 0x4016ab: ('JNZ',0x401660), 0x4016b1: ('JMP',0x401660)}


def branch(row, name, target):
    if name == 'JMP':
        opcode, graph = b'\xeb', [op('BRANCH', None, ref(target))]
    elif name == 'JNZ':
        inv = u(97280,1)
        opcode, graph = b'\x75', [op('BOOL_NEGATE',inv,Z), op('CBRANCH',None,ref(target),inv)]
    else:
        opcode = b'\x0f\x84' if row.pc in (0x4014ec, 0x40153a) else b'\x74'
        graph = [op('CBRANCH',None,ref(target),Z)]
    n = 4 if len(opcode)==2 else 1
    raw = opcode+(target-row.pc-len(opcode)-n).to_bytes(n,'little',signed=True)
    exact(row, raw, name, graph, b'')


def order(rows):
    # Project only direct *normal* intra-owner CFG edges. Calls have a conditional
    # normal-return continuation, not permission to enter or return from that callee.
    graph = {}
    for p,row in rows.items():
        if row.owner != WINMAIN: continue
        targets = set()
        if row.mnem != 'JMP' and row.mnem != 'RET': targets.add(p+len(row.raw))
        if p in BRANCHES: targets.add(BRANCHES[p][1])
        require(all(q in rows and rows[q].owner == WINMAIN for q in targets), 'invalid CFG target')
        graph[p] = targets
    def reachable(start, omit=()):
        seen, open_set = set(), [start]
        while open_set:
            p = open_set.pop()
            if p not in seen and p not in omit:
                seen.add(p)
                open_set.extend(graph[p]-seen)
        return seen
    require({0x4015e8,0x401600,0x401643,0x4016c4,0x4016e0} <= reachable(WINMAIN), 'conditional paths')
    for dominator, dependent in [(0x4015e6,0x4015e8),(0x4015e8,0x401600),(0x401600,0x401611),
                                 (0x401611,0x4016c4),(0x401646,0x4016c4),(0x4016bd,0x4016c4),
                                 (0x4016c2,0x4016c4),(0x4016c4,0x4016e0)]:
        require(dependent not in reachable(WINMAIN,(dominator,)), 'period dominance')
    early = reachable(0x40161a)
    require(0x401643 in early and not early.intersection((0x4016bd,0x4016c4,0x4016e0)) and
            0x401643 in reachable(WINMAIN,(0x4015e8,)) and 0x401643 in reachable(0x401605) and
            0x401643 not in reachable(0x401646), 'no End on early exits')
    # A positive-length cycle through a period site would invalidate 2:1 even
    # with the same number of static calls. Check normal direct CFG arcs only.
    for pc in (0x4015e8,0x401600,0x4016c4):
        require(all(pc not in reachable(next_pc) for next_pc in graph[pc]), 'repeating period event')


def semantics(rows):
    for pc,(owner,p,slot,_) in SITES.items():
        require(rows[pc].owner == rows[p].owner == owner, f'{pc:x} caller')
        push(rows[p], '6a01', k(1), u(543488))
        call(rows[pc], slot)
    for pc, target in ((0x694e24,WINMAIN), (0x401600,CONFIG), (0x401611,0x42f170),
                       (0x40162b,0x42a250), (0x4016a4,0x42acf0), (0x4016bd,0x42a250),
                       (0x42b393,0x811b80), (0x811b82,0x694fd8)):
        call(rows[pc], target, True)
    for pc,amt in ((0x401643,16),(0x4016e0,16),(0x42b6a2,4),(0x42aff5,4),
                   (0x42f341,8),(0x811bb6,0),(0x42a2f3,0)):
        ret(rows[pc], amt)
    require({p for p,x in rows.items() if x.owner == WINMAIN and x.mnem.startswith('J')} == set(BRANCHES),
            'WinMain branch census')
    for pc,(m,dst) in BRANCHES.items(): branch(rows[pc], m, dst)
    # Data/flag dependencies: EAX result from period is not used to authorize a
    # later operation. AL at 401616 is AFTER the separate CALL 401611; similarly
    # 42b3d1 stores the tick result, not the return from timeBeginPeriod.
    exact(rows[0x401653],bytes.fromhex('bb12000000'),'MOV',[cp(r(12),k(18))],b'')
    exact(rows[0x4016ca],bytes.fromhex('b801000000'),'MOV',[cp(r(0),k(1))],b'')
    for pc,byte,size in ((0x4015b6,'85c0',4),(0x4015e2,'85c0',4), (0x401616,'84c0',1),
                         (0x401677,'85c0',4),(0x4016a9,'84c0',1)):
        row = rows[pc]
        t = u(672256 if size==1 else 673280,size)
        require(row.raw==bytes.fromhex(byte) and row.mnem=='TEST' and row.widths==b'' and
                op('INT_AND',t,r(0,size),r(0,size)) in row.ops and op('INT_EQUAL',Z,t,k(0,size)) in row.ops,
                f'{pc:x} result width')
    push(rows[0x4015ee], '68d43ea500', k(0xa53ed4), u(544512))
    for pc in (0x4015f3,0x401607,0x401621,0x40169e,0x4016b3):
        t=u(26624)
        exact(rows[pc],bytes.fromhex('8d8d58faffff'),'LEA',[op('INT_ADD',t,r(20),k(0xfffffa58)),cp(r(4),t)],b'')
    exact(rows[0x42b337],b'\x8b\xf1','MOV',[cp(r(24),r(4))],b'')
    require(rows[0x42b33f].raw == b'\x33\xdb' and op('INT_XOR',r(12),r(12),r(12)) in rows[0x42b33f].ops,
            'EBX definition')
    # Verify EBX/BL source slices, including private helper's lack of EBX writes.
    def overlaps(dest, lo, hi):
        return dest and dest[0]=='register' and dest[1]<hi and dest[1]+dest[2]>lo
    for p,x in rows.items():
        if 0x42b341 <= p <= 0x42b3c5 or x.owner==0x811b80:
            require(not any(overlaps(d,12,16) or overlaps(d,24,28) for _,d,_ in x.ops), 'nonvolatile writes')
    for pc,enc,base,disp,src,width in (
        (0x42b3b5,'895c2464',16,100,12,4),(0x42b3b9,'889e28050000',24,1320,12,1),
        (0x42b3bf,'899e2c050000',24,1324,12,4),(0x42b3d1,'8986f8040000',24,1272,0,4)):
        addr = u(30208 if base==16 else 26624)
        val = u(41728 if width==4 else 41216,width)
        a,b = (k(disp),r(base)) if base==16 else (r(base),k(disp))
        exact(rows[pc],bytes.fromhex(enc),'MOV',[op('INT_ADD',addr,a,b),cp(val,r(src,width)),
                                                op('STORE',None,SPACE,addr,val)],b'\x04')
    require([p for p in rows if 0x42b3b3<=p<0x42b3cb] == [0x42b3b3,0x42b3b5,0x42b3b9,0x42b3bf,0x42b3c5],
            'single argument window')
    call(rows[0x42b3cb], 0x8a48e0)
    require(not any(row.mnem.startswith('J') or row.mnem=='RET' for pc,row in rows.items()
                    if CONFIG <= pc < 0x42b3c5), 'constructor path skips Begin')
    order(rows)


def frozen_sites(data, services, startup):
    # Limit readback to relevant prior refusals; do not use diagnostic labels as proof.
    boundaries={0x401540,0x401548,0x40154e,0x401552,0x401585,0x401595,0x40159c,0x4015a2,0x4015b4,
                0x4015c4,0x4015ce,0x4015e0,0x40161b,0x401646,0x401675,0x401684,0x40168e,0x4016af}
    want=boundaries|set(SITES)|{0x42b3cb,0x811b82,0x694e24,0x401600}
    selected={}
    for x in tsv(data):
        p=int(x['va'],16)
        if p in want:
            require(p not in selected,'duplicate site'); selected[p]=x
    require(set(selected)==want,'missing site')
    for pc,(o,_,slot,_) in SITES.items():
        x=selected[pc]
        require((x['owner'],x['mnemonic'],x['size'],x['ops'],x['kind'],x['reason']) ==
                (hex(o),'CALL','6','4','stop','import:WINMM.dll!'+SLOTS[slot]),'W20 period boundary')
    require(selected[0x42b3cb]['reason']=='import:WINMM.dll!timeGetTime' and
            all(selected[p]['kind']=='stop' for p in boundaries),'W20 preserved boundaries')
    for p,target in ((0x401600,CONFIG),(0x694e24,WINMAIN)):
        require((selected[p]['kind'],selected[p]['target'])==('call',hex(target)),'W20 caller edge')
    entries=list(tsv(services))
    require(not any(int(x['va'],16) in SITES for x in entries) and
            len([x for x in entries if x=={'va':'0x811b82','service':'allocate_new',
                                          'import':'MSVCR80.dll!??2@YAPAXI@Z'}])==1,'W20 service scope')
    review=next(s for s in json.loads(startup)['native_review'] if s['name']=='config')
    require(review['review_only'] and review['entry']==hex(CONFIG) and len(review['first_stops'])==1 and
            review['first_stops'][0]['va']=='0x42b3c5' and not review['first_stops'][0]['pending_resumes'],
            'not a live config frame')
    return {p:selected[p] for p in boundaries}


def candidate(directory, boundaries):
    services=list(tsv((directory/'services.tsv').read_bytes()))
    period=[(int(s['va'],16),s['service'],s['import']) for s in services if
            s['service'] in ('period_begin','period_end') or s['import'] in
            ('WINMM.dll!timeBeginPeriod','WINMM.dll!timeEndPeriod') or int(s['va'],16) in SITES]
    expected=[(p,name,'WINMM.dll!'+SLOTS[slot]) for p,(_,_,slot,name) in SITES.items()]
    require(Counter(period)==Counter(expected),'candidate service scope')
    seen=set()
    for x in tsv((directory/'sites.tsv').read_bytes()):
        p=int(x['va'],16)
        if p not in SITES and p not in boundaries: continue
        require(p not in seen,'duplicate candidate row');seen.add(p)
        if p in SITES:
            require((x['owner'],x['mnemonic'],x['size'],x['ops'],x['kind'])==
                    (hex(SITES[p][0]),'CALL','6','4','service'),'candidate site binding')
        else: require(x==boundaries[p], 'broadened USER32/dispatch boundary')
    require(seen==set(SITES)|set(boundaries),'missing candidate rows')


def signature(source):
    # Check the actual dispatch signature, not a comment or a second ABI manifest.
    text=re.sub(r'//[^\n]*|/\*[\s\S]*?\*/','',source)
    body=re.search(r'\bSignature\s+signature\s*\([^)]*\)\s*\{\s*switch\s*\(service\)\s*\{(.*?)\bdefault\s*:',text,re.S)
    require(body is not None,'unknown signature switch')
    cases={}
    for labels,vals in re.findall(r'((?:\s*case\s+Service::\w+\s*:)+)\s*return\s*\{([^{}]*)\}\s*;',body[1]):
        for name in re.findall(r'Service::(\w+)',labels):
            require(name not in cases,'duplicate signature');cases[name]=[v.strip() for v in vals.split(',')]
    for name in ('period_begin','period_end'):
        fields=cases.get(name,[])
        require(fields in (['1','false','true'], ['1','false','true','false'],
                           ['1','false','true','false','4']), 'one u32 stdcall argument/full EAX')
    # Declaration order matters for those aggregate literals, as do defaults.
    require(re.search(r'struct\s+Signature\s*\{\s*u32\s+arguments\s*;\s*bool\s+cdecl\s*;\s*bool\s+returns\s*;'
                      r'\s*bool\s+returns_edx\s*=\s*false\s*;\s*unsigned\s+result_width\s*=\s*4\s*;\s*\};',text),
            'signature declaration order/defaults')


def retirement(source):
    # Structural cross-check of the fused stdcall boundary, not execution. The
    # service sees pre-CALL ESP; committed ESP retires past exactly one u32.
    s=''.join(re.sub(r'//[^\n]*|/\*[\s\S]*?\*/','',source).split())
    a=s.index('voidlocal_call_body(');s=s[a:s.index('switch(service)',a)]
    pieces=('constautoabi=signature(pc,service);','constautopointer=u32(step.reg(esp,4));',
            'constu32bytes=abi.arguments*4;','if(!m.policy.fits_service(pointer,bytes))',
            'constautostatus=m.ram.check_word_store(site,pointer-4);','if(status!=Status::ok)',
            'step.store(pointer-4,4,pc+length);','Frameframe(m,m.environment,site);','constautofinish=[&]{',
            'if(frame.has_result()!=abi.returns||frame.has_high_result()!=abi.returns_edx)',
            'stage_external_clobbers(step);','if(!abi.cdecl)step.put(esp,4,pointer+bytes);',
            'if(frame.has_result())step.put(0,abi.result_width,frame.result());',
            'if(frame.has_high_result())step.put(8,4,frame.high_result());','step.retire();','m.forget_external_fp();')
    require(all(s.count(piece)==1 for piece in pieces) and
            [s.index(piece) for piece in pieces]==sorted(s.index(piece) for piece in pieces), 'stdcall retirement')


class EditedBytes:
    """Read-through evidence path: invert ONE byte of a selected file in-memory.

    All offsets and member lengths still come from the original sealed index.
    This is deliberately only a byte transport, with no guest registers or ops.
    """
    def __init__(self,path,leaf,position):
        self.path,self.leaf,self.position=path,leaf,position

    def __truediv__(self,child):
        return EditedBytes(self.path/child,self.leaf,self.position)

    def with_suffix(self,suffix):
        return EditedBytes(self.path.with_suffix(suffix),self.leaf,self.position)

    def read_bytes(self):
        raw=self.path.read_bytes()
        if self.path.name!=self.leaf:return raw
        mutant=bytearray(raw);mutant[self.position]^=1
        return mutant

    def open(self,mode):
        return io.BytesIO(self.read_bytes()) if self.path.name==self.leaf else self.path.open(mode)


def controls(mod, approved, export, image, layout, names, rows, refs, entries):
    checked=[]
    def deny(label, reason, fn):
        try: fn()
        except ValueError as error:
            require(reason in str(error),f'{label} wrong denial: {error}');checked.append(label);return
        raise Refused(f'{label} incorrectly accepted')
    def change(pc, label, reason, **kw):
        deny(label,reason,lambda:semantics({**rows, pc:replace(rows[pc],**kw)}))
    def require_none(value):require(value is None,'unexpected site grant')
    for p,(owner,q,slot,name) in SITES.items():
        row=rows[p];prefix=f'{p:x}:'
        def at(x, o=owner, permits=approved):return mod.match(permits,x.instruction(),o,image,layout,x.widths)
        require(at(row)==name,'positive call matcher')
        for label, altered in [('selector',replace(row,widths=b'\x04')),
                               ('duplicate selector',replace(row,widths=b'\x08\x08')),
                               ('short call',replace(row,raw=row.raw[:5])), ('jump',replace(row,mnem='JMP')),
                               ('forged continuation',replace(row,ops=[*row.ops[:2],
                                  op('STORE',None,SPACE,SP,k(p+5)),row.ops[3]])),
                               ('word slot',replace(row,ops=[cp(u(388864),['ram',slot,2]),*row.ops[1:]])),
                               ('different indirect target',replace(row,ops=[*row.ops[:3],op('CALLIND',None,r(12))]))]:
            require_none(at(altered));checked.append(prefix+label)
        require_none(at(row,CRT));checked.append(prefix+'wrong owner')
        require_none(at(row,permits={}));checked.append(prefix+'missing admission')
        change(q,prefix+'argument byte','encoding',raw=b'\x6a\x02')
        change(q,prefix+'EBX masquerades as literal','typed graph',ops=[cp(u(543488),r(12)),*rows[q].ops[1:]])
        change(q,prefix+'argument selector','selector',widths=b'\x04')
        deny(prefix+'denied call byte','boundary',lambda:mod.collect(export,image,layout,names,{p+1}))
    for p in (0x42b3cb,0x40162b,0x4016bd,0x4015e6,0x4016ca):
        x=rows[p];require_none(mod.match({p:approved[0x4016c4]},x.instruction(),x.owner,image,layout,x.widths))
        checked.append(f'{p:x}:no invented End/tick/neighbor')
    for p in (0x4015b8,0x4015e4,0x401618,0x401667,0x40167e):
        change(p,f'{p:x}:changed branch target','typed graph',ops=[*rows[p].ops[:-1],op('CBRANCH', None, ref(0x4016c4),Z)])
    change(0x401616,'AL tested as EAX','result width',ops=rows[0x4015b6].ops)
    change(0x401653,'quit selector changed to period','typed graph',ops=[cp(r(12),k(1))])
    change(0x42b3b5,'indexed level aliases argument','typed graph',ops=[op('INT_ADD',u(30208),k(0),SP),*rows[0x42b3b5].ops[1:]])
    change(0x42b3b9,'BL widened to EBX','typed graph',ops=[rows[0x42b3b9].ops[0],cp(u(41216,1),r(12)),rows[0x42b3b9].ops[2]])
    change(0x42b3bf,'DWORD object write narrowed','typed graph',ops=[rows[0x42b3bf].ops[0],cp(u(41728),r(12,1)),rows[0x42b3bf].ops[2]])
    change(0x811b8e,'helper clobbers EBX','nonvolatile writes',ops=[cp(r(12),k(1))])
    change(0x42b6a2,'config RET loses pop','typed graph',ops=rows[0x811bb6].ops)
    change(0x4016e0,'WinMain RET drops twelve bytes','encoding',raw=b'\xc2\x0c\x00')
    change(0x42b3cb,'tick replaced by End','typed graph',ops=rows[0x4016c4].ops)
    deny('missing inner Begin','listing slot census',lambda:census(refs[:-1],entries))
    deny('invented destructor End','listing slot census',lambda:census([*refs,(0x42a2f3,0x8a48dc)],entries))
    deny('foreign config caller','cross-owner entries',lambda:census(refs,[*entries,(0x401611,CONFIG)]))
    deny('config loops through Begin','cross-owner entries',lambda:census(refs,[*entries,(0x42b401,0x42b3b3)]))
    deny('interior bypass of literal','cross-owner entries',lambda:census(refs,[*entries,(0x694e24,0x42b3c5)]))
    deny('wrong DLL, same name','import identity',lambda:mod.collect(export,image,layout,{**names,0x8a48d8:'other!timeBeginPeriod'},{}))
    deny('constructor caller denied','boundary',lambda:mod.collect(export,image,layout,names,{0x401600}))
    deny('CRT fallthrough denied','resume',lambda:mod.collect(export,image,layout,names,{0x694e29}))
    # Change raw bytes in memory only, with syntactically valid unrelated IR unchanged.
    mutant=bytearray(image);mutant[0x4015e7-BASE]=2
    deny('altered push despite sealed listing','instruction bytes',lambda:mod.collect(export,mutant,layout,names,{}))
    mutant[0x4015e7-BASE]=1;mutant[0x4a48d8:0x4a48dc]=mutant[0x4a48dc:0x4a48e0]
    deny('swapped import IAT vs ILT','ILT/IAT name',lambda:identity(mutant))
    # Exercise collect(), not just match(), against mutated published evidence.
    for label,leaf,offset,reason in [('altered caller member',LIST,1200,'listing member'),
                                     ('shifted selector index',LIST+'.tsv',1,'selector index'),
                                     ('wrong inner argument selector',LIST+'.widths',35569,'selector widths'),
                                     ('wrong End selector',LIST+'.widths',333,'selector widths')]:
        changed=EditedBytes(export,leaf,offset)
        deny(label,reason,lambda:mod.collect(changed,image,layout,names,{}))
    # Unknown ABI declarations/refusals are text checks only, not service invocations.
    fixture=('struct Signature {u32 arguments;bool cdecl;bool returns;bool returns_edx=false; unsigned result_width=4;}; '
             'Signature signature(u32 pc,Service service) '
             '{switch(service){case Service::period_begin:case Service::period_end:return {1,false,true}; default: x;}}')
    signature(fixture)
    for label,bad in [('cdecl','1,true,true'),('zero arguments','0,false,true'),('void result','1,false,false'),
                      ('narrow result','1,false,true,false,2'),('EDX result','1,false,true,true,4')]:
        deny(label,'stdcall',lambda:signature(fixture.replace('1,false,true',bad)))
    deny('reordered signature', 'declaration order', lambda:signature(fixture.replace('cdecl;bool returns','returns;bool cdecl')))
    return checked


def main():
    parser=ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path.cwd());parser.add_argument('--controls',action='store_true')
    parser.add_argument('--generated',type=Path);parser.add_argument('--service-cpp',type=Path)
    args=parser.parse_args();root=args.root
    w20=root/'runs/sho-window-contracts-913311e';export=root/'runs/sho-shutdown-913311e/export'
    directory=root/'runs/sho-init-913311e/export/indexed';image=sealed(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    index=json.loads(sealed(w20/'INDEX.json',W20_INDEX));ix=index['integrity']
    source=w20/'source/tools/lift/whole';sealed(source/'typed_windows.py',HELPER)
    sys.path[:0]=[str(Path(__file__).resolve().parent),str(source)]
    import period_calls as mod
    engine_path='tools/lift/whole/service.cpp'
    # Frozen boundary never recognized the two new service enum members; only
    # test its existing retirement discipline, not a fabricated prior binding.
    engine=sealed(w20/'source'/engine_path,index['source_snapshot'][engine_path]).decode();retirement(engine)
    names=identity(image);layout=Layout(tsv(sealed(export/'functions.tsv',FUNCTIONS)))
    rows,refs,entries=read_listing(directory,image,layout);census(refs,entries);semantics(rows)
    approved=mod.collect(export,image,layout,names,{})
    require(set(approved)==set(SITES),'unscoped admission')
    for p,x in rows.items():
        val=mod.match(approved,x.instruction(),x.owner,image,layout,x.widths)
        require(val==(SITES[p][3] if p in SITES else None),'strict row selector')
    boundaries=frozen_sites(*(sealed(w20/p,ix[p]) for p in ('generated/sites.tsv','generated/services.tsv','checks/startup.json')))
    if args.generated: candidate(args.generated,boundaries)
    if args.service_cpp:
        src=args.service_cpp.read_text(encoding='utf-8');signature(src);retirement(src)
    checked=controls(mod,approved,export,image,layout,names,rows,refs,entries) if args.controls else []
    if args.controls:
        for label,old,new in [('wrong pop','pointer + bytes','pointer + 4 + bytes'),
                              ('cdecl pop','if (!abi.cdecl)','if (abi.cdecl)'),
                              ('short return slot','pointer - 4, 4, pc + length','pointer - 4, 2, pc + length'),
                              ('wrong MMRESULT register','step.put(0, abi.result_width','step.put(8, abi.result_width')]:
            try: retirement(engine.replace(old,new))
            except Refused: checked.append(label)
            else: raise Refused(f'{label} incorrectly accepted')
    print(json.dumps({'decision':'three statically bound one-u32 stdcall sites; no live invocation proved',
                      'uses':{hex(p):u.service for p,u in approved.items()},'checked_rows':len(rows),
                      'iend_only':hex(0x4016c4),'caller_edges':[[hex(p),hex(q)] for p,q in entries],
                      'immutable_prior_stops':len(boundaries),'config_root':'review only, no caller',
                      'candidate_readback':bool(args.generated),'candidate_signature':bool(args.service_cpp),
                      'negative_controls':len(checked),'controls':checked},indent=2))


if __name__=='__main__':
    main()
