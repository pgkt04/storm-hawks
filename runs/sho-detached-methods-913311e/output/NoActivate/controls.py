"""Synthetic text only; no real machine code, translation, compilation, or guest execution."""
import json
import sys
from dataclasses import replace
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify as v


def kernel(slot):
    # Invented grammar fixture, not a record from either package.
    payload = f's.put(4,4,s.reg({slot},4));\n    s.retire();'
    name = 'op_SAMPLE_'+v.sha(('1:Step:'+payload).encode())[:16]
    signature = f'void {name}(Client& m,u32 pc)'
    body = signature+' {\n    Step s(m,pc,1);\n    '+payload+'\n}\n'
    return name,v.Kernel('SAMPLE','void',1,0,signature+';\n',body)


name, k = kernel(0)
alt, changed = kernel(8)
prefix = '#include "sample.hpp"\nnamespace whole {\n'
rows = [v.Case(0x110,0x111,0x110,1,'SAMPLE',[['sample',['register',4,4],[['register',0,4]]]],None,'native','', '', 'aa', 'synthetic'),
        v.Case(0x111,0x115,0x111,1,'CALL',[['sample',None,[]]],None,'stop','hold'),
        v.Case(0x111,0x115,0x112,2,'MOVSD.REP',[['sample',None,[]]],0x112,'branch'),
        v.Case(0x111,0x115,0x114,1,'RET',[['sample',None,[]]],None,'ret')]
source = v.BAND+k.decl+'''Transfer orphan_00000110([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x110:
// guest 0x110 size=1 ops=1 kind=native
'''+name+'''(m,0x110);
return {0x0,0x111};
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00000111([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x111:
// guest 0x111 size=1 ops=1 kind=stop
return stop(0x111,"CALL","hold"); // [["sample",null,[]]]
case 0x112:
// guest 0x112 size=2 ops=1 kind=branch
return branch(0x0,0x112,0x114,move_string<4>(m,0x112));
case 0x114:
// guest 0x114 size=1 ops=1 kind=ret
return ret(m,0x114,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
'''+prefix+k.body+'}\n'
sites = v.SITE_HEAD+'''\n0x110\t1\t1\t\tSAMPLE\tnative\t\t
0x111\t1\t1\t\tCALL\tstop\t\thold
0x112\t2\t1\t\tMOVSD.REP\tbranch\t0x112\t
0x114\t1\t1\t\tRET\tret\t\t
'''
locations = v.LOC_HEAD+'''\n0x110\t0x111\t0x110\t9
0x111\t0x115\t0x111\t18
0x111\t0x115\t0x112\t21
0x111\t0x115\t0x114\t24
'''


def check(text=source, ledger=sites, locs=locations, signed=rows, extra=None, duplicate=False, **updates):
    files = {'review.cpp':text.encode(),'sites.tsv':ledger.encode(),'locations.tsv':locs.encode()}
    manifest = dict(schema=1,scope='detached-source-only',runtime_authority=False,linked=False,predecessor_index='synthetic',
                    roster=v.ROSTER,trial=v.PACKETS,owners=v.OWNERS,files={p:v.sha(raw) for p,raw in files.items()},
                    entries=2,rows=4,kinds=dict(native=1,stop=1,branch=1,ret=1),stops={'hold':1},kernels=1)
    manifest.update(updates)
    content = json.dumps(manifest)
    if duplicate:
        content = '{"linked":true,'+content[1:]
    if extra:
        files[extra]=b'fixture'
    files['manifest.json']=content.encode()
    return v.bundle(files, signed, prefix, {name:k}, 'synthetic')


rejected=[]
def deny(label, function, *args, **kwargs):
    try:
        function(*args,**kwargs)
    except ValueError as exc:
        rejected.append({'control':label,'refused':str(exc).split(':')[0]})
        return
    raise AssertionError('incorrect acceptance: '+label)


