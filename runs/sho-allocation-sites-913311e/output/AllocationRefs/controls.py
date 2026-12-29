"""Invented inert tuples and graph labels. No game files or operation evaluation."""
from pathlib import Path
import json
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
from refs import Graph, HEADER, Screen, Window, approved, check_change, need, owner_closure, raw_refs, trace


def controls():
    successes=[]; refusals=[]
    def check(name,flag):
        need(flag,name); successes.append(name)
    def reject(name,fn,*args):
        try:
            fn(*args)
        except ValueError:
            refusals.append(name); return
        raise ValueError('unexpected acceptance: '+name)
    p=0x4010ab; q=p+0x31
    first=Window(p,p-28,p-3,27,p+5,p+12)
    second=Window(q,p-28,q-4,8,q+5,q+14)
    windows={p:first,q:second}; line=first.line(); full=HEADER+line+second.line()
    check('two separated windows',approved(full,windows,{})=={p,q})
    check('empty subset',not approved(HEADER,windows,{}))
    check('non-held subset',approved(HEADER+line,windows,{q:{'hold'}})=={p})
    for label,data in [('reordered',HEADER+second.line()+line),('duplicate',full+second.line()),
                       ('empty',b''),('missing LF',full[:-1]),('CRLF',full.replace(b'\n',b'\r\n')),
                       ('BOM',b'\xef\xbb\xbf'+full),('space',HEADER+b' '+line),('quote',HEADER+b'"'+line),
                       ('blank',full+b'\n'),('padded',HEADER+line.replace(b'0x',b'0x0',1)),
                       ('upper',HEADER+line.upper()),('surplus',full[:-1]+b'\t\n')]:
        reject(label,approved,data,windows,{})
    for i,key in enumerate(HEADER.rstrip().decode().split('\t')):
        cells=line.rstrip().split(b'\t'); cells[i]=b'allocate_array' if key=='service' else b'0x418888'
        reject('changed '+key,approved,HEADER+b'\t'.join(cells)+b'\n',windows,{})
    reject('partially shared witness',Screen,{p:first,p+1:Window(p+1,p-28,p-1,9,p+6,p+9)})
    for kind,src,dest in [('shifted own return',p,p+6),('own-typed-return',q,p+5),('target-call',p,p+5),
                         ('owner entry',q,p-2),('dispatch-start',p,p),('unowned-target',q,p+2),
                         ('typed-STORE-const',p,p+5),('foreign-resume',q,p+5),('handler',q,p+11)]:
        s=Screen(windows); s.arrival(src,dest,kind)
        reject(kind,approved,full,windows,s.holds)
    s=Screen(windows)
    s.arrival(q,p-3,'intact push'); s.arrival(q,p+2,'unaligned pattern',possible=True)
    s.arrival(p,p+5,'own-resume'); s.arrival(p,p+5,'own-typed-return'); s.arrival(q,p+12,'after-window')
    check('exact exceptions only',not s.holds and len(s.events[p])==2)
    s.protect({p-3},'handler'); reject('handler at producer',approved,full,windows,s.holds)
    for phase in range(4):
        s=Screen(windows); data=b'!'+bytes(phase)+struct.pack('<I',p+1)
        raw_refs(data,bytearray(len(data)),s)
        reject('unaligned word phase '+str(phase),approved,full,windows,s.holds)
    for marker,label in ((0,'unlisted'),(1,'listed'),(2,'overlap only')):
        s=Screen(windows); data=bytearray(0x1100); tags=bytearray(len(data))
        data[0x1090:0x1092]=b'\x75\x19'; tags[0x1090]=marker
        raw_refs(data,tags,s)
        if marker==2: check(label,not s.holds and s.events[p][0][0]=='possible')
        else: reject(label+' rel8',approved,full,windows,s.holds)
    g=Graph(50); g.direct.update({1:10,10:1,25:42}); g.next[1]=1; g.next[10]=2; g.next[12]=8
    check('stop cuts cycle',set(g.closure([1]))=={1,2,10,12,20})
    check('conditional local resume',trace(g.closure([1],{20}),42)==['0x1','0xa','0xc','0x14','0x19','0x2a'])
    check('foreign stop not reopened',42 not in g.closure([1],{19,21}))
    check('lexical closure distinct',owner_closure({1:{2},2:{1,3}},[1])=={1,2,3})
    old=b'0xa\t2\t3\t0x4\tABC\tstop\t\tinstruction:ABC\n'
    new=b'0xa\t2\t3\t0x4\tABC\tnative\t\t\n'
    check_change(old,new)
    for field,token in enumerate((b'0xb',b'4',b'8',b'0x2',b'XYZ',b'service',b'0x9',b'xx\n')):
        row=new.split(b'\t'); row[field]=token; reject('successor field '+str(field),check_change,old,b'\t'.join(row))
    for reason in (b'offline:site',b'call-thunk',b'import:local',b'indirect-or-local-branch'):
        reject('protected '+reason.decode(),check_change,old.replace(b'instruction:ABC',reason),new)
    reject('branch relabel',check_change,old.replace(b'ABC',b'JZ'),new.replace(b'ABC',b'JZ'))
    return dict(positive=len(successes),refused=len(refusals),accepted_controls=successes,negative_controls=refusals)


if __name__=='__main__':
    print(json.dumps(controls(),sort_keys=True,indent=2))
