"""Standalone, artificial row fixtures only. No executable, listing or guest state."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
from log_constant_shape import lower


# Known identities, independent of the matcher's tables. Synthetic instruction
# addresses below are deliberately uncorrelated with the export.
CASES = (
    ('FLDLN2', b'\xd9\xed', 722432, 4604418534313441775),
    ('FLDL2E', b'\xd9\xea', 720128, 4609176140021203710),
    ('FLDLG2', b'\xd9\xec', 721664, 4599094494223104511),
)


def row_for(case, *, va=0x600003):
    form, _, tmp, literal = case
    regs = [['register', i, 10] for i in range(0x1100, 0x1180, 16)]
    ops = [['COPY', ['register', 4268, 4], [['const', va, 4]]],
           ['FLOAT2FLOAT', ['unique', tmp, 10], [['const', literal, 8]]]]
    ops.extend(['COPY', regs[j].copy(), [regs[j-1].copy()]] for j in range(7, 0, -1))
    ops.append(['COPY', regs[0].copy(), [['unique', tmp, 10]]])
    return [va, 2, form, ops]


class LogLiteralShapes(unittest.TestCase):
    def test_three_independent_witnesses_must_agree(self):
        accepted = []
        for graph in CASES:
            for name, *_ in CASES:
                for _, raw, *_ in CASES:
                    row = row_for(graph)
                    row[2] = name
                    try:
                        lower(row, raw, b'')
                    except Refuse:
                        continue
                    accepted.append((graph[0], name, raw))
        self.assertEqual(accepted, [(name, name, raw) for name, raw, *_ in CASES])

    def test_same_value_or_output_type_does_not_excuse_wrong_graph(self):
        for case in CASES:
            for path, replacement in (
                ((1, 2, 0, 1), case[3] + 1),  # off-by-one literal
                ((1, 2, 0, 0), 'ram'),        # guest memory, not a constant
                ((1, 2, 0, 2), 10),           # not a binary64 token
                ((3, 1, 2), 10.0),            # compares equal but not an integer byte width
                ((0, 2, 0, 1), 0x600004),     # wrong FIP
                ((1, 0), 'INT2FLOAT'),        # integer conversion
                ((9, 2, 0, 1), case[2] + 1), # final COPY reads a different temporary
                ((0, 2), [['const', 0x600003, 4], ['const', 0, 4]]),
            ):
                with self.subTest(form=case[0], path=path, replacement=replacement):
                    row = row_for(case)
                    node = row[3]
                    for index in path[:-1]:
                        node = node[index]
                    node[path[-1]] = replacement
                    with self.assertRaises(Refuse):
                        lower(row, case[1], b'')

    def test_push_is_complete_ordered_and_has_no_extra_effect(self):
        case = CASES[0]
        row = row_for(case)
        ops = row[3]
        for wrong in (ops[:2] + [ops[3], ops[2]] + ops[4:],
                      ops[:5] + [ops[6]] + ops[6:], ops[:-1], ops + [ops[0]]):
            with self.subTest(ops=wrong), self.assertRaises(Refuse):
                lower([*row[:3], wrong], case[1], b'')

    def test_missing_or_spurious_evidence(self):
        case = CASES[0]
        for raw, widths in ((b'\xd9', b''), (b'\x9b' + case[1], b''),
                            (bytearray(case[1]), b''), (case[1], b'\x04'),
                            (case[1], None), (case[1], bytearray())):
            with self.subTest(raw=raw, widths=widths), self.assertRaises(Refuse):
                lower(row_for(case), raw, widths)
        for address in (TEXT[0]-1, TEXT[1]-1):
            with self.subTest(address=address), self.assertRaises(Refuse):
                lower(row_for(case, va=address), case[1], b'')


if __name__ == '__main__':
    unittest.main()
