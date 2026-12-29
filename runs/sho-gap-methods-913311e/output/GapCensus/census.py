"""W42 dormant policy projection. Inert table, literal, and graph comparisons only."""
from pathlib import Path
import argparse
from collections import Counter,defaultdict
import gzip
import json
import re
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from prior import BASE,IMAGE,W40,W41,PINS,Graph,branch_key,hashlib,io,load,n,ok,parameter_key,pin,sha,sig,tab
from projection import project
TRIAL='sho-gap-methods-913311e'
INDEX='91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACKETS='6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
SEEDS='77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
LABELS='18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
HEAD=b'entry\tranges\n'
CONTROLS={'CALL','CALLIND','BRANCH','CBRANCH','BRANCHIND','RETURN','CALLOTHER'}
DENY_TARGET={'handler','handler_owner','installer','installer_owner','frame','checkpoint','checkpoint_evidence','denied_target','denied','no_return_target','constructor','exit','metadata_helper','descriptor_gap','method_creator_owner','registration_owner','creator_owner','activation','prior_dormant_method'}
FIP={'FLD','FSTP','FLDZ','FST'}
SP=['register',16,4]; IP=['register',644,4]; FOUR=['const',4,4]; RAM=['space','ram',0]

def approved(raw,opts):
    lines=raw.splitlines(keepends=True);ok(lines and lines[0]==HEAD,'roster header');sel=[]
    for line in lines[1:]:
        pc=n(line.split(b'\t')[0]);ok(pc in opts and line==opts[pc] and (not sel or sel[-1]<pc),'noncanonical, held or repeated row');sel.append(pc)
    return sel

def trial(root,pe):
    p=root/'runs'/TRIAL; doc=json.loads(pin(p/'trial/index.json',INDEX));ok(doc['authorized'] is False and doc['rollback_verified'] is True and doc['packets']==PACKETS and doc['seeds']==SEEDS and doc['image']==IMAGE,'trial identity');seeds={n(x['entry']):x for x in tab(pin(p/'seeds.tsv',SEEDS))};bodies={n(k):v for k,v in doc['bodies'].items()};ok(bodies.keys()==seeds.keys() and len(bodies)==125,'trial roster');ps={e:{} for e in bodies};zones=defaultdict(set);why=defaultdict(set);opts={};keys=set();labels=defaultdict(list)
    for x in tab(pin(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS)):
        if x['target'].startswith('0x') and n(x['target']) in bodies:labels[n(x['target'])].append('/'.join(x[k] for k in ('scope','name','role')))
    for e,row in bodies.items():
        ranges=row['ranges'];ok(ranges and ranges==sorted(ranges),'trial ranges');cells=list(map(n,seeds[e]['cells'].split(',')));ok(all(int.from_bytes(pe[c-BASE:c-BASE+4],'little')==e for c in cells),'seed cells')
        if not (row['contained'] and row['complete']):why[e].add('incomplete-or-noncontained')
        for a,b in ranges:
            ok(a<b,'empty range');
            for v in range(a,b):zones[v].add(e)
        opts[e]=f'{e:#x}\t'.encode()+(';'.join(f'{a:08x}-{b-1:08x}' for a,b in ranges)+'\n').encode()
    for a,who in zones.items():
        if len(who)>1:
            for e in who:why[e].add(f'overlapping-bodies:{a:#x}')
    for line in io.BytesIO(pin(p/'trial/packets.jsonl',PACKETS)):
        e,(a,s,m,ops),w,h=json.loads(line);raw=bytes.fromhex(h);widths=bytes.fromhex(w);ok(e in ps and a not in ps[e] and pe[a-BASE:a+s-BASE]==raw and len(raw)==s and len(widths)==sum(op in ('LOAD','STORE') for op,_,_ in ops),'packet bytes or selectors');ps[e][a]=(s,m,ops,widths,raw);keys.add((m.encode(),raw,len(ops)))
    exact_keys=tuple(keys)
    keys.update(k for m,raw,c in exact_keys if (k:=parameter_key(m,raw,c)) is not None)
    keys.update(k for m,raw,c in exact_keys if (k:=branch_key(m,raw,c)) is not None)
    for e,rows in ps.items():
        covered={p for a,(s,*_) in rows.items() for p in range(a,a+s)};declared={v for a,b in bodies[e]['ranges'] for v in range(a,b)}
        if covered!=declared:why[e].add('packet-range-mismatch')
    ok(sum(map(len,ps.values()))==3789,'row count');return ps,opts,zones,why,keys,labels

