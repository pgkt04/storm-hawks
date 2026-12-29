"""Invented, never executable, byte and policy records for check_mutex_link."""
import importlib.util
from pathlib import Path
import struct
import unittest


path = Path(__file__).resolve().parents[1]/'tools/lift/check_mutex_link.py'
spec = importlib.util.spec_from_file_location('static_mutex_link',path)
v = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v)


def rel(source_after, target):
    return struct.pack('<i',target-source_after)


class ByteFixture:
    """Two invented file-backed sections; consumed only by PE.data/struct/re."""
    start, table = 0x1100,0x3200
    leaf, push, helper = 0x1600,0x1610,0x1620
    ordinal = 77

    def __init__(self, direct=False):
        self.buf = bytearray(0x2400)
        b = self.buf
        b[:2] = b'MZ'
        struct.pack_into('<I',b,60,0x80)
        struct.pack_into('<4sHH12xH',b,0x80,b'PE\0\0',0x8664,2,240)
        opt = 0x98
        struct.pack_into('<H',b,opt,0x20b)
        struct.pack_into('<Q',b,opt+24,0x123450000)
        struct.pack_into('<I',b,opt+108,16)
        for i,(name,va,off,flags) in enumerate(((b'.text',0x1000,0x400,0x60000020),(b'.rdata',0x3000,0x1400,0x40000040))):
            struct.pack_into('<8sIIII12xI',b,opt+240+40*i,name,0x1000,va,0x1000,off,flags)
        owner = 0x343410
        self.r = r = v.Permit(owner+6,owner,owner+12,v.SLOT,owner+(12 if direct else 17),0xc08,owner+28,0x222230,0x222236)
        self.symbols = {v.CALL:self.leaf,v.SAVE:self.helper,v.PUSH:self.push}
        prefix = (b'\x48\x83\xec\x58\x48\x89\x4c\x24\x48\x89\x54\x24\x44\x8b\x44\x24\x44\x05'+v.dword(-owner%2**32)+
                  b'\x89\xc1\x48\x89\x4c\x24\x28\x83\xe8\x24\x0f\x87')
        default = self.start+0x1c0
        prefix += rel(self.start+len(prefix)+4, default)+b'\x48\x8b\x4c\x24\x28\x48\x8d\x05'
        prefix += rel(self.start+len(prefix)+4,self.table)+b'\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0'
        self.put(self.start,prefix)
        self.case = self.start+0x70
        prefix = b'\x48\x8b\x4c\x24\x48\xba'
        self.call = self.case+16
        self.put(self.case,prefix+v.dword(r.pc)+b'\x41\xb8'+v.dword(self.ordinal)+b'\xe8'+rel(self.call+5,self.leaf))
        self.resume = self.call+5
        self.save = self.resume
        if not direct:
            p = prefix+v.dword(r.resume)+b'\x41\xb8'+v.dword(r.exit)+b'\x41\xb9'+v.dword(4)
            self.save += len(p)+5
            self.put(self.resume,p+b'\xe8'+rel(self.save,self.push))
        p = prefix+v.dword(r.save)+b'\x41\xb8'+v.dword(r.cell)
        self.put(self.save,p+b'\xe8'+rel(self.save+len(p)+5,self.helper))
        cases = {r.pc:self.case,r.resume:self.resume,r.save:self.save}
        self.put(self.table,b''.join(rel(self.table,cases.get(owner+i,default)) for i in range(37)))

    def put(self,va,data):
        off = va-0x1000+0x400 if va<0x3000 else va-0x3000+0x1400
        self.buf[off:off+len(data)] = data

    def check(self):
        pe = v.PE(bytes(self.buf),True)
        physical = v.physical_calls(pe.data(self.start,0x200,b'.text'),self.start,self.leaf,
            {self.r.pc:(self.ordinal,self.start)},{self.start:self.start+0x200})
        return v.selected_case(pe,self.r,self.start,self.start+0x200,self.symbols,self.ordinal,physical)


