"""Invented static graph/ledger fixtures only. No PE, listing or target operations."""
import runpy
from pathlib import Path
from types import SimpleNamespace
import unittest

API = runpy.run_path(str(Path(__file__).resolve().parents[1]/'tools/lift/check_switch_roles.py'))
Graph, Shape = API['Graph'], API['Shape']
LO, HI = 0x1000,0x2000


def fixture():
    g=Graph(LO,HI)
    def site(a,owner,n=1):
        g.size[a-LO]=n
        for i in range(n): g.owner[a+i-LO]=owner
        g.starts.add(owner)
    def sw(pc,owner,table,cases,default):
        s=Shape(pc,owner,pc-5,pc-2,default,0,table,tuple(cases)); g.shapes[pc]=s; g.extra[pc]=tuple(dict.fromkeys(cases))
        for a,n in ((owner,1),(pc-5,3),(pc-2,2),(pc,7)): site(a,owner,n)
        g.fall[pc-5-LO]=3; g.fall[pc-2-LO]=2; g.edge[pc-2]=default
        g.existing[default].append(pc-2); g.reason[pc]='indirect-or-local-branch'
        for a in (*cases,default): site(a,owner); g.reason[a]='prior-stop'
        return s
    return g,site,sw


def pointers(*triples):
    return SimpleNamespace(pointers=lambda:iter(triples))


