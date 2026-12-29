"""Independent invented static fixtures; no executable input or source is run."""
from dataclasses import replace
import json
from pathlib import Path
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
import ledger as L


def record(pc, raw, name, ops):
    data = bytes.fromhex(raw)
    return L.Record(pc,len(data),name,ops,data,'invented',0x100,b'')


def negative(title, function, *args):
    try:
        function(*args)
    except L.Reject as problem:
        failures[title] = str(problem)
    else:
        raise AssertionError('accepted '+title)


failures = {}
condition = record(0x100,'7406','JZ',[['CBRANCH',None,[['ram',0x108,4],['register',17,1]]]])
store = ['STORE',None,[['space','ram',0],['register',16,4],['const',0x107,4]]]
call = record(0x102,'e879000000','CALL',[store,['CALL',None,[['ram',0x180,4]]]])
ret = record(0x107,'c3','RET',[['RETURN',None,[['register',12,4]]]])
rows = [condition,call,ret,replace(ret,pc=0x108)]
scope = {r.pc:0x100 for r in rows}
sites = {r.pc:L.project(r,scope,{}, {}) for r in rows}
L.require(sites[0x102].reason == 'call-unresolved-entry' and sites[0x100].target == 0x108, 'valid controls')
L.require(L.project(call,scope,{0x180:0},{}).reason == 'call-unowned-resume', 'known entry')
L.require(L.project(call,scope,{0x180:1},{}).reason == 'call-thunk', 'known thunk')
negative('mid-instruction branch',L.project,replace(condition,raw=b'\x74\x02',ops=[['CBRANCH',None,[['ram',0x104,4],['register',17,1]]]]),scope,{}, {})
negative('other scope target',L.project,condition,scope | {0x108:0x108},{},{})
negative('other scope conditional next',L.project,condition,scope | {0x102:0x102},{},{})
negative('typed target vs displacement',L.project,replace(condition,raw=b'\x74\x05'),scope,{},{})
negative('conditional opcode inversion',L.project,replace(condition,m='JNZ'),scope,{},{})
negative('multiple transfer records',L.project,replace(condition,ops=condition.ops*2),scope,{},{})
negative('transfer erased',L.project,replace(call,ops=[store]),scope,{},{})
negative('call target kind',L.project,replace(call,ops=[store,['CALL',None,[['register',0x180,4]]]]),scope,{},{})
negative('wrong return literal',L.project,replace(call,ops=[['STORE',None,[*store[2][:2],['const',0x108,4]]],call.ops[-1]]),scope,{},{})
negative('wrong return encoding',L.project,replace(ret,raw=b'\xc2'),scope,{},{})
negative('missing next row',L.project,record(0x108,'90','NOP',[]),scope,{},{})
negative('seed misassociation',L.graph,sites,scope,{0x108:[0x102]}, {})
negative('internal helper activation',L.graph,sites | {0x102:replace(sites[0x102],kind='call')},scope,{}, {})

operand = ['unique',11,4]
indirect = record(0x101,'ff1530020000','CALL',[
    ['COPY',operand,[['ram',0x230,4]]],store,['CALLIND',None,[operand]]])
L.require(L.project(indirect,{}, {},{0x230:'Lib!Example'}).reason == 'import:Lib!Example','import literal')
negative('unregistered import slot',L.project,indirect,{}, {},{})
negative('different raw import slot',L.project,replace(indirect,raw=bytes.fromhex('ff1534020000')),{}, {},{0x230:'Lib!Example'})
negative('indirect operand substitution',L.project,replace(indirect,ops=[*indirect.ops[:2],['CALLIND',None,[['unique',12,4]]]]),{},{},{})
hold = record(0x180,'ff248510030000','JMP',[['BRANCHIND',None,[operand]]])
held = L.project(hold,{}, {},{})
L.require(held.kind == 'stop' and held.target is None, 'held diagnostic')
negative('indexed jump promoted',L.statement,held,'return branch(0x0,0x188,0x187,op_JMP_0000000000000000(m,0x180));')
negative('wrong indirect form',L.project,replace(hold,raw=bytes.fromhex('ff258510030000')),{}, {},{})

