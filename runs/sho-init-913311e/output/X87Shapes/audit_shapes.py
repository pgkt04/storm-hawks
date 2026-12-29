"""Print decisions for just the 68 FpSurface sites + 3 nominated W5 operand witnesses."""
import csv
from collections import Counter
import gzip
import hashlib
import io
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from x87_shapes import Rejected, validate

INDEX = '87ada2d5afdd7a49ee16db03969c08181fc8996d96db2f3b7edae0c3202a9265'
SURFACE = '8a2bebe6b72b9780256e6da76ca1461531a1a858c34e5aa9e13e0c45c86ce4c3'
EXTRA = {0x4232f8: 'fld_m64', 0x4217b3: 'fstp_m32', 0x4256ef: 'fstp_m32'}


def sha(b):
    return hashlib.sha256(b).hexdigest()


def pinned(path, checksum):
    data = path.read_bytes()
    if sha(data) != checksum:
        raise ValueError('changed metadata: ' + str(path))
    return data


def main(repo, surface):
    base = repo / 'runs/sho-bringup-913311e/export/indexed'
    listing = base / 'sho.text.jsonl.gz'
    idx = json.loads(pinned(base / 'index.json', INDEX))
    table = listing.name + '.tsv'
    text = pinned(base / table, idx['artifacts'][table]).decode('ascii')
    bands = {int(r['band_va'], 16): r for r in csv.DictReader(io.StringIO(text), delimiter='\t')}
    widths_name = listing.name + '.widths'
    widths = pinned(base / widths_name, idx['artifacts'][widths_name])
    sites = pinned(surface, SURFACE).decode('ascii')
    previous = {int(r['va'], 16): r for r in csv.DictReader(io.StringIO(sites), delimiter='\t')}
    targets = set(previous) | EXTRA.keys()
    seen = set()
    counts = Counter()
    writer = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
    writer.writerow(('scope', 'va', 'mnemonic', 'bytes_hex', 'normalized_raw_sha256', 'fp_surface',
                     'structural', 'fip_op', 'convert_op', 'memory_op', 'runtime_implemented', 'reason'))
    with listing.open('rb') as src, (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').open('rb') as image:
        for band in sorted({va & ~0xffff for va in targets}):
            row = bands[band]
            src.seek(int(row['file_offset']))
            data = src.read(int(row['compressed_bytes']))
            if sha(data) != idx['bands'][row['band_va']]:
                raise ValueError('band mismatch')
            left = {va for va in targets if va & ~0xffff == band}
            start = int(row['widths_offset'])
            for line in gzip.decompress(data).splitlines():
                va = int(line[1:line.index(b',')])
                n = line.count(b'["space",')
                side = widths[start:start+n]
                start += n
                if va not in left:
                    continue
                rec = json.loads(line)
                _, size, name, ops = rec
                image.seek(va - 0x400000)   # pinned .text VA/file-offset relation, not a loader
                encoding = image.read(size)
                scope = 'surface' if va in previous else 'extra'
                opts = {'ram_id': idx['ram_id']}
                def evaluate(width_options):
                    try:
                        return validate(rec, encoding, **opts, **width_options), '-'
                    except Rejected as exc:
                        return None, str(exc)
                plan, why = evaluate({'selector_widths': side})
                # Compare both reader dialects and the prior surface's independent record hash.
                wp = iter(side)
                for _, _, inputs in ops:
                    if inputs and inputs[0] == ['space', 'ram', 0]:
                        inputs[0] = ['const', idx['ram_id'], next(wp)]
                if next(wp, None) is not None or (plan, why) != evaluate({}):
                    raise ValueError(f'raw/normalized disagreement at {va:#x}')
                rawsha = sha(json.dumps(rec, separators=(',', ':')).encode('ascii'))
                if va in previous and rawsha != previous[va]['raw_sha256']:
                    raise ValueError(f'W5/FpSurface record mismatch at {va:#x}')
                form = plan.form if plan else 'rejected'
                if va in EXTRA and EXTRA[va] != form:
                    raise ValueError(f'additional witness mismatch at {va:#x}: {why}')
                counts[scope, form] += 1
                writer.writerow((scope, f'{va:08x}', name, encoding.hex(), rawsha,
                                 previous.get(va, {}).get('decision', '-'), form,
                                 plan.fip_op if plan else '-', plan.convert_op if plan else '-',
                                 plan.memory_op if plan and plan.memory_op is not None else '-', 'no', why))
                left.remove(va)
                seen.add(va)
                if not left:
                    break
    if seen != targets:
        raise ValueError('missing selected records')
    for (scope, form), n in sorted(counts.items()):
        print(scope, form, n, file=sys.stderr)


if __name__ == '__main__':
    main(*map(Path, sys.argv[1:]))
