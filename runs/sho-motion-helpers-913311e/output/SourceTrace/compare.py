"""Cross-review already generated preflight tables, from repo root; no peer code imports."""
from collections import Counter,defaultdict
from hashlib import sha256
from pathlib import Path
import csv,json
here=Path(__file__).resolve().parent
peer=here.parent/'SourceGraph'
runs=Path('runs')
old=runs/'sho-gap-methods-913311e'; parent=runs/'sho-detached-methods-913311e'; nested=runs/'sho-motion-helpers-913311e'
def table(p):
    with p.open(encoding='ascii',newline='') as f: return list(csv.DictReader(f,delimiter='\t'))
def eq(a,b):
    if a!=b: raise ValueError('cross-review mismatch',str(a)[:150],str(b)[:150])
eq((here/'origins.tsv').read_bytes(),(peer/'origins.tsv').read_bytes())
role_rows=table(peer/'role-contexts.tsv'); labels=table(runs/'sho-source-labels-913311e/labels.tsv')
eq(len(role_rows),len(labels)); local={r['labels_line']:r for r in table(here/'roles.tsv')}
for n,(p,l) in enumerate(zip(role_rows,labels),2):
    eq(p['labels_row'],str(n));eq({k:p[k] for k in l},l)
    r=local.get(str(n))
    eq(p['context'],'no-W43-packet' if not r else ('no-W44-origin' if r['uses']=='0' else 'has-W44-origin'))
    if r:
        for k,j in zip(('entry_case','first_stop','first_case','reason','uses'),('w43_entry_case','first_w43_stop','first_case','first_reason','origin_count')):eq(r[k],p[j])
paths=table(here/'paths.tsv'); chains=table(peer/'chains.tsv')
expected=Counter()
for r in paths:
    for prefix in ('','next_'):
        if r[prefix+'helper']:
            expected[r['labels_line'],r['target'],r['entry_case'],r['pc'],r['call_case'],r['packet_line'],r['helper'],r['next_pc'] if prefix else '',r['next_packet_line'] if prefix else '',r[prefix+'helper'],'W44/'+r[prefix+'stage'],r[prefix+'helper_line']]+=1
eq(Counter(tuple(r[k] for k in 'labels_row target w43_entry_case w43_origin w43_origin_case w42_origin_packet_line w44_primary w44_origin w44_origin_trial_line destination dest_tape dest_packet_line'.split()) for r in chains),expected)
records=table(here/'records.tsv'); packets=defaultdict(list); stops={}; cases={r['pc']:r for r in table(parent/'sources/locations.tsv')}
for r in table(parent/'sources/sites.tsv'):
    if r['kind']=='stop': stops[r['va']]=(cases[r['va']]['entry'],r['target'],r['reason'])
thunks={int(r['entry_va'],16):r['thunk'] for r in table(old/'export/functions.tsv')}
catalog=(old/'generated/generated.json').read_bytes()
eq(sha256(catalog).hexdigest(),'1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7')
donors={}
for band,va in [('00400000','0x40a569'),('00620000','0x625595')]:
    name='bands/'+band+'.cpp'; raw=(old/'generated'/name).read_bytes()
    eq(sha256(raw).hexdigest(),json.loads(catalog)['files'][name])
    line,=[x for x in raw.decode('ascii').splitlines() if x.startswith('return stop('+va+',')]
    args,ops=line.split('); // '); mnemonic,why=json.loads('['+args.split(',',1)[1]+']')
    donors[mnemonic]=json.loads(ops),why
import_rows=[]
for stage in ('trial','second'):
    with (nested/stage/'packets.jsonl').open(encoding='ascii') as f:
        for n,t in enumerate(f,1):
            e,(pc,size,m,ops),sel,raw=json.loads(t); packets[hex(e)].append((hex(pc),'W44/'+stage,str(n),str(size),m))
            if m in donors and ops[0]==donors[m][0][0]:
                original,why=donors[m]
                if m=='CALL':
                    eq((ops[:2],ops[2][:2],ops[2][2][:2],ops[3:]),(original[:2],original[2][:2],original[2][2][:2],original[3:]))
                    eq(ops[2][2][2],['const',pc+size,4])
                else: eq(ops,original)
                stops[hex(pc)]=(hex(e),'',why);import_rows.append((hex(pc),why))
            elif m=='CALL':
                if ops[-1][0]=='CALLIND': stops[hex(pc)]=(hex(e),'','not-near-direct-call')
                else:
                    dest=ops[-1][2][0][1];stops[hex(pc)]=(hex(e),hex(dest),{None:'call-unresolved-entry','0':'call-unowned-resume','1':'call-thunk'}[thunks.get(dest)])
eq(Counter((r['entry'],r['pc'],'W44/'+r['stage'],r['packet_line']) for r in records),Counter((e,*v[:3]) for e in packets for v in packets[e]))
expanded=table(peer/'nested-lines.tsv'); eq(Counter((r['chains_row'],r['entry'],r['pc'],r['tape'],r['packet_line'],r['size'],r['mnemonic']) for r in expanded),Counter((str(n),r['destination'],*v) for n,r in enumerate(chains,2) for v in packets[r['destination']]))
eq(len(import_rows),2);print('W42 donors:',import_rows)
peer_stops=table(peer/'stop-contexts.tsv');eq(Counter((r['pc'],r['entry'],r['target'],r['reason']) for r in peer_stops),Counter((k,*v) for k,v in stops.items()))
first={}
for pc in sorted(stops,key=lambda k:int(k,16)): first.setdefault(stops[pc][0],(pc,*stops[pc][1:]))
for c in chains:
    for stem,key in [('first_w43_','target'),('first_dest_','destination')]: eq(tuple(c[stem+k] for k in ('stop','target','reason')),first.get(c[key],('','','')))
print('SourceGraph OK:',len(labels),'labels;',len(chains),'paths;',len(expanded),'expanded records;',len(stops),'stop coordinates')
