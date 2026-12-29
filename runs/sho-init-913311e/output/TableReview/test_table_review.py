"""Synthetic controls only; no client bytes and no wave data."""
from contextlib import redirect_stderr
import io
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).parent))
import table_review as t


def row(entry, ranges, size):
    return {'entry_va': f'{entry:08x}', 'inclusive_ranges': ranges, 'body_byte_count': str(size), 'thunk': '0'}


class Fake:
    """Stands in for both the PE and the listing."""

    def __init__(self, base, code, rows):
        self.base, self.code, self.rows = base, code, {r[0]: r for r in rows}

    def read(self, va, size):
        return self.code[va - self.base:va - self.base + size]

    def get(self, va):
        return self.rows.get(va)


class Controls(unittest.TestCase):
    def test_transfers_from_bytes(self):
        self.assertEqual(t.flow(b'\xe8\xfb\xff\xff\xff', 0x1000), ('call', 0x1000, 5))
        self.assertEqual(t.flow(b'\xeb\xfe', 0x1000), ('jmp', 0x1000, 2))
        self.assertEqual(t.flow(b'\x0f\x84\x00\x00\x00\x00', 0x1000), ('jcc', 0x1006, 6))
        self.assertEqual(t.flow(b'\xff\x15\x04\x00\x40\x00', 0)[:2], ('icall', 0x400004))
        self.assertEqual(t.flow(b'\xff\x50\x10', 0)[:2], ('icall', None))   # [eax+10h] is not a static slot
        self.assertEqual(t.flow(b'\xff\xd0', 0)[:2], ('icall', None))
        self.assertIsNone(t.flow(b'\xff\x35\x04\x00\x40\x00', 0))           # push [slot] is not a call

    def test_owner_boundaries(self):
        entries, spans = t.owners([row(0x10, '00000010-00000013;00000020-00000021', 6), row(0x14, '00000014-0000001f', 12)])
        self.assertEqual([t.owner(spans, v) for v in (0xf, 0x10, 0x13, 0x14, 0x1f, 0x20, 0x21, 0x22)],
                         [None, 0x10, 0x10, 0x14, 0x14, 0x10, 0x10, None])
        for bad in ([row(0x10, '00000010-00000014', 5), row(0x14, '00000014-00000015', 2)],
                    [row(0x10, '00000010-00000013', 5)], [row(0x10, '00000011-00000013', 3)],
                    [row(0x10, '00000010-00000010', 1)] * 2):
            with self.assertRaises(ValueError):
                t.owners(bad)

    def test_listing_disagreement_and_gap(self):
        code = b'\xe8\x00\x00\x00\x00\xc3'
        call = [0x1000, 5, 'CALL', [['CALL', None, [['ram', 0x1005, 4]]]]]
        ret = [0x1005, 1, 'RET', [['RETURN', None, [['register', 0, 4]]]]]
        good = Fake(0x1000, code, [call, ret])
        self.assertEqual(len(list(t.body(good, good, [(0x1000, 0x1006)]))), 2)
        wrong = [0x1000, 5, 'CALL', [['CALL', None, [['ram', 0x1006, 4]]]]]
        for rows, end in (([wrong, ret], 0x1006), ([call], 0x1006), ([call, ret], 0x1004)):
            fake = Fake(0x1000, code, rows)
            with self.assertRaises(ValueError):
                list(t.body(fake, fake, [(0x1000, end)]))

    def test_empty_walk_needs_equal_bounds_and_jae(self):
        def walk(first, last, jump=0x73):
            code = (b'\xb8' + struct.pack('<I', first) + b'\xbf' + struct.pack('<I', last) +
                    b'\x3b\xc7\x8b\xf0' + bytes([jump]) + b'\x02\xff\xd0\xc3')
            return t.empty_walk(t.gap_body(lambda va, n: (code + b'\xcc' * 15)[va:va + n], 0))
        self.assertEqual(walk(0x5000, 0x5000), ('0x5000', '0x5000'))
        self.assertIsNone(walk(0x5000, 0x5004))
        self.assertIsNone(walk(0x5000, 0x5000, 0x77))

    def test_unknown_gap_bytes_reject(self):
        with self.assertRaises(ValueError):
            t.gap_body(lambda va, n: b'\xcc' * n, 0)

    def test_managed_flag(self):
        def image(magic, count, com):
            data = bytearray(0x200)
            data[:2] = b'MZ'
            data[0x40:0x44] = b'PE\0\0'
            struct.pack_into('<H', data, 0x58, magic)
            shift = 0x10 if magic == 0x20b else 0
            struct.pack_into('<I', data, 0x40 + 0x74 + shift, count)
            struct.pack_into('<I', data, 0x40 + 0xe8 + shift, com)
            pe = mock.Mock(data=bytes(data), nt=0x40)
            pe.at = lambda fmt, at: struct.unpack_from(fmt, data, at)[0]
            return t.managed_flag(pe)
        self.assertEqual([image(0x10b, 16, 1), image(0x10b, 16, 0), image(0x10b, 14, 1), image(0x20b, 15, 9), image(0, 16, 1)],
                         [1, 0, 0, 1, 0])

    def test_other_image_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            game = Path(tmp) / 'Storm Hawks Sky Race/dev/game'
            game.mkdir(parents=True)
            (game / 'sho.exe').write_bytes(b'MZ')
            err = io.StringIO()
            with mock.patch.object(sys, 'argv', ['x', '--repo', tmp, '--prior', tmp, '--out', tmp]), redirect_stderr(err):
                self.assertEqual(t.main(), 1)
            self.assertIn('not the pinned client', err.getvalue())


if __name__ == '__main__':
    unittest.main()
