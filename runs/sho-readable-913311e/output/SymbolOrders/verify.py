"""Compare reviewed literal case labels, source coordinates and owner/block intervals; run no client code."""
import argparse
import bisect
import collections
import hashlib
import io
import itertools
import json
from pathlib import Path
import re
import stat
import sys

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CAT = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
TREE = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
OLDER = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
DOMAINS = {
    'methods': ('detached-methods', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),
    'helpers': ('motion-helpers', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),
    'mixed': ('mixed-tails', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1'),
}
HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
LOC = b'entry\tend\tpc\tline'
FUNC = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
GAPS = b'start\tend_exclusive\tbytes\tsha256'
TARGETS = b'target\tstatus\towner\tactive\tmethods\thelpers\tmixed'
SWITCH = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets'
GROUP = rb'(fn|part|orphan)_([0-9a-f]{8})'
SIG = re.compile(rb'Transfer '+GROUP+rb'\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{')
DECL = re.compile(rb'Transfer '+GROUP+rb'\(Client&,u32\);')
BLOCK = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&'+GROUP+rb'\},')
CASE = re.compile(rb'case (0x[0-9a-f]+):')
GUEST = re.compile(rb'// guest (0x[0-9a-f]+) size=([0-9]+) ops=([0-9]+) kind=([a-z0-9_-]+)')
EDGE = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(?:open|close),[0-9]+,0x[0-9a-f]+,0x[0-9a-f]+)?\},')
BANDS = tuple(range(0x400000,0x8b0000,0x10000))
# Representative response fixtures (query.py is never imported or invoked here).
QUERIES = {
    'backwards-owner': ('--body', 0x41fe40, 'active'),
    'across-bands': ('--body', 0x40ff40, 'active'),
    'admitted-old-gap': ('--body', 0x48b3c0, 'active'),
    'two-unlinked': ('--va', 0x6e0680, None),
    'linked-and-unlinked': ('--va', 0x6e078e, None),
    'split-method': ('--body', 0x7517f0, 'methods'),
    'held-switch': ('--va', 0x72a846, 'active'),
    'literal-stop': ('--va', 0x401005, 'active'),
}
QUERY_FIELDS = ('domain','va','owner','packet','path','line','kind','statement')


def need(cond, reason):
    if not cond:
        raise ValueError(reason)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def file(p):
    # No user-content imports or paths discovered by walking the package. Reject redirects.
    for q in (p, *p.parents):
        st = q.lstat()
        need(not q.is_symlink() and not (getattr(st, 'st_file_attributes', 0) & 1024), f'indirect path {q}')
    st = p.stat()
    need(stat.S_ISREG(st.st_mode), f'non-file {p}')
    return p


def checked(p, digest):
    data = file(p).read_bytes()
    need(sha(data) == digest, f'digest mismatch: {p}')
    return data


def table(data, header):
    lines = data.splitlines()
    need(data.endswith(b'\n') and b'\r' not in data and lines.pop(0) == header,'TSV header/EOL')
    width = len(header.split(b'\t'))
    for line in lines:
        row = line.split(b'\t')
        need(len(row) == width, 'TSV width')
        yield row


def h(b):
    return int(b, 16)


def u(n):
    return hex(n).encode('ascii')


def at(starts, spans, addr):
    i = bisect.bisect_right(starts,addr)-1
    return spans[i] if i>=0 and addr < spans[i][1] else None


def ordered(spans):
    last = None
    for lo,hi,*_ in spans:
        need(lo<hi and (last is None or lo>=last),'overlapping or empty intervals')
        last=hi


def owners(original, current, gaps):
    expected = {}
    ranges = []
    special = {}
    thunk = set()
    cur = table(current,FUNC+b'\tinstructions\tops\tstops')
    for old,row in itertools.zip_longest(table(original,FUNC),cur):
        need(row is not None and old == row[:6], 'original owner row changed')
        owner = h(row[0]); need(owner not in expected,'duplicate owner')
        if row[2]==b'1': thunk.add(owner)
        parts = [(h(x.split(b'-')[0]),h(x.split(b'-')[1])+1,owner) for x in row[5].split(b';')]
        ordered(parts)
        need(any(lo<=owner<hi for lo,hi,_ in parts) and sum(hi-lo for lo,hi,_ in parts)==int(row[4]),'owner membership or byte count')
        if owner != parts[0][0]: special[owner]=parts
        ranges.extend(parts)
        expected[owner]=list(map(int,row[6:]))
    gs=[]
    for a,b,n,_ in table(gaps,GAPS):
        lo,hi=h(a),h(b);need(hi-lo==int(n),'gap size');gs.append((lo,hi,None))
    ordered(gs)
    ordered(sorted(ranges+gs))
    return expected,sorted(ranges),gs,special,thunk


