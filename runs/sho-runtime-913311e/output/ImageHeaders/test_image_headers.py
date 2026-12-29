"""Synthetic parser controls; no input PE or client code is executed."""

from pathlib import Path
from struct import pack_into
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import image_headers as h


PE = 0xd4  # deliberately different from W5
OPT = PE + 24


def synthetic():
    b = bytearray(b'\x97' * 0x400)
    b[:2] = b'MZ'
    pack_into('<I', b, 0x3c, PE)
    b[PE:PE + 4] = b'PE\0\0'
    pack_into('<H', b, PE + 4, 0x14c)
    pack_into('<H', b, PE + 20, 0xe0)
    pack_into('<H', b, OPT, 0x10b)
    pack_into('<I', b, OPT + 28, h.IMAGE_BASE)
    pack_into('<I', b, OPT + 60, len(b))
    pack_into('<I', b, OPT + 92, 15)  # exactly enough for directory index 14
    pack_into('<II', b, OPT + 208, 0x7e401234, 0x00000048)
    return b


class HeaderTests(unittest.TestCase):
    def test_moved_nt_header_last_directory(self):
        fields = h._pe32_fields(bytes(synthetic()))
        self.assertEqual([(f.pc, f.va, f.raw) for f in fields], [
            (0x694ec8, 0x400000, b'MZ'), (0x694ed7, 0x40003c, b'\xd4\0\0\0'),
            (0x694edc, 0x4000d4, b'PE\0\0'), (0x694ee8, 0x4000ec, b'\x0b\x01'),
            (0x694f12, 0x400148, b'\x0f\0\0\0'), (0x694f1d, 0x4001bc, b'\x34\x12\x40\x7e')])
        self.assertEqual(fields[-1].value, 0x7e401234)

    def test_unknown_bytes_do_not_reach_view(self):
        b = synthetic()
        before = h._render(h._pe32_fields(bytes(b)))
        b[0x40:PE] = b'\xac' * (PE - 0x40)  # DOS stub region
        pack_into('<I', b, OPT + 212, 0x12345678)  # directory Size is *not* read
        self.assertEqual(h._render(h._pe32_fields(bytes(b))), before)

    def test_invalid_or_unavailable_directory(self):
        for offset, fmt, value in [(0x3c, '<I', 0xffffffff), (OPT, '<H', 0x20b),
                                   (OPT + 92, '<I', 14), (OPT + 92, '<I', 17),
                                   (PE + 20, '<H', 208), (OPT + 60, '<I', OPT + 207),
                                   (OPT + 28, '<I', 0x500000)]:
            with self.subTest(offset=offset, value=value):
                b = synthetic()
                pack_into(fmt, b, offset, value)
                with self.assertRaises(ValueError):
                    h._pe32_fields(bytes(b))

    def test_unpinned_but_structurally_valid_image_is_not_accepted(self):
        b = bytes(synthetic()).ljust(h.IMAGE_SIZE, b'\0')
        with self.assertRaisesRegex(ValueError, 'pinned'):
            h.generate(b)


if __name__ == '__main__':
    unittest.main()
