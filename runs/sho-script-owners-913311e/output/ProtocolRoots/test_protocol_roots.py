"""Original byte tables only. No client input, instructions, callbacks, or dispatch."""
import io
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import protocol_roots as p


class Example:
    # These VAs describe only this fabricated container, not the client.
    text, data, strings = 0x101000, 0x103000, 0x105000
    ty, number, seq = data+0x100, data+0x400, data+0x500
    a, b, c, d = text+0x20, text+0x40, text+0x60, text+0x80

    def __init__(self):
        self.raw = bytearray(0x1400)
        self.raw[:2] = b'MZ'
        self.pack(60,'I',0x80)
        self.raw[0x80:0x84] = b'PE\0\0'
        self.pack(0x84,'HH',0x14c,3)
        self.pack(0x94,'H',0xe0)
        self.pack(0x98,'H',0x10b)
        self.pack(0x98+28,'I',0x100000)
        for i,(name,va,virtual,raw,offset,flags) in enumerate([
                (b'.text',self.text,0x400,0x400,0x200,0x60000020),
                (b'.data',self.data,0xe00,0xc00,0x600,0xc0000040),
                (b'.rdata',self.strings,0x200,0x200,0x1200,0x40000040)]):
            s = 0x178 + i*40
            self.raw[s:s+len(name)] = name
            self.pack(s+8,'IIII',virtual,va-0x100000,raw,offset)
            self.pack(s+36,'I',flags)
        self.types = []
        self.add_type(self.data,'type',self.strings)
        self.add_type(self.ty,'Margin',self.strings+16,num=self.number,seq=self.seq)
        # An unrelated ownerless direct type cell and instruction metadata must
        # never generate a new root outside the given protocol rows.
        self.word(self.ty+0x18,self.text+0x100)
        self.types[1]['tp_dealloc'] = hex(self.text+0x100)
        self.rows = []
        self.add_slot(0,'nb_add',self.a)
        self.add_slot(2,'nb_multiply',self.b)
        self.add_slot(3,'nb_divide',self.c)
        self.add_slot(0,'sq_length',self.d,sequence=True)
        self.sites = [(self.a,3,None),(self.b,2,self.b),(self.c,2,self.c),
                      (self.d,2,None),(self.text+0x100,2,None)]
        self.funcs = [self.function(self.b,self.b,self.b+9),self.function(self.c,self.c,self.c+9)]

    def pack(self, offset, fmt, *values):
        struct.pack_into('<'+fmt,self.raw,offset,*values)

    def word(self, va, value):
        self.pack(0x600+va-self.data, 'I', value)

    def add_type(self, va, name, name_va, num=0, seq=0):
        for o,v in [(0,1),(4,self.data),(0xc,name_va),(0x10,12),(0x54,17),(0x30,num),(0x34,seq)]:
            self.word(va+o,v)
        raw = name.encode('ascii')+b'\0'
        off = 0x1200+name_va-self.strings
        self.raw[off:off+len(raw)] = raw
        self.types.append({'type':name,'type_va':hex(va),'file_offset':hex(0x600+va-self.data),
            'name_va':hex(name_va),'basic_size':'12','item_size':'0','flags':'0x11',
            'base_cell_va':hex(va+0x80),'base_va':'','tp_as_number':hex(num) if num else '',
            'tp_as_sequence':hex(seq) if seq else '', 'tp_as_mapping':''})

    def add_slot(self, index, slot, target, sequence=False):
        va,field = (self.seq,'tp_as_sequence') if sequence else (self.number,'tp_as_number')
        cell = va+4*index
        self.word(cell,target)
        self.rows.append({'type':'Margin','type_va':hex(self.ty),'table_field':field,
                          'table_va':hex(va),'slot':slot,'cell_va':hex(cell),
                          'file_offset':hex(0x600+cell-self.data),'target_va':hex(target),
                          'w0_entry':'1' if target==self.d else '0'})

    @staticmethod
    def function(entry, lo, hi):
        return {'entry_va':hex(entry),'inclusive_ranges':f'{lo:x}-{hi:x}'}

    def project(self):
        image = p.PE(self.raw)
        tables = p.read_tables(image,self.types,self.rows)
        header = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
        lines = [f'{v:#x}\t{n}\t0\t{hex(o) if o is not None else ""}\t\t\t\t\n' for v,n,o in self.sites]
        facts,_ = p.join_sites(io.BytesIO((header+''.join(lines)).encode('ascii')),
                              {c.entry for t in tables for c in t.cells})
        p.join_functions(self.funcs,facts)
        return p.project(image,tables,facts)