def old_witness(root,name,matches):
    p=root/'runs'/name/'export/indexed'; idx_name='sho.text.jsonl.gz.tsv';listing='sho.text.jsonl.gz';width_name=listing+'.widths';idx=tab(pin(p/idx_name,'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')); widths=pin(p/width_name,'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f');requested=defaultdict(set)
    for tags in matches.values():
        for (kind,reason),a in tags.items():requested[a&~65535].add(a)
    out={};h=hashlib.sha256()
    with (p/listing).open('rb') as f:
        for band in idx:
            a=n(band['band_va']); ok(f.tell()==int(band['file_offset']),'member offset');raw=f.read(int(band['compressed_bytes']));h.update(raw)
            if a not in requested:continue
            off=int(band['widths_offset']);lim=off+int(band['widths_bytes']);wanted=requested[a]
            for l in io.BytesIO(gzip.decompress(raw)):
                pc=int(l[1:l.index(b',')]);num=l.count(b'["space","ram",0]')
                if pc in wanted:
                    old=json.loads(l);out[pc]=(old[1],old[2],old[3],widths[off:off+num])
                off+=num
            ok(off==lim,'old selectors')
        ok(not f.read(1) and h.hexdigest()=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','old listing seal')
    ok(len(out)==sum(map(len,requested.values())),'old witness missing');return out

def strip_fip(a,m,ops):
    return [([op,out,[['self-fip',0,4]]] if m in FIP and [op,out,ins]==['COPY',['register',4268,4],[['const',a,4]]] else [op,out,ins]) for op,out,ins in ops]

def with_imm32(m,ops,val):
    places={'PUSH':(('COPY',0),),'MOV':(('COPY',0),),'IMUL':(('INT_SEXT',0),),'XOR':(('INT_XOR',1),),'ADD':(('INT_CARRY',1),('INT_SCARRY',1),('INT_ADD',1))}.get(m,())
    got=[];shape=[]
    for op,o,ins in ops:
        rewritten=list(ins)
        for k,i in places:
            if k==op and len(ins)>i and ins[i]==['const',val,4]:got.append((k,i));rewritten[i]=['encoded-imm32',0,4]
        shape.append([op,o,rewritten])
    return shape if places and tuple(got)==places else None

def witnesses(a,row,matches,old):
    s,m,ops,w,raw=row;result={};near={}
    for (kind,why),v in matches.get((m.encode(),raw,len(ops)),{}).items():
        os,om,oops,ow=old[v];tag=kind+(':'+why if why else '');near[tag]=hex(v)
        if os==s and om==m and ow==w and strip_fip(a,m,ops)==strip_fip(v,m,oops):result[tag]=hex(v)
    pk=parameter_key(m.encode(),raw,len(ops))
    if pk is not None and 'native' not in result:
        template=with_imm32(m,ops,int.from_bytes(raw[-4:],'little'))
        if template is not None:
            for (_,field_hex),v in matches.get(pk,{}).items():
                os,om,oops,ow=old[v];field=bytes.fromhex(field_hex);other=with_imm32(om,oops,int.from_bytes(field,'little'))
                if os==s and om==m and ow==w and field!=raw[-4:] and template==other:
                    result['native-imm32']=hex(v);break
    return result,near

def direct_call(a,s,ops,w,raw):
    if s!=5 or len(raw)!=5 or raw[:1]!=b'\xe8' or w!=b'\x08':return None
    t=a+s+int.from_bytes(raw[1:],'little',signed=True)
    exp=[['INT_SUB',SP,[SP,FOUR]],['STORE',None,[RAM,SP,['const',a+s,4]]],['CALL',None,[['ram',t,4]]]]
    return t if ops==exp else None

def exact_ret(a,s,ops,w,raw):
    if s!=len(raw) or not (raw in (b'\xc3',b'\xf3\xc3') or (s==3 and raw[0]==0xc2)) or w!=b'\x08':return False
    shape=[['LOAD',IP,[RAM,SP]],['INT_ADD',SP,[SP,FOUR]]]
    if s==3:shape.append(['INT_ADD',SP,[SP,['const',int.from_bytes(raw[1:],'little'),4]]])
    return ops==shape+[['RETURN',None,[IP]]]

def direct_branch(a,s,m,ops,raw):
    if not ops:return None
    ct=[(o,b,x) for o,b,x in ops if o in CONTROLS];op,b,x=ops[-1];jmp=m=='JMP';preds='O NO C NC Z NZ BE A S NS P NP L GE LE G'.split();cond=('J'+preds[raw[0]&15]) if len(raw)==2 and 0x70<=raw[0]<=0x7f else ('J'+preds[raw[1]&15]) if len(raw)==6 and raw[0]==15 and 0x80<=raw[1]<=0x8f else None
    if len(ct)!=1 or b is not None or (jmp and (op!='BRANCH' or len(x)!=1)) or (not jmp and (m!=cond or op!='CBRANCH' or len(x)!=2 or x[1][2]!=1)):return None
    size=(1 if s==2 and raw[0]==0xeb else 4 if s==5 and raw[0]==0xe9 else 0) if jmp else (1 if s==2 else 4 if s==6 else 0)
    if not size:return None
    t=a+s+int.from_bytes(raw[-size:],'little',signed=True);return t if x[0]==['ram',t,4] else None

def branch_witness(a,row,matches,old):
    s,m,ops,w,raw=row;t=direct_branch(a,s,m,ops,raw)
    if t is None:return None
    for (_,oldraw),pc in matches.get(branch_key(m.encode(),raw,len(ops)),{}).items():
        os,om,oldops,ow=old[pc];oldtarget=direct_branch(pc,os,om,oldops,bytes.fromhex(oldraw))
        if oldtarget is not None and os==s and om==m and ow==w and ops[:-1]==oldops[:-1] and ops[-1][:2]==oldops[-1][:2] and ops[-1][2][1:]==oldops[-1][2][1:]:return pc
    return None

def foot(e,a,row,zones,roles):
    s,m,ops,w,raw=row;bad=set();refs=set();fips=[]
    for i,(op,out,ins) in enumerate(ops):
        fip=(m in FIP and [op,out,ins]==['COPY',['register',4268,4],[['const',a,4]]]);
        if fip:fips.append(i)
        for j,v in enumerate(([out] if out else [])+ins):
            space,addr,size=v
            if space=='register' and addr==0x110:bad.add('FS-selector')
            if space not in ('ram','const'):continue
            if addr<0x8a4a48 and addr+max(1,size)>0x8a4000:bad.add('IAT-contact:'+hex(addr))
            if space=='ram' and i==len(ops)-1 and j==0 and op in ('CALL','BRANCH','CBRANCH'):continue
            if m=='CALL' and op=='STORE' and v==['const',a+s,4] and j==2:continue
            if fip:continue
            if addr in roles['handler_metadata'] or addr in roles['handler'] or addr in roles['installer']:bad.add('typed-handler-or-metadata:'+hex(addr))
            if 0x401000<=addr<0x8a37f7:
                bad.add('noncontrol-code-value:'+hex(addr));refs.add(addr)
    return bad,refs,fips

def local_walk(e,arcs):
    visited=set();stack=[e]
    while stack:
        x=stack.pop()
        if x not in visited and x in arcs:visited.add(x);stack.extend(arcs[x])
    return visited

def census(root,name):
    pe=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE);ps,options,zone,why,keys,labels=trial(root,pe);roles=defaultdict(set)
    g,yes,owners,oldcalls,sv,imports,matches,summary=load(root,name,roles,pe,zone,why,keys);clean=g.returns(first=True);old=old_witness(root,name,matches);support=Counter();details={};rows_out=[];call_out=[];role_hit=defaultdict(set)
    for key,vs in roles.items():
        for v in vs:
            if v in zone:
                for e in zone[v]:why[e].add('old-role-'+key+':'+hex(v))
            role_hit[v].add(key)
    for e,rows in ps.items():
        arcs={};loose={};witness_only={};returns=set();calling={};tails={};disps=Counter();typedmeta=[]
        for a,row in rows.items():
            s,m,ops,w,raw=row;end=a+s;arcs[a]=[];loose[a]=[];witness_only[a]=[];disposition='';t=None;scope=[];ca=None;support_kind='';exact={};near={}
            bad,refs,fs=foot(e,a,row,zone,roles);why[e].update(f'{x}@{a:#x}' for x in bad)
            for t0 in refs:
                for b in zone.get(t0,()):
                    if b!=e:why[b].add(f'foreign-typed-value:{a:#x}->{t0:#x}')
            if fs:typedmeta.append([hex(a),fs])
            if m=='CALL':
                t=direct_call(a,s,ops,w,raw); disp='';status='';ck='';possibly=False
                if t is None:disp='held-indirect' if any(o=='CALLIND' for o,_,_ in ops) else 'held-call-shape';why[e].add(f'{disp}@{a:#x}')
                else:
                    scope=sorted(role_hit[t]);blocked=sorted(DENY_TARGET.intersection(scope));rest=roles['thunk'];i=g.at(t);callee_entry=i and g.own[i]==t
                    if t in roles['only_stopped_call_destination'] or t in roles['prior_all_method']:blocked.append('stopped-only-or-prior-method')
                    if t in zone:
                        for receiver in zone[t]:why[receiver].add(f'foreign-trial-call:{a:#x}->{t:#x}')
                    if t in roles['no_return_target']:disp='withdrawn-import-noreturn'
                    elif t not in owners:disp='withdrawn-unresolved-entry'
                    elif t in roles['denied']:disp='withdrawn-policy-boundary'
                    elif t in rest:disp='withdrawn-thunk'
                    elif end not in rows:disp='withdrawn-resume'
                    else:disp='ordinary-triple';possibly=True
                    if disp!='ordinary-triple':why[e].add(f'{disp}@{a:#x}')
                    if blocked:why[e].add(f'callee-role:{"+".join(blocked)}@{a:#x}')
                    if possibly and not callee_entry:why[e].add(f'callee-no-owned-start@{a:#x}');possibly=False
                    if possibly and i in g.cut:why[e].add(f'callee-entry-is-terminal@{a:#x}')
                    if i:ck=g.cut.get(i,g.effects.get(i,'ordinary-entry'));status='returns' if yes[i] else 'no-return-proof'
                    else:ck='absent-site';status='no-return-proof'
                    if possibly:
                        loose[a].append(end)
                        if yes[i]:arcs[a].append(end);witness_only[a].append(end)
                disposition=disp;calling[a]=(t,disp);call_out.append([hex(e),hex(a),m,hex(t) if t is not None else '',hex(end),disp,ck,status,';'.join(scope),oldcalls[t] if t else 0]);support_kind='control-template' if t is not None else 'denied-control'
            elif m=='RET':
                if exact_ret(a,s,ops,w,raw):returns.add(a);disposition='near-return';support_kind='control-template'
                else:why[e].add(f'unconfirmed-ret@{a:#x}');disposition='held-ret';support_kind='unknown'
            elif m.startswith('J'):
                t=direct_branch(a,s,m,ops,raw)
                if t is None:disposition='held-indirect-or-branch-shape';why[e].add(f'{disposition}@{a:#x}')
                elif t not in rows:
                    disposition='external-tail' if m=='JMP' and t in owners and not owners[t] else 'held-unowned-branch';why[e].add(f'{disposition}@{a:#x}')
                    if disposition=='external-tail':tails[a]=t
                    for r in zone.get(t,()):why[r].add(f'foreign-trial-branch:{a:#x}->{t:#x}')
                else:
                    disposition='local-jump' if m=='JMP' else 'local-conditional';arcs[a]=[t]+([] if m=='JMP' else [end]);loose[a]=list(arcs[a]);witness_only[a]=list(arcs[a]);
                    if any(v not in rows for v in arcs[a]):why[e].add(f'branch-exits-body@{a:#x}')
                support_kind='control-template' if t is not None else 'denied-control'
                if t is not None:
                    v=branch_witness(a,row,matches,old)
                    if v is not None:exact['old-branch-template']=hex(v)
                    else:why[e].add(f'no-confirmed-branch-template@{a:#x}');support_kind='unconfirmed-control'
            elif any(op in CONTROLS for op,_,_ in ops):
                disposition='held-other-control';why[e].add(f'{disposition}@{a:#x}');support_kind='denied-control'
            else:
                exact,near=witnesses(a,row,matches,old);disposition='noncontrol';support_kind='exact-native-witness' if 'native' in exact else 'one-bound-imm32-witness' if 'native-imm32' in exact else 'exact-stop-witness' if any(k.startswith('stop:') for k in exact) else 'unconfirmed-native-support'
                if end not in rows:why[e].add(f'fallthrough-exits-body@{a:#x}')
                else:
                    if support_kind!='exact-stop-witness':arcs[a].append(end);loose[a].append(end)
                    if support_kind in ('exact-native-witness','one-bound-imm32-witness'):witness_only[a].append(end)
                if support_kind in ('exact-stop-witness','unconfirmed-native-support'):why[e].add(f'{support_kind}@{a:#x}')
            disps[disposition]+=1;support[support_kind]+=1;rows_out.append([hex(e),hex(a),s,len(ops),m,w.hex(),disposition,hex(t) if t is not None else '',support_kind,';'.join(k+'@'+v for k,v in sorted(exact.items()))])
        ordinary={a:t for a,(t,k) in calling.items() if k=='ordinary-triple'}
        before_effect={a:([] if a in ordinary and not clean[g.at(ordinary[a])] else ts) for a,ts in loose.items()}
        for key,graph,rset,soft,pure in [('matched_possible',arcs,yes,False,False),('all_own_resumes',loose,yes,True,False),('exact_native_matched',witness_only,yes,False,False),('before_effect',before_effect,clean,False,True)]:
            seen=local_walk(e,graph);reached=seen&ordinary.keys();can_exit=set(returns)
            while True:
                more={a for a,ts in graph.items() if a not in can_exit and any(t in can_exit for t in ts)}
                if not more:break
                can_exit.update(more)
            ext={g.va[i] for i in g.walk({ordinary[a] for a in reached}|{tails[a] for a in seen&tails.keys()},rset,soft,pure)}
            rec=details.setdefault(e,{});rec[key]=dict(rows=len(seen),sha256_ordered_le32=sig(seen),external_rows=len(ext),external_sha256_ordered_le32=sig(ext),returnable=list(map(hex,sorted(can_exit))),returns=list(map(hex,sorted(seen&returns))),call_sites=list(map(hex,sorted(reached))),held_call_sites=list(map(hex,sorted((seen&calling.keys())-reached))),resumes=list(map(hex,sorted(ordinary_pc+rows[ordinary_pc][0] for ordinary_pc in reached if graph[ordinary_pc]))),cuts=list(map(hex,sorted(a for a in seen if not graph[a] and a not in returns))))
        details[e].update(labels=labels[e],rows=len(rows),terminal_returns=list(map(hex,sorted(returns))),dispositions=disps,self_fip_fields=typedmeta)
    root_roles=('activation','native_review','constructor','creator_owner','exit','prior_script','prior_dormant_method','prior_all_method','historical_method_witness','denied','handler','handler_owner','installer_owner','registration_owner','denied_creator','switch','frame','service','data','bind','invoke','method_creator_owner','method_creator','member_creator_reference','metadata_helper','allocation','registration','installer','checkpoint','checkpoint_evidence','denied_target')
    profiles={};summary['pre_effect_returnable']=sum(clean)
    for t in sorted({n(row[3]) for row in call_out if row[5]=='ordinary-triple'}):
        reachable=g.walk((t,),clean,first=True);first=defaultdict(set)
        for i in reachable:
            if i in g.cut:first['stop:'+g.cut[i]].add(g.va[i])
            if i in g.effects:first['effect:'+sv.get(g.va[i],g.effects[i])].add(g.va[i])
        profiles[hex(t)]={'first_effect_graph_size':len(reachable),'graph_sha256':sig(g.va[i] for i in reachable),'old_entry_matched_return':bool(yes[g.at(t)]),'cuts':{k:{'count':len(v),'sha256':sig(v),'lowest':hex(min(v))} for k,v in sorted(first.items())}}
    summary['prior_callee_profiles']=profiles
    saved={}
    for r in root_roles:
        src=roles[r];dct={};root_hits=set(zone).intersection(src)
        for mode in ('matched','all_own_resumes'):
            labels0=g.walk(src,yes,mode=='all_own_resumes');vas={g.va[i] for i in labels0};hits=sorted(vas&zone.keys());dct[mode]=dict(labels=len(vas),sha256_ordered_le32=sig(vas),hits=list(map(hex,hits)))
            for v in hits:
                for e in zone[v]:why[e].add(f'old-role-reach:{r}/{mode}@{v:#x}')
        dct['roots']=len(src);dct['roots_sha256']=sig(src);dct['unlisted_seed_contacts']=list(map(hex,sorted(root_hits)));saved[r]=dct
    summary.update(authority=False,post_checked=False,old_roots=saved,roles={k:len(v) for k,v in sorted(roles.items())},support=dict(support),trial_records=len(rows_out),trial_calls=len(call_out));allow={e:r for e,r in options.items() if not why[e]};
    for e,d in details.items():d['hold']=sorted(why[e]);d['candidate']=e in allow
    return summary,allow,options,details,rows_out,call_out

