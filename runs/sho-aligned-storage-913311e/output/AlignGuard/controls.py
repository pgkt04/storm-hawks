"""Adversarial invented records only: no client file, execution, or IR interpretation."""
from copy import deepcopy
import json
from pathlib import Path
import runpy
from types import SimpleNamespace

A=SimpleNamespace(**runpy.run_path(str(Path(__file__).with_name('aligned_guard.py'))))
checks=[]


def passed(name,condition):
    if not condition:raise AssertionError(name)
    checks.append(name)


def refuses(name,fn,*args):
    try:fn(*args)
    except ValueError:checks.append(name);return
    raise AssertionError(f'accepted {name}')


def bytes_and_graphs():
    for b,n in [('6a01',1),('6a7f',127),('6880000000',128),('6800000001',16<<20)]:
        size,(m,ops,w)=A.push(bytes.fromhex(b));passed('positive literal '+b,size==n and m=='PUSH' and w==b'\x08' and ops[0][2]==[['const',n,4]] and ops[2][2][-1][2]==4)
    for b in ('6a00','6aff','6a80','68ffffffff','6800000080','6801000001','666a08','50','ff742408','6a','68000000'):
        refuses('nonliteral/invalid extent '+b,A.push,bytes.fromhex(b))
    for b in ('83c404','83ec08','83c008','83c4f8','58','83c40890'):
        refuses('bad cleanup '+b,A.clean,bytes.fromhex(b))
    for b in ('3bc1','3bc2','84c0','6685c0','85c1','8bc8','8901','89442401','89442400','894424fc','894504','88442408','6689442408','894c2408','ffe0'):
        refuses('stale/partial/not terminal '+b,A.use,bytes.fromhex(b))
    for b in ('85c0','3bc3','89442420','8945e8'):
        _,(m,ops,w)=A.use(bytes.fromhex(b));passed('complete consumer '+b,any(['register',0,4] in ins for _,_,ins in ops) and all(not(x[0]=='register' and 4<=x[1]<12) for _,_,ins in ops for x in ins) and (w==b'\x04' if m=='MOV' else w==b''))
    pc=0x180016; raw=bytes.fromhex('ff1524468a00');row=A.Site(pc,6,4,0x180000,'CALL','stop',0,A.STOP); exp=A.call(pc,raw)
    passed('return cell and provider',exp[1][0][2]==[['ram',A.SLOT,4]] and exp[1][2][2][-1]==['const',pc+6,4] and exp[2]==b'\x08')
    for b in ('ff1524468a01','ff2524468a00','e812340000','ffd0','66ff1524468a00'):
        refuses('not exact direct slot call '+b,A.call,pc,bytes.fromhex(b))
    for desc,oi,which,replacement in [('wrong slot width',0,0,['ram',A.SLOT,2]),('stale slot register',0,0,['register',4,4]),('half-width return',2,2,['const',pc+6,2]),('wrong return PC',2,2,['const',pc+5,4]),('wrong stack address',2,1,['register',20,4]),('wrong CALLIND source',3,0,['register',8,4])]:
        graph=deepcopy(exp);graph[1][oi][2][which]=replacement;refuses(desc,A.exact,row,graph,exp,'stop',A.STOP)
    for w in (b'',b'\x04',b'\x08\x08'):
        refuses('not exact space-selector sidecar '+w.hex(),A.exact,row,(*exp[:2],w),exp,'stop',A.STOP)
    refuses('call relabeled native',A.exact,row._replace(kind='native'),exp,exp,'stop',A.STOP)
    label,exp=A.use(bytes.fromhex('8944240c'));row=A.Site(pc,4,3,pc,'MOV','native',0,'')
    ops=deepcopy(exp[1]);ops[1][2][0]=['register',0,2];refuses('MOV reads AX not fresh EAX',A.exact,row,('MOV',ops,b'\x04'),exp)
    ops=deepcopy(exp[1]);ops[2][2][2][2]=1;refuses('last STORE truncates full COPY',A.exact,row,('MOV',ops,b'\x04'),exp)


