"""Invented *documents* only. The bytes are labels, never instructions to execute.
No real image, listing, generated code, or guest state is used in any test.
"""
import copy
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0,str(Path(__file__).resolve().parent))
import file_witness as w


class TypedCollar(unittest.TestCase):
    anchor = 1000
    # Bytes are intentionally unrelated to x86: the generic comparator must not
    # decode these records or infer missing effects from a mnemonic or the bytes.
    raw = b'\x91\xd3\x7a\x02\xcc\x61\x84\xf0'
    spec = [('91d37a','LEA',w.lea(w.C,36)),
            ('02','PUSH',w.push(w.C)), ('cc61','PUSH',w.push(w.c(0),543488)),
            ('84f0','CALL',w.call(w.addr(0x2414),1008))]

    def setUp(self):
        self.mem = bytearray(self.raw)
        # Independently authored small record corpus. Changing the template's
        # address space, role, width, index or order does not change this fixture.
        sp = ['register',16,4]
        self.rows = {
           1000:[1000,3,'LEA', [['INT_ADD',['unique',30208,4],[['const',36,4],sp]],
                                ['COPY',['register',4,4],[['unique',30208,4]]]]],
           1003:[1003,1,'PUSH',[['COPY',['unique',267520,4],[['register',4,4]]],
                                ['INT_SUB',sp,[sp,['const',4,4]]],
                                ['STORE',None,[['space','ram',0],sp,['unique',267520,4]]]]],
           1004:[1004,2,'PUSH',[['COPY',['unique',543488,4],[['const',0,4]]],
                                ['INT_SUB',sp,[sp,['const',4,4]]],
                                ['STORE',None,[['space','ram',0],sp,['unique',543488,4]]]]],
           1006:[1006,2,'CALL',[['COPY',['unique',388864,4],[['ram',0x2414,4]]],
                                ['INT_SUB',sp,[sp,['const',4,4]]],
                                ['STORE',None,[['space','ram',0],sp,['const',1008,4]]],
                                ['CALLIND',None,[['unique',388864,4]]]]]}

    def check(self, rows=None):
        return w.collar(self.rows if rows is None else rows,
                        lambda va,n: self.mem[va-self.anchor:va-self.anchor+n], self.anchor,self.spec)

    def test_independent_argument_collar(self):
        self.assertEqual(self.check(),4)

    def test_every_raw_bit_bound_independently(self):
        for index in range(len(self.mem)):
            for bit in range(8):
                with self.subTest(index=index,bit=bit):
                    self.mem[index] ^= 1 << bit
                    with self.assertRaises(w.Refused): self.check()
                    self.mem[index] ^= 1 << bit

    def test_changed_argument_type_or_binding(self):
        edits = [
            (1000,[3,0,2,0,1],40),                       # wrong output displacement
            (1000,[3,0,2,1,1],20),                       # frame pointer substituted for stack
            (1000,[3,1,1,2],2),                          # partial output address
            (1003,[3,0,2,0,1],8),                        # push sibling register
            (1003,[3,2,2,0,1],'register'),               # lost RAM identity
            (1003,[3,2,2,2,1],543488),                   # use another unique temp
            (1003,[3,2,1],['register',0,4]),             # add result to void op
            (1004,[3,0,2,0,1],7),                        # wrong info level
            (1004,[3,0,2,0,1],False),                    # booleans must not compare equal to integers
            (1004,[3,1,2,1,1],8),                        # wrong stack slot width
            (1006,[3,0,2,0,0],'const'),                  # immediate, not IAT load
            (1006,[3,0,2,0,1],0x2418),                   # neighboring IAT
            (1006,[3,1,0],'INT_ADD'),                    # incorrect implicit call frame
            (1006,[3,2,2,2,1],1007),                     # wrong resume
            (1006,[3,3,0],'CALL'),                       # direct instead of indirect
            (1006,[3,3,2,0,2],2),                        # partial target
            (1006,[0],1106),(1006,[1],3),(1006,[2],'JMP')]
        for va,path,value in edits:
            with self.subTest(va=va,path=path,value=value):
                rows = copy.deepcopy(self.rows)
                slot = rows[va]
                for idx in path[:-1]: slot = slot[idx]
                slot[path[-1]] = value
                with self.assertRaises(w.Refused): self.check(rows)

    def test_extra_read_even_after_valid_ops(self):
        self.rows[1003][3].append(['LOAD',['unique',42,4],[['space','ram',0],['register',8,4]]])
        with self.assertRaises(w.Refused): self.check()

    def test_overlapping_ir_record(self):
        self.rows[1001] = [1001,1,'NOP',[]]
        with self.assertRaises(w.Refused): self.check()

    def test_missing_push_or_swapped_pushes(self):
        rows=copy.deepcopy(self.rows)
        del rows[1003]
        with self.assertRaises(w.Refused): self.check(rows)
        self.rows[1003][3],self.rows[1004][3] = self.rows[1004][3],self.rows[1003][3]
        with self.assertRaises(w.Refused): self.check()


