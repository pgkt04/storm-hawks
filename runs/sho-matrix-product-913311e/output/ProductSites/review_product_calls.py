"""Independently compare producer literal seals to inert W22/PE windows. Do not import the producer."""
import argparse
import ast
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent/'tests/lift'))
import check_product_sites as witness


def val(n):
    if isinstance(n,ast.Dict):return {val(k):val(v) for k,v in zip(n.keys,n.values)}
    if isinstance(n,ast.Call) and isinstance(n.func,ast.Name) and n.func.id in ('Window','Record','Import') and not n.keywords:return tuple(map(val,n.args))
    return ast.literal_eval(n)


def run(a):
    g=witness.Graph(a);raw=a.producer.read_bytes();tree=ast.parse(raw);need={'RECORDS','THUNKS','BANDS','PROLOGUES','IMPORTS'};values={s.targets[0].id:val(s.value) for s in tree.body if isinstance(s,ast.Assign) and len(s.targets)==1 and isinstance(s.targets[0],ast.Name) and s.targets[0].id in need};witness.req(need==values.keys(),'producer declarations')
    reports={};bands=set()
    def verify(own,w):
        start,last,end,count,r,t,b=w;v=witness.window(g,start,last);witness.req((start,last,end,count,r,t,b)==(int(v['first'],16),int(v['last'],16),start+v['size'],v['count'],v['bytes_sha'],v['typed_sha'],v['widths']),'producer window differs '+hex(start));witness.req(all(g.owner(q)==own for q in range(start,end)),'foreign owner');bands.add(start&~65535);return v
    imports=values['IMPORTS'];witness.req(imports=={witness.TARGET:(witness.SLOT,'D3DXMatrixMultiply','matrix_product'),witness.NORMAL:(0x8a49d8,'D3DXVec3TransformNormal','normal_product')},'import identities');witness.req(values['THUNKS'].keys()==imports.keys() and values['PROLOGUES'].keys()=={o for o,*_ in witness.BOUND.values()},'thunks/prologues');pro={hex(k):verify(k,w) for k,w in values['PROLOGUES'].items()};thunk={hex(k):verify(k,w) for k,w in values['THUNKS'].items()}
    normals=set();matrix=set()
    for p,(o,t,ds,w) in values['RECORDS'].items():
        witness.req(t in imports,'unknown target');verified=verify(o,w);inst=g.ir(p);witness.call(p,t,inst)
        if t==witness.NORMAL:normals.add(p);continue
        matrix.add(p);own,*d=witness.BOUND[p];f=witness.setup(g,p);witness.req(o==own and tuple(d)==ds==f.deltas and not f.holds and w[:2]==(f.start,p+5),'matrix frame identity');reports[hex(p)]=dict(owner=hex(o),deltas=witness.H(ds),window=verified)
    witness.req(matrix==witness.BOUND.keys() and len(normals)==10 and bands==values['BANDS'].keys(),'unexpected producer families/bands')
    for b in bands:
        r=g.index[b];start=int(r['file_offset']);length=int(r['compressed_bytes']);witness.req(witness.h(memoryview(g.gz)[start:start+length])==values['BANDS'][b],'compressed band digest')
    frozen=witness.HEAD+b''.join(witness.row(p,witness.BOUND[p][0],witness.BOUND[p][1:]) for p in sorted(matrix));witness.req(a.proposal.read_bytes()==frozen,'peer tuple proposal');return dict(producer=witness.h(raw),proposal=witness.h(frozen),matrix=reports,prologues=pro,thunks=thunk,held_normal_windows_checked_not_authorized=witness.H(sorted(normals)),checked_bands=witness.H(sorted(bands)))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True);p.add_argument('--baseline-sha',required=True);p.add_argument('--baseline-catalog-sha',required=True);p.add_argument('--producer',type=Path,required=True);p.add_argument('--proposal',type=Path,required=True);print(json.dumps(run(p.parse_args()),indent=2,sort_keys=True))
