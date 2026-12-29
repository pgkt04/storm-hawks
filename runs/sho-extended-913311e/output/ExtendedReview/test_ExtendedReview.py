"""Invented byte/tuple/source fixtures only. No guest instruction execution.

Optional --tools-root checks the same structural cases against the installed
trusted fp_arithmetic recognizer; it is not needed for the independent checks.
--scratch controls where the disposable, text-only source fixture is written.
"""
import argparse
from copy import deepcopy
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from check_ExtendedReview import Invalid, proof, source_audit, check_body


PC = 0x5723a7  # independently chosen, not a sample from any listing
R = lambda n,w: ['register',n,w]
U = lambda n,w: ['unique',n,w]
K = lambda n: ['const',n,4]
S = lambda i: R(4352+i*16,10)
FIP = R(4268,4)
RAM = ['space','ram',0]
CMD = lambda code,out,*args: [code,out,list(args)]
IP = lambda: CMD('COPY',FIP,K(PC))
POP = lambda: [CMD('COPY',S(i),S(i+1)) for i in range(7)]


def fixture(data, name, ops, widths=b''):
    data = bytes.fromhex(data)
    return [PC,len(data),name,ops],data,widths


def fsubp():
    return fixture('de eb','FSUBP',[IP(),CMD('FLOAT_SUB',S(3),S(3),S(0)),*POP()])


def addpop():
    return fixture('de c4','FADDP',[IP(),CMD('FLOAT_ADD',S(4),S(0),S(4)),*POP()])


def sib():
    # Invented [disp8 + GPR2 + 4*GPR3], m32 to extended, reversed subtract.
    return fixture('d8 6c 9a f1','FSUBR',[
        CMD('INT_ADD',U(200,4),K(0xfffffff1),R(8,4)),
        CMD('INT_MULT',U(220,4),R(12,4),K(4)),
        CMD('INT_ADD',U(240,4),U(200,4),U(220,4)),IP(),
        CMD('LOAD',U(260,4),RAM,U(240,4)),CMD('FLOAT2FLOAT',U(280,10),U(260,4)),
        CMD('FLOAT_SUB',S(0),U(280,10),S(0))], b'\x04')


def late():
    return fixture('dc 0d 77 23 11 65','FMUL',[
        CMD('FLOAT2FLOAT',U(424,10),['ram',0x65112377,8]),
        CMD('FLOAT_MULT',S(0),S(0),U(424,10)),IP()])


def via(fn,path,new):
    row,encoding,widths = deepcopy(fn())
    node = row
    for i in path[:-1]:
        node = node[i]
    node[path[-1]] = new
    return row,encoding,widths


def byte(fn, at, new):
    row,data,widths = fn(); return row, data[:at]+bytes([new])+data[at+1:], widths


def side(fn,w):
    row,data,_ = fn(); return row,data,w


def edits():
    # Each change keeps the other witnesses fixed. No arithmetic values.
    yield 'reverse op vs bytes', via(fsubp,[2],'FSUBRP')
    yield 'non-pop name', via(fsubp,[2],'FSUB')
    yield 'different STi', byte(fsubp,1,0xec)
    yield 'DC missing pop', byte(fsubp,0,0xdc)
    yield 'wrong subtraction encoding', byte(fsubp,1,0xe3)
    yield 'division opcode group', byte(fsubp,1,0xfb)
    yield 'write post-TOP', via(fsubp,[3,1,1],S(2))
    yield 'reverse subtraction operands', via(fsubp,[3,1,2],[S(0),S(3)])
    yield 'swap commutative pop inputs', via(addpop,[3,1,2],[S(4),S(0)])
    yield 'alias implicit ST0 in pop', via(addpop,[3,1,2],[S(0),S(0)])
    yield 'lost last pop lane', via(fsubp,[3],fsubp()[0][3][:-1])
    o = deepcopy(fsubp()[0][3]); o[2],o[3]=o[3],o[2]; yield 'reordered pop shifts',via(fsubp,[3],o)
    yield 'wrong popped lane',via(fsubp,[3,7,1],S(6))
    yield 'shift source off by one',via(fsubp,[3,8,2],[S(6)])
    yield 'spurious register selector',side(fsubp,b'\x04')
    yield 'fip wrong pc',via(fsubp,[3,0,2],[K(PC+1)])
    yield 'wrong fip width',via(fsubp,[3,0,1,2],8)
    yield 'extra emitted effect',via(late,[3],late()[0][3]+[IP()])
    yield 'wrong absolute EA byte',byte(late,4,0x22)
    yield 'absolute transfer wraps', fixture('dc 0d fb ff ff ff','FMUL',[
        CMD('FLOAT2FLOAT',U(424,10),['ram',0xfffffffb,8]),CMD('FLOAT_MULT',S(0),S(0),U(424,10)),IP()])
    yield 'wrong inline width',via(late,[3,0,2,0,2],4)
    yield 'absolute address but selector', side(late,b'\x04')
    yield 'early fip on FMUL m64',via(late,[3],[IP(),*late()[0][3][:2]])
    yield 'missing fip on FMUL m64',via(late,[3],late()[0][3][:2])
    yield 'wrong width real-memory opcode',byte(sib,0,0xdc)
    yield 'integer-memory DE',byte(sib,0,0xde)
    yield 'unsigned disp8 in pointer IR',via(sib,[3,0,2,0],K(0xf1))
    yield 'wrong index register',via(sib,[3,1,2,0],R(8,4))
    yield 'wrong displacement byte',byte(sib,3,0x71)
    yield 'wrong scale',byte(sib,2,0x5a)
    yield 'wrong LOAD pointer',via(sib,[3,4,2,1],U(200,4))
    yield 'wrong selector RAM space',via(sib,[3,4,2,0],['space','register',0])
    yield 'noncanonical selector offset',via(sib,[3,4,2,0],['space','ram',4])
    yield 'wrong selector sidecar',side(sib,b'\x08')
    yield 'missing selector',side(sib,b'')
    yield 'second selector',side(sib,b'\x04\x04')
    yield 'stale widened value',via(sib,[3,6,2,0],U(260,10))
    yield 'reversed source computation',via(sib,[3,6,2],[S(0),U(280,10)])
    yield 'signed integer widening',via(sib,[3,5,0],'INT2FLOAT')
    yield 'widen overwrites live pointer',via(sib,[3,5,1],U(239,10))
    yield 'non-SIB operand ordering',via(sib,[3,0,2],[R(8,4),K(0xfffffff1)])
    yield 'boolean varnode offset',via(fsubp,[3,0,1,1],True)
    yield 'prefixed encoding', ([PC,3,'FSUBP',fsubp()[0][3]],bytes.fromhex('66 de eb'),b'')


