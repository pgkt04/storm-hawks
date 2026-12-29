"""W42 independent physical projection verifier. Never executes a target or decodes an instruction."""
import argparse
import collections
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0,str(Path(__file__).resolve().parent))
from physical import Image, Coff, gate, need, symbols, table, prior_headers, pages
from retained import projection
import operands
import kernels

W40='sho-backward-methods-913311e';W41='sho-player-method-913311e';W42='sho-gap-methods-913311e'
W40S='b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d';W40C='096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66';W40I='83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356'
W41S='237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915';W41C='3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068';W41O='662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c'
W41I='6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb'
TRIAL='91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'; PACKETS='6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed';SEEDS='77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f';GUEST='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'; GAPS='2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
H=b'entry\tranges\n'; HS=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
HX=rb'0x(?:0|[1-9a-f][0-9a-f]*)'; OP=rb'op_[A-Z0-9_]+_[a-f0-9]{16}'

def digest(data): return hashlib.sha256(data).hexdigest()
def checked(p,want):
    with p.open('rb') as f: have=hashlib.file_digest(f,'sha256').hexdigest()
    need(have==want,f'digest mismatch {p}: {have}');return have

def jr(p):
    def strict(pairs):
        d=dict(pairs);need(len(d)==len(pairs),'duplicate JSON key');return d
    return json.loads(p.read_bytes(),object_pairs_hook=strict)

def rows_bytes(r): return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in r).encode()

def read_roster(raw,ok):
    need(raw.startswith(H) and raw.endswith(b'\n') and b'\r' not in raw,'proposal wire format')
    out={}; last=0
    for line in raw[len(H):].splitlines():
        e,r=line.split(b'\t');k=int(e,16)
        need(k in ok and k>last and e==hex(k).encode() and r==rows_bytes(ok[k]),'unapproved, unordered or inaccurate range')
        out[k]=ok[k];last=k
    return out

def trial(run,guest):
    for p,h in [('trial/index.json',TRIAL),('trial/packets.jsonl',PACKETS),('seeds.tsv',SEEDS)]:checked(run/p,h)
    idx=jr(run/'trial/index.json');need(idx['authorized'] is False and idx['rollback_verified'] is True and idx['image']==GUEST and idx['gaps']==GAPS,'trial integrity')
    pe=Image(guest,0x14c);need(pe.base==0x400000,'guest base');seeds={}
    with (run/'seeds.tsv').open() as f:
        need(next(f)=='entry\tlimit\tgap\tend\tcells\n','seed header')
        for line in f:
            e,lim,g,end,cells=line.rstrip().split('\t');e,lim,g,end=map(lambda x:int(x,16),(e,lim,g,end))
            need(e not in seeds and g<=e<lim<=end,'seed limits')
            for c in cells.split(','):
                va=int(c,16); need(any(lo<=va-pe.base<=hi-4 and pe.span(va-pe.base,4,nm)==struct.pack('<I',e) for nm,(lo,hi,_,_) in pe.secs.items() if nm in ('.rdata','.data')),'registration cell')
            seeds[e]=(g,lim)
    found=collections.defaultdict(list);pc_seen=set()
    with (run/'trial/packets.jsonl').open('rb') as f:
        for l in f:
            e,row,sel,raw=json.loads(l);pc,n,mn,ops=row
            need(e in seeds and len(bytes.fromhex(raw))==n and pe.span(pc-pe.base,n,'.text')==bytes.fromhex(raw),'trial PE packet bytes')
            need(pc not in pc_seen,'duplicate packet pc');pc_seen.add(pc);found[e].append(row)
    ok={};holds={}
    for e,rs in found.items():
        info=idx['bodies'][hex(e)];r=[]
        for pc,n,_,_ in rs:
            if r and r[-1][1]==pc:r[-1][1]=pc+n
            else:r.append([pc,pc+n])
        g,lim=seeds[e]
        if not(info['complete'] is True and info['contained'] is True and e==r[0][0] and r==info['ranges'] and all(g<=a<b<=lim for a,b in r)):
            holds[e]='incomplete/outside signed gap component';continue
        ok[e]=r
    need(len(seeds)==len(found)==125 and len(pc_seen)==3789 and set(holds)=={0x721040},'trial census')
    return found,ok,holds

