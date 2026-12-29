"""Static W29 limits eligibility. No producer imports, DLL loads or IR execution.

Run from the checkout with python -I -B. A combined approved manifest selects
only an exact subset of this family's tuples; it cannot enlarge the census.
"""
import argparse
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct


W25 = Path('runs/sho-allocation-sites-913311e')
W22 = Path('runs/sho-script-owners-913311e/export')
INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
STRUCTURE = 'e53ea72151254093200abe04e417985467dbe6d78e4227a8469d7664b2ebde6a'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BASE = 0x400000
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
# IAT index, hint/name RVA, hint, symbol and expected absolute operand census.
PROVIDERS = (
    (18, 0x60a606, 0x963, 'max', (0x598b77, 0x598b81, 0x59ebba, 0x898cb1, 0x898cba)),
    (35, 0x60c256, 0x7af, 'epsilon', (0x82058a, 0x824b75)),
)
# Owner, literal range [first, limit), W25 rows SHA, W22 memory-space widths.
RANGES = (
    (0x598680, 0x598b43, 0x598b99, 'dee11964a92a7e8fedc1369c7da487ac970b88512b2ac0c9286c1156d7cb80b5', '0404040404040404040408040804040404'),
    (0x59eba0, 0x59eba0, 0x59ebd5, '1386156a0aa3120ae34d72f9ed804f2baf14a9e887d7c37eb5a98c7bc502dffd', '08080808080808040404'),
    (0x81fe60, 0x82057a, 0x82059c, '71913e8ea29065984b430bf1b131f275f16597e04baee7fa5f9c3477bb19ad48', '0404040804'),
    (0x824900, 0x824b5a, 0x824b87, 'b930887f780a8749aa88cc14c3aecc492633ded016684fdc08242f4485e4d40f', '040404040804'),
    (0x898cb0, 0x898cb0, 0x898cd1, '2f7f842ee614ccb1f9d378e3be4ba6402095a4acce7a05486551dcbef8dc9ab1', '08080408040808'),
)
# Exact resume through ST0 consumption and competing volatile writes.
TAIL = {
    0x598b77: 'd95c2424',
    0x598b81: '8b442424d9e08b4c242cd95c24308b542430',
    0x59ebba: 'd95c24088b76388b0e33d233ff3bce0f84c4000000',
    0x82058a: 'd9442418d9c9dff1ddd87702',
    0x824b75: 'd9442430d9c9dff1ddd87735',
    0x898cb1: 'd91c24',
    0x898cba: 'd90424d91da0b5a600d91da4b5a60059c3',
}


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    need(sha(raw) == expected, f'SHA mismatch: {path}')
    return raw


def providers(image):
    # .text, .rdata and on-disk .data in this image have file offset == RVA.
    pe = struct.unpack_from('<I', image, 60)[0]
    opt = pe + 24
    need(image[:2] == b'MZ' and image[pe:pe+8] == b'PE\0\0L\x01\x05\0' and
         image[opt:opt+2] == b'\x0b\x01' and struct.unpack_from('<I', image, opt+28)[0] == BASE and
         struct.unpack_from('<II', image, opt+104) == (0x606d08, 0x140), 'PE32 import directory')
    for n, (rva, size) in enumerate(((0x1000, 0x4a3000), (0x4a4000, 0x169000), (0x60d000, 0x47000))):
        need(struct.unpack_from('<III', image, opt+224+40*n+12) == (rva, size, rva), 'section mapping')
    ilt, _, _, name, iat = struct.unpack_from('<5I', image, 0x606d30)
    need((ilt, name, iat) == (0x607084, 0x60ab80, 0x4a423c) and image.startswith(b'MSVCP80.dll\0', name), 'DLL')
    found = {}
    for index, rva, hint, stem, expected in PROVIDERS:
        slot = BASE + iat + index * 4
        symbol = f'?{stem}@?$numeric_limits@M@std@@SAMXZ'.encode('ascii')
        need(all(struct.unpack_from('<I', image, start + index*4)[0] == rva for start in (ilt, iat)) and
             image.startswith(struct.pack('<H', hint) + symbol + b'\0', rva), 'provider name or thunk')
        ref = struct.pack('<I', slot)
        pos = image.find(ref)
        seen = []
        while pos != -1:
            pc = BASE + pos - 2
            need(0x401000 <= pc < 0x8a37f7 - 5 and image[pos-2:pos] == b'\xff\x15', 'non-FF15 reference')
            seen.append(pc)
            pos = image.find(ref, pos+1)
        need(tuple(seen) == expected, 'reference census')
        for pc in seen:
            need(image.startswith(bytes.fromhex(TAIL[pc]), pc+6-BASE), f'return consumer {pc:#x}')
            found[pc] = slot, 'limits_' + stem
    for _, first, limit, *_ in RANGES:
        for addr in range(first, limit):
            literal = struct.pack('<I', addr)
            pos = image.find(literal)
            if addr == 0x898cb0:
                need(pos == 0x4a6288 and image.find(literal, pos+1) < 0, 'constructor pointer')
            else:
                need(pos < 0, f'absolute interior reference {addr:#x}')
    return found


