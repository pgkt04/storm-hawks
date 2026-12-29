"""Static FSQRT census and matcher rejection controls; run with -I -B at repository root."""
from bisect import bisect_right
import csv
import gzip
import hashlib
import json
from pathlib import Path
import sys


HERE = Path(__file__).resolve().parent
LIFT = Path.cwd() / 'tools/lift'
sys.path[:0] = [str(HERE), str(LIFT / 'whole'), str(LIFT / 'integer')]
import sqrt_shape
from emit import BASE, IMAGE, TEXT, Refuse


EXPORT = Path('runs/sho-shutdown-913311e/export')
LISTING = EXPORT / 'indexed/sho.text.jsonl.gz'
WIDTHS = LISTING.with_suffix('.gz.widths')
FUNCTIONS = EXPORT / 'functions.tsv'
SITES = Path('runs/sho-lifetime-913311e/generated/sites.tsv')
EXE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
ENCODING = b'\xd9\xfa'


def pin(path, expected):
    with path.open('rb') as src:
        got = hashlib.file_digest(src, 'sha256').hexdigest()
    if got != expected:
        raise ValueError(f'{path}: wrong SHA-256 {got}')
    print(got, path)


def census():
    pin(EXE, IMAGE)
    pin(FUNCTIONS, '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc')
    pin(LISTING, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    pin(WIDTHS, 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    pin(SITES, '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806')
    image = EXE.read_bytes()
    widths = WIDTHS.read_bytes()
    spans = []
    with FUNCTIONS.open(encoding='utf-8', newline='') as src:
        for row in csv.DictReader(src, delimiter='\t'):
            for extent in row['inclusive_ranges'].split(';'):
                lo, hi = (int(s, 16) for s in extent.split('-'))
                spans.append((lo, hi, int(row['entry_va'], 16)))
    spans.sort()
    starts = [lo for lo, _, _ in spans]
    stops = {}
    with SITES.open('rb') as src:
        for line in src:
            if b'\tFSQRT\t' not in line:
                continue
            pc, size, count, owner, form, kind, target, reason = line.rstrip(b'\r\n').split(b'\t')
            assert (size, count, form, kind, target, reason) == (b'2', b'2', b'FSQRT', b'stop', b'', b'instruction:FSQRT')
            va = int(pc, 16)
            assert va not in stops
            stops[va] = int(owner, 16) if owner else 0

    found = set()
    digest = hashlib.sha256()
    cursor = 0
    with gzip.open(LISTING, 'rb') as src:
        for line in src:
            end = cursor + line.count(b'["space",')
            va = int(line[1:line.index(b',')])
            offset = va - BASE
            if b',"FSQRT",' in line or image.startswith(ENCODING, offset):
                row = json.loads(line)
                raw = image[offset:offset + row[1]]
                # No guest operation or generated C++ runs: literal signature check only.
                sqrt_shape.check(row, raw, widths[cursor:end])
                assert raw == ENCODING and cursor == end and va not in found
                idx = bisect_right(starts, va) - 1
                owner = spans[idx][2] if idx >= 0 and va + 1 <= spans[idx][1] else 0
                assert stops[va] == owner
                found.add(va)
                digest.update(line)
            cursor = end
    assert cursor == len(widths) and found == stops.keys()
    print('W17/W18 exact matches', len(found), 'owners', len(set(stops.values()) - {0}),
          'orphans', sum(owner == 0 for owner in stops.values()), 'selector bytes total', cursor)
    print('selected unmodified JSONL SHA-256', digest.hexdigest())


def sample(va):
    return [va, 2, 'FSQRT', [
        ['COPY', ['register', 0x10ac, 4], [['const', va, 4]]],
        ['FLOAT_SQRT', ['register', 0x1100, 10], [['register', 0x1100, 10]]],
    ]]


def mutations():
    va = TEXT[0] + 51
    row = sample(va)
    for n in range(1 << 16):
        data = n.to_bytes(2, 'big')
        if data != ENCODING:
            yield row, data, b''
    for data in (None, ENCODING[:1], b'\x9b' + ENCODING, b'\x66' + ENCODING,
                 ENCODING + b'\x00', bytearray(ENCODING)):
        yield row, data, b''
    for widths in (None, b'\x04', b'\x00', [], bytearray()):
        yield row, ENCODING, widths
    for bad in (None, row[1:], row + [0], sample(TEXT[0] - 1), sample(TEXT[1] - 1), sample(True)):
        yield bad, ENCODING, b''
    for i, value in ((0, va + 1), (1, True), (1, 3), (2, 'SQRTSS'), (2, 'fsqrt'),
                     (3, row[3][::-1]), (3, row[3][1:]), (3, row[3] + row[3][:1]), (3, None)):
        bad = sample(va)
        bad[i] = value
        yield bad, ENCODING, b''
    for i in (0, 1):
        for field, replacement in ((0, 'FLOAT_NEG'), (1, None), (2, []), (2, row[3][i][2] * 2)):
            bad = sample(va)
            bad[3][i][field] = replacement
            yield bad, ENCODING, b''
        for dest in (True, False):
            for field, replacement in ((0, 'unique'), (0, 'ram'), (1, -1), (1, True), (2, 8), (2, True)):
                bad = sample(va)
                node = bad[3][i][1] if dest else bad[3][i][2][0]
                node[field] = replacement
                yield bad, ENCODING, b''
            bad = sample(va)
            node = bad[3][i][1] if dest else bad[3][i][2][0]
            node[1] += 16 if i else 4
            yield bad, ENCODING, b''


def negatives():
    for va in (TEXT[0], TEXT[1] - 2):
        sqrt_shape.check(sample(va), ENCODING, b'')
    for count, args in enumerate(mutations(), 1):
        try:
            sqrt_shape.lower(*args)
        except Refuse:
            continue
        raise AssertionError(('unexpected acceptance', args))
    print('accepted both legal extent boundaries; rejected synthetic mutations', count)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('run without -O')
    census()
    negatives()
