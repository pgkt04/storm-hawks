"""Independent artificial metadata and roster records only. No executable fixtures."""
import io
import struct
import sys
import unittest
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import provenance as p


class StaticRecords(unittest.TestCase):
    def setUp(self):
        # Made-up records in noncontiguous PE32 raw regions; no code bodies.
        self.raw = raw = bytearray(0xb00)
        struct.pack_into('<I', raw, 60, 0x80)
        struct.pack_into('<4sHH12xH2xH', raw, 0x80, b'PE\0\0', 332, 3, 224, 267)
        struct.pack_into('<I', raw, 0x80+52, 0x11000000)
        for i, (tag, rva, offset) in enumerate(((b'.data',0x1000,0x300), (b'.text',0x6000,0x600), (b'.rdata',0x8000,0x900))):
            struct.pack_into('<8sIIII', raw, 0x80+24+224+40*i, tag, 0x180, rva, 0x200, offset)
        self.im = p.Image(raw)
        self.desc, self.name, self.entry = 0x11001008, 0x11008020, 0x11006020
        struct.pack_into('<IIII', raw, 0x308, self.name, self.entry, 1, 0)
        raw[0x920:0x927] = b'py_ink\0'

    def test_name_is_exact_not_a_prefix(self):
        self.assertEqual(p.descriptor(self.im,self.desc,'ink',self.entry,1),self.name)
        for name in ['in', 'inkspot', 'Ink']:
            with self.subTest(name=name), self.assertRaises(ValueError):
                p.descriptor(self.im,self.desc,name,self.entry,1)
        self.raw[0x926] = ord('s')
        with self.assertRaises(ValueError):
            p.descriptor(self.im,self.desc,'ink',self.entry,1)

    def test_descriptor_confusion(self):
        for field, wrong in [(0, self.name+1), (4,self.entry+4), (8,2), (12,self.name)]:
            original = self.raw[0x308+field:0x30c+field]
            struct.pack_into('<I', self.raw, 0x308+field, wrong)
            with self.subTest(field=field), self.assertRaises(ValueError):
                p.descriptor(self.im,self.desc,'ink',self.entry,1)
            self.raw[0x308+field:0x30c+field] = original
        with self.assertRaises(ValueError):
            p.descriptor(self.im,self.desc+4,'ink',self.entry,1)

    def test_nonmapped_pointer_rejected(self):
        for where in [0x1100817e, 0x11008180, 0x11006020, 0x11000040]:
            with self.subTest(where=where), self.assertRaises(ValueError):
                self.im.word(where,'.rdata')

    def test_protocol_index_and_link(self):
        va, table, field = 0x11001020, 0x110010c0, 'tp_as_mapping'
        struct.pack_into('<I', self.raw, 0x358, table)
        row = dict(type_va=hex(va),cell_va=hex(table+4),file_offset='0x3c4',table_va=hex(table))
        def slot(name='mp_subscript', selected=field):
            return p.slot_proof(self.im,{field:hex(table)},row,va,selected,name,table+4,self.entry)
        self.assertEqual(slot(), (va+0x38, table, 4))
        with self.assertRaises(ValueError):
            slot('mp_length')
        with self.assertRaises(ValueError):
            slot(selected='tp_as_number')
        struct.pack_into('<I', self.raw, 0x358, table+4)
        with self.assertRaises(ValueError):
            slot()

    def test_direct_cell_identity(self):
        va = 0x11001020
        t = {'tp_hash':hex(self.entry)}
        row = dict(type_va=hex(va),cell_va=hex(va+0x3c),offset='0x3c',cell_file_offset='0x35c',target_file_offset='0x620')
        def check():
            return p.slot_proof(self.im,t,row,va,'','tp_hash',va+0x3c,self.entry)
        self.assertEqual(check(), (None, va, 0x3c))
        for key in ('cell_va','offset','type_va','cell_file_offset','target_file_offset'):
            old = row[key]
            row[key] = hex(p.number(old)+4)
            with self.subTest(key=key), self.assertRaises(ValueError):
                check()
            row[key] = old

    def test_unaligned_aliases_and_split_hole(self):
        # A descriptor interior word and backreferences at every byte phase.
        for off, target in [(0x661,self.desc+5), (0x963,self.entry), (0x970,self.entry+4),
                            (0x976,self.entry+7), (0x981,self.entry+8), (0x990,self.entry+9)]:
            struct.pack_into('<I', self.raw, off, target)
        metadata = {self.desc+i:(self.entry,self.desc) for i in range(16)}
        body = {self.entry+i:self.entry for i in (0,1,2,3,7,8)}
        seeds = {self.entry:{'cells':hex(self.desc+4)}}
        why = defaultdict(set)
        hits = p.contacts(self.im,seeds,metadata,{},body,why)
        self.assertEqual({r['source_file'] for r in hits},{'0x661','0x963','0x976','0x981'})
        self.assertEqual(why[self.entry],{'unresolved_noncode_word','unresolved_metadata_word'})
        self.assertEqual(hits[0]['source_va'],'0x11006061')
        # A claimed extra cell is not a harmless alias if the required word is absent.
        seeds[self.entry]['cells'] += ',0x11001040'
        with self.assertRaises(ValueError):
            p.contacts(self.im,seeds,metadata,{},body,defaultdict(set))

    def test_sibling_descriptor_reuse_does_not_hide_foreign_alias(self):
        struct.pack_into('<I', self.raw, 0x350, self.entry)
        struct.pack_into('<I', self.raw, 0x699, self.desc)
        struct.pack_into('<I', self.raw, 0x6ad, self.desc)
        known = {0x699:(self.desc,'getter_primary')}
        why = defaultdict(set)
        hits = p.contacts(self.im,{self.entry:{'cells':hex(self.desc+4)+',0x11001050'}},
                          {self.desc:(self.entry,self.desc)},known,{self.entry:self.entry},why)
        self.assertEqual([r['status'] for r in hits],['getter_primary','unresolved_metadata_word'])
        self.assertEqual(why[self.entry],{'unresolved_metadata_word'})


