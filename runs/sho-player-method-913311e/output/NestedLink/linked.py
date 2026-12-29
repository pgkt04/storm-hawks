"""Static W41 linked-record differential. Never loads, starts or interprets a guest or linked image."""
import argparse, bisect, csv, hashlib, io, json, re, struct, sys
from collections import Counter
from pathlib import Path
HERE=Path(__file__).resolve().parent
# Only locally reviewed standalone static Python helpers, with immutable digests.
for name,h in {'physical.py':'82b85480befd62ffda71e5fafefbf09689e0de1a7752f95728b1c9dc0abd1c95','w40_records.py':'3f2048d0cc77a2b18d521f1f4aeeea97d797cef9f0016da39d1637b35ffff923'}.items():
    if hashlib.sha256((HERE/name).read_bytes()).hexdigest()!=h: raise ValueError('unreviewed static helper '+name)
sys.path.insert(0,str(HERE))
import physical as ph
from physical import need, u32, i32, word, rel
from w40_records import blockrows, edgerows, pinned, pin_file, unique_json, tsv, arm_checks, SITES, CAT, INDEX, W22, IMAGE, HEADER, GEN, OLD, NEW as W40, sha
from immutable import fixed_bodies
from aliases import CELLS,observe
NEW='sho-player-method-913311e'
ENTRY,LOW,HIGH=0x43d430,0x43d3b0,0x43d439
HELD,HLOW,HHIGH=0x44ff10,0x44fe20,0x44ff19
REG={0x88f750:ENTRY,0x890070:HELD}
EXPECTED=b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
OWNROW=b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438\n'
PREV_OWNER='fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
PREV_SITES='b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'
W40_SEAL=('096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66','83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356')
# Independently projected from signed W40 inputs, never taken from a post image. See w40-peer.json.
ONE_FILES={'bands/00430000.cpp':'6b702c88b9749333f24cd587691ae242bc63417f7104128291db6c864df8966d','functions.tsv':'0257cae3d9c64524d03e773df5873b55e736785944436d7b3e54a09c4ab8c732','link_symbols.txt':'1571878acb9717c7ce887cc6316120f559b2306caefe3993129385c76eed7d6e','program.cpp':'d5ee4566fe8fe3983f8595f5ae714fe94b5d178f536b8ef8126ea90c33157a14','program.json':'b62d217c38de0eddaf5ea03e4a6fa42035614e522993f8d17ad88fda777d9ee2','sites.tsv':'237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915'}

def selected(raw):
    need(raw in (HEADER,HEADER+EXPECTED),'noncanonical proposal, held control or additional row');return raw!=HEADER

def owner_change(b,yes):
    header,*rows=b.splitlines(keepends=True);need(all(r[:8]!=b'0043d430' for r in rows) and rows==sorted(rows),'wrong baseline owners');return header+b''.join(sorted(rows+[OWNROW]) if yes else rows)

def baseline(a):
    root=a.root.resolve();d=a.baseline.resolve();w=d.parent.name;need(root==Path.cwd().resolve(),'run from the repository root')
    need(d==root/'runs'/w/'generated' and w in (OLD,W40),'wrong baseline identity')
    need(not a.post or w==W40,'W38 may forecast only; sealed W40 is the only physical post precursor')
    if w==OLD: expect=(SITES,CAT,INDEX,W22)
    else:
        need(W40_SEAL,'W40 physical/index not externally sealed');expect=(PREV_SITES,*W40_SEAL,PREV_OWNER)
    need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==expect[:3],'unapproved baseline digest tuple')
    idx=unique_json(pinned(d.parent/'INDEX.json',expect[2]));cat=unique_json(pinned(d/'generated.json',expect[1]));need(cat['files']['sites.tsv']==expect[0] and idx['input_sha256']==cat['inputs']['client']==IMAGE and cat['inputs']['functions']==expect[3],'crossed catalog/index/owners')
    need(idx['integrity']['generated/generated.json']==expect[1] and idx['integrity']['generated/sites.tsv']==expect[0] and not idx['live_clearance'] and not idx['observed_gameplay'],'index and source inventory do not bind')
    if w==W40:need(idx['link']['sha256']=='281c73e54658bd9aeb35c4a8e218c3a3b74a1e25d4cb1dec1542bdd36e5ff5df','W40 link seal')
    return root,d,w,idx,cat,expect[3]

