"""W40 physical selection and refusal verifier. No guest, compiler or binary is invoked."""
import argparse
import bisect
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import sys
from collections import Counter

sys.path.insert(0,str(Path(__file__).resolve().parent))
from physical import Image, need, word, u32, i32, selector, targets, symbols, tables, gate, frozen_tables, global_roles, call_literal, stop_literal, ROLES
import reach
import pages

OLD='sho-string-sentinels-913311e'; NEW='sho-backward-methods-913311e'
INDEX='808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
CAT='6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
SITES='8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
W22='42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W1='bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
LABELS='18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GEN='tools/lift/whole/generate.py'
HEADER=b'entry\tname\tregistration\tslot\tdestination\tranges\n'
# These are investigation seeds, not approval or a geometry selected by a post image.
SEEDS={0x41fe40:0x41fd70,0x43d430:0x43d3b0,0x44ff10:0x44fe20,0x652000:0x651fb0,0x6521a0:0x652150,0x815110:0x8150c0}
VETO={0x43d430:'external interior .rdata words 00994348/4c/50',0x44ff10:'external interior .rdata words 009956a8/ac and indirect CALL stops'}


def sha(b):return hashlib.sha256(b).hexdigest()


def pinned(p,h):
    b=p.read_bytes();need(sha(b)==h,f'digest mismatch: {p}');return b


def pin_file(p,h):
    with p.open('rb') as f:need(hashlib.file_digest(f,'sha256').hexdigest()==h, f'digest mismatch: {p}')


def tsv(b):return csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t')


def unique_json(b):
    def obj(rows):
        m=dict(rows);need(len(m)==len(rows),'duplicate JSON key');return m
    return json.loads(b,object_pairs_hook=obj)


def authority(raw, known):
    need(raw.startswith(HEADER) and raw.endswith(b'\n') and b'\r' not in raw,'bad approval header/encoding')
    records=[]
    for row in raw[len(HEADER):].splitlines(keepends=True):
        entry=int(row.split(b'\t',1)[0],16);need(entry not in VETO and known.get(entry)==row,'unauthorized or held approval row');records.append(entry)
    need(records==sorted(set(records)),'approval duplicate/order');return frozenset(records)


def blockrows(src):
    start=b'static constinit const Block blocks[] = {\n'; end=b'\n};\n'; need(src.count(start)==1,'block array not unique'); rows=[]
    for l in src.split(start,1)[1].split(end,1)[0].splitlines():
        m=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},',l);need(m,'invalid block record'); rows.append((*[int(v,16) for v in m.groups()[:3]],m[4]))
    return rows


def edgerows(src):
    m=re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n',src);need(m,'no edge array');rows=[]
    for l in src[m.end():].split(b'\n}};\n',1)[0].splitlines():
        p=l[1:-2].split(b',');need(l.startswith(b'{') and l.endswith(b'},') and len(p) in (3,7),'invalid edge record'); head=tuple(int(v,0) for v in p[:3]); frame=(0,0,0,0) if len(p)==3 else ({b'FrameAction::open':1,b'FrameAction::close':2}[p[3]],*(int(v,0) for v in p[4:]));rows.append(head+frame)
    need(len(rows)==int(m[1]) and [r[0] for r in rows]==sorted({r[0] for r in rows}),'edge count/order');return rows


def scope(root,blocks):
    w1=pinned(root/'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv',W1); labels=pinned(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS)
    exports={(r['name'],r['target'],r['witness']) for r in tsv(labels) if r['source']=='exports' and r['scope']=='BigWorld' and r['role']=='method'}
    infos={}; expect={}; intervals={}; block_scope={}
    for r in tsv(w1):
        e=int(r['target_va'],16)
        if e not in SEEDS or r['module']!='BigWorld' or r['kind']!='method':continue
        name,reg,slot=r['member'],r['registration_va'],r['crt_slot_va'];need(e not in infos and (name,hex(e),reg) in exports,'ambiguous/unbound W1 registration')
        group=[(lo,hi) for lo,hi,owner,sym in blocks if SEEDS[e]<=lo<=e and hi<=e+9 and not owner and sym==f'orphan_{lo:08x}'.encode()]
        need(group and group[0][0]==SEEDS[e] and group[-1][1]==e+9,'unbound candidate blocks')
        for lo,hi in group:block_scope[lo]=e
        intervals[e]=group; ranges=';'.join(f'{a:08x}-{b-1:08x}' for a,b in group)
        infos[e]=(name,int(reg,16),int(slot,16));expect[e]=f'{e:#x}\t{name}\t{reg}\t{slot}\t{SEEDS[e]:#x}\t{ranges}\n'.encode('ascii')
    need(infos.keys()==SEEDS.keys(),'missing W1 method');return infos,expect,intervals,block_scope


