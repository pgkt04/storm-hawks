"""Unexecuted invented Win64-shaped byte buffers; positive/negative dispatch controls."""
import json
import runpy
import sys
from pathlib import Path

here=Path(__file__).resolve().parent; root=Path(sys.argv[1]).resolve()
sys.path.insert(0,str(here/'tools/lift/whole'))
import thread_physical as ph
import thread_link as tl
Image=runpy.run_path(str(here/'tests/test_thread_link.py'))['Image']
mx=tl.module(root/'runs/sho-matrix-data-913311e/output/MatrixBinding/tools/lift/whole/check_matrix_binding.py',tl.MATRIX,'_fixture_mx')
p=Image(); labels=dict(body=0x100,sig=0x500,alloc=0x780,throw=0x7a0,blocked=0x2180,mutex=0x880,current=0x890,finish=0x910,frame=0x920)
names=['prior','mutex_create','current_thread']; frame=0x128; client=0x208; sig_tab=0x2130; body_tab=0x2110; default=0x650;finish=0x320
p.put(0x21c0,b'service\0');p.put(0x21d0,b'not a declared direct import\0')
U=ph.U.pack;I=ph.I.pack; hx=bytes.fromhex

def rel(at,op,dest):
    op=hx(op);return op+I(dest-at-len(op)-4)

def asm(at,parts):
    start=at; buf=bytearray()
    for s in parts:
        b=s if isinstance(s,bytes) else hx(s) if isinstance(s,str) else rel(at,*s)
        buf.extend(b);at+=len(b)
    p.put(start,buf);return bytes(buf)

asm(0x100,['4881ec480300004c8984244003000048898c24',U(client),'44898c2400020000'])
asm(0x120,['488d8c24',U(frame),'48894c2450',('e8',labels['frame']),'488b54245048899424',U(0x150)])
sel=asm(0x148,['8b84240002000083c00089c148894c243083e802',('0f87',0x300),'488b4c2430',('488d05',body_tab),'48630c884801c8ffe0'])
asm(finish,['488d8c24',U(0x150),('e8',labels['finish']),'904881c448030000c3'])
abi=asm(0x500,['44894424388b44243848894424304883e802',('0f87',default),'488b4c2430',('488d05',sig_tab),'48630c884801c8ffe0'])
asm(default,['b918000000',('e8',labels['alloc']),'4889c18b44243c8901',('488d05',0x21c0),'48894108',('488d05',0x21d0),'48894110',('488d15',labels['blocked']),'31c04189c0',('e8',labels['throw'])])
for table,targets in ((body_tab,[0x188,0x200,0x260]),(sig_tab,[0x590,0x5c0,0x600])):
    p.put(table,b''.join(I(v-table) for v in targets))
for va,dest in ((0x200,labels['mutex']),(0x260,labels['current'])):
    asm(va,['488b8c24',U(client),'488d9424',U(frame),('e8',dest),('e9',finish)])
asm(0x600,['488b442420c700',U(0),'c6400400c6400501c6400600c7400804000000'])

def run():return ph.dispatch_contract(mx,p,labels,names,[0x270],True)
original=run(); refusals=[]
for name,addr,data in [('alias current to old case',body_tab+8,I(0x200-body_tab)),('old ordinal now calls new handler',body_tab+4,I(0x260-body_tab)),
                       ('new signature consumes stack word',0x607,U(1)),('returns AX, not DWORD',0x616,U(2)),
                       ('wrong live Client',0x264,U(client+8)),('wrong Frame',0x26c,U(frame-8)),
                       ('dispatch to old mutex helper',0x271,I(labels['mutex']-0x275)),('alternate finish',0x276,I(finish+8-0x27a)),
                       ('alternate finish capture',finish+4,U(0x158)),('finish calls different helper',finish+9,I(labels['mutex']-finish-13)),
                       ('Frame is a second stack object',0x124,U(frame+16)),('incoming Client stored elsewhere',0x113,U(client+8)),
                       ('unknown service no refusal',0x21d0,b'X'),('bounds miss unknown guard',0x500+abi.index(hx('0f87'))+2,I(0)),
                       ('unknown uses non-Blocked type',default+45,I(0)),('old selector extent',0x500+abi.index(hx('4883e802'))+3,b'\x01')]:
    old=bytes(p.data[addr:addr+len(data)]);p.put(addr,data)
    try:run()
    except (ValueError,AssertionError):refusals.append(name)
    else:raise AssertionError('accepted '+name)
    finally:p.put(addr,old)
assert run()==original
print(json.dumps({'synthetic':original,'refused':refusals},indent=2))
