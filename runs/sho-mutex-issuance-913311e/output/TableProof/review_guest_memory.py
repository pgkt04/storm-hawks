"""Verify and compose independently supplied GuestMemory diffs in memory only."""
import argparse
import hashlib
import re
from pathlib import Path


HEADER = b'@@ -(\\d+)(?:,(\\d+))? \\+(\\d+)(?:,(\\d+))? @@(?: .*)?'
TARGET = b'tools/lift/guest_memory.hpp'


def require(condition, why):
    if not condition:
        raise ValueError(why)


def pinned(path, expected):
    blob = Path(path).read_bytes()
    digest = hashlib.sha256(blob).hexdigest()
    require(digest == expected, f'{path}: sha256 {digest} != {expected}')
    require(blob.endswith(b'\n') and b'\r' not in blob, f'{path}: expected LF')
    return blob.splitlines(keepends=True)


def changes(source, diff, path):
    require(diff[:2] == [b'--- a/' + TARGET + b'\n', b'+++ b/' + TARGET + b'\n'], f'{path}: target')
    i, delta = 2, 0
    while i < len(diff):
        m = re.fullmatch(HEADER, diff[i].removesuffix(b'\n'))
        require(m, f'{path}: hunk header line {i+1}')
        old, n, new, count = (int(x or b'1') for x in m.groups())
        start = old - (n != 0)
        require(new - (count != 0) == start + delta, f'{path}: bad hunk offsets')
        cursor, written, edit, replacement = start, 0, None, []
        i += 1
        while i < len(diff) and not diff[i].startswith(b'@@ '):
            op, row = diff[i][:1], diff[i][1:]
            require(op in (b' ', b'-', b'+'), f'{path}: malformed line {i+1}')
            if op == b' ' and edit is not None:
                yield edit, cursor, replacement
                edit, replacement = None, []
            elif op != b' ' and edit is None:
                edit = cursor
            if op != b'+':
                require(0 <= cursor < len(source) and source[cursor] == row, f'{path}: preimage line {cursor+1}')
                cursor += 1
            if op != b'-':
                written += 1
                if op == b'+':
                    replacement.append(row)
            i += 1
        if edit is not None:
            yield edit, cursor, replacement
        require(cursor == start+n and written == count, f'{path}: malformed hunk counts')
        delta += count-n


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', required=True, nargs=2, metavar=('SHA256', 'FILE'))
    parser.add_argument('--patch', required=True, nargs=2, action='append', metavar=('SHA256', 'FILE'))
    args = parser.parse_args()
    source = pinned(args.base[1], args.base[0])
    print(f'base {args.base[0]}')
    edits = []
    for sha, path in args.patch:
        selected = list(changes(source, pinned(path, sha), path))
        require(selected, f'{path}: empty diff')
        edits.extend(selected)
        print(f'patch {sha} | {len(selected)} change blocks | {Path(path).name}')
    fingerprint = hashlib.sha256()
    cursor, previous = 0, -1
    for first, last, new in sorted(edits, key=lambda e: (e[0], e[1])):
        require(first >= cursor and first != previous, f'overlapping edits at source index {first}')
        for line in source[cursor:first]:
            fingerprint.update(line)
        for line in new:
            fingerprint.update(line)
        cursor, previous = last, first
    for line in source[cursor:]:
        fingerprint.update(line)
    print(f'combined {fingerprint.hexdigest()} | {len(edits)} disjoint change blocks')


if __name__ == '__main__':
    main()
