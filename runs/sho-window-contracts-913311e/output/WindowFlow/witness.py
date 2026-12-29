"""Static evidence only. Run with python -I -B from the project root.
No input code is loaded or evaluated. --rows adds literal typed listing joins.
"""
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
W6 = ROOT / 'runs/sho-init-913311e/export'
W17 = ROOT / 'runs/sho-shutdown-913311e/export'
W18 = ROOT / 'runs/sho-lifetime-913311e'
GEN = W18 / 'generated'
LIST = W6 / 'indexed/sho.text.jsonl.gz'
PINS = {
    ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W18 / 'INDEX.json': '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e',
    GEN / 'sites.tsv': '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806',
    GEN / 'program.cpp': 'adad4cd7282e295e66682cbcee82bcbaba3e05c8724098ef004d0749820155fc',
    GEN / 'services.tsv': 'cf6e21a6ba3e3e200bd248949078d8f307b85642f58e714f5d1bc0d7609551ae',
    GEN / 'gaps.tsv': '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
    W17 / 'functions.tsv': '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    W6 / 'resolved_calls.tsv': '466f9c4e5f6b34d43c2061cca66f9f371d9cfb2dab00ee3628ae573cd36088ea',
    LIST: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    Path(str(LIST) + '.widths'): 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    Path(str(LIST) + '.tsv'): '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    Path(str(LIST) + '.registers.tsv'): 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
}
assert __debug__ and sys.argv[1:] in ([], ['--rows'])
for path, sha in PINS.items():
    with path.open('rb') as f:
        if hashlib.file_digest(f, 'sha256').hexdigest() != sha:
            raise ValueError(f'identity mismatch: {path}')