def original_evidence(root,infos,intervals,sites):
    # Inspect the actual section backing; the raw file is never mapped or executed.
    raw=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE);pe=u32(raw,60);o=pe+24
    need(raw[pe:pe+6]==b'PE\0\0L\x01' and raw[o:o+2]==b'\x0b\x01','wrong original image profile')
    base=u32(raw,o+28);sec=o+int.from_bytes(raw[pe+20:pe+22],'little');sections=[]
    for i in range(int.from_bytes(raw[pe+6:pe+8],'little')):
        s=sec+40*i;va=base+u32(raw,s+12);off=u32(raw,s+20);n=u32(raw,s+16);sections.append((va,off,n,raw[s:s+8].rstrip(b'\0')))
    def pos(va,n=1):
        [p]=[off+va-start for start,off,length,_ in sections if start<=va<=start+length-n];return p
    def address(p):
        mapped=[start+p-off for start,off,length,_ in sections if off<=p<off+length];return hex(mapped[0]) if len(mapped)==1 else 'file+'+hex(p)
    def edge(pc,op,t):
        off=pos(pc,5);need(raw[off]==op and pc+5+i32(raw,off+1)==t,'original rel32 mismatch');return raw[off:off+5].hex()
    out={}; all_los=sorted((SEEDS[e],e) for e in infos); captured={e:{} for e in infos}
    pattern=b'(?=..['+bytes(sorted({e>>16 for e in infos}))+b']\x00)'
    for m in re.finditer(pattern,raw,re.S):
        v=u32(raw,m.start());i=bisect.bisect_right(all_los,(v,(1<<32)))-1
        if i>=0 and v<all_los[i][1]+9:captured[all_los[i][1]][address(m.start())]=v
    for e,(name,reg,slot) in infos.items():
        p=pos(e,9);wrap=raw[p:p+9];need(wrap[0]==0x8b and wrap[1]&0xc7==0x44 and wrap[2:4]==b'\x24\x08' and wrap[4]==0xe9,'wrong entry load/JMP record');edge(e+4,0xe9,SEEDS[e]);
        need(raw[pos(reg,5):pos(reg,5)+5]==b'\x68'+word(e) and u32(raw,pos(slot,4))==reg,'wrong physical registration chain');edge(reg+20,0xe8,0x65a6a0);edge(reg+30,0xe8,0x694c8c)
        words=captured[e];need(words.pop(hex(reg+1),0)==e and bool(words)==(e in VETO),'unapproved original word exposure')
        physical_calls={hex(pc):edge(pc,0xe8,t) for pc,(n,op,k0,k1,t,why,ce,bl) in sites.items() if ce==e and why==b'call-unowned-resume' and n==5}
        out[hex(e)]={'wrapper_bytes':wrap.hex(),'mov_reg':(wrap[1]>>3)&7,'destination':hex(SEEDS[e]),'registered_by':hex(reg),'slot':hex(slot),'ranges':[[hex(a),hex(z)] for a,z in intervals[e]],'exterior_words':{p:hex(v) for p,v in words.items()},'original_direct_call_bytes':physical_calls}
    return out


def project_blocks(blocks,block_scope,selected):
    out=[]
    for lo,hi,owner,name in blocks:
        e=block_scope.get(lo)
        if e not in selected:out.append((lo,hi,owner,name));continue
        need(owner==0 and (lo<=e<hi or hi<=e),'old block not an orphan candidate')
        for a,b in ([(lo,e),(e,hi)] if lo<e<hi else [(lo,hi)]):
            out.append((a,b,e,f'{"fn" if a==e else "part"}_{a:08x}'.encode()))
    return out


