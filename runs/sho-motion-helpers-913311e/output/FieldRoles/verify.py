"""Certify detached text by literal substitution in sealed W42 witnesses, never by compiling it.
Only stdlib and the adjacent trusted proof module are used. No C++, x86, or P-Code runs.
"""
from pathlib import Path
from collections import Counter,defaultdict
from bisect import bisect_right
import argparse,hashlib,itertools,json,re,sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from identity import (S,C,I,R,OWN,G,PARENT,PARENT_ROSTER,IMAGE,TRIAL,SECOND,BASE,ROSTER,req,sha,checked,tsv,
                      packed,packets,template,local_shape,correspondence,CASE,CALL,mapped_call,list_inputs,bands,walk)

DIR=Path(__file__).resolve().parent
SEEDS='32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c'
SECONDARY='6017ec3a5e51d863f14b8384c63ebc81832b1c3d6832b826a9a6a7bfdba0fefa'
INDS=('b8d9ad80f049ddb78eba5f9386aa2aa1866b453816a7ea331d7e3f96a920c741','e45d3684864ebfcce805ae9970a1c78a594af1f41cda383c3a30203d35063c9b')
SITE_HDR=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
LOC_HDR=b'entry\tend\tpc\tline\n'; ORG_HDR=b'layer\tentry\tpc\ttarget\n'
DEF=re.compile(rb'^(?:void|bool) (op_[A-Za-z0-9_]+_[a-f0-9]{16})\([^\n]*\) \{\n.*?^\}\n',re.M|re.S)
# Three absent exact-register donors. Compare their complete signed record modulo
# only these explicit width-four register-number replacements (separately in text).
ALPHA={0x49b015:(0x4fe0f7,{4:8},'391c01','391c02'),0x49b029:(0x5db23c,{0:28,24:0},'8d74080c','8d440f0c'),
       0x49b03f:(0x49c76b,{4:0},'8b4c070c','8b44070c')}
HELD={bytes.fromhex('ff1550468a00'):(0x40a569,'import:MSVCR80.dll!sprintf'),
      bytes.fromhex('8b2d5c468a00'):(0x625595,'import-value:MSVCR80.dll!memmove_s')}

def texttab(*cells):return ('\t'.join(map(str,cells))+'\n').encode('ascii')

def pinfiles(base,files):
    for n,h in files.items():
        with (base/n).open('rb') as f: req(hashlib.file_digest(f,'sha256').hexdigest()==h,f'changed sealed file: {n}')

def span(s):
    lo,hi=(int(x,16) for x in s.split('-')); req(lo<=hi,'reversed closed interval'); return lo,hi+1

def separated(ours,others,why):
    i=0
    for lo,end in others:
        while i<len(ours) and ours[i][1]<=lo:i+=1
        if i<len(ours):req(ours[i][0]>=end,why+' at '+hex(max(ours[i][0],lo)))

def regular(path):
    return path.is_file() and not path.is_symlink() and not (getattr(path.lstat(),'st_file_attributes',0)&0x400)

