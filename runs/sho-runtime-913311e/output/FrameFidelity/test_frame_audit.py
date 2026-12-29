"""Synthetic controls for frame_audit.py. Every byte string and address here is invented."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import frame_audit as fa

fa.BASE, fa.TEXT, fa.OPEN, fa.CLOSE = 0, (0, 0x200), 0x100, 0x180


def rel(site, target, op=0xe8):
    return bytes([op]) + (target - site - 5).to_bytes(4, 'little', signed=True)


def image(size=b'\x6a\x10', ret=b'\xc3', extra=()):
    data = bytearray(b'\x90' * 0x200)
    push = 0x27 - len(size) - 5
    data[push:0x27] = size + b'\x68\x11\x22\x33\x44'
    data[0x27:0x2c] = rel(0x27, fa.OPEN)
    data[0x40:0x46] = rel(0x40, fa.CLOSE) + ret
    for at, raw in extra:
        data[at:at + len(raw)] = raw
    return bytes(data)


def edges(data):
    return fa.byte_edges(data, fa.references(data, (fa.OPEN, fa.CLOSE)))


class Bytes(unittest.TestCase):
    def test_pair(self):
        self.assertEqual(edges(image()), {0x27: (0x100, 0x2c, 'open', 16, 0x40, 0x20), 0x40: (0x180, 0x45, 'close', 16, 0x27, 0x20)})
        self.assertEqual(edges(image(b'\x68\x90\x00\x00\x00'))[0x27][3:], (0x90, 0x40, 0x1d))
        self.assertEqual(edges(image(ret=b'\xc2'))[0x40][3], 16)

    def test_refusals(self):
        for data in (image(b'\x6a\x04'), image(b'\x6a\x12'), image(b'\x6a\xf0'), image(ret=b'\x90'),
                     image(extra=[(0x60, rel(0x60, fa.OPEN))]), image(extra=[(0x60, rel(0x60, fa.CLOSE))]),
                     image(extra=[(0x30, rel(0x30, fa.OPEN)), (0x60, rel(0x60, fa.CLOSE))])):
            with self.assertRaises(SystemExit):
                edges(data)

    def test_other_references(self):
        data = image(extra=[(0x60, rel(0x60, fa.OPEN, 0xe9)), (0x70, b'\x0f' + rel(0x71, fa.CLOSE, 0x84)),
                            (0xf0, b'\xeb\x0e'), (0x1f0, (0x180).to_bytes(4, 'little'))])
        kinds = {(v, k) for v, k, _ in fa.references(data, (fa.OPEN, fa.CLOSE))}
        self.assertLessEqual({(0x60, 'jmp'), (0x70, 'jcc'), (0xf0, 'short'), (0x1f0, 'absolute')}, kinds)


def rows(*items):
    return {va: (1, owner, form, kind, target, '') for va, owner, form, kind, target in items}


class Flow(unittest.TestCase):
    def test_may_return(self):
        sites = rows((1, 1, 'RET', 'ret', None),
                     (2, 2, 'CALL', 'call', 1), (3, 2, 'RET', 'ret', None),
                     (4, 4, 'CALL', 'stop', None), (5, 4, 'RET', 'ret', None),
                     (6, 6, 'CALL', 'call', 4), (7, 6, 'RET', 'ret', None),
                     (8, 8, 'CALL', 'call', 8), (9, 8, 'RET', 'ret', None),
                     (10, 10, 'JMP', 'branch', 2), (11, 11, 'JMP', 'branch', 4),
                     (12, 12, 'CALL', 'call', 10), (13, 12, 'RET', 'ret', None))
        self.assertEqual(fa.may_return(sites), {1, 2, 10, 12})

    def test_stack_values(self):
        esp, ebp, temp = ['register', 16, 4], ['register', 20, 4], ['unique', 1, 4]
        push = [['INT_SUB', esp, [esp, ['const', 4, 4]]], ['STORE', None, [['space', 'ram', 0], esp, temp]]]
        self.assertEqual(fa.evaluate(push, {16: -8, 20: -4}), {16: -12, 20: -4})
        self.assertEqual(fa.evaluate([['COPY', esp, [ebp]]], {16: -40, 20: -4})[16], -4)
        self.assertIsNone(fa.evaluate([['LOAD', temp, [['space', 'ram', 0], ebp]], ['COPY', esp, [temp]]], {16: 0, 20: 0})[16])
        self.assertIsNone(fa.evaluate([['INT_SUB', esp, [esp, ['register', 0, 4]]]], {16: 0, 20: 0})[16])


if __name__ == '__main__':
    unittest.main()
