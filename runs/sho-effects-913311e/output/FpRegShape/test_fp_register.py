"""Synthetic x87 register records: exact acceptance, independent stack effect, hostile edits.

Usage: python -I -B test_fp_register.py [directory-with-alternative-x87_shapes.py]
"""
import json
from pathlib import Path
import sys
import unittest

HERE = Path(__file__).resolve().parent
ROOT = next(p for p in (*HERE.parents, Path('C:/Users/z/fun/Storm-Hawks-Skyrace')) if (p / 'tools/lift/whole').is_dir())
sys.path[:0] = [str(HERE), *sys.argv[1:2], str(ROOT / 'tools/lift/whole'), str(ROOT / 'tools/lift/integer')]
import fp_register as fp
from emit import Refuse

PC = 0x401000
TEMP = ['unique', 0x5000, 10]


def deepcopy(value):
    return json.loads(json.dumps(value))     # also separates nodes shared between operations


def st(i):
    return ['register', 0x1100 + 16 * i, 10]


def copy(dst, src):
    return ['COPY', dst, [src]]


def fip(pc=PC):
    return copy(['register', 0x10ac, 4], ['const', pc, 4])


def record(method, i=None, pc=PC):
    if method in ('fchs', 'fabs'):
        code, second = ('FLOAT_NEG', 0xe0) if method == 'fchs' else ('FLOAT_ABS', 0xe1)
        return (pc, 2, method.upper(), [fip(pc), [code, st(0), [st(0)]]]), bytes((0xd9, second))
    if method == 'fxch':
        ops = [fip(pc), copy(TEMP, st(0)), copy(st(0), st(i)), copy(st(i), TEMP)]
        return (pc, 2, 'FXCH', ops), bytes((0xd9, 0xc8 + i))
    if method == 'fld_st':
        ops = [copy(TEMP, st(i)), *(copy(st(n), st(n - 1)) for n in range(7, 0, -1)), copy(st(0), TEMP)]
        return (pc, 2, 'FLD', ops), bytes((0xd9, 0xc0 + i))
    ops = [fip(pc), copy(st(i), st(0))]
    if method == 'fst_st':
        return (pc, 2, 'FST', ops), bytes((0xdd, 0xd0 + i))
    return (pc, 2, 'FSTP', ops + [copy(st(n), st(n + 1)) for n in range(7)]), bytes((0xdd, 0xd8 + i))


STACK = ('fxch', 'fld_st', 'fst_st', 'fstp_st')
CASES = [(m, i) for m in STACK for i in range(8)] + [('fchs', None), ('fabs', None)]


def refused(row, data, side=b''):
    try:
        fp.decode(row, data, side)
    except Refuse:
        return True
    return False


def raw_effect(ops):
    """Evaluate COPY/sign operations on symbolic lanes. Not used by the matcher."""
    cells = {tuple(st(i)): f'v{i}' for i in range(8)}
    for code, out, (source,) in ops:
        if source[0] == 'const':
            continue
        value = cells[tuple(source)]
        cells[tuple(out)] = value if code == 'COPY' else (code, value)
    return [cells[tuple(st(i))] for i in range(8)]


def device(method, i):
    """Physical register model with TOP=0: architectural result in logical order."""
    regs = [f'v{n}' for n in range(8)]
    if method == 'fxch':
        regs[0], regs[i] = regs[i], regs[0]
    elif method == 'fld_st':
        value = regs[i]
        regs = [value, *regs[:7]]
    elif method in ('fst_st', 'fstp_st'):
        regs[i] = regs[0]
        if method == 'fstp_st':
            regs = [*regs[1:], regs[0]]
    else:
        regs[0] = ('FLOAT_NEG' if method == 'fchs' else 'FLOAT_ABS', regs[0])
    return regs


def edits(row):
    """Every single drop, duplicate, swap, opcode, node and arity change of the P-Code."""
    va, size, form, ops = row

    def emit(change):
        new = deepcopy(ops)
        change(new)
        return (va, size, form, new)

    for k, (code, out, inputs) in enumerate(ops):
        yield emit(lambda n: n.pop(k))
        yield emit(lambda n: n.insert(k, deepcopy(n[k])))
        if k + 1 < len(ops):
            yield emit(lambda n: n.__setitem__(slice(k, k + 2), [n[k + 1], n[k]]))
        for other in ('COPY', 'FLOAT_NEG', 'FLOAT_ABS', 'FLOAT2FLOAT', 'INT2FLOAT', 'LOAD', 'STORE', None):
            if other != code:
                yield emit(lambda n: n[k].__setitem__(0, other))
        yield emit(lambda n: n[k].__setitem__(1, None))
        yield emit(lambda n: n[k].__setitem__(2, []))
        yield emit(lambda n: n[k][2].append(deepcopy(n[k][2][0])))
        for slot in ('out', 'in'):
            def node(n):
                return n[k][1] if slot == 'out' else n[k][2][0]
            old = node(ops)
            values = {0: ('register', 'unique', 'const', 'ram', 'stack', None),
                      1: (*(0x1100 + 16 * j for j in range(8)), old[1] + 1, old[1] - 1, 0x10ac, 0x10b0, True, -1),
                      2: (4, 8, 10, 12, 10.0, True)}
            for part, choices in values.items():
                for value in choices:
                    if value != old[part] or type(value) is not type(old[part]):
                        yield emit(lambda n: node(n).__setitem__(part, value))


