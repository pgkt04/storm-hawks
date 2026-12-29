"""Compare the constants in startup_c.hpp with the pinned image and listing. Static bytes only."""
import argparse
import gzip
import hashlib
import json
import re
import struct
from pathlib import Path

IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FUNCTIONS_SHA = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
CPP_TABLE = (0x8a4a48, 0x8a68d0)
STACK = (['register', 16, 4], ['register', 20, 4])  # ESP, EBP


def need(ok, what):
    if not ok:
        raise ValueError(what)


def pinned(path, digest):
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest() == digest, f'digest: {path.name}')
    return data


class Image:
    def __init__(self, data):
        self.data = data
        pe = struct.unpack_from('<I', data, 60)[0]
        count, size = struct.unpack_from('<H', data, pe + 6)[0], struct.unpack_from('<H', data, pe + 20)[0]
        self.base = struct.unpack_from('<I', data, pe + 52)[0]
        self.import_rva = struct.unpack_from('<I', data, pe + 128)[0]
        self.sections = [struct.unpack_from('<4I', data, pe + 32 + size + 40 * i)
                         + struct.unpack_from('<I', data, pe + 60 + size + 40 * i) for i in range(count)]

    def bytes(self, va, size):
        rva = va - self.base
        for virtual, start, raw, offset, _ in self.sections:
            if start <= rva and rva + size <= start + min(virtual, raw):
                return self.data[offset + rva - start:offset + rva - start + size]
        raise ValueError(f'not in file-backed section: {va:#x}')

    def writable(self, va):
        return any(s <= va - self.base < s + v and flags >> 31 for v, s, _, _, flags in self.sections)

    def words(self, va, count):
        return struct.unpack(f'<{count}I', self.bytes(va, 4 * count))

    def name(self, rva):
        out = bytearray()
        while byte := self.bytes(self.base + rva + len(out), 1)[0]:
            out.append(byte)
        return out.decode('ascii')

    def import_at(self, slot):
        row = self.base + self.import_rva
        while (entry := self.words(row, 5))[3]:
            index = 0
            while hint := self.words(self.base + (entry[0] or entry[4]) + 4 * index, 1)[0]:
                if self.base + entry[4] + 4 * index == slot:
                    return self.name(entry[3]), self.name(hint + 2)
                index += 1
            row += 20
        raise ValueError(f'no import at {slot:#x}')


def constants(text):
    def call(name):
        return [int(x, 16) for x in re.search(rf'Call {name}\{{(\w+), (\w+), (\w+)\}}', text).groups()]
    bounds = [int(x, 16) for x in re.search(r'table_begin = (\w+), table_end = (\w+);', text).groups()]
    entry = {k: int(v, 16) for k, v in re.findall(r'(\w+) = (0x\w+)', re.search(r'enum class Callback[^}]*', text)[0])}
    rows = re.search(r'> table\{\{(.*?)\}\};', text, re.S)[1]
    slots = [(0, 0) if zero else (entry[key], int(ret, 16)) for zero, key, ret in
             re.findall(r'\{(?:(0), 0|u32\(Callback::(\w+)\), (\w+))\}', rows)]
    return {'c': call('call_c'), 'cpp': call('call_cpp'), 'bounds': bounds, 'slots': slots}


def rows_in(listing, lo, hi):
    out = {}
    with gzip.open(listing, 'rt', encoding='utf8') as lines:
        for line in lines:
            va = int(line[1:line.index(',')])
            if va >= hi:
                break
            if va >= lo:
                row = json.loads(line)
                out[va] = row[1:]
    return out


def check(image, listing, owners, const):
    def call_site(call, bounds, name):
        site, thunk, resume = call
        begin, end = bounds
        want = (b'\x68' + struct.pack('<I', end) + b'\x68' + struct.pack('<I', begin)
                + b'\xe8' + struct.pack('<i', thunk - resume) + b'\x59\x59')
        need(resume == site + 5 and image.bytes(site - 10, 17) == want, f'call shape: {site:#x}')
        need(owners.get(thunk) == [(thunk, thunk + 5)], f'thunk owner: {thunk:#x}')
        jump = image.bytes(thunk, 6)
        need(jump[:2] == b'\xff\x25', f'thunk bytes: {thunk:#x}')
        slot = struct.unpack('<I', jump[2:])[0]
        need(image.import_at(slot) == ('MSVCR80.dll', name), f'import: {slot:#x}')
        return f'{slot:#x}'

    slots = const['slots']
    result = {'c_import_slot': call_site(const['c'], const['bounds'], '_initterm_e'),
              'cpp_import_slot': call_site(const['cpp'], CPP_TABLE, '_initterm')}
    begin, end = const['bounds']
    need(end - begin == 4 * len(slots) and not image.writable(begin), 'table bounds or rights')
    need(list(image.words(begin, len(slots))) == [w for w, _ in slots], 'table words')
    result['table'] = [f'{w:#x}' for w, _ in slots]

    result['callbacks'] = []
    for entry, site in slots:
        if not entry:
            continue
        spans = owners.get(entry)
        need(spans and len(spans) == 1 and spans[0][0] == entry, f'owner: {entry:#x}')
        lo, hi = spans[0]
        at, returns, upward = lo, [], []
        while at <= hi:
            need(at in listing, f'listing gap: {at:#x}')
            size, form, ops = listing[at]
            if form == 'RET':
                returns.append(at)
            used = [arg for op in ops for arg in op[2:] for arg in (arg if isinstance(arg, list) else [])]
            implicit = form in ('PUSH', 'POP', 'CALL', 'RET')
            if any(reg in used for reg in STACK) and not implicit:
                upward.append(at)
            at += size
        need(at == hi + 1, f'body tiling: {entry:#x}')
        need(returns == [site] and image.bytes(site, 1) == b'\xc3', f'return site: {entry:#x}')
        need(image.bytes(site - 2, 2) == b'\x33\xc0', f'EAX before return: {entry:#x}')
        need(not upward, f'explicit ESP or EBP use: {[hex(x) for x in upward]}')
        result['callbacks'].append({'entry': f'{entry:#x}', 'ret': f'{site:#x}', 'last_byte': f'{hi:#x}'})
    return result


def load(repo, header):
    export = repo / 'runs/sho-init-913311e/export'
    image = Image(pinned(repo / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE_SHA))
    owners = {}
    for line in pinned(export / 'functions.tsv', FUNCTIONS_SHA).decode('utf8').splitlines()[1:]:
        cells = line.split('\t')
        if 0x694c00 <= int(cells[0], 16) < 0x695a00:
            owners[int(cells[0], 16)] = [tuple(int(x, 16) for x in span.split('-')) for span in cells[5].split(';')]
    path = export / 'indexed/sho.text.jsonl.gz'
    pinned(path, LISTING_SHA)
    return image, rows_in(path, 0x694c00, 0x695a00), owners, constants(header.read_text('utf8'))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--repo', type=Path, required=True)
    cli.add_argument('--header', type=Path, default=Path(__file__).with_name('startup_c.hpp'))
    args = cli.parse_args()
    print(json.dumps(check(*load(args.repo, args.header)), indent=2))
