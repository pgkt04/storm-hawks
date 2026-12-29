"""Synthetic static text/record fixtures. No real packet, generated source or image is opened."""
from copy import deepcopy
from dataclasses import replace
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from registry import *
import bundle

class Blank:
    entries={}
    def owner(self,_):return None

rejects={};passes=[]
def refuse(label,fn):
    try:fn()
    except ValueError as e:rejects[label]=str(e);return
    raise AssertionError('accepted: '+label)

def synthetic_bundle():
    ent=0x5100
    def row(p,m,b,ops,w=b''):return Row(p,len(b),m,ops,ent,'w46-trial',ent,b,w)
    reg=['register',4,4];flag=['register',518,1];space=['space','ram',0];sp=['register',16,4]
    call=row(ent+3,'CALL',bytes.fromhex('e8f8000000'),[['STORE',None,[space,sp,['const',ent+8,4]]],['CALL',None,[['ram',ent+0x100,4]]]],b'\x08');move=row(ent,'MOV',b'\x91',[['COPY',reg,[['const',19,4]]]])
    j=row(ent+1,'JZ',b'\x74\x05',[['CBRANCH',None,[['ram',ent+8,4],flag]]]); ret=row(ent+8,'RET',b'\xc3',[['RETURN',None,[reg]]]); r2=replace(ret,pc=ent+9,entry=ent+9,origin=ent+9); rows={x.pc:x for x in [move,j,call,ret,r2]};ends={ent:ent+9,ent+9:ent+10};sites={p:classify(r,Blank(),{}, {}) for p,r in rows.items()}
    mname='op_MOV_2'+'a'*15;jname='op_JZ_1'+'b'*15
    mov=f'void {mname}(Client& m,u32 pc,Word p0) {{\n    Step s(m,pc,1);\n    s.put(4,4,p0);\n    s.retire();\n}}\n';jz=f'bool {jname}(Client& m,u32 pc) {{\n    Step s(m,pc,2);\n    s.retire();\n    return true;\n}}\n'; known={mname:mov,jname:jz}; templates={('void','MOV',bundle.layout_key(mov.split('\n',1)[1]))}; head='namespace whole {\n';src=bundle.BAND+''.join(known[k].split(' {\n')[0]+';\n' for k in sorted(known)); loca=[]
    for p,r in rows.items():
        if p==r.entry: src+=f'Transfer orphan_{p:08x}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'
        loca.append((hex(r.entry),hex(ends[r.entry]),hex(p),str(src.count('\n')+1)));site=sites[p];src+=f'case {p:#x}:\n// guest {p:#x} size={r.size} ops={len(r.ops)} kind={site[5]}\n';
        if r.m=='MOV':src+=f'{mname}(m,{p:#x},0x13u);\n'
        elif r.m=='JZ':src+=f'return branch(0x0,{ent+8:#x},{p+2:#x},{jname}(m,{p:#x}));\n'
        elif r.m=='RET':src+=f'return ret(m,{p:#x},1,0);\n'
        else:src+=f'return stop({p:#x},"CALL","call-unresolved-entry"); // '+json.dumps(r.ops,separators=(',',':'))+'\n'
        if p+r.size==ends[r.entry]:src+=bundle.DEFAULT
    src+='}\n'+head+jz+'}\n'+head+mov+'}\n'
    expected={'sites.tsv':text(SITE_FIELDS,sites.values()),'provenance.tsv':text(PROV_FIELDS,[r.prov() for r in rows.values()]),'tables.tsv':text(TABLE_FIELDS,[('0x8000','0x8','0x40','0x42','0x44','0x8','0x780','0x60,0x60,0x70,0x60,0x70,0x70')])};f={**expected,'review.cpp':src.encode(),'locations.tsv':text(['entry','end','pc','line'],loca)};manifest=dict(schema=1,scope='detached-mixed-only',runtime_authority=False,linked=False,predecessor_index=INDEX,roster=ROSTER,owners=OWNERS,trials=list(TRIALS),files={k:sha(v) for k,v in f.items()},entries=2,rows=5,kinds={'native':1,'branch':1,'stop':1,'ret':2},stops={'call-unresolved-entry':1},kernels=2);f['manifest.json']=json.dumps(manifest).encode()
    def check(files):return bundle.validate(files,rows,ends,sites,expected,head,known,templates)
    check(f);passes.append('two adjacent scopes with one detached CALL diagnostic')
    def mutated(key,old,new):
        g=dict(f);need(old in g[key],'missing test anchor');g[key]=g[key].replace(old,new,1);d=deepcopy(manifest);d['files'][key]=sha(g[key]);g['manifest.json']=json.dumps(d).encode();return g
    samples=[('synthetic direct call emission','return stop(0x5103','return call(0x5103'),('branch owner','return branch(0x0,','return branch(0x5100,'),('branch target','branch(0x0,0x5108','branch(0x0,0x5107'),('branch continuation','0x5108,0x5103,','0x5108,0x5104,'),('free literal','0x13u);','0x17u);'),('prior CALL grant','call-unresolved-entry','call'),('falsified diagnostic input','["const",20744,4]','["const",20743,4]'),('wrong ret adjustment','ret(m,0x5108,1,0)','ret(m,0x5108,1,4)'),('unexpected entry hook','switch(pc) {','register_callback(m);\nswitch(pc) {'),('merged scope','Transfer orphan_00005109','Transfer orphan_00005100'),('added include',bundle.BAND,'#include "host.hpp"\n'+bundle.BAND),('success default',bundle.DEFAULT,'default: return {0x5100,0x5100};\n}\n}\n'),('privileged helper','s.put(4,4,p0);','grant(m,p0);'),('renamed public symbol','Transfer orphan_00005100','Transfer fn_00005100'),('unexpected linked code',head+jz,head+'void callback();\n'+jz)]
    for label,x,y in samples:
        g=mutated('review.cpp',x.encode(),y.encode());refuse(label,lambda g=g:check(g))
    for label,k,x,y in [('nonblank site owner','sites.tsv',b'1\t1\t\tMOV',b'1\t1\t0x5100\tMOV'),('site CALL kind upgrade','sites.tsv',b'CALL\tstop',b'CALL\tcall'),('site missing reason','sites.tsv',b'call-unresolved-entry',b''),('source location off by one','locations.tsv',b'0x5108\t',b'0x5107\t'),('packet origin promoted','provenance.tsv',b'w46-trial\t0x5100',b'w46-trial\t0x5103'),('table collapsed repeated arms','tables.tsv',b'0x60,0x60,0x70',b'0x60,0x70'),('table reordering same population','tables.tsv',b'0x60,0x60,0x70',b'0x60,0x70,0x60'),('changed table default','tables.tsv',b'0x44\t',b'0x48\t')]:
        g=mutated(k,x,y);refuse(label,lambda g=g:check(g))
    for k,v in [('scope','executable'),('linked',True),('runtime_authority',0),('runtime_authority',True),('extra_dispatch',False),('entries',1),('trials',list(reversed(TRIALS)))]:
        g=dict(f);g['manifest.json']=json.dumps(manifest|{k:v}).encode();refuse('manifest '+k+'='+str(v),lambda g=g:check(g))
    g=dict(f);g['manifest.json']=g['manifest.json'].replace(b'"linked": false',b'"linked": true, "linked": false');refuse('duplicate JSON grant',lambda:check(g));refuse('extra CMake file',lambda:check(f|{'CMakeLists.txt':b'add_library(x review.cpp)'}))
    relative(j,ent+8);refuse('rel8 off by one',lambda:relative(j,ent+7));refuse('same delta wrong condition',lambda:relative(replace(j,m='JNZ'),ent+8));refuse('rel32 truncated',lambda:relative(replace(call,raw=call.raw[:-1]),ent+0x100));refuse('typed CALL return cell overwrite',lambda:classify(replace(call,ops=[['STORE',None,[space,sp,['const',ent+7,4]]],call.ops[-1]]),Blank(),{},{}))
    store=['STORE',None,[space,sp,['const',ent+2,4]]];u=['unique',90,4]; ind=row(ent,'CALL',b'\xff\xd6',[['COPY',u,[['register',24,4]]],store,['CALLIND',None,[u]]],b'\x08');need(classify(ind,Blank(),{}, {})[-1]=='not-near-direct-call','indirect fixture');passes.append('unresolved register target stays diagnostic');refuse('changed indirect register',lambda:classify(replace(ind,raw=b'\xff\xd7'),Blank(),{},{}));refuse('unrelated copied destination',lambda:classify(replace(ind,ops=[['COPY',['unique',94,4],[['register',24,4]]],store,ind.ops[-1]]),Blank(),{},{}))
    bad=dict(sites);bad[j.pc]=(*sites[j.pc][:6],hex(ent+7),'');refuse('branch into middle of another row',lambda:references(rows,bad,Blank(),ends,[]));bad[j.pc]=(*sites[j.pc][:6],hex(ent+9),'');refuse('typed branch to adjacent different scope',lambda:references(rows,bad,Blank(),ends,[]));

