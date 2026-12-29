"""Wholly invented, inert field/graph controls; never patch or run any image."""
import json,sys,struct
from collections import Counter
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from linked import selected,HEADER,EXPECTED
from physical import need,tables
from immutable import table_pair,geometry
from text_seal import diff_span

def refused(label,f,*a):
    try:f(*a)
    except ValueError as e:return (label,str(e))
    raise AssertionError('negative control unexpectedly accepted: '+label)
class Store:
    def __init__(self,data,offset=0):self.b=data;self.offset=offset;self.shift=0;self.base=0;self.ends={}
    def at(self,a,n=1,section=None):
        i=a-self.offset;need(n>0 and 0<=i<=len(self.b)-n,'invented range not backed');return i

def vec(*v):return b''.join(struct.pack('<i',x) for x in v)
def checkpoint(vnew=(208,212,208),fields=(0,4,8),oldadd=(4,12,12),span=16):
    # Signed host tables at 40/80; original function starts 200/288; arm offsets (0,4,0).
    a=Store(vec(160,164,160),40);b=Store(vec(*vnew),80);return table_pair(a,b,40,80,200,288,span,fields,0,vec(*oldadd),0,200,12)

def record(testpc=80,target=128,continuation=85,fun=80,kind=0,role=80,block_end=90,consume=True):
    # Invented numeric host records: no parse, transfer or guest action. The 8-byte
    # accessor record is literal shape evidence and remains inert.
    sy={b'program':0,b'client':16,b'blocks':64,b'edges':96,b'example':224};ptr=b'\x48\x8d\x05'+struct.pack('<i',9 if consume else 10)+b'\xc3';program=struct.pack('<I4x4Q',80,64,1,96,1);block=struct.pack('<III4xQ',80,block_end,role,224);edge=struct.pack('<QQQI4xQQQ',testpc,target,continuation,kind,0,0,0);x=Store(ptr+bytes(8)+program+bytes(8)+block+bytes(8)+edge);tables(x,sy,fun,[(80,90,80,b'example')],[(80,128,85,0,0,0,0)])

def gaps(pad=b'\x90',end=20):
    im=Store(bytes(15)+pad+b'xxxx');im.ends={0:15,16:20};return geometry(im,[b'a',b'b'],{b'a':0,b'b':16},0,end)

# Invented field relocation and immutable suffix, never executed. Unequal shifts ensure field bytes differ.

def shiftword(new=608,tail=b'z'):
    b=b'\xe8'+vec(500-105)+b'z';c=b'\xe8'+vec(new-205)+tail;return diff_span(b,c,0,0,6,100,200,lambda a,z,k:(a,z,k)==(500,608,'direct'),Counter())

def main():
    need(selected(HEADER+EXPECTED) and not selected(HEADER),'manifest positive');need(checkpoint()==3,'case partition positive');record();gaps();shiftword()
    bad=[('held role',selected,HEADER+EXPECTED.replace(b'player',b'cancelCallback')),('part promoted to entry',selected,HEADER+EXPECTED.replace(b'0x43d430',b'0x43d3b0',1)),('noncanonical range',selected,HEADER+EXPECTED.replace(b'0043d438',b'0043d439')),('duplicate',selected,HEADER+EXPECTED+EXPECTED),('wrong switch arm',checkpoint,(208,216,208)),('changed hole/default',checkpoint,(208,212,212)),('missing middle slot',checkpoint,(208,212,208),(0,8)),('missing last slot',checkpoint,(208,212,208),(0,4)),('escaped old arm',checkpoint,(208,212,208),(0,4,8),(4,12,12),4),('wrong relocated COFF addend',checkpoint,(208,212,208),(0,4,8),(4,13,12)),('wrong transfer source',record,79),('different physical target',record,80,129),('different continuation',record,80,128,86),('wrong program entry',record,80,128,85,81),('invented frame',record,80,128,85,80,1),('foreign block owner',record,80,128,85,80,0,81),('wrong block endpoint',record,80,128,85,80,0,80,89),('detached program accessor',record,80,128,85,80,0,80,90,False),('hidden padding byte',gaps,b'Q'),('hidden contribution tail',gaps,b'\x90',21),('wrong external target',shiftword,609),('changed immutable suffix',shiftword,608,b'y')];return {'synthetic':True,'authorized':False,'positive':5,'rejected':dict(refused(*x) for x in bad)}
if __name__=='__main__':print(json.dumps(main(),indent=2,sort_keys=True))
