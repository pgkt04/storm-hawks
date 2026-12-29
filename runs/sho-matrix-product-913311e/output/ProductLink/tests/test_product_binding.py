"""Invented data only. No executable, generator, operation, compiler or real case is run."""
import importlib.util
from pathlib import Path
import struct
import sys
import tempfile
import unittest

p=Path(__file__).resolve().parents[1]/'tools/lift/whole/check_product_binding.py'
spec=importlib.util.spec_from_file_location('product_link_audit',p)
a=importlib.util.module_from_spec(spec);sys.modules[spec.name]=a;spec.loader.exec_module(a)


class ProductBinding(unittest.TestCase):
    def test_native_key_and_resume_are_not_merely_a_local_call_in_the_right_owner(self):
        pc=0x1555; arm=0x77b0
        code=bytes.fromhex('488b4c2448 ba55150000 41b807000000')
        call=arm+len(code); dest=[0x7777,arm,0x7777,0x7777,0x7777,0x7777,call+5]
        a.check_arm(pc,pc-1,dest,0x48,call,code,7)
        for label,idx,val in [('stale key',1,arm+1),('alias at another PC',4,arm),('detached resume',6,call+6)]:
            copy=dest.copy();copy[idx]=val
            with self.subTest(label), self.assertRaises(ValueError): a.check_arm(pc,pc-1,copy,0x48,call,code,7)
        for slot,ordinal,host,raw in [(0x40,7,call,code),(0x48,8,call,code),(0x48,7,call-1,code),(0x48,7,call,code.replace(b'\xba',b'\xb9'))]:
            with self.assertRaises(ValueError):a.check_arm(pc,pc-1,dest,slot,host,raw,ordinal)

    def test_pc_table_selected_by_incoming_key_and_private_client_spill(self):
        # read-only selector bytes; two relative fields describe an out-of-range
        # arm at +0xbe and read-only table at +0x300. No instructions executed.
        start=0x2300; lo=0x1a30
        b=bytes.fromhex('4883ec68 48894c2458 89542454 8b442454 05')+struct.pack('<i',-lo)
        b+=bytes.fromhex('89c1 48894c2430 83e80f 0f87');b+=struct.pack('<i',0xbe-(len(b)+4))
        b+=bytes.fromhex('488b4c2430 488d05');b+=struct.pack('<i',0x300-(len(b)+4))+bytes.fromhex('48630c88 4801c8 ffe0')
        self.assertEqual(a.selector_head(b,start,start+0x100,lo,lo+20),(0x58,start+len(b),start+0x300,64))
        for old,new in [('89542454','89542455'),('48894c2458','48894c2454'),('0f87','0f86'),('83e80f','83e81f'),('488b4c2430','488b4c2438'),('48630c88','48630c80')]:
            with self.subTest(old=old),self.assertRaises(ValueError): a.selector_head(b.replace(bytes.fromhex(old),bytes.fromhex(new)),start,start+0x100,lo,lo+20)
        with self.assertRaises(ValueError):a.selector_head(b,start,start+0x100,lo+1,lo+20)

    def test_source_and_widths_keep_each_pc_bound_to_its_service(self):
        names=['old','normal_product','matrix_product'];s=a.Site(0x2211,0x2200,0x2216,0x780,0x620,'matrix_product',0xa0,0x60,0xa0)
        h=b'#pragma once\n#include "service.hpp"\nnamespace whole::product_detail { struct Rule {u32 pc; Service service; u32 out_delta,left_delta,right_delta;}; inline constexpr Rule rules[]={{0x2211u, Service::matrix_product,0xa0u,0x60u,0xa0u},};}\n'
        self.assertEqual(a.rule_header(h,{s.pc:s},names),struct.pack('<5I',s.pc,2,160,96,160))
        for old,new in [(b'0x60u',b'0xa0u'),(b'matrix_product',b'normal_product'),(b'0x2211u',b'0x2216u'),(b'#pragma once',b'#pragma once\n#if 0'),(b'out_delta,left_delta',b'left_delta,out_delta')]:
            with self.assertRaises(ValueError):a.rule_header(h.replace(old,new),{s.pc:s},names)
        services={0x5a:('old','A'),0x72:('normal_product','B')}; widths={0x5a:6,0x72:5}
        self.assertEqual(a.width_pairs(names,{1,2},services,widths),struct.pack('<6I',0x5a,0,6,0x72,1,5))
        for short,seen in [({2},widths),({0,1,2},widths),({1,2},{0x5a:6}),({1,2},{0x5a:5,0x72:5})]:
            with self.assertRaises(ValueError):a.width_pairs(names,short,services,seen)

    def test_foreign_delta_and_pending_store_in_static_argument_collar(self):
        # Three LEA/PUSH pairs, with a full-register COPY between one definition and use.
        raw={};rows=[];p=0x110
        def append(form,b,ops):
            nonlocal p
            rows.append((p,len(b),form,ops));raw[p]=b;p+=len(b)
        def reg(r):return ['register',4*r,4]
        esp=reg(4);t=['unique',40,4]
        def lea(r,imm):append('LEA',bytes([0x8d,0x44+8*r,0x24,imm]),[['INT_ADD',t,[['const',imm,4],esp]],['COPY',reg(r),[t]]])
        def push(r):append('PUSH',bytes([0x50+r]),[['COPY',t,[reg(r)]],['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['space','ram',0],esp,t]]])
        lea(2,0x54);push(2);lea(1,0x38);push(1);lea(0,0x5c);append('MOV',b'\x8b\xd8',[['COPY',reg(3),[reg(0)]]]);push(3)
        def decode(r):return a.local_provenance(reversed(r),lambda p,n:raw[p])
        pushes,defs=decode(rows)
        self.assertEqual([v for p,v in defs],[0x60,0x40,0x60]);self.assertEqual(pushes,list(reversed([x[0] for x in rows if x[2]=='PUSH'])))
        raw[0x110]=raw[0x110][:-1]+b'\x55'
        with self.assertRaisesRegex(ValueError,'typed LEA'):decode(rows)
        raw[0x110]=raw[0x110][:-1]+b'\x54'
        copy=rows.copy();view=(0x3000,1,'MOV',[['STORE',None,[['space','ram',0],esp,reg(0)]]]);raw[0x3000]=b'\x90';copy.insert(-1,view)
        with self.assertRaisesRegex(ValueError,'argument overwrite'):decode(copy)

    def test_independent_producer_pins_and_immutable_previous_inputs(self):
        # The files are data; the checker must not eval/exec/import a candidate.
        g='tools/lift/whole/generate.py';p='tools/lift/whole/product_calls.py';ap=a.W35+'/approved.tsv';extra='frozen/record'
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);(root/g).parent.mkdir(parents=True);(root/ap).parent.mkdir(parents=True)
            for path,raw in [(g,b'not a generator'),(p,b'not an executable producer'),(ap,b'abstract grant')]: (root/path).write_bytes(raw)
            gh,ph,ah=[a.sha((root/x).read_bytes()) for x in (g,p,ap)]
            base={'inputs':{'compiler':{g:'a'*64,extra:'b'*64},'other':'unchanged'},'space':'opaque'}
            comp={g:gh,p:ph,ap:ah,extra:'b'*64};post={'space':'opaque','inputs':base['inputs']|{'compiler':comp}}
            self.assertEqual(a.provenance(base,post,root,b'abstract grant',gh,ph),post['inputs'])
            for gp,pp,grant,changes in [(None,ph,b'abstract grant',{}),(gh,None,b'abstract grant',{}),(gh,'0'*64,b'abstract grant',{p:'0'*64}),
                                        (gh,ph,b'other',{}),(gh,ph,b'abstract grant',{extra:'0'*64}),(gh,ph,b'abstract grant',{'surprise':'d'*64})]:
                bad=post|{'inputs':post['inputs']|{'compiler':comp|changes}}
                with self.assertRaises(ValueError):a.provenance(base,bad,root,grant,gp,pp)

    def test_no_detached_or_foreign_transfers_to_frozen_wrapper_and_kernels(self):
        # Invented direct rel32 references in a byte buffer; no code is run.
        lo=0x3000; syms={'body':(lo,lo+32),'product_wrapper':(lo+64,lo+96),'product_inner':(lo+120,lo+160),
                         'product_ctor':(lo+168,lo+178),'multiply':(lo+192,lo+204),'transform_normal':(lo+220,lo+228)}
        expected={'product_wrapper':lo+8,'product_ctor':lo+70,'product_inner':lo+80,'multiply':lo+124,'transform_normal':lo+144}
        data=bytearray(256)
        def attach(buf,at,label,op=0xe8):buf[at-lo:at-lo+5]=bytes([op])+struct.pack('<i',syms[label][0]-at-5)
        for label,at in expected.items():attach(data,at,label)
        self.assertEqual(a.consumer_edges(data,lo,syms),expected)
        for pos,label,op in [(lo+70,'multiply',0xe8),(lo+190,'product_ctor',0xe8),(lo+124,'multiply',0xe9),(lo+8,'product_inner',0xe8)]:
            altered=data.copy();attach(altered,pos,label,op)
            with self.assertRaises(ValueError):a.consumer_edges(altered,lo,syms)
        moved=syms|{'transform_normal':(lo+224,lo+228)}
        with self.assertRaises(ValueError):a.consumer_edges(data,lo,moved)

    def test_lld_requires_same_object_layout_no_moved_or_duplicate_table(self):
        obj=b'objects/service.obj';args=b'(whole::Client&, whole::Frame&, whole::Service)'; rule=b'whole::product_detail::Rule'
        span=b'std::__1::span<'+rule+b' const, 18446744073709551615ull>'
        m=b'std::__1::array<unsigned int, 16ull>';v=m.replace(b'16ull',b'3ull')
        items=[(0x8000,40,b'.rdata',b'whole::product_detail::rules'),(0x2000,90,b'.text',b'whole::product_boundary'+args),
               (0x2300,20,b'.text',b'whole::product_detail::apply'+args[:-1]+b', '+span+b')'),
               (0x2400,38,b'.text',span+b'::span[abi:tag]<2ull>('+rule+b' const (&) [2ull])'),
               (0x3000,90,b'.text',b'whole::matrix_wire::multiply('+m+b'&, '+m+b' const&, '+m+b' const&)'),
               (0x3100,64,b'.text',b'whole::matrix_wire::transform_normal('+v+b'&, '+v+b' const&, '+m+b' const&)')]
        def row(item):
            addr,size,sec,lab=item
            return b'%08x %08x 4 %s:(%s$example)\n%08x 00000000 0 %s\n'%(addr,size,obj,sec,addr,lab)
        data=b''.join(map(row,items)); objects={'whole/service.cpp':obj}
        self.assertEqual(a.product_symbols(data,objects,2)['product'],(0x8000,0x8028))
        for altered in [data.replace(b'00000028 4',b'00000014 4',1),data.replace(obj,b'objects/test.obj',1),data.replace(b'.rdata$example',b'.text$example'),
                        data.replace(b'00008000 00000000',b'00008004 00000000'),data+row((0x8100,*items[0][1:])),data.replace(b'<2ull>',b'<3ull>')]:
            with self.assertRaises(ValueError):a.product_symbols(altered,objects,2)


if __name__=='__main__':unittest.main()
