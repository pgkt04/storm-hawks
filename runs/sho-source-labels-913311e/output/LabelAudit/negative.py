"""Only invented records/coordinates and ASCII source markers. No guest instructions."""
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import unittest
sys.path.insert(0,str(Path(__file__).resolve().parent))
import audit as a

class Labels(unittest.TestCase):
    def setUp(self):
        self.one = b'exports\t2\tAlpha\tPoint\tmethod\t0x10010\t0x2000'
        self.two = b'members\t9\tBeta\tPoint\tgetter\t0x10010\t0x2004'
        self.catalog = {self.one:(0x10010,'method'), self.two:(0x10010,'getter')}

    def selected(self, *lines):
        return a.select(self.catalog, a.LH + b''.join(x+b'\n' for x in lines))

    def test_aliases_are_not_qualified_name_or_owner_joins(self):
        self.assertEqual(self.selected(self.one,self.two),[(0x10010,'method'),(0x10010,'getter')])
        self.assertEqual(a.group_targets(self.selected(self.one,self.two)),{0x10010:False})
        self.assertEqual(self.selected(self.two),[(0x10010,'getter')])
        self.assertEqual(self.selected(),[])

    def test_bad_keys_are_rejected_in_every_column(self):
        fields=self.one.split(b'\t')
        for i,x in enumerate([b'slots',b'3',b'Beta',b'point',b'provider',b'0x10011',b'0x2004']):
            with self.subTest(i=i), self.assertRaises(ValueError):
                self.selected(b'\t'.join(fields[:i]+[x]+fields[i+1:]))
        for row in [self.one.replace(b'\t2\t',b'\t02\t'),self.one.replace(b'0x10010',b'0x010010'),self.one.replace(b'0x2000',b'0X2000'),self.one+b'\t', self.one+b'\r',self.one.replace(b'Point',b'Point\n'),self.one.replace(b'Alpha',b'')]:
            with self.subTest(row=row),self.assertRaises(ValueError):
                self.selected(row)
        with self.assertRaises(ValueError): self.selected(self.one,self.one)
        with self.assertRaises(ValueError): self.selected(self.two,self.one)
        with self.assertRaises(ValueError): a.select(self.catalog,b'bad\n'+self.one+b'\n')
        with self.assertRaises(ValueError): a.select(self.catalog,a.LH+self.one)
        with self.assertRaises(ValueError): a.group_targets([(10,'type'),(10,'tp_new')])

class Topology(unittest.TestCase):
    def setUp(self):
        self.entries={0x10010:False,0x10018:True}
        self.owners=a.indexed([(0x10010,0x10014,0x10010),(0x10016,0x10017,0x10010),(0x10018,0x10019,0x10018)])
        self.keys=list(range(0x1000f,0x1001d))
        # Metadata describing synthetic spans only. No interpretation or translation.
        self.sites=b'va\tsize\tops\towner\tother\n0x10010\t3\t-\t0x10010\t-\n0x10013\t1\t-\t0x10010\t-\n0x10016\t1\t-\t0x10010\t-\n0x10018\t1\t-\t0x10018\t-\n0x10019\t2\t-\t\t-\n'
        self.hits=a.site_matches(self.sites,self.keys,5)
        self.gaps=a.indexed([(0x10014,0x10016,True),(0x10017,0x10018,True)])

    def test_split_ranges_half_open_bounds_ownerless_and_offcuts(self):
        expect = [('outside',None,False),('entry',0x10010,True),('interior',0x10010,False),('interior',0x10010,False),('interior',0x10010,True),('gap',None,False),('gap',None,False),('interior',0x10010,True),('gap',None,False),('thunk',0x10018,True),('unowned',None,True),('unowned',None,False),('outside',None,False),('data',None,False)]
        actual = [a.classify(k,k==0x1001c,(0x10010,0x1001b),self.hits.get(k),a.lookup(self.owners,k),a.lookup(self.gaps,k),self.entries) for k in self.keys]
        self.assertEqual(actual,expect)

    def test_disagreements_fail_instead_of_rounding(self):
        bounds=(0x10010,0x1001b)
        for params in [(0x10011,False,(0x10010,0x10010),None,False,{}), (0x10011,False,(0x10010,0x10010),0x10010,False,{0x10011:False}), (0x10010,True,(0x10010,0x10010),0x10010,False,self.entries), (0x10014,False,None,None,False,{}), (0x10014,False,None,0x10010,True,{}), (0x10019,False,(0x10019,None),None,True,{})]:
            k,isdata,*tail=params
            with self.subTest(params=params), self.assertRaises(ValueError): a.classify(k,isdata,bounds,*tail)
        for bad in [self.sites.replace(b'0x10010\t3',b'0x10010\t4'),self.sites.replace(b'0x10013\t1',b'0x10013\t0')]:
            with self.assertRaises(ValueError): a.site_matches(bad,self.keys,5)
        with self.assertRaises(ValueError): a.site_matches(self.sites,self.keys,4)
        with self.assertRaises(ValueError): a.indexed([(10,14,1),(13,16,2)])