def authority(root,base,roster,cat,rec):
    idx=json.loads(checked(base.parent/'INDEX.json',I)); req(idx['integrity']['generated/generated.json']==C and idx['integrity']['generated/sites.tsv']==S and idx['live_clearance'] is False and idx['observed_gameplay'] is False,'predecessor authority')
    req(cat['inputs']['functions']==OWN and cat['inputs']['client']==idx['input_sha256']==IMAGE and cat['files']['sites.tsv']==S and cat['files']['gaps.tsv']==G,'catalog joins')
    req({p.relative_to(base).as_posix() for p in base.rglob('*') if p.is_file()}==set(cat['files'])|{'generated.json'},'extra or missing issued artifact')
    pinfiles(base,cat['files']); prog=json.loads(checked(base/'program.json',cat['files']['program.json']))
    req(set(prog['sources'])=={n for n in cat['files'] if n.endswith('.cpp')},'issued source inventory drift')
    # Pin the actual CMake entry and all snapshot C++ sources/headers/fixtures, not an
    # assertion about an arbitrary, unsealed alternative build someone might construct.
    live={k:h for k,h in idx['source_snapshot'].items() if Path(k).suffix in {'.cpp','.hpp','.inc'} or Path(k).name=='CMakeLists.txt'}
    req('tools/lift/CMakeLists.txt' in live,'missing build entry');pinfiles(root,live)
    cm=checked(base/'sources.cmake',cat['files']['sources.cmake']);expected_cm='set(WHOLE_SOURCES\n'+''.join('  "${CMAKE_CURRENT_LIST_DIR}/'+n+'"\n' for n in prog['sources'])+')\n';req(cm==expected_cm.encode('ascii'),'issued source-list closure')
    rosterrows=tsv(checked(roster,R)); ours=[]; limits={}
    for row in rosterrows:
        lo,end=span(row['ranges']); req(int(row['entry'],16)==lo and (not ours or ours[-1][1]<=lo),'overlapping or fragmented roster'); ours.append((lo,end));limits[lo]=end
    req(len(limits)==len(ours)==27,'expected 27 unissued bodies')
    owned=tsv(checked(base.parent/'export/functions.tsv',OWN)); owners={int(r['entry_va'],16):r['thunk']=='1' for r in owned}
    others=sorted(span(x) for r in owned for x in r['inclusive_ranges'].split(';')); separated(ours,others,'issued owner overlap')
    gaps=[(int(r['start'],16),int(r['end_exclusive'],16)) for r in tsv(checked(base/'gaps.tsv',G))]; starts=[a for a,_ in gaps]; containing=set()
    for lo,end in ours:
        j=bisect_right(starts,lo)-1; req(j>=0 and end<=gaps[j][1],'not wholly in one issued gap');containing.add(gaps[j])
    sites=checked(base/'sites.tsv',S); req(sites.startswith(SITE_HDR),'issued site header')
    hit=re.compile(rb'^(0x[a-f0-9]+)\t(\d+)\t',re.M); separated(ours,((int(m[1],16),int(m[1],16)+int(m[2])) for m in hit.finditer(sites)),'issued case overlap')
    parent=base.parent.with_name('sho-detached-methods-913311e'); pm=json.loads(checked(parent/'sources/manifest.json',PARENT));req(pm['scope']=='detached-source-only' and pm['linked'] is pm['runtime_authority'] is False and pm['predecessor_index']==I,'parent authority')
    pinfiles(parent/'sources',pm['files']);p43=tsv(checked(parent/'inspection.tsv',PARENT_ROSTER)); separated(ours,sorted(span(x) for r in p43 for x in r['ranges'].split(';')),'W43 case overlap')
    req(pm['roster']==PARENT_ROSTER and pm['owners']==OWN,'parent owner binding')
    for e,g in itertools.groupby(rec,key=lambda p:rec[p][0]):
        cursor=e
        for pc in g:
            _,n,f,ops,sel,raw=rec[pc]; req(cursor==pc and 0<n<=15 and len(raw)==n and len(sel)==sum(op in ('LOAD','STORE') for op,_,_ in ops),'incomplete signed instruction at '+hex(pc));cursor+=n
        req(cursor==limits[e],'row extent')
    req({r[0] for r in rec.values()}==set(limits),'roster coverage')
    for stage,pin in zip(('trial','second'),INDS):
        ind=json.loads(checked(roster.parent/stage/'index.json',pin));req(ind['authorized'] is False and ind['rollback_verified'] is True and ind['image']==IMAGE,'trial authority')
        for e,info in ind['bodies'].items():
            pc=int(e,16); req(info['complete'] is True and info['contained'] is True and info['ranges']==[[pc,limits[pc]]],'trial extents')
    return limits,owners,parent,{'live_CMake_and_native_inputs':len(live),'sealed_generated_files':len(cat['files']),'issued_program_sources':len(prog['sources']),'issued_records':prog['instructions'],'owner_fragments':len(others),'gap_records':len(gaps),'touched_gaps':len(containing),'W43_immutable_sources':len(pm['files'])}

def catalog_kernels(base,cat):
    defs={}; header=None
    for n,h in cat['files'].items():
        if not n.startswith('operations/'):continue
        source=checked(base/n,h);p=source.index(b'namespace whole {\n')+len(b'namespace whole {\n'); hd=source[:p]; req(header is None or header==hd,'nonuniform kernel preamble');header=hd
        for m in DEF.finditer(source,p):req(m[1] not in defs,'duplicate sealed kernel');defs[m[1]]=m[0]
    return defs,header

