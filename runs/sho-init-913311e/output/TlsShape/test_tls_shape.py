"""Isolated deterministic checks; no PE/listing used or guest instructions executed."""
import sys
from pathlib import Path
import unittest
from copy import deepcopy

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tls_shape as tls


def ops_for(reg):
    return [['INT_ADD', ['unique', 0x40, 4], [['register', 0x110, 4], ['const', 44, 4]]],
            ['LOAD', ['unique', 0x50, 4], [['const', 417, 4], ['unique', 0x40, 4]]],
            ['COPY', ['register', reg, 4], [['unique', 0x50, 4]]]]


class TlsShapeTests(unittest.TestCase):
    def test_encoded_destination_must_match_complete_pcode(self):
        cases = [('64a12c000000', 0), ('648b0d2c000000', 4), ('648b152c000000', 8), ('648b2d2c000000', 20)]
        for encoded, expected in cases:
            raw = bytes.fromhex(encoded)
            for reg in range(0, 32, 4):
                self.assertEqual(tls.vector_load(len(raw), 'MOV', ops_for(reg), raw), expected if reg == expected else None)

    def test_mutated_nodes_and_extra_effects_rejected(self):
        raw = bytes.fromhex('648b0d2c000000')
        changes = [((0, 0), 'INT_SUB'), ((0, 1), ['unique', 0xffffffff, 4]),
                   ((0, 2, 0), ['register', 0x108, 2]), ((0, 2, 1), ['const', 0x18, 4]),
                   ((0, 2, 1), ['const', 44.0, 4]), ((1, 2, 0), ['const', 417, 8]),
                   ((1, 2, 0), ['space', 'ram', 0]), ((1, 2, 1), ['unique', 0x50, 4]),
                   ((1, 2, 1), ['unique', 64.0, 4]), ((2, 2, 0), ['register', 0x50, 4]),
                   ((2, 1), ['register', 4, 2]), ((2, 1), ['register', 0x110, 4])]
        def accepted(ops):
            return tls.vector_load(7, 'MOV', ops, raw)
        for path, replacement in changes:
            ops = ops_for(4)
            at = ops
            for i in path[:-1]:
                at = at[i]
            at[path[-1]] = replacement
            self.assertIsNone(accepted(ops), path)
        ops = ops_for(4)
        ops[1][1][1] = ops[2][2][0][1] = 0x42  # two partially overlapping temporaries
        self.assertIsNone(accepted(ops))
        self.assertIsNone(accepted(ops_for(4) + [['COPY', ['register', 0, 4], [['const', 0, 4]]]]))
        self.assertIsNone(accepted(ops_for(4)[:2]))

    def test_refuses_unobserved_or_conflicting_forms(self):
        for encoded, size, mnemonic, reg in [('648b0d2c000000', 6, 'MOV', 4), ('648b0d2c000000', 7, 'PUSH', 4),
            ('64a32c000000', 6, 'MOV', 0), ('648b052c000000', 7, 'MOV', 0),
            ('648b1d2c000000', 7, 'MOV', 12), ('64a118000000', 6, 'MOV', 0)]:
            self.assertIsNone(tls.vector_load(size, mnemonic, ops_for(reg), bytes.fromhex(encoded)))

    def test_index_load_requires_actual_image_cell(self):
        record = [0x1000, 6, 'MOV', [['COPY', ['register', 4, 4], [['ram', 0xa6b0f4, 4]]]]]
        self.assertEqual(tls.index_load(record), 4)
        for n in (['ram', 0xa6b0f0, 4], ['ram', 0xa6b0f4, 2], ['const', 0xa6b0f4, 4]):
            record[3][0][2] = [n]
            self.assertIsNone(tls.index_load(record))

    def test_slot_witness_requires_real_scale_and_def_use(self):
        record = [0x1000, 3, 'MOV', [
            ['INT_MULT', ['unique', 16, 4], [['register', 0, 4], ['const', 4, 4]]],
            ['INT_ADD', ['unique', 24, 4], [['register', 4, 4], ['unique', 16, 4]]],
            ['LOAD', ['unique', 32, 4], [['const', 417, 4], ['unique', 24, 4]]],
            ['COPY', ['register', 8, 4], [['unique', 32, 4]]]]]
        self.assertEqual(tls.indexed_slot_load(record, 4, 0), 8)
        for vector, index in ((0, 4), (4, 4), (4, None), (None, 0)):
            self.assertIsNone(tls.indexed_slot_load(record, vector, index))
        for op, child, n in ((0, 1, ['const', 1, 4]), (1, 1, ['unique', 32, 4]),
                             (2, 0, ['const', 417, 8]), (3, 0, ['unique', 24, 4])):
            bad = deepcopy(record)
            bad[3][op][2][child] = n
            self.assertIsNone(tls.indexed_slot_load(bad, 4, 0))

    def test_module_index_no_wrapping_or_spoofed_base(self):
        self.assertEqual(tls.checked_slot(tls.TEB, tls.VECTOR, 0), tls.VECTOR)
        for bad in (-1, 1, 2, 1 << 30, 0xffffffff, 1 << 32, 1 << 64, False, 0.0):
            self.assertIsNone(tls.checked_slot(tls.TEB, tls.VECTOR, bad), bad)
        self.assertIsNone(tls.checked_slot(tls.TEB + 4, tls.VECTOR, 0))
        self.assertIsNone(tls.checked_slot(tls.TEB, tls.VECTOR + 4, 0))
        self.assertIsNone(tls.checked_slot(tls.TEB, 0, 0))

    def test_range_is_template_not_page(self):
        # Independent set-membership oracle, including first/last address and straddles.
        block = range(tls.BLOCK, tls.BLOCK + 104)
        for off in range(-1, 106):
            for width in (0, 1, 2, 4, 8, 16, 103, 104, 105):
                start = tls.BLOCK + off
                valid = width != 0 and start in block and start + width - 1 in block
                self.assertEqual(tls.checked_range(tls.BLOCK, off, width), start if valid else None, (off, width))
        for offset, width in ((0xffffffff, 2), (1 << 32, 1), (103, 1 << 64), (0, -1), (True, 1), (0, True)):
            self.assertIsNone(tls.checked_range(tls.BLOCK, offset, width))
        for block in (0, tls.BLOCK + 1, 0xa75000, tls.VECTOR):
            self.assertIsNone(tls.checked_range(block, 4, 1))


if __name__ == '__main__':
    unittest.main()
