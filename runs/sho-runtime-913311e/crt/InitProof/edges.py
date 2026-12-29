"""Read only the pinned local PE and W6 static metadata. Emit a C-startup edge receipt."""
import csv
import gzip
import hashlib
import json
from pathlib import Path
from struct import unpack_from

EXPORT = Path('runs/sho-init-913311e/export')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
LISTING = EXPORT / 'indexed/sho.text.jsonl.gz'
FUNCTIONS = EXPORT / 'functions.tsv'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    FUNCTIONS: 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
}


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def tsv(path):
    with path.open(encoding='ascii', newline='') as stream:
        yield from csv.DictReader(stream, delimiter='\t')


def read_pe(image):
    nt = unpack_from('<I', image, 60)[0]
    count = unpack_from('<H', image, nt + 6)[0]
    header = nt + 24
    first = header + unpack_from('<H', image, nt + 20)[0]
    base = unpack_from('<I', image, header + 28)[0]
    require(image[nt:nt+4] == b'PE\0\0' and image[header:header+2] == b'\x0b\x01', 'PE32')
    sections = [unpack_from('<4I', image, first + 40*i + 8) for i in range(count)]

    def view(address, size):
        offset, = (raw + address - base - rva for vs, rva, rs, raw in sections
                   if base + rva <= address and address + size <= base + rva + min(vs, rs))
        return image[offset:offset+size]

    def string(rva):
        return view(base + rva, 128).split(b'\0', 1)[0].decode('ascii')

    def symbol(slot):
        directory, size = unpack_from('<II', image, header + 104)
        for offset in range(0, size, 20):
            lookup, _, _, name, iat = unpack_from('<5I', view(base + directory + offset, 20))
            if not iat:
                break
            delta = slot - (base + iat)
            if not 0 <= delta or delta % 4 or string(name).lower() != 'msvcr80.dll':
                continue
            for j in range(0, delta + 1, 4):
                rva = unpack_from('<I', view(base + lookup + j, 4))[0]
                if not rva:
                    break
                if j == delta:
                    require(rva < 2**31, 'expected named import')
                    return string(name) + '!' + string(rva + 2)
        raise ValueError(f'not a named CRT import: {slot:x}')
    return view, symbol


