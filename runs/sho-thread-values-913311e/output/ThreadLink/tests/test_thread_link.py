"""Static byte/manifest controls. All native buffers here are invented and never executed."""
import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools/lift/whole'))
import thread_link as tl
import thread_physical as ph


class Image:
    def __init__(self):
        self.data=bytearray(0x3000); self.secs={'.text':(0x100,0x1000,0x100,0x60000020),'.rdata':(0x2000,0x500,0x2000,0x40000040)}
        self.unwind={0x100:0x360,0x500:0x700}
    def at(self,sec,va,n):
        start,size,_,_=self.secs[sec]; assert start<=va<=va+n<=start+size
        return memoryview(self.data)[va:va+n]
    def put(self,va,raw):self.data[va:va+len(raw)]=raw


class Binding(unittest.TestCase):
    def test_ordinal_and_header_scope(self):
        header=b'pc\towner\tresume\tslot\tservice\n'
        self.assertEqual(tl.rows(header,37),{})
        row=b'0x626a39\t0x626a30\t0x626a3f\t0x8a4078\tcurrent_thread\n'
        self.assertEqual(list(tl.rows(header+row,37)),[0x626a39])
        for change in (row+row,row.replace(b'626a39',b'6269e1'),row.replace(b'8a4078',b'8a407c'),
                       row.replace(b'626a30',b'626b20'),row.replace(b'626a3f',b'626a40'),row.replace(b'current_thread',b'counter_increment'),
                       row.replace(b'0x6',b'0x06'),row.replace(b'\n',b'\r\n')):
            with self.subTest(row=change),self.assertRaises(ValueError):tl.rows(header+change,37)

    def test_ordinary_call_arguments(self):
        u=ph.U.pack; tail=b'\xc7\x44\x24\x20'+u(0x1965)
        for b,want in [(b'\xba'+u(0x1910)+b'\x41\xb8'+u(0x1960)+b'\x41\xb9'+u(0x2110),(0x1910,0x1960,0x2110,0x1965,25)),
                       (b'\x41\xb9'+u(0x2110)+b'\x41\xb8'+u(0x1960)+b'\x44\x89\xca',(0x2110,0x1960,0x2110,0x1965,23)),
                       (b'\x41\xb8'+u(0x1960)+b'\x41\xb9'+u(0x2110)+b'\x44\x89\xc2',(0x1960,0x1960,0x2110,0x1965,23))]:
            self.assertEqual(ph.ordinary(b'\0'*8+b+tail),want)
            with self.assertRaises(ValueError):ph.ordinary(b'\0'*8+b+tail.replace(b'\x20',b'\x24'))
        with self.assertRaises(ValueError):ph.ordinary(b'\0'*8+b[:-1]+b'\xc9'+tail)

    def test_import_witness_words(self):
        u=ph.U.pack; owner,pc,slot,use,reg=0x1990,0x19c1,0x67a0,0x19d2,12; saved=ph.load(64,'m')
        def make(words,offset=116):
            writes=b''.join((b'\xc7\x44\x24'+bytes([offset+4*i]) if offset+4*i<128 else b'\xc7\x84\x24'+u(offset+4*i))+u(v) for i,v in enumerate(words))
            return saved+writes+b'\xba'+u(owner)+b'\x41\xb8'+u(use)+b'\x4c\x8d\x4c\x24'+bytes([offset])
        with patch.dict(ph.DEFS,{pc:(owner,slot,reg)},clear=True),patch.dict(ph.USES,{use:pc},clear=True):
            words=[owner,pc,slot,reg,use]; self.assertEqual(ph.sealed_text_call(make(words),saved,'invoke'),use)
            for k in range(len(words)):
                wrong=words.copy();wrong[k]^=4
                with self.subTest(word=k),self.assertRaises(ValueError):ph.sealed_text_call(make(wrong),saved,'invoke')
            with self.assertRaises(ValueError):ph.sealed_text_call(make(words)[:-1]+b'\x70',saved,'invoke')

    def test_dense_key_spills(self):
        def block(write,read):
            return (bytes.fromhex('8b4424640500fcffff89c148894c24')+bytes([write])+
                    bytes.fromhex('2de80000000f870a000000488b4c24')+bytes([read])+
                    bytes.fromhex('488d051200000048630c884801c8ffe0'))
        for disp in (0x30,0x38):
            self.assertEqual(ph.dense_key(block(disp,disp),0,0x68,0x64,0x400), (37,57))
        for a,b in ((0x30,0x38),(0x38,0x30),(0x60,0x60),(0x80,0x80),(0x39,0x39),(8,8)):
            with self.subTest(write=a,read=b),self.assertRaises(ValueError):
                ph.dense_key(block(a,b),0,0x68,0x64,0x400)

    def test_every_dense_key_including_unknown(self):
        base=0x200; old=[0x230,0x290,0x248,0x290,0x260,0x290]; seal=ph.sha(b''.join(ph.I.pack(x-base) for x in old))
        # Replacement grows by six bytes. The returned continuation and entire suffix move, not the keys.
        active=[x+(6 if x>=0x248 else 0) for x in old];checks={'count':6,'holes':3,'digest':seal}
        ph.dense_values(active,base,active[0],active[2],active[1],**checks)
        for i,j in ((1,0),(1,2),(4,0),(3,4)):
            forged=active[:];forged[i]=active[j]
            with self.assertRaises(ValueError):ph.dense_values(forged,base,active[0],active[2],active[1],**checks)
        swapped=active[:];swapped[1],swapped[4]=swapped[4],swapped[1]
        with self.assertRaises(ValueError):ph.dense_values(swapped,base,active[0],active[2],active[1],**checks)

    def test_import_ILT_IAT_pair(self):
        p=Image(); p.dirs=[(0,0)]*16;p.dirs[1]=(0x2000,40);p.dirs[12]=(0x20a0,16)
        p.put(0x2000,struct.pack('<IIIII',0x2080,0,0,0x2100,0x20a0));p.put(0x2080,ph.Q.pack(0x2120));p.put(0x20a0,ph.Q.pack(0x2120))
        p.put(0x2100,b'INVENTED.dll\0');p.put(0x2120,b'\0\0GuestWord\0')
        self.assertEqual(ph.imports(p),({0x20a0:'INVENTED.dll!GuestWord'},{'INVENTED.dll':['GuestWord']}))
        for v in (0x2130,0x8000000000000007,0):
            p.put(0x20a0,ph.Q.pack(v))
            with self.assertRaises(ValueError):ph.imports(p)

    def test_gateway_digest_anchors_both_calls(self):
        p=Image();p.unwind[0x100]=0x112; labels={'local':0x100,'body':0x780,'step':0x750}
        for va,role in ((0x100,'step'),(0x109,'body')):p.put(va,b'\xe8'+ph.I.pack(labels[role]-va-5))
        digest=ph.normal_gateway(p,labels); p.data[0x106]^=4
        self.assertNotEqual(ph.normal_gateway(p,labels),digest)
        p.put(0x10a,ph.I.pack(labels['step']-0x10e))
        with self.assertRaises(ValueError):ph.normal_gateway(p,labels)


if __name__=='__main__':unittest.main()
