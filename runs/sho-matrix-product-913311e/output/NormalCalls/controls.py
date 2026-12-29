"""Invented tuples, ownership labels and def/use nodes only. No guest operation is run."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from audit import *

def rejects(f,why):
    try:f()
    except (ValueError,UnicodeError):return
    raise AssertionError('accepted '+why)

def main():
    # Disjoint extents and exactly equal vector bases versus equality/partial
    # overlap across the 12/64 boundary. Compare against finite byte sets.
    probes=0
    for ds in __import__('itertools').product(range(16,100,4),repeat=3):
        spans=[set(range(a,a+w)) for a,w in zip(ds,WIDTH)];ok=not spans[1]&spans[2] and not spans[0]&spans[2] and (spans[0]==spans[1] or not spans[0]&spans[1]);assert ok==alias_ok(ds);probes+=1
    def row(pc,ds):return ('\t'.join([hex(pc),hex(0x1000),hex(pc+5),hex(T),hex(SLOT),'normal_product',*map(hex,ds)])+'\n').encode()
    one=row(0x1100,(20,32,48));two=row(0x1200,(100,100,32));valid={one,two}
    good=HEADER+one+two;assert len(select(good,digest(good),valid,None))==2
    for why,b in [('CRLF',good.replace(b'\n',b'\r\n')),('duplicate',HEADER+one+one),('reordered',HEADER+two+one),('unpinned',HEADER+two),('leading zero',good.replace(b'0x1100',b'0x01100')),('forged unsigned',good.replace(b'0x1105',b'-0x1105')),('absent row',HEADER+row(0x1300,(20,32,48)))]:
        rejects(lambda:select(b,digest(good) if why=='unpinned' else digest(b),valid,None),why)
    for why,ds in [('arg overlap',(8,32,48)),('unaligned',(17,32,48)),('mixed equality',(32,20,32)),('source overlap',(100,48,40)),('partial vector overlap',(20,24,48)),('wrap',(0xfffffffc,32,48))]:rejects(lambda:fields(row(0x1100,ds)),why)
    # Synthetic register metadata. A conditional definition is not a must-kill;
    # a subregister cannot kill its full dword, or the other EFLAGS byte.
    reg=lambda p,n:['register',p,n];const=['const',0,4]
    need(uses([['COPY',reg(4,1),[const]],['COPY',reg(12,4),[reg(4,4)]]])[0]=={5,6,7},'partial register')
    need(uses([['CBRANCH',None,[const,reg(0x206,1)]],['COPY',reg(8,4),[const]],['COPY',reg(12,4),[reg(8,4)]]])[0]=={0x206,8,9,10,11},'conditional overwrite')
    need(uses([['COPY',reg(0x280,1),[const]],['COPY',reg(12,4),[reg(0x280,2)]]])[0]=={0x20b},'packed flag byte')
    need(uses([['COPY',reg(0x10a2,1),[const]],['COPY',reg(12,4),[reg(0x10a2,2)]]])[0]==CC,'partial x87 status')
    copied=[['COPY',reg(12,4),[reg(0,4)]],['CALLIND',None,[reg(12,4)]]];need(aliases(copied,EAX)[1]==['result-dependent indirect destination'],'result alias control');need(aliases([['COPY',reg(0,4),[const]],*copied],EAX)[1]==[],'killed result alias')
    # Fabricated emitted text: unrelated second case must be byte-identical;
    # a stale labeled row cannot silently become a service.
    p=0x1100;s='normal_product';graph=[['CALL',None,[['ram',0x2300,4]]]];comment=json.dumps(graph,separators=(',',':')).encode();prefix=b'case 0x1100:\n// guest 0x1100 size=5 ops=3 kind=';tail=b'case 0x1105:\nreturn retained_boundary();\n';prior=prefix+b'stop\nreturn stop(0x1100,"CALL","call-thunk"); // '+comment+b'\n'+tail;expected=prefix+b'service\nlocal_call(m,0x1100,Service::normal_product);\n'+tail
    from projection import projected_case
    need(projected_case(prior,p,s,graph)==expected,'unrelated case bytes');rejects(lambda:projected_case(prior+prior,p,s,graph),'duplicated case');rejects(lambda:projected_case(prior.replace(b'call-thunk',b'other-stop'),p,s,graph),'wrong effect origin')
    print(json.dumps(dict(invented_overlap_triples=probes,malformed_ledgers=7,invalid_extent_forms=6,register_alias_controls=6,case_projection_controls=3)))
if __name__=='__main__':main()
