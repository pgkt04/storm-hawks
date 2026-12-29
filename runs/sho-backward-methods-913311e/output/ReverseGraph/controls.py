"""Invented graph and table controls only, independent of archived game inputs."""
from pathlib import Path
import json,sys
from collections import defaultdict
sys.path.insert(0,str(Path(__file__).resolve().parent))
import reverse as r


def refused(label,fn):
    try: fn()
    except ValueError:
        negatives.append(label); return
    raise ValueError('unexpected acceptance: '+label)


negatives=[]
h=r.HEADER
x=b'0x10\tx\t0x28\t0x50\t0x8\t00000008-00000011\n'
y=b'0x20\ty\t0x30\t0x54\t0x16\t00000016-00000021\n'
options={16:x,32:y}
for rows,want in ((h,[]),(h+x,[16]),(h+y,[32]),(h+x+y,[16,32])):
    r.need(r.approved(rows,options)==want,'subset')
for label,bad in {'header':h[:-1],'CRLF':h+x.replace(b'\n',b'\r\n'),'duplicate':h+x+x,'reversed':h+y+x,'owner':h+x.replace(b'0x10',b'0x8'),'truncated':h+y[:-1],'extra':h+x+b'\n','extent':h+x.replace(b'11',b'10'),'held':h+y.replace(b'\ty\t',b'\tz\t')}.items():
    refused(label,lambda:r.approved(bad,options))
refused('offcut',lambda:r.closure(5,{5:[6],7:[]}))
refused('ambiguous dispatch row',lambda:r.replace_once(b'axa',b'a',b'b'))
refused('missing dispatch row',lambda:r.replace_once(b'xyz',b'a',b'b'))
refused('edge count',lambda:r.edges_from(b'std::array<CallEdge,2> edges{{\n{0x1,0x2,0x3},\n}};\n'))
refused('edge order',lambda:r.edges_from(b'std::array<CallEdge,2> edges{{\n{0x2,0x3,0x4},\n{0x1,0x3,0x2},\n}};\n'))
refused('duplicate edge',lambda:r.edges_from(b'std::array<CallEdge,2> edges{{\n{0x1,0x3,0x4},\n{0x1,0x3,0x2},\n}};\n'))

# Two callers share a callee whose two conditional arms have different cuts.
# Separate cycles have no RET seed; a switch uses only its declared cases.
g=object.__new__(r.Graph)
g.k=[r.STOP,r.CALL,r.RET,r.CALL,r.STOP,r.COND,r.FLOW,r.RET,r.STOP,r.CALL,r.RET,r.JMP,r.JMP,r.SWITCH,r.STOP,r.CALL,r.RET]
g.address=[r.BASE+n for n in range(len(g.k))]; g.index=list(range(len(g.k)))
g.target=[0,5,0,5,0,8,0,0,0,11,0,12,11,0,0,13,0]
g.next=[0,2,0,4,0,6,7,0,0,10,0,0,0,0,0,16,0]
g.arms={13:(7,8)};g.special={6:'service',13:'switch'};g.rev=defaultdict(list)
for i,t in enumerate(g.target):
    if t:g.rev[t].append(i)
for i,ts in g.arms.items():
    for t in ts:g.rev[t].append(i)
matched=g.returns(); clean=g.returns(clean=True)
r.need({i for i,v in enumerate(matched) if v}=={1,2,5,6,7,10,13,15,16},'return least fixed point')
r.need({i for i,v in enumerate(clean) if v}=={2,7,10,16},'clean return least fixed point')
for start,proof,loose,cut,want in ((1,matched,False,False,{1,2,5,6,7,8}),(3,matched,False,False,{3,4,5,6,7,8}),(1,clean,False,True,{1,5,6,8}),(9,matched,False,False,{9,11,12}),(9,matched,True,False,{9,10,11,12}),(15,matched,False,False,{15,13,7,8,16}),(15,clean,False,True,{15,13})):
    r.need(g.walk([r.BASE+start],proof,loose,clean=cut)==want,'own-resume or switch')
print(json.dumps(dict(subsets=4,return_sets=2,reachability_sets=7,refusals=negatives),indent=2))
