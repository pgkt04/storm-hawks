"""Synthetic byte/graph pairs. No guest instruction, memory or arithmetic evaluation."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import packed_move_shape as shape
from emit import Refuse, TEXT


PC = 0x510000
RAM = ['space', 'ram', 0]


def r(off, width=4):
    return ['register', off, width]


def u(off, width=4):
    return ['unique', off, width]


def op(code, out, *args):
    return [code, out, list(args)]


def move(data, load, xmm, base, disp=None):
    ops, ptr, value = [], r(base), u(42496, 16)
    if disp is not None:
        ptr = u(30208 if base == 16 else 26112)
        terms = [r(base), ['const', disp, 4]]
        ops.append(['INT_ADD', ptr, terms[::-1] if base == 16 else terms])
    if load:
        ops += [op('LOAD', value, RAM, ptr), op('COPY', u(900864, 16), value)]
        ops += [op('COPY', r(xmm+i), u(900864+i)) for i in (0, 4, 8, 12)]
    else:
        ops += [op('COPY', value, r(xmm, 16)), op('STORE', None, RAM, ptr, value)]
    raw = bytes.fromhex(data)
    return [PC, len(raw), 'MOVUPS', ops], raw, b'\x04'


def shuffle(data, dst, src, fields):
    right = [u(n) for n in (1285376, 1285632, 1285888, 1286144)]
    left = [u(n) for n in (1286400, 1286656, 1286912, 1287168)]
    ops = [op('COPY', slot, r(reg+4*i)) for reg, bank in ((src, right), (dst, left))
           for i, slot in enumerate(bank)]
    for j, field in enumerate(fields):
        bank = (left, left, right, right)[j]
        a, b, c, d = map(u, (1203712, 1204480, 1205504, 1206528))
        for i, product in enumerate((a, b, c, d)):
            test, mask = u(product[1]-512, 1), u(product[1]-256)
            ops += [op('INT_EQUAL', test, ['const', field, 1], ['const', i, 1]),
                    op('INT_ZEXT', mask, test), op('INT_MULT', product, mask, bank[i])]
            if i == 1:
                ops.append(op('INT_ADD', u(1204736), a, b))
            elif i == 2:
                ops.append(op('INT_ADD', u(1205760), u(1204736), c))
        ops.append(op('INT_ADD', r(dst+4*j), u(1205760), d))
    return [PC, 4, 'SHUFPS', ops], bytes.fromhex(data), b''


def cases():
    yield move('0f1133', False, 0x1380, 12)
    yield move('0f117c24f4', False, 0x13c0, 16, 0xfffffff4)
    yield move('0f105daa', True, 0x12c0, 20, 0xffffffaa)
    yield move('0f10642401', True, 0x1300, 16, 1)
    yield shuffle('0fc6ee1b', 0x1340, 0x1380, (3, 2, 1, 0))
    yield shuffle('0fc6ffe4', 0x13c0, 0x13c0, (0, 1, 2, 3))


def mutations(node):
    if type(node) is list:
        for i, item in enumerate(node):
            for changed in mutations(item):
                yield [*node[:i], changed, *node[i+1:]]
    elif type(node) is int:
        yield node ^ 1
        if node in (0, 1):
            yield bool(node)
        elif node in (4, 16):
            yield float(node)
    elif node is None:
        yield r(0)
    else:
        yield node + '!'


class PackedMoveTests(unittest.TestCase):
    def reject(self, row, raw, widths):
        with self.assertRaises(Refuse):
            shape.lower(row, raw, widths)

    def test_register_numbers_signed_displacements_and_selector_order(self):
        plans = [shape.decode(*case) for case in cases()]
        self.assertEqual([(p.load, p.xmm, p.address.base, p.address.disp) for p in plans[:4]],
                         [(False, 6, 12, 0), (False, 7, 16, 0xfffffff4),
                          (True, 3, 20, 0xffffffaa), (True, 4, 16, 1)])
        self.assertEqual(plans[4:], [shape.Shuffle(5, 6, 0x1b), shape.Shuffle(7, 7, 0xe4)])

    def test_every_typed_edge_and_operation_is_required(self):
        for row, raw, widths in cases():
            ops = row[3]
            for changed in mutations(ops):
                self.reject([*row[:3], changed], raw, widths)
            for i in range(len(ops)):
                self.reject([*row[:3], ops[:i] + ops[i+1:]], raw, widths)
            self.reject([*row[:3], ops + ops[:1]], raw, widths)

    def test_alias_does_not_license_swapped_snapshots(self):
        # Even with equal src/dst and identical selectors, low and high
        # output circuits are not allowed to exchange snapshot banks.
        row, raw, widths = shuffle('0fc6db55', 0x12c0, 0x12c0, (1, 1, 1, 1))
        for lane in range(4):
            for term in (2, 5, 9, 13):
                ops = row[3].copy()
                i = 8 + 15*lane + term
                _, result, (mask, saved) = ops[i]
                ops[i] = op('INT_MULT', result, mask, u(saved[1] + (-1024 if lane < 2 else 1024)))
                self.reject([*row[:3], ops], raw, widths)

    def test_selector_identity_and_address_order(self):
        for selector in (['space', 'ram', False], ['const', 417, 4], ['space', 'register', 0]):
            row, raw, widths = move('0f11542404', False, 0x1280, 16, 4)
            row[3][-1][2][0] = selector
            self.reject(row, raw, widths)
        row, raw, widths = move('0f11542404', False, 0x1280, 16, 4)
        row[3][0][2].reverse()
        self.reject(row, raw, widths)
        self.reject(*move('0f105daa', True, 0x12c0, 20, 0xaa))  # zero-extended disp8
        self.reject(*move('0f101b', True, 0x12c0, 12))  # bare load not witnessed
        self.reject(*move('0f111d', False, 0x12c0, 20))  # missing absolute address
        self.reject(*move('0f11db', False, 0x12c0, 12))  # register MOVUPS
        self.reject(*shuffle('0fc62e1b', 0x1340, 0x1380, (3, 2, 1, 0)))  # memory SHUFPS

    def test_byte_prefix_extent_and_sidecar_mutations(self):
        for row, raw, widths in cases():
            for i in range(len(raw)):
                for bit in range(8):
                    changed = raw[:i] + bytes([raw[i] ^ (1 << bit)]) + raw[i+1:]
                    self.reject(row, changed, widths)
            for prefix in (0x66, 0x67, 0x64, 0xf0, 0xf2, 0xf3):
                self.reject([PC, len(raw)+1, *row[2:]], bytes([prefix])+raw, widths)
            for bad in (None, bytearray(widths), b'\x08', b'\x04\x04', b'' if widths else b'\x04'):
                self.reject(row, raw, bad)
            for pc in (True, TEXT[0]-1, TEXT[1]-1, float(PC)):
                self.reject([pc, *row[1:]], raw, widths)
            self.reject([PC, float(len(raw)), *row[2:]], raw, widths)
            self.reject(row, bytearray(raw), widths)
            self.reject(row, raw[:-1], widths)
            self.reject(row, raw+b'\0', widths)


if __name__ == '__main__':
    unittest.main()
