"""Invented label graphs and statement strings only: no instruction data or evaluator."""
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from verify import canonical, check_statement, report, require, stats, verify_path, classify


def cell(pc,k,owner,form=None,target=None,size=1,targets=None):
    mn=form or {'branch':'JMP','call':'CALL','ret':'RET','native':'MOV','stop':'HOLD','switch':'JMP','service':'CALL','initializer':'CALL'}[k]
    row=dict(va=hex(pc),kind=k,owner=hex(owner),mnemonic=mn,size=str(size),ops='1',target=hex(target) if target is not None else '',reason='invented barrier' if k=='stop' else '')
    if targets is not None: row['targets']=tuple(targets)
    return row


def graph(*rows):return {int(r['va'],16):r for r in rows}


def oracle(g,root,policy=None,limit=2000,depth=32):
    p={} if policy is None else policy
    data=report(g.get,p,root,stats(),limit,depth)
    for r in data['first_stops']: verify_path(g.get,p,root,r)
    return data


accepted=[]; negative=[]
def yes(tag,ok):
    require(ok,'wrong control outcome: '+tag);accepted.append(tag)


def no(tag,fn):
    try: fn()
    except ValueError as e: negative.append({'fixture':tag,'reason':str(e)});return
    raise ValueError('accepted adverse control: '+tag)


