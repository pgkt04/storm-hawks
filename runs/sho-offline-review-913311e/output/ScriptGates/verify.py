"""Independent W49 script/role/readback oracle. Reads literal data only; no package imports.

Use --fixtures PATH for exact selections with report payloads shared by root,
--evidence PATH for complete context/citation and startup receipts. Optional
--post checks candidate DATA; --responses can additionally check JSON reader
outputs saved by the caller (array of {argv,output} for every fixture).
"""
import argparse
from array import array
from bisect import bisect_left
from collections import Counter, defaultdict, deque
import csv
from functools import lru_cache
import hashlib
import io
import json
from pathlib import Path
import re

B48='d8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
I45='219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
W1='runs/sho-wave1-913311e/output'
PINS={
    'BindingIndex/bindings_ext.tsv':'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8',
    'ApiReach/sites.tsv':'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627',
    'ApiReach/route.tsv':'47ab5e647be1e6234ad882aadeb914995aad12ab8c05c5cf6e1d63554349054d',
    'ApiReach/scopes.tsv':'d02e2592e6428120c61878b92cd6a69e7ba2f63aaaaf100a6fc888dc290077f1',
    'ApiReach/calls.tsv':'4fca05bb4e2f22a131f3ec6e9e77ac10ff23d0f2af8aec2bd993e41f3fa319d6',
    'EngineTypes/members.tsv':'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    'EngineTypes/protocols.tsv':'d8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
    'EngineTypes/slots.tsv':'74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
}

def need(ok, message):
    if not ok:
        raise ValueError(message)

def digest(blob): return hashlib.sha256(blob).hexdigest()
def packed(obj): return (json.dumps(obj,ensure_ascii=True,sort_keys=True,separators=(',',':'))+'\n').encode('ascii')

def distinct(pairs):
    out=dict(pairs)
    need(len(out)==len(pairs),'duplicate JSON key')
    return out

def unpack(blob): return json.loads(blob,object_pairs_hook=distinct)

def pinned(parent,rel,pin):
    p=parent/rel
    need(p.resolve(strict=True)==p and p.is_relative_to(parent),'linked or unexpected path: '+str(p))
    raw=p.read_bytes()
    need(digest(raw)==pin,'unmatched receipt: '+str(p))
    return raw

def table(raw): return list(csv.DictReader(io.StringIO(raw.decode('utf-8-sig')),delimiter='\t'))
def hx(s): return hex(int(s,16))
def record(row): return row['script'],row['record_file_offset']

def catalog(p,pin):
    c=unpack(pinned(p,'catalog.json',pin))
    need(c['scope']=='static-source-review' and type(c['schema']) is int and c['schema']==1 and c['linked_index']==I45 and c['observed_gameplay'] is False and c['runtime_authority'] is False,'wrong catalog authority')
    return c

def labels_from_origins(read):
    out=[]
    def add(source,line,scope,name,role,target,witness):
        out.append(dict(source=source,line=str(line),scope=scope,name=name,role=role,target=hx(target),witness=hx(witness)))
    exports=read('BindingIndex/bindings_ext.tsv')
    for i,r in enumerate(exports,2):
        def export(role,target): add('exports',i,r['module'],r['member'],role,target,r['registration_va'])
        if r['tp_new']:
            need(r['kind']=='type','a non-type record cannot supply a constructor role');export('tp_new',r['tp_new'])
        export(r['kind'],r['target_va'])
    for i,r in enumerate(read('EngineTypes/members.tsv'),2):
        for role,field,witness in [('getter','getter_va','getter_literal_va'),('method','method_va','methoddef_va'),('setter_diagnostic' if r['setter_evidence']=='read_only_diagnostic' else 'setter','setter_va','setter_literal_va')]:
            if r[field]: add('members',i,r['map_anchor'],r['name'],role,r[field],r[witness])
    for src,role in [('slots','slot'),('protocols','protocol')]:
        for i,r in enumerate(read('EngineTypes/'+src+'.tsv'),2): add(src,i,r['type'],r['slot'],role,r['target_va'],r['cell_va'])
    return out,exports

def map_uses(uses,exports):
    keyed={}
    for i,e in enumerate(exports,2):
        k=e['module'],e['member']
        need(k not in keyed,'ambiguous qualified export')
        keyed[k]=(i,e)
    refs=[]
    for n,u in enumerate(uses,2):
        item=keyed.get((u['module'],u['member']))
        if item:
            i,e=item
            need(tuple(u[k] for k in ('extended_kind','extended_target_va','registration_va','tp_new'))==tuple(e[k] for k in ('kind','target_va','registration_va','tp_new')),'crossed role/registration at use '+str(n))
        else:
            need((u['extended_kind'],u['extended_target_va'],u['registration_va'],u['tp_new'])==('unknown','','',''),'unresolved row carries grant')
        refs.append(dict(source_line=str(n),export_line=str(item[0]) if item else ''))
    return refs