def synthetic_registry():
    selected={x:0x100 for x in range(0x100,0x104)};expect=[[0x100,0x103]];block='{0x100,0x103,0x0,&orphan_00000100},';edge='{0x401,0x501,0x406,FrameAction::None,4,0x500,0x700},';rule='    {0x910u,0x4u,Service::synthetic},';program='\n'.join((block,edge,rule));info={'blocks':1,'kinds':{'call':1,'initializer':0,'service':1,'switch':1},'sources':['program.cpp']};syms={'orphan_00000100'};sv=b'va\tservice\timport\n0x880\twork\tforeign\n';sw=b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n0x222\t0x211\t0x214\t0x217\t0x219\t0x0\t0x700\t0x222,0x230\n';cm=b'set(WHOLE_SOURCES\n  "${CMAKE_CURRENT_LIST_DIR}/program.cpp"\n)\n'
    def verify(p=program,i=info,y=syms,s=sv,t=sw,c=cm):return registrations(p,i,y,s,t,c,selected,expect)
    verify();passes.append('preexisting unowned block preserved, inactive surrounding interval')
    for label,x,y in [('enlarged block','0x103,0x0','0x104,0x0'),('shrunk block','0x103,0x0','0x102,0x0'),('minted block owner','0x103,0x0','0x103,0x100'),('source PC in active edge','0x401,','0x101,'),('call target in selected bytes','0x501,','0x102,'),('resume in selected bytes','0x406,','0x103,'),('hidden frame field','0x700},','0x101},'),('storage rule inside review','0x910u','0x101u')]:refuse(label,lambda x=x,y=y:verify(p=program.replace(x,y)))
    refuse('new public orphan',lambda:verify(y=syms|{'orphan_00000103'}));refuse('service inside review',lambda:verify(s=sv.replace(b'0x880',b'0x102')));refuse('official switch shares table target',lambda:verify(t=sw.replace(b'0x230',b'0x101')));refuse('official switch guard inside review',lambda:verify(t=sw.replace(b'0x217',b'0x103')));refuse('CMake adds detached unit',lambda:verify(c=cm.replace(b'program.cpp',b'../sources/review.cpp')))

    refuse('registered table overlaps one byte of held dword',lambda:registrations(program,info,syms,sv,sw,cm,selected,expect,{0x707}))

