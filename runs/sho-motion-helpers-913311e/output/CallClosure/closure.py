"""Static structural audit. No candidate code is loaded or executed."""
import argparse
import hashlib
import json
import re
from collections import Counter
from pathlib import Path

S = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
C = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
I = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
F = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
H = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
M = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
P = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
R = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
T = 'add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'
U = '3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681'
D = '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
SPRINT = 'import:MSVCR80.dll!sprintf'
MOVE = 'import-value:MSVCR80.dll!memmove_s'
DIRECT = 'call-unowned-resume'
THUNK = 'call-thunk'
NEXT = 'call-unresolved-entry'
INDIRECT = 'not-near-direct-call'
REG = {'ffd0':0, 'ffd1':4, 'ffd2':8, 'ffd5':20}
RET = {'c3':0, 'c20400':4, 'c20800':8, 'c20c00':12, 'c21000':16}
CONTROL = {'CBRANCH','BRANCH','BRANCHIND','RETURN','CALL','CALLIND','CALLOTHER'}


def need(value, message):
    if not value:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, digest):
    data = path.read_bytes()
    need(sha(data) == digest, 'changed evidence: ' + str(path))
    return data


def table(header, rows):
    return (header + '\n' + ''.join('\t'.join(map(str, r)) + '\n' for r in rows)).encode('ascii')


def rows(data):
    return (line.split('\t') for line in data.decode('ascii').splitlines()[1:])


def unpack(data):
    bounds, by_byte = {}, {}
    for entry, extents in rows(data):
        e = int(entry,16)
        for extent in extents.split(';'):
            a,b = (int(x,16) for x in extent.split('-'))
            need(a <= b and not any(x in by_byte for x in range(a,b+1)), 'overlapping packet')
            bounds[e] = b+1
            by_byte.update(dict.fromkeys(range(a,b+1),e))
    return bounds, by_byte


def direct(target, issued, children):
    if target in issued:
        return THUNK if issued[target] else DIRECT
    need(target in children, 'uncovered direct target')
    return NEXT


def local(entry, addr, starts):
    need(starts.get(addr) == entry, 'foreign packet or partial instruction')


def call_role(pc, size, ops, selector, raw, issued, children):
    # Compare only tokens, selectors, and packet coordinates; do not reconstruct any displacement.
    tag, output, inputs = ops[-1]
    need(output is None and len(inputs)==1 and inputs[0][2]==4, 'call operand')
    need(ops[-2] == ['STORE',None,[['space','ram',0],['register',16,4],['const',pc+size,4]]], 'resume literal')
    if tag == 'CALL':
        addr = inputs[0][1]
        need(inputs[0][0]=='ram' and len(ops)==3 and selector=='08' and raw.startswith('e8') and size==5, 'direct form')
        return 'E8', addr, direct(addr, issued, children)
    need(tag=='CALLIND' and inputs==[['unique',388864,4]], 'indirect operand')
    if raw=='ff54241c':
        need(selector=='0408' and len(ops)==6 and ops[:3]==[
            ['INT_ADD',['unique',30208,4],[['const',28,4],['register',16,4]]],
            ['LOAD',['unique',94720,4],[['space','ram',0],['unique',30208,4]]],
            ['COPY',inputs[0],[['unique',94720,4]]]], 'indexed FF')
        return 'FF-indexed', None, INDIRECT
    need(selector=='08' and len(ops)==4, 'FF selectors')
    if raw=='ff1550468a00':
        need(ops[0]==['COPY',inputs[0],[['ram',9061968,4]]], 'FF slot')
        return 'FF-slot', None, SPRINT
    need(raw in REG and ops[0]==['COPY',inputs[0],[['register',REG[raw],4]]], 'FF register')
    return 'FF-register', None, INDIRECT


