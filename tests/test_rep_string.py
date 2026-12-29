"""Synthetic P-Code rows only. Run from repo root: python -I -B <path>/test_rep_string.py."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse
import rep_string

# Independent fixtures; no generated templates, client bytes or game addresses.
PC, OWNER = 0x720, 0x600
VALUES = {
    'MOVSB.REP': ('f3a4', 1, 86016, 76032, '0404'),
    'MOVSD.REP': ('f3a5', 4, 92672, 82688, '0404'),
    'STOSW.REP': ('66f3ab', 2, 89344, None, '04'),
    'STOSD.REP': ('f3ab', 4, 92672, None, '04'),
}


def reg(n, w=4):
    return ['register', n, w]


def tmp(n, w=4):
    return ['unique', n, w]


def k(n):
    return ['const', n, 4]


def fixture(name, pc=PC):
    raw, w, d, s, selectors = VALUES[name]
    raw = bytes.fromhex(raw)
    guard = tmp(103168, 1)
    ops = [['INT_EQUAL', guard, [reg(4), k(0)]],
           ['CBRANCH', None, [['ram', pc + len(raw), 4], guard]],
           ['INT_SUB', reg(4), [reg(4), k(1)]]]
    for index, saved in ((28, d), (24, s)):
        if saved is None:
            continue
        ops.extend([['COPY', tmp(saved), [reg(index)]],
                    ['INT_ADD', tmp(saved+256), [reg(index), k(w)]],
                    ['INT_ZEXT', tmp(saved+512), [reg(522, 1)]],
                    ['INT_MULT', tmp(saved+768), [k(2*w), tmp(saved+512)]],
                    ['INT_SUB', reg(index), [tmp(saved+256), tmp(saved+768)]]])
    space = ['space', 'ram', 0]
    value = reg(0, w)
    if s is not None:
        value = tmp(s+1280, w)
        ops.append(['LOAD', value, [space, tmp(s)]])
    ops.extend([['COPY', tmp(d+1280, w), [value]],
                ['STORE', None, [space, tmp(d), tmp(d+1280, w)]],
                ['BRANCH', None, [['ram', pc, 4]]]])
    return [pc, len(raw), name, ops], raw, bytes.fromhex(selectors)


class RepString(unittest.TestCase):
    def test_exact_forms_relocate(self):
        for name, (_, width, _, _, _) in VALUES.items():
            for pc in (PC, 0xff123000):
                args = fixture(name, pc)
                self.assertEqual(rep_string.check(*args).width, width)
                row, raw, widths = args
                row[0] += 1  # stale loop and exit edges after relocation
                with self.assertRaisesRegex(Refuse, 'shape'):
                    rep_string.check(row, raw, widths)

    def test_helper_width_and_polarity(self):
        for form, (code, width, _, src, _) in VALUES.items():
            pc = 0x12345
            args = fixture(form, pc)
            spelling = ('store_string' if src is None else 'move_string') + f'<{width}>'
            # branch(owner, true_edge, false_edge, repeat): don't swap the exit and loop.
            for owner in (0, OWNER):
                self.assertEqual(rep_string.lower(*args, owner),
                                 f'return branch({owner:#x},0x12345,{pc+len(bytes.fromhex(code)):#x},'
                                 f'{spelling}(m,0x12345));')

    def test_prefix_and_form_identity(self):
        for name in VALUES:
            row, raw, widths = fixture(name)
            for wrong in (raw[1:], b'\xf2'+raw[1:], b'\x67'+raw, b'\x64'+raw, raw[::-1],
                          raw+b'\x90', raw[:-1]+bytes([raw[-1] ^ 1])):
                for size in {len(raw), len(wrong)}:
                    with self.subTest(name=name, wrong=wrong, size=size), self.assertRaises(Refuse):
                        rep_string.check([row[0], size, *row[2:]], wrong, widths)
            for wrong in ('MOVSD', 'MOVSW.REP', 'STOSB.REP', 'CMPSB.REPE', 'STOSQ.REP', None):
                with self.subTest(wrong=wrong), self.assertRaises(Refuse):
                    rep_string.check([row[0], row[1], wrong, row[3]], raw, widths)

    def test_widths_are_per_memory_operand(self):
        for name in VALUES:
            row, raw, widths = fixture(name)
            for wrong in (None, b'', widths[1:], widths+b'\x04', b'\x08'+widths[1:],
                          widths[:-1]+b'\x08', bytearray(widths)):
                with self.subTest(name=name, wrong=wrong), self.assertRaisesRegex(Refuse, 'selector-width'):
                    rep_string.check(row, raw, wrong)

    def test_mutated_semantics_are_not_recognized(self):
        # Independently change all classes of architectural effect. Path starts at ops.
        changes = [((0, 2, 0), reg(4, 2)), ((0, 0), 'INT_NOTEQUAL'), ((0, 2, 1), k(1)),
                   ((1, 2, 0, 1), PC), ((1, 2, 1), reg(518, 1)), ((2, 2, 1), k(2)),
                   ((3, 2, 0), reg(24)), ((4, 2, 1), k(1)), ((5, 2, 0), reg(518, 1)),
                   ((6, 2, 0), k(4)), ((7, 0), 'INT_ADD'), ((8, 2, 0), reg(28)),
                   ((12, 1), reg(20)), ((13, 2, 0), ['space', 'io', 0]),
                   ((13, 2, 1), reg(24)), ((13, 1, 2), 2), ((14, 2, 0), reg(0)),
                   ((15, 2, 0), ['space', 'ram', 4]), ((15, 2, 1), reg(28)),
                   ((15, 2, 2), tmp(83968)), ((16, 2, 0, 1), PC+2)]
        for path, replacement in changes:
            row, raw, widths = fixture('MOVSD.REP')
            node = row[3]
            for index in path[:-1]:
                node = node[index]
            node[path[-1]] = replacement
            with self.subTest(path=path), self.assertRaisesRegex(Refuse, 'shape'):
                rep_string.check(row, raw, widths)
        for wrong in (reg(0, 4), reg(1, 2), tmp(90624, 2)):
            row, raw, widths = fixture('STOSW.REP')
            row[3][-3][2] = [wrong]  # exact implicit AX, not EAX, AH:*, or a temporary
            with self.assertRaisesRegex(Refuse, 'shape'):
                rep_string.check(row, raw, widths)

    def test_complete_order_and_scalar_types(self):
        row, raw, widths = fixture('MOVSB.REP')
        ops = row[3]
        variants = [ops[1:], ops[:-1], [*ops, ['COPY', reg(0), [k(0)]]],
                    [*ops[:13], ops[14], ops[13], *ops[15:]]]
        for number in (True, 1.0):
            bad = deepcopy(ops)
            bad[2][2][1][1] = number
            variants.append(bad)
        for bad in variants:
            with self.assertRaisesRegex(Refuse, 'shape'):
                rep_string.check([*row[:3], bad], raw, widths)
        for bad_pc in (False, 1.0, -1, 0xfffffffe, 1 << 32):
            with self.assertRaisesRegex(Refuse, 'address'):
                rep_string.check([bad_pc, *row[1:]], raw, widths)


if __name__ == '__main__':
    unittest.main()
