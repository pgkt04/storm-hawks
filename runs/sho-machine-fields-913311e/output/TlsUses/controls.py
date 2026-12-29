"""Independent synthetic graph/operand controls; no fixture uses a client row."""
from collections import defaultdict
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from graph import Graph
from access import field_uses, reg_uses, RAM

class Tiny(Graph):
    def __init__(self,n):
        self.pc=list(range(n+1));self.owner=[0]+[1]*n;self.sz=[1]*(n+1);self.fork={};self.call={};self.linear=[0]*(n+1);self.ret=[];self.rev=defaultdict(list);self.terminal={};self.effects={};self.edges={}
    def ident(self,p):return p if p in self.pc else 0
    def targets(self,i,ts,call=False):
        self.fork[i]=ts
        if call:self.call[i]=ts
        for t in ts:self.rev[t].append(i)

def run():
    # Two private resumes, two callees: an accepted return from B does not let
    # A's non-returning cycle borrow B's continuation or justify recursive return.
    g=Tiny(8);g.targets(1,(5,),True);g.targets(3,(7,),True);g.targets(5,(5,),True)
    g.linear[1]=g.linear[3]=g.linear[5]=1;g.ret=[2,4,6,7]
    can=g.solve();assert {i for i in g.pc if can[i]}=={2,3,4,6,7}
    assert g.forward([1],can,False)=={1,5} and g.forward([3],can,False)=={3,4,7}
    assert g.forward([1],can,True)=={1,2,5,6};rev=g.reverse([2,4],can,False);assert rev[1:8].tolist()==[0,1,2,2,0,0,0]
    # An initializer sequence cannot enter its second target or its own resume
    # unless the first has a return witness. A liberal inspection is not that witness.
    g=Tiny(8);g.targets(1,(5,7),True);g.linear[1]=1;g.ret=[2,7];can=g.solve()
    assert g.forward([1],can,False)=={1,5} and g.forward([1],can,True)=={1,2,5,7};assert not can[1]
    g.ret.append(5);can=g.solve();assert can[1] and g.forward([1],can,False)=={1,2,5,7}
    # Last byte versus first outside byte, and partial-register hold. Match only
    # typed address operands and widths: no guest EA or instruction evaluation.
    g=Tiny(5);g.linear[2]=g.linear[3]=1
    R=['register',8,4];U=['unique',32,4];V=['unique',48,1];triple=(1,1,1,1,4,0,8)
    def operand(n):return (1,'LOADX',[['INT_ADD',U,[R,['const',n,4]]],['LOAD',V,[RAM,U]]],b'\4',b'X')
    src={1:(1,'START',[],b'',b'S'),2:operand(103),3:operand(104),4:(1,'COPYX',[['COPY',['register',9,1],[['const',0,1]]]],b'',b'C')}
    ev=field_uses(1,triple,src,g);assert (2,8,'read',103,1,'inside;LOAD') in ev and (3,8,'read',104,1,'OUTSIDE-HOLD;LOAD') in ev
    assert (4,8,'hold-partial',0,0,'surviving original register bytes') in ev
    assert (4,8,'hold-partial','register write 0') in reg_uses(1,triple,1,8,src,g)
    # No virtual call-preservation assumption: a listed effect without even an
    # explicit register input still terminates local reaching-definition evidence.
    g.targets(2,(5,),True);g.edges[2]=(5,3);src[2]=(1,'CALL',[],b'',b'X')
    ev=field_uses(1,triple,src,g);assert all(x[0]==2 for x in ev) and any(x[2]=='barrier' for x in ev)
    print('PASS: matched/loose, private resumes, recursive SCC, ordered initializer, logical bounds, partial alias, call barrier')

if __name__=='__main__':run()
