"""Literal checks on invented non-executable byte arrays."""
from copy import deepcopy
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools/lift/whole'))
import review_remaps as remaps


class RemapMetadata(unittest.TestCase):
    def test_distinct_unmapped_bytes_and_ordered_words(self):
        blob = b'xxx'+struct.pack('<3I', 0x3030, 0x3020, 0x3030)+b'\x01\x02\x00\x01'
        self.assertEqual(remaps.literals(0x5001, blob, 0x5004, 0x5010, 3),
                         ([0x3030, 0x3020, 0x3030], b'\x01\x02\x00\x01'))
        for table, start, limit in ((0x5005, 0x5010, 3), (0x5000, 0x5010, 3), (0x5004, 0x5011, 2),
                                    (0x5004, 0x5010, 4), (0x5004, 0x5010, 1), (0x5004, 0x5004, 3)):
            with self.assertRaises(ValueError):
                remaps.literals(0x5001, blob, table, start, limit)
        with self.assertRaises(ValueError):
            remaps.literals(0x5001, blob[:-1]+b'\x03', 0x5004, 0x5010, 3)

    def test_load_and_indirect_records_have_distinct_register_offsets(self):
        ram = ['space', 'ram', 0]
        address, byte = ['unique', 26624, 4], ['unique', 94208, 1]
        slot, ptr, word = ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
        load = ([0x1100, 7, 'MOVZX', [['INT_ADD', address, [['register', 12, 4], ['const', 0x3510, 4]]],
                                      ['LOAD', byte, [ram, address]], ['INT_ZEXT', ['register', 8, 4], [byte]]]],
                bytes.fromhex('0fb69310350000'), b'\x04')
        jump = ([0x1107, 7, 'JMP', [['INT_MULT', slot, [['register', 8, 4], ['const', 4, 4]]],
                    ['INT_ADD', ptr, [['const', 0x3500, 4], slot]], ['LOAD', word, [ram, ptr]],
                    ['BRANCHIND', None, [word]]]], bytes.fromhex('ff249500350000'), b'\x04')
        self.assertEqual(remaps.fields(load, jump), (12, 8, 0x3500, 0x3510))
        for raw in ('0fb68310350000', '0fb69311350000', '0fbe9310350000'):
            with self.assertRaises(ValueError):
                remaps.fields((load[0], bytes.fromhex(raw), load[2]), jump)
        changed = deepcopy(jump)
        changed[0][3][0][2][0][1] = 12
        with self.assertRaises(ValueError):
            remaps.fields(load, changed)
        with self.assertRaises(ValueError):
            remaps.fields(load, (*jump[:2], b'\x08'))


if __name__ == '__main__':
    unittest.main()