def program(raw):
    marker=b'static constinit const Block blocks[] = {\n'; begin,rest=raw.split(marker); blocks,rest=rest.split(b'\n};\nstatic constinit const std::array<CallEdge,');count,rest=rest.split(b'> edges{{\n'); edges,end=rest.split(b'\n}};\n');
    need(end==b'static constinit const Program client{0x694faa,blocks,edges};\nconst Program& program() { return client; }\n}\n','Program consumer')
    decl=begin.index(b'Transfer ');prefix=begin[:decl];decls=begin[decl:].splitlines();bs=[];es=[];prev=0
    for i,l in enumerate(blocks.splitlines()):
        m=re.fullmatch(rb'\{('+HX+rb'),('+HX+rb'),('+HX+rb'),&((?:fn|part|orphan)_[0-9a-f]{8})\},',l);need(m,'block descriptor grammar')
        lo,hi,ow=[int(x,16) for x in m.groups()[:3]];role='fn' if ow==lo else ('part' if ow else 'orphan');name=f'{role}_{lo:08x}';need(prev<=lo<hi and m[4]==name.encode() and decls[i]==b'Transfer '+m[4]+b'(Client&,u32);','block identity');prev=hi;bs.append((lo,hi,ow,name))
    need(len(bs)==len(decls),'extra declarations');last=0
    for l in edges.splitlines():
        m=re.fullmatch(rb'\{('+HX+rb'),('+HX+rb'),('+HX+rb')(?:,FrameAction::(open|close),([0-9]+),('+HX+rb'),('+HX+rb'))?\},',l);need(m,'edge record grammar');a,b,c=map(lambda x:int(x,16),m.groups()[:3]);need(last<a,'edge order');last=a
        ext=(0,0,0,0) if m[4] is None else (1 if m[4]==b'open' else 2,int(m[5]),int(m[6],16),int(m[7],16));es.append((a,b,c,*ext))
    need(len(es)==int(count),'edge count');return prefix,bs,es

def extra_blocks(approved,rows):
    blocks=[]
    for e in approved:
        seg=[]
        for pc,n,_,_ in rows[e]:
            if not seg or seg[-1][1]!=pc or pc>>16!=seg[-1][0]>>16 or seg[-1][2]==512:seg.append([pc,pc+n,1])
            else:seg[-1][1]=pc+n;seg[-1][2]+=1
        for lo,hi,_ in seg:blocks.append((lo,hi,e,f'{"fn" if e==lo else "part"}_{lo:08x}'))
    return blocks

def split_delta(before,after,allowed):
    # Projection of all prior site bytes, not just statuses named in a post ledger.
    added={}
    with before.open('rb') as b,after.open('rb') as a:
        need(next(a)==next(b)==HS,'site header')
        old=next(b,None); prev=-1
        for line in a:
            if line==old:
                prev=int(old.partition(b'\t')[0],16);old=next(b,None);continue
            fields=line.rstrip(b'\n').split(b'\t');need(len(fields)==8,'site columns');pc=int(fields[0],16)
            need(pc in allowed and pc>prev and (old is None or pc<int(old.split(b'\t',1)[0],16)),'changed predecessor row, unapproved or out-of-order addition')
            prev=pc;e,(v,n,mn,ops)=allowed[pc]; target=typed_target(ops)
            want=[hex(pc).encode(),str(n).encode(),str(len(ops)).encode(),hex(e).encode(),mn.encode()]
            need(fields[:5]==want and fields[6]==(hex(target).encode() if target is not None else b''),'post site not bound to trial row')
            kind=fields[5].decode();reason=fields[7].decode();need(kind in ('native','stop','call','branch','ret') and (kind=='stop')==bool(reason),'added host effect/handler or missing withdrawal')
            need(not(kind=='native' and (mn in ('CALL','RET','JMP') or any(op[0] in ('CALLIND','CALL','RETURN','BRANCHIND','BRANCH','CBRANCH') for op in ops))),'native escape from transfer guard')
            if kind in ('call','branch'):need(target is not None and ops[-1][0] in (('CALL',) if kind=='call' else ('BRANCH','CBRANCH')),'unbound direct transfer')
            if kind=='ret':need(mn=='RET' and ops[-1][0]=='RETURN','unbound return')
            added[pc]=(kind,target,reason)
        need(old is None and set(added)==set(allowed),'missing old or added site')
    return added

