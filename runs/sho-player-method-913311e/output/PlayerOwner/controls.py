"""Invented static data controls and negative declared-packet preflights. Run at repo root."""
import sys
from pathlib import Path
from types import SimpleNamespace
import json
sys.path.insert(0,str(Path(__file__).resolve().parent))
import owner as o

refused={}
def no(name,fn,*args,why=None):
    try:fn(*args)
    except ValueError as exc:
        if why is not None:o.need(why in str(exc),(name,str(exc)))
        refused[name]=str(exc);return
    raise AssertionError(name)

# A two-component made-up graph with a nonminimum root, split references, and one terminal.
g={32:[33],33:[10],10:[11,12],11:[12],12:[]}
o.closure(32,g,[12])
no('minimum not root',o.closure,10,g,[12]);no('missing successor',o.closure,32,{**g,11:[14]},[12])
no('unrooted tail',o.closure,32,{**g,16:[12]},[12]);no('closed cycle',o.closure,32,{**g,11:[11]},[12])
no('absent terminal',o.closure,32,g,[]);no('spurious terminal',o.closure,32,g,[12,17])
# Inert source-index marker records only: no implementations, operands or runnable code.
markers=b'Transfer part_0000000a(\ncase 0xa:\ncase 0xb:\ncase 0xc:\nTransfer fn_00000020(\ncase 0x20:\ncase 0x21:\n'
ps=sorted(g)
o.need([line for _,line,_ in o.cases(markers,ps,32,10,True)]==[2,3,4,6,7],'marker offsets')
for label,mutant in [('part as fn',markers.replace(b'part_',b'fn_')),('orphan wrap',markers.replace(b'fn_',b'orphan_')),('missing case',markers.replace(b'case 0xc:',b'')),('duplicate case',markers+b'case 0x21:\n'),('foreign case',markers+b'case 0x22:\n'),('extra arm',markers+b'Transfer fn_00000020(\n'),('misordered case',markers.replace(b'case 0xa:\ncase 0xb:',b'case 0xb:\ncase 0xa:'))]:
    no(label,o.cases,mutant,ps,32,10,True)
mock=o.HEAD+b'0x20\tleaf\t0x31\t0x47\t0xa\t0000000a-0000000c;00000020-00000021\n'
o.need(o.select(mock,mock) and not o.select(o.HEAD,mock),'manifest identity')
for label,mutant in [('CRLF',mock.replace(b'\n',b'\r\n')),('double',mock+mock),('no LF',mock[:-1]),('wrong slot',mock.replace(b'0x47',b'0x46')),('wrong registration',mock.replace(b'0x31',b'0x32')),('alias',mock.replace(b'leaf',b'other')),('clipped',mock.replace(b'0000000c',b'0000000b')),('wrong tail',mock.replace(b'0xa',b'0xb')),('rebase',mock.replace(b'0x20',b'0xa')),('noncanonical',mock.replace(b'0x20',b'0x020'))]:no(label,o.select,mutant,mock)
synthetic=len(refused)
# Real claims under externally sealed inputs. No generated files or client code are run.
base=Path('runs/sho-backward-methods-913311e');D=o.D
kw=dict(root=Path('.'),baseline=base/'generated',baseline_sha='b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d',baseline_index_sha=o.TRUSTED[o.W40][0],baseline_catalog_sha=o.TRUSTED[o.W40][1],approved=D/'proposed.tsv',approved_sha='0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4',post=None,owners=None,owners_sha=None,record=False)
identity=dict(post=base/'generated',owners=base/'export/functions.tsv',owners_sha=o.W40)
preview=dict(baseline=Path('runs/sho-string-sentinels-913311e/generated'),baseline_sha='8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26',baseline_index_sha=o.TRUSTED[o.W22][0],baseline_catalog_sha=o.TRUSTED[o.W22][1])
for name,fields,reason in [('controlled cancel',dict(approved=D.parent/'PlayerExtent/rejected-control.tsv',approved_sha='340e0fb26f3c93a01b5109cb0cd97c3be28556fb06106ae0703351bcba34d485'),'outside exact'),('wrong proposal pin',dict(approved_sha='0'*64),'digest '),('selected as W40',identity,'post paths'),('W38 as active',preview|identity,'W38 preview only'),('mixed catalog',dict(baseline_catalog_sha=o.TRUSTED[o.W22][1]),'unsealed predecessor tuple'),('mixed INDEX',dict(baseline_index_sha=o.TRUSTED[o.W22][0]),'unsealed predecessor tuple'),('wrong ledger',dict(baseline_sha='0'*64),'unsealed predecessor'),('wrong root',dict(baseline=preview['baseline']),'baseline path')]:
    no(name,o.run,SimpleNamespace(**(kw|fields)),why=reason)
print(json.dumps(dict(negatives=refused,invented=synthetic,actual_claims=len(refused)-synthetic),indent=2))
