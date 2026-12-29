"""Invented graph-only controls, no game assets and no machine semantics."""
from pathlib import Path
import json
import sys
from collections import defaultdict
sys.path.insert(0,str(Path(__file__).resolve().parent))
import exposure as x


def controls():
    passed=[]
    def check(name,ok):
        x.require(ok,name);passed.append(name)
    def reject(name,fn):
        try: fn()
        except ValueError: passed.append(name)
        else: raise ValueError('unexpectedly accepted '+name)
    # Abstract node IDs are unrelated to any guest, instruction or procedure.
    g=x.Index.__new__(x.Index)
    g.kind=[x.STOP,x.CALL,x.RET,x.JUMP,x.CALL,x.RET,x.RET,x.SWITCH,x.STOP,x.FORK,x.CALL,x.CALL,x.RET,x.STOP,x.SEQ,x.RET]
    g.addr=list(range(len(g.kind)));g.at=lambda n:n
    g.owner=[0,1,1,3,4,4,6,7,7,9,10,11,11,13,14,14]
    g.next=[0,2,0,0,5,0,0,0,0,0,0,12,0,0,15,0]
    g.to=[0,3,0,3,6,0,0,0,0,6,6,11,0,0,0,0]
    g.arms={7:(8,9)};g.sources=defaultdict(list)
    for i,d in enumerate(g.to):
        if d:g.sources[d].append(i)
    for d in g.arms[7]:g.sources[d].append(7)
    matched=g.productive(); barriers={6}; protected=g.productive(barriers)
    check('loop cannot certify a call resume',not matched[3] and not matched[1] and set(g.visit([1],matched))=={1,3})
    check('liberal shows held continuation without claiming return',set(g.visit([1],None))=={1,2,3})
    check('ordinary nested return proof needs both ends',matched[4] and not matched[10])
    check('unrelated resumes never joined',set(g.visit([4],matched))=={4,5,6})
    check('no promotion through recursion-only cycle',not matched[11] and set(g.visit([11],matched))=={11})
    check('barrier removes parent proof but retains frontier',not protected[4] and set(g.visit([4],protected,barriers))=={4,6})
    check('complete alternatives, not arbitrary jump',matched[7] and not protected[7] and set(g.visit([7],matched))=={7,8,9,6})
    check('no implicit adjacency after a stop',not matched[13] and matched[14] and set(g.visit([13],None))=={13})
    check('entry membership cannot expose other owner',x.owner_slice(g,4,matched)=={4,5})
    reject('noncanonical empty packet',lambda:x.manifest(x.HEADER.replace(b'\n',b'\r\n')))
    reject('extraneous packet',lambda:x.manifest(x.HEADER+b'0x7\textra\t0x8\t0x9\t0x1\t00000001-00000007\n'))
    reject('wrong header',lambda:x.manifest(b'entry\tname\n'))
    check('empty is identity',x.manifest(x.HEADER) is False)
    return {'scope':'invented metadata only','passed':passed}


if __name__=='__main__':print(json.dumps(controls(),indent=1))
