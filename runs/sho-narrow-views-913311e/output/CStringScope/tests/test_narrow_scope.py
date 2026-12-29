"""Invented static records only. No project executable or generated code is used."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import struct
import unittest

source = Path(__file__).resolve().parents[1]/'tools/lift/check_narrow_scope.py'
spec = spec_from_file_location('narrow_screen', source)
s = module_from_spec(spec)
spec.loader.exec_module(s)


class StaticRoles(unittest.TestCase):
    def test_forged_or_extra_sink_argument(self):
        pc = 0x403310
        lea = bytes.fromhex('8d4c2420')
        right = s.FF + bytes.fromhex('506830109000e8') + struct.pack('<i',s.SINK-pc-17)
        good = s.shape(pc, lea, right+s.ADD)
        self.assertEqual((good.delta,good.sink,good.cleanup),(32,pc+12,pc+17))
        self.assertIsNone(s.shape(pc, lea, right+bytes.fromhex('83c40c')).cleanup)
        self.assertIsNone(s.shape(pc, lea, right+s.MOVS+s.ADD).cleanup)
        for mutation in (right[:6]+b'\x51'+right[7:],right[:-4]+struct.pack('<i',s.SINK-pc-16),
                         right[:2]+b'\x00'+right[3:]):
            self.assertIsNone(s.shape(pc,lea,mutation+s.ADD))
        self.assertIsNone(s.shape(pc,bytes.fromhex('8d542420'),right+s.ADD))
        self.assertEqual(s.shape(pc,bytes.fromhex('8d4c24fc'),right+s.ADD).delta,-4)

    def test_role_not_just_opcode(self):
        w = s.Window(0x234,0x230,20,0x240,0x245)
        rows = {a:s.Row(a,n,ops,0x200,m,k,s.SINK if a==w.sink else None,
                        'import:'+s.GETTER.decode() if a==w.pc else '') for a,n,ops,m,k in s.roles(w)}
        rows[s.SINK] = s.Row(s.SINK,1,3,s.SINK,'RET','ret',None,'')
        direct = {w.pc:rows[w.pc]}
        for addr, bad in ((w.pc,dict(kind='service')), (w.sink,dict(target=s.SINK+1)),
                          (w.pc+6,dict(owner=0x201)), (w.cleanup,dict(ops=8)),
                          (s.SINK,dict(kind='stop'))):
            changed = {**rows,addr:rows[addr]._replace(**bad)}
            with self.subTest(pc=addr), self.assertRaisesRegex(ValueError,'role'):
                s.verify_roles(changed,{w.pc:w},direct)

    def test_foreign_resume_and_branch_must_not_be_own(self):
        w = s.Window(0x230,0x22c,12,0x23c,0x241)
        edges = {(0x106,0x22c),(0x120,0x241)}
        self.assertEqual(s.alias_role(w.pc,w.pc+6,'STORE',w,edges),'own resume')
        self.assertEqual(s.alias_role(0x106,w.lea,'CBRANCH',w,edges),'to LEA')
        for alias in ((w.pc+1,w.pc+6,'STORE'),(w.pc,w.pc+6,'COPY'),
                      (0x120,w.cleanup,'BRANCH'),(0x105,w.lea,'BRANCH')):
            self.assertEqual(s.alias_role(*alias,w,edges),'other')

    def test_branch_bypass_changes_constructor_cut(self):
        rows = {1:s.Row(1,1,1,1,'JZ','branch',4,''),
                2:s.Row(2,1,3,1,'CALL','call',8,''),
                3:s.Row(3,1,1,1,'CALL','stop',None,'import:unit'),
                4:s.Row(4,1,1,1,'RET','ret',None,'')}
        self.assertIn(3,s.reachable(rows,1))
        self.assertNotIn(3,s.reachable(rows,1,{2}))
        rows[1] = rows[1]._replace(target=3)
        self.assertIn(3,s.reachable(rows,1,{2}))
        self.assertNotIn(4,s.reachable(rows,1))

    def test_cleanup_alias_is_conditional(self):
        store,producer = s.BASE+16,s.BASE+8
        rows = {store:s.Row(store,8,3,s.BASE,'MOV','native',None,''),
                producer:s.Row(producer,6,4,s.BASE,'CALL','stop',None,'unit:basic_string@D')}
        image = bytes(16)+bytes.fromhex('c684242400000000')
        action = {'action':'0x100','ebp_disp':-32,'narrow_dtor_slot':'0x8a4338'}
        def check(disp, extra, desc):
            return s.state_link(rows,image,{'actions':[desc],'nominal_depth':40},(store,extra,producer,None),disp)
        self.assertEqual(check(-32,0,action)['held_producer'],hex(producer))
        for wrong in ((-28,0,action),(-32,4,action),(-32,0,{**action,'narrow_dtor_slot':'0x8'})):
            with self.assertRaisesRegex(ValueError,'mismatch'):
                check(*wrong)

    def test_selection_cannot_bypass_cut(self):
        line = b'0x810\t0x800\t0x816\t0x8a4354\tnarrow_view\t0x80c\t0x24\t0x81c\t0x821\n'
        exact = {0x810:line}
        holds = {0x810:['no issuer']}
        with self.assertRaisesRegex(ValueError,'no issuer'):
            s.check_approved(s.HEADER+line,exact,holds)
        for other in (line+line,line.replace(b'0x24',b'0x28'),line[:-1],line.replace(b'\n',b'\r\n')):
            with self.assertRaisesRegex(ValueError,'noncanonical'):
                s.check_approved(s.HEADER+other,exact,holds)

    def test_unauthorized_matrix_delta_or_changed_dispatch(self):
        unchanged = {'program.cpp':b'block1','gaps.tsv':b'','unlisted.bin':b'',
                     'sites.tsv':b'0x800\t5\t3\t0x800\tCALL\tstop\t0x900\tcall-thunk\n'}
        for delta, reason in (({'program.cpp':b'block2'},'program.cpp'),
                              ({'sites.tsv':unchanged['sites.tsv'].replace(b'stop',b'service')},'non-matrix'),
                              ({},'unapproved W32 projection')):
            with self.assertRaisesRegex(ValueError,reason):
                s.matrix_delta(unchanged,{**unchanged,**delta},b'',b'expected approved matrix row')


if __name__ == '__main__':
    unittest.main()
