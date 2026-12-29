import sys,json,gzip,hashlib
from pathlib import Path
R=Path('C:/Users/z/fun/Storm-Hawks-Skyrace'); sys.path.insert(0,str(R/'tools'))
from ghidra_listing import Listing
D=R/'runs/sho-init-913311e/export/indexed'
L=Listing(D); image=(R/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
out=[]
with L.file.open('rb') as f:
    for b,row in sorted(L.bands.items()):
        f.seek(int(row['file_offset'])); z=f.read(int(row['compressed_bytes']))
        assert hashlib.sha256(z).hexdigest()==L.index['bands'][row['band_va']]
        off=int(row['widths_offset'])
        for line in gzip.decompress(z).splitlines():
            n=line.count(b'["space",')
            if b'"CVT' in line:
                r=json.loads(line); va=r[0]
                out.append([r,image[va-0x400000:va-0x400000+r[1]].hex(),L.widths[off:off+n].hex()])
            off+=n
        assert off==int(row['widths_offset'])+int(row['widths_bytes'])
Path(__file__).with_name('rows.json').write_text(json.dumps(out))
print(len(out))
