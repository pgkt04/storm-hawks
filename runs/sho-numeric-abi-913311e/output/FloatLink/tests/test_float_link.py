"""Static, memory-only adversaries. No client, generated operations, or loader."""
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift'))
import check_float_link as check


class SelectionTests(unittest.TestCase):
    def setUp(self):
        self.first = check.Call(0x1010, 0x1000, 0x1015, '0x69521e', 0x8a45f8, 'floor_value')
        self.second = check.Call(0x1020, 0x1000, 0x1026, '', 0x8a45ac, 'ceil_value')
        self.calls = {c.pc: c for c in (self.first, self.second)}

    def test_only_exact_reviewed_subset(self):
        one, two = self.first.row(), self.second.row()
        self.assertEqual(check.selection(check.HEADER, self.calls, set()), {})
        self.assertEqual(check.selection(check.HEADER + two, self.calls, set()), {0x1020: self.second})
        for rows in (two+one, one+one, one.rstrip(), b'\n', one.replace(b'\n', b'\r\n'),
                     one.replace(b'0x1000', b'0x01000'), two.replace(b'0x1026', b'0x1025'),
                     one.replace(b'0x69521e', b''), two.replace(b'ceil', b'floor'),
                     two.replace(b'0x8a45ac', b'0x8a45f8'), one.replace(b'0x1010', b'0x1011')):
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                check.selection(check.HEADER + rows, self.calls, set())
        for denied in (0x1010, 0x1011, 0x1015):
            with self.assertRaisesRegex(ValueError, 'policy veto'):
                check.selection(check.HEADER + one, self.calls, {denied})

    def test_exact_active_delta(self):
        first, second = self.first, self.second
        stop = first.source() + second.source()
        active = first.source(True) + second.source()
        change = [(first.source(), first.source(True))]
        check.exact_changes(stop, change, active, 'case')
        for forged in (stop, active + first.source(True), first.source(True) + second.source(True),
                       b'#if 0\n' + active + b'#endif\n', active.replace(b'm,0x1010', b'm,0x1020')):
            with self.assertRaisesRegex(ValueError, 'unapproved difference'):
                check.exact_changes(stop, change, forged, 'case')

    def test_no_aliases_or_hidden_ordinals(self):
        plain = 'enum class Service { base, limits_max, floor_value };'
        self.assertEqual(check.ordinals(plain)['floor_value'], 2)
        for forged in ('#if 0\n' + plain + '\n#endif', plain + '\n' + plain,
                       plain.replace('base', 'base = 1'), plain.replace('limits_max', 'floor_value'),
                       '#define limits_max other\n' + plain, '// \\\n' + plain):
            with self.assertRaises(ValueError):
                check.ordinals(forged)


class PhysicalTests(unittest.TestCase):
    def setUp(self):
        # Two tiny file-backed sections. Only the data consumed by the checker
        # exists; this is deliberately not a runnable program.
        self.raw = b = bytearray(0x600)
        base = 0x140000000
        b[:2] = b'MZ'
        struct.pack_into('<I', b, 60, 0x80)
        struct.pack_into('<4sHH12xH2xH', b, 0x80, b'PE\0\0', 0x8664, 2, 0xf0, 0x20b)
        struct.pack_into('<Q', b, 0x98+24, base)
        struct.pack_into('<II', b, 0x98+112+24, 0x2100, 24)
        for index, (name, flags) in enumerate(((b'.text', 0x60000020), (b'.rdata', 0x40000040))):
            struct.pack_into('<8sIIII12xI', b, 0x188+40*index, name, 0x200, 0x1000*(index+1),
                             0x200, 0x200*(index+1), flags)
        b[0x200:0x208] = b'\x48\x8d\x05' + struct.pack('<i', 0x2000-0x1007) + b'\xc3'
        struct.pack_into('<I4xQQQQ', b, 0x400, 0x694faa, base+0x2040, 1, base+0x2080, 61385)
        struct.pack_into('<III4xQ', b, 0x440, 0x3000, 0x3080, 0x3000, base+0x1040)
        struct.pack_into('<6I', b, 0x500, 0x1020, 0x1030, 0x2140, 0x1040, 0x1090, 0x2148)
        for addr, pc, ordinal in ((0x1050, 0x3010, 2), (0x1070, 0x3020, 3)):
            struct.pack_into('<BI2sIBi', b, addr-0xe00, 0xba, pc, b'\x41\xb8', ordinal, 0xe8, 0x1020-addr-16)
        self.linkmap = '\n'.join(f'{rva:08x} 00000000  0    whole::{name}' for rva, name in (
            (0x1000, 'program()'), (0x1020, 'local_call(whole::Client&, unsigned int, whole::Service)'),
            (0x1040, 'fn_00003000(whole::Client&, unsigned int)'),
            (0x2000, 'client'), (0x2040, 'blocks'), (0x2080, 'edges')))
        self.enum = {'limits_max': 2, 'limits_epsilon': 3}
        self.effects = {0x3010: ('limits_max', ''), 0x3020: ('limits_epsilon', '')}

    def read(self, raw):
        return check.linked(check.Image(bytes(raw), True), self.linkmap, self.effects, self.enum,
                            [(0x3000, 0x3080, 0x3000, 'fn_00003000')], [0x3000])

    def test_bound_call_offsets_and_zero_ordinal(self):
        self.assertEqual(self.read(self.raw), {0x3010: 0x105b, 0x3020: 0x107b})
        self.enum['limits_max'] = 0
        self.raw[0x250:0x25b] = b'\x90'*3 + struct.pack('<BI', 0xba, 0x3010) + b'\x45\x31\xc0'
        self.assertEqual(self.read(self.raw)[0x3010], 0x105b)

    def test_missing_forged_or_out_of_bounds(self):
        for off, reason in ((0x250, 'unknown local_call'), (0x251, 'extra physical'), (0x256, 'unknown local_call'),
                            (0x257, 'wrong Service ordinal'), (0x25c, 'missing physical'), (0x448, 'linked dispatch'),
                            (0x450, 'linked dispatch'), (0x408, 'program spans'), (0x203, 'program spans')):
            forged = self.raw.copy()
            forged[off] ^= 1
            with self.subTest(off=off), self.assertRaisesRegex(ValueError, reason):
                self.read(forged)
        struct.pack_into('<I', self.raw, 0x510, 0x107f)
        with self.assertRaisesRegex(ValueError, 'outside dispatch function'):
            self.read(self.raw)

    def test_same_block_pair_permutation_and_duplicate(self):
        one, two = self.raw[0x250:0x25b], self.raw[0x270:0x27b]
        self.raw[0x270:0x27b] = one
        with self.assertRaisesRegex(ValueError, 'extra physical'):
            self.read(self.raw)
        self.raw[0x250:0x25b] = two
        with self.assertRaisesRegex(ValueError, 'order differs'):
            self.read(self.raw)

    def test_repeated_references_cannot_rebind_map_symbol(self):
        row = self.linkmap.splitlines()[1]
        self.linkmap += '\n' + row
        self.assertEqual(self.read(self.raw), {0x3010: 0x105b, 0x3020: 0x107b})
        self.linkmap += '\n' + row.replace('00001020', '00001030')
        with self.assertRaisesRegex(ValueError, 'conflicting map symbol'):
            self.read(self.raw)

    def test_distinct_map_symbols_cannot_alias(self):
        self.linkmap = self.linkmap.replace('00001020', '00001000')
        with self.assertRaisesRegex(ValueError, 'map symbol alias'):
            self.read(self.raw)


if __name__ == '__main__':
    unittest.main()
