"""Synthetic controls. All p-code below is invented; no bytes, addresses or frames come from sho.exe."""
import unittest

import string_witness as sw

EBX, ESI, EDI = 12, 24, 28
CTOR, DTOR, FIND, WIDE, CDECL = 0x9004, 0x9008, 0x900c, 0x9010, 0x9014
NAMES = {CTOR: sw.CTOR_CSTR, DTOR: sw.DTOR + 'QAE@XZ', FIND: '?find@' + sw.NARROW + 'QBEIPBDI@Z',
         WIDE: '?c_str@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QBEPB_WXZ',
         CDECL: '??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV' + sw.NARROW + '0@ABV10@0@Z'}
SLOTS = {s: ('MSVCP80.dll', n) for s, n in NAMES.items()}
POPS = {('imp', CTOR): 4, ('imp', DTOR): 0, ('imp', FIND): 8, ('imp', WIDE): 0}
REG = lambda r, n=4: ['register', r, n]
UNI = lambda i, n=4: ['unique', i, n]
NUM = lambda v: ['const', v & sw.MASK, 4]
RAM = ['space', 'ram', 0]


class Asm:
    """One row per call, four-byte pretend instructions."""

    def __init__(self, at=0x5000):
        self.at, self.rows = at, {}

    def put(self, *ops):
        va = self.at
        self.rows[va] = [va, 4, 'X', [list(o) for o in ops]]
        self.at += 4
        return va

    def lea(self, dst, src, disp):
        return self.put(('INT_ADD', REG(dst), [REG(src), NUM(disp)]))

    def mov(self, dst, src):
        return self.put(('COPY', REG(dst), [REG(src)]))

    def imm(self, dst, value):
        return self.put(('COPY', REG(dst), [NUM(value)]))

    def slot(self, dst, slot):
        return self.put(('COPY', REG(dst), [['ram', slot, 4]]))

    def load(self, dst, src, disp, width=4):
        return self.put(('INT_ADD', UNI(1), [REG(src), NUM(disp)]), ('LOAD', UNI(2, width), [RAM, UNI(1)]),
                        ('COPY', REG(dst, width), [UNI(2, width)]))

    def store(self, base, disp, src):
        return self.put(('INT_ADD', UNI(1), [REG(base), NUM(disp)]), ('STORE', None, [RAM, UNI(1), REG(src)]))

    def push(self, node):
        return self.put(('COPY', UNI(3), [node]), ('INT_SUB', REG(16), [REG(16), NUM(4)]),
                        ('STORE', None, [RAM, REG(16), UNI(3)]))

    def call(self, target, imported=True):
        ret = [('INT_SUB', REG(16), [REG(16), NUM(4)]), ('STORE', None, [RAM, REG(16), NUM(self.at + 4)])]
        if imported:
            return self.put(('COPY', UNI(4), [['ram', target, 4]]), *ret, ('CALLIND', None, [UNI(4)]))
        return self.put(*ret, ('CALL', None, [['ram', target, 4]]))

    def cmp(self, base, disp, limit):
        return self.put(('INT_ADD', UNI(1), [REG(base), NUM(disp)]), ('LOAD', UNI(2), [RAM, UNI(1)]),
                        ('COPY', UNI(5), [UNI(2)]), ('INT_LESS', ['register', 512, 1], [UNI(5), NUM(limit)]))

    def jump(self, target, flag=None):
        node = ['ram', target, 4]
        return self.put(('BRANCH', None, [node]) if flag is None else ('CBRANCH', None, [node, ['register', flag, 1]]))

    def ret(self, count=0):
        return self.put(('LOAD', ['register', 644, 4], [RAM, REG(16)]), ('INT_ADD', REG(16), [REG(16), NUM(4 + count)]),
                        ('RETURN', None, [['register', 644, 4]]))


def run(asm, pops=POPS, helpers=None):
    return sw.observe(0x5000, asm.rows, SLOTS, NAMES, pops.get, helpers or {})


def offsets(result):
    return [(a['offset'], a['width'], a['mode']) for a in result['access']]


class Typing(unittest.TestCase):
    def borrowed(self, target=FIND):
        a = Asm()
        a.mov(ESI, 4)
        a.push(NUM(3))
        a.push(NUM(77))
        a.mov(4, ESI)
        a.call(target)
        return a

    def test_borrowed_member_types_later_and_earlier_loads(self):
        a = Asm()
        a.mov(ESI, 4)
        a.load(EDI, ESI, 11)
        a.push(NUM(3)), a.push(NUM(77)), a.mov(4, ESI), a.call(FIND)
        a.load(EBX, ESI, 22, 2)
        a.ret()
        self.assertEqual(sorted(offsets(run(a))), [(11, 4, 'r'), (22, 2, 'r')])

    def test_extent_is_half_open(self):
        for disp, seen in ((27, 1), (28, 0), (-1, 0)):
            a = self.borrowed()
            a.load(EDI, ESI, disp)
            a.ret()
            self.assertEqual(len(run(a)['access']), seen, disp)

    def test_wide_or_free_function_does_not_type(self):
        for target in (WIDE, CDECL):
            a = self.borrowed(target)
            a.load(EDI, ESI, 11)
            a.ret()
            self.assertEqual(run(a)['access'], [])
        self.assertFalse(sw.is_member(NAMES[CDECL]))

    def test_partial_register_write_breaks_identity(self):
        a = self.borrowed()
        a.put(('COPY', REG(ESI, 1), [['const', 9, 1]]))
        a.load(EDI, ESI, 11)
        a.ret()
        self.assertEqual(run(a)['access'], [])

    def test_volatile_register_is_lost_at_call(self):
        a = self.borrowed()
        a.load(EDI, 4, 11)
        a.ret()
        self.assertEqual(run(a)['access'], [])

    def test_stale_loop_copy_is_not_the_new_pointer(self):
        a = Asm()
        a.mov(ESI, EBX)
        top = a.mov(EDI, ESI)          # previous iteration's object
        a.load(ESI, EBX, 60)           # new object, same defining site
        a.push(NUM(3)), a.push(NUM(77)), a.mov(4, ESI), a.call(FIND)
        a.load(0, EDI, 11)
        a.jump(top, 518)
        a.ret()
        self.assertEqual(run(a)['access'], [])

    def test_join_of_different_pointers_is_untyped(self):
        a = self.borrowed()
        a.jump(a.at + 8, 518)
        a.mov(ESI, EBX)
        a.load(EDI, ESI, 11)
        a.ret()
        self.assertEqual(run(a)['access'], [])


