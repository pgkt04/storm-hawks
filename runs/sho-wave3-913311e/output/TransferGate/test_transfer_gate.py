"""Static negative controls. Only the verifier runs; rows and byte strings are data."""

from copy import deepcopy
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from transfer_gate import Fact, Mismatch, Unknown, candidate, verify_transfer


class TransferTests(unittest.TestCase):
    def test_relative_sign_and_wrap(self):
        for enc, site, after, target in [
            ('eb80', 0x200, 0x202, 0x182), ('ebfc', 0, 2, 0xfffffffe),
            ('e9f0ffffff', 0x1000, 0x1005, 0xff5), ('e902000000', 0xfffffffB, 0, 2),
        ]:
            data = bytes.fromhex(enc)
            row = [site, len(data), 'JMP', [['BRANCH', None, [['ram', target, 4]]]]]
            with self.subTest(enc=enc):
                fact = verify_transfer(row, data)
                self.assertEqual(fact, Fact(site, 'JMP.rel8' if len(data) == 2 else 'JMP.rel32',
                                            after, 0, target))
                row[3][-1][2][0][0] = 'const'
                with self.assertRaises(Mismatch):
                    verify_transfer(row, data)

    def test_call_next_address_not_destination(self):
        row = [0x1000, 5, 'CALL', [
            ['INT_SUB', ['register', 16, 4], [['register', 16, 4], ['const', 4, 4]]],
            ['STORE', None, [['space', 'ram', 0], ['register', 16, 4], ['const', 0x1005, 4]]],
            ['CALL', None, [['ram', 0xff0, 4]]]]]
        data = bytes.fromhex('e8ebffffff')
        self.assertEqual(verify_transfer(row, data), Fact(0x1000, 'CALL.rel32', 0x1005, -4,
                                                         0xff0, 0x1005))
        row[3][1][2][-1][1] = 0xff0
        with self.assertRaises(Mismatch):
            verify_transfer(row, data)

    def test_unsigned_cleanup(self):
        for cleanup in (0, 1, 0x7fff, 0x8000, 0xffff):
            row = [0x1000, 3, 'RET', [
                ['LOAD', ['register', 644, 4], [['space', 'ram', 0], ['register', 16, 4]]],
                ['INT_ADD', ['register', 16, 4], [['register', 16, 4], ['const', 4, 4]]],
                ['INT_ADD', ['register', 16, 4], [['register', 16, 4], ['const', cleanup, 4]]],
                ['RETURN', None, [['register', 644, 4]]]]]
            data = b'\xc2' + cleanup.to_bytes(2, 'little')
            with self.subTest(cleanup=cleanup):
                self.assertEqual(verify_transfer(row, data), Fact(0x1000, 'RET.imm16', 0x1003,
                                                                  4 + cleanup, cleanup=cleanup))
                row[3][2][2][-1][1] = cleanup + 4
                with self.assertRaises(Mismatch):
                    verify_transfer(row, data)

    def test_esp_operand_snapshot(self):
        row = [0x1000, 2, 'CALL', [
            ['COPY', ['unique', 32, 4], [['register', 16, 4]]],
            ['INT_SUB', ['register', 16, 4], [['register', 16, 4], ['const', 4, 4]]],
            ['STORE', None, [['space', 'ram', 0], ['register', 16, 4], ['const', 0x1002, 4]]],
            ['CALLIND', None, [['unique', 32, 4]]]]]
        data = b'\xff\xd4'
        self.assertEqual(verify_transfer(row, data), Fact(0x1000, 'CALL.register', 0x1002, -4,
                                                         pushed_return=0x1002))
        row[3][0], row[3][1] = row[3][1], row[3][0]
        with self.assertRaises(Mismatch):
            verify_transfer(row, data)

    def test_unhandled_not_accepted(self):
        self.assertFalse(candidate('INT3', b'\xcc'))
        self.assertTrue(candidate('NOP', b'\xe8\0\0\0\0'))
        for encoding in ('cb', 'ca0400', '66c3', '66e80000', 'ff18', 'ff28', 'cc'):
            data = bytes.fromhex(encoding)
            with self.subTest(encoding=encoding), self.assertRaises(Unknown):
                verify_transfer([0, len(data), 'RET', []], data)


def mutations(row, data):
    """Change one independent field, operation, or serialized operand byte at a time."""
    for i in range(1, len(data)):
        yield f'byte {i}', row, data[:i] + bytes([data[i] ^ 1]) + data[i+1:]
    yield 'length', [row[0], row[1]+1, *row[2:]], data
    yield 'mnemonic', [*row[:2], 'NOP', row[3]], data
    yield 'extra op', [*row[:3], row[3] + [row[3][-1]]], data
    for i, (name, out, args) in enumerate(row[3]):
        without = deepcopy(row)
        del without[3][i]
        yield f'op {i} missing', without, data
        if i:
            swapped = deepcopy(row)
            ops = swapped[3]
            ops[i-1], ops[i] = ops[i], ops[i-1]
            yield f'op {i} reordered', swapped, data
        if name in ('CALL', 'CALLIND', 'BRANCH', 'BRANCHIND'):
            flipped = deepcopy(row)
            flipped[3][i][0] = name[:-3] if name.endswith('IND') else name + 'IND'
            yield f'op {i} directness', flipped, data
        for j, node in enumerate([out, *args]):
            if node is None:
                continue
            for k, value in enumerate(('const' if node[0] != 'const' else 'ram',
                                       node[1] ^ 1 if type(node[1]) is int else 'io', 2)):
                altered = deepcopy(row)
                op = altered[3][i]
                (op[2][j-1] if j else op[1])[k] = value
                yield f'op {i} node {j} field {k}', altered, data


class ObservedTests(unittest.TestCase):
    def test_observed_and_single_faults(self):
        report = json.loads(samples.read_text(encoding='utf-8'))
        self.assertFalse(report['problems'])
        self.assertEqual(set(report['forms']), set(report['examples']))
        count = 0
        for form, sample in report['examples'].items():
            row, data = sample['row'], bytes.fromhex(sample['bytes'])
            self.assertEqual(verify_transfer(row, data), Fact(**sample['fact']))
            for label, altered, changed in mutations(row, data):
                with self.subTest(form=form, mutation=label), self.assertRaises((Mismatch, Unknown)):
                    verify_transfer(altered, changed)
                count += 1
        print(f"Observed samples: {len(report['examples'])}; deliberate changes checked: {count}")


if __name__ == '__main__':
    samples = Path(sys.argv.pop(1))
    unittest.main()
