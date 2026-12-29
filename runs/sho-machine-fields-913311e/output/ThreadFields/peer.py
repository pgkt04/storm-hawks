"""Compare data receipts only. Do not import the other reviewer or a guest project."""
from collections import Counter, defaultdict
import gzip
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from fields import LISTING, WIDTHS, OPERANDS, BANDS, fields
from flow import BASE, IMAGE, addr, need, pinned, rows

HERE=Path(__file__).resolve().parent
OTHER=HERE.parent/'TlsUses'
BASELINE=Path('runs/sho-gap-methods-913311e')
GPRS='EAX ECX EDX EBX ESP EBP ESI EDI'.split()
ROLES={'C-callback':'callback','frame':'typed-frame','beyond-policy-target':'denied-target',
       'policy-stop':'denied','registrar':'registration','switch-cuts':'switch-cut',
       'W42-packet-owner':'W42','method-creator-owner':'combined-creator-owner',
       'owner-entry':'owner','prior-non-TLS-literals':'non-TLS-literals',
       'prior-owned-method':'old-method','registrar-owner':'registration-owner',
       'source-label:target':'script-label','source-label:witness':'script-source'}


def controls(case):
    directory=OTHER/case
    my=json.loads((HERE/(case+'.json')).read_bytes())
    data=json.loads((directory/'deltas.json').read_bytes())
    summary=json.loads((directory/'summary.json').read_bytes())
    need(summary['baseline_returnable']==my['before_returns'] and summary['projected_returnable']==my['after_returns'],'return witnesses')
    need(summary['decision']==my['approved'],'wire')
    checked=0
    for key,item in data.items():
        mode,role=key.split(':',1)
        if role.startswith('0x'):
            continue
        record=my['roots'][ROLES.get(role,role)][mode.split('-')[-1]]
        need(item['before']==record['count'] and item['gain']['count']==record['added'] and item['loss']==0 and item['gain']['le32_sha']==record['added_label_sha'],case+':'+key)
        checked+=1
    windows={r['fs']:r for r in rows((directory/'windows.tsv').read_bytes())}
    need(len(windows)==55,'census')
    for pc,v in my['vectors'].items():
        need(list(windows[pc][k] for k in ('fs','owner','index','slot','vector_reg','index_reg','block_reg'))==v['triple'],'triple '+pc)
    for r in rows(pinned(BASELINE/'output/TlsShape/operands.tsv',OPERANDS)):
        peer=windows[r['vector_load']]
        need(r['w5_owner']==peer['owner'],'owner retention')
        if r['w5_owner']!='-' and r['adjacent_slot_load']!='-':
            need(peer['scope']=='prior' and peer['index']==r['adjacent_index_load'] and peer['slot']==r['adjacent_slot_load'],'historical TLS')
    if case=='single':
        optional=json.loads((directory/'optional.json').read_bytes());a=my['optional']['original']
        need((optional['owners'],optional['sites'],optional['prior_barriers'])==(a['owners'],a['labels'],a['barriers']) and not any(optional['detached_original'].values()) and not a['candidate_owners'],'detached owners')
        for file,key in [('new-returns.tsv','gained_returnable'),('new-call-resumes.tsv','new_resume_witness')]:
            rr=rows((directory/file).read_bytes())
            need((sorted(r['pc'] for r in rr) if file=='new-returns.tsv' else {r['call']:r['resume'] for r in rr})==my[key],'new returns')
        reg=[r for r in rows((directory/'register-uses.tsv').read_bytes()) if r['fs']=='0x5e9769']
        for role in ('index','vector'):
            held=my['vectors']['0x5e9769']['live'][role]
            need(not held['reads'] and {(r['pc'],r['kind']) for r in reg if r['role']==role}=={('0x5e9770','expected-slot')}|{(pc,'kill' if why=='overwrite' else 'prior-stop') for pc,why in held['ends'].items()},role+' contact')
        origin=json.loads((directory/'origins.json').read_bytes())
        arcs={(site,op,tgt) for tgt,x in my['origins'].items() for site,op in x['near']}
        need(arcs|{('0x5e987e','74','0x5e9886')}==set(map(tuple,origin['confirmed_relatives'])) and not origin['selected_raw_words'],'original contacts')
    return dict(comparable_root_modes=checked,census=len(windows),vector_windows=len(my['vectors']),gain=len(my['gained_returnable']),resumes=len(my['new_resume_witness']))


def direct():
    p=OTHER/'single'; src=BASELINE/'export/indexed';pe=pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'),IMAGE)
    access=list(rows((p/'access.tsv').read_bytes()));want={addr(r['pc']) for r in access}
    listing=pinned(src/'sho.text.jsonl.gz',LISTING); widths=pinned(src/'sho.text.jsonl.gz.widths',WIDTHS)
    typed={};bands={pc&0xffff0000 for pc in want}
    for band in rows(pinned(src/'sho.text.jsonl.gz.tsv',BANDS)):
        if addr(band['band_va']) not in bands:
            continue
        start,size,i,count=map(int,(band['file_offset'],band['compressed_bytes'],band['widths_offset'],band['widths_bytes']))
        end=i+count
        for line in gzip.decompress(listing[start:start+size]).splitlines():
            pc=int(line[1:line.index(b',')]);n=line.count(b'["space","ram",0]')
            if pc in want:
                _,sz,f,ops=json.loads(line);typed[pc]=(f,ops,widths[i:i+n].hex(),pe[pc-BASE:pc-BASE+sz].hex())
            i+=n
        need(i==end,'selector inventory')
    cov=defaultdict(set);counts=Counter();aliases=set();changed=set()
    for r in access:
        pc=addr(r['pc']);reg=GPRS.index(r['register'])*4;role=r['evidence'];f,ops,sel,raw=typed[pc]
        need(raw==r['bytes'],'raw '+r['pc']);counts[role]+=1
        if role not in ('read','write','read-write','address'):
            continue
        n=addr(r['width']);off=addr(r['field_offset'])
        observed=fields(f,ops,reg,sel)
        if role=='address':
            need(observed and observed['offset']==hex(off) and observed['role']=='address-only','LEA '+r['pc'])
            aliases.add((r['fs'],addr(observed['destination']),off));continue
        if observed is None:
            need((r['fs'],reg,off) in aliases and role=='write' and sel=='04' and ops[-1][0]=='STORE' and ops[-1][2][1]==['register',reg,4] and ops[-1][2][2][2]==n,'alias '+r['pc'])
        else:
            need(observed['width']==n and observed['offset']==hex(off) and set(observed['role'])==set({'read':'L','write':'S','read-write':'LS'}[role]),'literal operand '+r['pc'])
        need(0<=off<off+n<=104,'width')
        for b in range(off,off+n):
            cov[b,role.replace('-','_')].add(r['fs']+':'+r['pc'])
        if r['fs']=='0x5e9769':
            changed.add(r['pc'])
    need(changed=={'0x5e9773','0x5e9793','0x5e980e'},'new field coverage')
    table=list(rows((p/'block-coverage.tsv').read_bytes()));need(len(table)==104,'byte extent')
    for i,r in enumerate(table):
        need(i==addr(r['byte']),'byte order')
        for kind in ('read','write','read_write'):
            need((set(r[kind].split(';'))-{'-'})==cov[i,kind],'coverage '+str((i,kind)))
    return dict(evidence=counts,logical_bytes=len(table),typed_rows=len(typed))


if __name__=='__main__':
    print(json.dumps(dict(single=controls('single'),eight=controls('eight'),block=direct()),indent=2,sort_keys=True))
