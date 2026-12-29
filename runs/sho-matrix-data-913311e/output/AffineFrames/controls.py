"""Invented structural controls; no PE, exported row, caller, or generated body is read."""
from collections import defaultdict
import json
from pathlib import Path
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
from audit import (IR, Site, HEADER, ESP, ST, RAM, digest, require, check_call,
                   selected, store, lea, fld, suffix, ret_pop, uses, FLAGS, COND)

passed=[]
refused=[]


def no(label,fn,*args):
    try:
        fn(*args)
    except ValueError:
        refused.append(label)
        return
    raise AssertionError('accepted '+label)


def yes(label,test):
    require(test,label)
    passed.append(label)


def reg(r,w=4):return ['register',r,w]
def c(value):return ['const',value,4]
def temp(value):return ['unique',value,4]


def near(p,target):
    return IR(b'\xe8'+(target-p-5).to_bytes(4,'little',signed=True),[
        ['INT_SUB',reg(16),[reg(16),c(4)]],
        ['STORE',None,[['space','ram',0],reg(16),c(p+5)]],
        ['CALL',None,[['ram',target,4]]]],b'\x08',b'')


entry,child=0x1387,0x2236
call=near(entry,child)
yes('five-byte direct',check_call(entry,child,call) is None)
no('moved PC',check_call,entry+1,child,call)
no('wrong target',check_call,entry,child+3,call)
no('typed wrong target',check_call,entry,child,call._replace(ops=near(entry,child-3).ops))
no('six-byte resume',check_call,entry,child,call._replace(ops=near(entry+1,child).ops))
no('selector mismatch',check_call,entry,child,call._replace(widths=b'\x04'))
no('jump not call',check_call,entry,child,call._replace(code=b'\xe9'+call.code[1:]))

address=['INT_ADD',temp(31),[c(40),reg(16)]]
pointer=IR(bytes.fromhex('8d7c2428'),[address,['COPY',reg(28),[temp(31)]]],b'',b'')
yes('typed ESP displacement',lea(pointer,reg(28))==40)
no('output register alias',lea,pointer,reg(29,1))
no('stale displacement',lea,pointer._replace(code=bytes.fromhex('8d7c2424')),reg(28))
no('scaled ESP SIB',lea,pointer._replace(code=bytes.fromhex('8d7c6428')),reg(28))
lf=IR(bytes.fromhex('d945bc'),[['INT_ADD',temp(39),[reg(20),c(0xffffffbc)]],
      ['LOAD',temp(13),[RAM,temp(39)]],['FLOAT2FLOAT',reg(0x1100,10),[temp(13)]]],b'\x04',b'')
yes('negative frame displacement',fld(lf)=='[EBP+-0x44]')
no('wrong frame sign',fld,lf._replace(code=bytes.fromhex('d94544')))
no('input precision',fld,lf._replace(code=bytes.fromhex('dd45bc')))
no('hidden input selector',fld,lf._replace(widths=b''))

store_dst=['STORE',None,[RAM,temp(31),temp(47)]]
st=IR(bytes.fromhex('d9542428'),[address,['FLOAT2FLOAT',temp(47),[ST]],store_dst],b'\x04',b'')
ss=IR(bytes.fromhex('f30f116c2428'),[address,['COPY',temp(47),[reg(0x1340)]],store_dst],b'\x04',b'')
yes('x87 store without pop',store(st)==40)
yes('XMM5 low scalar',store(ss)==40)
no('two writes',store,st._replace(ops=st.ops+[store_dst]))
no('missing pop',store,st._replace(code=bytes.fromhex('d95c2428')))
no('wrong scalar address',store,ss._replace(code=bytes.fromhex('f30f116c242c')))
no('wrong source bank',store,ss._replace(code=bytes.fromhex('f30f11742428')))
no('wider scalar',store,ss._replace(code=bytes.fromhex('f20f116c2428')))
no('store selector',store,ss._replace(widths=b'\x08'))

ret=IR(bytes.fromhex('c21400'),[['LOAD',reg(644),[RAM,reg(16)]],['INT_ADD',reg(16),[reg(16),c(4)]],
    ['INT_ADD',reg(16),[reg(16),c(20)]],['RETURN',None,[reg(644)]]],b'\x08',b'')
yes('owner-only pop',ret_pop(ret)==20)
no('service bytes instead of owner bytes',ret_pop,ret._replace(code=bytes.fromhex('c21000')))
no('owner operands on plain RET',ret_pop,ret._replace(code=b'\xc3'))

# An invented diamond: a child defines DX, another path defines EDX. The two
# high bytes are still live at the matched return on only one arm.
rows={entry:Site(entry,5,'CALL','call',child,'',3),
      child:Site(child,1,'JNZ','branch',child+3,'',0),
      child+1:Site(child,1,'MOV','native',0,'',1),
      child+2:Site(child,1,'JMP','branch',child+4,'',0),
      child+3:Site(child,1,'MOV','native',0,'',1),
      child+4:Site(child,1,'RET','ret',0,'',4),
      entry+5:Site(entry,1,'MOV','native',0,'',1),
      entry+6:Site(entry,1,'CALL','stop',0,'held',0)}

def node(*ops):return IR(b'',list(ops),b'',b'')

full=node(['COPY',reg(8),[c(18)]])
ir={entry:call,child:node(),child+1:full,child+2:node(),child+3:node(['COPY',reg(8,2),[['const',25,2]]]),
    child+4:ret,entry+5:node(['COPY',reg(12),[reg(8)]])}
hits=suffix(entry,rows,ir,defaultdict(list))['hazards']
yes('partial kill plus nested return',len(hits)==1 and hits[0]['bytes']==['0xa','0xb'] and hex(child+3) in hits[0]['path'])
ir[child+3]=full
yes('full kill on both arms',not suffix(entry,rows,ir,defaultdict(list))['hazards'])
yes('high FLAGS alias',FLAGS<=uses([['COPY',reg(0,1),[reg(641,1)]]])[0])
yes('high x87 status alias',COND<=uses([['COPY',reg(0,1),[reg(0x10a3,1)]]])[0])
yes('XMM upper lane self read',uses([['INT_XOR',reg(0x134c),[reg(0x134c),reg(0x134c)]]])[0]==set(range(0x134c,0x1350)))

one=b'0x100\t0x80\t0x105\t0x17c\t0x214\torange\n'
two=b'0x200\t0x180\t0x205\t0x19a\t0x218\tpurple\n'
known={0x100:one,0x200:two}
yes('ordered literal selection',selected(HEADER+one+two,digest(HEADER+one+two),known)==[0x100,0x200])
for label,body in [('swap',two+one),('duplicate',one+one),('uppercase',one.upper()),('noncanonical padding',one.replace(b'0x80',b'0x080')),
                   ('slot substitution',one.replace(b'0x214',b'0x218')),('resume substitution',two.replace(b'0x205',b'0x206')),
                   ('missing LF',one[:-1]),('CRLF',one[:-1]+b'\r\n'),('role veto',two.replace(b'purple',b'violet'))]:
    no(label,selected,HEADER+body,digest(HEADER+body),known)
no('unsigned alternative',selected,HEADER+two,digest(HEADER+one),known)
print(json.dumps(dict(positive=passed,refusal=refused,counts=[len(passed),len(refused)]),indent=2))
