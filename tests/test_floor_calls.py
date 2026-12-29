"""Synthetic inert CALL records for the scoped floor/ceil producer."""
import copy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import floor_calls as calls


BASE, THUNK = 0x400000, 0x69521e
FLOOR, CEIL = 0x8a45f8, 0x8a45ac
FWD, BACK, DIRECT = 0x4ad0de, 0x6c7a2f, 0x4d278b
OWNERS = {FWD: 0x4ad090, BACK: 0x6c79e0, DIRECT: 0x4d2740}


class Layout:
    def __init__(self):
        self.rows = {THUNK: {'name': 'floor', 'inclusive_ranges': '0069521e-00695223'}}
        self.thunks = {THUNK}
        self.ranges = {v: owner for owner, window in calls.WINDOWS.items() for v in range(owner,window.limit)}

    def owner(self, v):
        return self.ranges.get(v, 0)


def record(pc):
    indirect = pc == DIRECT
    size = 6 if indirect else 5
    esp = ['register',16,4]
    ops = [['INT_SUB', esp, [esp,['const',4,4]]],
           ['STORE', None, [['space','ram',0],esp,['const',pc+size,4]]]]
    if indirect:
        ops.insert(0,['COPY',['unique',388864,4],[['ram',CEIL,4]]])
        ops.append(['CALLIND',None,[['unique',388864,4]]])
    else:
        ops.append(['CALL',None,[['ram',THUNK,4]]])
    return [pc,size,'CALL',ops]


class FloorCalls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        raw = bytearray(BACK - BASE + 8)
        for pc, code in ((THUNK,'ff25f8458a00'), (DIRECT,'ff15ac458a00'),
                         (FWD,'e83b811e00'), (BACK,'e8ead7fcff')):
            data = bytes.fromhex(code)
            raw[pc-BASE:pc-BASE+len(data)] = data
        cls.image = raw

    def setUp(self):
        self.layout = Layout()
        self.selected = calls.CALLS.copy()

    def recognize(self, pc, row=None, widths=b'\x08'):
        return calls.match(self.selected, row or record(pc), OWNERS[pc], self.image, self.layout, widths)

    def test_signed_rel32_and_absolute_import(self):
        self.assertEqual(self.recognize(FWD),'floor_value')
        self.assertEqual(self.recognize(BACK),'floor_value')
        self.assertEqual(self.recognize(DIRECT),'ceil_value')

    def test_scoped_approval_not_service_or_provider_grant(self):
        del self.selected[BACK]
        self.assertIsNone(self.recognize(BACK))
        self.selected[BACK] = self.selected[FWD]
        self.assertIsNone(self.recognize(BACK))
        self.selected[FWD] = self.selected[DIRECT]
        self.assertIsNone(self.recognize(FWD))
        self.assertEqual(self.recognize(DIRECT),'ceil_value')

    def test_cannot_rebind_a_new_pc(self):
        pc = DIRECT + 16
        raw = bytes.fromhex('ff15ac458a00')
        span = slice(pc-BASE,pc-BASE+6)
        self.addCleanup(self.image.__setitem__, span, self.image[span])
        self.image[span] = raw
        row = record(DIRECT)
        row[0] = pc
        row[3][2][2][2][1] = pc+6
        self.selected[pc] = self.selected[DIRECT]
        self.assertIsNone(calls.match(self.selected,row,OWNERS[DIRECT],self.image,self.layout,b'\x08'))

    def test_physical_modrm_rel32_and_jump_slot(self):
        for pc, changed in ((FWD,FWD), (FWD,FWD+4), (BACK,BACK+1), (BACK,THUNK+1),
                            (FWD,THUNK+2), (DIRECT,DIRECT+1), (DIRECT,DIRECT+2)):
            with self.subTest(pc=hex(pc), changed=hex(changed)):
                self.image[changed-BASE] ^= 0x10
                try:
                    self.assertIsNone(self.recognize(pc))
                finally:
                    self.image[changed-BASE] ^= 0x10

    def test_return_slot_size_selector_and_resume(self):
        for pc in OWNERS:
            for widths in (b'',b'\x04',b'\x08\x04'):
                self.assertIsNone(self.recognize(pc,widths=widths))
            for index, operand, field in ((-3,1,1),(-2,0,2),(-2,1,1),(-2,2,1),(-2,2,2),(-1,0,1)):
                row = record(pc)
                row[3][index][2][operand][field] += 1
                self.assertIsNone(self.recognize(pc,row))
            for n in (0,1,2):
                row = record(pc)
                row[n] = (pc+1, 11-row[1], 'JMP')[n]
                self.assertIsNone(self.recognize(pc,row))

    def test_wrong_iat_and_tmp_or_extra_write(self):
        original = record(DIRECT)
        for changed in ('slot','width','temp','extra'):
            row = copy.deepcopy(original)
            if changed == 'slot':
                row[3][0][2][0][1] = FLOOR
            elif changed == 'width':
                row[3][0][2][0][2] = 8
            elif changed == 'temp':
                row[3][0][1][1] += 4
                row[3][-1][2][0][1] += 4
            else:
                row[3].insert(1,['COPY',['register',0,4],[['const',0,4]]])
            self.assertIsNone(self.recognize(DIRECT,row))

    def test_broken_ownership_including_resume(self):
        for pc in OWNERS:
            for v in range(pc,pc+record(pc)[1]+1):
                self.layout.ranges[v] = 0
                self.assertIsNone(self.recognize(pc))
                self.layout.ranges[v] = OWNERS[pc]
        self.layout.thunks.add(OWNERS[DIRECT])
        self.assertIsNone(self.recognize(DIRECT))
        self.layout.thunks.remove(THUNK)
        self.assertIsNone(self.recognize(BACK))

    def test_binding_refuses_wrong_import_alias_thunk_and_policy(self):
        slots = {FLOOR:'MSVCR80.dll!floor', CEIL:'MSVCR80.dll!ceil'}
        for bad in (slots | {CEIL:slots[FLOOR]}, slots | {CEIL+4:slots[CEIL]}, slots | {FLOOR:'MSVCR80.dll!#77'}):
            with self.assertRaisesRegex(ValueError,'import identity'):
                calls.validate(self.image,self.layout,bad,set())
        with self.assertRaisesRegex(ValueError,'ownership or policy'):
            calls.validate(self.image,self.layout,slots,{0x4312ee})
        self.layout.rows[THUNK]['inclusive_ranges'] = '0069521e-00695224'
        with self.assertRaisesRegex(ValueError,'thunk identity'):
            calls.validate(self.image,self.layout,slots,set())


if __name__ == '__main__':
    unittest.main()
