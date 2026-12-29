"""Only synthetic label graphs and inert text selection controls; no guest instructions."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import activation as a
from scope import Scope


def check():
    rejected=[]
    def refuse(name,fn,*args):
        try:
            fn(*args)
        except ValueError:
            rejected.append(name)
            return
        raise ValueError('accepted '+name)
    h=a.HEADER
    x=b'0x10\t00000010-00000012;00000019-0000001f\n'
    y=b'0x21\t00000021-00000029\n'
    valid={16:x,33:y}
    for wire,goal in ((h,[]),(h+x,[16]),(h+y,[33]),(h+x+y,[16,33])):
        a.require(a.subset(wire,valid)==goal,'subset')
    for name,wire in {'non-ASCII':h+b'\xff\n','missing LF':h+x[:-1],'CR':(h+x).replace(b'\n',b'\r\n'),
                      'duplicate':h+x+x,'permutation':h+y+x,'held':h+y.replace(b'0x21',b'0x22'),
                      'clip':h+x.split(b';')[0]+b'\n','swallow hole':h+x.replace(b'12;00000019-',b''),
                      'foreign header':h.upper(),'padded entry':h+y.replace(b'0x21',b'0x021')}.items():
        refuse(name,a.subset,wire,valid)
    refuse('missing endpoint',a.closure,1,{1:[2],3:[]})
    h0=b'std::array<CallEdge,2> edges{{\n'; first=b'{0x1,0xb,0x2},\n';second=b'{0x3,0xb,0x4},\n';end=b'}};\n'
    a.require(a.edge_table(h0+first+second+end)=={1:(11,2,()),3:(11,4,())},'shared target own continuations')
    for name,content in (('missing edge',first),('edge order',second+first),('duplicate edge',first+first),('truncated action',first+second.replace(b'0x4',b'0x4,bad'))):
        refuse(name,a.edge_table,h0+content+end)

    g=Scope(0,30)
    for p in range(1,17):
        g.add(p,1 if p<3 else 3 if p<5 else 5 if p<9 else p,p in (2,4,6,12,16))
    g.calls={1,3,11,15};g.ret={2,8,12,16};g.effects={6:'channel',13:'choice'}
    for parent,children in ((1,(5,)),(3,(5,)),(5,(7,)),(6,(8,)),(9,(10,)),(10,(9,)),(11,(9,)),(13,(7,8)),(15,(13,))):
        g.forks(parent,children)
    normal=g.solve();blocked=g.solve(g.effects)
    a.require({i for i,v in enumerate(normal) if v}=={1,2,5,6,8,12,13,15,16},'positive fixed point')
    a.require({i for i,v in enumerate(blocked) if v}=={2,8,12,16},'effect-cut fixed point')
    cases=[(1,normal,False,(),False,{1,2,5,6,7,8}),(3,normal,False,(),False,{3,4,5,6,7,8}),
           (1,normal,False,(),True,{1,2}),(1,blocked,False,g.effects,False,{1,5,6,7}),
           (11,normal,False,(),False,{9,10,11}),(11,normal,True,(),False,{9,10,11,12}),
           (15,normal,False,(),False,{7,8,13,15,16}),(15,blocked,False,g.effects,False,{13,15}),
           (14,normal,True,(),False,{14}),(4,normal,True,(),False,{4}),(25,normal,True,(),False,set())]
    for root,proof,loose,cuts,local,expect in cases:
        a.require(g.walk([root],proof,loose,cuts,local)==expect,'own caller reachability '+str(root))
    d=Path(__file__).resolve().parent
    records=a.json.loads((d/'bodies.json').read_bytes())
    signed=a.pinned(d/'proposed.tsv','5cb6d0b4944b8a685d0c41f2543ada2b01bc266a0990dabd59bc1651ec11debb')
    choices={a.number(row.split(b'\t')[0]):row for row in signed.splitlines(keepends=True)[1:]}
    held=0
    for e,record in records.items():
        row=f'{e}\t{record["ranges"]}\n'.encode('ascii')
        if record['hold']:
            refuse(e,a.subset,h+row,choices)
            held+=1
        else:
            a.require(a.subset(h+row,choices)==[a.number(e)],'accepted singleton')
    a.require(len(choices)==36 and held==89,'complete real controls')
    return dict(sets=len(cases),fixed_points=2,synthetic_positive_rosters=4,synthetic_rejections=rejected[:-held],real_singletons=len(choices),held_refusals=held)


if __name__=='__main__':
    print(a.json.dumps(check(),sort_keys=True,indent=2))
