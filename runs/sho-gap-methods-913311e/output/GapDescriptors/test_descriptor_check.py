"""Invented byte arrays and field records only; no guest instructions or semantics."""
from hashlib import sha256
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0,str(Path(__file__).resolve().parent))
import descriptor_check as d
import history_check as hist


class Controls(unittest.TestCase):
    def setUp(self):
        # Real PE layout rules with invented, deliberately discontiguous raw/RVA mappings.
        raw=bytearray(1024); raw[:2]=b'MZ'; struct.pack_into('<I',raw,60,64)
        raw[64:68]=b'PE\0\0'; struct.pack_into('<HH',raw,68,0x14c,3)
        struct.pack_into('<H',raw,84,128); struct.pack_into('<H',raw,88,0x10b)
        struct.pack_into('<I',raw,116,0x1000)
        for i,(name,virt,rva,rs,fo) in enumerate(((b'.text',32,0x200,40,400), (b'.data',256,0x400,264,448), (b'.rsrc',96,0x700,72,800))):
            struct.pack_into('<8s4I',raw,216+40*i,name,virt,rva,rs,fo)
        self.im=d.Image(raw);self.ty=0x1400; self.table=0x14c0;self.desc=0x14dc;self.target=0x120a;self.nm=0x14f0
        self.put(self.ty+4,0xa15380);self.put(self.ty+12,self.nm);self.put(self.ty+16,24);self.put(self.ty+20,0);self.put(self.ty+84,123)
        self.set_string(self.nm,'Toy');self.put(self.ty+0x38,self.table);self.put(self.table+4,self.target)
        self.put(self.ty+0x2c,self.target);self.put(self.desc,self.nm+5);self.put(self.desc+4,self.target);self.put(self.desc+8,1);self.set_string(self.nm+5,'h_B')
        self.typ={'type':'Toy','type_va':hex(self.ty),'file_offset':hex(448),'name_va':hex(self.nm),'basic_size':'24','item_size':'0','flags':'0x7b','focus':'1','tp_as_mapping':hex(self.table),'tp_repr':hex(self.target)}
        self.prot={'type':'Toy','type_va':hex(self.ty),'table_field':'tp_as_mapping','table_va':hex(self.table),'slot':'mp_subscript','cell_va':hex(self.table+4),'file_offset':hex(448+0xc4),'target_va':hex(self.target),'w0_entry':'0'}
        self.direct={'type':'Toy','type_va':hex(self.ty),'slot':'tp_repr','cell_va':hex(self.ty+0x2c),'offset':'0x2c','cell_file_offset':hex(448+0x2c),'target_va':hex(self.target),'target_file_offset':hex(410),'w0_coverage':'absent'}

    def put(self,a,n): struct.pack_into('<I',self.im.raw,self.im.offset(a,4,d.DATA),n)
    def set_string(self,a,s):
        val=s.encode('ascii')+b'\0';pos=self.im.offset(a,len(val),d.DATA); self.im.raw[pos:pos+len(val)]=val

    def test_record_scope_and_location_are_independent(self):
        d.check_type(self.im,self.typ)
        for key,bad in [('type','toY'),('file_offset',hex(self.ty)),('name_va',hex(self.ty+12)),('flags','0x7a'),('basic_size','23')]:
            with self.subTest(key=key), self.assertRaises(ValueError): d.check_type(self.im,self.typ|{key:bad})
        with self.assertRaises(ValueError): self.im.offset(0x1220,1,d.TEXT)  # raw padding only
        with self.assertRaises(ValueError): self.im.offset(0x1748,1,('.rsrc',))  # virtual tail only

    def test_method_name_cell_and_callback(self):
        self.assertEqual(d.method_def(self.im,self.desc,self.target,1,'h_B'),self.nm+5)
        for desc,entry,flag,name in [(self.desc+4,self.target,1,'h_B'),(self.desc,self.target+1,1,'h_B'),(self.desc,self.target,1,'B'),(self.desc,self.target,3,'h_B'),(self.desc,self.ty,1,'h_B')]:
            with self.subTest(desc=desc,entry=entry,flag=flag,name=name),self.assertRaises(ValueError): d.method_def(self.im,desc,entry,flag,name)
        self.put(self.desc+4,self.target+1)
        with self.assertRaises(ValueError):d.method_def(self.im,self.desc,self.target,1,'h_B')

    def test_source_role_not_guessed_from_shared_address(self):
        label={'scope':'Toy','name':'B','target':hex(self.target),'witness':hex(self.desc),'role':'method'}
        d.member_label(6,('Toy','B',self.target,self.desc,'method'),label)
        for k,bad in [('scope','Alt'),('witness',hex(self.desc+4)),('role','setter'),('name','h_B'),('target',hex(self.desc))]:
            with self.subTest(k=k),self.assertRaises(ValueError):d.member_label(6,('Toy','B',self.target,self.desc,'method'),label|{k:bad})

    def test_direct_and_protocol_distinct_origins(self):
        self.assertEqual(d.match_slot(self.im,'slots',self.direct,self.typ)[2],'absent')
        self.assertEqual(d.match_slot(self.im,'protocols',self.prot,self.typ)[:2],(hex(self.ty+0x38),hex(self.table)))
        for key,bad in [('slot','mp_length'),('slot','sq_item'),('cell_va',hex(self.ty+0x38)),('table_va',hex(self.table+4)),('file_offset',hex(self.table+4)),('type','Else')]:
            with self.subTest(key=key),self.assertRaises(ValueError):d.match_slot(self.im,'protocols',self.prot|{key:bad},self.typ)
        for k,bad in [('offset','0x28'),('cell_va',hex(self.ty+0x30)),('target_file_offset',hex(self.target)),('cell_file_offset',hex(self.ty+0x2c))]:
            with self.subTest(key=k),self.assertRaises(ValueError):d.match_slot(self.im,'slots',self.direct|{k:bad},self.typ)
        self.put(self.ty+0x38,self.table+4)
        with self.assertRaises(ValueError):d.match_slot(self.im,'protocols',self.prot,self.typ)

    def test_contact_geometry_and_unaligned_resource_source(self):
        spans=d.Spans([(80,85,80),(90,95,80),(95,100,95)])
        for val,expected in [(79,None),(80,(80,80)),(84,(80,80)),(85,None),(89,None),(90,(90,80)),(95,(95,95)),(100,None)]:
            self.assertEqual(spans.at(val),expected)
        with self.assertRaises(ValueError): d.Spans([(80,85,80),(84,90,84)])
        # At a nonaligned source, the value names the interior, not an approved entry cell.
        struct.pack_into('<I',self.im.raw,807,92)
        struct.pack_into('<I',self.im.raw,816,85)  # split hole, no contact
        struct.pack_into('<I',self.im.raw,869,92)  # crosses end of initialized bytes; exclude
        self.assertEqual(list(d.contacts(self.im,spans,{'.rsrc'})),[(80,90,92,0x1707,'.rsrc')])

    def test_stored_selector_not_numeric_coincidence(self):
        # Invented serialized fields, only tuple comparison; never an evaluator.
        value=277; field=['const',value,4]
        copy=['COPY',['unique',400,4],[field]]
        row=[20,5,'PUSH',[copy]]
        self.assertEqual(hist.field_match(row,5,'PUSH',value,'const'),0)
        for wrong in ([21,4,'PUSH',[copy]], [20,5,'MOV',[copy]], [20,5,'PUSH',[copy,copy]], [20,5,'PUSH',[['OTHER',copy[1],[field]]]], [20,5,'PUSH',[['COPY',['unique',400,1],[field]]]], [20,5,'PUSH',[['COPY',copy[1],[['ram',value,4]]]]], [20,5,'PUSH',[['COPY',copy[1],[['const',value,1]]]]]):
            with self.subTest(wrong=wrong),self.assertRaises(ValueError):hist.field_match(wrong,5,'PUSH',value,'const')
        with self.assertRaises(ValueError):hist.field_match(row,5,'PUSH',value+1,'const')

    def test_containment_cannot_be_clipped(self):
        body={'ranges':[[80,85],[90,95]],'complete':True,'contained':True}
        self.assertTrue(d.body_ok(body,80,95)); self.assertFalse(d.body_ok(body,80,93))
        for bad in [{'complete':False},{'contained':False},{'complete':1}]: self.assertFalse(d.body_ok(body|bad,80,95))
        for r in [[[81,85]],[[80,85],[84,95]],[[80,85],[85,95]]]:
            with self.subTest(r=r),self.assertRaises(ValueError): d.body_ok(body|{'ranges':r},80,100)

    def test_canonical_arbitrary_subset_and_digests(self):
        elig={80:'00000050-00000054;0000005a-0000005e',100:'00000064-00000068',125:'0000007d-00000080'}
        emit=lambda ts:d.make_tsv('entry ranges',[(hex(t),elig[t])for t in ts])
        for ids in [[],[80],[100],[125],[80,125],[100,125],[80,100,125]]:
            b=emit(ids); d.verify_subset(b,sha256(b).hexdigest(),elig)
        good=emit([80,100]); bads=[emit([100,80]),emit([80,80]),good.replace(b'0x50',b'0x050'), good.replace(b'0x50',b'0x51'),good.replace(b'-00000054;0000005a',b''),good[:-1],good.replace(b'\n',b'\r\n'),good.replace(b'ranges',b'owner'),good+b'\xff\n']
        for b in bads:
            with self.subTest(b=b),self.assertRaises((ValueError,KeyError)): d.verify_subset(b,sha256(b).hexdigest(),elig)
        with self.assertRaises(ValueError):d.verify_subset(good,'0'*64,elig)


if __name__=='__main__':unittest.main(verbosity=2)
