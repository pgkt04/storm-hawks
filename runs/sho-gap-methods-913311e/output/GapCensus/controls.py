"""Standalone invented record/graph negatives. No actual packets, VM, or emitter."""
from pathlib import Path
import sys
import unittest
sys.path.insert(0,str(Path(__file__).resolve().parent))
from census import HEAD, approved, foot, local_walk, with_imm32, strip_fip, witnesses
from prior import BASE, Graph, CALL, COND, FLOW, JMP, RET, STOP, SWITCH
from projection import additions,compare_edges,weave
from prior import HDR,io,program,sha

def graph(records, switches=None, effects=()):
    g=Graph(256)
    for x,o,k,t in records:g.add(BASE+x,BASE+o if o else 0,1,k,BASE+t if t else 0)
    g.effects.update({g.at(BASE+v):'service' for v in effects});g.finish({BASE+k:tuple(BASE+v for v in vec) for k,vec in (switches or {}).items()});return g

def reachable(g,roots,yes,loose=False,first=False):return {g.va[i]-BASE for i in g.walk([BASE+v for v in roots],yes,loose,first)}

class Controls(unittest.TestCase):
    def test_stop_target_not_a_grant(self):
        g=graph([(1,1,STOP,8),(2,1,RET,0),(8,8,RET,0)]);self.assertEqual(reachable(g,[1],g.returns()),{1});self.assertFalse(g.returns()[g.at(BASE+1)])
    def test_only_matched_callers_resume(self):
        g=graph([(1,1,CALL,8),(2,1,RET,0),(4,4,CALL,12),(5,4,RET,0),(8,8,STOP,0),(12,12,RET,0)]);r=g.returns();self.assertFalse(r[g.at(BASE+1)]);self.assertEqual(reachable(g,[1],r),{1,8});self.assertEqual(reachable(g,[1],r,True),{1,2,8});self.assertEqual(reachable(g,[4],r),{4,5,12})
    def test_nonreturning_resume_is_not_a_return_proof(self):
        g=graph([(1,1,CALL,8),(2,1,STOP,0),(8,8,RET,0)]);r=g.returns();self.assertFalse(r[g.at(BASE+1)]);self.assertEqual(reachable(g,[1],r),{1,2,8})
    def test_cycle_has_no_spontaneous_return(self):
        g=graph([(1,1,CALL,1),(2,1,RET,0)]);r=g.returns();self.assertFalse(r[g.at(BASE+1)]);self.assertEqual(reachable(g,[1],r),{1})
    def test_first_effect_is_a_barrier_for_caller_as_well(self):
        g=graph([(1,1,CALL,8),(2,1,RET,0),(8,8,FLOW,0),(9,8,RET,0)],effects=(8,));r=g.returns();self.assertTrue(r[g.at(BASE+1)]);c=g.returns(True);self.assertFalse(c[g.at(BASE+1)]);self.assertEqual(reachable(g,[1],c,first=True),{1,8});self.assertEqual(reachable(g,[1],r),{1,2,8,9})
    def test_no_synthetic_through_owner_or_gap(self):
        g=graph([(1,1,FLOW,0),(2,2,RET,0),(4,4,FLOW,0),(6,4,RET,0),(7,0,FLOW,0),(8,8,RET,0)]);r=g.returns()
        for seed in (1,4,7):self.assertEqual(reachable(g,[seed],r),{seed})
        self.assertEqual(reachable(g,[5],r),set())
    def test_foreign_resume_is_refused(self):
        with self.assertRaisesRegex(ValueError,'own resume'):graph([(1,1,CALL,8),(2,2,RET,0),(8,8,RET,0)])
    def test_call_to_middle_is_refused(self):
        with self.assertRaisesRegex(ValueError,'exact call'):graph([(1,1,CALL,9),(2,1,RET,0),(8,8,FLOW,0),(9,8,RET,0)])
    def test_switch_has_only_enumerated_labels(self):
        g=graph([(1,1,SWITCH,0),(2,1,RET,0),(4,1,RET,0),(6,1,STOP,0)],{1:[6,4]});self.assertEqual(reachable(g,[1],g.returns()),{1,4,6})
        with self.assertRaisesRegex(ValueError,'switch labels'):graph([(1,1,SWITCH,0),(2,2,RET,0)],{1:[2]})
    def test_conditional_either_arm_not_adjacent_owner(self):
        g=graph([(1,1,COND,4),(2,1,STOP,0),(3,3,STOP,0),(4,1,RET,0)]);self.assertTrue(g.returns()[g.at(BASE+1)]);self.assertEqual(reachable(g,[1],g.returns()),{1,2,4})
    def test_explicit_subsets_not_sorted_or_repaired(self):
        opts={7:b'0x7\t00000007-00000008\n',18:b'0x12\t00000012-00000012\n'};self.assertEqual(approved(HEAD,opts),[]);self.assertEqual(approved(HEAD+opts[18],opts),[18]);self.assertEqual(approved(HEAD+opts[7]+opts[18],opts),[7,18])
        for r in [b'',HEAD+opts[7]*2,HEAD+opts[18]+opts[7],HEAD+opts[7][:-1],HEAD+opts[7].replace(b'0x7',b'0x07'),HEAD+opts[7].replace(b'08\n',b'09\n'),HEAD+opts[18].replace(b'0x12',b'0x13'),HEAD.replace(b'\n',b'\r\n')]:
            with self.subTest(row=r):
                with self.assertRaises(ValueError):approved(r,opts)
    def test_literal_is_not_control_or_metadata_authority(self):
        roles={'handler_metadata':{0x930100},'handler':set(),'installer':set()};a=0x500040;node=['COPY',['register',8,4],[['const',0x930100,4]]];bad,_,_=foot(a,a,(1,'MOV',[node],b'',b'A'),{},roles);self.assertIn('typed-handler-or-metadata:0x930100',bad)
        node=['COPY',['register',4268,4],[['const',a,4]]];self.assertNotEqual(strip_fip(a,'FLD',[node]),[node]);self.assertEqual(strip_fip(a+1,'FLD',[node]),[node]);self.assertEqual(strip_fip(a,'MOV',[node]),[node]);bad,_,_=foot(a,a,(1,'MOV',[node],b'',b'B'),{},roles);self.assertIn('noncontrol-code-value:'+hex(a),bad)
    def test_immediate_binds_only_declared_input_positions(self):
        ops=[['INT_XOR',['register',8,4],[['register',8,4],['const',255,4]]],['INT_AND',['unique',4,4],[['register',8,4],['const',255,4]]]];sh=with_imm32('XOR',ops,255);self.assertEqual(sh[0][2][1],['encoded-imm32',0,4]);self.assertEqual(sh[1],ops[1]);self.assertIsNone(with_imm32('XOR',ops,254));self.assertIsNone(with_imm32('XOR',ops*2,255))
    def test_control_projection_preserves_only_exact_prior_rows(self):
        first=b'0x10\t1\t1\t0x10\tA\tnative\t\t\n';last=b'0x30\t1\t1\t0x30\tB\tstop\t\tgated\n';old=HDR+first+last;row=['0x20','0x20',2,3,'C','','ordinary-triple','0x10','control-template',''];xs,cs=additions([row],(32,));self.assertEqual(cs,{32:(16,34)});self.assertEqual(weave(io.BytesIO(old),sha(old),xs),sha(HDR+first+xs[32]+last));self.assertEqual(weave(io.BytesIO(old),sha(old),{}),sha(old));
        with self.assertRaisesRegex(ValueError,'collides'):weave(io.BytesIO(old),sha(old),{16:xs[32]})
        with self.assertRaisesRegex(ValueError,'residual'):weave(io.BytesIO(old.replace(b'gated',b'other')),sha(old),xs)
        with self.assertRaisesRegex(ValueError,'order'):weave(io.BytesIO(HDR+last+first),sha(old),xs)
        with self.assertRaisesRegex(ValueError,'duplicate'):additions([row,row],(32,))
        for k,sub in ((6,'withdrawn-thunk'),(8,'unconfirmed-native-support'),(7,'')):
            bad=list(row);bad[k]=sub
            with self.subTest(field=k):
                with self.assertRaises(ValueError):additions([bad],(32,))
    def test_dispatch_order_and_frame_payload_not_interchangeable(self):
        def table(nums):
            rows=[f'{{{a:#x},0x77,0x78,FrameAction::open,4,0x17,0x18}},\n'.encode() for a in nums];return f'std::array<CallEdge,{len(rows)}> edges{{{{\n'.encode()+b''.join(rows)+b'}};\n'
        seq=list(range(2,18));good=table(seq);old,frames=program(good);self.assertEqual(old[2],(0x77,0x78));
        for bad in (table(seq[::-1]),table([*seq[:-1],seq[-2]]),good+good):
            with self.assertRaises(ValueError):program(bad)
        added={19:(88,22)};compare_edges(old,frames,added,old|added,frames)
        for now,fs in ((old,frames),(old|{19:(88,23)},frames),(old|added,frames|{2:(b'FrameAction::close',4,23,24)}),(old|added|{20:(88,22)},frames)):
            with self.assertRaisesRegex(ValueError,'frame semantics'):compare_edges(old,frames,added,now,fs)
    def test_support_needs_same_selector_not_just_raw(self):
        a=5;ops=[['COPY',['unique',4,4],[['register',8,4]]]];row=(1,'TEST',ops,b'\x04',b'Q');matches={(b'TEST',b'Q',1):{('native',''):9}};old={9:(1,'TEST',ops,b'\x08')};self.assertEqual(witnesses(a,row,matches,old)[0],{});old[9]=(1,'TEST',ops,b'\x04');self.assertEqual(witnesses(a,row,matches,old)[0],{'native':'0x9'})

if __name__=='__main__':unittest.main(verbosity=2)