class RegisterForms(unittest.TestCase):
    def test_exact_forms(self):
        for method, i in CASES:
            with self.subTest(method=method, i=i):
                row, data = record(method, i)
                plan = fp.decode(row, data, b'')
                self.assertEqual(plan, fp.Register(method, i, None if method == 'fld_st' else 0))
                self.assertTrue(fp.applies(row[2], data))

    def test_operands_exclude_shifted_lanes(self):
        for method, i in CASES:
            row, data = record(method, i)
            expected = {'fxch': {0, i}, 'fld_st': {i}}.get(method, {0})
            self.assertEqual(fp.decode(row, data, b'').st_read, sum(1 << n for n in expected), (method, i))

    def test_accepted_pcode_has_the_architectural_stack_effect(self):
        for method, i in CASES:
            raw, want = raw_effect(record(method, i)[0][3]), device(method, i)
            if method == 'fstp_st':
                # P-Code duplicates the last lane; the device exposes the popped register.
                self.assertEqual(raw[7], 'v0' if i == 7 else 'v7')
                raw, want = raw[:7], want[:7]
            self.assertEqual(raw, want, (method, i))

    def test_every_single_edit_is_refused(self):
        total = 0
        for method, i in CASES:
            row, data = record(method, i)
            for changed in edits(row):
                if changed[3] == row[3] and repr(changed[3]) == repr(row[3]):
                    continue        # swap of two equal operations
                total += 1
                self.assertTrue(refused(changed, data), (method, i, changed[3]))
        self.assertGreater(total, 5000)

    def test_only_the_matching_encoding(self):
        for method, i in CASES:
            row, data = record(method, i)
            accepted = [bytes((a, b)) for a in range(0xd8, 0xe0) for b in range(256)
                        if not refused(row, bytes((a, b)))]
            self.assertEqual(accepted, [data], (method, i))

    def test_only_the_matching_name(self):
        for method, i in CASES:
            (va, size, form, ops), data = record(method, i)
            for name in (*fp.FORMS, form.lower(), form + ' ', 'FNOP', 'FFREE', 'FLDZ', None):
                if name != form:
                    self.assertTrue(refused((va, size, name, ops), data), (method, i, name))

    def test_fip_is_all_or_nothing(self):
        for method, i in CASES:
            (va, size, form, ops), data = record(method, i)
            if method == 'fld_st':
                full = (va, size, form, [fip(), *ops])
                self.assertEqual(fp.decode(full, data, b''), fp.Register(method, i, 0))
                self.assertIn(f'fld_st(Insn{{pc,2}},0,{i})', fp.lower(full, data, b'')[0])
                for k in range(len(ops) + 1):
                    for pc in (PC, PC + 2, 0):
                        if (k, pc) != (0, PC):
                            self.assertTrue(refused((va, size, form, ops[:k] + [fip(pc)] + ops[k:]), data))
                for changed in edits(full):
                    if changed[3] != ops and repr(changed[3]) != repr(full[3]):
                        self.assertTrue(refused(changed, data), (i, changed[3]))
            else:
                self.assertTrue(refused((va, size, form, ops[1:]), data))
                self.assertTrue(refused((va, size, form, ops[1:] + ops[:1]), data))
                self.assertTrue(refused((va + 2, size, form, ops), data))   # FIP of another site

    def test_extent_and_evidence(self):
        for method, i in CASES:
            (va, size, form, ops), data = record(method, i)
            row = (va, size, form, ops)
            for bad in (data[:1], data + b'\x90', b'\x66' + data, b'\x9b' + data, bytearray(data), None):
                self.assertTrue(refused(row, bad))
            for length in (1, 3, 2.0, True):
                self.assertTrue(refused((va, length, form, ops), data))
            for side in (b'\x04', b'\x0a', None, bytearray()):
                self.assertTrue(refused(row, data, side))
            for pc in (0x400ffe, 0x8a37f6):
                self.assertTrue(refused(*record(method, i, pc)))
            self.assertFalse(refused(*record(method, i, 0x8a37f5)))

    def test_routing_leaves_memory_and_literals_alone(self):
        for form, data in (('FLD', b'\xd9\x00'), ('FSTP', b'\xdd\x1c\x24'), ('FST', b'\xd9\x55\xf8'),
                           ('FLD', b'\xdd\x05\x00\x10\x40\x00'), ('FLDZ', b'\xd9\xee'), ('FLD1', b'\xd9\xe8')):
            self.assertFalse(fp.applies(form, data))
        self.assertTrue(fp.applies('FSTP', b'\xdf\xd8'))   # alias: routed here, then refused

    def test_lowered_call(self):
        calls = {('fxch', 3): 'fxch(Insn{pc,2},0,3)', ('fst_st', 2): 'fst_st(Insn{pc,2},0,2)',
                 ('fstp_st', 0): 'fstp_st(Insn{pc,2},0,0)', ('fchs', None): 'fchs(Insn{pc,2},0)',
                 ('fabs', None): 'fabs(Insn{pc,2},0)',
                 ('fld_st', 6): 'fld_st(Insn{pc,2},Site::whole_instruction,6)'}
        for (method, i), call in calls.items():
            code = fp.lower(*record(method, i), b'')
            self.assertEqual(code[0], f'const Status status=m.x87.with_memory(m.ram).{call};')
            self.assertEqual(code[-1], 's.retire();')
            self.assertEqual(len(code), 3)


if __name__ == '__main__':
    unittest.main(argv=sys.argv[:1])
