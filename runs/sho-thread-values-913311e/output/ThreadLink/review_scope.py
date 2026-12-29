"""Independent finite relation checks of ThreadScope's reviewed static graph (invented keys only)."""
import hashlib
import sys
from pathlib import Path

p=Path(sys.argv[1]); b=p.read_bytes()
# Only run the audited helper definitions, not an unreviewed candidate or any operation.
start=b.index(b'class Graph:'); end=b.index(b'\ndef dispatch(',start)
assert hashlib.sha256(b[start:end]).hexdigest()=='23adb1bfac30f5fc7770f9d597da2261942e9a2dc60e4784d49111fdeaa01026'
ns={};exec('from collections import defaultdict\ndef require(t,m):\n if not t: raise ValueError(m)',ns)
exec(compile(b[start:end],str(p),'exec'),ns)
G=ns['Graph'];g=G(48)
# Recursive pair without a returning seed, two private continuations, a conditional arm,
# and a duplicated dispatch target. Sink 37 is physically terminal in this abstract graph.
linear=[(4,5),(9,10),(31,32),(36,37)]; branches=[(6,9),(6,19),(17,16),(34,36)]
calls=[(1,4,6),(5,15,21),(15,4,16),(16,23,25),(19,23,21),(24,23,36)]
for a,b in linear:g.prev[b]=b-a
for a,b in branches:g.jumps[b].append(a)
for x,y,z in calls:g.call(x,y,z)
g.switch(27,3,[24,31,24],{24:3,31:3}); branches += [(27,24),(27,31)]
g.rets=[10,21,23,25,32]
# Forward relational closure, constructed separately, with no reverse-call index.
ret=set(g.rets)
while True:
    more={s for s,d in linear+branches if d in ret}|{s for s,d,r in calls if d in ret and r in ret}
    if more<=ret:break
    ret.update(more)
assert {i for i,v in enumerate(g.may_return()) if v}==ret
for stress in (False,True):
    edges=linear+branches+[(s,d) for s,d,_ in calls]+[(s,r) for s,d,r in calls if stress or d in ret]
    for sink in range(48):
        closure={sink}
        while True:
            more={s for s,d in edges if d in closure}
            if more<=closure:break
            closure.update(more)
        assert g.sources(sink,None if stress else g.may_return())==closure
try:g.switch(8,3,[24,35],{24:3,35:9})
except ValueError:pass
else:raise AssertionError('accepted cross-owner target')
print('96 independent reachability sets; exact return fixed point; cross-owner switch refused')
