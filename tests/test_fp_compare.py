"""Synthetic indexed-record checks for fp_compare. No instruction or P-Code execution."""
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import fp_compare as fp
from emit import Refuse
from x87_shapes import Address


PC = 0x410123
FIP = ['COPY', ['register', 0x10ac, 4], [['const', PC, 4]]]
ZERO = ['const', 0, 1]
CC = [['register', n, 1] for n in range(4240, 4244)]
C0, C1, C2, C3 = CC
FSW = ['register', 4258, 2]
CF, PF, AF, ZF, SF, OF = (['register', n, 1] for n in (512, 514, 516, 518, 519, 523))
ST = [['register', 4352 + 16 * i, 10] for i in range(8)]
POP = [['COPY', ST[i], [ST[i + 1]]] for i in range(7)]


def tmp(n, size=1):
    return ['unique', 0x100 + 16 * n, size]


def clone(ops):
    return json.loads(json.dumps(ops))  # Separate repeated references before mutating a single occurrence.


def conditions(right, flags):
    nan = [['FLOAT_NAN', tmp(0), [ST[0]]], ['FLOAT_NAN', tmp(1), [right]]]
    if flags:
        return nan + [
            ['BOOL_OR', PF, [tmp(0), tmp(1)]],
            ['FLOAT_EQUAL', tmp(2), [ST[0], right]], ['INT_OR', ZF, [PF, tmp(2)]],
            ['FLOAT_LESS', tmp(3), [ST[0], right]], ['INT_OR', CF, [PF, tmp(3)]],
            ['COPY', OF, [ZERO]], ['COPY', AF, [ZERO]], ['COPY', SF, [ZERO]],
            ['INT_AND', FSW, [FSW, ['const', 65023, 2]]], ['COPY', C1, [ZERO]]]
    pack = []
    for i, shift in enumerate((8, 9, 10, 14)):
        pack += [['INT_ZEXT', tmp(4+i, 2), [CC[i]]],
                 ['INT_LEFT', tmp(8+i, 2), [tmp(4+i, 2), ['const', shift, 4]]]]
        if i:
            pack.append(['INT_OR', FSW if i == 3 else tmp(11+i, 2),
                         [tmp(8 if i == 1 else 10+i, 2), tmp(8+i, 2)]])
    return [['COPY', C1, [ZERO]]] + nan + [
        ['BOOL_OR', C2, [tmp(0), tmp(1)]],
        ['FLOAT_LESS', tmp(2), [ST[0], right]], ['INT_OR', C0, [C2, tmp(2)]],
        ['FLOAT_EQUAL', tmp(3), [ST[0], right]], ['INT_OR', C3, [C2, tmp(3)]]] + pack


# first byte, first ModRM, pops, quiet, integer flags
REG = {'FCOM': (0xd8, 0xd0, 0, False, False), 'FCOMP': (0xd8, 0xd8, 1, False, False),
       'FUCOM': (0xdd, 0xe0, 0, True, False), 'FUCOMP': (0xdd, 0xe8, 1, True, False),
       'FCOMPP': (0xde, 0xd8, 2, False, False), 'FUCOMPP': (0xda, 0xe8, 2, True, False),
       'FCOMI': (0xdb, 0xf0, 0, False, True), 'FCOMIP': (0xdf, 0xf0, 1, False, True),
       'FUCOMIP': (0xdf, 0xe8, 1, True, True)}


def register(form, i):
    first, second, pops, _, flags = REG[form]
    ops = ([] if form == 'FUCOM' else [FIP]) + conditions(ST[i], flags) + POP * pops
    return [PC, 2, form, clone(ops)], bytes((first, second + i)), b''


