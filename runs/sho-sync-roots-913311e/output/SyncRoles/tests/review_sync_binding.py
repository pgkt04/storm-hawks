"""Reciprocal static review of the peer's pure admission/case-key predicates only."""
from hashlib import sha256
from pathlib import Path
import json
import runpy
import sys


def verify(test, label):
    if not test:
        raise ValueError(label)


def review(path, seal):
    verify(sha256(path.read_bytes()).hexdigest() == seal, 'unexpected peer code')
    peer = runpy.run_path(str(path))
    selection, guard = peer['selection'],peer['no_interior_keys']
    verify(peer['W35_SEALS'] == ('11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51',
                                  '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95'), 'W35 seals')
    manifest = Path('runs/sho-sync-roots-913311e/checks/combined.tsv').read_bytes()
    verify(sha256(manifest).hexdigest() == '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2', 'manifest')
    header,*lines = manifest.splitlines(keepends=True)
    for mask in range(16):
        sample = b''.join(line for i,line in enumerate(lines) if mask&(1<<i))
        verify(''.join(x.tsv() for x in selection(header+sample)).encode() == sample, 'signed subset')
    refused = 0
    for push_length in (0,27):
        # Invented addresses. Make the only nonsensitive keys adjacent, on
        # opposite sides, then sweep every byte with an independent key/default.
        start = 500
        resume = start+21
        save = resume+push_length
        end = save+21
        by_key = {3:start,9:resume}
        if push_length:
            by_key[14] = save
        cases = [by_key.get(i,end if i%2 else start-1) for i in range(20)]
        guard(cases,end,start,end,by_key)
        for dest in range(start,end):
            for key in (None,0,19):
                changed = cases.copy()
                if key is not None:
                    changed[key] = dest
                try:
                    guard(changed,dest if key is None else end,start,end,by_key)
                except ValueError:
                    refused += 1
                else:
                    raise ValueError('foreign case or default entered authenticated chain')
    verify(refused == 333,'sweep cardinality')
    print(json.dumps(dict(peer=seal,synthetic_foreign_destinations_refused=refused,ordered_subsets=16,authority='none'),sort_keys=True))


if __name__ == '__main__':
    review(Path(sys.argv[1]),sys.argv[2])
