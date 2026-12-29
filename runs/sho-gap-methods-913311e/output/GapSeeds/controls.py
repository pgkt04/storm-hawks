"""Fixture-only structural controls; no guest instructions or values are evaluated."""
from itertools import combinations
from pathlib import Path
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
from sweep import absolute, carrier_class, digest, locate, require, roster, subset


def check():
    bodies={x:{'ranges':[[x,x+4],[x+5,x+10]]} for x in (10,35,110,190)}
    allowed={10,35,190}
    header=b'entry\tranges\n'
    first=b'0xa\t0000000a-0000000d;0000000f-00000013\n'
    second=b'0x23\t00000023-00000026;00000028-0000002c\n'
    denied=b'0x6e\t0000006e-00000071;00000073-00000077\n'
    third=b'0xbe\t000000be-000000c1;000000c3-000000c7\n'
    wires={10:first,35:second,190:third}
    positives=0
    for n in range(len(wires)+1):
        for ordered in combinations(wires,n):
            raw=header+b''.join(wires[x] for x in ordered)
            require(subset(raw,digest(raw),bodies,allowed)==list(ordered),'valid ordered subset')
            positives+=1
    bad=[b'',header[:-1],header+denied,header+first+denied,header+second+first,header+first+first,
         header+first.replace(b'0xa',b'0x0a'),header+first.replace(b'0xa',b'0xA'),header+first[:-1],
         header+first.replace(b'\n',b'\r\n'),header+first.replace(b'0000000d;0000000f-',b''),
         header+first.replace(b'00000013',b'00000014'),header+third+b'\n',header+second+b'\xff']
    for raw,seal in [(raw,digest(raw)) for raw in bad]+[(header,digest(header+first))]:
        try:
            subset(raw,seal,bodies,allowed)
        except ValueError:
            continue
        raise AssertionError('accepted noncanonical or untrusted subset')
    # Each endian window is observed at all alignments, including a terminal offcut.
    marker=0x123489ab
    token=struct.pack('<I',marker)
    for i in range(4):
        data=b'\xff'*i+token+b'\xff'+token
        expected=sorted([(i,'va',marker),(i+5,'va',marker)])
        require(sorted(absolute(data,{marker},{}))==expected,'omitted absolute contact')
    require(list(absolute(token,{}, {marker}))==[(0,'cell',marker)],'missing alias to metadata')
    require(list(absolute(token,{marker+0x400000},{}))==[(0,'numeric-rva',marker+0x400000)],'invented VA origin')
    sections=[(0,8,0x7010,'A'),(8,17,0x8210,'B')]
    require(locate(sections,6)==(0x7016,'A-cross') and locate(sections,9)==(0x8211,'B'),'file/VA conflation')
    # Structural carrier provenance only; labels stand in for signed ranges, not guest operations.
    own=(50,4,17,'','',0)
    another=(54,3,36,'','',0)
    old={p:own for p in range(50,54)}|{p:another for p in range(54,57)}
    checks=[(50,old,'old-start'),(51,old,'owned-interior'),(53,old,'old-untrusted'),
            (55,{},'gap-unknown'),(51,{51:(50,4,0,'','',0)},'old-untrusted')]
    for src,records,expected in checks:
        require(carrier_class(src,2,10,10,records,{},{})==expected,'untrusted old carrier')
    packets={10:(10,4,'',[]),35:(35,4,'',[])}
    lookup={p:entry for entry in packets for p in range(entry,entry+4)}
    extra=[(10,15,'outside-packet'),(10,35,'outside-packet'),(10,10,'unmatched-start'),
           (11,10,'self-interior'),(13,10,'self-boundary'),(36,10,'foreign-trial')]
    for src,target,expected in extra:
        require(carrier_class(src,2,target,10,{},packets,lookup)==expected,'untrusted trial carrier')
    print(f'{positives} valid subsets; {len(bad)+1} malformed, denied or stale rejections; 7 offset/word and {len(checks)+len(extra)} carrier checks passed')


if __name__=='__main__':
    check()