def earlier_receipts(uses,exports):
    # Independently verify that W0's narrower direct-site observations were
    # not promoted to registrations where W1 has an extended-only record.
    name=lambda r:(r['module'],r['member'])
    old={name(e):e for e in exports if e['in_wave0']=='1'};direct=Counter(name(u) for u in uses if u['origin']=='W0')
    need(all(str(direct[name(e)])==e['direct_script_sites'] for e in exports),'W0 direct-site count mismatch')
    for u in uses:
        e=old.get(name(u),{})
        need((u['W0_role'],u['W0_candidate_va'],u['W0_registrar_va'])==(e.get('kind','unknown'),e.get('target_va',''),e.get('registrar_va','')),'W0 witness substituted')

USE_FIELDS='script qualified_scope line record_file_offset spelling member_offset call_offset candidate_phases'.split()

def select(mode,value,labels,uses,refs,locators,include_uses=False):
    cited={r['export_line'] for r,u in zip(refs,uses,strict=True) if mode=='scope' and u['qualified_scope']==value and r['export_line']}
    if mode=='scope': matched=[r for r in labels if r['source']=='exports' and r['line'] in cited]
    elif mode=='name': matched=[r for r in labels if r['scope']+'.'+r['name']==value]
    elif mode=='va': matched=[r for r in labels if r['target']==value]
    else: raise ValueError('unknown mode')
    cited={r['line'] for r in matched if r['source']=='exports'}
    observed=[]
    for ref,u in zip(refs,uses,strict=True):
        if mode=='scope': matches=u['qualified_scope']==value
        elif ref['export_line']: matches=ref['export_line'] in cited
        else: matches=mode=='name' and u['module']+'.'+u['member']==value
        if matches:
            observed.append(dict(source_line=int(ref['source_line']),export_line=ref['export_line'],**{k:u[k] for k in USE_FIELDS}))
    need(matched or observed or mode=='va','unknown exact selector: '+value)
    points=sorted(({value} if mode=='va' else set())|{r['target'] for r in matched},key=lambda s:int(s,16))
    statuses={p:locators[p]['status'] if p in locators else 'unnamed' for p in points}
    base=dict(labels=matched,references=len(observed),unresolved=[r for r in observed if not r['export_line']],targets=[locators[p] for p in points if p in locators])
    if mode=='scope' or include_uses: base['uses']=[r for r in observed if r['export_line']]
    return dict(argv=['--'+mode,value,'--frontier']+(['--uses'] if include_uses else []),prior=base,frontier_keys=[p for p in points if statuses[p]=='entry'],excluded={p:k for p,k in statuses.items() if k!='entry'})

DOMAINS=('active','methods','helpers','mixed')
OP_CALL=re.compile(r'\b(op_\w+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')

def source_projection(keys,reports,case_map):
    points={s['va'] for p in keys for s in reports[p]['first_stops']}
    return {a:{k:v for k,v in case_map['active',a].items() if k!='domain'} for a in points}

