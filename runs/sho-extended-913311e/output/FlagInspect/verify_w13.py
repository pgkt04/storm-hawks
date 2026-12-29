"""Literal W13 LAHF check: hashes, image bytes, raw P-Code text and sites.tsv join. Nothing is evaluated."""
import gzip, hashlib, json, sys
from collections import Counter
from pathlib import Path
R = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
W = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(R / 'tools/lift/integer'), str(W / 'output/FlagInspect')]
import lahf_shape as lahf
M = R / 'runs/sho-methods-913311e'
src = M / 'approved/export/indexed/sho.text.jsonl.gz'
image = (R / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
widths = Path(str(src) + '.widths').read_bytes()
digest = lambda b: hashlib.sha256(b).hexdigest()
sites_raw = (M / 'generated/sites.tsv').read_bytes()
hashes = {'image': digest(image), 'listing': digest(src.read_bytes()), 'widths': digest(widths), 'sites': digest(sites_raw),
          'functions': digest((M / 'approved/export/functions.tsv').read_bytes())}
assert hashes['image'].startswith('9ea1b794') and hashes['listing'].startswith('fc24984f')
assert hashes['sites'].startswith('deb05b76') and hashes['functions'].startswith('c09f51c8')
sites = {int(r[0], 16): r for r in (l.split('\t') for l in sites_raw.decode().splitlines()[1:])}
raw_graphs, found, owners, refused, cur = Counter(), [], set(), 0, 0
others = 0
with gzip.open(src, 'rb') as f:
    for line in f:
        n = line.count(b'["space",'); side = widths[cur:cur+n]; cur += n
        va = int(line[1:line.index(b',')])
        is_form = b',"LAHF",' in line or b', "LAHF",' in line
        if not is_form:
            others += image[va - lahf.BASE] == 0x9f
            continue
        row = json.loads(line)
        assert lahf.lower(row, image, side) == ['lahf(s);']
        s = sites[va]
        assert s[1:3] == ['1', '9'] and s[4:6] == ['LAHF', 'stop'] and s[7] == 'instruction:LAHF'
        raw_graphs[digest(json.dumps(row[3]).encode())] += 1
        found.append(va); owners.add(s[3])
assert cur == len(widths)
assert set(found) == {va for va, r in sites.items() if r[4] == 'LAHF'}
print(json.dumps({'hashes': hashes, 'lahf_sites': len(found), 'accepted': len(found), 'distinct_raw_graphs': raw_graphs,
  'raw_operations': 9*len(found), 'owners': len(owners - {''}), 'orphans': sum(sites[v][3]=='' for v in found),
  'other_rows_starting_9f': others, 'va_list_sha256': digest(('\n'.join(map(hex, found))+'\n').encode()),
  'first': hex(found[0]), 'last': hex(found[-1])}, indent=1))
