"""Pure synthetic lowering and admission tests. No generated code is executed."""
import copy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
import emit

ENTRY = 0x401000
IMAGE = bytes(0x1000) + b'\x75\x01\xc3\xc3'
RET = [['LOAD', emit.EIP, [emit.RAM, emit.ESP]], ['INT_ADD', emit.ESP, [emit.ESP, emit.FOUR]],
       ['RETURN', None, [emit.EIP]]]
ZF = ['register', 518, 1]
NOT_ZF = ['unique', 32, 1]


def branch():
    return [[ENTRY, 2, 'JNZ', [['BOOL_NEGATE', NOT_ZF, [ZF]],
                               ['CBRANCH', None, [['ram', ENTRY+3, 4], NOT_ZF]]]],
            [ENTRY+2, 1, 'RET', RET], [ENTRY+3, 1, 'RET', RET]]


class IntegerTranslation(unittest.TestCase):
    def test_direct_edges_and_exits(self):
        text, calls = emit.emit_region(ENTRY, branch(), IMAGE)
        self.assertIn('bool_negate(s.flag(518))', text)
        self.assertIn('if(taken) goto L401003;', text)
        self.assertEqual(text.count('return s.ret(0);'), 2)
        self.assertEqual(calls, [])

    def test_ambiguous_or_missing_successor_never_compiles(self):
        for kind, offset in [('const', 1), ('ram', ENTRY+1), ('ram', ENTRY+4)]:
            rows = branch()
            rows[0][3][-1][2][0] = [kind, offset, 4]
            with self.assertRaises(emit.Refuse):
                emit.emit_region(ENTRY, rows, IMAGE)
        rows = branch()
        del rows[1]
        with self.assertRaisesRegex(emit.Refuse, 'truncated-fallthrough'):
            emit.emit_region(ENTRY, rows, IMAGE)

    def test_unreachable_and_undefined_inputs(self):
        rows = [[ENTRY, 1, 'RET', RET], [ENTRY+1, 1, 'RET', RET]]
        with self.assertRaisesRegex(emit.Refuse, 'unreachable-fragment'):
            emit.emit_region(ENTRY, rows, bytes(4096) + b'\xc3\xc3')
        rows = branch()
        rows[0][3].pop(0)
        with self.assertRaisesRegex(emit.Refuse, 'undefined-or-partial-temporary'):
            emit.emit_region(ENTRY, rows, IMAGE)

    def test_repeat_hint_is_not_return_cleanup(self):
        for opcode in (b'\xc3', b'\xf3\xc3'):
            self.assertEqual(emit.transfer(ENTRY, len(opcode), 'RET', RET, ENTRY, bytes(4096) + opcode),
                             ('return s.ret(0);', None))
        for opcode in (b'\xf3\xcb', b'\x66\xc3', b'\xf3\xc2'):
            with self.assertRaisesRegex(emit.Refuse, 'return-encoding'):
                emit.transfer(ENTRY, 2, 'RET', RET, ENTRY, bytes(4096) + opcode)

    def test_return_amount_must_match_encoding(self):
        rows = copy.deepcopy(RET)
        rows.insert(2, ['INT_ADD', emit.ESP, [emit.ESP, ['const', 8, 4]]])
        img = bytes(4096) + b'\xc2\x08\x00'
        stmt, _ = emit.transfer(ENTRY, 3, 'RET', rows, ENTRY, img)
        self.assertIn('s.ret(8)', stmt)
        rows[2][-1][-1][1] = 4
        with self.assertRaisesRegex(emit.Refuse, 'return-shape'):
            emit.transfer(ENTRY, 3, 'RET', rows, ENTRY, img)

    def test_call_and_resume_must_match_encoding(self):
        img = bytes(4096) + b'\xe8\x0b\0\0\0\xc3'
        call = [['INT_SUB', emit.ESP, [emit.ESP, emit.FOUR]],
                ['STORE', None, [emit.RAM, emit.ESP, ['const', ENTRY + 5, 4]]],
                ['CALL', None, [['ram', ENTRY + 16, 4]]]]
        region = [[ENTRY, 5, 'CALL', call], [ENTRY + 5, 1, 'RET', RET]]
        _, calls = emit.emit_region(ENTRY, region, img)
        self.assertEqual(calls, [(ENTRY, ENTRY + 16, ENTRY + 5)])
        for op in [1, 2]:
            wrong = copy.deepcopy(region)
            wrong[0][3][op][2][-1][1] += 1
            with self.assertRaisesRegex(emit.Refuse, 'call-shape'):
                emit.emit_region(ENTRY, wrong, img)
        with self.assertRaisesRegex(emit.Refuse, 'missing-call-resume'):
            emit.emit_region(ENTRY, region[:1], img)

    def test_self_xor_defines_only_the_written_slice(self):
        for off, size in ((0, 4), (4, 2), (9, 1)):
            dst = ['register', off, size]
            for src in (dst, ['register', off + 4, size]):
                lower = emit.Lower(ENTRY, 2, 'XOR')
                lower.op('INT_XOR', dst, [dst, src], 0)
                statement = lower.code[-1]
                self.assertIn(f's.put({off},{size},', statement)
                if src == dst:
                    self.assertNotIn('s.reg(', statement)
                    self.assertIn('Word{0}', statement)
                else:
                    self.assertIn(f's.reg({off + 4},{size})', statement)

    def test_logical_constants_do_not_consume_unavailable_gpr_bytes(self):
        for size in (1, 2, 4):
            for form, bits in (('OR', (1 << (size * 8)) - 1), ('AND', 0)):
                for space, where in (('register', 0), ('ram', 0x2010)):
                    for mask in (bits, bits ^ 1):
                        lower = emit.Lower(ENTRY, 2, form)
                        dst = [space, where, size]
                        lower.op('INT_' + form, dst, [dst, ['const', mask, size]], 0)
                        statement = lower.code[-1]
                        if space == 'ram':
                            self.assertIn('s.load(', statement)
                        elif mask != bits:
                            self.assertIn('s.reg(', statement)
                        else:
                            self.assertEqual(statement, f's.put(0,{size},{bits:#x}u);')

    def test_no_fold_across_store_or_alias_change(self):
        addr = ['register', 0, 4]
        v1, v2 = ['unique', 0, 4], ['unique', 4, 4]
        left = ['LOAD', v1, [emit.RAM, addr]]
        right = ['LOAD', v2, [emit.RAM, addr]]
        self.assertEqual(emit.fold('ADD', [left, right])[1], ['COPY', v2, [v1]])
        for barrier in (['STORE', None, [emit.RAM, addr, v1]],
                        ['COPY', ['register', 1, 1], [['const', 3, 1]]]):
            self.assertEqual(emit.fold('ADD', [left, barrier, right])[-1], right)


if __name__ == '__main__':
    unittest.main()