class Lifetime(unittest.TestCase):
    def frame(self):
        a = Asm()
        a.lea(16, 16, -52)
        a.push(NUM(0x8123))
        a.lea(4, 16, 13)               # object at ESP+9 once the argument is popped
        a.call(CTOR)
        return a

    def test_only_live_frame_storage_counts(self):
        a = self.frame()
        live = a.load(EDI, 16, 9 + 20)
        a.lea(4, 16, 9)
        a.call(DTOR)
        a.load(EDI, 16, 9 + 20)
        a.lea(16, 16, 52)
        a.ret()
        result = run(a)
        self.assertEqual([(x['va'], x['offset']) for x in result['access']], [(live, 20)])
        self.assertTrue(result['balanced'])

    def test_unknown_callee_pop_loses_the_frame(self):
        a = self.frame()
        a.call(0x7000, imported=False)
        a.load(EDI, 16, 29)
        a.lea(16, 16, 52)
        a.ret()
        result = run(a)
        self.assertEqual(result['access'], [])
        self.assertFalse(result['balanced'])

    def test_by_value_storage_dies_with_the_argument(self):
        a = Asm()
        a.lea(16, 16, -28)
        a.mov(4, 16)
        a.push(NUM(0x8123))
        a.call(CTOR)
        a.call(0x7000, imported=False)
        a.push(NUM(5))                 # reuses the consumed object's bytes
        a.lea(16, 16, 4)
        a.ret()
        result = run(a, {**POPS, ('fn', 0x7000): 28})
        self.assertEqual([b['callee_pop'] for b in result['by_value']], [28])
        self.assertEqual(result['access'], [])


class Shapes(unittest.TestCase):
    def select(self, flag=512, inline=5, heap=5):
        a = Asm()
        a.mov(ESI, 4)
        a.push(NUM(3)), a.push(NUM(77)), a.mov(4, ESI), a.call(FIND)
        a.cmp(ESI, 19, 37)
        a.jump(a.at + 12, flag)
        a.load(EDI, ESI, heap)
        a.jump(a.at + 8)
        a.lea(EDI, ESI, inline)
        a.ret()
        return [(s['field'], s['below'], s['storage']) for s in run(a)['select']]

    def test_pointer_selection(self):
        self.assertEqual(self.select(), [(19, 37, 5)])

    def test_selection_mutations(self):
        self.assertEqual(self.select(flag=518), [])    # ZF, not unsigned-below
        self.assertEqual(self.select(inline=6), [])    # different storage on each path

    def array(self, dtor=DTOR, size=44, alias=False, target=0x7100):
        a = Asm()
        a.slot(EBX, dtor)
        a.push(REG(EBX))
        if alias:
            a.mov(EDI, 16)
        a.push(NUM(6)), a.push(NUM(size)), a.push(NUM(0x8800))
        a.store(ESI, 2, 0)
        a.call(target, imported=False)
        a.ret()
        return [(r['base'], r['size'], r['count']) for r in run(a, helpers={0x7100: 3})['arrays']]

    def test_array_reports_the_actual_size(self):
        self.assertEqual(self.array(), [(0x8800, 44, 6)])

    def test_array_rejections(self):
        self.assertEqual(self.array(dtor=FIND), [])
        self.assertEqual(self.array(target=0x7104), [])
        self.assertEqual(self.array(alias=True), [])   # unrelated store may overwrite an exposed argument


class Pops(unittest.TestCase):
    def body(self, pushes, adjust, frame_pointer=False):
        a = Asm()
        if frame_pointer:
            a.push(REG(20)), a.mov(20, 16)
        for n in range(pushes):
            a.push(NUM(n))
        a.call(FIND)
        if adjust:
            a.lea(16, 16, adjust)
        if frame_pointer:
            a.mov(16, 20), a.load(20, 16, 0), a.lea(16, 16, 4)
        a.ret()
        return a.rows

    def solve(self, body):
        return sw.solve_pops({0x5000: body}, SLOTS, {})

    def test_balance_gives_the_pop(self):
        self.assertEqual(self.solve(self.body(3, 0))[0], {('imp', FIND): 12})
        self.assertEqual(self.solve(self.body(3, 8))[0], {('imp', FIND): 4})

    def test_frame_restore_gives_no_information(self):
        self.assertEqual(self.solve(self.body(3, 0, frame_pointer=True))[0], {})

    def test_impossible_balance_stays_unknown(self):
        solved, _, conflicts = self.solve(self.body(1, 8))
        self.assertEqual(solved, {})
        self.assertEqual(conflicts, {('imp', FIND): {-4: 1}})


if __name__ == '__main__':
    unittest.main()
