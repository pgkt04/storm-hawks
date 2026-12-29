"""Synthetic labels, catalog fragments and literal graph records; no execution model."""
from collections import Counter
from pathlib import Path
from types import SimpleNamespace
import runpy
import unittest

R = SimpleNamespace(**runpy.run_path(str(Path(__file__).resolve().parents[1]/'tools/lift/check_sync_roles.py')))


class Scope(unittest.TestCase):
    def test_ceiling_is_not_authority(self):
        a = R.Rule(1,0x120,R.SEM,0x12b,0x136,0x4000,0x13b,0x270,0x276)
        b = R.Rule(2,0x150,R.MUTEX,0x156,0x161,0x4004,0x16d,0x380,0x3ad)
        pick = lambda data: R.select(data,[a,b])
        self.assertEqual(pick(R.HEADER), {})
        self.assertEqual(pick(R.HEADER+b.record()), {b.pc:b})
        self.assertEqual(pick(R.HEADER+a.record()+b.record()), {a.pc:a,b.pc:b})
        invalid = [a._replace(**{k:getattr(a,k)+1}) for k in ('owner','pc','save','reg','exit','close','cell')]
        invalid.extend([b._replace(service=R.SEM), b._replace(close=b.exit+6)])
        for row in invalid:
            with self.subTest(role=row), self.assertRaises(ValueError):
                pick(R.HEADER+row.record())
        for data in (a.record(),R.HEADER+b.record()+a.record(),R.HEADER+a.record()*2,
                     R.HEADER+b.record()[:-1],R.HEADER+b'\n',R.HEADER+a.record().replace(b'0x12b',b'0x012b')):
            with self.subTest(raw=data), self.assertRaises(ValueError):
                pick(data)

    def test_external_cut_includes_orphans_stops_and_private_returns(self):
        protected = {n:0x40 for n in range(0x40,0x50)}
        local = {0x46:0x42}
        R.arrival(0x3f,1,0x30,b'ret',0,protected,local)
        R.arrival(0x46,2,0x40,b'branch',0x42,protected,local)
        for src in ((0x10,5,0,b'stop',0x44), (0x25,2,0x20,b'branch',0x42),
                    (0x35,11,0x30,b'call',0x90), (0x3f,1,0,b'stop',0),
                    (0x46,2,0x40,b'branch',0x43), (0x46,2,0x40,b'call',0x42),
                    (0x4d,5,0x40,b'native',0), (0x45,1,0,b'native',0),
                    (0x10,5,0x10,b'initializer',0x40)):
            with self.subTest(row=src), self.assertRaises(ValueError):
                R.arrival(*src,protected,local)
        for label in ('safe-handler','callback','policy','dispatch','table-word','literal-slot-interior'):
            with self.subTest(label=label), self.assertRaises(ValueError):
                R.outside([0x32,0x41],protected,label)

    def test_stopped_cleanup_blocks_loop_and_return_only_if_both_arms_held(self):
        s = R.Site
        rows = {20:s(1,20,'TEST','native'),21:s(2,20,'JZ','branch',32),23:s(1,20,'PUSH','native'),
                24:s(5,20,'CALL','stop',800,'delete'),29:s(3,20,'JNZ','branch',23),
                32:s(1,20,'PUSH','native'),33:s(6,20,'CALL','stop',0,'close'),39:s(1,20,'RET','ret')}
        def verify(d):
            # Both sinks can still be stops when one branch bypasses the
            # delete directly into its continuation. Apply the ingress gate too.
            R.arrival(21,2,20,b'branch',d[21].target,{v:20 for v in range(20,40)},{21:32,29:23})
            return R.cut(d,20,[20],{},{24:'delete',33:'close'})
        self.assertEqual(verify(rows),{20,21,23,24,32,33})
        for pc,change in ((24,dict(kind='service')),(24,dict(kind='call')),(24,dict(kind='native')),
                          (33,dict(reason='release')),(33,dict(kind='native')),(21,dict(target=23)),
                          (21,dict(target=29)),(21,dict(target=39)),(32,dict(owner=300))):
            with self.subTest(pc=pc,change=change), self.assertRaises(ValueError):
                verify({**rows,pc:rows[pc]._replace(**change)})

    def test_switch_has_no_implicit_next(self):
        s = R.Site
        rows = {10:s(7,10,'JMP','switch'),17:s(1,10,'RET','ret'),
                21:s(2,10,'JMP','branch',31),31:s(2,10,'JMP','stop',0,'held')}
        visit = lambda sidecar:R.cut(rows,10,[10],sidecar,{31:'held'})
        self.assertEqual(visit({10:(21,31)}), {10,21,31})
        for sidecar in ({},{10:()},{10:(17,21)},{10:(21,10)}):
            with self.subTest(cases=sidecar), self.assertRaises(ValueError):
                visit(sidecar)

    def test_unavoidable_registration_prefix(self):
        rows = {10:R.Site(2,10,'PUSH','native'),12:R.Site(4,10,'MOV','native')}
        R.linear(rows,10,10,16,{'PUSH','MOV'})
        for mutation in (dict(kind='branch',target=31),dict(kind='ret'),dict(kind='stop'),dict(kind='service'),
                         dict(size=5),dict(mnemonic='CALL'),dict(owner=11),dict(reason='foreign'),dict(target=42)):
            with self.subTest(record=mutation), self.assertRaises(ValueError):
                R.linear({10:rows[10],12:rows[12]._replace(**mutation)},10,10,16,{'PUSH','MOV'})

    def test_typed_words_require_unique_direction_width_and_register(self):
        ram = ['ram',128,4]
        eax = ['register',0,4]
        save = [['COPY',ram,[eax]]]
        self.assertTrue(R.operand('save',128,'MOV',save))
        self.assertTrue(R.operand('read',128,'MOV',[['COPY',eax,[ram]]]))
        self.assertFalse(R.operand('read',128,'MOV',save))
        for dest,src in ((ram,['register',4,4]),(['ram',128,1],eax),(['ram',129,4],eax),(ram,['const',0,4])):
            self.assertFalse(R.operand('save',128,'MOV',[['COPY',dest,[src]]]))
        ret = [['STORE',None,[['space','ram',0],['register',16,4],['const',64,4]]],['CALL',None,[ram]]]
        self.assertTrue(R.operand('resume',64,'CALL',ret))
        self.assertFalse(R.operand('resume',65,'CALL',ret))
        self.assertFalse(R.operand('resume',64,'PUSH',ret))
        self.assertFalse(R.operand('exit',64,'PUSH',ret))
        with self.assertRaises(ValueError):
            R.outside(range(126,130),{128,129,130,131},'straddling dword')

    def test_thunk_and_import_roles_preserve_all_unrelated_bytes(self):
        header = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
        first = b'0x20\t5\t3\t0x20\tCALL\tstop\t0x90\tcall-thunk\n'
        orphan = b'0x25\t2\t4\t\tCALL\tstop\t\tunknown\n'
        second = b'0x40\t6\t4\t0x30\tCALL\tstop\t\timport:fixture\n'
        raw = header+first+orphan+second
        changes = {32:(len(header),first),64:(raw.index(second),second)}
        expected = header+b'0x20\t5\t3\t0x20\tCALL\tservice\t0x90\t\n'+orphan+b'0x40\t6\t4\t0x30\tCALL\tservice\t\t\n'
        self.assertEqual(R.projected_sites(raw,changes), R.digest(expected))
        self.assertNotEqual(R.projected_sites(raw,changes), R.digest(expected.replace(orphan,b'')))
        self.assertNotEqual(R.projected_sites(raw,changes), R.digest(expected.replace(b'0x90',b'')))
        with self.assertRaises(ValueError):
            R.projected_sites(raw,{32:changes[64]})
        with self.assertRaises(ValueError):
            R.obj(b'{"sites.tsv":"first","sites.tsv":"second"}')

    def test_undecoded_denials_remain_strictly_inside_gaps(self):
        raw = b'start\tend_exclusive\n0x10\t0x14\n0x20\t0x28\n'
        R.gap_roles(raw,{16,19,32,39})
        for pc in (15,20,31,40):
            with self.subTest(pc=pc), self.assertRaises(ValueError):
                R.gap_roles(raw,{16,19,32,39,pc})

    def test_two_product_sites_in_one_owner_clear_it_only_once(self):
        data = b'entry_va\tstops\n00000020\t2\n00000040\t2\n'
        result = R.projected_functions(data,Counter({32:2,64:1}))
        self.assertEqual(result,(R.digest(b'entry_va\tstops\n00000020\t0\n00000040\t1\n'),1))
        for counts in ({32:3},{96:1}):
            with self.assertRaises(ValueError):
                R.projected_functions(data,counts)


if __name__ == '__main__':
    unittest.main()
