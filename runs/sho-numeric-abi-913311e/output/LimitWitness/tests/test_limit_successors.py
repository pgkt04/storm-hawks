"""Synthetic structural counterexamples. No guest operations run."""
from copy import deepcopy
from dataclasses import replace
from pathlib import Path
from types import SimpleNamespace
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools/lift/whole'))
import check_limit_successors as w


OWNER = 0x7000
REG = lambda off,n: ['register',off,n]
CONST = lambda val,n: ['const',val,n]
TMP = lambda off,n: ['unique',off,n]


def inst(pc, form='NOP', ops=(), raw=b'\x90', widths=b''):
    return w.Insn(pc,len(raw),form,list(ops),widths,raw,OWNER)


def site(i, kind='native', target=None, reason=''):
    return w.Site(i.size,len(i.ops),i.owner,i.form,kind,target,reason)


def graph(rows, roles):
    insns = {r.pc:r for r in rows}; sites = {p:site(r,*roles.get(p,())) for p,r in insns.items()}
    return w.dependency_frontier(min(insns),OWNER,insns,sites)


class LimitsIdentity(unittest.TestCase):
    def test_subsets_are_per_tuple_not_per_symbol_or_ctor(self):
        raw = b'0x898cb1\t0x898cb0\t0x898cb7\t\t0x8a4284\tlimits_max\n'
        self.assertEqual(w.select(w.HEADER+raw),{0x898cb1})
        self.assertEqual(w.select(w.HEADER),set())
        for bad in (raw+raw, raw.replace(b'cb1',b'cb2'), raw.replace(b'cb0',b'ce0'),
                    raw.replace(b'cb7',b'cba'), raw.replace(b'\t\t',b'\t0x8a4284\t'),
                    raw.replace(b'0x8a4284',b'0x8a42c8'), raw.replace(b'limits_max',b'ceil_value'),
                    raw.replace(b'0x898cb1',b'0x0898cb1'), raw.replace(b'\n',b'\r\n'),
                    b'0x898cb2\t0x898cb0\t0x898cb8\t\t0x8a45ac\tceil_value\n',
                    b'0x598b75\t0x598680\t0x598b7a\t0x69521e\t0x8a45f8\tfloor_value\n'):
            with self.subTest(bad=bad), self.assertRaises(w.Failure): w.select(w.HEADER+bad)

    def test_call_requires_typed_slot_and_same_temporary_and_exact_resume(self):
        pc,slot = OWNER,w.MAX; u = TMP(20,4); esp = REG(16,4)
        row = inst(pc,'CALL',[
            ['COPY',u,[['ram',slot,4]]],['INT_SUB',esp,[esp,CONST(4,4)]],
            ['STORE',None,[['space','ram',0],esp,CONST(pc+6,4)]],['CALLIND',None,[u]]],
            b'\xff\x15'+slot.to_bytes(4,'little'),b'\x08')
        w.expect_call(row,slot)
        for index, replacement in ((0,['COPY',u,[['ram',slot+4,4]]]),
                                   (1,['INT_SUB',esp,[esp,CONST(8,4)]]),
                                   (2,['STORE',None,[['space','ram',0],esp,CONST(pc+5,4)]]),
                                   (3,['CALLIND',None,[TMP(24,4)]])):
            ops=deepcopy(row.ops); ops[index]=replacement
            with self.subTest(index=index), self.assertRaises(w.Failure): w.expect_call(replace(row,ops=ops),slot)
        with self.assertRaises(w.Failure): w.expect_call(replace(row,widths=b'\x04'),slot)

    def test_stored_return_is_the_reported_st0_and_fully_popped(self):
        pc=OWNER; tmp=TMP(32,4)
        row=inst(pc,'FSTP',[
            ['COPY',REG(4268,4),[CONST(pc,4)]],['FLOAT2FLOAT',tmp,[REG(4352,10)]],
            ['STORE',None,[['space','ram',0],REG(16,4),tmp]],
            *[['COPY',REG(4352+16*i,10),[REG(4352+16*(i+1),10)]] for i in range(7)]],
            bytes.fromhex('d91c24'),b'\x04')
        w.expect_x87(row)
        for idx,pos,new in ((0,2,[CONST(pc-1,4)]),(1,2,[REG(4368,10)]),
                            (2,2,[['space','ram',0],REG(4,4),tmp]),
                            (2,2,[['space','ram',0],REG(16,4),TMP(36,4)]),
                            (3,2,[REG(4384,10)])):
            ops=deepcopy(row.ops); ops[idx][pos]=new
            with self.subTest(index=idx,new=new), self.assertRaises(w.Failure): w.expect_x87(replace(row,ops=ops))
        with self.assertRaises(w.Failure): w.expect_x87(replace(row,widths=b'\x08'))

    def test_missing_interior_duplicate_reowned_and_foreign_arrival(self):
        one=inst(OWNER,raw=b'\x90\x90'); two=inst(OWNER+2); wanted={r.pc:r for r in (one,two)}
        a=b'0x7000\t2\t0\t0x7000\tNOP\tnative\t\t\n'; b=b'0x7002\t1\t0\t0x7000\tNOP\tnative\t\t\n'
        def parse(payload): return w.site_table(w.SITE_HEADER+payload,wanted,set(wanted))
        self.assertEqual(set(parse(a+b)),set(wanted))
        for payload in (b, a, a+a+b, a+b.replace(b'0x7002',b'0x7001'),
                        a+b.replace(b'0x7000',b'0x7100'), a+b+b.replace(b'0x7002',b'0x7010'),
                        b'0x6000\t5\t3\t0x6000\tCALL\tcall\t0x7001\t\n'+a+b):
            with self.subTest(payload=payload), self.assertRaises(w.Failure): parse(payload)

    def test_missing_effect_stale_site_and_symbol_alias_are_independent_failures(self):
        pc=0x898cb1
        held={p:w.Site(6,4,o,'CALL','stop',None,'import:'+w.IMPORTS[s]) for p,(o,s) in w.SCOPE.items()}
        live=held|{pc:replace(held[pc],kind='service',reason='')}
        hdr=b'va\tservice\timport\n'; e=f'{pc:#x}\tlimits_max\t{w.IMPORTS[w.MAX]}\n'.encode()
        w.check_roles(live,hdr+e,{pc})
        for s,ledger,sel in ((live,hdr,{pc}), (held,hdr+e,{pc}), (live,hdr+e,set()), (live,hdr+e+e,{pc}),
                             (live,hdr+e.replace(b'0x898cb1',b'0x898cb2'),{pc}), (held,b'',set()),
                             (live,hdr+e.replace(b'limits_max',b'limits_epsilon'),{pc})):
            with self.subTest(ledger=ledger,sel=sel), self.assertRaises(w.Failure): w.check_roles(s,ledger,sel)


