"""Invented graph labels only. No PE, W22 rows, guest IR or generated code."""
import json
from collections import defaultdict
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from check import Graph, FLOW, STOP, RET, CALL, COND, SWITCH, JMP, HDR, all_start_delta, manifest


def fixture(kinds, calls=(), jumps=(), cases=(), continuations=()):
    # Tuple indices stand for invented nodes, not bytes or guest PCs.
    graph = Graph.__new__(Graph)
    graph.k = [0, *kinds]
    graph.va = list(range(len(graph.k)))
    graph.lookup = {a:a for a in graph.va}
    graph.t = [0] * len(graph.va)
    graph.nxt = [0] * len(graph.va)
    graph.owner = [1] * len(graph.va)
    graph.rev = defaultdict(list)
    graph.cases = dict(cases)
    graph.mentions = defaultdict(list)
    graph.init = graph.second = -1
    for pc,target in [*calls,*jumps]:
        graph.t[pc] = target
        graph.rev[target].append(pc)
    for pc,targets in cases:
        for target in targets:
            graph.rev[target].append(pc)
    for pc in continuations:
        graph.nxt[pc] = pc+1
    return graph


def require(value, why):
    if not value:
        raise AssertionError(why)


def main():
    # A previously stopped leaf is independently callable from two locations.
    # Closing it can expose its *specific* caller's continuation and terminal,
    # never the other caller's return label. Loose mode already included both
    # call sites' own continuations before the leaf changed.
    g = fixture([CALL,FLOW,RET,STOP,STOP,RET,CALL,RET,JMP,RET], calls=[(1,5),(7,5)], jumps=[(9,5)], continuations=[1,2,5,7])
    r,t = g.returns(set()),g.returns({5})
    require([i for i,(a,b) in enumerate(zip(r,t)) if a!=b] == [1,5,7,9], 'returnability propagation')
    strict = all_start_delta(g,{5},r,t,False,{})
    stress = all_start_delta(g,{5},r,t,True,{})
    require(strict['new_edges']==[['0x1','0x2'],['0x5','0x6'],['0x7','0x8']], 'paired caller edges')
    require(stress['new_edges']==[['0x5','0x6']], 'unconditional-own-resume distinction')
    for flat,certificate in ((False,strict),(True,stress)):
        # Independent direct forward BFS equality against the reverse proof,
        # for all ten starting labels in the invented graph.
        actual={int(origin,16):{int(v,16) for v in group['new_labels']} for group in certificate['groups'] for origin in group['origins']}
        for node in range(1,11):
            added=g.reached([node],{5},t,flat)-g.reached([node],set(),r,flat)
            require(actual.get(node,set())==added, 'reverse vs forward delta')
        require(8 not in actual[1] and 3 not in actual[7], 'crossed caller resumes')
    # Recursion with no base case does not acquire a return from its own
    # syntactically present continuation. This is a least, not greatest, fixpoint.
    recursive=fixture([CALL,RET],calls=[(1,1)],continuations=[1]); rr=recursive.returns(set())
    require(not rr[1] and recursive.reached([1],set(),rr,False)=={1}, 'circular return proof')
    require(recursive.reached([1],set(),rr,True)=={1,2}, 'stress recursion control')
    # A guard has both flow arms, but a subsequent table dispatch has only
    # the explicit arms. Node 3 follows node 2 numerically and is not a case.
    switch=fixture([COND,SWITCH,RET,STOP,STOP,STOP],jumps=[(1,4)],cases=[(2,(5,6))],continuations=[1]); sr=switch.returns(set())
    require(switch.reached([2],set(),sr,False)=={2,5,6}, 'spurious table fallthrough or default')
    require(switch.reached([1],set(),sr,False)=={1,2,4,5,6} and not sr[1], 'missing default or leaked return')
    # Different owner, selector, length, ordering and canonical spelling must
    # fail even if the surrounding file can be re-signed by the test.
    rows={0x10:(0x8,0x15,0x20,0),0x30:(0x28,0x36,0x24,4)}
    a=b'0x10\t0x8\t0x15\t0x20\t0x0\n'; b=b'0x30\t0x28\t0x36\t0x24\t0x4\n'
    require(manifest(HDR+a+b,rows)==[0x10,0x30] and not manifest(HDR,rows),'canonical subset')
    bad=[HDR+b+a,HDR+a+a,HDR+a.replace(b'0x8',b'0x9'),HDR+a.replace(b'0x15',b'0x16'),HDR+a.replace(b'0x20',b'0x24'),HDR+a.replace(b'0x0\n',b'0x4\n'),HDR+a.replace(b'0x10',b'0x010'),HDR+a.replace(b'\n',b'\r\n')]
    for raw in bad:
        try:manifest(raw,rows)
        except ValueError:continue
        raise AssertionError('accepted changed identity')
    print(json.dumps({'inputs':'invented only','strict_new_edges':strict['new_edges'],'stress_new_edges':stress['new_edges'],'all_origins_checked':20,'recursive_false_return_denied':True,'table_fallthrough_and_extra_default_denied':True,'manifest_denials':len(bad)},sort_keys=True))

if __name__=='__main__':main()
