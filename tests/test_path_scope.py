"""Synthetic ABI slices only. The immutable W6 fingerprints are deliberately not
replaced: exercise the isolated recognizers and the final emitted-row guard, not
an alternate collect() approval mechanism. No PE, export or report input.
"""
from copy import deepcopy
from dataclasses import replace
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import path_scope as scope


def reg(off, n=4):
    return ['register', off, n]


def number(n):
    return ['const', n, 4]


def temp(off):
    return ['unique', off, 4]


SP, ZF, RAM = reg(16), reg(518, 1), ['space', 'ram', 0]


def stack_store(value):
    return [['INT_SUB', SP, [SP, number(4)]], ['STORE', None, [RAM, SP, value]]]


def indirect(pc, slot):
    return [pc, 6, 'CALL', [['COPY', temp(388864), [['ram', slot, 4]]], *stack_store(number(pc + 6)),
                            ['CALLIND', None, [temp(388864)]]]]


def fixture():
    data = bytearray(0x4a6cc0)
    data[0x4a6cb4:] = b'BW_RES_PATH\x00'
    rows = {}

    def call(pc, slot):
        data[pc-0x400000:pc-0x400000+6] = b'\xff\x15' + slot.to_bytes(4, 'little')
        rows[pc] = indirect(pc, slot)

    def parent(pc, target):
        resume = pc + 5
        data[pc-0x400000:pc-0x400000+5] = b'\xe8' + (target - resume).to_bytes(4, 'little', signed=True)
        rows[pc] = [pc, 5, 'CALL', [*stack_store(number(resume)), ['CALL', None, [['ram', target, 4]]]]]

    def push(pc, src):
        literal = src[0] == 'const'
        t = temp(544512 if literal else 267520)
        rows[pc] = [pc, 5 if literal else 1, 'PUSH', [['COPY', t, [src]], *stack_store(t)]]

    def mov(pc, dst, src):
        rows[pc] = [pc, 2, 'MOV', [['COPY', dst, [src]]]]

    def address(pc, dst, offset):
        rows[pc] = [pc, 4, 'LEA', [['INT_ADD', temp(30208), [number(offset), SP]], ['COPY', dst, [temp(30208)]]]]

    def cleanup(pc, count):
        pair = [SP, number(count)]
        rows[pc] = [pc, 3, 'ADD', [['INT_CARRY', reg(512, 1), pair], ['INT_SCARRY', reg(523, 1), pair],
                                   ['INT_ADD', SP, pair]]]

    def branch(pc, size, dest):
        rows[pc] = [pc, size, 'JZ', [['CBRANCH', None, [['ram', dest, 4], ZF]]]]

    # These abstract slices stop at the flag def consumed by each branch.
    # They cannot serve as whole-IR fingerprints or as program instructions.
    for pc, iat, producer, skip, result, width in (
            (0x403739, 0x8a4838, 0x40372d, 0x4037fe, reg(8), 6),
            (0x4037b7, 0x8a4100, 0x4037b0, 0x4037ce, reg(0), 2)):
        mov(producer - 2, reg(4), reg(24))
        call(producer, 0x8a4354)
        push(producer + 6, reg(0))
        call(pc, iat)
        rows[pc+6] = [pc+6, 2, 'TEST', [
            ['COPY', reg(512, 1), [['const', 0, 1]]], ['COPY', reg(523, 1), [['const', 0, 1]]],
            ['INT_AND', temp(673280), [reg(0), reg(0)]], ['INT_SLESS', reg(519, 1), [temp(673280), number(0)]],
            ['INT_EQUAL', ZF, [temp(673280), number(0)]]]]
        branch(pc + 8, width, skip)
        use = pc + 8 + width
        address(use, result, 108)
        push(use + 4, result)
        mov(use + 5, reg(4), reg(24))
        call(use + 7, 0x8a43e0)
    address(0x403734, reg(4), 112)
    push(0x403738, reg(4))
    address(0x40379f, reg(4), 20)
    push(0x4037a3, reg(4))
    address(0x4037a4, reg(8), 112)
    push(0x4037a8, reg(8))
    push(0x4037a9, number(260))
    address(0x404078, reg(8), 72)
    push(0x40407c, reg(8))
    parent(0x404085, 0x403570)
    cleanup(0x40408a, 12)
    address(0x404e48, reg(4), 48)
    push(0x404e4d, reg(4))
    parent(0x404e56, 0x403570)
    cleanup(0x404e5b, 12)
    call(0x404827, 0x8a4668)
    parent(0x404880, 0x404190)
    mov(0x404885, reg(12, 1), reg(0, 1))
    rows[0x4041d4] = [0x4041d4, 2, 'XOR', [
        ['COPY', reg(512, 1), [['const', 0, 1]]], ['COPY', reg(523, 1), [['const', 0, 1]]],
        ['INT_XOR', reg(20), [reg(20), reg(20)]]]]
    push(0x4041ff, number(0x8a6cb4))
    call(0x404204, 0x8a4688)
    mov(0x40420a, reg(24), reg(0))
    cleanup(0x40420c, 4)
    rows[0x40420f] = [0x40420f, 2, 'CMP', [
        ['COPY', temp(404736), [reg(20)]], ['INT_LESS', reg(512, 1), [reg(24), temp(404736)]],
        ['INT_SBORROW', reg(523, 1), [reg(24), temp(404736)]], ['INT_SUB', temp(405248), [reg(24), temp(404736)]],
        ['INT_SLESS', reg(519, 1), [temp(405248), number(0)]], ['INT_EQUAL', ZF, [temp(405248), number(0)]]]]
    branch(0x404211, 2, 0x40428e)
    push(0x40422f, reg(24))
    call(0x40423f, 0x8a4334)
    bodies = {owner: {pc: r for pc, r in rows.items() if any(a <= pc < b for a, b in spans)}
              for owner, (spans, _) in scope.BODIES.items()}
    return bytes(data), bodies


