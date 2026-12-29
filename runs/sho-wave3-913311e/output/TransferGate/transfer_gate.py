"""Check W2 near-transfer p-code against PE32 bytes. Static shape check, not execution."""

import argparse
from collections import Counter
import csv
from dataclasses import asdict, dataclass
import gzip
import json
from pathlib import Path
import struct


MASK = 0xffffffff
ESP = ['register', 0x10, 4]
EIP = ['register', 0x284, 4]
RAM = ['space', 'ram', 0]
FOUR = ['const', 4, 4]


class Mismatch(ValueError):
    """A declared instruction, operand or effect disagrees with the required shape."""


class Unknown(ValueError):
    """No supported near-transfer encoding. Not a positive result."""


def require(condition, reason):
    if not condition:
        raise Mismatch(reason)


@dataclass(frozen=True)
class Fact:
    site_va: int
    form: str
    next_va: int  # sequential address, NOT an asserted successor
    esp_delta: int
    direct_target: int | None = None
    pushed_return: int | None = None
    cleanup: int | None = None


def valid_node(node):
    if type(node) is not list or len(node) != 3:
        return False
    space, offset, size = node
    if type(size) is not int:
        return False
    if space == 'space':
        return offset == 'ram' and size == 0
    return (space in ('const', 'register', 'unique', 'ram') and size == 4
            and type(offset) is int and 0 <= offset <= MASK)


class Shape:
    """Match every operation in order, binding instruction-local temporaries by producer."""

    def __init__(self, ops):
        require(type(ops) is list, 'ops not a list')
        for i, op in enumerate(ops):
            require(type(op) is list and len(op) == 3 and type(op[0]) is str
                    and (op[1] is None or valid_node(op[1])) and type(op[2]) is list
                    and all(valid_node(x) for x in op[2]), f'op {i}: structure or width')
        self.ops = ops
        self.pos = 0
        self.temps = []

    def take(self, name):
        i = self.pos
        require(i < len(self.ops) and self.ops[i][0] == name, f'op {i}: expected {name}')
        self.pos += 1
        return self.ops[i][1:]

    def fixed(self, name, dest, *sources):
        out, args = self.take(name)
        require(out == dest and args == list(sources), f'op {self.pos-1}: {name} operands')

    def temporary(self, name, *sources):
        out, args = self.take(name)
        require(out is not None and out[0] == 'unique' and out[1] <= MASK - 3
                and all(abs(out[1] - t) >= 4 for t in self.temps), f'{name}: unique result')
        require(args == list(sources), f'{name}: sources')
        self.temps.append(out[1])
        return out

    def effective_address(self, terms):
        # Any ADD tree over the exact encoded terms is fine; no lost or extra terms.
        while len(terms) > 1:
            require(self.pos < len(self.ops), 'missing address sum')
            args = self.ops[self.pos][2]
            require(len(args) == 2, 'address sum arity')
            for operand in args:
                require(operand in terms, 'address sum operand')
                terms.remove(operand)
            terms.append(self.temporary('INT_ADD', *args))
        return self.temporary('LOAD', RAM, terms[0])


def register(number):
    return ['register', 4 * number, 4]


def indirect_operand(data, shape):
    """Match FF /2 or /4, with 32-bit ModR/M and optional SIB. No target lookup."""
    require(len(data) >= 2, 'missing ModR/M')
    mod, rm = data[1] >> 6, data[1] & 7
    group = (data[1] >> 3) & 7
    if group not in (2, 4):
        raise Unknown('not a near FF transfer')
    mnemonic = 'CALL' if group == 2 else 'JMP'
    if mod == 3:
        require(len(data) == 2, 'register transfer length')
        return mnemonic, 'register', register(rm)

    pos = 2
    base, index, scale = rm, 4, 1
    if rm == 4:
        require(len(data) > pos, 'missing SIB')
        sib = data[pos]
        base, index, scale = sib & 7, (sib >> 3) & 7, 1 << (sib >> 6)
        pos += 1
    no_base = mod == 0 and base == 5
    disp_size = 4 if no_base or mod == 2 else int(mod == 1)
    require(len(data) == pos + disp_size, 'address displacement length')
    disp = int.from_bytes(data[pos:], 'little', signed=True) & MASK
    if no_base and index == 4:
        return mnemonic, 'absolute', ['ram', disp, 4]
    terms = [] if no_base else [register(base)]
    if index != 4:
        x = register(index)
        if scale != 1:
            x = shape.temporary('INT_MULT', x, ['const', scale, 4])
        terms.append(x)
    if disp_size:
        terms.append(['const', disp, 4])
    mode = 'indexed' if index != 4 else ('stack' if base == 4 else 'base')
    return mnemonic, mode, shape.effective_address(terms)


