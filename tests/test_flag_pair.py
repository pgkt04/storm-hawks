"""Synthetic bodies only: each control changes one fact the ID-toggle proof relies on."""
import copy
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import flag_pair as fp
from flag_pair import EAX, ECX, EDX, RAM, ESP, Refuse

SP = ['register', ESP, 4]
EDI = 28


def reg(n, size=4):
    return ['register', n, size]


def const(n, size=4):
    return ['const', n, size]


def push(r):
    t = ['unique', 100, 4]
    return 'PUSH', b'\x50', [['COPY', t, [reg(r)]], ['INT_SUB', SP, [SP, const(4)]], ['STORE', None, [RAM, SP, t]]]


def pop(r):
    t = ['unique', 200, 4]
    return 'POP', b'\x58', [['LOAD', t, [RAM, SP]], ['INT_ADD', SP, [SP, const(4)]], ['COPY', reg(r), [t]]]


def move(d, s):
    return 'MOV', b'\x8b\0', [['COPY', reg(d), [s if isinstance(s, list) else reg(s)]]]


def save(address, r):
    return 'MOV', b'\x89\0', [['STORE', None, [RAM, address, reg(r)]]]


def result_flags(value):
    masked, count, odd = ['unique', 300, 4], ['unique', 304, 1], ['unique', 308, 1]
    return [['INT_SLESS', reg(519, 1), [value, const(0)]], ['INT_EQUAL', reg(518, 1), [value, const(0)]],
            ['INT_AND', masked, [value, const(255)]], ['POPCOUNT', count, [masked]],
            ['INT_AND', odd, [count, const(1, 1)]], ['INT_EQUAL', reg(514, 1), [odd, const(0, 1)]]]


def xor(d, s):
    return 'XOR', b'\x33\0', [['COPY', reg(512, 1), [const(0, 1)]], ['COPY', reg(523, 1), [const(0, 1)]],
                              ['INT_XOR', reg(d), [reg(d), s]], *result_flags(reg(d))]


def sub(d, s):
    return 'SUB', b'\x2b\0', [['INT_LESS', reg(512, 1), [reg(d), reg(s)]], ['INT_SBORROW', reg(523, 1), [reg(d), reg(s)]],
                              ['INT_SUB', reg(d), [reg(d), reg(s)]], *result_flags(reg(d))]


PUSHFD, POPFD = ('PUSHFD', b'\x9c', fp.push_shape()), ('POPFD', b'\x9d', fp.pop_shape())
RET = 'RET', b'\xc3', [['LOAD', reg(644), [RAM, SP]], ['INT_ADD', SP, [SP, const(4)]], ['RETURN', None, [reg(644)]]]


def jump(target, flag=518):
    return 'JZ', b'\x74\0', [['CBRANCH', None, [['ram', target, 4], reg(flag, 1)]]]


def call(target):
    return 'CALL', b'\xe8\0\0\0\0', [['INT_SUB', SP, [SP, const(4)]], ['STORE', None, [RAM, SP, const(1)]],
                                     ['CALL', None, [['ram', target, 4]]]]


ID, BIT4 = const(1 << 21), const(1 << 4)
# Slot numbers: 1 PUSHFD, 5 XOR, 7 POPFD, 8 PUSHFD, 10 SUB, 11 JZ, 13 POPFD, 14 clears EAX.
BASE = [xor(EAX, reg(EAX)), PUSHFD, pop(EAX), move(ECX, EAX), move(EDI, const(0)), xor(EAX, ID), push(EAX), POPFD,
        PUSHFD, pop(EDX), sub(EDX, ECX), jump('end'), push(ECX), POPFD, xor(EAX, reg(EAX)), RET]


def assemble(steps, end=14):
    starts, va = [], 0x1000
    for _, raw, _ in steps:
        starts.append(va)
        va += len(raw)
    rows, image = [], b''.join(raw for _, raw, _ in steps)
    for at, (form, raw, ops) in zip(starts, steps):
        ops = copy.deepcopy(ops)
        if ops[-1][0] == 'CBRANCH' and ops[-1][2][0][1] == 'end':
            ops[-1][2][0][1] = starts[end]
        rows.append([at, len(raw), form, ops])
    return rows, lambda at, size: image[at - 0x1000:at - 0x1000 + size]


def prove(steps, end=14, incoming=()):
    rows, raw = assemble(steps, end)
    masks, runs = fp.prove(0x1000, rows, raw, incoming)
    return rows, masks, runs


def changed(index, *new):
    return BASE[:index] + list(new) + BASE[index + 1:]


