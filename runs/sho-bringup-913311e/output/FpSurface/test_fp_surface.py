"""Synthetic records and snapshots only; run with python -I -B test_fp_surface.py."""
import copy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fp_surface import (adapt, Rejected, check_shape, check_context, check_memory,
                        check_widen, check_narrow)

VA, RAM_ID = 0x401234, 417
FCW = 0x037f


def k(v, width=4):
    return ['const', v, width]


def r(v, width=4):
    return ['register', v, width]


def t(v, width=4):
    return ['unique', v, width]


def st(i):
    return r(0x1100 + 16*i, 10)


def mov(to, src):
    return ['COPY', to, [src]]


def fip():
    return mov(r(0x10ac), k(VA))


def push_moves():
    return [mov(st(i+1), st(i)) for i in reversed(range(7))]


def pop_moves():
    return [mov(st(i), st(i+1)) for i in range(7)]


def record(name, size, ops):
    return [VA, size, name, ops]


def literal(name):
    tmp = t(0x200, 10)
    return record(name, 2, [fip(), ['INT2FLOAT', tmp, [k(int(name == 'FLD1'))]],
                            *push_moves(), mov(st(0), tmp)])


def load(absolute=None):
    rot, word, ea = t(0x20, 10), t(0x10), t(0x4)
    ops = ([] if absolute is not None else [['INT_ADD', ea, [r(0x18), k(0xfffffff4)]]])
    ops += [fip(), mov(rot, st(7)), *push_moves(), mov(st(0), rot)]
    if absolute is None:
        ops.append(['LOAD', word, [k(RAM_ID), ea]])
        arg = word
    else:
        arg = ['ram', absolute, 4]
    return record('FLD', 6, ops + [['FLOAT2FLOAT', st(0), [arg]]])


def store(name='FSTP', width=4):
    word = t(0x10, width)
    return record(name, 3, [fip(), ['FLOAT2FLOAT', word, [st(0)]],
                            ['STORE', None, [k(RAM_ID), r(16), word]],
                            *(pop_moves() if name == 'FSTP' else [])])


def addp():
    return record('FADDP', 2, [fip(), ['FLOAT_ADD', st(1), [st(0), st(1)]], *pop_moves()])


def mul():
    return record('FMUL', 2, [fip(), ['LOAD', t(0xa0), [k(RAM_ID), r(0)]],
                              ['FLOAT2FLOAT', t(0xb0, 10), [t(0xa0)]],
                              ['FLOAT_MULT', st(0), [st(0), t(0xb0, 10)]]])


def decode(rec):
    return adapt(rec, ram_id=RAM_ID)


def ext(exp, sig, negative=False):
    return (int(negative) << 79) | (exp << 64) | sig


