"""Reconstruct AffineCalls static records from the separately pinned W22 bands.
Parse peer declarative constants only. Never load or call peer or generated code.
"""
import ast
import gzip
import json
from pathlib import Path
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
import audit as a

here = Path(__file__).resolve().parent
peer = here.parent/'AffineCalls'
source = a.pinned(peer/'tools/lift/whole/matrix_calls.py','ee0227170fd50df0403cc046d110d337a2a7b3e20918839373ead898ddb90881')
image = a.pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'),a.IMAGE)
index = Path(a.W22)/'indexed'
compressed = a.pinned(index/'sho.text.jsonl.gz',a.LIST)
widths = a.pinned(index/'sho.text.jsonl.gz.widths',a.WIDTH)
family = dict(T=a.T,S=a.S,P=a.X)
records={}
for stmt in ast.parse(source).body:
    if not isinstance(stmt,ast.Assign) or not isinstance(stmt.targets[0],ast.Name):continue
    k=stmt.targets[0].id
    if k=='BANDS': bands=ast.literal_eval(stmt.value)
    if k=='RECORDS':
        for key,item in zip(stmt.value.keys,stmt.value.values):
            a.require(item.func.id=='Record','static type')
            pc=ast.literal_eval(key)
            records[pc]=tuple(family[f.id] if isinstance(f,ast.Name) else ast.literal_eval(f) for f in item.args)
ledgers={}
for name,expected in [('proposed.tsv','569e73fd037c5645aa71f69a23c0282c2749fb8f31f3518ce5ac506067b5c34e'),
                      ('deltas.tsv','25f036f1986750914cecee64722c31d5d7e6de2d193d8b6cb2fe77bda08b89b9')]:
    a.require(a.pinned(here/name,expected)==a.pinned(peer/name,expected),name)
    ledgers[name]=expected
transpose=a.pinned(here.parent/'TransposeProof/proposed.tsv','507a79b8c244eb0c6dce10302df84370f69c0f77b22c02d4e6f0e73fd75cdbfc')
expected={int(l.split(b'\t')[0],16):l for b in ((here/'proposed.tsv').read_bytes(),transpose) for l in b.splitlines(keepends=True)[1:]}
a.require(records.keys()==expected.keys(),'finite local pool')
seen=set();nr=0
for idx in a.table(a.pinned(index/'sho.text.jsonl.gz.tsv',a.INDEX)):
    band=int(idx['band_va'],16)
    if band not in bands:continue
    off=int(idx['file_offset']);packed=compressed[off:off+int(idx['compressed_bytes'])]
    a.require(a.digest(packed)==bands[band],'compressed member')
    member=gzip.decompress(packed)
    for pc,(owner,target,lo,hi,count,raw,graph,selectors) in records.items():
        if pc&~65535!=band:continue
        a.require(a.row(pc,owner,target)==expected[pc],'record tuple')
        a.require(a.digest(image[lo-a.BASE:hi-a.BASE])==raw,'raw window')
        begin=0 if member.startswith(f'[{lo},'.encode()) else member.index(f'\n[{lo},'.encode())+1
        start=int(idx['widths_offset'])+member.count(b'["space",',0,begin)
        pos=begin;cursor=lo;last=0
        for _ in range(count):
            end=member.index(b'\n',pos)+1
            last,size,op,ir=json.loads(member[pos:end]);pos=end
            a.require(cursor==last,'nonadjacent typed rows');cursor+=size
            nr+=1
        a.require(last==pc+5 and cursor==hi and a.digest(member[begin:pos])==graph,'owned resume window')
        a.require(widths[start:start+member.count(b'["space",',begin,pos)].hex()==selectors,'selector slice')
        seen.add(pc)
a.require(seen==records.keys(),'missing signature')
for pred in ('w30','w31'):
    veto=a.pinned(here.parent/'MatrixRoles'/pred/'veto.tsv','1b3b0d2fc3722d7361ddf7acc9dea16d2abe8ab3d838909f781ba55cacb1fade')
    remaining={int(r['pc'],16) for r in a.table(veto) if r['veto']=='none-observed-NOT-authority'}
    a.require(remaining==a.NOT_VETOED,'negative ledger')
    review=a.HEADER+b''.join(expected[pc] for pc in sorted(remaining&records.keys()))
    a.require(a.digest(review)=='77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230','review-only intersection')
print(json.dumps(dict(peer=a.digest(source),ledgers=ledgers,records=len(seen),typed_rows=nr,bands=len(bands)),sort_keys=True))