def owners(raw, policy):
    denied = {int(r['primary_va'], 16) for r in csv.DictReader(policy.decode('ascii').splitlines(), delimiter='\t')
              if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
    wanted = {owner for owner, *_ in RANGES}
    mapped = {}
    for row in csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t'):
        owner = int(row['entry_va'], 16)
        if owner not in wanted:
            continue
        need(row['thunk'] == '0' and owner not in denied, 'owner excluded')
        spans = [tuple(int(x, 16) for x in pair.split('-')) for pair in row['inclusive_ranges'].split(';')]
        for key, first, limit, *_ in RANGES:
            if key == owner:
                need(any(a <= first < limit <= b+1 for a, b in spans) and
                     denied.isdisjoint(range(first, limit)), 'owner/boundary')
                mapped.update(dict.fromkeys(range(first, limit), owner))
    need(set(mapped.values()) == wanted, 'missing owner')
    return mapped


def ledger(path, digest, mapped):
    # A successor may alter unrelated services/arithmetic, not boundaries, edges,
    # ownership, guarded stops, or ANY kind/reason in the reviewed windows.
    structure, full = hashlib.sha256(), hashlib.sha256()
    watch = {hex(v).encode(): v for v in mapped}
    rows, arrivals = {}, []
    with path.open('rb') as src:
        for line in src:
            full.update(line)
            a, b, c, d, e, kind, target, reason = line.split(b'\t')
            structure.update(line if reason.startswith(b'offline:') else b'\t'.join((a,b,c,d,e,target))+b'\n')
            if b'numeric_limits@M@std' in reason:
                need(watch.get(a) in TAIL, 'unreviewed limits stop')
            if a in watch:
                pc = watch[a]
                need(pc not in rows and int(d,16) == mapped[pc], 'duplicate or changed caller')
                rows[pc] = line
            if target in watch:
                arrivals.append((int(a,16), watch[target]))
    need(full.hexdigest() == digest, 'sites SHA')
    need(structure.hexdigest() == STRUCTURE, 'instruction boundaries, controls or policy')
    need(arrivals == [(0x688d36,0x59eba0), (0x824ab0,0x824b63)], 'unexpected arrival')
    for _, first, limit, expected, _ in RANGES:
        need(sha(b''.join(v for k,v in rows.items() if first <= k < limit)) == expected, f'caller roles {first:#x}')
    return rows


def graph(folder, rows, calls):
    listing = folder / 'sho.text.jsonl.gz'
    offsets = pinned(listing.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    sidecar = pinned(listing.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    bands = {int(r['band_va'],16): r for r in csv.DictReader(offsets.decode('ascii').splitlines(), delimiter='\t')}
    matched = set()
    with listing.open('rb') as src:
        need(hashlib.file_digest(src, 'sha256').hexdigest() == 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a', 'listing pin')
        for band in sorted({first & ~65535 for _, first, *_ in RANGES}):
            meta = bands[band]
            src.seek(int(meta['file_offset']))
            data = gzip.decompress(src.read(int(meta['compressed_bytes'])))
            for _, first, limit, _, widths in RANGES:
                if first & ~65535 != band:
                    continue
                pos = data.index(f'\n[{first},'.encode()) + 1
                cursor = int(meta['widths_offset']) + data.count(b'["space",', 0, pos)
                start, current = cursor, first
                while current < limit:
                    end = data.index(b'\n', pos) + 1
                    pc, size, label, ops = json.loads(data[pos:end])
                    count = data.count(b'["space",', pos, end)
                    need(pc == current and pc in rows, 'typed boundary')
                    fields = rows[pc].split(b'\t')
                    need((int(fields[1]), int(fields[2]), fields[4]) == (size, len(ops), label.encode()), 'typed row')
                    if pc in calls:
                        slot = calls[pc][0]
                        expected = (f'[{pc},6,"CALL",[["COPY",["unique",388864,4],[["ram",{slot},4]]],'
                                    '["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],'
                                    f'["STORE",null,[["space","ram",0],["register",16,4],["const",{pc+6},4]]],'
                                    '["CALLIND",null,[["unique",388864,4]]]]]\n')
                        need(data[pos:end] == expected.encode() and sidecar[cursor:cursor+count] == b'\x08', 'typed FF15')
                        matched.add(pc)
                    pos, current, cursor = end, pc+size, cursor+count
                need(current == limit and sidecar[start:cursor].hex() == widths, 'selector extent')
    need(matched == calls.keys(), 'missing typed caller')


def census(root, baseline=None, baseline_sha=None):
    run, export = root / W25, root / W22
    index = json.loads(pinned(run / 'INDEX.json', INDEX))
    need(index['input_sha256'] == CLIENT and index['integrity']['generated/sites.tsv'] == SITES, 'sealed inputs')
    image = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', CLIENT)
    calls = providers(image)
    policy = (root / 'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n', b'\n')
    need(sha(policy) == '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc', 'policy pin')
    mapped = owners(pinned(export / 'functions.tsv', '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'), policy)
    need((baseline is None) == (baseline_sha is None), 'supply both --baseline and --baseline-sha')
    sealed = run / 'generated'
    if baseline is None:
        baseline, baseline_sha = sealed, SITES
    if baseline.resolve() == sealed.resolve():
        need(baseline_sha == SITES, 'wrong W25 sites pin')
        effects = pinned(sealed / 'services.tsv', index['integrity']['generated/services.tsv'])
    else:
        effects = (baseline / 'services.tsv').read_bytes()
    need(effects.startswith(b'va\tservice\timport\n'), 'service ledger schema')
    for row in csv.DictReader(effects.decode('ascii').splitlines(), delimiter='\t'):
        need(int(row['va'], 16) not in mapped and not row['service'].startswith('limits_') and
             'numeric_limits@M@std' not in row['import'], 'stale baseline effect')
    rows = ledger(baseline / 'sites.tsv', baseline_sha, mapped)
    graph(export / 'indexed', rows, calls)
    return {pc: f'{pc:#x}\t{mapped[pc]:#x}\t{pc+6:#x}\t\t{slot:#x}\t{service}\n'.encode()
            for pc,(slot,service) in sorted(calls.items())}


def select(candidates, manifest):
    need(manifest.startswith(HEADER) and manifest.endswith(b'\n'), 'approval schema')
    selected, previous = {}, 0
    for row in manifest[len(HEADER):].splitlines(keepends=True):
        addr, owner, resume, target, slot, service = row.removesuffix(b'\n').split(b'\t')
        need(all(re.fullmatch(rb'0x[1-9a-f][0-9a-f]{0,7}', field) for field in (addr,owner,resume,slot)), 'canonical hex')
        pc = int(addr,16)
        need(pc > previous, 'order or duplicate')
        previous = pc
        if pc in candidates or service.startswith(b'limits_') or slot in (b'0x8a4284', b'0x8a42c8'):
            need(candidates.get(pc) == row, 'unqualified limits tuple')
            selected[pc] = row
        else:
            end = int(resume, 16)
            need((service, target, slot, end-pc) in ((b'floor_value', b'0x69521e', b'0x8a45f8', 5),
                                                      (b'ceil_value', b'', b'0x8a45ac', 6)), 'unrelated schema')
            need(all(end <= first or pc >= limit for _, first, limit, *_ in RANGES)
                 and owner != b'0x898cb0', 'foreign approval inside limits witness')
    return selected


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root', type=Path, default=Path.cwd())
    cli.add_argument('--baseline', type=Path)
    cli.add_argument('--baseline-sha')
    cli.add_argument('--approved', type=Path)
    cli.add_argument('--approved-sha')
    cli.add_argument('--proposed', type=Path, help='write full independent limits census')
    args = cli.parse_args()
    need((args.approved is None) == (args.approved_sha is None), 'supply both --approved and --approved-sha')
    all_rows = census(args.root, args.baseline, args.baseline_sha)
    selected = all_rows if args.approved is None else select(all_rows, pinned(args.approved, args.approved_sha))
    raw = HEADER + b''.join(all_rows.values())
    if args.proposed:
        args.proposed.write_bytes(raw)
    print(json.dumps(dict(census_sha256=sha(raw), baseline_sha256=args.baseline_sha or SITES,
                          approved_sha256=args.approved_sha, selected=list(map(hex, selected)),
                          selected_sha256=sha(HEADER + b''.join(selected.values())), arrival_granted=False)))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError, struct.error) as exc:
        raise SystemExit(f'limits refused: {exc}') from exc
