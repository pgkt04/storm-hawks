"""Invented text/metadata only. Never load real packet, source or executable files."""
from copy import deepcopy
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import audit as a


def fixture():
    # Two adjacent but separate labels, one hole, then a different band.
    fake=[a.Packet(0x110,0x110,1,'TOY',[],b'','00'),
          a.Packet(0x111,0x111,5,'CALL',[['CALL',None,[['ram',0x200,4]]]],b'','e800000000'),
          a.Packet(0x111,0x118,1,'TOY',[],b'','00'),
          a.Packet(0x10100,0x10100,1,'TOY',[],b'','00')]
    fake_roster={0x110:[(0x110,0x111)],0x111:[(0x111,0x116),(0x118,0x119)],0x10100:[(0x10100,0x10101)]}
    ident=a.sha(b'1:Step:s.retire();')[:16]; sym='op_TOY_'+ident; sig=f'void {sym}(Client& m,u32 pc)'; stmts=('Step s(m,pc,1);','s.retire();')
    src=[]; sites=[];loc=[]
    for band in ([0,1,2],[3]):
        src+=a.BAND_INCLUDES+[sig+';']
        for i in band:
            row=fake[i];pc=row.pc;stop=i==1;kind='stop' if stop else 'native';reason='call-unowned-resume' if stop else ''
            case_line=f'case {pc:#x}:'
            src.extend([f'Transfer orphan_{pc:08x}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {'])
            loc.append({'entry':hex(row.entry),'end':hex(fake_roster[row.entry][-1][1]),'pc':hex(pc),'line':str(len(src)+1)})
            sites.append(dict(zip(a.FIELDS,[hex(pc),str(row.size),str(len(row.ops)),'',row.form,kind,hex(0x200) if stop else '',reason])))
            src.extend([case_line,f'// guest {pc:#x} size={row.size} ops={len(row.ops)} kind={kind}'])
            if stop:
                src.append('return stop(0x111,"CALL","call-unowned-resume"); // [["CALL",null,[["ram",512,4]]]]')
            else:
                src.extend([f'{sym}(m,{pc:#x});',f'return {{0x0,{pc+1:#x}}};'])
            src.extend(['default: return stop(pc,"dispatch","unaligned instruction");','}','}'])
        src.append('}')
    src+=a.KERNEL_INCLUDES+[sig+' {',*(f'    {s}' for s in stmts),'}','}']
    return [('\n'.join(src)+'\n').encode(),fake,sites,loc,fake_roster,{0x200:False},lambda pc:0,{}, {sym:(0,'void',stmts)},set()]


