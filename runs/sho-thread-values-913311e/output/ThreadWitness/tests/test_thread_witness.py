"""Static ledger controls only: invented PCs/row strings, no executable bytes or guest operations."""
from hashlib import sha256
from pathlib import Path
import runpy
import unittest


w = runpy.run_path(str(Path(__file__).resolve().parents[1]/'tools/lift/whole/thread_witness.py'))


def row(pc,size,ops,owner,mn,kind,target='',reason=''):
    dst = hex(target) if isinstance(target,int) else target
    return f'{pc:#x}\t{size}\t{ops}\t{owner:#x}\t{mn}\t{kind}\t{dst}\t{reason}\n'.encode()


class FirstCuts(unittest.TestCase):
    def setUp(self):
        # A diamond and an actual ordinary caller. The caller's pending resume is
        # deliberately another guard; a guessed return would incorrectly expose it.
        self.rows = {a[0]:row(*a) for a in (
            (0x100,2,1,0x100,'JNZ','branch',0x114),
            (0x102,5,3,0x100,'CALL','call',0x200),
            (0x107,1,1,0x100,'NOP','stop','','past-return'),
            (0x114,1,1,0x100,'NOP','stop','','other-arm'),
            (0x200,2,1,0x200,'NOP','native'),
            (0x202,6,4,0x200,'CALL','stop','','value'),
            (0x208,1,1,0x200,'NOP','native'),
            (0x209,6,4,0x200,'CALL','stop','','authority'),
            (0x20f,1,3,0x200,'RET','ret'))}

    def project(self,*,on=True,root=0x100,denied=None,parents=None,prior=None):
        return w['walk'](self.rows.get,root,denied or {},(0x202,0x200,{0x102:0x100} if parents is None else parents,on),prior or {})

    def test_only_successor_and_denial_added_no_return_edge(self):
        old,oe,os=self.project(on=False); new,ne,ns=self.project(); s=(0x107,)
        self.assertEqual(os,{(0x202,s):('value',3),(0x114,()):('other-arm',1)})
        self.assertEqual(ns,{(0x209,s):('authority',5),(0x114,()):('other-arm',1)})
        self.assertEqual(new-old,{(0x208,s),(0x209,s)})
        self.assertEqual(ne-oe,{((0x202,s),(0x208,s)),((0x208,s),(0x209,s))})
        self.assertNotIn((0x107,()),new); self.assertNotIn((0x20f,s),new)

    def test_detached_entry_or_changed_parent_blocks_before_resume(self):
        for args,pending in (({'root':0x200},()),({'parents':{0x102:0x88}},(0x107,)),({'parents':{}},(0x107,))):
            with self.subTest(args=args):
                nodes,_,stops=self.project(**args)
                self.assertEqual(stops[0x202,pending][0],'missing-ordinary-parent')
                self.assertNotIn((0x208,pending),nodes)

    def test_checkpoint_applies_before_approved_value(self):
        s=(0x107,); seen,edges,stops=self.project(denied={0x202:'closed'})
        self.assertEqual(stops[0x202,s],('checkpoint:closed',3))
        self.assertNotIn((0x208,s),seen)

    def test_cross_owner_fallthrough_is_not_a_service_return(self):
        self.rows[0x208]=row(0x208,1,1,0x208,'NOP','native')
        with self.assertRaisesRegex(ValueError,'cross-owner'):
            self.project()

    def test_new_or_relabelled_prior_service_not_transparent(self):
        prior_call=row(0x200,2,1,0x200,'CALL','service'); self.rows[0x200]=prior_call
        with self.assertRaisesRegex(ValueError,'unreviewed'):
            self.project()
        self.assertIn((0x209,(0x107,)),self.project(prior={0x200:prior_call})[2])
        with self.assertRaisesRegex(ValueError,'unreviewed'):
            self.project(prior={0x200:row(0x200,2,2,0x200,'CALL','service')})


