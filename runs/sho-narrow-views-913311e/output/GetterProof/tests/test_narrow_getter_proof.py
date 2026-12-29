"""Invented static bytes, labels, typed edges and case text. Nothing is interpreted or run."""
import copy
import importlib.util
import struct
import sys
import unittest
from dataclasses import replace
from pathlib import Path

path=Path(__file__).resolve().parents[1]/'tools/lift/check_narrow_getter_proof.py'
spec=importlib.util.spec_from_file_location('getter_proof_static',path)
proof=importlib.util.module_from_spec(spec);sys.modules[spec.name]=proof;spec.loader.exec_module(proof)


class Window(unittest.TestCase):
    def setUp(self):
        self.pc=0x2024;self.owner=0x2000;self.lea=0x2020;self.slot=0x7750;self.sink=0x4400;self.lit=0xaa20
        self.item=(self.owner,self.lea,44,self.lit);p=self.pc
        self.raw=bytearray(bytes.fromhex('8d4c242c ff15')+struct.pack('<I',self.slot)+bytes.fromhex('5068')+
                           struct.pack('<I',self.lit)+b'\xe8'+struct.pack('<i',self.sink-p-17)+bytes.fromhex('83c408'))
        self.image=proof.Image.__new__(proof.Image)
        self.format=b'fixture: %s\0';self.image.raw=self.raw+self.format
        self.image.sections={'.text':(self.lea,len(self.raw),0,0x60000000),'.rdata':(self.lit,len(self.format),len(self.raw),0x40000000)}
        self.ir={};self.rows={};self.edges={}
        for q,n,m,k,o,t,reason in [
                (self.lea,4,'LEA','native',proof.lea(44),0,''),
                (p,6,'CALL','stop',proof.indirect(p,self.slot),0,'import:local!read'),
                (p+6,1,'PUSH','native',proof.push(proof.EAX),0,''),
                (p+7,5,'PUSH','native',proof.push(proof.const(self.lit)),0,''),
                (p+12,5,'CALL','call',proof.call(p+12,self.sink),self.sink,''),
                (p+17,3,'ADD','native',proof.add_sp(8),0,'')]:
            self.ir[q]=[q,n,m,copy.deepcopy(o)]
            self.rows[q]=proof.Site(q,n,len(o),self.owner,m,k,t,reason)

    def shape(self):
        return proof.shape(self.image,self.ir,self.rows,self.pc,self.item,self.edges,
                           slot=self.slot,logger=self.sink,symbol='local!read')

    def test_spill_and_release(self):
        self.assertEqual(self.shape(),(self.pc+17,False,[],b'fixture: %s'))
        self.image.raw[-len(self.format)-1]=12
        self.assertIsNone(self.shape()[0])  # three-word release is not a two-argument frame

    def test_volatile_spill_substitution(self):
        self.ir[self.pc+6][3]=proof.push(proof.EDX)
        with self.assertRaisesRegex(ValueError,'typed graph'):self.shape()

    def test_boolean_is_not_register_zero(self):
        self.ir[self.pc+6][3][0][2][0][1]=False
        with self.assertRaisesRegex(ValueError,'malformed typed operand'):self.shape()

    def test_indirect_read_before_definition(self):
        self.ir[self.pc][3][-1][-1]=[proof.tmp(18)]
        with self.assertRaisesRegex(ValueError,'typed graph'):self.shape()

    def test_wrong_segment_and_slot(self):
        self.image.raw[self.pc-self.lea+2]^=4
        with self.assertRaisesRegex(ValueError,'call bytes'):self.shape()

    def test_wrong_near_destination(self):
        self.image.raw[self.pc-self.lea+13]^=1
        with self.assertRaisesRegex(ValueError,'call bytes'):self.shape()

    def test_spill_store_alias(self):
        self.ir[self.pc+6][3][-1][-1][1]=proof.ECX
        with self.assertRaisesRegex(ValueError,'typed graph'):self.shape()

    def test_owner_and_short_width(self):
        p=self.pc+7;before=self.rows[p]
        self.rows[p]=replace(before,owner=self.owner+4)
        with self.assertRaisesRegex(ValueError,'typed graph'):self.shape()
        self.rows[p]=replace(before,size=4);self.ir[p][1]=4
        with self.assertRaisesRegex(ValueError,'gapped'):self.shape()

    def test_alternate_mid_operand_and_cleanup_arrivals(self):
        self.edges={self.lea:{0x388},self.pc+1:{0x399},self.pc+17:{0x377}}
        self.assertEqual(self.shape()[2],[(0x377,self.pc+17),(0x399,self.pc+1)])

    def test_mislabeled_format_and_wrong_call_role(self):
        self.image.raw[-3:]=b'%d\0'
        with self.assertRaisesRegex(ValueError,'placeholder'):self.shape()
        self.image.raw[-3:]=b'%s\0'
        self.rows[self.pc]=replace(self.rows[self.pc],kind='service')
        with self.assertRaisesRegex(ValueError,'dispatch'):self.shape()


