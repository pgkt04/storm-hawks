"""W42 ingress screen. Static records only; no translation, target execution or grants."""
import argparse
import csv
import gzip
import hashlib
import json
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path

BASE = 0x400000
TEXT = (0x401000, 0x8a4000)
W39 = 'runs/sho-source-labels-913311e'
W41 = 'runs/sho-player-method-913311e'
W42 = 'runs/sho-gap-methods-913311e'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    'pe': (IMAGE, '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'trial': (W42+'/trial/index.json', '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'),
    'packets': (W42+'/trial/packets.jsonl', '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'),
    'seeds': (W42+'/seeds.tsv', '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'),
    'labels': (W39+'/labels.tsv', '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'),
    'locations': (W39+'/checks/locations38.tsv', '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'),
    'protocols': ('runs/sho-wave1-913311e/output/EngineTypes/protocols.tsv','d8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c'),
    'gaps': (W41+'/generated/gaps.tsv', '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'),
    'switches': (W41+'/generated/switches.tsv', 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'),
    'listing': (W41+'/export/indexed/sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'regs': (W41+'/export/indexed/sho.text.jsonl.gz.registers.tsv', 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'),
    'index': (W41+'/INDEX.json','6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb'),
    'catalog': (W41+'/generated/generated.json','3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068'),
    'program': (W41+'/generated/program.cpp','d5ee4566fe8fe3983f8595f5ae714fe94b5d178f536b8ef8126ea90c33157a14'),
    'sites': (W41+'/generated/sites.tsv','237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915'),
    'owners': (W41+'/export/functions.tsv','662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c'),
}


def require(ok, msg):
    if not ok:
        raise ValueError(msg)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def signed(root, wave):
    require(wave=='W41','only the final predecessor')
    pins = PINS
    files = {}
    for key, (name, expected) in pins.items():
        path = root/name
        with path.open('rb') as fh:
            require(hashlib.file_digest(fh, 'sha256').hexdigest() == expected, 'seal '+key)
        files[key] = path
    index=json.loads(files['index'].read_bytes())
    catalog=json.loads(files['catalog'].read_bytes())
    require(index['integrity']['generated/generated.json']==pins['catalog'][1] and catalog['inputs']['functions']==pins['owners'][1] and catalog['inputs']['listing']==pins['listing'][1],'catalog linkage')
    for key in ('program','sites','gaps','switches'):
        require(catalog['files'][files[key].name]==pins[key][1],'catalog file '+key)
    return files, pins


def rows(path):
    with path.open(encoding='utf-8',newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def table(header, records):
    return (header+'\n'+''.join('\t'.join(str(x) for x in row)+'\n' for row in records)).encode('ascii')


def roster(bodies, keys):
    return table('entry\tranges', ((hex(e), ';'.join(f'{a:08x}-{b-1:08x}' for a,b in bodies[e]['ranges'])) for e in sorted(keys)))


def subset(raw, expected, bodies, allowed):
    require(expected == digest(raw),'subset digest')
    chosen = [int(line.split(b'\t')[0],16) for line in raw.splitlines()[1:]]
    require(set(chosen)<=allowed and len(chosen)==len(set(chosen)) and raw == roster(bodies,chosen),'noncanonical or denied subset')
    return chosen


def word(raw, off):
    return struct.unpack_from('<I',raw,off)[0]


def pe_layout(raw):
    pe = word(raw,60)
    opt = pe+24
    require(raw[pe:pe+4]==b'PE\0\0' and word(raw,opt+28)==BASE,'PE base')
    sec = opt+struct.unpack_from('<H',raw,pe+20)[0]
    sections = [(0,word(raw,opt+60),BASE,'headers')]
    for i in range(struct.unpack_from('<H',raw,pe+6)[0]):
        name, vs, rva, size, off = struct.unpack_from('<8sIIII',raw,sec+40*i)
        require(off==sections[-1][1], 'unmapped file span')
        sections.append((off,off+size,BASE+rva,name.rstrip(b'\0').decode('ascii')))
    require(sections[-1][1]==len(raw) and sections[1]==(TEXT[0]-BASE,TEXT[1]-BASE,TEXT[0],'.text'),'PE geometry')
    require(all(i==v-BASE for i,j,v,n in sections[:4]),'direct PE fields')
    return opt, sections


def locate(sections, offset):
    for a,b,va,name in sections:
        if a<=offset<b:
            return va+offset-a, name if offset+4<=b else name+'-cross'
    raise ValueError('unmapped')


def role_index(raw, opt):
    # Keep the address of each table cell separate from its literal and resolved target.
    cfg = word(raw,opt+96+8*10)
    require(word(raw,cfg)==72 and word(raw,opt+100+8*10)==64,'configuration extent')
    start,n = struct.unpack_from('<II',raw,cfg+64)
    resolved = {start+4*j: BASE+word(raw,start-BASE+4*j) for j in range(n)}
    installers = {BASE+m.start()-5: word(raw,m.start()-4) for m in re.finditer(bytes.fromhex('64a100000000'),raw)}
    require(all(raw[p-BASE]==0x68 for p in installers) and len(installers)==len(set(resolved.values()))==n==6870 and set(installers.values())==set(resolved.values()),'FS/table join')
    unwind,catch,filters = set(),set(),set()
    nfunc = 0
    for m in re.finditer(bytes.fromhex('22059319'),raw):
        nfunc += 1
        nw,uw,nt,tr = struct.unpack_from('<4I',raw,m.start()+4)
        for j in range(nw):
            unwind.add(word(raw,uw-BASE+8*j+4))
        for j in range(nt):
            nc,c = struct.unpack_from('<II',raw,tr-BASE+20*j+12)
            for k in range(nc):
                catch.add(word(raw,c-BASE+16*k+12))
    unwind.discard(0)
    ntables = 0
    for off in range(0x4a4000,0x60d000,4):
        a,b,c,d,level = struct.unpack_from('<5i',raw,off)
        if not (-65536<a<0 and not b and -65536<c<0 and not d and level==-2):
            continue
        k=off+16
        while word(raw,k)==0xfffffffe:
            f,t = struct.unpack_from('<II',raw,k+4)
            if not (TEXT[0]<=t<TEXT[1] and (not f or TEXT[0]<=f<TEXT[1])):
                break
            filters.update((f,t))
            k+=12
        ntables+=int(k>off+16)
    filters.discard(0)
    denied = set(resolved.values())|unwind|catch|filters
    require((nfunc,len(unwind),len(catch),ntables,len(filters),len(denied))==(6869,14773,1457,9,16,23116),'role census')
    tls = word(raw,opt+96+9*8)
    callbacks = word(raw,tls+12)
    require(not word(raw,callbacks-BASE),'TLS callbacks')
    anchors = {BASE+word(raw,opt+16)}|{BASE+word(raw,opt+96+8*j) for j in range(16) if word(raw,opt+96+8*j)}
    constructors={word(raw,x-BASE) for x in range(0x8a4a48,0x8a68d0,4)}-{0}
    cinit=struct.unpack_from('<III',raw,0x8a68d4-BASE)
    require(cinit==(0,0x694ec8,0x6958aa) and len(constructors)==1301,'initializer roots')
    return resolved, installers, denied, anchors|constructors|set(cinit[1:])


def structural_rvas(raw,opt,sections,resolved):
    fields={p-BASE for p in resolved}
    fields.update((opt+16,opt+20,opt+24))
    fields.update(opt+224+40*j+12 for j in range(len(sections)-1))
    fields.update(p for p in range(opt+96,opt+224,8) if word(raw,p))
    descriptor=word(raw,opt+104)
    names=0
    while word(raw,descriptor):
        fields.update((descriptor,descriptor+12,descriptor+16))
        for off in (word(raw,descriptor),word(raw,descriptor+16)):
            while word(raw,off):
                if word(raw,off)<0x80000000:
                    fields.add(off)
                    names+=1
                off+=4
        descriptor+=20
    resource=sections[-1][0]
    pending=[resource]
    directories=set()
    leaves=set()
    while pending:
        start=pending.pop()
        require(start not in directories,'resource cycle')
        directories.add(start)
        for j in range(sum(struct.unpack_from('<HH',raw,start+12))):
            ref=word(raw,start+20+8*j)
            child=resource+(ref&0x7fffffff)
            if ref>>31:
                pending.append(child)
            else:
                leaves.add(child)
    fields.update(leaves)
    require((len(fields),names,len(directories),len(leaves))==(8143,1204,19,11),'structural RVA census')
    return fields


def old_edges(files,watch,holds):
    frames=set()
    edges=0
    with files['program'].open('rb') as inp:
        for line in inp:
            if b'> edges{{' in line:
                break
        for line in inp:
            if line==b'}};\n':
                break
            parts=line.strip()[1:-2].split(b',')
            require(len(parts) in (3,7),'edge fields')
            addrs=[int(t,0) for t in parts[:3]+parts[5:]]
            if len(parts)==7:
                frames.update(addrs)
            for p in addrs:
                if p in watch:
                    holds[watch[p]].add('old-edge-role')
            edges+=1
    require(edges==61410 and len(frames)==36,'signed table census')
    return frames


def absolute(raw, watch, cells):
    # All four alignments, including straddled file/section words. Add-base arithmetic is
    # diagnostic only outside typed PE fields, never a declaration that a word is an RVA.
    view = memoryview(raw)
    for alignment in range(4):
        chunk=view[alignment:len(raw)-(len(raw)-alignment)%4]
        for i,(v,) in enumerate(struct.iter_unpack('<I',chunk)):
            if v in watch:
                yield i*4+alignment,'va',v
            if v in cells:
                yield i*4+alignment,'cell',v
            if v+BASE in watch:
                yield i*4+alignment,'numeric-rva',v+BASE


def relative(raw, watch):
    # Serialized rel8 and rel32 patterns, including overlapping matches at non-starts.
    pattern=re.compile(rb'[\x0f\x70-\x7f\xe0-\xe3\xe8\xe9\xeb]')
    for m in pattern.finditer(raw, TEXT[0]-BASE, TEXT[1]-BASE):
        p=m.start()
        tag=raw[p]
        if tag==15:
            if not 128<=raw[p+1]<=143:
                continue
            size=6
        else:
            size=5 if tag in (232,233) else 2
        d = struct.unpack_from('<b',raw,p+1)[0] if size==2 else struct.unpack_from('<i',raw,p+size-4)[0]
        t=(BASE+p+size+d)&0xffffffff
        if t in watch:
            yield BASE+p,size,t


def trial(files, raw, holds):
    index=json.loads(files['trial'].read_bytes())
    require(index['authorized'] is False and index['rollback_verified'] is True,'trial status')
    bodies={int(k,0):v for k,v in index['bodies'].items()}
    watch={}
    for e,b in bodies.items():
        if b['complete'] is not True or b['contained'] is not True:
            holds[e].add('outside-trial')
        for lo,hi in b['ranges']:
            for p in range(lo,hi):
                require(p not in watch,'overlapping ranges')
                watch[p]=e
    gaps={(int(r['start'],0),int(r['end_exclusive'],0)):r for r in rows(files['gaps'])}
    loc={int(r['target'],0) for r in rows(files['locations']) if r['status']=='gap'}
    cells={}
    for r in rows(files['seeds']):
        e,limit,a,b=(int(r[k],0) for k in ('entry','limit','gap','end'))
        require(e in loc and a<=e<limit<=b and (a,b) in gaps and digest(raw[a-BASE:b-BASE])==gaps[a,b]['sha256'],'gap identity')
        if any(lo<e or hi>limit for lo,hi in bodies[e]['ranges']):
            holds[e].add('outside-seed')
        for cs in r['cells'].split(','):
            c=int(cs,0)
            require(c not in cells and not c%4 and word(raw,c-BASE)==e,'cell identity')
            cells[c]=e
    labels={}
    for r in rows(files['labels']):
        target=int(r['target'],0)
        if target not in watch:
            continue
        k=(r['source'],r['role'])
        offsets={('members','method'):4,('slots','slot'):0,('protocols','protocol'):0}
        require(k in offsets,'unknown label')
        c=int(r['witness'],0)+offsets[k]
        require(c not in labels and cells.get(c)==target,'origin witness')
        labels[c]=r
    require(set(cells)==set(labels) and set(cells.values())==set(bodies),'missing origin')
    packets={}
    bytepc={}
    for line in files['packets'].open('rb'):
        e,(pc,n,m,ops),sel,encoded=json.loads(line)
        require(pc not in packets and raw[pc-BASE:pc-BASE+n].hex()==encoded,'packet bytes')
        for p in range(pc,pc+n):
            require(watch.get(p)==e and p not in bytepc,'packet owner')
            bytepc[p]=pc
        packets[pc]=(e,n,m,ops)
    require(all(p in bytepc or 'outside-trial' in holds.get(e,()) for p,e in watch.items()),'missing bytes')
    require(len(packets)==index['rows'] and len(bodies)==125,'trial coverage')
    return bodies,watch,cells,labels,packets,bytepc


def node_hits(ops, watch, near):
    for i,(op,d,src) in enumerate(ops):
        for j,node in enumerate((d,*src),-1):
            if not node or node[0] not in ('ram','const'):
                continue
            space,x,width=node
            if x in watch:
                yield i,j,x,watch[x]
            elif space=='ram' and x in near and not (j==0 and op in ('CALL','BRANCH','CBRANCH')):
                for a in range(x+1,x+width):
                    if a in watch:
                        yield i,j,a,watch[a]
                        break


def typed_kind(pc,n,m,ops,i,j,x,e,packets,fip):
    op,d,src=ops[i]
    if pc not in packets or packets[pc][0]!=e:
        return 'foreign'
    if x not in packets or packets[x][0]!=e:
        return 'outside-packet'
    if op in ('CBRANCH','BRANCH') and d is None and j==0 and src[0]==['ram',x,4]:
        return 'internal-control'
    if op=='COPY' and m in ('FLD','FSTP','FLDZ','FST') and d==fip and j==0 and src==[['const',pc,4]] and x==pc:
        return 'self-fip'
    if op=='STORE' and m=='CALL' and d is None and j==2 and i==len(ops)-2 and x==pc+n and src==[['space','ram',0],['register',16,4],['const',x,4]] and ops[-1][0] in ('CALL','CALLIND'):
        return 'resume-'+ops[-1][0]
    return 'unresolved'


def carrier_class(source,size,target,owner,old,packets,bytepc):
    if source in old:
        pc,n,ow,m,k,t=old[source]
        if pc==source:
            return 'old-start'
        if ow and all(j in old and old[j][2]==ow for j in range(source,source+size)):
            return 'owned-interior'
        return 'old-untrusted'
    if source not in bytepc:
        return 'gap-unknown'
    pc=bytepc[source]
    e,n,m,ops=packets[pc]
    if e!=owner:
        return 'foreign-trial'
    if pc!=source:
        return 'self-interior' if all(j in bytepc and packets[bytepc[j]][0]==e for j in range(source,source+size)) else 'self-boundary'
    if target not in packets or packets[target][0]!=owner:
        return 'outside-packet'
    if n==size and any(op in ('BRANCH','CBRANCH') and src and src[0]==['ram',target,4] for op,d,src in ops):
        return 'internal-control'
    return 'unmatched-start'


def metadata(files,labels,raw):
    getter={r['line']:int(r['target'],0) for r in rows(files['labels']) if r['role']=='getter' and r['source']=='members'}
    protocols={int(r['cell_va'],0):r for r in rows(files['protocols'])}
    span={}
    accepted={}
    for c,label in labels.items():
        method=label['role']=='method'
        for p in range(c-4,c+12) if method else range(c,c+4):
            require(p not in span,'descriptor overlap')
            span[p]=c
        if method:
            g=getter[label['line']]
            for delta,kind in ((4,'single'),(11,'primary'),(29,'paired')):
                pos=g+delta-BASE
                if word(raw,pos)!=c-4:
                    continue
                require(raw[pos-1]==0x68 and raw[pos+4]==0xe8 and (word(raw,pos+5)+g+delta+9)&0xffffffff==0x6f94a0 and raw[pos+9:pos+13]==bytes.fromhex('83c40cc3'),'getter field')
                accepted[g+delta]=(c-4,kind)
            require((g+4 in accepted) != (g+11 in accepted) and (g+11 in accepted)==(g+29 in accepted),'getter pair')
        elif label['role']=='protocol':
            protocol=protocols[c]
            off={'tp_as_mapping':56,'tp_as_number':48,'tp_as_sequence':52}[protocol['table_field']]
            parent=int(protocol['type_va'],0)+off
            table_address=int(protocol['table_va'],0)
            require(protocol['type']==label['scope'] and protocol['slot']==label['name'] and word(raw,parent-BASE)==table_address,'protocol parent')
            if c==table_address:
                accepted[parent]=(c,'protocol-table-parent')
    return span,accepted


def scan_old(files,watch,span,probe,holds):
    owner_rows={}
    ranges={}
    for r in rows(files['owners']):
        e=int(r['entry_va'],16)
        owner_rows[e]=r['thunk']=='1'
        parts=[]
        for pair in r['inclusive_ranges'].split(';'):
            a,b=(int(t,16) for t in pair.split('-'))
            parts.append((a,b))
            for p in range(a,b+1):
                if p in watch:
                    holds[watch[p]].add('old-owner-overlap')
        ranges[e]=parts
    old={}
    report=[]
    census=Counter()
    fip_witness={}
    numeric={**watch,**{p:0 for p in span}}
    near={a-j for a in numeric if a-1 not in numeric for j in range(1,17)}
    probe.update(watch)
    # Only materialize rows that can carry a contact. Every old typed record is checked.
    mask=bytearray(TEXT[1]-BASE+32)
    for p in probe:
        if TEXT[0]<=p<TEXT[1]:
            mask[p-BASE]=1
    with files['sites'].open('rb') as sf,gzip.open(files['listing'],'rb') as lf:
        next(sf)
        prev=0
        for sl,ll in zip(sf,lf,strict=True):
            a,ns,no,owner,mnem,kind,t,reason=sl.rstrip(b'\r\n').split(b'\t')
            pc,n,m,ops=json.loads(ll)
            require((pc,n,m.encode(),len(ops))==(int(a,16),int(ns),mnem,int(no)) and pc>=prev,'site/listing mismatch')
            prev=pc+n
            census[kind.decode()]+=1
            ow=int(owner,16) if owner else 0
            target=int(t,16) if t else 0
            if target in watch:
                holds[watch[target]].add('old-site-target')
                report.append((hex(pc),hex(ow),m,kind.decode(),reason.decode(),'site',hex(target),hex(watch[target])))
            if prev in watch:
                report.append((hex(pc),hex(ow),m,kind.decode(),reason.decode(),'adjacent',hex(prev),hex(watch[prev])))
                if not (kind==b'ret' and m=='RET' and ops[-1][0]=='RETURN'):
                    holds[watch[prev]].add('old-adjacency')
            if mask.find(b'\1',pc-BASE,prev-BASE)!=-1:
                if ow:
                    require(any(a<=pc and prev-1<=b for a,b in ranges[ow]),'old carrier extent')
                for p in range(pc,prev):
                    if p in probe:
                        old[p]=(pc,n,ow,m,kind.decode(),target)
                    if p in watch:
                        holds[watch[p]].add('old-listing-overlap')
            if m.startswith('F'):
                for i,op in enumerate(ops):
                    if op==['COPY',['register',4268,4],[['const',pc,4]]]:
                        fip_witness.setdefault((m,n,i),pc)
            for i,j,x,e in node_hits(ops,numeric,near):
                op,d,src=ops[i]
                node=d if j==-1 else src[j]
                name='typed-body' if e else 'typed-metadata'
                report.append((hex(pc),hex(ow),m,kind.decode(),f'{op}/{i}/{j}/{node[0]}/{node[2]}',name,hex(x),hex(e or span[x])))
                if e:
                    holds[e].add('old-typed-inbound')
    require(sum(census.values())==1422697,'old count')
    for r in rows(files['switches']):
        for k in r:
            for v in r[k].split(','):
                p=int(v,0)
                if p in watch:
                    holds[watch[p]].add('old-switch')
    return old,owner_rows,census,report,fip_witness


def classify_calls(packets,entries,denied,installers,installer_owners,holds):
    contacts=[]
    for pc,(e,n,m,ops) in packets.items():
        for op,d,s in ops:
            if op in ('CALLIND','BRANCHIND'):
                holds[e].add('indirect')
                contacts.append((hex(e),hex(pc),op,'','denied-indirect'))
            if op not in ('CALL','BRANCH','CBRANCH') or s[0][0]!='ram':
                continue
            x=s[0][1]
            if op!='CALL' and x in packets and packets[x][0]==e:
                continue
            kind='ordinary-entry-shape'
            if x in denied or x in installers:
                kind='handler-or-installer'
            elif x in installer_owners:
                kind='installer-owning-target'
            elif x not in entries:
                kind='not-prior-entry'
            elif entries[x]:
                kind='thunk'
            if kind!='ordinary-entry-shape':
                holds[e].add(kind)
            if op!='CALL':
                holds[e].add('external-branch')
            contacts.append((hex(e),hex(pc),op,hex(x),kind))
    return contacts


def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--root',type=Path,default=Path('.'))
    ap.add_argument('--baseline',choices=('W41',),default='W41')
    ap.add_argument('--out',type=Path,default=Path(__file__).resolve().parent)
    ap.add_argument('--approved',type=Path)
    ap.add_argument('--approved-sha')
    args=ap.parse_args()
    require(bool(args.approved)==bool(args.approved_sha),'paired approval args')
    files,pins=signed(args.root,args.baseline)
    holds=defaultdict(set)
    raw=files['pe'].read_bytes()
    opt,sections=pe_layout(raw)
    resolved,installers,denied,anchors=role_index(raw,opt)
    bodies,watch,cells,labels,packets,bytepc=trial(files,raw,holds)
    anchors.update(old_edges(files,watch,holds))
    rva=structural_rvas(raw,opt,sections,resolved)
    span,accepted=metadata(files,labels,raw)
    for p in (denied|set(installers)|anchors)&watch.keys():
        holds[watch[p]].add('denied-role')
    fields=sorted(absolute(raw,watch,span))
    rel=list(relative(raw,watch))
    probe=set(installers)
    for p in installers:
        probe.update(range(p,p+11))
    for p,n,t in rel:
        probe.update(range(p,p+n))
    for offset,k,v in fields:
        p,name=locate(sections,offset)
        if name.startswith('.text'):
            probe.update(range(p-1,p+10))
    old,entries,census,inbound,fip_witness=scan_old(files,watch,span,probe,holds)
    installer_owners={old[p][2] for p in installers if p in old and old[p][2]}
    calls=classify_calls(packets,entries,denied,installers,installer_owners,holds)
    typed=[]
    operands=[]
    near={a-j for a in watch if a-1 not in watch for j in range(1,17)}
    mapped=[(v,v+max(b-a,word(raw,opt+224+40*ix+8)),name) for ix,(a,b,v,name) in enumerate(sections[1:])]
    fip,=[['register',int(r['offset'],0),int(r['bytes'])] for r in rows(files['regs']) if r['name']=='FPUInstructionPointer']
    for pc,(e,n,m,ops) in packets.items():
        for op,d,s in ops:
            for slot,node in enumerate((d,*s),-1):
                if not node or node[0] not in ('const','ram'):
                    continue
                tag,value,width=node
                if value in anchors or value in denied or value in installers:
                    holds[e].add('outbound-role')
                if value in span:
                    holds[e].add('outbound-metadata')
                if value in watch:
                    continue
                if slot==0 and tag=='ram' and op in ('CALL','BRANCH','CBRANCH'):
                    continue
                for begin,end,area in mapped:
                    if begin<=value<end:
                        if area=='.text':
                            holds[e].add('external-text-data')
                        operands.append((hex(e),hex(pc),hex(value),area,op,slot,tag,width))
                        break
        for i,j,x,te in node_hits(ops,watch,near):
            kind=typed_kind(pc,n,m,ops,i,j,x,te,packets,fip)
            if kind in ('foreign','outside-packet','unresolved'):
                holds[te].add('trial-'+kind)
                holds[e].add('trial-'+kind)
            precedent=''
            if kind=='self-fip':
                require((m,n,i) in fip_witness,'FIP lacks prior template')
                precedent=hex(fip_witness[m,n,i])
            typed.append((hex(e),hex(pc),m,ops[i][0],i,j,hex(x),hex(te),kind,precedent))
    words=[]
    known=set()
    good=set()
    for offset,k,v in fields:
        p,section=locate(sections,offset)
        carrier=old.get(p)
        detail=''
        if k=='cell':
            c=span[v]
            e=cells[c]
            detail='metadata-unresolved'
            if p in accepted and accepted[p][0]==v:
                detail=accepted[p][1]
                good.add(p)
                if detail!='protocol-table-parent':
                    require(old[p-1][:5]==(p-1,5,0,'PUSH','native') and old[p+4]==(p+4,5,0,'CALL','stop',0x6f94a0),'old getter evidence')
            else:
                holds[e].add('metadata-alias')
        elif k=='numeric-rva':
            e=watch[v]
            if offset in rva:
                holds[e].add('structural-rva')
                detail='typed-rva'
            else:
                detail='numeric-only'
        else:
            e=watch[v]
            if cells.get(p)==v:
                detail='registration-'+labels[p]['role']
                known.add(p)
            else:
                holds[e].add('extra-body-word')
                detail='unresolved-va' if p not in resolved else 'also-rva-field:'+hex(resolved[p])
        words.append((hex(e),hex(offset),section,hex(p),k,hex(v),hex(carrier[0]) if carrier else '',hex(carrier[2]) if carrier else '',detail))
    require(known==set(cells) and good==set(accepted),'literal census')
    for s,ow,m,k,detail,tag,dest,t in inbound:
        if tag=='typed-metadata':
            src=int(s,0)
            if not (m=='PUSH' and src+1 in accepted and accepted[src+1][0]==int(dest,0)):
                holds[cells[int(t,0)]].add('old-typed-metadata')
    windows=[]
    for src,n,x in rel:
        e=watch[x]
        tag=carrier_class(src,n,x,e,old,packets,bytepc)
        if tag not in ('internal-control','owned-interior','self-interior'):
            holds[e].add('rel-'+tag)
        row=old.get(src)
        windows.append((hex(e),hex(src),n,hex(x),hex(row[0]) if row else hex(bytepc[src]) if src in bytepc else '',hex(row[2]) if row else hex(packets[bytepc[src]][0]) if src in bytepc else '',tag))
    allowed=set(bodies)-{k for k,v in holds.items() if v}
    proposal=roster(bodies,allowed)
    if args.approved:
        chosen=subset(args.approved.read_bytes(),args.approved_sha,bodies,allowed)
        print('verified subset',len(chosen),args.approved_sha)
    outputs={
        'words.tsv':table('entry\toffset\tsection\tsource\tform\tvalue_or_resolved\told_pc\told_owner\tdisposition',words),
        'old.tsv':table('pc\towner\tmnemonic\tkind\tdetail\trelation\ttarget\tentry_or_cell',inbound),
        'relative.tsv':table('entry\tsource\tbytes\ttarget\tcarrier\towner\tdisposition',windows),
        'typed.tsv':table('entry\tpc\tmnemonic\top\tordinal\tslot\ttarget\ttarget_entry\tdisposition\tprior_template',typed),
        'operands.tsv':table('entry\tpc\tvalue\tsection\top\tslot\tspace\twidth',operands),
        'calls.tsv':table('entry\tpc\top\ttarget\tdisposition',calls),
        'held.tsv':table('entry\treasons',((hex(e),';'.join(sorted(holds[e]))) for e in sorted(set(bodies)-allowed))),
        'proposed.tsv':proposal,
    }
    summary={
        'baseline':args.baseline,'raw_offsets':len(raw)-3,'body_bytes':len(watch),
        'packet_bytes':len(bytepc),'entries':len(bodies),'proposal_count':len(allowed),
        'proposal_sha':digest(proposal),'owners':len(entries),'sites':census,
        'installers':len(installers),'installer_owners':len(installer_owners),'handlers':len(denied),
        'held_reasons':Counter(reason for reasons in holds.values() for reason in reasons),
        'raw':Counter(r[4] for r in words),'old':Counter(r[5] for r in inbound),
        'rel':Counter(r[-1] for r in windows),'calls':Counter(r[2]+'-'+r[-1] for r in calls),
    }
    summary['typed']=Counter(row[8] for row in typed)
    summary['structural_rva_fields']=len(rva)
    summary['operands']=Counter(row[3] for row in operands)
    print(json.dumps(summary,sort_keys=True))
    summary['inputs']=pins
    summary['outputs']={k:digest(v) for k,v in outputs.items()}
    outputs['summary.json']=(json.dumps(summary,indent=2,sort_keys=True)+'\n').encode('ascii')
    args.out.mkdir(parents=True,exist_ok=True)
    for name,data in outputs.items():
        (args.out/name).write_bytes(data)


if __name__=='__main__':
    main()
