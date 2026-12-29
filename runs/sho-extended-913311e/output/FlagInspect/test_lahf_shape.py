"""Synthetic LAHF byte, record, selector and raw-IR controls."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import lahf_shape as lahf
from emit import Refuse


PC = 0x401000
PREFIX = bytes(0x1000)


def reg(n):
    return ['register', n, 1]


def tmp(n):
    return ['unique', n, 1]


def const(n, size):
    return ['const', n, size]


# Written out, not derived from lahf_shape: a mistake there must not also be the expectation.
OPS = [['INT_LEFT', tmp(500224), [reg(519), const(7, 4)]],
       ['INT_LEFT', tmp(500480), [reg(518), const(6, 4)]],
       ['INT_OR', tmp(500736), [tmp(500224), tmp(500480)]],
       ['INT_LEFT', tmp(500992), [reg(516), const(4, 4)]],
       ['INT_OR', tmp(501248), [tmp(500736), tmp(500992)]],
       ['INT_LEFT', tmp(501504), [reg(514), const(2, 4)]],
       ['INT_OR', tmp(501760), [tmp(501248), tmp(501504)]],
       ['INT_OR', tmp(502016), [tmp(501760), const(2, 1)]],
       ['INT_OR', reg(1), [tmp(502016), reg(512)]]]


class LahfShape(unittest.TestCase):
    def refuse(self, why, ops=OPS, *, pc=PC, size=1, form='LAHF', image=PREFIX + b'\x9f', widths=b''):
        with self.assertRaisesRegex(Refuse, '^' + why + '$'):
            lahf.lower([pc, size, form, ops], image, widths)

    def test_exact_record(self):
        for tail in (b'', b'\xf6\xc4\x44'):
            self.assertEqual(lahf.lower([PC, 1, 'LAHF', OPS], PREFIX + b'\x9f' + tail, b''), ['lahf(s);'])
        # JSON arrays and tuples are the same record.
        frozen = tuple((op, tuple(out), tuple(map(tuple, args))) for op, out, args in OPS)
        self.assertEqual(lahf.lower((PC, 1, 'LAHF', frozen), PREFIX + b'\x9f', b''), ['lahf(s);'])

    def test_every_other_byte(self):
        for byte in range(256):
            if byte != 0x9f:
                self.refuse('lahf-encoding', image=PREFIX + bytes([byte]))
        self.refuse('lahf-encoding', image=PREFIX)
        self.refuse('lahf-encoding', image=bytearray(PREFIX + b'\x9f'))
        self.refuse('lahf-encoding', image=None)

    def test_extent_and_form(self):
        # A prefixed spelling is a different record, even if the hardware would ignore the prefix.
        for prefix in (0x66, 0x67, 0xf2, 0xf3, 0x2e):
            self.refuse('lahf-extent', size=2, image=PREFIX + bytes([prefix, 0x9f]))
        for size in (0, True, 1.0, '1'):
            self.refuse('lahf-extent', size=size)
        for pc in (float(PC), True, PC - 1, 0x8a37f7, -1):
            self.refuse('lahf-extent', pc=pc)
        for form in ('SAHF', 'lahf', 'LAHF ', None):
            self.refuse('lahf-form', form=form)
        for row in (None, [], [PC, 1, 'LAHF'], [PC, 1, 'LAHF', OPS, 0]):
            with self.assertRaisesRegex(Refuse, 'lahf-record'):
                lahf.lower(row, PREFIX + b'\x9f', b'')

    def test_no_memory_selector(self):
        for widths in (b'\x04', b'\x08', None, [], ''):
            self.refuse('lahf-selector-width', widths=widths)

    def test_every_operation_and_order(self):
        for i in range(len(OPS)):
            self.refuse('lahf-shape', OPS[:i] + OPS[i + 1:])
            self.refuse('lahf-shape', OPS[:i + 1] + OPS[i:])
            if i:
                self.refuse('lahf-shape', OPS[:i - 1] + [OPS[i], OPS[i - 1]] + OPS[i + 1:])
        for ops in (None, [], {}, OPS + [['COPY', reg(516), [const(0, 1)]]], OPS + [['COPY', reg(0), [reg(1)]]]):
            self.refuse('lahf-shape', ops)

    def test_every_field(self):
        for i, (op, out, args) in enumerate(OPS):
            for bad in ('INT_XOR', 'INT_ADD', 'INT_RIGHT', None):
                ops = deepcopy(OPS)
                ops[i][0] = bad
                self.refuse('lahf-shape', ops)
            for n, node in enumerate([out, *args]):
                for field, bad in ((0, 'ram'), (1, node[1] + 1), (1, float(node[1])), (2, 2), (2, True), (2, 1.0)):
                    ops = deepcopy(OPS)
                    ([ops[i][1]] + ops[i][2])[n][field] = bad
                    with self.subTest(i=i, n=n, field=field, bad=bad):
                        self.refuse('lahf-shape', ops)
            ops = deepcopy(OPS)
            ops[i][2].reverse()
            self.refuse('lahf-shape', ops)

    def test_af_cannot_be_dropped_or_replaced(self):
        for node in (const(0, 1), const(1, 1), reg(512), reg(523)):
            ops = deepcopy(OPS)
            ops[3][2][0] = node
            self.refuse('lahf-shape', ops)
        ops = deepcopy(OPS)
        del ops[3:5]
        ops[4][2][0] = tmp(500736)
        self.refuse('lahf-shape', ops)


if __name__ == '__main__':
    unittest.main()
