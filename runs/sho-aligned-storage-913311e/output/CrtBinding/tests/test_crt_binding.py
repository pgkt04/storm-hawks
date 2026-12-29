"""Static W30 readback negatives: invented records only, never executed as instructions."""
import importlib.util
from pathlib import Path
import struct
import sys
import unittest

spec = importlib.util.spec_from_file_location('crt_binding_audit', Path(__file__).resolve().parents[1] / 'tools/lift/whole/check_crt_binding.py')
audit = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = audit
spec.loader.exec_module(audit)

H = b'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup\n'
A = b'0x1024\t0x1010\t0x102a\t0x8a45bc\tc_allocate\t0x1022\t0x1c\t\t0x102a\n'
B = b'0x2057\t0x2000\t0x205d\t0x8a4624\taligned_allocate\t0x2052\t0x101\t0x10\t0x205d\n'


def w(x): return struct.pack('<I',x)
def rel(end,target): return struct.pack('<i',target-end)
def call(at,target): return b'\xe8'+rel(at+5,target)


class Sections:
    """Two bounded address ranges with explicit bytes. No execution, memory model or decoding."""
    def __init__(self):
        self.text=bytearray(b'\x90'*0x1000)
        self.data=bytearray(0x800)

    def read(self,sec,at,n):
        data,base=(self.text,0x1000) if sec==b'.text' else (self.data,0x3000)
        if not 0<=at-base<=at-base+n<=len(data): raise audit.Refused('outside invented section')
        return memoryview(data)[at-base:at-base+n]

    def put(self,at,data):
        sec=b'.text' if at<0x3000 else b'.rdata'
        self.read(sec,at,len(data))[:]=data

    def corrupt(self,at):
        raw=self.read(b'.text' if at<0x3000 else b'.rdata',at,1); raw[0]^=1


