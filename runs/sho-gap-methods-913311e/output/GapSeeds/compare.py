"""Cross-check GapIngress's W41 evidence data, without importing or running peer code."""
from pathlib import Path
import sys
import json
import struct
from collections import Counter,defaultdict

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
from sweep import BASE,digest,require,rows,signed,pe_layout,role_index

peer=HERE.parent/'GapIngress'
me=json.loads((HERE/'summary.json').read_bytes())
other=json.loads((peer/'counts.json').read_bytes())
files,pins=signed(Path('.'),'W41')
for k,field in [('index','index'),('sites','baseline'),('catalog','catalog'),('owners','owners'),('trial','trial_index'),('seeds','seeds'),('pe','image'),('listing','listing'),('packets','packets'),('regs','registers'),('gaps','prior_gaps'),('labels','label'),('locations','W39_locations')]:
    require(other[field]==me['inputs'][k][1]==pins[k][1], 'authority '+k)
for name,seal in me['outputs'].items():
    require(digest((HERE/name).read_bytes())==seal,'own receipt '+name)
for name,field in [('proposed','proposed'),('held','held_sha'),('contacts','evidence_sha'),('dispositions','dispositions_sha'),('numeric-rva','numeric_rva_sha')]:
    require(digest((peer/(name+'.tsv')).read_bytes())==other[field],'peer receipt '+name)
require((HERE/'proposed.tsv').read_bytes()==(peer/'proposed.tsv').read_bytes(),'roster')
require({r['entry'] for r in rows(HERE/'held.tsv')}=={r['entry'] for r in rows(peer/'held.tsv')},'holds')
require(other['structural_rvas']['fields']==me['structural_rva_fields']==8143 and other['eh']['exception_handlers']==me['handlers']==23116,'role sets')
image=files['pe'].read_bytes()
opt,sections=pe_layout(image)
resolved,installers,_,_=role_index(image,opt)
trial=json.loads(files['trial'].read_bytes())['bodies']
zone={p:e for e,b in trial.items() for lo,hi in b['ranges'] for p in range(lo,hi)}
cell={c:r['entry'] for r in rows(files['seeds']) for c in r['cells'].split(',')}
old={}
needed=set(installers)|zone.keys()
needed.update(int(r['carrier'],0) for r in rows(HERE/'relative.tsv') if r['carrier'])
packet_width={rec[1][0]:rec[1][1] for rec in map(json.loads,files['packets'].open('rb'))}
expected=Counter()

def emit(e,k,src,dest,choice,detail):
    expected[e,k,src,dest,choice,detail]+=1

with files['sites'].open('rb') as f:
    next(f)
    for line in f:
        a,n,_,ow,m,k,_,_=line.rstrip(b'\r\n').split(b'\t')
        pc=int(a,16)
        if pc in needed:
            old[pc]=(int(n),int(ow,16) if ow else 0)
        if pc in zone:
            for p in range(pc,pc+int(n)):
                if p in zone:
                    emit(zone[p],'listed-byte',hex(pc),hex(p),'hold','-')
installer_pairs=bytearray()
owned=defaultdict(list)
for pc in sorted(installers):
    owner=old.get(pc,(0,0))[1]
    installer_pairs.extend(struct.pack('<II',pc,owner))
    if owner:
        owned[owner].append(pc)
require(digest(installer_pairs)==other['installer_owner_pairs_le32_sha'],'installer ownership')
require({hex(i) for i in installers if not old.get(i,(0,0))[1]}==set(other['nonowned_installers']),'orphan installers')
for e,b in trial.items():
    if not (b['complete'] and b['contained']):
        emit(e,'incomplete-or-escaping',e,e,'hold','-')
meta={}
numeric=Counter()
for r in rows(HERE/'words.tsv'):
    e,off,section,src,k,t,_,_,role=r.values()
    loc=section+'@file:'+off
    if k=='numeric-rva':
        numeric[e,off,src,section,hex(int(t,0)-BASE),t,role]+=1
    elif k=='va':
        if int(src,0) in resolved:
            loc+=';rva-handler:'+hex(resolved[int(src,0)])
        emit(e,'absolute-word',src,t,'allowed' if role.startswith('registration-') else 'hold',loc)
    else:
        tag={'single':'getter-primary','primary':'getter-primary','paired':'getter-secondary','metadata-unresolved':'unbound','protocol-table-parent':'protocol-table-parent'}[role]
        meta[int(src,0)-1]=tag
        emit(e,'registration-metadata-word',src,t,'hold' if tag=='unbound' else 'observed',tag+';'+loc)