def typed_target(ops):
    if ops and ops[-1][0] in ('CALL','BRANCH','CBRANCH'):
        v=ops[-1][2];return v[0][1] if v and v[0][0]=='ram' else None
    return None


def forecast(base,approved,rows):
    owners={}; states={}; encoded={}; hazards=collections.defaultdict(set); calls=[]
    with (base/'functions.tsv').open('rb') as f:
        next(f)
        for l in f:
            fs=l.split(b'\t',4);owners[int(fs[0],16)]=(fs[1],fs[2])
    for e in approved:
        starts={r[0] for r in rows[e]}
        for pc,n,mn,ops in rows[e]:
            t=typed_target(ops);k='native';why=''; ctrl=[op[0] for op in ops if op[0] in ('CALL','RETURN','BRANCH','CBRANCH','CALLIND','BRANCHIND','CALLOTHER')]
            if ctrl and (len(ctrl)!=1 or ctrl[0]!=ops[-1][0]):hazards[e].add('compound control');k='held'
            elif ctrl==['CALL'] and mn=='CALL' and t is not None:
                if t not in owners:k='stop';why='call-unresolved-entry'
                elif owners[t][1]==b'1':k='stop';why='call-thunk'
                elif owners[t][0].startswith((b'Catch@',b'Filter@',b'Handler@',b'Unwind@')) or t in approved:k='held';hazards[e].add('nonordinary destination')
                elif pc+n not in starts:k='stop';why='call-unowned-resume'
                else:k='call';calls.append((e,pc,t,pc+n))
            elif ctrl==['RETURN'] and mn=='RET':k='ret'
            elif ctrl in (['BRANCH'],['CBRANCH']) and t in starts:k='branch'
            elif ctrl:k='held';hazards[e].add('indirect, unbound, external or nonordinary transfer')
            if k=='stop':hazards[e].add(why)
            if k=='native' and pc+n not in starts:hazards[e].add('open fallthrough')
            states[pc]=(k,t,why);encoded[pc]='\t'.join([hex(pc),str(n),str(len(ops)),hex(e),mn,k,hex(t) if t is not None else '',why]).encode()+b'\n'
    with (base/'sites.tsv').open('rb') as f:
        need(next(f)==HS,'predecessor site header');h=hashlib.sha256(HS);it=iter(sorted(encoded));nxt=next(it,None)
        for line in f:
            if nxt is not None:
                va=int(line.partition(b'\t')[0],16)
                while nxt is not None and nxt<va:h.update(encoded[nxt]);nxt=next(it,None)
                need(nxt!=va,'overlapping prior physical site')
            h.update(line)
            # Old explicit targets are address contacts even when the old site stops.
            target=line.rsplit(b'\t',2)[1]
            if target and (dest:=int(target,16)) in states:hazards[next(e for e,rr in approved.items() if any(a<=dest<b for a,b in rr))].add('old explicit target')
        while nxt is not None:h.update(encoded[nxt]);nxt=next(it,None)
    return states,sorted(calls),{hex(e):sorted(r) for e,r in hazards.items()},h.hexdigest()