def main():
    for path, digest in PINS.items():
        with path.open('rb') as stream:
            require(hashlib.file_digest(stream, 'sha256').hexdigest() == digest, path)
    view, symbol = read_pe(IMAGE.read_bytes())
    startup, = [r for r in tsv(FUNCTIONS) if r['name'] == '___tmainCRTStartup']
    band = int(startup['entry_va'], 16) & ~0xffff
    index, = [r for r in tsv(LISTING.with_suffix('.gz.tsv')) if int(r['band_va'], 16) == band]
    with LISTING.open('rb') as stream:
        stream.seek(int(index['file_offset']))
        rows = gzip.decompress(stream.read(int(index['compressed_bytes']))).splitlines()
    code = {}
    for line in rows:
        va, n, op, ops = json.loads(line)
        require(band <= va < band + 65536 and va not in code and n > 0, 'band VA')
        code[va] = n, op, ops
    require(len(code) == int(index['instructions']), 'band length')
    owners = {}
    for r in tsv(FUNCTIONS):
        entry = int(r['entry_va'], 16)
        if not band <= entry < band + 65536:
            continue
        spans = [tuple(int(s, 16) for s in span.split('-')) for span in r['inclusive_ranges'].split(';')]
        require(entry not in owners, 'duplicate function')
        owners[entry] = r, spans
    evidence = {}

    def instructions(entry):
        r, spans = owners[entry]
        sites = []
        require(sum(b-a+1 for a, b in spans) == int(r['body_byte_count']), 'extent')
        for a, b in spans:
            while a <= b:
                sites.append(a)
                a += code[a][0]
            require(a == b+1, 'split instruction')
        require(entry in sites and len(sites) == len(set(sites)), 'entry/overlap')
        evidence[hex(entry)] = dict(ranges=r['inclusive_ranges'], thunk=int(r['thunk']), rows=len(sites))
        return sites

    def raw(va):
        return view(va, code[va][0])

    def edge(va):
        data = raw(va)
        n, op, ops = code[va]
        if data[:2] in (b'\xff\x25', b'\xff\x15'):
            target = unpack_from('<I', data, 2)[0]
            expected = 'CALLIND' if data[1] == 0x15 else 'BRANCHIND'
            require(ops[-1][0] == expected and ops[0][2][0] == ['ram', target, 4], f'IAT {va:x}')
            if expected == 'CALLIND':
                require(ops[-1][2] == [ops[0][1]], 'indirect call source')
        else:
            require(data[0] in (0xe8, 0xe9, 0x74, 0x75), f'unsupported edge {va:x}')
            target = va + n + int.from_bytes(data[1:], 'little', signed=True)
            require(ops[-1][2][0] == ['ram', target, 4], f'branch {va:x}')
        if op == 'CALL':
            require(ops[-2] == ['STORE', None, [['space', 'ram', 0], ['register', 16, 4],
                                                ['const', va+n, 4]]], f'call resume {va:x}')
        return target

    def push(va):
        data = raw(va)
        require(data[0] == 0x68 and code[va][1] == 'PUSH', 'expected immediate push')
        value = unpack_from('<I', data, 1)[0]
        require(code[va][2][0][2] == [['const', value, 4]], 'argument disagreement')
        return value

    def calls(sites):
        return [v for v in sites if code[v][1] == 'CALL']

    outer = instructions(int(startup['entry_va'], 16))
    walks = []
    for v in calls(outer):
        if raw(v)[0] != 0xe8:
            continue
        thunk = edge(v)
        if thunk not in code or raw(thunk)[:2] != b'\xff\x25':
            continue
        slot = edge(thunk)
        name = symbol(slot)
        if not name.endswith(('!_initterm', '!_initterm_e')):
            continue
        require(instructions(thunk) == [thunk], 'tail shape')
        i = outer.index(v)
        begin, end = push(outer[i-1]), push(outer[i-2])
        require(begin <= end and not ((begin | end) % 4), 'invalid table')
        require(raw(outer[i+1]) == raw(outer[i+2]) == b'\x59', 'caller cleanup')
        walks.append(dict(site=hex(v), thunk=hex(thunk), iat=hex(slot), name=name,
                          resume=hex(v+code[v][0]), begin=hex(begin), end=hex(end)))
    c, cpp = walks
    require(c['name'].endswith('!_initterm_e') and cpp['name'].endswith('!_initterm'), 'walk order')
    test = int(c['resume'], 16) + 2
    require(raw(test) == b'\x85\xc0' and raw(test+2)[0] == 0x74, 'expected TEST EAX; JZ')
    success, failure = edge(test+2), edge(test+4)
    require(success in outer and failure in outer, 'continuations')
    mov = failure + code[failure][0]
    require(raw(mov)[0] == 0xb8, 'failure EAX')
    status = unpack_from('<I', raw(mov), 1)[0]
    table = []
    direct = []
    for p in range(int(c['begin'], 16), int(c['end'], 16), 4):
        entry = unpack_from('<I', view(p, 4))[0]
        row = dict(slot=hex(p), entry=hex(entry))
        table.append(row)
        if not entry:
            continue
        sites = instructions(entry)
        ret, = [v for v in sites if code[v][1] == 'RET']
        require(raw(ret) == b'\xc3' and raw(sites[sites.index(ret)-1]) == b'\x33\xc0', 'zero return')
        require(code[ret][2][1] == ['INT_ADD', ['register', 16, 4],
                                   [['register', 16, 4], ['const', 4, 4]]], 'return adjustment')
        row['ret'] = hex(ret)
        row['calls'] = {}
        for v in calls(sites):
            target = edge(v)
            if raw(v)[0] == 0xe8:
                direct.append(target)
                instructions(target)
                label = hex(target)
            else:
                label = symbol(target)
            row['calls'][hex(v)] = label
    nested = {}
    for entry in direct:
        for v in calls(instructions(entry)):
            if raw(v)[0] != 0xe8:
                continue
            target = edge(v)
            instructions(target)
            label = hex(target)
            if raw(target)[:2] == b'\xff\x25':
                slot = edge(target)
                label += ' -> ' + hex(slot) + ' ' + symbol(slot)
            nested[hex(v)] = label
    print(json.dumps(dict(walks=walks, table=table, nested=nested, owners=evidence,
                          zero=hex(success), nonzero=hex(failure), startup_failure=status), indent=2))


if __name__ == '__main__':
    main()