class VolatileEdges(unittest.TestCase):
    def test_union_at_conditional_join(self):
        # Both paths reach the consumer. Data on only one arm cannot be inherited.
        pc=OWNER; eax=REG(0,4); edx=REG(8,4)
        rows=[inst(pc,'JZ'), inst(pc+1,'MOV',[['COPY',eax,[REG(20,4)]]]),
              inst(pc+2,'MOV',[['COPY',edx,[eax]]]),inst(pc+3,'RET')]
        with self.assertRaisesRegex(w.Failure,'volatile read'):
            graph(rows,{pc:('branch',pc+2),pc+3:('ret',)})
        result=graph(rows,{pc:('branch',pc+3),pc+3:('ret',)})
        self.assertEqual(result,(set(range(pc,pc+4)),{pc+3}))

    def test_byte_aliases_never_define_other_lanes_or_arithmetic_flags(self):
        pc=OWNER
        for dest, use in ((REG(1,1),REG(0,4)), (REG(0,1),REG(1,1)),(REG(0x1200,4),REG(0x1204,4)),
                          (REG(518,1),REG(512,1)),(REG(0,4),REG(8,4))):
            rows=[inst(pc,'MOV',[['COPY',dest,[CONST(1,dest[2])]]]),
                  inst(pc+1,'MOV',[['COPY',TMP(10,use[2]),[use]]]),inst(pc+2,'RET')]
            with self.subTest(dest=dest,use=use),self.assertRaisesRegex(w.Failure,'volatile read'):
                graph(rows,{pc+2:('ret',)})

    def test_self_xor_needs_verified_bytes_and_full_register_identity(self):
        edx=REG(8,4); good=inst(OWNER,'XOR',[['INT_XOR',edx,[edx,edx]]],b'\x33\xd2')
        self.assertEqual(w.def_use(good),(set(),{8,9,10,11}))
        for r in (replace(good,raw=b'\x33\xd1'), replace(good,ops=[['INT_XOR',edx,[REG(4,4),edx]]]),
                  replace(good,ops=[['INT_XOR',REG(8,1),[REG(8,1),REG(8,1)]]])):
            with self.subTest(row=r): self.assertTrue(w.def_use(r)[0])

    def test_no_disappearing_path_after_frontier(self):
        first=inst(OWNER,'JMP')
        with self.assertRaisesRegex(w.Failure,'missing / foreign'):
            graph([first],{OWNER:('branch',OWNER+10)})
        with self.assertRaisesRegex(w.Failure,'no bounded frontier'):
            graph([first],{OWNER:('branch',OWNER)})

    def test_unadvertised_linked_target_resume_or_handler_landing(self):
        head=b'static constinit const std::array<CallEdge,1> edges{{\n'; tail=b'\n}};'
        regular=b'{0x6000,0x6100,0x6005},'; frame=b'{0x6000,0x6100,0x6005,FrameAction::open,20,0x6010,0x6015},'
        w.check_edges(head+regular+tail,{OWNER}); w.check_edges(head+frame+tail,{OWNER})
        for row in (regular.replace(b'0x6100',b'0x7000'),regular.replace(b'0x6005',b'0x7000'),
                    frame.replace(b'0x6015',b'0x7000'), regular+b'\n'+regular):
            with self.subTest(row=row),self.assertRaises(w.Failure): w.check_edges(head+row+tail,{OWNER})


