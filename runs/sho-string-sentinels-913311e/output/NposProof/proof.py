"""Static producer controls for signed W22 data. Never lower or execute a listing."""
import argparse
from bisect import bisect_right
from collections import Counter
from contextlib import contextmanager
from copy import deepcopy
import csv
import gzip
import hashlib
import json
from itertools import combinations
from pathlib import Path
import re
from shutil import copyfile
import sys
from tempfile import TemporaryDirectory
from typing import NamedTuple


BASE = 0x400000
NARROW, WIDE = 0x8a434c, 0x8a4258
STARTUP = 0x8974b0
CEILING = {0x401751, 0x4017c1, 0x401821, STARTUP}
DISPATCH = 0x694da1
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
TYPED = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
LISTING = 'indexed/sho.text.jsonl.gz'
HEADER = b'pc\towner\tresume\tslot\treg\n'
LATER = {0x401774: 0x40177c, 0x63f5ba: 0x63f5c2, 0x64d02e: 0x64d036, 0x472e02: 0x472e11}
ORPHAN, SPLIT = 0x5d3931, 0x813413


def require(value, why):
    if not value:
        raise AssertionError(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    require(digest(data) == expected, f'wrong input: {path}')
    return data


class Case(NamedTuple):
    row: list
    owner: int
    slot: int
    reg: int
    use: list
    selector: int
    packed: int

    def key(self):
        return self.owner, self.slot, self.reg

    def line(self):
        pc, size = self.row[:2]
        return f'{pc:#x}\t{self.owner:#x}\t{pc+size:#x}\t{self.slot:#x}\t{self.reg:#x}\n'.encode('ascii')


def cases(export, image, layout):
    # Start with the raw literal census, not a list of PCs from the producer.
    hits = {}
    for m in re.finditer(rb'(\xa1|\x8b\x0d|\x8b\x15)(\x4c\x43|\x58\x42)\x8a\x00', image):
        pc = BASE + m.start()
        reg = {b'\xa1': 0, b'\x8b\x0d': 4, b'\x8b\x15': 8}[m[1]]
        hits[pc] = len(m[0]), int.from_bytes(m[0][-4:], 'little'), reg
    require(Counter(slot for _, slot, _ in hits.values()) == {NARROW: 76, WIDE: 8}, 'literal census')
    source = export / LISTING
    index = pinned(source.with_suffix('.gz.tsv'), BANDS)
    widths = pinned(source.with_suffix('.gz.widths'), WIDTHS)
    result = {}
    with source.open('rb') as f:
        require(hashlib.file_digest(f, 'sha256').hexdigest() == TYPED, 'typed source')
        for band in csv.DictReader(index.decode('ascii').splitlines(), delimiter='\t'):
            pcs = [pc for pc in hits if pc & ~65535 == int(band['band_va'], 16)]
            if not pcs:
                continue
            offset = int(band['file_offset'])
            f.seek(offset)
            packed = int(band['compressed_bytes'])
            data = gzip.decompress(f.read(packed))
            cursor, width = 0, int(band['widths_offset'])
            for pc in pcs:
                size, slot, reg = hits[pc]
                start = data.index(f'\n[{pc},'.encode(), cursor) + 1
                row = json.loads(data[start:data.index(b'\n', start)])
                require(row == [pc, size, 'MOV', [['COPY', ['register', reg, 4], [['ram', slot, 4]]]]], hex(pc))
                use = []
                selector = -1
                if pc not in (ORPHAN, SPLIT):
                    addr = LATER.get(pc, pc+size)
                    q = data.index(f'\n[{addr},'.encode(), start) + 1
                    use = json.loads(data[q:data.index(b'\n', q)])
                    width += data.count(b'["space",', cursor, q)
                    cursor, selector = q, width
                    op, out, args = use[3][0]
                    require(use[2] in ('MOV', 'CMP') and op == 'LOAD' and out[2] == 4 and
                            args == [['space', 'ram', 0], ['register', reg, 4]] and widths[selector] == 4,
                            f'unconfirmed direct word witness {pc:#x}')
                result[pc] = Case(row, layout.owner(pc), slot, reg, use, selector, offset + packed//2)
    require(result.keys() == hits.keys() and [pc for pc, r in result.items() if not r.owner] == [ORPHAN],
            'not all literal candidates accounted for')
    return result


def projection(raw, corpus):
    by_line = {case.line(): pc for pc, case in corpus.items()}
    require(raw.startswith(HEADER), 'header')
    pcs = [by_line[line] for line in raw[len(HEADER):].splitlines(True)]
    require(pcs and pcs == sorted(set(pcs)) and set(pcs) <= CEILING, 'selection')
    return {pc: corpus[pc].key() for pc in pcs}


@contextmanager
def foreign(layout, pc, other):
    # Split just one guest byte out of its interval; surrounding bytes retain the original owner.
    i = bisect_right(layout.starts, pc) - 1
    lo, hi, owner = layout.intervals[i]
    require(lo <= pc < hi and owner != other, 'invalid mutation')
    parts = [(a, b, o) for a, b, o in ((lo, pc, owner), (pc, pc+1, other), (pc+1, hi, owner)) if a < b]
    layout.intervals[i:i+1] = parts
    layout.starts[i:i+1] = [a for a, _, _ in parts]
    try:
        yield
    finally:
        layout.intervals[i:i+len(parts)] = [(lo, hi, owner)]
        layout.starts[i:i+len(parts)] = [lo]


def proof(args):
    root = args.root.resolve()
    export = root / 'runs/sho-script-owners-913311e/export'
    producer = args.producer.resolve()
    require(producer.name == 'npos_cells.py', 'producer name')
    pinned(producer, args.producer_sha)
    sys.path[:0] = [str(producer.parent), str(root / 'tools/lift/whole')]
    import npos_cells
    require(Path(npos_cells.__file__).resolve() == producer, 'different producer imported')
    from generate import Layout, import_names, security_stops
    image = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    owners = pinned(export / 'functions.tsv', OWNERS)
    layout = Layout(csv.DictReader(owners.decode('utf8').splitlines(), delimiter='\t'))
    imports = import_names(image)
    denied = set(security_stops(root / 'tools/offline/checkpoints.tsv'))
    require(DISPATCH in denied, 'expected policy')
    corpus = cases(export, image, layout)
    raw = pinned(args.approved, args.approved_sha)
    expected = projection(raw, corpus)
    counts = Counter()

    def collect(body, pin=None, tree=export, data=image, names=imports, veto=denied):
        return npos_cells.collect(tree, data, layout, names, veto, body, digest(body) if pin is None else pin)

    def reject(reason, body, **kwargs):
        try:
            collect(body, **kwargs)
        except ValueError:
            counts['collect: '+reason] += 1
        else:
            raise AssertionError(f'accepted {reason}: {body[:128]!r}')

    approved = collect(raw, args.approved_sha)
    require(approved == expected, 'wrong selection')
    for n in range(len(expected)+1):
        for subset in combinations(expected, n):
            signed = HEADER + b''.join(corpus[p].line() for p in subset)
            require(collect(signed) == {pc: expected[pc] for pc in subset}, 'broadened subset')
            counts['collect: exact subset'] += 1
    reject('stale signature', raw, pin=digest(raw+b'\n'))
    for pc, case in corpus.items():
        def match(value, reason, row=case.row, owner=case.owner, data=image, widths=b'', grant=approved):
            got = npos_cells.match(grant, row, owner, data, layout, widths)
            require(got is value, f'{pc:#x}: {reason}: got {got!r}')
            counts['match: '+reason] += 1

        if pc not in expected:
            match(False, 'outside approval')
            if pc not in CEILING:
                reject('held literal', HEADER + case.line())
                match(False, 'spoofed held literal', grant={pc: case.key()})
            continue
        line = case.line()
        body = HEADER + line
        t = ['unique', 94720, 4]
        require(case.slot == NARROW and case.reg == 0 and case.use == [pc+5, 2, 'MOV', [
            ['LOAD', t, [['space', 'ram', 0], ['register', 0, 4]]], ['COPY', ['register', 4, 4], [t]]]]
            and image.startswith(bytes.fromhex('a14c438a008b08'), pc-BASE), 'nonadjacent or changed LOAD')
        match(True, 'signed')
        match(True, 'singleton', grant={pc: case.key()})
        match(False, 'omitted', grant={})
        match(False, 'wrong caller', owner=case.owner+1)
        match(False, 'consumer', row=case.use, widths=b'\x04')
        match(False, 'merged rows', row=case.row[:3]+[case.row[3]+case.use[3]])
        for widths in (b'\x00', b'\x04', b'\x08', b'\x04\x04'):
            match(False, 'selector on producer', widths=widths)
        other = WIDE if case.slot == NARROW else NARROW
        reg = (case.reg + 4) % 12
        for wrong in ((case.owner+1, case.slot, case.reg), (case.owner, other, case.reg),
                      (case.owner, case.slot, reg), (case.owner, case.slot, float(case.reg))):
            match(False, 'altered grant', grant={pc: wrong})
        for path, val in [((0,), float(pc)), ((1,), 11-case.row[1]), ((2,), 'CALL'), ((3,0,0), 'LOAD'),
                          ((3,0,1,0), 'unique'), ((3,0,1,1), reg), ((3,0,1,1), float(case.reg)),
                          ((3,0,1,2), 1), ((3,0,2,0,0), 'const'), ((3,0,2,0,1), other),
                          ((3,0,2,0,1), case.slot+1), ((3,0,2,0,2), 2), ((3,0,2,0,2), 4.0)]:
            row = node = deepcopy(case.row)
            for j in path[:-1]:
                node = node[j]
            node[path[-1]] = val
            match(False, f'edited typed field {path}', row=row)
        for j, val in enumerate((pc+1, case.owner+1, pc+case.row[1]+1, other, reg)):
            words = line[:-1].split(b'\t')
            words[j] = hex(val).encode('ascii')
            reject('repinned '+HEADER.split()[j].decode(), HEADER+b'\t'.join(words)+b'\n')
        for malformed in (body+line, body.rstrip(), body+b'\n', body.replace(b'\n', b'\r\n'),
                          body.replace(b'0x', b'0x0', 1), body.replace(b'pc', b'PC', 1)):
            reject('repinned grammar', malformed)
        for addr in sorted({case.owner, pc, pc+case.row[1]-1, case.use[0], case.use[0]+case.use[1]-1}):
            with foreign(layout, addr, 0):
                match(False, 'one unowned byte')
                reject('one unowned byte', body)
            reject('policy overlap', body, veto=denied | {addr})
        layout.thunks.add(case.owner)
        match(False, 'thunk')
        reject('thunk', body)
        layout.thunks.remove(case.owner)
        for addr in (pc, pc+case.row[1]-1, case.use[0]+case.use[1]-1):
            index = addr-BASE
            changed = bytearray(image)
            changed[index] ^= 1
            changed = bytes(changed)
            match(False, 'altered packet bytes', data=changed)
            reject('altered image', body, data=changed)
    if len(expected) > 1:
        reject('repinned order', HEADER + b''.join(corpus[p].line() for p in reversed(expected)))
    slots = {NARROW}
    if expected.keys() - {STARTUP}:
        slots.add(0x8a4348)
    if STARTUP in expected:
        slots.add(0x8a4334)
    for slot in sorted(slots):
        name = imports[slot]
        wrong_dll = name.replace('MSVCP80.dll!', 'MSVCR80.dll!')
        for bad in (wrong_dll, imports[WIDE], name[:-1]+'A'):
            reject('wrong import', raw, names=imports | {slot: bad})
        for alias in (name, wrong_dll):
            reject('duplicate import', raw, names=imports | {0x8a4ff0: alias})
        for delta in (-3, 3):
            reject('overlap import', raw, names=imports | {slot+delta: 'other!symbol'})
        reject('missing import', raw, names={k: v for k, v in imports.items() if k != slot})
        for addr in range(slot, slot+4):
            reject('policy slot', raw, veto=denied | {addr})
    if STARTUP in expected:
        reject('missing dispatch veto', raw, veto=denied-{DISPATCH})
        for addr in (*range(0x8a5dac, 0x8a5dbc), *range(0xa67b80, 0xa67b85), 0x8974bd):
            reject('startup proof overlap', raw, veto=denied | {addr})
        for addr in (0x8974c1, 0x8974df, 0x8974f1, 0x8978b5):
            with foreign(layout, addr, STARTUP):
                reject('startup follower ownership', raw)
            reject('startup follower veto', raw, veto=denied | {addr})

    # Only the copied export can be edited. Prove the exact same positive input on the
    # copy first; mutate a single byte at a known offset, restore it before each next case.
    with TemporaryDirectory(dir=args.scratch) as temp:
        clone = Path(temp)
        (clone/'indexed').mkdir()
        for name in ('functions.tsv', LISTING, LISTING+'.tsv', LISTING+'.widths'):
            copyfile(export/name, clone/name)
        require(collect(raw, tree=clone) == expected, 'copy control')
        def flip(name, offset, why):
            with (clone/name).open('r+b') as f:
                f.seek(offset)
                saved = f.read(1)
                f.seek(offset)
                f.write(b'\x08' if name.endswith('.widths') else bytes([saved[0]^1]))
            reject(why, raw, tree=clone)
            with (clone/name).open('r+b') as f:
                f.seek(offset)
                f.write(saved)
        for pc in expected:
            flip(LISTING+'.widths', corpus[pc].selector, 'consumer selector 04->08')
        for offset in sorted({corpus[pc].packed for pc in expected}):
            flip(LISTING, offset, 'compressed member')
        flip(LISTING+'.tsv', 0, 'selector index')
        flip('functions.tsv', 0, 'owners input')
        require(collect(raw, tree=clone) == expected, 'restored copy')
    require(collect(raw) == expected, 'source drift')
    print(json.dumps(dict(approved=args.approved_sha, producer=args.producer_sha,
                          pcs=list(map(hex, expected)), rows=len(corpus), counts=counts), indent=2, sort_keys=True))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ('root', 'producer', 'approved', 'scratch'):
        parser.add_argument('--'+option, type=Path, required=True)
    for option in ('producer-sha', 'approved-sha'):
        parser.add_argument('--'+option, required=True)
    proof(parser.parse_args())
