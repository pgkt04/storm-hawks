"""Read-only comparison of the two independent preflight receipts, from repo root."""
import csv
import hashlib
import json
from collections import Counter
from pathlib import Path

mine=Path(__file__).parent
peer=mine.parent/'NestedLedger'
w=Path('runs/sho-motion-helpers-913311e')
b=Path('runs/sho-gap-methods-913311e/generated')
h=Path('runs/sho-detached-methods-913311e/sources')

def check(ok,context):
    if not ok:raise ValueError(context)


def read(path):
    with path.open('r', encoding='ascii', newline='') as stream:
        return list(csv.DictReader(stream,delimiter='\t'))


def digest(data):return hashlib.sha256(data).hexdigest()


def compact(x):return json.dumps(x,separators=(',',':'))


for name,want in {'ledger.tsv':'8a59071461f441b9967b772fcf59569e47dd097b61e6a3d16f1b64d26658f8ee',
                  'parent-cuts.tsv':'b072feadb160d0a9f7bbf3497e9ecc28e0050db719ec66f54b2a6a84003d8a63',
                  'direct-targets.tsv':'0eca693ccbd6d73dd4b2d598ac036c2569b6dda18f4fa772390fceaa865c1b77',
                  'report.json':'42f4b88b16225e51ec3e674ae9fee742f6ab1fd3d253f40a03979442e9612eae'}.items():
    check(digest((peer/name).read_bytes())==want,name)
our=json.loads((mine/'proof.json').read_bytes())
for name,want in our['sha256'].items():check(digest((mine/name).read_bytes())==want,name)
their=json.loads((peer/'report.json').read_bytes())
for key in ('stops','kinds'):check(our[key]==their[key],key)
contacts=read(mine/'contacts.tsv')
held=[r for r in contacts if r['layer']=='43']
check(Counter(r['stop'] for r in held)==their['W43_retained_stops'],'held reasons')
parents={r['pc']:r['line'] for r in read(h/'locations.tsv')}
parent_rows=[(r['entry'],r['pc'],r['target'],parents[r['pc']],r['stop']) for r in held if r['class']=='W44-source']
check(parent_rows==[tuple(r.values()) for r in read(peer/'parent-cuts.tsv')], 'parent alias coordinates')
map_status={'W42-entry':'W42-nonthunk','W44-source':'W44-source-only','W42-thunk':'W42-thunk'}
direct=Counter((r['target'],map_status[r['class']]) for r in contacts if r['layer']=='44' and r['target'])
projected=read(peer/'direct-targets.tsv')
check(len(direct)==len(projected) and direct=={(r['target'],r['status']):int(r['count']) for r in projected},'target partitions')
lookup={r['target'].encode():r for r in projected if r['status']!='W44-source-only'}
with (b/'sites.tsv').open('rb') as sites:
    for line in sites:
        addr=line.partition(b'\t')[0]
        if addr not in lookup:continue
        r=lookup.pop(addr)
        _,_,_,owner,mn,k,t,why=line.decode().rstrip('\n').split('\t')
        check(owner==r['target'] and (mn,k,why)==tuple(r[c] for c in ('W42_first_mnemonic','W42_first_kind','W42_first_reason')),owner)
check(not lookup,'old target evidence')
roles={r['pc']:r for r in read(mine/'roles.tsv')}
records={hex(row[0]):(hex(e),raw,sel,row[3]) for part in ('trial','second') for e,row,sel,raw in map(json.loads,(w/part/'packets.jsonl').read_bytes().splitlines())}
statements=labels=0
for mine_row,p in zip(read(mine/'sites.tsv'),read(peer/'ledger.tsv'),strict=True):
    pc=mine_row['va']
    check(pc==p['pc'] and all(mine_row[key]==p[key] for key in ('size','ops','mnemonic','kind','target','reason')),pc)
    e,raw,sel,ops=records[pc]
    check((e,raw,sel,digest(compact(ops).encode()))==(p['entry'],p['raw'],p['selectors'],p['typed_sha256']),pc)
    if p['kind']=='native':continue
    r=roles[pc]
    form=r['role']
    check((r['raw'],r['selector'],r['entry'])==(raw,sel,e),pc)
    literal={'FF-indexed':'stack:esp+0x1c:4','FF-slot':'ram:0x8a4650:4','slot-value':'ram:0x8a465c:4'}.get(form,'')
    if form=='FF-register':literal=f'register:{ops[0][2][0][1]}:4'
    check(p['literal_contact_operand']==literal,pc)
    branch_labels=[hex(args[0][1]) for tag,_,args in json.loads(r['typed_control']) if tag in ('BRANCH','CBRANCH')]
    check(p['ordered_branch_labels']==','.join(branch_labels),pc)
    labels+=len(branch_labels)
    if p['kind']=='stop':
        line=f'return stop({pc},"{r["mnemonic"]}","{r["stop"]}"); // '+compact(ops)
    elif p['kind']=='ret':
        amount=0 if raw=='c3' else ops[-2][2][-1][1]
        line=f'return ret(m,{pc},{p["size"]},{amount});'
    else:
        nxt=hex(int(pc,16)+int(p['size']))
        guard=p['guard']
        check(guard=='move_string<4>' if form=='REP' else guard.startswith('op_'+r['mnemonic']+'_'),pc)
        line=f'return branch(0x0,{r["target"]},{nxt},{guard}(m,{pc}));'
    check(line==p['expected_statement'],pc)
    statements+=1
print(json.dumps(dict(entries=our['helpers'],ordered_records=len(records),control_statements=statements,typed_labels=labels,
                      parent_aliases=len(parent_rows),issued_or_source_targets=len(direct),direct_contacts=sum(direct.values()),
                      checked_held_reasons=len(held),peer='NestedLedger',result='OK'),sort_keys=True))