def synthetic_table():
    # Address-labelled records only. Six ordered literals include intentional repeats.
    e=0x6300; cell=0x95a0;reg=['register',4,4]; cf=['register',512,1];zf=['register',518,1]
    def u(n,w=4):return ['unique',n,w]
    def lit(n):return ['const',n,4]
    def r(off,m,ops,b,w=b''):return Row(e+off,len(b),m,ops,e,'w46-second',e,b,w)
    c=r(0,'CMP',[['COPY',u(12),[reg]],['INT_LESS',cf,[u(12),lit(5)]],['INT_SBORROW',['register',523,1],[u(12),lit(5)]],['INT_SUB',u(16),[u(12),lit(5)]],['INT_SLESS',['register',519,1],[u(16),lit(0)]],['INT_EQUAL',zf,[u(16),lit(0)]]],bytes.fromhex('83f905'))
    j=r(3,'JA',[['BOOL_OR',u(60,1),[cf,zf]],['BOOL_NEGATE',u(61,1),[u(60,1)]],['CBRANCH',None,[['ram',e+13,4],u(61,1)]]],b'\x77\x08')
    t=r(5,'JMP',[['INT_MULT',u(70),[reg,lit(4)]],['INT_ADD',u(74),[lit(cell),u(70)]],['LOAD',u(78),[['space','ram',0],u(74)]],['BRANCHIND',None,[u(78)]]],bytes.fromhex('ff248d')+cell.to_bytes(4,'little'),b'\x04');ret=r(12,'RET',[['RETURN',None,[reg]]],b'\xc3');last=replace(ret,pc=e+13)
    class Words:
        words=(e+12,e+13,e+12,e+12,e+13,e+13)
        def field(self,address,n):need((address,n)==(cell,24),'synthetic physical span');return struct.pack('<6I',*self.words)
    block={x.pc:x for x in (c,j,t,ret,last)};ledger={p:classify(x,Blank(),{},{}) for p,x in block.items()};mem=Words()
    def verify(row=None,sites=None,memory=mem):
        local=block if row is None else block|{row.pc:row};return literal_tables(local,sites or ledger,memory)
    need(verify()[0][-1]==','.join(map(hex,mem.words)),'lost repeated table word');passes.append('six ordered literal words; no table transfer')
    changed=Words();changed.words=(e+11,*mem.words[1:]);refuse('table arm to interior byte',lambda:verify(memory=changed));refuse('table arm from separate entry',lambda:verify(replace(ret,entry=e+12)))
    refuse('table promoted to switch',lambda:verify(sites=ledger|{t.pc:(*ledger[t.pc][:5],'switch','','')}));refuse('untyped table width',lambda:verify(replace(t,width=b'\x08')));refuse('wrong index bits',lambda:verify(replace(t,raw=bytes.fromhex('ff2495')+t.raw[3:])));refuse('different selector immediate',lambda:verify(replace(c,raw=c.raw[:2]+b'\x06')))
    op=deepcopy(t.ops);op[2][2][1]=u(72);refuse('unrelated table load address',lambda:verify(replace(t,ops=op)));op2=deepcopy(j.ops);op2[-1][2][1]=u(63,1);refuse('guard branch consumes unrelated flag',lambda:verify(replace(j,ops=op2)));refuse('default not an instruction start',lambda:verify(sites=ledger|{j.pc:(*ledger[j.pc][:6],hex(e+4),'')}))

if __name__=='__main__':
    synthetic_bundle();synthetic_registry();synthetic_table();print(json.dumps({'positives':passes,'rejected':rejects,'negative_count':len(rejects)},sort_keys=True,indent=2))