def check_body(name,body,sz):
    sig,code=body.split(b' {\n    ',1); req(code.endswith(b'\n}\n'),'kernel close'); code=code[:-3]; tag=b''
    for step in (b'Step',b'HeaderStep'):
        start=step+b' s(m,pc,'+str(sz).encode()+b');\n    '
        if code.startswith(start):code=code[len(start):];tag=step;break
    key=sha(str(sz).encode()+b':'+tag+b':'+code)[:16].encode();req(key==name[-16:],'kernel content identity '+name.decode());return sig

def renamed_kernel(shape,want,body,sym,sz,pc,raw,draw,dpc):
    dp,changes,source_raw,target_raw=ALPHA[pc]; req(dp==dpc and draw.hex()==source_raw and raw.hex()==target_raw,'register donor byte anchor')
    def reg(m):return m[1]+str(changes.get(int(m[2]),int(m[2]))).encode()+m[3]
    req(re.sub(rb'(\["register",)(\d+)(,4\])',reg,shape)==want,'full typed register match')
    changed=re.sub(rb'(s\.(?:reg|put)\()(\d+)(,4\b)',reg,body); req(changed!=body,'register definition slots')
    marker=b' {\n    Step s(m,pc,'+str(sz).encode()+b');\n    '; payload=changed.split(marker)[1][:-3]; name=sym[:-16]+sha(str(sz).encode()+b':Step:'+payload)[:16].encode(); return name,changed.replace(sym,name)

def donor_records(root,base,cat,pcs):
    selected=defaultdict(set)
    for p in pcs:selected[p&~65535].add(p)
    found={}
    for band,scan,ws in bands(list_inputs(root,base,cat)):
        if band not in selected:continue
        wanted=selected[band]; name=f'bands/{band:08x}.cpp'; src=checked(base/name,cat['files'][name]); lines={int(m[1],16):m[5] for m in CASE.finditer(src) if int(m[1],16) in wanted}
        for p,shape,sel in walk(scan,ws):
            if p in wanted:found[p]=shape,sel,lines.get(p)
    req(set(found)==set(pcs),'missing issued source reference');return found

def stop_anchors(base,cat,image):
    for raw,(pc,why) in HELD.items():
        n=len(raw);req(image[pc-0x400000:pc-0x400000+n]==raw,'held encoding'); fname=f'bands/{pc&~65535:08x}.cpp'; src=checked(base/fname,cat['files'][fname]);
        req(re.search(rb'^case '+hex(pc).encode()+rb':\n// guest [^\n]+ kind=stop\nreturn stop\('+hex(pc).encode()+rb',"[A-Z]+","'+re.escape(why.encode())+rb'"\); // ',src,re.M),'unwitnessed held reason')

def origins(w,parent,rec):
    pm=json.loads(checked(parent/'sources/manifest.json',PARENT))['files'];ps={int(r['va'],16):r for r in tsv(checked(parent/'sources/sites.tsv',pm['sites.tsv']))};pl={int(r['pc'],16):int(r['entry'],16) for r in tsv(checked(parent/'sources/locations.tsv',pm['locations.tsv']))};results={}
    for layer,file,pin in [(43,'seeds.tsv',SEEDS),(44,'secondary.tsv',SECONDARY)]:
        for row in tsv(checked(w/file,pin)):
            target=int(row['entry'],16)
            for c in row['cells'].split(','):
                pc=int(c,16)
                if layer==43:
                    sr=ps[pc];req(sr['mnemonic']=='CALL' and sr['kind']=='stop' and sr['target']==hex(target) and not sr['owner'],'parent cut not bound'); e=pl[pc]
                else:
                    e,n,f,ops,sel,raw=rec[pc];req(f=='CALL' and n==5 and raw[0]==232 and ops[-1]==['CALL',None,[['ram',target,4]]],'secondary cut not bound')
                req((layer,pc) not in results,'duplicate CALL origin'); results[layer,pc]=(e,target)
    req(Counter(layer for layer,_ in results)=={43:45,44:1},'origin closure');return ORG_HDR+b''.join(texttab(layer,hex(e),hex(pc),hex(t)) for (layer,pc),(e,t) in sorted(results.items()))

def compare_post(actual,expected):
    req(actual.keys()==expected.keys(),'post corpus file set')
    for k,v in expected.items():
        if actual[k]!=v:
            offset=next((i for i,(a,b) in enumerate(zip(actual[k],v)) if a!=b),min(len(actual[k]),len(v)))
            raise ValueError(f'{k}: first differing byte {offset}, expected physical line {v.count(bytes([10]),0,offset)+1}, expected sha256 {sha(v)}')

