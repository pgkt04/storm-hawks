"""Invented COFF argument records; no target image or executable input."""
import struct
import unittest
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from operands import key, receipt


class Bytes:
    def __init__(self, data):
        self.data = data

    def span(self, start, length, section):
        return self.data[start:start + length]


class LiteralPositions(unittest.TestCase):
    def description(self, value, *, tag=43, pad=b'', place=0):
        k, words = key(f'op_demo(m,0xa000,0x0u,{value:#x}u,0x4u);'.encode())
        arm = b'\x22'+struct.pack('<I', 0xa000)+bytes([tag])+struct.pack('<I', value)+pad
        return k, receipt(Bytes(arm), 0, [place or len(arm)], words)

    def test_dword_receipt_across_image_base(self):
        donor = self.description(128)
        self.assertEqual(donor, self.description(0x4a1234))
        self.assertNotEqual(donor, self.description(127))
        self.assertNotEqual(donor, self.description(0x4a1234, tag=12))
        self.assertNotEqual(donor, self.description(0x4a1234, pad=b'.'))
        with self.assertRaisesRegex(ValueError, 'argument absent'):
            self.description(0x4a1234, place=8)

    def test_unchanged_grammar_and_argument_identity(self):
        shared = key(b'op_demo(m,0x9000,0x80u,0x80u);')[0]
        self.assertNotEqual(shared, key(b'op_demo(m,0x9000,0x80u,0x81u);')[0])
        self.assertNotEqual(shared, key(b'op_other(m,0x9000,0x80u,0x80u);')[0])


if __name__ == '__main__':
    unittest.main()