def memory(width, pop, absolute=None):
    opcode = 0xd8 if width == 4 else 0xdc
    group = 0x18 if pop else 0x10
    if absolute is not None:
        encoding = bytes((opcode, group | 5)) + absolute.to_bytes(4, 'little')
        ops = [FIP]
        value = ['ram', absolute, width]
        selectors = b''
    else:
        # [ESP + 8*EDX - 12]: SIB puts the sign-extended displacement first.
        encoding = bytes((opcode, group | 0x44, 0xd4, 0xf4))
        value = tmp(19, width)
        ops = [['INT_ADD', tmp(16, 4), [['const', 0xfffffff4, 4], ['register', 16, 4]]],
               ['INT_MULT', tmp(17, 4), [['register', 8, 4], ['const', 8, 4]]],
               ['INT_ADD', tmp(18, 4), [tmp(16, 4), tmp(17, 4)]], FIP,
               ['LOAD', value, [['space', 'ram', 0], tmp(18, 4)]]]
        selectors = b'\x04'
    ops += [['FLOAT2FLOAT', tmp(20, 10), [value]]] + conditions(tmp(20, 10), False) + POP * pop
    return [PC, len(encoding), 'FCOMP' if pop else 'FCOM', clone(ops)], encoding, selectors


class CompareTest(unittest.TestCase):
    def refuse(self, row, data, widths):
        with self.assertRaises(Refuse):
            fp.lower(row, data, widths)

    def test_register_sources_and_effects(self):
        for form, (_, _, pops, quiet, flags) in REG.items():
            for i in range(8):
                args = register(form, i)
                if pops == 2 and i != 1:
                    self.refuse(*args)   # PP has no variable ModRM lane
                    continue
                with self.subTest(form=form, i=i):
                    plan = fp.decode(*args)
                    self.assertEqual((plan.src, plan.width, plan.pops, plan.quiet, plan.flags),
                                     (i, 0, pops, quiet, flags))
                    body = fp.lower(*args)
                    where = 'Site::whole_instruction,1' if form == 'FUCOM' else ('0,1' if flags else '0,2')
                    out = '&flags' if flags else 'nullptr'
                    self.assertIn(f'.compare(Insn{{pc,2}},{where},{i},{pops},{str(quiet).lower()},{out});',
                                  body[int(flags)])
                    self.assertIn('throw Fault', body[1 + int(flags)])
                    tail = ['s.set_flag(512,(flags>>0)&1u);', 's.set_flag(514,(flags>>2)&1u);',
                            's.set_flag(518,(flags>>6)&1u);', 's.set_flag(523,0);',
                            's.set_flag(516,0);', 's.set_flag(519,0);'] if flags else []
                    self.assertEqual(body[2 + int(flags):], tail + ['s.retire();'])

    def test_memory_source_width_and_provenance(self):
        for width in (4, 8):
            for pop in (0, 1):
                for absolute in (None, 0x100000000 - width):
                    args = memory(width, pop, absolute)
                    plan = fp.decode(*args)
                    self.assertEqual((plan.width, plan.pops, plan.quiet, plan.flags), (width, pop, False, False))
                    if absolute is None:
                        self.assertEqual(plan.src, Address(16, 8, 8, 0xfffffff4))
                        expected = 'Insn{pc,4},3,7,5,4,u32(0xfffffff4u+s.reg(16,4)+s.reg(8,4)*8)'
                    else:
                        self.assertEqual(plan.src, Address(None, None, 1, absolute))
                        expected = f'Insn{{pc,6}},0,3,1,1,u32({absolute:#x}u)'
                    self.assertIn(f'.compare_mem({expected},{width},{str(bool(pop)).lower()});', fp.lower(*args)[0])
                self.refuse(*memory(width, pop, 0x100000001 - width))

    def test_no_undocumented_or_unwitnessed_form(self):
        for name, opcode in [('FCOM', 'dc d1'), ('FCOMP', 'dc d9'), ('FCOMP', 'de d9'),
                             ('FUCOMP', 'dd e1'), ('FCOMIP', 'df e9'), ('FCOMI', 'db e9')]:
            row, _, widths = register(name, 1)
            self.refuse(row, bytes.fromhex(opcode), widths)
        row, _, widths = register('FCOMI', 1)
        row[2] = 'FUCOMI'  # No approved non-popping FUCOMI signature.
        self.refuse(row, b'\xdb\xe9', widths)
        row, data, widths = memory(4, 1)
        for opcode in (0xda, 0xde, 0xdd, 0xdb, 0xdf, 0xdc):
            self.refuse(row, bytes([opcode]) + data[1:], widths)
        for prefix in (0x66, 0x67, 0x64, 0xf0, 0xf2, 0xf3, 0x9b):
            self.refuse([PC, 5, *row[2:]], bytes([prefix]) + data, widths)
        for bad in (b'\xd8\x5c', data[:-1], data + b'\0', data[:2] + b'\x94\xf4', data[:3] + b'\x0c'):
            self.refuse([PC, len(bad), *row[2:]], bad, widths)

    def test_exact_selector_and_extent(self):
        row, data, widths = memory(8, 1)
        for bad in (None, b'', b'\x01', b'\x02', b'\x08', b'\x04\x04', bytearray(widths)):
            self.refuse(row, data, bad)
        for bad in (['const', 417, 4], ['space', 'ram', False], ['space', 'ram', 4], ['space', 'io', 0]):
            row[3][4][2][0] = bad
            self.refuse(row, data, widths)
        for row, data, _ in (register('FCOMP', 0), memory(8, 0, 0x123456)):
            self.refuse(row, data, widths)
            for bad in (None, b'', data[:-1], bytearray(data)):
                self.refuse(row, bad, b'')
            for bad in (None, row[1:], [PC, len(data), [], row[3]], [*row[:3], [None]]):
                self.refuse(bad, data, b'')
            for pc in (0, 0x8a37f6, 0xffffffff, True):
                bad = clone(row)
                bad[0] = bad[3][0][2][0][1] = pc
                self.refuse(bad, data, b'')

    def test_all_effects_are_required(self):
        for row, data, widths in (register('FUCOM', 5), register('FCOMPP', 1), register('FUCOMIP', 7),
                                  memory(8, 1), memory(4, 0, 0xa12300)):
            ops = row[3]
            self.refuse([*row[:3], ops + [FIP]], data, widths)
            for i, (code, out, inputs) in enumerate(ops):
                with self.subTest(form=row[2], operation=i, code=code):
                    self.refuse([*row[:3], ops[:i] + ops[i + 1:]], data, widths)
                    if i and ops[i - 1] != ops[i]:
                        self.refuse([*row[:3], ops[:i - 1] + [ops[i], ops[i - 1]] + ops[i + 1:]], data, widths)
                    for changed in (['OTHER', out, inputs], [code, None, inputs], [code, out, inputs * 2]):
                        self.refuse([*row[:3], ops[:i] + [changed] + ops[i + 1:]], data, widths)
                    if len(inputs) == 2:
                        self.refuse([*row[:3], ops[:i] + [[code, out, inputs[::-1]]] + ops[i + 1:]], data, widths)
                    for node in (out, *inputs):
                        old = node[2]
                        node[2] = True if old == 1 else 1
                        self.refuse(row, data, widths)
                        node[2] = old
                        if type(node[1]) is int:
                            node[1] ^= 1
                            self.refuse(row, data, widths)
                            node[1] ^= 1

    def test_no_temporary_aliases_even_with_consistent_uses(self):
        for overlap in (tmp(16, 4)[1], tmp(19, 8)[1] + 7, 0xfffffff7):
            row, data, widths = memory(8, 0)
            for _, out, inputs in row[3]:
                for node in (out, *inputs):
                    if node == tmp(20, 10):
                        node[1] = overlap
            self.refuse(row, data, widths)


if __name__ == '__main__':
    unittest.main()