base = check()
v.need((base['blocks'],base['bands'],base['kernel_sites'],base['exact_W42'])==(2,1,1,1), 'positive output')
new_source = source.replace(k.body,changed.body).replace(name,alt)
new_row = replace(rows[0],ops=[['sample',['register',4,4],[['register',8,4]]]])
novel = check(text=new_source,signed=[new_row,*rows[1:]])
v.need(novel['new'][alt][0]['template']==name and novel['exact_W42']==0, 'typed new helper')
deny('unmatched typed GPR even with new signed content ID',check,text=new_source)
deny('nonempty selector for no memory field',check,text=new_source,signed=[replace(new_row,selectors='04'),*rows[1:]])
stale = alt[:-1]+('0' if alt[-1]!='0' else '1')
deny('changed helper with stale content ID',check,text=new_source.replace(alt,stale))
foreign = 's.put(4,4,s.reg(0,4));\n    local_call(m,pc,Service::x);\n    s.retire();'
foreign_name = 'op_SAMPLE_'+v.sha(('1:Step:'+foreign).encode())[:16]
foreign_source = source.replace('s.put(4,4,s.reg(0,4));\n    s.retire();',foreign).replace(name,foreign_name)
deny('new helper with recomputed content ID, foreign service body',check,text=foreign_source)
# Two synthetic typed input fields, one shared-parameter occurrence and no memory selector.
fields = replace(rows[0],ops=[['sample',None,[['const',7,4],['const',9,4],['const',7,4]]]])
textual = replace(k,body='sample header\n    sample(p0,p1,p0);\n}\n')
v.typed_witness(fields,textual,['0x7u','0x9u'])
deny('swapped signed arguments',v.typed_witness,fields,textual,['0x9u','0x7u'])
deny('retargeted parameter reference',v.typed_witness,fields,replace(textual,body=textual.body.replace('p1,p0','p1,p1')),['0x7u','0x9u'])
deny('unsigned typed row',v.typed_witness,replace(fields,packet_hash=''),textual,['0x7u','0x9u'])
for label,old,new in [
    ('hidden service before denial','return stop(0x111','local_call(m,0x111,Service::x); return stop(0x111'),
    ('owner label','orphan_00000110','fn_00000110'),
    ('entered initializer','return stop(0x111','return initialize_c(0x111'),
    ('redirect CALL','return stop(0x111','return call(0x111'),
    ('coupled header','#include "sample.hpp"','#include "guest_command.hpp"'),
    ('new preprocessing directive','namespace whole {','#define stop success\nnamespace whole {'),
    ('new body in kernel','s.retire();','s.retire(); local_call(m,pc,Service::x);'),
    ('HeaderStep promotion','Step s(m,pc,1);','HeaderStep s(m,pc,1);'),
    ('service instead of ordinary helper',name+'(m,0x110);','local_call(m,0x110,Service::x);'),
    ('case owner attached','return {0x0,','return {0x110,'),
    ('branch owner','branch(0x0','branch(0x111'),
    ('branch target','branch(0x0,0x112','branch(0x0,0x114'),
    ('branch resume','0x114,move_string','0x111,move_string'),
    ('different repeat width','move_string<4>','move_string<1>'),
    ('return immediate','0x114,1,0','0x114,1,4'),
    ('denied operand replaced','[["sample",null,[]]]','[]'),
    ('reason drift','"CALL","hold"','"CALL","accepted"'),
    ('changed guest marker','ops=1 kind=stop','ops=1 kind=native'),
    ('joined adjacent scopes',v.DEFAULT+'Transfer orphan_00000111([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n',''),
    ('hidden branch after return','return ret(m,0x114,1,0);','return ret(m,0x114,1,0); return call(m);'),
    ('case alias','case 0x111:', 'case 0x115:\ncase 0x111:'),
    ('extra args',name+'(m,0x110);',name+'(m,0x110,0x0u);'),
    ('incorrect declaration',k.decl,k.decl+k.decl),
    ('conditional omission','case 0x112:','#if 0\ncase 0x112:'),
    ('CRLF','\n','\r\n')]:
    v.need(old in source,label)
    deny(label,check,text=source.replace(old,new,1))
for item in ('static constinit const Block blocks[] = {};','static constinit const Program client{};',
             'const Program& program(){ return client; }','int main(){return 0;}','#include "program.hpp"'):
    deny('trailing '+item,check,text=source+item+'\n')
for item in ('program.cpp','sources.cmake','generated.json','guest_command.hpp','services.tsv','switches.tsv'):
    deny('extra '+item,check,extra=item)
for label,old,new in [('owner','\t\tSAMPLE','\t0x110\tSAMPLE'),('CALL service','CALL\tstop','CALL\tservice'),
                      ('reason','\thold','\tallow'),('target','branch\t0x112','branch\t0x111'),('new row','\n','\n\n')]:
    deny('ledger '+label,check,ledger=sites.replace(old,new,1))
deny('cross entry location',check,locs=locations.replace('0x115','0x111',1))
deny('source line off by one',check,locs=locations.replace('\t18\n','\t19\n'))
for key,value in [('scope','published'),('runtime_authority',0),('runtime_authority',True),('linked',True),('linked',0),
                  ('descriptor',{}),('schema',True),('rows',5),('kernels',0),('stops',{}),('files',{}),('duplicate',True)]:
    deny('manifest '+key+'='+str(value),check,**{key:value})

active='''    {0x220u,0x4u,Service::other},
{0x220,0x225,0x220,&fn_00000220},
{0x220,0x330,0x224,FrameAction::open,8,0x336,0x339},
'''
program={'blocks':1,'kinds':{'call':1,'initializer':0}}

def descriptors(content, symbols=None):
    return v.registered(content,{0x110,0x111,0x112},symbols or {'fn_00000220'},program)

v.need(descriptors(active)==dict(blocks=1,edges=1,storage_rules=1), 'empty active intersection')
for label,old,new in [('block starts','{0x220,0x225','{0x110,0x225'),('block covers','{0x220,0x225','{0x100,0x225'),
                      ('block owner',',0x220,&',',0x112,&'),('call source','{0x220,0x330','{0x111,0x330'),
                      ('destination','0x330','0x112'),('resume','0x224','0x110'),('frame site','0x336','0x110'),
                      ('frame pair','0x339','0x112'),('service rule','0x220u','0x111u')]:
    deny('registered '+label,descriptors,active.replace(old,new))
deny('registered orphan',descriptors,active,{'fn_00000220','orphan_00000110'})
print(json.dumps({'synthetic_positive':{'ordinary':base['exact_W42'],'structural':len(novel['new']),
                  'blocks':base['blocks'],'registry':descriptors(active)},'rejected':len(rejected),'controls':rejected},indent=2))
