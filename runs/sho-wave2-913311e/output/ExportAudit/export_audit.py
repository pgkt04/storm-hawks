"""Read-only, one-pass structural audit of the Wave 2 instruction export."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import struct
import zlib


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INTEGER = '375b12ee2155443c03331e52261a9dd3e1dcbeadc42a7165da96a640c4b0e997'
X87 = '5d6165061336a39a21f9cdc94fd652b8a06ac41dc5d9055811c4ae472a8b6f8c'
LINE_LIMIT = 256 * 1024
TRANSFERS = {'CALL', 'CALLIND', 'BRANCH', 'BRANCHIND', 'CBRANCH', 'RETURN'}


class Rejected(ValueError):
    pass


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    data = Path(path).read_bytes()
    if digest(data) != expected:
        raise Rejected(f'{Path(path).name}: input SHA-256 mismatch')
    return data


def text_view(image):
    """The whole image is pinned before consulting the PE headers."""
    pe, = struct.unpack_from('<I', image, 0x3c)
    signature, cpu, sections, opt_size = struct.unpack_from('<4sHH12xH', image, pe)
    opt = pe + 24
    magic, base = struct.unpack_from('<H26xI', image, opt)
    if (signature, cpu, magic) != (b'PE\0\0', 0x14c, 0x10b):
        raise Rejected('expected i386 PE32')
    for i in range(sections):
        name, size, rva, raw_size, start, flags = struct.unpack_from(
            '<8sIIII12xI', image, opt + opt_size + i * 40)
        if name == b'.text\0\0\0':
            if not flags & 0x20000000 or not 0 < size <= raw_size <= len(image) - start:
                raise Rejected('expected an executable, file-backed logical .text')
            return base + rva, memoryview(image)[start:start + size]
    raise Rejected('missing .text')


def normalized_op(op):
    def node(v):
        return None if v is None else [v[0], int(v[1], 16), v[2]]

    inputs = [node(v) for v in op['inputs']]
    if op['op'] in ('LOAD', 'STORE'):
        if inputs[0][0] != 'const':
            raise Rejected('expected a pilot memory space ID')
        inputs[0] = ['space', op['space'], 0]
    return [op['op'], node(op['out']), inputs]


def pilot_rows(pilot, label, base, text):
    def check_bytes(start, end, expected):
        if not base <= start < end <= base + len(text):
            raise Rejected(f'{label}: pilot outside .text')
        if digest(text[start - base:end - base]) != expected:
            raise Rejected(f'{label}: PE byte mismatch at 0x{start:x}')

    if pilot['input']['sha256'] != IMAGE:
        raise Rejected(f'{label}: pilot image identity')
    for unit in pilot['units']:
        cursor, end = int(unit['start'], 16), int(unit['end_exclusive'], 16)
        check_bytes(cursor, end, unit['sha256'])
        for ins in unit['instructions']:
            va = int(ins['va'], 16)
            if va != cursor:
                raise Rejected(f'{label}: noncontiguous pilot')
            cursor += ins['bytes']
            check_bytes(va, cursor, ins['sha256'])
            row = [va, ins['bytes'], ins['mnemonic'], [normalized_op(o) for o in ins['ops']]]
            yield row, {'pilot': label, 'va': va, 'bytes': ins['bytes'], 'ops': len(row[3]),
                        'pe_sha256': ins['sha256'], 'normalized_row_sha256': digest(
                            json.dumps(row, separators=(',', ':')).encode('ascii'))}
        if cursor != end:
            raise Rejected(f'{label}: incomplete pilot unit')


def check_node(node):
    if type(node) is not list or len(node) != 3:
        raise Rejected('varnode shape')
    space, offset, width = node
    if (type(space) is not str or space == 'space' or not space.isascii() or not space.isidentifier()
            or type(offset) is not int or not 0 <= offset < 1 << 64
            or type(width) is not int or not 0 < width <= 0x7fffffff):
        raise Rejected('varnode space, offset or width')


def check_ops(ops, transfers, sites):
    """Count control observations, not basic blocks or inferred fallthroughs."""
    seen = None
    for index, op in enumerate(ops):
        if type(op) is not list or len(op) != 3:
            raise Rejected('op shape')
        name, out, inputs = op
        if (type(name) is not str or not name.isascii() or not name.isidentifier()
                or not name.isupper() or type(inputs) is not list):
            raise Rejected('op name or inputs')
        if out is not None:
            check_node(out)
            if out[0] == 'const':
                raise Rejected('constant destination')
        if name in ('LOAD', 'STORE'):
            load = name == 'LOAD'
            if len(inputs) != (2 if load else 3) or (out is not None) != load:
                raise Rejected('memory op shape')
            tag = inputs[0]
            if (type(tag) is not list or len(tag) != 3 or tag[0] != 'space'
                    or type(tag[1]) is not str or not tag[1].isascii() or not tag[1].isidentifier()
                    or type(tag[2]) is not int or tag[2] != 0):
                raise Rejected('memory space tag')
            check_node(inputs[1])
            if not load:
                check_node(inputs[2])
        else:
            for node in inputs:
                check_node(node)
        if name in TRANSFERS:
            if out is not None or len(inputs) != (2 if name == 'CBRANCH' else 1):
                raise Rejected('control op shape')
            if name in ('BRANCH', 'CBRANCH') and inputs[0][0] == 'const':
                name = 'LOCAL_' + name
            if seen is None:
                seen = set()
            seen.add(name)
            transfers[name] += 1
            if index != len(ops) - 1:
                transfers['nonfinal_ops'] += 1
    if seen is None:
        return 'none'
    sites.update(seen)
    if seen.intersection(('RETURN', 'BRANCH', 'BRANCHIND')):
        return 'unconditional_or_return_present'
    if 'CBRANCH' in seen:
        return 'conditional_present'
    if 'CALL' in seen or 'CALLIND' in seen:
        return 'call_present'
    return 'local_only'


class Audit:
    """Feed ascending decoded rows to accept(), then finish() once. Discard on error."""
    def __init__(self, image, integer, x87, *, sample=False):
        self.base, self.text = text_view(pinned(image, IMAGE))
        self.end = self.base + len(self.text)
        self.expected = {}
        for path, sha, label in ((integer, INTEGER, 'integer'), (x87, X87, 'x87')):
            for row, evidence in pilot_rows(json.loads(pinned(path, sha)), label, self.base, self.text):
                if row[0] in self.expected:
                    raise Rejected('duplicate pilot VA')
                self.expected[row[0]] = (row, evidence)
        self.sample = sample
        self.matches = []
        self.transfers, self.sites, self.after = Counter(), Counter(), Counter()
        self.rows = self.ops = self.covered = self.empty = 0
        self.previous_va = self.first_va = None
        self.previous_control = 'start'
        self.cursor = self.run_start = self.base
        self.run_hash = hashlib.sha256()
        self.gaps = self.gap_bytes = self.internal = 0
        self.examples = []
        self.largest_internal = None

    def _close_run(self, next_va):
        if self.cursor > self.run_start:
            self.run_hash.update(struct.pack('<II', self.run_start, self.cursor))
            self.run_hash.update(self.text[self.run_start - self.base:self.cursor - self.base])
        self.run_start = next_va
        if next_va == self.cursor:
            return
        size = next_va - self.cursor
        self.gaps += 1
        self.gap_bytes += size
        self.after[self.previous_control] += 1
        internal = self.previous_va is not None and next_va < self.end
        if internal:
            self.internal += 1
        largest = internal and (self.largest_internal is None or size > self.largest_internal['bytes'])
        if largest or len(self.examples) < 8:
            gap = {'start': self.cursor, 'end_exclusive': next_va, 'bytes': size,
                   'after_va': self.previous_va, 'after_control': self.previous_control}
            if largest:
                self.largest_internal = gap
            if len(self.examples) < 8:
                self.examples.append(gap)

    def accept(self, row):
        if type(row) is not list or len(row) != 4:
            raise Rejected('instruction shape')
        va, length, mnemonic, ops = row
        if type(va) is not int or type(length) is not int or not 1 <= length <= 15:
            raise Rejected('VA or x86 instruction length')
        if not self.base <= va < va + length <= self.end:
            raise Rejected(f'outside logical .text at 0x{va:x}')
        if va < self.cursor:
            raise Rejected(f'unordered or overlapping instruction at 0x{va:x}')
        if (type(mnemonic) is not str or not mnemonic.isascii() or not mnemonic.isprintable()
                or not mnemonic.strip() or type(ops) is not list):
            raise Rejected('instruction mnemonic or ops')
        control = check_ops(ops, self.transfers, self.sites)
        pilot = self.expected.pop(va, None)
        if pilot is not None:
            expected, evidence = pilot
            if row != expected:
                field = 'length/mnemonic' if row[1:3] != expected[1:3] else 'op count'
                for i, (actual, reference) in enumerate(zip(ops, expected[3])):
                    if actual != reference:
                        field = f'raw op[{i}]'
                        break
                raise Rejected(f'pilot mismatch at 0x{va:x}: {field}')
            self.matches.append(evidence)
        elif self.sample:
            raise Rejected(f'non-pilot instruction in sample at 0x{va:x}')
        if self.first_va is None:
            self.first_va = va
        if va > self.cursor:
            self._close_run(va)
        self.cursor = va + length
        self.previous_va, self.previous_control = va, control
        self.rows += 1
        self.ops += len(ops)
        self.covered += length
        if not ops:
            self.empty += 1

    def finish(self):
        if self.expected:
            raise Rejected(f'missing {len(self.expected)} pilot rows, first at 0x{min(self.expected):x}')
        self._close_run(self.end)
        if self.covered + self.gap_bytes != len(self.text):
            raise Rejected('coverage accounting mismatch')
        return {
            'scope': 'exact_pilot_set' if self.sample else 'structure_and_pilot_anchors',
            'inputs_sha256': {'image': IMAGE, 'integer': INTEGER, 'x87': X87},
            'text': {'start': self.base, 'end_exclusive': self.end, 'bytes': len(self.text),
                     'sha256': digest(self.text)},
            'instructions': self.rows, 'ops': self.ops, 'zero_op_sites': self.empty,
            'first_va': self.first_va, 'last_va': self.previous_va,
            'last_end_exclusive': self.cursor, 'last_control': self.previous_control,
            'covered_bytes': self.covered, 'covered_runs': self.internal + 1,
            'pe_run_sha256': self.run_hash.hexdigest(),
            'gaps': {'count': self.gaps, 'bytes': self.gap_bytes, 'internal_count': self.internal,
                     'leading_bytes': self.first_va - self.base, 'trailing_bytes': self.end - self.cursor,
                     'after_control': dict(self.after), 'largest_internal': self.largest_internal,
                     'first_examples': self.examples},
            'transfer_ops': dict(self.transfers), 'transfer_sites': dict(self.sites),
            'pilot_matches': self.matches,
        }


def _index(data):
    header = b'band_va\tfile_offset\tcompressed_bytes\tinstructions\tdecoded_bytes\tops\tempty_ops'
    lines = data.splitlines()
    if not lines or lines[0] != header or not 1 < len(lines) <= 65537:
        raise Rejected('band index header or count')
    result = []
    for line in lines[1:]:
        try:
            band, *counts = line.split(b'\t')
            if len(counts) != 6 or not all(field.isdigit() for field in counts):
                raise Rejected('band index columns')
            base = int(band, 16)
            if base & 0xffff or (result and result[-1][0] >= base):
                raise Rejected('band index alignment/order')
            result.append((base, *map(int, counts)))
        except ValueError as error:
            raise Rejected('invalid band index record') from error
    return result


def audit_stream(source, audit, *, expected_rows=None, expected_sha256=None, consumer=None, index=None):
    """Verify each gzip member including CRC, ISIZE, EOF, LF and all decoded rows.

    Optional index is the exact bytes of the producer's 64 KiB band TSV.

    A shared consumer must not publish results until the whole stream passes.
    """
    bands = _index(index) if index is not None else None
    decoder = None
    compressed, plaintext = hashlib.sha256(), hashlib.sha256()
    raw_size = plain_size = members = member_start = 0
    partial = b''
    while chunk := source.read(65536):
        raw_size += len(chunk)
        compressed.update(chunk)
        while chunk:
            if decoder is None:
                decoder = zlib.decompressobj(31)
                rows, covered, ops, empty = audit.rows, audit.covered, audit.ops, audit.empty
                first_va = None
            try:
                block = decoder.decompress(chunk, 1 << 20)
            except zlib.error as error:
                raise Rejected('invalid gzip or checksum') from error
            chunk = decoder.unused_data if decoder.eof else decoder.unconsumed_tail
            plaintext.update(block)
            plain_size += len(block)
            lines = block.split(b'\n')
            if partial:
                lines[0] = partial + lines[0]
            partial = lines.pop()
            if len(partial) > LINE_LIMIT:
                raise Rejected('oversize JSONL row')
            for line in lines:
                if len(line) > LINE_LIMIT:
                    raise Rejected('oversize JSONL row')
                try:
                    row = json.loads(line.decode('utf-8'))
                except (ValueError, RecursionError) as error:
                    raise Rejected(f'line {audit.rows + 1}: invalid UTF-8 JSON') from error
                try:
                    audit.accept(row)
                except Rejected as error:
                    raise Rejected(f'line {audit.rows + 1}: {error}') from error
                if first_va is None:
                    first_va = row[0]
                if consumer is not None:
                    consumer(row)
            if decoder.eof:
                if partial:
                    raise Rejected('missing final LF in gzip member')
                if first_va is None:
                    raise Rejected('empty gzip member')
                member_end = raw_size - len(chunk)
                if bands is not None:
                    base = first_va & ~0xffff
                    # Band ownership is by instruction start, not end.
                    if audit.previous_va >= base + 65536:
                        raise Rejected(f'member {members + 1} spans start-address bands')
                    observed = (base, member_start, member_end - member_start,
                                audit.rows - rows, audit.covered - covered,
                                audit.ops - ops, audit.empty - empty)
                    if members >= len(bands) or observed != bands[members]:
                        raise Rejected(f'member {members + 1} band index mismatch: observed {observed}')
                member_start = member_end
                members += 1
                decoder = None
    if decoder is not None or not members:
        raise Rejected('missing gzip end or trailer')
    if audit.sample and members != 1:
        raise Rejected('expected one sample member')
    if bands is not None and members != len(bands):
        raise Rejected('band index member count')
    if expected_rows is not None and audit.rows != expected_rows:
        raise Rejected(f'expected {expected_rows} rows; found {audit.rows}')
    if expected_sha256 is not None and compressed.hexdigest() != expected_sha256.lower():
        raise Rejected('gzip SHA-256 mismatch')
    report = audit.finish()
    report['transport'] = {'members': members, 'band_index_sha256': digest(index) if index is not None else None,
                           'gzip_bytes': raw_size, 'gzip_sha256': compressed.hexdigest(),
                           'jsonl_bytes': plain_size, 'jsonl_sha256': plaintext.hexdigest(),
                           'expected_rows': expected_rows, 'expected_gzip_sha256': expected_sha256}
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('export', 'image', 'integer', 'x87'):
        parser.add_argument(name, type=Path)
    parser.add_argument('--index', type=Path, help='verify 64 KiB band TSV against member boundaries and rows')
    parser.add_argument('--expected-rows', type=int, help='independent .text row count')
    parser.add_argument('--expected-sha256', help='independent compressed export SHA-256')
    parser.add_argument('--sample', action='store_true', help='require exactly the pilot instructions')
    args = parser.parse_args()
    try:
        audit = Audit(args.image, args.integer, args.x87, sample=args.sample)
        with args.export.open('rb') as source:
            report = audit_stream(source, audit, expected_rows=args.expected_rows,
                                  expected_sha256=args.expected_sha256,
                                  index=args.index.read_bytes() if args.index is not None else None)
    except (OSError, Rejected) as error:
        print(json.dumps({'status': 'rejected', 'error': str(error)}))
        return 1
    print(json.dumps({'status': 'verified', **report}, indent=2))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
