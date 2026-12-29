"""Read-only patch preimage/hunk check. Never writes reconstructed source."""
from hashlib import sha256
from pathlib import Path
import re
import sys

BASE = {
    'tools/lift/whole/anon_mutex.hpp': '2755e69e1e6324cf66d43bde5aef6cdb187fcf333cd15b89b7aff1078caa79b7',
    'tools/lift/whole/mutex_guest.hpp': '7129db0a284d20032eded36484881fb04c9c9743f80c05c13aa32b73499ef90b',
}
WATCH = 'd457f469b478d474974bb1c760c580b0bca1b97f728f55a3d0dfde1d3280822c'
HUNK = re.compile(rb'@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@(?: .*)?')


def digest(data):
    return sha256(data).hexdigest()


def require(value, message):
    if not value:
        raise ValueError(message)


def parse(raw):
    rows = raw.splitlines()
    i = 0
    while i < len(rows):
        require(rows[i].startswith(b'--- a/'), 'expected old header')
        name = rows[i][6:].decode('ascii')
        require(name in BASE and rows[i + 1] == b'+++ b/' + rows[i][6:], 'unexpected path: ' + name)
        i += 2
        hunks = []
        while i < len(rows) and not rows[i].startswith(b'--- a/'):
            m = HUNK.fullmatch(rows[i]); require(m, 'expected hunk: ' + repr(rows[i]))
            start, size, new_start, new_size = (int(s) if s is not None else 1 for s in m.groups())
            before, after = [], []
            i += 1
            while len(before) < size or len(after) < new_size:
                require(i < len(rows), 'premature end of hunk')
                row = rows[i]; i += 1
                require(row[:1] in (b' ', b'+', b'-'), 'invalid hunk row')
                if row[:1] != b'+': before.append(row[1:])
                if row[:1] != b'-': after.append(row[1:])
            require(len(before) == size and len(after) == new_size, 'bad hunk size')
            hunks.append((start - bool(size), before, new_start - bool(new_size), after))
        require(hunks, 'no hunks: ' + name)
        yield name, hunks


def transform(raw, hunks, reverse=False):
    require(raw.endswith(b'\n') and b'\r' not in raw, 'expected LF header')
    rows, out, cursor = raw.splitlines(), [], 0
    for a, old, b, new in hunks:
        if reverse: a, old, b, new = b, new, a, old
        require(cursor <= a <= len(rows) and rows[a:a+len(old)] == old, 'mismatching hunk preimage')
        out.extend(rows[cursor:a]); require(len(out) == b, 'mismatching result offset')
        out.extend(new); cursor = a + len(old)
    out.extend(rows[cursor:])
    return b'\n'.join(out) + b'\n'


def main():
    root = Path(sys.argv[1])
    require(digest((root / 'tools/lift/guest_memory.hpp').read_bytes()) == WATCH, 'watch baseline changed')
    seen = set()
    for filename in sys.argv[2:]:
        patch = Path(filename).read_bytes()
        print('patch', Path(filename).name, digest(patch))
        for name, hunks in parse(patch):
            require(name not in seen, 'multiple patches to same header')
            seen.add(name)
            source = (root / name).read_bytes()
            if digest(source) == BASE[name]:
                old, new = source, transform(source, hunks)
            else:
                new, old = source, transform(source, hunks, reverse=True)
            require(digest(old) == BASE[name] and transform(new, hunks, reverse=True) == old, 'wrong baseline')
            require(transform(old, hunks) == new and old != new, 'wrong result')
            print(name, len(hunks), digest(old), digest(new))
    require(seen == BASE.keys(), 'missing header patch')


if __name__ == '__main__':
    main()
