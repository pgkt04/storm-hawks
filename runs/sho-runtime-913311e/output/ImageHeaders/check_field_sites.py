"""Static join of ImageHeaders' six PE scalar records with W5's indexed p-code."""

from hashlib import sha256
import gzip
import io
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from image_headers import fields


# W5 indexed/sho.text.jsonl.gz.tsv: only the 0x00690000 gzip member.
MEMBER_OFFSET, MEMBER_SIZE = 21144641, 495325
MEMBER_SHA256 = '59d7146b1d50739bb2ef623934b5014c6ec1a1d6abb2dd3958dd46e8145c1856'


def require(condition, message):
    if not condition:
        raise ValueError(message)


def check(indexed_gzip, image):
    table = fields(image)
    with indexed_gzip.open('rb') as f:
        f.seek(MEMBER_OFFSET)
        member = f.read(MEMBER_SIZE)
    require(sha256(member).hexdigest() == MEMBER_SHA256, 'wrong W5 indexed member')
    wanted = {field.pc for field in table}
    rows = {}
    with gzip.GzipFile(fileobj=io.BytesIO(member)) as zipped:
        for line in zipped:
            # The pinned member is sorted by site. Decode only our six rows.
            pc = int(line[1:line.index(b',')])
            if pc > table[-1].pc:
                break
            if pc in wanted:
                rows[pc] = json.loads(line)
    require(rows.keys() == wanted, 'missing W5 instruction')
    summaries = []
    eax = ['register', 0, 4]
    pe_offset = table[1].value
    for i, (field, mnemonic) in enumerate(zip(table, ('CMP', 'MOV', 'CMP', 'MOVZX', 'CMP', 'CMP'), strict=True)):
        _, _, form, ops = rows[field.pc]
        require(form == mnemonic, 'mnemonic mismatch')
        direct = [src for _, _, sources in ops for src in sources if src[0] == 'ram']
        loads = [op for op in ops if op[0] == 'LOAD']
        require(not any(op == 'STORE' or (dst and dst[0] == 'ram') for op, dst, _ in ops), 'contains a store')
        if i < 2:
            require(not loads and direct == [['ram', field.va, len(field.raw)]], 'wrong absolute operand')
            if i == 1:
                require(ops == [['COPY', eax, direct]], 'e_lfanew is not loaded into EAX')
            expression = f'absolute:{field.va:#x}'
        else:
            require(not direct and len(loads) == 1 and ops[1] == loads[0], 'expected one computed load')
            op, ea, args = ops[0]
            displacement = field.va - pe_offset
            require(op == 'INT_ADD' and ea[0] == 'unique' and ea[2] == 4
                    and args == [eax, ['const', displacement, 4]], 'wrong EA expression')
            require(loads[0][1][2] == len(field.raw) and loads[0][2] == [['space', 'ram', 0], ea],
                    'wrong load width or address')
            expression = f'EAX+{displacement:#x}'
        summaries.append(f'{field.pc:#x}\t{mnemonic}\t{expression}\t{len(field.raw)}\t{field.va:#x}')
    return '\n'.join(['site\tmnemonic\toperand\twidth\tva', *summaries])


if __name__ == '__main__':
    import argparse
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('indexed_gzip', type=Path)
    p.add_argument('image', type=Path)
    a = p.parse_args()
    print(check(a.indexed_gzip, a.image.read_bytes()))
