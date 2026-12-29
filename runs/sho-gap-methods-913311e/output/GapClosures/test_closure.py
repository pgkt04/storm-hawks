"""Independent synthetic records and abstract graph controls; no guest state or execution."""
from collections import defaultdict
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0,str(Path(__file__).resolve().parent))
import verify as v


class Graph(unittest.TestCase):
    def reasons(self, graph, *, roots=None):
        return v.graph(8,graph,roots or {})[0]

    def test_split_and_return_frontiers(self):
        nodes={8:(2,'fork',15),10:(1,'jump',19),15:(4,'step',None),19:(1,'ret',None)}
        why,marks,counts=v.graph(8,nodes,{})
        self.assertEqual((dict(why),counts),({},(4,4,4)))
        self.assertEqual(marks[0][-1],'0xa,0xf')
        self.assertEqual(v.compact((pc,pc+rec[0]) for pc,rec in nodes.items()),((8,11),(15,20)))

    def test_crossing_hole_is_not_fallthrough(self):
        self.assertIn('missing-local-boundary',self.reasons({8:(1,'step',None),15:(1,'ret',None)}))

    def test_conditional_must_cover_both_arms(self):
        for dest in (7,9,14,16,70):
            with self.subTest(dest=dest):
                self.assertIn('bad-fork-target',self.reasons({8:(2,'fork',dest),10:(1,'ret',None),15:(1,'ret',None)},roots={70:'ordinary'}))

    def test_disconnected_ret_cannot_complete_component(self):
        self.assertIn('unreachable',self.reasons({8:(1,'ret',None),9:(1,'ret',None)}))

    def test_reachable_cycle_without_structural_exit(self):
        nodes={8:(2,'fork',13),10:(1,'ret',None),13:(1,'jump',13)}
        self.assertEqual(self.reasons(nodes)['no-route-to-ret-or-exact-tail'],[13])

    def test_ordinary_call_does_not_grant_callee_success(self):
        nodes={8:(5,'call',90),13:(2,'ret',None)}
        why,marks,counts=v.graph(8,nodes,{90:'ordinary'});self.assertFalse(why);self.assertEqual(counts,(2,2,2));self.assertEqual(marks[0][-1],'0xd')
        self.assertIn('missing-local-boundary',self.reasons({8:(5,'call',90),14:(2,'ret',None)},roots={90:'ordinary'}))
        for role in (None,'thunk','handler'):
            old={} if role is None else {90:role}
            with self.subTest(role=role):self.assertIn('direct-call-'+(role or 'not-old-entry'),self.reasons(nodes,roots=old))

    def test_tail_target_does_not_count_as_own_return(self):
        why,_,stats=v.graph(8,{8:(2,'jump',90)},{90:'ordinary'}); self.assertEqual(why['cross-owner-tail-not-local-closure'],[8]);self.assertEqual(stats,(1,0,1))
        for role in (None,'thunk','handler'):
            old={} if role is None else {90:role}
            with self.subTest(role=role):self.assertIn('bad-jump-target',self.reasons({8:(2,'jump',90)},roots=old))

    def test_unknown_and_indirect_have_no_continuation(self):
        for k in ('held-CALLIND','held-BRANCHIND','held-CALLOTHER','unknown-control','unknown-call','unknown-shape','NONSENSE'):
            with self.subTest(kind=k):
                why=self.reasons({8:(2,k,10),10:(1,'ret',None)})
                self.assertIn(k,why);self.assertEqual(why['unreachable'],[10]);self.assertEqual(why['no-route-to-ret-or-exact-tail'],[8])


