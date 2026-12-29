"""Review a trusted FSQRT structural matcher, without evaluating any emitted text or client operation."""
import copy
import csv
import gzip
import hashlib
import json
from pathlib import Path
import sys


def sha(path, expected=None):
    with path.open('rb') as f:
        value = hashlib.file_digest(f, 'sha256').hexdigest()
    print(value, path.name)
    if expected:
        assert value == expected
    return value


def main(repo, peer):
    sys.path[:0] = [str(peer), str(repo / 'tools/lift/whole'), str(repo / 'tools/lift/integer')]
    import sqrt_shape as grammar
    from emit import Refuse
    sha(peer / 'sqrt_shape.py')
    x = repo / 'runs/sho-init-913311e/export/indexed'
    listing = x / 'sho.text.jsonl.gz'
    side = x / 'sho.text.jsonl.gz.widths'
    table = x / 'sho.text.jsonl.gz.tsv'
    sites = repo / 'runs/sho-lifetime-913311e/generated/sites.tsv'
    image = repo / 'Storm Hawks Sky Race/dev/game/sho.exe'
    sha(listing, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    sha(side, 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    sha(table, '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    sha(sites, '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806')
    sha(image, '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    with sites.open('rb') as f:
        records = [line.rstrip(b'\r\n').split(b'\t') for line in f if b'\tFSQRT\t' in line]
    assert all(r[1:3] == [b'2', b'2'] and r[4:] == [b'FSQRT', b'stop', b'', b'instruction:FSQRT'] for r in records)
    print('W18 stops:', len(records), 'distinct nonempty owners:', len({r[3] for r in records if r[3]}),
          'unowned rows:', sum(not r[3] for r in records))
    # First, last and first unowned stop: disjoint bands, including the ownership boundary.
    chosen = {int(r[0], 16) for r in (records[0], records[-1], next(r for r in records if not r[3]))}
    bands = {va & ~0xffff for va in chosen}
    seen = set()
    encoding = bytes.fromhex('d9fa')
    expected_body = ['const Status status=m.x87.with_memory(m.ram).fsqrt(Insn{pc,2},0,1);',
                     'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
    assert grammar.FORMS == {'FSQRT'}
    with table.open(encoding='ascii') as meta, listing.open('rb') as inp, side.open('rb') as widths, image.open('rb') as pe:
        for band in csv.DictReader(meta, delimiter='\t'):
            if int(band['band_va'], 16) not in bands:
                continue
            inp.seek(int(band['file_offset']))
            data = gzip.decompress(inp.read(int(band['compressed_bytes'])))
            base = int(band['widths_offset'])
            at = base
            for line in data.splitlines():
                row = json.loads(line)
                n = sum(op[0] in ('LOAD', 'STORE') for op in row[3])
                va = row[0]
                if va in chosen:
                    widths.seek(at)
                    w = widths.read(n)
                    pe.seek(va - 0x400000)
                    b = pe.read(row[1])
                    assert b == encoding and w == b'' and row[1:] == [2, 'FSQRT', [
                        ['COPY', ['register', 0x10ac, 4], [['const', va, 4]]],
                        ['FLOAT_SQRT', ['register', 0x1100, 10], [['register', 0x1100, 10]]]]]
                    assert va not in seen and grammar.lower(row, b, w) == expected_body
                    print(f'{va:08x} literal D9FA, two exact typed effects, empty selector slice at {at}, status gate, one retire')
                    seen.add(va)
                at += n
            assert at == base + int(band['widths_bytes'])
    assert seen == chosen

    # Mutate only synthetic structural metadata. Even accepted output is inert text.
    va = 0x405230
    row = [va, 2, 'FSQRT', [['COPY', ['register', 0x10ac, 4], [['const', va, 4]]],
                            ['FLOAT_SQRT', ['register', 0x1100, 10], [['register', 0x1100, 10]]]]]
    assert grammar.lower(row, encoding, b'') == expected_body
    refused = 0

    def no(r, b, w):
        nonlocal refused
        try:
            grammar.lower(r, b, w)
        except Refuse:
            refused += 1
            return
        raise AssertionError((r, b, w))

    for i in (0, 1):
        for octet in range(256):
            if octet != encoding[i]:
                altered = bytearray(encoding)
                altered[i] = octet
                no(row, bytes(altered), b'')
    for w in (None, [], bytearray(), b'\x04', b'\x00'):
        no(row, encoding, w)
    for b in (encoding[:1], b'\x9b' + encoding, bytearray(encoding), None):
        no(row, b, b'')
    for path, value in (
        ((0,), True), ((0,), va + 1), ((0,), 0x400fff), ((0,), 0x8a37f6), ((1,), True), ((1,), 3),
        ((2,), 'SQRTSS'), ((3,), row[3][::-1]), ((3,), row[3] + row[3][:1]), ((3,), row[3][1:]),
        ((3, 0, 0), 'COPY '), ((3, 0, 1, 0), 'ram'), ((3, 0, 1, 1), 0x10ae), ((3, 0, 1, 2), 2),
        ((3, 0, 2, 0, 0), 'register'), ((3, 0, 2, 0, 1), va - 1), ((3, 0, 2, 0, 2), 10),
        ((3, 1, 0), 'FLOAT_ABS'), ((3, 1, 1, 0), 'unique'), ((3, 1, 1, 1), 0x1110), ((3, 1, 1, 2), 8),
        ((3, 1, 2, 0, 0), 'ram'), ((3, 1, 2, 0, 1), 0x1110), ((3, 1, 2, 0, 2), 4),
        ((3, 1, 2), []), ((3, 1, 2), [row[3][1][1], row[3][1][1]]),
    ):
        r = copy.deepcopy(row)
        node = r
        for ix in path[:-1]:
            node = node[ix]
        node[path[-1]] = value
        no(r, encoding, b'')
    print(f'{len(seen)} pinned positive witnesses, 1 synthetic positive, {refused} synthetic structural refusals')


if __name__ == '__main__':
    main(*map(Path, sys.argv[1:]))
