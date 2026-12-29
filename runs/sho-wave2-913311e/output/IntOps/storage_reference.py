"""Display typed helper sites from pinned inert JSON and independent math examples."""
import hashlib
import json
from pathlib import Path
import sys


PILOT = '375b12ee2155443c03331e52261a9dd3e1dcbeadc42a7165da96a640c4b0e997'
OPS = {'INT_ZEXT', 'INT_SEXT', 'INT_MULT', 'SUBPIECE', 'INT_NOTEQUAL'}


def main(path):
    raw = Path(path).read_bytes()
    if hashlib.sha256(raw).hexdigest() != PILOT:
        raise SystemExit('unexpected pilot digest')
    instructions = json.loads(raw)['units'][0]['instructions']
    for ins in instructions:
        for i, op in enumerate(ins['ops']):
            name = op['op']
            if name not in OPS:
                continue
            inputs = op['inputs']
            out_type = f"u{8 * op['out'][2]}"
            operands = ','.join(f'u{n[2] * 8}' for n in inputs)
            template_args = out_type
            if name in {'INT_MULT', 'INT_NOTEQUAL'}:
                template_args = f'u{inputs[0][2] * 8}'
            elif name == 'SUBPIECE':
                template_args += f',{int(inputs[1][1],16)}'
                operands = f'u{inputs[0][2] * 8}'
            print(f"{ins['va']}:{i} {name.lower()}<{template_args}>({operands})->{out_type}")
    # Pure integer identities, not execution of the listed operations. Only the
    # first two signed operands belong to the preceding zero-extended domain.
    for x in (0, 65535, -1, 2147483647, -2147483648):
        exact = x * 260
        stored = exact % (1 << 64)
        high, low = divmod(stored, 1 << 32)
        loss = int(not -(1 << 31) <= exact < (1 << 31))
        print(f'{x:12} * 260 = {exact:15}; bits={stored:016x}; '
              f'hi:lo={high:08x}:{low:08x}; signed32_loss={loss}')


if __name__ == '__main__':
    main(sys.argv[1])
