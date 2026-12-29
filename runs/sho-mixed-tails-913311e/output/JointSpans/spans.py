"""Literal W46 origin and selector proof. Standard library only; data is never executed."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
import gzip
from hashlib import sha256
import json
from pathlib import Path
import struct

W42 = Path('runs/sho-gap-methods-913311e')
W43 = Path('runs/sho-detached-methods-913311e')
W46 = Path('runs/sho-mixed-tails-913311e')
W39 = Path('runs/sho-source-labels-913311e')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
OLD_GAPS = Path('runs/sho-backward-methods-913311e/generated/gaps.tsv')
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
ROSTER = '35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
PE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
GAPS = 'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
DETACHED = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
# The index is the trust root for the requested windows, packet stream and rollback status.
TRANSACTIONS = (
    ('w42-trial', W42, 'trial', 'seeds.tsv', '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'),
    ('w46-trial', W46, 'trial', 'seeds.tsv', '035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3'),
    ('w46-second', W46, 'second', 'secondary.tsv', 'ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4'),
    ('w46-last', W46, 'last', 'last.tsv', 'bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500'),
)
HEADER = b'pc\tentry\tsource\torigin\tbytes\twidths\n'
SITE_HEADER = 'va size ops owner mnemonic kind target reason'
GAP_HEADER = 'start end_exclusive bytes sha256'
LOC_HEADER = 'entry end pc line'


def require(ok, why):
    if not ok:
        raise ValueError(why)


def digest(b):
    return sha256(b).hexdigest()


def canon(root, value, desired):
    expected = root / desired
    require((root / value).resolve(strict=True) == expected == expected.resolve(strict=True), 'noncanonical path: '+str(value))
    return expected


def file(path, pin=None):
    require(path.resolve(strict=True) == path and path.is_file(), 'noncanonical member: '+str(path))
    data = path.read_bytes()
    require(pin is None or digest(data) == pin, 'digest: '+str(path))
    return data


def table(blob, header):
    rows = iter(blob.splitlines())
    require(next(rows) == '\t'.join(header.split()).encode('ascii'), 'table header: '+header)
    count = len(header.split())
    for ln in rows:
        fields = ln.decode('ascii').split('\t')
        require(len(fields) == count, 'table column count')
        yield fields


def jsonobj(b):
    def pairs(items):
        out = dict(items)
        require(len(items) == len(out), 'duplicate JSON key')
        return out
    return json.loads(b, object_pairs_hook=pairs)


def bytefield(s):
    data = bytes.fromhex(s)
    require(s == data.hex(), 'noncanonical packet hex')
    return data


class PEView:
    def __init__(self, blob):
        self.data = memoryview(blob)
        pe, = struct.unpack_from('<I', blob, 60)
        require(blob[:2] == b'MZ' and blob[pe:pe+6] == b'PE\0\0L\x01', 'not PE32/i386')
        count, = struct.unpack_from('<H', blob, pe+6)
        opts, = struct.unpack_from('<H', blob, pe+20)
        require(struct.unpack_from('<H',blob,pe+24)[0] == 0x10b, 'PE32 optional header')
        base, = struct.unpack_from('<I',blob,pe+52)
        self.sections = []
        for i in range(count):
            off = pe+24+opts+40*i
            vs, rva, raw, ptr = struct.unpack_from('<4I', blob, off+8)
            flags, = struct.unpack_from('<I', blob, off+36)
            require(ptr+raw <= len(blob), 'truncated section')
            self.sections.append((base+rva,base+rva+min(raw,vs),ptr,blob[off:off+8].rstrip(b'\0'),flags))

    def slice(self,a,b,code=True):
        hit = [(ptr+a-lo, name,flags) for lo,hi,ptr,name,flags in self.sections if lo<=a<b<=hi]
        require(len(hit)==1, 'ambiguous, virtual-only or cross-section PE interval')
        off, name, flags = hit[0]
        require(not code or (name==b'.text' and flags & 0x20000020 == 0x20000020), 'not file-backed code')
        return self.data[off:off+b-a], off


class Spans:
    # Sorted disjoint [entry,end) origins from the signed review roster. No nearest-owner inference.
    def __init__(self, spans):
        self.bounds = list(spans)
        self.starts = [a for a,_ in self.bounds]
        require(self.bounds and all(a<b and (not i or self.bounds[i-1][1]<=a) for i,(a,b) in enumerate(self.bounds)), 'unordered or overlapping spans')

    def intersect(self,a,b):
        require(a<b, 'empty interval')
        i = bisect_right(self.starts,b-1)-1
        return None if i<0 or self.bounds[i][1] <= a else self.bounds[i]

    def scope(self,a,b):
        span = self.intersect(a,b)
        require(span is None or span[0]<=a<b<=span[1], 'partial span contact')
        return None if span is None else span[0]


def roster(data):
    bounds = []
    for entry,s in table(data,'entry ranges'):
        a,z = s.split('-')
        require(int(a,16)==int(entry,16), 'start != review grouping')
        bounds.append((int(a,16),int(z,16)+1))
    return Spans(bounds)


def runs(pieces):
    """Exact half-open normalization; a hole is never filled and a shared byte is never ignored."""
    out = []
    for a,b in pieces:
        require(a<b and (not out or out[-1][1]<=a), 'overlap or empty row')
        if out and out[-1][1]==a:
            out[-1] = (out[-1][0], b)
        else:
            out.append((a,b))
    return out


def typed(row, widths):
    pc,n,m,ops = row
    require(type(pc) is int and 0<=pc<2**32 and type(n) is int and 1<=n<=15 and isinstance(m,str) and m and isinstance(ops,list), 'typed row')
    def node(x,out=False):
        s,v,size = x
        require(s in ('const','ram','register','unique') and (not out or s!='const') and type(v) is int and 0<=v<2**64 and type(size) is int and size>0,'ordinary typed operand')
    mem = 0
    for name,dst,args in ops:
        require(isinstance(name,str) and name and isinstance(args,list), 'operand list')
        if dst is not None:
            node(dst,True)
        space = [i for i,x in enumerate(args) if x[0]=='space']
        if name in ('LOAD','STORE'):
            require(space==[0] and args[0]==['space','ram',0] and len(args)==2+(name=='STORE') and (dst is None)==(name=='STORE'), 'memory operation/selector')
            mem += 1
        else:
            require(not space,'stray selector')
        for arg in args[bool(space):]:
            node(arg)
    require(len(widths)==mem and all(1<=v<=8 for v in widths), 'wrong width tape extent')


@dataclass
class Record:
    row: list
    source: str
    origin: int | None
    data: bytes
    widths: bytes
    physical: int
    tape: int | None = None

    @property
    def pc(self):
        return self.row[0]

    @property
    def end(self):
        return self.pc + self.row[1]


def packet(body, source, pe):
    e,row,s,h = body
    widths,data = bytefield(s),bytefield(h)
    typed(row,widths)
    pc,n,_,_ = row
    raw,off = pe.slice(pc,pc+n)
    require(raw==data and len(data)==n,'packet/PE literal mismatch')
    return Record(row,source,e,data,widths,off)


def clip_body(e,limit,spec,actual):
    declared = [tuple(s) for s in spec['ranges']]
    require(declared and declared[0][0]==e and runs(declared)==declared,'invalid declared footprint')
    expected = [(a,min(b,limit)) for a,b in declared if a<limit]
    require(actual == expected and (actual==declared) is spec['complete'] and (declared[-1][1]<=limit) is spec['contained'], 'signed clipped body/held distinction')
    return declared


def original_gaps(data):
    out = {}
    prev = 0
    for a,b,n,h in table(data,GAP_HEADER):
        lo,hi = int(a,16),int(b,16)
        require(prev<=lo<hi and int(n)==hi-lo,'gap order/geometry')
        out[lo,hi] = h
        prev = hi
    return out


def load_transactions(root,pe,spans,current_gaps):
    selected = []
    anchors = {}
    contacts = {}
    claims = {}
    # Read signed requests first: an external wrapper PC can be outside all eight review spans.
    plans = []
    for source,dirname,part,seeds,pin in TRANSACTIONS:
        pkg = root/dirname
        ix = jsonobj(file(pkg/part/'index.json',pin))
        require(ix['image']==PE and ix['authorized'] is False and ix['rollback_verified'] is True and not ix['held'], 'wrong rollback authority')
        old = dirname==W42
        if old:
            gaps = original_gaps(file(root/OLD_GAPS,ix['gaps']))
        else:
            require(ix['gaps']==GAPS,'wrong W46 gap map')
            gaps = current_gaps
        req = {}
        for e,lim,gs,ge,cells in table(file(pkg/seeds,ix['seeds']),'entry limit gap end cells'):
            e,lim,gs,ge = [int(z,16) for z in (e,lim,gs,ge)]
            cells = tuple(int(c,16) for c in cells.split(','))
            require(e not in req and cells and len(set(cells))==len(cells) and gs<=e<lim<=ge and (gs,ge) in gaps, 'invalid request window')
            if not old or spans.intersect(e,e+1):
                physical,_ = pe.slice(gs,ge)
                require(digest(physical)==gaps[gs,ge], 'seed gap physical bytes')
            if old:
                for c in cells:
                    require(pe.slice(c,c+4,False)[0]==e.to_bytes(4,'little'), 'old cell differs from seed')
            else:
                for c in cells:
                    require(c not in contacts,'duplicate edge contact')
                    contacts[c] = (source,e)
            req[e] = (lim,gs,ge,cells)
        require({hex(e) for e in req}==ix['bodies'].keys(), 'seed/index keys')
        plans.append((source,pkg/part,ix,req))
    landings = {e for _,e in contacts.values()}
    orders = {part[0]:i for i,part in enumerate(plans)}
    typed_contacts = {}
    for source,folder,ix,req in plans:
        emitted = defaultdict(list)
        last = -1
        rows = 0
        for ln in file(folder/'packets.jsonl',ix['packets']).splitlines():
            r = packet(json.loads(ln),source,pe)
            require(last<=r.pc and r.origin in req and r.origin<=r.pc<r.end<=req[r.origin][0], 'overlapping or escaped packet')
            emitted[r.origin].append((r.pc,r.end)); last = r.end; rows += 1
            entry = spans.scope(r.pc,r.end)
            if entry is not None:
                require(spans.scope(r.origin,r.origin+1)==entry,'foreign packet source')
                selected.append(r)
            else:
                require(source=='w42-trial','unreviewed W46 packet')
            terminal = r.row[3][-1] if r.row[3] else None
            if terminal and terminal[0] in ('BRANCH','CBRANCH','CALL') and terminal[2] and terminal[2][0][0]=='ram' and terminal[2][0][1] in landings:
                require(r.pc not in typed_contacts,'duplicate typed origin contact')
                typed_contacts[r.pc] = terminal[2][0][1]
            if r.pc in contacts:
                require(r.pc not in anchors and orders[source]<orders[contacts[r.pc][0]],'ambiguous or out-of-order request witness')
                anchors[r.pc] = r
        require(rows==ix['rows'] and req.keys()==emitted.keys(), 'transaction census')
        for e,(lim,gs,ge,cells) in req.items():
            spec = ix['bodies'][hex(e)]
            observed = runs(emitted[e]); declared = clip_body(e,lim,spec,observed)
            if spans.scope(e,e+1) is not None:
                claims[source,e] = (gs,ge,lim,cells,observed,declared)
    require(anchors.keys()==contacts.keys() and typed_contacts=={pc:e for pc,(_,e) in contacts.items()},'not the complete typed request-contact set')
    return selected, contacts, anchors, claims


def listed(root,pe,spans,catalog):
    pkg = root/W42/'export/indexed'; base = 'sho.text.jsonl.gz'; pins = catalog['inputs']['compiler']
    ix = jsonobj(file(pkg/'index.json',pins[(W42/'export/indexed/index.json').as_posix()]))
    require(ix['sha256']==PE and ix['artifacts'][base]==catalog['inputs']['listing'], 'indexed listing identity')
    data = file(pkg/base,ix['artifacts'][base]); widths = file(pkg/(base+'.widths'),ix['artifacts'][base+'.widths'])
    index = file(pkg/(base+'.tsv'),ix['artifacts'][base+'.tsv'])
    rows = []
    for band,off,size,count,decoded,ops,empty,ws,wsize in table(index,'band_va file_offset compressed_bytes instructions decoded_bytes ops empty_ops widths_offset widths_bytes'):
        lo = int(band,16)
        # An instruction starting at most 14 bytes before a roster start can cross it.
        if spans.intersect(lo,lo+65536+14) is None:
            continue
        off,size,start,total = map(int,(off,size,ws,wsize))
        member = memoryview(data)[off:off+size]
        require(digest(member)==ix['bands'][band],'member physical digest')
        raw = gzip.decompress(member)
        require(raw.count(b'\n')==int(count),'member row count')
        for row,tape,cursor in reverse_slices(raw,widths,start,total,lo,spans):
            pc,n,_,_ = row
            physical,p = pe.slice(pc,pc+n)
            rows.append(Record(row,'w42-listed',None,bytes(physical),tape,p,cursor))
    return rows


def reverse_slices(raw,widths,start,total,band,spans):
    # Start at the signed END offset. Walk typed operation tags backwards, including all
    # skipped rows; do not search the serialized stream for a token spelling or an address.
    cursor = start+total
    require(0<=start<=cursor<=len(widths),'member tape bounds')
    previous = None
    for line in reversed(raw.splitlines()):
        row=json.loads(line); pc,n,_,ops=row
        require(band<=pc<band+65536 and (previous is None or pc+n<=previous),'indexed band/order')
        previous=pc
        selectors=sum(name in ('LOAD','STORE') for name,_,_ in ops)
        cursor-=selectors
        require(start<=cursor,'member tape underflow')
        if spans.scope(pc,pc+n) is not None:
            tape=widths[cursor:cursor+selectors]; typed(row,tape)
            yield row,tape,cursor
    require(cursor==start,'member tape remainder')


def union(spans,records):
    ordered = sorted(records,key=lambda r:r.pc)
    by_entry = defaultdict(list)
    for r in ordered:
        e = spans.scope(r.pc,r.end)
        require(e is not None, 'foreign row in union')
        by_entry[e].append(r)
    for e,end in spans.bounds:
        require(runs((r.pc,r.end) for r in by_entry[e])==[(e,end)], 'not exact whole review span: '+hex(e))
    return by_entry


def provenance(by_entry):
    data = bytearray(HEADER)
    for e,rows in sorted(by_entry.items()):
        for r in rows:
            orig = '' if r.origin is None else hex(r.origin)
            data.extend(f'{r.pc:#x}\t{e:#x}\t{r.source}\t{orig}\t{r.data.hex()}\t{r.widths.hex()}\n'.encode('ascii'))
    return bytes(data)


def catalog_geometry(spans,by_entry,base,cat,gapdata,pe):
    # Reject any owner touching ANY byte, not just an entry or an instruction start.
    owners = file(base.parent/'export/functions.tsv',cat['inputs']['functions'])
    for *_,body in table(owners,'entry_va name thunk name_source body_byte_count inclusive_ranges'):
        for pair in body.split(';'):
            a,z = map(lambda x:int(x,16),pair.split('-'))
            require(spans.intersect(a,z+1) is None,'inspection intersects original owner')
    expected = {r.pc:r for rs in by_entry.values() for r in rs if r.source=='w42-listed'}
    # Stream by site line; keep only rows touching the requested review.
    p = base/'sites.tsv'; require(p.resolve(strict=True)==p,'sites path')
    h = sha256(); seen = set()
    with p.open('rb') as stream:
        line = stream.readline(); require(line.rstrip(b'\r\n')==b'\t'.join(SITE_HEADER.encode().split()),'sites header'); h.update(line)
        for line in stream:
            h.update(line); pcs,ns,tail = line.split(b'\t',2); pc,n = int(pcs,16),int(ns)
            if spans.scope(pc,pc+n) is None:
                continue
            require(pc in expected and pc not in seen,'unexpected or duplicate published case')
            seen.add(pc); r=expected[pc]; ops,owner,m,*_ = tail.rstrip(b'\r\n').decode('ascii').split('\t')
            require(n==r.row[1] and int(ops)==len(r.row[3]) and owner=='' and m==r.row[2], 'listed row not original unowned typed site')
    require(h.hexdigest()==cat['files']['sites.tsv'] and seen==expected.keys(),'signed sites/listing difference')
    unlisted = file(base/'unlisted.bin',cat['files']['unlisted.bin']); pos = 0; selected = []
    for a,b,ns,pin in table(gapdata,GAP_HEADER):
        a,b,n = int(a,16),int(b,16),int(ns); require(b-a==n,'gap length')
        if spans.intersect(a,b) is not None:
            raw,_ = pe.slice(a,b); require(digest(raw)==pin and raw==memoryview(unlisted)[pos:pos+n],'physical gap payload')
            selected.append((a,b))
        pos += n
    require(pos==len(unlisted),'gap tape extent')
    gaps = Spans(selected)
    for rs in by_entry.values():
        for r in rs:
            gap = gaps.scope(r.pc,r.end)
            require((gap is None)==(r.source=='w42-listed'),'original gap vs listed classification')


def branch_contact(r, target):
    # Compare the signed displacement FIELD to the requested address difference and compare the
    # independently serialized terminal target. This is a literal field check, not a decoder.
    raw = r.data
    if len(raw)==5 and raw[:1] in (b'\xe8',b'\xe9'):
        k,w = ('CALL' if raw[0]==0xe8 else 'BRANCH'),4
    elif (len(raw)==2 and 0x70<=raw[0]<=0x7f) or (len(raw)==6 and raw[0]==15 and 0x80<=raw[1]<=0x8f):
        k,w = 'CBRANCH',1 if len(raw)==2 else 4
    else:
        raise ValueError('no supported literal request witness')
    require(raw[-w:]==(target-r.end).to_bytes(w,'little',signed=True), 'request displacement')
    op = r.row[3][-1]
    require(op[0]==k and op[1] is None and op[2][0]==['ram',target,4], 'request typed target')
    return k


def bind_contacts(root,pe,spans,by_entry,contacts,anchors,claims):
    w43 = root/W43/'sources'; manifest = jsonobj(file(w43/'manifest.json',DETACHED))
    require(manifest['runtime_authority'] is False and manifest['linked'] is False and manifest['predecessor_index']==INDEX,'W43 authority')
    loc = {int(pc,16):(int(e,16),int(end,16)) for e,end,pc,ln in table(file(w43/'locations.tsv',manifest['files']['locations.tsv']),LOC_HEADER)}
    sites = {int(row[0],16):row for row in table(file(w43/'sites.tsv',manifest['files']['sites.tsv']),SITE_HEADER)}
    require(loc.keys()==sites.keys(),'historical site/position domains disagree')
    # Relate the *historical* detached prefix to its immutable packet record. An incomplete
    # earlier request must not acquire W43 membership by virtue of this new grouping.
    history = Counter()
    for rows in by_entry.values():
        for r in rows:
            expected = False
            if r.source=='w42-trial':
                _,_,_,_,obs,declared = claims[r.source,r.origin]
                expected = obs==declared
            require((r.pc in loc) is expected,'wrong historical W43 overlap')
            if expected:
                site = sites[r.pc]
                require(loc[r.pc]==(r.origin,declared[-1][1]) and site[1:5]==[str(r.row[1]),str(len(r.row[3])),'',r.row[2]],'W43 prefix row differs')
                history[hex(r.origin)] += 1
    named = set(); witnesses = []
    for pc,(src,target) in sorted(contacts.items()):
        r=anchors[pc]; k=branch_contact(r,target); external=spans.scope(r.pc,r.end) is None
        if external:
            require(pc in loc and loc[pc][0]==r.origin and k=='BRANCH' and r.data[0]==0xe9, 'external W43 named wrapper')
            named.add(r.origin)
        else:
            if r.source=='w42-trial':
                named.add(r.origin)
        if pc in loc:
            row=sites[pc]
            require(row[1:5]==[str(r.row[1]),str(len(r.row[3])),'',r.row[2]] and row[5:]==['branch',hex(target),''] and k in ('BRANCH','CBRANCH'),'W43 detached literal branch metadata')
        witnesses.append({'source':src,'landing':hex(target),'pc':hex(pc),'packet_origin':hex(r.origin),'packet_source':r.source,'w43_entry':hex(loc[pc][0]) if pc in loc else None,'op':k,'bytes':r.data.hex(),'pe_offset':hex(r.physical)})
    for source,e in claims:
        if source=='w42-trial':
            named.add(e)
    labels = []
    for src,line,scope,name,role,es,cs in table(file(root/W39/'labels.tsv',LABELS),'source line scope name role target witness'):
        e = int(es,16)
        if e in named and src=='slots' and role=='slot':
            c=int(cs,16); physical,off=pe.slice(c,c+4,False)
            require(physical==e.to_bytes(4,'little'), 'named slot witness dword')
            needname='tp_richcompare' if e in by_entry else 'tp_repr'
            require(name==needname,'unexpected cross-boundary slot')
            labels.append({'scope':scope,'name':name,'entry':es,'cell':cs,'pe_offset':hex(off),'line':int(line)})
    require(Counter(int(r['entry'],16) for r in labels)==Counter({e:1 for e in named}), 'missing/ambiguous named slot')
    return witnesses,labels,dict(history)


def fragments(rows):
    grouped=[]
    for r in rows:
        if not grouped or (grouped[-1][-1].source,grouped[-1][-1].origin,grouped[-1][-1].end)!=(r.source,r.origin,r.pc):
            grouped.append([])
        grouped[-1].append(r)
    out=[]
    for group in grouped:
        head,tail=group[0],group[-1]; widths=b''.join(r.widths for r in group); data=b''.join(r.data for r in group)
        require(tail.physical+len(tail.data)-head.physical==len(data), 'physical span discontinuity')
        require(all(b.tape==a.tape+len(a.widths) for a,b in zip(group,group[1:]) if head.tape is not None),'selector span discontinuity')
        out.append({'start':hex(head.pc),'end':hex(tail.end),'source':head.source,'origin':None if head.origin is None else hex(head.origin),'rows':len(group),'nbytes':len(data),'raw_offset':hex(head.physical),'bytes_sha256':digest(data),'widths_offset':head.tape,'widths_count':len(widths),'widths_sha256':digest(widths)})
    return out


def spill_rows(rows,a,b):
    touches=[r for r in rows if r.pc<b and a<r.end]
    require(runs((r.pc,r.end) for r in touches)==[(a,b)],'claimed outside-window footprint not fully reconciled')
    return fragments(touches)


def validate_post(post,expected,by_entry,spans):
    blobs=[file(post/n) for n in ('provenance.tsv','sites.tsv','locations.tsv','manifest.json')]
    validate_publication(*blobs,expected,by_entry,spans)


def validate_publication(prov,sites_blob,loc_blob,manifest,expected,by_entry,spans):
    require(prov==expected,'ordered post provenance bytes')
    rows = [r for e in spans.starts for r in by_entry[e]]
    sites=list(table(sites_blob,SITE_HEADER)); loc=list(table(loc_blob,LOC_HEADER))
    require(len(sites)==len(loc)==len(rows),'post site/location count')
    for r,s,(entry,end,pc,line) in zip(rows,sites,loc):
        e,z=spans.intersect(r.pc,r.end)
        require(s[:5]==[hex(r.pc),str(r.row[1]),str(len(r.row[3])),'',r.row[2]] and (entry,end,pc)==(hex(e),hex(z),hex(r.pc)),'post site or group differs')
    m=jsonobj(manifest)
    require(type(m['schema']) is int and m['schema']==1 and set(m['files'])=={'review.cpp','sites.tsv','locations.tsv','provenance.tsv','tables.tsv'},'post manifest schema/payload roster')
    require(m['scope']=='detached-mixed-only' and m['runtime_authority'] is False and m['linked'] is False and m['owners']==OWNERS and m['roster']==ROSTER and m['predecessor_index']==INDEX and m['trials']==[x[-1] for x in TRANSACTIONS] and m['rows']==len(rows) and m['entries']==len(spans.starts),'post authority or provenance metadata')
    for name,blob in [('provenance.tsv',expected),('sites.tsv',sites_blob),('locations.tsv',loc_blob)]:
        require(m['files'][name]==digest(blob),'post manifest digest: '+name)


def audit(args):
    root=Path(args.root).resolve(strict=True); base=canon(root,args.baseline,W42/'generated')
    rost=canon(root,args.roster,W46/'inspection.tsv')
    require((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha)==(SITES,CAT,INDEX,ROSTER),'unrecognized pins')
    ix=jsonobj(file(base.parent/'INDEX.json',INDEX)); cat=jsonobj(file(base/'generated.json',CAT))
    require(ix['input_sha256']==cat['inputs']['client']==PE and ix['observed_gameplay'] is False and ix['live_clearance'] is False and ix['integrity']['generated/generated.json']==CAT and ix['integrity']['generated/sites.tsv']==cat['files']['sites.tsv']==SITES and cat['files']['gaps.tsv']==GAPS and cat['inputs']['functions']==OWNERS,'baseline catalog seal')
    pe=PEView(file(root/IMAGE,PE)); spans=roster(file(rost,ROSTER)); gapdata=file(base/'gaps.tsv',GAPS)
    selected,contacts,anchors,claims=load_transactions(root,pe,spans,original_gaps(gapdata))
    selected.extend(listed(root,pe,spans,cat)); by_entry=union(spans,selected)
    catalog_geometry(spans,by_entry,base,cat,gapdata,pe)
    witnesses,labels,history=bind_contacts(root,pe,spans,by_entry,contacts,anchors,claims)
    origins=[]
    for (src,e),(gs,ge,limit,cells,obs,declared) in claims.items():
        spills=[]; group=spans.scope(e,e+1)
        for a,b in declared:
            if b>limit:
                spills.extend(spill_rows(by_entry[group],max(a,limit),b))
        origins.append({'transaction':src,'origin':hex(e),'review_entry':hex(group),'seed_gap':[hex(gs),hex(ge)],'limit':hex(limit),'cells':[hex(c) for c in cells],'emitted':[[hex(a),hex(b)] for a,b in obs],'declared':[[hex(a),hex(b)] for a,b in declared],'outside_window':spills})
    raw=provenance(by_entry); counts=Counter(r.source for r in selected); bytecounts=Counter(); tapecounts=Counter()
    for r in selected:
        bytecounts[r.source]+=len(r.data);tapecounts[r.source]+=len(r.widths)
    evidence={'rows':len(selected),'bytes':sum(bytecounts.values()),'widths':sum(tapecounts.values()),'sources':dict(counts),'source_bytes':dict(bytecounts),'source_widths':dict(tapecounts),'origins':origins,'request_contacts':witnesses,'named_slots':labels,'fragments':{hex(e):fragments(by_entry[e]) for e in spans.starts},'provenance_sha256':digest(raw)}
    evidence['w43_prefix_rows']=history
    if args.post:
        validate_post(canon(root,args.post,W46/'sources'),raw,by_entry,spans)
    if args.emit:
        folder=Path(args.emit).resolve(strict=True)
        report=(json.dumps(evidence,indent=2,sort_keys=True)+'\n').encode('ascii')
        for path,payload in ((folder/'provenance.tsv',raw),(folder/'evidence.json',report)):
            if not path.exists() or path.read_bytes()!=payload:
                path.write_bytes(payload)
    return {k:evidence[k] for k in ('rows','bytes','widths','sources','source_bytes','source_widths','provenance_sha256')}


def main():
    p=argparse.ArgumentParser(description=__doc__)
    for key,value in [('root','.'),('baseline',str(W42/'generated')),('baseline-sha',SITES),('baseline-catalog-sha',CAT),('baseline-index-sha',INDEX),('roster',str(W46/'inspection.tsv')),('roster-sha',ROSTER)]:
        p.add_argument('--'+key,default=value)
    p.add_argument('--post'); p.add_argument('--emit',help='existing directory for the independent projection and evidence')
    args=p.parse_args()
    try:
        print(json.dumps(audit(args),sort_keys=True))
    except (ValueError,KeyError,OSError,IndexError,TypeError,OverflowError,struct.error) as e:
        p.exit(1,'REJECT: '+str(e)+'\n')


if __name__=='__main__':
    main()