def program(data):
    decl=[];blocks=[];edges=[];state='top'; n=None
    for x in data.splitlines():
        if state=='blocks' and x==b'};': state='after'
        elif state=='edges' and x==b'}};': state='end'
        elif state=='blocks':
            m=BLOCK.fullmatch(x);need(m,'bad block row'); a,b,c,k,pc=m.groups(); lo,hi,owner=h(a),h(b),h(c)
            need(h(pc)==lo and k==(b'orphan' if not owner else b'fn' if lo==owner else b'part'),'block symbol/owner')
            blocks.append((lo,hi,owner,k))
        elif state=='edges':
            m=EDGE.fullmatch(x);need(m,'bad call edge row');edges.append(tuple(map(h,m.groups())))
        elif x.startswith(b'Transfer '):
            m=DECL.fullmatch(x);need(m and state=='top','unexpected or malformed transfer declaration'); k,pc=m.groups();decl.append((h(pc),k))
        elif x==b'static constinit const Block blocks[] = {':
            need(state=='top','second block section'); state='blocks'
        elif (m:=re.fullmatch(rb'static constinit const std::array<CallEdge,([0-9]+)> edges\{\{',x)):
            need(state=='after','bad edge order');n=int(m[1]);state='edges'
    need(state=='end' and n==len(edges) and blocks,'incomplete dispatch graph')
    ordered(blocks)
    need(decl==[(a,k) for a,b,c,k in blocks],'declarations do not order-match dispatch symbols')
    return blocks,edges


def partition(blocks,gaps,ranges):
    physical=sorted([(a,b,owner) for a,b,owner,_ in blocks]+gaps)
    ordered(physical)
    need(all(q[1]==s[0] for q,s in zip(physical,physical[1:])), 'hole in block/gap partition')
    # The compiler can split an owner across bands or physical portions. Coalesce
    # adjacent equal owners independently on both sides; never use next-owner entry.
    def merge(seq):
        out=[]
        for a,b,o in seq:
            if out and out[-1][1]==a and out[-1][2]==o:
                out[-1]=(out[-1][0],b,o)
            else: out.append((a,b,o))
        return out
    need(merge([s for s in physical if s[2]])==merge(ranges),'block-vs-original owner byte range disagreement')
    return [x[0] for x in physical],physical


def physical(data):
    """Yield literal label, its metadata and following statement without parsing operands."""
    lines=iter(enumerate(data.splitlines(),1)); group=None; first=False; last=0
    for line,raw in lines:
        if raw.startswith(b'Transfer '):
            m=SIG.fullmatch(raw);need(m and group is None,'unexpected transfer signature')
            k,s=m.groups();group=(k,h(s));first=True
            need(next(lines)[1]==b'switch(pc) {','missing case switch')
        elif raw.startswith(b'default: return stop(pc,'):
            need(group and not first,'empty/missing group');group=None
        elif raw.startswith(b'case '):
            m=CASE.fullmatch(raw);need(m and group,'missing or malformed case context')
            label=m[1]; pc=h(label);need(label==u(pc) and pc>last,'duplicate, malformed or unordered case');last=pc
            need(not first or group[1]==pc,'group label != first case');first=False
            _,comment=next(lines); rec=GUEST.fullmatch(comment)
            need(rec and rec[1]==label, 'case/guest comment disagreement')
            _,stmt=next(lines)
            yield (pc,line,group,rec.groups(),stmt)
        elif raw.startswith(b'// guest '):
            raise ValueError('guest marker not attached to case')
    need(group is None,'unterminated dispatcher')


def match_row(row,rec):
    need(len(row)==8 and (row[0],row[1],row[2],row[5])==rec[3],'signed site/physical label disagreement')
    if row[5]==b'stop':
        prefix=b'return stop('+row[0]+b',"'+row[4]+b'","'+row[7]+b'");'
        need(rec[4].startswith(prefix),'explicit stop not bound to original reason/mnemonic')