def bind_prior_fixtures(br,baseline,fixtures,manifest,reports,original):
    # The old reader answers are built, not obtained by execution of any
    # project code. Source is only compared as line-addressed literal text.
    wanted=set().union(*(set(f['frontier_keys'])|set(f['excluded']) for f in fixtures));by_domain={d:{} for d in DOMAINS}
    cut_points={s['va'] for f in fixtures for p in f['frontier_keys'] for s in reports[p]['first_stops']};active_points=wanted|cut_points
    for band in {int(p,16)>>16 for p in active_points}:
        stem=f'bands/{band:04x}0000';name=stem+'.tsv'
        if name not in manifest['review']: continue
        raw=baseline(name);fields=raw[:raw.index(b'\n')].decode('ascii').split('\t')
        for a in active_points:
            if int(a,16)>>16!=band:continue
            at=raw.find(b'\n'+a.encode('ascii')+b'\t');
            if at>=0:
                end=raw.index(b'\n',at+1);row=dict(zip(fields,raw[at+1:end].decode('ascii').split('\t'),strict=True));src=original(int(a,16));need(src and all(src[k]==v for k,v in row.items() if k!='line'),'different physical case '+a);by_domain['active'][a]=(row,'generated/'+stem+'.cpp')
    need(cut_points<=by_domain['active'].keys(),'missing active cut-source receipt')
    for d in DOMAINS[1:]:
        locations=table(baseline(d+'/locations.tsv'));rows=table(baseline(d+'/sites.tsv'))
        for l,r in zip(locations,rows,strict=True):
            need(l['pc']==r['va'] and not r['owner'],'detached row owner/identity mismatch')
            if r['va'] in wanted:by_domain[d][r['va']]=(dict(r,line=l['line'],packet=l['entry']),'review/'+d+'/review.cpp')
    def source(path):
        return baseline(path.removeprefix('review/')) if path.startswith('review/') else pinned(br.parent,path,manifest['source'][path])
    def lines(wanted_lines):
        result={}
        for path,indices in wanted_lines.items():
            result[path]={i:line.rstrip(b'\n\r').decode('ascii') for i,line in enumerate(io.BytesIO(source(path)),1) if i in indices}
            need(set(result[path])==indices,'source lines not present')
        return result
    windows=defaultdict(set)
    for index in by_domain.values():
        for r,path in index.values():
            start=int(r['line']);windows[path].update(range(start,start+3))
    texts=lines(windows);case_map={};ops=set()
    for d,index in by_domain.items():
        for a,(r,path) in index.items():
            i=int(r['line']);ll=texts[path];need(ll[i]=='case '+a+':' and ll[i+1]==f"// guest {a} size={r['size']} ops={r['ops']} kind={r['kind']}",'physical source case mismatch')
            case=dict(r,line=i,statement=ll[i+2],domain=d,path=path);m=OP_CALL.search(case['statement'])
            if m:
                need(m[2]==a,'different operation PC');case.update(symbol=m[1],operands=m[3].split(',')[1:]);
                if a in wanted:ops.add((d,m[1]))
            case_map[d,a]=case
    def_rows={};windows=defaultdict(set)
    for r in table(baseline('kernels.tsv')):
        key=r['domain'],r['symbol']
        if key in ops:
            need(key not in def_rows,'duplicate definition');start,end=int(r['line']),int(r['end']);def_rows[key]=dict(r,line=start,end=end);windows[r['path']].update(range(start,end+1))
    texts=lines(windows);need(set(def_rows)==ops,'missing operation definition')
    for r in def_rows.values():
        ll=texts[r['path']];need(r['symbol']+'(' in ll[r['line']] and ll[r['end']]=='}','source definition mismatch');r['source']='\n'.join(ll[i] for i in range(r['line'],r['end']+1))
    for f in fixtures:
        points=sorted(set(f['frontier_keys'])|set(f['excluded']),key=lambda a:int(a,16));cases=[case_map[d,a] for d in DOMAINS for a in points if (d,a) in case_map];symbols={(r['domain'],r['symbol']) for r in cases if 'symbol' in r};prior=f['prior']
        f['frontier_sources']=source_projection(f['frontier_keys'],reports,case_map)
        prior.update(scope='static source only',linked_index=I45,runtime_authority=False,observed_gameplay=False,cases=cases,definitions=[def_rows[k] for k in sorted(symbols,key=lambda t:(DOMAINS.index(t[0]),t[1]))]);
        for kind,field,file,col in [('service','services','services.tsv','va'),('switch','switches','switches.tsv','pc')]:
            addresses={c['va'] for c in cases if c['kind']==kind}
            if addresses:prior[field]=[r for r in table(baseline(file)) if r[col] in addresses]
        mixed={r['va'] for r in cases if r['domain']=='mixed'}
        if mixed:prior['held_tables']=[r for r in table(baseline('mixed/tables.tsv')) if r['pc'] in mixed]
        parents={(r['domain'],r['va']) for r in cases if r['domain'] in ('methods','helpers')}
        if parents:prior['held_calls']=[r for r in table(baseline('helpers/origins.tsv')) if ('methods' if r['layer']=='43' else 'helpers',r['pc']) in parents]

# Site records are data. Index only physical starts; no guessing over a gap.
class Sites:
    def __init__(self,raw,switches):
        self.raw=raw; self.arms={r['pc']:[int(a,16) for a in r['targets'].split(',')] for r in switches}
        self.starts=array('I'); self.offsets=array('I'); stream=io.BytesIO(raw)
        self.fields=stream.readline().decode('ascii').strip().split('\t');pos=stream.tell()
        need(self.fields=='va size ops owner mnemonic kind target reason'.split(),'wrong raw fields')
        for line in stream:
            n=line.index(b'\t')
            self.starts.append(int(line[:n],16)); self.offsets.append(pos); pos+=len(line)
    @lru_cache(maxsize=32768)
    def __call__(self,pc):
        i=bisect_left(self.starts,pc)
        if i==len(self.starts) or self.starts[i]!=pc: return None
        pos=self.offsets[i];end=self.raw.index(b'\n',pos)
        r=dict(zip(self.fields,self.raw[pos:end].rstrip(b'\r').decode('ascii').split('\t'),strict=True))
        if r['kind']=='switch': r['targets']=self.arms[r['va']]
        return r

# Fixed W45 adjudication labels for syntactic caller-context restrictions.
WIN={0x694e24:0x694ce9};CFG={0x401600:0x4014b0};SLASH={0x88f112:0x88f100,0x42f1a3:0x42f170}
PARENTS={0x403739:{0x404085:0x403f70,0x404e56:0x404e00},0x404204:{0x404880:0x4046d0},0x7b2495:{0x622119:0x622070},0x7b2822:{0x62212f:0x622070},**dict.fromkeys((0x4014fb,0x401531,0x4015e8,0x4016c4),WIN),**dict.fromkeys((0x42b3c5,0x42b3cb),CFG),**dict.fromkeys((0x623e3e,0x623e4f),SLASH)}
LINEAGE={0x694e24:(),0x401600:(WIN,),0x42f1a3:(WIN,{0x401611:0x4014b0})}
CONDITIONAL=set('JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ'.split())

def call_label(lookup,pc,owner,target):
    r=lookup(pc)
    return bool(r and r['kind']=='call' and r['size']=='5' and r['owner']==hex(owner) and r['target']==target)

