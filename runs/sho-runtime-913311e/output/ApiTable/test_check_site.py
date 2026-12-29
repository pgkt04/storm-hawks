"""Synthetic negatives for the shape check and the closure walk."""
import struct, sys, unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import check_site as c, surface as s

BASE = c.SITE - 0x100


def text(shape=c.SHAPE, extra=b""):
    data = bytearray(0x200)
    data[0xFC:0xFC + len(shape)] = shape
    data[0x180:0x180 + len(extra)] = extra
    return bytes(data)


class Shape(unittest.TestCase):
    def test_exact(self):
        c.check_shape(BASE, text())

    def test_every_byte_matters(self):
        for i in range(len(c.SHAPE)):
            bad = bytearray(c.SHAPE); bad[i] ^= 1
            with self.assertRaises(ValueError):
                c.check_shape(BASE, text(bytes(bad)))

    def test_second_reference_refused(self):
        with self.assertRaises(ValueError):
            c.check_shape(BASE, text(extra=b"\xa1" + struct.pack("<I", c.SLOT)))


class Closure(unittest.TestCase):
    def test_barrier_cycle_and_unowned(self):
        row = lambda va, target: {"va": hex(va), "target": hex(target) if target else ""}
        by_owner = {1: [row(1, 2), row(5, 9), row(6, 7)], 2: [row(2, 1), row(3, None)], 9: [row(9, 8)]}
        owner_at = {1: 1, 2: 2, 9: 9, 8: 8}.get
        seen, unowned = s.closure(by_owner, owner_at, [1], barrier=9)
        self.assertEqual(set(seen), {1, 2})
        self.assertEqual(unowned, {("0x6", 7)})


if __name__ == "__main__":
    unittest.main()
