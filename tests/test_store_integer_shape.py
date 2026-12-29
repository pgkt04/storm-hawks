"""Pure structural FISTP matcher fixtures. No input instruction is run."""
from pathlib import Path
import sys
import unittest


sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import store_integer_shape as shape
from emit import Refuse, TEXT


PC = TEXT[0] + 0x1234
ESP = ['register', 16, 4]
RAM = ['space', 'ram', 0]
ST = [['register', 0x1100 + i*16, 10] for i in range(8)]
FIP = ['register', 0x10ac, 4]
ADDR = ['unique', 0x100, 4]
VALUE = ['unique', 0x200, 10]


def record(size=4, width=8, disp=0x30, pc=PC):
    """An invented typed record; address and operand size are independent of the bytes supplied."""
    word = ['unique', 0x300, width]
    ops = [] if size == 3 else [['INT_ADD', ADDR, [['const', disp, 4], ESP]]]
    ops += [['COPY', FIP, [['const', pc, 4]]], ['ROUND', VALUE, [ST[0]]]]
    ops += [['COPY', ST[i], [ST[i+1]]] for i in range(7)]
    ops += [['TRUNC', word, [VALUE]], ['STORE', None, [RAM, ESP if size == 3 else ADDR, word]]]
    return [pc, size, 'FISTP', ops]


BYTES = bytes.fromhex('df7c2430')
WIDTHS = b'\x04'


