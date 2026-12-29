"""Synthetic labels/ledger data only. No native/guest instruction execution or IR evaluation."""
import sys
import unittest
import json
import tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools/lift'))
import check_numeric_gate as g
import numeric_gate_records as r
import numeric_gate_successor as succ


class NumericGate(unittest.TestCase):
    def setUp(self):
        self.a=r.Row(0x1080,0x1010,'limits_epsilon');self.b=r.Row(0x1250,0x1210,'floor_value')
        self.rows={x.pc:x for x in (self.a,self.b)}

    def test_tuple_not_slot_grant(self):
        for i,f in enumerate(r.FAMILIES):
            with self.subTest(f=f):
                row=r.Row(0x2100+i*32,0x2000,f);self.assertEqual(r.approval(r.APP+row.manifest()),{row.pc:row})
        a,b=self.a.manifest(),self.b.manifest();raw=r.APP+a+b
        self.assertEqual(r.approval(raw),self.rows);self.assertEqual(r.approval(r.APP),{})
        for bad in (r.APP+b+a,raw+b,raw[:-1],raw.replace(b'0x1080',b'0x01080'),raw.replace(b'\n',b'\r\n'),
                    raw.replace(b'\t0x8a42c8',b'\t0x8a4284'),raw.replace(b'\t0x69521e',b'\t'),raw.replace(b'0x1086',b'0x1085')):
            with self.subTest(bad=bad):
                with self.assertRaises(ValueError):r.approval(bad)
        w=g.Watch({self.a.pc:self.a.family});w.rows[self.a.pc]=self.a
        with self.assertRaises(ValueError):g.select({self.a.pc:r.Row(self.a.pc,0x2000,self.a.family)},w)
        w.hold(self.a.pc,'held route')
        with self.assertRaises(ValueError):g.select({self.a.pc:self.a},w)
        with self.assertRaises(ValueError):g.paired(self.rows,[])

    def test_sites_and_service_rows_are_whole_streams(self):
        a,b=self.a,self.b; extra=b'0x3000\t2\t1\t0x3000\tSYN\tstop\t\toffline:denied\n'
        old=r.SH+a.site()+b.site()+extra;new=r.SH+a.site(True)+b.site(True)+extra
        r.exact_sites(old,new,self.rows);r.exact_sites(old,old,{})
        for bad in (old,new.replace(b'SYN\tstop',b'SYN\tnative'),new.replace(b'0x1010',b'0x1210'),new.replace(b'\t5\t3',b'\t5\t4'),new.replace(b'0x69521e',b'0x69521d'),new+extra,new.replace(extra,b''),new[:-1]):
            with self.assertRaises(ValueError):r.exact_sites(old,bad,self.rows)
        with self.assertRaises(ValueError):r.exact_sites(old+r.SH,new,self.rows)
        prior=b'0x3040\tscalar_other\tFixture!old\n';actual=r.SV+a.service()+b.service()+prior
        r.exact_services(r.SV+prior,actual,self.rows)
        for bad in (actual.replace(b'Fixture!old',b'Fixture!new'),actual.replace(b'limits_epsilon',b'limits_max'),actual+a.service(),actual.replace(b.service(),b'')):
            with self.assertRaises(ValueError):r.exact_services(r.SV+prior,bad,self.rows)

    def test_exact_case_and_explicit_resume(self):
        x=self.a;p=f'case {x.pc:#x}:\n// guest {x.pc:#x} size=6 ops=4 kind='.encode();header=b'separate unrelated fixture\n'
        old=header+p+f'stop\nreturn stop({x.pc:#x},"CALL","{x.reason}"); // inert nodes\n'.encode()
        new=header+p+f'service\nlocal_call(m,{x.pc:#x},Service::{x.family});\n'.encode()
        seq=f'case {x.resume:#x}:\ntail'.encode();last=b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n';explicit=f'return {{{x.owner:#x},{x.resume:#x}}};\n'.encode()
        r.exact_band(old+seq,new+seq,[x]);r.exact_band(old+last,new+explicit+last,[x])
        for bad in (new+last,new+explicit+last+b'bonus',new+explicit.replace(b'0x1010',b'0x1020')+last,new.replace(b'limits_epsilon',b'limits_max')+explicit+last,new[len(header):]+explicit+last):
            with self.assertRaises(ValueError):r.exact_band(old+last,bad,[x])

    def test_owner_tally_uses_affected_owners_only(self):
        a=self.a;hdr=r.FH+b'\tinstructions\tops\tstops\n';owner=b'00001010\tfixture\t0\tTEST\t32\t00001010-0000102f\t10\t12\t';other=owner.replace(b'1010',b'3000').replace(b'102f',b'301f')
        before=hdr+owner+b'1\n'+other+b'4\n';after=hdr+owner+b'0\n'+other+b'4\n'
        self.assertEqual(r.exact_functions(before,after,{a.pc:a}),1)
        for bad in (before,after.replace(b'fixture',b'handler'),after.replace(b'12\t0',b'13\t0'),after.replace(b'\t4\n',b'\t3\n')):
            with self.assertRaises(ValueError):r.exact_functions(before,bad,{a.pc:a})

    def test_successor_does_not_replace_control_or_guards(self):
        src=b'0x1010\t2\t4\t0x1000\tFSYN\tstop\t\tinstruction:FSYN\n';lower=src.replace(b'stop\t\tinstruction:FSYN',b'native\t\t')
        r.successor_site(src,lower);r.successor_site(self.b.site(),self.b.site(True))  # inventory later separately forbids numeric services at baseline
        for left,right in ((src,lower.replace(b'0x1000',b'0x999')),(src.replace(b'instruction:FSYN',b'offline:held'),lower),
                           (src.replace(b'FSYN\t',b'JMP\t'),lower.replace(b'FSYN\t',b'JMP\t')),(src,lower.replace(b'native',b'call')),
                           (src,lower.replace(b'2\t4',b'2\t3'))):
            with self.assertRaises(ValueError):r.successor_site(left,right)
        pre=b'#include "service.hpp"\nnamespace whole {\nstd::span<const StorageRule> storage_rules() noexcept {\n    static constexpr StorageRule rules[] = {\n';old=b'        {0x10u,0x40u,Service::allocate_new},\n';extra=b'        {0x20u,0x0u,Service::release_array},\n';tail=b'    };\n    return rules;\n}\noriginal protected edges: A -> B -> return R\n';services={32:b'0x20\trelease_array\tFixture!free\n'}
        a=pre+old+tail;b=pre+old+extra+tail;g.successor_program(a,b,services)
        for bad in (b.replace(b'0x40u',b'0x44u'),b.replace(b'return R',b'return X'),b.replace(b'release_array',b'release_new'),b.replace(extra,b'new_control();\n'+extra)):
            with self.assertRaises(ValueError):g.successor_program(a,bad,services)

    def test_successor_symbol_roster_and_exact_case_insertion(self):
        earlier=b'op_FIX_A_0000000011111111';added=b'op_FIX_B_0000000022222222';fn=b'fn_00001200\n';old=fn+earlier+b'\n';after=old+added+b'\n'
        self.assertEqual(succ.symbols(old,after,{b'FIX_B'}),{added})
        for bad in (after.replace(fn,b''),after+added+b'\n',after.replace(earlier,b'op_OTHER_1111111122222222'),after.replace(added,added.replace(b'FIX_B',b'WRONG')),after.replace(fn,b'part_00001200\n')):
            with self.assertRaises(ValueError):succ.symbols(old,bad,{b'FIX_B'})
        oldop=b'old-header\nvoid '+earlier+b'(Client& m,u32 pc) {\n    invented();\n}\n}\n';newop=oldop[:-2]+b'void '+added+b'(Client& m,u32 pc) {\n    more();\n}\n}\n'
        self.assertEqual(succ.remove_new(newop,succ.DEF,{added}),(oldop,{added}));self.assertNotEqual(succ.remove_new(newop.replace(b'invented',b'other'),succ.DEF,{added})[0],oldop)
        pc=0x1220;site=b'0x1220\t2\t1\t0x1200\tFIX_B\tstop\t\tinstruction:FIX_B\n';bound=site.replace(b'stop\t\tinstruction:FIX_B',b'native\t\t');prefix=b'case 0x1220:\n// guest 0x1220 size=2 ops=1 kind=';tail=b'case 0x1222:\nunchanged\n';oldbody=prefix+b'stop\nreturn stop(0x1220,"FIX_B","instruction:FIX_B"); // data\n'+tail
        decl=b'void '+added+b'(Client& m,u32 pc);\n';newbody=decl+prefix+b'native\n'+added+b'(m,0x1220);\n'+tail
        args=({pc:(site,bound)},{},{earlier,added});self.assertEqual(succ.changed_band(oldbody,newbody,*args),{added})
        for bad in (newbody.replace(b'(m,0x1220)',b'(m,0x1222)'),newbody.replace(b'unchanged',b'new exit'),newbody.replace(added,earlier),newbody[len(decl):],newbody+decl):
            with self.assertRaises(ValueError):succ.changed_band(oldbody,bad,*args)

    def test_foreign_resume_alias_and_known_typed_self_annotation(self):
        a=self.a;w=g.Watch({a.pc:a.family});w.rows[a.pc]=a;w.span(a.pc,a.pc,a.resume+2)
        w.arrival(a.pc,a.resume,'resume',own=True);w.arrival(0x15,a.pc+1,'relative',inside=True)
        self.assertFalse(w.holds[a.pc]);self.assertTrue(w.notes[a.pc]);w.arrival(0x90,a.resume,'resume',own=True)
        self.assertIn('arrival:resume',w.holds[a.pc]);w.arrival(0x80,a.pc+2,'absolute')
        self.assertIn('arrival:absolute',w.holds[a.pc]);args=[['const',0x10,4]];reg=['register',0x10ac,4]
        self.assertTrue(g.local_fip(0x10,'FX','COPY',reg,args));self.assertFalse(g.local_fip(0x11,'FX','COPY',reg,args))
        self.assertFalse(g.local_fip(0x10,'FX','COPY',['register',0x10a8,4],args));self.assertFalse(g.local_fip(0x10,'FX','STORE',reg,args))
        w2=g.Watch({a.pc:a.family});w2.rows[a.pc]=a;w2.span(a.pc,a.pc-4,a.resume);w2.prefix[a.pc]=(a.pc-4,a.pc);w2.first_branches[a.pc].add((a.pc-20,a.pc-4))
        w2.arrival(a.pc-20,a.pc-4,'ledger-target');self.assertFalse(w2.holds[a.pc]);w2.arrival(a.pc-20,a.pc-3,'ledger-target');self.assertTrue(w2.holds[a.pc])

    def test_postflight_two_new_bindings_retains_all_other_files(self):
        # Tiny inert fixture, including a rehashed unrelated file mutation. No build, no PE, no IR.
        a,b=self.a,self.b;sh0=r.SH+a.site()+b.site();sh1=r.SH+a.site(True)+b.site(True)
        fh=r.FH+b'\tinstructions\tops\tstops\n';owners=b''.join((f'{x.owner:08x}\tfixture\t0\tSYN\t128\t{x.owner:08x}-{x.owner+127:08x}\t15\t61\t1\n').encode() for x in (a,b));f0=fh+owners;f1=fh+owners.replace(b'\t61\t1\n',b'\t61\t0\n')
        fband='bands/00000000.cpp';before=bytearray();after=bytearray()
        for x in (a,b):
            _,_,_,n,k=x.spec;prefix=f'case {x.pc:#x}:\n// guest {x.pc:#x} size={n} ops={k} kind='.encode();next_line=f'case {x.resume:#x}:\nfixture\n'.encode()
            before+=prefix+f'stop\nreturn stop({x.pc:#x},"CALL","{x.reason}"); // literal data only\n'.encode()+next_line
            after+=prefix+f'service\nlocal_call(m,{x.pc:#x},Service::{x.family});\n'.encode()+next_line
        old_stats={'kinds':{'service':3,'stop':4},'local_effects':3,'functions_with_stops':3,'stops':{a.reason:1,b.reason:3}}
        new_stats={'kinds':{'service':5,'stop':2},'local_effects':5,'functions_with_stops':1,'stops':{b.reason:2}}
        def files(site,svc,func,band,stats):return {'sites.tsv':site,'services.tsv':svc,'functions.tsv':func,fband:band,'program.json':json.dumps(stats).encode(),'program.cpp':b'fixed calling and frame convention','link_symbols.txt':b'fixed operation symbols\n'}
        def emit(base,entries):
            compiler={g.W22+'/indexed/'+g.NAME+'.widths':r.WIDTHS};cat={'space':'synthetic','inputs':{'client':r.IMAGE,'functions':r.OWNER,'listing':r.LISTING,'policy':r.POLICY,'compiler':compiler},'files':{k:r.digest(v) for k,v in entries.items()}}
            for k,v in entries.items():
                path=base/k;path.parent.mkdir(parents=True,exist_ok=True);path.write_bytes(v)
            (base/'generated.json').write_bytes(json.dumps(cat).encode());return cat
        with tempfile.TemporaryDirectory() as tmp:
            left,right=Path(tmp)/'base',Path(tmp)/'candidate';cat=emit(left,files(sh0,r.SV,f0,before,old_stats));new=files(sh1,r.SV+a.service()+b.service(),f1,after,new_stats);emit(right,new)
            args=(left,cat,right,self.rows,sh0,r.SV,f0);self.assertEqual(g.post(*args)['closed_owners'],2)
            for key,v in [('program.cpp',b'forged frame edge'),('link_symbols.txt',b'extra operation\n'),('sites.tsv',sh1+b'bonus\n'),('services.tsv',new['services.tsv']+a.service()),(fband,after+b'new local call'),('program.json',json.dumps(old_stats).encode())]:
                with self.subTest(key=key):
                    emit(right,new|{key:v})
                    with self.assertRaises(ValueError):g.post(*args)
            emit(right,new);(right/'shadow.cpp').write_bytes(b'data')
            with self.assertRaises(ValueError):g.post(*args)

    def test_matched_returns_do_not_cross_calls_or_held_callbacks(self):
        # Invented structural graph. 2/3 are stopped potential services. The dormant root at 1
        # becomes structurally returnable ONLY if both resume. No ordinary edge dispatches that root.
        g1=g.Graph(0,80);g1.next[1]=1;g1.rets.update((4,12,22));g1.next[10]=1;g1.next[11]=1;g1.calls.add(10);g1.direct[10]=30;g1.direct[20]=22
        g1.calls.add(30);g1.direct[30]=30;g1.next[30]=1;g1.rets.add(31)
        base=g1.returning({});partial=g1.returning({2:1});full=g1.returning({2:1,3:1})
        self.assertFalse(base(1));self.assertFalse(partial(1));self.assertTrue(full(1));self.assertFalse(full(30));self.assertFalse(full(10))
        reachable=g1.paths({10,20},{2:1,3:1},full);self.assertEqual(set(reachable),{10,20,22,30});self.assertNotIn(1,reachable)
        broad=g1.paths({10},{},lambda _:True);self.assertIn(11,broad);self.assertNotIn(11,reachable)
        self.assertEqual(set(g1.paths({1},{},base)),{1,2});self.assertEqual(set(g1.paths({1},{2:1,3:1},full)),{1,2,3,4})


if __name__=='__main__':unittest.main()
