"""Synthetic static mutation controls for drop_source.py. No guest input or execution."""
from collections import Counter
from copy import deepcopy
from dataclasses import replace
import importlib.util
from pathlib import Path
import sys

spec=importlib.util.spec_from_file_location('source_under_test',Path(__file__).with_name('drop_source.py'))
d=importlib.util.module_from_spec(spec);sys.modules[spec.name]=d;spec.loader.exec_module(d)

class Layout:
    def __init__(self,base,end):
        self.entries={base:(f'FUN_{base:08x}','0',((base,end-1),))};self.base=base;self.end=end
    def covers(self,owner,lo,end):return self.base==owner and owner<=lo<end<=self.end

class Window:
    def __init__(self,base=0x11000,mode='guard',service=0x694fc6):
        self.rows=[];self.typed={};self.pc=base;self.base=base;self.layout=Layout(base,base+0x1000);self.refs={};self.lits=set();self.exit={}
        sp=['register',16,4];eax=['register',0,4];ebx=['register',12,4];four=['const',4,4];space=['space','ram',0];z=['unique',94720,4]
        # Explicit independent typed producer: MOV EAX,[EBX-12].
        self.add('8b43f4','MOV',[
            ['INT_ADD',['unique',26112,4],[ebx,['const',0xfffffff4,4]]],['LOAD',z,[space,['unique',26112,4]]],['COPY',eax,[z]]],b'\x04')
        if mode=='guard':
            self.add('85c0','TEST',d.bitop('INT_AND',eax,eax,d.tmp(673280)));self.branch('7409','JZ',self.pc+11)
        if mode=='diamond':
            self.add('85c0','TEST',d.bitop('INT_AND',eax,eax,d.tmp(673280)));join=self.pc+8;right=self.pc+6
            self.branch('7504','JNZ',right);self.add('33c9','XOR',d.bitop('INT_XOR',d.reg(1),d.reg(1),d.reg(1)))
            self.branch('eb02','JMP',join);self.add('8b0b','MOV', [['LOAD',z,[space,ebx]],['COPY',d.reg(1),[z]]],b'\x04')
            self.add('3bc1','CMP',d.compare(eax,d.reg(1)));self.branch('7409','JZ',self.pc+11)
        self.add('50','PUSH',[['COPY',['unique',267520,4],[eax]],['INT_SUB',sp,[sp,four]],['STORE',None,[space,sp,['unique',267520,4]]]],b'\x08')
        call=self.pc;n=call+5
        self.add((b'\xe8'+(service-n).to_bytes(4,'little',signed=True)).hex(),'CALL',[
            ['INT_SUB',sp,[sp,four]],['STORE',None,[space,sp,['const',n,4]]],['CALL',None,[['ram',service,4]]]],b'\x08','stop',service,'call-thunk')
        self.add('83c404','ADD',d.CLEAN);self.exit[self.pc]=d.Row(self.pc,b'\x90',1,base,'NOP','native',0,'')
    def add(self,code,op,g,w=b'',kind='native',target=0,why=''):
        raw=bytes.fromhex(code);self.rows.append(d.Row(self.pc,raw,len(g),self.base,op,kind,target,why));self.typed[self.pc]=([self.pc,len(raw),op,deepcopy(g)],w);self.pc+=len(raw)
    def branch(self,code,name,target):
        g=[d.op('BRANCH',None,d.ram(target))] if name=='JMP' else ([d.op('CBRANCH',None,d.ram(target),d.ZF)] if name=='JZ' else
            [d.op('BOOL_NEGATE',d.tmp(97280,1),d.ZF),d.op('CBRANCH',None,d.ram(target),d.tmp(97280,1))]);self.refs.setdefault(target,set()).add(self.pc);self.add(code,name,g,kind='branch',target=target)
    def prove(self):return d.origin(self.rows,self.typed,self.layout,self.refs,self.lits,self.exit)
    def row(self,i,**change):self.rows[i]=replace(self.rows[i],**change)
    def data(self,i):return self.typed[self.rows[i].pc][0][3]
    def widths(self,i,w):
        p=self.rows[i].pc;self.typed[p]=self.typed[p][0],w

neg=[]
def refuse(name,action):
    try:action()
    except d.Hold:neg.append(name);return
    raise AssertionError('accepted: '+name)

def mutation(name,change,mode='guard'):
    w=Window(mode=mode);change(w);refuse(name,w.prove)