blocks = b'{0x100,0x109,0x0,&orphan_00000100},\n'
symbols = b'orphan_00000100\n'
cells = dict.fromkeys(range(0x100,0x109),0x100)
L.require(L.dispatch(blocks,symbols,1,cells) == [(0x100,0x109)], 'prior orphan')
negative('orphan owner promoted',L.dispatch,blocks.replace(b',0x0,',b',0x100,'),symbols,1,cells)
negative('orphan identity missing',L.dispatch,blocks,b'fn_00000100\n',1,cells)
negative('descriptor fully encloses mixed range',L.dispatch,b'{0xff,0x10a,0x0,&orphan_000000ff},\n',b'orphan_000000ff\n',1,cells)
negative('borrowed row re-owned',L.inventory,(L.SITE_HEADER+sites[0x102].line().replace('\t\tCALL','\t0x102\tCALL')).encode(),cells)
negative('duplicate row',L.inventory,(L.SITE_HEADER+sites[0x102].line()*2).encode(),cells)
negative('packet intersects listed byte',L.coverage,{r.pc:r for r in rows},cells,set(cells)-{0x104})
negative('missing packet',L.coverage,{r.pc:r for r in rows[:-1]},cells,set(cells))

manifest = dict(schema=1,linked=False,runtime_authority=False,scope='unissued',trials=['first','second'])
L.manifest_matches(json.dumps(manifest),manifest)
for key,value in [('schema',True),('runtime_authority',True),('linked',True),('linked',0),('trials',['second','first']),('switches',[])]:
    negative('manifest '+key+'='+str(value),L.manifest_matches,json.dumps(manifest | {key:value}),manifest)
negative('duplicate authority key',L.manifest_matches,'{"linked":true,'+json.dumps(manifest)[1:],manifest)

signature = 'bool op_JZ_abcdabcdabcdabcd(Client& m,u32 pc)'
code = [*L.HEADER,'namespace whole {',signature+';',
        'Transfer orphan_00000100([[maybe_unused]] Client& m,u32 pc) {','switch(pc) {']
locations = ['entry\tend\tpc\tline\n']
texts = ['return branch(0x0,0x108,0x102,op_JZ_abcdabcdabcdabcd(m,0x100));',
         'return stop(0x102,"CALL","call-unresolved-entry"); // '+json.dumps(call.ops,separators=(',',':')),
         'return ret(m,0x107,1,0);','return ret(m,0x108,1,0);']
for r,text in zip(rows,texts,strict=True):
    locations.append(f'0x100\t0x109\t{r.pc:#x}\t{len(code)+1}\n')
    code.extend([f'case {r.pc:#x}:',f'// guest {r.pc:#x} size={r.n} ops={len(r.ops)} kind={sites[r.pc].kind}',text])
code += ['default: return stop(pc,"dispatch","unaligned instruction");','}','}','}',
         *L.KERNEL_HEADER,'namespace whole {',signature+' {','    return true;','}','}']
source = '\n'.join(code)+'\n'
loc = ''.join(locations).encode()
spans = {0x100:0x109}
L.require(L.source(source.encode(),spans,sites,loc) == 1,'synthetic scope')
for name,old,new in [
    ('foreign owner','branch(0x0','branch(0x100'),
    ('retarget branch','branch(0x0,0x108','branch(0x0,0x107'),
    ('conditional next','0x102,op_JZ','0x107,op_JZ'),
    ('call stop bypass',texts[1],'return call(m,0x100,0x102,0x180,0x107);'),
    ('stopped ops omitted',texts[1],texts[1].split(' //')[0]),
    ('diagnostic rewrite','call-unresolved-entry','call-unowned-resume'),
    ('forged ret','ret(m,0x107,1,0)','ret(m,0x107,1,4)'),
    ('wrong case','case 0x107:','case 0x102:'),
    ('owner promoted','orphan_','fn_'),
    ('default bypass','default: return stop','default: return call'),
    ('new dispatch member','switch(pc) {','switch(pc) {\ncase 0x119:'),
    ('extra entry declaration',signature+';',signature+';\nTransfer fn_00000180(Client&,u32);'),
    ('activation inside operation','    return true;','    local_call(m,pc,0);'),
    ('trailing registration','    return true;\n}\n}\n','    return true;\n}\n}\nint registration=1;\n'),
]:
    L.require(source.count(old)==1,'control selector '+name)
    negative(name,L.source,source.replace(old,new).encode(),spans,sites,loc)
negative('location substitution',L.source,source.encode(),spans,sites,loc.replace(b'0x109',b'0x10a'))
print(json.dumps(dict(rejected=len(failures),cases=failures),sort_keys=True,indent=2))
