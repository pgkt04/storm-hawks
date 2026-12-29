"""Read-only paired comparison; run after independent preflight, not required for it."""
import csv
import json
from pathlib import Path

folder=Path(__file__).resolve().parent

def table(name):
    with (folder/name).open(encoding='ascii',newline='') as f:
        return list(csv.DictReader(f,delimiter='\t'))

def same(a,b):
    if a!=b: raise ValueError((a,b))

peer=json.loads((folder.parent/'MoveWrites/evidence.json').read_bytes())
records={x['pc']:x for x in table('records.tsv')}
controls=table('control.tsv')
fields=table('fields.tsv')
links=table('movement-links.tsv')

def compare(x):
    r=records[x['pc']]
    same((r['bytes'],r['mnemonic'],int(r['packet_line']),json.loads(r['typed_operands'])),(x['bytes'],x['mnemonic'],x['trial_line'],x['typed_ops']))

for arg in peer['argument_operands']: compare(arg)
same(set(peer['movement']),{x['target'] for x in links})
for e,body in peer['movement'].items():
    rs=[r for r in records.values() if r['entry']==e]
    same((len(rs),sum(len(r['bytes'])//2 for r in rs),sum(len(json.loads(r['typed_operands'])) for r in rs)),(body['rows'],body['file_bytes'],body['typed_ops']))
    for item in body['fields']: compare(item)
    same([(x['pc'],int(x['base_register_offset']),x['displacement'],x['operation'],int(x['width'])) for x in fields if records[x['pc']]['entry']==e],[(x['pc'],x['base_register'],x['displacement'],x['kind'],x['width_bytes']) for x in body['fields']])
    source=body['source_label']['target']
    origins=[[r['pc'],r['bytes'],int(r['source_line'])] for r in controls if r['entry']==source and r['operation']=='CALL' and r['operand']==e]
    same(origins,body['W43_origins'])
    calls=[r for r in controls if r['entry']==source and r['operation']=='CALL']
    first=calls[0]
    same([source,first['pc'],int(first['source_line']),first['operand'],first['stop_reason']],body['first_W43_call_in_PC_order'])
    jumps=[]; calls=[]; rets=[]
    for r in controls:
        if r['entry']!=e: continue
        pc=r['pc']; record=records[pc]; line=int(record['packet_line']); ops=json.loads(record['typed_operands'])
        if r['operation'] in ('BRANCH','CBRANCH'):
            jumps.append([pc,r['mnemonic'],r['operand'],line,r['bytes'],ops[-1][2][1:]])
        elif r['operation']=='RETURN': rets.append([pc,r['bytes'],line])
        else:
            ref=r['operand'] if r['operation']=='CALL' else 'reg:'+str(ops[0][2][0][1])
            calls.append([pc,ref,r['bytes'],line])
    same(jumps,body['branches']); same(rets,body['returns']); same(calls,[[p,t,b,l] for p,t,_,b,l in body['calls']])
print('OK: matching helper counts, origins, first stops, complete fields, calls, branches, returns, and',len(peer['argument_operands']),'argument witnesses')
