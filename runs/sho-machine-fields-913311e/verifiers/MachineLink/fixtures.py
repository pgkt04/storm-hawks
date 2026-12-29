"""Pure synthetic controls: structured opaque bytes only, no generated code or packages run."""
import json
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import machine_link as a
import bound_code as b


def run():
    rejects=[]
    def reject(label,fn,*args):
        try:fn(*args)
        except ValueError:rejects.append(label)
        else:raise AssertionError('accepted '+label)
    def false(label,fn,*args):
        if fn(*args):raise AssertionError('accepted '+label)
        rejects.append(label)
    def eq(x,y):
        if x!=y:raise AssertionError((x,y))
    row=b'0x5e9769\t0x5e9760\t0x5e9760\t0x5e9770\t0x4\t0x0\t0x14\n';ro=a.roster(a.HEADER+row);eq(len(ro),3);eq(a.roster(a.HEADER),{})
    for why,t in [('duplicate',row+row),('noncanonical',row.replace(b'0x4\t',b'0x04\t')),('CRLF',row[:-1]+b'\r\n'),('borrowed index',row.replace(b'0x4\t0x0\t',b'0x4\t0x4\t')),('stack index',row.replace(b'0x4\t0x0\t',b'0x4\t0x10\t')),('overlap',row.replace(b'\t0x5e9770\t',b'\t0x5e9769\t'))]:reject(why,a.roster,a.HEADER+t)
    pc=0x11000;role=('aligned',0);n,s,src,_=a.plan(pc,4,bytes.fromhex('0f285640'),role);eq(s,n+b'(m,0x11000,0x40u);');eq(b.kernel_fields(src),(4,2,24))
    for why,z in [('store','0f295640'),('prefix','660f2800'),('wrong base','0f285740'),('SIB','0f285440'),('register copy','0f28d640')]:reject(why,a.plan,pc,4,bytes.fromhex(z),role)
    idx=('index',0,4,0,20);reject('TLS cell offset',a.plan,pc,5,bytes.fromhex('a1f5b0a600'),idx);reject('TLS scale',a.plan,pc,3,bytes.fromhex('8b2c41'),('block',0,4,0,20));reject('TLS segment offset',a.plan,pc,7,bytes.fromhex('648b0d30000000'),('vector',0,4,0,20))
    old=b'op_MOV_0123456789abcdef';new=b'op_MOVAPS_fedcba9876543210'
    def arm(name,pc,arg):
        chunk=bytes.fromhex('488b4c2440ba')+b.u32(pc)+bytes.fromhex('41b8')+b.u32(arg)+b'\xe8';ref=b'_ZN5whole'+str(len(name)).encode()+name+b'ERNS_6ClientEjy',b'whole::'+name+b'(whole::Client&, unsigned int, unsigned long long)';return ([(chunk,ref)],b'',None),name+f'(m,{pc:#x},{arg:#x}u);'.encode()
    ob,os=arm(old,0x20010,16);nb,ns=arm(new,0x20111,96);eq(b.native_template(a,nb,ob,ns,os),True)
    for why,narm,nstmt in [('wrong guest PC',arm(new,0x20112,96)[0],ns),('wrong displacement',arm(new,0x20111,95)[0],ns),('wrong physical callee',arm(old,0x20111,96)[0],ns),('extra action',(nb[0],b'x',None),ns),('fallthrough redirect',(nb[0],b'',-4),ns)]:false(why,b.native_template,a,narm,ob,nstmt,os)
    # No actual targets: this synthetic linker record is a sequence of opaque slices/relocations.
    tags=[b'pcode::integer::Step::Step(pcode::integer::Machine&, unsigned int, unsigned char)',b'pcode::integer::Step::reg(unsigned int, unsigned int) const',b'whole::packed_move::load(pcode::integer::Machine&, pcode::integer::Step&, unsigned int, unsigned int, unsigned long long)'];syms=[b'ctor',b'reg',b'4loadE'];oldfs=[(t+b.u32(arg)+b'\xe8',label,s,0) for t,arg,label,s in zip((bytes.fromhex('41b9'),b'\xba',bytes.fromhex('41b9')),(4,16,2),tags,syms)];prior=[(old,(4,2,16),(oldfs,b'\xc3'))]
    fn=[(t+b.u32(arg)+b'\xe8',label.replace(b'::load(',b'::load_aligned('),s.replace(b'4loadE',b'12load_alignedE'),0) for t,arg,label,s in zip((bytes.fromhex('41b9'),b'\xba',bytes.fromhex('41b9')),(3,24,1),tags,syms)];flt=(3,1,24);eq(b.aligned_kernel((fn,b'\xc3'),flt,prior),[old.decode()]*3)
    for i,why in enumerate(('kernel step width','kernel base offset','kernel destination lane')):
        edit=list(fn);body,tag,sym,add=edit[i];edit[i]=(body[:-5]+b.u32(0)+b'\xe8',tag,sym,add);reject(why,b.aligned_kernel,(edit,b'\xc3'),flt,prior)
    reject('unaligned helper substitution',b.aligned_kernel,([*fn[:2],oldfs[2]],b'\xc3'),flt,prior)
    # Exact input records for an isolated fictitious guard; never loaded or interpreted.
    H=bytes.fromhex;w=H('4883e00f4883f80074');t=H('31c04189c0e8');refusal=H('4889c1c701060000008b442434894104c7410800000000c7410c00000000488d15');first=H('4883ec48488b44247048894c24404889542438448944243444894c2430488b442470')+w+bytes([6+4+len(refusal)+4+len(t)+4])+H('b910000000e8');ok=H('488b4c2440488b542438448b442434448b4c2430488b4424704889442420e8');tail=H('904883c448c3');g=[(x,) for x in (first,refusal,t,ok)];b.keyed_guard(g,tail,w,t)
    for why,i,source,repl in [('mask',0,'4883e00f','4883e007'),('reverse guard',0,'f80074','f80075'),('partial refusal skip',0,'7439','7438'),('bad argument slot',0,'488b4424704883e0','488b4424684883e0'),('wrong stop',1,'c70106000000','c70101000000'),('wrong trap PC',1,'8b442434','8b442430'),('rebound destination',3,'448b4c2430','448b4c2434'),('narrowed address',3,'488b442470','908b442470'),('extra read',3,'4889442420e8','48894424208b00e8')]:
        q=list(g);z=q[i][0];needle=H(source);eq(z.count(needle),1);q[i]=(z.replace(needle,H(repl)),);reject(why,b.keyed_guard,q,tail,w,t)
    reject('extra action after guarded load',b.keyed_guard,g,b'\x90'+tail,w,t)
    return {'mode':'synthetic_literal_records','rejected':len(rejects),'cases':rejects}

if __name__=='__main__':print(json.dumps(run(),indent=2))