def overlay(get, domain, mf, owner_hash):
    need(mf['linked'] is False and mf['runtime_authority'] is False and mf['owners']==owner_hash,'detached authority/owner seal')
    source=get('review.cpp'); loc=table(get('locations.tsv'),LOC); rows=table(get('sites.tsv'),HEADER)
    result={}; groups=set();entries={}; kinds=collections.Counter();reasons=collections.Counter()
    for rec,row,pos in itertools.zip_longest(physical(source),rows,loc):
        need(rec is not None and row is not None and pos is not None,'detached case/site/location cardinality')
        match_row(row,rec);pc,line,(k,s),_,_=rec;a,b,p,n=pos; entry,end=h(a),h(b)
        need(k==b'orphan' and not row[3] and pc==h(p) and str(line).encode()==n and entry<=s<=pc and pc+int(row[1])<=end,'detached coordinate/interval')
        need(entries.setdefault(entry,end)==end,'inconsistent overlay range')
        result[pc]=(line,entry,s,end,int(row[1]),row[5].decode(),rec[4]);groups.add(s)
        kinds[row[5].decode()]+=1
        if row[5]==b'stop':reasons[row[7].decode()]+=1
    need(len(result)==mf['rows'] and len(entries)==mf['entries'] and kinds==mf['kinds'] and reasons==mf['stops'],'detached counts vs manifest')
    return result,dict(rows=len(result),groups=len(groups),entries=len(entries),kinds=kinds,stops=reasons)


def projected(row,line):
    return row[:-1]+b'\t'+str(line).encode()+b'\n'


def exact_rows(data,expected,what):
    need(data==expected,what)


def status(pc,is_type,part,thunks,lo,hi):
    if is_type:
        need(not lo<=pc<hi,'type inside code');return 'data',0
    if not part:return 'outside',0
    owner=part[2]
    if owner is None:return 'gap',0
    if not owner:return 'unowned',0
    if pc==owner:return ('thunk' if pc in thunks else 'entry'),owner
    return 'interior',owner


def targetrow(pc,stat,owner,positions):
    return b'\t'.join([u(pc),stat.encode(),u(owner) if owner else b'',*(str(x).encode() if x else b'' for x in positions)])+b'\n'


def controls():
    c={}
    def deny(key, fn):
        try:fn()
        except (ValueError,StopIteration) as exc:c[key]={'rejected':True,'reason':str(exc)}
        else:raise ValueError(f'adverse control passed: {key}')
    # Invented static source records; no operations or execution.
    x=b'Transfer part_00000020([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\ncase 0x20:\n// guest 0x20 size=1 ops=0 kind=stop\nreturn stop(0x20,"X","policy");\ndefault: return stop(pc,"unused","fixture");\n}\n}\n'
    row=[b'0x20',b'1',b'0',b'0x40',b'X',b'stop',b'',b'policy']; rec=list(physical(x))[0];match_row(row,rec)
    deny('comment_va_not_case',lambda:list(physical(x.replace(b'guest 0x20',b'guest 0x21'))))
    deny('repeated_case',lambda:list(physical(x.replace(b'default:',b'case 0x20:\n// guest 0x20 size=1 ops=0 kind=stop\nstatement;\ndefault:'))))
    deny('impostor_owner_symbol',lambda:list(physical(x.replace(b'part_00000020',b'part_00000021'))))
    deny('adjacent_label_not_exact_site',lambda:match_row([b'0x21',*row[1:]],rec))
    deny('changed_stop_reason',lambda:match_row([*row[:-1],b'allowed'],rec))
    deny('zero_based_line',lambda:exact_rows(projected(b'site\n',rec[1]-1),projected(b'site\n',rec[1]),'projected line'))
    deny('noncanonical_decimal',lambda:exact_rows(b'site\t03\n',projected(b'site\n',rec[1]),'leading zero'))
    deny('collapse_overlay_columns',lambda:exact_rows(targetrow(0x20,'gap',0,[0,3,0,0]),targetrow(0x20,'gap',0,[0,3,0,9]),'lost second source'))
    bs=[(0x20,0x22,0x40,b'part'),(0x30,0x32,0,b'orphan'),(0x40,0x44,0x40,b'fn')];gs=[(0x22,0x30,None),(0x32,0x40,None)];rs=[(0x20,0x22,0x40),(0x40,0x44,0x40)]
    starts,sp=partition(bs,gs,rs)
    need([status(pc,False,at(starts,sp,pc),set(),0x20,0x44)[0] for pc in [0x20,0x22,0x30,0x40]]==['interior','gap','unowned','entry'],'synthetic backwards owner, gaps and ownerless')
    deny('sort_by_owner_instead_of_range',lambda:ordered([rs[1],rs[0]]))
    deny('assign_previous_owner_to_gap',lambda:partition(bs+[(0x22,0x23,0x40,b'part')],gs,rs))
    deny('dropped_old_gap',lambda:partition(bs,gs[1:],rs))
    deny('assign_owner_to_orphan',lambda:partition([bs[0],(0x30,0x32,0x40,b'part'),bs[2]],gs,rs))
    toy = (b'Transfer part_00000020(Client&,u32);\nTransfer orphan_00000030(Client&,u32);\n'
           b'Transfer fn_00000040(Client&,u32);\nstatic constinit const Block blocks[] = {\n'
           b'{0x20,0x22,0x40,&part_00000020},\n{0x30,0x32,0x0,&orphan_00000030},\n'
           b'{0x40,0x44,0x40,&fn_00000040},\n};\nstatic constinit const std::array<CallEdge,0> edges{{\n}};\n')
    need(program(toy)==(bs,[]),'invented dispatch and declarations')
    deny('old_symbol_name_on_wrong_block',lambda:program(toy.replace(b'&part_00000020',b'&part_00000040')))
    deny('declaration_order_vs_blocks',lambda:program(toy.replace(b'part_00000020(Client&,u32);\nTransfer orphan_00000030(Client&,u32);',b'orphan_00000030(Client&,u32);\nTransfer part_00000020(Client&,u32);')))
    deny('manufactured_fn_for_backward_part',lambda:program(toy.replace(b'part_00000020',b'fn_00000020')))
    return c