def classify(entry, row, selector, raw, starts, issued, children):
    pc, size, mn, ops = row
    nxt = pc + size
    tokens = [(i,t) for i,t in enumerate(ops) if t[0] in CONTROL]
    target, other, why, role = None, None, '', ''
    if mn=='CALL':
        need(len(tokens)==1 and tokens[0][0]==len(ops)-1, 'extra call control')
        role, target, why = call_role(pc, size, ops, selector, raw, issued, children)
        local(entry,nxt,starts)  # coordinate only, never an enabled resume
        kind='stop'
    elif mn=='RET':
        need(tokens==[(len(ops)-1,['RETURN',None,[['register',644,4]]])] and selector=='08' and raw in RET, 'return control')
        if raw!='c3':
            need(ops[-2][2][-1]==['const',RET[raw],4], 'return literal mismatch')
        kind, role = 'ret','RETURN'
    elif mn=='MOVSD.REP':
        need(raw=='f3a5' and selector=='0404' and tokens==[
            (1,['CBRANCH',None,[['ram',nxt,4],['unique',103168,1]]]),
            (16,['BRANCH',None,[['ram',pc,4]]])], 'repeat control')
        kind, role, target, other = 'branch','REP',pc,nxt
    elif mn.startswith('J'):
        need(len(tokens)==1 and tokens[0][0]==len(ops)-1 and selector=='', 'jump control')
        tag, out, args = ops[-1]
        target=args[0][1]
        need(out is None and args[0]==['ram',target,4], 'jump address')
        if mn=='JMP':
            need(tag=='BRANCH' and len(args)==1, 'unconditional label')
        else:
            need(tag=='CBRANCH' and len(args)==2 and args[1][2]==1, 'conditional guard')
            other=nxt
        kind, role='branch',tag
    else:
        need(not tokens, 'hidden transfer')
        if ops==[['COPY',['register',20,4],[['ram',9061980,4]]]]:
            need(mn=='MOV' and raw=='8b2d5c468a00' and selector=='', 'slot-value form')
            kind, role, why='stop','slot-value',MOVE
        else:
            kind='native'
            local(entry,nxt,starts)
    if kind=='branch':
        local(entry,target,starts)
        if other is not None:
            local(entry,other,starts)
    return (hex(pc),size,len(ops),'',mn,kind,'' if target is None else hex(target),why),role,other


def expected_stop(pc,mn,why,ops):
    return f'return stop({pc},"{mn}","{why}"); // ' + json.dumps(ops,separators=(',',':'))


def validate_stmt(site,ops,raw,line):
    pc,size,n,owner,mn,kind,target,why = site
    need(not owner, 'owner granted')
    if kind=='stop':
        need(line==expected_stop(pc,mn,why,ops), 'altered stop')
    elif kind=='ret':
        need(line==f'return ret(m,{pc},{size},{RET[raw]});', 'return changed')
    elif kind=='branch':
        prefix=f'return branch(0x0,{target},{int(pc,16)+size:#x},'
        kernel='move_string<4>' if mn=='MOVSD.REP' else 'op_'+mn+'_[a-f0-9]{16}'
        need(re.fullmatch(re.escape(prefix)+kernel+re.escape(f'(m,{pc}));'),line), 'branch changed')
    else:
        need(kind=='native' and re.fullmatch('op_'+mn+r'_[0-9a-f]{16}\(m,'+pc+r'(?:,0x[0-9a-f]+u(?:ll)?)*\);', line), 'non-native or extra statement')


