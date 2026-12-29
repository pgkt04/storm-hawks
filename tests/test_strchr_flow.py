"""Synthetic structural negatives for the sealed cdecl prefix (no guest execution)."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import strchr_flow as flow


def fixture():
    # Deliberately synthetic addresses. The stack tuples are data, not instructions to run.
    esp = ['register', 16, 4]
    ram = ['space', 'ram', 0]
    down = ['INT_SUB', esp, [esp, ['const', 4, 4]]]

    def push(pc, raw, ident, source):
        tmp = ['unique', ident, 4]
        ops = [['COPY', tmp, [source]], down, ['STORE', None, [ram, esp, tmp]]]
        return ([pc, len(raw) // 2, 'PUSH', ops], raw, [8], 0)

    temp = ['unique', 388864, 4]
    return {
        0x100: push(0x100, '6a2f', 543488, ['const', 47, 4]),
        0x102: push(0x102, '55', 267520, ['register', 20, 4]),
        0x103: ([0x103, 2, 'CALL', [['COPY', temp, [['register', 12, 4]]], down,
                                   ['STORE', None, [ram, esp, ['const', 0x105, 4]]],
                                   ['CALLIND', None, [temp]]]], 'ffd3', [8], 0),
        0x105: ([0x105, 2, 'MOV', [['COPY', ['register', 24, 4], [['register', 0, 4]]]]], '8bf0', [], 0),
        0x107: ([0x107, 3, 'ADD', [['INT_ADD', esp, [esp, ['const', 8, 4]]]]], '83c408', [], 0),
    }


class SearchPrefix(unittest.TestCase):
    def test_shape_requires_agreement_across_sources(self):
        for pc, index, value, reason in [
            (0x100, 2, [4], 'slash push'), (0x100, 1, '6a5c', 'slash push'),
            (0x102, 1, '53', 'source push'), (0x103, 1, 'ffd5', 'CALL EBX'),
            (0x103, 2, [4], 'CALL EBX'), (0x105, 1, '8bfa', 'EAX result'),
            (0x107, 1, '83c404', 'cdecl cleanup'),
        ]:
            with self.subTest(pc=pc, field=index):
                data = fixture()
                item = list(data[pc])
                item[index] = value
                data[pc] = tuple(item)
                with self.assertRaisesRegex(ValueError, reason):
                    flow.check_call(data, 0x100, 0x103)

    def test_return_word_is_a_dword_at_the_exact_resume(self):
        for replacement in (['const', 0x104, 4], ['const', 0x105, 2], ['ram', 0x105, 4]):
            with self.subTest(value=replacement):
                data = fixture()
                data[0x103][0][3][2][2][2] = replacement
                with self.assertRaisesRegex(ValueError, 'CALL EBX'):
                    flow.check_call(data, 0x100, 0x103)

    def test_shared_value_cannot_hide_a_second_esp_definition(self):
        data = fixture()
        data[0x107][0][3].append(['COPY', ['register', 16, 4], [['const', 0, 4]]])
        with self.assertRaisesRegex(ValueError, 'cdecl cleanup'):
            flow.check_call(data, 0x100, 0x103)

    def test_byte_agreement_cannot_hide_changed_pointer_register(self):
        data = fixture()
        data[0x102][0][3][0][2][0] = ['register', 24, 4]
        with self.assertRaisesRegex(ValueError, 'source push'):
            flow.check_call(data, 0x100, 0x103)


if __name__ == '__main__':
    unittest.main()