class Boundary(unittest.TestCase):
    def test_post_sink_register_lanes_require_fresh_definition(self):
        partial=proof.op('COPY',proof.reg(4,1),proof.const(1,1))
        use=proof.op('COPY',proof.EDX,proof.reg(4))
        with self.assertRaisesRegex(ValueError,'stale'):
            proof.no_stale([(0x2222,[partial,use])],0x2200)
        proof.no_stale([(0x2222,[proof.op('COPY',proof.reg(4),proof.reg(28)),use])],0x2200)
        with self.assertRaisesRegex(ValueError,'stale'):
            proof.no_stale([(0x2222,proof.push(proof.EAX)),(0x2223,[proof.op('COPY',proof.EDX,proof.EAX)])],0x2222)
    def test_callee_with_hidden_write_is_not_ret_only(self):
        pc=0x4400;ir={pc:[pc,1,'RET',proof.ret()+[proof.store(proof.ECX)]]}
        rows={pc:proof.Site(pc,1,4,pc,'RET','ret',0,'')}
        with self.assertRaisesRegex(ValueError,'typed graph'):proof.graph(ir,rows,pc,pc,'RET',proof.ret())

    def test_flattened_alias_is_not_an_independent_temporary(self):
        self.assertFalse(proof.disjoint(40,28,67,28));self.assertTrue(proof.disjoint(40,28,68,28))
        self.assertTrue(proof.local_extent(40,68));self.assertFalse(proof.local_extent(40,67))
        self.assertFalse(proof.local_extent(16,68));self.assertFalse(proof.local_extent(41,72))

    def test_control_address_export_is_not_a_branch_or_call_return(self):
        region={0x1238,0x1239};edges=set()
        proof.check_contacts(0x1111,5,'JMP',[proof.op('BRANCH',None,proof.ram(0x1238))],region,edges)
        self.assertEqual(edges,{(0x1111,0x1238)})
        with self.assertRaisesRegex(ValueError,'address-taken'):
            proof.check_contacts(0x1111,5,'MOV',[proof.op('COPY',proof.EAX,proof.const(0x1238))],region,edges)
        with self.assertRaisesRegex(ValueError,'address-taken'):
            proof.check_contacts(0x1233,5,'CALL',[proof.store(proof.const(0x1238))],region,edges)

    def test_shutdown_cut_not_bypassed_by_adjacency(self):
        o=0x3000
        def row(p,n,m,k,t=0):return proof.Site(p,n,1,o,m,k,t,'')
        rows={o:row(o,2,'JZ','branch',o+9),o+2:row(o+2,6,'CALL','stop'),o+8:row(o+8,1,'PUSH','native'),o+9:row(o+9,1,'RET','ret')}
        seen,front=proof.reachable(rows,o)
        self.assertEqual(front,[o+2]);self.assertNotIn(o+8,seen)
        # Even when the branch bypasses a stop, the cut cannot certify an issuer.
        rows[o]=row(o,2,'JZ','branch',o+8)
        self.assertIn(o+8,proof.reachable(rows,o)[0])

    def test_approval_requires_lifetime_not_just_structural_membership(self):
        row=b'0x2024\t0x2000\t0x202a\t0x7750\tnarrow_view\t0x2020\t0x2c\t0x2030\t0x2035'
        pool={0x2024:row};raw=proof.HEADER+row+b'\n'
        self.assertEqual(proof.contract(raw,pool),[0x2024]);self.assertEqual(proof.approve(proof.HEADER,pool),[])
        with self.assertRaisesRegex(ValueError,'inline lifetime'):proof.approve(raw,pool)
        for bad in [raw.replace(b'0x2020',b'0x2021'),raw.replace(b'0x2c',b'0x2C'),raw+row+b'\n',raw.replace(b'\n',b'\r\n'),raw[:-1]]:
            with self.subTest(raw=bad),self.assertRaises(ValueError):proof.contract(bad,pool)

    def test_dispatch_text_changed_under_fixed_labels(self):
        a=b'case 0x100:\nreturn stop();\ncase 0x102:\nreturn next();\ndefault: return stop();\n'
        with self.assertRaisesRegex(ValueError,'case body drift'):
            proof.unchanged_cases(a,a.replace(b'return stop();',b'return next();'),{0x100})
        proof.unchanged_cases(a,a.replace(b'return next();',b'return hold();'),{0x100})
        with self.assertRaisesRegex(ValueError,'duplicate'):
            proof.case_bodies(a.replace(b'case 0x102:',b'case 0x100:'),{0x100})


if __name__=='__main__':unittest.main()
