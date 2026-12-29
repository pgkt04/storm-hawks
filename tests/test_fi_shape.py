"""Original synthetic graph controls. Run from the repository root with python -I -B."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import fi_shape
from emit import Refuse


PC = 0x414243
# Independent bytes and expected fields: in particular f9, f0 and the disp32
# here are signed displacements; no specimen is sourced from a game row.
CASES = (
    ('FIADD', 'da4424f9', 16, 0xfffffff9, 0x7600, 0xa9d00, 'FLOAT_ADD', 'add'),
    ('FISUB', 'da64240f', 16, 15,         0x7600, 0xb8300, 'FLOAT_SUB', 'subtract'),
    ('FIMUL', 'da4c24f0', 16, 0xfffffff0, 0x7600, 0xb1d00, 'FLOAT_MULT', 'multiply'),
    ('FIMUL', 'da4fff',   28, 0xffffffff, 0x6600, 0xb1d00, 'FLOAT_MULT', 'multiply'),
    ('FIMUL', 'da8e785634f2', 24, 0xf2345678, 0x6800, 0xb1d00, 'FLOAT_MULT', 'multiply'),
    ('FIDIV', 'da71ac',   4, 0xffffffac,  0x6600, 0xac300, 'FLOAT_DIV', 'divide'),
    ('FIDIV', 'da737e',  12, 126,         0x6600, 0xac300, 'FLOAT_DIV', 'divide'),
)


def fixture(case):
    name, hexbytes, base, disp, eaoff, wideoff, opcode, _ = case
    raw = bytes.fromhex(hexbytes)
    reg, offset = ('register', base, 4), ('const', disp, 4)
    ea, word, wide = ('unique', eaoff, 4), ('unique', 0xa300, 4), ('unique', wideoff, 10)
    st = ('register', 0x1100, 10)
    ops = [['INT_ADD', ea, [offset, reg] if base == 16 else [reg, offset]],
           ['COPY', ('register', 0x10ac, 4), [('const', PC, 4)]],
           ['LOAD', word, [('space', 'ram', 0), ea]],
           ['INT2FLOAT', wide, [word]],
           [opcode, st, [st, wide]]]
    return [PC, len(raw), name, ops], raw


class MixedShape(unittest.TestCase):
    def test_addresses_and_operation_direction(self):
        for case in CASES:
            with self.subTest(raw=case[1]):
                row, raw = fixture(case)
                addr, op = fi_shape.decode(row, raw, b'\x04')
                self.assertEqual((addr.base, addr.index, addr.scale, addr.disp, op),
                                 (case[2], None, 1, case[3], case[-1]))
                # Reversing even the commutative row isn't the same witness.
                row[3][4][2].reverse()
                with self.assertRaises(Refuse):
                    fi_shape.lower(row, raw, b'\x04')

    def test_rejects_encoding_neighbors(self):
        row, raw = fixture(CASES[1])
        # m16; real m32; reverse; indexed SIB; segment prefix; register form;
        # truncated displacement; trailing data; same shape with stale d8.
        for encoded in ('de64240f', 'd864240f', 'da6c240f', 'da64200f',
                        '64da64240f', 'dae0', 'da6424', 'da64240f00', 'da6424ff'):
            with self.subTest(encoded=encoded), self.assertRaises(Refuse):
                bad = bytes.fromhex(encoded)
                fi_shape.lower([PC, len(bad), *row[2:]], bad, b'\x04')
        with self.assertRaises(Refuse):
            fi_shape.lower([PC, len(raw), 'FIADD', row[3]], raw, b'\x04')

    def test_rejects_selector_and_type_drift(self):
        row, raw = fixture(CASES[5])
        for widths in (None, bytearray(b'\x04'), b'', b'\x02', b'\x08', b'\x04\x04'):
            with self.subTest(widths=widths), self.assertRaises(Refuse):
                fi_shape.lower(row, raw, widths)
        replacements = [
            (0, 2, [('register', 12, 4), ('const', 0xffffffac, 4)]),  # cross-base
            (1, 2, [('const', PC + 1, 4)]),
            (2, 2, [('const', 417, 4), ('unique', 0x6600, 4)]),  # no compressed selector
            (2, 2, [('space', 'rom', 0), ('unique', 0x6600, 4)]),
            (2, 2, [('space', 'ram', 4), ('unique', 0x6600, 4)]),
            (2, 2, [('space', 'ram', 0), ('unique', 0x7600, 4)]),
            (3, 0, 'FLOAT2FLOAT'),
            (3, 2, [('unique', 0xa300, 2)]),
            (4, 1, ('register', 0x1110, 10)),  # ST(1) destination
            (4, 0, 'FLOAT_MULT'),
        ]
        for ordinal, field, replacement in replacements:
            with self.subTest(ordinal=ordinal, field=field, value=replacement), self.assertRaises(Refuse):
                modified, raw = fixture(CASES[5])
                modified[3][ordinal][field] = replacement
                fi_shape.lower(modified, raw, b'\x04')

    def test_rejects_consistent_but_unwitnessed_temporaries_and_order(self):
        # Connecting all the uses of a renamed or retyped temporary does not
        # allow a different exporter signature, including a wider LOAD+convert.
        for i, j, k, node in [(0, 2, 1, ('unique', 0x6700, 4)),
                              (2, 3, 0, ('unique', 0xa300, 10)),
                              (3, 4, 1, ('unique', 0xac400, 10))]:
            with self.subTest(node=node), self.assertRaises(Refuse):
                row, raw = fixture(CASES[-1])
                ops = row[3]
                ops[i][1] = ops[j][2][k] = node
                fi_shape.lower(row, raw, b'\x04')
        for kind in ('extra', 'reorder', 'address-order'):
            with self.subTest(kind=kind), self.assertRaises(Refuse):
                row, raw = fixture(CASES[0])
                ops = row[3]
                if kind == 'extra':
                    ops.append(ops[1])
                elif kind == 'reorder':
                    ops[1], ops[2] = ops[2], ops[1]
                else:
                    ops[0][2].reverse()
                fi_shape.lower(row, raw, b'\x04')


if __name__ == '__main__':
    unittest.main()