def member_body(body,block,rows,added,entries,guest):
    lo,hi,e,nm=block;rs=[r for r in rows[e] if lo<=r[0]<hi];parts=body.splitlines();need(parts[:2]==[f'Transfer {nm}([[maybe_unused]] Client& m,u32 pc) {{'.encode(),b'switch(pc) {'],'member signature')
    need(parts[-3:]==[b'default: return stop(pc,"dispatch","unaligned instruction");',b'}',b'}'],'unaligned default missing or changed')
    j=2;callees=[]; edge=[];words=collections.defaultdict(set)
    for pc,n,mn,ops in rs:
        k,t,r=added[pc]; hx=hex(pc); c=parts[j:j+3];j+=3
        need(c[:2]==[f'case {hx}:'.encode(),f'// guest {hx} size={n} ops={len(ops)} kind={k}'.encode()],'member case/owner/status')
        stmt=c[2]; token=mn.replace('.','_').encode();op=rb'(op_'+re.escape(token)+rb'_[a-f0-9]{16})\(m,'+hx.encode()+rb'(?:,0x[0-9a-f]+u(?:ll)?)*\)'
        if k=='native':
            m=re.fullmatch(op+rb';',stmt);need(m,'unexpected native statement');name=m[1].decode();callees.append(name);words[name].add(n)
        elif k=='stop':
            before,sep,after=stmt.partition(b'; // ');need(before==f'return stop({hx},{json.dumps(mn)},{json.dumps(r)})'.encode() and sep and json.loads(after)==ops,'unbound refusal');callees.append('stop')
        elif k=='ret':
            raw=guest[pc-0x400000:pc+n-0x400000];need((raw==b'\xc3' or (n==3 and raw[0]==0xc2)) and stmt==f'return ret(m,{hx},{n},{int.from_bytes(raw[1:],"little")});'.encode(),'ret literal/control descriptor');callees.append('ret')
        elif k=='call':
            need(t in entries and pc+n in added and stmt==f'return call(m,{e:#x},{hx},{t:#x},{pc+n:#x});'.encode(),'ordinary call boundary');callees.append('call');edge.append((pc,t,pc+n,0,0,0,0))
        else:
            need(t in {row[0] for row in rows[e]},'outgoing direct branch not approved')
            m=re.fullmatch(re.escape(f'return branch({e:#x},{t:#x},{pc+n:#x},'.encode())+op+rb'\);',stmt);need(m,'direct branch destination or policy changed');name=m[1].decode();callees.extend([name,'branch']);words[name].add(n)
    if added[rs[-1][0]][0]=='native':
        need(parts[j]==f'return {{{e:#x},{hi:#x}}};'.encode() and any(r[0]==hi for r in rows[e]),'fallthrough to unowned instruction');j+=1
    need(j==len(parts)-3,'extra case, statement or default');callees.append('stop');return callees,edge,words

MEMBER=re.compile(rb'^Transfer ((?:fn|orphan|part)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\n.*?^\}\n\}\n',re.M|re.S)
DECL=re.compile(rb'^(?:void|bool) ('+OP+rb')\(Client& m,u32 pc(?:,Word p[0-9]+)*\);\n',re.M)
LABEL=re.compile(rb'// [A-Za-z0-9_.:@?$-]+ \(entry 0x[0-9a-f]+\)\n$')

def peel_band(raw,extra,contents):
    # Preserve old file byte for byte after deleting the exact new declaration/member grammar.
    keep=[];pos=0; d={}; used=set()
    for m in MEMBER.finditer(raw):
        nm=m[1].decode()
        if nm not in extra:continue
        p=m.start();lab=LABEL.search(raw,max(0,p-1024),p);need(lab and nm not in contents,'member label missing/duplicate')
        keep.append(raw[pos:lab.start()]);pos=m.end();contents[nm]=m[0]
    keep.append(raw[pos:]); b=b''.join(keep)
    for m in DECL.finditer(b):
        need(m[1] not in d,'duplicate forward declaration');d[m[1]]=m[0]
    return DECL.sub(b'',b),d

