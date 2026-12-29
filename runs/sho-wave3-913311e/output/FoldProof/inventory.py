"""Duplicate LOAD inventory over selected W2 indexed bands. Usage: inventory.py INDEXED_DIR OUT_DIR"""
import collections
import csv
import gzip
import hashlib
import importlib.util
import json
import sys
from pathlib import Path

here = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('dup_load', here / 'dup_load.py')
dup = importlib.util.module_from_spec(spec)
spec.loader.exec_module(dup)

STRIDE, PHASES = 6, {'primary': 0, 'holdout': 3}


def symbolic(ops):
    """Independent validator: byte-level symbolic end state plus memory history; no values are computed."""
    regs, memory = {}, ('m0',)

    def read(v):
        s, off, w = v
        if s == 'const': return ('const', off, w)
        if s == 'ram': return ('load', memory, ('const', off, 4), w)
        parts = tuple(regs.get((s, off + k), ((s, off + k), 0)) for k in range(w))
        t = parts[0][0]
        if all(p == (t, k) for k, p in enumerate(parts)) and t[0] == 'term' and t[1] == w: return t
        return ('bytes', parts)

    for code, out, ins in ops:
        if code == 'STORE':
            memory = ('store', memory, read(ins[1]), read(ins[2]))
            continue
        if code == 'LOAD': value = ('load', memory, read(ins[1]), out[2])
        elif code == 'COPY': value = read(ins[0])
        else: value = (code, out[2], tuple(read(v) for v in ins))
        if out[0] == 'ram':
            memory = ('store', memory, ('const', out[1], 4), value)
            continue
        if value[0] != 'term': value = ('term', out[2], value)
        for k in range(out[2]): regs[(out[0], out[1] + k)] = (value, k)
    return regs, memory


def main(src, dest):
    src, dest = Path(src), Path(dest)
    index = list(csv.DictReader((src / 'sho.text.jsonl.gz.tsv').open(encoding='utf-8'), delimiter='\t'))
    pins = json.loads((src / 'index.json').read_text(encoding='utf-8'))['bands']
    listing = src / 'sho.text.jsonl.gz'
    table, summary = [], {}
    for sample, phase in PHASES.items():
        stats = collections.defaultdict(collections.Counter)
        shapes, witness = collections.Counter(), {}
        bands = index[phase::STRIDE]
        hash_ok = rows = 0
        with listing.open('rb') as f:
            for band in bands:
                f.seek(int(band['file_offset']))
                blob = f.read(int(band['compressed_bytes']))
                text = gzip.decompress(blob)
                hash_ok += pins[band['band_va']] in (hashlib.sha256(blob).hexdigest(), hashlib.sha256(text).hexdigest())
                n = 0
                for line in text.splitlines():
                    va, _, mnemonic, ops = json.loads(line)
                    n += 1
                    s = stats[mnemonic]
                    s['instructions'] += 1
                    s['direct_repeats'] += dup.direct_repeats(ops)
                    loads = [(tuple(o[2][1]), o[1][2]) for o in ops if o[0] == 'LOAD']
                    s['loads'] += len(loads)
                    extra = len(loads) - len(set(loads))
                    if not extra: continue
                    s['repeat_instructions'] += 1
                    s['repeat_loads'] += extra
                    shape = ''.join({'LOAD': 'L', 'STORE': 'S', 'CALLOTHER': 'X', 'CBRANCH': 'B', 'BRANCH': 'B'}.get(o[0], '.') for o in ops)
                    shapes[mnemonic, shape] += 1
                    witness.setdefault((mnemonic, shape), va)
                    why, decisions = dup.decide(mnemonic, ops)
                    if why:
                        s['refused_' + why] += extra
                        continue
                    for d in decisions:
                        if d.action != 'first': s[d.action + ('_' + d.reason if d.reason else '')] += 1
                    new = dup.fold(mnemonic, ops)
                    kept = {d.op_index for d in decisions if d.action == 'keep'}
                    if kept:  # negative control: removing a refused repeat must be visible to the validator
                        over = [o for i, o in enumerate(ops) if i not in kept]
                        s['overfold_missed' if symbolic(ops) == symbolic(over) else 'overfold_detected'] += 1
                    if new != ops:
                        s['folded_instructions'] += 1
                        s['validated' if symbolic(ops) == symbolic(new) else 'VALIDATION_FAILED'] += 1
                if n != int(band['instructions']): raise SystemExit(f'row count mismatch {band["band_va"]}')
                rows += n
        total = sum(stats.values(), collections.Counter())
        summary[sample] = {'bands': [b['band_va'] for b in bands], 'band_pins_matched': hash_ok, 'rows': rows, 'totals': dict(sorted(total.items())),
                           'by_mnemonic': {m: dict(sorted((+c).items())) for m, c in sorted(stats.items())
                                           if c['repeat_loads'] or c['direct_repeats'] or m in dup.SINGLE_READ}}
        table += [(sample, m, s, c, f'{witness[m, s]:08x}') for (m, s), c in shapes.most_common()]
    (dest / 'inventory.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    with (dest / 'shapes.tsv').open('w', encoding='utf-8', newline='') as f:
        csv.writer(f, delimiter='\t', lineterminator='\n').writerows([('sample', 'mnemonic', 'shape', 'count', 'first_va'), *table])
    for sample, s in summary.items():
        print(sample, 'bands', len(s['bands']), 'pins', s['band_pins_matched'], 'rows', s['rows'], s['totals'])
        for m, c in s['by_mnemonic'].items(): print('  ', m, c)


main(*sys.argv[1:])