def derive(root,base,roster):
    cat=json.loads(checked(base/'generated.json',C)); rec=packets(roster.parent); limits,owners,parent,stats=authority(root,base,roster,cat,rec)
    image=checked(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE); refs={int(d['pc'],16):int(d['donor'],16) for d in tsv((DIR/'donors.tsv').read_bytes())}
    req(set(refs)=={pc for pc,(_,_,f,_,_,raw) in rec.items() if f not in ('RET','CALL','MOVSD.REP') and raw not in HELD},'unwitnessed or spurious invocation')
    ds=donor_records(root,base,cat,set(refs.values())|{p for p,_ in HELD.values()}); stop_anchors(base,cat,image); kd,kh=catalog_kernels(base,cat)
    bandfile='bands/00400000.cpp'; bs=checked(base/bandfile,cat['files'][bandfile]); bh=bs[:bs.index(b'namespace whole {\n')+len(b'namespace whole {\n')]; code=[]; used={};ledger=[SITE_HDR]; kinds=Counter();stops=Counter(); matches=Counter(); per_entry={}
    for band,bg in itertools.groupby(rec,key=lambda pc:pc>>16):
        symbols={};chunk=[]
        for e,group in itertools.groupby(bg,key=lambda pc:rec[pc][0]):
            chunk.append(f'Transfer orphan_{e:08x}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'.encode()); counts=Counter(); cases=0
            for pc in group:
                _,n,f,ops,sel,raw=rec[pc];cases+=1; req(image[pc-0x400000:pc-0x400000+n]==raw,'different source image bytes');resume=pc+n
                target=ops[-1][2][0][1] if ops and ops[-1][0] in ('CALL','BRANCH','CBRANCH') and ops[-1][2][0][0]=='ram' else None
                why='';stmt=None
                if raw in HELD:
                    dpc,why=HELD[raw]; dsrow,oldsel,_=ds[dpc]; old=json.loads(b'['+dsrow);req((n,f,sel)==(old[0],old[1],oldsel),'held width/form');
                    if f=='CALL':
                        # The literal saved return PC is the only allowed difference in this exact imported CALL row.
                        oldshape=packed(old[2]).replace(packed(['const',dpc+n,4]),b'SAVED_NEXT');want=packed(ops).replace(packed(['const',resume,4]),b'SAVED_NEXT');req(oldshape==want and b'SAVED_NEXT' in oldshape,'import typed operands')
                    else:req(old[2]==ops,'import-value typed identity')
                elif f=='CALL':
                    if target is None:req(raw.startswith(b'\xff') and ops[-1][0]=='CALLIND','non-direct CALL shape');why='not-near-direct-call'
                    else:
                        req(n==5 and raw[0]==232 and ops[-1]==['CALL',None,[['ram',target,4]]],'direct CALL shape')
                        why='call-unresolved-entry' if target not in owners else ('call-thunk' if owners[target] else 'call-unowned-resume')
                if why:
                    kind='stop';stmt=f'return stop({pc:#x},"{f}","{why}"); // '.encode()+packed(ops);stops[why]+=1
                elif f=='RET':
                    req(raw==b'\xc3' or n==3 and raw[0]==194,'RET literal'); amount=0 if n==1 else int.from_bytes(raw[1:],'little');kind='ret';stmt=f'return ret(m,{pc:#x},{n},{amount});'.encode()
                elif f=='MOVSD.REP':
                    req(target==pc and raw==bytes.fromhex('f3a5') and sel==b'\x04\x04' and ops[1][2][0]==['ram',resume,4],'REP boundaries');kind='branch';stmt=f'return branch(0x0,{pc:#x},{resume:#x},move_string<4>(m,{pc:#x}));'.encode()
                else:
                    dp=refs[pc]; shape,dsel,line=ds[dp]; req(line and dsel==sel,'donor selector or statement mismatch'); want=packed([n,f,ops])[1:]; draw=image[dp-0x400000:dp-0x400000+n];m=CALL.search(line);req(m,'missing donor invocation');sym=m[1];body=kd[sym];table={}
                    if pc in ALPHA:
                        name,newbody=renamed_kernel(shape,want,body,sym,n,pc,raw,draw,dp);matches['register-slot-substitution']+=1
                    else:
                        a,v=template(local_shape(shape,dp)); b,y=template(local_shape(want,pc)); req(a==b,'typed operation mismatch');table=correspondence(v,y,draw,raw,f); req(table is not None,'literal or original byte mismatch'); name,newbody=sym,body; matches['identical-encoding' if draw==raw else ('branch-target-substitution' if f.startswith('J') else 'literal-substitution')]+=1
                    call=mapped_call(line,dp,pc,f,table);req(call is not None,'donor invocation mismatch');call=call.replace(sym,name,1);sig=check_body(name,newbody,n);req(used.setdefault(name,newbody)==newbody,'ambiguous kernel body');symbols[name]=sig+b';\n'
                    if f.startswith('J'):
                        req(target in rec and rec[target][0]==e,'branch crosses orphan');req((resume in rec and rec[resume][0]==e) or (f=='JMP' and resume==limits[e]),'conditional continuation crosses orphan');kind='branch';stmt=f'return branch(0x0,{target:#x},{resume:#x},'.encode()+call+b');'
                    else:kind='native';stmt=call+b';'
                t='' if target is None else hex(target);ledger.append(texttab(hex(pc),n,len(ops),'',f,kind,t,why)); chunk.extend([f'case {pc:#x}:\n// guest {pc:#x} size={n} ops={len(ops)} kind={kind}\n'.encode(),stmt+b'\n']);kinds[kind]+=1;counts[kind]+=1
            req(cases<=512 and resume==limits[e],'split body or bad terminal boundary');per_entry[hex(e)]={'end':hex(resume),'rows':cases,'kinds':counts}
            if kind=='native':chunk.append(f'return {{0x0,{resume:#x}}};\n'.encode())
            chunk.append(b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n')
        code.extend([bh,*(symbols[s] for s in sorted(symbols)),*chunk,b'}\n'])
    for nibble,group in itertools.groupby(sorted(used,key=lambda k:(k[-16],k)),key=lambda k:k[-16]):code.extend([kh,*(used[k] for k in group),b'}\n'])
    code=b''.join(code);loc=[LOC_HDR]; case_re=re.compile(rb'^case (0x[0-9a-f]+):$',re.M); pos=0;line=1;case_pcs=[]
    for m in case_re.finditer(code):
        pc=int(m[1],16); e=rec[pc][0];case_pcs.append(pc);line+=code.count(b'\n',pos,m.start());pos=m.start();loc.append(texttab(hex(e),hex(limits[e]),hex(pc),line))
    req(case_pcs==list(rec),'not one physical case per signed record')
    files={'review.cpp':code,'sites.tsv':b''.join(ledger),'locations.tsv':b''.join(loc),'origins.tsv':origins(roster.parent,parent,rec)}
    report=dict(schema=1,scope='detached-helpers-only',runtime_authority=False,linked=False,predecessor_index=I,roster=R,parent_manifest=PARENT,trial=TRIAL,second=SECOND,owners=OWN,files={k:sha(v) for k,v in files.items()},entries=len(limits),rows=len(rec),kinds=kinds,stops=stops,kernels=len(used))
    files['manifest.json']=(json.dumps(report,sort_keys=True,indent=2)+'\n').encode('ascii')
    receipt=dict(manifest=sha(files['manifest.json']),files=report['files'],kinds=kinds,stops=stops,kernels=len(used),literal_matches=matches,distinct_donors=len(set(refs.values())),new_kernel_names=len(set(used)-set(kd)),**stats,entries=per_entry)
    return files,receipt

def case_proof(files,records):
    code=files['review.cpp'].splitlines();refs={r['pc']:r['donor'] for r in tsv((DIR/'donors.tsv').read_bytes())};out=[texttab('entry','end','pc','case_line','mnemonic','kind','target','reason','donor','kernel','args','selectors','raw','typed_ops_sha256')]
    for row,loc in zip(tsv(files['sites.tsv']),tsv(files['locations.tsv']),strict=True):
        key=loc['pc'];pc=int(key,16);_,_,f,ops,sel,raw=records[pc];line=int(loc['line']);req(code[line-1]==b'case '+key.encode()+b':','case coordinates');m=CALL.search(code[line+1]);donor=refs.get(key,'');
        if raw in HELD:donor=hex(HELD[raw][0])
        out.append(texttab(loc['entry'],loc['end'],key,line,f,row['kind'],row['target'],row['reason'],donor,m[1].decode() if m else '',m[3].decode() if m else '',sel.hex(),raw.hex(),sha(packed(ops))))
    return b''.join(out)

def controls():
    # Invented source material; forged self-hashes, same-width edits and duplicate
    # records remain detectable independently of annotations and declarations.
    shared={'review.cpp':b'Transfer orphan_00000030\ncase 0x30:\nop_AX(m,0x30,0x1u);\n',
            'sites.tsv':b'0x30\t1\t2\t\tAX\tnative\t\t\n','locations.tsv':b'0x30\t0x31\t0x30\t2\n',
            'origins.tsv':b'43\t0x20\t0x21\t0x30\n','manifest.json':b'{"linked":false}\n'}
    reject=[]
    def denied(label,fn):
        try:fn()
        except ValueError:reject.append(label);return
        raise ValueError('negative control accepted '+label)
    for label,k,old,new in [('coalesced-body','review.cpp',b'orphan_00000030',b'orphan_00000020'),('same-arity-wrong-argument','review.cpp',b'0x1u',b'0x2u'),('extra-dispatch','review.cpp',b';\n',b';\nvoid activate();\n'),('issued owner','sites.tsv',b'\t\tAX',b'\t0x30\tAX'),('case-coordinate','locations.tsv',b'\t2\n',b'\t3\n'),('origin-target','origins.tsv',b'\t0x30\n',b'\t0x31\n'),('changed-authority','manifest.json',b'false',b'true')]:
        actual=shared|{k:shared[k].replace(old,new)};denied(label,lambda:compare_post(actual,shared))
    denied('surplus file',lambda:compare_post(shared|{'build.cmake':b''},shared));denied('missing file',lambda:compare_post({k:v for k,v in shared.items() if k!='sites.tsv'},shared));denied('interior overlap',lambda:separated([(30,40)],[(32,33)],'overlap'))
    req(correspondence([1,1],[10,11],b'\x20\x01',b'\x20\x0a','ZX') is None,'changed typed alias admitted');reject.append('split typed alias')
    req(correspondence([1],[2],b'\x20\x01',b'\x21\x02','ZX') is None,'changed unrelated opcode byte admitted');reject.append('nonliteral original byte change')
    req(template(b'["const",1,4]')[0]!=template(b'["const",1,8]')[0],'changed width admitted');reject.append('changed operand width')
    good=b'void op_X_dummy(Client& m,u32 pc) {\n    Step s(m,pc,1);\n    s.retire();\n}\n'; name=b'op_X_'+sha(b'1:Step:s.retire();')[:16].encode(); good=good.replace(b'op_X_dummy',name);check_body(name,good,1)
    denied('altered kernel body retaining original symbol',lambda:check_body(name,good.replace(b's.retire()',b's.stop()'),1));denied('wrong site width for kernel',lambda:check_body(name,good,2))
    req(template(b'["register",4,4]')[0]!=template(b'["register",8,4]')[0] and template(b'["ram",4,4]')[0]!=template(b'["const",4,4]')[0],'storage identity lost');reject.extend(['changed register slot','changed address space'])
    return reject

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,default=Path.cwd());p.add_argument('--baseline',type=Path,default=Path(BASE));p.add_argument('--baseline-sha',default=S);p.add_argument('--baseline-catalog-sha',default=C);p.add_argument('--baseline-index-sha',default=I);p.add_argument('--roster',type=Path,default=Path(ROSTER));p.add_argument('--roster-sha',default=R);p.add_argument('--post',type=Path);p.add_argument('--controls',action='store_true');p.add_argument('--cases',action='store_true',help='print per-case proof TSV instead of aggregate JSON');a=p.parse_args(); req((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==(S,C,I,R),'unrecognized pin');root=a.root.resolve();base=(root/a.baseline).resolve();roster=(root/a.roster).resolve();req(base==root/BASE and roster==root/ROSTER,'incorrect predecessor path')
    if a.controls:print(json.dumps(controls()));return
    files,receipt=derive(root,base,roster);receipt['negative_controls']=controls()
    if a.post:
        path=(root/a.post);req(path.is_dir() and not path.is_symlink(),'post folder');names={p.name for p in path.iterdir()};req(names==set(files),'unlisted post file or missing payload');req(all(regular(path/n) for n in names),'post includes nonregular file');compare_post({n:(path/n).read_bytes() for n in names},files);receipt['post']='all five files match independent source witnesses'
    else:receipt['post']=None
    if a.cases:sys.stdout.buffer.write(case_proof(files,packets(roster.parent)))
    else:print(json.dumps(receipt,sort_keys=True,indent=2))

if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,OSError,IndexError) as exc:sys.exit(str(exc))
