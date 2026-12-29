"""List every CMPSB row of the pinned export with its recognition result. Static data only.

usage: python -I -B candidates.py REPO > candidates.tsv
Constants come from the preceding straight-line rows; an entry that jumps past them is not excluded.
"""
import collections
import gzip
import hashlib
import json
import sys
from pathlib import Path

REPO = Path(sys.argv[1]).resolve()
sys.path[:0] = [str(Path(__file__).resolve().parent), str(REPO / 'tools/lift/integer')]
from emit import BASE, IMAGE, Refuse, bounds
import repe_cmpsb

LISTING = 'f4fc3f8677684677b810f5429f6ecc7bbb9df4ddbd8a5c81eb20b76786fcb98d'
WINDOW = 12


def constant(history, register):
    """Value of the last write to register, when it is a full-width immediate."""
    for ops in reversed(history):
        for opcode, out, inputs in reversed(ops):
            if out and out[0] == 'register' and out[1] < register[1] + 4 and out[1] + out[2] > register[1]:
                if opcode == 'COPY' and out == register and inputs[0][0] == 'const':
                    return inputs[0][1]
                return None
    return None


def main():
    export = REPO / 'runs/sho-bringup-913311e/export'
    image = (REPO / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    path = export / 'indexed/sho.text.jsonl.gz'
    assert hashlib.sha256(image).hexdigest() == IMAGE
    with path.open('rb') as data:
        assert hashlib.file_digest(data, 'sha256').hexdigest() == LISTING
    spans = []
    with (export / 'functions.tsv').open(encoding='utf-8') as table:
        names = next(table).rstrip('\n').split('\t')
        for line in table:
            row = dict(zip(names, line.rstrip('\n').split('\t')))
            spans.extend((lo, hi, int(row['entry_va'], 16)) for lo, hi in bounds(row))
    spans = iter(sorted(spans))
    lo, hi, owner = next(spans)
    print('va\towner\tstatus\tcount\tright_edi\tleft_esi\tliteral_hex\tnul_terminated')
    history = collections.deque(maxlen=WINDOW)
    with gzip.open(path, 'rb') as rows:
        for line in rows:
            va = int(line[1:line.index(b',')])
            if b'"CMPSB' not in line:
                history.append((va, line))
                continue
            row = json.loads(line)
            while va >= hi:
                lo, hi, owner = next(spans)
            entry = owner if va >= lo else 0
            try:
                repe_cmpsb.lower(row, entry, image)
                status = 'recognized'
            except Refuse as refused:
                status = str(refused)
            straight = []
            follow = va
            for _, text in reversed(history):
                prior = json.loads(text)
                if (prior[0] + prior[1] != follow or
                        any(op[0].startswith(('CALL', 'BRANCH', 'CBRANCH', 'RETURN')) for op in prior[3])):
                    break
                follow = prior[0]
                straight.append(prior[3])
            straight.reverse()
            count, right, left = (constant(straight, r) for r in (repe_cmpsb.ECX, repe_cmpsb.EDI, repe_cmpsb.ESI))
            literal = b''
            if count and left and count <= 64 and BASE <= left <= BASE + len(image) - count:
                literal = image[left - BASE:left - BASE + count]
            shown = ['' if value is None else hex(value) for value in (count, right, left)]
            print(hex(va), hex(entry) if entry else '', status, *shown, literal.hex(),
                  int(literal.endswith(b'\0')) if literal else '', sep='\t')
            history.append((va, line))


if __name__ == '__main__':
    main()