def report(p,name,result,approved_raw=None,*,root,post=None,post_sha=None):
    summary,allow,all_rows,details,rows,calls=result;proposal=HEAD+b''.join(allow[e] for e in sorted(allow));sel=approved(approved_raw if approved_raw is not None else proposal,allow);summary['eligible']=len(allow);summary['proposal_sha256']=sha(proposal);summary['selected']=list(map(hex,sel));summary['selected_rows']=sum(details[e]['rows'] for e in sel);summary['selected_calls']=dict(Counter(row[5] for row in calls if n(row[0]) in sel));summary['all_calls']=dict(Counter(row[5] for row in calls));summary['hold_classes']=dict(Counter(key for rec in details.values() for key in {s.split(':')[0].split('@')[0] for s in rec['hold']}));summary['baseline']=name
    summary['projection']=project(root,name,rows,sel,post,post_sha);summary['post_checked']=summary['projection']['post_checked']
    def put(name,data):
        if not p:return
        (p/name).write_bytes(data)
    def tsv(name,header,data):put(name,(header+'\n'+''.join('\t'.join(map(str,x))+'\n' for x in data)).encode('ascii'))
    put('proposed.tsv',proposal);put('summary.json',(json.dumps(summary,sort_keys=True,indent=2)+'\n').encode('ascii'));put('bodies.json',(json.dumps({hex(e):details[e] for e in sorted(details)},sort_keys=True,indent=2)+'\n').encode('ascii'))
    tsv('holds.tsv','entry\tranges\treasons',[(hex(e),all_rows[e].decode().rstrip('\n').split('\t')[1],';'.join(details[e]['hold'])) for e in sorted(all_rows) if e not in allow]);tsv('rows.tsv','entry\tpc\tsize\tops\tmnemonic\tselectors\tdisposition\ttarget\tsupport\texact_old_status_at',rows);tsv('calls.tsv','entry\tpc\tform\ttarget\town_resume\tcontrol\told_entry_status\told_callee_return_proof\troles_at_destination\texisting_ordinary_edges',calls)
    print(json.dumps({k:summary[k] for k in ('baseline','eligible','selected_rows','selected_calls','all_calls','proposal_sha256','returnable','support','hold_classes','projection')},sort_keys=True))

def main():
    a=argparse.ArgumentParser(allow_abbrev=False);a.add_argument('--root',type=Path,required=True);a.add_argument('--baseline',choices=list(PINS),default=W41);a.add_argument('--output',type=Path);a.add_argument('--approved',type=Path);a.add_argument('--approved-sha');a.add_argument('--post',type=Path);a.add_argument('--post-catalog-sha');args=a.parse_args()
    ok((args.approved is None)==(args.approved_sha is None),'incomplete roster group');ok((args.post is None)==(args.post_catalog_sha is None) and (args.post is None or args.approved is not None),'incomplete post group or missing explicit roster');raw=pin(args.approved,args.approved_sha) if args.approved else None
    report(args.output,args.baseline,census(args.root,args.baseline),raw,root=args.root,post=args.post,post_sha=args.post_catalog_sha)
if __name__=='__main__':
    try:main()
    except (ValueError,OSError,KeyError,IndexError,TypeError,struct.error) as e:print('REFUSED:',e,file=sys.stderr);sys.exit(2)
