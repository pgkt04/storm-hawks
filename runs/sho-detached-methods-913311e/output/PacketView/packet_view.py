"""Independent W43 read-only structural evidence checker. Never imports a lift tool."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
import json
from pathlib import Path
import re
from struct import unpack_from

W42 = Path('runs/sho-gap-methods-913311e')
W43 = Path('runs/sho-detached-methods-913311e')
ORIGINAL_GAPS = Path('runs/sho-backward-methods-913311e/generated/gaps.tsv')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {'image':'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
        'trial/index.json':'91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
        'trial/packets.jsonl':'6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
        'seeds.tsv':'77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f',
        'proposed.tsv':'70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38',
        'published_sites':'771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b',
        'publication':'33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23',
        'generated.json':'1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7',
        'export/functions.tsv':'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142',
        'inspection.tsv':'d6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a',
        'original_gaps':'2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'}
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
RANGES = 'entry\tranges'
GAPS = 'start\tend_exclusive\tbytes\tsha256'
LABEL = re.compile(r'[A-Z][A-Z0-9_]*(?:\.[A-Z0-9_]+)*\Z')
CASE = re.compile(r'case (0x[0-9a-f]+):\Z')


def need(ok, what):
    if not ok:
        raise ValueError(what)


def sha(b):
    return sha256(b).hexdigest()


def canonical(root, arg, rel):
    path = root / arg
    expected = root / rel
    need(path.resolve(strict=True) == expected and expected.resolve(strict=True) == expected,
         'noncanonical location: ' + str(arg))
    return expected


def local(directory, name):
    p = directory / name
    need(p.resolve(strict=True) == p and p.is_file(), 'noncanonical evidence member: ' + str(p))
    return p


def pinned(directory, name, digest):
    b = local(directory, name).read_bytes()
    need(sha(b) == digest, 'pin mismatch: ' + str(name))
    return b


def json_record(raw):
    def unique(pairs):
        d = {}
        for k,v in pairs:
            need(k not in d, 'duplicate JSON key')
            d[k] = v
        return d
    def reject(x):
        raise ValueError('invalid JSON constant: ' + x)
    return json.loads(raw, object_pairs_hook=unique, parse_constant=reject)


def lines(raw):
    need(raw.endswith(b'\n') and b'\r' not in raw and raw.isascii(), 'not ASCII LF')
    return raw[:-1].decode('ascii').split('\n')


def table(raw, header):
    rows = lines(raw)
    need(rows.pop(0) == header, 'table header: ' + header)
    n = 1 + header.count('\t')
    for s in rows:
        fields = s.split('\t')
        need(len(fields) == n, 'table field count')
        yield fields


def addr(s):
    n = int(s, 16)
    need(hex(n) == s and 0 <= n <= 0xffffffff, 'noncanonical address')
    return n


def number(x, a=0, b=0xffffffff):
    return type(x) is int and a <= x <= b


def encode(obj):
    return json.dumps(obj, ensure_ascii=True, separators=(',', ':')).encode('ascii') + b'\n'


def literal_hex(s):
    need(type(s) is str, 'hex field type')
    b = bytes.fromhex(s)
    need(b.hex() == s, 'noncanonical hex')
    return b


def spans_text(spans):
    return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in spans)


def geometry(spans, e, limit):
    need(type(spans) is list and spans and all(type(s) is list and len(s)==2 and
         all(number(v) for v in s) and s[0]<s[1] for s in spans), 'body spans')
    need(spans[0][0]==e and all(x[1]<y[0] for x,y in zip(spans, spans[1:])), 'span order or entry')
    return [(a,min(b,limit)) for a,b in spans if a<limit]


def choose(bodies, proposed, roster):
    def check(raw):
        entries = []
        for es,rs in table(raw,RANGES):
            e = addr(es)
            need(e in bodies and bodies[e]['complete'] is True and bodies[e]['contained'] is True and
                 rs == spans_text(bodies[e]['ranges']), 'held/partial/foreign roster member')
            entries.append(e)
        need(entries == sorted(set(entries)), 'duplicate/unordered roster')
        return set(entries)
    active,selected = check(proposed),check(roster)
    eligible = {e for e,d in bodies.items() if d['complete'] is True and d['contained'] is True}
    need(selected == eligible - active, 'residual is not exact complement')
    return active, selected


def section_reader(image):
    pe = unpack_from('<I',image,60)[0]
    need(image[:2]==b'MZ' and image[pe:pe+4]==b'PE\0\0' and unpack_from('<H',image,pe+4)[0]==0x14c,
         'original PE identity')
    opt = pe+24
    base, = unpack_from('<I',image,opt+28)
    count, = unpack_from('<H',image,pe+6)
    opts, = unpack_from('<H',image,pe+20)
    need(unpack_from('<H',image,opt)[0]==0x10b and base==0x400000, 'PE32 base')
    sections = []
    for i in range(count):
        pos = opt+opts+40*i
        vs,rva,rs,ro = unpack_from('<4I',image,pos+8)
        sections.append((base+rva,base+rva+min(vs,rs),ro,image[pos:pos+8].rstrip(b'\0')))
    def get(a,b,code=False):
        match = [(lo,ro) for lo,hi,ro,name in sections if lo<=a<b<=hi and (not code or name==b'.text')]
        need(len(match)==1, 'missing/ambiguous raw PE section')
        (lo,ro), = match
        return memoryview(image)[ro+a-lo:ro+b-lo]
    return get


def seeds(raw, read_at, original_gaps):
    out, cells = {},set()
    for es,ls,gs,zs,cs in table(raw,'entry\tlimit\tgap\tend\tcells'):
        e,l,g,z = map(addr, (es,ls,gs,zs))
        need((g,z) in original_gaps and g<=e<l<=z, 'seed origin gap/window')
        v = [addr(c) for c in cs.split(',')]
        need(v==sorted(set(v)) and not cells.intersection(v) and e not in out, 'duplicate seed/cell')
        for cell in v:
            need(cell%4==0 and read_at(cell,cell+4) == e.to_bytes(4,'little'), 'literal seed origin')
        cells.update(v)
        out[e] = (l,g,z)
    es = list(out)
    need(es==sorted(es),'seed order')
    for i,e in enumerate(es):
        l,g,z = out[e]; nxt = es[i+1] if i+1 < len(es) else z
        need(l==min(nxt,z) and (nxt>=z or out[nxt][1:]==(g,z)), 'next seed clipping')
    return out,len(cells)


def make_node(node, is_out=False):
    need(type(node) is list and len(node)==3, 'varnode shape')
    space,val,size = node
    need(space in ('ram','register','unique','const') and not (is_out and space=='const') and
         number(val,0,0xffffffffffffffff) and number(size,1,0x7fffffff), 'ordinary varnode')


def typed(mnemonic, ops, widths):
    need(type(mnemonic) is str and LABEL.fullmatch(mnemonic) and type(ops) is list, 'instruction shape')
    nload = nstore = 0
    for op in ops:
        need(type(op) is list and len(op)==3, 'operation shape')
        name,out,ins = op
        need(type(name) is str and LABEL.fullmatch(name) and type(ins) is list, 'operation fields')
        if out is not None:
            make_node(out, True)
        if name in ('LOAD','STORE'):
            store = name=='STORE'
            need(len(ins)==2+store and (out is None)==store, 'typed memory arity')
            token = ins[0]
            need(type(token) is list and len(token)==3 and token[:2]==['space','ram'] and
                 number(token[2],0,0), 'typed memory space')
            nload += not store; nstore += store
            for operand in ins[1:]:
                make_node(operand)
        else:
            for operand in ins:
                make_node(operand)
    need(len(widths)==nload+nstore and all(1<=w<=8 for w in widths), 'selector sidecar cardinality/width')
    return nload,nstore


def packets(raw, idx, windows, read_at, bodies, active, selected):
    points, seen, detail = [],defaultdict(list),{}
    counts = defaultdict(Counter); cat_hash = defaultdict(sha256); ledger = defaultdict(sha256)
    by_entry=defaultdict(Counter); entry_hash=defaultdict(sha256); entry_ledger=defaultdict(sha256)
    past = -1
    for raw_line in lines(raw):
        q = json_record(raw_line)
        need(type(q) is list and len(q)==4,'packet envelope')
        e,row,w,raw_hex = q
        need(number(e) and e in windows and type(row) is list and len(row)==4,'entry/row')
        pc,n,m,ops = row
        need(number(pc) and number(n,1,15) and e<=pc and past<=pc and pc+n<=windows[e][0], 'packet geometry')
        data = literal_hex(raw_hex); widths = literal_hex(w)
        need(len(data)==n and data==read_at(pc,pc+n,True),'packet raw origin')
        load,store = typed(m,ops,widths)
        past=pc+n
        spans=seen[e]
        if spans and spans[-1][1]==pc:
            spans[-1]=(spans[-1][0],past)
        else:
            spans.append((pc,past))
        k = 'active' if e in active else 'selected' if e in selected else 'incomplete'
        end=bodies[e]['ranges'][-1][1]
        points.append((pc,n,e,len(ops),m,k,end))
        last = ops[-1] if ops else None
        literal = last[2][0] if last and last[0] in ('BRANCH','CBRANCH','CALL') and last[2] else None
        target = hex(literal[1]) if literal and literal[0]=='ram' else ''
        detail[pc] = (target,ops)
        counts[k].update(rows=1,bytes=n,ops=len(ops),selector_bytes=len(widths),selector_rows=bool(widths),
                         loads=load,stores=store)
        counts[k].update('width_'+str(w) for w in widths)
        cat_hash[k].update((raw_line+'\n').encode('ascii'))
        identity=encode([pc,n,e,len(ops),m,end]); ledger[k].update(identity)
        if k=='selected':
            by_entry[e].update(rows=1,bytes=n,ops=len(ops),loads=load,stores=store,
                               selector04=widths.count(4),selector08=widths.count(8))
            entry_hash[e].update((raw_line+'\n').encode('ascii')); entry_ledger[e].update(identity)
    need(len(points)==idx['rows'] and seen.keys()==bodies.keys(), 'packet census')
    for e in bodies:
        body = bodies[e]; limit=windows[e][0]
        need(set(body)=={'ranges','contained','complete'} and type(body['complete']) is bool
             and type(body['contained']) is bool,'body fields')
        inside=geometry(body['ranges'],e,limit)
        need(inside==seen[e] and body['contained'] is (body['ranges'][-1][1]<=limit) and
             body['complete'] is (list(map(tuple,body['ranges']))==seen[e]), 'packet / signed span mismatch')
    return points,{k:{**c,'packet_bytes_sha256':cat_hash[k].hexdigest(),'ledger_sha256':ledger[k].hexdigest()}
                   for k,c in counts.items()},detail,{
                       hex(e):{**c,'ranges':spans_text(bodies[e]['ranges']),'packet_sha256':entry_hash[e].hexdigest(),
                               'ledger_sha256':entry_ledger[e].hexdigest()} for e,c in by_entry.items()}


def match_active(rows, points, detail, exterior=None):
    """Merge ordered intervals so starts inside an active instruction cannot escape a check."""
    i = count = active_rows = 0
    past = 0
    for row in rows:
        f = row.split(b'\t',2)
        need(len(f)==3,'active site width')
        va = int(f[0],16); end=va+int(f[1]); count+=1
        need(past<=va<end,'active site order'); past=end
        if exterior is not None:
            for (a,b), island_rows in exterior.items():
                if va<b and a<end:
                    ff=row.rstrip(b'\n').decode('ascii').split('\t')
                    need(a<=va<end<=b and len(ff)==8,'partial published island case')
                    island_rows.append({'pc':hex(va),'end':hex(end),'owner':ff[3],'kind':ff[5]})
        while i<len(points) and points[i][0]+points[i][1]<=va:
            need(points[i][5]!='active','missing published site'); i+=1
        if i<len(points) and points[i][0]<end:
            pc,n,e,nops,m,k,_=points[i]; fields=row.rstrip(b'\n').decode('ascii').split('\t')
            need(k=='active' and len(fields)==8 and fields[:5]==[hex(pc),str(n),str(nops),hex(e),m] and
                 fields[6]==detail[pc][0],
                 'unlisted overlap or mismatched published site')
            active_rows+=1; i+=1
    need(all(p[5]!='active' for p in points[i:]),'missing trailing published site')
    return count,active_rows


def intersects(points, start, end, prev):
    while prev<len(points) and points[prev][0]+points[prev][1]<=start:
        prev+=1
    j=prev
    while j<len(points) and points[j][0]<end:
        yield points[j]; j+=1


def catalog_members(raw, bodies, active, points, generated):
    h='entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
    if generated: h+='\tinstructions\tops\tstops'
    found=set(); ranges=[]; counts=Counter(p[2] for p in points if p[5]=='active')
    for row in table(raw,h):
        es,_,_,_,bs,rs=row[:6]; e=int(es,16)
        if e in bodies:
            need(e in active and e not in found and rs==spans_text(bodies[e]['ranges']) and
                 int(bs)==sum(b-a for a,b in bodies[e]['ranges']), 'wrong published owner/ranges')
            if generated: need(int(row[6])==counts[e],'published owner instruction count')
            found.add(e)
        for r in rs.split(';'):
            a,b=r.split('-');ranges.append((int(a,16),int(b,16)+1,e))
    need(found==active,'published owner set')
    i=0
    for a,b,owner in sorted(ranges):
        while i<len(points) and points[i][0]+points[i][1]<=a:
            i+=1
        for pc,n,e,_,_,k,_ in intersects(points,a,b,i):
            need(k=='active' and owner==e and a<=pc<pc+n<=b,'published span intersects unlisted packet')


def subtract_gaps(before, cut):
    """Subtract complete signed published spans, not outer envelopes of split entries."""
    result=[]; j=0
    for a,b in before:
        while j<len(cut) and cut[j][0]<b:
            lo,hi=cut[j]
            need(a<=lo<hi<=b,'published spans outside original gap or overlapping')
            if a<lo:result.append((a,lo))
            a=hi;j+=1
        if a<b:result.append((a,b))
    need(j==len(cut),'published span beyond final original gap')
    return result


def gaps(raw, data, points, read_at, expected):
    offset=i=checked=count=0; last=-1
    for aa,bb,size,dig in table(raw,GAPS):
        a,b=addr(aa),addr(bb); n=b-a
        need(count<len(expected) and expected[count]==(a,b),'extra/lost/split published gap')
        count+=1
        need(n>0 and a>last and str(n)==size,'active gap order/size');last=b
        piece = memoryview(data)[offset:offset+n]; offset+=n
        need(len(piece)==n and sha(piece)==dig and piece==read_at(a,b,True),'active unlisted byte identity')
        while i<len(points) and points[i][0]+points[i][1]<=a: i+=1
        for pc,n,_,_,_,k,_ in intersects(points,a,b,i):
            need(a<=pc<pc+n<=b and k!='active','unlisted gap / packet mismatch')
            checked+=1
    need(count==len(expected) and len(data)==offset and checked==sum(p[5]!='active' for p in points),'unlisted gap byte coverage')
    return checked


def post_geometry(site_bytes,location_bytes,source,points,detail):
    pts=[p for p in points if p[5]=='selected']
    src=lines(source)
    case_lines=[]; markers=[]
    for i,s in enumerate(src):
        if s.lstrip().startswith('case '):
            match=CASE.fullmatch(s); need(match is not None,'noncanonical case')
            case_lines.append((i+1,addr(match.group(1))))
        if s.lstrip().startswith('// guest '): markers.append(i+1)
    need(markers==[line+1 for line,pc in case_lines],'orphan/missing guest marker')
    site_rows=list(table(site_bytes,SITES)); loc_rows=list(table(location_bytes,'entry\tend\tpc\tline'))
    need(len(site_rows)==len(loc_rows)==len(pts)==len(case_lines), 'post row/case count')
    ledger=sha256(); kinds=Counter(); stops=Counter(); per_entry=defaultdict(sha256)
    for p,fields,loc,(line,case) in zip(pts,site_rows,loc_rows,case_lines):
        pc,n,e,nops,m,_,end=p;k=fields[5]
        need(fields[:5]==[hex(pc),str(n),str(nops),'',m] and k and case==pc and line<len(src) and
             src[line]==f'// guest {hex(pc)} size={n} ops={nops} kind={k}', 'post case/site/packet mismatch')
        need(loc==[hex(e),hex(end),hex(pc),str(line)],'wrong post location')
        target,ops = detail[pc]
        need(fields[6]==target and k in ('branch','native','ret','stop') and (m!='CALL' or k=='stop'),
             'invented target/authority or non-stopped CALL')
        reason=fields[7]
        if k=='stop':
            expected=f'return stop({hex(pc)},{json.dumps(m)},{json.dumps(reason)}); // '+encode(ops)[:-1].decode('ascii')
            need(reason and line+1<len(src) and src[line+1]==expected, 'stop reason/operands missing or changed')
            stops[reason]+=1
        else:
            need(not reason,'reason on non-stop')
        identity=encode([case,int(fields[1]),addr(loc[0]),int(fields[2]),fields[4],addr(loc[1])])
        ledger.update(identity); per_entry[loc[0]].update(identity)
        kinds[k]+=1
    kernels = [line.split('(',1)[0].split()[1] for line in src
               if line.startswith(('bool op_','void op_')) and line.endswith(' {')]
    need(len(kernels)==len(set(kernels)),'duplicate kernel definition')
    return {'ledger_sha256':ledger.hexdigest(),'kinds':dict(kinds),'stops':dict(stops),'kernels':len(kernels),'sites.tsv':sha(site_bytes),
            'locations.tsv':sha(location_bytes),'review.cpp':sha(source),'rows':len(pts),
            'entry_ledgers':{e:h.hexdigest() for e,h in per_entry.items()}}


def post_manifest(blob, post, n_entries, index_sha):
    obj=json_record(blob)
    expected={'schema':1,'scope':'detached-source-only','runtime_authority':False,'linked':False,
              'predecessor_index':index_sha,'roster':PINS['inspection.tsv'],'trial':PINS['trial/packets.jsonl'],
              'owners':PINS['export/functions.tsv'],'files':{k:post[k] for k in ('review.cpp','sites.tsv','locations.tsv')},
              'entries':n_entries,'rows':post['rows'],'kinds':post['kinds'],'stops':post['stops'],'kernels':post['kernels']}
    need(json.dumps(obj,sort_keys=True)==json.dumps(expected,sort_keys=True),'manifest identity/counts/digests')


def audit(a):
    root=Path(a.root).resolve(strict=True); base=canonical(root,a.baseline,W42/'generated')
    roster=canonical(root,a.roster,W43/'inspection.tsv'); package=base.parent
    need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==
         tuple(PINS[k] for k in ('published_sites','generated.json','publication','inspection.tsv')), 'unexpected canonical W42/W43 pin')
    ix=json_record(pinned(package,'INDEX.json',a.baseline_index_sha))
    cat=json_record(pinned(base,'generated.json',a.baseline_catalog_sha))
    need(ix['input_sha256']==PINS['image'] and ix['live_clearance'] is False and ix['observed_gameplay'] is False and
         ix['export']==(W42/'export').as_posix() and ix['integrity']['generated/generated.json']==a.baseline_catalog_sha
         and ix['integrity']['generated/sites.tsv']==cat['files']['sites.tsv']==a.baseline_sha, 'index/catalog/input binding')
    need(cat['inputs']['client']==PINS['image'] and cat['inputs']['functions']==PINS['export/functions.tsv'], 'catalog source binding')
    for name in ['trial/index.json','trial/packets.jsonl','seeds.tsv','proposed.tsv']:
        need(cat['inputs']['compiler'][(W42/name).as_posix()]==PINS[name], 'trial/compiler origin')
    image=pinned(root,IMAGE,PINS['image']);read_at=section_reader(image)
    original=pinned(root,ORIGINAL_GAPS,PINS['original_gaps'])
    prior=[(addr(x[0]),addr(x[1])) for x in table(original,GAPS)]
    window,cells=seeds(pinned(package,'seeds.tsv',PINS['seeds.tsv']),read_at,set(prior))
    idx=json_record(pinned(package,'trial/index.json',PINS['trial/index.json']))
    need(set(idx)=={'authorized','bodies','gaps','held','image','packets','rollback_verified','rows','seeds'} and
         idx['authorized'] is False and idx['rollback_verified'] is True and idx['held']=={} and
         [idx[k] for k in ('image','seeds','packets','gaps')]==[PINS[k] for k in ('image','seeds.tsv','trial/packets.jsonl','original_gaps')], 'trial identity/rollback')
    bodies={addr(k):v for k,v in idx['bodies'].items()}
    need(set(bodies)==set(window),'seed/index roster')
    active,selected=choose(bodies,pinned(package,'proposed.tsv',PINS['proposed.tsv']),pinned(roster.parent,roster.name,a.roster_sha))
    held=set(bodies)-active-selected
    need(len(active)==29 and len(selected)==95 and held=={0x721040}, 'W43 exact partition')
    pp=pinned(package,'trial/packets.jsonl',PINS['trial/packets.jsonl'])
    points,partition,detail,per_entry=packets(pp,idx,window,read_at,bodies,active,selected)
    need(len(points)==3789 and partition['selected']['rows']==3318,'W43 packet census')
    catalog_members(pinned(package,'export/functions.tsv',PINS['export/functions.tsv']),bodies,active,points,False)
    catalog_members(pinned(base,'functions.tsv',cat['files']['functions.tsv']),bodies,active,points,True)
    cut=sorted((lo,hi) for e in active for lo,hi in bodies[e]['ranges'])
    complement=subtract_gaps(prior,cut)
    n_gaps=gaps(pinned(base,'gaps.tsv',cat['files']['gaps.tsv']),pinned(base,'unlisted.bin',cat['files']['unlisted.bin']),points,read_at,complement)
    exterior={(max(a,window[e][0]),b):[] for e in held for a,b in bodies[e]['ranges'] if b>window[e][0]}
    with local(base,'sites.tsv').open('rb') as f:
        digest=sha256();header=f.readline();digest.update(header)
        need(header==(SITES+'\n').encode('ascii'),'published sites header')
        def body():
            for row in f:
                digest.update(row);yield row
        n_sites,match=match_active(body(),points,detail,exterior)
        need(digest.hexdigest()==a.baseline_sha,'published sites seal')
    for (lo,hi),observed in exterior.items():
        need(observed and observed[0]['pc']==hex(lo) and observed[-1]['end']==hex(hi) and
             all(x['end']==y['pc'] for x,y in zip(observed,observed[1:])), 'unaccounted external island')
    receipt={'scope':'Inspection only. No execution, permission, or activation.',
             'inputs':PINS,'active_tables':{k:cat['files'][k] for k in ('functions.tsv','gaps.tsv','unlisted.bin','sites.tsv')},
             'trial':{'bodies':len(bodies),'cells':cells,'rows':len(points),'packet_spans':sum(len(d['ranges']) for d in bodies.values()),
                      'incomplete':{hex(e):{'limit':hex(window[e][0]),'signed_half_open':[[hex(a),hex(b)] for a,b in bodies[e]['ranges']],
                                  'packet_half_open':[[hex(a),hex(b)] for a,b in geometry(bodies[e]['ranges'],e,window[e][0])]} for e in held}},
             'counts':{'published_bodies':len(active),'inspection_bodies':len(selected),'incomplete_bodies':len(held),
                 'inspection_spans':sum(len(bodies[e]['ranges']) for e in selected),'active_site_count':n_sites,'published_packet_sites':match,'active_gap_packet_sites':n_gaps},
             'active_gap_subtraction':{'original_gaps':len(prior),'original_bytes':sum(hi-lo for lo,hi in prior),
                 'removed_complete_spans':len(cut),'removed_bytes':sum(hi-lo for lo,hi in cut),
                 'remaining_gaps':len(complement),'remaining_bytes':sum(hi-lo for lo,hi in complement)},
             'external_island_published_sites':{f'{a:#x}-{b:#x}':v for (a,b),v in exterior.items()},
             'discontiguous_complete_ranges':{hex(e):spans_text(d['ranges']) for e,d in bodies.items() if d['complete'] and len(d['ranges'])>1},
             'partition':partition,'inspection_bodies':per_entry}
    if a.post:
        path=canonical(root,a.post,W43/'sources')
        need({x.name for x in path.iterdir()}=={'sites.tsv','locations.tsv','review.cpp','manifest.json'},'extra/missing post file')
        post=post_geometry(*(local(path,f).read_bytes() for f in ('sites.tsv','locations.tsv','review.cpp')),points,detail)
        manifest=pinned(path,'manifest.json','011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c')
        post_manifest(manifest,post,len(selected),a.baseline_index_sha)
        post['manifest.json']=sha(manifest)
        need(post['ledger_sha256']==partition['selected']['ledger_sha256'] and
             post['entry_ledgers']=={e:r['ledger_sha256'] for e,r in per_entry.items()}, 'pre/post ledger disagreement')
        receipt['post']=post
    return receipt


def main():
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('root','baseline','baseline-sha','baseline-catalog-sha','baseline-index-sha','roster','roster-sha'):
        p.add_argument('--'+k,required=True)
    p.add_argument('--post')
    a=p.parse_args()
    try: print(json.dumps(audit(a),indent=2,sort_keys=True))
    except (ValueError,KeyError,IndexError,TypeError,OSError) as exc:
        p.exit(1,'REJECT: '+str(exc)+'\n')


if __name__=='__main__': main()
