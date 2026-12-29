"""Offline, static W38 data evidence. No instruction evaluation, lifted code or DLL use."""
import argparse
from bisect import bisect_right
from collections import Counter
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import pack, unpack_from

EXPORT = Path('runs/sho-script-owners-913311e/export')
LISTING = EXPORT / 'indexed/sho.text.jsonl.gz'
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
BASE = 0x400000
NARROW, WIDE = 0x8a434c, 0x8a4258
APP = {0x401750: 0x40176e, 0x4017c0: 0x4017de, 0x401820: 0x40183d}
START = 0x8974b0
TABLE = 0x8a4a48
DISPATCH = 0x694da1
BYTE_READS = (0x620094, 0x6200b2, 0x620102, 0x620156, 0x6201f0, 0x62021a, 0x620271, 0x6202be)
FORMS = {b'\xa1': 0, b'\x8b\x0d': 4, b'\x8b\x15': 8}
RAM = ['space', 'ram', 0]
SITES = {
    'sync-roots': 'b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca',
    'thread-values': '8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f',
}


def require(ok, label):
    if not ok:
        raise ValueError(label)


def signed(path, digest):
    raw = path.read_bytes()
    require(sha256(raw).hexdigest() == digest, str(path))
    return raw


def tsv(raw):
    return csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')


def words(image, value):
    needle = pack('<I', value)
    result = []
    pos = image.find(needle)
    while pos >= 0:
        result.append(pos)
        pos = image.find(needle, pos+1)
    return result