def caller_receipt(lookup,stack,site,allowed):
    if not stack or stack[-1]-5 not in allowed: return False
    head=stack[-1]-5; ancestors=LINEAGE.get(head,())
    if head in LINEAGE and len(stack)!=len(ancestors)+1: return False
    if head==0x62212f:
        if len(stack)<3: return False
        ancestors=({0x6237e6:0x6236e0},{0x623572:0x6234c0})
    target=site['owner']
    for resume,group in zip(reversed(stack),(allowed,*reversed(ancestors))):
        pc=resume-5
        if pc not in group or not call_label(lookup,pc,group[pc],target): return False
        target=hex(group[pc])
    return True

def graph(lookup,policy,root,states=2000,depth=32,encounter=None):
    need(states>0 and depth>0,'nonpositive graph bounds')
    r=lookup(root);need(r and r['owner']==hex(root),'ineligible graph root')
    first=(root,());queue=deque([(first,0)]);pred={first:None};cuts={};limits=Counter()
    while queue:
        current,d=queue.popleft();pc,stack=current;r=lookup(pc);kind=r['kind'];resume=pc+int(r['size']);dest=int(r['target'],16) if r['target'] else None
        gate=policy.get(pc)
        if gate and encounter is not None:encounter.setdefault(pc,d)
        def cut(cause,where=None,reason=None):
            key=(pc,cause,where)
            if key in cuts:return
            pos=current;route=[]
            while pos is not None:
                route.append(hex(pos[0]));pos=pred[pos]
            row=dict(r,cause=cause,destination=hex(where) if where is not None else None,checkpoint=gate['id'] if gate else None,steps=d,pending_resumes=list(map(hex,stack)),path=route[::-1]);
            if reason is not None: row['reason']=reason
            cuts[key]=row
        def edge(label,ctx,transfer):
            target=lookup(label);key=(label,ctx)
            if not target: cut('unlisted-'+transfer,label)
            elif transfer=='call' and target['owner']!=hex(label): cut('not-function-entry',label)
            elif transfer in ('fallthrough','branch') and target['owner']!=r['owner'] and not (transfer=='branch' and r['mnemonic']=='JMP' and target['owner']==hex(label)):cut('cross-owner-'+transfer,label)
            elif key not in pred:
                if len(ctx)>depth: limits['depth']+=1
                elif len(pred)>=states: limits['states']+=1
                else: pred[key]=current;queue.append((key,d+1))
        if gate and gate['if_presented']!='reached': cut('policy-'+gate['if_presented'])
        elif kind=='stop': cut('emitted-stop')
        elif kind=='native' and r['mnemonic']=='RDTSC': cut('missing-cpu-feature',reason='guest timestamp counter absent')
        elif kind=='initializer':
            if (pc,dest,resume)==(0x694d78,0x695734,0x694d7d):edge(0x694ec8,stack+(resume,),'call')
            else:cut('unknown-table',dest)
        elif kind=='ret':
            if stack:
                if pc==0x694fa9 and stack[-1]==0x694d7d:edge(0x6958aa,stack,'call')
                edge(stack[-1],stack[:-1],'resume')
        elif kind=='service' and pc==0x68b5d2 and not (len(stack)>=2 and call_label(lookup,stack[-2]-5,stack[-2]-10,hex(stack[-1]-75)) and call_label(lookup,stack[-1]-5,stack[-1]-75,'0x68b550')):
            cut('missing-parent' if len(stack)<2 else 'wrong-parent',reason='requires paired constructor callers and retired first scalar')
        elif kind in ('service','bind','invoke') and pc in PARENTS and not caller_receipt(lookup,stack,r,PARENTS[pc]):cut('wrong-parent' if stack else 'missing-parent',reason='requires caller '+' or '.join(map(hex,PARENTS[pc])))
        elif kind in ('native','service','bind','invoke','data'):edge(resume,stack,'fallthrough')
        elif kind=='switch':
            for arm in r['targets']:edge(arm,stack,'branch')
        elif kind in ('call','branch') and dest is None:cut('indirect-'+kind)
        elif kind=='call':edge(dest,stack+(resume,),'call')
        elif kind=='branch':
            if r['mnemonic'].upper() in CONDITIONAL:edge(resume,stack,'fallthrough');edge(dest,stack,'branch')
            elif r['mnemonic'].upper()=='JMP':edge(dest,stack,'branch')
            else:cut('unknown-branch-form')
        else:raise ValueError('unrecognized physical kind '+kind)
    ranked=sorted(cuts.values(),key=lambda a:(a['steps'],int(a['va'],16),a['cause']))
    return dict(states=len(pred),max_states=states,max_depth=depth,truncated=bool(limits),cut_edges=dict(limits),first_stops=[dict(v,rank=i) for i,v in enumerate(ranked,1)])

