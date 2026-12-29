"""Run with python -I -B from the checkout. Structural comparisons only."""
from bisect import bisect_right
from collections import Counter, namedtuple
import csv
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct

OUT = Path(__file__).resolve().parent
EXPORT = Path('runs/sho-script-owners-913311e/export')
BASELINE = Path('runs/sho-matrix-data-913311e/generated')
BASE = 0x400000
HEADER = 'pc owner cmp ja default reg table targets'
Site = namedtuple('Site', 'pc size ops owner name kind target reason')

def digest(data):
    return sha256(data).hexdigest()


def pinned(path, pin):
    data = path.read_bytes()
    assert digest(data) == pin, path
    return data


def tsv(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def save(name, header, rows):
    with (OUT / name).open('w', encoding='ascii', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(header.split())
        w.writerows(rows)
    print(name, len(rows), digest((OUT / name).read_bytes()))


def graph(c, j, p, default, reg, n, table):
    a, b = ['unique', 400128, 4], ['unique', 400640, 4]
    x, y, z = ['unique', 301056, 4], ['unique', 301312, 1], ['unique', 301568, 1]
    idx, imm = ['register', reg, 4], ['const', n, 4]
    cf, zf = ['register', 512, 1], ['register', 518, 1]
    cmp = [c, 3, 'CMP', [
        ['COPY', a, [idx]], ['INT_LESS', cf, [a, imm]],
        ['INT_SBORROW', ['register', 523, 1], [a, imm]], ['INT_SUB', b, [a, imm]],
        ['INT_SLESS', ['register', 519, 1], [b, ['const', 0, 4]]],
        ['INT_EQUAL', zf, [b, ['const', 0, 4]]], ['INT_AND', x, [b, ['const', 255, 4]]],
        ['POPCOUNT', y, [x]], ['INT_AND', z, [y, ['const', 1, 1]]],
        ['INT_EQUAL', ['register', 514, 1], [z, ['const', 0, 1]]]]]
    either, above = ['unique', 98048, 1], ['unique', 98560, 1]
    ja = [j, p-j, 'JA', [['BOOL_OR', either, [cf, zf]], ['BOOL_NEGATE', above, [either]],
                         ['CBRANCH', None, [['ram', default, 4], above]]]]
    m, ptr, word = ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
    jmp = [p, 7, 'JMP', [['INT_MULT', m, [idx, ['const', 4, 4]]],
                         ['INT_ADD', ptr, [['const', table, 4], m]],
                         ['LOAD', word, [['space', 'ram', 0], ptr]], ['BRANCHIND', None, [word]]]]
    return b''.join((json.dumps(row, separators=(',', ':'))+'\n').encode('ascii') for row in (cmp, ja, jmp))


def main():
    image = pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'), '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    assert image[:2] == b'MZ'
    pe = struct.unpack_from('<I', image, 60)[0]
    assert image[pe:pe+4] == b'PE\0\0' and struct.unpack_from('<H', image, pe+4)[0] == 0x14c
    opt = pe+24
    assert struct.unpack_from('<H', image, opt)[0] == 0x10b and struct.unpack_from('<I', image, opt+28)[0] == BASE
    sec = opt+struct.unpack_from('<H', image, pe+20)[0]
    name, length, rva, raw_size, offset, flags = struct.unpack_from('<8s4I12xI', image, sec)
    assert name.rstrip(b'\0') == b'.text' and flags == 0x60000020 and rva == offset and length <= raw_size <= len(image)-offset
    start, end = BASE+rva, BASE+rva+length
    print('PE text (start,end,offset,raw,flags)', *map(hex,(start,end,offset,raw_size,flags)))
    def data(lo, hi):
        assert start <= lo < hi <= end
        return image[lo-BASE:hi-BASE]
    pinned(BASELINE/'generated.json', '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1')
    sites = pinned(BASELINE/'sites.tsv', '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e')
    gaps = list(tsv(pinned(BASELINE/'gaps.tsv', '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87')))
    gap_starts = [int(r['start'],16) for r in gaps]
    functions = tsv(pinned(EXPORT/'functions.tsv', '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'))
    spans, thunks = [], set()
    for r in functions:
        owner = int(r['entry_va'],16)
        if r['thunk'] != '0': thunks.add(owner)
        for interval in r['inclusive_ranges'].split(';'):
            a,b = (int(x,16) for x in interval.split('-'))
            spans.append((a,b,owner))
    spans.sort()
    starts = [a for a,b,o in spans]
    assert all(a[1] < b[0] for a,b in zip(spans, spans[1:]))
    def owning(v):
        i = bisect_right(starts, v)-1
        return spans[i][2] if i >= 0 and v <= spans[i][1] else 0
    policy = pinned(Path('tools/offline/checkpoints.tsv'), '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc')
    denied = {int(r['primary_va'],16) for r in tsv(policy) if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    w2 = Path('runs/sho-wave2-913311e/output/CoverageMap/data')
    seeds = tsv(pinned(w2/'seeds.tsv', '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17'))
    roots = {owning(int(s,16)) for r in seeds for s in (r['va'],r['redirect']) if s}
    eh = tsv(pinned(w2/'eh_stubs.tsv', '1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8'))
    handlers = {owning(int(s,16)) for r in eh for s in re.findall(r'0x[0-9a-f]+',r['stub']+' '+r['parent_entries'])}
    handlers.update(owning(int(r['va'],16)) for r in tsv(pinned(w2/'funclets.tsv', '9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6')))
    jumps = {int(r['lo'],16):int(r['hi_exclusive'],16) for r in tsv(pinned(w2/'intervals.tsv', '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9')) if r['label']=='jump_table'}
    jump_starts = sorted(jumps)
    listing = EXPORT/'indexed/sho.text.jsonl.gz'
    bands = {int(r['band_va'],16):r for r in tsv(pinned(listing.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'))}
    packed = pinned(listing, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    widths = pinned(listing.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    # Independent occupancy census: use ledger starts/lengths, no decoding gaps.
    lengths = bytearray(end-start)
    ingress = set()
    candidates = []
    prev = prev2 = None
    holds = []
    for line in io.BytesIO(sites):
        if line.startswith(b'va\t'): continue
        pc,size,ops,owner,mn,kind,target,reason = line.rstrip(b'\n').split(b'\t')
        p, size = int(pc,16), int(size)
        assert start <= p < p+size <= end and not lengths[p-start]
        lengths[p-start] = size
        if target: ingress.add(int(target,16))
        row = Site(p,size,int(ops),int(owner,16) if owner else 0,mn,kind,int(target,16) if target else 0,reason)
        if mn==b'JMP' and size==7 and kind==b'stop':
            code = data(p,p+7)
            if code[:2] == b'\xff\x24' and code[2] in (0x85,0x8d,0x95,0x9d,0xad,0xb5,0xbd):
                if (prev2.name,prev.name) == (b'CMP',b'JA'):
                    candidates.append((prev2,prev,row))
                else: holds.append((hex(p),'nonadjacent-guard'))
        prev2,prev = prev,row
    print('adjacent',len(candidates))
    proposal, evidence, ordinal, records, band_pins = [],[],[],[],{}
    guards = {a for cmp,ja,jmp in candidates for a in range(cmp.pc,jmp.pc+7)}
    # A raw address occurrence is only a reason to withhold, never an edge grant.
    guard_refs = {m[1] for m in re.finditer(rb'(?=(..[\x40-\x8a]\x00))', image, re.S)
                  if int.from_bytes(m[1], 'little') in guards}
    last_band = None
    for cmp,ja,jmp in candidates:
        c,j,p,o = cmp.pc,ja.pc,jmp.pc,jmp.owner
        code = data(p,p+7)
        reg = (code[2]-0x85)//2
        t = int.from_bytes(code[3:],'little')
        n = data(c,j)[-1]
        if (j-c != 3 or data(c,j)[:2] != bytes((0x83,0xf8+reg//4)) or not 1 <= n <= 127 or
                not ((p-j==2 and data(j,p)[:1]==b'\x77') or (p-j==6 and data(j,p)[:2]==b'\x0f\x87'))):
            holds.append((hex(p),'guard-encoding')); continue
        default = p+int.from_bytes(data(j,p)[1 if p-j==2 else 2:], 'little', signed=True)
        reasons = []
        if (cmp != Site(c,3,10,o,b'CMP',b'native',0,b'') or ja != Site(j,p-j,3,o,b'JA',b'branch',default,b'') or
                jmp != Site(p,7,4,o,b'JMP',b'stop',0,b'indirect-or-local-branch')): reasons.append('ledger')
        if not o or o in thunks or any(owning(v)!=o for v in range(c,p+7)): reasons.append('owner')
        if o==0x4012b0: reasons.append('wndproc')
        if o and o in roots: reasons.append('seed')
        if o and o in handlers: reasons.append('eh')
        if any(v.to_bytes(4,'little') in guard_refs for v in range(j,p+7)): reasons.append('absolute-guard-word')
        if o in denied or any(v in denied for v in range(c,p+7)): reasons.append('policy')
        if o in range(c+1,p+7) or any(v in ingress for v in range(c+1,p+7)): reasons.append('alternate-entry')
        limit = t+4*(n+1)
        q = bisect_right(jump_starts,t)-1
        if q < 0 or jumps[jump_starts[q]] < limit: reasons.append('w2-extent')
        gap_pos = bisect_right(gap_starts,t)-1
        gap = gaps[gap_pos]
        lo,hi = gap_starts[gap_pos],int(gap['end_exclusive'],16)
        if not (start <= lo <= t < limit <= hi <= end and t%4==0 and digest(data(lo,hi))==gap['sha256'] and
                not any(owning(v) or lengths[v-start] or v in denied or v in ingress for v in range(t,limit))):
            holds.append((hex(p),'+'.join(reasons+['table-gap']))); continue
        targets = struct.unpack(f'<{n+1}I',data(t,limit))
        for v in (default,*targets):
            if not start<=v<end or not lengths[v-start]: reasons.append('non-site'); continue
            if any(owning(a)!=o or a in denied for a in range(v,v+lengths[v-start])): reasons.append('foreign-or-denied')
            if v in guards or v==o: reasons.append('guard-or-entry')
        band = c & ~65535
        assert band == p & ~65535
        if last_band != band:
            r = bands[band]
            at = int(r['file_offset'])
            member = packed[at:at+int(r['compressed_bytes'])]
            block = gzip.decompress(member)
            last_band = band
        i = block.index(f'[{c},'.encode('ascii'))
        assert not i or block[i-1]==10
        k = block.index(b'\n',block.index(b'\n',block.index(b'\n',i)+1)+1)+1
        width_at = int(r['widths_offset'])+block.count(b'["space",',0,i)
        width = widths[width_at:width_at+block.count(b'["space",',i,k)]
        if width != b'\x04' or block[i:k] != graph(c,j,p,default,reg,n,t):
            reasons.append('graph')
        status = '+'.join(sorted(set(reasons))) or 'local-only'
        evidence.append([*map(hex,(p,o,c,j,default,reg,t)),n,data(c,p+7).hex(),digest(block[i:k]),width_at,width.hex(),digest(member),hex(lo),hex(hi),gap['sha256'],digest(data(t,limit)),status])
        for idx,v in enumerate(targets):
            ordinal.append((hex(p),idx,hex(t+4*idx),data(t+4*idx,t+4*idx+4).hex(),hex(v),hex(owning(v)),lengths[v-start] if start<=v<end else 0,status))
        if reasons:
            holds.append((hex(p),status)); continue
        proposal.append([*map(hex,(p,o,c,j,default,reg,t)),','.join(map(hex,targets))])
        words = ', '.join(map(hex,targets))
        records.append(f'    {p:#x}: Record({o:#x}, {c:#x}, {default:#x}, {reg:#x}, {t:#x},\n        ({words}),\n        {digest(block[i:k])!r}),\n')
        band_pins[band]=digest(member)
    print('holds',Counter(reason for _,reason in holds))
    save('proposed.tsv',HEADER,proposal)
    save('triplet.tsv','pc owner cmp ja default reg table max_index bytes graph_sha width_at widths band_sha gap_start gap_end gap_sha table_sha status',evidence)
    save('dwords.tsv','pc ordinal slot bytes target owner size status',ordinal)
    save('holds.tsv','pc reason',sorted(holds))
    with (OUT/'pins.txt').open('w',encoding='ascii',newline='') as f:
        f.write('BANDS = {\n')
        for b,h in band_pins.items(): f.write(f'    {b:#x}: {h!r},\n')
        f.write('}\nRECORDS = {\n')
        f.writelines(records)
        f.write('}\n')


if __name__ == '__main__':
    main()
