"""Invented manifest/graph/source fragments only. No game bytes, code or arithmetic evaluated."""
import importlib.util
import json
from pathlib import Path
import sys

spec=importlib.util.spec_from_file_location('storage_delta',Path(__file__).with_name('delta.py'))
d=importlib.util.module_from_spec(spec);sys.modules[spec.name]=d;spec.loader.exec_module(d)
x=d.exposure

def main():
    refused=[];positives=[]
    def expect_no(name,fn,*args):
        try:fn(*args)
        except ValueError:refused.append(name);return
        raise AssertionError('accepted invalid fixture: '+name)
    def yes(name,ok):
        if not ok:raise AssertionError(name)
        positives.append(name)
    # The provider tokens are constants of the interface. All instruction/root labels below are invented.
    pc=0x6a42;owner=0x6a20; push=pc-2;size=0x28;cleanup=pc+5;rows={pc:(owner,push,size,cleanup)}
    row=f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t{d.TARGET:#x}\t{d.SLOT:#x}\tallocate_new\t{push:#x}\t{size:#x}\t{cleanup:#x}\n'.encode(); raw=d.AH+row
    yes('canonical manifest/empty identity',d.approved(raw)==rows and d.approved(d.AH)=={})
    for name,wrong in {'missing LF':raw[:-1], 'CRLF':raw.replace(b'\n',b'\r\n'), 'wrong header':raw[1:], 'noncanonical size':raw.replace(b'0x28',b'0x028'), 'unsorted duplicate':raw+row,
                       'non-scalar service':raw.replace(b'allocate_new',b'allocate_array'), 'wrong thunk':raw.replace(hex(d.TARGET).encode(),b'0x1234'), 'wrong slot':raw.replace(hex(d.SLOT).encode(),b'0x2345'),
                       'undefined extent':raw.replace(b'0x28',b''),'oversize':raw.replace(b'0x28',b'0x1000001'),'bad continuation':raw.replace(b'0x6a47',b'0x6a48'), 'non-ASCII':raw[:-2]+b'\xff\n'}.items():
        expect_no(name,d.approved,wrong)
    d.admit(rows,rows,[(rows,rows)]);expect_no('no fresh pair',d.admit,rows,rows,[]);expect_no('outside historical scope',d.admit,rows,{},[(rows,rows)])
    for i in range(4):
        parts=list(rows[pc]);parts[i]+=1;bad={pc:tuple(parts)}
        expect_no('one witness changed component '+str(i),d.admit,rows,rows,[(rows,bad)])
    expect_no('missing current veto screens',d.veto_sets,[],rows,rows)
    st=f'{pc:#x}\t5\t3\t{owner:#x}\tCALL\tstop\t{d.TARGET:#x}\tcall-thunk\n'.encode();sv=st.replace(b'\tstop\t',b'\tservice\t').replace(b'call-thunk',b'')
    d.exact_site(st,sv,rows);expect_no('extra binding outside reviewed set',d.exact_site,st,sv,{})
    for name,bad in {'missing selected binding':st,'unauthorized mnemonic':sv.replace(b'CALL',b'JMP'),'owner lost':sv.replace(hex(owner).encode(),b''),'target changed':sv.replace(hex(d.TARGET).encode(),b'0x5'),
                     'trailing reason':sv[:-1]+b'other\n','ops changed':sv.replace(b'\t3\t',b'\t2\t'),'size changed':sv.replace(b'\t5\t',b'\t6\t')}.items():expect_no(name,d.exact_site,st,bad,rows)
    expect_no('was not a stopped thunk call',d.exact_site,sv,sv,rows)
    invented=b'0x91\t2\t4\t0x90\tINVENTED\tstop\t\told-form\n';lower=invented.replace(b'stop\t\told-form',b'native\t\t')
    d.successor_row(invented,lower)
    for label,old,changed in [('new direct service',invented,lower.replace(b'native',b'service')),('owner drift',invented,lower.replace(b'0x90',b'0x80')),
        ('offline scope',invented.replace(b'old-form',b'offline:fixture'),lower),('hidden call target',invented.replace(b'\t\t',b'\t0x99\t'),lower.replace(b'\t\t',b'\t0x99\t')),
        ('unresolved call',invented.replace(b'INVENTED',b'CALL'),lower.replace(b'INVENTED',b'CALL'))]:expect_no('successor '+label,d.successor_row,old,changed)
    def rules(items,tail):
        tables=b''.join(f'        {{{p:#x}u,{s:#x}u,Service::{k}}},\n'.encode() for p,(s,k) in sorted(items.items()))
        return b'#include "service.hpp"\nnamespace whole {\n'+d.RULE_BEGIN+tables+d.RULE_END+tail
    prior={10:(16,'allocate_new'),11:(0,'release_array')}; merged=prior|{pc:(size,'allocate_new')};tail=b'cohort A; guarded call#3 -> target#4 -> resume#5; frame#6; entry#7\n'
    before=rules(prior,tail);after=rules(merged,tail);yes('preserves dispatch and old releases',d.check_program(before,after,rows,prior)==d.sha(tail))
    for name,bad in {'rule missing':before,'expected count not requested size':rules(merged|{pc:(size+1,'allocate_new')},tail),'prior family changed':rules(merged|{11:(0,'release_new')},tail),
                     'extra rule':rules(merged|{pc+10:(1,'allocate_new')},tail),'changed call/return table':after.replace(b'resume#5',b'resume#6'), 'retargeted entry':after.replace(b'entry#7',b'entry#0')}.items():
        expect_no(name,d.check_program,before,bad,rows,prior)
    prefix=f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind='.encode();old=prefix+f'stop\nreturn stop({pc:#x},"CALL","call-thunk"); // invented inert graph\n'.encode()
    current=prefix+f'service\nlocal_call(m,{pc:#x},Service::allocate_new);\n'.encode();home=b'unchanged earlier bytes\n'; nextcase=f'case {pc+5:#x}:\nunchanged later bytes\n'.encode();end=b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
    d.compare_band(home+old+nextcase,home+current+nextcase,rows);explicit=f'return {{{owner:#x},{pc+5:#x}}};\n'.encode();d.compare_band(home+old+end,home+current+explicit+end,rows)
    for name,bad in {'extra generated call':home+current+nextcase+b'local_call(m,1,other);','hidden branch':home+current+b'#if 0\n'+nextcase,'wrong local PC':home+current.replace(b'local_call(m,0x6a42',b'local_call(m,0x6a21')+nextcase,
                     'wrong service':home+current.replace(b'allocate_new',b'allocate_array')+nextcase,'lost old body':current+nextcase,'foreign resume':home+current+nextcase.replace(b'0x6a47',b'0x6a48')}.items():expect_no(name,d.compare_band,home+old+nextcase,bad,rows)
    expect_no('fall off switch instead of same-owner continuation',d.compare_band,home+old+end,home+current+end,rows)
    exp=d.FH+b'\n00006a20\tfixture\t0\tUSER\t64\t00006a20-00006a5f\n';func=exp.replace(d.FH,d.FH+b'\tinstructions\tops\tstops').replace(b'5f\n',b'5f\t31\t70\t1\n');changed=func[:-2]+b'0\n'
    yes('all first six source fields immutable and exact stop decrement',d.function_table(func,exp,changed,{owner:1})==({owner},set(),1))
    for i,(source,wanted) in enumerate(((b'fixture',b'new-name'),(b'USER',b'DEFAULT'),(b'00006a5f',b'00006a5e'),(b'\t31\t',b'\t32\t'),(b'\t70\t',b'\t71\t'),(b'\t0\n',b'\t1\n'),(b'\n',b'\r\n'))):
        expect_no('owner field/encoding drift '+str(i),d.function_table,func,exp,changed.replace(source,wanted),{owner:1})
    a='a'*64;b='b'*64;compiler={'tools/lift/whole/generate.py':a,'runs/older/approved.tsv':a};cat={'inputs':{'compiler':compiler,'policy':a},'space':'invented','files':{}}
    def newer(c):return cat|{'inputs':cat['inputs']|{'compiler':c}}
    d.compiler_inputs(cat,newer(compiler|{d.W25_LEDGER:b}),{},b)
    expect_no('old evidence changed',d.compiler_inputs,cat,newer(compiler|{'runs/older/approved.tsv':b,d.W25_LEDGER:b}),{},b)
    expect_no('uncorroborated compiler revision',d.compiler_inputs,cat,newer(compiler|{'tools/lift/whole/generate.py':b,d.W25_LEDGER:b}),{},b)
    expect_no('approval pin missing from generation provenance',d.compiler_inputs,cat,cat,{},b)
    expect_no('ambient compiler evidence cannot be whitelisted',d.compiler_inputs,cat,newer(compiler),{'runs/older/approved.tsv':b},b)
    # Graph contains ordinary CALLs, a protected role, two independent roots, an opaque initializer,
    # an unowned island and a self-recursive call. Numbers are invented labels, never machine state.
    g=x.Skeleton(0,128,{6:'guard',62:'initializer'},{6},{10});
    def add(pc,owner,kind,target=0,form='OTHER',why=''):
        g.add(pc,1,owner,form,kind,target,why)
    add(1,1,'call',10,'CALL');add(2,1,'native');add(3,1,'branch',6,'JNZ');add(4,1,'stop',60,'CALL','stopped call: no edge');
    add(6,1,'service');add(7,1,'ret');add(10,10,'stop',60,'CALL','candidate');add(11,10,'ret');add(20,20,'call',10,'CALL');add(21,20,'stop',0,'OTHER','own continuation');
    add(30,30,'call',30,'CALL');add(31,30,'ret');add(40,40,'branch',42,'JMP');add(41,40,'stop',0,'OTHER','physically next only');add(42,40,'ret');
    add(50,50,'native');add(52,50,'ret');add(60,60,'ret');add(62,62,'initializer',60,'CALL');add(63,62,'ret');add(70,0,'ret')
    seeds=[(1,'a'),(20,'b'),(30,'cycle'),(40,'jmp'),(62,'initializer')];base,rb=x.contacts(g,seeds,False,True);actual,ra=x.contacts(g,seeds,True,True);wide,rw=x.contacts(g,seeds,True,False)
    yes('old stopped callee has no return shortcut',base[g.at(6)]==base[g.at(21)]==0 and rb==8)
    yes('matched continuations not cross-spliced',actual[g.at(6)]==1 and actual[g.at(21)]==2 and actual[g.at(11)]==3)
    yes('guard contact distinct from possible continuation',ra==8 and rw==9 and actual[g.at(7)]==0 and wide[g.at(7)]==1)
    yes('stopped literal and initializer never enter their target',actual[g.at(60)]==actual[g.at(63)]==0)
    yes('recursive SCC needs actual base case',not actual[g.at(31)] and not (rw&4))
    yes('JMP ignores physical next and gap/orphan are absent',not actual[g.at(41)] and g.at(50)==g.at(70)==-1)
    yes('lexical owner contact is not a prefix',g.owner_scope(seeds)[10]==3 and g.owner_scope(seeds)[60]==0)
    return {'positive_groups':positives,'refusals':refused,'arithmetic_executed':False,'real_input_read':False}

if __name__=='__main__':print(json.dumps(main(),sort_keys=True))
