"""Static FNSTSW disagreement cases. No guest operation is evaluated."""
import sys
import unittest
from pathlib import Path


sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import status_shape as shape
from emit import Refuse, TEXT


AX = ('register', 0, 2)
FSW = ('register', 0x10a2, 2)
COPY = ('COPY', AX, (FSW,))
RAW = b'\xdf\xe0'


def row(*, pc=TEXT[0]+0x70, size=2, form='FNSTSW', ops=(COPY,)):
    return pc, size, form, ops


class StatusShapeTests(unittest.TestCase):
    def test_no_missing_or_spurious_selector(self):
        for bad in (None, (), bytearray(), memoryview(b''), b'\x00', b'\x04'):
            with self.subTest(side=bad), self.assertRaises(Refuse):
                shape.lower(row(), RAW, bad)

    def test_no_waiting_prefixed_memory_control_or_other_register_alias(self):
        for raw in (b'\x9b'+RAW, b'\x66'+RAW, b'\xf3'+RAW, b'\xdd\x38', b'\xd9\x38',
                    b'\xdf\xe1', b'\xe0\xdf', RAW[:1], RAW+b'\x00', bytearray(RAW)):
            with self.subTest(raw=raw), self.assertRaises(Refuse):
                shape.lower(row(size=len(raw)), raw, b'')
        for form in ('FSTSW', 'FNSTCW', 'SAHF', 'fnstsw', None):
            with self.subTest(form=form), self.assertRaises(Refuse):
                shape.lower(row(form=form), RAW, b'')

    def test_extent_and_record_are_exact(self):
        for bad in (row(pc=TEXT[0]-1), row(pc=TEXT[1]-1), row(pc=float(TEXT[0])),
                    row(size=2.0), row(size=True), row(size=1), row()[:3], (*row(), [])):
            with self.subTest(bad=bad), self.assertRaises(Refuse):
                shape.lower(bad, RAW, b'')
        # Open upper bound applies to the final byte, not the exclusive end.
        shape.check(row(pc=TEXT[1]-2), RAW, b'')

    def test_no_wrong_slice_alias_or_python_scalar_coercion(self):
        for destination in (('register', 0, 4), ('register', 1, 1), ('register', 4, 2),
                            ('register', False, 2), ('register', 0, 2.0), ('unique', 0, 2)):
            with self.subTest(destination=destination), self.assertRaises(Refuse):
                shape.lower(row(ops=[('COPY', destination, [FSW])]), RAW, b'')
        for source in (('register', 0x10a0, 2), ('register', 0x10a2, 1),
                       ('register', 0x10a2, 4), ('register', float(0x10a2), 2),
                       ('ram', 0x10a2, 2), ('const', 0, 2), ('register', 0x1090, 1)):
            with self.subTest(source=source), self.assertRaises(Refuse):
                shape.lower(row(ops=[('COPY', AX, [source])]), RAW, b'')

    def test_no_extra_missing_or_rewired_effects(self):
        for ops in ([], [COPY, COPY], [['COPY', FSW, [AX]]], [['INT_ZEXT', AX, [FSW]]],
                    [['COPY', AX, []]], [['COPY', AX, [FSW, FSW]]], [['COPY', AX, FSW]],
                    [['COPY', None, [FSW]]], [COPY, ['COPY', ('register', 0x10ac, 4), [('const', 0, 4)]]],
                    [['LOAD', AX, [('space', 'ram', 0), ('const', 0, 4)]]]):
            with self.subTest(ops=ops), self.assertRaises(Refuse):
                shape.lower(row(ops=ops), RAW, b'')


if __name__ == '__main__':
    unittest.main()
