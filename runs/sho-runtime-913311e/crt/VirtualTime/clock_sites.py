"""Static census of clock/id import uses. Reads p-code text only; executes nothing from it.
usage: python -I -B clock_sites.py CHECKOUT [--dump HEX_ENTRY ...]"""
import bisect, csv, gzip, json, sys
from pathlib import Path

root = Path(sys.argv[1])
export = root / 'runs/sho-init-913311e/export'
SLOTS = {int(r['slot'], 16): r['name']
         for r in csv.DictReader((root / 'tools/lift/whole/services.tsv').open(), delimiter='\t')
         if r['service'] in {'system_filetime', 'process_id', 'thread_id', 'tick_count',
                             'performance_counter', 'performance_frequency'}}
REG = {0: 'eax', 4: 'ecx', 8: 'edx', 12: 'ebx', 16: 'esp', 20: 'ebp', 24: 'esi', 28: 'edi'}
dumps = {int(x, 16) for x in sys.argv[3:]} if '--dump' in sys.argv else set()

with (export / 'functions.tsv').open() as f:
    owners = [(int(a, 16), int(b, 16), int(r['entry_va'], 16))
              for r in csv.DictReader(f, delimiter='\t')
              for a, b in (x.split('-') for x in r['inclusive_ranges'].split(';') if x)]
owners.sort()
starts = [o[0] for o in owners]

def owner(va):
    i = bisect.bisect_right(starts, va) - 1
    return owners[i][2] if i >= 0 and va <= owners[i][1] else None

def show(v):
    if v is None: return '-'
    k, x, *w = v
    if k == 'const': return hex(x)
    if k == 'register': return f"{REG.get(x, 'r%d' % x)}{'' if w == [4] else ':%d' % w[0]}"
    if k == 'ram': return f'[{x:#x}]:{w[0]}'
    if k == 'unique': return f'u{x:x}'
    return str(x)

with gzip.open(export / 'indexed/sho.text.jsonl.gz', 'rt') as f:
    for line in f:
        if not line.strip(): continue
        va, size, name, ops = json.loads(line)
        hits = sorted({SLOTS[v[1]] for op in ops for v in op[2] or [] if v[0] == 'ram' and v[1] in SLOTS})
        own = owner(va)
        if hits and not dumps: print(f'{va:#x}\t{name}\t{own and hex(own)}\t{",".join(hits)}')
        if own in dumps:
            keep = [o for o in ops if o[0] not in ('POPCOUNT', 'INT_SBORROW', 'INT_CARRY', 'INT_SCARRY')
                    and not (o[1] and o[1][0] == 'register' and o[1][1] in (514, 518, 519, 523))]
            print(f'{va:#x} {name:8}', '; '.join(f"{show(o[1])}={o[0]}({','.join(map(show, o[2]))})" for o in keep)[:260])