def main():
    w=Window();r,_=w.prove();pc=w.rows[-2].pc;assert r==f'{pc:#x}\t0x11000\t{pc+5:#x}\t0x694fc6\t0x8a46a0\trelease_new\t{pc-1:#x}\t\t{pc+5:#x}\n'.encode()
    arr=Window(0x21000,'diamond',0x69501a);arow,asource=arr.prove();assert b'\t0x8a4658\trelease_array\t' in arow and asource.endswith((hex(arr.rows[-3].pc)+'\n').encode())
    assert d.bypass(w.rows,w.typed,w.exit).split(b'\t')[3:5]==[hex(w.rows[2].pc).encode(),hex(w.pc).encode()]
    refuse('diamond is not single guard bypass',lambda:d.bypass(arr.rows,arr.typed,arr.exit))
    def guard_change(name,change):
        f=Window();change(f);refuse(name,lambda:d.bypass(f.rows,f.typed,f.exit))
    guard_change('bypass over extra tail rows',lambda f:f.row(2,raw=b'\x74\x0c',target=f.pc+3))
    guard_change('bypass into call',lambda f:f.row(2,raw=b'\x74\x01',target=f.rows[-2].pc))
    guard_change('reverse branch as bypass',lambda f:f.row(2,raw=b'\x75\x09',op='JNZ'))
    guard_change('untyped guard destination',lambda f:f.data(2)[0][2].__setitem__(0,d.ram(f.pc+1)))
    guard_change('bypass landing stops',lambda f:f.exit.update({f.pc:replace(f.exit[f.pc],kind='stop')}))
    guard_change('bypass to other owner',lambda f:f.exit.update({f.pc:replace(f.exit[f.pc],owner=f.base+0x20)}))
    plain=Window(0x31000,'immediate');plainrow=plain.prove();assert plainrow[1].split(b'\t')[1]==b'0x31000'
    refuse('outside guard is not an internal bypass',lambda:d.bypass(plain.rows,plain.typed,plain.exit))
    def cmp_guard(left,right):
        f=Window(0x41000,'guard');g=d.compare(d.reg(left),d.reg(right));p=f.rows[1].pc
        f.row(1,raw=bytes((0x3b,0xc0+8*left+right)),op='CMP',nops=len(g));f.typed[p]=([p,2,'CMP',g],b'');f.prove();return f
    cmp=cmp_guard(0,3);assert d.bypass(cmp.rows,cmp.typed,cmp.exit).split(b'\t')[2]==hex(cmp.rows[1].pc).encode()
    for other,reason in [(cmp_guard(3,0),'reversed comparison'),(cmp_guard(0,4),'comparison against stack pointer')]:
        refuse(reason+' is not an ordered bypass',lambda:d.bypass(other.rows,other.typed,other.exit))
    late=Window();j=late.rows[2];target=late.pc+3
    late.row(2,raw=b'\x74\x0c',target=target);late.refs={target:{j.pc}};late.exit[target]=replace(late.exit[late.pc],pc=target)
    late.data(2)[0][2][0]=d.ram(target);late.prove()
    refuse('authenticated later destination is not cleanup-end',lambda:d.bypass(late.rows,late.typed,late.exit))
    for name,code in [('register copy','8bc3'),('literal zero','b800000000'),('LEA','8d43f4'),('partial AX','668b43f4'),('zero extend','0fb743f4'),
                      ('PUSH source alias','8b4424fc'),('variable stack-index','8b0484'),('truncated ModRM','8b43'),('trailing instruction','8b43f490'),('ESP result','8b63f4'),('byte pointer','8a43f4')]:
        refuse(name,lambda c=code:d.movement(bytes.fromhex(c)))
    for name,i,change in [('different loaded register',0,{'raw':bytes.fromhex('8b4bf4')}),('different field',0,{'raw':bytes.fromhex('8b43fc')}),
                          ('wrong owner',-3,{'owner':0x777}),('nonadjacent PUSH',-3,{'pc':0x19000}),('PUSH ESP',-3,{'raw':b'\x54'}),('PUSH AL',-3,{'raw':b'\xff'}),
                          ('wrong PUSH register',-3,{'raw':b'\x53'}),('JNZ for JZ',2,{'raw':b'\x75\x09'}),('skip into cleanup',2,{'raw':b'\x74\x08'}),
                          ('guard target metadata',2,{'target':0x11100}),('register override',1,{'raw':b'\x8b\xc3','op':'MOV','nops':1}),
                          ('memory store',1,{'raw':b'\x89\x03','op':'MOV'}),('interior indirect',1,{'raw':b'\xff\xe3','op':'JMP','kind':'branch'}),
                          ('E9 instead of E8',-2,{'raw':b'\xe9'+w.rows[-2].raw[1:]}),('wrong target',-2,{'target':0x69501a}),
                          ('addressed import slot',-2,{'target':0x8a46a0}),('re-grant',-2,{'kind':'service','reason':''}),('fallback stop',-2,{'reason':'other'}),
                          ('different cdecl cleanup',-1,{'raw':b'\x83\xc4\x08'}),('stack register wrong',-1,{'raw':b'\x83\xc5\x04'}),('delayed cleanup',-1,{'pc':0x14000})]:
        mutation(name,lambda f,i=i,k=change:f.row(i,**k))
    for name,i,wid in [('source selector',0,b'\x08'),('push selector',-3,b'\x04'),('return selector',-2,b'\x04'),('spurious selector',-1,b'\x04')]:
        mutation(name,lambda f,i=i,v=wid:f.widths(i,v))
    for name,i,j,k,val in [('load size',0,1,1,['unique',94720,1]),('load destination',0,2,1,d.reg(2)),('false address base',0,0,2,[d.reg(4),d.const(0xfffffff4)]),
                           ('wrong return word',-2,1,2,[d.SPACE,d.SP,d.const(0x11112)]),('wrong push operand',-3,0,2,[d.reg(6)]),('wrong PUSH stack offset',-3,1,2,[d.SP,d.const(8)]),
                           ('alter cleanup flags',-1,0,1,d.ZF),('inverted branch predicate',2,0,2,[d.ram(0x11110),d.CF])]:
        mutation(name,lambda f,i=i,j=j,k=k,v=val:f.data(i)[j].__setitem__(k,v))
    def wrong_test(f):
        f.row(1,raw=bytes.fromhex('85db')); f.typed[f.rows[1].pc][0][3]=d.bitop('INT_AND',d.reg(3),d.reg(3),d.tmp(673280))
    mutation('authentic guard tests unrelated register',wrong_test)
    mutation('thunk owner',lambda f:f.layout.entries.update({f.base:('operator_delete','1',())}))
    mutation('handler owner',lambda f:f.layout.entries.update({f.base:('Catch_All','0',())}))
    mutation('entry boundary',lambda f:f.layout.entries.update({f.rows[-3].pc:('other','0',())}))
    mutation('crosses owner',lambda f:setattr(f.layout,'end',f.pc-1))
    mutation('wrong bypass owner',lambda f:f.exit.update({f.pc:replace(f.exit[f.pc],owner=1)}))
    mutation('unlisted bypass',lambda f:f.exit.clear())
    for target in ('source+1','guard','push','call+1','resume'):
        def addr(f):return {'source+1':f.base+1,'guard':f.rows[1].pc,'push':f.rows[-3].pc,'call+1':f.rows[-2].pc+1,'resume':f.rows[-1].pc}[target]
        mutation('incoming '+target,lambda f:f.refs.setdefault(addr(f),set()).add(0x9876))
        mutation('literal '+target,lambda f:f.lits.add(addr(f)))
    mutation('foreign arrival at valid internal join',lambda f:f.refs[f.rows[5].pc].add(0x1111),'diamond')
    mutation('intervening register copy',lambda f:f.row(3,raw=b'\x8b\xc1',op='MOV',nops=1),'diamond')
    mutation('intervening partial write',lambda f:f.row(3,raw=b'\x88\xc8',op='MOV'),'diamond')
    mutation('intervening stack write',lambda f:f.row(3,raw=b'\x8b\xe1',op='MOV',nops=1),'diamond')
    mutation('uncorroborated internal read',lambda f:f.data(5)[0].__setitem__(2,[d.SPACE,d.reg(3+1)]),'diamond')
    accepted={pc:w.prove(),arr.rows[-2].pc:arr.prove()};assert d.subset(d.HEADER+arow,accepted)==[arr.rows[-2].pc]
    assert d.subset(d.HEADER,accepted)==[] # A canonical empty selection is zero, never an implicit default.
    for i,line in enumerate([r.replace(b'release_new',b'release_array'),r.replace(b'0x8a46a0',b'0x8a4658'),r.replace(b'\t\t',b'\t0\t'),r.replace(b'0x11000',b'0x011000'),r[:-1]+b'\r\n',r[:-1],b'\n',r+r,arow+r,b'0x0\t\n']):
        refuse('manifest mutation '+str(i),lambda line=line:d.subset(d.HEADER+line,accepted))
    print(f'static controls: direct, TEST, ordered CMP and diamond positives; 1 proper subset, 1 no-change, {len(neg)} independent refusals')
if __name__=='__main__':main()
