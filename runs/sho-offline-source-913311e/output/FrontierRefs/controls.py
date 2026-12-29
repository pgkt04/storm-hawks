"""Wholly synthetic relationship and presentation controls; no project data or code."""
import importlib.util
import unittest
from pathlib import Path

spec=importlib.util.spec_from_file_location('frontier_oracle',Path(__file__).with_name('verify.py'))
v=importlib.util.module_from_spec(spec);spec.loader.exec_module(v)


class Synthetic(unittest.TestCase):
    def setUp(self):
        self.sites={}
        for i,(m,k) in enumerate(v.SHAPE):
            pc=hex(16+i)
            self.sites[pc]=dict(va=pc,size='1',mnemonic=m,kind=k,owner='0x10',target='',ops='1',reason='indirect-or-local-branch' if k=='stop' else '')
        self.stop=dict(self.sites['0x13'],path=['0x1',*self.sites],cause='emitted-stop',destination=None,steps=4)
        self.roots={'0x1':dict(first_stops=[self.stop])}
        self.a=dict(zip(v.STARTS,self.sites),roots='0x1,0x2',targets='0x35,0x34',selectors='0100',default='0x36',owner='0x10')
        self.b=dict(self.a,cmp='0x20',ja='0x21',load='0x22',pc='0x23',roots='0x2')
        self.rows=[self.a,self.b]
        self.base=dict(linked_index=v.I45,runtime_authority=False,observed_gameplay=False,cases=[],frontiers={'0x2':{}})

    def test_nonterminal_duplicate_and_missing_physical_predecessor(self):
        self.assertEqual(list(v.relation(self.roots,self.sites)),['0x13'])
        self.stop['path']=['0x1','0x10','0x11','0x12','0x11','0x13'];self.stop['steps']=5
        self.assertFalse(v.relation(self.roots,self.sites))
        self.stop['path']=['0x1',*self.sites];self.stop['steps']=4;self.sites['0x11']['size']='2'
        self.assertFalse(v.relation(self.roots,self.sites))

    def test_physical_window_crosses_band_or_is_absent_at_gap(self):
        labels=['0xfffd','0xfffe','0xffff','0x10000'];fields=list(self.stop)[:8];parts={}
        sites=[dict(r,va=x) for x,r in zip(labels,self.sites.values(),strict=True)]
        def band(data):return ('\t'.join(fields)+'\n'+''.join('\t'.join(r[k] for k in fields)+'\n' for r in data)).encode()
        parts['bands/00000000.tsv']=band(sites[:3]);parts['bands/00010000.tsv']=band(sites[3:]);jumps=[sites[3]]
        self.assertEqual(v.physical_suffixes(jumps,parts.__getitem__,parts),{'0x10000':labels})
        sites[2]['size']='2';parts['bands/00000000.tsv']=band(sites[:3]);self.assertFalse(v.physical_suffixes(jumps,parts.__getitem__,parts))
        del parts['bands/00000000.tsv'];self.assertFalse(v.physical_suffixes(jumps,parts.__getitem__,parts))

    def test_exact_stop_reason_owner_and_cause(self):
        self.stop['cause']='wrong-parent';self.assertFalse(v.relation(self.roots,self.sites))
        self.stop['cause']='emitted-stop';self.sites['0x10']['owner']='0x2'
        with self.assertRaises(ValueError):v.relation(self.roots,self.sites)
        self.sites['0x10']['owner']='0x10'; self.stop['reason']='other'
        with self.assertRaises(ValueError):v.relation(self.roots,self.sites)

    def test_disjoint_frontiers_the_same_spelling_and_unresolved_reference(self):
        roles=[dict(source='exports',line='2',scope='X',name='Alias',target='0x1'),dict(source='exports',line='3',scope='X',name='Alias',target='0x4'),dict(source='slots',line='3',scope='Y',name='Alias',target='0x2')]
        refs=[dict(source_line=str(i),export_line=n) for i,n in enumerate(('2','3',''),2)]
        uses=[dict(module='X',member='Alias',spelling='A') for _ in refs];related,joined=v.join({'0x13':['0x1'],'0x23':['0x2']},roles,refs,uses)
        self.assertEqual([r['target'] for r in related],['0x1','0x2']);self.assertEqual([(r['source_line'],r['pcs']) for r in joined],[('2',['0x13'])]); refs[0]['source_line']='4'
        with self.assertRaises(ValueError):v.join({'0x13':['0x1']},roles,refs,uses)

    def test_scope_union_and_literal_reference_not_a_case(self):
        self.assertEqual(v.shown(self.rows,{'0x1'},[dict(domain='active',va='0x23')]),self.rows)
        self.assertEqual(v.shown(self.rows,set(),[dict(domain='active',va='0x11')]),[self.a]);self.assertEqual(v.shown(self.rows,set(),[dict(domain='mixed',va='0x11'),dict(domain='active',va='0x34'),dict(domain='active',va='0x36')]),[])

    def test_scope_uses_are_joined_by_ordinal_and_retained_without_frontier(self):
        roles=[dict(source='exports',line='8',scope='Mod',name='member',target='0x2')]
        refs=[dict(source_line='2',export_line='8'),dict(source_line='3',export_line='')]
        source=dict.fromkeys(v.REF_FIELDS,'');source.update(module='Mod',member='member',script='scene.unit',qualified_scope='Setup',line='59',record_file_offset='0x30',spelling='M.member',member_offset='6',call_offset='12')
        uses=[source,dict(source,member='unknown',spelling='M.unknown')];args=['--scope','Setup'];_,labels,script=v.selection(args,roles,refs,uses)
        report=dict(self.base);report.pop('frontiers');report.update(scope='static source only',labels=labels,references=2,unresolved=script[1:],uses=script[:1],targets=[],cases=[dict(domain='active',va='0x2')])
        v.check_probe(dict(args=args,expected_pcs=[]),report,self.rows,{}, {},roles,refs,uses)
        with self.assertRaises(ValueError):v.check_probe(dict(args=args,expected_pcs=[]),dict(report,uses=[dict(script[0],member_offset='12')]),self.rows,{}, {},roles,refs,uses)
        with self.assertRaises(ValueError):v.check_probe(dict(args=args,expected_pcs=[]),dict(report,remaps=self.rows),self.rows,{}, {},roles,refs,uses)
        with self.assertRaises(ValueError):v.check_probe(dict(args=args,expected_pcs=[]),dict(report,frontiers={}),self.rows,{}, {},roles,refs,uses)

    def test_all_active_starts_required_in_body_not_just_remap_pc(self):
        args=['--body','0x10','--domain','active'];probe=dict(args=args,expected_pcs=['0x13'])
        report=dict(scope='static source only',linked_index=v.I45,runtime_authority=False,observed_gameplay=False,labels=[],references=0,unresolved=[],targets=[],cases=[dict(domain='active',va=x,owner='0x10') for x in self.sites],remaps=[self.a])
        v.check_probe(probe,report,[self.a],{},{},[],[],[])
        with self.assertRaises(ValueError):v.check_probe(probe,dict(report,cases=report['cases'][1:]),[self.a],{},{},[],[],[])

    def test_physical_source_is_not_replaced_by_inferred_switch(self):
        expected={'0x13':dict(va='0x13',reason='original-stop',kind='stop',statement='printed stop only')}
        good=dict(domain='active',**expected['0x13']);source=expected['0x13'];v.check_readback(dict(cases=[good],frontier_sources={'0x13':source}),expected)
        with self.assertRaises(ValueError):v.check_readback(dict(cases=[dict(good,kind='switch')]),expected)
        with self.assertRaises(ValueError):v.check_readback(dict(cases=[],frontier_sources={'0x13':dict(source,statement='extra grants')}),expected)

    def test_presentation_exact_order_values_and_no_other_authority(self):
        v.check_output(self.rows,self.base,dict(self.base,remaps=self.rows));
        for rows in ([self.b,self.a],[self.a],self.rows+[self.b],[dict(self.a,selectors='0001'),self.b]):
            with self.subTest(rows=rows),self.assertRaises(ValueError): v.check_output(self.rows,self.base,dict(self.base,remaps=rows))
        with self.assertRaises(ValueError):v.check_output(self.rows,self.base,dict(self.base,runtime_authority=True,remaps=self.rows))
        empty=dict(self.base,frontiers={});v.check_output(self.rows,empty,empty)
        with self.assertRaises(ValueError):v.check_output(self.rows,empty,dict(empty,remaps=[]))


if __name__=='__main__':unittest.main()