def scene_contexts(read,uses,startup):
    scopes=read('ApiReach/scopes.tsv');calls=read('ApiReach/calls.tsv');original=read('ApiReach/route.tsv')
    ctx={record(x):x for x in scopes};where={(record(c),c['call_offset']):c for c in calls}
    need(len(ctx)==len(scopes) and len(where)==len(calls) and len({(record(u),u['member_offset']) for u in uses})==len(uses),'mixed code records or use offsets')
    for r in (*calls,*original):
        need(all(r[k]==ctx[record(r)][k] for k in ('qualified_scope','candidate_phases')),'call/route scope or phase identity mismatch')
    for u in uses:
        c=ctx[record(u)]
        need(u['qualified_scope']==c['qualified_scope'] and u['candidate_phases']==c['candidate_phases'],'changed use context')
        if u['call_offset']: need(where[record(u),u['call_offset']]['target']==u['spelling'],'different literal call offset or spelling')
    seeds={}
    for i,r in enumerate(original,2):
        phases=r['candidate_phases'].split(';');numbered=sorted(p for p in phases if p[:2].isdigit());phase=numbered[0] if numbered else 'shared' if any(p.startswith('shared_') for p in phases) else 'alternative'
        code=ctx[record(r)]; need(code['qualified_scope']==r['qualified_scope'],'route changed record')
        for pair in r['offset_target_pairs'].split(';'):
            offset,label=pair.split(':',1)
            need(where[record(r),offset]['target']==label,'changed original route call label')
        seed=seeds.setdefault(record(r),dict(script=r['script'],record_file_offset=r['record_file_offset'],qualified_scope=r['qualified_scope'],review_phase=phase,evidence=[]))
        need(seed['review_phase']==phase,'route context assigned multiple phases')
        seed['evidence'].append(dict(line=i,candidate_phases=phases,offset_target_pairs=r['offset_target_pairs'],review_context=r['review_context']))
    ordered=sorted(seeds.values(),key=lambda r:(r['review_phase']=='alternative',r['review_phase']))
    need([dict(r,rank=n) for n,r in enumerate(ordered,1)]==startup['script_review'],'changed W45 script_review order or contents')
    # Preserve call-line and use-line as two distinct original coordinates.
    # Script records tied to a route are not extra entry roots. Store local
    # race call labels separately when they lack a W45 route seed.
    joined_calls=[dict(source_line=i,call=where[record(u),u['call_offset']]) for i,u in enumerate(uses,2) if u['call_offset']]
    relevant={'RaceInfo.beginSolo','RaceInfo._setup','_spawnAvatarInNewSpace','RaceInfo.prepare','RaceInfo.restorePlayerAndExit','EnterOfflineWorld','PlayerAvatar.enterWorld','CharSelection.click_done'}
    lineage=[dict(original_line=i,**r) for i,r in enumerate(calls,2) if r['qualified_scope'] in relevant]
    return list(original),[ctx[k] for k in sorted({record(u) for u in uses})],joined_calls,lineage

