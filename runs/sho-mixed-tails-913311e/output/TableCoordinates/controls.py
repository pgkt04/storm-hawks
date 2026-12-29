"""Invented static records only. Mutations never issue or evaluate any operation."""
from dataclasses import replace
from pathlib import Path
from struct import pack
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from coordinates import Row, Table, forms, extract, check_bytes, encode, need


def fixture():
    patterns = forms(4, 0x2100, 0x1140)
    entries = [(0x1100, 'CMP', '83f905'), (0x1103, 'POP', '5b'),
               (0x1104, 'JA', '773a'), (0x1106, 'JMP', 'ff248d00210000')]
    return [Row(pc, 0x1100, 'synthetic', 0x1100, bytes.fromhex(raw), name,
                len(patterns[name][1]), *patterns[name]) for pc, name, raw in entries]


arms = (0x1110,0x1120,0x1110,0x1130,0x1120,0x1130)
expected = Table(0x1106,0x1100,0x1100,0x1104,0x1140,4,0x2100,arms)
starts = dict.fromkeys((*arms,0x1140),0x1100)


def cells(va, n):
    need((va,n) == (0x2100,24), 'extent')
    return pack('<6I', *arms)


def reject(reason, fn, *args):
    try:
        fn(*args)
    except ValueError as err:
        need(str(err) == reason, f'unexpected rejection {err}')
        print('rejected:', reason)
    else:
        raise AssertionError(reason)


need(extract(fixture(),starts,cells) == expected, 'positive fixture')
for i, changes, reason in [
    (0,dict(raw=b'\x83\xf9\x04'),'register or bound'),
    (0,dict(raw=b'\x83\xf8\x05'),'register or bound'),
    (1,dict(raw=b'\x59'),'POP contact'),
    (1,dict(tape='04'),'typed POP'),
    (2,dict(origin=0x1104),'guard contact'),
    (2,dict(raw=b'\x76\x3a'),'JA shape'),
    (2,dict(raw=b'\x77\x2a'),'typed JA'),
    (3,dict(tape='08'),'typed JMP'),
    (3,dict(raw=bytes.fromhex('ff244d00210000')),'FF24 shape'),
    (3,dict(raw=bytes.fromhex('ff248d04210000')),'typed JMP')]:
    rows = fixture()
    rows[i] = replace(rows[i],**changes)
    reject(reason,extract,rows,starts,cells)
rows = fixture()
rows[0].ops[1][2][1][1] = 6
reject('typed CMP',extract,rows,starts,cells)
rows = fixture()
rows[3].ops[3][2][0][1] += 1
reject('typed JMP',extract,rows,starts,cells)
reject('foreign or non-start literal',extract,fixture(),starts | {0x1140:0x1120},cells)
reject('foreign or non-start literal',extract,fixture(),starts,lambda va,n:pack('<6I',*arms[:-1],0x1131))
for wrong in (tuple(dict.fromkeys(arms)), tuple(sorted(arms)), arms[::-1], arms[:-1]+(arms[0],)):
    reject('ordered tables.tsv',check_bytes,encode([replace(expected,targets=wrong)]),encode([expected]))
