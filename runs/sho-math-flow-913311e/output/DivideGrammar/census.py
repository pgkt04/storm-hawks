"""Static divide census. No client instruction, operand value or emitted body is executed.

Usage: python -I -B census.py REPO > census.json
Requires the staged fp_arithmetic.py beside this file, plus the repository's structural matcher helpers.
"""
import csv
import gzip
import hashlib
import json
import sys
from collections import Counter
from pathlib import Path


def must(condition, reason):
    if not condition:
        raise ValueError(reason)


def sha(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def census(repo):
    # Only our structural decoder and its repository-owned shape/format helpers are imported.
    sys.path[:0] = [str(Path(__file__).resolve().parent), str(repo / 'tools/lift/whole'),
                    str(repo / 'tools/lift/integer')]
    import fp_arithmetic as fp

    export = repo / 'runs/sho-shutdown-913311e/export'
    listing = export / 'indexed/sho.text.jsonl.gz'
    widths = listing.with_suffix('.gz.widths')
    functions = export / 'functions.tsv'
    sites = repo / 'runs/sho-lifetime-913311e/generated/sites.tsv'
    image = repo / 'Storm Hawks Sky Race/dev/game/sho.exe'
    expected = {listing: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
                widths: 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
                functions: '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
                sites: '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806',
                image: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'}
    for path, digest in expected.items():
        must(sha(path) == digest, f'bad evidence: {path.name}')
    side, pe = widths.read_bytes(), image.read_bytes()
    names = {'FDIV', 'FDIVR', 'FDIVP', 'FDIVRP'}
    name_fields = tuple(json.dumps(m).encode('ascii') + b',' for m in names)
    by_va, owners = {}, set()
    with sites.open('rb') as f:
        for line in f:
            if b'\tFDIV' not in line:
                continue
            pc, size, ops, owner, name, kind, target, reason = line.rstrip(b'\r\n').decode('ascii').split('\t')
            if name not in names:
                continue
            va = int(pc, 16)
            must(va not in by_va and not target and (kind, reason) == ('stop', 'instruction:' + name), pc)
            by_va[va] = (int(size), name, int(ops), owner)
            if owner:
                owners.add(int(owner, 16))
    ranges = {}
    with functions.open(encoding='utf-8', newline='') as f:
        for row in csv.DictReader(f, delimiter='\t'):
            entry = int(row['entry_va'], 16)
            if entry in owners:
                must(entry not in ranges, row['entry_va'])
                ranges[entry] = [tuple(int(x, 16) for x in interval.split('-'))
                                 for interval in row['inclusive_ranges'].split(';')]
    must(ranges.keys() == owners, 'missing function owner')
    cursor = rows_read = 0
    seen, records = set(), []
    families, directions, addresses, memory = Counter(), Counter(), Counter(), Counter()
    base = 0x400000  # pinned .text raw and virtual offsets both 0x1000
    with gzip.open(listing, 'rb') as f:
        for line in f:
            rows_read += 1
            count = line.count(b'["space",')
            start, cursor = cursor, cursor + count
            va_end = line.index(b',')
            size_end = line.index(b',', va_end + 1)
            va, size = int(line[1:va_end]), int(line[va_end + 1:size_end])
            off = va - base
            opcode = pe[off]
            # Independently select all unprefixed documented real divide byte families,
            # not just the approved ModR/M inventory and not just records named FDIV*.
            modrm = pe[off + 1] if size >= 2 else 0
            from_bytes = (size >= 2 and opcode in (0xd8, 0xdc, 0xde) and modrm & 0x38 in (0x30, 0x38)
                          and (opcode != 0xde or modrm >= 0xc0))
            from_name = line.startswith(name_fields, size_end + 1)
            if not from_bytes and not from_name:
                continue
            must(from_bytes and from_name and va not in seen and va in by_va, hex(va))
            seen.add(va)
            row = json.loads(line)
            name, ops = row[2:]
            raw = pe[off:off + size]
            plan = fp.decode(row, raw, side[start:cursor])  # typed identity check only
            oldsize, oldname, oldops, owner = by_va[va]
            must((size, name, len(ops)) == (oldsize, oldname, oldops), hex(va))
            if owner:
                spans = ranges[int(owner, 16)]
                must(sum(lo <= va and va + size - 1 <= hi for lo, hi in spans) == 1, hex(va))
            mode = 'reg' if not plan.width else 'm' + str(8 * plan.width)
            if plan.width:
                s = plan.src
                source = {'base_offset': s.base, 'index_offset': s.index, 'scale': s.scale, 'disp_u32': s.disp}
                memory['inline' if s.absolute else 'LOAD'] += 1
                addresses[raw[:3 if modrm & 7 == 4 else 2].hex()] += 1
            else:
                source = 'ST' + str(plan.src)
                addresses[raw.hex()] += 1
            families[f'{name} {opcode:02x} {mode}'] += 1
            directions[f'{name} {"src/dst" if plan.reverse else "dst/src"}'] += 1
            records.append({'va': hex(va), 'owner': owner, 'bytes': raw.hex(), 'name': name,
                            'selector_offset': start, 'selectors': side[start:cursor].hex(),
                            'dst_before': 'ST' + str(plan.dst), 'src_before': source, 'src_bytes': plan.width,
                            'reverse': plan.reverse, 'pop': plan.pop, 'ops': [op[0] for op in ops],
                            'fip': plan.fip_op, 'calc': plan.calc_op, 'cvt': plan.convert_op, 'mem': plan.memory_op})
    must(rows_read == 1422697 and cursor == len(side) and seen == by_va.keys(), 'incomplete static join')
    return {'sha256': {str(p.relative_to(repo).as_posix()): h for p, h in expected.items()},
            'listing_rows': rows_read, 'selector_bytes': cursor, 'matched': len(records),
            'owners': len(owners), 'unowned': sum(not r['owner'] for r in records),
            'byte_ir_families': dict(sorted(families.items())), 'directions': dict(sorted(directions.items())),
            'memory': memory, 'byte_heads': dict(sorted(addresses.items())), 'records': records}


if __name__ == '__main__':
    print(json.dumps(census(Path(sys.argv[1]).resolve()), indent=2))
