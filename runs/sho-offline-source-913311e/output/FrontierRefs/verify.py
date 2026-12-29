"""Static named-cut and script-reference oracle. No project modules are imported or run."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import struct
from collections import defaultdict
from pathlib import Path

H49 = '8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
I45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OFFSETS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
FRONTIERS = '8105b8435b88743375897c4f9fa9c427b789829cef2fab853e4bfd551a3a2d88'
GAPS = 'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
BLOB = '9d04cc9e1dbe5dd7fe052aa8525e5cfdbf119a0ef138bc86e217508ce76cffaa'
HEADER = 'pc owner cmp ja default load source_reg index_reg limit table remap targets selectors roots'.split()
STARTS = ('cmp', 'ja', 'load', 'pc')
SHAPE = [('CMP', 'native'), ('JA', 'branch'), ('MOVZX', 'native'), ('JMP', 'stop')]
REF_FIELDS = 'script qualified_scope line record_file_offset spelling member_offset call_offset candidate_phases'.split()
ORIGINS = {'labels.tsv': ('runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'),
           'refs.tsv': ('runs/sho-source-labels-913311e/refs.tsv','5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'),
           'uses.tsv': ('runs/sho-wave1-913311e/output/ApiReach/sites.tsv','b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627')}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def checked(path, pin):
    need(path == path.resolve(strict=True) and path.is_file(), 'nonlocal or linked input: '+str(path))
    raw = path.read_bytes()
    need(hashlib.sha256(raw).hexdigest() == pin, 'digest mismatch: '+str(path))
    return raw


def dicts(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf8')), delimiter='\t')


def six(rows):
    return sorted(rows, key=lambda v: int(v, 16))


def encode(rows):
    return ('\t'.join(HEADER)+'\n'+''.join('\t'.join(r[k] for k in HEADER)+'\n' for r in rows)).encode('ascii')


def check_scope(item):
    need(item['linked_index'] == I45 and item['observed_gameplay'] is False and item['runtime_authority'] is False, 'authority or index')


def relation(roots, physical):
    match = defaultdict(list)
    for root, graph in roots.items():
        for cut in graph['first_stops']:
            p = cut['path']
            need(p[0] == root and p[-1] == cut['va'] and len(p)-1 == cut['steps'], 'broken named cut path')
            if cut['mnemonic'] != 'JMP':
                continue
            tail = [physical[v] for v in p[-4:]]
            last = tail[-1]
            need(all(last[k] == cut[k] for k in ('va','size','mnemonic','kind','reason','owner','target','ops')), 'cut inconsistent with physical case')
            if [(r['mnemonic'], r['kind']) for r in tail] != SHAPE:
                continue
            if any(int(a['va'],16)+int(a['size']) != int(b['va'],16) for a,b in zip(tail,tail[1:])):
                continue
            if cut['cause'] != 'emitted-stop' or cut['reason'] != 'indirect-or-local-branch' or cut['target']:
                continue
            need(cut['destination'] is None and all(r['owner'] == last['owner'] for r in tail), 'cut owner or destination')
            match[last['va']].append((root,cut))
    return match


def physical_suffixes(jumps, read_band, listed):
    """Discover windows backwards from every distinct terminal JMP, ignoring recorded paths."""
    by_band=defaultdict(set)
    for s in jumps:
        by_band[int(s['va'],16)>>16].add(s['va'])
    found={}
    for band,pcs in by_band.items():
        def segment(b):
            data=read_band(f'bands/{b:04x}0000.tsv');head=data[:data.index(b'\n')].decode().split('\t');return data,head
        data,head=segment(band); previous=None
        for pc in six(pcs):
            raw,header=data,head
            end=raw.index(b'\n',raw.index(b'\n'+pc.encode()+b'\t')+1);rev=[]
            for _ in range(4):
                start=raw.rfind(b'\n',0,end)+1
                if start==0:
                    if raw is not data or f'bands/{band-1:04x}0000.tsv' not in listed:break
                    if previous is None:previous=segment(band-1)
                    raw,header=previous;end=len(raw)-1;start=raw.rfind(b'\n',0,end)+1
                rev.append(dict(zip(header,raw[start:end].decode().split('\t'),strict=True)));end=start-1
            group=rev[::-1]
            if [(r['mnemonic'],r['kind']) for r in group]!=SHAPE:continue
            if group[-1]['reason']!='indirect-or-local-branch' or group[-1]['target']:continue
            if all(int(a['va'],16)+int(a['size'])==int(b['va'],16) and a['owner']==b['owner'] for a,b in zip(group,group[1:])):found[pc]=[r['va'] for r in group]
    return found


def fields(ops):
    # Literal typed fields and output/input label identities only, never interpret an operation.
    cmp,ja,load,jmp=ops
    less=next(o for o in cmp if o[0]=='INT_LESS'); left,lim=less[2]
    if left[0]=='unique':
        copies=[o for o in cmp if o[0]=='COPY' and o[1]==left];need(len(copies)==1,'CMP operand origin');left,=copies[0][2]
    need(left[0]=='register' and left[2]==4 and lim[0]=='const' and lim[2]==4 and lim[1]>0,'CMP literal')
    need(ja[-1][0]=='CBRANCH' and ja[-1][2][0][0]=='ram','JA default label')
    a,b,c=load; need([o[0] for o in load]==['INT_ADD','LOAD','INT_ZEXT'] and a[2][0]==left and a[2][1][::2]==['const',4] and b[2]==[['space','ram',0],a[1]] and b[1][2]==1 and c[2]==[b[1]] and c[1][::2]==['register',4], 'MOVZX literal form')
    m,s,r,i=jmp;need([o[0] for o in jmp]==['INT_MULT','INT_ADD','LOAD','BRANCHIND'] and m[2]==[c[1],['const',4,4]] and s[2][0][::2]==['const',4] and s[2][1]==m[1] and r[2]==[['space','ram',0],s[1]] and r[1][2]==4 and i[2]==[r[1]], 'JMP literal form')
    return dict(source_reg=left[1],index_reg=c[1][1],limit=lim[1],default=ja[-1][2][0][1],remap=a[2][1][1],table=s[2][0][1])


def literal_rows(root, snap, idx, matches, physical):
    addresses={v for found in matches.values() for _,c in found for v in c['path'][-4:]}
    prefix=(root/idx['export']/'indexed/sho.text.jsonl.gz'); raw=checked(prefix, LISTING)
    index=dicts(checked(prefix.with_name(prefix.name+'.tsv'), OFFSETS)); ops={}
    for meta in index:
        band=int(meta['band_va'],16); wanted={str(int(v,16)).encode() for v in addresses if int(v,16)>>16==band>>16}
        if not wanted: continue
        lo=int(meta['file_offset']); hi=lo+int(meta['compressed_bytes'])
        for line in gzip.decompress(raw[lo:hi]).splitlines():
            if line[1:line.find(b',')] in wanted:
                v,n,m,o=json.loads(line); site=physical[hex(v)];need((n,m,len(o))==(int(site['size']),site['mnemonic'],int(site['ops'])), 'indexed case mismatch'); ops[hex(v)]=o
    need(ops.keys()==addresses,'listing omissions')
    gaps=list(dicts(checked(snap/'generated/gaps.tsv', GAPS))); blob=checked(snap/'generated/unlisted.bin',BLOB)
    out=[]
    for pc in six(matches):
        found=matches[pc]; rootlist=six({k for k,_ in found}); need(len(rootlist)==len(found), 'duplicate named cut')
        paths={tuple(c['path'][-4:]) for _,c in found};need(len(paths)==1,'inconsistent canonical suffix')
        tail,=paths; nums=fields([ops[p] for p in tail]);need(hex(nums['default'])==physical[tail[1]]['target'],'JA label mismatch')
        row=dict(zip(STARTS,tail),owner=physical[pc]['owner'],roots=','.join(rootlist));row.update({k:hex(v) for k,v in nums.items()})
        t,r,e=nums['table'],nums['remap'],nums['remap']+nums['limit']+1
        need(r>t and (r-t)%4==0,'table boundaries'); offset=0
        for gap in gaps:
            start,end=int(gap['start'],16),int(gap['end_exclusive'],16); n=int(gap['bytes']);need(end-start==n,'bad gap')
            if start<=t<r<e<=end:
                piece=blob[offset:offset+n];need(hashlib.sha256(piece).hexdigest()==gap['sha256'],'literal gap mismatch')
                row['targets']=','.join(hex(v) for v, in struct.iter_unpack('<I',piece[t-start:r-start]));row['selectors']=piece[r-start:e-start].hex();break
            offset+=n
        need('targets' in row,'table not wholly in one preserved gap');out.append(row)
    return out


def join(roots_by_pc, labels, refs, uses):
    root_pcs=defaultdict(list)
    for pc,rootlist in roots_by_pc.items():
        for root in rootlist:root_pcs[root].append(pc)
    relevant=[];exports=defaultdict(list); mapped=[]
    for r in labels:
        if r['source']=='exports':exports[r['line']].append(r)
        if r['target'] in root_pcs: relevant.append(dict(r,pcs=six(root_pcs[r['target']])))
    for ordinal,(ref,u) in enumerate(zip(refs,uses,strict=True),2):
        need(ref['source_line']==str(ordinal),'broken use/reference ordinal');k=ref['export_line']
        if not k:continue
        need(k in exports and all((x['scope'],x['name'])==(u['module'],u['member']) for x in exports[k]),'export identity mismatch')
        pairs=[(x['target'],pc) for x in exports[k] for pc in root_pcs.get(x['target'],())]
        if pairs:mapped.append(dict(ref,**u,roots=six({a for a,_ in pairs}),pcs=six({b for _,b in pairs})))
    return relevant,mapped


def shown(rows,roots,cases):
    active={r['va'] for r in cases if r['domain']=='active'}
    return [row for row in rows if roots.intersection(row['roots'].split(',')) or any(row[k] in active for k in STARTS)]


def check_output(rows,before,after):
    check_scope(before);check_scope(after);need('remaps' not in before,'wrong baseline response')
    expected=shown(rows,set(before.get('frontiers',{})),before.get('cases',[]));want=dict(before)
    if expected:want['remaps']=expected
    need(after==want,'changed legacy response, omitted/extra remap, wrong order or fields')


def plan(rows,roots,labels,refs,uses):
    """Static JSON invocations: no process spawning, no project code imported."""
    probes=[]
    def add(args,front=(),active=()):
        vals=shown(rows,set(front),[{'domain':'active','va':v} for v in active]); probes.append(dict(args=args,expected_pcs=[v['pc'] for v in vals],present=bool(vals)))
    for r in rows:
        for key in STARTS:add(['--va',r[key]],active=[r[key]])
        starts=[v[k] for v in rows if v['owner']==r['owner'] for k in STARTS]
        add(['--body',r['owner'],'--domain','active'],active=starts);add(['--va',r['owner'],'--expand','--domain','active'],active=starts)
        add(['--va',r['default']],active=[r['default']]);add(['--va',r['owner']],active=[r['owner']]);
    for name in ('BigWorld.player','BigWorld.createEntity','BigWorld.disconnect','generator.tp_iternext'):
        selected={r['target'] for r in labels if r['scope']+'.'+r['name']==name}
        need(selected,'missing named probe');add(['--name',name,'--uses','--frontier'],selected,selected);add(['--name',name,'--uses'],active=selected)
    scope='EnterOfflineWorld';ex={r['export_line'] for r,u in zip(refs,uses,strict=True) if u['qualified_scope']==scope}; selected={r['target'] for r in labels if r['source']=='exports' and r['line'] in ex};need(selected,'missing scope')
    add(['--scope',scope,'--frontier'],selected,selected); add(['--scope',scope],active=selected)
    unrelated=next(k for k in six(roots) if not shown(rows,{k},[dict(domain='active',va=k)]));add(['--va',unrelated,'--frontier'],[unrelated],[unrelated]);return probes


def selection(args,labels,refs,uses):
    switch, key=args[:2]; pairs=list(zip(refs,uses,strict=True)); scope=switch=='--scope';name=switch=='--name'
    if scope:
        selected=[(r,u) for r,u in pairs if u['qualified_scope']==key]; lines={r['export_line'] for r,_ in selected if r['export_line']}
        matched=[x for x in labels if x['source']=='exports' and x['line'] in lines]
    else:
        matched=[x for x in labels if (x['scope']+'.'+x['name'] if name else x['target'])==key]
        lines={x['line'] for x in matched if x['source']=='exports'}
        selected=[(r,u) for r,u in pairs if r['export_line'] in lines or (not r['export_line'] and name and u['module']+'.'+u['member']==key)]
    script=[dict(source_line=int(r['source_line']),export_line=r['export_line'],**{k:u[k] for k in REF_FIELDS}) for r,u in selected]
    points={x['target'] for x in matched}
    if not (name or scope):points.add(key)
    return points,matched,script


def check_probe(probe, report, rows, roots, locators, labels, refs, uses):
    args=probe['args'];points,matched,script=selection(args,labels,refs,uses);check_scope(report)
    need(report['scope']=='static source only' and report['labels']==matched and report['references']==len(script) and report['unresolved']==[r for r in script if not r['export_line']],'binding or unresolved coordinate drift')
    if '--uses' in args or '--scope' in args:need(report['uses']==[r for r in script if r['export_line']],'script coordinates changed')
    else:need('uses' not in report,'unexpected script coordinates')
    need(report['targets']==[locators[p] for p in six(points) if p in locators],'named target drift')
    front='--frontier' in args
    if front:
        graphs={p:roots[p] for p in points if p in roots};excluded={p:locators[p]['status'] if p in locators else 'unnamed' for p in points if p not in roots}
        need(report['frontiers']==graphs and report['excluded']==excluded,'missing, extended or fabricated frontier')
        cut_sites={s['va'] for g in graphs.values() for s in g['first_stops']};need(report['frontier_sources'].keys()==cut_sites,'physical cut set changed')
    else:
        need(not {'frontiers','excluded','frontier_sources'}.intersection(report),'unrequested graph')
    # For direct probes, cases cannot be replaced by references from the frontier.
    # For bodies, all active rows must have their original selected owner; in both
    # forms explicitly require all relevant (not merely one) instruction starts.
    active=[r for r in report['cases'] if r['domain']=='active'];body='--body' in args or '--expand' in args
    need(all((r['owner'] if body else r['va']) in points for r in active),'unexpected active case')
    expected_starts={r[k] for r in rows for k in STARTS if (r['owner'] if body else r[k]) in points}
    need(expected_starts.issubset({r['va'] for r in active}),'lost physical cases')
    wanted=shown(rows,points if front else set(),active)
    need([r['pc'] for r in wanted]==probe['expected_pcs'] and (('remaps' in report)==bool(wanted)) and report.get('remaps',[])==wanted,'wrong remap presence, order or fields')


def source_readbacks(rows, physical, base, manifest):
    expected={}
    groups=defaultdict(list)
    for r in rows:
        for field in STARTS:
            va=r[field]; groups[int(va,16)>>16].append(va)
    for band,vas in groups.items():
        path=f'generated/bands/{band:04x}0000.cpp'; lines=checked(base/path,manifest['files'][path]).decode('ascii').splitlines()
        for va in vas:
            item=physical[va]; n=int(item['line']); need(lines[n-1]==f'case {va}:' and lines[n]==f"// guest {va} size={item['size']} ops={item['ops']} kind={item['kind']}",'physical source label or comment')
            expected[va]=dict(item,line=n,path=path,statement=lines[n+1])
    return expected


def check_readback(report,expected):
    for r in report['cases']:
        if r['domain']=='active' and r['va'] in expected:
            need(all(r[k]==v for k,v in expected[r['va']].items()),'changed active case literal')
    for va,r in report.get('frontier_sources',{}).items():
        if va in expected:need(all(r[k]==v for k,v in expected[va].items()),'changed frontier source literal')


def coverage(rows,labels,refs,uses):
    # Every relevant binding and scope, including selectors that mix affected and
    # unaffected exports. Source line ordinals distinguish same-line script uses.
    out=[]
    for switch,keys in (('--name',{r['scope']+'.'+r['name'] for r in labels}),('--scope',{u['qualified_scope'] for u in uses})):
        for key in sorted(keys):
            points,matched,script=selection([switch,key],labels,refs,uses); expected=shown(rows,points,[])
            if expected:out.append(dict(selector=[switch,key,'--frontier'],label_count=len(matched),references=len(script),expected_pcs=[r['pc'] for r in expected],use_ordinals=[r['source_line'] for r in script]))
    return out


def main():
    cli=argparse.ArgumentParser(description=__doc__);cli.add_argument('--root',type=Path,required=True)
    for n in ('baseline','snapshot','post'):
        cli.add_argument('--'+n,type=Path,required=n!='post');cli.add_argument('--'+n+'-sha',required=n!='post')
    cli.add_argument('--evidence',type=Path,help='write exhaustive signed-baseline derived relation and CLI plan');cli.add_argument('--response',nargs=2,type=Path,metavar=('W49_JSON','W50_JSON'),action='append',default=[])
    cli.add_argument('--probe-json',nargs=2,metavar=('ZERO_BASED_PROBE','W50_JSON'),action='append',default=[]);args=cli.parse_args()
    need(args.baseline_sha==H49 and args.snapshot_sha==I45,'wrong control pins');need(bool(args.post)==bool(args.post_sha),'post and post-sha required together');need(not args.response or args.post,'responses require pinned post')
    need(not args.probe_json or args.post,'CLI output check requires post')
    root=args.root.resolve(strict=True); base=root/args.baseline;snap=root/args.snapshot;idx=json.loads(checked(snap/'INDEX.json',I45));need(idx['live_clearance'] is False and idx['observed_gameplay'] is False,'snapshot authority')
    cat=json.loads(checked(base/'review/catalog.json',H49));check_scope(cat);need(cat['source_manifest']==MANIFEST and cat['files']['frontiers.json']==FRONTIERS,'wrong signed controls');manifest=json.loads(checked(base/'source-manifest.json',MANIFEST))
    def rd(n):return checked(base/'review'/n,cat['files'][n])
    front=json.loads(rd('frontiers.json'));check_scope(front);need(front['scope']=='named-static-frontiers' and front['schema']==1,'wrong frontier')
    roots=front['roots'];locators={r['target']:r for r in dicts(rd('targets.tsv'))};need(roots.keys()=={p for p,r in locators.items() if r['status']=='entry'},'unconfirmed root set')
    jumps=[s for v in roots.values() for s in v['first_stops'] if s['mnemonic']=='JMP'];wanted={a for c in jumps for a in c['path'][-4:]};physical={}
    for b in {int(a,16)>>16 for a in wanted}:
        raw=rd(f'bands/{b:04x}0000.tsv');header=raw[:raw.index(b'\n')].decode().split('\t')
        for a in wanted:
            if int(a,16)>>16!=b:continue
            pos=raw.index(b'\n'+a.encode()+b'\t')+1;physical[a]=dict(zip(header,raw[pos:raw.index(b'\n',pos)].decode().split('\t'),strict=True))
    matches=relation(roots,physical);windows=physical_suffixes(jumps,rd,cat['files']);need(windows.keys()==matches.keys(),'physical candidate with no matching named path')
    for cut in jumps:
        if cut['va'] in windows:need(cut['path'][-4:]==windows[cut['va']],'named path does not end in physical candidate suffix')
    rows=literal_rows(root,snap,idx,matches,physical);expected=encode(rows);roots_by_pc={r['pc']:r['roots'].split(',') for r in rows}
    tables={}
    for n,(source,digest) in ORIGINS.items():
        raw=rd(n);need(raw==checked(root/source,digest),'review script evidence differs from prior source');tables[n]=list(dicts(raw))
    labels,refs,uses=(tables[n] for n in ('labels.tsv','refs.tsv','uses.tsv'));roles,script=join(roots_by_pc,labels,refs,uses)
    probes=plan(rows,roots,labels,refs,uses)
    sources=source_readbacks(rows,physical,base,manifest)
    cuts=[dict(root=k,pc=pc,rank=c['rank'],steps=c['steps'],suffix=c['path'][-4:]) for pc in six(matches) for k,c in sorted(matches[pc], key=lambda t:int(t[0],16))]
    summary=dict(roots=len(roots),stops=sum(len(g['first_stops']) for g in roots.values()),jmp_stops=len(jumps),jmp_suffixes=len({tuple(c['path'][-4:]) for c in jumps}),cut_paths=len(cuts),distinct_roots=len({c['root'] for c in cuts}),roles=len(roles),use_ordinals=len(script),script_files=len({r['script'] for r in script}),qualified_scopes=len({r['qualified_scope'] for r in script}),scoped_scripts=len({(r['script'],r['qualified_scope']) for r in script}),remaps_sha256=hashlib.sha256(expected).hexdigest(),cli_probes=len(probes),per_pc={pc:dict(roots=len(v),roles=sum(pc in r['pcs'] for r in roles),uses=sum(pc in r['pcs'] for r in script)) for pc,v in roots_by_pc.items()})
    summary.update(jmp_endpoints=len({s['va'] for s in jumps}),cut_endpoints=len({s['va'] for g in roots.values() for s in g['first_stops']}),physical_windows=windows)
    need((summary['roots'],summary['stops'],summary['cut_paths'],len(rows))==(997,7357,406,4),'incomplete pinned cut population')
    if args.post:
        post=root/args.post;pcat=json.loads(checked(post/'review/catalog.json',args.post_sha));check_scope(pcat);new=pcat['files'];need(dict(pcat,files=cat['files'])==cat and new.keys()==cat['files'].keys()|{'remaps.tsv'},'catalog drift');need(all(new[k]==v for k,v in cat['files'].items() if k!='query.py') and new['query.py']!=cat['files']['query.py'],'unrelated catalog delta');checked(post/'review/query.py',new['query.py']);checked(post/'source-manifest.json',MANIFEST)
        for n in ('frontiers.json','targets.tsv','labels.tsv','uses.tsv','refs.tsv'):
            checked(post/'review'/n,new[n])
        need(checked(post/'review/remaps.tsv',new['remaps.tsv'])==expected,'candidate TSV differs from literal/relational oracle')
        for before,after in args.response:check_output(rows,json.loads(before.read_bytes()),json.loads(after.read_bytes()))
        for pos,path in args.probe_json:
            n=int(pos);need(0<=n<len(probes),'invalid probe');report=json.loads(Path(path).read_bytes());check_probe(probes[n],report,rows,roots,locators,labels,refs,uses);check_readback(report,sources)
    if args.evidence:
        data=dict(summary=summary,cuts=cuts,roles=roles,script_refs=script,rows=rows,active_source=sources,cli=probes,named_scope_frontiers=coverage(rows,labels,refs,uses));args.evidence.write_bytes((json.dumps(data,indent=1)+'\n').encode())
    print(json.dumps(dict(summary,post_checked=bool(args.post),response_pairs_checked=len(args.response),cli_reports_checked=len(args.probe_json)),sort_keys=True))


if __name__=='__main__':main()