def old_evidence(base, evidence, detached, old_entries):
    meta=json.loads(pinned(base.parent/'INDEX.json',I))
    catalog=json.loads(pinned(base/'generated.json',C))
    files=catalog['files']
    need(meta['integrity']['generated/generated.json']==C and meta['integrity']['generated/sites.tsv']==files['sites.tsv']==S and
         not meta['live_clearance'] and not meta['observed_gameplay'] and catalog['inputs']['functions']==F, 'baseline authority')
    issued={int(item[0],16):item[2]=='1' for item in rows(pinned(base.parent/'export/functions.tsv',F))}
    need(issued.keys().isdisjoint(detached), 'issued source entry')
    gaps=iter(rows(pinned(base/'gaps.tsv',files['gaps.tsv'])))
    lo=hi=0
    for pc in sorted(detached):
        while hi<=pc:
            gap=next(gaps)
            lo,hi=int(gap[0],16),int(gap[1],16)
        need(lo<=pc<hi,'issued byte')
    for item in rows(pinned(base/'services.tsv',files['services.tsv'])):
        need(int(item[0],16) not in detached, 'detached site in service table')
    # Each exemplar is from a catalog-pinned W42 band, not the W44 output.
    for path,pc,mn,why,slot in [('bands/00400000.cpp','0x40a569','CALL',SPRINT,9061968),
                                ('bands/00620000.cpp','0x625595','MOV',MOVE,9061980)]:
        donor=pinned(base/path,files[path]).decode('ascii').split('case '+pc+':\n')[1].splitlines()[1]
        need(donor.startswith(f'return stop({pc},"{mn}","{why}"); // ') and json.loads(donor.split(' // ')[1])[0][2]==[['ram',slot,4]],'slot donor')
    incoming=[]
    protected={hex(x).encode() for x in detached}
    direct_entries={hex(x).encode() for x in old_entries}
    digest=hashlib.sha256()
    with (base/'sites.tsv').open('rb') as source:
        for i,line in enumerate(source):
            digest.update(line)
            if i==0: continue
            pc,_,_,owner,mn,kind,target,why=line[:-1].split(b'\t')
            if pc in direct_entries:
                need(owner==pc, 'old target owner disagreement')
                evidence[int(pc,16)]=(kind.decode(),why.decode())
            if target in protected:
                incoming.append(tuple(a.decode() for a in (owner,pc,mn,kind,target,why)))
    need(digest.hexdigest()==S, 'baseline sites pin')
    need(incoming==[('0x65c100','0x65c100','JMP','stop','0x65b8c0','out-of-body-branch')], 'incoming cut changed')
    return issued, incoming, i


