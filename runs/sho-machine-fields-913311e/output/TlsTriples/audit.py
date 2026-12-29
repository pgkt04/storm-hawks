"""Independent read-only W45 TLS census. Compare bytes, sidecars and operand identities only.

python -I -B audit.py --root REPO --proposal proposed.tsv > evidence.tsv
No disassembly, instruction semantics, game imports, or target code execution.
"""
import argparse
from bisect import bisect_right
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
import struct
import sys


BASE = 0x400000
INDEX = 0xa6b0f4
HEADER = 'pc\towner\tindex\tslot\tvector_reg\tindex_reg\tblock_reg\n'
FS_MOV = re.compile(rb'\x64(?:\xa1|\x8b[\x05\x0d\x15\x1d\x25\x2d\x35\x3d])\x2c\x00\x00\x00')
EVIDENCE = 'pc\towner\tstatus\tindex\tslot\tregister_offsets\twindow_va:bytes:selectors:kind\tqualification'
REGS = 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()
RAM = ['space', 'ram', 0]
PINS = {
    'output/TlsShape/operands.tsv': '8210bfd6149b25a54ee90cf6f958171418200c0b07d9ee45e8ebecf69d55ba10',
    'generated/sites.tsv': '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b',
    'generated/switches.tsv': 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390',
    'export/functions.tsv': 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142',
    'export/indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'export/indexed/sho.text.jsonl.gz.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    'export/indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
}
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'


def require(test, msg):
    if not test:
        raise ValueError(msg)


def checked(path, pin):
    raw = path.read_bytes()
    require(sha256(raw).hexdigest() == pin, f'pin mismatch: {path}')
    return raw


def records(raw):
    return csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')


def text(pe):
    p = struct.unpack_from('<I', pe, 0x3c)[0]
    require(pe[p:p+4] == b'PE\0\0' and struct.unpack_from('<H', pe, p+24)[0] == 0x10b and
            struct.unpack_from('<I', pe, p+52)[0] == BASE, 'original PE32 image')
    p0 = p+24+struct.unpack_from('<H', pe, p+20)[0]
    sections = [struct.unpack_from('<8sIIII', pe, p0+i*40) for i in range(struct.unpack_from('<H', pe, p+6)[0])]
    [(name, size, rva, rawsize, offset)] = [s for s in sections if s[0].rstrip(b'\0') == b'.text']
    require(0 < size <= rawsize and offset+size <= len(pe), 'original text extent')
    optional = p+24
    tls_rva,tls_size = struct.unpack_from('<II',pe,optional+96+8*9)
    locations = [src+(tls_rva-start) for _,_,start,length,src in sections
                 if start <= tls_rva and tls_rva+tls_size <= start+length]
    require(tls_size == 24 and len(locations) == 1 and
            struct.unpack_from('<6I',pe,locations[0]) == (0xa75000,0xa75068,INDEX,0x8a68e8,0,0),
            'TLS directory index is not the single original dword')
    iat_rva,iat_size = struct.unpack_from('<II',pe,optional+96+8*12)
    require(iat_size > 0 and struct.unpack_from('<II',pe,optional+96+8*13) == (0,0), 'IAT extent or delay imports')
    return pe[offset:offset+size], BASE+rva, (BASE+iat_rva,BASE+iat_rva+iat_size)


def reg(i):
    return ['register', i, 4]


def const(x):
    return ['const', x, 4]


def disjoint4(*nodes):
    starts = []
    for node in nodes:
        if not (isinstance(node, list) and len(node) == 3 and node[0] == 'unique' and
                type(node[1]) is int and 0 <= node[1] <= 2**32-4 and node[2] == 4):
            return False
        if any(abs(node[1]-n) < 4 for n in starts):
            return False
        starts.append(node[1])
    return True


