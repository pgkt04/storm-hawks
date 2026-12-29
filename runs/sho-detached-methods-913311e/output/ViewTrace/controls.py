"""Artificial text only. Reject corrupt coordinates even when table counts agree."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from trace import check_aliases, detached, pc_query, require

source = b'// view\ncase 0x11:\n// guest 0x11 size=2 ops=3 kind=plain\n// view\ncase 0x16:\n// guest 0x16 size=1 ops=4 kind=plain\n'
site = (b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
        b'0x11\t2\t3\t\tFIRST\tplain\t\t\n0x16\t1\t4\t\tNEXT\tplain\t\t\n')
loc = b'entry\tend\tpc\tline\n0x11\t0x17\t0x11\t2\n0x11\t0x17\t0x16\t5\n'
expected = {17:('0x11','0x17','2','3','FIRST'),22:('0x11','0x17','1','4','NEXT')}
lines = detached(expected,source,site,loc)
require(lines=={'0x11':2,'0x16':5},'positive text control')
bodies = {'0x11':dict(ranges=[[17,19],[22,23]],complete=True),'0x30':dict(ranges=[[48,54]],complete=False),
          '0x45':dict(ranges=[[69,70]],complete=True)}
for pc,want in {17:'review.cpp:2',18:'offcut',19:'span-hole',21:'span-hole',22:'review.cpp:5',23:'outside-trial',
                48:'held-incomplete',53:'held-incomplete',54:'outside-trial',69:'issued-W42-body'}.items():
    require(pc_query(pc,expected,bodies,{'0x45'},lines)[-1]==want,f'bad classification {pc}')

bad = [
    (source.replace(b'case 0x16:',b'case 0x11:'),site,loc),
    (source.replace(b'case 0x11:',b'// case 0x11:'),site,loc),
    (source+b'case 0x44:\n',site,loc),
    (source+b'// guest 0x44 size=2 ops=3 kind=plain\n',site,loc),
    (source.replace(b'ops=4',b'ops=2'),site,loc),
    (source,site.replace(b'\t\tFIRST',b'\t0x11\tFIRST'),loc),
    (source,site.replace(b'NEXT',b'FIRST'),loc),
    (source,site,loc.replace(b'\t2\n',b'\t3\n')),
    (source,site,loc.replace(b'0x17',b'0x16')),
    (source,site,loc.replace(b'0x16\t5',b'0x15\t5')),
    (source,site,loc.replace(b'0x11\t0x17',b'0x16\t0x17')),
    (source,site,loc.replace(b'\n',b'\r\n')),
    (source,site,loc.replace(b'\t5\n',b'\t05\n')),
]
for i,args in enumerate(bad):
    try:
        detached(expected,*args)
    except ValueError:
        continue
    raise ValueError(f'accepted coordinate mutation {i}')
labels = [dict(source='members',role='method',witness=w,target='0x20') for w in ['0xb0','0xa0']]
labels.append(dict(source='slots',role='slot',witness='0xc0',target='0x30'))
seeds = {'0x20':'0xa4,0xb4','0x30':'0xc0'}
check_aliases(labels,seeds)
for mutant in (labels[1:],labels+labels[1:2],[dict(labels[0],witness='0xb4'),*labels[1:]]):
    try:
        check_aliases(mutant,seeds)
    except ValueError:
        continue
    raise ValueError('accepted alias mutation')
print('PASS: split ranges, 10 exact PC distinctions, 13 rejected coordinate mutations, 3 rejected alias mutations')
