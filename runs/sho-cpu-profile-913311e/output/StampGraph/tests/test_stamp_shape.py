"""Static synthetic records: only the complete RDTSC graph may select the service."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
from stamp_shape import lower


RAW = b'\x0f\x31'
OPS = [['CALLOTHER', ['unique', 577024, 8], [['const', 76, 4]]],
       ['SUBPIECE', ['register', 8, 4], [['unique', 577024, 8], ['const', 4, 4]]],
       ['SUBPIECE', ['register', 0, 4], [['unique', 577024, 8], ['const', 0, 4]]]]


def row(ops=OPS, *, va=0x414243, size=2, form='RDTSC'):
    return [va, size, form, ops]


class StampShape(unittest.TestCase):
    def refuses(self, record, raw=RAW, widths=b''):
        with self.assertRaises(Refuse):
            lower(record, raw, widths)

    def test_same_instruction_at_unrelated_addresses(self):
        for va in (TEXT[0], 0x414243, TEXT[1] - 2):
            self.assertEqual(lower(row(va=va), RAW, b''), ['guest_rdtsc(m,s,pc);'])

    def test_encoding_is_the_entire_unprefixed_slice(self):
        for raw in (b'', RAW[:1], RAW[1:], b'\x31\x0f', b'\x0f\x32', b'\x0f\x01\xf9',
                    b'\x66' + RAW, b'\xf3' + RAW, RAW + b'\x90', bytearray(RAW), memoryview(RAW)):
            with self.subTest(raw=raw):
                self.refuses(row(), raw)
        for widths in (None, [], bytearray(), b'\x00', b'\x04', b'\x08'):
            self.refuses(row(), widths=widths)

    def test_record_extent_and_mnemonic(self):
        for bad in (None, {}, row()[:-1], row() + [None], row(size=2.0), row(size=3),
                    row(va=True), row(va=float(TEXT[0])), row(va=TEXT[0] - 1), row(va=TEXT[1] - 1),
                    row(va=0xffffffff), row(form='RDTSCP'), row(form=b'RDTSC')):
            self.refuses(bad)

    def test_effect_order_and_arity(self):
        for changed in (OPS[1:], OPS[:-1], [OPS[0], OPS[2], OPS[1]], OPS + [OPS[0]],
                        [OPS[0], OPS[1], OPS[1]], [OPS[0], OPS[2]],
                        OPS + [['COPY', ['register', 4, 4], [['register', 0, 4]]]]):
            self.refuses(row(changed))
        for index, (_opcode, _out, args) in enumerate(OPS):
            for wrong in (args[1:], args + [['register', 4, 4]], list(reversed(args)) if len(args) > 1 else None):
                ops = deepcopy(OPS)
                ops[index][2] = wrong
                self.refuses(row(ops))
            ops = deepcopy(OPS)
            ops[index][0] = 'COPY'
            self.refuses(row(ops))
            ops[index].append(None)
            self.refuses(row(ops))

    def test_each_typed_operand_and_edge(self):
        for i, (_op, out, args) in enumerate(OPS):
            for j, node in enumerate([out, *args]):
                kind, off, size = node
                # Reject an altered space, offset or width, including values equal
                # under loose Python equality. Each occurrence mutates independently.
                for bad in ([kind, off + 1, size], [kind, off, size // 2],
                            ['ram', off, size], [kind, float(off), size], [kind, off, float(size)],
                            [kind, off, size, 0], [kind, off], None):
                    with self.subTest(op=i, operand=j, bad=bad):
                        ops = deepcopy(OPS)
                        if j == 0:
                            ops[i][1] = bad
                        else:
                            ops[i][2][j - 1] = bad
                        self.refuses(row(ops))
        ops = deepcopy(OPS)
        ops[2][2][1][1] = False  # not the extraction offset 0
        self.refuses(row(ops))

    def test_swapped_halves_or_consistent_but_foreign_graph(self):
        for field in ('destination', 'offset', 'temporary'):
            ops = deepcopy(OPS)
            if field == 'destination':
                ops[1][1], ops[2][1] = ops[2][1], ops[1][1]
            elif field == 'offset':
                ops[1][2][1], ops[2][2][1] = ops[2][2][1], ops[1][2][1]
            else:
                for node in (ops[0][1], ops[1][2][0], ops[2][2][0]):
                    node[1] += 256
            self.refuses(row(ops))


if __name__ == '__main__':
    unittest.main()