class MemoryTree(dict):
    def __truediv__(self, key):
        return SimpleNamespace(read_bytes=lambda:self[key])


class GeneratedSuccessor(unittest.TestCase):
    def test_correct_effect_record_is_insufficient_without_exact_case_and_route(self):
        # Names / PCs are lookup keys only. These deliberately small text fixtures
        # are never compiled, linked, or invoked.
        pc = 0x598b77; owner = 0x598680
        row = replace(inst(pc,'CALL',raw=b'X'*6),owner=owner)
        block = b'static constinit const Block blocks[] = {\n{0x598b77,0x598b7d,0x598680,&part_00598b77},\n};\n'
        edges = b'static constinit const std::array<CallEdge,1> edges{{\n{0x6100,0x6200,0x6105},\n}};\n'
        piece = (b'Transfer part_00598b77(Client& m,u32 pc) {\nswitch(pc) {\ncase 0x598b77:\n'
                 b'// guest 0x598b77 size=6 ops=4 kind=service\nlocal_call(m,0x598b77,Service::limits_max);\n'
                 b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n')
        def link(table,src):
            return w.check_bands(MemoryTree({'program.cpp':table+edges,'bands/00590000.cpp':src}),None,None,
                                 {pc:row},{pc},{pc})
        self.assertEqual(link(block,piece)[pc][0],b'part_00598b77')
        for bad_block,bad_piece in ((block,piece.replace(b'limits_max',b'limits_epsilon')),
                                   (block,piece.replace(b'case 0x598b77:',b'case 0x598b78:')),
                                   (block,piece.replace(b'default:',b'case 0x598b77:\ndefault:')),
                                   (block.replace(b'0x598b7d',b'0x598b7c'),piece),
                                   (block.replace(b'&part_',b'&fn_'),piece),
                                   (block,piece.replace(b'local_call(',b'other();\nlocal_call('))):
            with self.subTest(b=bad_block,s=bad_piece),self.assertRaises(w.Failure): link(bad_block,bad_piece)

    def test_reused_kernel_name_does_not_mask_substituted_body(self):
        sym = b'op_XOR_0123456789abcdef'
        statement = sym+b'(m,0x7100);'; proof = {0x7100:(b'part_00007100',[statement])}
        original = b'void '+sym+b'(Client& m,u32 pc) {\n    sink(0);\n}\n'
        tree = MemoryTree({f'operations/{i:x}.cpp':b'' for i in range(16)})
        tree['operations/0.cpp'] = original
        frozen = w.operation_bodies(tree,proof)
        tree['operations/0.cpp'] = original.replace(b'sink(0)',b'sink(1)')
        self.assertNotEqual(w.operation_bodies(tree,proof),frozen)
        tree['operations/1.cpp'] = original
        with self.assertRaisesRegex(w.Failure,'duplicate'): w.operation_bodies(tree,proof)


if __name__ == '__main__':
    unittest.main()
