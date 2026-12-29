"""Invented static graph records only. No guest machine, image or operation."""
import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location('scope', Path(__file__).resolve().parents[1]/'tools/lift/check_mutex_scope.py')
s = importlib.util.module_from_spec(spec)
spec.loader.exec_module(s)


class ScopeTests(unittest.TestCase):
    def test_foreign_arrivals_and_wrong_owner(self):
        intervals = {p: home for home in (100,200) for p in range(home,home+10)}
        def check(pc, size, owner, kind, target):
            s.arrival(pc,size,owner,kind,target,intervals,{200})
        check(99,1,90,'ret',0)
        check(201,2,200,'branch',208)
        for row in [(8,5,1,'call',100), (10,2,0,'stop',103), (7,2,0,'branch',201),
                    (90,10,90,'call',5), (98,2,90,'native',0), (95,5,90,'service',0),
                    (103,2,100,'branch',100), (202,2,200,'branch',104), (202,2,200,'call',207),
                    (105,2,200,'native',0), (109,2,100,'native',0), (204,1,0,'ret',0)]:
            with self.subTest(row=row), self.assertRaises(ValueError):
                check(*row)

    def test_mandatory_stop_cannot_be_bypassed(self):
        prefix = {7:s.Site(7,1,7,'PUSH','native',0,''),8:s.Site(8,2,7,'MOV','native',0,'')}
        s.straight(prefix,7,7,10,{'PUSH','MOV'})
        for bad in [dict(kind='ret',name='RET'), dict(kind='branch',target=10), dict(size=3),
                    dict(owner=8), dict(kind='service'), dict(kind='call'), dict(target=12)]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                s.straight({**prefix,8:prefix[8]._replace(**bad)},7,7,10,{'PUSH','MOV'})
        stop = s.Site(10,3,7,'MOV','stop',0,'deny')
        for bad in [dict(kind='native'), dict(reason='other'), dict(name='RET',kind='ret'), dict(target=50)]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                s.boundary({10:stop._replace(**bad)},10,7,'MOV','stop',3,reason='deny')

    def test_canonical_role_subset(self):
        a = s.Root(90,0x111000,0x11100c,0x111011,0xc000,0x111020,0x456000,0x456006)
        b = a._replace(index=91,entry=0x112000,cell=0xc010)
        held = b._replace(index=1641,entry=0x115000,cell=0xc020)
        candidates = [a,b,held]
        self.assertEqual(s.selection(s.HEADER+b.record(),candidates),{b.pc})
        for rows in [held.record(), a.record()*2, b.record()+a.record(), b'\n', a.record().rstrip(),
                     a.record().replace(b'0xc000',b'0xc010'), b.record().replace(b'0x112000',b'0x0112000'),
                     a._replace(close=0x111777).record(), a._replace(registration=a.registration+1).record(),
                     b.record().replace(b'mutex_create',b'mutex_release')]:
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                s.selection(s.HEADER+rows,candidates)

    def test_only_matching_predecessor_pairs(self):
        new = b'0x454545\t6\t4\t0x454500\tCALL\tservice\t\t\n'
        for service, symbol in [('c_allocate','MSVCR80.dll!malloc'), ('aligned_allocate','MSVCR80.dll!_aligned_malloc'),
                                ('mutex_create','KERNEL32.dll!CreateMutexA')]:
            crt = service != 'mutex_create'
            old = new.replace(b'service\t\t',b'stop\t\timport:'+symbol.encode())
            binding = {0x454545:(service,symbol)}
            self.assertEqual(s.service_change(old,new,binding,crt),(0x454545,0x454500))
            for other in {'release_new','aligned_allocate','c_allocate','mutex_create'} - {service}:
                with self.subTest(service=service,other=other),self.assertRaises(ValueError):
                    s.service_change(old,new,{0x454545:(other,symbol)},crt)
            with self.assertRaises(ValueError):
                s.service_change(old,new,binding,not crt)
            for drift in [new.replace(b'454500',b'454501'),new.replace(b'CALL',b'MOV'),new.replace(b'\t6\t4',b'\t5\t3'),
                          new.replace(b'\t\t\n',b'\t0x5abcde\t\n'),new.rstrip()]:
                with self.subTest(drift=drift), self.assertRaises(ValueError):
                    s.service_change(old,drift,binding,crt)

    def test_driver_cannot_activate_a_callback(self):
        head = b'begin();\ntry {\n'
        setup = b'machine.mutexes.emplace(machine.ram);\n'
        tail = b'for (;;) next = dispatch(guest, machine, next);\n}\n'
        original = head + tail
        self.assertTrue(s.bootstrap(original,head+setup+tail,True))
        for changed in (original,setup+original,original+setup,head+setup*2+tail,
                        head+setup+b'next = alternate;\n'+tail,head+setup+b'callback();\n'+tail):
            with self.subTest(changed=changed), self.assertRaises(ValueError):
                s.bootstrap(original,changed,True)

    def test_service_order_and_lossy_columns(self):
        h = b'va\tservice\timport\n'
        row = b'0x123\talpha\tlib!sample\n'
        for bad in [row*2,row+row.replace(b'123',b'121'),row.replace(b'123',b'0123'),
                    row.replace(b'\n',b'\tsecret\n'),row.replace(b'\n',b'\r\n')]:
            with self.subTest(bad=bad),self.assertRaises(ValueError):
                s.services(h+bad)


if __name__ == '__main__':
    unittest.main()
