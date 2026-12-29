"""Invented static data. Exercises exclusions only; no guest behavior or emulation."""
from pathlib import Path
import runpy
import struct

s = runpy.run_path(str(Path(__file__).with_name('screen.py')))
Section, Site = s['Section'], s['Site']
B = 0x900008
E = B+20
A = 0x401010


def check(ok, msg):
    if not ok:
        raise RuntimeError(msg)


def refuse(fn, *args):
    try:
        fn(*args)
    except ValueError:
        return
    raise RuntimeError('malformed input not refused')


def words_control():
    v = 0x413250; w = v.to_bytes(4,'little'); raw = bytearray(44)
    # Include all four alignments; last value straddles two sections mapped back
    # to back from *nonconsecutive* file offsets. The other seam has a VA gap.
    for pos in (0,5,10,15):
        raw[pos:pos+4] = w
    raw[19:21] = w[:2]; raw[31:33] = w[2:]; raw[33:35] = w[:2]; raw[40:42] = w[2:]
    secs = [Section('x',0x1010,0x1025,0),Section('y',0x1025,0x1029,31),Section('z',0x102a,0x102c,40)]
    hits = s['scan_words'](raw,secs,{v})
    check(hits[v] == [('x',0x1010+n) for n in (0,5,10,15,19)], 'four-phase/region-seam scan')
    hits = {A:[('.rdata',B),('.rdata',B+4),('.text',0x700001)],A+2:[('x',0x801)],A+3:[('y',0x803)]}
    problems,adjacent = s['body_issues'](A,A+3,B,hits)
    check(problems == {'entry-alias':[f'.rdata:{B+4:#x}>{A:#x}',f'.text:0x700001>{A:#x}'],
                       'body-interior-reference':[f'x:0x801>{A+2:#x}']},'exactly one allowed source and all interior bytes')
    check(adjacent == [f'y:0x803>{A+3:#x}'],'exclusive-end off by one')
    check('selected-cell-missing' in s['body_issues'](A,A+3,B+8,hits)[0],'invented substitute witness')


def inspect(values,statuses, *, missing=(), newly_owned=(), hits=None, allowed=(0x401081,), right=0):
    # Byte array is just fixture data, with no PC/P-Code evaluation. Constructor
    # fields are the read-only geometry used by Image.word and Image.slice.
    image = s['Image'].__new__(s['Image']); lo = min(values)-32; end = max(values)+32
    size = end-lo; rsize = 4*len(values)+16
    text = Section('.text',lo,end,0); ro = Section('.rdata',B-8,B-8+rsize,size)
    image.sections=[text,ro]; image.named={'.text':text,'.rdata':ro}; image.directories=[]
    raw = bytearray(b'\x91'*size+bytes(rsize)); image.raw=raw
    rows={}; found={}; owners={}; e=B+4*len(values)
    old_votes=[v for v,status in zip(values,statuses,strict=True) if status=='known']
    for i,(v,status) in enumerate(zip(values,statuses,strict=True)):
        c=B+4*i; struct.pack_into('<I',raw,size+8+4*i,v)
        rows[c]={'entry':hex(v),'run_start':hex(B),'run_end':hex(e),'status':status,'listing':'listed',
                 'known':str(len(old_votes)),'distinct':str(len(set(old_votes)))}
        is_known=status=='known' or v in newly_owned
        if v not in missing:
            if is_known: owners[v]=True
            found[v]=Site(1,v if is_known else None,'MOV','native',v,'RET')
    struct.pack_into('<I',raw,size+8+4*len(values),right)
    return s['run_issues'](image,B,e,rows,set(allowed),hits or {},found,owners,lambda pc,n:pc if pc in owners else None)


