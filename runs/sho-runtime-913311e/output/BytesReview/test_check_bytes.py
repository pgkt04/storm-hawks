"""End-to-end negative controls on tiny fabricated data files. Never opens the client or W5."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest

# -I omits the script directory; import only this sibling, not a target module.
sys.path.insert(0, str(Path(__file__).resolve().parent))
from check_bytes import Invalid, recipe_pin, verify


BASE = 0x140000000
NS = 'whole::image_detail::(anonymous namespace)::'
SCRATCH = None
FIRST = b'\xa1\xb2\xcc\x00\x00\x00\x00\xdd'
SECOND = b'second!'


def sha(b):
    return hashlib.sha256(b).hexdigest()


class ConstantBytes(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(dir=SCRATCH)
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        gen, build = self.root/'generated', self.root/'build'
        gen.mkdir()
        build.mkdir()
        self.source = gen/'image_data.cpp'
        self.meta = gen/'image_data.json'
        self.exe = build/'skyrace-offline.exe'
        self.map = build/'skyrace-offline.map'
        self.fixture()
        # Reference computed from the baseline, NOT from the current source or linked file.
        full = FIRST.ljust(4096, b'\0') + SECOND.ljust(4096, b'\0') + bytes(4096)
        self.full = {'.rdata': sha(full)}

    def fixture(self, first=FIRST, missing_tail=False):
        def literal(payload):
            return ''.join('\\x%02x' % value for value in payload)
        src = (f'constexpr pcode::u8 page_4000[] =\n    "{literal(first)}";\n'
               f'constexpr pcode::u8 page_5000[] =\n    "{literal(SECOND)}";\n'
               'constexpr Page records[] = {\n'
               '  {0x4000, Rights::read, prefix(page_4000)},\n'
               '  {0x5000, Rights::read, prefix(page_5000)},\n')
        if not missing_tail:
            src += '  {0x6000, Rights::read, {}},\n'
        src += '};\n'
        self.source.write_bytes(src.encode())
        initialized = first.ljust(4096, b'\0') + SECOND
        self.recipe = {'page_size': 4096, 'pages': 3,
                       'iat': {'va': '0x4003', 'bytes': 4, 'policy': 'zeroed, read-only'},
                       'source_sha256': sha(src.encode()),
                       'sections': [{'name': '.rdata', 'va': '0x4000', 'rights': 'read',
                                     'virtual_size': 8193, 'initialized_bytes': len(initialized),
                                     'initialized_sha256': sha(initialized)}]}
        self.meta.write_bytes(json.dumps(self.recipe).encode())
        lines = ['Address Size Align Out In Symbol',
                 '00001000 00000200 4096 .rdata',
                 '00001040 00000078 16 build/image_data.cpp.obj:(.rdata)',
                 f'00001040 00000000 0 {NS}records',
                 f'000010a0 00000000 0 {NS}page_4000',
                 f'000010b0 00000000 0 {NS}page_5000']
        self.map.write_bytes(('\n'.join(lines)+'\n').encode())
        data = bytearray(0x400)
        data[:2] = b'MZ'
        struct.pack_into('<I', data, 60, 0x80)
        data[0x80:0x86] = b'PE\0\0\x64\x86'
        struct.pack_into('<H', data, 0x86, 1)
        struct.pack_into('<H', data, 0x94, 112)
        opt = 0x98
        struct.pack_into('<H', data, opt, 0x20b)
        struct.pack_into('<Q', data, opt+24, BASE)
        struct.pack_into('<II', data, opt+56, 0x2000, 0x200)
        struct.pack_into('<8sIIII12xI', data, opt+112, b'.rdata', 0x200, 0x1000,
                         0x200, 0x200, 0x40000040)
        struct.pack_into('<IIQQIIQQ', data, 0x240, 0x4000, 1, BASE+0x10a0, len(first),
                         0x5000, 1, BASE+0x10b0, len(SECOND))
        if not missing_tail:
            struct.pack_into('<IIQQ', data, 0x270, 0x6000, 1, 0, 0)
        data[0x2a0:0x2a0+len(first)] = first
        data[0x2b0:0x2b0+len(SECOND)] = SECOND
        self.exe.write_bytes(data)

    def check(self):
        return verify(self.root, recipe_pin(self.recipe), self.full)

    def test_complete_fixture(self):
        report = self.check()
        self.assertEqual((report['records'], report['linked_literals'], report['empty_spans']), (3, 2, 1))
        self.assertEqual(report['explicit_readonly_zero_iat_bytes'], 4)
        self.assertEqual(report['non_iat_initialized_bytes'], 4099)

    def test_corrupt_linked_chunks(self):
        original = self.exe.read_bytes()
        # First and last IAT bytes, immediate outside neighbors, and a second page.
        for offset in (0x2a3, 0x2a6, 0x2a2, 0x2a7, 0x2b4):
            with self.subTest(offset=offset):
                b = bytearray(original)
                b[offset] ^= 0x40
                self.exe.write_bytes(b)
                with self.assertRaisesRegex(Invalid, 'linked literal mismatch'):
                    self.check()

    def test_linked_implicit_literal_terminator(self):
        b = bytearray(self.exe.read_bytes())
        b[0x2b7] = 42
        self.exe.write_bytes(b)
        with self.assertRaisesRegex(Invalid, 'missing literal terminator'):
            self.check()

    def test_missing_map_symbol(self):
        self.map.write_bytes(b'\n'.join(x for x in self.map.read_bytes().splitlines() if b'page_5000' not in x))
        with self.assertRaisesRegex(Invalid, 'missing or extra map symbol'):
            self.check()

    def test_missing_guest_range_even_with_rebound_source(self):
        self.fixture(missing_tail=True)
        with self.assertRaisesRegex(Invalid, 'missing guest page 0x6000'):
            self.check()

    def test_missing_storage_beyond_map_or_file(self):
        m, b = self.map.read_bytes(), self.exe.read_bytes()
        self.map.write_bytes(m.replace(b'00000078 16', b'00000077 16'))
        with self.assertRaisesRegex(Invalid, 'missing linked range for page_5000'):
            self.check()
        self.map.write_bytes(m)
        self.exe.write_bytes(b[:0x2b7])
        with self.assertRaisesRegex(Invalid, 'PE file range missing'):
            self.check()

    def test_pe_virtual_and_raw_bounds_separately(self):
        initial = self.exe.read_bytes()
        for field in (8, 16):
            with self.subTest(field=field):
                b = bytearray(initial)
                struct.pack_into('<I', b, 0x98+112+field, 0xb7)
                self.exe.write_bytes(b)
                with self.assertRaisesRegex(Invalid, 'lacks file-backed .rdata range'):
                    self.check()

    def test_misdirected_or_unbounded_binding(self):
        original = self.exe.read_bytes()
        for offset, value, why in ((0x248, BASE+0x10b0, 'pointer/length mismatch'),
                                   (0x250, 9, 'pointer/length mismatch'),
                                   (0x278, BASE+0x10b0, 'nonempty binding')):
            with self.subTest(offset=offset):
                b = bytearray(original)
                struct.pack_into('<Q', b, offset, value)
                self.exe.write_bytes(b)
                with self.assertRaisesRegex(Invalid, why):
                    self.check()

    def test_iat_clearing_independent_of_source_agreement(self):
        # Even a mutually consistent linked image, source and recipe must not retain a nonzero IAT byte.
        for pos in (3, 6):
            with self.subTest(position=pos):
                b = bytearray(FIRST)
                b[pos] = 1
                self.fixture(first=bytes(b))
                with self.assertRaisesRegex(Invalid, 'IAT has nonzero bytes'):
                    self.check()

    def test_clearing_too_much_independent_of_source_agreement(self):
        # Updating every local input is insufficient: the separate full-page baseline has boundary sentinels.
        for pos in (2, 7):
            with self.subTest(position=pos):
                b = bytearray(FIRST)
                b[pos] = 0
                self.fixture(first=bytes(b))
                with self.assertRaisesRegex(Invalid, 'full mapped page digest mismatch'):
                    self.check()

    def test_uncovered_iat_range(self):
        self.recipe['iat']['va'] = '0x3000'
        self.meta.write_bytes(json.dumps(self.recipe).encode())
        with self.assertRaisesRegex(Invalid, 'missing IAT range'):
            self.check()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--scratch', type=Path, help='existing directory for disposable fixture files')
    args = parser.parse_args()
    SCRATCH = args.scratch
    unittest.main(argv=[sys.argv[0]], verbosity=2)
