"""Static predecessor proof over file labels and pending call continuations, not instruction semantics."""
from array import array
from bisect import bisect_left
from collections import Counter
from functools import lru_cache
import io
from physical import FIELDS,I45,canonical,require,statement

CONDITIONAL=set('''JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ'''.split())
# Required ordinary calls keyed by exact source label and owner. Chains are outer-to-inner.
WIN={0x694e24:0x694ce9}
NEEDED={0x403739:{0x404085:0x403f70,0x404e56:0x404e00},0x404204:{0x404880:0x4046d0},
        0x7b2495:{0x622119:0x622070},0x7b2822:{0x62212f:0x622070},
        **dict.fromkeys([0x4014fb,0x401531,0x4015e8,0x4016c4],WIN),
        **dict.fromkeys([0x42b3c5,0x42b3cb],{0x401600:0x4014b0}),
        **dict.fromkeys([0x623e3e,0x623e4f],{0x88f112:0x88f100,0x42f1a3:0x42f170})}
PREFIX={0x694e24:(),0x401600:(WIN,),0x42f1a3:(WIN,{0x401611:0x4014b0})}

def call(get,pc,owner,target):
    rec=get(pc)
    return rec and (rec['owner'],rec['kind'],rec['target'],rec['size'])==(hex(owner),'call',target,'5')

def family(get,pc,tag,owner):
    if not tag: return False
    last=tag[-1]-5
    if last in PREFIX and len(tag)!=1+len(PREFIX[last]): return False
    chain=PREFIX.get(last,())+(NEEDED[pc],)
    if last==0x62212f: chain=({0x6237e6:0x6236e0},{0x623572:0x6234c0})+chain
    if len(chain)>len(tag): return False
    for i,allowed in enumerate(reversed(chain),1):
        label=tag[-i]-5
        if label not in allowed or not call(get,label,allowed[label],owner): return False
        owner=hex(allowed[label])
    return True

def paired(get,tag):
    if len(tag)<2: return False
    first,second=tag[-2:]
    return call(get,first-5,first-10,hex(second-75)) and call(get,second-5,second-75,'0x68b550')

def relations(get,pc,tag,row,rule):
    # Return a barrier and reason override, or ordered structural edges. No operand work.
    kind=row['kind']; form=row['mnemonic']; end=pc+int(row['size'])
    dst=int(row['target'],16) if row['target'] else None
    def block(name,reason=None,at=None): return (name,at,reason),()
    if rule!='reached': return block('policy-'+rule)
    if kind=='stop': return block('emitted-stop')
    if kind=='native' and form=='RDTSC': return block('missing-cpu-feature','guest timestamp counter absent')
    if kind=='service' and pc==0x68b5d2 and not paired(get,tag):
        return block('missing-parent' if len(tag)<2 else 'wrong-parent','requires paired constructor callers and retired first scalar')
    if kind in ('service','bind','invoke') and pc in NEEDED and not family(get,pc,tag,row['owner']):
        return block('wrong-parent' if tag else 'missing-parent','requires caller '+' or '.join(map(hex,NEEDED[pc])))
    if kind in ('service','bind','invoke','native','data'): return None,(('fallthrough',end,tag),)
    if kind=='ret':
        if not tag: return None,()
        extra=(('call',0x6958aa,tag),) if pc==0x694fa9 and tag[-1]==0x694d7d else ()
        return None,extra+(('resume',tag[-1],tag[:-1]),)
    if kind=='initializer':
        if (pc,dst,end)!=(0x694d78,0x695734,0x694d7d): return block('unknown-table',at=dst)
        return None,(('call',0x694ec8,tag+(end,)),)
    if kind=='switch': return None,tuple(('branch',t,tag) for t in row['targets'])
    require(kind in ('call','branch'),kind)
    if dst is None: return block('indirect-'+kind)
    if kind=='call': return None,(('call',dst,tag+(end,)),)
    if form.upper()=='JMP': return None,(('branch',dst,tag),)
    if form.upper() in CONDITIONAL: return None,(('fallthrough',end,tag),('branch',dst,tag))
    return block('unknown-branch-form')

def rejection(src,kind,addr,dest):
    if not dest: return 'unlisted-'+kind
    entry=dest['owner']==hex(addr)
    if kind=='call' and not entry: return 'not-function-entry'
    if kind in ('fallthrough','branch') and dest['owner']!=src['owner']:
        if not (kind=='branch' and src['mnemonic']=='JMP' and entry): return 'cross-owner-'+kind