def verify_transfer(row, data: bytes) -> Fact:
    """Verify one [va, length, mnemonic, ops] and exact bytes or raise Mismatch/Unknown."""
    require(type(row) is list and len(row) == 4, 'row shape')
    va, size, mnemonic, ops = row
    require(type(va) is int and 0 <= va <= MASK and type(size) is int
            and 1 <= size <= 15 and size == len(data), 'address or byte count')
    next_va = (va + size) & MASK
    code = data[0]
    shape = Shape(ops)
    if code in (0xc2, 0xc3) or data == b'\xf3\xc3':
        imm = code == 0xc2
        require(mnemonic == 'RET' and size == {0xc2: 3, 0xc3: 1, 0xf3: 2}[code], 'RET header')
        cleanup = int.from_bytes(data[1:], 'little') if imm else 0
        shape.fixed('LOAD', EIP, RAM, ESP)
        shape.fixed('INT_ADD', ESP, ESP, FOUR)
        if imm:
            shape.fixed('INT_ADD', ESP, ESP, ['const', cleanup, 4])
        shape.fixed('RETURN', None, EIP)
        form = 'RET.imm16' if imm else ('RET.f3' if code == 0xf3 else 'RET')
        fact = Fact(va, form, next_va, 4 + cleanup, cleanup=cleanup)
    else:
        indirect = code == 0xff
        if indirect:
            expected, mode, operand = indirect_operand(data, shape)
            target = None
        elif code in (0xe8, 0xe9, 0xeb):
            expected = 'CALL' if code == 0xe8 else 'JMP'
            require(size == (2 if code == 0xeb else 5), 'relative transfer length')
            mode = 'rel8' if size == 2 else 'rel32'
            target = (next_va + int.from_bytes(data[1:], 'little', signed=True)) & MASK
            operand = ['ram', target, 4]
        else:
            raise Unknown('unsupported opcode/prefix')
        require(mnemonic == expected, 'mnemonic')
        form = f'{expected}.{mode}'
        if expected == 'CALL':
            # Snapshot even an ESP-dependent destination before the push.
            if indirect:
                operand = shape.temporary('COPY', operand)
            shape.fixed('INT_SUB', ESP, ESP, FOUR)
            shape.fixed('STORE', None, RAM, ESP, ['const', next_va, 4])
            shape.fixed('CALLIND' if indirect else 'CALL', None, operand)
            fact = Fact(va, form, next_va, -4, target, next_va)
        else:
            shape.fixed('BRANCHIND' if indirect else 'BRANCH', None, operand)
            fact = Fact(va, form, next_va, 0, target)
    require(shape.pos == len(ops), 'extra operations')
    return fact


def candidate(mnemonic, data):
    # Do not treat e.g. INT3's internal CALLIND + RETURN as machine CALL/RET.
    return (mnemonic in ('CALL', 'JMP', 'RET') or data[0] in (0xe8, 0xe9, 0xeb, 0xc2, 0xc3)
            or data == b'\xf3\xc3' or (data[0] == 0xff and len(data) >= 2
                                     and (data[1] >> 3) & 7 in (2, 4)))


def text_bounds(image):
    image.seek(0x3c)
    image.seek(int.from_bytes(image.read(4), 'little'))
    header = image.read(24)
    require(header[:6] == b'PE\0\0L\x01', 'expected i386 PE')
    opt = image.read(struct.unpack_from('<H', header, 20)[0])
    require(opt[:2] == b'\x0b\x01', 'expected PE32')
    base, = struct.unpack_from('<I', opt, 28)
    name, length, rva, raw_length, offset = struct.unpack('<8sIIII', image.read(24))
    require(name.rstrip(b'\0') == b'.text' and length <= raw_length, 'expected file-backed .text first')
    return base + rva, base + rva + length, offset


def audit(indexed, image_path, bands):
    listing = indexed / 'sho.text.jsonl.gz'
    with Path(str(listing) + '.tsv').open(encoding='ascii') as f:
        index = {int(item['band_va'], 0): item for item in csv.DictReader(f, delimiter='\t')}
    counts, examples, problems, rows = Counter(), {}, [], {}
    require(len(set(bands)) == len(bands), 'duplicate band')
    with listing.open('rb') as gz, image_path.open('rb') as image:
        first, end, raw = text_bounds(image)
        for band in bands:
            require(band in index and band & 0xffff == 0, 'unindexed band')
            record = index[band]
            gz.seek(int(record['file_offset']))
            block = gzip.decompress(gz.read(int(record['compressed_bytes'])))
            begin = max(first, band)
            image.seek(raw + begin - first)
            page = image.read(min(end, band + 0x10000 + 14) - begin)
            count, previous_end = 0, begin
            for line in block.splitlines():
                row = json.loads(line)
                va, size, mnemonic, _ = row
                require(type(va) is int and type(size) is int and 1 <= size <= 15
                        and previous_end <= va < band + 0x10000 and va + size <= begin + len(page),
                        'out-of-band, overlapping, or truncated instruction')
                previous_end = va + size
                count += 1
                data = page[va-begin:va-begin+size]
                if not candidate(mnemonic, data):
                    continue
                try:
                    fact = verify_transfer(row, data)
                except (Mismatch, Unknown) as exc:
                    problems.append({'site': hex(va), 'bytes': data.hex(),
                                     'status': type(exc).__name__, 'reason': str(exc)})
                    continue
                counts[fact.form] += 1
                if fact.form not in examples:
                    examples[fact.form] = {'bytes': data.hex(), 'row': row, 'fact': asdict(fact)}
            require(count == int(record['instructions']), 'index row count disagreement')
            rows[hex(band)] = count
    require(counts or problems, 'no candidate transfers')
    return {'rows': rows, 'verified': sum(counts.values()), 'forms': dict(counts),
            'problems': problems, 'examples': examples}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--indexed', required=True, type=Path)
    parser.add_argument('--image', required=True, type=Path)
    parser.add_argument('--bands', required=True, nargs='+', type=lambda x: int(x, 0))
    parser.add_argument('--report', required=True, type=Path)
    args = parser.parse_args()
    report = audit(args.indexed, args.image, args.bands)
    args.report.write_text(json.dumps(report, indent=2, sort_keys=True) + '\n', encoding='utf-8')
    print({key: report[key] for key in ('rows', 'forms', 'verified')})
    print('problems:', len(report['problems']), report['problems'][:3])
    return int(bool(report['problems']))


if __name__ == '__main__':
    raise SystemExit(main())
