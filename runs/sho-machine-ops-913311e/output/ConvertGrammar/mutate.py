"""Damage every admitted record one field at a time; each variant must be refused. Structural matching only."""
import copy, json, sys
from collections import Counter
from pathlib import Path
O = Path(__file__).resolve().parent
R = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
sys.path[:0] = [str(O), str(R / 'tools/lift/integer'), str(R / 'tools/lift/whole')]
import convert_shape as convert
from emit import Refuse

PC, PAD = 0x401000, bytes(0x1000)
tried, survived = Counter(), []

def attack(kind, row, raw, side, note=''):
    tried[kind] += 1
    try:
        convert.decode([PC, len(raw), row[2], row[3]], PAD + raw, side)
    except Refuse:
        return
    survived.append([kind, hex(row[0]), raw.hex(), note])

rows = [r for r in json.loads((O / 'rows.json').read_text()) if r[0][2] in convert.FORMS]
for row, raw, side in rows:
    raw, side = bytes.fromhex(raw), bytes.fromhex(side)
    convert.decode([PC, len(raw), row[2], row[3]], PAD + raw, side)   # unedited control
    for i in range(8 * len(raw)):
        bad = bytearray(raw)
        bad[i // 8] ^= 1 << i % 8
        attack('encoding-bit', row, bytes(bad), side, i)
    for prefix in b'\x26\x2e\x36\x3e\x64\x65\x66\x67\xf0\xf2\xf3\x48':
        attack('extra-prefix', row, bytes([prefix]) + raw, side)
        attack('inner-prefix', row, raw[:1] + bytes([prefix]) + raw[1:], side)
    for other in ([], [4, 4], [8], [2], [0]):
        if bytes(other) != side:
            attack('sidecar', row, raw, bytes(other))
    other = next(iter(convert.FORMS - {row[2]}))
    attack('form', [row[0], row[1], other, row[3]], raw, side)
    for i, (code, out, args) in enumerate(row[3]):
        for n in range(1 + len(args)):
            for field, values in ((0, ('register', 'unique', 'const', 'ram')), (1, (1, 4, -4, 64)), (2, (1, 2, 8, 10, 16))):
                for value in values:
                    if field == 1 and args[n - 1][0] == 'space' and n:
                        value = 'io'
                    ops = json.loads(json.dumps(row[3]))      # no shared nodes
                    node = ops[i][1] if not n else ops[i][2][n - 1]
                    new = node[1] + value if field == 1 and value != 'io' else value
                    if new != node[field]:
                        node[field] = new
                        attack('node', [*row[:3], ops], raw, side, [i, n, field, value])
        attack('drop', [*row[:3], row[3][:i] + row[3][i + 1:]], raw, side)
        attack('repeat', [*row[:3], row[3][:i + 1] + row[3][i:]], raw, side)
        for name in ('INT2FLOAT', 'TRUNC', 'FLOAT2FLOAT', 'ROUND', 'COPY', 'INT_SUB', 'STORE'):
            if name != code:
                ops = copy.deepcopy(row[3])
                ops[i][0] = name
                attack('opcode', [*row[:3], ops], raw, side)
print(json.dumps({'records': len(rows), 'tried': tried, 'survived': len(survived), 'examples': survived[:10]}, indent=1))
sys.exit(bool(survived))
