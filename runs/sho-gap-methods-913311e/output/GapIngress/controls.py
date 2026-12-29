"""Invented immutable rows and file ranges. No guest machine or code generation."""
from pathlib import Path
import itertools
import struct
import sys
import unittest
sys.path.insert(0,str(Path(__file__).resolve().parent))
import ingress as g

class Cut(unittest.TestCase):
    def test_each_ordered_subset_and_header(self):
        r={32:[(32,36),(48,50)],258:[(258,259)],768:[(768,791)]}
        allrows=g.roster(r,r)
        for n in range(4):
            for ks in itertools.combinations(r,n):
                raw=g.roster(ks,r);self.assertEqual(n,g.check_subset(raw,g.sha(raw),allrows))
        self.assertIn(b'0x20\t00000020-00000023;00000030-00000031\n',allrows)

    def test_sealed_malformed_and_held_rosters(self):
        ref=b'entry\tranges\n0x21\t00000021-00000032\n0x40\t00000040-00000042\n';h,x,y=ref.splitlines(keepends=True)
        for raw in (h+y+x,h+x+x,h+x.rstrip(),ref.replace(b'0x21',b'0x021'),ref.replace(b'\n',b'\r\n'),h+x.replace(b'32',b'33'),h+y.replace(b'0x40',b'0x30'),b'\xef\xbb\xbf'+ref,ref+b'\n',b''):
            with self.subTest(raw=raw),self.assertRaises(ValueError):g.check_subset(raw,g.sha(raw),ref)
        with self.assertRaises(ValueError):g.check_subset(ref,g.sha(h),ref)

    def test_every_offset_and_tail_words(self):
        word=lambda x:struct.pack('<I',x); va=0x12345678; other=va+1
        data=b'Z'+word(va)+b'QQ'+word(other);self.assertEqual([(1,va),(7,other)],list(g.data_windows(data,{va,other})))
        image=object.__new__(g.PE);image.seg=[('X',1000,0,4),('Y',9000,4,7)]
        self.assertEqual((None,'file'),image.va(1,4));self.assertEqual((9003,'Y'),image.va(7,4));self.assertEqual(7,image.file(9003,4))
        for src,target,answer in [(9001,va,True),(9002,va,False),(9001,other,False),(None,va,False)]:self.assertEqual(answer,g.origin_ok(src,target,va,{9001}))

    def test_overlapping_metadata_ranges_and_boundaries(self):
        m=g.Metadata();m.mark(10,5,'A');m.mark(12,2,'B');m.mark(13,3,'A');m.mark(21,1,'C');m.seal()
        self.assertEqual(m.bytes,7);self.assertEqual(m.intersect(9,1),set());self.assertEqual(m.intersect(9,4),{'A','B'});self.assertEqual(m.get(14),{'A'});self.assertEqual(m.intersect(15,7),{'A','C'});self.assertEqual(m.intersect(16,5),set());self.assertEqual(m.get(22),set())

    def test_foreign_and_unowned_carriers_stay_held(self):
        def f(src=102,end=104,old=None,trial=None,target=150,refs=()):return g.window_role(src,end,old,trial,100,target,set(refs))
        self.assertEqual(f(old=(100,4,300)),'embedded-old-owned');self.assertEqual(f(old=(100,4,0)),'embedded-old-unowned');self.assertEqual(f(src=100,old=(100,4,300)),'prior-listed-start')
        self.assertEqual(f(trial=(100,4,100)),'embedded-own-packet');self.assertEqual(f(trial=(100,4,99)),'foreign-packet-carrier');self.assertEqual(f(),'unlisted-source')
        self.assertEqual(f(src=100,trial=(100,4,100),refs=[150]),'matched-local-control');self.assertEqual(f(src=100,trial=(100,4,100),refs=[151]),'unresolved-own-boundary');self.assertEqual(f(src=100,end=103,trial=(100,4,100),refs=[150]),'unresolved-own-boundary')

    def test_exact_FIP_field_without_general_alias_waiver(self):
        k=dict(op='COPY',ix=0,out=['register',4268,4],ins=[['const',128,4]],pc=128,size=3,owner=100,target=128,body=100,starts={128,131},ops=[],mnemonic='FLD');self.assertEqual(g.fieldrole(**k),'self-fip')
        for change in [dict(out=['register',4268,2]),dict(out=['register',4264,4]),dict(target=127),dict(ins=[['ram',128,4]]),dict(owner=None),dict(owner=101),dict(mnemonic='MOV'),dict(starts={131}),dict(ix=-1),dict(ins=[['const',131,4]])]:self.assertIsNone(g.fieldrole(**(k|change)))

    def test_local_labels_and_continuation_do_not_license_indirect_target(self):
        k=dict(op='STORE',ix=2,out=None,ins=[['space','ram',0],['register',16,4],['const',133,4]],pc=128,size=5,owner=100,target=133,body=100,starts={128,133},ops=[['CALLIND',None,[['register',0,4]]]],mnemonic='CALL');self.assertEqual(g.fieldrole(**k),'own-call-continuation-field')
        for change in [dict(op='CALLIND'),dict(owner=90),dict(target=135),dict(starts={128}),dict(ops=[['RETURN',None,[]]])]:self.assertIsNone(g.fieldrole(**(k|change)))
        j=k|dict(op='BRANCH',ix=0,ins=[['ram',133,4]],mnemonic='JMP');self.assertEqual(g.fieldrole(**j),'local-control');self.assertIsNone(g.fieldrole(**(j|dict(ins=[['const',133,4]]))));self.assertIsNone(g.fieldrole(**(j|dict(starts={128}))))

if __name__=='__main__':unittest.main(verbosity=2)
