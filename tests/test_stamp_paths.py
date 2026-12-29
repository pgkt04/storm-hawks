"""Invented static evidence only; no operand evaluation or client input."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import stamp_paths as paths


class TimingEvidence(unittest.TestCase):
    def test_conditional_edges_do_not_pick_a_clock_path(self):
        branch = [['CBRANCH', None, [['ram', 0x110, 4], ['register', 3, 1]]]]
        self.assertEqual(paths.transfer(0x100, 2, 'JZ', branch, 'branch', '0x110'), 'JZ 0x110 | 0x102')
        for substitute in (['const', 0x110, 4], ['ram', 0x110, 2], ['ram', 0x102, 4]):
            swapped = [['CBRANCH', None, [substitute, ['register', 3, 1]]]]
            with self.subTest(substitute=substitute), self.assertRaisesRegex(ValueError, 'edge'):
                paths.transfer(0x100, 2, 'JZ', swapped, 'branch', '0x110')
        with self.assertRaisesRegex(ValueError, 'edge'):
            paths.transfer(0x100, 2, 'JMP', branch, 'branch', '0x110')

    def test_matching_slot_is_not_a_service_grant(self):
        label = 'WINMM.dll!timeGetTime'
        self.assertIn('(stop)', paths.slot_use(0x90, 'CALL', 0x8a48e0, 'stop', 'import:' + label, None))
        for kind, reason, binding in [('service', '', ('time_get', label)),
                                      ('stop', 'import:' + label, ('time_get', label)),
                                      ('stop', 'import-value:' + label, None)]:
            with self.subTest(kind=kind, binding=binding), self.assertRaisesRegex(ValueError, 'import stop'):
                paths.slot_use(0x90, 'CALL', 0x8a48e0, kind, reason, binding)

    def test_qpc_slot_load_is_not_qpf_or_a_register_call(self):
        label = 'KERNEL32.dll!QueryPerformanceCounter'
        row = [0x200, 6, 'MOV', [['COPY', ['register', 4, 4], [['ram', 0x8a4070, 4]]]]]
        site = ['0x200', '6', '1', '0x180', 'MOV', 'stop', '', 'import-value:' + label]
        self.assertIn('-> register[4]', paths.describe(row, 0x180, site, None))
        with self.assertRaisesRegex(ValueError, 'identity'):
            paths.describe(row, 0x181, site, None)
        with self.assertRaisesRegex(ValueError, 'slot width'):
            paths.describe(row, 0x180, site[:6] + ['0x220', site[-1]], None)
        row[3][0][2][0][1] = 0x8a4074
        with self.assertRaisesRegex(ValueError, 'import stop'):
            paths.describe(row, 0x180, site, None)

    def test_distinct_address_node_does_not_witness_field_store(self):
        row = [0x88, 6, 'MOV', [
            ['INT_ADD', ['unique', 8, 4], [['register', 24, 4], ['const', 0x500, 4]]],
            ['STORE', None, [['space', 'ram', 0], ['unique', 8, 4], ['register', 4, 4]]],
        ]]
        site = ['0x88', '6', '2', '0x80', 'MOV', 'native', '', '']
        self.assertIn('STORE [ESI+0x500]', paths.describe(row, 0x80, site, None))
        row[3][1][2][1][1] = 12
        self.assertIsNone(paths.describe(row, 0x80, site, None))


if __name__ == '__main__':
    unittest.main()