class Selection(unittest.TestCase):
    def test_canonical_subsets_and_no_clip(self):
        entries = {0x12: {'ranges':[[0x12,0x15],[0x18,0x1b]]},0x40:{'ranges':[[0x40,0x45]]},
                   0x51:{'ranges':[[0x51,0x52]]},0x71:{'ranges':[[0x71,0x78]]}}
        header = b'entry\tranges\n'
        rows = [b'0x12\t00000012-00000014;00000018-0000001a\n', b'0x51\t00000051-00000051\n', b'0x71\t00000071-00000077\n']
        accepted = p.roster(entries,{0x40:{'incomplete'}})
        self.assertEqual(accepted, header+b''.join(rows))
        for mask in range(8):
            wire = header+b''.join(r for i,r in enumerate(rows) if mask & (1<<i))
            p.check_subset(wire, p.sha(wire), accepted)
        for wire in [b'',header+rows[1]+rows[0],header+rows[0]*2,accepted[:-1],accepted.replace(b'\n', b'\r\n'),
                     header+b'0x40\t00000040-00000044\n',header+rows[0].replace(b'14;00000018-000000',b''),
                     header+rows[0].split(b';')[0]+b'\n',accepted.replace(b'0x12',b'0x012'),accepted+b'\n',header+b'\xff\n']:
            with self.subTest(wire=wire), self.assertRaises(ValueError):
                p.check_subset(wire,p.sha(wire),accepted)
        with self.assertRaises(ValueError):
            p.check_subset(header,p.sha(accepted),accepted)

    def test_prior_stop_is_not_an_edge(self):
        # Inert table records, not instructions or computed operands.
        records = [dict(entry='0x91',role='method',descriptor_literals='0x30')]
        case = b'0x2f\t5\t1\t\tPUSH\tnative\t\t\n'
        stop = b'0x34\t5\t1\t\tCALL\tstop\t0x6f94a0\tcall-unowned-resume\n'
        raw = case + stop
        self.assertEqual(p.check_prior_sites(io.BytesIO(raw),p.sha(raw),records),2)
        for bad in [case,stop,raw.replace(b'stop',b'call'),raw.replace(b'unowned',b'owned'),raw.replace(b'\t\tPUSH',b'\t0x2f\tPUSH'),
                    raw+case.replace(b'0x2f',b'0x91'),raw.replace(b'94a0',b'94b0')]:
            with self.subTest(wire=bad), self.assertRaises(ValueError):
                p.check_prior_sites(io.BytesIO(bad),p.sha(bad),records)


if __name__ == '__main__':
    unittest.main()