class PathScope(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image, cls.bodies = fixture()

    def test_static_candidates_and_real_emission_shape(self):
        for use in (scope.PATH, scope.ENV):
            self.assertTrue(scope._eligible(use, self.image, self.bodies, scope.SYMBOL))
            self.assertFalse(scope._body_ok(use.owner, list(self.bodies[use.owner].values())))
            checked = scope._Checked(self.image, frozenset({use.pc}))
            row = self.bodies[use.owner][use.pc]
            self.assertEqual(scope.match(checked, tuple(row), use.owner, self.image), use.service)
            self.assertIsNone(scope.match(checked, row, use.owner+1, self.image))
            self.assertIsNone(scope.match(checked, row, use.owner, self.image[:-1]))
            self.assertIsNone(scope.match(checked.pcs, row, use.owner, self.image))
            self.assertIsNone(scope.match(checked, self.bodies[0x403570][0x4037b7], 0x403570, self.image))
            self.assertIsNone(scope.match(checked, indirect(0x402796, 0x8a4688), 0x4023a0, self.image))

    def test_no_parent_no_grant(self):
        for use in (scope.PATH, scope.ENV):
            self.assertFalse(scope._eligible(replace(use, callers=()), self.image, self.bodies, scope.SYMBOL))
            for parent, pc in use.callers:
                missing = self.bodies.copy()
                del missing[parent]
                self.assertFalse(scope._eligible(use, self.image, missing, scope.SYMBOL))
                changed = deepcopy(self.bodies)
                del changed[parent][pc+5]
                self.assertFalse(scope._eligible(use, self.image, changed, scope.SYMBOL))
                changed = deepcopy(self.bodies)
                changed[parent][pc][3][-1][2][0][1] += 4
                self.assertFalse(scope._eligible(use, self.image, changed, scope.SYMBOL))
                stale = bytearray(self.image)
                stale[pc-0x400000+1] ^= 1
                self.assertFalse(scope._eligible(use, stale, self.bodies, scope.SYMBOL))

    def test_untyped_or_changed_call(self):
        for use in (scope.PATH, scope.ENV):
            for slot in (use.slot, *use.other_imports):
                wrong = scope.SYMBOL | {slot: 'OTHER.dll!' + scope.SYMBOL[slot].split('!')[1]}
                self.assertFalse(scope._eligible(use, self.image, self.bodies, wrong))
            row = self.bodies[use.owner][use.pc]
            checked = scope._Checked(self.image, frozenset({use.pc}))
            for mutation in ('prefix', 'target', 'return', 'width', 'jump', 'extra', 'indirect'):
                bad = deepcopy(row)
                ops = bad[3]
                if mutation == 'prefix':
                    bad[1] += 1
                if mutation == 'target':
                    ops[0][2][0][1] += 4
                if mutation == 'return':
                    ops[2][2][-1][1] += 1
                if mutation == 'width':
                    ops[2][2][-1][2] = 2
                if mutation == 'jump':
                    bad[2] = 'JMP'
                if mutation == 'extra':
                    ops.append(['COPY', reg(0), [number(0)]])
                if mutation == 'indirect':
                    ops[0][2][0] = reg(8)
                self.assertIsNone(scope.match(checked, bad, use.owner, self.image), mutation)

    def test_input_buffer_return_and_consumer(self):
        for use, changes in (
            (scope.PATH, ((0x40372b, 0, reg(12)), (0x403733, 0, reg(4)), (0x403734, 0, number(108)),
                          (0x403741, 0, ['ram', 0x403747, 4]), (0x403747, 0, number(112)), (0x40374c, 0, reg(8)),
                          (0x40379f, 0, number(108)), (0x4037a9, 0, number(259)), (0x404078, 0, number(68)))),
            (scope.ENV, ((0x4041d4, 2, reg(0)), (0x4041ff, 0, number(0x8a69dc)), (0x40420a, 0, reg(8)),
                         (0x40420c, 2, reg(8)), (0x40420f, 0, reg(24)), (0x404211, 0, ['ram', 0x404213, 4]),
                         (0x40422f, 0, reg(0))))):
            for pc, op, value in changes:
                changed = deepcopy(self.bodies)
                row = next(body[pc] for body in changed.values() if pc in body)
                row[3][op][2][0] = value
                self.assertFalse(scope._eligible(use, self.image, changed, scope.SYMBOL), hex(pc))
        changed = bytearray(self.image)
        changed[-1] = 1
        self.assertFalse(scope._eligible(scope.ENV, changed, self.bodies, scope.SYMBOL))


if __name__ == '__main__':
    unittest.main()