def controls():
    # Invented textual fixtures, not game operands. Same member and target do
    # not equate evidence identities, and a slot alias grants no script uses.
    def role(src,line,scope,name,what,addr,wit):return dict(source=src,line=line,scope=scope,name=name,role=what,target=addr,witness=wit)
    a=role('exports','2','Box','Milk','tp_new','0x10','0xe1');b=role('exports','2','Box','Milk','type','0x20','0xe1'); c=role('exports','3','Other','Milk','method','0x10','0xe2'); slot=role('slots','2','Model','Milk','slot','0x10','0xfe');labels=[a,b,c,slot]
    def use(scope,module,member,spelling):return dict.fromkeys(USE_FIELDS,'0')|dict(qualified_scope=scope,module=module,member=member,spelling=spelling)
    us=[use('Kitchen','Box','Milk','M'),use('Kitchen','Box','Milk','M'),use('Else','Other','Milk','Other.Milk'),use('Kitchen','Box','Mlik','Box.Mlik')];refs=[dict(source_line=str(i),export_line=k) for i,k in enumerate(['2','2','3',''],2)]
    loc={'0x10':{'status':'entry'},'0x20':{'status':'data'},'0x30':{'status':'gap'}}
    pick=lambda m,v:select(m,v,labels,us,refs,loc)
    k=pick('scope','Kitchen');need(k['prior']['labels']==[a,b] and k['prior']['references']==3 and [x['source_line'] for x in k['prior']['uses']]==[2,3] and [x['source_line'] for x in k['prior']['unresolved']]==[5] and k['frontier_keys']==['0x10'] and k['excluded']=={'0x20':'data'},'scope fixture')
    n=pick('name','Model.Milk');need(n['prior']['references']==0 and n['prior']['labels']==[slot] and not n['excluded'],'alias manufactured references')
    n=pick('va','0x10');need(n['prior']['references']==3 and n['prior']['labels']==[a,c,slot] and not n['excluded'],'VA expanded sibling role or lost actual alias')
    n=pick('va','0x20');need(not n['frontier_keys'] and n['excluded']=={'0x20':'data'} and n['prior']['labels']==[b],'data VA granted tp_new')
    n=pick('name','Box.Mlik');need(n['prior']['references']==1 and not n['prior']['targets'] and not n['frontier_keys'] and not n['excluded'],'typo granted target')
    need(pick('va','0x30')['excluded']=={'0x30':'gap'} and pick('va','0x31')['excluded']=={'0x31':'unnamed'},'nearest address or gap promoted')
    # Two equal-length syntactic routes: the fallthrough label precedes the
    # conditional target. A checkpoint on the common terminal label prevails.
    def node(pc,kind,mnemonic,target='',owner='0x10'):
        return dict(va=hex(pc),size='1',ops='0',owner=owner,mnemonic=mnemonic,kind=kind,target=target,reason='')
    sy={16:node(16,'branch','JE','0x14'),17:node(17,'branch','JMP','0x18'),20:node(20,'branch','JMP','0x18'),24:node(24,'stop','HALT')}; expect=dict(sy[24],rank=1,cause='policy-gated',destination=None,checkpoint='held',steps=2,pending_resumes=[],path=['0x10','0x11','0x18']);g=graph(sy.get,{24:{'id':'held','if_presented':'gated'}},16)
    need(g==dict(states=4,max_states=2000,max_depth=32,truncated=False,cut_edges={},first_stops=[expect]),'tie path or policy overwritten')
    need(graph(sy.get,{},16,states=2)['cut_edges']=={'states':2},'truncation hidden')
    def rejects(f,why):
        try:f()
        except ValueError:return
        raise ValueError('adverse control was accepted: '+why)
    registration=dict(module='Box',member='Milk',kind='type',target_va='0x20',tp_new='0x10',registration_va='0xe1');receipt=dict(module='Box',member='Milk',extended_kind='type',extended_target_va='0x20',tp_new='0x10',registration_va='0xe1')
    need(map_uses([receipt],[registration])==[dict(source_line='2',export_line='2')],'invented join failed')
    rejects(lambda:map_uses([dict(receipt,registration_va='0xe2')],[registration]),'same address with another registrar')
    rejects(lambda:map_uses([dict(receipt,tp_new='0x20')],[registration]),'type address substituted for constructor')
    rejects(lambda:map_uses([receipt],[registration,dict(registration,registration_va='0xe2')]),'duplicate qualified binding')
    rejects(lambda:pick('scope','kitchen'),'case folding')
    rejects(lambda:graph(sy.get,{},20),'interior root')
    rejects(lambda:graph(sy.get,{},16,depth=0),'unbounded override')
    cast=pick('va','0x20');cast['frontier_sources']={};good=dict(cast['prior'],frontiers={},excluded={'0x20':'data'},frontier_sources={});compare_responses([dict(argv=cast['argv'],output=good)],[cast],{})
    for bad in (dict(good,frontiers={'0x10':g}),dict(good,excluded={}),dict(good,extra_authority=True)):
        rejects(lambda:compare_responses([dict(argv=cast['argv'],output=bad)],[cast],{}),'returned grant/omission/extra key')
    code=dict(kind='service',reason='physical marker',statement='op_sample(m,0xc0)',domain='active',symbol='op_sample',operands=[])
    annotation=dict(va='0xc0',cause='missing-parent',reason='requires parent');sources=source_projection(['0x10','0x20'],{'0x10':dict(first_stops=[annotation]),'0x20':dict(first_stops=[annotation])},{('active','0xc0'):code})
    need(sources=={'0xc0':dict(kind='service',reason='physical marker',statement='op_sample(m,0xc0)',symbol='op_sample',operands=[])},'duplicate physical source or projected reason/authority leakage')
    return ['scope-use-repeat-and-unresolved','role-witness-preservation','slot-alias-not-citation','same-address-independent-registrar','data-not-tp_new','misspelling-not-corrected','gap-not-root','unnamed-no-nearest','first-discovered-equal-path','policy-before-emitted','state-limit-exposed','reject-other-registrar','reject-substituted-role','reject-ambiguous-binding','reject-folded-scope','reject-interior','reject-zero-depth','reject-extra-root','reject-hidden-exclusion','reject-extra-authority','physical-cut-not-projected-reason']