def expected_sites(raw,blocks,bs,infos,selected,services,enum,switches):
    # All dispositions come from baseline site bytes; only the new owner and
    # proven near call from an old unowned-resume stop are allowed to differ.
    lo_to_owner={lo:e for lo,e in bs.items()}; regs={r for _,r,_ in infos.values()}; lows=[r[0] for r in blocks]; high=lows[-1]; bi=0
    roles={}; old_roles={}; new_edges=[]; sites={}; source_deltas=[]; foreign=[]; src=io.BytesIO(raw);h=hashlib.sha256();head=src.readline();need(head==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','wrong ledger header')
    # Streaming digest (slices between changed records), no rewritten ledger.
    pos=len(head);last=0
    while line:=src.readline():
        v,size,ops,owner,op,kind,target,why=line[:-1].split(b'\t');pc=int(v,16); n=int(size); target=int(target,16) if target else 0
        if bi+1<len(lows) and pc>=lows[bi+1]:bi+=1
        lo,hi,o,sym=blocks[bi];need(lo<=pc<pc+n<=hi and owner==(hex(o).encode() if o else b''),'old site/block mismatch')
        e=lo_to_owner.get(lo); selected_e=e in selected
        if target and any(d<=target<e2+9 for e2,d in SEEDS.items()):
            dst=[e2 for e2,d in SEEDS.items() if d<=target<e2+9];need(dst==[e],f'foreign direct ingress at {pc:#x}');foreign.append((pc,target))
        role=None
        if kind==b'stop':role=(b'stop',op,why)
        elif kind==b'ret':role=(b'ret',n)
        elif kind in (b'call',b'initializer'):role=(b'call' if kind==b'call' else b'initialize_c',target,pc+n)
        elif kind==b'branch':
            di=bisect.bisect_right(lows,target)-1
            dest=blocks[di][2] if di>=0 and target<blocks[di][1] else 0
            role=(b'branch',dest,target,pc+n)
        elif kind==b'service':role=(b'local_call',enum.index(services[pc]))
        elif kind==b'data':role=(b'load_command_cell' if pc==0x694de2 else b'load_npos_cell',None)
        elif kind in (b'bind',b'invoke'):role=(b'text_calls::'+kind,o)
        elif kind==b'switch':need(pc in switches,'unsigned switch');role=(b'switch',o)
        if role:old_roles[pc]=role
        if selected_e:
            new_kind,new_why=kind,why
            if kind==b'branch':
                need(target and bs.get(blocks[bisect.bisect_right(lows,target)-1][0])==e,'out-of-method branch');role=(b'branch',e,target,pc+n)
            if role and role[:1]==(b'stop',) and why==b'call-unowned-resume':
                need(op==b'CALL' and n==5 and target and pc+n<hi and anyblk(blocks,lows,target,entry=True),f'inadmissible direct call at {pc:#x}')
                new_kind,new_why=b'call',b'';role=(b'call',target,pc+n);new_edges.append((pc,target,pc+n,0,0,0,0))
            repl=b'\t'.join((v,size,ops,hex(e).encode(),op,new_kind,hex(target).encode() if target else b'',new_why))+b'\n';h.update(memoryview(raw)[last:pos]);h.update(repl);last=pos+len(line)
        else:new_kind=kind
        if role:roles[pc]=role
        if e or lo in regs:sites[pc]=(n,op,kind,new_kind,target,why,e or o,lo)
        pos+=len(line)
    h.update(memoryview(raw)[last:]);return roles,old_roles,new_edges,sites,h.hexdigest(),foreign


def anyblk(blocks,lows,target,entry):
    i=bisect.bisect_right(lows,target)-1
    return i>=0 and blocks[i][0]==target and blocks[i][2]==target and blocks[i][3]==f'fn_{target:08x}'.encode()


def arm_checks(im,sy,blocks,site,source_ops,regs,post):
    # Read table arm destinations and the host PC/helper literals in that arm;
    # an inert duplicate/correct-looking block or an arbitrary alias cannot pass.
    byva={rva:n for n,rva in sy.items() if n.startswith(b'op_') or n in ROLES}; result=[]; selectors=[]
    for lo,hi,owner,name in blocks:
        if lo not in site:continue
        labels=sorted(p for p in site if lo<=p<hi); va=sy[name]; arms,default,client,fallback=selector(im,va,labels)
        selectors.append({'block':hex(lo),'end':hex(hi),'owner':hex(owner),'symbol':name.decode(),'rva':hex(va),'keys':len(arms),'unaligned_holes':labels[-1]-lo+1-len(labels),'default_rva':hex(default)})
        b=im.b
        for pc,end in zip(labels,[arms[k] for k in labels[1:]]+[default]):
            start=arms[pc]-im.shift;stop=end-im.shift; n,op,k0,k1,t,why,candidate,old_lo=site[pc];k=k1 if post else k0
            calls=list(targets(b,start,stop,im.shift,byva)); expected=[]
            if k in (b'native',b'branch'):
                need(pc in source_ops,f'missing signed operation spelling {pc:#x}');expected.append(source_ops[pc]);need(b.startswith(client+b'\xba'+word(pc),start),f'wrong incoming Client/PC for {pc:#x}')
                if pc in regs:need(b.startswith(client+b'\xba'+word(pc)+b'\x41\xb8'+word(regs[pc]),start),'registration PUSH is not the wrapper literal')
                if k==b'branch':
                    expected.append(b'branch');p=calls[-1][0]; prefix=(b'\xb9'+word(owner)) if owner else b'\x31\xc9'; args=prefix+b'\xba'+word(t)+b'\x41\xb8'+word(pc+n)
                    need(b[p-len(args):p]==args,f'branch owner/destination/resume {pc:#x}')
            elif k==b'call':
                expected=[b'call']; p=calls[-1][0];need(call_literal(b,p)==(owner,pc,t,pc+n) and start==p-25-len(client) and b.startswith(client,start),'detached direct call')
            elif k==b'stop':
                expected=[b'stop'];p=calls[-1][0];need(start==p-19 and b[start:start+5]==b'\xb9'+word(pc) and stop_literal(im,p)==(op,why),'detached/reforged stop')
            elif k==b'ret':
                expected=[b'ret'];need(b.startswith(client+b'\xba'+word(pc),start),f'return PC {pc:#x}')
            else:raise ValueError(f'unexpected candidate/registration role {k!r}')
            need([x for _,x in calls]==expected,f'wrong physical helper sequence at {pc:#x}');result.append((pc,arms[pc],','.join(x.decode() for x in expected)))
        default_pc=default-im.shift+len(fallback); p=default_pc+14
        need(b[p]==0xe8 and stop_literal(im,p)==(b'dispatch',b'unaligned instruction') and list(targets(b,p,p+5,im.shift,byva))==[(p,b'stop')],'detached default refusal')
    need(len(result)==len(site),'missing active key domain');return selectors,result


def host(gen,build,old,idx,blocks,edges,names,stats,sw,roles,sites,code,regs,page_recipe,slots):
    host=(build/'skyrace-offline.exe').read_bytes();mp=(build/'skyrace-offline.map').read_bytes(); hostsha, mapsha=sha(host),sha(mp)
    if old:need(hostsha==idx['link']['sha256'] and mapsha==idx['integrity']['build/skyrace-offline.map'],'unsealed W38 physical control')
    im=Image(host,idx['link']['imports']); sy,templ=symbols(im,mp,gen,names,stats['sources'],sw);tables(im,sy,int(stats['entry'],16),blocks,edges)
    counts,issued,retdigest=global_roles(im,sy,templ,blocks,roles);sels,rows=arm_checks(im,sy,blocks,sites,code,regs,not old);issued['return_tuples_sha256']=retdigest
    return {'guest_pages':pages.verify(im,mp,gen,page_recipe,slots),'dispatch_gate':gate(im,sy),'signed_vectors':frozen_tables(im,sy,templ,sw,roles),'bound_descriptors':issued,'host_sha256':hostsha,'map_sha256':mapsha,'entry':stats['entry'],'accessor_rva':hex(sy[b'program']),'client_rva':hex(sy[b'client']),'blocks_rva':hex(sy[b'blocks']),'edges_rva':hex(sy[b'edges']),'symbols':len(names),'blocks':len(blocks),'edges':len(edges),'frame_actions':sum(bool(r[3]) for r in edges),'imports':sum(map(len,idx['link']['imports'].values())),'roles':counts,'selected_and_held_domains':sels,'arm_records':[[hex(pc),hex(rv),n] for pc,rv,n in rows]}


def run(a):
    root=a.root.resolve();d=a.baseline.resolve(); need(d==root/'runs'/OLD/'generated','wrong W38 root'); need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==(SITES,CAT,INDEX),'unsigned W38 control')
    idx=unique_json(pinned(d.parent/'INDEX.json',INDEX));cat=unique_json(pinned(d/'generated.json',CAT)); old=cat['files'];get=lambda n:pinned(d/n,old[n]);need(old['sites.tsv']==SITES and cat['inputs']['functions']==W22 and idx['input_sha256']==cat['inputs']['client']==IMAGE,'unsigned baseline identity')
    stats=unique_json(get('program.json')); programs=get('program.cpp'); blocks=blockrows(programs); edges=edgerows(programs);infos,known,intervals,bs=scope(root,blocks);selected=authority(pinned(a.approved,a.approved_sha),known)
    expected_blocks=project_blocks(blocks,bs,selected); body_names=set(get('link_symbols.txt').splitlines());need({r[3] for r in blocks}=={n for n in body_names if not n.startswith(b'op_')},'baseline name set'); new_names={r[3] for r in expected_blocks}|{n for n in body_names if n.startswith(b'op_')}
    sw={int(r['pc'],16):tuple(int(v,16) for v in r['targets'].split(',')) for r in tsv(get('switches.tsv'))};sv={int(r['va'],16):r['service'].encode() for r in tsv(get('services.tsv'))}
    sh='tools/lift/whole/service.hpp';hdr=pinned(d.parent/'source'/sh,idx['source_snapshot'][sh]);enum=[n.strip() for n in hdr.split(b'enum class Service {',1)[1].split(b'};',1)[0].split(b',')];roles,old_roles,delta,sites,expected_sites_sha,foreign=expected_sites(get('sites.tsv'),blocks,bs,infos,selected,sv,enum,sw)
    expected_edges=sorted(edges+delta);need(len({r[0] for r in expected_edges})==len(expected_edges) and all(r[1] not in SEEDS and r[1] not in SEEDS.values() for r in expected_edges),'inbound call/alias role')
    guard=old_roles[0x694da1];need(guard==(b'stop',b'CALL',b'offline:crt.constructor_dispatch') and len(sw)==2 and sum(r[3]!=0 for r in edges)==16,'baseline retained barriers')
    regs={r:e for e,(_,r,_) in infos.items()}; src_ops={}
    for band in sorted({pc>>16 for pc in sites}):
        text=get(f'bands/{band:04x}0000.cpp'); pattern=rb'(?m)^case (0x[0-9a-f]+):\n// guest [^\n]+\n([^\n]*)'
        for m in re.finditer(pattern,text):
            pc=int(m[1],16)
            if pc not in sites:continue
            if op:=re.search(rb'\b(op_\w+?)\(m,',m[2]):src_ops[pc]=op[1]
    summary='checks/constructors.json'; crt=unique_json(pinned(d.parent/summary,idx['integrity'][summary]));need(crt['authorized'] is False and crt['dispatch_gate']=={'site':'0x694da1','reason':'offline:crt.constructor_dispatch'} and crt['sites_sha256']==SITES and crt['image']==IMAGE,'unexpected CRT authority')
    details={int(r['root'],16):r for r in tsv(pinned(d.parent/'checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e')) if int(r['root'],16) in regs};need(details.keys()==regs.keys(),'missing dormant registration census')
    for r,record in details.items():need(int(record['slot_va'],16)==infos[regs[r]][2] and record['class'].startswith('blocked-'),'wrong original C++ initializer role')
    page_recipe=unique_json(get('image_data.json'));slots={s:r for _,r,s in infos.values()}
    result={'approved_sha256':a.approved_sha,'selected':[hex(e) for e in sorted(selected)],'candidate_rows':{hex(e):l.decode().rstrip() for e,l in known.items()},'refusals':{hex(e):reason for e,reason in VETO.items()},'registration_holds':[{k:r[k] for k in ('slot_va','root','class','first_effect','first_site')} for r in details.values()], 'post_sites_sha256':expected_sites_sha,'outgoing_delta':[[hex(n) for n in r[:3]] for r in delta],'new_inbound':0,'expected_blocks':len(expected_blocks),'expected_edges':len(expected_edges),'expected_roles':dict(Counter(v[0].decode() for v in roles.values())),'baseline':host(d,d.parent/'build',True,idx,blocks,edges,body_names,stats,sw,old_roles,sites,src_ops,regs,page_recipe,slots),'post_checked':False}
    oldowners=pinned(root/'runs/sho-script-owners-913311e/export/functions.tsv',W22);header,*prior=oldowners.splitlines(keepends=True)
    for e in selected:
        pairs=intervals[e];ranges=';'.join(f'{lo:08x}-{hi-1:08x}' for lo,hi in pairs);prior.append(f'{e:08x}\tFUN_{e:08x}\t0\tDEFAULT\t{sum(hi-lo for lo,hi in pairs)}\t{ranges}\n'.encode())
    owner_input=header+b''.join(sorted(prior));result['owners_sha256']=sha(owner_input)
    result['original']=original_evidence(root,infos,intervals,sites)
    start='checks/startup.json';startup=unique_json(pinned(d.parent/start,idx['integrity'][start]));reviews={int(r['entry'],16) for r in startup['native_review'] if r['review_only']}|{0x694faa,0x4012b0,*reach.C}
    ctor={int(r['root'],16) for r in tsv(pinned(d.parent/'checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'))};need(len(ctor)==1301,'constructor root set')
    result['graph']=reach.prove(get('sites.tsv'),intervals,selected,blocks,sw,{'review':reviews,'constructors':ctor,'six_registrations':set(regs)})
    if a.post:
        p=a.post.resolve(); own=a.owners.resolve(); build=a.build.resolve();lift=a.lift.resolve();need(p==root/'runs'/NEW/'generated' and own==p.parent/'export/functions.tsv' and build==p.parent/'build' and lift==root/'tools/lift','wrong post physical roots')
        need(pinned(own,a.owners_sha)==owner_input,'owner table has an unapproved addition/edit')
        for k,h in idx['source_snapshot'].items():
            if k.startswith('tools/lift/') and k.endswith(('.hpp','.cpp')):pin_file(root/k,h)
        g=a.generator_sha or cat['inputs']['compiler'][GEN];pin_file(root/GEN,g)
        newcat=unique_json((p/'generated.json').read_bytes());need(newcat['inputs']['functions']==a.owners_sha and newcat['inputs']['compiler'][GEN]==g and newcat['inputs']['client']==IMAGE and newcat['inputs']['policy']==cat['inputs']['policy'] and newcat['inputs']['listing']==cat['inputs']['listing'],'wrong post inputs')
        consumer='tools/lift/whole/npos_cells.py';data=(root/consumer).read_bytes();need(newcat['inputs']['compiler'][consumer]==sha(data) and data.count(a.owners_sha.encode())==1 and sha(data.replace(a.owners_sha.encode(),W22.encode()))==cat['inputs']['compiler'][consumer],'consumer changed beyond exact owner seal')
        if selected:need(a.generator_sha is not None,'explicit changed generator seal required')
        if selected or g!=cat['inputs']['compiler'][GEN]:
            approved_key='runs/'+NEW+'/proposed.tsv';need(newcat['inputs']['compiler'][approved_key]==a.approved_sha,'active approval digest mismatch');pin_file(root/approved_key,a.approved_sha)
        need(newcat['files'].keys()==old.keys(),'generated file inventory changed');pin_file(p/'sites.tsv',expected_sites_sha);need(newcat['files']['sites.tsv']==expected_sites_sha,'post site seal')
        for fixed in ['gaps.tsv','switches.tsv','services.tsv','image_data.cpp','image_data.json','guest_command.hpp','vfs_bootstrap_catalog.hpp','observed_header_fields.hpp','unlisted.bin','sources.cmake']+[n for n in old if n.startswith('operations/')]:
            need(newcat['files'][fixed]==old[fixed],'post evidence or implementation changed');pin_file(p/fixed,old[fixed])
        psrc=pinned(p/'program.cpp',newcat['files']['program.cpp']);need(blockrows(psrc)==expected_blocks and edgerows(psrc)==expected_edges,'post source block/edge table drift');manifest=pinned(p/'link_symbols.txt',newcat['files']['link_symbols.txt']).splitlines();need(set(manifest)==new_names and len(manifest)==len(new_names),'post symbol drift')
        result['post']=host(p,build,False,idx,expected_blocks,expected_edges,new_names,stats,sw,roles,sites,src_ops,regs,page_recipe,slots);result['post_checked']=True
        for key in ('dispatch_gate','signed_vectors','bound_descriptors','guest_pages'):need(result['post'][key]==result['baseline'][key],'changed physical authority: '+key)
    return result


def main():
    p=argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    for k in ('root','baseline','approved','post','owners','build','lift'):p.add_argument('--'+k,type=Path,required=k in ('root','baseline','approved'))
    for k in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha','generator-sha'):p.add_argument('--'+k,required=k not in ('owners-sha','generator-sha'))
    a=p.parse_args();need(bool(a.post)==bool(a.owners)==bool(a.build)==bool(a.owners_sha),'post requires --owners --owners-sha --build');need(not a.post or a.lift,'post requires --lift');need(a.generator_sha is None or a.post,'generator pin requires post')
    print(json.dumps(run(a),indent=2,sort_keys=True))


if __name__=='__main__':main()