class Ledgers(unittest.TestCase):
    def test_single_stop_delta_cannot_hide_another_admission(self):
        a=row(0x111,6,4,0x110,'CALL','stop','','one'); b=row(0x121,6,4,0x120,'CALL','stop','','two')
        new=w['to_service'](a); second=w['to_service'](b); header=w['ROW_HEADER']; raw=header+a+b
        sealed=w['change_hash'](raw,[(a,new)])
        self.assertEqual(sealed,sha256(header+new+b).hexdigest())
        self.assertNotEqual(sealed,sha256(header+new+second).hexdigest())
        for bad in (header+b, raw+a):
            with self.assertRaisesRegex(ValueError,'ambiguous'):
                w['change_hash'](bad,[(a,new)])
        with self.assertRaisesRegex(ValueError,'not a stopped'):
            w['to_service'](second)

    def test_catalog_preserves_every_prior_service(self):
        header=b'va\tservice\timport\n'; prior=b'0x300\tprior\tA!x\n'; expected=b'0x200\tvalue\tB!y\n'
        self.assertEqual(w['services'](header+prior,{0x200:('value','B!y')}),sha256(header+expected+prior).hexdigest())
        with self.assertRaisesRegex(ValueError,'already listed'):
            w['services'](header+prior,{0x300:('value','B!y')})
        with self.assertRaisesRegex(ValueError,'order'):
            w['services'](header+prior+prior,{})

    def test_frame_extent_distinguishes_local_and_checked_word_ranges(self):
        regs=('EBX','EBP','ESI','EDI'); f=w['frame_extent'](12,regs,4)
        self.assertEqual(f['local_interval'],[20,32]); self.assertEqual(f['required_relative_span'],[-4,36])
        self.assertEqual(f['saved_at_P_plus'],{'EDI':4,'ESI':8,'EBP':12,'EBX':16})
        for locals_,r,word in ((256,regs,4),(-4,regs,4),(3,regs,4),(12,regs[:-1],4),(12,regs,2)):
            with self.subTest(frame=(locals_,r,word)),self.assertRaises(ValueError):
                w['frame_extent'](locals_,r,word)

    def test_owner_stop_budget_cannot_shift_to_another_function(self):
        header=b'entry_va\tstops\n'; f=b'00000110\t5\n'; g=b'00000210\t3\n'
        self.assertEqual(w['owner_stop_hash'](header+f+g,{0x110:2}),sha256(header+b'00000110\t3\n'+g).hexdigest())
        with self.assertRaisesRegex(ValueError,'invalid owner'):
            w['owner_stop_hash'](header+f+g,{0x210:4})

    def test_switch_jump_never_gains_a_sequential_or_cross_owner_edge(self):
        tabs=b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n0x805\t0x800\t0x800\t0x803\t0x840\t0x0\t0x900\t0x810,0x820\n'
        rows={a[0]:row(*a) for a in ((0x800,3,10,0x800,'CMP','native'),(0x803,2,3,0x800,'JA','branch',0x840),
            (0x805,7,4,0x800,'JMP','switch'),(0x810,1,1,0x800,'NOP','native'),(0x820,1,2,0x800,'NOP','native'),
            (0x840,1,3,0x800,'RET','ret'))}
        self.assertEqual(w['switch_owners'](rows.get,tabs),{'0x805':['0x810','0x820']})
        rows[0x805]=row(0x805,7,4,0x800,'JMP','switch',0x80c)
        with self.assertRaisesRegex(ValueError,'switch fallthrough'):
            w['switch_owners'](rows.get,tabs)
        rows[0x805]=row(0x805,7,4,0x800,'JMP','switch'); rows[0x820]=row(0x820,1,2,0x820,'NOP','native')
        with self.assertRaisesRegex(ValueError,'cross-owner'):
            w['switch_owners'](rows.get,tabs)

    def test_noncanonical_or_extended_approval_is_not_a_subset(self):
        header=b'pc\towner\tresume\tslot\tservice\n'; self.assertFalse(w['approved'](header))
        for data in (header+b'0x100\t0x80\t0x106\t0x400\tvalue\n',header.replace(b'\n',b'\r\n'),header+b'\n'):
            with self.assertRaisesRegex(ValueError,'grant'):
                w['approved'](data)


if __name__=='__main__': unittest.main()