def path(node,parents,get,counts,unique):
    # Backward witness: each popped resume label must have its introducing call on this exact chain.
    pending=list(node[1]); trail=[]
    while True:
        pc,tag=node; trail.append(hex(pc)); unique.add(pc)
        if not parents[node]: break
        prev,kind=parents[node]; origin,outer=prev; before=get(origin)
        counts[kind]+=1
        if kind=='resume':
            require(before['kind']=='ret' and outer==tag+(pc,),'unmatched return')
            pending.append(pc)
        elif kind=='call' and before['kind']!='ret':
            require(before['kind'] in ('call','initializer') and pending and
                    pending[-1]==origin+int(before['size']) and tag==outer+(pending[-1],),'unmatched call')
            pending.pop()
        else: require(tag==outer,'caller tags changed without a call or resume')
        node=prev
    require(not pending and not tag,'orphan return tag')
    trail.reverse()
    return trail

def one(get,root,policy,metrics,arcs,unique,limit=2000,depth=32):
    require(min(limit,depth)>0 and get(root) and get(root)['owner']==hex(root),'invalid limits or root')
    layer=[(root,())]; parents={layer[0]:None}; cuts={}; bound=Counter(); distance=0
    while layer:
        following=[]
        for node in layer:
            pc,tag=node; row=get(pc); require(row['owner'],'unowned interior')
            ident,rule=policy.get(pc,(None,'reached'))
            direct,options=relations(get,pc,tag,row,rule)
            barriers=[direct] if direct else []
            for kind,addr,context in options:
                invalid=rejection(row,kind,addr,get(addr))
                if invalid:
                    barriers.append((invalid,addr,None)); continue
                child=addr,context
                if child in parents: metrics['repeated-state-edges']+=1
                elif len(context)>depth: bound['depth']+=1
                elif len(parents)>=limit: bound['states']+=1
                else:
                    parents[child]=node,kind
                    following.append(child)
            for cause,at,override in barriers:
                key=pc,cause,at
                if key in cuts:
                    metrics['duplicate-cut-keys']+=1; continue
                labels=path(node,parents,get,arcs,unique)
                require(len(labels)==distance+1 and labels[0]==hex(root) and labels[-1]==row['va'],'distance')
                cuts[key]=dict(row,steps=distance,cause=cause,checkpoint=ident,path=labels,
                               pending_resumes=list(map(hex,tag)),destination=None if at is None else hex(at))
                if override: cuts[key]['reason']=override
        distance+=1; layer=following
    metrics['same-pc-different-stack']+=len(parents)-len({k[0] for k in parents})
    metrics['states']+=len(parents); metrics['truncated-roots']+=bool(bound); metrics['cuts']+=len(cuts)
    ordered=sorted(cuts.values(),key=lambda r:(r['steps'],int(r['va'],16),r['cause']))
    for i,row in enumerate(ordered,1): row['rank']=i
    return dict(states=len(parents),max_states=limit,max_depth=depth,cut_edges=bound,truncated=bool(bound),first_stops=ordered)

def prove(raw,tables,policy,roots):
    starts=array('I'); offsets=array('I'); src=io.BytesIO(raw); src.readline(); end=0; found=set()
    for line in src:
        addr,length,_=line.split(b'\t',2); pc=int(addr,16); size=int(length)
        require(pc>=end and 1<=size<=15,'invalid site geometry')
        end=pc+size; starts.append(pc); offsets.append(src.tell()-len(line))
    @lru_cache(maxsize=32768)
    def get(pc):
        ix=bisect_left(starts,pc)
        if ix==len(starts) or starts[ix]!=pc: return None
        found.add(pc); begin=offsets[ix]
        rec=dict(zip(FIELDS,raw[begin:raw.index(b'\n',begin)].decode().split('\t'),strict=True))
        if rec['kind']=='switch': rec['targets']=[int(t,16) for t in tables[rec['va']]['targets'].split(',')]
        return rec
    for t in tables.values():
        c,j,s,d=[int(t[k],16) for k in ('cmp','ja','pc','default')]
        require(c+int(get(c)['size'])==j and j+int(get(j)['size'])==s and get(c)['mnemonic']=='CMP'
                and get(j)['mnemonic']=='JA' and get(j)['target']==t['default'] and get(s)['kind']=='switch'
                and all(get(i)['owner']==t['owner'] for i in [c,j,s,d,*get(s)['targets']]),'switch guard')
    metrics=Counter(); arcs=Counter(); unique=set()
    reports={v:one(get,int(v,16),policy,metrics,arcs,unique) for v in roots}
    result=canonical(dict(schema=1,scope='named-static-frontiers',linked_index=I45,runtime_authority=False,
                          observed_gameplay=False,roots=reports))
    bounds=Counter(); causes=Counter(); repeated=0
    for rep in reports.values():
        bounds.update(rep['cut_edges'])
        for cut in rep['first_stops']:
            causes[cut['cause']]+=1; repeated+=len(set(cut['path']))<len(cut['path'])
    return result,dict(metrics=metrics,arcs=arcs,unique_path_pcs=len(unique),bounds=bounds,causes=causes,
                       repeated_label_paths=repeated,roots=len(roots)),found

