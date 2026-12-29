"""Synthetic mixed-boundary fixtures: no guest interpreter or execution."""
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from mixed_views import BASE, LISTED, bounds, join, table_record


class MixedBodies(unittest.TestCase):
    def test_no_missing_components_or_reassigned_listed_bytes(self):
        start = BASE+0x10
        image = bytes(16)+b'\x90\x90\x90'
        a = (start, [start, 1, 'NOP', []], b'', b'\x90', 'w46-trial')
        b = (None, [start+1, 1, 'NOP', []], b'', b'\x90', LISTED)
        c = (start+2, [start+2, 1, 'NOP', []], b'', b'\x90', 'w46-last')
        spans = {start: start+3}
        cases, proof = join(spans, [c, a, b], image)
        self.assertEqual(cases[start+1][0], start)
        self.assertEqual(proof.splitlines()[2], b'0x400011\t0x400010\tw42-listed\t\t90\t')
        for records in ([a, b], [a, c], [c, b], [a, b, b, c], [a, (start, *b[1:]), c],
                        [a, b, (start, c[1], b'', b'\xff', c[-1])], [a, (None, b[1], b'\x04', *b[3:]), c]):
            with self.assertRaises(ValueError):
                join(spans, records, image)
        with self.assertRaises(ValueError):
            bounds(b'entry\tranges\n0x100\t00000100-0000010a\n0x10a\t0000010a-00000112\n')

    def test_ordered_aliases_and_default_are_not_dispatch(self):
        entry, pc, table = BASE+8, BASE+13, BASE+64
        tmp = ['unique', 0x100, 1]
        reg, scale, ptr, word = ['register', 0, 4], ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
        raw = b'\xff\x24\x85'+struct.pack('<I', table)
        ops = [['INT_MULT', scale, [reg, ['const', 4, 4]]], ['INT_ADD', ptr, [['const', table, 4], scale]],
               ['LOAD', word, [['space', 'ram', 0], ptr]], ['BRANCHIND', None, [word]]]
        check = [['COPY', ['unique', 4, 4], [reg]], ['INT_LESS', ['register', 512, 1], [['unique', 4, 4], ['const', 5, 4]]]]
        cond = [['BOOL_NEGATE', tmp, [['register', 518, 1]]], ['CBRANCH', None, [['ram', pc+7, 4], tmp]]]
        cases = {entry: (entry, [entry, 3, 'CMP', check], b'', bytes.fromhex('83f805'), LISTED, None),
                 pc-2: (entry, [pc-2, 2, 'JA', cond], b'', b'\x77\x07', LISTED, None),
                 pc: (entry, [pc, 7, 'JMP', ops], b'\x04', raw, LISTED, None), pc+7: (entry,), pc+9: (entry,)}
        words = (pc+7, pc+9, pc+9, pc+7, pc+7, pc+9)
        image = bytes(64)+struct.pack('<6I', *words)
        self.assertEqual(table_record(pc, cases, image).split('\t')[-1], ','.join(map(hex, words))+'\n')
        for target in (pc+8, pc+10):
            with self.assertRaises(ValueError):
                table_record(pc, cases, bytes(64)+struct.pack('<6I', target, *words[1:]))
        with self.assertRaises(ValueError):
            table_record(pc, cases | {pc+9: (pc+9,)}, image)
        with self.assertRaises(ValueError):
            table_record(pc, cases | {pc-2: (*cases[pc-2][:3], b'\x77\x08', LISTED, None)}, image)
        ops[0][2][0] = ['register', 8, 4]
        with self.assertRaises(ValueError):
            table_record(pc, cases, image)


if __name__ == '__main__':
    unittest.main()