def authority(root,baseline,bc,pcat,lift,o):
    old=bc['inputs'];new=pcat['inputs'];need(set(new)==set(old) and new['listing']==old['listing'] and pcat['space']==bc['space'],'changed original listing/space')
    moved={'export/indexed/sho.text.jsonl.gz.tsv','export/indexed/sho.text.jsonl.gz.widths','export/indexed/index.json','output/DataImport/receipt.json','output/ImportStubs/sites.tsv','output/TlsShape/operands.tsv'}
    prefix='runs/'+baseline.parent.name+'/';w42='runs/'+W42+'/';comp=dict(old['compiler'])
    for s in moved:comp[w42+s]=comp.pop(prefix+s);checked(root/w42/s,comp[w42+s])
    nkey='tools/lift/whole/npos_cells.py';npos=(lift/'whole/npos_cells.py').read_bytes();oldsha=old['functions'].encode();newsha=o.owners_sha.encode();need(npos.count(newsha)==1 and digest(npos.replace(newsha,oldsha))==comp[nkey],'npos producer changed beyond exact owner identity');comp[nkey]=digest(npos)
    comp['tools/lift/gap_packets.py']=o.producer_sha;comp['tools/lift/whole/generate.py']=o.generator_sha
    for name,h in {'proposed.tsv':o.approved_sha,'seeds.tsv':SEEDS,'trial/index.json':TRIAL,'trial/packets.jsonl':PACKETS}.items():checked(root/w42/name,h);comp[w42+name]=h
    for name in ('checks/preflight.json','checks/verified-owners.json'):
        h=new['compiler'][w42+name];checked(root/w42/name,h);comp[w42+name]=h
    need(new['compiler']==comp,'extra, lost or changed producer/grant input')

def check_owners(path,sha,base,approved):
    checked(path,sha); lines=path.read_bytes().splitlines();old=base.read_bytes().splitlines();need(lines[0]==old[0],'owner header')
    z={};kept=[];last=0
    for l in lines[1:]:
        a,name,th,src,sz,rr=l.split(b'\t');k=int(a,16);need(k>last,'owner order');last=k
        if k not in approved:kept.append(l);continue
        need(a==f'{k:08x}'.encode() and name==f'FUN_{k:08x}'.encode() and th==b'0' and src==b'DEFAULT' and int(sz)==sum(b-a for a,b in approved[k]) and rr==rows_bytes(approved[k]),'new owner metadata');z[k]=name
    need(kept==old[1:] and set(z)==set(approved),'prior owners changed');return z

def check_sites_metadata(post,base,approved,added,rows):
    old=(base/'functions.tsv').read_bytes().splitlines();raw=(post/'functions.tsv').read_bytes().splitlines();kept=[raw[0]];seen=set()
    for l in raw[1:]:
        fields=l.split(b'\t');e=int(fields[0],16)
        if e not in approved:kept.append(l);continue
        need(e not in seen and fields[5]==rows_bytes(approved[e]) and list(map(int,fields[6:]))==[len(rows[e]),sum(len(r[3]) for r in rows[e]),sum(added[r[0]][0]=='stop' for r in rows[e])],'per-owner added totals');seen.add(e)
    need(kept==old and seen==set(approved),'generated member totals changed')

def gap_data(gen,guest):
    need((gen/'gaps.tsv').open('rb').readline()==b'start\tend_exclusive\tbytes\tsha256\n','gap header');ranges=[];pos=0
    with (gen/'gaps.tsv').open('rb') as f,(gen/'unlisted.bin').open('rb') as b:
        next(f)
        for r in f:
            x,y,n,d=r.rstrip(b'\n').split(b'\t');lo,hi=int(x,16),int(y,16);need(pos<=lo<hi and int(n)==hi-lo,'invalid held range');pos=hi
            z=guest[lo-0x400000:hi-0x400000];need(digest(z).encode()==d,'gap source identity');ranges.append((lo,hi));
            need(b.read(hi-lo)==z,'unlisted byte projection')
        need(b.read(1)==b'','extra held bytes');return ranges