class Anchors(unittest.TestCase):
    def setUp(self):
        self.raw = b'// A (entry 0x10010)\nTransfer fn_00010010(\nswitch(pc) {\n// case 0x10010: (not a label)\ncase 0x10010:\ncase 0x10013:\n// A (entry 0x10010)\nTransfer part_00010016(\nswitch(pc) {\ncase 0x10016:\nTransfer orphan_00010019(\nswitch(pc) {\ncase 0x10019:\n'
        self.targets={0x10010:(0x10010,b'fn_00010010'),0x10013:(0x10010,b'fn_00010010'),0x10016:(0x10010,b'part_00010016'),0x10019:(None,b'orphan_00010019')}

    def test_dispatch_not_nearest_owner(self):
        blocks=b'static constinit const Block blocks[] = {\n{0x10010,0x10014,0x10010,&fn_00010010},\n{0x10016,0x10017,0x10010,&part_00010016},\n{0x10019,0x1001b,0x0,&orphan_00010019},\n};\n'
        entries={0x10010:False}
        index=a.dispatch_blocks(blocks,entries)
        self.assertEqual({va:a.lookup(index,va) for va in self.targets},self.targets)
        self.assertIsNone(a.lookup(index,0x10018))
        for wrong in [blocks.replace(b'part_00010016',b'fn_00010016'),blocks.replace(b'orphan_00010019',b'part_00010019'),blocks.replace(b'0x10014',b'0x10018'),blocks.replace(b'0x10017,0x10010',b'0x10017,0x10011')]:
            with self.subTest(wrong=wrong),self.assertRaises(ValueError): a.dispatch_blocks(wrong,entries)
        with self.assertRaises(ValueError): a.source_cases(self.raw.replace(b'part_00010016',b'part_00010014'),self.targets,0x10000)

    def test_only_case_lines_not_function_comment_or_nearest(self):
        self.assertEqual(a.source_cases(self.raw,self.targets,0x10000),{0x10010:5,0x10013:6,0x10016:10,0x10019:13})
        for data in [self.raw.replace(b'\ncase 0x10010:',b'\n// 0x10010:'),self.raw.replace(b'case 0x10013:',b'case 0x10013: extra'),self.raw+b'case 0x10019:\n',self.raw.replace(b'part_00010016',b'orphan_00010016'),self.raw.replace(b'fn_00010010',b'fn_00010013')]:
            with self.subTest(data=data),self.assertRaises(ValueError): a.source_cases(data,self.targets,0x10000)
        with self.assertRaises(ValueError): a.source_cases(self.raw,self.targets,0x20000)
        with self.assertRaises(ValueError): a.source_cases(self.raw.replace(b'switch(pc)',b'switch(unrelated)'),self.targets,0x10000)
        with self.assertRaises(ValueError): a.source_cases(self.raw.replace(b'case 0x10013:',b'default: stop\ncase 0x10013:'),self.targets,0x10000)

    def test_stale_integrity_rejected(self):
        with TemporaryDirectory(dir=Path(__file__).parent) as temp:
            path=Path(temp)/'fixture.dat'
            path.write_bytes(b'invented')
            digest=hashlib.sha256(b'invented').hexdigest()
            self.assertEqual(a.checked(path,digest),b'invented')
            path.write_bytes(b'invented!')
            with self.assertRaises(ValueError): a.checked(path,digest)
        with self.assertRaises(ValueError): a.run(Path('.'),Path('not-a-generated-baseline'),'0'*64,None)

if __name__=='__main__': unittest.main()