def runs_control():
    v=[A,A+16,A+32,A+48,A+64]; statuses=['known']*3+['anchored']*2
    base = inspect(v,statuses,hits={B:[('.text',0x401081)],E:[('.text',0x411111)]})
    check(not base[0] and base[-1]==[f'.text:0x411111>{E:#x}'],'exterior fence is not interior')
    got=inspect(v,statuses,hits={B:[('.text',0x401082)],B+1:[('.data',0xa00001)]},right=A)[0]
    check(set(got)=={'unaccounted-base-word','table-interior-reference','text-valued-delimiter'},'unaligned table target and delimiter veto')
    skip=inspect(v,statuses,missing=[v[3]],allowed=())[0]
    check(set(skip)=={'uncorroborated-word','no-corroborated-base-installers'},'missing word and missing installer')
    only_one=inspect(v[:3],['known','anchored','anchored'],newly_owned=v[1:3])
    check(len(only_one[3])==1 and len(only_one[4])==2 and set(only_one[0])=={'fewer-than-two-known-targets','no-frozen-cell-majority','no-frozen-target-majority'},'later owners must not vote')
    got=inspect([A,A+16,A+32,A+32],['known','known','anchored','anchored'])[0]
    check(set(got)=={'no-frozen-cell-majority'},'half of the cells is not a majority')
    got=inspect([A,A,A,A+16,A+32,A+48],['known']*4+['anchored']*2)[0]
    check(set(got)=={'no-frozen-target-majority'},'duplicate peers must not fill distinct majority')
    lost=inspect(v,statuses,missing=[v[1]])[0]
    check({'known-peer-drift','frozen-vote-count-mismatch'} <= lost.keys(),'disappearing historical peer')
    for v in (0x414250,0x410050):
        got=inspect([v-48,v-32,v],['known','known','anchored'])[0]
        check(set(got)=={'string-shaped-unknown'},'ASCII/UTF16 ambiguity')


def store_control():
    pc1,pc2=0x401090,0x4010a0
    imm=B.to_bytes(4,'little'); words={pc1:b'\xc7\x46\x04'+imm,pc2:b'\xc7\x47\x04'+imm}
    class Fixture:
        def slice(self,section,pc,n):
            return words[pc][:n]
    def accepted(o1,o2,second_dest='edi+0x4'):
        owners={o1:True,o2:True}
        records=[{'base':hex(B),'source_kind':'field','source':hex(pc),'owner':hex(o),'destination':dst}
                 for pc,o,dst in [(pc1,o1,'esi+0x4'),(pc2,o2,second_dest)]]
        found={pc:Site(len(words[pc]),o,'MOV','native',0,'') for pc,o in [(pc1,o1),(pc2,o2)]}
        return s['installer_voters'](Fixture(),records,found,lambda pc,n:found[pc].owner,owners)
    check(accepted(1,2)=={pc1+3,pc2+3},'match by displacement across distinct owners, exact source dword')
    check(not accepted(1,1) and not accepted(1,2,'edi+0x8'),'same owner or evidence/bytes mismatch')
    words[pc2]=b'\xc7\x47\x08'+imm
    check(not accepted(1,2,'edi+0x8'),'different displacement is not corroboration')
    for code in (b'\xc7\x45\x04'+imm,b'\xc7\x04\x24'+imm,b'\xc7\xc0'+imm,b'\xc7\x08'+imm,b'\xc7\x46\xfc'+imm):
        check(s['c7_field'](code) is None,'frame/index/register/non-store/negative field')


def manifest_control():
    head=b'entry\tend_exclusive\tcell\trun_start\trun_end\n'; row=b'0x401010\t0x401011\t0x900008\t0x900008\t0x90001c\n'
    selected={A:(B,B,E)}; valid=head+row
    check(s['proposal'](valid,selected)=={A:A+1} and s['proposal'](head,selected)=={},'pinned proposal / empty closure')
    for data in (valid[:-1],valid.replace(b'\n',b'\r\n'),valid+row,valid.replace(b'0x401010',b'0x0401010'),
                 valid.replace(b'0x90001c',b'0x900020'),valid.replace(b'0x401011',b'0x401010'),
                 valid.replace(b'0x900008\t0x900008',b'0x90000c\t0x900008'),valid.replace(b'end_exclusive',b'end')):
        refuse(s['proposal'],data,selected)


if __name__=='__main__':
    words_control(); runs_control(); store_control(); manifest_control()
    print('PASS: invented four-phase LE32, mapped seams, exact aliases, fence exclusion, frozen-majority and string vetoes, independent stores, manifest refusal')
