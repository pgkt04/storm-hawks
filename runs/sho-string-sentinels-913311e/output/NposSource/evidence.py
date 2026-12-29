"""Read pinned literal offsets, source rows and selector widths; never execute a listing."""
import csv
import gzip
import hashlib
import json
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path
import re

# Invoke from the project root. All evidence locators below are repo-relative.
ROOT = Path.cwd()
OUT = Path(__file__).parent
EXPORT = ROOT / 'runs/sho-script-owners-913311e/export'
BASE = 0x400000
F = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
I = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
L = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
W = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
X = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'

def H(raw): return hashlib.sha256(raw).hexdigest()
def read(path, pin):
    b = path.read_bytes()
    if H(b) != pin: raise ValueError(str(path))
    return b

def gather():
    image = read(ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe', I)
    table = read(EXPORT / 'functions.tsv', F)
    path = EXPORT / 'indexed/sho.text.jsonl.gz'
    index = read(path.with_suffix('.gz.tsv'), X)
    listing = read(path, L)
    widths = read(path.with_suffix('.gz.widths'), W)
    spans = []
    for owner in csv.DictReader(table.decode().splitlines(), delimiter='\t'):
        for interval in owner['inclusive_ranges'].split(';'):
            a, b = [int(x, 16) for x in interval.split('-')]
            spans.append((a, b, int(owner['entry_va'], 16)))
    spans.sort(); starts = [s[0] for s in spans]
    def owner(pc):
        i=bisect_right(starts, pc)-1
        return spans[i][2] if i>=0 and pc<=spans[i][1] else 0
    pcs = defaultdict(dict)
    for slot in [0x8a434c, 0x8a4258]:
        for match in re.finditer(re.escape(slot.to_bytes(4,'little')), image):
            p = match.start()
            prefix = image[p-2:p]
            if prefix[-1:] == b'\xa1': n, r = 1, 0
            elif prefix in (b'\x8b\x0d',b'\x8b\x15'): n, r = 2, (4 if prefix[-1]==13 else 8)
            else: continue
            pc = p+BASE-n
            pcs[pc & ~65535][pc] = [owner(pc),slot,r]
    corpus = []
    for band in csv.DictReader(index.decode().splitlines(), delimiter='\t'):
        base = int(band['band_va'],16)
        if base not in pcs: continue
        offset = int(band['file_offset']); packed = listing[offset:offset+int(band['compressed_bytes'])]; data = gzip.decompress(packed)
        for pc,(o,slot,reg) in sorted(pcs[base].items()):
            key=f'[{pc},'.encode(); start=data.index(key); assert start == 0 or data[start-1]==10
            pos = start; cursor = int(band['widths_offset'])+data.count(b'["space",',0,start)
            rows = []
            for i in range(32):
                end=data.index(b'\n',pos)+1
                row=json.loads(data[pos:end]); addr,size,mnem,ops=row
                if owner(addr)!=o or addr>=pc+96: break
                n = data.count(b'["space",',pos,end)
                rows.append([hex(addr),image[addr-BASE:addr-BASE+size].hex(),widths[cursor:cursor+n].hex(),mnem,ops])
                cursor+=n;pos=end
            corpus.append({'pc':pc,'owner':o,'slot':slot,'reg':reg,'band_sha':H(packed),'rows':rows})
    return corpus

if __name__ == '__main__':
    rows = gather()
    print(f'{len(rows)} producer rows; {len({r["owner"] for r in rows if r["owner"]})} distinct known owners')
