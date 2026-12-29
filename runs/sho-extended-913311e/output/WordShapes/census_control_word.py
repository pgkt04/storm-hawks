"""Static W13 receipt: match inert PE bytes, indexed IR, widths and per-owner stop sites.

Run with Python -I -B from the repository root. No translator imports or guest execution.
"""
import csv
import gzip
import hashlib
import json
import struct
from collections import Counter
from pathlib import Path


ROOT = Path('runs/sho-methods-913311e')
EXPORT = ROOT / 'approved/export'
LISTING = EXPORT / 'indexed/sho.text.jsonl.gz'
SITES = ROOT / 'generated/sites.tsv'
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        Path(str(LISTING) + '.widths'): 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
        SITES: 'deb05b76eb2bc12d22c1de560556a2e4f3b75cbbdc8b502c44e772bfca86f44e',
        EXPORT / 'functions.tsv': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
        PE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'}
FORMS = {'FLDCW', 'FNSTCW'}
# Independent literal skeletons for the three observed byte families. All use ESP, no index.
FAMILIES = {bytes.fromhex('d9 6c 24'): ('FLDCW', 4), bytes.fromhex('d9 ac 24'): ('FLDCW', 7),
            bytes.fromhex('d9 7c 24'): ('FNSTCW', 4)}


def check(ok, why):
    if not ok:
        raise ValueError(why)


def tsv(path):
    with path.open(encoding='utf-8', newline='') as src:
        yield from csv.DictReader(src, delimiter='\t')


def text_map(pe):
    peoff, = struct.unpack_from('<I', pe, 0x3c)
    check(pe[peoff:peoff + 4] == b'PE\0\0', 'PE signature')
    coff, opt = peoff + 4, peoff + 24
    sections, = struct.unpack_from('<H', pe, coff + 2)
    opt_size, = struct.unpack_from('<H', pe, coff + 16)
    check(pe[opt:opt + 2] == b'\x0b\x01', 'PE32')
    base, = struct.unpack_from('<I', pe, opt + 28)
    sec = opt + opt_size
    for i in range(sections):
        q = sec + 40 * i
        if pe[q:q + 8].rstrip(b'\0') == b'.text':
            vs, rva, size, off = struct.unpack_from('<IIII', pe, q + 8)
            return base + rva, min(vs, size), off
    raise ValueError('missing .text')


def main():
    for path, expected in PINS.items():
        with path.open('rb') as src:
            check(hashlib.file_digest(src, 'sha256').hexdigest() == expected, str(path))
    widths = Path(str(LISTING) + '.widths').read_bytes()
    pe = PE.read_bytes()
    start, extent, fileoff = text_map(pe)
    sites = {}
    owners = set()
    by_owner = Counter()
    for site in tsv(SITES):
        m = site['mnemonic']
        if m not in FORMS:
            continue
        va = int(site['va'], 16)
        owner = int(site['owner'], 16)
        check(site['kind'] == 'stop' and site['reason'] == 'instruction:' + m and site['ops'] == '3', va)
        check(va not in sites, va)
        sites[va] = int(site['size']), m, owner
        by_owner[owner, m] += 1
        owners.add(owner)
    owner_ranges = {}
    for record in tsv(EXPORT / 'functions.tsv'):
        owner = int(record['entry_va'], 16)
        if owner in owners:
            owner_ranges[owner] = [tuple(int(x, 16) for x in pair.split('-'))
                                   for pair in record['inclusive_ranges'].split(';')]
    forms, encodings, exact_bytes, ir_keys = Counter(), Counter(), set(), Counter()
    offset = 0
    with gzip.open(LISTING, 'rb') as src:
        for line in src:
            next_offset = offset + line.count(b'["space",')
            if b'"FLDCW"' in line or b'"FNSTCW"' in line:
                va, size, m, ops = json.loads(line)
                s, name, owner = sites.pop(va)
                check((s, name) == (size, m) and any(a <= va and va + size - 1 <= b
                      for a, b in owner_ranges[owner]), va)
                check(start <= va and va + size <= start + extent, va)
                off = fileoff + va - start
                raw = pe[off:off + size]
                check(FAMILIES.get(raw[:3]) == (m, size), va)
                disp = int.from_bytes(raw[3:], 'little', signed=True) & 0xffffffff
                check(widths[offset:next_offset] == b'\x04' and len(ops) == 3, va)
                addr, value = ops[0][1], ops[1][1]
                for node, width in ((addr, 4), (value, 2)):
                    check(node[0] == 'unique' and 0 <= node[1] <= 2**32 - width and node[2] == width, va)
                check(value[1] >= addr[1] + 4 or addr[1] >= value[1] + 2, va)
                ea = ['INT_ADD', addr, [['const', disp, 4], ['register', 16, 4]]]
                fcw, sel = ['register', 0x10a0, 2], ['space', 'ram', 0]
                end = ([['LOAD', value, [sel, addr]], ['COPY', fcw, [value]]] if m == 'FLDCW'
                       else [['COPY', value, [fcw]], ['STORE', None, [sel, addr, value]]])
                check(ops == [ea, *end], va)
                forms[m] += 1
                encodings[raw[:3].hex(' ') + (' disp8' if size == 4 else ' disp32')] += 1
                exact_bytes.add(raw)
                ir_keys['/'.join(op[0] for op in ops)] += 1
            offset = next_offset
    check(not sites and offset == len(widths), 'site/selector coverage')
    print(json.dumps(dict(pinned_sha256={str(p): h for p, h in PINS.items()},
                          forms=forms, encoding_families=encodings, distinct_encodings=len(exact_bytes),
                          raw_operations=ir_keys, owners=len(owners), selectors_consumed=offset,
                          per_form_owners={m: sum(1 for o in owners if by_owner[o, m]) for m in sorted(FORMS)},
                          selector_width_4=sum(forms.values()), fip_writes=0), indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
