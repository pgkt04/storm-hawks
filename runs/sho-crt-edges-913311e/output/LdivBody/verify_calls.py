"""Static cross-check of the two-word CRT call contract. Literal records only."""
from collections import Counter
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SITES = '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0'
MAPS = {'sho-init-913311e': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
         'sho-methods-913311e': '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759',
         'sho-methods-913311e/approved': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'}
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BASE, SLOT = 0x400000, 0x8a45f0
COMMON = bytes.fromhex('681df3010051ff15f0458a0069d2a741000069c0140b000083c408')
SHARED = bytes.fromhex('681df3010050ff15f0458a0069c0140b000069d2a741000083c418')


def check(value, detail):
    if not value:
        raise ValueError(detail)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def check_import(image):
    u32 = lambda at: struct.unpack_from('<I', image, at)[0]
    pe = u32(60)
    n, size = struct.unpack_from('<H12xH', image, pe + 6)
    check(image[pe:pe+4] == b'PE\0\0' and u32(pe+52) == BASE and size == 224, 'PE32 image')
    sections = [struct.unpack_from('<8sIIII', image, pe+24+size+40*i) for i in range(n)]

    def offset(rva):
        locations = [raw + rva - start for _, virtual, start, raw_size, raw in sections
                     if start <= rva < start + min(virtual, raw_size)]
        check(len(locations) == 1, 'unmapped or overlapping import')
        return locations[0]

    start, length = struct.unpack_from('<II', image, pe+24+104)
    modules = []
    for i in range(0, length-19, 20):
        lookup, stamp, _, name, table = struct.unpack_from('<IIIII', image, offset(start+i))
        if not lookup:
            break
        if image.startswith(b'MSVCR80.dll\0', offset(name)):
            check(not stamp and table <= SLOT-BASE, 'bound/wrong import')
            index = SLOT-BASE-table
            check(index % 4 == 0 and all(u32(offset(lookup+j)) for j in range(0, index, 4)), 'short lookup')
            thunk = u32(offset(lookup+index))
            check(thunk == u32(offset(SLOT-BASE)) and image.startswith(b'ldiv\0', offset(thunk+2)), 'wrong slot')
            modules.append(name)
    check(len(modules) == 1, 'CRT descriptor count')
    text, = [(v, rva, raw_size, raw) for name, v, rva, raw_size, raw in sections if name == b'.text\0\0\0']
    virtual, rva, raw_size, raw = text
    check(rva == raw, 'text mapping')
    return raw, raw + min(virtual, raw_size)


def owner_map(run, expected, homes):
    data = (Path('runs') / run / 'export/functions.tsv').read_bytes()
    check(digest(data) == expected, run)
    result = {}
    for item in csv.DictReader(io.StringIO(data.decode('utf-8')), delimiter='\t'):
        home = int(item['entry_va'], 16)
        if home in homes:
            check(item['thunk'] == '0' and home not in result, 'thunk or duplicate')
            result[home] = [tuple(int(n, 16) for n in pair.split('-')) for pair in item['inclusive_ranges'].split(';')]
    check(result.keys() == homes, 'missing owner')
    return result


def check_selectors(pcs):
    path = Path('runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz')
    needle = f'["ram",{SLOT},4]'.encode()
    found = []
    with path.open('rb') as raw:
        check(hashlib.file_digest(raw, 'sha256').hexdigest() == LISTING, 'listing')
        raw.seek(0)
        with gzip.GzipFile(fileobj=raw, mode='rb') as records:
            for line in records:
                if needle not in line:
                    continue
                row = json.loads(line)
                pc = row[0]
                tmp, sp = ['unique', 388864, 4], ['register', 16, 4]
                check(row == [pc, 6, 'CALL', [
                    ['COPY', tmp, [['ram', SLOT, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                    ['STORE', None, [['space', 'ram', 0], sp, ['const', pc+6, 4]]],
                    ['CALLIND', None, [tmp]]]], hex(pc))
                found.append(pc)
    check(found == pcs, 'raw call selector set')


def main(peer):
    image = Path('Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    check(digest(image) == IMAGE, 'image')
    lo, hi = check_import(image)
    pcs = [m.start()+BASE-2 for m in re.finditer(re.escape(struct.pack('<I', SLOT)), image)]
    check(len(pcs) == 167 and all(lo+6 <= pc-BASE <= hi-21 for pc in pcs), 'slot references')
    expected = {}
    for pc in pcs:
        for delta, size, form in ((-6, 5, 'PUSH'), (-1, 1, 'PUSH'), (0, 6, 'CALL'),
                                  (6, 6, 'IMUL'), (12, 6, 'IMUL'), (18, 3, 'ADD')):
            expected[hex(pc+delta).encode()] = pc, size, form
    owners = {}
    sha = hashlib.sha256()
    with Path('runs/sho-effects-913311e/generated/sites.tsv').open('rb') as f:
        for line in f:
            sha.update(line)
            address = line.partition(b'\t')[0]
            if address not in expected:
                check(not line.endswith(b'\timport:MSVCR80.dll!ldiv\n'), 'unseen ldiv row')
                continue
            pc, size, form = expected.pop(address)
            _, n, ops, home, mnemonic, kind, target, reason = line.decode('ascii').rstrip('\n').split('\t')
            check(n == str(size) and form == mnemonic and not target, address)
            if form == 'CALL':
                check((ops, kind, reason) == ('4', 'stop', 'import:MSVCR80.dll!ldiv'), address)
            else:
                check((kind, reason) == ('native', ''), address)
            check(owners.setdefault(pc, int(home, 16)) == int(home, 16), address)
    check(sha.hexdigest() == SITES and not expected, 'incomplete or changed W12 ledger')
    homes = set(owners.values())
    maps = [owner_map(run, pin, homes) for run, pin in MAPS.items()]
    check(maps[0] == maps[1] == maps[2], 'W13 owner differs')
    check_selectors(pcs)
    raw = peer.read_bytes()
    rows = list(csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'))
    check([int(r['va'], 16) for r in rows] == pcs, 'peer order or membership')
    seal = hashlib.sha256()
    counts = Counter()
    for pc, r in zip(pcs, rows):
        h, pos = owners[pc], pc-BASE
        raw_window = image[pos-6:pos+21]
        check(raw_window in (COMMON, SHARED), hex(pc))
        shared = raw_window == SHARED
        if shared:
            check(image[pos-20:pos-6] == bytes.fromhex('528b50048b00515250e888fdffff') and
                  image[0x3325f] == 0xc3, 'four earlier pushes and caller-cleaned near call')
        length = 40 if shared else 37
        check(any(a <= pc-6 and pc-6+length-1 <= b for a, b in maps[0][h]), 'outside owner')
        check(bytes.fromhex(r['window_bytes']) == image[pos-6:pos-6+length], 'window bytes')
        end = pos + (37 if shared else 31)
        check(image[end:end+3] == (bytes.fromhex('c20400') if shared else bytes.fromhex('8b4e20')), 'ECX marker')
        want = dict(owner=hex(h), resume=hex(pc+6), status='qualified', w13='identical',
                    window_va=hex(pc-6), form='carried' if shared else 'settled',
                    numerator=('EAX' if shared else 'ECX') + '@[ESP]', denominator='127773@[ESP+4]',
                    quotient='EAX', remainder='EDX', first_edx_read=hex(pc+(12 if shared else 6)),
                    first_eax_read=hex(pc+(6 if shared else 12)), cleanup_va=hex(pc+18),
                    cleanup_bytes='24' if shared else '8', ldiv_argument_bytes='8',
                    owed_call=hex(pc-11) if shared else '', ecx_dead_at=hex(BASE+end))
        for key, value in want.items():
            check(r[key] == value, (hex(pc), key, value))
        seal.update(struct.pack('<III', pc, h, pc+6))
        counts[want['form']] += 1
    print(json.dumps(dict(image=IMAGE, w12=SITES, functions=MAPS, listing=LISTING,
                          peer=digest(raw), triples=seal.hexdigest(),
                          slot=hex(SLOT), owners=len(homes), calls=len(rows), forms=counts,
                          late_entries={r['va']: r['late_entries'] for r in rows if r['late_entries']}), indent=2))


if __name__ == '__main__':
    main(Path(sys.argv[1]))