def subtract(before,blocks):
    cuts=iter(sorted((a,b) for a,b,_,_ in blocks)); c=next(cuts,None);out=[]
    for a,b in before:
        while c and c[0]<b:
            x,y=c;need(a<=x<y<=b,'selected bytes not entirely inactive');
            if a<x:out.append((a,x))
            a=y;c=next(cuts,None)
        if a<b:out.append((a,b))
    need(c is None,'unmatched selection');return out

def resolve(root,path):return (root/path).resolve()

def run(o):
    root=o.root.resolve();baseline=resolve(root,o.baseline); run=baseline.parent; a=run.name
    need(a in (W40,W41) and baseline==root/'runs'/a/'generated','unexpected baseline directory')
    if a==W40:need((o.baseline_sha,o.baseline_catalog_sha,o.baseline_index_sha)==(W40S,W40C,W40I),'baseline not pinned W40')
    else:need((o.baseline_sha,o.baseline_catalog_sha,o.baseline_index_sha)==(W41S,W41C,W41I),'baseline not sealed W41 sites/catalog/index')
    checked(run/'INDEX.json',o.baseline_index_sha);idx=jr(run/'INDEX.json');checked(baseline/'generated.json',o.baseline_catalog_sha);bc=jr(baseline/'generated.json');checked(baseline/'sites.tsv',o.baseline_sha)
    for k,h in [('generated/generated.json',o.baseline_catalog_sha),('generated/sites.tsv',o.baseline_sha)]:need(idx['integrity'][k]==h,'index/catalog closure')
    checked(run/'export/functions.tsv',bc['inputs']['functions']);need(bc['files']['gaps.tsv']==GAPS and bc['files']['sites.tsv']==o.baseline_sha,'catalog predecessor')
    if a==W41:need(bc['inputs']['functions']==W41O,'wrong W41 owner digest')
    for k,h in bc['files'].items():
        need(not Path(k).is_absolute() and '..' not in Path(k).parts,'bad catalog path');checked(baseline/k,h)
    guestpath=root/'Storm Hawks Sky Race/dev/game/sho.exe';checked(guestpath,GUEST);guest=guestpath.read_bytes();rows,ok,hold=trial(root/'runs'/W42,guest)
    approved_path=resolve(root,o.approved);checked(approved_path,o.approved_sha);approved=read_roster(approved_path.read_bytes(),ok); expected=extra_blocks(approved,rows)
    oldgap=gap_data(baseline,guest);newgap=subtract(oldgap,expected)
    prefix,bs,es=program((baseline/'program.cpp').read_bytes());build=run/'build';ex=build/'skyrace-offline.exe';mp=build/'skyrace-offline.map';checked(ex,idx['link']['sha256']);checked(mp,idx['integrity']['build/skyrace-offline.map']);s,ms,sections=symbols(mp);pe=Image(ex.read_bytes());table(pe,s,ms,bs,es);g=gate(pe,s);imports=pe.imports();need(imports==idx['link']['imports'],'baseline host imports differ from signed review')
    entries={x[0] for x in bs if x[0]==x[2]};need(not entries.intersection(approved),'prior member selected')
    out={'mode':'pre','predecessor':a,'baseline_sites_sha256':o.baseline_sha,'baseline_catalog_sha256':o.baseline_catalog_sha,'baseline_index_sha256':o.baseline_index_sha,'approved_sha256':o.approved_sha,'held':{hex(k):v for k,v in hold.items()},'complete_physical_candidates':len(ok),'approved_entries':list(map(hex,approved)),'predecessor_link_sha256':idx['link']['sha256'],'prior_blocks':len(bs),'prior_edges':len(es),'prior_frame_edges':sum(v[3]!=0 for v in es),'host_import_symbols':sum(map(len,imports.values())),'gate_sha256':digest(g),'added_packet_rows':sum(len(rows[e]) for e in approved),'added_blocks':len(expected),'old_gap_count':len(oldgap),'expected_gap_count':len(newgap),'permission':False}
    states,ordinary,hazards,projected=forecast(baseline,approved,rows);out.update(typed_status_ceiling=dict(collections.Counter(k for k,t,w in states.values())),ordinary_triples=len(ordinary),policy_holds=hazards,projected_sites_sha256=None if hazards else projected)
    out['predecessor_kinds']=jr(baseline/'program.json')['kinds'];out['predecessor_services_sha256']=bc['files']['services.tsv']
    heads=prior_headers(pe,ms,build,sections,baseline);out['prior_dense_selector_templates']=len(heads)
    gi=Image(guest,0x14c);pginfo=jr(baseline/'image_data.json');out['embedded_pages']=pages(pe,gi,pginfo,s);oldpe=pe;oldms=ms;oldsec=sections
    storage_count=prefix.count(b'Service::');need(storage_count>0,'missing storage policy');stored=pe.span(s['whole::storage_rules()::rules'],12*storage_count,'.rdata')
    if not o.post:return out
    post=resolve(root,o.post);pbuild=resolve(root,o.build);lift=resolve(root,o.lift);need(post==root/'runs'/W42/'generated' and pbuild==post.parent/'build','unexpected post paths')
    checked(lift/'whole/generate.py',o.generator_sha);checked(lift/'gap_packets.py',o.producer_sha);powners=resolve(root,o.owners);owner_names=check_owners(powners,o.owners_sha,run/'export/functions.tsv',approved);pcat=jr(post/'generated.json');need(set(pcat['files'])==set(bc['files']),'new/unreported generated file')
    pin=pcat['inputs'];need(pin['functions']==o.owners_sha and pin['client']==GUEST and pin['policy']==bc['inputs']['policy'],'post authority change');need(pin['compiler'].get('tools/lift/whole/generate.py')==o.generator_sha and pin['compiler'].get('tools/lift/gap_packets.py')==o.producer_sha,'producer absent from actual catalog')
    authority(root,baseline,bc,pcat,lift,o)
    for name,h in pcat['files'].items():checked(post/name,h)
    variable={'sites.tsv','functions.tsv','gaps.tsv','unlisted.bin','generated.json','program.cpp','program.json','link_symbols.txt'};newbands={f'bands/{lo&~65535:08x}.cpp' for lo,_,_,_ in expected}
    for name,h in bc['files'].items():
        if name not in variable and name not in newbands:need(h==pcat['files'][name],'changed prior source, kernel or guard '+name)
    active={r[0]:(e,r) for e in approved for r in rows[e]}; added=split_delta(baseline/'sites.tsv',post/'sites.tsv',active);check_sites_metadata(post,baseline,approved,added,rows)
    need(not hazards and states==added and pcat['files']['sites.tsv']==projected,'new case status or old withdrawal differs from independent preprojection')
    need(gap_data(post,guest)==newgap,'post gap projection'); pp,pb,ep=program((post/'program.cpp').read_bytes());need(pp==prefix and pb==sorted(bs+expected),'physical dispatch plan changed')
    nblock={b[3]:b for b in expected}; bodies={}; calls={};delta=[];uses=collections.defaultdict(set)
    for rel in newbands:
        pp1,d1=peel_band((baseline/rel).read_bytes(),{},{}); pp2,d2=peel_band((post/rel).read_bytes(),nblock,bodies)
        need(pp1==pp2 and all(d2.get(k)==v for k,v in d1.items()),'old member cases, guards or surrounding source changed');
        for k in d2.keys()-d1.keys():need(any(k+b'(' in src for src in bodies.values()),'orphan member declaration')
    need(set(bodies)==set(nblock),'missing member definitions')
    for name,block in nblock.items():
        cs,ed,ws=member_body(bodies[name],block,rows,added,entries,guest);calls[name]=cs;delta.extend(ed)
        for k,sz in ws.items():uses[k].update(sz)
    need(ep==sorted(es+delta),'extra or lost ordinary/frame edges');newops=0
    syms=(post/'link_symbols.txt').read_text().splitlines();pr=(baseline/'link_symbols.txt').read_text().splitlines();extras=set(nblock);need(set(uses)<=set(pr) and [x for x in syms if x not in extras]==pr,'new helper or changed prior emitted symbol projection');need(set(syms)==set(pr)|extras and len(syms)==len(set(syms)),'added symbol roster')
    sp,ms,sec=symbols(pbuild/'skyrace-offline.map');pe=Image((pbuild/'skyrace-offline.exe').read_bytes());table(pe,sp,ms,pb,ep);need(gate(pe,sp)==g and pe.imports()==imports,'physical guard or host import change');ends=pe.unwind();reports={}
    need(pages(pe,gi,pginfo,sp)==out['embedded_pages'] and pe.span(sp['whole::storage_rules()::rules'],len(stored),'.rdata')==stored,'prior physical guest pages or storage effects changed')
    out['retained_physical']=projection(build,pbuild,oldpe,pe,oldsec,sec,oldms,ms)
    out['unchanged_kernels_runtime']=kernels.compare(build,pbuild,oldpe,pe)
    unchanged={p:h for p,h in idx['source_snapshot'].items() if p.startswith('tools/lift/') and Path(p).suffix in ('.cpp','.hpp')}
    for path,h in unchanged.items():checked(lift/Path(path).relative_to('tools/lift'),h)
    out['unchanged_runtime_sources']=len(unchanged)
    operand_requests=[]
    for rel in sorted(newbands):
        cof=Coff(pbuild,sec,Path(rel).name+'.obj',pe)
        for name,block in nblock.items():
            lo,hi,e,_=block
            if f'bands/{lo&~65535:08x}.cpp'!=rel:continue
            start=ms[name];need(start in ends,'member is not bounded by physical unwind metadata');end=ends[start];refs,places=cof.prove(name,start,end,sp,calls[name]);cases=[(r[0],2 if added[r[0]][0]=='branch' else 1) for r in rows[e] if lo<=r[0]<hi];count,targets,lits,dest=cof.constants(refs,cases,start,end,places,heads)
            operand_requests.extend(operands.requests(bodies[name],dest,pe,places,added))
            want_lit={'dispatch','unaligned instruction'}|{s for r in rows[e] if lo<=r[0]<hi and added[r[0]][0]=='stop' for s in (r[2],added[r[0]][2])};need(set(lits)==want_lit,'unexpected member literal/default')
            reports[name]={'rva':hex(start),'end_rva':hex(end),'cases':sum(lo<=r[0]<hi for r in rows[e]),'ordered_external_relocations':len(calls[name]),'jump_vectors':count,'vector_destinations':targets,'default_read_back':True}
    receipts=operands.witnesses(oldpe,oldms,oldsec,build,baseline,operand_requests);out['old_operand_receipts']={hex(k):hex(v) for k,v in sorted(receipts.items())}
    out.update(mode='post',new_edges=len(delta),member_readback=reports,new_operation_bodies=newops,status_counts=dict(collections.Counter(v[0] for v in added.values())),new_withdrawals={hex(k):v[2] for k,v in added.items() if v[0]=='stop'},old_site_rows_byte_identical=True,services_sha256=bc['files']['services.tsv'],post_sites_sha256=pcat['files']['sites.tsv']);return out

def main():
    a=argparse.ArgumentParser(description=__doc__)
    for key in ['root','baseline','approved','post','owners','build','lift']:a.add_argument('--'+key,type=Path,required=key in ('root','baseline','approved'))
    for key in ['baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha','generator-sha','producer-sha']:a.add_argument('--'+key,required=key.startswith(('baseline','approved')))
    o=a.parse_args();need(not o.post or all((o.owners,o.build,o.lift,o.owners_sha,o.generator_sha,o.producer_sha)),'post requires signed owner roster, physical build and both producers');print(json.dumps(run(o),indent=2))
if __name__=='__main__':main()