def tsv(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


report = {'sha256': {p.relative_to(ROOT).as_posix(): s for p, s in PINS.items()}}
pe = next(iter(PINS)).read_bytes()
rd = lambda off: struct.unpack_from('<I', pe, off)[0]
half = lambda off: struct.unpack_from('<H', pe, off)[0]
nt = rd(60)
opt = nt + 24
base = rd(opt + 28)
assert pe[nt:nt+4] == b'PE\0\0' and half(nt+4) == 0x14c and half(opt) == 0x10b
assert base == 0x400000 and base + rd(opt+16) == 0x694faa
assert half(nt+22) & 1 and struct.unpack_from('<II', pe, opt+96+5*8) == (0, 0)
sects = {}
for j in range(half(nt+6)):
    h = opt + half(nt+20) + 40*j
    name = pe[h:h+8].rstrip(b'\0').decode('ascii')
    sects[name] = (rd(h+12), rd(h+20), min(rd(h+8), rd(h+16)))
for name in ['.text', '.rdata', '.data']:
    rva, raw, length = sects[name]
    assert rva == raw
assert sects['.text'] == (0x1000, 0x1000, 0x4a27f7)


def cstring(rva):
    assert 0x4a4000 <= rva < 0x60d000
    return pe[rva:pe.index(b'\0', rva, 0x60d000)].decode('ascii')


imports = {}
imp, size = struct.unpack_from('<II', pe, opt+104)
for desc in range(imp, imp+size, 20):
    ilt, _, _, module, iat = struct.unpack_from('<5I', pe, desc)
    if not iat:
        break
    for j in range(0, 0x10000, 4):
        lookup = rd(ilt+j)
        if not lookup:
            break
        if lookup >> 31:
            continue
        name = cstring(module) + '!' + cstring(lookup+2)
        if name in ('USER32.dll!LoadCursorA', 'USER32.dll!RegisterClassA', 'MSVCR80.dll!_acmdln'):
            assert name not in imports and lookup == rd(iat+j)
            imports[name] = [hex(base+iat+j), hex(ilt+j), hex(lookup)]
assert {k:v[0] for k,v in imports.items()} == {'USER32.dll!LoadCursorA':'0x8a4844',
    'USER32.dll!RegisterClassA':'0x8a484c', 'MSVCR80.dll!_acmdln':'0x8a453c'}
report['slot_va_ilt_rva_hint_name_rva'] = imports

# Intervals are half-open; include interior bytes, gap bytes and non-entry targets.
intervals = [(0x401080,0x4012a2),(0x4012b0,0x401497),(0x4014b0,0x4016e3),
             (0x694ce9,0x694ec8),(0x8a4844,0x8a4848),(0x8a484c,0x8a4850)]

def foreign(a, t):
    return any(lo <= t < hi and not lo <= a < hi for lo,hi in intervals)


owners = {0x401080,0x4012b0,0x4014b0,0x4016e3,0x4046d0,0x694b8e,0x694ce9,0x694ec8,
          0x694faa,0x69557c,0x6955c1,0x695766,0x6958aa}
cover = {}
for r in tsv(W17 / 'functions.tsv'):
    a = int(r['entry_va'],16)
    if a not in owners:
        continue
    assert r['thunk'] == '0'
    n = 0
    for seg in r['inclusive_ranges'].split(';'):
        lo,hi = (int(x,16) for x in seg.split('-'))
        for p in range(lo,hi+1):
            assert p not in cover
            cover[p] = a
            n += 1
    assert n == int(r['body_byte_count'])
assert set(cover.values()) == owners
for p in range(0x82ae4b,0x82ae69):
    cover[p] = 0  # Unowned handler bytes, not another callable owner.
site, external_edges, stop_counts = {}, [], {}
all_rows = 0
with (GEN / 'sites.tsv').open('rb') as f:
    next(f)
    for line in f:
        all_rows += 1
        addr, size, ops, owner, mn, kind, target, reason = line.rstrip(b'\r\n').split(b'\t')
        pc = int(addr,16)
        if target and foreign(pc,int(target,16)):
            external_edges.append([hex(pc), target.decode(), kind.decode()])
        if pc in cover:
            assert (int(owner,16) if owner else 0) == cover[pc]
            site[pc] = (int(size), int(ops), mn.decode(), kind.decode(), target.decode(), reason.decode())
        if kind == b'stop' and mn in (b'CALL',b'JMP'):
            key = (mn+b':'+reason.split(b':')[0]).decode()
            stop_counts[key] = stop_counts.get(key,0)+1
assert all_rows == 1422697
assert external_edges == [['0x4014e2','0x401080','call'],['0x694e24','0x4014b0','call'],
                          ['0x694faf','0x694ce9','branch']]
assert not any(foreign(int(r['site'],16),int(r['target'],16)) for r in tsv(W6/'resolved_calls.tsv') if r['target'])
report['external_edges'] = external_edges
report['global_held_call_jump_counts_not_callers'] = stop_counts
report['stops_by_owner'] = {hex(o):{hex(p):s[-1] for p,s in site.items() if cover[p]==o and s[3]=='stop'} for o in sorted(owners|{0})}
assert site[0x4014fb][-1] == 'import:USER32.dll!LoadCursorA'
assert site[0x401531][-1] == 'import:USER32.dll!RegisterClassA'
assert site[0x694da1][-1] == 'offline:crt.constructor_dispatch'
assert site[0x40485d][-1].startswith('import:MSVCP80.dll!??0?$basic_string')
assert site[0x4016e7][-1] == 'import:USER32.dll!DestroyWindow'
assert site[0x694f37][-1] == 'import:MSVCR80.dll!_encode_pointer'
services = {int(r['va'],16):r['service'] for r in tsv(GEN/'services.tsv')}
assert not ({0x4014fb,0x401531} & services.keys())
report['selected_services'] = {hex(k):v for k,v in services.items() if k in site}
program = (GEN/'program.cpp').read_bytes()
for row in [b'{0x694cf0,0x69557c,0x694cf5,FrameAction::open,88,0x6955c0,0x694ec2},',
            b'{0x694ec2,0x6955c1,0x694ec7,FrameAction::close,88,0x6955d4,0x694cf0},',
            b'{0x694e24,0x4014b0,0x694e29},', b'{0x4014e2,0x401080,0x4014e7},',
            b'{0x401262,0x4046d0,0x401267},', b'{0x694d78,0x695734,0x694d7d},']:
    assert program.count(row)==1

# Filter only by decimal input address prefixes; then inspect structured operands, never evaluate ops.
needles = sorted({b','+str(x//1000).encode() for lo,hi in intervals for x in range(lo,hi)})
widths = Path(str(LIST)+'.widths').read_bytes()
refs, joined, used = [], {}, set()
count = expected_offset = 0
with LIST.open('rb') as f:
    for band in tsv(Path(str(LIST)+'.tsv')):
        assert f.tell()==int(band['file_offset'])
        pos = int(band['widths_offset'])
        assert pos == expected_offset
        rows = gzip.decompress(f.read(int(band['compressed_bytes']))).splitlines()
        assert len(rows)==int(band['instructions'])
        count += len(rows)
        relevant = int(band['band_va'],16) in {0x400000,0x690000,0x820000}
        for line in rows:
            start = pos
            pos += line.count(b'["space",')
            p = int(line[1:line.index(b',')]) if relevant else None
            if p not in site and not any(x in line for x in needles):
                continue
            pc,sz,mn,ops = json.loads(line)
            for name,out,inputs in ops:
                for space,v,w in inputs:
                    if space in ('ram','const') and foreign(pc,v):
                        refs.append([hex(pc),name,space,hex(v),w])
            if pc not in site:
                continue
            assert pc not in joined and site[pc][:3] == (sz,len(ops),mn)
            for q in range(pc,pc+sz):
                assert cover[q] == cover[pc] and q not in used
                used.add(q)
            ws = widths[start:pos]
            assert len(ws)==sum(s=='space' for _,_,ins in ops for s,_,_ in ins)
            joined[pc] = (pe[pc-base:pc-base+sz].hex(), start, ws.hex(), ops)
        expected_offset += int(band['widths_bytes'])
        assert pos == expected_offset
assert count == all_rows and len(widths)==expected_offset and used==cover.keys() and joined.keys()==site.keys()
assert refs == [['0x4014e2','CALL','ram','0x401080',4], ['0x4014fb','COPY','ram','0x8a4844',4],
                ['0x40151d','COPY','const','0x4012b0',4], ['0x401531','COPY','ram','0x8a484c',4],
                ['0x4016ed','COPY','const','0x401630',4], ['0x694e24','CALL','ram','0x4014b0',4],
                ['0x694faf','BRANCH','ram','0x694ce9',4]]
report['all_external_ram_const_inputs'] = refs

# Literal push, call and EBP-relative load forms. Selector widths are not data widths.
r = lambda i: ['register',i,4]
c = lambda i: ['const',i,4]
ram = lambda i: ['ram',i,4]
space = ['space','ram',0]
sub = ['INT_SUB',r(16),[r(16),c(4)]]
store = lambda v: ['STORE',None,[space,r(16),v]]
for pc,raw,src in [(0x694e1b,'50',r(0)),(0x694e1c,'56',r(24)),(0x694e1d,'6a00',c(0)),
                   (0x694e1f,'6800004000',c(base)),(0x4014e1,'50',r(0)),
                   (0x4014f5,'68ea030000',c(0x3ea)),(0x4014fa,'53',r(12)),(0x401515,'51',r(4))]:
    code,_,w,ir = joined[pc]
    tmp = ir[0][1]
    assert code==raw and w=='08' and tmp[0]=='unique' and tmp[2]==4
    assert ir==[['COPY',tmp,[src]],sub,store(tmp)]
for pc,target,ret in [(0x694e24,0x4014b0,0x694e29),(0x4014e2,0x401080,0x4014e7),(0x401262,0x4046d0,0x401267)]:
    code,_,w,ir = joined[pc]
    assert code=='e8'+struct.pack('<i',target-ret).hex() and w=='08'
    assert ir==[sub,store(c(ret)),['CALL',None,[ram(target)]]]
for pc,slot,ret in [(0x4014fb,0x8a4844,0x401501),(0x401531,0x8a484c,0x401537)]:
    code,_,w,ir = joined[pc]
    tmp = ir[0][1]
    assert code=='ff15'+struct.pack('<I',slot).hex() and w=='08' and tmp[0]=='unique' and tmp[2]==4
    assert ir==[['COPY',tmp,[ram(slot)]],sub,store(c(ret)),['CALLIND',None,[tmp]]]
    assert cover[ret]==cover[pc]==0x4014b0
for pc,raw,disp,dst in [(0x4014de,'8b4510',16,0),(0x4014f2,'8b5d08',8,12),(0x40158b,'8b4d14',20,4)]:
    code,_,w,ir = joined[pc]
    addr, val = ir[0][1],ir[1][1]
    assert code==raw and w=='04' and ir==[['INT_ADD',addr,[r(20),c(disp)]],
        ['LOAD',val,[space,addr]],['COPY',r(dst),[val]]]
for pc in [0x401643,0x4016e0]:
    code,_,w,ir = joined[pc]
    assert code=='c21000' and w=='08' and ir==[['LOAD',r(644),[space,r(16)]],
        ['INT_ADD',r(16),[r(16),c(4)]],['INT_ADD',r(16),[r(16),c(16)]],['RETURN',None,[r(644)]]]
for pc,raw in [(0x694ce9,'6a58'),(0x694e0c,'f645c401'),(0x694e12,'0fb745c8'),(0x694e18,'6a0a'),
               (0x4014c1,'81ec9c050000'),(0x4014db,'8965f0'),(0x4014ea,'85c0'),(0x401501,'33c9'),
               (0x401512,'8d4dc8'),(0x401524,'895dd8'),(0x401527,'8945e0'),(0x401537,'6685c0'),
               (0x4016ed,'b830164000'),(0x401407,'83fe24'),(0x401443,'894318'),(0x401446,'89431c')]:
    assert joined[pc][0] == raw

# All byte offsets, not just aligned pointers or known instruction starts. Raw hits are not grants.
words = []
for name in ['.text','.rdata','.data','.tls']:
    rva,raw,n = sects[name]
    for match in re.finditer(rb'(?=..[\x40\x69\x8a]\x00)',pe[raw:raw+n],re.S):
        a = base+rva+match.start()
        x = rd(raw+match.start())
        if any(lo<=x<hi for lo,hi in intervals):
            words.append([hex(a),hex(x)])
report['unaligned_or_aligned_word_hits'] = words
text = pe[0x1000:0x4a37f7]
rel = []
for match in re.finditer(rb'(?=([\xe8\xe9]|\x0f[\x80-\x8f]))', text):
    i = match.start()
    j = i + len(match[1])
    if j+4 <= len(text):
        a = base+0x1000+i
        goal = base+0x1000+j+4+struct.unpack_from('<i',text,j)[0]
        if foreign(a,goal):
            rel.append([hex(a),hex(goal)])
for lo,hi in intervals[:4]:
    for a in range(lo-130,hi+130):
        op = pe[a-base]
        if (0x70<=op<=0x7f or 0xe0<=op<=0xe3 or op==0xeb) and not lo<=a<hi:
            goal = a+2+struct.unpack_from('b',pe,a-base+1)[0]
            if lo<=goal<hi:
                rel.append([hex(a),hex(goal)])
report['external_rel32_rel8_byte_candidates'] = rel
report['exception_word_chain'] = {hex(a):hex(rd(a-base)) for a in [0x4014b6,0x82ae60,0x999bec,0x999bf4,
    0x999bc8,0x999bb4,0x4016ee,0x694cec,0x9ef08c,0x9ef090,0x9ef098,0x9ef09c]}
report['gaps'] = [r for r in tsv(GEN/'gaps.tsv') if int(r['start'],16) in (0x401497,0x40165a,0x694e63,0x694eaf)]
report['owners'] = {}
for o in sorted(owners|{0}):
    rows = [[hex(a),site[a],j] for a,j in joined.items() if cover[a]==o]
    digest = hashlib.sha256(json.dumps(rows,separators=(',',':')).encode('ascii')).hexdigest()
    report['owners'][hex(o)] = {'rows':len(rows),'ops':sum(s[1] for _,s,_ in rows),'join_sha256':digest}
    if '--rows' in sys.argv:
        report['owners'][hex(o)]['va_site_bytes_offset_selectors_ops'] = rows
print(json.dumps(report,sort_keys=True,indent=2))