def imports(b):
    # File/RVA equality is explicitly checked for .text and .rdata only.
    def u(p): return unpack_from('<I', b, p)[0]
    def text(p):
        require(0x4a4000 <= p < 0x60cd02, 'import string outside rdata')
        return b[p:b.index(b'\0', p, 0x60cd02)].decode('ascii')
    nt = u(60)
    opt = nt + 24
    require(b[:2] == b'MZ' and b[nt:nt+8] == b'PE\0\0L\x01\x05\0' and
            b[opt:opt+2] == b'\x0b\x01' and u(opt+28) == BASE and u(opt+92) == 16, 'PE32 i386')
    sh = opt + unpack_from('<H', b, nt+20)[0]
    for delta, label, size, va, flags in ((0, b'.text', 0x4a27f7, 0x1000, 0x60000020),
                                         (40, b'.rdata', 0x168d02, 0x4a4000, 0x40000040)):
        p = sh + delta
        require(b[p:p+8].rstrip(b'\0') == label and u(p+8) == size and u(p+12) == u(p+20) == va
                and size <= u(p+16) <= len(b)-va and u(p+36) == flags, label)
    data = sh + 80
    require(b[data:data+8].rstrip(b'\0') == b'.data' and u(data+12) == 0x60d000 and
            u(data+8) == 0x67b24 and u(data+16) == 0x47000 and u(data+36) == 0xc0000040, 'data')
    dirs = opt + 96
    require(unpack_from('<II', b, dirs+8) == (0x606d08, 320) and
            unpack_from('<6I', b, dirs+88) == (0, 0, 0x4a4000, 0xa48, 0, 0), 'import directories')
    require(not any(b[0x606e34:0x606e48]), 'descriptor terminator')
    refs, occupied, names = {}, set(), {}
    for p in range(0x606d08, 0x606e34, 20):
        ilt, stamp, chain, provider, iat = unpack_from('<5I', b, p)
        dll = text(provider)
        require(ilt and iat and not stamp and not chain, 'not ordinary unbound import')
        for j in range(0xa48//4):
            a, z = ilt+4*j, iat+4*j
            require(0x4a4000 <= z < 0x4a4a48 and z not in occupied and
                    0x4a4a48 <= a <= 0x60ccfe and u(a) == u(z), 'thunk pair')
            occupied.add(z)
            ibn = u(a)
            if ibn == 0:
                break
            if ibn & 0x80000000:
                continue
            symbol = text(ibn+2)
            slot = BASE+z
            names[slot] = dll+'!'+symbol
            if 'npos' in symbol:
                refs[slot] = (p, dll, ilt, iat, j, a, ibn, unpack_from('<H', b, ibn)[0], symbol)
        else:
            raise ValueError('thunk terminator')
        if dll.casefold() == 'msvcp80.dll':
            require((p, j) == (0x606d30, 161), 'provider extent')
    require(occupied == set(range(0x4a4000, 0x4a4a48, 4)), 'IAT coverage')
    require(set(refs) == {WIDE, NARROW}, 'extra or missing npos name')
    for slot, tag, index, ibn, hint in ((WIDE, '_W', 7, 0x60a29e, 0x9a9), (NARROW, 'D', 68, 0x607baa, 0x9a7)):
        symbol = f'?npos@?$basic_string@{tag}U?$char_traits@{tag}@std@@V?$allocator@{tag}@2@@std@@2IB'
        require(refs[slot] == (0x606d30, 'MSVCP80.dll', 0x607084, 0x4a423c, index,
                               0x607084+index*4, ibn, hint, symbol), 'wrong data identity')
    return refs, names


def literal_sites(b):
    candidates = {}
    for slot, total in ((NARROW, 76), (WIDE, 8)):
        positions = words(b, slot)
        require(len(positions) == total and all(not words(b, slot+d) for d in (-3,-2,-1,1,2,3)), 'slot aliases')
        for off in positions:
            prefix, = [k for k in FORMS if b[off-len(k):off] == k]
            start = off-len(prefix)
            require(0x1000 <= start and off+4 <= 0x4a37f7, 'not text')
            candidates[BASE+start] = slot, FORMS[prefix], len(prefix)+4
    require(len(candidates) == 84, 'literal coverage')
    return dict(sorted(candidates.items()))


def ownership():
    raw = signed(EXPORT/'functions.tsv', '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
    spans = []
    for r in tsv(raw):
        for pair in r['inclusive_ranges'].split(';'):
            lo, hi = (int(s, 16) for s in pair.split('-'))
            spans.append((lo, hi, int(r['entry_va'], 16), r['thunk']))
    spans.sort()
    require(all(a[1] < b[0] for a, b in zip(spans, spans[1:])), 'ambiguous ownership')
    def owner(pc, n=1):
        i = bisect_right(spans, (pc+1,)) - 1
        lo, hi, entry, thunk = spans[i]
        if i < 0 or pc > hi:
            require(i+1 == len(spans) or pc+n <= spans[i+1][0], 'partial orphan')
            return None
        require(lo <= pc and pc+n-1 <= hi and thunk == '0', 'partial or thunk')
        return entry
    return owner


def windows(requests):
    meta = json.loads(signed(LISTING.parent/'index.json', 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'))
    require(meta['language'] == 'x86:LE:32:default' and meta['ram_id'] == 417, 'RAM profile')
    signed(LISTING.with_suffix('.gz.registers.tsv'), 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489')
    index = signed(LISTING.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    widths = signed(LISTING.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    stream = signed(LISTING, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    rows = {}
    for r in tsv(index):
        base = int(r['band_va'], 16)
        wanted = sorted(x for x in requests if x & ~65535 == base)
        if not wanted:
            continue
        off = int(r['file_offset'])
        compressed = memoryview(stream)[off:off+int(r['compressed_bytes'])]
        require(sha256(compressed).hexdigest() == meta['bands'][r['band_va']], 'member')
        band = gzip.decompress(compressed)
        token = b'["space",'
        require(band.count(token) == int(r['widths_bytes']), 'width count')
        for pc in wanted:
            if pc in rows and requests[pc] == pc:
                continue
            key = f'[{pc},'.encode()
            p = 0 if band.startswith(key) else band.index(b'\n'+key)+1
            i = int(r['widths_offset']) + band.count(token, 0, p)
            while p < len(band):
                end = band.index(b'\n', p)+1
                line = band[p:end]
                a, n, op, ops = json.loads(line)
                if a > requests[pc]:
                    break
                j = i + line.count(token)
                rows[a] = n, op, ops, widths[i:j]
                i, p = j, end
    require(requests.keys() <= rows.keys(), 'missing rows')
    return rows


def original_sites(rows, owner):
    keys = {hex(a).encode():a for a in rows}
    previous = None
    for source, digest in SITES.items():
        path = Path(f'runs/sho-{source}-913311e/generated/sites.tsv')
        catalog, seen = {}, set()
        with path.open('rb') as f:
            h = sha256()
            for line in f:
                h.update(line)
                key = line.partition(b'\t')[0]
                if b'?npos@?$basic_string' in line:
                    seen.add(int(key,16))
                if key not in keys:
                    continue
                a = keys[key]
                _, size, count, entry, mnem, kind, target, reason = line.rstrip(b'\r\n').decode().split('\t')
                n, op, ops, _ = rows[a]
                require(a not in catalog and (int(size), int(count), mnem) == (n,len(ops),op), 'listing mismatch')
                require((int(entry,16) if entry else None) == owner(a,n), 'owner mismatch')
                catalog[a] = kind, target, reason
        require(h.hexdigest() == digest and catalog.keys() == rows.keys(), 'baseline')
        require(previous is None or previous == (catalog,seen), 'predecessor drift')
        previous = catalog,seen
    return previous


def overlaps(r, node):
    return node is not None and node[0] == 'register' and node[1] < r+4 and node[1]+node[2] > r


def touches(r, ops):
    return any(overlaps(r, dst) or any(overlaps(r, src) for src in args) for _,dst,args in ops)


def reg(r, n=4): return ['register', r, n]

def ptr_source(row, slot, r, n):
    require(row == (n, 'MOV', [['COPY', reg(r), [['ram',slot,4]]]], b''), 'producer')


def load(row, r, raw):
    n, op, ops, widths = row
    require(n == 2 and widths == b'\x04' and op in ('MOV','CMP'), 'consumer size, kind or selector')
    tmp = ['unique', 94720 if op == 'MOV' else 41728, 4]
    require(ops[0] == ['LOAD', tmp, [RAM, reg(r)]] and ops[1][0] == 'COPY' and ops[1][2] == [tmp], 'consumer def-use')
    if op == 'MOV':
        dst = ops[1][1]
        require(len(ops) == 2 and dst[0] == 'register' and dst[2] == 4, 'value width')
    else:
        dst = ops[2][2][0]
        require(len(ops) == 11 and dst[0] == 'register' and dst[2] == 4 and
                all(i[2] == [dst, ops[1][1]] for i in ops[2:5]) and
                [i[0] for i in ops[2:5]] == ['INT_LESS','INT_SBORROW','INT_SUB'], 'comparison input')
    require(raw == bytes((0x8b if op == 'MOV' else 0x3b, (dst[1]//4)*8 + r//4)), 'consumer literal')
    return dst[1] if op == 'MOV' else None


def push(row, r):
    n, op, ops, widths = row
    require((n,op,widths) == (1,'PUSH',b'\x08') and len(ops) == 3 and ops[0][0] == 'COPY' and
            ops[0][2] == [reg(r)] and ops[0][1][2] == 4 and ops[2] == ['STORE',None,[RAM,reg(16),ops[0][1]]], 'value PUSH')


def first_use(rows, pc, r, owner, image):
    entry = owner(pc)
    branch = None
    while True:
        n, op, ops, w = rows[pc]
        require(owner(pc,n) == entry, 'consumer owner')
        if touches(r, ops):
            break
        require(op in ('MOV','XOR','JNZ'), 'nonlinear gap')
        if op == 'JNZ':
            require(ops[-1][0] == 'CBRANCH' and branch is None, 'split')
            branch = ops[-1][2][0][1]
        pc += n
    dst = load(rows[pc],r,image[pc-BASE:pc-BASE+n])
    if branch is not None:
        require(owner(branch,2) == entry, 'split owner')
        load(rows[branch],r,image[branch-BASE:branch-BASE+2])
    if dst is None:
        return pc, branch, pc, 'CMP'
    a = pc+n
    while True:
        z, m, q, widths = rows[a]
        require(owner(a,z) == entry and m in ('MOV','LEA','PUSH','CMP','ADD','SUB','XOR','AND'), 'use boundary')
        if touches(dst, q):
            break
        a += z
    if m == 'PUSH':
        push(rows[a], dst)
        require(image[a-BASE] == 0x50+dst//4, 'push register')
    elif m == 'CMP':
        require(any(reg(dst) in inputs for _,_,inputs in q) and not widths, 'value compare')
    else:
        require(q == [['COPY',['ram',0xa67b80,4],[reg(dst)]]] and not widths, 'store')
    return pc, branch, a, m


def startup(b, rows, baseline, names, owner):
    require(baseline[DISPATCH] == ('stop','0x69572e','offline:crt.constructor_dispatch'), 'dispatch authority')
    require(words(b, START) == [TABLE-BASE+4*1241] and unpack_from('<4I',b,TABLE-BASE+4*1241) ==
            (START,0x8974c0,0x8974d0,0x8974f0), 'dormant initializer order')
    require(words(b,0xa67b80) == [0x4974b9,0x4974c1,0x4974f1] and
            words(b,0xa67b84) == [a+9-BASE for a in BYTE_READS[4:]] + [0x4974c6], 'global references')
    require(baseline[0x8974da] == ('stop','','import:'+names[0x8a4334]), 'constructor stop')
    aliases = []
    def account(a, kind, location, size):
        n,m,ops,w = rows[a]
        require(baseline[a][0] == 'native', 'native consumer')
        aliases.append((a,owner(a),b[a-BASE:a-BASE+n].hex(),m,kind,location,size,w.hex()))
    for a, loc, r, size, prefix, write in ((0x8974b7,0xa67b80,4,4,b'\x89\x0d',True),
            (0x8974c0,0xa67b80,0,1,b'\xa0',False),(0x8974c5,0xa67b84,0,1,b'\xa2',True),
            (0x8974f0,0xa67b80,0,4,b'\xa1',False)):
        dst, src = ['ram',loc,size],reg(r,size)
        if not write: dst,src = src,dst
        raw = prefix+pack('<I',loc)
        require(b[a-BASE:a-BASE+len(raw)] == raw and rows[a] == (len(raw),'MOV',[['COPY',dst,[src]]],b''), 'global operand')
        account(a,'direct-write' if write else 'direct-read',loc,size)
    destinations = set()
    for a in range(0x8974f5,0x8978b5,5):
        loc = unpack_from('<I',b,a+1-BASE)[0]
        require(owner(a,5) == 0x8974f0 and b[a-BASE] == 0xa3 and loc%4 == 0 and loc not in destinations and
                rows[a] == (5,'MOV',[['COPY',['ram',loc,4],[reg(0)]]],b''), 'fanout')
        destinations.add(loc)
        account(a,'fanout',loc,4)
    require((len(destinations),min(destinations),max(destinations)) == (192,0xa11698,0xa11a94), 'fanout extent')
    for a in (0x8974bd,0x8974ca,0x8978b5):
        require(rows[a][1] == 'RET' and rows[a][3] == b'\x08' and baseline[a][0] == 'ret', 'RET')
    expected = {a+3-BASE for a in BYTE_READS} | {a+1-BASE for a in range(0x8974f5,0x8978b5,5)}
    refs = {m.start() for m in re.finditer(b'(?=.[\x16-\x1a]\xa1\x00)',b,re.S)
            if unpack_from('<I',b,m.start())[0] & ~3 in destinations}
    require(refs == expected, 'fanout literal interiors')
    for a in BYTE_READS:
        n,m,ops,w = rows[a]
        loads = [op for op in ops if op[0]=='LOAD']
        require(n == 7 and m in ('MOV','OR') and w == b'\x04' and ops[0][0]=='INT_MULT' and ops[0][2][1]==['const',4,4]
                and ops[1][0]=='INT_ADD' and ops[1][2]==[['const',0xa11698,4],ops[0][1]] and len(loads)==1
                and loads[0][1][2]==1 and loads[0][2]==[RAM,ops[1][1]], 'indexed alias byte')
        account(a,'indexed-read',0xa11698,1)
        if a in BYTE_READS[4:]:
            n,m,ops,w = rows[a+7]
            require((n,m,w)==(6,'CMP',b'') and ops[0]==['COPY',['unique',403200,1],[['ram',0xa67b84,1]]]
                    and rows[a][2][-1][1] == ops[1][2][0] and ops[1][2][1]==ops[0][1], 'paired byte comparison')
            account(a+7,'direct-compare',0xa67b84,1)
    return sorted(aliases)


def check_app(a, end, rows, baseline, owner, names):
    entry = owner(a)
    require(a == entry+1 and rows[entry][1]=='PUSH' and baseline[entry][0]=='native', 'not entry prefix')
    require(names[0x8a4348]=='MSVCP80.dll!?find_last_of@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDI@Z', 'find_last_of identity')
    pc = a+5
    while pc < end:
        n,op,ops,w = rows[pc]
        require(owner(pc,n)==entry and baseline[pc][0]=='native' and op in ('MOV','PUSH') and
                (pc == a+5 or not touches(0,ops)), 'app pointer use')
        pc += n
    require(pc == end and owner(pc,6)==entry and rows[pc][1]=='CALL' and rows[pc][2][0][2]==[['ram',0x8a4348,4]]
            and rows[pc][3]==b'\x08' and baseline[pc]==('stop','','import:'+names[0x8a4348]), 'retained call')


def denials(image, rows):
    labels = []
    def reject(label, fn, *args):
        try:
            fn(*args)
        except ValueError:
            labels.append(label)
        else:
            raise ValueError('accepted '+label)
    mutable = bytearray(image)
    for label, pos in (('provider',unpack_from('<I',image,0x606d3c)[0]),('ILT',0x607194),('IAT',0x4a4258),
                       ('wrong wide name',0x60a2a0),('wrong narrow type',0x607baa+2+68)):
        mutable[pos] ^= 1
        reject(label,imports,mutable)
        mutable[pos] ^= 1
    src = rows[START]
    reject('slot',ptr_source,src,WIDE,0,5)
    reject('reg',ptr_source,src,NARROW,4,5)
    reject('width on direct',ptr_source,(*src[:3],b'\x04'),NARROW,0,5)
    consumer = rows[START+5]
    for w in (b'', b'\x08', b'\x04\x04'):
        reject('selector:'+w.hex(),load,(*consumer[:3],w),0,b'\x8b\x08')
    reject('wrong consumer base',load,consumer,4,b'\x8b\x08')
    reject('wrong consumer destination',load,consumer,0,b'\x8b\x00')
    reject('wrong owner',first_use,rows,START+5,0,lambda pc,n=1: 1 if n==1 else 2,image)
    reject('wrong PUSH selector',push,(*rows[0x40175e][:3],b'\x04'),4)
    return labels


def compare_peer(census, rows, b):
    path = Path(__file__).parent.parent / 'SentinelLoads/typed_consumers.tsv'
    peer = list(tsv(signed(path, 'f5bff700e6fa2dd44cb71d80ed788f2cf9e02f7fb79c5cdfc158ec81afe52bce')))
    def fingerprint(a):
        n,m,ops,_ = rows[a]
        line = json.dumps([a,n,m,ops], separators=(',',':'))+'\n'
        return sha256(line.encode('ascii')).hexdigest()
    checked = 0
    for record, other in zip(census,peer,strict=True):
        a,entry,resume,slot,r,raw,pc,split,kind,selector,use = record[:11]
        require([other[k] for k in ('pc','owner','resume','slot','reg','raw','producer_row_sha256')] ==
                [hex(a),hex(entry) if entry else '',hex(resume),hex(slot),hex(r),raw,fingerprint(a)], 'peer producer')
        require((other['scope']=='hold') == (record[-1]!='proposal'), 'peer disposition')
        if not entry or split:
            require(not other['load_pc'], 'peer linear exclusion')
            continue
        require((other['load_pc'],other['load_form'],other['load_raw'],other['load_sidecar'],other['load_row_sha256']) ==
                (hex(pc),kind,b[pc-BASE:pc-BASE+2].hex(),selector,fingerprint(pc)), 'peer LOAD')
        require(other['value_consumer'].split()[0] == hex(use), 'peer functional consumer')
        checked += 1
    print('peer producer hashes and decisions',len(census),'peer LOAD hashes and value use PCs',checked)


def main(emit, peer):
    b = signed(PE,'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    refs,names = imports(b)
    pcs = literal_sites(b)
    owner = ownership()
    requests = {a:a+64 for a in pcs}
    requests.update({a:a for a in APP})
    requests.update({a:a+7 for a in BYTE_READS})
    requests.update({START:0x8978b5, DISPATCH:DISPATCH, 0x813456:0x813456})
    fs = {}
    for pc,(_,_,n) in pcs.items():
        e = owner(pc,n)
        if e is None: continue
        start, end = e-BASE, min(e+80,pc)-BASE
        read = b.find(b'\x64\xa1\0\0\0\0',start,end)
        store = b.find(b'\x64\xa3\0\0\0\0',start,end)
        if start <= read < store:
            fs[e] = read+BASE,store+BASE
            for a in fs[e]: requests[a] = a
    rows = windows(requests)
    baseline, seen = original_sites(rows, owner)
    require(seen == pcs.keys(), 'all and only original npos stops')
    for e,(rd,wr) in fs.items():
        for a,action in ((rd,'LOAD'),(wr,'STORE')):
            n,m,q,w = rows[a]
            require(owner(a,n)==e and n==6 and m=='MOV' and w==b'\x04' and q[0][2]==[reg(272),['const',0,4]]
                    and any(op==action and args[:2]==[RAM,q[0][1]] for op,_,args in q), 'FS witness')
    aliases = startup(b,rows,baseline,names,owner)
    proposed, held, census = [],[],[]
    for a,(slot,r,n) in pcs.items():
        entry = owner(a,n)
        ptr_source(rows[a],slot,r,n)
        require(baseline[a] == ('stop','','import-value:'+names[slot]), 'original refusal')
        require(owner(a+n) == entry, 'resume owner')
        use,split,value,kind = first_use(rows,a+n,r,owner,b)
        reasons = []
        if not entry: reasons.append('unowned')
        if entry in fs: reasons.append('FS-prologue')
        if split is not None: reasons.append('branch-before-load')
        if entry in APP and a > APP[entry]: reasons.append('behind-find_last_of')
        if not reasons:
            require((entry in APP or a==START) and (slot,r,n)==(NARROW,0,5) and use==a+n and
                    b[use-BASE:use-BASE+2]==b'\x8b\x08', 'proposal ceiling')
            if entry in APP: check_app(a,APP[entry],rows,baseline,owner,names)
            proposed.append((a,entry,a+n,slot,r))
        else:
            held.append((a,entry,a+n,slot,r,';'.join(reasons)))
        census.append((a,entry,a+n,slot,r,b[a-BASE:a-BASE+n].hex(),use,split,rows[use][1],rows[use][3].hex(),
                       value,kind,rows[value][3].hex(),*fs.get(entry,(None,None)),';'.join(reasons) or 'proposal'))
    require((len(proposed),len(held),len(fs))==(4,80,44), 'scope')
    for source,end in ((0x4deb96,0x4deba1),(0x4debc3,0x4debd2)):
        require(pcs[source]==(WIDE,4,6), 'wide pointer producer')
        branch = source+8
        require(rows[source+6][1]=='CMP' and rows[branch][1] in ('JNZ','JZ') and branch+rows[branch][0]==end-1
                and not touches(4,rows[branch][2]), 'wide conditional fallthrough')
        push(rows[end-1],20)
        push(rows[end],4)
        require(owner(source,end-source+1) == 0x4de630, 'wide pointer PUSH owner')
    if peer: compare_peer(census,rows,b)
    print('compared W36/W37 PCs',len(baseline),'forms',Counter((hex(slot),r) for slot,r,n in pcs.values()))
    print('owner buckets',len({r[1] for r in census}),'including blank; FS',len(fs))
    print('adjacent',Counter(r[8] for r in census if r[6]==r[2]))
    print('owned unsplit functional uses',Counter(r[11] for r in census if r[1] and not r[7]))
    print('negative controls',denials(b,rows))
    def report(name, header, records):
        lines = [header.replace(' ','\t')]
        for rec in records:
            lines.append('\t'.join('' if x is None else hex(x) if isinstance(x,int) else x for x in rec))
        raw = ('\n'.join(lines)+'\n').encode('ascii')
        print(name,len(records),sha256(raw).hexdigest())
        if emit: Path(__file__).with_name(name).write_bytes(raw)
    header = 'pc owner resume slot reg'
    report('proposed.tsv',header,proposed)
    report('held.tsv',header+' reason',held)
    report('cells.tsv',header+' raw load split_load kind selector value_use operation use_selector fs_read fs_store assessment',census)
    report('aliases.tsv','pc owner raw mnemonic role location size selector',aliases)
    report('imports.tsv','slot descriptor provider ilt iat index lookup ibn hint symbol',[(slot,*row) for slot,row in sorted(refs.items())])


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--emit', action='store_true')
    parser.add_argument('--peer', action='store_true', help='compare the independent SentinelLoads packet census')
    args = parser.parse_args()
    main(args.emit,args.peer)