def classify(row, raw, width):
    """Compare shapes, not values. Return role, register-space operands, dword output ranges."""
    pc, size, form, ops = row
    if size != len(raw):
        return None
    if form == 'MOV' and width == b'\4' and FS_MOV.fullmatch(raw) and len(ops) == 3:
        v = 0 if raw[1] == 0xa1 else (raw[2] >> 3)*4
        a,b = ops[0][1], ops[1][1]
        if disjoint4(a,b) and ops == [['INT_ADD',a,[reg(0x110),const(44)]], ['LOAD',b,[RAM,a]], ['COPY',reg(v),[b]]]:
            return 'vector', (v,), (v,)
    if form == 'MOV' and not width and raw.endswith(INDEX.to_bytes(4, 'little')):
        i = (0 if raw[:-4] == b'\xa1' else (raw[1] >> 3)*4
             if size == 6 and raw[0] == 0x8b and raw[1] & 0xc7 == 5 else None)
        if i is not None and ops == [['COPY', reg(i), [['ram', INDEX, 4]]]]:
            return 'index', (i,), (i,)
    if form == 'MOV' and width == b'\4' and size in (3,4) and raw[0] == 0x8b and len(ops) == 4:
        modrm, sib = raw[1:3]
        v,i,d = (sib & 7)*4, ((sib >> 3) & 7)*4, ((modrm >> 3) & 7)*4
        enc = (size == 3 and modrm & 0xc7 == 4 and v != 20 or
               size == 4 and modrm & 0xc7 == 0x44 and raw[3] == 0)
        a,b,c = ops[0][1], ops[1][1], ops[2][1]
        if (enc and sib >> 6 == 2 and i != 16 and v != i and disjoint4(a,b,c) and
            ops == [['INT_MULT',a,[reg(i),const(4)]],['INT_ADD',b,[reg(v),a]],
                    ['LOAD',c,[RAM,b]],['COPY',reg(d),[c]]]):
            return 'slot', (v,i,d), (d,)
    if form == 'PUSH' and size == 1 and raw[0] in range(0x50,0x58) and width == b'\x08' and len(ops) == 3:
        src = (raw[0]-0x50)*4
        u = ops[0][1]
        if disjoint4(u) and ops == [['COPY',u,[reg(src)]],['INT_SUB',reg(16),[reg(16),const(4)]],
                                    ['STORE',None,[RAM,reg(16),u]]]:
            return 'stack-only', (src,), (16,)
    if form == 'MOV' and size == 2 and raw[0] == 0x8b and raw[1] & 0xc0 == 0xc0 and not width:
        d,s = ((raw[1] >> 3) & 7)*4,(raw[1] & 7)*4
        if ops == [['COPY',reg(d),[reg(s)]]]:
            return 'register-copy', (d,s), (d,)
    if form == 'LEA' and size == 3 and raw[0] == 0x8d and raw[1] & 0xc0 == 0x40 and not width and len(ops) == 2:
        d,s = ((raw[1] >> 3) & 7)*4,(raw[1] & 7)*4
        u = ops[0][1]
        disp = int.from_bytes(raw[2:], 'little', signed=True) & 0xffffffff
        if s != 16 and disjoint4(u) and ops == [['INT_ADD',u,[reg(s),const(disp)]], ['COPY',reg(d),[u]]]:
            return 'lea-no-memory', (d,s), (d,)
    return None


