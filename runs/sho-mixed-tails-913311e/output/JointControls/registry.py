"""Published registration, typed site contacts and metadata associations, static-only."""
from collections import Counter, defaultdict
from itertools import groupby
import io
import re
from model import *

ADDRESS=r'0x[0-9a-f]+'

def scan_sites(raw,rows,sites,selected,layer):
    # Parse the target column rather than scanning text for anything that looks like a pointer.
    domain={hex(pc).encode() for pc in selected}; seen=set(); incoming=[]; adjacent=[]
    near={hex(pc-i).encode() for pc in {r.entry for r in rows.values()} for i in range(1,16)}
    stream=io.BytesIO(raw); need(stream.readline()==text(SITE_FIELDS,[]),'site header')
    count=0
    for line in stream:
        count+=1; pc,n,nops,own,m,k,dst,why=line.rstrip(b'\n').split(b'\t'); inside=pc in domain
        if not (inside or dst in domain or pc in near):continue
        q=tuple(x.decode('ascii') for x in (pc,n,nops,own,m,k,dst,why)); p=int(pc,16)
        if inside:
            need(p in rows and p not in seen and q==sites[p],f'{layer} published site mismatch: {p:#x}'); seen.add(p)
        elif dst in domain:
            need(int(dst,16) in rows,'incoming interior target'); incoming.append(q)
        if not inside and hex(p+int(n)).encode() in domain:
            need(k not in (b'native',b'branch'),f'{layer} external syntactic fallthrough'); adjacent.append(q)
    return seen,incoming,adjacent,count

def flat_spans(rows):
    result=[]
    for r in rows.values():
        if r.source!='w42-listed':continue
        if result and result[-1][1]==r.pc:result[-1][1]+=r.size
        else:result.append([r.pc,r.pc+r.size])
    return result

def registrations(prog,info,syms,service,switches,cmake,selected,expected,table_storage=frozenset()):
    block_pattern=r'^\{('+ADDRESS+r'),('+ADDRESS+r'),('+ADDRESS+r'),&(\w+)\},$'
    edges_pattern=r'^\{('+ADDRESS+r'),('+ADDRESS+r'),('+ADDRESS+r')(,FrameAction::\w+,\d+,'+ADDRESS+','+ADDRESS+r')?\},$'
    blocks=re.findall(block_pattern,prog,re.M); edges=re.findall(edges_pattern,prog,re.M)
    need(len(blocks)==info['blocks'] and len(edges)==info['kinds']['call']+info['kinds']['initializer'],'descriptor grammar or count'); touched=[]; bytes_in=sorted(selected)
    for lo,hi,owner,sym in blocks:
        a,b,e=(int(s,16) for s in (lo,hi,owner)); it=bisect_right(bytes_in,a-1)
        need(sym in syms and e not in selected,'unresolved or newly owned block')
        if it<len(bytes_in) and bytes_in[it]<b:
            need(e==0 and sym==f'orphan_{a:08x}','owned or renamed orphan'); touched.append([a,b])
    need(touched==expected,'existing blocks differ from original listed spans')
    selected_symbols={s for s in syms if (q:=re.fullmatch(r'(?:orphan|fn|part)_([0-9a-f]{8})',s)) and int(q[1],16) in selected}
    need(selected_symbols=={f'orphan_{a:08x}' for a,b in expected},'new public review symbol')
    for a,b,c,ext in edges:
        need(all(int(v,16) not in selected for v in [a,b,c,*re.findall(ADDRESS,ext)]),'call or frame edge intersects selected bytes')
    rules=re.findall(r'^ +\{('+ADDRESS+r')u,('+ADDRESS+r')u,Service::\w+\},$',prog,re.M)
    need(rules and all(int(v,16) not in selected for v,_ in rules),'storage rule intersects selection')
    sv=list(records(service)); sw=list(records(switches)); need(len(sv)==info['kinds']['service'] and len(sw)==info['kinds']['switch'],'service/switch descriptor count')
    for q in sv:need(int(q['va'],16) not in selected,'service at a selected PC')
    for q in sw:
        base=int(q['table'],16); need(table_storage.isdisjoint(range(base,base+4*len(q['targets'].split(',')))),'registered table cell overlaps held table bytes')
        for field in ('pc','owner','cmp','ja','default','table','targets'):
            need(all(int(v,16) not in selected for v in q[field].split(',')),'published switch contact')
    cm='set(WHOLE_SOURCES\n'+''.join('  "${CMAKE_CURRENT_LIST_DIR}/'+s+'"\n' for s in info['sources'])+')\n'
    need(cmake==cm.encode() and all(re.fullmatch(r'(?:bands/[0-9a-f]{8}|operations/[0-9a-f]|program|image_data)\.cpp',s) for s in info['sources']),'unexpected CMake input')
    return dict(blocks=len(blocks),old_orphans=[[hex(x),hex(y)] for x,y in touched],edges=len(edges),frame_edges=sum(bool(x[-1]) for x in edges),storage_rules=len(rules),services=len(sv),switches=len(sw),sources=len(info['sources']),selected_edge_or_grant_contacts=0)