class Shape(unittest.TestCase):
    def refuse(self, row, raw, widths=b'\x08'):
        with self.assertRaises(Refuse):
            fp.lower(row, raw, widths, {})

    def test_exact_forms(self):
        self.assertEqual(fp.lower([16, 1, 'PUSHFD', fp.push_shape()], b'\x9c', b'\x08', {16: 16}), 'pushfd(m,pc,0x10u);')
        self.assertEqual(fp.lower([16, 1, 'POPFD', fp.pop_shape()], b'\x9d', b'\x08', {}), 'popfd(m,pc,0x0u);')

    def test_encoding_and_width(self):
        row = [16, 1, 'PUSHFD', fp.push_shape()]
        for raw in (b'\x9d', b'\x66\x9c', b''):
            self.refuse(row, raw)
        self.refuse([16, 2, *row[2:]], b'\x66\x9c')
        self.refuse([16, True, *row[2:]], b'\x9c')
        self.refuse([16, 1, 'PUSHF', row[3]], b'\x9c')
        for widths in (b'', b'\x04', b'\x08\x08'):
            self.refuse(row, b'\x9c', widths)

    def test_every_operation_matters(self):
        for form, raw, ops in (PUSHFD, POPFD):
            for i in range(len(ops)):
                self.refuse([16, 1, form, ops[:i] + ops[i + 1:]], raw)
        ops = fp.push_shape()
        ops[0][2][1][1] = True
        self.refuse([16, 1, 'PUSHFD', ops], b'\x9c')


class Toggle(unittest.TestCase):
    def reason(self, why, steps, **kw):
        with self.assertRaises(Refuse) as caught:
            prove(steps, **kw)
        self.assertIn(why, str(caught.exception))

    def test_only_af_is_unknown_and_id_decides(self):
        rows, masks, runs = prove(BASE)
        self.assertEqual(masks, {rows[i][0]: 16 for i in (1, 7, 8, 13)})
        branch = rows[11][0]
        self.assertEqual(runs[False].branches, {branch: {1}})
        self.assertEqual(runs[True].branches, {branch: {0}})
        self.assertIn(('register', ECX), runs[True].residue)

    def test_known_af_needs_no_mask(self):
        _, masks, _ = prove(changed(0, sub(EAX, EAX)))
        self.assertEqual(set(masks.values()), {0})

    def test_inverted_unknown_bit(self):
        self.reason('inconsistent-placeholder', changed(5, xor(EAX, BIT4)))
        self.reason('inconsistent-placeholder', changed(5, xor(EAX, const(1 << 21 | 1 << 4))))

    def test_comparison_must_cancel(self):
        self.reason('unknown-flag-decides-branch', changed(10, sub(EDX, EDI)))
        # XOR also cancels, but AF itself is undefined afterwards.
        self.reason('unknown-flag-decides-branch', BASE[:10] + [xor(EDX, reg(ECX)), jump('end', 516)] + BASE[12:])

    def test_escapes(self):
        self.reason('unknown-flag-escapes-to-memory', changed(4, save(reg(EDI), ECX)))
        self.reason('unknown-flag-in-address', changed(4, save(reg(ECX), EDI)))
        self.reason('unknown-flag-in-returned-register', changed(14, move(EAX, ECX)))
        self.reason('unknown-flag-in-returned-register', changed(4, move(EDI, ECX)))
        self.reason('unknown-flag-in-call-register', changed(14, call(0x9000), xor(EAX, reg(EAX))))

    def test_flag_that_looks_known(self):
        # PF of a copied word depends on AF but would be defined at run time.
        self.reason('unknown-flag-looks-known', BASE[:14] + [xor(ECX, ID), xor(EDI, reg(EDI)), xor(ECX, ID),
                                                              move(EAX, const(0)), RET])

    def test_control(self):
        rows, _, _ = prove(BASE)
        self.reason('external-entry', BASE, incoming={rows[8][0]})
        self.reason('loop-or-out-of-body', BASE, end=2)
        self.reason('unbalanced-stack', changed(12, move(EDI, const(0))))
        self.reason('instruction:STD', changed(4, ('STD', b'\xfd', [['COPY', reg(522, 1), [const(1, 1)]]])))

    def test_system_bits_stay_strict(self):
        # An unknown DF/IF/ID never gets a mask; run-time reads stop instead.
        _, masks, _ = prove(BASE)
        self.assertFalse(any(m & ~0x8d5 for m in masks.values()))


class Residue(unittest.TestCase):
    def test_liveness(self):
        rows, _ = assemble([move(EAX, const(0)), xor(ECX, reg(ECX)), RET], 0)
        self.assertEqual(fp.liveness(rows, 0x1000, {ECX}), [])
        rows, _ = assemble([move(EAX, ECX), RET], 0)
        self.assertEqual(fp.liveness(rows, 0x1000, {ECX}), [('read', 0x1000, ECX), ('return', 0x1002, ECX)])
        rows, _ = assemble([call(0x9000), RET], 0)
        self.assertEqual(fp.liveness(rows, 0x1000, {ECX}), [('call', 0x1000, ECX)])


if __name__ == '__main__':
    unittest.main()