class Shapes(unittest.TestCase):
    def test_plan_remaps_exact_literals_not_broad_integer_conversions(self):
        for name, bits in [('FLDZ', 0), ('FLD1', 0x3f800000)]:
            raw = literal(name)
            original = copy.deepcopy(raw)
            plan = decode(raw)
            self.assertEqual((plan.literal_f32, plan.backend_form, plan.memory, plan.delta,
                              plan.st_read), (bits, 'FLD', None, 1, 0))
            self.assertEqual(plan.w2_record()['ops'][-1], {'op': 'FLOAT2FLOAT',
                             'out': ['register', '0x1100', 10], 'inputs': [['const', hex(bits), 4]]})
            self.assertEqual(plan.origins[-1], 1)
            self.assertEqual(raw, original)
        raw = literal('FLDZ')
        raw[3][1][2][0][1] = 1
        with self.assertRaisesRegex(Rejected, 'literal conversion'):
            decode(raw)

    def test_inline_ram_becomes_one_checked_load_with_site_provenance(self):
        plan = decode(load(0x1155))
        load_op, widen = plan.w2_record()['ops'][-2:]
        self.assertEqual((load_op['op'], load_op['space'], load_op['inputs']),
                         ('LOAD', 'ram', [['const', '0x1a1', 4], ['const', '0x1155', 4]]))
        self.assertEqual(widen['inputs'], [load_op['out']]); self.assertEqual(load_op['out'][0], 'unique')
        self.assertEqual(plan.origins[-2:], (10, 10)); self.assertEqual(plan.memory.source_op, 10)
        with self.assertRaisesRegex(Rejected, 'wraps'):
            decode(load(0xfffffffd))

    def test_whole_instruction_rejections(self):
        controls = []
        def change(raw, i, new):
            raw[3][i] = new
            controls.append(raw)
        change(load(0x4000), 0, mov(r(0x10ac), k(VA+1)))
        change(load(), 0, ['INT_ADD', t(4), [r(0x110), k(4)]])  # FS is not a GPR
        change(load(), -2, ['LOAD', t(0x10), [k(RAM_ID+1), t(4)]])
        change(load(), -2, ['LOAD', t(0x10), [k(RAM_ID, 8), t(4)]])
        change(load(), -2, ['LOAD', t(0x10), [['space', 'ram', 0], t(4)]])
        change(load(), -2, ['LOAD', t(0x10), [k(RAM_ID), t(5)]])
        change(load(), -1, ['FLOAT2FLOAT', st(0), [t(0x14)]])
        change(load(0x5000), -1, ['FLOAT2FLOAT', st(0), [['ram', 0x5000, 8]]])
        change(load(0x5000), -2, mov(st(0), t(0x21, 10)))
        change(load(0x5000), 3, mov(st(6), st(6)))
        change(literal('FLDZ'), 1, ['INT2FLOAT', t(0x200, 10), [k(False)]])
        change(literal('FLD1'), 2, mov(r(0x1170, 8), r(0x1160, 8)))
        change(store(), 2, ['STORE', None, [k(RAM_ID), r(16), t(0x12)]])
        change(store(), -1, mov(st(6), st(6)))  # must expose old ST7 in ST6
        change(store(), 1, ['FLOAT2FLOAT', t(0x10), [st(1)]])
        change(addp(), 1, ['FLOAT_ADD', st(0), [st(0), st(0)]])
        change(mul(), 2, ['FLOAT2FLOAT', t(0xa2, 10), [t(0xa0)]])  # partial overlap
        unsupported_reg_store = record('FSTP', 2, [fip(), mov(st(1), st(0)), *pop_moves()])
        trailing = store(); trailing[3].append(mov(r(0), k(1)))
        controls += [unsupported_reg_store, store(width=8), trailing,
                     record('FMUL', 2, [fip(), ['FLOAT_MULT', st(0), [st(0), st(1)]]]),
                     record('FILD', 2, literal('FLDZ')[3]), record('FNINIT', 2, []),
                     record('FLDZ', 1, literal('FLDZ')[3]), record('FLD', 1, load(0x8000)[3]),
                     record('FSTP', 2, store()[3])]
        for i, raw in enumerate(controls):
            with self.subTest(i=i), self.assertRaises(Rejected):
                decode(raw)
        with self.assertRaisesRegex(Rejected, 'RAM ID'):
            adapt(literal('FLDZ'), ram_id=416)

    def test_only_derived_read_masks_and_delta(self):
        for raw, delta, mask in [(literal('FLDZ'), 1, 0), (load(), 1, 0),
                                 (store(), -1, 1), (store('FST'), 0, 1), (addp(), -1, 3), (mul(), 0, 1)]:
            plan = decode(raw)
            for bits in range(256):
                if bits == mask:
                    check_shape(plan, delta, bits)
                else:
                    with self.assertRaises(Rejected):
                        check_shape(plan, delta, bits)
            for other in (-2, -1, 0, 1, 2):
                if other != delta:
                    with self.assertRaises(Rejected):
                        check_shape(plan, other, mask)
            for bad in (-1, 256, True):
                with self.assertRaises(Rejected):
                    check_shape(plan, delta, bad)