def controls():
    # Independent invented coordinates, no game sample mutated or executed.
    fake=('0x3',2,1,'','JZ','branch','0x9','')
    stop=('0x1',5,0,'','CALL','stop','0x9','barrier')
    closed=expected_stop('0x1','CALL','barrier',[])
    branch='return branch(0x0,0x9,0x5,op_JZ_0000000000000000(m,0x3));'
    validate_stmt(fake,[],'',branch)
    validate_stmt(stop,[],'',closed)
    tests={
      'interior endpoint':lambda:local(3,4,{3:3,5:3}),
      'foreign entry':lambda:local(3,5,{3:3,5:5}),
      'uncovered target':lambda:direct(6,{7:False},{8}),
      'branch owner':lambda:validate_stmt(fake,[],'',branch.replace('0x0','0x2')),
      'branch target':lambda:validate_stmt(fake,[],'',branch.replace('0x9','0x7')),
      'branch resume':lambda:validate_stmt(fake,[],'',branch.replace('0x5','0x6')),
      'branch condition':lambda:validate_stmt(fake,[],'',branch.replace('JZ','JNZ')),
      'live call':lambda:validate_stmt(stop,[],'','return call(m,0x1);'),
      'live service':lambda:validate_stmt(stop,[],'','local_call(m,0x1);'),
      'lost comment':lambda:validate_stmt(stop,[],'',closed.split(' //')[0]),
      'reason drift':lambda:validate_stmt(stop,[],'',closed.replace('barrier','unresolved')),
      'altered evidence':lambda:validate_stmt(stop,[['LABEL',None,[]]],'',closed),
      'owner insertion':lambda:validate_stmt(stop[:3]+('0x1',)+stop[4:],[],'',closed),
      'extra transfer':lambda:validate_stmt(fake,[],'',branch+' return call();')}
    for name,f in tests.items():
        try: f()
        except ValueError: continue
        raise ValueError('negative accepted: '+name)
    return list(tests)


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,default=Path('.'))
    ap.add_argument('--baseline',type=Path,default=Path('runs/sho-gap-methods-913311e/generated'))
    ap.add_argument('--roster',type=Path,default=Path('runs/sho-motion-helpers-913311e/inspection.tsv'))
    for key,pin in [('baseline-sha',S),('baseline-index-sha',I),('baseline-catalog-sha',C),('roster-sha',R)]:
        ap.add_argument('--'+key,default=pin,choices=[pin])
    ap.add_argument('--post',type=Path)
    ap.add_argument('--emit',action='store_true')
    a=ap.parse_args()
    base=a.root/a.baseline
    held=a.root/'runs/sho-detached-methods-913311e'
    roster=a.root/a.roster
    w=roster.parent
    parent,pbytes=unpack(pinned(held/'inspection.tsv',H))
    helpers,hbytes=unpack(pinned(roster,R))
    need(not (pbytes.keys() & hbytes.keys()),'source overlap')
    records={}
    for tape,pin in [('trial',T),('second',U)]:
        for n,line in enumerate(pinned(w/tape/'packets.jsonl',pin).splitlines(),1):
            e,row,sel,raw=json.loads(line)
            pc,size=row[:2]
            need(pc not in records and len(raw)==size*2 and all(hbytes.get(x)==e for x in range(pc,pc+size)),'packet membership')
            records[pc]=(e,row,sel,raw,tape,n)
    starts={pc:record[0] for pc,record in records.items()}
    need(len(records)==1440 and len(helpers)==27 and helpers.keys()<=starts.keys() and sum(rec[1][1] for rec in records.values())==len(hbytes)==4186,'packet mass')
    old_targets={row[3][-1][2][0][1] for e,row,*_ in records.values() if row[3][-1][0]=='CALL'}-helpers.keys()
    old_sites={}
    issued,incoming,total=old_evidence(base,old_sites,pbytes|hbytes,old_targets)
    need(old_sites.keys()==old_targets,'old target missing')
    for target,(kind,reason) in old_sites.items():
        need((kind,reason)==(('stop','indirect-or-local-branch') if issued[target] else ('native','')), 'wrong old entry class')
    graph=[]
    origins=[]
    for owner,pc,mn,kind,t,why in incoming:
        need(int(t,16) in parent,'old cut is not a held entry')
        graph.append((42,owner,pc,mn,t,'W43-held',why))
    ph=json.loads(pinned(held/'sources/manifest.json',M))
    need(ph['roster']==H and ph['trial']==P and ph['predecessor_index']==I and ph['runtime_authority'] is False and ph['linked'] is False,'parent scope')
    old={name:pinned(held/'sources'/name,pin) for name,pin in ph['files'].items()}
    old_cpp=old['review.cpp'].decode('ascii').splitlines()
    old_tape={row[0]:(e,row,raw) for e,row,s,raw in map(json.loads,pinned(base.parent/'trial/packets.jsonl',P).splitlines()) if e in parent}
    for site,loc in zip(rows(old['sites.tsv']),rows(old['locations.tsv']),strict=True):
        pc,_,_,owner,mn,k,t,why=site
        e,row,raw=old_tape[int(pc,16)]
        need(loc[0]==hex(e) and loc[2]==pc and not owner and k in ('native','branch','ret','stop') and (mn!='CALL' or k=='stop'),'W43 role')
        if k!='stop':continue
        need(old_cpp[int(loc[3])+1]==expected_stop(pc,mn,why,row[3]),'W43 stop record')
        role='indirect'
        if t:
            addr=int(t,16)
            need(row[3][-1][2][0]==['ram',addr,4], 'W43 contact operand')
            if mn=='CALL':
                need(raw.startswith('e8') and direct(addr,issued,helpers)==why,'W43 direct role')
            else:
                need(mn=='JMP' and addr in issued and why=='out-of-body-branch','W43 jump role')
            if addr in helpers:
                origins.append((43,hex(e),pc,t))
                role='W44-source'
            else:
                role='W42-thunk' if issued[addr] else 'W42-entry'
        graph.append((43,hex(e),pc,mn,t,role,why))
    ledger=[]
    control=[]
    for pc,(e,row,sel,raw,tape,n) in sorted(records.items()):
        site,role,other=classify(e,row,sel,raw,starts,issued,helpers)
        ledger.append(site)
        addr,size,ops,owner,mn,k,t,why=site
        if role:
            labels=[op for op in row[3] if op[0] in CONTROL]
            control.append((hex(e),addr,tape,n,raw,sel,mn,role,t,'' if other is None else hex(other),why,json.dumps(labels,separators=(',',':'))))
        if k=='stop':
            bucket={DIRECT:'W42-entry',THUNK:'W42-thunk',NEXT:'W44-source'}.get(why,role)
            graph.append((44,hex(e),addr,mn,t,bucket,why))
            if why==NEXT:origins.append((44,hex(e),addr,t))
    origins.sort(key=lambda r:(r[0],int(r[2],16)))
    need(len(origins)==46 and len(set(r[3] for r in origins))==27 and origins[-1]==(44,'0x52d150','0x52d1e2','0x52c930'),'unlisted cut set')
    need((44,'0x52c930','0x52c974','CALL','0x52bf80','W42-entry',DIRECT) in graph,'last contact')
    kinds=Counter(r[5] for r in ledger)
    cuts=Counter(r[7] for r in ledger if r[7])
    need(kinds=={'native':1140,'stop':123,'branch':127,'ret':50} and cuts=={DIRECT:83,THUNK:6,NEXT:1,INDIRECT:31,SPRINT:1,MOVE:1},'control partition')
    files={'sites.tsv':table(SITES,ledger),
           'contacts.tsv':table('layer\tentry\tpc\tmnemonic\ttarget\tclass\tstop',graph),
           'roles.tsv':table('entry\tpc\ttape\trow\traw\tselector\tmnemonic\trole\ttarget\tother_label\tstop\ttyped_control',control),
           'origins.tsv':table('layer\tentry\tpc\ttarget',origins)}
    summary={'baseline_sites':total,'contacts':{l:Counter(r[5] for r in graph if r[0]==l) for l in (42,43,44)},
             'distinct_direct':{l:{bucket:len({r[4] for r in graph if r[0]==l and r[3]=='CALL' and r[5]==bucket}) for bucket in ('W42-entry','W42-thunk','W44-source')} for l in (43,44)},
             'roles':Counter(r[7] for r in control),'kinds':kinds,'stops':cuts,'helpers':len(helpers),'synthetic_rejections':controls(),
             'sha256':{name:sha(data) for name,data in files.items()}}
    if a.post:
        post=a.root/a.post
        manifest=json.loads(pinned(post/'manifest.json',D))
        need(manifest['predecessor_index']==I and manifest['parent_manifest']==M and manifest['owners']==F and manifest['roster']==R and manifest['trial']==T and manifest['second']==U and manifest['runtime_authority'] is False and manifest['linked'] is False and manifest['scope']=='detached-helpers-only' and manifest['stops']==cuts and manifest['kinds']==kinds,'post authority or counts')
        published={name:pinned(post/name,digest) for name,digest in manifest['files'].items()}
        need(all(published[name]==files[name] for name in ('sites.tsv','origins.tsv')),'post ledger or origins')
        cpp=published['review.cpp'].decode('ascii').splitlines()
        for site,loc in zip(ledger,rows(published['locations.tsv']),strict=True):
            pc,size,n,_,mn,k,t,why=site
            e,row,sel,raw,*_=records[int(pc,16)]
            i=int(loc[3])-1
            need(loc[:3]==[hex(e),hex(helpers[e]),pc] and cpp[i:i+2]==[f'case {pc}:',f'// guest {pc} size={size} ops={n} kind={k}'],'post coordinate')
            validate_stmt(site,row[3],raw,cpp[i+2])
        summary['post_manifest']=D
    result=json.dumps(summary,indent=2,sort_keys=True)+'\n'
    if a.emit:
        for name,data in files.items():Path(__file__).with_name(name).write_bytes(data)
        Path(__file__).with_name('proof.json').write_bytes(result.encode('ascii'))
    print(result,end='')


if __name__=='__main__':
    main()