def main():
    args=fixture();sym=next(iter(args[-2])); report=a.verify_source(*args)
    assert report['kinds']=={'native':3,'stop':1} and report['blocks']==4 and report['bands']==2 and report['W42_exact_kernel_bodies']==1
    accepted=[]
    def reject(name,func):
        try:func()
        except ValueError: accepted.append(name);return
        raise AssertionError('mutation not rejected: '+name)
    def change(name,old,new):
        raw=args[0];assert old.encode() in raw
        reject(name,lambda:a.verify_source(raw.replace(old.encode(),new.encode(),1),*args[1:]))
    change('active registration','namespace whole {','namespace whole {\nstatic Program active;')
    change('scope promotion','Transfer orphan_00000110','Transfer fn_00000110')
    change('implicit merging of adjacent method','Transfer orphan_00000111([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n','')
    change('implicit merging across hole','Transfer orphan_00000118([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n','')
    change('early success before stop','return stop(0x111','return {1,2}; // return stop(0x111')
    change('stopped operand changed','"ram",512,4','"ram",513,4')
    change('stop reason changed','"call-unowned-resume"','"call-thunk"')
    change('native retirement rewritten',f'{sym}(m,0x110);','return {0,0};')
    change('native PC swapped',f'{sym}(m,0x110);',f'{sym}(m,0x118);')
    change('fallthrough owner attached','return {0x0,0x111};','return {0x110,0x111};')
    change('label after island','case 0x118:','case 0x117:')
    change('header coupling','#include "service.hpp"','#include "observed_header_fields.hpp"')
    change('header elevation','    Step s(m,pc,1);','    HeaderStep s(m,pc,1);')
    change('kernel body replaced','    s.retire();','    local_call(m,pc);')
    change('prototype reused across bands',f'void {sym}(Client& m,u32 pc);\n','')
    change('hidden extra implementation','    s.retire();','    s.retire();\n    extra();')
    change('kernel call arity',f'{sym}(m,0x110);',f'{sym}(m,0x110,0x1u);')
    reject('extra content after kernels',lambda:a.verify_source(args[0]+b'int main();\n',*args[1:]))
    toy=a.Packet(0x10,0x10,2,'TOY',[['SHAPE',None,[['const',3,4]]]],b'','0000')
    a.op_use(f'{sym}(m,0x10,0x3u);',toy,'native',lambda x:0)
    reject('foreign argument with unchanged arity',lambda:a.op_use(f'{sym}(m,0x10,0x4u);',toy,'native',lambda x:0))
    reject('duplicate literal slots',lambda:a.op_use(f'{sym}(m,0x10,0x3u,0x3u);',toy,'native',lambda x:0))
    for name,idx,key,val in [('ledger owner',2,'owner','0x111'),('ledger target',2,'target','0x201'),('ledger CALL grant',2,'kind','call'),('location end',3,'end','0x116'),('source line off by one',3,'line','1')]:
        data=deepcopy(args[idx]);data[1][key]=val; seq=args.copy();seq[idx]=data
        reject(name,lambda:a.verify_source(*seq))
    ops=[['LOAD',['unique',0,4],[['space','ram',0],['register',0,4]]]]
    a.selectors(ops,b'\x04'); reject('missing own selector',lambda:a.selectors(ops,b'')); reject('selector borrowed by empty row',lambda:a.selectors([],b'\x04'));reject('width zero',lambda:a.selectors(ops,b'\x00'));reject('boolean RAM tag',lambda:a.selectors([['LOAD',['unique',0,4],[['space','ram',False],['register',0,4]]]],b'\x04'));reject('selector in ordinary varnode',lambda:a.selectors([['COPY',None,[['space','ram',0]]]],b''))
    # A coherent lie in BOTH ledger and statement must still lose to the independent evidence.
    direct=args[1][1]
    register_call=a.Packet(0x111,0x111,2,'CALL',[['COPY',['unique',88,4],[['register',8,4]]],['CALLIND',None,[['unique',88,4]]]],b'','ffd2')
    denials=[(direct,{}, {},'call-unresolved-entry'),(direct,{0x200:True},{},'call-thunk'),(direct,{0x200:False},{},'call-unowned-resume'),(direct,{0x200:False},{0x200:'offline:toy'},'call-offline-boundary'),(direct,{}, {0x111:'offline:toy'},'offline:toy'),(register_call,{}, {},'not-near-direct-call')]
    for r,fns,denied,why in denials:
        site=dict(zip(a.FIELDS,[hex(r.pc),str(r.size),str(len(r.ops)),'','CALL','stop',hex(r.target) if r.target is not None else '',why]))
        def statement(why):return f'return stop({r.pc:#x},"CALL",{json.dumps(why)}); // '+json.dumps(r.ops,separators=(',',':'))
        a.case(r,site,statement(why),fns,lambda x:0,denied)
        reject('coherent forged denial instead of '+why,lambda:a.case(r,dict(site,reason='not-reviewed'),statement('not-reviewed'),fns,lambda x:0,denied))
    outside=a.Packet(7,7,2,'JMP',[['BRANCH',None,[['ram',9,4]]]],b'','0000')
    site=dict(zip(a.FIELDS,['0x7','2','1','','JMP','branch','0x9','']))
    reject('new active destination in inert JMP',lambda:a.case(outside,site,'return branch(0x9,0x9,0x9,true);',{},lambda pc:9,{}))
    digest={'review.cpp':'a'*64,'sites.tsv':'b'*64,'locations.tsv':'c'*64}
    m={'schema':1,'scope':'detached-source-only','runtime_authority':False,'linked':False,'predecessor_index':a.I,'roster':a.R,'trial':a.P,'owners':a.F,'files':digest,'entries':3,'rows':4,'kinds':report['kinds'],'stops':report['stop_reasons'],'kernels':1}
    a.manifest_contract(json.dumps(m).encode(),digest,3,report)
    for key,bad in [('runtime_authority',True),('linked',0),('kinds',{'native':4}),('entries',3.0),('files',dict(digest,extra='d'*64)),('stops',{}),('kernels',0),('owners','wrong')]:
        reject('manifest '+key,lambda:a.manifest_contract(json.dumps(dict(m,**{key:bad})).encode(),digest,3,report))
    # A genuinely novel content ID may vary only reviewed slot positions within its W42 family.
    old=('Step s(m,pc,1);','s.put(0,4,p0);','s.retire();'); families={('op_TOY',a.shape(old)):'fake-parent'}
    def toy_id(width):
        st=('Step s(m,pc,2);',f's.put(12,{width},p0);','s.retire();'); name='op_TOY_'+a.sha(('2:Step:'+'\n    '.join(st[1:])).encode())[:16]
        return a.check_kernel(name,1,'void',st,{name:(1,2,'void')},{},families)
    assert toy_id(4) is False
    reject('reidentified new kernel changes non-slot width',lambda:toy_id(8))
    reject('duplicate manifest field',lambda:a.records(b'{"linked":true,"linked":false}'))
    reject('trailing ledger fields',lambda:a.table(b'va\tsize\n0x1\t2\tignored\n',['va','size']))
    toy=[a.Packet(1,1,1,'TOY',[],b'\x04','00'),a.Packet(1,2,1,'TOY',[],b'\x08','00')]
    other=deepcopy(toy);other[0].widths,other[1].widths=other[1].widths,other[0].widths
    assert a.selector_summary(toy)['per_row_hex_histogram']==a.selector_summary(other)['per_row_hex_histogram']
    assert a.selector_summary(toy)['signed_per_row_selector_sha256']!=a.selector_summary(other)['signed_per_row_selector_sha256']
    print(json.dumps({'synthetic_positive':report,'negative_controls':len(accepted),'rejected':accepted},indent=2))


if __name__=='__main__': main()
