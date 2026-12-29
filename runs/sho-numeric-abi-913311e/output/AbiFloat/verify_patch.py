"""Read-only patch receipt: validate pinned inputs, exact hunk locations and resulting hashes."""
import argparse
import hashlib
from pathlib import Path
import re

HERE = Path(__file__).resolve().parent
PATCH = 'd40a5d1b503369c1125e237325d3eea82aa3c635ad99fcad0435775e07a55547'
TEST = '00f5581bd1ab5e0377bb7cf41e549e82752cc24f61e851a8c5ba4b63e1c6111a'
TARGETS = {
    'tools/lift/whole/x87_unit.hpp': (
        '4b58de0eb4429a480187e265a92ae8dc7b78847124711dac40876171090c6ceb',
        'dd7df236fdd066d23f53c853b2ca50927e19eb2f16605c6513af52fec550434f'),
    'tools/lift/whole/service.cpp': (
        'f54131824a266650ea7e52e956f7a29f78b50fee8ab9fd06b1f15899cc29f469',
        'f1ec7d42deb1fd30b6c2c2c9ff4d24891ca12f754ba28d797b7edb6f4977e701'),
}
HUNK = re.compile(rb'@@ -(\d+),(\d+) \+(\d+),(\d+) @@[^\n]*\n')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def check_hash(data, expected, name):
    actual = hashlib.sha256(data).hexdigest()
    require(actual == expected, f'{name}: expected {expected}, got {actual}')


def materialize(lines, i, original, path):
    header = [f'--- a/{path}\n'.encode(), f'+++ b/{path}\n'.encode()]
    require(lines[i:i+2] == header, f'unexpected patch target for {path}')
    i += 2
    src = original.splitlines(keepends=True)
    result, pos, hunks = [], 0, 0
    while i < len(lines) and lines[i].startswith(b'@@ '):
        match = HUNK.fullmatch(lines[i])
        require(match, f'invalid hunk header for {path}')
        old, removed, new, added = map(int, match.groups())
        require(pos <= old - 1 <= len(src), f'hunk outside {path}')
        result.extend(src[pos:old-1])
        pos = old - 1
        require(new - 1 == len(result), f'wrong destination offset in {path}')
        hunks += 1
        i += 1
        while (pos < old - 1 + removed or len(result) < new - 1 + added) and i < len(lines):
            row = lines[i]
            marker, text = row[:1], row[1:]
            require(marker in (b' ', b'-', b'+'), f'bad hunk body in {path}')
            if marker != b'+':
                require(pos < len(src) and text == src[pos], f'line mismatch in {path}:{pos+1}')
                pos += 1
            if marker != b'-':
                result.append(text)
            i += 1
        require(pos == old - 1 + removed and len(result) == new - 1 + added, f'bad hunk counts in {path}')
    require(hunks, f'empty patch for {path}')
    result.extend(src[pos:])
    return i, b''.join(result), hunks


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path.cwd(), help='unaltered checkout')
    args = parser.parse_args()
    patch = (HERE / 'scalar_return.patch').read_bytes()
    check_hash(patch, PATCH, 'patch')
    check_hash((HERE / 'tests/lift/whole/test_AbiFloat.cpp').read_bytes(), TEST, 'synthetic test')
    rows, pos = patch.splitlines(keepends=True), 0
    for path, (before, after) in TARGETS.items():
        source = (args.root / path).read_bytes()
        check_hash(source, before, path)
        pos, staged, hunks = materialize(rows, pos, source, path)
        check_hash(staged, after, path + ' (standalone patch only)')
        print(f'{path}: {hunks} hunks, {before} -> {after}')
    require(pos == len(rows), 'trailing patch contents')
    print('OK: standalone patch applies in memory; test pinned; no writes/build/execution.')


if __name__ == '__main__':
    main()