require(numeric==Counter(tuple(r.values()) for r in rows(peer/'numeric-rva.tsv')),'numeric add-base inventory')
for r in rows(HERE/'old.tsv'):
    pc,ow,m,k,desc,relation,x,e=r.values()
    if relation=='adjacent':
        emit(e,'old-boundary',pc,x,'observed' if k=='ret' else 'hold',f'{m}:{k}')
    elif relation=='site':
        emit(e,'old-site-target',pc,x,'hold',k)
    else:
        op,order,slot,space,width=desc.split('/')
        arg=f'{op}:{slot}:{space}:{width}'
        if relation=='typed-metadata':
            emit(cell[e],'typed-registration-metadata',pc,x,'observed',meta[int(pc,0)]+';'+arg+';ord='+order)
        else:
            emit(e,'typed-body',pc,x,'hold','other-contact;'+arg+';src=prior;ord='+order)
for r in rows(HERE/'relative.tsv'):
    e,src,n,x,carrier,owner,k=r.values()
    role={'internal-control':'matched-local-control','self-interior':'embedded-own-packet','owned-interior':'embedded-old-owned','old-untrusted':'embedded-old-unowned','old-start':'prior-listed-start','gap-unknown':'unlisted-source','outside-packet':'unresolved-own-boundary','foreign-trial':'foreign-packet-carrier'}[k]
    source=int(src,0)
    physical=image[source-BASE:source-BASE+int(n)].hex()
    support='-'
    if carrier:
        v=int(carrier,0)
        width=packet_width[v] if v in packet_width else old[v][0]
        support=f'{carrier};{hex(width)};{owner}'
    emit(e,'relative-window',src,x,'observed' if k in ('internal-control','self-interior','owned-interior') else 'hold',role+';'+support+';raw='+physical)
for r in rows(HERE/'typed.tsv'):
    e,pc,m,op,i,j,x,te,k,fip=r.values()
    tag={'internal-control':'local-control','resume-CALL':'own-call-continuation-field','resume-CALLIND':'own-call-continuation-field','self-fip':'self-fip','outside-packet':'other-contact'}[k]
    space='ram' if op in ('BRANCH','CBRANCH') else 'const'
    details=f'{tag};{op}:{j}:{space}:4;src={e};ord={i}'
    if fip:
        details+=';old-self-template='+fip
    if k.startswith('resume-'):
        details+=';tail='+k[7:]
    emit(te,'typed-body',pc,x,'hold' if tag=='other-contact' else 'observed',details)
zero_fill=Counter()
for r in rows(HERE/'operands.tsv'):
    e,pc,x,area,op,j,space,width=r.values()
    name=area+';'+':'.join((op,j,space,width))
    if area=='.text':
        emit(e,'out-text-data',pc,x,'hold',op+':'+space)
    elif not any(v<=int(x,0)<v+b-a for a,b,v,_ in sections):
        zero_fill[e,x]+=1
    else:
        emit(e,'mapped-nontext-operand',pc,x,'observed',name)
for r in rows(HERE/'calls.tsv'):
    e,pc,op,x,k=r.values()
    if op in ('CALLIND','BRANCHIND'):
        emit(e,'indirect-transfer',pc,pc,'hold',op)
        continue
    if op!='CALL':
        emit(e,'external-branch',pc,x,'hold',op)
    elif k=='not-prior-entry':
        emit(e,'nonentry-call',pc,x,'hold','-')
    elif k=='thunk':
        emit(e,'thunk-call',pc,x,'hold','-')
    else:
        emit(e,'prior-nonthunk-call-field',pc,x,'observed','outgoing-only')
    if k=='installer-owning-target':
        d=op+';owner='+x+';owned-installers:'+','.join(map(hex,owned[int(x,0)]))
        emit(e,'callee-installer-owner' if op=='CALL' else 'other-installer-owner-contact',pc,x,'hold',d)
observed=Counter(tuple(r.values()) for r in rows(peer/'contacts.tsv'))
require(observed==expected,('contact differences',list((observed-expected).items())[:4],list((expected-observed).items())[:4]))
require(sum(zero_fill.values())==21 and all(e=='0x6dffc0' for e,x in zero_fill),'virtual-only accounting')
print(json.dumps({'verdict':'OK','peer':{f:digest((peer/f).read_bytes()) for f in ('counts.json','ingress.py','contacts.tsv','proposed.tsv')},'own_summary':digest((HERE/'summary.json').read_bytes()),'event_count':sum(observed.values()),'events':Counter(k for _,k,*_ in observed.elements()),'numeric':sum(numeric.values()),'owners':len(owned),'installer_hash':digest(installer_pairs),'separate_virtual_only_6dffc0':{x:n for (e,x),n in zero_fill.items()}},sort_keys=True,indent=2))
