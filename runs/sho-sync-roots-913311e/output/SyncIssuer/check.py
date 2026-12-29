"""Static unified diff preimages and output hashes. Never writes the checkout."""
from hashlib import sha256
from pathlib import Path
import re

out = Path(__file__).parent
for name, expected in (
    ('anon_mutex', '2755e69e1e6324cf66d43bde5aef6cdb187fcf333cd15b89b7aff1078caa79b7'),
    ('mutex_guest', '7129db0a284d20032eded36484881fb04c9c9743f80c05c13aa32b73499ef90b'),
):
    src = Path('tools/lift/whole') / f'{name}.hpp'
    blob = src.read_bytes()
    assert sha256(blob).hexdigest() == expected
    lines = blob.splitlines(keepends=True)
    patch = (out / f'{src.as_posix()}.patch').read_bytes()
    print(name, 'patch', sha256(patch).hexdigest())
    parts = re.split(rb'^@@ -(\d+),(\d+) \+(\d+),(\d+) @@\n', patch, flags=re.M)
    assert len(parts) > 1 and parts[0] == f'--- a/{src.as_posix()}\n+++ b/{src.as_posix()}\n'.encode()
    at = 0
    result = []
    for i in range(1, len(parts), 5):
        first, n, dest, m = map(int, parts[i:i+4])
        hunk = parts[i+4].splitlines(keepends=True)
        assert all(line[:1] in (b' ', b'-', b'+') for line in hunk)
        old = [line[1:] for line in hunk if line[:1] != b'+']
        new = [line[1:] for line in hunk if line[:1] != b'-']
        print('  offset', first, dest, 'actual counts', len(old), len(new))
        assert at <= first-1 and lines[first-1:first-1+len(old)] == old
        result.extend(lines[at:first-1])
        assert len(result) == dest-1 and (n, m) == (len(old), len(new))
        result.extend(new)
        at = first-1+n
    result.extend(lines[at:])
    print(name, 'in memory', sha256(b''.join(result)).hexdigest())
