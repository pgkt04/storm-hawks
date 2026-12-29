"""All labels, sections, tables and bytes here are invented test records, never executed."""
import copy
import json
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from check import authority, HEADER, project_blocks
from physical import need, tables, selector, call_literal, word
from reach import Labels


def main():
    rejected=[]
    def reject(label,fn):
        try:fn()
        except (ValueError,IndexError,KeyError,struct.error):rejected.append(label)
        else:raise ValueError('negative fixture passed: '+label)
    # Real table readers, entirely independent little-endian fixture records.
    class Fixture:
        def __init__(self):self.b=bytearray(0x600);self.shift=0;self.base=0x210000;self.ends={0x260:0x2e0}
        def at(self,va,n,section=None):need(0<va<=len(self.b)-n and n>0,'fixture section overflow');return va
    im=Fixture();sy={b'program':0x80,b'client':0xc0,b'blocks':0x100,b'edges':0x150,b'part_00000040':0x210,b'fn_00000052':0x260}
    blocks=[(0x40,0x48,0x52,b'part_00000040'),(0x52,0x57,0x52,b'fn_00000052')];edges=[(0x41,0x90,0x46,0,0,0,0)]
    im.b[0x80:0x88]=b'\x48\x8d\x05'+struct.pack('<i',0xc0-0x87)+b'\xc3';struct.pack_into('<I4x4Q',im.b,0xc0,0x90,im.base+0x100,2,im.base+0x150,1)
    for i,(a,z,e,k) in enumerate(blocks):struct.pack_into('<III4xQ',im.b,0x100+i*24,a,z,e,im.base+sy[k])
    struct.pack_into('<QQQI4xQQQ',im.b,0x150,*edges[0]);tables(im,sy,0x90,blocks,edges)
    for label,p in [('detached accessor',0x83),('stale active blocks',0xc8),('extra entry',0xd0),('extra active edge',0xe0),('minimum as entry',0x108),('gap merged',0x104),('wrong physical part',0x110),('wrapper mapped to part',0x128),('foreign direct target',0x158),('wrong resume',0x160),('frame escalation',0x168),('changed frame partner',0x180)]:
        bad=copy.deepcopy(im);bad.b[p]^=1;reject(label,lambda:tables(bad,sy,0x90,blocks,edges))
    split=project_blocks([(0x40,0x60,0,b'orphan_00000040')],{0x40:0x52},{0x52});need(split==[(0x40,0x52,0x52,b'part_00000040'),(0x52,0x60,0x52,b'fn_00000052')],'contiguous nonminimum split')
    header=bytes.fromhex('48 83 ec 50 48 89 4c 24 40 89 54 24 3c 8b 44 24 3c 89 44 24 28');labels=[0x52,0x56];prefix=header+b'\x2d'+word(labels[0])+b'\x74\x0f\xeb\x00\x8b\x44\x24\x28\x2d'+word(labels[1])+b'\x74\x0a\xeb\x1c';pc=0x260;im.b[pc:pc+len(prefix)]=prefix
    default=pc+len(prefix)+0x1c;im.b[default:default+4]=b'\x8b\x4c\x24\x3c';arms,dflt,_,_=selector(im,pc,labels);need(list(arms)==labels and dflt==default,'sparse fixture')
    for label,offset in [('changed selector key',len(header)+1),('wrong incoming PC spill',16),('overlapping key spill',len(header)-1),('foreign arm',len(header)+6),('wrong default key',default-pc+3)]:
        bad=copy.deepcopy(im);bad.b[pc+offset]^=(0x40 if label in ('overlapping key spill','foreign arm') else 1);reject(label,lambda:selector(bad,pc,labels))
    r0=b'0x20\tx\t0x90\t0xa0\t0x10\t00000010-00000015;00000020-00000028\n';r1=r0.replace(b'0x20\tx',b'0x30\ty');rows={32:r0,48:r1}
    need(authority(HEADER,rows)==set() and authority(HEADER+r0,rows)=={32} and authority(HEADER+r0+r1,rows)=={32,48},'canonical approval subsets')
    for label,text in [('duplicate',r0+r0),('reordered',r1+r0),('CRLF',r0.replace(b'\n',b'\r\n')),('clipped',r0.replace(b'0015',b'0014')),('bare alias',r0.replace(b'0x20\tx',b'0x10\tx')),('wrong slot',r0.replace(b'0xa0',b'0xa1'))]:reject(label,lambda:authority(HEADER+text,rows))
    # Independent synthetic rows, not assembly; CALL has no unconditional resume.
    cols=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
    data=cols+b'0x100\t5\t0\t0x100\tCALL\tcall\t0x200\t\n0x105\t1\t0\t0x100\tRET\tret\t\t\n0x200\t1\t0\t0x200\tJMP\tswitch\t\t\n0x210\t1\t0\t0x200\tEND\tstop\t\theld\n0x218\t1\t0\t0x200\tJMP\tbranch\t0x200\t\n'
    bl=[(0x100,0x106,0x100,b'one'),(0x200,0x219,0x200,b'two')];g=Labels(data,{},set(),bl,{0x200:(0x210,0x218)});r=g.may_return();s=g.reachable([0x100],r)
    need(s=={0x100,0x200,0x210,0x218} and not r[0] and g.reachable([0x100],None)==s|{0x105},'signed switch-only reachability and no-return cut')
    positive=Labels(data.replace(b'END\tstop\t\theld',b'RET\tret\t\t'),{},set(),bl,{0x200:(0x210,0x218)});r=positive.may_return();need(r[0] and 0x105 in positive.reachable([0x100],r),'conditional matched return')
    return {'positive':['two active spans and exact ordinary edge','contiguous below-entry split','sparse selector','empty/proper/full approvals','nonreturning switch cut','conditional matched return'],'refused':rejected}


if __name__=='__main__':print(json.dumps(main(),indent=2))
