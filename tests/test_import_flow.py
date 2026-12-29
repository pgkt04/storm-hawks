"""Negative controls for import_flow. Synthetic rows, plus mutations of the real owner if SHO_REPO is set.

python -I -B test_import_flow.py
"""
import copy
import hashlib
import os
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from import_flow import CDECL, Client, Owner, Refuse, grants, lower, plan, recover

RAM = ['space', 'ram', 0]
ESP, FOUR = ['register', 16, 4], ['const', 4, 4]
TOK, CHR, NEW = 0x8a46bc, 0x8a46b0, 0x8a4000
IMPORTS = {TOK: 'MSVCR80.dll!strtok', CHR: 'MSVCR80.dll!strchr', NEW: 'MSVCR80.dll!other'}
SERVICES = {'MSVCR80.dll!strtok'}
EDI = 28
BASE = 0x401000


def reg(n, size=4):
    return ['register', n, size]


class Asm:
    def __init__(self):
        self.rows, self.code, self.pc = [], {}, BASE

    def add(self, code, form, ops):
        code = bytes.fromhex(code) if isinstance(code, str) else code
        self.rows.append([self.pc, len(code), form, ops])
        self.code[self.pc] = code
        self.pc += len(code)
        return self.rows[-1][0]

    def load(self, slot=TOK, r=EDI):
        return self.add(bytes((0x8b, 5 + r * 2)) + slot.to_bytes(4, 'little'), 'MOV',
                        [['COPY', reg(r), [['ram', slot, 4]]]])

    def push(self, value=0):
        tmp = ['unique', 1000, 4]
        return self.add(bytes((0x6a, value)), 'PUSH', [['COPY', tmp, [['const', value, 4]]],
                        ['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [RAM, ESP, tmp]]])

    def push_reg(self, r):
        tmp = ['unique', 1000, 4]
        return self.add(bytes((0x50 + r // 4,)), 'PUSH', [['COPY', tmp, [reg(r)]],
                        ['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [RAM, ESP, tmp]]])

    def call(self, r=EDI):
        tmp = ['unique', 2000, 4]
        return self.add(bytes((0xff, 0xd0 + r // 4)), 'CALL', [['COPY', tmp, [reg(r)]], ['INT_SUB', ESP, [ESP, FOUR]],
                        ['STORE', None, [RAM, ESP, ['const', self.pc + 2, 4]]], ['CALLIND', None, [tmp]]])

    def call_slot(self, slot):
        tmp = ['unique', 2000, 4]
        return self.add(b'\xff\x15' + slot.to_bytes(4, 'little'), 'CALL', [
            ['COPY', tmp, [['ram', slot, 4]]], ['INT_SUB', ESP, [ESP, FOUR]],
            ['STORE', None, [RAM, ESP, ['const', self.pc + 6, 4]]], ['CALLIND', None, [tmp]]])

    def clean(self, n=8):
        return self.add(bytes((0x83, 0xc4, n)), 'ADD', [['INT_ADD', ESP, [ESP, ['const', n, 4]]]])

    def kill(self, r=EDI):
        return self.add(bytes((0xb8 + r // 4,)) + bytes(4), 'MOV', [['COPY', reg(r), [['const', 0, 4]]]])

    def jz(self, target):
        return self.add('7400', 'JZ', [['CBRANCH', None, [['ram', target, 4], ['register', 518, 1]]]])

    def ret(self):
        return self.add('c3', 'RET', [['LOAD', reg(644), [RAM, ESP]], ['INT_ADD', ESP, [ESP, FOUR]],
                                      ['RETURN', None, [reg(644)]]])

    def use(self, r=EDI):
        self.push(), self.push()
        pc = self.call(r)
        self.clean()
        return pc

    def judge(self, roots=(), services=SERVICES):
        return recover(Owner(BASE, self.rows, self.code, RAM, roots, IMPORTS, services), IMPORTS)


class Synthetic(unittest.TestCase):
    def refused(self, rows, why):
        self.assertTrue(rows)
        self.assertNotIn('grant', {r['status'] for r in rows})
        self.assertIn(why, rows[0].get('reason', ''))

    def simple(self, middle=lambda a: None, after=lambda a: None, slot=TOK, r=EDI):
        a = Asm()
        load = a.load(slot, r)
        middle(a)
        use = a.use(r)
        after(a)
        a.kill(r)
        a.ret()
        return a, load, use

    def test_two_uses_through_reviewed_service(self):
        a = Asm()
        a.load()
        first = a.use()
        a.push(), a.push()
        a.call_slot(TOK)
        a.clean()
        second = a.use()
        a.kill()
        a.ret()
        item, = a.judge()
        self.assertEqual((item['status'], [u['pc'] for u in item['uses']]), ('grant', [first, second]))
        # With the service withdrawn the first use is still proved, but nothing is granted.
        item, = a.judge(services=())
        self.assertEqual((item['status'], [u['pc'] for u in item['uses']]), ('closed', [first]))

    def test_unreviewed_call_ends_the_flow(self):
        a, load, use = self.simple(lambda a: a.call_slot(NEW))
        rows = a.judge()
        self.refused(rows, 'no-closed-use')
        self.assertEqual(rows[0]['conditional'], [(use, 'crosses-unreviewed-call')])

    def test_reads_are_escapes(self):
        def copy_out(a):
            a.add('8bc7', 'MOV', [['COPY', reg(0), [reg(EDI)]]])

        def spill(a):
            tmp = ['unique', 5, 4]
            a.add('897c2420', 'MOV', [['INT_ADD', ['unique', 9, 4], [['const', 32, 4], ESP]], ['COPY', tmp, [reg(EDI)]],
                                      ['STORE', None, [RAM, ['unique', 9, 4], tmp]]])

        for leak in (copy_out, spill, lambda a: a.push_reg(EDI)):
            for where in ({'middle': leak}, {'after': leak}):
                self.refused(self.simple(**where)[0].judge(), 'escape:read')

    def test_partial_write(self):
        for off, size in ((28, 2), (28, 1), (29, 1)):
            def narrow(a):
                a.add('6633ff', 'MOV', [['COPY', reg(off, size), [['const', 0, size]]]])
            self.refused(self.simple(narrow)[0].judge(), 'escape:partial')

    def test_conditional_string_write_is_not_a_kill(self):
        def rep(a):
            a.add('f3a4', 'MOVSB.REP', [['CBRANCH', None, [['ram', a.pc + 2, 4], ['unique', 7, 1]]],
                                       ['COPY', reg(EDI), [['const', 0, 4]]], ['BRANCH', None, [['ram', a.pc, 4]]]])
        self.refused(self.simple(rep)[0].judge(), 'escape:partial')

    def test_bypass_and_mixed_definitions(self):
        a = Asm()
        a.jz(BASE + 8)  # skips the load
        a.load()
        use = a.use()
        a.kill()
        a.ret()
        rows = a.judge()
        self.refused(rows, 'no-closed-use')
        self.assertEqual(rows[0]['conditional'], [(use, 'mixed-definitions')])

        a = Asm()
        a.load(CHR)
        a.jz(BASE + 14)
        a.load(TOK)
        a.use()
        a.kill()
        a.ret()
        for row in a.judge():
            self.assertEqual((row['status'], row['reason']), ('refuse', 'no-closed-use'))

    def test_incoming_control(self):
        a, load, use = self.simple()
        self.assertEqual(a.judge()[0]['status'], 'grant')
        for root in (load + 6, load + 8, use):
            self.refused(a.judge([root]), 'no-closed-use')
        self.refused(a.judge([use + 2]), 'cleanup-join')
        self.assertEqual(a.judge([load])[0]['status'], 'grant')  # entering at the load still executes it
        with self.assertRaisesRegex(Refuse, 'inside-instruction'):
            a.judge([load + 1])

    def test_unknown_control(self):
        a, *_ = self.simple()
        a.add('ffe0', 'JMP', [['BRANCHIND', None, [reg(0)]]])
        with self.assertRaisesRegex(Refuse, 'indirect-jump'):
            a.judge()
        a = Asm()
        a.load()
        a.use()
        a.ret()
        self.refused(a.judge(), 'escape:leaves-owner')
        self.refused(self.simple(lambda a: a.add('0fa2', 'CPUID', [['CALLOTHER', None, [['const', 1, 4]]]]))[0].judge(),
                     'escape:opaque-operation')

    def test_names_and_registers(self):
        self.refused(self.simple(slot=NEW)[0].judge(), 'unreviewed-import')
        self.refused(self.simple(r=4)[0].judge(), 'volatile-register')
        self.assertEqual(self.simple(slot=CHR)[0].judge()[0]['status'], 'closed')

    def test_byte_and_ir_disagreement(self):
        a, load, use = self.simple()
        for pc, code in ((load, '8b3db0468a00'), (load, '8b1dbc468a00'), (load, '893dbc468a00'), (use, 'ffd6'),
                         (use, 'ffe7'), (use, 'ff17')):
            b = copy.deepcopy(a)
            b.code[pc] = bytes.fromhex(code)
            self.assertFalse(any(r['status'] == 'grant' for r in b.judge()), code)
        for index in range(4):
            b = copy.deepcopy(a)
            row = next(r for r in b.rows if r[0] == use)
            row[3][index] = ['COPY', ['unique', 1, 4], [['const', 1, 4]]]
            self.assertFalse(any(r['status'] == 'grant' for r in b.judge()), index)
        b = copy.deepcopy(a)
        next(r for r in b.rows if r[0] == use)[3][2][2][2][1] += 1  # wrong pushed return address
        self.assertFalse(any(r['status'] == 'grant' for r in b.judge()))

    def test_arguments_and_cleanup(self):
        def body(pushes, clean, extra=None):
            a = Asm()
            a.load()
            for i in range(pushes):
                a.push()
                if extra and i == 0:
                    extra(a)
            a.call()
            a.clean(clean)
            a.kill()
            a.ret()
            return a.judge()

        def store(delta):
            at, tmp = ['unique', 9, 4], ['unique', 20, 4]
            return lambda a: a.add('90909090', 'MOV', [['INT_ADD', at, [['const', delta, 4], ESP]],
                                                       ['COPY', tmp, [reg(0)]], ['STORE', None, [RAM, at, tmp]]])
        self.assertEqual(body(2, 8)[0]['status'], 'grant')
        self.assertEqual(body(2, 8, store(4))[0]['status'], 'grant')
        self.refused(body(2, 8, store(0)), 'argument-overwrite')
        self.refused(body(2, 4), 'cleanup-shape')
        self.refused(body(2, 16), 'cleanup-shape')
        self.refused(body(1, 8), 'argument')
        self.refused(body(2, 8, lambda a: a.clean(4)), 'argument-stack')

    def test_plan_and_lower(self):
        a, load, use = self.simple()
        raw = grants(a.judge()).encode()
        image = bytearray(0x3000)
        for pc, code in a.code.items():
            image[pc - 0x400000:pc - 0x400000 + len(code)] = code

        class Layout:
            thunks = ()

            @staticmethod
            def owner(pc):
                return BASE if BASE <= pc < a.pc else 0

        def run(data, image=image, sha=None, approved={TOK: 'string_token'}):
            return plan(data, sha or hashlib.sha256(data).hexdigest(), image, Layout, IMPORTS, approved)
        ready = run(raw)
        rows = {r[0]: r for r in a.rows}
        self.assertEqual(ready.keys(), {load, use})
        d = f'text_calls::Definition{{{BASE:#x},{load:#x},0x8a46bc,28}}'
        self.assertEqual(lower(rows[load], a.code[load], ready[load], RAM), f'text_calls::bind(m,{BASE:#x},{load:#x},{d});')
        self.assertEqual(lower(rows[use], a.code[use], ready[use], RAM),
                         f'text_calls::invoke(m,{BASE:#x},{use:#x},text_calls::Use{{{d},{use:#x}}});')
        lines = raw.splitlines(keepends=True)
        bad = bytearray(image)
        bad[use - 0x400000 + 1] ^= 1
        for args in ((raw, image, 'f' * 64), (raw, bad), (raw, image, None, {}),
                     (lines[0] + b''.join(lines[2:]),),            # use without its definition
                     (raw.replace(b'\t28\t', b'\t24\t', 1),),
                     (raw + lines[-1],)):
            with self.assertRaises(Refuse):
                run(*args)
        with self.assertRaises(Refuse):
            lower(rows[use], a.code[use], {**ready[use], 'reg_offset': 24}, RAM)


@unittest.skipUnless(os.environ.get('SHO_REPO'), 'SHO_REPO not set')
class Real(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.client = Client(Path(os.environ['SHO_REPO']).resolve())
        cls.owner = cls.client.owner(0x401080)

    def judge(self, rows=None, code=None, roots=(), services=None):
        base = self.owner
        item = Owner(base.entry, rows or list(base.rows.values()), code or base.code, base.ram, base.roots | set(roots),
                     base.slots, base.services if services is None else services)
        return next((r for r in recover(item, self.client.imports, CDECL) if r['load'] == 0x40111e), None)

    def test_winmain(self):
        item = self.judge()
        self.assertEqual((item['status'], item['reg_offset'], [u['pc'] for u in item['uses']], item['boundaries']),
                         ('grant', 28, [0x40112e, 0x4011aa], [0x401212, 0x401262]))

    def test_every_extra_entry_before_a_use_refuses_it(self):
        for pc in [pc for pc in self.owner.rows if 0x40111e < pc <= 0x4011aa]:
            item = self.judge(roots=[pc])
            kept = item['status'] == 'grant' and 0x4011aa in [u['pc'] for u in item['uses']]
            # The 401162..40118c arm jumps to 4011fc and never reaches the second use.
            self.assertEqual(kept, 0x401162 <= pc <= 0x40118c, hex(pc))

    def test_second_use_needs_the_service_contract(self):
        item = self.judge(services=())
        self.assertEqual((item['status'], [u['pc'] for u in item['uses']]), ('closed', [0x40112e]))

    def test_leaks_and_bytes(self):
        for pc in (0x401144, 0x4011a3, 0x401252):
            rows = copy.deepcopy(list(self.owner.rows.values()))
            next(r for r in rows if r[0] == pc)[3].insert(0, ['COPY', ['unique', 1, 4], [reg(EDI)]])
            self.assertEqual(self.judge(rows)['reason'], 'escape:read')
        for pc, raw in ((0x40111e, '8b3db0468a00'), (0x40112e, 'ffd6'), (0x4011aa, 'ffe7'), (0x401130, '83c404')):
            item = self.judge(code={**self.owner.code, pc: bytes.fromhex(raw)})
            self.assertTrue(item is None or item['status'] == 'refuse', hex(pc))


if __name__ == '__main__':
    unittest.main()