def adverse():
    """Invented labels and inert source strings only; tags never represent operand values."""
    passed=[]
    def ok(cond,label):
        require(cond,label); passed.append(label)
    def rejects(label,fn,*args):
        try: fn(*args)
        except ValueError: passed.append(label); return
        raise ValueError('accepted '+label)
    def rec(v,k='stop',owner=None,target=None,m='X',size=1):
        return dict(va=hex(v),size=str(size),ops='1',owner=hex(v if owner is None else owner),
                    mnemonic=m,kind=k,target='' if target is None else hex(target),reason='')
    def test(data,policy=None,limit=2000,depth=32):
        metrics=Counter(); arcs=Counter()
        r=one(data.get,1,policy or {},metrics,arcs,set(),limit,depth)
        return r,r['first_stops'],metrics,arcs
    data={1:rec(1,'branch',1,9,'JE'),2:rec(2,'call',1,20),3:rec(3,owner=1),
          9:rec(9,'call',1,20),10:rec(10,owner=1),20:rec(20,'branch',20,22,'JNE'),
          21:rec(21,'ret',20),22:rec(22,owner=20)}
    report,stops,met,arcs=test(data)
    ok([s['va'] for s in stops]==['0x16','0x3','0xa'] and stops[0]['path']==['0x1','0x2','0x14','0x16']
       and stops[0]['pending_resumes']==['0x3'] and met['duplicate-cut-keys']==1,'ordered-first-with-duplicate-cut')
    ok(met['same-pc-different-stack']==3 and arcs['resume']==2 and stops[-1]['path']==['0x1','0x9','0x14','0x15','0xa'],'distinct-caller-resumes')
    nested={1:rec(1,'call',1,3),3:rec(3,'call',3,5),5:rec(5)}
    ok(test(nested)[1][0]['pending_resumes']==['0x2','0x4'],'outer-to-inner-tag')
    ok(test(nested,depth=1)[0]['cut_edges']=={'depth':1},'depth-bound')
    ok(test(data,limit=1)[0]['cut_edges']=={'states':2},'state-bound')
    rejects('zero-bound',test,data,None,0)
    rejects('interior-root',test,{1:rec(1,owner=2)})
    ok(test({1:rec(1)},{1:('hold','unsupported')})[1][0]['cause']=='policy-unsupported','policy-precedence')
    ok(test({1:rec(1,'call',1,2),2:rec(2,owner=1)})[1][0]['cause']=='not-function-entry','call-interior')
    ok(test({1:rec(1,'branch',1,4,'JMP'),4:rec(4)})[1][0]['path']==['0x1','0x4'],'tail-entry')
    ok(test({1:rec(1,'branch',1,4,'JE'),4:rec(4)})[1][0]['cause']=='cross-owner-branch','conditional-foreign-owner')
    ok(test({1:rec(1,'branch',1,1,'JE'),2:rec(2,owner=1)})[2]['repeated-state-edges']==1,'self-edge')
    sw={1:dict(rec(1,'switch'),targets=[4,3,4]),2:rec(2,owner=1),3:rec(3,owner=1),4:rec(4,owner=1)}
    ok([r['va'] for r in test(sw)[1]]==['0x3','0x4'] and test(sw)[2]['repeated-state-edges']==1,'switch-no-sequential-edge')
    ok(test({1:rec(1,'call',1,4),4:rec(4,'ret')})[1][0]['cause']=='unlisted-resume','resume-hole')
    rejects('wrong-resume',path,(3,()),{(3,()):((21,(10,)),'resume')},data.get,Counter(),set())
    rejects('wrong-pending',path,(20,(10,)),{(20,(10,)):((2,()),'call')},data.get,Counter(),set())
    caller={0x694e24:rec(0x694e24,'call',0x694ce9,0x4014b0,size=5)}
    ok(family(caller.get,0x4014fb,(0x694e29,),'0x4014b0') and not family(caller.get,0x4014fb,(3,0x694e29,),'0x4014b0'),'exact-ancestry')
    pair={105:rec(105,'call',100,200,size=5),270:rec(270,'call',200,0x68b550,size=5)}
    ok(paired(pair.get,(110,275)) and not paired(pair.get,(111,275)),'paired-call-receipts')
    fields=['0x1','1','1','0x1','JMP','branch','0x4','']
    sym='op_JMP_0123456789abcdef'; text=f'return branch(0x4,0x4,0x2,{sym}(m,0x1));'
    args=({sym:(True,0)},{},{},{'0x4'})
    ok(statement(fields,'0x2',text,*args)==sym,'tail-owner-identity')
    rejects('source-owner-in-tail',statement,fields,'0x2',text.replace('(0x4,','(0x1,'),*args)
    rejects('wrong-operation-pc',statement,fields,'0x2',text.replace('m,0x1','m,0x3'),*args)
    rejects('wrong-symbol',statement,fields,'0x2',text.replace('abcdef','abcdee'),*args)
    rejects('spurious-argument',statement,fields,'0x2',text.replace('m,0x1','m,0x1,0x3u'),*args)
    return passed
