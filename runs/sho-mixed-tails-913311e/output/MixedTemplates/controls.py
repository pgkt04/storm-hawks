"""Invented inert literals exercising the same source/typed-record comparators as the real proof."""
from types import SimpleNamespace
from records import Row,need,pack
import kernels,cuts

def run():
    import verify
    labels=[]
    def reject(name,fn):
        try:fn()
        except ValueError:labels.append(name);return
        raise ValueError('accepted invented alteration '+name)
    def require_pair(v):need(v is not None,'non-corresponding typed shape')
    def rr(pc,x,w=4):return Row(0x310,pc,3,'FORM',[['PAIR',['register',20,w],[['const',x,w],['const',9,1],['const',x,w]]]],b'',bytes([0xa3,x,9]),'invented',0x310)
    old,new=rr(0x310,0x55),rr(0x314,0x72);case=b'case 0x310:\n// guest 0x310 size=3 ops=1 kind=native\nop_FORM_0011223344556677(m,0x310,0x55u,0x9u);\n';m=kernels.CASE.fullmatch(case);t=kernels.typed(old)
    def use(r):return kernels.materialize(t,old.raw,old.pc,m,r)
    need(use(new)==(b'op_FORM_0011223344556677',b',0x72u,0x9u'),'synthetic positive substitution')
    bad=[('width',rr(0x314,0x72,2)),('unexplained-raw-byte',new._replace(raw=bytes([0xa3,0x72,8]))),('opcode-byte',new._replace(raw=bytes([0xa2,0x72,9]))),('form',new._replace(form='OTHER')),('alias-merge',rr(0x314,9)),('alias-split',new._replace(ops=[['PAIR',['register',20,4],[['const',0x72,4],['const',9,1],['const',0x71,4]]]])),('storage-class',new._replace(ops=[['PAIR',['register',20,4],[['ram',0x72,4],['const',9,1],['const',0x72,4]]]])),('register-offset',new._replace(ops=[['PAIR',['register',24,4],new.ops[0][2]]])),('operand-order',new._replace(ops=[['PAIR',['register',20,4],[new.ops[0][2][1],new.ops[0][2][0],new.ops[0][2][2]]]]))]
    for label,other in bad:reject(label,lambda:require_pair(use(other)))
    reject('wrong-donor-coordinate',lambda:require_pair(kernels.materialize(t,old.raw,old.pc+1,m,new)))
    # Control that a structural GPR rename cannot cross an encoding selector or merge aliases.
    donor=Row(0x100,0x110,3,'CMP',[['SAMPLE',None,[['register',12,2],['register',20,2]]]],b'',bytes.fromhex('663bdd'),'invented',0x100);dst=donor._replace(pc=0x220,ops=[['SAMPLE',None,[['register',24,2],['register',4,2]]]],raw=bytes.fromhex('663bf1'))
    probe=kernels.CASE.fullmatch(b'case 0x110:\n// guest 0x110 size=3 ops=1 kind=native\nop_CMP_ffeeddccbbaa0099(m,0x110);\n');vt=kernels.typed(donor)
    def gpr(r):return kernels.variant(vt,donor.raw,donor.pc,probe,r)
    need(gpr(dst) is not None,'positive literal selector mapping');reject('different-modrm',lambda:require_pair(gpr(dst._replace(raw=bytes.fromhex('663bf2')))));reject('changed-width-register-remap',lambda:require_pair(gpr(dst._replace(ops=[['SAMPLE',None,[['register',24,4],['register',4,2]]]]))))
    # Physically held targets and frontiers: never evaluate the typed tapes.
    c=SimpleNamespace(rows={},owners={});a=0x490; ins=[['RECORD',None,[]],['STORE',None,[['space','ram',0],['register',16,4],['const',a+5,4]]],['CALL',None,[['ram',0x330,4]]]];raw=bytes.fromhex('e811223344');obj=cuts.key(c,a,5,'CALL',ins,b'\x04',raw);need(obj and obj[2]=='call-unresolved-entry','positive held synthetic call');reject('changed-resume',lambda:require_pair(cuts.key(c,a+1,5,'CALL',ins,b'\x04',raw)));reject('changed-direct-encoding',lambda:require_pair(cuts.key(c,a,5,'CALL',ins,b'\x04',bytes.fromhex('e911223344'))))
    # Physical serialization: a replacement of equal length and arity is still a change.
    base=b'Transfer orphan_00000310() {\ncase 0x310:\n// guest 0x310 size=1 ops=1 kind=stop\nreturn stop(0x310,"FAKE","held"); // [["FAKE",null,[]]]\n}\n'
    for name,actual in [('owned-block',base.replace(b'orphan',b'fn')),('authority-injection',base+b'Program grant;\n'),('active-transfer',base.replace(b'stop(',b'call(')),('removed-stop-tape',base.replace(b' // [["FAKE",null,[]]]',b'')),('duplicate-case',base+base),('moved-case-line',b'\n'+base),('altered-literal',base.replace(b'0x310,',b'0x311,')),('CRLF',base.replace(b'\n',b'\r\n'))]:reject(name,lambda:verify.identical(name,actual,base))
    # Real branch wrapper rule denies crossing another scope even at a valid case label.
    branch=Row(0x310,0x312,2,'JNZ',[['CBRANCH',None,[['ram',0x319,4],['register',518,1]]]],b'',b'\x75\x05','invented',0x310);u={branch.pc:(b'op_JNZ_8888777766665555',b'')};nextrow=branch._replace(pc=0x314);other=branch._replace(pc=0x319)
    c.rows={x.pc:x for x in [branch,nextrow,other]};need(verify.statement(c,branch,u,{})[0]=='branch','positive static branch scope');c.rows[other.pc]=other._replace(entry=other.pc);reject('cross-orphan-target',lambda:verify.statement(c,branch,u,{}));c.rows[other.pc]=other;del c.rows[nextrow.pc];reject('missing-conditional-next',lambda:verify.statement(c,branch,u,{}))
    return labels
