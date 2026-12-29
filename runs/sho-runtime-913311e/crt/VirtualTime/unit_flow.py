"""Find static users of the QPC frequency/granularity globals and direct callers of clock helpers."""
import csv, gzip, json, sys
from pathlib import Path
export = Path(sys.argv[1]) / 'runs/sho-init-913311e/export'
GLOBAL = range(0xa6e7e0, 0xa6e800)
TARGET = {0x77fc00, 0x77fc40, 0x7808b0, 0x77d3b0, 0x77d440, 0x77d050, 0x626a30, 0x45de30, 0x695766,
          0x7807b0, 0x8a4098, 0x8a4258, 9062624}
FIELD = {0x2824, 0x2830, 0x2834}
names = {int(r['entry_va'], 16): r['name'] for r in csv.DictReader((export/'functions.tsv').open(), delimiter='\t')}
for n in (0x694fe0, 0x6951b0, 0x707550, 0x7074e0, 0x7aece0): print(f'name {n:#x} {names.get(n)}')
def leaves(v):
    if isinstance(v, list):
        if len(v) >= 2 and v[0] in ('ram', 'const') and isinstance(v[1], int): yield v[0], v[1], (v[2] if len(v) > 2 else 0)
        else:
            for x in v: yield from leaves(x)
with gzip.open(export/'indexed/sho.text.jsonl.gz', 'rt') as f:
    for line in f:
        if not line.strip(): continue
        va, size, name, ops = json.loads(line)
        for kind, x, w in dict.fromkeys(leaves(ops)):
            if x in GLOBAL or x in TARGET or (x in FIELD and 0x770000 <= va < 0x790000):
                print(f'{va:#x}\t{name}\t{kind}\t{x:#x}\t{w}\t{"+".join(o[0] for o in ops if o[0] in ("LOAD","STORE","CALL","CALLIND","INT2FLOAT"))}')