class Gates(unittest.TestCase):
    def test_physical_tags_and_top_all_states(self):
        # Independent physical occupancy expectations, no rotates or sequential execution.
        plans = [decode(literal('FLDZ')), decode(store()), decode(addp())]
        for top in range(8):
            for bits in range(256):
                physical = {i for i in range(8) if bits & (1 << i)}
                expected = [(top-1) % 8 not in physical, top in physical,
                            {top, (top+1) % 8} <= physical]
                for plan, allowed in zip(plans, expected):
                    snapshot = dict(cw=FCW, sw=top << 11, top=top, occupied=bits)
                    if allowed:
                        check_context(plan, **snapshot)
                    else:
                        with self.assertRaises(Rejected):
                            check_context(plan, **snapshot)

    def test_explicit_status_mask_controls(self):
        p = decode(store())
        base = dict(cw=FCW, sw=0, top=0, occupied=1)
        for changes in [dict(cw=0), dict(cw=0x17f), dict(cw=0x137f), dict(sw=0x40),
                        dict(sw=0x8080), dict(cw=FCW-1, sw=0x8081), dict(top=1),
                        dict(sw=1 << 11), dict(occupied=0xffff), dict(top=8),
                        dict(cw=0x77f), dict(sw=-1), dict(occupied=-1)]:
            with self.subTest(changes=changes), self.assertRaises(Rejected):
                check_context(p, **(base | changes))
        # Masked sticky invalid alone is not pending. No blanket refusal of valid
        # unmasked control words for an exact transfer, but an actual unmasked
        # pending exception and a suppressing inexact result are separate gates.
        check_context(p, **(base | dict(sw=1)))
        check_context(p, **(base | dict(cw=0x0340)))
        check_context(decode(literal('FLDZ')), **(base | dict(cw=0xf7f)))
        for cw in (0x007f, 0x027f, 0x077f):
            with self.assertRaises(Rejected):
                check_context(decode(addp()), cw=cw, sw=0, top=0, occupied=3)
        check_context(decode(addp()), cw=FCW, sw=0, top=0, occupied=3)

    def test_checked_memory_for_each_byte(self):
        # Store via ESP, reads via ESI-12 or absolute, both pages validated.
        wr = decode(store())
        self.assertEqual(check_memory(wr, gprs={16:0xfffffffc}, pages={0xfffff000:2}), 0xfffffffc)
        self.assertEqual(check_memory(wr, gprs={16:0x1ffe}, pages={0x1000:3,0x2000:2}), 0x1ffe)
        self.assertEqual(check_memory(wr, gprs={16:0}, pages={0:2}), 0)
        for regs, pages, why in [({16:0x1fff},{0x1000:3},'unmapped'),
                                 ({16:0x1ffd},{0x1000:2,0x2000:1},'denied'),
                                 ({16:0x1ffd},{0x1000:1,0x2000:2},'denied'),
                                 ({16:0xfffffffd},{0xfffff000:3,0:3},'end'),
                                 ({16:0xfff},{0:7,0x1000:3},'rights'),
                                 ({16:-1},{},'GPR32'), ({},{},'GPR32')]:
            with self.subTest(why=why), self.assertRaisesRegex(Rejected, why):
                check_memory(wr, gprs=regs, pages=pages)
        self.assertEqual(check_memory(decode(load()), gprs={24:8}, pages={0xfffff000:1}), 0xfffffffc)
        self.assertEqual(check_memory(decode(load(0xfff)), gprs={}, pages={0:1,0x1000:3}), 0xfff)
        with self.assertRaisesRegex(Rejected, 'denied'):
            check_memory(decode(load(0xfff)), gprs={}, pages={0:1,0x1000:2})
        self.assertIsNone(check_memory(decode(literal('FLDZ')), gprs={}, pages={}))

    def test_value_gates_are_not_mask_substitutions(self):
        for b in (0, 0x80000000, 0x00800000, 0x7f7fffff, 0xbf800000):
            check_widen(b)
        for b in (1, 0x807fffff, 0x7f800000, 0xffc00000, -1, 1 << 32):
            with self.assertRaises(Rejected):
                check_widen(b)
        bit = 1 << 63
        threshold = 0xffffff8000000000
        unmasked = FCW & ~32
        for sign in (False, True):
            for v in [ext(0, 0, sign), ext(16383-126, bit, sign),
                      ext(16383+127, threshold-(1<<39), sign)]:
                check_narrow(v, cw=unmasked)
            for v in [ext(16383, bit+1, sign), ext(16383+127, threshold-1, sign)]:
                check_narrow(v, cw=FCW)
                with self.assertRaisesRegex(Rejected, 'unmasked inexact'):
                    check_narrow(v, cw=unmasked)
            for v in [ext(0, 1, sign), ext(0, bit, sign), ext(1, 1, sign),
                      ext(16383-127, bit, sign), ext(16383+127, threshold, sign),
                      ext(16383+128, bit, sign), ext(0x7fff, bit, sign), ext(0x7fff, bit+1, sign)]:
                with self.assertRaises(Rejected):
                    check_narrow(v, cw=FCW)
        for cw in (0x0f7f, 0x017f, 0x437f):
            with self.assertRaises(Rejected):
                check_narrow(0, cw=cw)


if __name__ == '__main__':
    unittest.main(verbosity=2)
