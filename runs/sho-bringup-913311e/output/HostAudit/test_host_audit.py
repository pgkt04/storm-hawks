"""Synthetic generator controls. Usage: python -I -B test_host_audit.py TOOLS_LIFT_DIR"""
import json
from pathlib import Path
import sys
import unittest

LIFT = Path(sys.argv.pop(1)).resolve()
sys.path.insert(0, str(LIFT / 'whole'))
import generate

I = generate.integer
A = I.TEXT[0]
SLOT = 0x8000
EAX, TMP, CNT = ['register', 0, 4], ['unique', 24, 4], ['unique', 32, 4]
ZERO, SEL, OLD = ['unique', 40, 1], ['unique', 41, 1], ['unique', 42, 1]
NEW, KEPT = ['unique', 43, 1], ['unique', 44, 1]


def compile_rows(rows, denied=None, slots=None, tail=0):
    end = rows[-1][0] + rows[-1][1]
    body = [dict(entry_va=f'{A:08x}', name='sample', thunk='0', name_source='DEFAULT',
                 inclusive_ranges=f'{A:08x}-{end-1:08x}', body_byte_count=str(end - A))]
    c = generate.Compiler(generate.Layout(body), bytes(I.TEXT[1] - I.BASE), denied or {}, slots or {})
    for row in rows:
        c.add(row[0], (json.dumps(row, separators=(',', ':')) + '\n').encode('ascii'))
    return c, c.end_band().decode('ascii')


def preserve(flag, fresh):
    # flag = count ? fresh : flag, as in the shift p-code.
    return [['BOOL_NEGATE', SEL, [ZERO]], ['INT_AND', KEPT, [SEL, ['register', flag, 1]]],
            ['INT_AND', NEW, [ZERO, fresh]], ['INT_OR', ['register', flag, 1], [KEPT, NEW]]]


def shift(count_mask=31):
    ops = [['INT_AND', CNT, [['register', 4, 4], ['const', count_mask, 4]]],
           ['INT_LEFT', EAX, [EAX, CNT]], ['INT_NOTEQUAL', ZERO, [CNT, ['const', 0, 4]]],
           ['INT_SLESS', OLD, [EAX, ['const', 0, 4]]]]
    for flag in (512, 523, 519, 518, 514):
        ops += preserve(flag, OLD)
    return ops


class HostAudit(unittest.TestCase):
    def test_import_slot_is_never_an_ordinary_value(self):
        slots = {SLOT: 'demo.dll!name'}
        load = ['LOAD', EAX, [I.RAM, ['const', SLOT, 4]]]
        for ops in ([['COPY', EAX, [['ram', SLOT, 4]]]], [load],
                    [['COPY', ['register', 0, 1], [['ram', SLOT + 3, 1]]]],
                    [['COPY', ['register', 0, 2], [['ram', SLOT - 1, 2]]]]):
            c, _ = compile_rows([[A, 5, 'MOV', ops]], slots=slots)
            self.assertEqual((dict(c.kinds), dict(c.stops)), ({'stop': 1}, {'import-value:demo.dll!name': 1}))
        for address in (SLOT + 4, SLOT - 4):
            c, _ = compile_rows([[A, 5, 'MOV', [['COPY', EAX, [['ram', address, 4]]]]]], slots=slots)
            self.assertEqual(dict(c.kinds), {'native': 1})
        address_only = [['COPY', EAX, [['const', SLOT, 4]]]]
        c, _ = compile_rows([[A, 5, 'MOV', address_only]], slots=slots)
        self.assertEqual(dict(c.kinds), {'native': 1})

    def test_direct_import_keeps_its_own_diagnosis(self):
        ops = [['COPY', TMP, [['ram', SLOT, 4]]], ['CALLIND', None, [TMP]]]
        c, _ = compile_rows([[A, 6, 'CALL', ops]], slots={SLOT: 'demo.dll!name'})
        self.assertEqual(dict(c.stops), {'import:demo.dll!name': 1})

    def test_offline_checkpoint_is_enforced_or_unlisted(self):
        nops = [[A, 1, 'NOP', []], [A + 1, 3, 'NOP', []]]
        c, _ = compile_rows(nops, denied={A + 1: 'offline:x', A + 9: 'offline:y'})
        self.assertEqual(c.stops['offline:x'], 1)
        c.finish_gaps()
        self.assertEqual(c.unlisted_policy(), [A + 9])
        with self.assertRaisesRegex(generate.Refuse, 'offline-policy-inside-instruction'):
            compile_rows(nops, denied={A + 2: 'offline:x'})
        c, _ = compile_rows(nops, denied={I.TEXT[1]: 'offline:outside'})
        with self.assertRaisesRegex(generate.Refuse, 'offline-policy-not-enforced'):
            c.finish_gaps()

    def test_shift_masks_unknown_flags_without_defining_them(self):
        c, _ = compile_rows([[A, 2, 'SHL', shift()]])
        self.assertEqual(dict(c.kinds), {'native': 1})
        body, = c.ops.functions.values()
        self.assertEqual(body.count('s.prior_flag('), 5)
        self.assertNotIn('s.flag(', body)
        for flag in (514, 518, 519):
            self.assertIn(f's.keep_unknown({flag},t0);', body)
        for flag in (512, 516, 523):
            self.assertIn(f's.invalidate({flag});', body)
        c, _ = compile_rows([[A, 2, 'SHL', shift(count_mask=15)]])
        self.assertEqual(dict(c.stops), {'shift-count': 1})

    def test_other_forms_still_stop_on_unknown_flags(self):
        ops = [['CBRANCH', None, [['ram', A, 4], ['register', 512, 1]]]]
        c, _ = compile_rows([[A, 2, 'JC', ops]])
        body, = c.ops.functions.values()
        self.assertIn('s.flag(512)', body)
        self.assertNotIn('prior_flag', body)


if __name__ == '__main__':
    unittest.main()