IMPLEMENTATIONS = [('independent',proof,Invalid)]
SCRATCH = None


class Mutations(unittest.TestCase):
    def test_valid_shapes(self):
        registers = [
            ('d8 c2','FADD','FLOAT_ADD',0,0,2,False,False),
            ('dc c0','FADD','FLOAT_ADD',0,0,0,False,False),
            ('dc cc','FMUL','FLOAT_MULT',4,4,0,False,False),
            ('d8 e6','FSUB','FLOAT_SUB',0,0,6,False,False),
            ('d8 ee','FSUBR','FLOAT_SUB',0,6,0,True,False),
            ('dc e2','FSUBR','FLOAT_SUB',2,0,2,True,False),
            ('dc ea','FSUB','FLOAT_SUB',2,2,0,False,False),
            ('de e4','FSUBRP','FLOAT_SUB',4,0,4,True,True),
            ('de ca','FMULP','FLOAT_MULT',2,0,2,False,True)]
        cases = [fsubp(),addpop(),sib(),late()]
        for b,form,code,d,l,r,_,p in registers:
            cases.append(fixture(b,form,[IP(),CMD(code,S(d),S(l),S(r)),*(POP() if p else [])]))
        for label,accept,_ in IMPLEMENTATIONS:
            for row,raw,w in cases:
                with self.subTest(impl=label,b=raw.hex()):
                    plan = accept(row,raw,w)
                    self.assertEqual(plan.op, {'FA':'add','FS':'subtract','FM':'multiply'}[row[2][:2]])
                    self.assertEqual(plan.pop, row[2].endswith('P'))
                    self.assertEqual(plan.reverse, row[2].startswith('FSUBR'))
        p = proof(*sib()); self.assertEqual((p.width,p.fip,p.calc,p.cvt,p.mem),(4,3,6,5,4))
        p = proof(*late()); self.assertEqual((p.width,p.fip,p.calc,p.cvt,p.mem),(8,2,1,0,0))

    def test_malformed_shapes(self):
        for label,accept,err in IMPLEMENTATIONS:
            for why,parts in edits():
                with self.subTest(impl=label,mutation=why):
                    with self.assertRaises(err): accept(*parts)

    def test_kernel_mutations(self):
        # Literal known-good Host ABI strings for independent invented shapes.
        cases = [(fsubp(), 'binary(Insn{pc,2},0,1,pcode::FpOp::subtract,3,0,false,true)',
                  [('3,0,false','0,3,false'),('false,true','true,true'),('false,true','false,false'),
                   ('},0,1','},1,0'),('::subtract','::add'),('pc,2','pc,3')]),
                 (sib(), 'binary_mem(Insn{pc,4},3,6,5,4,u32(0xfffffff1u+s.reg(8,4)+s.reg(12,4)*4),4,pcode::FpOp::subtract,true)',
                  [('3,6,5,4','3,6,4,5'),('3,6,5,4','4,6,5,4'),('3,6,5,4','3,5,6,4'),
                   ('0xfffffff1u','0xf1u'),('s.reg(8,4)','s.reg(0,4)'),('*4','*2'),('),4,pcode','),8,pcode'),('true','false')]),
                 (late(),'binary_mem(Insn{pc,6},2,1,0,0,u32(0x65112377u),8,pcode::FpOp::multiply,false)',
                  [('2,1,0,0','0,1,0,0'),('2,1,0,0','2,1,0,1'),('::multiply','::add'),('false','true')])]
        for parts,call,changes in cases:
            p=proof(*parts); sym='op_'+p.form+'_abcdef1234567890'; invoke=f'{sym}(m,{PC:#x});'
            def lines(expr):
                return (f'Step s(m,pc,{p.size});', 'const Status status=m.x87.with_memory(m.ram).'+expr+';',
                        'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};','s.retire();')
            def check(body,statement=invoke):
                return check_body(p,statement,{sym:((),body)})
            self.assertEqual(check(lines(call)),sym)
            for old,new in changes:
                with self.subTest(form=p.form,old=old,new=new):
                    self.assertIn(old,call)
                    with self.assertRaises(Invalid): check(lines(call.replace(old,new,1)))
            body=lines(call)
            for bad in (body[:2]+body[3:], body[:-1], body+(body[-1],), body[:2]+(body[3],body[2]),
                        body[:1]+('s.retire();',)+body[1:], body[:2]+('return;',)+body[2:]):
                with self.assertRaises(Invalid): check(bad)
            with self.assertRaises(Invalid): check(body,invoke.replace(hex(PC),hex(PC+1)))

    def test_candidate_join(self):
        # Text-only, hand-authored candidate; no generation, compilation or execution.
        p=proof(*sib()); sym='op_FSUBR_0123456789abcdef'; block=f'fn_{PC:08x}'; end=PC+4
        call=f'{sym}(m,{PC:#x},0xfffffff1u);'
        band=(f'namespace whole {{\nvoid {sym}(Client& m,u32 pc,Word p0);\n'
              f'Transfer {block}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'
              f'case {PC:#x}:\n// guest {PC:#x} size=4 ops=7 kind=native\n{call}\n'
              f'return {{{PC:#x},{end:#x}}};\ndefault: return stop(pc,"dispatch","unaligned instruction");\n}}\n}}\n}}\n')
        prog=(f'static constinit const Block blocks[] = {{\n{{{PC:#x},{end:#x},{PC:#x},&{block}}},\n}};\n')
        kernel=(f'namespace whole {{\nvoid {sym}(Client& m,u32 pc,Word p0) {{\n'
                '    Step s(m,pc,4);\n'
                '    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},3,6,5,4,u32(p0+s.reg(8,4)+s.reg(12,4)*4),4,pcode::FpOp::subtract,true);\n'
                '    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};\n    s.retire();\n}\n}\n')
        with TemporaryDirectory(dir=SCRATCH) as root_name:
            root=Path(root_name); (root/'operations').mkdir(); (root/'bands').mkdir()
            paths=(root/'program.cpp',root/'bands'/f'{PC & ~0xffff:08x}.cpp',root/'operations/0.cpp')
            texts=[prog,band,kernel]
            for path,txt in zip(paths,texts): path.write_text(txt,encoding='ascii')
            audit=lambda: source_audit(root,{PC:p},{PC:hex(PC)})
            self.assertEqual(audit(),{'native_cases_checked':1,'used_kernels_checked':1})
            for i,old,new in [
                (0,f',{PC:#x},&',',0x0,&'),(0,hex(end),hex(end-1)),(0,block,'part_'+f'{PC:08x}'),
                (1,'Transfer '+block,'Transfer part_'+f'{PC:08x}'),(1,'kind=native','kind=branch'),
                (1,'size=4','size=5'),(1,'ops=7','ops=6'),(1,'0xfffffff1u','0xfffffff0u'),
                (1,'0xfffffff1u','0xfffffff1u,0x0u'),(1,call,call+'\ns.retire();'),
                (1,call,'return '+call),(1,f'return {{{PC:#x},{end:#x}}};',f'case {end:#x}:'),
                (2,',Word p0',',Word p1'),(2,'u32(p0+','u32(p1+'),(2,'s.reg(8,4)','s.reg(8,2)'),
                (2,'\n    s.retire();','\n    s.retire();\n    s.retire();')]:
                with self.subTest(layer=i,old=old,new=new):
                    self.assertIn(old,texts[i]); paths[i].write_text(texts[i].replace(old,new),encoding='ascii')
                    with self.assertRaises(Invalid): audit()
                    paths[i].write_text(texts[i],encoding='ascii')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--scratch',type=Path,required=True,help='already-existing permitted temporary directory')
    ap.add_argument('--tools-root',type=Path,help='trusted integrated tools/lift directory (optional)')
    args = ap.parse_args(); SCRATCH=args.scratch
    if args.tools_root:
        sys.path[:0] = [str(args.tools_root.resolve()/d) for d in ('whole','integer')]
        from fp_arithmetic import decode
        from emit import Refuse
        IMPLEMENTATIONS.append(('installed static decoder',decode,Refuse))
    unittest.main(argv=[sys.argv[0]],verbosity=2)
