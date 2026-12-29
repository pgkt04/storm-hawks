"""Pure synthetic controls; no actual game, packet, compiler or post inputs."""
from copy import deepcopy
from hashlib import sha256
from importlib.util import module_from_spec, spec_from_file_location
import json
from pathlib import Path

spec=spec_from_file_location('packet_view',Path(__file__).with_name('packet_view.py'))
p=module_from_spec(spec)
spec.loader.exec_module(p)
checked=[]


def reject(test, fn, message):
    try: fn()
    except ValueError as exc:
        if message not in str(exc): raise AssertionError((test, str(exc))) from exc
    else: raise AssertionError('accepted: '+test)
    checked.append(test)


def main():
    fake_first, fake_last = 64,70
    invented_data=b'ABCDEF'
    def image(a,b,code):
        if not code or not fake_first<=a<b<=fake_last:raise ValueError('test section bounds')
        return invented_data[a-fake_first:b-fake_first]
    R=['register',11,3]; T=['unique',2,3]; sel=['space','ram',0]
    L=['LOAD',R,[sel,T]]; S=['STORE',None,[sel,T,R]]; N=['MADE_UP',R,[T]]
    obj=[[64,[64,1,'FICTION',[L,S]],'0408','41'],
         [64,[66,1,'FICTION',[N]],'','43'],
         [67,[67,1,'IMAGINARY',[]],'','44'],
         [68,[68,1,'INVENTED',[N]],'','45']]
    def wire(w):return b''.join(map(p.encode,w))
    def tsv(rows):return (p.RANGES+'\n'+''.join(hex(e)+'\t'+p.spans_text(ss)+'\n' for e,ss in rows)).encode()
    bodies={64:{'complete':True,'contained':True,'ranges':[[64,65],[66,67]]},
            67:{'complete':True,'contained':True,'ranges':[[67,68]]},
            68:{'complete':False,'contained':False,'ranges':[[68,69],[80,81]]}}
    wins={64:(67,64,67),67:(68,67,68),68:(70,68,70)}
    active=tsv([(67,[[67,68]])]);selected=tsv([(64,[[64,65],[66,67]])]);empty=tsv([])
    A,B=p.choose(bodies,active,selected)
    need_obj=lambda x:p.packets(wire(x),{'rows':4},wins,image,bodies,A,B)
    pts,split,detail,per_entry=need_obj(obj)
    assert split['selected']['rows']==2 and split['selected']['selector_bytes']==2
    assert split['selected']['loads']==split['selected']['stores']==1
    def first(name,fn,msg):
        x=deepcopy(obj);fn(x[0]);reject(name,lambda:need_obj(x),msg)
    first('wrong existing literal bytes',lambda q:q.__setitem__(3,'42'),'raw origin')
    first('wrong declared instruction length',lambda q:q[1].__setitem__(1,2),'raw origin')
    first('selector truncated',lambda q:q.__setitem__(2,'04'),'cardinality')
    first('selector out of wire range',lambda q:q.__setitem__(2,'0008'),'cardinality')
    first('selector surplus',lambda q:q.__setitem__(2,'040808'),'cardinality')
    first('hex field whitespace',lambda q:q.__setitem__(2,'04 08'),'noncanonical')
    first('wrong selector name',lambda q:q[1][3][0][2][0].__setitem__(1,'register'),'memory space')
    first('boolean selector offset',lambda q:q[1][3][0][2][0].__setitem__(2,False),'memory space')
    first('selector as ordinary source operand',lambda q:q[1][3][0][2].__setitem__(1,sel),'ordinary varnode')
    first('selector as output operand',lambda q:q[1][3][0].__setitem__(1,sel),'ordinary varnode')
    first('missing STORE input',lambda q:q[1][3][1][2].pop(),'memory arity')
    first('selector in nonmemory operation',lambda q:q[1][3].append(['FICTION',None,[sel]]),'ordinary varnode')
    first('injected multiline mnemonic',lambda q:q[1].__setitem__(2,'FICTION\ncase 0x44:'),'instruction shape')
    first('boolean address field',lambda q:q[1].__setitem__(0,True),'packet geometry')
    first('boolean operand width',lambda q:q[1][3][0][1].__setitem__(2,True),'ordinary varnode')
    first('noncanonical site order',lambda q:q[1].__setitem__(0,66) or q.__setitem__(3,'43'),'packet geometry')
    gap=deepcopy(obj);gap[1][1][0]=65;gap[1][3]='42'
    reject('bridged discontiguous body hole',lambda:need_obj(gap),'signed span')
    reject('held prefix omitted from coverage checks',lambda:p.packets(wire(obj[:-1]),{'rows':3},wins,image,bodies,A,B),'census')
    reject('missing residual entry',lambda:p.choose(bodies,active,empty),'exact complement')
    reject('active reused for detached inspection',lambda:p.choose(bodies,active,active),'exact complement')
    reject('partial discontiguous entry',lambda:p.choose(bodies,active,tsv([(64,[[64,65]])])),'partial')
    reject('held entry selected',lambda:p.choose(bodies,active,tsv([(68,[[68,69],[80,81]])])),'held')
    reject('repeated JSON field',lambda:p.json_record(b'{"complete":true,"complete":false}'),'duplicate')
    reject('nan field decoded',lambda:p.json_record(b'[NaN]'),'constant')
    reject('carriage return in canonical locations',lambda:p.lines(b'a\r\n'),'ASCII LF')
    assert p.subtract_gaps([(10,20),(26,30)],[(10,11),(13,15),(19,20),(26,30)])==[(11,13),(15,19)]
    reject('published range exceeds original gap',lambda:p.subtract_gaps([(10,15)],[(14,18)]),'outside original gap')
    reject('published range after all gaps',lambda:p.subtract_gaps([(10,15)],[(16,18)]),'final original gap')
    reject('overlapping published ranges',lambda:p.subtract_gaps([(10,15)],[(10,13),(12,14)]),'overlapping')
    active_join=lambda rows:p.match_active(rows,pts,detail)
    r=b'0x43\t1\t0\t0x43\tIMAGINARY\tnative\t\t\n';assert active_join([r])==(1,1)
    reject('active instruction covers selected PC without sharing its start',lambda:active_join([b'0x3e\t3\t0\t\tX\tnative\t\t\n',r]),'unlisted overlap')
    reject('active entry lost from published sites',lambda:active_join([]),'missing trailing')
    reject('active agreement on PC but wrong op count',lambda:active_join([r.replace(b'\t0\t',b'\t1\t')]),'mismatched')
    st=(p.SITES+'\n0x40\t1\t2\t\tFICTION\tstop\t\tx\n0x42\t1\t1\t\tFICTION\tnative\t\t\n').encode()
    loc=b'entry\tend\tpc\tline\n0x40\t0x43\t0x40\t1\n0x40\t0x43\t0x42\t4\n'
    src=(b'case 0x40:\n// guest 0x40 size=1 ops=2 kind=stop\nreturn stop(0x40,"FICTION","x"); // '+p.encode([L,S])+
         b'case 0x42:\n// guest 0x42 size=1 ops=1 kind=native\n')
    def post(s=st,l=loc,c=src):return p.post_geometry(s,l,c,pts,detail)
    assert post()['ledger_sha256']==split['selected']['ledger_sha256']
    assert post()['entry_ledgers']=={e:r['ledger_sha256'] for e,r in per_entry.items()}
    reject('location points at marker not case',lambda:post(l=loc.replace(b'0x40\t1\n',b'0x40\t2\n')),'wrong post location')
    reject('inclusive max end in location row',lambda:post(l=loc.replace(b'0x43\t',b'0x42\t')),'wrong post location')
    reject('extra case in omitted island',lambda:post(c=src+b'case 0x41:\n// guest 0x41 size=1 ops=0 kind=native\n'),'row/case count')
    reject('case/marker mismatch',lambda:post(c=src.replace(b'guest 0x42',b'guest 0x41')),'case/site/packet')
    reject('second guest marker',lambda:post(c=src+b'// guest 0x40 size=1 ops=2 kind=stop\n'),'guest marker')
    reject('leaked active owner',lambda:post(s=st.replace(b'\t\tFICTION',b'\t0x40\tFICTION')),'case/site/packet')
    reject('padded inspection PC',lambda:post(l=loc.replace(b'0x42\t4',b'0x0042\t4')),'wrong post location')
    reject('invented direct target',lambda:post(s=st.replace(b'stop\t\tx',b'stop\t0x99\tx')),'invented target')
    reject('invented grant kind and marker',lambda:post(s=st.replace(b'\tnative\t',b'\tservice\t'),c=src.replace(b'kind=native',b'kind=service')),'authority')
    reject('lost full refusal operands',lambda:post(c=src.replace(p.encode([L,S]),p.encode([L]))),'stop reason/operands')
    reject('false refusal reason',lambda:post(s=st.replace(b'stop\t\tx',b'stop\t\ty')),'stop reason/operands')
    reject('omitted detached site',lambda:post(s=st[:st.rfind(b'0x42')]),'row/case count')
    x=deepcopy(obj);x[0][2]='0804'; assert need_obj(x)[1]['selected']['rows']==2
    assert sha256(wire(x)).digest()!=sha256(wire(obj)).digest()
    synthetic_defs=b'bool op_X(Client& m,u32 pc) {\n}\nvoid op_Y(Client& m,u32 pc) {\n}\nbool op_Z(Client& m,u32 pc);\n'
    assert post(c=src+synthetic_defs)['kernels']==2
    reject('duplicate boolean kernel definition',lambda:post(c=src+synthetic_defs+synthetic_defs),'duplicate kernel')
    good=post(); stamp='1'*64
    fake_manifest={'schema':1,'scope':'detached-source-only','runtime_authority':False,'linked':False,
                   'predecessor_index':stamp,'roster':p.PINS['inspection.tsv'],'trial':p.PINS['trial/packets.jsonl'],
                   'owners':p.PINS['export/functions.tsv'],'files':{k:good[k] for k in ('review.cpp','sites.tsv','locations.tsv')},
                   'entries':1,'rows':2,'kinds':{'stop':1,'native':1},'stops':{'x':1},'kernels':0}
    def manifest(**changes):p.post_manifest(p.encode(dict(fake_manifest,**changes)),good,1,stamp)
    manifest()
    for field,value in [('schema',True),('linked',0),('runtime_authority',True),('entries',True),
                        ('kinds',{'stop':True,'native':1}),('stops',{}),('kernels',1),
                        ('files',{'source.cmake':'0'*64}),('predecessor_index','2'*64),('activation',False)]:
        reject('manifest mismatch: '+field,lambda:manifest(**{field:value}),'manifest')
    print(json.dumps({'synthetic_only':True,'positive': ['typed multiple selectors','separated body spans','clipped incomplete prefix','published row join','pre/post ledger identity','equal-count width reorder distinguished by signed stream hash'],
                      'rejected_count':len(checked),'rejected':checked},indent=2))


if __name__=='__main__': main()