def main():
    r=0x1000; c=0x2000; d=0x3000
    nested=graph(cell(r,'branch',r,'JE',0x1010),cell(r+1,'call',r,target=c,size=5),cell(0x1010,'call',r,target=c,size=5),
        cell(0x1006,'stop',r),cell(0x1015,'stop',r),cell(c,'branch',c,'JE',c+8),cell(c+1,'call',c,target=d,size=5),cell(c+6,'ret',c),cell(c+8,'stop',c),cell(d,'ret',d))
    a=oracle(nested,r); cuts={int(t['va'],16):t for t in a['first_stops']}
    yes('nested and duplicate-stack return paths',cuts[0x1006]['path']==list(map(hex,(r,r+1,c,c+1,d,c+6,r+6))) and cuts[0x1015]['path']==list(map(hex,(r,0x1010,c,c+1,d,c+6,0x1015))))
    yes('first cut per key preserves first frame not later caller',cuts[c+8]['pending_resumes']==[hex(r+6)] and len(cuts)==3)
    yes('all ranks and roots retain original kind',[(s['rank'],s['va']) for s in a['first_stops']]==[(1,'0x2008'),(2,'0x1006'),(3,'0x1015')])
    def falsify(tag,original,**new): no(tag,lambda:verify_path(nested.get,{},r,dict(original,**new)))
    falsify('unmatched sibling resume',cuts[0x1015],path=cuts[0x1006]['path'][:-1]+['0x1015'])
    falsify('return pops two frames',cuts[0x1006],path=list(map(hex,(r,r+1,c,c+1,d,r+6))),steps=5)
    falsify('pending resume substitution',cuts[c+8],pending_resumes=['0x1015'])
    falsify('missing root label',cuts[c+8],path=cuts[c+8]['path'][1:],steps=2)
    falsify('instruction interior is not a label',cuts[c+8],path=['0x1000','0x1002','0x2000','0x2008'])
    falsify('unrelated cut cause',cuts[c+8],cause='missing-parent')
    falsify('changed original source reason',cuts[c+8],reason='different')
    falsify('fabricated checkpoint',cuts[c+8],checkpoint='not-here')
    falsify('continues through a cut',cuts[c+8],path=cuts[c+8]['path']+['0x2000','0x2008'],steps=5)
    falsify('noncanonical path label',cuts[c+8],path=['0x1000','0x01001','0x2000','0x2008'])
    # Distinct local and global properties: a second equal-length arm exists,
    # but cannot replace the first-discovered BFS predecessor in a publication.
    v=0x4000
    diamond=graph(cell(v,'branch',v,'JE',v+16),cell(v+1,'branch',v,target=v+32),cell(v+16,'branch',v,target=v+32),cell(v+32,'stop',v))
    a=oracle(diamond,v); t=a['first_stops'][0]; alternate=dict(t,path=list(map(hex,(v,v+16,v+32))))
    yes('equal length alternatives are locally continuous',verify_path(diamond.get,{},v,alternate)=={'branch':2})
    yes('fallthrough has first-discovery precedence',t['path']==list(map(hex,(v,v+1,v+32))))
    no('later equal-length predecessor rejected from publication',lambda:require(canonical(a)==canonical(dict(a,first_stops=[alternate])),'different ordered predecessor'))
    # The switch PC and its preceding JA default are different evidence rows.
    v=0x5000
    table=graph(cell(v,'branch',v,'JA',v+48),cell(v+1,'switch',v,targets=(v+32,v+16,v+32)),cell(v+2,'stop',v),cell(v+16,'stop',v),cell(v+32,'stop',v),cell(v+48,'stop',v))
    a=oracle(table,v); t={int(s['va'],16):s for s in a['first_stops']}
    yes('ordered duplicate switch labels and independent default',a['states']==5 and t.keys()=={v+16,v+32,v+48} and t[v+48]['path']==[hex(v),hex(v+48)])
    no('switch has no implicit default edge',lambda:verify_path(table.get,{},v,dict(t[v+48],path=list(map(hex,(v,v+1,v+48))),steps=2)))
    no('switch has no sequential edge',lambda:verify_path(table.get,{},v,dict(t[v+16],va=hex(v+2),path=list(map(hex,(v,v+1,v+2))))))
    bounded=oracle(table,v,limit=4);yes('switch ordinal chooses first available state slot',bounded['cut_edges']=={'states':1} and {s['va'] for s in bounded['first_stops']}=={hex(v+48),hex(v+32)})
    a=oracle(table,v,limit=3);yes('non-admitted duplicate targets each count as limit edges',a['cut_edges']=={'states':3})
    v=0x6000; rec=graph(cell(v,'call',v,target=v,size=5)); a=oracle(rec,v,limit=3,depth=2)
    yes('stack/depth limit precedes state limit; not a game cut',a['states']==3 and a['cut_edges']=={'depth':1} and a['truncated'] and not a['first_stops'])
    a=oracle(graph(cell(v,'branch',v,'JE',v),cell(v+1,'ret',v)),v)
    yes('self-loop dedup and root return has no fabricated edge',a['states']==2 and not a['first_stops'] and not a['truncated'])
    a=oracle(graph(cell(v,'branch',v,'JE',v+20),cell(v+20,'stop',v+20)),v)
    yes('invalid arcs cut at source and retain separate causes',[(t['cause'],t['destination'],t['path']) for t in a['first_stops']]==[('cross-owner-branch',hex(v+20),[hex(v)]),('unlisted-fallthrough',hex(v+1),[hex(v)])])
    a=oracle(graph(cell(v,'call',v,target=v+20),cell(v+20,'ret',v+10)),v)
    yes('direct call to interior stopped at original source',a['first_stops'][0]['cause']=='not-function-entry' and a['first_stops'][0]['destination']==hex(v+20))
    a=oracle(graph(cell(v,'branch',v,target=v+20),cell(v+20,'stop',v+20)),v)
    yes('tail JMP to original entry retains empty caller labels',a['first_stops'][0]['path']==list(map(hex,(v,v+20))) and not a['first_stops'][0]['pending_resumes'])
    p={v:{'if_presented':'gated','id':'frozen'}}; a=oracle(graph(cell(v,'stop',v)),v,p)
    yes('policy outranks emitted stop at same PC',a['first_stops'][0]['cause']=='policy-gated' and a['first_stops'][0]['checkpoint']=='frozen')
    a=oracle(graph(cell(v,'native',v,'RDTSC')),v)
    yes('timestamp source reason and no fallthrough',a['states']==1 and a['first_stops'][0]['reason']=='guest timestamp counter absent')
    a=oracle(graph(cell(v,'call',v)),v);yes('null call destination is not guessed',a['first_stops'][0]['cause']=='indirect-call')
    no('zero state budget is not a truncated root',lambda:oracle(rec,v,limit=0))
    no('zero depth budget is not a truncated root',lambda:oracle(rec,v,depth=0))
    root=0x403f70; call=0x404085; callee=0x403700; service=0x403739
    g=graph(cell(root,'branch',root,target=call),cell(call,'call',root,target=callee,size=5),cell(callee,'branch',callee,target=service),cell(service,'service',callee),cell(service+1,'stop',callee))
    a=oracle(g,root);yes('exact structural parent permits only labelled fallthrough',a['first_stops'][0]['va']==hex(service+1) and a['first_stops'][0]['pending_resumes']==[hex(call+5)])
    yes('caller identity not inferred from resume alone',classify(g.get,{},service,(call+6,))[1]==('wrong-parent',None))
    yes('no parent at independent root',classify(g.get,{},service,())[1]==('missing-parent',None))
    x=0x7000; y=0x7100; ctor=0x68b550; site=0x68b5d2
    g=graph(cell(x+5,'call',x,target=y,size=5),cell(y+70,'call',y,target=ctor,size=5),cell(site,'service',ctor))
    yes('paired constructor requires both exact labelled callers',not classify(g.get,{},site,(x+10,y+75))[1] and classify(g.get,{},site,(x+11,y+75))[1]==('wrong-parent',None) and classify(g.get,{},site,(y+75,))[1]==('missing-parent',None))
    g=graph(cell(0x694d78,'initializer',0x694ce9,target=0x695734,size=5),cell(0x694fa9,'ret',0x694ec8))
    yes('initializer callback label and matched alternative',classify(g.get,{},0x694d78,())[3]==[('call',0x694ec8,(0x694d7d,))] and classify(g.get,{},0x694fa9,(0x694d7d,))[3]==[('call',0x6958aa,(0x694d7d,)),('resume',0x694d7d,())])
    n=cell(0x100,'native',0x100,'ADD');sym='op_ADD_0123456789abcdef';defs={sym:('void',2)}
    valid=sym+'(m,0x100,0x1u,0x2ull);'
    yes('literal operation identity and operand spellings',check_statement(n,valid,defs,{},{},None)==(sym,',0x1u,0x2ull'))
    for tag,bad in [('different case PC',valid.replace('0x100','0x101')),('missing operand',valid.replace(',0x2ull','')),('unknown signature',valid.replace('abcdef','aaaaaa')),('extra executable text',valid+' fallthrough;')]:
        no(tag,lambda bad=bad:check_statement(n,bad,defs,{},{},None))
    j=cell(0x100,'branch',0x100,'JMP',0x200); sym='op_JMP_1123456789abcdef'; defs={sym:('bool',0)}; text=f'return branch(0x200,0x200,0x101,{sym}(m,0x100));'
    yes('cross-owner JMP first operand is destination owner',check_statement(j,text,defs,{},{},'0x200')==(sym,''))
    no('source owner incorrectly substituted in tail transfer',lambda:check_statement(j,text.replace('branch(0x200','branch(0x100'),defs,{},{},'0x200'))
    t=cell(0x200,'switch',0x200,targets=(0x301,0x310,0x301)); tabs={0x200:dict(reg='0x0',targets='0x301,0x310,0x301')}
    no('duplicate switch ordinal erased',lambda:check_statement(t,'return table_branch<0x301,0x310>(m,0x200,0x200,0x0);',{},{},tabs,None))
    print(json.dumps(dict(positive=len(accepted),rejected=len(negative),positive_fixtures=accepted,negative_fixtures=negative),sort_keys=True,indent=2))


if __name__=='__main__':main()