def published(gen,expected_cat,site_pin,rows,sites,selected,table_storage):
    cat=obj(read(gen/'generated.json',expected_cat)); files=cat['files']; require=['program.cpp','program.json','sources.cmake','link_symbols.txt','services.tsv','switches.tsv','sites.tsv']; need(cat['inputs']['client']==IMAGE and cat['inputs']['functions']==OWNERS and files['sites.tsv']==site_pin,'baseline source identity')
    vals={}; syms=None; info=None
    for f in require:vals[f]=read(gen/f,files[f]);
    info=obj(vals['program.json']); syms=set(vals['link_symbols.txt'].decode('ascii').splitlines()); need(info['image']==IMAGE and info['listing']==LISTING,'program identity')
    need(set(k for k in files if k.endswith('.cpp'))==set(info['sources']),'unlisted generated translation unit')
    report=registrations(vals['program.cpp'].decode('ascii'),info,syms,vals['services.tsv'],vals['switches.tsv'],vals['sources.cmake'],selected,flat_spans(rows),table_storage)
    seen,inc,adj,n=scan_sites(vals['sites.tsv'],rows,sites,selected,'published');need(n==info['instructions'] and seen=={p for p,r in rows.items() if r.source=='w42-listed'},'changed or missing previously generated case')
    need(all(q[4:6]==('JMP','stop') and q[3] and q[7]=='out-of-body-branch' for q in inc),'external ingress is not stopped')
    return report|{'original_site_count':len(seen),'incoming_stops':inc,'adjacent_predecessors':adj},cat

def old_views(runs,rows,sites,selected,old_packet,im):
    views={}; wrapper={}
    for wave,pin in OLD_MANIFESTS.items():
        d=runs/wave/'sources'; manifest=obj(read(d/'manifest.json',pin)); need(manifest['linked'] is False and manifest['runtime_authority'] is False and manifest['owners']==OWNERS,'prior detached authority')
        f={k:read(d/k,v) for k,v in manifest['files'].items()}; seen,inc,adj,n=scan_sites(f['sites.tsv'],rows,sites,selected,wave); need(n==manifest['rows'],'missing prior sites')
        loc={int(q['pc'],16):q for q in records(f['locations.tsv'])}; code=f['review.cpp'].decode('ascii').splitlines(); entry_count=Counter(loc[p]['entry'] for p in seen)
        for q in inc:
            p=int(q[0],16); dest=int(q[6],16); ent=int(loc[p]['entry'],16); line=int(loc[p]['line']); ori,record,raw=old_packet[p]
            need(ori==ent and raw==im.field(p,5) and raw[0]==0xe9 and record==[p,5,'JMP',[['BRANCH',None,[['ram',dest,4]]]]] and q[3:6]==('','JMP','branch') and q[7]=='','unexpected old wrapper record'); relative(Row(p,5,'JMP',[],ent,'',ori,raw,b''),dest)
            need(code[line-1]==f'case {p:#x}:' and re.fullmatch(rf'return branch\(0x0,{dest:#x},{p+5:#x},op_JMP_[0-9a-f]{{16}}\(m,{p:#x}\)\);',code[line+1]),'wrapper has authority or wrong destinations')
            wrapper[p]={'entry':hex(ent),'pc':hex(p),'target':hex(dest),'line':line,'bytes':raw.hex()}
        views[wave]={'overlap':dict(entry_count),'incoming':inc,'adjacent_predecessors':adj}
    return views,wrapper

