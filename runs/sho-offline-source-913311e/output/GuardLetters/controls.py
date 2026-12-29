"""Standalone synthetic byte, offset, field and post-receipt controls; no project imports."""
import copy
import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import verify as v


def fixture():
    b=bytearray(0x400); b[:2]=b'MZ'; struct.pack_into('<I',b,60,0x80)
    b[0x80:0x84]=b'PE\0\0'; struct.pack_into('<HH',b,0x84,0x14c,1); struct.pack_into('<H',b,0x94,0xe0)
    struct.pack_into('<H',b,0x98,0x10b); struct.pack_into('<I',b,0x98+28,0x300000)
    s=0x98+0xe0; b[s:s+8]=b'.text\0\0\0'; struct.pack_into('<IIII',b,s+8,0x50,0x1000,0x100,0x200)
    base=0x301000; table=base+0x28; remap=table+12
    b[0x200:0x213]=bytes.fromhex('83fa0277010fb6ba')+struct.pack('<I',remap)+bytes.fromhex('ff24bd')+struct.pack('<I',table)
    struct.pack_into('<III',b,0x228,0x11223344,0x514,0x11223344); b[0x234:0x237]=bytes.fromhex('fa00aa')
    node=lambda s,o,w:[s,o,w]
    r=lambda o,w=4:node('register',o,w)
    u=lambda o,w=4:node('unique',o,w)
    k=lambda o,w=4:node('const',o,w)
    mem=['space','ram',0]; x=u(400128); y=u(400640); mask=u(301056); pop=u(301312,1); bit=u(301568,1)
    cmp=[['COPY',x,[r(8)]],['INT_LESS',r(512,1),[x,k(2)]],['INT_SBORROW',r(523,1),[x,k(2)]],['INT_SUB',y,[x,k(2)]],['INT_SLESS',r(519,1),[y,k(0)]],['INT_EQUAL',r(518,1),[y,k(0)]],['INT_AND',mask,[y,k(255)]],['POPCOUNT',pop,[mask]],['INT_AND',bit,[pop,k(1,1)]],['INT_EQUAL',r(514,1),[bit,k(0,1)]]]
    ja=[['BOOL_OR',u(98048,1),[r(512,1),r(518,1)]],['BOOL_NEGATE',u(98560,1),[u(98048,1)]],['CBRANCH',None,[['ram',base+6,4],u(98560,1)]]]
    mov=[['INT_ADD',u(26624),[r(8),k(remap)]],['LOAD',u(94208,1),[mem,u(26624)]],['INT_ZEXT',r(28),[u(94208,1)]]]
    jmp=[['INT_MULT',u(27904),[r(28),k(4)]],['INT_ADD',u(28416),[k(table),u(27904)]],['LOAD',u(94720),[mem,u(28416)]],['BRANCHIND',None,[u(94720)]]]
    rows=[[base,3,'CMP',cmp],[base+3,2,'JA',ja],[base+5,7,'MOVZX',mov],[base+12,7,'JMP',jmp]]
    return b,rows,{(8,4):'EDX',(28,4):'EDI'}


