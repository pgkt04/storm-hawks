"""Invented rows, with no listing, executable or numeric operands."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
from log_scale_shape import lower


RAW = {'F2XM1': bytes.fromhex('d9f0'), 'FYL2X': bytes.fromhex('d9f1'), 'FSCALE': bytes.fromhex('d9fd')}


def st(i):
    return ['register', 4352 + 16 * i, 10]


def row_for(form, va=0x600003):
    ops = [['COPY', ['register', 4268, 4], [['const', va, 4]]]]
    if form == 'F2XM1':
        ops.append(['CALLOTHER', st(0), [['const', 105, 4], st(0)]])
    elif form == 'FYL2X':
        ops.append(['CALLOTHER', ['unique', 765696, 10], [['const', 119, 4], st(0)]])
        ops.append(['FLOAT_MULT', st(1), [st(1), ['unique', 765696, 10]]])
        ops.extend(['COPY', st(i), [st(i + 1)]] for i in range(7))
    else:
        ops.append(['CALLOTHER', st(0), [['const', 113, 4], st(0), st(1)]])
    return [va, 2, form, ops]


class LogScaleShapes(unittest.TestCase):
    def test_graph_opcode_and_mnemonic_are_jointly_required(self):
        for va in (TEXT[0], TEXT[1] - 2):
            accepted = []
            for graph in RAW:
                for mnemonic in RAW:
                    for encoding, raw in RAW.items():
                        row = row_for(graph, va)
                        row[2] = mnemonic
                        try:
                            lower(row, raw, b'')
                        except Refuse:
                            continue
                        accepted.append((graph, mnemonic, encoding))
            self.assertEqual(accepted, [(form, form, form) for form in RAW])

    def test_reject_missing_spurious_and_mistyped_evidence(self):
        for form, raw in RAW.items():
            row = row_for(form)
            for data, widths in ((raw[:1], b''), (b'\x9b' + raw, b''), (raw + b'\0', b''),
                                 (bytearray(raw), b''), (raw, None), (raw, bytearray()), (raw, b'\4')):
                with self.subTest(form=form, data=data, widths=widths), self.assertRaises(Refuse):
                    lower(row, data, widths)
            for wrong in (row[:-1], row_for(form, TEXT[0] - 1), row_for(form, TEXT[1] - 1),
                          [row[0], 2.0, *row[2:]], [row[0], 2, [], row[3]]):
                with self.subTest(form=form, row=wrong), self.assertRaises(Refuse):
                    lower(wrong, raw, b'')

    def test_every_node_including_userop_id_and_fip_is_literal(self):
        for form, raw in RAW.items():
            for index, (_, out, inputs) in enumerate(row_for(form)[3]):
                for position, node in enumerate([out, *inputs]):
                    for field, wrong in ((0, 'ram'), (1, node[1] + 1), (2, 10 if node[2] == 4 else 4),
                                         (1, float(node[1])), (2, float(node[2]))):
                        row = row_for(form)
                        op = row[3][index]
                        target = op[1] if not position else op[2][position - 1]
                        target[field] = wrong
                        with self.subTest(form=form, op=index, node=position, field=field, wrong=wrong), \
                                self.assertRaises(Refuse):
                            lower(row, raw, b'')

    def test_no_missing_reordered_or_extra_effects(self):
        for form, raw in RAW.items():
            row = row_for(form)
            ops = row[3]
            for i, (_, out, args) in enumerate(ops):
                for replacement in ([], [ops[i], ops[i]], [['INT_MULT', out, args]],
                                    [['COPY', out, []]], [[ops[i][0], out, args + [st(0)]]]):
                    wrong = ops[:i] + replacement + ops[i+1:]
                    with self.subTest(form=form, i=i, ops=wrong), self.assertRaises(Refuse):
                        lower([*row[:3], wrong], raw, b'')
            for i in range(1, len(ops)):
                wrong = ops.copy()
                wrong[i-1], wrong[i] = wrong[i], wrong[i-1]
                with self.subTest(form=form, swapped=i), self.assertRaises(Refuse):
                    lower([*row[:3], wrong], raw, b'')

    def test_operand_order_and_consistent_but_wrong_log_temporary(self):
        scale = row_for('FSCALE')
        scale[3][1][2][1:] = [st(1), st(0)]
        product = row_for('FYL2X')
        product[3][2][2].reverse()
        renamed = row_for('FYL2X')
        renamed[3][1][1][1] = renamed[3][2][2][1][1] = 765952
        for row in (scale, product, renamed):
            with self.subTest(row=row), self.assertRaises(Refuse):
                lower(row, RAW[row[2]], b'')


if __name__ == '__main__':
    unittest.main()
