"""Pure static negative controls. All image bytes, addresses and IR nodes below are invented."""
import importlib.util
from pathlib import Path
import struct
import unittest

spec = importlib.util.spec_from_file_location('origins', Path(__file__).with_name('prove_origins.py'))
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
W = lambda x: struct.pack('<I', x)


def root(arg, slot, dest=0x1400, owner=0x3200):
    prefix = (b'\x68'+W(arg) if arg is not None else b'') + b'\xb9'+W(0x8200)
    prefix += b'\xff\x15'+W(slot)+b'\x68'+W(0x2500)
    return prefix+b'\xe8'+struct.pack('<i', dest-owner-len(prefix)-5)+b'\x59\xc3'


def mini_pe(rdata=b'x\0yy\0', data=bytes(32), data_rights=0xc0000040):
    # Structural metadata and file bytes; no loader, mappings, or process effects.
    b = bytearray(0x340); b[:2] = b'MZ'; struct.pack_into('<I', b, 60, 0x50)
    b[0x50:0x54] = b'PE\0\0'; struct.pack_into('<HH', b, 0x54, 0x14c, 2)
    struct.pack_into('<H',b,0x64,0xe0); op = 0x68; struct.pack_into('<H',b,op,0x10b)
    struct.pack_into('<I',b,op+28,0x10000); struct.pack_into('<I',b,op+92,16)
    for i, (name,rva,vs,fp,raw,flags) in enumerate([
        (b'.rdata',0x800, len(rdata),0x200,rdata,0x40000040),
        (b'.data',0xa00, 96,0x280,data,data_rights)]):
        j = op+0xe0+i*40; struct.pack_into('<8sIIII',b,j,name,vs,rva,len(raw),fp)
        struct.pack_into('<I',b,j+36,flags); b[fp:fp+len(raw)] = raw
    return m.PE(bytes(b))