def compare_responses(records,fixtures,reports):
    # The optional saved runs must cover all requested queries exactly once.
    wanted={tuple(f['argv']):f for f in fixtures}
    need(len(records)==len(wanted),'missing/extra reader fixture outputs')
    for row in records:
        f=wanted.pop(tuple(row['argv']));out=row['output']
        expected=dict(f['prior'],frontiers={p:reports[p] for p in f['frontier_keys']},excluded=f['excluded'],frontier_sources=f['frontier_sources'])
        need(packed(out)==packed(expected),'incorrect complete reader response: '+' '.join(f['argv']))
        if 'plain_output' in row:need(packed(row['plain_output'])==packed(f['prior']),'changed no-frontier CLI')

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    for key in ('root','baseline','snapshot'):ap.add_argument('--'+key,required=True,type=Path)
    for key in ('baseline-sha','snapshot-sha'):ap.add_argument('--'+key,required=True)
    ap.add_argument('--post',type=Path);ap.add_argument('--post-sha');ap.add_argument('--fixtures',type=Path);ap.add_argument('--evidence',type=Path);ap.add_argument('--responses',type=Path)
    args=ap.parse_args();base=args.root.resolve(strict=True);br=(base/args.baseline/'review').absolute();snap=(base/args.snapshot).absolute()
    need(args.baseline_sha==B48 and args.snapshot_sha==I45 and bool(args.post)==bool(args.post_sha),'wrong pins or incomplete post pair')
    proof=controls();b=catalog(br,B48);ix=unpack(pinned(snap,'INDEX.json',I45));need(ix['live_clearance'] is False and ix['observed_gameplay'] is False,'W45 authority')
    read=lambda f:table(pinned(base/W1,f,PINS[f]));baseline=lambda f:pinned(br,f,b['files'][f]);receipt=lambda f:pinned(snap,f,ix['integrity'][f])
    labels,exports=labels_from_origins(read);physical_labels=table(baseline('labels.tsv'))
    need(len(labels)==len(physical_labels) and Counter(tuple(sorted(r.items())) for r in labels)==Counter(tuple(sorted(r.items())) for r in physical_labels),'original role/witness multiset mismatch')
    labels=physical_labels # preserve W48 authorial serialization order on queries
    uses=read('ApiReach/sites.tsv');need(uses==table(baseline('uses.tsv')),'prior script site changed');refs=map_uses(uses,exports);earlier_receipts(uses,exports);need(refs==table(baseline('refs.tsv')),'wrong ordinal or original export')
    rows=table(baseline('targets.tsv'));loc={r['target']:r for r in rows};need(len(rows)==len(loc) and set(loc)=={r['target'] for r in labels},'labels and target domain disagree')
    sites=Sites(receipt('generated/sites.tsv'),table(receipt('generated/switches.tsv'))); owners={hx(r['entry_va']) for r in table(baseline('functions.tsv'))};type_addresses={r['target'] for r in labels if r['role']=='type'}
    for a,l in loc.items():
        raw=sites(int(a,16));status='data' if a in type_addresses else 'gap' if raw is None else 'entry' if raw['owner']==a else 'unowned'
        need(status==l['status'] and (a in owners)==(status=='entry') and (raw['owner'] if raw else '')==l['owner'] and bool(l['active'])==bool(raw) and (raw is None or not (a in type_addresses)),'held/eligible mismatch '+a)
    startup_source='tools/lift/startup.py';source=pinned(snap,'source/'+startup_source,ix['source_snapshot'][startup_source]).decode('ascii')
    checkpoint='tools/offline/checkpoints.tsv';cp=table(pinned(snap,'source/'+checkpoint,ix['source_snapshot'][checkpoint]));policy={int(r['primary_va'],16):r for r in cp if r['image']=='sho'}
    startup=unpack(receipt('checks/startup.json'));cold=unpack(receipt('checks/cold.json'))
    need(unpack(baseline('startup.json'))==startup and unpack(baseline('cold.json'))==cold,'startup records not original')
    route,contexts,joined_calls,scene_lineage=scene_contexts(read,uses,startup)
    checksorted=sorted(cp,key=lambda r:r['phase']!='startup')
    for i,(a,r) in enumerate(zip(checksorted,startup['checkpoint_review'],strict=True),1):
        need(a=={k:r[k] for k in a} and i==r['rank'],'changed checkpoint lineage')
        if a['image']=='sho':
            raw=sites(int(a['primary_va'],16));need(r['site']==raw and r['mapping']==('listed' if raw else 'unlisted'),'changed checkpoint mapping')
        else: need('site' not in r and r['mapping']=='other-image','other image entered sho graph')
    # Literal source-coordinate comparisons only. Never load the startup script.
    entry=re.search(r'^ENTRY = (0x[\dA-Fa-f]+)$',source,re.M);phase_block=re.search(r'^PHASES = \(\n(.*?)^\)',source,re.M|re.S)
    need(entry and hx(entry[1])==startup['entry_va'] and phase_block,'original fixed entry/phase labels')
    phases=[(name,hx(pc)) for name,pc in re.findall(r"\('([a-z_]+)', (0x[\dA-Fa-f]+)\)",phase_block[1])]
    need(phases==[(r['name'],r['entry']) for r in startup['native_review']],'original native seed labels')
    encounter={}
    for label,report in [('entry',startup['frontier']),*((r['name'],r) for r in startup['native_review'])]:
        root=startup['entry_va'] if label=='entry' else report['entry'];g=graph(sites,policy,int(root,16),states=report.get('max_states',2000),depth=report.get('max_depth',32),encounter=encounter if label=='entry' else None);raw=[{k:v for k,v in s.items() if k!='path'} for s in g['first_stops']]
        if label=='entry':need(raw==report['first_stops'] and all(g[k]==v for k,v in report.items() if k!='first_stops'),'entry frontier lineage')
        else:need(report['review_only'] is True and g['states']==report['states'] and g['truncated']==report['truncated'] and len(raw)==report['stop_count'] and raw[:8]==report['first_stops'],'independent native review root changed: '+label)
    need(encounter=={int(r['primary_va'],16):r['entry_walk_steps'] for r in startup['checkpoint_review'] if 'entry_walk_steps' in r},'wrong earliest PE checkpoint coordinates')
    cited={r['export_line'] for r in refs if r['export_line']};roles=[r for r in labels if r['source']=='exports' and r['line'] in cited];points=sorted({r['target'] for r in roles},key=lambda s:int(s,16));scopes=sorted({u['qualified_scope'] for u in uses});
    by_scope={s:select('scope',s,labels,uses,refs,loc) for s in scopes}; need(set().union(*(set(f['frontier_keys'])|set(f['excluded']) for f in by_scope.values()))==set(points),'scope closure mismatch')
    # A route record's text does not create a script-use selector. The cited
    # local/online choice has route coordinates only, not a native-bound use.
    need('CharSelection.click_done' in {r['qualified_scope'] for r in route} and 'CharSelection.click_done' not in by_scope,'route-only scope admitted')
    mode_values={'scope':['EnterOfflineWorld','RaceInfo._setup','_spawnAvatarInNewSpace','PlayerAvatar.enterWorld','start','<module>','ConnectionManager.makeScene','CharSelection.__init__'], 'name':['BigWorld.cancelCallback','BigWorld.player','Physics.teleport','BigWorld.FullScreenApsectRatio','Math.Vector3','Math.Vector3.tp_new','BigWorld.Entity','BigWorld.FootTrigger','BigWorld.createSpace'], 'va':['0x660ef0','0xa135c8','0x694faa','0x431f50','0x432030','0x81f1e0','0x44ff10','0x43d430']}
    need(all(p in loc or sites(int(p,16)) for p in mode_values['va']),'fixture VA not an exact physical case or registered target')
    mode_values['name'].extend(('BigWorld.serverTime','BigWorld.stime','BigWorld.dcursor','BigWorld.disconnect'));mode_values['va'].append('0x44cb70')
    fixtures=[select(mode,val,labels,uses,refs,loc) for mode,values in mode_values.items() for val in values]
    fixtures.extend(select('name',n,labels,uses,refs,loc,include_uses=True) for n in ('BigWorld.serverTime','BigWorld.stime','BigWorld.player','BigWorld.FullScreenApsectRatio'))
    sm=unpack(pinned(br.parent,'source-manifest.json',b['source_manifest']));need(sm['live_clearance'] is False and sm['snapshot_index_sha256']==I45,'mismatched source manifest')
    selected={p for f in fixtures for p in f['frontier_keys']}|{p for p in points if loc[p]['status']=='entry'}
    reports={p:graph(sites,policy,int(p,16)) for p in sorted(selected,key=lambda s:int(s,16))};rs=Counter(loc[p]['status'] for p in points)
    bind_prior_fixtures(br,baseline,fixtures,{'source':sm['files'],'review':b['files']},reports,sites)
    need((len(scopes),len(uses),len(cited),len(points),rs)==(233,426,67,91,{'entry':65,'unowned':1,'data':25}),'original receipt census')
    outer=dict(schema=1,scope='named-static-frontiers',linked_index=I45,runtime_authority=False,observed_gameplay=False)
    if args.post:
        pr=(base/args.post/'review').absolute();pc=catalog(pr,args.post_sha)
        for name in ('uses.tsv','labels.tsv','refs.tsv','targets.tsv','startup.json','cold.json','functions.tsv'):
            need(pc['files'][name]==b['files'][name],'replaced source receipt '+name);pinned(pr,name,pc['files'][name])
        data=pinned(pr,'frontiers.json',pc['files']['frontiers.json']);tree=unpack(data);all_reports=tree.pop('roots')
        need(packed(tree)==packed(outer) and type(all_reports) is dict and set(all_reports)=={a for a in loc if loc[a]['status']=='entry'},'unexpected W49 domain/flags')
        need(data==packed(dict(tree,roots=all_reports)),'noncanonical W49 frontier payload')
        for p,report in reports.items():need(packed(all_reports[p])==packed(report),'wrong selected W45 frontier or path: '+p)
    if args.responses:compare_responses(unpack(args.responses.read_bytes()),fixtures,reports)
    if args.fixtures:args.fixtures.write_bytes(packed(dict(cases=fixtures,reports=reports,scope='exact prior responses; add frontiers mapping each frontier_key to its full report, excluded, and frontier_sources',linked_index=I45)))
    scope_matrix={s:{k:f[k] for k in ('frontier_keys','excluded')}|{'reference_lines':[r['source_line'] for r in sorted(f['prior']['uses']+f['prior']['unresolved'],key=lambda r:r['source_line'])],'label_lines':[r['line'] for r in f['prior']['labels']]} for s,f in by_scope.items()}
    if args.evidence:args.evidence.write_bytes(packed(dict(contexts=contexts,scope_matrix=scope_matrix,uses=uses,refs=refs,joined_calls=joined_calls,scene_call_rows=scene_lineage,cited_roles=[dict(r,status=loc[r['target']]['status']) for r in roles],route=route,entry=startup['frontier'],phases=startup['native_review'],conditional_cold=cold['conditional_cold']['frontier'],checkpoints=startup['checkpoint_review'],controls=proof)))
    summary=dict(scopes=len(scopes),records=len(contexts),uses=len(uses),cited=sum(bool(r['export_line']) for r in refs),export_rows=len(cited),role_addresses=len(points),statuses=rs,eligible_graphs=len(reports),reports_sha256=digest(packed(reports)),states=sum(r['states'] for r in reports.values()),cuts=sum(len(r['first_stops']) for r in reports.values()),limits=sum(r['truncated'] for r in reports.values()),fixtures=len(fixtures),route_rows=len(route),startup_records=len(startup['script_review']),controls=proof,post_checked=bool(args.post))
    print(json.dumps(summary,sort_keys=True))

if __name__=='__main__':main()