class SwitchRolesTests(unittest.TestCase):
    def test_exact_words_only_no_alias_waiver(self):
        g,site,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140,0x1130),0x1150)
        site(0x1234,0x1200)
        obs=[('.text',s.pc+3,s.table)]+[('.text',s.table+4*i,a) for i,a in enumerate(s.cases)]
        API['pointer_screen'](g,pointers(*obs))
        self.assertFalse(g.issues[s.pc]); self.assertFalse(g.roots)
        guards,direct,words,_,_=API['pointer_screen'](g,pointers(('.text',0x1913,0x1130),('.rdata',0x1a03,s.ja+1),('.text',0x195a,0x1234)))
        self.assertIn('extra-address-word',g.issues[s.pc]); self.assertEqual(len(words[s.pc]),2)
        self.assertIn('address-taken-site',g.roots[0x1234]); self.assertEqual(guards[s.ja+1],{s.pc}); self.assertFalse(direct)

    def test_foreign_target_and_stopped_transfer_guard_ingress(self):
        g,site,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150)
        site(0x1200,0x1200); g.existing[s.ja+1].append(0x1200); g.existing[s.cases[0]].append(0x1200)
        API['pointer_screen'](g,pointers()); self.assertEqual(g.issues[s.pc],{'foreign-direct-interior-arrival','direct-guard-or-table-arrival'})

    def test_projected_transitive_orphan_arrival(self):
        g,site,sw=fixture(); a=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150); b=sw(0x1175,0x1100,0x1830,(0x1180,0x1190),0x11a0)
        g.roots[a.cmp].add('orphan-target-or-call-resume'); g.edge[0x1130]=b.cmp
        before=g.reach(g.roots,{}); after=g.reach(g.roots,g.extra)
        self.assertIsNone(API['trace'](g,before,b.pc)); self.assertEqual(API['trace'](g,after,b.pc),[a.cmp,a.ja,a.pc,0x1130,b.cmp,b.ja,b.pc])
        with self.assertRaisesRegex(ValueError,'new reach'): API['replay'](g,{a.pc:a,b.pc:b})

    def test_disconnected_orphan_not_callable(self):
        g,site,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150)
        site(0x1110,0x1100); g.reason[0x1110]='prior-stop'; g.roots[0x1110].add('orphan-target-or-call-resume')
        reports,_=API['census'](g,pointers()); self.assertEqual(reports[s.pc]['reasons'],[])
        self.assertTrue(API['replay'](g,{s.pc:s})['root_reach_equal'])
        g.edge[0x1110]=s.cmp; del g.reason[0x1110]
        with self.assertRaisesRegex(ValueError,'new reach'): API['replay'](g,{s.pc:s})

    def test_case_to_guard_via_unprotected_preguard_and_backedge(self):
        g,site,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150)
        site(0x1110,0x1100); site(0x1160,0x1100); g.edge[0x1130]=0x1160; g.edge[0x1160]=0x1110; g.edge[0x1110]=s.cmp
        hits,_=g.case_audit(s,g.extra,{s.cmp:{s.pc}})
        self.assertEqual(hits['case-to-preguard']['path'],['0x1130','0x1160','0x1110'])
        self.assertEqual(hits['case-path-local-backedge']['labels'],['edge-to:0x1110'])

    def test_projection_cannot_reach_service_through_call_in_another_owner(self):
        g,site,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150)
        site(0x1200,0x1200); site(0x1201,0x1200); g.edge[0x1130]=0x1200; g.calls.add(0x1130); g.fall[0x1200-LO]=1
        g.role(0x1201,'private-service-setup')
        hits,_=g.case_audit(s,g.extra,{})
        self.assertEqual(hits['case-to-role'],{'path':['0x1130','0x1200'],'labels':['private-service-setup']})

    def test_matched_continuation_and_recursive_tail(self):
        g,site,_=fixture()
        for a,o in ((0x1100,0x1100),(0x1101,0x1100),(0x1200,0x1200),(0x1201,0x1200),(0x1300,0x1300),(0x1400,0x1400),(0x1401,0x1400),(0x1500,0x1500)):
            site(a,o)
        for q in (0x1100,0x1200):
            g.calls.add(q); g.edge[q]=0x1300; g.fall[q-LO]=1
        g.reason[0x1101]='prior-stop'; g.reason[0x1201]='ret'; g.reason[0x1300]='ret'
        g.calls.add(0x1400); g.edge[0x1400]=0x1100; g.fall[0x1400-LO]=1; g.reason[0x1401]='ret'
        g.edge[0x1500]=0x1500
        r=g.returns({},*g.reverse_edges()); self.assertEqual([r[q-LO] for q in (0x1100,0x1200,0x1400,0x1500)],[0,1,0,0])
        r=g.returns({0x1101:(0x1201,)},*g.reverse_edges()); self.assertEqual([r[q-LO] for q in (0x1100,0x1400,0x1500)],[1,1,0])

    def test_outward_caller_levels_require_return_of_own_resume(self):
        g,site,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150)
        for p,o in ((0x1200,0x1200),(0x1201,0x1200),(0x1250,0x1250),(0x1300,0x1300),(0x1301,0x1300),(0x1400,0x1400),(0x1401,0x1400)):
            site(p,o)
        g.direct_calls[s.owner]=[(0x1200,0x1200,0x1201)]; g.jumps[0x1200]=[(0x1250,0x1250)]
        g.direct_calls[0x1250]=[(0x1300,0x1300,0x1301)]; g.direct_calls[0x1300]=[(0x1400,0x1400,0x1401)]
        g.role(0x1401,'outer-private',False); g.reason[0x1201]='ret'; g.reason[0x1301]='prior-stop'
        r=g.returns({},*g.reverse_edges()); self.assertEqual(g.outward(s,{},r),({},None))
        g.reason[s.cases[0]]='ret'; r=g.returns({},*g.reverse_edges()); self.assertEqual(g.outward(s,{},r),({0x1200:0x1201,0x1300:0x1301},None))
        g.reason[0x1301]='ret'; r=g.returns({},*g.reverse_edges()); callers,hit=g.outward(s,{},r)
        self.assertEqual(callers[0x1400],0x1401); self.assertEqual(hit,{'path':['0x1401'],'roles':['outer-private']})

    def test_protected_direct_caller_quarantine(self):
        g,site,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150)
        site(0x1200,0x1200); site(0x1201,0x1200); g.direct_calls[s.owner]=[(0x1200,0x1200,0x1201)]; g.role(0x1201,'handler-installer')
        reports,_=API['census'](g,pointers()); self.assertIn('protected-direct-caller',reports[s.pc]['reasons'])

    def test_canonical_selected_subset(self):
        g,_,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140,0x1130),0x1150); header=API['HEAD']; reports={s.pc:{'reasons':[]}}
        self.assertEqual(API['approved'](header+s.row(),reports,g.shapes),{s.pc:s})
        for bad in (header,header+s.row()+s.row(),header+s.row().replace(b'0x1140,0x1130',b'0x1130,0x1140'),header+s.row().replace(b'\n',b'\r\n')):
            with self.subTest(bad=bad),self.assertRaises(ValueError): API['approved'](bad,reports,g.shapes)
        reports[s.pc]['reasons']=['sealed-window']
        with self.assertRaisesRegex(ValueError,'vetoed'): API['approved'](header+s.row(),reports,g.shapes)

    def test_precise_post_rows_and_function_count(self):
        g,_,sw=fixture(); s=sw(0x1125,0x1100,0x1800,(0x1130,0x1140),0x1150); allow={s.pc:s}
        before=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n0x1125\t7\t2\t0x1100\tJMP\tstop\t\tindirect-or-local-branch\n0x1130\t1\t1\t0x1100\tCALL\tstop\t\tprior-stop\n'
        after=before.replace(b'stop\t\tindirect-or-local-branch',b'switch\t\t')
        API['compare_rows'](before,after,allow)
        for bad in (before,after.replace(b'switch\t\t',b'switch\t0x1130\t'),after.replace(b'prior-stop',b'import'),after+after):
            with self.subTest(bad=bad),self.assertRaises(ValueError): API['compare_rows'](before,bad,allow)
        old=b'entry\tstops\n0x1100\t2\n0x1200\t2\n'; new=b'entry\tstops\n0x1100\t1\n0x1200\t2\n'
        API['compare_functions'](old,new,allow)
        for bad in (old,new.replace(b'0x1200\t2',b'0x1200\t1')):
            with self.subTest(bad=bad),self.assertRaises(ValueError): API['compare_functions'](old,bad,allow)


if __name__=='__main__': unittest.main()
