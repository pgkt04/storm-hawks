"""Peer review of SwitchLink's independent post producer gates and literal guard check."""
from pathlib import Path
import gzip
import hashlib
import importlib.util
import json
import sys
from tempfile import TemporaryDirectory

here=Path(__file__).resolve().parent
logs=here.parents[1]/'logs'/'TableLink'
logs.mkdir(parents=True,exist_ok=True)
code=here.parent/'SwitchLink/tools/lift/whole/switch_link.py'
print('reviewed',hashlib.sha256(code.read_bytes()).hexdigest())
sp=importlib.util.spec_from_file_location('_reviewed_switch_link',code)
p=importlib.util.module_from_spec(sp); sys.modules[sp.name]=p; sp.loader.exec_module(p)

def put(root,name,raw):
    q=root/name
    q.parent.mkdir(parents=True,exist_ok=True)
    q.write_bytes(raw)
    return hashlib.sha256(raw).hexdigest()


def refuses(call,which):
    try: call()
    except ValueError as e: print('refused',which,':',e)
    else: raise AssertionError(which)


with TemporaryDirectory(dir=logs) as tmp:
    root=Path(tmp)
    gen='tools/lift/whole/generate.py'; mat='tools/lift/whole/switch_calls.py'
    matcher=(here.parent/'SwitchInputs'/mat).read_bytes()  # Opaque data; never import this producer.
    frozen=put(root,mat,matcher)
    assert frozen == '5fa593b6bdd2aee4bd0c0151d0da12c0f858750f8323894af7bee7bc545001f4'
    external=put(root,gen,b'invented separately authorized producer bytes')
    granted=b'wholly invented publication bytes\n'
    put(root,p.APPROVAL,granted)
    prior={gen:'8'*64, 'untouched':'6'*64}
    out=p.compiler_inputs(root,prior,granted,external,frozen)
    assert out == {**prior,gen:external,mat:frozen,p.APPROVAL:hashlib.sha256(granted).hexdigest()}
    assert prior[gen]=='8'*64
    for g,m,label in [(None,frozen,'missing external generator pin'),(prior[gen],frozen,'unchanged generator'),
                      (external,'1'*64,'substitute matcher pin')]:
        refuses(lambda:p.compiler_inputs(root,prior,granted,g,m),label)
    forged=put(root,gen,b'changed generator, silently re-receipted by candidate')
    # A candidate can put ``forged`` in its receipt; it cannot change ``external``.
    assert forged!=external
    refuses(lambda:p.compiler_inputs(root,prior,granted,external,frozen),'self-receipted changed producer')
    put(root,gen,b'invented separately authorized producer bytes')
    put(root,mat,matcher+b'!')
    refuses(lambda:p.compiler_inputs(root,prior,granted,external,frozen),'changed source with old matcher pin')

    # Do not derive authorization from the literals; compare serialized records only.
    grant=p.Grant(0x413007,0x413000,0x413002,0x413005,0x413050,4,0x4130c0,(0x413030,0x413010,0x413030))
    trip=list(p.controls(grant)); lines=[v[1].encode() for v in trip]
    refs=[json.loads(s) for s in lines]
    assert [a[0:3] for a in refs]==[[grant.cmp,3,'CMP'],[grant.ja,2,'JA'],[grant.pc,7,'JMP']]
    assert refs[0][3][0][2]==[['register',4,4]] and refs[0][3][1][2][1]==['const',2,4]
    assert refs[1][3][-1][2][0]==['ram',grant.default,4]
    assert refs[2][3][-1]==['BRANCHIND',None,[['unique',94720,4]]]
    assert [v[2] for v in trip]==[b'',b'',b'\x04']
    def literal(records,selector):
        block=gzip.compress(b'\n'.join(records)+b'\n',mtime=0)
        listing=put(root,p.INDEX,block)
        idx=b'band\tstart\tsize\tunused\tunused\tunused\tunused\toffset\tspan\n'+f'0x410000\t0\t{len(block)}\t0\t0\t0\t0\t0\t1\n'.encode()
        comp={p.INDEX+'.tsv':put(root,p.INDEX+'.tsv',idx),p.INDEX+'.widths':put(root,p.INDEX+'.widths',selector)}
        p.check_listing(root,{'listing':listing,'compiler':comp},[grant])
    literal(lines,b'\x04')
    refuses(lambda:literal([lines[0].replace(b'["register",4,4]',b'["register",8,4]',1),*lines[1:]],b'\x04'),'wrong CMP source')
    wrong=lines[1].replace(str(grant.default).encode(),str(grant.default+1).encode(),1)
    refuses(lambda:literal([lines[0],wrong,lines[2]],b'\x04'),'wrong JA default')
    refuses(lambda:literal(lines,b'\x08'),'wrong JMP sidecar selector')
print('OK independent producer pins, entire typed guard and selector slices')