class Intervals(unittest.TestCase):
    def test_original_gap_knitted_only_by_exact_ranges(self):
        gap=(4,36); slices=[(8,12),(12,14),(19,20),(32,36)]
        self.assertEqual(v.residual(gap,slices),[(4,8),(14,19),(20,32)])
        self.assertEqual(v.residual(gap,[]),[gap]);self.assertEqual(v.residual(gap,[gap]),[])
        for bad in ([(3,9)],[(31,37)],[(8,7)],[(9,9)],[(8,12),(8,12)],[(8,12),(11,14)]):
            with self.subTest(bad=bad),self.assertRaises(ValueError):v.residual(gap,bad)

    def test_selection_including_empty_and_arbitrary_ordered_subset(self):
        c={8:((8,12),(15,20)),30:((30,31),)}
        a=b'0x8\t00000008-0000000b;0000000f-00000013\n'; b=b'0x1e\t0000001e-0000001e\n'
        for body,want in ((b'',[]),(b,[30]),(a,[8]),(a+b,[8,30])):
            raw=v.HEADER+body; self.assertEqual(v.selected(raw,v.digest(raw),c),want)
        for body in (a[:-1],a.replace(b'\n',b'\r\n'),a+a,b+a,b'\r',a.replace(b'0x8',b'0x08'),a.replace(b'0000000b',b'0000000f'),a.replace(b';',b','),a.replace(b'00000008-0000000b;',b''),a.replace(b'0000000b;0000000f-',b''),a.replace(b'0x8',b'0x4'),a+b'\x80'):
            raw=v.HEADER+body
            with self.subTest(body=body),self.assertRaises(ValueError):v.selected(raw,v.digest(raw),c)
        with self.assertRaises(ValueError):v.selected(v.HEADER,v.digest(v.HEADER+a),c)

    def test_old_stopped_edge_and_adjacent_rows(self):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parent) as tmp:
            q=Path(tmp)/'synthetic.tsv'; q.write_bytes(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n0x2\t2\t1\t0x2\tJMP\tstop\t0xa\theld\n0x8\t2\t2\t\tMOV\tnative\t\t\n0xa\t2\t2\t\tMOV\tnative\t\t\n0xc\t2\t1\t\tRET\tret\t\t\n')
            failures=defaultdict(lambda:defaultdict(list)); hit,_=v.prior_contacts(q,[(10,14,10),(14,18,14)],failures,{})
            self.assertEqual(dict(failures[10]),{'old-explicit-target':[2],'old-fallthrough-or-resume':[8],'existing-site-overlap':[10,12]})
            self.assertNotIn(14,failures); self.assertEqual(hit[0][-2:],('stop','held'))


class TypedRecords(unittest.TestCase):
    def test_selector_cardinality_and_width(self):
        reg=['register',700,4]; tmp=['unique',8,4]; row=[400,3,'MOV',[['LOAD',tmp,[v.RAM,reg]],['STORE',None,[v.RAM,reg,tmp]]]]; regs={(700,4)}
        v.typed_listing(row,b'\4\10',regs)
        for bad in (b'',b'\4',b'\4\1',b'\1\10',b'\4\11',b'\4\0',b'\4\10\4'):
            with self.subTest(bad=bad),self.assertRaises(ValueError):v.typed_listing(row,bad,regs)
        for node in (['space','ram',False],['const',417,4],['space','register',0]):
            with self.subTest(node=node),self.assertRaises(ValueError):v.typed_listing([400,3,'MOV',[['LOAD',tmp,[node,reg]]]],b'\4',regs)
        with self.assertRaises(ValueError):v.typed_listing(row,b'\4\10',set())

    def test_signed_form_and_target_must_match_together(self):
        pc=124; shape=[['INT_SUB',v.ESP,[v.ESP,v.FOUR]],['STORE',None,[v.RAM,v.ESP,['const',129,4]]],['CALL',None,[['ram',100,4]]]]
        row=[pc,5,'CALL',shape]; raw=b'\xe8\xe3\xff\xff\xff'
        self.assertEqual(v.classify(row,raw,b'\10'),('call',100))
        for wrong in (b'\xe9\xe3\xff\xff\xff',b'\xe8\xe3\xff\xff\x00',b'\xe8\xe4\xff\xff\xff'):
            self.assertEqual(v.classify(row,wrong,b'\10')[0],'unknown-transfer')
        self.assertEqual(v.classify(row,raw,b'\4')[0],'unknown-call')
        shape[1][2][2]=['const',128,4];self.assertEqual(v.classify(row,raw,b'\10')[0],'unknown-call')

    def test_return_is_not_generic_indirect_branch(self):
        seq=[['LOAD',v.EIP,[v.RAM,v.ESP]],['INT_ADD',v.ESP,[v.ESP,v.FOUR]],['RETURN',None,[v.EIP]]]; row=[100,1,'RET',seq]
        self.assertEqual(v.classify(row,b'\xc3',b'\10'),('ret',None))
        self.assertEqual(v.classify(row,b'\xc3',b'\4')[0],'unknown-return')
        self.assertEqual(v.classify(row,b'\xcb',b'\10')[0],'unknown-return')
        seq[0][2][1]=['register',4,4];self.assertEqual(v.classify(row,b'\xc3',b'\10')[0],'unknown-return')

    def test_fip_exemption_is_an_exact_role_not_a_self_address(self):
        pc=400; arg=[['const',pc,4]]; f=(v.FIP,arg)
        self.assertTrue(v.fip_shape('FLDZ',b'\xd9\xee','COPY',*f,pc))
        for m,raw,op,dst,ins in [('MOV',b'\xd9\xee','COPY',*f),('FLDZ',b'\xd9\xef','COPY',*f),('FLDZ',b'\xd9\xee','COPY',v.FIP,[['const',pc+1,4]]),('FLDZ',b'\xd9\xee','COPY',['register',1,4],arg),('FLD',b'\xd9\x1c\x01','COPY',*f),('FLD',b'\xd9\x04\x01','INT_ADD',*f)]:
            with self.subTest(m=m,raw=raw):self.assertFalse(v.fip_shape(m,raw,op,dst,ins,pc))


if __name__=='__main__':unittest.main(verbosity=2)