def window(align='6a10',size='6a29',cleanup='83c408',consumer='85c0',gap=0,owner_change=False):
    base=0x180010;rows={};ends={};codes={};p=base
    for i,(name,code,nops,k,r) in enumerate([('PUSH',align,3,'native',''),('PUSH',size,3,'native',''),('CALL','ff1524468a00',4,'stop',A.STOP),('ADD',cleanup,9,'native',''),('TEST',consumer,9,'native','')]):
        if i==2:p+=gap;pc=p
        b=bytes.fromhex(code);s=A.Site(p,len(b),nops,0x180000+int(owner_change and i==1),name,k,0,r);rows[p]=s;ends[p+len(b)]=p;codes[p,len(b)]=b;p+=len(b)
    w,h=A.inspect_local({pc:rows[pc]},rows,ends,lambda a,n:codes[a,n]);return w,h,pc


def collars_and_ingress():
    w,h,pc=window();passed('signed immediate + FF15 + cleanup + exact first use',not h and w[pc][2]==41)
    for kw in ({'align':'6a08'},{'align':'6aff'},{'size':'6a80'},{'size':'50'},{'cleanup':'8bc8'},{'cleanup':'83c404'},{'consumer':'3bc1'},{'gap':1},{'owner_change':True},{'align':'6a29','size':'6a10'}):
        win,held,p=window(**kw);passed('reject collar '+repr(kw),not win and p in held)
    watch=A.watched(w);start=min(watch);terminal=max(watch);resume=pc+6;own=(pc,resume,2,3)
    def check(name,typed=(),raw=(),listed=(),roots=(),extra=(),bad=True):
        refs,v=A.classify_arrivals(w,watch,typed,raw,listed,roots,extra);passed(name,bool(v[pc])==bad)
    check('exact own return and PUSH-start references only',[own,(0x2080,start,2,3)],[(0x104,start)],[('listed CALL resume',pc,resume)],[(start,'function entry')],bad=False)
    check('same instruction wrong typed operand',[own,(pc,resume,0,1)])
    check('other saved return to cleanup',[(0x2340,resume,2,3)])
    check('typed direct interior edge',[(0x2380,pc+1,0,1)])
    check('LE32 in unaligned file offset into terminal',raw=[(7,terminal)])
    check('skip alignment PUSH only',listed=[('listed explicit target',0x2380,start+2)])
    check('alternate explicit branch to CALL',listed=[('listed explicit target',0x2380,pc)])
    check('cannot launder branch as own encoded return',listed=[('listed explicit target',pc,resume)])
    check('foreign CALL resume',listed=[('listed CALL resume',pc-8,pc)])
    check('handler in PUSH operand',roots=[(start+1,'SafeSEH RVA')]);check('dispatch block starts mid-collar',roots=[(pc,'generated dispatch partition')])
    check('raw unlisted E8 hypothetical resume',extra=[('E8 resume bytes',pc-5,pc)])
    check('emitted branch alternate',extra=[('emitted branch alternate',pc-2,pc)])
    q=SimpleNamespace(lo=0x180000,raw_text=b'\xeb\x02\x90\x90\x90');hits,noise=A.raw_edges(q,b'\x00'*5,{0x180004:pc});passed('unlisted relative source not discharged',hits==[('relative byte target',q.lo,q.lo+4)] and not noise)
    hits,noise=A.raw_edges(q,b'\x80\x80\x00\x00\x00',{0x180004:pc});passed('operand-lookalike not an alternative decode',noise==[('relative byte target',q.lo,q.lo+4)] and not hits)
    q=SimpleNamespace(b=b'\xff'+pc.to_bytes(4,'little')+b'\x00');passed('all-offset LE32 survey',list(A.aliases(q,{pc:pc}))==[(1,pc)])
    owner_header=b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n';owner=f'00180000\tOwner\t0\tX\t32\t00180000-{terminal:08x}\n'.encode();block=f'{{{start:#x},{terminal+1:#x},0x180000,&fn_00180000}},\n'.encode()
    entries,issues=A.layout(owner_header+owner,block,w,watch);passed('one owner and partition throughout',not issues[pc] and (start,'generated dispatch partition') in entries)
    for name,src,b in [('overlapping ownership',owner*2,block),('lost final ownership',owner.replace(f'{terminal:08x}'.encode(),f'{terminal-1:08x}'.encode()),block),('thunk caller',owner.replace(b'\t0\tX',b'\t1\tX'),block),('foreign emitted owner',owner,block.replace(b',0x180000,&',b',0x170000,&'))]:
        _,issues=A.layout(owner_header+src,b,w,watch);passed(name,bool(issues[pc]))
    return pc


def exits_and_clobbers():
    c,g,t=A.cn,A.rr,A.un
    cp=lambda d,s:['COPY',d,[s]]
    cases=[('CL overwrite leaves CH old', [cp(g(4,1),c(0,1)),cp(g(12,1),g(5,1))],A.BIT[5]),
           ('full ECX definition before use',[cp(g(4),g(0)),cp(g(12),g(4))],0),
           ('same-instruction old input before def',[cp(g(4),g(4))],sum(A.BIT[i] for i in range(4,8))),
           ('EF aggregate may read all six external arithmetic flags',[cp(t(4),g(0x280))],sum(A.BIT[i] for i in A.FLAG_OFF)),
           ('status aggregate may read all four FP conditions',[cp(t(6,2),g(0x10a2,2))],sum(A.BIT[i] for i in A.FPCOND_OFF)),
           ('XMM upper lane remains stale after fresh lower lane',[cp(g(0x1200),c(0)),cp(t(8),g(0x1204))],sum(A.BIT[i] for i in range(0x1204,0x1208))),
           ('instruction-local conditional definition not a kill',[['CBRANCH',None,[c(2),c(1,1)]],cp(g(8),c(0)),cp(t(8),g(8))],sum(A.BIT[i] for i in range(8,12)))]
    for name,ops,expected in cases:
        _,reads=A.volatile_roles(ops);bits=0
        for *_,b in reads:bits|=b
        passed(name,bits==expected)
    for name,ops,uses in [('exact tmp/CX copy into stopped target',[cp(t(8),g(0)),cp(g(4),t(8)),['CALLIND',None,[g(4)]]],[2]),('partial temp overwrite kills original full copy',[cp(t(8),g(0)),cp(t(9,1),c(0,1)),['BRANCHIND',None,[t(8)]]],[]),('fresh nonvolatile kills old alias',[cp(g(4),g(0)),cp(g(4),g(20)),['CALLIND',None,[g(4)]]],[])]:
        passed(name,A.result_roles(ops,1)[1]==uses)
    w,_,p=window();o=w[p][0][2].owner;z=p+6;caller=0x188000;q=caller+8;resume=q+5
    r=A.Site(z,1,3,o,'RET','ret',0,'');consumer=A.Site(resume,2,1,caller,'MOV','native',0,'');needed={z:r,resume:consumer};lo=A.Site(q,5,3,caller,'CALL','call',o,'');needed[q]=lo
    retir=[A.op('LOAD',g(644),A.RAM,A.SP),A.op('INT_ADD',A.SP,A.SP,c(4)),A.op('RETURN',None,g(644))]
    callir=[A.DOWN,A.op('STORE',None,A.RAM,A.SP,c(resume)),A.op('CALL',None,['ram',o,4])];typed={z:('RET',retir,b'\x08'),q:('CALL',callir,b'\x08'),resume:('MOV',[cp(g(12),g(4))],b'')};calls={o:[(q,caller,resume)]};blobs={(q,5):b'\xe8'+(o-resume).to_bytes(4,'little',signed=True),(z,1):b'\xc3'};pe=SimpleNamespace(code=lambda v,n:blobs[v,n])
    A.suffix_transfers(needed,calls,typed,pe);ev,denied=A.suffixes(w,needed,calls,typed);hit=ev[hex(p)]['unsafe_input'][0];passed('matched return reports actual caller and stale operand',denied=={p} and hit['after_matched_return'] and hit['matched_call']==hex(q) and hit['pc']==hex(resume) and hit['syntax'][0][2:4]==(4,4))
    t2={**typed,z:('RET',retir,b'\x04')};refuses('width-mismatched RET cannot supply caller frame',A.suffix_transfers,needed,calls,t2,pe)
    t2={**typed,q:('CALL',[A.DOWN,A.op('STORE',None,A.RAM,A.SP,c(resume+1)),callir[-1]],b'\x08')};refuses('unmatched saved E8 return',A.suffix_transfers,needed,calls,t2,pe)
    ev,denied=A.suffixes(w,needed,{o:[]},typed);passed('unrelated owner not a return root',not denied and ev[hex(p)]['cut_reasons']=={'return cut':1})
    side=A.Site(z,1,1,o,'JZ','branch',z+3,'');other=A.Site(z+1,1,1,o,'MOV','native',0,'');target=A.Site(z+3,1,1,o,'CALL','stop',0,'not-near-direct-call');ts={z:('JZ',[],b''),z+1:('MOV',[cp(g(8),g(0))],b''),z+3:('CALL',[['CALLIND',None,[g(0)]]],b'')};ev,denied=A.suffixes(w,{z:side,z+1:other,z+3:target},{o:[]},ts);passed('result-as-indirect-control stops without taking computed edge',denied=={p} and ev[hex(p)]['unsafe_input'][0]['exact_result_as_control']==[0])


def approval_and_post(pc):
    x=hex(pc);z=hex(pc+6);row=(x,'0x180000',z,'0x8a4624','aligned_allocate',hex(pc-2),'0x29','0x10',z);pool={pc:row};data=A.table(pool)
    def sel(data,pin=None):return A.selection(data,pin or A.digest(data),pool,{})
    passed('strict separate subset',sel(data)==pool and sel(A.HEADER)=={})
    refuses('detached approval digest',sel,data,'0'*64)
    for name,b in [('CRLF',data.replace(b'\n',b'\r\n')),('missing LF',data[:-1]),('spurious column',data[:-1]+b'\t\n'),('duplicate same PC',data+data[len(A.HEADER):]),('zero padded',data.replace(b'0x29',b'0x029')),('changed extent',data.replace(b'0x29',b'0x28')),('wrong owner',data.replace(b'0x180000',b'0x170000')),('wrong alignment',data.replace(b'0x10\t',b'0x8\t')),('wrong producer',data.replace(row[5].encode(),hex(pc-5).encode())),('relabeled plain at aligned site',data.replace(b'0x8a4624\taligned_allocate',b'0x8a45bc\tc_allocate').replace(b'\t0x10\t',b'\t\t')),('unknown family',data.replace(b'aligned_allocate',b'release_aligned'))]:
        refuses(name,sel,b)
    raw=A.SITES+f'{x}\t6\t4\t0x180000\tCALL\tstop\t\t{A.STOP}\n'.encode()+f'{z}\t3\t9\t0x180000\tADD\tnative\t\t\n'.encode();actual=raw.replace(('stop\t\t'+A.STOP).encode(),b'service\t\t');sv=A.SERVICES;services=sv+f'{x}\taligned_allocate\t{A.IMPORT}\n'.encode();cat={'inputs':{'compiler':{'runs/sho-aligned-storage-913311e/approved.tsv':A.digest(data)}}}
    passed('aligned-only exact sites/services delta',A.check_post(raw,sv,pool,cat,actual,services)['sites_sha']==A.digest(actual))
    plain_row=row[:3]+('0x8a45bc','c_allocate',row[5],row[6],'',row[8]);plain_data=A.table({pc:plain_row});plain={pc:(0x180000,bytes.fromhex('9090906a29ff15bc458a0083c404'))}
    passed('positive mixed-ledger plain identity (not semantics)',A.selection(plain_data,A.digest(plain_data),{},plain)=={pc:plain_row})
    wrong=plain_data.replace(b'0x29',b'0x28');refuses('wrong plain requested extent',A.selection,wrong,A.digest(wrong),{},plain)
    passed('empty approval and identical pinned catalog is a no-additions control',A.check_post(raw,sv,{},dict(inputs=dict(compiler={})),raw,sv,unchanged_catalog=True)['sites_sha']==A.digest(raw))
    for name,c,sites,svout in [('unsigned post catalog',{'inputs':{'compiler':{}}},actual,services),('uncleared stop',cat,raw,services),('neighbor semantic drift',cat,actual.replace(b'ADD\tnative',b'ADD\tdata'),services),('silent missing binding',cat,actual,sv),('wrong provider',cat,actual,services.replace(b'_aligned_malloc',b'malloc')),('duplicate binding',cat,actual,services+services[len(sv):])]:
        refuses(name,A.check_post,raw,sv,pool,c,sites,svout)


if __name__=='__main__':
    bytes_and_graphs();exits_and_clobbers();approval_and_post(collars_and_ingress());print(json.dumps({'count':len(checks),'checks':checks},sort_keys=True))
