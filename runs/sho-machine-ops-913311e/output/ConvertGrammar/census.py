"""W14 ledger x W6/W13 listing census through convert_shape. Structural only; evaluates no operation."""
import csv, gzip, hashlib, json, sys
from collections import Counter
from pathlib import Path
O = Path(__file__).resolve().parent
R = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
sys.path[:0] = [str(O), str(R / 'tools'), str(R / 'tools/lift/integer'), str(R / 'tools/lift/whole')]
import convert_shape as convert
from emit import Refuse
from ghidra_listing import Listing

sha = lambda p: hashlib.sha256(Path(p).read_bytes()).hexdigest()
W14 = R / 'runs/sho-crt-edges-913311e/generated/sites.tsv'
W13 = R / 'runs/sho-methods-913311e/approved/export'
assert sha(W14) == '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a'
assert sha(W13 / 'functions.tsv') == 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'
image = (R / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
assert hashlib.sha256(image).hexdigest() == '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
ledger = {}
with W14.open(encoding='utf8', newline='') as f:
    for r in csv.DictReader(f, delimiter='\t'):
        if 'CVT' in r['mnemonic']:
            ledger[int(r['va'], 16)] = r

listing = Listing(W13 / 'indexed')      # verifies tables and sidecar against index.json
rows, near = [], Counter()
with listing.file.open('rb') as f:
    for _, band in sorted(listing.bands.items()):
        f.seek(int(band['file_offset']))
        z = f.read(int(band['compressed_bytes']))
        assert hashlib.sha256(z).hexdigest() == listing.index['bands'][band['band_va']]
        at = int(band['widths_offset'])
        for line in gzip.decompress(z).splitlines():
            n = line.count(b'["space",')
            row = None
            comma = line.index(b',')
            va = int(line[1:comma])
            size = int(line[comma + 1:line.index(b',', comma + 1)])
            head = image[va - 0x400000:va - 0x400000 + size]
            # Select by mnemonic OR encoding, so a mislabelled site cannot hide.
            if b'CVT' in line or head[:3] in (b'\xf3\x0f\x2a', b'\xf3\x0f\x2c'):
                rows.append((json.loads(line), listing.widths[at:at + n]))
            at += n
        assert at == int(band['widths_offset']) + int(band['widths_bytes'])

shapes, refused, bodies, out = Counter(), [], Counter(), []
for row, side in rows:
    va, size, form, _ = row
    site = ledger.pop(va)
    assert (int(site['size']), site['mnemonic'], site['kind'], site['reason']) == (size, form, 'stop', 'instruction:' + form)
    try:
        plan = convert.decode(row, image, side)
        body, = convert.lower(row, image, side)
    except Refuse as error:
        refused.append((f'{va:#x}', form, str(error)))
        continue
    modrm = image[va - 0x400000 + 3]
    kind = 'reg' if modrm >> 6 == 3 else f'm32 mod{modrm >> 6}' + (' sib' if modrm & 7 == 4 else '')
    shapes[form, kind] += 1
    bodies[body] += 1
    out.append(f'{va:#x}\t{site["owner"]}\t{size}\t{form}\t{kind}\t{side.hex()}\t{body}')
assert not ledger, 'ledger sites without a listing row'
(O / 'sites.tsv').write_text('va\towner\tsize\tform\tkind\twidths\tlowering\n' + '\n'.join(out) + '\n', newline='\n')
report = {'admitted': len(out), 'forms': Counter(r.split('\t')[3] for r in out),
          'shapes': {' '.join(k): v for k, v in sorted(shapes.items())}, 'refused': refused,
          'owners': len({r.split('\t')[1] for r in out} - {''}), 'unowned_sites': sum(not r.split('\t')[1] for r in out), 'distinct_bodies': len(bodies),
          'sites_sha256': sha(O / 'sites.tsv')}
(O / 'census.json').write_text(json.dumps(report, indent=1) + '\n', newline='\n')
print(json.dumps(report, indent=1))