class Controls(unittest.TestCase):
    def test_encoding_fields(self):
        b,rows,aliases=fixture(); txt=v.Text(b); actual=v.literal(rows,txt,aliases)
        self.assertEqual(actual,(0x301006,8,28,2,0x301028,0x301034))
        for i,new in [(1,0xfb),(2,0xff),(3,0x76),(4,3),(7,0xbb),(8,0x22),(14,0x7d),(15,0x18)]:
            altered=b.copy(); altered[0x200+i]=new
            with self.subTest(offset=i),self.assertRaises(ValueError): v.literal(rows,v.Text(altered),aliases)
        with self.assertRaises(ValueError): v.literal(rows,txt,{(8,4):'DX',(28,4):'EDI'})

    def test_accumulator_and_near_fields(self):
        b,rows,aliases=fixture(); base=rows[0][0]
        b[0x200:0x219]=bytes.fromhex('3d040100000f87020100000fb68034103000ff248528103000')
        cmp=rows[0][3][1:]; rows[0][1]=5; rows[0][3]=cmp
        for _,out,inputs in cmp:
            if out[:2]==['unique',400640]: out[1]=396800
            for j,node in enumerate(inputs):
                if node[:2]==['unique',400128]: inputs[j]=['register',0,4]
                elif node[:2]==['unique',400640]: node[1]=396800
                elif node==['const',2,4]: node[1]=260
        for rec,off in zip(rows[1:],(5,11,18)): rec[0]=base+off
        rows[1][1]=6; rows[1][3][-1][2][0][1]=base+11+258
        rows[2][3][0][2][0]=['register',0,4]; rows[2][3][2][1]=['register',0,4]; rows[3][3][0][2][0]=['register',0,4]
        aliases[(0,4)]='EAX'
        self.assertEqual(v.literal(rows,v.Text(b),aliases),(base+269,0,0,260,base+40,base+52))
        for pos in (0x202,0x207,0x208,0x209,0x20a):
            damaged=b.copy(); damaged[pos]^=1
            with self.subTest(pos=pos),self.assertRaises(ValueError): v.literal(rows,v.Text(damaged),aliases)

    def test_typed_operands(self):
        b,rows,aliases=fixture()
        for ins,op,operand,node,field,new in [(0,0,2,0,2,2),(0,2,2,1,1,3),(1,0,2,0,1,514),(1,2,2,0,0,'const'),(2,1,2,0,1,'register'),(2,2,2,0,2,4),(3,0,2,1,1,2),(3,1,2,0,0,'ram'),(3,3,2,0,2,1)]:
            altered=copy.deepcopy(rows); altered[ins][3][op][operand][node]=list(altered[ins][3][op][operand][node]); altered[ins][3][op][operand][node][field]=new
            with self.subTest(ins=ins,op=op),self.assertRaises(ValueError): v.literal(altered,v.Text(b),aliases)

    def test_geometry_and_literal_order(self):
        b,_,_=fixture(); txt=v.Text(b); base=0x301000; table=base+0x28; remap=base+0x34
        gap=[(table,remap+3,v.digest(txt.get(table,15)))]; expected=('0x11223344,0x514,0x11223344','fa00aa')
        self.assertEqual(v.tiles(txt,gap,table,remap,2),expected)
        for address,n in [(base-1,1),(base+0x50,1),(base+0x4f,2)]:
            with self.assertRaises(ValueError): txt.get(address,n)
        for args in [(gap,table+1,remap,2),(gap,table,remap,3),([],table,remap,2),(gap*2,table,remap,2)]:
            with self.assertRaises(ValueError): v.tiles(txt,*args)
        b[0x235]^=1
        with self.assertRaises(ValueError): v.tiles(v.Text(b),gap,table,remap,2)

    def test_section_edges(self):
        b,_,_=fixture(); base=0x301000; section=0x178
        small=b.copy(); struct.pack_into('<I',small,section+16,0x30)
        self.assertEqual(v.Text(small).offset(base+0x2f,1),0x22f)
        with self.assertRaises(ValueError): v.Text(small).get(base+0x2f,2)
        overlap=b.copy(); struct.pack_into('<H',overlap,0x86,2)
        second=section+40; overlap[second:second+8]=b'.other\0\0'; struct.pack_into('<IIII',overlap,second+8,2,0x1030,2,0x300)
        with self.assertRaises(ValueError): v.Text(overlap).get(base+0x28,15)
        with self.assertRaises(ValueError): v.Text(b[:0x234]).get(base+0x34,3)

    def test_resigned_post_not_authoritative(self):
        old={'files':{'query.py':v.digest(b'old'),'frontiers.json':v.digest(b'{}'),'gaps.tsv':v.digest(b'gaps')},'runtime_authority':False}; oldb=json.dumps(old).encode()
        exp=b'pc\ttargets\tselectors\n0x10\t0x33,0x11\tff22\n'; new=copy.deepcopy(old); new['files']['query.py']=v.digest(b'new')
        with tempfile.TemporaryDirectory(dir=HERE) as tmp:
            p=Path(tmp); review=p/'review'; review.mkdir()
            for name,b in [('frontiers.json',b'{}'),('gaps.tsv',b'gaps'),('query.py',b'new')]: (review/name).write_bytes(b)
            def candidate(receipt,cat):
                (review/'remaps.tsv').write_bytes(receipt); cat['files']['remaps.tsv']=v.digest(receipt)
                raw=json.dumps(cat).encode(); (review/'catalog.json').write_bytes(raw); return v.digest(raw)
            v.postcheck(oldb,p,candidate(exp,new),exp)
            for bad in [exp.replace(b'33,0x11',b'11,0x33'),exp.replace(b'ff22',b'22ff'),exp.replace(b'\n',b'\r\n')]:
                with self.assertRaises(ValueError): v.postcheck(oldb,p,candidate(bad,new),exp)
            h=candidate(exp,new); (review/'frontiers.json').write_bytes(b'{"roots":{}}')
            with self.assertRaises(ValueError): v.postcheck(oldb,p,h,exp)
            (review/'frontiers.json').write_bytes(b'{}')
            new['runtime_authority']=True
            with self.assertRaises(ValueError): v.postcheck(oldb,p,candidate(exp,new),exp)

if __name__=='__main__': unittest.main(verbosity=2)
