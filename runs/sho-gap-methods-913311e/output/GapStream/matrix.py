"""Independent finite subset/focus matrix on invented, inert record shapes only."""
import copy
from hashlib import sha256
import importlib.util
import itertools
import json
from pathlib import Path
from tempfile import TemporaryDirectory


HERE = Path(__file__).resolve().parent
SCRATCH = HERE.parent.parent / 'logs/GapStream'
BASE = 0x400000
A, B, C = [BASE + i for i in (8, 16, 24)]
HEADER = b'entry\tranges\n'


def sha(blob):
    return sha256(blob).hexdigest()


def jsonl(value):
    return json.dumps(value, separators=(',', ':')).encode('ascii') + b'\n'


def main():
    spec = importlib.util.spec_from_file_location('gap_packets', HERE / 'tools/lift/gap_packets.py')
    reader = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(reader)
    # These bytes are arbitrary markers. They are never decoded, evaluated or executed.
    raw_image = bytearray(range(64))
    for n, owner in enumerate((A, A, B, C)):
        raw_image[40 + n*4:44 + n*4] = owner.to_bytes(4, 'little')
    image = bytes(raw_image)
    seeds = ('entry\tlimit\tgap\tend\tcells\n'
             f'{A:#x}\t{B:#x}\t{A:#x}\t{C:#x}\t{BASE+40:#x},{BASE+44:#x}\n'
             f'{B:#x}\t{C:#x}\t{A:#x}\t{C:#x}\t{BASE+48:#x}\n'
             f'{C:#x}\t{C+4:#x}\t{C:#x}\t{C+4:#x}\t{BASE+52:#x}\n').encode('ascii')
    seq = [(A, A, 1), (A, A+3, 2), (B, B, 2), (C, C, 1)]
    rows = [[owner, [pc, size, 'LABEL', []], '', image[pc-BASE:pc-BASE+size].hex()]
            for owner, pc, size in seq]
    bodies = {hex(A): {'complete': True, 'contained': True, 'ranges': [[A, A+1], [A+3, A+5]]},
              hex(B): {'complete': True, 'contained': True, 'ranges': [[B, B+2]]},
              hex(C): {'complete': False, 'contained': False, 'ranges': [[C, C+1], [C+6, C+7]]}}
    roster = {A: b'0x400008\t00400008-00400008;0040000b-0040000c\n',
              B: b'0x400010\t00400010-00400011\n',
              C: b'0x400018\t00400018-00400018;0040001e-0040001e\n'}
    successes = 0
    rejections = []
    with TemporaryDirectory(dir=SCRATCH) as folder:
        root = Path(folder)
        trial = root / 'trial'
        trial.mkdir()

        def bind(packet=rows, body=bodies, seed=seeds, pe=image, idx_patch=None):
            packed = b''.join(map(jsonl, packet))
            reader.IMAGE_SHA = sha(pe)
            reader.SEEDS_SHA = sha(seed)
            reader.PACKETS_SHA = sha(packed)
            idx = dict(authorized=False, rollback_verified=True, gaps=reader.GAPS_SHA,
                       seeds=reader.SEEDS_SHA, packets=reader.PACKETS_SHA, image=reader.IMAGE_SHA,
                       held={}, bodies=body, rows=len(packet))
            idx.update(idx_patch or {})
            index_raw = jsonl(idx)
            reader.INDEX_SHA = sha(index_raw)
            (root / 'seeds.tsv').write_bytes(seed)
            (trial / 'index.json').write_bytes(index_raw)
            (trial / 'packets.jsonl').write_bytes(packed)

        def reject(label, proposal=HEADER, *, focus=None, pin=None, pe=image):
            try:
                reader.load(root, proposal, pin if pin is not None else sha(proposal), pe, focus=focus)
            except ValueError:
                rejections.append(label)
            else:
                raise AssertionError('accepted ' + label)

        bind()
        for n in (0, 1, 2):
            for sel in itertools.combinations((A, B), n):
                raw = HEADER + b''.join(roster[k] for k in sel)
                for focus in (None, A, B, C, BASE+60):
                    got = reader.load(root, raw, sha(raw), image, focus=focus)
                    want = tuple((pc, b'[%d,%d,"LABEL",[]]\n' % (pc, size), b'')
                                 for owner, pc, size in seq if owner in sel and (focus is None or owner == focus))
                    if type(got) is not tuple or got != want:
                        raise AssertionError((sel, focus))
                    successes += 1
        reject('held exact', HEADER + roster[C])
        reject('held prefix', HEADER + b'0x400018\t00400018-00400018\n')
        reject('single island', HEADER + b'0x400008\t0040000b-0040000c\n')
        reject('swallowed hole', HEADER + b'0x400008\t00400008-0040000c\n')
        reject('duplicate', HEADER + roster[B]*2)
        reject('reverse', HEADER + roster[B]+roster[A])
        reject('foreign focus type', HEADER, focus=False)
        reject('stale subset seal', HEADER + roster[A], pin=sha(HEADER))
        reject('CRLF', HEADER.replace(b'\n', b'\r\n'))
        reject('extra blank record', HEADER + b'\n')
        reject('missing final LF', HEADER.rstrip())
        reject('non-ASCII roster', HEADER + roster[A].replace(b';', b'\xff'))
        reject('normalization ambiguity', HEADER + roster[A].replace(b'0x400', b'0x0400'))
        bind(seed=seeds.replace(b'0x40002c', b'0x400030'))
        reject('resealed foreign alias', HEADER, focus=B)
        alien = copy.deepcopy(rows)
        alien[0][-1] = '00'
        bind(packet=alien)
        reject('resealed off-focus PE mismatch', HEADER + roster[B], focus=B)
        bad_bool = copy.deepcopy(rows)
        bad_bool[0][1][1] = True
        bind(packet=bad_bool)
        reject('resealed bool size', HEADER)
        bad_coverage = [rows[i] for i in (0, 2, 3)]
        bind(packet=bad_coverage)
        reject('resealed missing component', HEADER + roster[B], focus=B)
        bind(idx_patch={'rollback_verified': 1})
        reject('truthy rollback flag')
        bind(idx_patch={'authorized': True})
        reject('authorized index')
        bind(idx_patch={'packets': '0'*64})
        reject('stale index packet join')
    print(json.dumps({'accepted_subset_focus_projections': successes,
                      'distinct_rejected_controls': rejections}, indent=2))


if __name__ == '__main__':
    main()
