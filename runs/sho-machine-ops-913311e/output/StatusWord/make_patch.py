"""Build and check StatusWord.patch. Text processing only; writes beside this file."""
import csv
import difflib
import hashlib
import re
from collections import Counter
from pathlib import Path

REPO = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
HERE = Path(__file__).resolve().parent
FILES = ('tools/lift/fp_status.hpp', 'tools/lift/whole/x87_unit.hpp', 'tools/lift/whole/service.cpp')


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def hunks(patch):
    """{path: [(old start, old lines, new lines)]} of a unified patch."""
    found, path = {}, None
    for line in patch.splitlines(keepends=True):
        if line.startswith('--- a/'):
            path = line[6:].split('\t')[0].strip()
        elif line.startswith('+++ '):
            continue
        elif m := re.match(r'@@ -(\d+)', line):
            found.setdefault(path, []).append((int(m[1]), [], []))
        elif path and found.get(path):
            _, old, new = found[path][-1]
            text = line[1:] if line[0] in ' -+' else line
            if line[0] != '+':
                old.append(text)
            if line[0] != '-':
                new.append(text)
    return found


def apply(lines, edits):
    out, at = [], 0
    for start, old, new in sorted(edits):
        assert start - 1 >= at, 'overlapping hunks'
        assert lines[start - 1:start - 1 + len(old)] == old, f'context mismatch at {start}'
        out += lines[at:start - 1] + new
        at = start - 1 + len(old)
    return out + lines[at:]


patch = ''
for name in FILES:
    old, new = ((root / name).read_bytes().decode('ascii').splitlines(keepends=True)
                for root in (REPO, HERE / 'patched'))
    patch += ''.join(difflib.unified_diff(old, new, 'a/' + name, 'b/' + name))
(HERE / 'StatusWord.patch').write_bytes(patch.encode('ascii'))

mine = hunks(patch)
for name in FILES:
    base = (REPO / name).read_bytes().decode('ascii').splitlines(keepends=True)
    assert ''.join(apply(base, mine[name])).encode() == (HERE / 'patched' / name).read_bytes()
print('patch reproduces patched/:', {n: len(h) for n, h in mine.items()})

peer = HERE.parent / 'CompareX87/x87_compare.patch'
theirs = hunks(peer.read_bytes().decode('ascii').replace('\r\n', '\n'))
assert not {n for n in theirs if n in FILES} - {FILES[1]}, 'peer edits another StatusWord file'
base = (REPO / FILES[1]).read_bytes().decode('ascii').splitlines(keepends=True)
both = apply(base, mine[FILES[1]] + theirs[FILES[1]])
print('disjoint with', peer.name, sha(peer), 'combined lines', len(both))
print('combined sha256', hashlib.sha256(''.join(both).encode()).hexdigest())

# Independent check of StatusShape's one graph: literal ledger/source/byte matching.
W14 = REPO / 'runs/sho-crt-edges-913311e/generated'
image = (REPO / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
with (W14 / 'sites.tsv').open(encoding='ascii') as f:
    sites = {int(r['va'], 16): r for r in csv.DictReader(f, delimiter='\t') if 'STSW' in r['mnemonic']}
graphs, seen = Counter(), set()
for band in (W14 / 'bands').glob('*.cpp'):
    for m in re.finditer(r'return stop\((0x[0-9a-f]+|\d+),"(F\w*STSW)","([^"]*)"\); // (.*)', band.read_text('ascii')):
        va = int(m[1], 0)
        assert va not in seen
        seen.add(va)
        graphs[m[2], m[3], m[4], image[va - 0x400000:va - 0x400000 + 2].hex(), sites[va]['size']] += 1
assert seen == sites.keys()
print('sites.tsv', sha(W14 / 'sites.tsv'), 'image', hashlib.sha256(image).hexdigest(), len(sites))
for graph, n in graphs.items():
    print(n, *graph)
print('orphans', sorted(hex(va) for va, r in sites.items() if not r['owner']))
for name in ('StatusWord.patch', 'test_StatusWord.cpp', *('patched/' + n for n in FILES)):
    print(sha(HERE / name), name)
print(sha(HERE.parent / 'StatusShape/status_shape.py'), 'StatusShape/status_shape.py')