class ControlFacts(unittest.TestCase):
    def test_condition_width_source_target(self):
        spec = ('8a','JZ',w.jz(1400))
        record = [1200,1,'JZ',[['CBRANCH',None,[['ram',1400,4],['register',518,1]]]]]
        w.match(record,b'\x8a',spec,1200)
        for field,index,bad in [(0,0,'const'),(0,1,1399),(0,2,2),(1,1,519),(1,2,4)]:
            variant=copy.deepcopy(record)
            variant[3][0][2][field][index] = bad
            with self.assertRaises(w.Refused): w.match(variant,b'\x8a',spec,1200)

    def test_conditional_field_load_changed_or_hidden(self):
        s = ('cafe','MOV',w.load(w.D,w.SP,44))
        row = [2000,2,'MOV',[['INT_ADD',['unique',30208,4],[['const',44,4],['register',16,4]]],
                               ['LOAD',['unique',94720,4],[['space','ram',0],['unique',30208,4]]],
                               ['COPY',['register',8,4],[['unique',94720,4]]]]]
        w.match(row,b'\xca\xfe',s,2000)
        for path,bad in [([0,2,0,1],48),([0,2,1,1],12),([1,0],'COPY'),([1,1,2],8),
                         ([1,2,0,0],'ram'),([1,2,1,1],32512),([2,1,1],4)]:
            with self.subTest(path=path):
                variant=copy.deepcopy(row)
                part=variant[3]
                for i in path[:-1]: part=part[i]
                part[path[-1]]=bad
                with self.assertRaises(w.Refused): w.match(variant,b'\xca\xfe',s,2000)

    def test_metadata_accounting_requires_every_conditional_field(self):
        # Invented three-field schema: not a client stack or a guest execution.
        schema = {32:(0,'flags'),36:(4,'first'),40:(8,'second')}
        def receipt(items):
            rows={va:[va,1,'MOV',w.load(w.D,w.SP,disp)] for va,disp in items}
            return w.stack_read_receipt(rows,100,200,300,32,44,schema)
        baseline=[(100,32),(150,52),(210,40),(230,36)]
        self.assertEqual(receipt(baseline),{'64':'+00 flags','d2':'+08 second','e6':'+04 first'})
        for variant in (baseline[:-1],                              # missing field
                        baseline+[(240,36)],                         # second read/incorrect consumer
                        [(100,32),(150,40),(230,36)],                # metadata before conditional block
                        [(210,32),(220,36),(230,40)],                # attribute no longer unconditional
                        baseline+[(225,30)],baseline+[(225,42)]):    # edge-straddling dword
            with self.subTest(variant=variant),self.assertRaises(w.Refused): receipt(variant)

    def test_partial_nonvolatile_definitions_count(self):
        records={i:[i,1,'record', [['COPY',dest,[['const',0,4]]]]] for i,dest in [
            (1,['register',18,4]),(2,['register',20,1]),(3,['register',23,2]),
            (4,['register',24,1]),(5,['unique',20,4]),(6,['register',16,4])]}
        self.assertEqual(w.writes_to(records,1,6,20,4),[1,2,3])

    def test_import_and_virtual_stop_are_not_grants(self):
        stops={8:'not-near-direct-call',16:'import:X.dll!Query'}
        ledger={pc:('stop','',reason) for pc,reason in stops.items()}
        w.require_stops(ledger,stops)
        for pc in stops:
            for bad in [None, ('call','0xaa',stops[pc]),('service','',stops[pc]),
                        ('stop','0xaa',stops[pc]),('stop','','other')]:
                variant=ledger.copy()
                if bad is None: del variant[pc]
                else: variant[pc]=bad
                with self.assertRaises(w.Refused): w.require_stops(variant,stops)


class ImportIdentity(unittest.TestCase):
    # Invented section bytes with two imports belonging to one descriptor and
    # a tempting third name behind its null terminator; no executable code.
    def setUp(self):
        self.p = object.__new__(w.PE)
        self.p.base = 0x10000
        self.p.sections = [(0x11000,0x300,0,b'.rdata')]
        self.p.imports=(0x1000,40)
        b=bytearray(0x300)
        struct.pack_into('<5I',b,0,0x1040,0,0,0x1080,0x1060)
        struct.pack_into('<4I',b,0x40,0x10a0,0x10b0,0,0x10c0)
        b[0x80:0x86]=b'X.dll\0'
        for i,text in ((0xa2,b'First\0'),(0xb2,b'Second\0'),(0xc2,b'Hidden\0')):
            b[i:i+len(text)] = text
        self.p.data=b

    def test_iat_slot_binds_name_module_and_terminator(self):
        self.assertTrue(self.p.has_import(0x11060,b'X.dll',b'First'))
        for slot,dll,name in [(0x11064,b'X.dll',b'First'),(0x11061,b'X.dll',b'First'),
                              (0x11060,b'Y.dll',b'First'),(0x11060,b'X.dll',b'Fir'),
                              (0x1106c,b'X.dll',b'Hidden'),(0x1105c,b'X.dll',b'First')]:
            with self.subTest(slot=slot,dll=dll,name=name): self.assertFalse(self.p.has_import(slot,dll,name))
        struct.pack_into('<I',self.p.data,0x40,0x80000022)
        self.assertFalse(self.p.has_import(0x11060,b'X.dll',b'First'))

    def test_section_must_contain_whole_operand(self):
        for va,section in [(0x10fff,b'.rdata'),(0x112ff,b'.rdata'),(0x11001,b'.text')]:
            with self.assertRaises(w.Refused): self.p.view(va,4,section)


if __name__ == '__main__': unittest.main()
