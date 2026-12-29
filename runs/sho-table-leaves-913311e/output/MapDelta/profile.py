"""Read-only distribution of sealed W22/W23 owner profiles. Print LF TSV."""
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify_delta as gate


def main():
    raw = (gate.BASE / 'functions.tsv').read_bytes()
    if sha256(raw).hexdigest() != gate.W23_FUNCTIONS:
        raise ValueError('unsealed W23 functions')
    rows = raw.splitlines()
    projection = sha256(gate.FUNCTIONS+b'\n')
    if rows[0] != gate.GENERATED:
        raise ValueError('wrong generated header')
    totals = defaultdict(lambda: [0]*6)
    for row in rows[1:]:
        owner, insns, ops, stops = row.rsplit(b'\t',3)
        projection.update(owner+b'\n')
        entry, _, thunk, _, size, spans = owner.split(b'\t')
        block = totals[int(thunk), spans.count(b';')+1]
        block[0] += 1
        block[1] += int(spans.partition(b'-')[0],16) < int(entry,16)
        block[2] += int(size)
        block[3] += int(insns)
        block[4] += int(ops)
        block[5] += int(stops)
    if projection.hexdigest() != gate.W22:
        raise ValueError('W22 owner projection mismatch')
    out = sys.stdout.buffer
    out.write(b'thunk\tranges_per_owner\towners\tstart_before_entry\tbody_bytes\tinstructions\tops\tstops\n')
    for group, block in sorted(totals.items()):
        out.write(('\t'.join(map(str, (*group,*block)))+'\n').encode('ascii'))


if __name__ == '__main__':
    main()