def label_view(raw,roots,wrapper,incoming,im,owners):
    # Keep full alias rows; repeated names/targets are not unique callable edges.
    wrappers={int(v['entry'],16) for v in wrapper.values()}; ingress={int(q[3],16) for q in incoming}; results=defaultdict(list)
    for i,q in enumerate(records(raw),2):
        target=int(q['target'],16)
        if target not in roots|wrappers|ingress:continue
        cell=int(q['witness'],16)
        need(q['source']=='slots' and q['role']=='slot' and integer(im.field(cell,4))==target,'unbound W39 physical slot')
        if target in roots: category='selected-richcompare';need(q['name']=='tp_richcompare' and owners.owner(target) is None,'selected slot unexpectedly issued')
        elif target in wrappers: category='old-detached-wrapper';need(q['name']=='tp_repr' and owners.owner(target) is None,'wrapper unexpectedly issued')
        else: category='issued-ingress-owner';need(q['name']=='tp_repr' and owners.owner(target)==target,'unexpected baseline alias type')
        results[hex(target)].append({'row':i,'category':category,**q})
    need(ingress|wrappers<=set(int(x,16) for x in results),'unlabeled ingress context')
    return dict(results)

def references(rows,sites,owners,ends,tables):
    refs=[]; per=defaultdict(Counter); direct=defaultdict(list); call_indirect=[]; cross=Counter(); by_cut=Counter(); terminals=[]; stops=[]; fragments={}; fragment_cross=[]; previous=None; ranges={}; lexical=Counter()
    for p,r in rows.items():
        key=r.entry,r.source,r.origin
        if key!=previous: fragment=p;previous=key;ranges[hex(p)]={'entry':hex(r.entry),'source':r.source,'origin':hx(r.origin)}
        ranges[hex(fragment)]['end']=hex(p+r.size);fragments[p]=fragment
    for p,r in rows.items():
        va,n,nops,own,m,k,dst,why=sites[p]; after=p+r.size; per[hex(r.entry)][k]+=1
        if k in ('native','branch'):
            need(after in rows and rows[after].entry==r.entry,'implicit continuation crosses span')
            role='native-next' if k=='native' else 'branch-next-literal'; refs.append([va,role,hex(after)]);lexical['native-adjacent' if k=='native' else 'jmp-next-argument' if m=='JMP' else 'conditional-adjacent']+=1
        if dst:
            dest=int(dst,16);role='diagnostic-call-target' if k=='stop' else 'branch-target'
            if k=='branch':need(dest in rows and rows[dest].entry==r.entry,'unaligned or out-of-span branch')
            elif k=='stop':direct[dst].append(va)
            refs.append([va,role,dst])
        elif r.m=='CALL':call_indirect.append([va,r.raw.hex(),r.ops[0][2][0],why])
        if k=='stop':
            stops.append({'pc':va,'entry':hex(r.entry),'mnemonic':m,'target':dst,'bytes':r.raw.hex(),'widths':r.width.hex(),'reason':why,'typed':r.ops})
            if m=='CALL':refs.append([va,'diagnostic-return-literal',hex(after)])
        if after==ends[r.entry]:need(k=='ret','unexpected boundary terminator');terminals.append(va)
    for p,ent,cmp_,ja,default,reg,base,targets in tables:
        refs.append([p,'table-default-literal',default]); refs.extend([p,'table-word-'+str(i),dst] for i,dst in enumerate(targets.split(',')))
    for src,role,dst in refs:
        a,b=int(src,16),int(dst,16)
        if b in rows and (rows[a].source,rows[a].origin)!=(rows[b].source,rows[b].origin):cross[role]+=1
        if b in rows and fragments[a]!=fragments[b]:fragment_cross.append([src,role,dst,hex(fragments[a]),hex(fragments[b])])
        if role=='diagnostic-call-target':by_cut['selected-unissued' if b in rows else 'confirmed-entry' if b in owners.entries else 'other']+=1
    return dict(per_entry={k:dict(v) for k,v in per.items()},references=refs,reference_population=Counter(r[1] for r in refs),stop_diagnostics=stops,direct_call_diagnostics=dict(direct),non_direct_calls=call_indirect,call_destination_population=by_cut,source_origin_crossings=cross,physical_fragment_crossings=fragment_cross,fragments=ranges,adjacency_population=lexical,span_terminators=terminals)
