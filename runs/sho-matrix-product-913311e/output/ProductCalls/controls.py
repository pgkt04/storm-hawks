"""Invented structural records only. No listing, PE, generator or verifier is loaded."""
from copy import deepcopy
from hashlib import sha256
from pathlib import Path
from types import SimpleNamespace
import ast,json

HERE=Path(__file__).resolve().parent
PIN='1a99def24f882150d069307cb25291a07de01676574dbb542a1a4a64f3356067'

def digest(b):return sha256(b).hexdigest()

def own_definitions():
    # Load my own sealed Python declarations without importing the external
    # typed_windows module and without loading actual caller constants. A
    # successful collect() is intentionally outside this synthetic control.
    path=HERE/'tools/lift/whole/product_calls.py';raw=path.read_bytes();assert digest(raw)==PIN
    tree=ast.parse(raw);tree.body=[node for node in tree.body if isinstance(node,(ast.ImportFrom,ast.FunctionDef,ast.ClassDef)) or (isinstance(node,ast.Assign) and node.targets[0].id=='HEADER')]
    ns={};exec(compile(tree,str(path),'exec'),ns);return ns

if not __debug__:raise ValueError('assertions required')
ns=own_definitions();image=bytearray(512);base=0x1000;pc=0x1040;own=0x1020;target=0x1120;slot=0x1414
image[64:69]=b'\xe8'+(target-pc-5).to_bytes(4,'little');image[288:294]=b'\xff\x25'+slot.to_bytes(4,'little')
wp=ns['Window'](pc-6,pc+5,pc+9,5,digest(image[58:73]),digest(b'packet'),'08080808')
wq=ns['Window'](target,target,target+6,1,digest(image[288:294]),digest(b'stub'),'')
imp=ns['Import'](slot,'SyntheticBoundary','invented_product');record=ns['Record'](own,target,(0x20,0x20,0x60),wp)
ns.update(BASE=base,IMAGE=digest(image),IMPORTS={target:imp},THUNKS={target:wq},BANDS={0:digest(b'synthetic-band')},PROLOGUES={},RECORDS={pc:record})
line=ns['_line'](pc,record);line2=ns['_line'](pc+12,record);header=ns['HEADER'];raw=header+line
ns['_LINES']={line:pc,line2:pc+12}
assert ns['_selected'](raw,digest(raw))==[pc]
assert ns['_selected'](raw+line2,digest(raw+line2))==[pc,pc+12]
checks=[]
def reject(key,fn):
    try:fn()
    except ValueError:checks.append(key);return
    raise AssertionError(key)
for key,bad in [('missing LF',raw[:-1]),('duplicate',raw+line),('order',header+line2+line),('CRLF',raw.replace(b'\n',b'\r\n')),('zero delta',raw.replace(b'0x60',b'0x0')),('noncanonical',raw.replace(b'0x60',b'0x060')),('empty',header),('column order',raw.replace(b'right_delta',b'left_delta')),('wrong owner',raw.replace(b'0x1020',b'0x1024')),('stale resume',raw.replace(b'0x1045',b'0x1044')),('unknown service',raw.replace(b'invented',b'unknown'))]:
    reject(key,lambda:ns['_selected'](bad,digest(bad)))
reject('pin',lambda:ns['_selected'](raw,digest(header)))
rows={own:{'thunk':'0'},target:{'thunk':'1','name':imp.name,'inclusive_ranges':f'{target:08x}-{target+5:08x}'}}
layout=SimpleNamespace(rows=rows,thunks={target},owner=lambda p:target if target<=p<target+6 else own)
imports={slot:'d3dx9_36.dll!'+imp.name}
def collect(denied=(),symbols=imports,data=image):return ns['collect'](None,data,layout,symbols,denied,raw,digest(raw))
for name,q in [('thunk byte',target+3),('slot byte',slot+2),('owner',own),('resume byte',pc+8),('setup byte',pc-3),('E8 interior',pc+1)]:reject('policy '+name,lambda:collect({q}))
reject('duplicate import',lambda:collect(symbols={**imports,slot+4:imports[slot]}));reject('wrong import',lambda:collect(symbols={slot:'other!'+imp.name}));reject('image pin',lambda:collect(data=image[:-1]))
esp=['register',16,4];ops=[['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['space','ram',0],esp,['const',pc+5,4]]],['CALL',None,[['ram',target,4]]]]
row=[pc,5,'CALL',ops];selected={pc:(own,target,slot,imp.service)}
def match(r=row,o=own,w=b'\x08',data=image,layout=layout,approved=selected):return ns['match'](approved,r,o,data,layout,w)
assert match()==imp.service
for name,kw in [('absent approval',{'approved':{}}),('owner',{'o':own+4}),('wrong width',{'w':b'\x04'}),('extra width',{'w':b'\x08\x08'}),('noncaller',{'r':[pc+1,*row[1:]]}),('truncated',{'r':row[:-1]}),('stale key',{'approved':{pc:(own,target,slot+4,imp.service)}})]:
    assert match(**kw) is None;checks.append(name)
for name,index,v in [('saved resume',(1,2,2,1),pc+6),('destination',(2,2,0,1),target+1),('bool masquerading as zero',(1,2,0,2),False),('partial stack write',(0,1,2),2),('float masquerading as four',(0,2,1,1),4.0)]:
    variant=deepcopy(row);node=variant[3]
    for k in index[:-1]:node=node[k]
    node[index[-1]]=v;assert match(r=variant) is None;checks.append(name)
for q in [pc-6,pc,pc+3,pc+8,target,target+4]:
    bad=bytearray(image);bad[q-base]^=1;assert match(data=bad) is None;checks.append('byte '+hex(q))
    broken=SimpleNamespace(rows=rows,thunks={target},owner=lambda p:0 if p==q else layout.owner(p));assert match(layout=broken) is None;checks.append('split '+hex(q))
print(json.dumps({'pin':PIN,'denials':checks,'total':len(checks),'positive':'synthetic canonical single and ordered pair, match of literal invented structural row'},indent=2))
