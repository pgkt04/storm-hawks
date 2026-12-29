"""Independent fixed-input spot check of ImportedSlots: static bytes/rows only, no imports resolved."""
from bisect import bisect_right
from collections import Counter
import csv
import gzip
import hashlib
import json
from pathlib import Path
import struct

R = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
D = R / 'runs/sho-init-913311e'
E = D / 'export'
I = E / 'indexed'

def pinned(path, expected):
    data = path.read_bytes()
    assert hashlib.sha256(data).hexdigest() == expected, path
    return data

def rows(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')

image = pinned(R / 'Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
owners = pinned(E / 'functions.tsv', 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3')
grants = pinned(D / 'output/ImportStubs/sites.tsv', '415badd5f107feb9e87897e2436f81b7b35ac714124a42c18d36e740dcf62ef3')
index = pinned(I / 'sho.text.jsonl.gz.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
listing = pinned(I / 'sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')

# PE32: map only the RVA ranges with bytes actually present in section raw data.
def at(fmt, off): return struct.unpack_from('<' + fmt, image, off)
pe, = at('I', 0x3c)
assert image[pe:pe+4] == b'PE\0\0'
opt = pe + 24
assert at('H', opt) == (0x10b,)
base, = at('I', opt + 28)
sections = []
for n in range(at('H', pe + 6)[0]):
    h = opt + at('H', pe + 20)[0] + 40 * n
    rva, size, raw = at('III', h + 12)
    sections.append((rva, size, raw))

def file_at(rva, n=1):
    result, = (raw + rva - start for start, size, raw in sections if start <= rva and rva + n <= start + size)
    return result

def code(va, n):
    off = file_at(va - base, n)
    return image[off:off+n]

def string(rva):
    offset = file_at(rva)
    return image[offset:image.index(0, offset)].decode('ascii')

iat = {}
desc = file_at(at('I', opt + 104)[0])
while True:
    lookup, _, _, dll, slot = at('5I', desc)
    if not dll: break
    assert lookup
    n = 0
    while hint := at('I', file_at(lookup + 4*n, 4))[0]:
        if not hint & 0x80000000:
            iat[base + slot + 4*n] = (string(dll), string(hint + 2))
        n += 1
    desc += 20

intervals = []
for row in rows(owners):
    for interval in row['inclusive_ranges'].split(';'):
        lo, hi = (int(x, 16) for x in interval.split('-'))
        intervals.append((lo, hi, int(row['entry_va'], 16)))
intervals.sort()
starts = [lo for lo, _, _ in intervals]

def owner(va):
    lo, hi, result = intervals[bisect_right(starts, va) - 1]
    assert lo <= va <= hi
    return result

def chain(site):
    raw = code(site, 5)
    assert raw[0] == 0xe8
    thunk = site + 5 + int.from_bytes(raw[1:], 'little', signed=True)
    jump = code(thunk, 6)
    assert jump[:2] == b'\xff\x25'
    return thunk, int.from_bytes(jump[2:], 'little')

sites = set()
counts = Counter()
for r in rows(grants):
    pc, own, resume, thunk, slot = (int(r[key], 16) for key in ('pc', 'owner', 'resume', 'thunk', 'slot'))
    assert pc not in sites and resume == pc + 5 and owner(pc) == owner(pc + 4) == owner(resume) == own
    assert chain(pc) == (thunk, slot) and iat[slot] == (r['module'], r['name'])
    assert code(pc, 5).hex() == r['call_bytes'] and code(thunk, 6).hex() == r['thunk_bytes']
    sites.add(pc)
    counts[r['service']] += 1

# The additional W6-owned instruction is present as a CALL in its indexed band, not a raw-byte coincidence.
pc = 0x6f08ad
band, = (row for row in rows(index) if int(row['band_va'], 16) == pc & ~0xffff)
off, length = (int(band[k]) for k in ('file_offset', 'compressed_bytes'))
buf = gzip.decompress(listing[off:off+length])
line, = (line for line in buf.splitlines() if line.startswith(b'[' + str(pc).encode() + b','))
va, n, form, ops = json.loads(line)
thunk, slot = chain(pc)
assert (va, n, form, ops[-1][0], ops[-1][2]) == (pc, 5, 'CALL', 'CALL', [['ram', thunk, 4]])
assert pc not in sites and owner(pc) == owner(pc + 5) == 0x6f0860
assert iat[slot] == ('MSVCR80.dll', 'memcpy')
print('Pinned grants:', len(sites), dict(counts))
print(f'Additional W6-owned row (NOT a grant): {pc:08x} {code(pc, 5).hex()} owner={owner(pc):08x} thunk={thunk:08x} slot={slot:08x} import={iat[slot]}')