class StoreIntegerShapeTests(unittest.TestCase):
    def reject(self, row, data=BYTES, widths=WIDTHS):
        with self.assertRaises(Refuse):
            shape.lower(row, data, widths)

    def test_address_and_ordinals_in_each_envelope(self):
        # Signed offsets are checked against the typed u32 literal; [esp] has
        # no address operation and every subsequent ordinal shifts down one.
        for data, width, disp, fip in ((bytes.fromhex('df3c24'), 8, 0, 0),
                                       (bytes.fromhex('df7c2480'), 8, 0xffffff80, 1),
                                       (bytes.fromhex('dfbc24feffffff'), 8, 0xfffffffe, 1),
                                       (bytes.fromhex('db5c2401'), 4, 1, 1)):
            with self.subTest(data=data):
                plan = shape.decode(record(len(data), width, disp), data, WIDTHS)
                self.assertEqual((plan.width, plan.address.base, plan.address.index,
                                  plan.address.scale, plan.address.disp), (width, 16, None, 1, disp))
                self.assertEqual((plan.fip_op, plan.round_op, *plan.pop_ops, plan.trunc_op,
                                  plan.memory_op), tuple(range(fip, fip+11)))

    def test_unwitnessed_encodings_do_not_inherit_the_service(self):
        for data in (b'\x66'+BYTES, b'\x67'+BYTES, b'\x9b'+BYTES, BYTES[:-1], BYTES+b'\x00',
                     bytes.fromhex('df5c2430'),  # m16 FISTP
                     bytes.fromhex('db1c24'), bytes.fromhex('db9c2430000000'),  # unseen m32 EAs
                     bytes.fromhex('df3d30000000'), bytes.fromhex('df7d30'),  # absolute/EBP
                     bytes.fromhex('df7c6430'), bytes.fromhex('df7c0430'),  # other SIBs
                     bytes.fromhex('db542430'), bytes.fromhex('dd4c2430'),  # FIST, FISTTP
                     bytes.fromhex('dffc24')):
            with self.subTest(data=data):
                row = record()
                row[1] = len(data)
                self.reject(row, data)
        for form in ('FIST', 'FISTTP', 'FSTP', 'fistp', None):
            with self.subTest(form=form):
                row = record()
                row[2] = form
                self.reject(row)
        self.reject(record(), bytearray(BYTES))
        self.reject(record(), bytes.fromhex('db5c2430'))  # m32 bytes cannot authorize TRUNC/m64

    def test_extent_and_address_must_match_the_byte_slice(self):
        for pc in (TEXT[0]-1, TEXT[1]-3, True):
            self.reject(record(pc=pc))
        self.reject(record()[:3])
        self.reject(record(size=7))
        self.reject(record(disp=0x80), bytes.fromhex('df7c2480'))  # not zero-extended
        self.reject(record(disp=0x31))
        row = record()
        row[3][0][2].reverse()  # correct expression mathematically, wrong SIB IR
        self.reject(row)
        row = record()
        row[3][0][2][1] = ['register', 20, 4]
        self.reject(row)
        no_disp = record(size=3)
        no_disp[3][-1][2][1] = ADDR
        self.reject(no_disp, bytes.fromhex('df3c24'))
        row = record(disp=0)
        row[1] = 3  # [esp] does not describe an explicit INT_ADD(0, ESP)
        self.reject(row, bytes.fromhex('df3c24'))

    def test_missing_extra_or_retyped_selectors(self):
        for widths in (None, (), b'', b'\x02', b'\x08', b'\x04\x04', bytearray(WIDTHS)):
            with self.subTest(widths=widths):
                self.reject(record(), widths=widths)
        for selector in (['const', 417, 4], ['space', 'ram', 4], ['space', 'ram', False],
                         ['space', 'register', 0], ['ram', 0, 4], None):
            with self.subTest(selector=selector):
                row = record()
                row[3][-1][2][0] = selector
                self.reject(row)

    def test_no_misplaced_or_implicit_fip(self):
        for op in (['COPY', FIP, [['const', PC+1, 4]]], ['COPY', ['register', 0x10a2, 4], [['const', PC, 4]]],
                   ['COPY', FIP, [['const', PC, 8]]]):
            row = record()
            row[3][1] = op
            self.reject(row)
        row = record()
        del row[3][1]
        self.reject(row)
        row = record()
        row[3][1:3] = reversed(row[3][1:3])
        self.reject(row)

    def test_each_logical_pop_copy_has_an_exact_ordinal_source_and_destination(self):
        for i in range(7):
            at = 3+i
            for change in ('delete', 'source', 'destination', 'narrow', 'swap-before'):
                with self.subTest(lane=i, change=change):
                    row = record()
                    ops = row[3]
                    if change == 'delete':
                        del ops[at]
                    elif change == 'source':
                        ops[at][2] = [ST[(i+2) % 8]]
                    elif change == 'destination':
                        ops[at][1] = ST[i+1]
                    elif change == 'narrow':
                        ops[at][1] = ['register', ST[i][1], 8]
                    else:
                        ops[at-1], ops[at] = ops[at], ops[at-1]
                    self.reject(row)
        row = record()
        row[3].insert(-2, ['COPY', ST[7], [ST[0]]])
        self.reject(row)

    def test_conversion_and_store_provenance(self):
        for index, replacement in ((2, ['TRUNC', VALUE, [ST[0]]]), (2, ['ROUND', VALUE, [ST[1]]]),
                                   (-2, ['TRUNC', ['unique', 0x300, 8], [ST[0]]]),
                                   (-2, ['TRUNC', ['unique', 0x300, 4], [VALUE]]),
                                   (-1, ['STORE', None, [RAM, ESP, ['unique', 0x300, 8]]]),
                                   (-1, ['STORE', None, [RAM, ADDR, VALUE]]),
                                   (-1, ['STORE', ADDR, [RAM, ADDR, ['unique', 0x300, 8]]])):
            with self.subTest(index=index, op=replacement):
                row = record()
                row[3][index] = replacement
                self.reject(row)
        for lo in (0x100, 0x103, 0x201, 0x209):  # overlaps pointer or the ROUND result
            row = record()
            word = ['unique', lo, 8]
            row[3][-2][1] = row[3][-1][2][-1] = word
            self.reject(row)
        # A second STORE is not a licensed extra effect.
        row = record(3)
        row[3].append(row[3][-1])
        self.reject(row, bytes.fromhex('df3c24'))


if __name__ == '__main__':
    unittest.main()
