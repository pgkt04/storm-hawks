"""Wholly invented metadata fixtures. No target image, game operations, candidate import or filesystem writes."""
from pathlib import Path
import sys
import subprocess
import unittest

# Only this worker's own verifier; no repository module or candidate source is imported.
sys.path.insert(0,str(Path(__file__).resolve().parent))
import layout as L

class Memory:
    def __init__(self, tree, path=''):
        self.tree=tree; self.path=path
    def __truediv__(self,name):
        return Memory(self.tree, str(name))
    def read_bytes(self):
        return self.tree[self.path]

class Controls(unittest.TestCase):
    def test_approval_is_not_the_name_or_the_digest(self):
        first=['0x34','comet','0x80','0xd0','0x20','00000020-00000022;00000034-00000035']
        last=['0x58','nebula','0x94','0xd4','0x40','00000040-00000041;00000058-00000059']
        pool={0x34:first,0x58:last}
        def use(rows,holds=()):return L.selected(L.pack(L.AH, rows),pool,holds)
        self.assertEqual(use([]),set());self.assertEqual(use([last]),{0x58});self.assertEqual(use([first,last]),{0x34,0x58})
        for i,new in enumerate(['0x20','nebula','0x81','0xd4','0x21','00000020-00000035']):
            row=list(first);row[i]=new
            with self.subTest(field=i),self.assertRaisesRegex(ValueError,'inexact approval'):use([row])
        for rows,holds in [([first],[0x34]),([last,first],[]),([first,first],[])]:
            with self.assertRaisesRegex(ValueError,'approval'):use(rows,holds)
        data=L.pack(L.AH,[first]);alter=data.replace(b'0x34\tcomet',b'0x034\tcomet')
        with self.assertRaisesRegex(ValueError,'approval'):L.selected(alter,pool,set())
        with self.assertRaisesRegex(ValueError,'framing'):L.selected(data.replace(b'\n',b'\r\n'),pool,set())
        with self.assertRaisesRegex(ValueError,'differs'):L.pinned(Memory({'':alter}),L.digest(data))
        self.assertEqual(L.pinned(Memory({'':alter}),L.digest(alter)),alter)
        with self.assertRaisesRegex(ValueError,'approval'):L.selected(alter,pool,set())  # authentic hash, still wrong row

    def test_nonminimum_entry_and_gap_preservation(self):
        e=0x34;body={0x20:(1,2,'X','native',None,''),0x21:(1,0,'RET','ret',None,''),0x34:(2,1,'JMP','branch',0x20,'')}
        self.assertEqual(L.candidate_body(e,body),[[0x20,0x22],[0x34,0x36]])
        with self.assertRaisesRegex(ValueError,'disconnected'):L.candidate_body(e,dict(body)|{0x29:(1,0,'RET','ret',None,'')})
        with self.assertRaisesRegex(ValueError,'not an instruction start'):L.candidate_body(e,dict(body)|{e:(2,1,'JMP','branch',0x23,'')})
        blocks=[(0x20,0x22,0,'orphan_00000020'),(0x34,0x36,0,'orphan_00000034')]
        ps,sh=L.block_project(blocks,{e:body},{e})
        self.assertEqual(ps,[(0x20,0x22,0x34,'part_00000020'),(0x34,0x36,0x34,'fn_00000034')]);self.assertEqual(dict(sh),{0:[(0x20,1),(0x34,1)]})
        with self.assertRaisesRegex(ValueError,'partial old block'):L.block_project([(0x20,0x25,0,'orphan_00000020'),blocks[1]],{e:body},{e})
        raw=b'00000034\tFUN_00000034\t0\tDEFAULT\t4\t00000020-00000021;00000034-00000035\n'; rows=L.owner_table(L.pack(L.FH,[])+raw,L.FH)
        self.assertEqual(L.intervals(rows),[(0x20,0x22,0x34),(0x34,0x36,0x34)])
        with self.assertRaisesRegex(ValueError,'overlap'):L.intervals(rows|{0x21:['00000021','Y','0','DEFAULT','1','00000021-00000021']})

    def test_contiguous_lower_component_is_still_not_fn(self):
        e=0x92;body={0x90:(1,1,'X','native',None,''),0x91:(1,1,'RET','ret',None,''),0x92:(1,1,'JMP','branch',0x90,'')};blocks=[(0x90,0x93,0,'orphan_00000090')]
        ps,sh=L.block_project(blocks,{e:body},{e})
        self.assertEqual(ps,[(0x90,0x92,e,'part_00000090'),(0x92,0x93,e,'fn_00000092')]);self.assertEqual(sh[0],[(0x90,1),(0x92,6)])
        with self.assertRaisesRegex(ValueError,'displaces'):L.block_project([(0x90,0x93,0x90,'fn_00000090')],{e:body},{e})
        with self.assertRaisesRegex(ValueError,'conflicting'):L.block_project(blocks,{e:body,0x90:body},{e,0x90})

    def test_case_links_not_nearest_entry(self):
        sec={b'.data':(0x80,0x90,0,0)}; bs=[(0x20,0x21,0,'orphan_00000020'),(0x34,0x35,0,'orphan_00000034')];pb=[(0x20,0x21,0x34,'part_00000020'),(0x34,0x35,0x34,'fn_00000034')]
        p={0x34:['00000034','FUN_00000034','0','DEFAULT','2','00000020-00000020;00000034-00000034']};bname='bands/00000000.cpp'
        labels=[dict(target=hex(pc),role=kind,source=source) for pc,kind,source in [(0x34,'method','exports'),(0x34,'slot','slots'),(0x20,'getter','members'),(0x26,'method','members'),(0x81,'type','exports')]]
        before={x[0]:(x[3],bname,n) for x,n in zip(bs,[11,17])};after={x[0]:(x[3],bname,n) for x,n in zip(pb,[12,19])};args=(bs,pb,{},p,[(0x21,0x34)],sec)
        r=L.label_join(labels,before,after,*args);self.assertEqual(len(r),4);self.assertEqual([r[int(l['target'],16),l['role']=='type'][5] for l in labels],['entry','entry','interior','gap','data']);self.assertEqual(r[0x20,False][6:10],['0x34','part_00000020',bname,12])
        with self.assertRaisesRegex(ValueError,'owner/physical mismatch'):L.label_join(labels,before,after|{0x20:('fn_00000020',bname,12)},*args)
        with self.assertRaisesRegex(ValueError,'expected exact case'):L.label_join(labels,{0x34:before[0x34]},after,*args)
        with self.assertRaisesRegex(ValueError,'type collides'):L.label_join([dict(target='0x20',role='type')],before,after,*args)

    def test_structural_site_census_and_reclassification(self):
        # Small hand-written site ledger; no executable bytes or operations. Two rows are adjacent without padding.
        raw=L.SH+b'0x21\t1\t2\t\tCALL\tstop\t0x80\tcall-unowned-resume\n0x22\t1\t1\t\tRET\tret\t\t\n0x2f\t1\t1\t\tJMP\tbranch\t0x21\t\n'
        new=raw.replace(b'\t\tCALL\tstop',b'\t0x2f\tCALL\tcall').replace(b'\tcall-unowned-resume\n',b'\t\n').replace(b'\t\tRET',b'\t0x2f\tRET').replace(b'\t\tJMP',b'\t0x2f\tJMP');bs={0x2f:{0x21:(1,2,'CALL','stop',0x80,'call-unowned-resume'),0x22:(1,1,'RET','ret',None,''),0x2f:(1,1,'JMP','branch',0x21,'')}}
        self.assertEqual(L.project_site_digest(raw,bs,{0x2f}),L.digest(new));self.assertEqual(L.project_site_digest(raw,bs,set()),L.digest(raw))
        _,_,_,edges,totals,holes=L.census_sites(raw,set(),{});self.assertEqual((edges,dict(totals),holes),([],{0:[3,4,1,3]},[(0x23,0x2f)]))
        with self.assertRaisesRegex(ValueError,'crosses'):L.census_sites(raw,set(),{0x21:['00000021','old','0','DEFAULT','1','00000021-00000021']})

    def test_band_coordinates_and_counterfeit_case(self):
        name='bands/00000000.cpp';prefix=b'Transfer orphan_0000009a([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n';case=b'case 0x9a:\n// guest 0x9a size=1 ops=1 kind=native\nopaque\n'; raw=b'one\ntwo\n'+prefix+case+b'done\n'; info={0x9a:(1,1,0,'native')};blocks=[(0x9a,0x9b,0,'orphan_0000009a')]
        def get(blob):return L.band_links(Memory({name:blob}),{name:L.digest(blob)},info,blocks)
        self.assertEqual(get(raw),{0x9a:('orphan_0000009a',name,5)})
        for corrupt in [raw.replace(b'size=1',b'size=2'),raw+case,raw.replace(b'switch(pc)',b'switch(other)'),raw.replace(b'case 0x9a:',b'case 0x99:')]:
            with self.subTest(corruption=corrupt),self.assertRaises(ValueError):get(corrupt)

    def test_exact_text_fingerprints_without_compilation(self):
        # Tokens and addresses are fabricated and the statement tails stay opaque throughout.
        band='bands/00000000.cpp';rows={0x91:(1,1,'CALL','stop',0x32,'call-unowned-resume'),0x92:(1,1,'RET','ret',None,''),0x96:(1,1,'JMP','branch',0x91,'')};bs=[(0x91,0x93,0,'orphan_00000091'),(0x96,0x97,0,'orphan_00000096')];e=0x96
        pbs,_=L.block_project(bs,{e:rows},{e});oldedges=[(0x60,0x79,0x61,',FrameAction::invented,1,0x72,0x73')];newedges=[(0x91,0x32,0x92,'')]
        def form(new):
            pair=pbs if new else bs
            def start(sym):return (b'// FUN_00000096 (entry 0x96)\n' if new else b'')+f'Transfer {sym}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'.encode()
            marker=lambda pc,kind:f'case {pc:#x}:\n// guest {pc:#x} size=1 ops=1 kind={kind}\n'.encode()
            text=start(pair[0][3])+marker(0x91,'call' if new else 'stop')+(b'return call(m,0x96,0x91,0x32,0x92);\n' if new else b'return stop(0x91,"CALL","call-unowned-resume"); // invented\n')+marker(0x92,'ret')+b'opaque\n'
            text+=start(pair[1][3])+marker(0x96,'branch')+(b'return branch(0x96,0x91,0x97,opaque);\n' if new else b'return branch(0x0,0x91,0x97,opaque);\n')
            program=b'opaque declarations:\n'+b''.join(f'Transfer {s}(Client&,u32);\n'.encode() for _,_,_,s in pair)+b'static constinit const Block blocks[] = {\n'+b''.join(f'{{{a:#x},{z:#x},{o:#x},&{s}}},\n'.encode() for a,z,o,s in pair)+b'};\n'
            edges=oldedges+newedges if new else oldedges
            program+=f'static constinit const std::array<CallEdge,{len(edges)}> edges{{{{\n'.encode()+b''.join(f'{{{a:#x},{t:#x},{r:#x}{frame}}},\n'.encode() for a,t,r,frame in edges)+b'}};\ninert end\n'
            return {band:text,'program.cpp':program,'link_symbols.txt':b''.join(s.encode()+b'\n' for _,_,_,s in pair)+b'unchanged-kernel\n'}
        cold=form(False);wanted=form(True)
        def hashes(data):return {k:L.digest(v) for k,v in data.items()}
        def check(data):return L.source_seals(Memory(data),hashes(data),{e:rows},{e},bs,pbs,oldedges,newedges)
        self.assertEqual(check(cold),hashes(wanted))
        for wrong in [cold[band].replace(b'branch(0x0,0x91',b'branch(0x0,0x92'),cold[band].replace(b'0x97,opaque',b'0x99,opaque'),cold[band].replace(b'kind=stop',b'kind=call'),cold[band].replace(b'"call-unowned-resume"',b'"other"')]:
            with self.assertRaises(ValueError):check(cold|{band:wrong})
        self.assertNotEqual(check(cold)['program.cpp'],L.digest(wanted['program.cpp'].replace(b'FrameAction::invented',b'FrameAction::other')))

    def test_cli_refuses_before_reading_inputs(self):
        # All path arguments are invented; rejected parameter combinations never try to open them.
        cli=[sys.executable,'-I','-B',str(Path(L.__file__)), '--root',str(Path(__file__).parent),'--baseline','fictional-cold','--approved','fictional-selection','--approved-sha','0'*64,'--baseline-sha',L.S,'--baseline-catalog-sha',L.C,'--baseline-index-sha',L.I]
        for args,message in [(cli[:-1]+['0'*64],'wrong W38 controls'),(cli+['--post','fictional-post'],'inseparable'),(cli+['--owners','fictional-owners','--owners-sha','0'*64],'inseparable'),(cli+['--emit','one','--verify','two'],'not allowed')]:
            result=subprocess.run(args,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,timeout=10,check=False)
            self.assertNotEqual(result.returncode,0); self.assertIn(message,result.stderr)
    def test_preserved_frames_and_byte_provenance(self):
        raw=b'static constinit const Block blocks[] = {\n{0x10,0x15,0x16,&part_00000010},\n{0x16,0x18,0x16,&fn_00000016},\n};\nstatic constinit const std::array<CallEdge,2> edges{{\n{0x12,0x39,0x13,FrameAction::fiction,1,0x39,0x3a},\n{0x16,0x39,0x17},\n}};\nopaque\n'
        blocks,edges=L.extract_program(raw);self.assertEqual(blocks[0],(0x10,0x15,0x16,'part_00000010'));self.assertEqual(edges[0],(0x12,0x39,0x13,',FrameAction::fiction,1,0x39,0x3a'))
        for corruption in [raw.replace(b'part_00000010',b'fn_00000010'),raw.replace(b'0x16,0x39,0x17',b'0x12,0x39,0x17'),raw.replace(b'CallEdge,2',b'CallEdge,3')]:
            with self.assertRaises(ValueError):L.extract_program(corruption)
        with self.assertRaisesRegex(ValueError,'overlapping'):L.splice_digest(b'abcdef',[(1,4,b'X'),(3,4,b'Z')])
        with self.assertRaisesRegex(ValueError,'duplicate JSON'):L.unambiguous_json(b'{"files":{"site":"A","site":"B"}}')

if __name__=='__main__':unittest.main(verbosity=2)
