"""Synthetic byte/typed-identity fixtures. Do not execute any lifted instruction or generated C++."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import fp_arithmetic as fp
from emit import Refuse


PC = 0x407000
FIP = ['register', 0x10ac, 4]
RAM = ['space', 'ram', 0]


def st(i):
    return ['register', 0x1100 + 16 * i, 10]


def imm(value):
    return ['const', value, 4]


def temp(off, width):
    return ['unique', off, width]


def fip():
    return ['COPY', FIP, [imm(PC)]]


def reg(name, dst, numerator, denominator, pop=False):
    ops = [fip(), ['FLOAT_DIV', st(dst), [st(numerator), st(denominator)]]]
    if pop:
        ops.extend(['COPY', st(i), [st(i + 1)]] for i in range(7))
    return [PC, 2, name, ops]


# Independent explicit calls: each input position and the pre-pop destination
# are significant. Do not derive either from the matcher's name/opcode tables.
REGS = [
    ('d8f2', reg('FDIV', 0, 0, 2), '0,2,false,false'),
    ('d8fd', reg('FDIVR', 0, 5, 0), '0,5,true,false'),
    ('dcf9', reg('FDIV', 1, 1, 0), '1,0,false,false'),
    ('defb', reg('FDIVP', 3, 3, 0, True), '3,0,false,true'),
    ('def4', reg('FDIVRP', 4, 0, 4, True), '4,0,true,true'),
]


def mem(order, prefix, narrow, load=None):
    wide_id = {(4, 'dst/src'): 0xabb00, (4, 'src/dst'): 0xac700,
               (8, 'dst/src'): 0xabd00, (8, 'src/dst'): 0xac900}[narrow[2], order]
    wide = temp(wide_id, 10)
    ops = [*prefix, fip()]
    if load is not None:
        ops.append(['LOAD', narrow, [RAM, load]])
    inputs = [st(0), wide] if order == 'dst/src' else [wide, st(0)]
    return [*ops, ['FLOAT2FLOAT', wide, [narrow]], ['FLOAT_DIV', st(0), inputs]]


ADDR = ['register', 16, 4]
EA = temp(0x7600, 4)
ADD = [['INT_ADD', EA, [imm(0xfffffff8), ADDR]]]
ABS = 0x11002244
MEM = [
    ('d83544220011', 'FDIV', mem('dst/src', [], ['ram', ABS, 4]), b'',
     '0,2,1,1,u32(0x11002244u),4,pcode::FpOp::divide,false'),
    ('dc3d44220011', 'FDIVR', mem('src/dst', [], ['ram', ABS, 8]), b'',
     '0,2,1,1,u32(0x11002244u),8,pcode::FpOp::divide,true'),
    ('d83c24', 'FDIVR', mem('src/dst', [], temp(0xa900, 4), ADDR), b'\x04',
     '0,3,2,1,u32(0x0u+s.reg(16,4)),4,pcode::FpOp::divide,true'),
    ('dc7424f8', 'FDIV', mem('dst/src', ADD, temp(0xaa00, 8), EA), b'\x04',
     '1,4,3,2,u32(0xfffffff8u+s.reg(16,4)),8,pcode::FpOp::divide,false'),
]


class DivideForms(unittest.TestCase):
    def test_operand_order_and_pop_target(self):
        for text, row, args in REGS:
            with self.subTest(text=text):
                raw = bytes.fromhex(text)
                self.assertEqual(fp.lower(row, raw, b''), [
                    f'const Status status=m.x87.with_memory(m.ram).binary(Insn{{pc,2}},0,1,pcode::FpOp::divide,{args});',
                    'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();'])

    def test_memory_operand_width_and_sites(self):
        for text, name, ops, side, args in MEM:
            with self.subTest(text=text):
                raw = bytes.fromhex(text)
                self.assertEqual(fp.lower([PC, len(raw), name, ops], raw, side), [
                    f'const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{{pc,{len(raw)}}},{args});',
                    'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();'])

    def rejects(self, row, raw, side=b''):
        with self.assertRaises(Refuse, msg=(row, raw, side)):
            fp.lower(row, raw, side)

    def test_register_alias_direction_and_fip_edits(self):
        for text, row, _ in REGS:
            raw = bytes.fromhex(text)
            bad = deepcopy(row)
            bad[3][1][2].reverse()
            self.rejects(bad, raw)
            bad = deepcopy(row)
            bad[3][1][1] = st(7)
            self.rejects(bad, raw)
            bad = deepcopy(row)
            bad[3][1][2][1] = bad[3][1][2][0]
            self.rejects(bad, raw)
            bad = deepcopy(row)
            bad[3][0][2] = [imm(PC + 2)]
            self.rejects(bad, raw)
            self.rejects([*row[:3], [row[3][1], row[3][0], *row[3][2:]]], raw)
            self.rejects([*row[:3], row[3][1:]], raw)
            self.rejects([*row[:3], [*row[3], fip()]], raw)
            self.rejects(row, bytes((raw[0], raw[1] ^ 8)))
            self.rejects(row, raw, b'\x04')
        for i in (0, 3, 7):
            self.rejects(reg('FDIV', 0, 0, i), bytes((0xd8, 0xf0 + i)))
        self.rejects(reg('FDIVR', 1, 0, 1), bytes.fromhex('dcf1'))
        self.rejects(reg('FDIVP', 0, 0, 0, True), bytes.fromhex('def8'))
        self.rejects(reg('FDIVRP', 0, 0, 0, True), bytes.fromhex('def0'))

    def test_complete_ordered_pop_required(self):
        for text, row, _ in REGS[-2:]:
            raw = bytes.fromhex(text)
            for k in range(2, 9):
                bad = deepcopy(row)
                del bad[3][k]
                self.rejects(bad, raw)
                bad = deepcopy(row)
                bad[3][k][1], bad[3][k][2][0] = bad[3][k][2][0], bad[3][k][1]
                self.rejects(bad, raw)
            self.rejects([*row[:3], [*row[3][:2], *reversed(row[3][2:])]], raw)
            self.rejects([*row[:3], row[3][2:] + row[3][:2]], raw)
            self.rejects([*row[:3], [*row[3], ['COPY', st(7), [st(0)]]]], raw)

    def test_memory_direction_width_selector_and_ea_edits(self):
        for text, name, ops, side, _ in MEM:
            raw = bytes.fromhex(text)
            row = [PC, len(raw), name, ops]
            bad = deepcopy(row)
            bad[3][-1][2].reverse()
            self.rejects(bad, raw, side)
            bad = deepcopy(row)
            bad[3][-2][2][0][2] = 10
            self.rejects(bad, raw, side)
            bad = deepcopy(row)
            bad[3].append(['COPY', st(0), [st(1)]])
            self.rejects(bad, raw, side)
            self.rejects(row, bytes((raw[0] ^ 4, *raw[1:])), side)
            self.rejects(row, bytes((0xde, *raw[1:])), side)
            self.rejects(row, bytes((0xda, *raw[1:])), side)
            self.rejects([PC, len(raw) + 1, name, ops], b'\x9b' + raw, side)
            for wrong in (None, b'\x08', b'\x04\x04', bytearray(side), side + b'\x04'):
                self.rejects(row, raw, wrong)
            if side:
                self.rejects(row, raw, b'')
                load_at = next(i for i, op in enumerate(ops) if op[0] == 'LOAD')
                for selector in (['space', 'ram', False], ['space', 'register', 0], imm(417)):
                    bad = deepcopy(row)
                    bad[3][load_at][2][0] = selector
                    self.rejects(bad, raw, side)
                bad = deepcopy(row)
                # A consistently renamed but overlapping widened operand is not a fresh temporary.
                overlap = temp(ops[load_at][1][1] + 1, 10)
                bad[3][-2][1] = overlap
                wide_slot = 1 if name == 'FDIV' else 0
                bad[3][-1][2][wide_slot] = overlap
                self.rejects(bad, raw, side)
        text, name, ops, side, _ = MEM[-1]
        raw = bytes.fromhex(text)
        self.rejects([PC, len(raw), name, ops], bytes.fromhex('dc7424f9'), side)
        self.rejects([PC, len(raw), name, ops], bytes.fromhex('dc7464f8'), side)
        bad = deepcopy(ops)
        bad[0][2].reverse()
        self.rejects([PC, len(raw), name, bad], raw, side)
        bad = deepcopy(ops[1:])
        bad[1][2][1] = ADDR
        self.rejects([PC, len(raw), name, bad], bytes.fromhex('dc742400'), side)
        # Even a fresh, consistently renamed node is not a witnessed exporter identity.
        for old in (0x7600, 0xaa00, 0xabd00):
            bad = deepcopy(ops)
            for _, out, inputs in bad:
                for node in (out, *inputs):
                    if node[:2] == ['unique', old]:
                        node[1] = 0x80002
            self.rejects([PC, len(raw), name, bad], raw, side)
        # A register-index SIB with matching typed IR is still outside this family's census.
        ops = mem('src/dst', [['INT_ADD', EA, [['register', 0, 4], ['register', 4, 4]]]],
                  temp(0xa900, 4), EA)
        self.rejects([PC, 3, 'FDIVR', ops], bytes.fromhex('d83c08'), b'\x04')
        for width, opcode in ((4, 'd8'), (8, 'dc')):
            for disp, allowed in ((2 ** 32 - width, True), (2 ** 32 - width + 1, False)):
                data = bytes.fromhex(opcode + '35') + disp.to_bytes(4, 'little')
                row = [PC, len(data), 'FDIV', mem('dst/src', [], ['ram', disp, width])]
                if allowed:
                    self.assertEqual(fp.decode(row, data, b'').src.disp, disp)
                else:
                    self.rejects(row, data)


if __name__ == '__main__':
    unittest.main()