def verify(args):
    root=Path(args.root).absolute();runs=root/'runs'; snap=lambda n:runs/f'sho-{n}-913311e'
    w45=snap('machine-fields');w42=snap('gap-methods');wold=snap('native-fields');base=Path(args.baseline).absolute()
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha)==(SITES,CAT,INDEX),'incorrect baseline pins')
    ix=json.loads(checked(w45/'INDEX.json',INDEX))['integrity'];need(ix['generated/generated.json']==CAT and ix['generated/sites.tsv']==SITES,'index/catalog link')
    cat=json.loads(checked(base/'generated.json',CAT)); files=cat['files'];need(files['sites.tsv']==SITES,'catalog/sites link')
    tree=json.loads(checked(wold/'source-manifest.json',TREE));need(tree['snapshot_index_sha256']==INDEX,'compiler-only manifest parent')
    oldix=json.loads(checked(w42/'INDEX.json',OLDER))['integrity'];oldcat=json.loads(checked(w42/'generated/generated.json',oldix['generated/generated.json']));oh=cat['inputs']['functions']
    need(oh==oldcat['inputs']['functions'],'original owner seal')
    original=checked(w42/'export/functions.tsv',oh)
    admission=json.loads(checked(w42/'checks/verified-owners.json',oldix['checks/verified-owners.json']))
    precursor=json.loads(checked(w42/'checks/preflight.json',oldix['checks/preflight.json']))
    w41=snap('player-method');need(precursor['baseline']=='runs/sho-player-method-913311e' and admission['new']==oh,'historical source map chain')
    before_ix=json.loads(checked(w41/'INDEX.json',precursor['baseline_index']))['integrity']
    before_cat=json.loads(checked(w41/'generated/generated.json',before_ix['generated/generated.json']))
    prior_hash=before_cat['inputs']['functions'];need(prior_hash==admission['prior']==precursor['baseline_owners'],'historical owner map pin')
    before_map=checked(w41/'export/functions.tsv',prior_hash)
    approved={h(a):v for a,v in table(checked(w42/'proposed.tsv',admission['proposal']),b'entry\tranges')}
    need(set(map(h,admission['entries']))==set(approved),'historical proposal roster')
    before_owners=table(before_map,FUNC)
    for row in table(original,FUNC):
        owner=h(row[0])
        if owner in approved: need(row[5]==approved[owner],'historical owner literal ranges')
        else: need(next(before_owners,None)==row,'unchanged prior owner row')
    need(next(before_owners,None) is None,'extra prior owner')
    before_gaps=[(h(a),h(b),digest) for a,b,n,digest in table(checked(w41/'generated/gaps.tsv',before_cat['files']['gaps.tsv']),GAPS)]
    ordered(before_gaps)
    post=Path(args.post).absolute() if args.post else None; pf={}
    if post:
        manifest=json.loads(checked(post/'review/catalog.json',args.post_sha));need(manifest['schema']==1 and manifest['scope']=='static-source-review' and manifest['linked_index']==INDEX and manifest['source_manifest']==TREE and manifest['runtime_authority'] is False and manifest['observed_gameplay'] is False,'post receipt')
        pf=manifest['files']
        checked(post/'source-manifest.json',TREE)
    def meta(name):
        data=checked(base/name,files[name]);
        if post:need(pf[name]==files[name] and checked(post/'review'/name,pf[name])==data,'copied table changed')
        return data
    def code(name):
        rel='generated/'+name;need(files[name]==tree['files'][rel],'catalog vs compiler manifest')
        return checked((post if post else wold)/rel,files[name])
    f,g=meta('functions.tsv'),meta('gaps.tsv'); need(oldcat['files']['gaps.tsv']==files['gaps.tsv'] and checked(w42/'generated/gaps.tsv',files['gaps.tsv'])==g,'old gap cut changed')
    expected,ranges,gaps,special,thunk=owners(original,f,g);blocks,edges=program(code('program.cpp'));starts,spans=partition(blocks,gaps,ranges)
    old_gap_starts=[v[0] for v in before_gaps]
    reclaimed=[s for s in ranges if s[2] in approved]
    for a,b,_ in reclaimed:
        prior=at(old_gap_starts,before_gaps,a)
        need(prior is not None and b<=prior[1],'admitted span not wholly inside old gap')
    newer=iter(sorted([*gaps,*reclaimed]));piece=next(newer,None)
    for lo,hi,_ in before_gaps:
        cursor=lo
        while cursor<hi:
            need(piece and cursor==piece[0] and piece[1]<=hi,'old gap not exactly partitioned by retained gap/admitted range')
            cursor=piece[1];piece=next(newer,None)
    need(piece is None,'unexpected current gap or admission')
    samples={};overlaymaps={};overlays={}
    for domain,(tag,pin) in DOMAINS.items():
        d=snap(tag)/'sources';mf=json.loads(checked(d/'manifest.json',pin));need(mf['predecessor_index']==OLDER,'overlay predecessor')
        if post:need(pf[domain+'/manifest.json']==pin and checked(post/'review'/domain/'manifest.json',pin)==(d/'manifest.json').read_bytes(),'post overlay receipt')
        def get(name):
            data=checked(d/name,mf['files'][name]);rel=domain+'/'+name
            if post:need(pf[rel]==mf['files'][name] and checked(post/'review'/rel,pf[rel])==data,'post overlay evidence')
            return data
        overlaymaps[domain],overlays[domain]=overlay(get,domain,mf,oh)
    labels=checked(snap('source-labels')/'labels.tsv',LABELS);named={}
    if post:need(pf['labels.tsv']==LABELS and checked(post/'review/labels.tsv',LABELS)==labels,'post labels')
    for row in table(labels,b'source\tline\tscope\tname\trole\ttarget\twitness'):
        pc=h(row[5]);is_type=row[4]==b'type';need(named.setdefault(pc,is_type)==is_type,'conflicting label roles')
    sought=set(named).union(*overlaymaps.values());active={};band_info={};kinds=collections.Counter();allgroups=collections.Counter();measure=collections.defaultdict(lambda:[0,0,0]);ownerless=0;edge_i=0;idx=0; cursor=blocks[0][0]; prev=0;all_lines=0; groupcount=0;sitehash=hashlib.sha256();reasonhash=hashlib.sha256();ownershash=hashlib.sha256();switches={h(row[0]):row for row in table(meta('switches.tsv'),SWITCH)};switch_seen=set(); physical_witness={};active_groups=collections.defaultdict(list)
    concatenated = hashlib.sha256()
    cli_cases={name:[] for name in QUERIES}
    watch_bodies={pc:name for name,(query,pc,domain) in QUERIES.items() if query=='--body' and domain=='active'}
    watch_sites={pc:name for name,(query,pc,domain) in QUERIES.items() if query=='--va' and domain in (None,'active')}
    earlier=orphan_stops=0
    range_starts = [v[0] for v in ranges]
    graph = bytearray(b'symbol\tstart\tend_exclusive\towner\towner_range_start\towner_range_end_exclusive\tpath\tfirst_case_line\tlast_case_line\tcases\tstops\n')
    with file(base/'sites.tsv').open('rb') as site:
        title=site.readline();need(title==HEADER+b'\n','site header');sitehash.update(title)
        for band in BANDS:
            name=f'bands/{band:08x}';body=code(name+'.cpp');key=name+'.tsv';hashed=hashlib.sha256();header=HEADER+b'\tline\n';hashed.update(header);n=0;first=None;last=None
            concatenated.update(header)
            poststream=io.BytesIO(checked(post/'review'/key,pf[key])) if post else None
            if poststream:exact_rows(poststream.readline(),header,'post projection header')
            for rec in physical(body):
                pc,line,(k,s),_,stmt=rec;raw=site.readline();sitehash.update(raw);need(raw.endswith(b'\n') and raw[-2:]!=b'\r\n','missing signed site or CRLF');row=raw[:-1].split(b'\t');match_row(row,rec)
                need(pc>prev and pc>>16==band>>16 and idx<len(blocks),'site order/band alignment');prev=pc
                lo,hi,owner,kind=blocks[idx];width=int(row[1]);end=pc+width
                need(pc==cursor and (s,k)==(lo,kind) and (h(row[3]) if row[3] else 0)==owner and pc<end<=hi,'site/dispatch owner, size or continuity mismatch')
                if pc==lo:
                    allgroups[k.decode()]+=1;groupcount+=1
                    group_line,group_rows,group_stops=line,0,0
                    if owner in special: active_groups[owner].append([hex(lo),hex(hi),k.decode(),line,key.removesuffix('.tsv')+'.cpp'])
                group_rows+=1
                group_stops+=row[5]==b'stop'
                if end==hi:
                    owner_range=at(range_starts,ranges,lo)
                    if owner:
                        need(owner_range and owner_range[2]==owner and hi<=owner_range[1], 'source block crosses original owner range')
                    else:
                        need(owner_range is None,'orphan inside original owner range')
                    graph.extend(b'\t'.join([k+b'_'+f'{s:08x}'.encode(),u(lo),u(hi),u(owner) if owner else b'',
                        u(owner_range[0]) if owner_range else b'',u(owner_range[1]) if owner_range else b'',
                        ('generated/'+name+'.cpp').encode(),*(str(v).encode() for v in (group_line,line,group_rows,group_stops))])+b'\n')
                    idx+=1;cursor=blocks[idx][0] if idx<len(blocks) else None
                else:cursor=end
                if owner:
                    sc=measure[owner];sc[0]+=1;sc[1]+=int(row[2]);sc[2]+=row[5]==b'stop';earlier+=pc<owner
                else:
                    ownerless+=1;orphan_stops+=row[5]==b'stop'
                for q in (watch_bodies.get(owner),watch_sites.get(pc)):
                    if q:cli_cases[q].append(['active',hex(pc),hex(owner) if owner else '',None,'generated/'+name+'.cpp',line,row[5].decode(),stmt.decode()])
                if pc in sought:active[pc]=(line,owner,row[5].decode(),width,stmt)
                if row[5] in (b'call',b'initializer'):
                    need(edge_i<len(edges) and edges[edge_i]==(pc,h(row[6]),end),'signed call/initializer vs literal call-edge table');edge_i+=1
                if row[5]==b'stop':reasonhash.update(row[0]+b'\t'+row[4]+b'\t'+row[7]+b'\n')
                if row[5]==b'switch':
                    sw=switches[pc];need(sw[1]==row[3] and stmt==b'return table_branch<'+sw[7]+b'>(m,'+row[0]+b','+row[3]+b','+sw[5]+b');','switch control mismatch');switch_seen.add(pc)
                    physical_witness[hex(pc)]=dict(band=name+'.cpp',line=line,kind='switch',statement=stmt.decode())
                if owner in special and pc in (owner,lo):
                    physical_witness.setdefault(hex(pc),dict(band=name+'.cpp',line=line,owner=hex(owner),symbol=k.decode()+'_'+f'{s:08x}'))
                ext=projected(raw,line);hashed.update(ext);concatenated.update(ext)
                if poststream:exact_rows(poststream.readline(),ext,'post projected source row')
                if first is None:first=[hex(pc),line]
                last=[hex(pc),line];kinds[row[5].decode()]+=1;n+=1
            need(n and (not poststream or not poststream.read(1)),'extra post row or empty band')
            digest=hashed.hexdigest();band_info[key]=dict(sha256=digest,rows=n,first=first,last=last);all_lines+=n
            if post:need(pf[key]==digest,'post band digest')
        need(not site.read(1) and sitehash.hexdigest()==SITES,'extra or modified baseline sites')
    need(idx==len(blocks)==groupcount and edge_i==len(edges) and switch_seen==switches.keys(),'block, edge or switch left over')
    need(expected==dict(measure),'owner-by-owner instruction/operation/stop totals')
    for pc in sorted(measure):ownershash.update(('%x\t%d\t%d\t%d\n'%(pc,*measure[pc])).encode())
    targets=bytearray(TARGETS+b'\n'); targetc=collections.Counter();overlap=collections.Counter();overlay_matrix=collections.Counter();address_samples={}
    overlap_rows=bytearray(b'pc\tbase_status\tleft_domain\tleft_case_line\tleft_kind\tright_domain\tright_case_line\tright_kind\tstatement_equal\n')
    comparisons=collections.Counter()
    layer_table=bytearray(b'va\tstatus\tactive\tmethods\thelpers\tmixed\n')
    overlayunion=set().union(*overlaymaps.values())
    for pc in sorted(sought):
        part=at(starts,spans,pc);owner=part[2] if part else None;a=active.get(pc);ds=[domain for domain in DOMAINS if pc in overlaymaps[domain]];positions=[a[0] if a else 0]+[overlaymaps[d][pc][0] if d in ds else 0 for d in DOMAINS]
        if ds:
            active_status=('owned-exact' if owner else 'unowned-exact') if a else ('outside' if not part else 'gap' if owner is None else 'inside-active-not-case');combo='/'.join(ds);overlay_matrix[combo+'|'+active_status]+=1
            layer_table.extend(b'\t'.join([u(pc),('unowned' if active_status=='unowned-exact' else active_status).encode(),*(str(x).encode() if x else b'' for x in positions)])+b'\n')
            for d in ds:
                pair=d+'|'+active_status;overlays[d].setdefault('w45',collections.Counter())[active_status]+=1
                key=pair+'|'+combo
                samples.setdefault(key,dict(pc=hex(pc),active_status=active_status,active_line=positions[0] or None,detached={v:dict(line=overlaymaps[v][pc][0],semantic_entry=hex(overlaymaps[v][pc][1]),physical_group=hex(overlaymaps[v][pc][2])) for v in ds}))
            views=([('active',a[0],a[2],a[4])] if a else [])+[(d,overlaymaps[d][pc][0],overlaymaps[d][pc][5],overlaymaps[d][pc][6]) for d in ds]
            for (d1,l1,k1,t1),(d2,l2,k2,t2) in itertools.combinations(views,2):
                equal=int(t1==t2);comparisons[f'{d1}/{d2}|statement_equal={equal}|kind_equal={int(k1==k2)}']+=1
                overlap_rows.extend(('\t'.join(map(str,(hex(pc),active_status,d1,l1,k1,d2,l2,k2,equal)))+'\n').encode())
        if pc not in named:continue
        s,own=status(pc,named[pc],part,thunk,spans[0][0],spans[-1][1]);need(bool(a)==(s not in ('gap','data','outside')),'named code not exact case');targetc[s]+=1
        targets+=targetrow(pc,s,own,positions);cols='/'.join([*(['active'] if a else []),*ds]) or 'none';overlap[cols]+=1
        address_samples.setdefault(s+'|'+cols,dict(target=hex(pc),status=s,owner=hex(own) if own else None,active=positions[0] or None,**{d:positions[i] or None for i,d in enumerate(DOMAINS,1)}))
    if post:
        exact_rows(checked(post/'review/targets.tsv',pf['targets.tsv']),targets,'post named targets')
        need({x.name for x in (post/'review/bands').iterdir()}=={Path(k).name for k in band_info},'extra or missing band file')
    need((all_lines,len(expected),ownerless,kinds['stop'],len(switch_seen),len(named))==(1423105,34277,94862,59259,2,1843),'baseline control counts')
    evidence=dict(mode='post' if post else 'pre',post_sha=args.post_sha,baseline_index=INDEX,baseline_catalog=CAT,baseline_sites=SITES,source_manifest=TREE,original_owner_map=oh,old_gap_table=files['gaps.tsv'],cases=all_lines,owners=len(expected),owner_ranges=len(ranges),gaps=len(gaps),gap_bytes=sum(b-a for a,b,_ in gaps),code_interval=[hex(spans[0][0]),hex(spans[-1][1])],ownerless_cases=ownerless,owned_cases=all_lines-ownerless,owned_bytes=sum(b-a for a,b,_ in ranges),ownerless_bytes=sum(b-a for a,b,o,k in blocks if not o),blocks=len(blocks),symbol_kinds=allgroups,call_edges=len(edges),kinds=kinds,stops_sha256=reasonhash.hexdigest(),owner_counts_sha256=ownershash.hexdigest(),owners_preceded_by_own_ranges={hex(k):v for k,v in active_groups.items()},witnesses=physical_witness,bands=band_info,overlays=overlays,overlay_union=len(overlayunion),overlay_matrix=overlay_matrix,overlap_witnesses=samples,named_status=targetc,named_source_combinations=overlap,named_witnesses=address_samples,targets_sha256=sha(targets),controls=controls(),runtime_authority=False,observed_gameplay=False)
    ledger=''.join(f"{Path(k).name}\t{v['sha256']}\n" for k,v in band_info.items()).encode('ascii')
    for domain,view in overlaymaps.items():
        for pc,(line,entry,s,end,width,kind,stmt) in view.items():
            for q,(sel,addr,chosen) in QUERIES.items():
                if chosen in (None,domain) and addr==(entry if sel=='--body' else pc):
                    cli_cases[q].append([domain,hex(pc),'',hex(entry),f'review/{domain}/review.cpp',line,kind,stmt.decode()])
    fixtures={q:{'argv':[sel,hex(addr)]+(['--domain',chosen] if chosen else []),'fields':QUERY_FIELDS,'ordered_cases':cli_cases[q]} for q,(sel,addr,chosen) in QUERIES.items()}
    if args.check_response:
        q,filename=args.check_response; reply=json.loads(file(Path(filename).absolute()).read_bytes())
        need(reply['runtime_authority'] is False and reply['observed_gameplay'] is False and reply['linked_index']==INDEX,'response authority/snapshot')
        need([[item.get(k) for k in QUERY_FIELDS] for item in reply['cases']]==cli_cases[q], 'response case identity, order or original coordinates')
    evidence['historical_gap_admissions']=dict(owners=len(approved),ranges=len(reclaimed),bytes=sum(b-a for a,b,_ in reclaimed),cases=sum(measure[o][0] for o in approved),prior_gaps=len(before_gaps),prior_gap_table=before_cat['files']['gaps.tsv'],prior_index=precursor['baseline_index'])
    evidence['cases_before_owner_entry']=earlier
    evidence['ownerless_explicit_stops']=orphan_stops
    evidence['layers_sha256']=sha(layer_table)
    evidence['cli_case_counts']={q:len(c) for q,c in cli_cases.items()}
    evidence['block_graph_sha256']=sha(graph)
    evidence['overlap_pairs_sha256']=sha(overlap_rows)
    evidence['overlap_literal_comparisons']=comparisons
    evidence['band_ledger_sha256']=sha(ledger)
    evidence['bands_concatenated_sha256']=concatenated.hexdigest()
    if args.out:
        out=Path(args.out);(out/'targets.tsv').write_bytes(targets)
        (out/('post.json' if post else 'pre.json')).write_text(json.dumps(evidence,indent=2,sort_keys=True)+'\n',encoding='ascii',newline='\n')
        (out/'bands.sha256').write_bytes(ledger)
        (out/'blocks.tsv').write_bytes(graph)
        (out/'overlap-pairs.tsv').write_bytes(overlap_rows)
        (out/'layers.tsv').write_bytes(layer_table)
        (out/'cli.json').write_text(json.dumps(fixtures,indent=2)+'\n',encoding='ascii',newline='\n')
    print(json.dumps({k:evidence[k] for k in ('mode','cases','owners','ownerless_cases','blocks','symbol_kinds','kinds','named_status','targets_sha256','overlay_matrix')},sort_keys=True))


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',required=True);p.add_argument('--baseline',required=True);p.add_argument('--baseline-sha',required=True);p.add_argument('--baseline-index-sha',required=True);p.add_argument('--baseline-catalog-sha',required=True);p.add_argument('--post');p.add_argument('--post-sha');p.add_argument('--out');p.add_argument('--check-response',nargs=2,metavar=('FIXTURE','JSON'));a=p.parse_args()
    try:
        need(bool(a.post)==bool(a.post_sha),'post path and external pin required together');verify(a)
    except (ValueError,KeyError,OSError,StopIteration) as exc:
        sys.exit('rejected: '+str(exc))