def projection(raw,blocks,edges,yes,services,enum,sw):
    cells={r[0]:r for r in blocks};need(cells[LOW]==(LOW,HIGH,0,b'orphan_0043d3b0') and cells[HLOW][2:]==(0,b'orphan_0044fe20') and cells[HLOW][1]==HHIGH and all(r not in cells for r in (ENTRY,HELD)),'signed orphan boundaries')
    outblocks=list(blocks)
    if yes:
        j=blocks.index(cells[LOW]);outblocks[j:j+1]=[(LOW,ENTRY,ENTRY,b'part_0043d3b0'),(ENTRY,HIGH,ENTRY,b'fn_0043d430')]
    lowlist=[r[0] for r in blocks];bi=0;roles={};postroles={};seeds={};arrivals=[];extra=[];h=hashlib.sha256();last=0;rd=io.BytesIO(raw);hdr=rd.readline();need(hdr==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','wrong ledger schema');p=len(hdr)
    witness={0x687338}|{a for v,w in CELLS.values() for a in (w,v+0x400000,v+0x40000c)};wr={}
    while line:=rd.readline():
        v,sz,ops,own,m,k,t,why=line[:-1].split(b'\t');pc=int(v,16);n=int(sz);target=int(t,16) if t else 0
        if bi+1<len(lowlist) and pc>=lowlist[bi+1]:bi+=1
        lo,hi,o,_=blocks[bi];need(lo<=pc<pc+n<=hi and (int(own,16) if own else 0)==o,'bad block/site relation');inbody=lo==LOW;role=None;k2=k;w2=why
        if k==b'stop':role=(b'stop',m,why)
        elif k in (b'call',b'initializer'):role=(b'call' if k==b'call' else b'initialize_c',target,pc+n)
        elif k==b'branch':
            z=bisect.bisect_right(lowlist,target)-1;to=blocks[z][2] if z>=0 and target<blocks[z][1] else 0;role=(b'branch',to,target,pc+n)
        elif k==b'service':role=(b'local_call',enum.index(services[pc]))
        elif k==b'data':role=(b'load_command_cell' if pc==0x694de2 else b'load_npos_cell',None)
        elif k in (b'bind',b'invoke'):role=(b'text_calls::'+k,o)
        elif k==b'switch':need(pc in sw,'missing switch');role=(b'switch',o)
        if LOW<=target<HIGH:
            need(inbody and k==b'branch' and target<ENTRY,'foreign or unexpected entry');arrivals.append((pc,target))
        if role:roles[pc]=role
        if pc in witness:wr[pc]=(o,m,k,target,why)
        if inbody and yes:
            if k==b'stop':
                need(why==b'call-unowned-resume' and m==b'CALL' and n==5 and pc+n<ENTRY and target in cells and cells[target][2]==target and cells[target][3]==f'fn_{target:08x}'.encode(),'unapproved transfer in candidate');k2,w2=b'call',b'';role=(b'call',target,pc+n);extra.append((pc,target,pc+n,0,0,0,0))
            elif k==b'branch':need(LOW<=target<ENTRY,'candidate branch escapes');role=(b'branch',ENTRY,target,pc+n)
            else:need(k in (b'native',b'ret'),'unexpected player case kind')
            h.update(memoryview(raw)[last:p]);h.update(b'\t'.join((v,sz,ops,hex(ENTRY).encode(),m,k2,t,w2))+b'\n');last=p+len(line)
        if role:postroles[pc]=role
        if lo in (LOW,HLOW) or lo in REG:seeds[pc]=(n,m,k,k2,target,why,ENTRY if inbody else (HELD if lo==HLOW else o),lo)
        p+=len(line)
    h.update(memoryview(raw)[last:]);need([(p,t) for p,t in arrivals if t==LOW]==[(ENTRY+4,LOW)] and len([p for p in seeds if LOW<=p<HIGH])==48 and not any(LOW<=t<HIGH for ts in sw.values() for t in ts),'unproven self-JMP/domain')
    need([(p,r[:6]) for p,r in seeds.items() if HLOW<=p<HHIGH and r[5]==b'not-near-direct-call']==[(p,(2,b'CALL',b'stop',b'stop',0,b'not-near-direct-call')) for p in (0x44fe97,0x44feb1)],'held indirect role changed')
    need(len(extra)==(7 if yes else 0) and all(not (LOW<=r[1]<HIGH or HLOW<=r[1]<HHIGH) for r in edges+extra),'unexpected call delta or incoming edge')
    need(wr.keys()==witness,'missing fossil source or hold witness');return outblocks,sorted(edges+extra),roles,postroles,seeds,h.hexdigest(),extra,arrivals,wr

def physical(d,build,idx,stats,blocks,edges,names,sw,roles,sites,ops,post):
    b=(build/'skyrace-offline.exe').read_bytes();mp=(build/'skyrace-offline.map').read_bytes();hs,ms=sha(b),sha(mp)
    if not post:need(hs==idx['link']['sha256'] and ms==idx['integrity']['build/skyrace-offline.map'],'unsealed physical predecessor')
    im=ph.Image(b,idx['link']['imports']);sy,tm=ph.symbols(im,mp,d,names,stats['sources'],sw);ph.tables(im,sy,int(stats['entry'],16),blocks,edges)
    counts,issued=ph.global_roles(im,sy,tm,blocks,roles);sel,arms=arm_checks(im,sy,blocks,sites,ops,REG,post)
    r={'image':hs,'map':ms,'program_rva':hex(sy[b'program']),'client_rva':hex(sy[b'client']),'blocks_rva':hex(sy[b'blocks']),'edges_rva':hex(sy[b'edges']),'blocks':len(blocks),'edges':len(edges),'frame_actions':sum(bool(e[3]) for e in edges),'roles':counts,'issued':issued,'dispatch':ph.gate(im,sy),'frozen':ph.frozen_tables(im,sy,tm,sw,roles),'case_domains':sel,'arms':[(hex(p),hex(v),h) for p,v,h in arms]}
    return r,(im,mp,sy)

def exact_arms(pair,blocks,site,ops,post):
    im,mp,sy=pair;b=im.b;out={}
    for lo,hi,owner,name in blocks:
        if not (LOW<=lo<HIGH):continue
        labels=[p for p in site if lo<=p<hi];va=sy[name];arms,default,client,fall=ph.selector(im,va,labels);ast=im.at(va,8,b'.text');frame=int.from_bytes(b[ast+3:ast+(4 if b[ast+1]==0x83 else 7)],'little');ep=default+len(fall)+19;epat=im.at(ep,1,b'.text');stop=im.ends[va]-im.shift;exitbytes=b[epat:stop];exitm=re.fullmatch(rb'\x48\x8b(?:\x44\x24(.)|\x84\x24(.{4}))\x48(?:\x83\xc4(.)|\x81\xc4(.{4}))\xc3',exitbytes,re.S);need(exitm and int.from_bytes(exitm[3] or exitm[4],'little')==frame,'bad common terminal');store=b'\x48\x89'+exitbytes[2:5 if exitm[1] else 8];slot=int.from_bytes(exitm[1] or exitm[2],'little');need(slot==frame-8 and client!=store,'return spill collision')
        for (pc,start),end in zip(arms.items(),list(arms.values())[1:]+[default]):
            n,m,k0,k1,t,why,_,_=site[pc];k=k1 if post else k0;left=start-im.shift;right=end-im.shift;cursor=left;record=[]
            if k in (b'native',b'branch',b'ret'):
                prefix=client+b'\xba'+word(pc);need(b.startswith(prefix,cursor),'arm does not start with same argument inputs');cursor+=len(prefix);sym=b'ret' if k==b'ret' else ops[pc];hits=list(ph.targets(b,cursor,right,im.shift,{sy[sym]:sym}));need(len(hits)==1,'operation incidence');oppos=hits[0][0];record.append(('operation',sym.decode(),b[cursor:oppos].hex()));cursor=oppos+5
                if k==b'branch':
                    args=(b'\xb9'+word(owner) if owner else b'\x31\xc9')+b'\xba'+word(t)+b'\x41\xb8'+word(pc+n);pred=b'\x41\x88\xc1'+(b'' if owner else b'\x31\xc0')+b'\x41\x80\xe1\x01';need(b.startswith(pred+args,cursor),'changed branch operand/issuer');cursor+=len(pred+args);need(b[cursor]==0xe8 and rel(b,cursor+1,im.shift)==sy[b'branch'],'branch not dispatched');cursor+=5;record.append(('branch',hex(t),hex(pc+n)))
            elif k==b'stop':
                cursor+=19;need(b[left:left+5]==b'\xb9'+word(pc) and ph.stop_literal(im,cursor)==(m,why) and b[cursor]==0xe8 and rel(b,cursor+1,im.shift)==sy[b'stop'],'malformed refusal');cursor+=5;record.append(('stop',m.decode(),why.decode()))
            elif k==b'call':
                args=client+b'\xba'+word(owner)+b'\x41\xb8'+word(pc)+b'\x41\xb9'+word(t)+b'\xc7\x44\x24\x20'+word(pc+n);need(b.startswith(args,left),'call not sourced by exact arm/owner');cursor+=len(args);need(b[cursor]==0xe8 and rel(b,cursor+1,im.shift)==sy[b'call'],'wrong direct issuer');cursor+=5;record.append(('call',hex(t),hex(pc+n)))
            else:raise ValueError('unexpected player arm')
            if k in (b'ret',b'branch',b'call'):
                need(b.startswith(store,cursor),'detached terminal return slot');cursor+=len(store)
                if b[cursor]==0xeb:dest=cursor+im.shift+2+struct.unpack_from('<b',b,cursor+1)[0];cursor+=2
                else:need(b[cursor]==0xe9,'terminal redirect form');dest=rel(b,cursor+1,im.shift);cursor+=5
                need(dest==ep,'terminal not connected to unique common exit');record.append(('exit',))
            need(cursor==right,'unexpected residual arm bytes');out[pc]=record
    return out

def run(a):
    root,d,w,idx,cat,oh=baseline(a);yes=selected(pinned(a.approved,a.approved_sha));get=lambda n:pinned(d/n,cat['files'][n]);stats=unique_json(get('program.json'));program=get('program.cpp');blocks=blockrows(program);edges=edgerows(program);names=set(get('link_symbols.txt').splitlines());need({x[3] for x in blocks}=={n for n in names if not n.startswith(b'op_')},'generated symbol roots')
    sw={int(r['pc'],16):tuple(int(v,16) for v in r['targets'].split(',')) for r in tsv(get('switches.tsv'))};sv={int(r['va'],16):r['service'].encode() for r in tsv(get('services.tsv'))};k='tools/lift/whole/service.hpp';h=pinned(d.parent/'source'/k,idx['source_snapshot'][k]);enum=[v.strip() for v in h.split(b'enum class Service {')[1].split(b'};')[0].split(b',')]
    nb,ne,oroles,nroles,site,expected_sha,extra,arr,wr=projection(get('sites.tsv'),blocks,edges,yes,sv,enum,sw);need(oroles[0x694da1]==(b'stop',b'CALL',b'offline:crt.constructor_dispatch') and len(sw)==2 and sum(bool(r[3]) for r in edges)==16,'retained baseline holds');ops={}
    for band in {p>>16 for p in site}:
        s=get(f'bands/{band:04x}0000.cpp');
        for m in re.finditer(rb'^case (0x[0-9a-f]+):\n// guest [^\n]*\n([^\n]+)',s,re.M):
            p=int(m[1],16)
            if p in site and (f:=re.search(rb'\b(op_\w+)\(m,',m[2])):ops[p]=f[1]
    r,old=physical(d,d.parent/'build',idx,stats,blocks,edges,names,sw,oroles,site,ops,False);oa=exact_arms(old,blocks,site,ops,False);owner_path=root/'runs/sho-script-owners-913311e/export/functions.tsv' if w==OLD else d.parent/'export/functions.tsv';expected_owner=owner_change(pinned(owner_path,oh),yes)
    result={'analysis':'static literal and graph record evidence only; no executable authority','approved_sha':a.approved_sha,'selection':('player' if yes else None),'baseline':r,'projected_sites_sha':expected_sha,'projected_owners_sha':sha(expected_owner),'projected_edges':len(ne),'projected_blocks':len(nb),'projected_roles':dict(Counter(v[0].decode() for v in nroles.values())),'new_outgoing':[list(map(hex,x)) for x in extra],'all_incoming_explicit_branch':[list(map(hex,x)) for x in arr],'player_arm_templates':{hex(k):v for k,v in oa.items()},'post_checked':False,'actual_post_authority':False}
    w40=root/'runs'/W40;wi=unique_json(pinned(w40/'INDEX.json',W40_SEAL[1]));k='checks/post-link.json';prev=unique_json(pinned(w40/k,wi['integrity'][k]));result['original_observations']=observe(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE),wr,edges,oroles,nroles,site,prev['original'])
    if a.post:
        p=a.post.resolve();bd=a.build.resolve();lf=a.lift.resolve();identity=not yes and p==d;need((identity or w==W40 and p==root/'runs'/NEW/'generated') and bd==p.parent/'build' and lf==root/'tools/lift' and a.owners.resolve()==(owner_path if identity else p.parent/'export/functions.tsv'),'physical integration only on actual W40 (or signed empty identity control)')
        need(pinned(a.owners,a.owners_sha)==expected_owner,'unapproved owners delta');pin_file(p/'sites.tsv',expected_sha);pc=unique_json((p/'generated.json').read_bytes());g=a.generator_sha or cat['inputs']['compiler'][GEN];pin_file((d.parent/'source' if identity else root)/GEN,g)
        if identity:need(pc==cat and g==cat['inputs']['compiler'][GEN],'modified empty baseline control')
        fixed=cat['files']|(ONE_FILES if yes else {});need(pc.keys()==cat.keys() and pc['space']==cat['space'] and pc['inputs'].keys()==cat['inputs'].keys() and pc['files']==fixed and fixed['sites.tsv']==expected_sha,'catalog differs from exact physically corroborated source forecast');paths={f.relative_to(p).as_posix():f for f in p.rglob('*')};need(paths.keys()==fixed.keys()|{'generated.json','bands','operations'} and all(not q.is_symlink() and not getattr(q,'is_junction',lambda:False)() for q in paths.values()),'extra or aliased generated output')
        for f,h in fixed.items():pin_file(paths[f],h)
        need(pc['inputs']['functions']==a.owners_sha and pc['inputs']['compiler'][GEN]==g and pc['inputs']['client']==IMAGE and pc['inputs']['listing']==cat['inputs']['listing'] and pc['inputs']['policy']==cat['inputs']['policy'] and pc['files']['sites.tsv']==expected_sha,'source lineage')
        npos='tools/lift/whole/npos_cells.py'
        # Independently projected from the sealed W40 sources: only the two
        # validator owner constants and the sealer's added player_method.py path.
        audit_pins={} if identity else {
            'tools/lift/whole/check_local_services.py':'658465ce331810ed1d4265a2b3c12755135eebb3a7b4b17db2d0381a96f2a674',
            'tools/lift/whole/check_seals.py':'8d3982084b2bf37bc9f70cbf218aa3c87db6331b218923af8f22ed8fd9c2f91f',
            'tools/lift/whole/seal_snapshot.py':'e330296241475ee07c69215384e6074214f9d68ac64e0256937af58cc94099a4'}
        need(audit_pins.keys()<=idx['source_snapshot'].keys(),'missing predecessor validator')
        for k,h in idx['source_snapshot'].items():
            if k.startswith('tools/lift/') and k not in (GEN,npos):pin_file((d.parent/'source' if identity else root)/k,audit_pins.get(k,h))
        if not identity:
            old_npos=pinned(d.parent/'source'/npos,cat['inputs']['compiler'][npos]);new_npos=pinned(root/npos,pc['inputs']['compiler'][npos]);need(old_npos.count(oh.encode())==1 and new_npos==old_npos.replace(oh.encode(),a.owners_sha.encode()),'npos code/contract changed beyond one owner pin')
        ps=(p/'program.cpp').read_bytes();need(blockrows(ps)==nb and edgerows(ps)==ne,'wrong projected program graph');nn={r[3] for r in nb}|{n for n in names if n.startswith(b'op_')};nl=(p/'link_symbols.txt').read_bytes().splitlines();need(len(nl)==len(nn) and set(nl)==nn,'symbol drift')
        nr,new=physical(p,bd,idx,stats,nb,ne,nn,sw,nroles,site,ops,True);na=exact_arms(new,nb,site,ops,True)
        for k in ('dispatch','frozen','issued'):need(r[k]==nr[k],'changed immutable physical gate or table '+k)
        for pc,record in oa.items():
            projected=[('call',hex(site[pc][4]),hex(pc+site[pc][0])),('exit',)] if yes and site[pc][2]==b'stop' else record;need(projected==na[pc],f'changed bound arm operands at {pc:#x}')
        result['post']=nr;result['unchanged_generated']=fixed_bodies(d,old,p,new,names,yes);result['post_checked']=not identity;result['physical_identity_checked']=identity
    else:result['immutable_baseline']=fixed_bodies(d,old,d,old,names,False)
    return result

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('root','baseline','approved','post','owners','build','lift'):p.add_argument('--'+k,type=Path,required=k in ('root','baseline','approved'))
    for k in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha','generator-sha'):p.add_argument('--'+k,required=k not in ('owners-sha','generator-sha'))
    a=p.parse_args();need(len({bool(x) for x in (a.post,a.owners,a.build,a.lift,a.owners_sha)})==1 and (not a.generator_sha or a.post),'incomplete physical post arguments');print(json.dumps(run(a),sort_keys=True,indent=2))
if __name__=='__main__':main()
