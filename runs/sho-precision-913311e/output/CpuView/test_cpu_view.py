"""Static tests: pinned compressed instruction records and malformed copies; no guest execution."""
import gzip
import hashlib
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from cpu_view import match


BASE = 0x400000
OPCODE = b'\x0f\xa2'
WIDTHS = b'\x08' * 4
INDEX = Path('runs/sho-init-913311e/export/indexed')


def check_hash(stream, digest):
    if hashlib.file_digest(stream, 'sha256').hexdigest() != digest:
        raise ValueError(f'unexpected input: {stream.name}')


def records():
    # One fixed compressed band and sidecar offsets, independently indexed in
    # sho.text.jsonl.gz.tsv. Only these two pinned files are parsed.
    with (INDEX / 'sho.text.jsonl.gz').open('rb') as stream:
        check_hash(stream, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
        stream.seek(21147645)
        band = gzip.decompress(stream.read(496275))
    with (INDEX / 'sho.text.jsonl.gz.widths').open('rb') as stream:
        check_hash(stream, 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
        stream.seek(550941)
        widths = stream.read(12283)
    cursor = 0
    for line in band.splitlines():
        end = cursor + line.count(b'["space",')
        if b'"CPUID"' in line:
            yield json.loads(line), widths[cursor:end]
        cursor = end
    if cursor != len(widths):
        raise ValueError('selector coverage')


def corrupt_fields(vector):
    # Mutate each scalar, including numerically equal aliases for every integer.
    for i, value in enumerate(vector):
        if isinstance(value, list):
            yield from corrupt_fields(value)
            continue
        if type(value) is int:
            replacements = (value ^ 1, float(value), bool(value))
        else:
            replacements = ('unknown',)
        for replacement in replacements:
            vector[i] = replacement
            yield
        vector[i] = value


class CpuView(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rows = list(records())

    def test_pinned_image(self):
        with Path('Storm Hawks Sky Race/dev/game/sho.exe').open('rb') as stream:
            check_hash(stream, '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
            stream.seek(0)
            image = stream.read()
        self.assertEqual([row[0] for row, _ in self.rows], [0x695872, 0x695885])
        for row, widths in self.rows:
            self.assertTrue(match(tuple(row), image, BASE, widths))

    def test_raw_expansion(self):
        row = json.loads(json.dumps(self.rows[0][0]))
        row[0] = BASE
        self.assertTrue(match(row, OPCODE, BASE, WIDTHS))
        for _ in corrupt_fields(row):
            self.assertFalse(match(row, OPCODE, BASE, WIDTHS))
        ops = row[3]
        for i in range(len(ops)):
            self.assertFalse(match([*row[:3], ops[:i] + ops[i + 1:]], OPCODE, BASE, WIDTHS))
        for wrong in (ops + [ops[0]], tuple(ops), ops[::-1], None):
            self.assertFalse(match([*row[:3], wrong], OPCODE, BASE, WIDTHS))

    def test_encoding_and_bounds(self):
        row = [BASE, *self.rows[0][0][1:]]
        for data in (b'', b'\x0f', b'\x0f\xa3', b'\x66' + OPCODE, b'\xf0' + OPCODE):
            self.assertFalse(match(row, data, BASE, WIDTHS))
        for widths in (None, b'', WIDTHS[:-1], WIDTHS + b'\x08', b'\x08\x08\x04\x08'):
            self.assertFalse(match(row, OPCODE, BASE, widths))
        for va, base in ((BASE - 2, BASE), (-2, -2), (0xffffffff, 0xffffffff), (True, 1)):
            self.assertFalse(match([va, *row[1:]], OPCODE, base, WIDTHS))
        self.assertTrue(match([0xfffffffe, *row[1:]], OPCODE, 0xfffffffe, WIDTHS))
        self.assertFalse(match([BASE, 2.0, *row[2:]], OPCODE, BASE, WIDTHS))
        self.assertFalse(match([BASE, 2, 'CPUID'], OPCODE, BASE, WIDTHS))


if __name__ == '__main__':
    unittest.main()