class LinkTests(unittest.TestCase):
    def test_actual_switch_case_and_save(self):
        for direct in (False,True):
            with self.subTest(direct=direct):
                x = ByteFixture(direct)
                self.assertEqual(x.check(),{'case_rva':hex(x.case),'resume_rva':hex(x.resume),'save_rva':hex(x.save)})

    def test_permuted_live_case_even_with_correct_local_call(self):
        x = ByteFixture()
        x.put(x.table+(x.r.pc-x.r.owner)*4,rel(x.table,x.resume))
        x.put(x.table+(x.r.resume-x.r.owner)*4,rel(x.table,x.case))
        with self.assertRaisesRegex(ValueError,'active switch case'):
            x.check()

    def test_stale_or_aliased_switch_table(self):
        x = ByteFixture()
        x.put(x.table,rel(x.table,x.case))
        with self.assertRaisesRegex(ValueError,'aliased case'):
            x.check()
        x.put(x.table,rel(x.table,x.start+0x201))
        with self.assertRaisesRegex(ValueError,'target outside owner'):
            x.check()

    def test_extra_wrong_and_missing_calls(self):
        x = ByteFixture()
        x.put(x.call-4,v.dword(x.ordinal-1))
        with self.assertRaisesRegex(ValueError,'wrong linked ordinal'):
            x.check()
        x = ByteFixture()
        copy = x.start+0x100
        x.put(copy,b'\xba'+v.dword(x.r.pc)+b'\x41\xb8'+v.dword(x.ordinal)+b'\xe8'+rel(copy+16,x.leaf))
        with self.assertRaisesRegex(ValueError,'extra physical'):
            x.check()
        x = ByteFixture()
        x.put(x.call+1,rel(x.call+5,x.push))
        with self.assertRaisesRegex(ValueError,'missing physical'):
            x.check()

    def test_prior_calls_cannot_exchange_places_in_same_owner(self):
        start,callee = 0x2000,0x2800
        pairs = ((0x186,7),(0x270,4))
        expected = {pc:(ordinal,start) for pc,ordinal in pairs}
        def bytes_for(order):
            return b''.join(b'\xba'+v.dword(pc)+b'\x41\xb8'+v.dword(ordinal)+b'\xe8'+rel(start+16*(i+1),callee)
                            for i,(pc,ordinal) in enumerate(order))
        self.assertEqual(set(v.physical_calls(bytes_for(pairs),start,callee,expected,{start:start+32})),set(expected))
        with self.assertRaisesRegex(ValueError,'PC order changed'):
            v.physical_calls(bytes_for(reversed(pairs)),start,callee,expected,{start:start+32})

    def test_call_split_across_runtime_function_end(self):
        x = ByteFixture()
        pe = v.PE(bytes(x.buf),True)
        with self.assertRaisesRegex(ValueError,'wrong linked ordinal or caller'):
            v.physical_calls(pe.data(x.start,0x200),x.start,x.leaf,{x.r.pc:(x.ordinal,x.start)}, {x.start:x.call+4})

    def test_wrong_cell_or_intervening_push(self):
        x = ByteFixture()
        x.put(x.save+12,v.dword(x.r.cell+4))
        with self.assertRaisesRegex(ValueError,'wrong live full-store'):
            x.check()
        x = ByteFixture()
        x.put(x.resume+12,v.dword(x.r.exit+4))
        with self.assertRaisesRegex(ValueError,'intervening exit push'):
            x.check()

    def test_map_refs_vs_conflicts(self):
        row = b'00005120 00000000     0                 whole::entry\r\n'
        self.assertEqual(v.symbols(row*3,{b'entry'}),{b'entry':0x5120})
        with self.assertRaisesRegex(ValueError,'conflicting symbol'):
            v.symbols(row+row.replace(b'00005120',b'00005121'),{b'entry'})
        with self.assertRaisesRegex(ValueError,'conflicting symbol dimensions'):
            v.symbols(row+row.replace(b'00000000',b'00000004'),{b'entry'})
        with self.assertRaisesRegex(ValueError,'aliased map'):
            v.symbols(row+row.replace(b'entry',b'exit'),{b'entry',b'exit'})
        with self.assertRaisesRegex(ValueError,'missing exact'):
            v.symbols(row.replace(b'entry',b'entry2'),{b'entry'})

    def test_live_ordinal_routes_to_same_frame_and_retirement(self):
        x = ByteFixture()
        body,end,table = 0x1500,0x1740,0x3510
        reg,client = v.dword(0x210),v.dword(0x218)
        pro = b'\x48\x81\xec'+v.dword(0x230)+b'\x4c\x89\x84\x24'+v.dword(0x220)+b'\x48\x89\x8c\x24'+client+b'\x48\x89\x94\x24'+v.dword(0x224)+b'\x44\x89\x8c\x24'+reg
        sw = b'\x8b\x84\x24'+reg+b'\x83\xc0\xfc\x89\xc1\x48\x89\x4c\x24\x58\x83\xe8\x02\x0f\x87'+v.dword(0x40)+b'\x48\x8b\x4c\x24\x58\x48\x8d\x05'
        sw += rel(body+len(pro+sw)+4,table)+b'\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0'
        x.put(body,pro+sw)
        names = {'move_secure':4,'control_precision':5,'mutex_create':6}
        sy = {v.BODY:body,v.MOVE:0x1800,v.PRECISION:0x1820,v.CALLEE:0x1840}
        cases = (0x15d0,0x15f0,0x1610)
        finish = 0x1690
        for i,(case,callee) in enumerate(zip(cases,(v.MOVE,v.PRECISION,v.CALLEE))):
            x.put(table+4*i,rel(table,case))
            x.put(case,b'\x48\x8b\x8c\x24'+client+b'\x48\x8d\x94\x24'+v.dword(0x1f0)+b'\xe8'+rel(case+21,sy[callee])+b'\xe9'+rel(case+26,finish))
        def invoke():
            return v.frame_dispatch(v.PE(bytes(x.buf),True),sy,{body:end},names,True)
        self.assertEqual(invoke(),hex(finish))
        maximum = body+len(pro)+sw.index(b'\x83\xe8')+2
        x.put(maximum,b'\x03'); x.put(table+12,rel(table,cases[2]))
        with self.assertRaisesRegex(ValueError,'another Service or default'):
            invoke()
        x.put(table+12,rel(table,cases[2]+8))
        with self.assertRaisesRegex(ValueError,'another Service or default'):
            invoke()
        x.put(maximum,b'\x83')
        with self.assertRaisesRegex(ValueError,'sign-extended'):
            invoke()
        x.put(maximum,b'\x02')
        after_default = maximum+7
        x.put(after_default-4,rel(after_default,cases[2]))
        with self.assertRaisesRegex(ValueError,'another Service or default'):
            invoke()
        x.put(after_default-4,v.dword(0x40))
        x.put(cases[2]+17,rel(cases[2]+21,sy[v.MOVE]))
        with self.assertRaisesRegex(ValueError,'wrong active body case'):
            invoke()
        x.put(cases[2]+17,rel(cases[2]+21,sy[v.CALLEE])); x.put(cases[2]+12,v.dword(0x1e0))
        with self.assertRaisesRegex(ValueError,'wrong Frame or retirement'):
            invoke()
        x.put(cases[2]+12,v.dword(0x1f0)); x.put(cases[2]+22,rel(cases[2]+26,finish+5))
        with self.assertRaisesRegex(ValueError,'wrong Frame or retirement'):
            invoke()

    def test_rule_object_extent_not_just_authorized_prefix(self):
        row = b'00009100 00000018     4         CMakeFiles/skyrace-offline.dir/whole/service.cpp.obj:(.rdata$_ZN5whole11mutex_guest5rulesE)\r\n'
        v.rule_extent(row,0x9100,24)
        self.assertEqual(v.rule_extent(row.replace(b'00000018',b'00000004'),0x9100,0),4)
        with self.assertRaisesRegex(ValueError,'rule extent'):
            v.rule_extent(row,0x9100,0)
        with self.assertRaisesRegex(ValueError,'rule extent'):
            v.rule_extent(row,0x9100,12)
        with self.assertRaisesRegex(ValueError,'rule extent'):
            v.rule_extent(row.replace(b'skyrace-offline.dir',b'invented-test.dir'),0x9100,24)

    def test_exact_rule_header_not_dead_or_substituted_table(self):
        r = ByteFixture().r
        text = ('#pragma once\n#include "pcode_runtime.hpp"\nnamespace whole::mutex_guest { using pcode::u32; '
                'struct Rule {u32 pc,save,cell;}; inline constexpr Rule rules[] = { '
                f'{{{r.pc:#x}u,{r.save:#x}u,{r.cell:#x}u}}, }}; }}')
        selected = {r.pc:r}
        v.rule_header(text,selected)
        empty = text[:text.index('Rule rules[]')]+'std::array<Rule, 0> rules{}; }'
        v.rule_header(empty.replace('namespace whole::','#include <array>\nnamespace whole::'),{})
        with self.assertRaisesRegex(ValueError,'empty standard rule table'):
            v.rule_header(text,{})
        for bad in (text.replace(f'{r.save:#x}u',f'{r.resume:#x}u'),text.replace('rules[]','unused[]'),text+'\n#if 0\n',
                    text.replace('= {','= { {0x2u,0x3u,0x4u}, ')):
            with self.assertRaises(ValueError):
                v.rule_header(bad,selected)

    def test_approval_is_canonical_and_ordered(self):
        r = ByteFixture().r
        raw = v.HEADER+r.line()
        self.assertEqual(v.selection(raw),{r.pc:r})
        self.assertEqual(v.selection(v.HEADER),{})
        for bad in (raw+r.line(),raw+b'\n',raw.rstrip(),raw.replace(b'\n',b'\r\n'),raw.replace(b'0xc08',b'0x0c08'),
                    raw.replace(b'0xc08',b'0xc09'),raw.replace(b'mutex_create',b'mutex_close')):
            with self.assertRaises(ValueError):
                v.selection(bad)

    def test_delta_preserves_unrelated_bytes_and_owner_counts(self):
        r = ByteFixture().r
        old = b'one\nheld\nauthorized\nnative save\n'
        new = b'one\nheld\nnew\nnative save\n'
        h = v.exact_hash(old,[(b'authorized\n',b'new\n')],'invented')
        self.assertEqual(h,v.digest(new))
        self.assertNotEqual(h,v.digest(new.replace(b'held',b'go')))
        self.assertNotEqual(h,v.digest(new.replace(b'native save',b'different save')))
        with self.assertRaisesRegex(ValueError,'original row missing'):
            v.exact_hash(old,[(b'authorized\n',b'new\n')]*2,'invented')
        funcs = f'{r.owner:08x}\tname\t5\t1\n00c00000\tother\t5\t4\n'.encode()
        self.assertEqual(v.owner_changes(funcs,{r.pc:r}),(v.digest(funcs.replace(b'\t1\n',b'\t0\n')),1))


if __name__ == '__main__':
    unittest.main()
