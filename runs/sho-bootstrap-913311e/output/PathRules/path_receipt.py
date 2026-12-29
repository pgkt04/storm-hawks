"""Static receipt, not a translator permission. Run from the repository root."""
import csv
import gzip
import hashlib
import json
import struct
from pathlib import Path

IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
W6 = Path('runs/sho-init-913311e')
W9 = Path('runs/sho-precision-913311e')
SLOTS = {0x8a4838: 'SHLWAPI.dll!PathCanonicalizeA', 0x8a4100: 'KERNEL32.dll!GetFullPathNameA',
         0x8a4688: 'MSVCR80.dll!getenv'}


def check(ok, why):
    if not ok:
        raise ValueError(why)


def collect():
    im = IMAGE.read_bytes()
    digest = hashlib.sha256(im).hexdigest()
    check(digest == '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd', 'image receipt')
    u16 = lambda o: struct.unpack_from('<H', im, o)[0]
    u32 = lambda o: struct.unpack_from('<I', im, o)[0]
    pe = u32(0x3c)
    opt = pe + 24
    check(im[pe:pe + 4] == b'PE\0\0' and u16(pe + 4) == 0x14c and u16(opt) == 0x10b, 'PE32 i386')
    base = u32(opt + 28)
    sh = opt + u16(pe + 20)
    sections = {im[h:h + 8].rstrip(b'\0'): struct.unpack_from('<IIII', im, h + 8)
                for h in range(sh, sh + u16(pe + 6) * 40, 40)}

    def offset(rva, size):
        for vs, start, rawsize, first in sections.values():
            if start <= rva and rva + size <= start + min(vs, rawsize):
                return first + rva - start
        raise ValueError('unbacked image range')

    def raw(va, size):
        at = offset(va - base, size)
        return im[at:at + size]

    def ascii_rva(rva):
        pos = offset(rva, 1)
        end = im.index(0, pos, pos + 512)
        offset(rva, end - pos + 1)
        return im[pos:end].decode('ascii')

    imports = {}
    rva = u32(opt + 104)
    while True:
        oft, _, _, name, ft = struct.unpack_from('<IIIII', im, offset(rva, 20))
        if not ft:
            break
        dll = ascii_rva(name)
        delta = 0
        while val := u32(offset((oft or ft) + delta, 4)):
            if not (val & 0x80000000):
                imports[base + ft + delta] = dll + '!' + ascii_rva(val + 2)
            delta += 4
        rva += 20
    check(all(imports.get(k) == v for k, v in SLOTS.items()), 'named imports')

    vs, text_rva, size, text_off = sections[b'.text']
    text = im[text_off:text_off + min(vs, size)]
    hits = {}
    for slot in SLOTS:
        pattern = struct.pack('<I', slot)
        start = 0
        while (pos := text.find(pattern, start)) >= 0:
            check(pos >= 2, 'operand before section')
            va = base + text_rva + pos - 2
            hits[va] = {'slot': hex(slot), 'encoding': raw(va, 6).hex(), 'import': SLOTS[slot]}
            start = pos + 1
    check([p for p, h in hits.items() if h['slot'] == '0x8a4838'] == [0x403739], 'canonical candidates')
    check([p for p, h in hits.items() if h['slot'] == '0x8a4100'] == [0x4037b7, 0x7234fc, 0x79f91c], 'full candidates')
    env = [p for p, h in hits.items() if h['slot'] == '0x8a4688']
    check(len(env) == 11 and sum(raw(p, 2) == b'\xff\x15' for p in env) == 10, 'environment candidates')
    windows = ((0x402250, 0x402269), (0x402791, 0x4027a3), (0x403570, 0x40359d), (0x4035aa, 0x4035d6),
               (0x403610, 0x403634), (0x40365b, 0x4036c3), (0x4036e5, 0x403754),
               (0x40379c, 0x4037ce), (0x40406e, 0x40408d), (0x404190, 0x4041be),
               (0x4041d4, 0x404213), (0x404880, 0x404887), (0x404e43, 0x404e5e))
    rows = {}
    text_ir = W6 / 'export/indexed/sho.text.jsonl.gz'
    with gzip.open(text_ir, 'rt', encoding='ascii') as f:
        for line in f:
            va, n, op, ir = json.loads(line)
            if va >= 0x404e5e:
                break
            if any(lo <= va < hi for lo, hi in windows):
                rows[va] = {'bytes': raw(va, n).hex(), 'op': op, 'ir': ir}
    for pc, slot in [(0x403739, 0x8a4838), (0x4037b7, 0x8a4100), (0x404204, 0x8a4688)]:
        ir = rows[pc]['ir']
        temp = ir[0][1]
        sp = ['register', 16, 4]
        check(ir == [['COPY', temp, [['ram', slot, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                     ['STORE', None, [['space', 'ram', 0], sp, ['const', pc + 6, 4]]],
                     ['CALLIND', None, [temp]]] and temp[0] == 'unique' and temp[2] == 4, 'typed FF15')
    check(rows[0x403733]['ir'][0][2] == [['register', 0, 4]] and
          rows[0x403734]['ir'][0][2] == [['const', 112, 4], ['register', 16, 4]] and
          rows[0x403738]['ir'][0][2] == [['register', 4, 4]], 'source / local LEA / destination')

    tab = {}
    for tag, root in [('W6', W6), ('W9', W9)]:
        target = root / 'generated/sites.tsv'
        parents = []
        with target.open(encoding='utf8', newline='') as f:
            for rr in csv.DictReader(f, delimiter='\t'):
                va = int(rr['va'], 16)
                if rr['target'] == '0x403570' and rr['kind'] == 'call':
                    parents.append((rr['owner'], rr['va']))
                if va in rows:
                    rows[va][tag] = [rr['owner'], rr['kind'], rr['target'] or rr['reason']]
                if va in hits:
                    hits[va][tag] = [rr['owner'], rr['kind'], rr['reason']]
        check(set(parents) == {('0x403f70', '0x404085'), ('0x404e00', '0x404e56')}, 'lexical parents')
        check(tag not in hits[0x79f91c] and hits[0x403739][tag][1:] == ['stop', 'import:' + SLOTS[0x8a4838]], 'site state')
        tab[tag] = {'parents': parents, 'sha256': hashlib.sha256(target.read_bytes()).hexdigest()}
    literals = {hex(va): ascii_rva(va - base) for va in (0x8a6cb4, 0x8a69dc, 0x8a698c)}
    check(literals['0x8a6cb4'] == 'BW_RES_PATH' and literals['0x8a69dc'] == 'BW_CACHE_SIZE', 'separate keys')
    extent = 3 * 4 + struct.unpack('<I', raw(0x403580, 4))[0] + 4 * 4 + 2 * 4
    dst = raw(0x403737, 1)[0] + 4
    check(extent == 0x188 and dst == 0x74 and dst + 260 == extent - 16, 'lexical frame')
    # LEAs relative to the outer caller baseline, after earlier pushes;
    # the direct CALL then places its return word below all three arguments.
    objects = [raw(0x40407b, 1)[0] - 8 + 16, raw(0x404e4b, 1)[0] - 4 + 16]
    check(objects == [0x50, 0x3c], 'outer result objects')
    return {'image_sha256': digest, 'controls': tab, 'census': {hex(v): row for v, row in hits.items()},
            'literals': literals, 'frame': {'extent': extent, 'dst': dst, 'capacity': 260, 'parent_objects': objects},
            'rows': {hex(v): row for v, row in rows.items()}}


if __name__ == '__main__':
    print(json.dumps(collect(), separators=(',', ':')))