def run(root, proposal):
    w42 = root/'runs/sho-gap-methods-913311e'
    def data(rel):
        return checked(w42/rel, PINS[rel])
    code, base, (iat_lo,iat_hi) = text(checked(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    checkpoints = checked(root/'tools/offline/checkpoints.tsv','9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc')
    denied = {int(r['primary_va'],16) for r in records(checkpoints)
              if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    require((INDEX+4 <= iat_lo or INDEX >= iat_hi) and not any(pc in denied for pc in range(INDEX,INDEX+4)),
            'TLS index overlaps IAT or offline boundary')
    census = list(records(data('output/TlsShape/operands.tsv')))
    fs = {base+m.start() for m in FS_MOV.finditer(code)}
    require(len(census) == len(fs) == 55 and fs == {int(x['vector_load'],16) for x in census}, 'census coverage')
    # Small neighborhoods suffice to cover all nine complete observed candidate windows. A window's
    # contiguous rows, exact sidecars, uniqueness and full same-owner span are checked below.
    near = {k for pc in fs for k in range(pc-40,pc+41)}
    listing = 'export/indexed/sho.text.jsonl.gz'
    packed, selectors = data(listing), data(listing+'.widths')
    bands = {a & ~65535 for a in near}
    shapes, rows = {}, {}
    for band in records(data(listing+'.tsv')):
        if int(band['band_va'],16) not in bands:
            continue
        pos, count, start = (int(band[x]) for x in ('file_offset','compressed_bytes','widths_offset'))
        off = start
        for line in gzip.decompress(packed[pos:pos+count]).splitlines():
            a = int(line[1:line.index(b',')]); end = off+line.count(b'["space",')
            if a in near:
                row = json.loads(line); size=row[1]
                raw, widths = code[a-base:a-base+size],selectors[off:end]
                rows[a] = row,raw,widths
                shapes[a] = classify(row,raw,widths)
            off = end
        require(off-start == int(band['widths_bytes']), 'selector member extent')
    intervals = sorted((int(lo,16),int(hi,16)+1,int(r['entry_va'],16),r['thunk'])
                       for r in records(data('export/functions.tsv'))
                       for lo,hi in (s.split('-') for s in r['inclusive_ranges'].split(';')))
    starts = [lo for lo,_,_,_ in intervals]
    def owner(a):
        i = bisect_right(starts,a)-1
        if i >= 0 and a < intervals[i][1]:
            require(intervals[i][3] == '0', 'thunk in TLS packet')
            return intervals[i][2]
        return 0
    target_str = {hex(k).encode() for k in near}
    incoming, ledger = set(), {}
    # Include direct destinations even in stopped rows. A target at the first row is fine;
    # none is allowed at or between the next byte and the last byte of any proposed window.
    rawsites = data('generated/sites.tsv')
    from io import BytesIO
    for l in BytesIO(rawsites):
        a,z,ops,own,frm,kind,tgt,why = l.rstrip(b'\r\n').split(b'\t')
        if a in target_str:
            ledger[int(a,16)] = int(z),int(own or b'0',16),kind.decode(),why.decode()
        if tgt in target_str:
            incoming.add(int(tgt,16))
    for sw in records(data('generated/switches.tsv')):
        incoming.update(int(t,16) for t in sw['targets'].split(',')+[sw['default']])
    del rawsites
    approved, classified, evidence = [], {}, [EVIDENCE]
    def commit(a, record, status, i=None, s=None, regs=(), pcs=(), why=''):
        obs = []
        for pc in pcs or (a,):
            row,raw,widths = rows[pc]
            tag = shapes[pc][0] if shapes[pc] else '+'.join(o[0] for o in row[3])
            obs.append(':'.join([hex(pc),raw.hex(),widths.hex() or '-',tag]))
        evidence.append('\t'.join([hex(a),hex(record) if record else '-',status,hex(i) if i else '-',
                                  hex(s) if s else '-',','.join(map(hex,regs)) or '-',','.join(obs),why]))
        classified[status] = classified.get(status,0)+1
    for old in census:
        a = int(old['vector_load'],16)
        v = REGS.index(old['destination'])*4
        require(a in shapes and shapes[a] == ('vector',(v,),(v,)) and rows[a][1].hex() == old['encoded'],
                f'original vector shape {a:#x}')
        own = owner(a)
        require(own == (0 if old['w5_owner']=='-' else int(old['w5_owner'],16)), 'ownership changed')
        require(ledger[a][1] == own, 'site owner changed')
        if not own:
            commit(a,0,'held-orphan',why='no W42 instruction owner'); continue
        candidates = []; refused = []
        for s in sorted(pc for pc in rows if a < pc <= a+40 and shapes[pc] and shapes[pc][0]=='slot' and shapes[pc][1][0]==v):
            _,idx,block = shapes[s][1]
            for i in sorted(pc for pc in rows if a-40 <= pc < s and shapes[pc] and shapes[pc][:2]==('index',(idx,))):
                first = min(a,i); end = s+rows[s][0][1]
                pcs = sorted(k for k in rows if first <= k < end)
                if any(owner(k)!=own for k in range(first,end)) or any(x+rows[x][0][1]!=y for x,y in zip(pcs,pcs[1:])):
                    continue
                conflicts = []
                for pc in pcs:
                    require(ledger[pc][:2] == (rows[pc][0][1],own), 'window/site mismatch')
                    if pc in (a,i,s):
                        continue
                    live = ({v} if pc > a else set()) | ({idx} if pc > i else set())
                    op = shapes[pc]
                    if (not op or op[0] not in ('register-copy','lea-no-memory','stack-only') or
                            (op[0] != 'stack-only' and 16 in op[2]) or not live.isdisjoint(op[2]) or ledger[pc][2]!='native'):
                        conflicts.append(hex(pc)+':'+('+'.join(o[0] for o in rows[pc][0][3]) if not op else op[0]))
                packet = (i,s,(v,idx,block),pcs)
                if conflicts:
                    refused.append((packet,','.join(conflicts)))
                else:
                    candidates.append(packet)
        oldidx = old['adjacent_index_load']
        if oldidx != '-':
            [packet] = [p for p in candidates if p[:2] == (int(oldidx,16),int(old['adjacent_slot_load'],16))]
            require(len(packet[3])==3 and packet[2][1:] == tuple(REGS.index(old[k])*4 for k in ('index_reg','block_reg')) and
                    all(ledger[k][2]=='native' for k in packet[3]), 'old triple changed')
            commit(a,own,'prior',*packet,why='unchanged adjacent'); continue
        if not candidates:
            require(len(refused)==1,'owned hold lacks unique typed failed-window witness')
            packet,why=refused[0]; commit(a,own,'held',*packet,why=why); continue
        require(len(candidates)==1, 'ambiguous TLS window')
        i,s,regs,pcs = candidates[0]
        require(len(pcs)>3 and not any(pc in incoming for pc in range(pcs[0]+1,s+rows[s][0][1])),
                'new window admits interior entry')
        require(ledger[a][2:]==('stop','unknown-thread-field') and ledger[i][2]==ledger[s][2]=='native', 'W42 site kind')
        first, last = pcs[0], s+rows[s][0][1]
        note = 'contiguous owner; no interior target'
        if any(shapes[pc][0]=='stack-only' for pc in pcs):
            prefix = sorted(pc for pc in rows if own <= pc < first)
            require(own == first or (prefix and prefix[0] == own and
                    all(x+rows[x][0][1] == y for x,y in zip(prefix,prefix[1:]+[first]))), 'stack prefix gap')
            require(all(shapes[p] and shapes[p][0]=='stack-only' and ledger[p][2]=='native' for p in prefix),
                    'unconfirmed stack prefix')
            require(not any(pc in incoming for pc in range(own+1,last)), 'alternate ingress into stack prefix')
            require(all(owner(pc)==own for pc in range(own,last)), 'stack prefix straddles owners')
            first = own
            if prefix:
                note += '; preceding ordinary entry PUSH '+','.join(hex(pc)+':'+rows[pc][1].hex()+':'+rows[pc][2].hex() for pc in prefix)
        require(not any(pc in denied or iat_lo <= pc < iat_hi for pc in range(first,last)), 'window overlaps offline/IAT')
        approved.append((a,own,i,s,*regs)); commit(a,own,'proposed',i,s,regs,pcs,why=note)
    require(classified == {'prior':40,'proposed':8,'held':1,'held-orphan':6}, f'coverage differs: {classified}')
    derived = (HEADER+''.join('\t'.join(map(hex,row))+'\n' for row in sorted(approved))).encode('ascii')
    require(derived == proposal.read_bytes(),'independent proposal differs')
    sys.stdout.buffer.write(('\n'.join(evidence)+'\n').encode('ascii'))


if __name__ == '__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path, default=Path('.'))
    p.add_argument('--proposal',type=Path, default=Path(__file__).with_name('proposed.tsv'))
    args=p.parse_args()
    run(args.root,args.proposal)