class StructuralTests(unittest.TestCase):
    def setUp(self):
        self.x = Example()

    def reason(self, entry):
        roots,held,_ = self.x.project()
        self.assertNotIn(entry, [r[0] for r in roots])
        return next(r[-1] for r in held if r[0] == entry)

    def test_only_claimed_cell_with_own_table_siblings_passes(self):
        x = self.x
        roots,held,tables = x.project()
        self.assertEqual(roots,[(x.a,x.number,x.ty,'protocol')])
        self.assertEqual({r[0] for r in held},{x.b,x.c,x.d})
        self.assertEqual(self.reason(x.d),'fewer-than-two-distinct-same-table-known-siblings')
        self.assertEqual({r[2]:r[5] for r in tables},{'tp_as_number':2,'tp_as_sequence':0})

    def test_marked_writable_without_both_kinds_of_neighbor_evidence(self):
        x = self.x
        x.funcs.pop()  # c is marked W20 owner-self, but not an exact current W17 entry
        self.assertEqual(self.reason(x.a),'fewer-than-two-distinct-same-table-known-siblings')
        x.funcs.append(x.function(x.c,x.c,x.c+4))
        x.sites[2] = x.c,2,x.b  # recorded W17 entry but not its own W20 owner
        self.assertEqual(self.reason(x.a),'fewer-than-two-distinct-same-table-known-siblings')

    def test_repeated_neighbor_target_does_not_count_twice(self):
        x = self.x
        x.word(x.number+12,x.b)
        x.rows[2]['target_va'] = hex(x.b)
        self.assertEqual(self.reason(x.a),'fewer-than-two-distinct-same-table-known-siblings')

    def test_contested_known_sibling_or_partial_old_body_cannot_vote(self):
        x = self.x
        x.funcs.append(x.function(x.c-1,x.c-1,x.c+4))
        self.assertEqual(self.reason(x.a),'fewer-than-two-distinct-same-table-known-siblings')
        x.funcs = [x.funcs[0],x.function(x.c,x.c,x.c)]
        self.assertEqual(self.reason(x.a),'fewer-than-two-distinct-same-table-known-siblings')

    def test_current_ownership_or_interior_w17_conflict(self):
        x = self.x
        x.sites[0] = x.a,3,x.b
        self.assertEqual(self.reason(x.a),'existing-W20-owner')
        x.sites[0] = x.a,3,None
        for lo,hi in [(x.a-1,x.a),(x.a+2,x.a+4)]:
            with self.subTest(lo=lo):
                x.funcs.append(x.function(lo,lo,hi))
                self.assertEqual(self.reason(x.a),'W17-entry-or-body-overlap')
                x.funcs.pop()

    def test_unlisted_start_and_overlapping_instruction(self):
        x = self.x
        x.sites[0] = x.a-1,3,None
        self.assertEqual(self.reason(x.a),'no-exact-W20-start')
        x.sites.append((x.a,3,None))
        self.assertEqual(self.reason(x.a),'overlapping-W20-site')
        x.sites[0] = x.a+2,3,None
        self.assertEqual(self.reason(x.a),'overlapping-W20-site')

    def test_duplicate_site_or_evidence_is_not_folded(self):
        x = self.x
        x.sites.append(x.sites[0])
        with self.assertRaisesRegex(p.EvidenceError,'duplicate W20 start'): x.project()
        x.sites.pop()
        x.rows.append(dict(x.rows[0]))
        with self.assertRaisesRegex(p.EvidenceError,'duplicate slot'): x.project()

    def test_typed_name_header_field_and_slot_substitution(self):
        for kind in ['other-type','wrong-meta','wrong-name','wrong-basic-size','slot-name','table-field','literal-target','file-offset']:
            with self.subTest(kind=kind):
                x = Example()
                if kind == 'other-type': x.rows[0]['type_va'] = hex(x.data)
                elif kind == 'wrong-meta': x.word(x.ty+4,x.ty)
                elif kind == 'wrong-name': x.raw[0x1210] = ord('P')
                elif kind == 'wrong-basic-size': x.word(x.ty+0x10,16)
                elif kind == 'slot-name': x.rows[0]['slot'] = 'nb_subtract'
                elif kind == 'table-field': x.word(x.ty+0x30,x.seq)
                elif kind == 'literal-target': x.rows[0]['target_va'] = hex(x.d)
                elif kind == 'file-offset': x.rows[0]['file_offset'] = x.rows[0]['cell_va']
                with self.assertRaises(p.EvidenceError): x.project()

    def test_hidden_slot_or_omitted_nonzero_sibling_is_not_a_complete_table(self):
        x = self.x
        x.word(x.number+4,x.a)
        with self.assertRaisesRegex(p.EvidenceError,'hidden or missing slot'): x.project()
        x.word(x.number+4,0)
        x.rows.pop(2)
        with self.assertRaisesRegex(p.EvidenceError,'hidden or missing slot'): x.project()

    def test_removing_whole_table_cannot_hide_owner_field(self):
        x = self.x
        x.rows = [r for r in x.rows if r['table_field'] != 'tp_as_sequence']
        with self.assertRaisesRegex(p.EvidenceError,'missing or extra table'): x.project()

    def test_full_table_not_just_first_cell_must_be_file_backed(self):
        x = self.x
        tail = x.data+0xbfc
        x.word(x.ty+0x30,tail)
        x.types[1]['tp_as_number'] = hex(tail)
        with self.assertRaisesRegex(p.EvidenceError,'wholly file-backed'): x.project()

    def test_non_executable_target_and_executable_data_rejected(self):
        x = self.x
        x.word(x.number,x.strings)
        x.rows[0]['target_va'] = hex(x.strings)
        with self.assertRaisesRegex(p.EvidenceError,'read/execute code'): x.project()
        x = Example()
        x.pack(0x178+40+36,'I',0xe0000040)
        with self.assertRaisesRegex(p.EvidenceError,'non-executable initialized data'): x.project()

    def test_shared_table_has_one_literal_path_for_each_independently_named_owner(self):
        x = self.x
        alias = x.data+0x200
        x.add_type(alias,'MarginAlias',x.strings+32,num=x.number)
        x.rows += [dict(r,type='MarginAlias',type_va=hex(alias)) for r in x.rows if r['table_va']==hex(x.number)]
        x.rows.reverse()
        out = p.render(*x.project())['anchors.tsv']
        self.assertEqual(out, (f'entry\trole\twitness\towner\n{x.a:#x}\tprotocol\t{x.number:#x}\t{x.ty:#x}\n'
                              f'{x.a:#x}\tprotocol\t{x.number:#x}\t{alias:#x}\n').encode('ascii'))


if __name__ == '__main__':
    unittest.main()