class TestEvidence(unittest.TestCase):
    def setUp(self):
        self.pat = m.root_pattern(0x1410,0x1414)

    def test_input_absence_is_not_empty_literal(self):
        x = m.root_fields(0x3200,self.pat.fullmatch(root(0x10801,0x1410)),0x1410,0x1414,0x1400)
        y = m.root_fields(0x3200,self.pat.fullmatch(root(None,0x1414)),0x1410,0x1414,0x1400)
        self.assertEqual(x,(0x320a,0x3200,0x1410,0x8200,0x10801,0x2500,0x3215))
        self.assertEqual(y,(0x3205,0x3200,0x1414,0x8200,None,0x2500,0x3210))
        self.assertEqual(m.source_length(mini_pe(), x[4]),0)
        data = m.tsv('source length',[(x[4],0),(y[4],0)])
        self.assertEqual(data,b'source\tlength\n0x10801\t0x0\n\t0x0\n')

    def test_wrong_overload_and_wrong_registration(self):
        for arg,slot,dest in [(0x10800,0x1414,0x1400),(None,0x1410,0x1400),(None,0x1414,0x13ff)]:
            with self.subTest(arg=arg,slot=slot,dest=dest), self.assertRaises(ValueError):
                m.root_fields(0x3200,self.pat.fullmatch(root(arg,slot,dest)),0x1410,0x1414,0x1400)

    def test_similar_sequences_are_not_pairs(self):
        x = root(0x10800,0x1410)
        for bad in [x.replace(b'\xff\x15',b'\xff\x25'),x[:-2]+b'\x58\xc3',x[:-1]+b'\xc2\x04\0',x[:-1],x.replace(W(0x1410),W(0x1418))]:
            self.assertIsNone(self.pat.fullmatch(bad))
        closure = b'\xb9'+W(0x8200)+b'\xff\x25'+W(0x1458)
        self.assertIsNone(m.pair_exit(closure,0x8200,0x1458))
        for raw,addr,slot in [(closure,0x8204,0x1458),(closure,0x8200,0x145c),(closure[:-6]+b'\xff\x15'+closure[-4:],0x8200,0x1458)]:
            with self.assertRaises(ValueError): m.pair_exit(raw,addr,slot)

    def test_source_must_terminate_in_read_only_extent(self):
        p = mini_pe(b'AB\0C')
        self.assertEqual(m.source_length(p,0x10800),2)
        for src in (0x10803,0x10804,0x10a00):
            with self.assertRaises(ValueError): m.source_length(p,src)

    def test_raw_zero_versus_unbacked_vs_mixed(self):
        p = mini_pe()
        self.assertEqual(m.data_object(p,0x10a00),'file-backed-zero')
        self.assertEqual(m.data_object(p,0x10a04),'file-backed-zero')
        self.assertEqual(m.data_object(p,0x10a20),'virtual-zero-tail')
        self.assertEqual(m.data_object(mini_pe(data=b'x'+bytes(31)),0x10a00),'file-backed-nonzero')
        for start in (0x10a03,0x10a08,0x10a48,0x10800):
            with self.assertRaises(ValueError): m.data_object(p,start)
        with self.assertRaises(ValueError): m.data_object(mini_pe(data_rights=0x40000040),0x10a00)
        with self.assertRaises(ValueError): p.bytes(0x10a20,1)

    def test_ranges_cannot_overlap_or_wrap(self):
        self.assertIsNone(m.disjoint([(0x7220,32),(0x7200,32)]))
        for spans in [[(0x7220,32),(0x723f,32)],[(0xfffffffe,3)],[(0x7200,0)],[(0x7200,32),(0x7200,32)]]:
            with self.assertRaises(ValueError): m.disjoint(spans)

    def test_direct_field_reads_and_writes_remain_distinct(self):
        bases = [0x2200,0x221c]; addr = 0x2218
        ops = [['COPY',['ram',addr,4],[['ram',addr,4]]],['COPY',['register',4,4],[['const',0x2200,4]]],['CALL',None,[['ram',0x2200,4]]]]
        self.assertEqual(m.memory_operands([0,7,'invented',ops],bases),{(0x2200,addr,4,'read'),(0x2200,addr,4,'write')})
        row = [0,1,'invented',[['COPY',['ram',0x221a,4],[['ram',0x21ff,2]]]]]
        self.assertEqual(m.memory_operands(row,bases),{(0x2200,0x21ff,2,'read'),(0x2200,0x221a,4,'write'),(0x221c,0x221a,4,'write')})
        self.assertEqual(m.memory_operands([0,1,'invented',[['COPY',None,[['ram',0x21fc,4],['ram',0x2238,1]]]]],bases),set())

    def test_unaligned_and_overlapping_word_matches(self):
        p = mini_pe(rdata=b'X'+bytes.fromhex('0112023403')+b'!')
        a,b = 0x34021201,0x03340212
        self.assertEqual(list(m.refs_in(p,{a,b})),[(0x10801,a,'.rdata'),(0x10802,b,'.rdata')])

    def test_const_address_is_not_a_load_or_store_of_the_object(self):
        c = ['const',0x2350,4]; tmp = ['unique',111,4]; sp = ['register',16,4]
        good = [['COPY',tmp,[c]],['INT_SUB',sp,[sp,['const',4,4]]],['STORE',None,[['space','ram',0],sp,tmp]]]
        self.assertTrue(m.typed_immediate('push-address',good,0x2350))
        self.assertFalse(m.typed_immediate('push-address',good,0x2354))
        bad = good[:-1]+[['STORE',None,[['space','ram',0],tmp,sp]]]
        self.assertFalse(m.typed_immediate('push-address',bad,0x2350))
        self.assertEqual(m.memory_operands([0,5,'invented',good],[0x2350]),set())
        self.assertFalse(m.typed_immediate('this-address',[['COPY',['register',4,4],[['ram',0x2350,4]]]],0x2350))
        self.assertFalse(m.typed_immediate('result-address',[['COPY',['register',4,4],[c]]],0x2350))

    def test_partial_register_interference_counts(self):
        self.assertTrue(m.touches_ecx([['COPY',['register',5,1],[['const',1,1]]]]))
        self.assertTrue(m.touches_ecx([['STORE',None,[['space','ram',0],['register',4,4],['register',0,4]]]]))
        self.assertFalse(m.touches_ecx([['COPY',['register',8,4],[['register',0,4]]]]))


if __name__ == '__main__': unittest.main()
