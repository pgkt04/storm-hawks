"""Invented x87 arithmetic records: exact acceptance, lowered call per form, hostile edits. Nothing is evaluated.

Usage: python -I -B test_fp_arithmetic.py
"""
import json
from pathlib import Path
import sys
import unittest

HERE = Path(__file__).resolve().parent
ROOT = next(p for p in (*HERE.parents, Path('C:/Users/z/fun/Storm-Hawks-Skyrace')) if (p / 'tools/lift/whole').is_dir())
sys.path[:0] = [str(HERE), str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
import fp_arithmetic as fp
from emit import Refuse
from x87_shapes import Address

PC = 0x401000
RAM = ['space', 'ram', 0]
FIP = ['register', 0x10ac, 4]


def clone(value):
    return json.loads(json.dumps(value))     # also separates nodes shared between operations


def st(i):
    return ['register', 0x1100 + 16 * i, 10]


def gpr(offset):
    return ['register', offset, 4]


def imm(value):
    return ['const', value, 4]


def tmp(offset, width=4):
    return ['unique', offset, width]


# Written out from the instruction reference, not derived from the matcher.
# first byte, second byte at i=0: name, P-Code, destination is ST(i), operands (0 = ST0, 1 = ST(i)), call tail
REGISTER = [
    (0xd8, 0xc0, 'FADD', 'FLOAT_ADD', 0, (0, 1), 'add', 'false'),
    (0xd8, 0xc8, 'FMUL', 'FLOAT_MULT', 0, (0, 1), 'multiply', 'false'),
    (0xd8, 0xe0, 'FSUB', 'FLOAT_SUB', 0, (0, 1), 'subtract', 'false'),
    (0xd8, 0xe8, 'FSUBR', 'FLOAT_SUB', 0, (1, 0), 'subtract', 'true'),
    (0xdc, 0xc0, 'FADD', 'FLOAT_ADD', 1, (1, 0), 'add', 'false'),
    (0xdc, 0xc8, 'FMUL', 'FLOAT_MULT', 1, (1, 0), 'multiply', 'false'),
    (0xdc, 0xe0, 'FSUBR', 'FLOAT_SUB', 1, (0, 1), 'subtract', 'true'),
    (0xdc, 0xe8, 'FSUB', 'FLOAT_SUB', 1, (1, 0), 'subtract', 'false'),
    (0xde, 0xc0, 'FADDP', 'FLOAT_ADD', 1, (0, 1), 'add', 'false'),
    (0xde, 0xc8, 'FMULP', 'FLOAT_MULT', 1, (0, 1), 'multiply', 'false'),
    (0xde, 0xe0, 'FSUBRP', 'FLOAT_SUB', 1, (0, 1), 'subtract', 'true'),
    (0xde, 0xe8, 'FSUBP', 'FLOAT_SUB', 1, (1, 0), 'subtract', 'false'),
]
# ModRM.reg: name, P-Code, memory operand first, call tail
MEMORY = [(0, 'FADD', 'FLOAT_ADD', False, 'add', 'false'), (1, 'FMUL', 'FLOAT_MULT', False, 'multiply', 'false'),
          (4, 'FSUB', 'FLOAT_SUB', False, 'subtract', 'false'), (5, 'FSUBR', 'FLOAT_SUB', True, 'subtract', 'true')]
# ModRM without reg, SIB and displacement: address operations, pointer, Address, emitted u32 sum
ADDRESSES = {
    'direct': ('05 10 20 a0 00', [], None, Address(None, None, 1, 0xa02010), '0xa02010u'),
    'base': ('06', [], gpr(24), Address(24, None, 1, 0), '0x0u+s.reg(24,4)'),
    'base zero disp8': ('45 00', [], gpr(20), Address(20, None, 1, 0), '0x0u+s.reg(20,4)'),
    'base disp8': ('41 fc', [['INT_ADD', tmp(0x100), [gpr(4), imm(0xfffffffc)]]], tmp(0x100),
                   Address(4, None, 1, 0xfffffffc), '0xfffffffcu+s.reg(4,4)'),
    'base disp32': ('83 34 12 00 00', [['INT_ADD', tmp(0x100), [gpr(12), imm(0x1234)]]], tmp(0x100),
                    Address(12, None, 1, 0x1234), '0x1234u+s.reg(12,4)'),
    'stack': ('04 24', [], gpr(16), Address(16, None, 1, 0), '0x0u+s.reg(16,4)'),
    'stack disp8': ('44 24 18', [['INT_ADD', tmp(0x100), [imm(0x18), gpr(16)]]], tmp(0x100),
                    Address(16, None, 1, 0x18), '0x18u+s.reg(16,4)'),
    'base index': ('04 88', [['INT_MULT', tmp(0x100), [gpr(4), imm(4)]],
                             ['INT_ADD', tmp(0x110), [gpr(0), tmp(0x100)]]], tmp(0x110),
                   Address(0, 4, 4, 0), '0x0u+s.reg(0,4)+s.reg(4,4)*4'),
    'base index disp8': ('44 88 08', [['INT_ADD', tmp(0x100), [imm(8), gpr(0)]],
                                      ['INT_MULT', tmp(0x110), [gpr(4), imm(4)]],
                                      ['INT_ADD', tmp(0x120), [tmp(0x100), tmp(0x110)]]], tmp(0x120),
                         Address(0, 4, 4, 8), '0x8u+s.reg(0,4)+s.reg(4,4)*4'),
    'index disp32': ('04 dd 00 20 a0 00', [['INT_MULT', tmp(0x100), [gpr(12), imm(8)]],
                                          ['INT_ADD', tmp(0x110), [imm(0xa02000), tmp(0x100)]]], tmp(0x110),
                     Address(None, 12, 8, 0xa02000), '0xa02000u+s.reg(12,4)*8'),
}


def register_record(form, i, pc=PC):
    first, second, name, code, into_i, order, *_ = form
    operands = [st(i if n else 0) for n in order]
    ops = [['COPY', FIP, [imm(pc)]], [code, st(i if into_i else 0), operands]]
    if first == 0xde:
        ops += [['COPY', st(n), [st(n + 1)]] for n in range(7)]
    return [pc, 2, name, clone(ops)], bytes((first, second + i)), b''


def memory_record(form, width, where, pc=PC):
    reg, name, code, memory_first, *_ = form
    text, prefix, pointer, address, _ = ADDRESSES[where]
    data = bytearray(bytes.fromhex(text))
    data[0] |= reg << 3
    data = bytes((0xd8 if width == 4 else 0xdc,)) + bytes(data)
    wide, narrow = tmp(0x200, 10), tmp(0x210, width)
    fip = ['COPY', FIP, [imm(pc)]]
    late = (width, name) == (8, 'FMUL')
    ops = [*prefix] + ([] if late else [fip])
    if pointer is None:
        narrow = ['ram', address.disp, width]
    else:
        ops.append(['LOAD', narrow, [RAM, pointer]])
    ops.append(['FLOAT2FLOAT', wide, [narrow]])
    ops.append([code, st(0), [wide, st(0)] if memory_first else [st(0), wide]])
    if late:
        ops.append(fip)
    return [pc, len(data), name, clone(ops)], data, b'' if pointer is None else b'\x04'


def legal(form):
    return range(1, 8) if form[0] == 0xde else range(8)


REGISTER_CASES = [(form, i) for form in REGISTER for i in legal(form)]
MEMORY_CASES = [(form, width, where) for form in MEMORY for width in (4, 8) for where in ADDRESSES]


def records():
    for case in REGISTER_CASES:
        yield case, register_record(*case)
    for case in MEMORY_CASES:
        yield case, memory_record(*case)


def refused(row, data, side):
    try:
        fp.lower(row, data, side)
    except Refuse:
        return True
    return False


def edits(row):
    """Every single drop, duplicate, swap, opcode, node and arity change of the P-Code."""
    va, size, form, ops = row

    def emit(change):
        new = clone(ops)
        change(new)
        return [va, size, form, new]

    for k, (code, out, inputs) in enumerate(ops):
        yield emit(lambda n: n.pop(k))
        yield emit(lambda n: n.insert(k, clone(n[k])))
        if k + 1 < len(ops):
            yield emit(lambda n: n.__setitem__(slice(k, k + 2), [n[k + 1], n[k]]))
        for other in ('COPY', 'FLOAT_ADD', 'FLOAT_SUB', 'FLOAT_MULT', 'FLOAT_DIV', 'FLOAT_NEG', 'FLOAT2FLOAT',
                      'INT2FLOAT', 'INT_ADD', 'INT_SUB', 'INT_MULT', 'LOAD', 'STORE', None):
            if other != code:
                yield emit(lambda n: n[k].__setitem__(0, other))
        yield emit(lambda n: n[k].__setitem__(2, []))
        yield emit(lambda n: n[k][2].append(clone(n[k][2][-1])))
        yield emit(lambda n: n[k][2].reverse())
        yield emit(lambda n: n[k].__setitem__(1, None if out else st(0)))
        for slot in range(-1, len(inputs)):
            def node(n):
                return n[k][1] if slot < 0 else n[k][2][slot]
            old = node(ops)
            values = {0: ('register', 'unique', 'const', 'ram', 'space', 'stack', None),
                      1: (*(0x1100 + 16 * j for j in range(8)), 0x10ac, 0x10b0, True, -1, 'ram'),
                      2: (0, 1, 2, 4, 8, 10, 12, 10.0, True)}
            if type(old[1]) is int and old[0] != 'unique':
                values[1] += (old[1] + 1, old[1] - 1)
            for part, choices in values.items():
                for value in choices:
                    if value != old[part] or type(value) is not type(old[part]):
                        yield emit(lambda n: node(n).__setitem__(part, value))


def renamed(old, new):
    """The same graph with one temporary renamed consistently is not a semantic edit."""
    names = {}

    def norm(node):
        if node and node[0] == 'unique':
            return ['unique', names.setdefault(repr(node[1]), len(names)), node[2]]
        return node
    result = []
    for ops in (old, new):
        names.clear()
        result.append(repr([[c, norm(o), [norm(n) for n in i]] for c, o, i in ops]))
    return result[0] == result[1]


class ArithmeticForms(unittest.TestCase):
    def test_register_plan_and_call(self):
        for form, i in REGISTER_CASES:
            with self.subTest(name=form[2], first=hex(form[0]), i=i):
                record = register_record(form, i)
                dst, src = (i, 0) if form[4] else (0, i)
                pop = form[0] == 0xde
                self.assertEqual(fp.decode(*record), fp.Arithmetic(form[6], form[7] == 'true', pop, dst, src, 0,
                                                                   0, 1, None, None))
                self.assertEqual(fp.lower(*record), [
                    f'const Status status=m.x87.with_memory(m.ram).binary(Insn{{pc,2}},0,1,pcode::FpOp::{form[6]},'
                    f'{dst},{src},{form[7]},{"true" if pop else "false"});',
                    'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();'])

    def test_memory_plan_and_call(self):
        for form, width, where in MEMORY_CASES:
            with self.subTest(name=form[1], width=width, where=where):
                record = memory_record(form, width, where)
                before = len(ADDRESSES[where][1])
                inline = where == 'direct'
                if width == 8 and form[1] == 'FMUL':
                    memory, convert = before, before + (not inline)
                    fip, calc = convert + 2, convert + 1
                else:
                    fip, memory = before, before + 1
                    convert = memory + (not inline)
                    calc = convert + 1
                address, total = ADDRESSES[where][3:]
                self.assertEqual(fp.decode(*record), fp.Arithmetic(form[4], form[5] == 'true', False, 0, address,
                                                                   width, fip, calc, convert, memory))
                self.assertEqual(fp.lower(*record)[0],
                                 f'const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{{pc,{len(record[1])}}},'
                                 f'{fip},{calc},{convert},{memory},u32({total}),{width},'
                                 f'pcode::FpOp::{form[4]},{form[5]});')

    def test_every_single_edit_is_refused(self):
        for case, (row, data, side) in records():
            for changed in edits(row):
                if not renamed(row[3], changed[3]):
                    self.assertTrue(refused(changed, data, side), (case, changed[3]))

    def test_register_graph_admits_one_encoding(self):
        for form, i in REGISTER_CASES:
            row, data, side = register_record(form, i)
            # D8 C0/DC C0 and D8 C8/DC C8 are two encodings of one graph and one effect.
            same = {data} | ({bytes((first, data[1])) for first in (0xd8, 0xdc)}
                             if i == 0 and form[6] != 'subtract' else set())
            accepted = {bytes((a, b)) for a in range(0xd0, 0xe0) for b in range(256)
                        if not refused(row, bytes((a, b)), side)}
            if i == 0 and form[6] == 'subtract':
                other = 0xdc if form[0] == 0xd8 else 0xd8
                second = next(f[1] for f in REGISTER if f[0] == other and f[2] == form[2])
                same.add(bytes((other, second)))
            self.assertEqual(accepted, same, (form, i))

    def test_memory_graph_admits_one_opcode_and_operation(self):
        for case in MEMORY_CASES:
            row, data, side = memory_record(*case)
            accepted = {(a, b) for a in range(0xd0, 0xe0) for b in range(256)
                        if not refused(row, bytes((a, b)) + data[2:], side)}
            self.assertEqual(accepted, {(data[0], data[1])}, case)

    def test_address_bytes_are_bound(self):
        for case in MEMORY_CASES:
            row, data, side = memory_record(*case)
            for k in range(2, len(data)):
                for flip in range(8):
                    bad = bytearray(data)
                    bad[k] ^= 1 << flip
                    self.assertTrue(refused(row, bytes(bad), side), (case, k, flip))

    def test_neighbouring_encodings_are_refused(self):
        # Compare, divide, pop to ST(0), FCOMPP and undocumented aliases; integer memory groups.
        documented = {(f[0], f[1] + i) for f in REGISTER for i in legal(f)}
        ops = register_record(REGISTER[0], 1)[0][3]
        for a in range(0xd8, 0xe0):
            for b in range(0xc0, 0x100):
                names = [n for n in (*fp.FORMS, 'FCOM', 'FCOMP', 'FCOMPP', 'FDIV', 'FDIVR', 'FDIVP', 'FDIVRP')]
                shapes = [register_record(f, max(b & 7, f[0] == 0xde))[0][3] for f in REGISTER] + [ops]
                hit = any(not refused([PC, 2, n, s], bytes((a, b)), b'') for n in names for s in shapes)
                self.assertEqual(hit, (a, b) in documented, (hex(a), hex(b)))
        for form in REGISTER[8:]:
            self.assertTrue(refused(*register_record(form, 0)))
        row, data, side = memory_record(MEMORY[0], 4, 'base')
        for a in (0xda, 0xde):
            for name in ('FADD', 'FIADD', 'FADDP'):
                self.assertTrue(refused([PC, 2, name, row[3]], bytes((a, data[1])), side))

    def test_only_the_matching_name(self):
        for case, (row, data, side) in records():
            for name in (*fp.FORMS, row[2].lower(), row[2] + ' ', 'FIADD', 'FDIV', None, 7):
                if name != row[2]:
                    self.assertTrue(refused([*row[:2], name, row[3]], data, side), (case, name))

    def test_fip_position_is_part_of_the_form(self):
        for case, (row, data, side) in records():
            va, size, name, ops = row
            at = next(k for k, op in enumerate(ops) if op[1] == FIP)
            rest = ops[:at] + ops[at + 1:]
            self.assertTrue(refused([va, size, name, rest], data, side), case)
            for k in range(len(ops)):
                if k != at:
                    self.assertTrue(refused([va, size, name, rest[:k] + [ops[at]] + rest[k:]], data, side), (case, k))
            self.assertTrue(refused([va + size, size, name, ops], data, side), case)   # FIP of another site

    def test_temporaries_do_not_alias(self):
        for form in MEMORY:
            for width in (4, 8):
                row, data, side = memory_record(form, width, 'base index disp8')
                for old, new in ((0x210, 0x200), (0x210, 0x209), (0x200, 0x207), (0x120, 0x110), (0x110, 0x103),
                                 (0x200, 0x11e), (0x210, 0x100)):
                    text = json.dumps(row).replace(f'["unique", {old},', f'["unique", {new},')
                    self.assertTrue(refused(json.loads(text), data, side), (form, width, old, new))

    def test_trailing_and_inserted_effects(self):
        extra = (['COPY', st(3), [st(4)]], ['COPY', ['register', 0x200, 1], [['const', 0, 1]]],
                 ['COPY', gpr(0), [imm(0)]], ['STORE', None, [RAM, gpr(0), imm(0)]], ['CALLOTHER', None, [imm(1)]])
        for case, (row, data, side) in records():
            for op in extra:
                for k in range(len(row[3]) + 1):
                    ops = row[3][:k] + [op] + row[3][k:]
                    for widths in (side, side + b'\x04'):
                        # An inserted copy equal to its neighbour is the original plus a duplicate: still refused.
                        self.assertTrue(refused([*row[:3], ops], data, widths), (case, k, op))

    def test_selector_and_byte_evidence(self):
        for case, (row, data, side) in records():
            for bad in (side + b'\x04', b'\x08', b'\x0a', b'\x04\x04', None, bytearray(side), list(side)):
                self.assertTrue(refused(row, data, bad), (case, bad))
            if side:
                self.assertTrue(refused(row, data, b''), case)
            for bad in (data[:-1], data + b'\x90', b'\x64' + data, b'\x9b' + data, b'', bytearray(data), None):
                self.assertTrue(refused(row, bad, side), (case, bad))
                if type(bad) is bytes:
                    self.assertTrue(refused([row[0], len(bad), *row[2:]], bad, side), (case, bad))
            for size in (len(data) - 1, len(data) + 1, float(len(data)), True, None):
                self.assertTrue(refused([row[0], size, *row[2:]], data, side), (case, size))
        for bad in (None, [], [PC, 2, 'FADD'], 'FADD'):
            self.assertTrue(refused(bad, b'\xd8\xc1', b''))

    def test_code_and_operand_extents(self):
        form = REGISTER[0]
        for pc, ok in ((0x400fff, False), (0x401000, True), (0x8a37f5, True), (0x8a37f6, False)):
            self.assertEqual(refused(*register_record(form, 1, pc)), not ok, hex(pc))
        self.assertTrue(refused(*register_record(form, 1, True)))
        for form in MEMORY:
            for width in (4, 8):
                for disp in (0x100000000 - width, 0x100000001 - width):
                    row, data, side = memory_record(form, width, 'direct')
                    text = json.dumps(row).replace(str(0xa02010), str(disp))
                    data = data[:2] + disp.to_bytes(4, 'little')
                    self.assertEqual(refused(json.loads(text), data, side), disp + width > 1 << 32, (form, width, disp))


if __name__ == '__main__':
    unittest.main()