class Readback(unittest.TestCase):
    def denied(self,callback,*args):
        with self.assertRaises(audit.Refused): callback(*args)

    def test_ledger_family_and_origin(self):
        table=audit.approved(H+A+B)
        self.assertEqual(list(table),[0x1024,0x2057]); self.assertEqual(table[0x2057].triple(),bytes.fromhex('572000000101000010000000'))
        for name,raw in {
            'CRLF':(H+A).replace(b'\n',b'\r\n'), 'missing LF':(H+A)[:-1], 'foreign schema':H.replace(b'push',b'flags')+A,
            'PC alias':H+A+A, 'unsorted':H+B+A, 'uppercase':H+A.replace(b'0x1c',b'0x1C'), 'wide':H+A.replace(b'0x1c',b'0x100000000'),
            'zero':H+A.replace(b'0x1c',b'0x0'), 'padded':H+A.replace(b'0x1c',b'0x01c'), 'wrong cleanup':H+A[:-7]+b'0x1030\n',
            'aligned tag at plain slot':H+A.replace(b'c_allocate',b'aligned_allocate'), 'no alignment':H+B.replace(b'\t0x10\t',b'\t\t'),
            'raw slot as generic grant':H+B.replace(b'0x8a4624',b'0x8a45bc'), 'release':H+A.replace(b'c_allocate',b'release_new'),
            'sign extension':H+A.replace(b'0x1c',b'0xf0'), 'nonadjacent':H+A.replace(b'0x1022',b'0x1021'),
            'wrong FF15 width':H+A.replace(b'0x102a',b'0x1029'), 'invented alignment':H+B.replace(b'\t0x10\t',b'\t0x20\t'),
            'forged clearance of held caller':H+b'0x753dc3\t0x753c30\t0x753dc9\t0x8a45bc\tc_allocate\t0x753dc1\t0x1c\t\t0x753dc9\n',
        }.items():
            with self.subTest(name=name): self.denied(audit.approved,raw)

    def test_scope_preserving_generational_edit(self):
        r=audit.approved(H+A)[0x1024]
        band=b'''\nTransfer fn_00001010([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x1022:
// guest 0x1022 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x1022,0x1cu,0x4u);
case 0x1024:
// guest 0x1024 size=6 ops=4 kind=stop
return stop(0x1024,"CALL","import:MSVCR80.dll!malloc"); // [["COPY",["unique",388864,4],[["ram",9061820,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4138,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x102a:
// guest 0x102a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x102a,0x4u,0x0u,0xffu,0x1u);
case 0x102d:
// guest 0x102d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x102d,0x0u,0xffu,0x1u);
case 0x102f:
// protected following statement
'''
        blocks=[(0x1010,0x1080,0x1010,b'fn_00001010')]
        edit,consumer=audit.band_change(band,r,blocks,[0x1010]); projected=audit.changed(band,[edit]); expected=band.split(b'kind=stop\n',1)[0]+b'kind=service\nlocal_call(m,0x1024,Service::c_allocate);\ncase 0x102a:'+band.split(b'\ncase 0x102a:',1)[1]
        self.assertEqual(projected,expected); self.assertEqual(consumer,('TEST_c2261b5cf518534a',None))
        for old,new in ((b'0x1cu,0x4u',b'0x1du,0x4u'),(b'0x1022 size=2',b'0x1022 size=4'),(b'fn_00001010',b'fn_00001011'),
                        (b'9061820',b'9061824'),(b'4138',b'4139'),(b'"unique",388864,4',b'"unique",388864,2'),
                        (b'0x102a,0x4u',b'0x102a,0x8u'),(b'TEST_c2261b5cf518534a',b'TEST_c2261b5cf518534b'),
                        (b'case 0x102a:',b'break;\ncase 0x102a:'),(b'case 0x102d:',b'case 0x102e:'),
                        (b'case 0x1022:',b'}\ncase 0x1022:')):
            with self.subTest(before=old): self.denied(audit.band_change,band.replace(old,new),r,blocks,[0x1010])
        self.denied(audit.band_change,band,r,[(0x1010,0x102e,0x1010,b'fn_00001010')],[0x1010])
        self.denied(audit.replace_rows,b'head\na\na\n',[(b'a\n',b'b\n')],'duplicate')

    def test_linked_collar(self):
        # The invented fixture publishes two consecutive literal pushes, service 47, add-eight,
        # and full-word frame spill. Mutations preserve most surrounding bytes and all lengths.
        r=audit.approved(H+B)[0x2057]; base=0x5000
        addrs={'PUSH_28a7df0b9706372b':0x8000,'PUSH_d0c2eb326264bb66':0x8100,'local':0x8200,
               'ADD_550b8d89abd783d6':0x8300,'MOV_834776b916396762':0x8400}
        load=bytes.fromhex('488b4c2458'); buf=bytearray(); positions=[]
        for name,pc,values in [
            ('PUSH_28a7df0b9706372b',0x2050,'41b81000000041b904000000'),
            ('PUSH_d0c2eb326264bb66',0x2052,'41b80101000041b904000000'),
            ('local',0x2057,'41b82f000000'),
            ('ADD_550b8d89abd783d6',0x205d,'41b80800000031c04189c148c7442420ff00000048c744242801000000'),
            ('MOV_834776b916396762',0x2060,'41b8d4ffffff')]:
            buf+=load+b'\xba'+w(pc)+bytes.fromhex(values); positions.append(len(buf)); buf+=call(base+len(buf),addrs[name])
        args=(base,positions[2],r,47,('MOV_834776b916396762',0xffffffd4),addrs,(base,base+len(buf)))
        self.assertEqual(audit.linked_collar(buf,*args),[hex(base+x) for x in positions])
        for i in list(range(len(buf))):
            # Includes every immediate byte, receiver spill, call target and PC in the five records.
            changed=buf.copy(); changed[i]^=1
            with self.subTest(corrupt_byte=i): self.denied(audit.linked_collar,changed,*args)
        self.denied(audit.linked_collar,buf,*args[:-1],(base+1,base+len(buf)))
        self.denied(audit.linked_collar,buf,*args[:3],48,*args[4:])

    def test_new_array_and_span_are_active(self):
        im=Sections(); rows=audit.approved(H+A+B); syms={'rules':(0x3040,0x3058,0x3040),'reserve':(0x1200,0x1230,0x1200),
            'new_ctor':(0x1280,0x12b0,0x1280),'inner':(0x1440,0x1480,0x1440)}
        im.put(0x3040,bytes.fromhex('241000001c00000000000000572000000101000010000000'))
        im.put(0x1200,bytes.fromhex('488d4c2420488d15')+rel(0x120c,0x3040)+call(0x120c,0x1280)+
               bytes.fromhex('488b4c2440488b542438448b4424304c8d4c2420')+call(0x1225,0x1440))
        im.put(0x1280,bytes.fromhex('4883ec1048894c240848891424488b442408488b0c2448890848c74008020000004883c410c3'))
        got=audit.new_projection(im,syms,rows)
        self.assertEqual((got['rva'],got['extent'],got['span_call'],got['reserve_call']),('0x3040',24,'0x120c','0x1225'))
        for at in [*range(0x3040,0x3058),0x1200,0x1204,0x1208,0x120c,0x120d,0x1211,0x1224,0x1225,0x1226,0x1280,0x129d]:
            im.corrupt(at)
            with self.subTest(address=hex(at)): self.denied(audit.new_projection,im,syms,rows)
            im.corrupt(at)
        im.put(0x1218,call(0x1218,0x1440)); self.denied(audit.new_projection,im,syms,rows)

    def test_old_span_consumer(self):
        va=0x300; syms={'main':(0x100,0x450,0x100),'thread':(0x700,0x780,0x700),'getter':(0x820,0x860,0x820)}
        raw=(bytes.fromhex('488d8d80000000ba0000100041b800002000')+call(va-11,0x700)+bytes.fromhex('eb00488d4d18')+
             call(va,0x820)+bytes.fromhex('0f1045180f118580010000'))
        member=bytes.fromhex('488b4c24704881c100010000e8')
        self.assertEqual(audit.old_span_binding(raw,29,va,syms,member*3),0x100)
        self.denied(audit.old_span_binding,raw,29,va,syms,member*2)
        self.denied(audit.old_span_binding,raw,29,va,syms,member*4)
        self.denied(audit.old_span_binding,raw,29,va,syms,member*2+member.replace(w(256),w(248)))
        for i in (5,19,28,31,37,43):
            buf=bytearray(raw);buf[i]^=1
            with self.subTest(offset=i): self.denied(audit.old_span_binding,buf,29,va,syms,member*3)

    def test_case_identity_and_cdecl_signature(self):
        im=Sections(); names=['base','allocate_new','string_token','other','extra','old','release_new','release_array','held','c_allocate','aligned_allocate']
        symbols={k:(a,z,a) for k,a,z in [('body',0x1000,0x1200),('signature',0x1300,0x1500),('permit',0x1580,0x15a0),
                 ('release',0x15d0,0x15f0),('reserve',0x1620,0x1640),('reject',0x1680,0x16a0)]}
        # Explicit service tables at two distinct read-only addresses, with independent selectors.
        im.put(0x1000,bytes.fromhex('44898c2420020000')); head=bytes.fromhex('8b84242002000083c0fa89c148894c245883e8040f8744000000488b4c2458488d05');
        im.put(0x1010,head+rel(0x1010+len(head)+4,0x3170)+bytes.fromhex('48630c884801c8ffe0'))
        arg=bytes.fromhex('488b8c2428020000448b842420020000488d9424f0010000')
        im.put(0x1080,b'\x45\x31\xc9'+call(0x1083,0x1580)+bytes.fromhex('a8017514488d8c24f0010000488d15')+
               rel(0x109b,0x3370)+call(0x109b,0x1680)+arg+call(0x10a0+len(arg),0x15d0))
        im.put(0x3370,b'unconfirmed storage release\0')
        im.put(0x1100,arg+call(0x1100+len(arg),0x1620)); im.put(0x3170,b''.join(rel(0x3170,a) for a in (0x1080,0x1080,0x10e0,0x1100,0x1100)))
        head=bytes.fromhex('44894424388b44243848894424304883e80a0f8744000000488b4c2430488d05')
        im.put(0x1300,head+rel(0x1300+len(head)+4,0x3280)+bytes.fromhex('48630c884801c8ffe0'))
        shapes=[0x1420,0x1380,0x13c0,0x1420,0x1420,0x1420,0x1420,0x1420,0x1420,0x1380,0x13c0]
        im.put(0x3280,b''.join(rel(0x3280,x) for x in shapes))
        for a,num in ((0x1380,1),(0x13c0,2)):
            im.put(a,bytes.fromhex('488b442420c700')+w(num)+bytes.fromhex('c6400401c6400501c6400600c7400804000000eb2a'))
        got=audit.dispatch_cases(im,symbols,names,True);self.assertEqual(got,{'case_rva':'0x1100','signature_rvas':['0x1380','0x13c0']})
        for a in (0x1004,0x1017,0x1020,0x1081,0x1084,0x1088,0x108b,0x1098,0x109c,0x3378,0x1104,0x111a,0x3170,0x317c,0x3180,0x1387,0x13c7,0x13ce,0x13d2,0x13d6,0x13da):
            im.corrupt(a)
            with self.subTest(address=hex(a)):
                with self.assertRaises((audit.Refused,KeyError)):
                    audit.dispatch_cases(im,symbols,names,True)
            im.corrupt(a)
        im.put(0x3178,rel(0x3170,0x1100)); self.denied(audit.dispatch_cases,im,symbols,names,True)

    def test_identity_and_nonunique_metadata(self):
        self.denied(audit.obj,b'{"files":{"sites.tsv":"a","sites.tsv":"b"}}')
        self.denied(audit.pin,H,'f'*64,'external pin')
        self.denied(audit.enum,b'enum class Service {\n    one, two, one\n};\n')
        self.denied(audit.enum,b'enum class Service {\n    one = 1, two\n};\n')
        self.denied(audit.effects,b'va\tservice\timport\n0x2000\tz\timp!x\n0x2000\ty\timp!y\n')
        self.denied(audit.payload,bytes.fromhex('ba11220000488b442418'),10)
        self.assertEqual(audit.payload(bytes.fromhex('ba1122000041b895000000'),11),(0x2211,0x95))
        self.assertEqual(audit.payload(bytes.fromhex('ba112200004531c0'),8),(0x2211,0))
        inputs={'space':'s','inputs':{'client':'c','compiler':{'old':'sealed'}}}
        self.denied(audit.safe_inputs,inputs,{'space':'altered','inputs':inputs['inputs']},None)
        self.denied(audit.safe_inputs,inputs,{'space':'s','inputs':{'client':'c','compiler':{'old':'changed'}}},'a'*64)


if __name__=='__main__':
    unittest.main(verbosity=2)
