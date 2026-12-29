"""Wholly invented label graphs and malformed canonical input bytes. No package or guest input."""
from pathlib import Path
from collections import defaultdict
import json,sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import paths as p

class Toy(p.Graph):
    def __init__(self,n):
        self.pc=list(range(n+1));self.k=[p.STOP]*(n+1);self.owner=[0]+[1]*n;self.nxt=[0]*(n+1);self.dst=[0]*(n+1);self.rev=defaultdict(list);self.arm={};self.term={};self.initial=11;self.second=12;self.init=9
    def id(self,x):return x if 0<x<len(self.pc) else 0
    def set(self,u,k,n=0,d=0,arms=()):
        self.k[u]=k;self.nxt[u]=n;self.dst[u]=d
        if d:self.rev[d].append(u)
        if arms:self.arm[u]=arms
        for v in arms:self.rev[v].append(u)

def require(flag,what):
    if not flag:raise AssertionError(what)

def main():
    g=Toy(37)
    # Two unrelated labels call the same old returning target, with different own continuations.
    g.set(1,p.CALL,2,5);g.set(2,p.RET);g.set(3,p.CALL,4,5);g.set(4,p.RET);g.set(5,p.BR,6,8);g.set(6,p.RET);g.set(8,p.STOP)
    # A review-only initializer has a nonreturning first child. Its second child is not an independent normal edge.
    g.set(9,p.INIT,10,11);g.set(10,p.RET);g.set(11,p.STOP);g.set(12,p.RET)
    # A table points only to listed arms, never implicit default or fallthrough.
    g.set(13,p.SW,arms=(18,20));g.set(14,p.RET);g.set(17,p.RET);g.set(18,p.RET);g.set(20,p.STOP)
    # Pure recursion with unreachable local RET must not bootstrap its own returnability.
    g.set(21,p.CALL,22,21);g.set(22,p.RET)
    # Two nested calls: an old target label need not be reachable from its own caller entry.
    g.set(23,p.CALL,24,11);g.set(24,p.CALL,25,5);g.set(25,p.RET)
    # A stopped selector must not enter an adjacent method, its literal alias, or a handler.
    g.set(26,p.STOP);g.set(27,p.JMP,d=29);g.set(29,p.CALL,30,31);g.set(30,p.RET);g.set(31,p.FLOW,32);g.set(32,p.RET)
    g.set(33,p.FLOW,34);g.set(34,p.CALL,35,31);g.set(35,p.RET);g.set(36,p.RET);g.owner[36]=0;g.k[36]=p.STOP
    r=g.returns();clean=g.returns({31});require(r[1] and r[3] and not r[9] and r[12] and not r[21] and not r[23] and r[24],'least fixed point')
    def walk(roots,loose=False,cut=frozenset(),ret=r):return g.walk(roots,ret,loose,cut)[0]
    require(walk([1])=={1,2,5,6,8} and 4 not in walk([1],True) and 2 not in walk([3]),'crossed resumes');require(walk([9])=={9,11} and walk([9],True)=={9,10,11,12},'initializer lacked provenance');require(walk([13])=={13,18,20},'switch leaked labels');require(walk([23])=={23,11} and 24 in walk([23],True),'nominal caller was used');require(walk([26])=={26} and walk([27])=={27,29,30,31,32} and walk([27],cut={31},ret=clean)=={27,29,31},'special cutoff or stopped caller')
    for loose in (False,True):
        by_origin={u:walk([u],loose) for u in range(1,38)}
        for dest in range(1,38):require(p.preimage(g,{dest},r,loose)=={u for u,s in by_origin.items() if dest in s},'reverse origin mismatch '+str(dest))
    g.set(37,p.JMP,d=27);require(37 in p.preimage(g,{27},r,False),'external edge mutation not visible')
    require(p.selection(p.HEADER+p.ROW) and not p.selection(p.HEADER),'selector identities'); bad={
       'computed-control':p.HEADER+b'0x44ff10\tcancelCallback\t0x890070\t0x8a5018\t0x44fe20\t0044fe20-0044ff18\n',
       'dup':p.HEADER+2*p.ROW,'crlf':(p.HEADER+p.ROW).replace(b'\n',b'\r\n'),'clipped':p.HEADER+p.ROW.replace(b'438\n',b'437\n'),'upper':p.HEADER+p.ROW.upper(),'space':p.HEADER+p.ROW.replace(b'\t',b' '),'missing-final-lf':p.HEADER+p.ROW.rstrip(),'blank-row':p.HEADER+b'\n','true-entry-is-not-lower':p.HEADER+p.ROW.replace(b'0x43d430',b'0x43d3b0',1),'other-slot':p.HEADER+p.ROW.replace(b'0x8a4ee8',b'0x8a4eec')}; rejected=[]
    for tag,raw in bad.items():
        try:p.selection(raw)
        except ValueError:rejected.append(tag)
        else:raise AssertionError('bad manifest accepted: '+tag)
    print(json.dumps({'invented_nodes':37,'reverse_preimage_vs_all_origins_and_destinations_per_model':37*37,'models':2,'adverse':rejected,'crossed_resume':False,'implicit_switch_fallthrough':False,'normal_initializer_second_via_blocked_first':False,'liberal_own_resume_only':True,'unproductive_recursion_returned':False,'external_jump_detected':True,'old_shared_caller_before_blocked':False,'after_guard_no_resume':True},sort_keys=True,indent=2))
if __name__=='__main__':main()
