"""W40 BackEntries: static listing/PE equality, body closure and alias vetoes. No dispatch."""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from dataclasses import dataclass
from pathlib import Path

OUT = Path(__file__).resolve().parent
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OLD = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
SITES = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
CAT = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
INDEX = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
W1 = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
SCOPE = {0x41fe40:'worldDrawEnabled', 0x43d430:'player', 0x44ff10:'cancelCallback',
         0x652000:'isKeyDown', 0x6521a0:'axisDirection', 0x815110:'setMasterVolume'}
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(b):
    return hashlib.sha256(b).hexdigest()


def pin(path, sha):
    data = path.read_bytes()
    need(digest(data) == sha, f'pin mismatch: {path}')
    return data


def records(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def table(header, rows):
    return ('\t'.join(header.split())+'\n'+''.join('\t'.join(str(x) for x in row)+'\n' for row in rows)).encode('ascii')


class Image:
    def __init__(self, data):
        self.data = data
        pe = struct.unpack_from('<I',data,60)[0]
        sig,machine,n,oh = struct.unpack_from('<4sHH12xH',data,pe)
        magic,self.base = struct.unpack_from('<H26xI',data,pe+24)
        need((data[:2],sig,machine,magic,self.base)==(b'MZ',b'PE\0\0',332,267,0x400000),'PE32 layout')
        self.regions = []
        for i in range(n):
            tag,vs,rva,size,p,flags = struct.unpack_from('<8sIIII12xI',data,pe+24+oh+40*i)
            name = tag.rstrip(b'\0').decode('ascii')
            need(p+size<=len(data),'raw interval')
            first = self.base+rva
            self.regions.append((name,first,p,min(vs,size)))
            if name=='.text':
                need(flags==0x60000020 and vs<=size,'text section')
                self.low,self.high,self.delta = first,first+vs,p-first

    def offset(self, va, n):
        found = [p+va-a for _,a,p,s in self.regions if a<=va and va+n<=a+s]
        need(len(found)==1,'nonunique mapping')
        return found[0]

    def locate(self, p):
        for name,a,o,s in self.regions:
            if o<=p and p+4<=o+s:
                return name,a+p-o
        return 'file-only',None

    def text(self, va, n):
        need(self.low<=va and va+n<=self.high,'not .text')
        return self.data[va+self.delta:va+self.delta+n]


def roots(root, image):
    names = list(records(pin(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS)))
    w1 = list(records(pin(root/'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv',W1)))
    result = {}
    for entry,name in SCOPE.items():
        row, = [x for x in w1 if x['target_va']==hex(entry)]
        need((row['module'],row['member'],row['kind'],row['name_source'])==('BigWorld',name,'method','literal'),'W1 mismatch')
        reg,slot = (int(row[x],16) for x in ('registration_va','crt_slot_va'))
        label, = [x for x in names if x['target']==hex(entry) and x['source']=='exports']
        need((label['scope'],label['name'],label['role'],label['witness'])==('BigWorld',name,'method',hex(reg)),'W39 mismatch')
        need(struct.unpack_from('<I',image.data,image.offset(slot,4))[0]==reg,'CRT slot')
        need(image.text(reg,5)==b'\x68'+struct.pack('<I',entry),'registration literal')
        result[entry] = (reg,slot)
    return result


def wrapper_dest(entry, raw):
    need(len(raw)==9 and raw[0]==0x8b and raw[1]&0xc7==0x44 and raw[2:5]==b'\x24\x08\xe9','wrapper bytes')
    dest = entry+9+int.from_bytes(raw[5:],'little',signed=True)
    need(dest<entry and not (entry|dest)&15,'nonnegative or unaligned tail')
    return dest


def transfer(pc, b):
    # Only exact fields on existing W22 instruction boundaries; this is not a decoder.
    if len(b)==5 and b[0] in (0xe8,0xe9):
        kind,n = ('CALL' if b[0]==0xe8 else 'BRANCH'),4
    elif len(b)==2 and (b[0]==0xeb or 0x70<=b[0]<=0x7f or 0xe0<=b[0]<=0xe3):
        kind,n = ('BRANCH' if b[0]==0xeb else 'CBRANCH'),1
    elif len(b)==6 and b[0]==15 and 0x80<=b[1]<=0x8f:
        kind,n = 'CBRANCH',4
    else:
        return '',None
    return kind,pc+len(b)+int.from_bytes(b[-n:],'little',signed=True)


@dataclass
class Site:
    pc: int
    raw: bytes
    mnemonic: str
    ops: list
    line_sha: str
    ledger: list

    @property
    def end(self):
        return self.pc+len(self.raw)


FLOWS = {'CALL','CALLIND','BRANCH','BRANCHIND','CBRANCH','RETURN','CALLOTHER'}

def inspect(site):
    pc,b,ops = site.pc,site.raw,site.ops
    fields = [op for op in ops if op[0] in FLOWS]
    direct,target = transfer(pc,b)
    if not fields:
        need(not direct and site.ledger[5:]==['native','',''],'unbound native')
        return 'next',None,(site.end,)
    need(len(fields)==1 and fields[0]==ops[-1],'compound transfer')
    kind,out,args = fields[0]
    need(out is None and args,'transfer shape')
    if kind=='RETURN':
        need(b==b'\xc3' and args==[['register',0x284,4]] and site.ledger[4:]==['RET','ret','',''],'return mismatch')
        return kind,None,()
    if kind in ('CALL','CALLIND'):
        need(ops[-2]==['STORE',None,[['space','ram',0],['register',16,4],['const',site.end,4]]],'call continuation field')
        if kind=='CALLIND':
            need(len(b)==2 and b[0]==0xff and b[1]&0xf8==0xd0 and site.ledger[4:]==['CALL','stop','','not-near-direct-call'],'unrecognized indirect call')
            return kind,None,(site.end,)
        need(site.ledger[4:]==['CALL','stop',hex(target),'call-unowned-resume'],'call classification')
    else:
        need(kind in ('BRANCH','CBRANCH') and site.ledger[5:]==['branch',hex(target),''],'branch classification')
    need(kind==direct and args[0]==['ram',target,4] and len(args)==1+(kind=='CBRANCH'),'typed/direct mismatch')
    return kind,target,((site.end,) if kind=='CALL' else (target,site.end) if kind=='CBRANCH' else (target,))


def reachable(entry, links):
    reached = set()
    fringe = [entry]
    parents = collections.defaultdict(list)
    returns = []
    while fringe:
        pc = fringe.pop()
        if pc in reached:
            continue
        need(pc in links,f'owned, offcut or unlisted successor {pc:#x}')
        reached.add(pc)
        kind,_,succ = links[pc]
        if kind=='RETURN':
            returns.append(pc)
        for dest in succ:
            parents[dest].append(pc)
            fringe.append(dest)
    exits = set()
    while returns:
        pc = returns.pop()
        if pc not in exits:
            exits.add(pc)
            returns.extend(parents[pc])
    need(exits==reached,'no structural path to a return')
    return reached


def components(spans):
    merged = []
    for a,z in sorted(spans):
        need(a<z and (not merged or merged[-1][1]<=a),'empty or overlapping instructions')
        if merged and merged[-1][1]==a:
            merged[-1] = (merged[-1][0],z)
        else:
            merged.append((a,z))
    return merged


def spans_text(spans):
    return ';'.join(f'{a:08x}-{z-1:08x}' for a,z in spans)


def raw_words(data, watched):
    # Every LE32 starts two bytes before its high pair. Search overlapping pairs.
    pairs = {struct.pack('<I',v)[2:] for v in watched}
    for pair in sorted(pairs):
        i = data.find(pair,2)
        while i>=0:
            value = struct.unpack_from('<I',data,i-2)[0]
            if value in watched:
                yield i-2,value
            i = data.find(pair,i+1)


def fip_metadata(site, ordinal, op, part):
    return (ordinal==0 and part=='in0' and (site.mnemonic,site.raw) in
            (('FLD',b'\xd9\x04\x24'),('FSTP',b'\xd9\x1c\x24')) and
            op==['COPY',['register',0x10ac,4],[['const',site.pc,4]]])


def catalog(args):
    base = args.baseline
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha)==(SITES,CAT,INDEX),'not W38')
    index = json.loads(pin(base.parent/'INDEX.json',INDEX))
    receipt = json.loads(pin(base/'generated.json',CAT))
    need(index['integrity']['generated/generated.json']==CAT and receipt['files']['sites.tsv']==SITES
         and index['integrity']['generated/sites.tsv']==SITES,'W38 catalog mismatch')
    need([receipt['inputs'][k] for k in ('client','listing','functions')]==[IMAGE,LIST,OLD],'W38 provenance')
    gap_data = pin(base/'gaps.tsv',receipt['files']['gaps.tsv'])
    switches = pin(base/'switches.tsv',receipt['files']['switches.tsv'])
    return pin(base/'sites.tsv',SITES),pin(base/'functions.tsv',receipt['files']['functions.tsv']),gap_data,switches


def listing(export):
    metadata = json.loads(pin(export/'repair.json','994e8b02d9edd0d809dff16eacdde0218b1c7a52251a51bc8663ad0605de34b9'))
    folder = export/'indexed'
    idx = json.loads(pin(folder/'index.json','f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'))
    need(metadata['functions_sha256']==OLD and idx['sha256']==metadata['sha256']==IMAGE,'W22 metadata mismatch')
    need(idx['export']==metadata['export'] and idx['language']=='x86:LE:32:default','W22 language or counts')
    files = {f:pin(folder/f,h) for f,h in idx['artifacts'].items()}
    label = 'sho.text.jsonl.gz'
    need(idx['artifacts'][label]==metadata['instruction_sha256']==LIST,'listing hash')
    regs = {(int(row['offset'],16),int(row['bytes'])):row['name'] for row in records(files[label+'.registers.tsv'])}
    for k,name in ((0,'EAX'),(4,'ECX'),(16,'ESP'),(0x284,'EIP'),(0x10ac,'FPUInstructionPointer')):
        need(regs[k,4]==name,'register binding')
    pos = widths = 0
    for item in records(files[label+'.tsv']):
        band = item['band_va']
        need(int(item['file_offset'])==pos and int(item['widths_offset'])==widths,'compressed offsets')
        part = files[label][pos:pos+int(item['compressed_bytes'])]
        need(digest(part)==idx['bands'][band],'compressed band')
        pos += len(part)
        widths += int(item['widths_bytes'])
        block = gzip.decompress(part)
        need(block.count(b'["space",')==int(item['widths_bytes']),'selector annotations')
        yield int(band,16),item,block
    need(pos==len(files[label]) and widths==len(files[label+'.widths']),'index tail')


def old_map(data):
    owners,spans = {},[]
    for row in records(data):
        e = int(row['entry_va'],16)
        need(e not in owners,'duplicate owner')
        owners[e] = row
        current = []
        for span in row['inclusive_ranges'].split(';'):
            lo,hi = (int(x,16) for x in span.split('-'))
            current.append((lo,hi+1))
            spans.append((lo,hi+1,e))
        need(any(a<=e<z for a,z in current) and sum(z-a for a,z in current)==int(row['body_byte_count']),'owner geometry')
    spans.sort()
    need(len(owners)==34243 and all(a[1]<=b[0] for a,b in zip(spans,spans[1:])),'old overlap')
    return owners,spans


def scan(export,image,sites,spans,watch,registration):
    rows = io.BytesIO(sites)
    need(next(rows)==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites header')
    # Compact W22 JSON uses unsigned decimal VAs. Filter by decimal prefix,
    # then compare every typed input/output of matching rows including stores.
    prefixes = b'|'.join(str(x).encode() for x in sorted({va//1000 for va in watch}))
    looks = re.compile(rb'\["(?:ram|const)",(?:'+prefixes+rb')[0-9]{3},').search
    selected,typed,fields,ledger_refs = {},[],[],[]
    tiles = hashlib.sha256()
    previous = image.low
    index = total = nbytes = nops = direct_count = 0
    span = spans[0]
    pack = struct.Struct('<II').pack
    for band,item,block in listing(export):
        count = size = ops_count = 0
        for line in io.BytesIO(block):
            row = next(rows)
            va,w,n,owner,m,k,t,why = row[:-1].split(b'\t')
            pc,width = int(va,16),int(w)
            end = pc+width
            need(previous<=pc and end<=image.high and 0<width<=15 and pc&~65535==band,'tile boundary')
            previous = end
            while pc>=span[1]:
                index += 1
                span = spans[index] if index<len(spans) else (image.high,image.high+1,None)
            if pc<span[0]:
                need(end<=span[0] and not owner,'partial or foreign owner')
            else:
                need(end<=span[1] and int(owner,16)==span[2],'owner mismatch')
            prefix = b'['+str(pc).encode()+b','+w+b',"'+m+b'",['
            need(line.startswith(prefix) and line.endswith(b']]\n'),'W22/W38 row mismatch')
            raw = image.data[pc+image.delta:end+image.delta]
            tiles.update(pack(pc,width))
            tiles.update(raw)
            direct,dst = transfer(pc,raw)
            if direct:
                direct_count += 1
                if dst in watch:
                    fields.append((pc,dst))
            if t and int(t,16) in watch:
                ledger_refs.append((pc,int(t,16)))
            count += 1
            size += width
            ops_count += int(n)
            relevant = pc in watch or end in watch or pc in registration
            if not relevant and not looks(line):
                continue
            address,length,mnemonic,ops = json.loads(line)
            need(address==pc and length==width and len(ops)==int(n),'selected row fields')
            site = Site(pc,raw,mnemonic,ops,digest(line),row[:-1].decode('ascii').split('\t'))
            if relevant:
                selected[pc] = site
            for ordinal,op in enumerate(ops):
                for part,node in enumerate([op[1],*op[2]]):
                    if node and node[0] in ('const','ram') and node[1] in watch:
                        typed.append((site,ordinal,'out' if not part else f'in{part-1}',node))
        need((count,size,ops_count)==tuple(int(item[x]) for x in ('instructions','decoded_bytes','ops')),'band summary')
        total += count
        nbytes += size
        nops += ops_count
    need(not rows.read(1) and (total,nbytes,nops)==(1422697,4409493,6214283),'all-row totals')
    return selected,typed,fields,ledger_refs,dict(instructions=total,decoded_bytes=nbytes,ops=nops,
        tile_sha256=tiles.hexdigest(),raw_direct_fields=direct_count,le32_windows=len(image.data)-3)


def closure(image,entry,dest,sites,owners,oldspans):
    pcs = sorted(sites)
    before = sites[pcs[bisect.bisect_left(pcs,dest)-1]]
    after = sites[pcs[bisect.bisect_left(pcs,entry+9)]]
    need(0<=dest-before.end<16 and 0<=after.pc-entry-9<16,'unbounded fence')
    lo,hi = before.end,after.pc
    need(not any(a<hi and z>lo for a,z,_ in oldspans),'W22 byte overlap')
    before_kind,_,_ = inspect(before)
    need(before_kind in ('BRANCH','RETURN'),'possible fall-in')
    local = {pc:s for pc,s in sites.items() if lo<=pc<hi}
    need(all(not s.ledger[3] and s.end<=hi for s in local.values()),'W38 prior ownership')
    links = {pc:inspect(s) for pc,s in local.items()}
    need(links[entry]==('next',None,(entry+4,)) and links[entry+4]==('BRANCH',dest,(dest,)),'wrapper flow')
    move = local[entry]
    reg = ((move.raw[1]>>3)&7)*4
    need(move.mnemonic=='MOV' and len(move.ops)==3 and reg in (0,4),'MOV field')
    add,load,copy = move.ops
    need(add[0]=='INT_ADD' and add[1][0]=='unique' and add[1][2]==4 and add[2]==[['const',8,4],['register',16,4]],'MOV address record')
    need(load[0]=='LOAD' and load[1][0]=='unique' and load[1][2]==4 and load[2]==[['space','ram',0],add[1]],'MOV source record')
    need(copy==['COPY',['register',reg,4],[load[1]]] and local[entry+4].mnemonic=='JMP','MOV destination record')
    reached = reachable(entry,links)
    need(reached==local.keys() and min(reached)==dest and max(reached)==entry+4,'disconnected interval or clipped body')
    need(all(links[p][1] in owners and owners[links[p][1]]['thunk']=='0' for p in reached if links[p][0]=='CALL'),'non-entry or thunk call')
    spans = components((pc,local[pc].end) for pc in reached)
    gaps = []
    start = lo
    for a,z in spans+[(hi,hi)]:
        if start<a:
            gap = image.text(start,a-start)
            prev = before if start==lo else next(s for s in local.values() if s.end==start)
            kind,target,_ = inspect(prev)
            cc = gap==b'\xcc'*len(gap)
            need(kind in ('BRANCH','RETURN') and len(gap)<16,'gap fence')
            need(cc or (gap==bytes.fromhex('8da424000000008bff') and kind=='BRANCH' and target==a),'unproved skip')
            gaps.append((hex(entry),hex(start),hex(a-1),gap.hex(),hex(prev.pc),prev.raw.hex(),kind,hex(target) if target else '',hex(a)))
        start = z
    return local,links,spans,gaps,(lo,hi)


def aliases(entry,reg,body,image,typed,fields,ledger_refs,words):
    local,links,spans,_,(lo,hi) = body
    refs,holds = [],[]
    expected = sorted((pc,t) for pc,(kind,t,_) in links.items() if kind in ('BRANCH','CBRANCH'))
    for channel in (fields,ledger_refs):
        need(sorted((p,t) for p,t in channel if lo<=t<hi)==expected,'raw/ledger foreign ingress')
    confirmed = []
    registrations = []
    for site,idx,part,node in typed:
        space,value,width = node
        if not lo<=value<hi:
            continue
        pc = site.pc
        op = site.ops[idx]
        if pc in local and idx==len(site.ops)-1 and op[0] in ('BRANCH','CBRANCH') and part=='in0' and space=='ram':
            role = 'internal-direct'
            confirmed.append((pc,value))
        elif (pc in local and links[pc][0] in ('CALL','CALLIND') and idx==len(site.ops)-2 and part=='in2'
                and node==['const',site.end,4]):
            role = 'conditional-resume-field'
        elif (pc==reg and value==entry and idx==0 and part=='in0' and node==['const',entry,4]
              and op[0]=='COPY' and site.mnemonic=='PUSH' and site.ledger[3]==hex(reg)):
            role = 'registration-literal'
            registrations.append(pc)
        elif pc in local and fip_metadata(site,idx,op,part):
            role = 'FIP-current-PC-metadata'
        else:
            role = 'unbound-typed-literal'
            holds.append(f'{role}:{pc:#x}->{value:#x}')
        refs.append((hex(entry),'typed',hex(pc),hex(image.offset(pc,len(site.raw))),hex(value),role,
                     f'{idx}:{op[0]}:{part}:{space}:{width}',site.raw.hex(),site.line_sha))
    need(sorted(confirmed)==expected and registrations==[reg],'typed entry or flow references')
    literal = []
    for off,value in words:
        if not lo<=value<hi:
            continue
        section,va = image.locate(off)
        if (off,value)==(image.offset(reg+1,4),entry):
            role = 'registration-word'
            literal.append(off)
        else:
            role = 'other-entry-word' if value==entry else 'interior-word' if value in local else 'offcut-word' if any(a<=value<z for a,z in spans) else 'gap-word'
            holds.append(f'{role}:file+{off:#x}->{value:#x}')
        refs.append((hex(entry),'LE32',hex(va) if va is not None else '',hex(off),hex(value),role,section,image.data[off:off+4].hex(),''))
    need(len(literal)==1,'entry PE literal')
    for pc,(kind,_,_) in links.items():
        if kind=='CALLIND':
            holds.append(f'blocked-indirect-call:{pc:#x}')
    return refs,holds


def evidence(args):
    export = args.root/'runs/sho-script-owners-913311e/export'
    image = Image(pin(args.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE))
    root = roots(args.root,image)
    old = pin(export/'functions.tsv',OLD)
    owners,oldspans = old_map(old)
    sites,functions,gap_data,switches = catalog(args)
    tails = {e:wrapper_dest(e,image.text(e,9)) for e in root}
    watch = {x for e,t in tails.items() for x in range(t-16,e+25)}
    sealed_gaps = {(r['start'],r['end_exclusive']):r['sha256'] for r in records(gap_data) if int(r['start'],16) in watch}
    for row in records(switches):
        need(all(int(v,16) not in watch for field,cell in row.items() if field!='reg' for v in cell.split(',')),'switch overlap')
    words = sorted(raw_words(image.data,watch))
    selected,typed,fields,ledger_refs,stats = scan(export,image,sites,oldspans,watch,{r for r,_ in root.values()})
    proposed,eligible = {},{}
    allsites,bodies,holes,references = [],[],[],[]
    for entry,(reg,slot) in root.items():
        d = tails[entry]
        body = closure(image,entry,d,selected,owners,oldspans)
        local,links,spans,gaps,fence = body
        refs,holds = aliases(entry,reg,body,image,typed,fields,ledger_refs,words)
        for _,start,last,data,*_ in gaps:
            need(sealed_gaps.get((start,hex(int(last,16)+1)))==digest(bytes.fromhex(data)),'gap not identical in W38')
        holes.extend(gaps)
        references.extend(refs)
        ranges = spans_text(spans)
        name = SCOPE[entry]
        nbytes = sum(z-a for a,z in spans)
        raw = b''.join(image.text(a,z-a) for a,z in spans)
        stats_by_kind = collections.Counter(k for k,t,s in links.values())
        operations = sum(len(s.ops) for s in local.values())
        bodies.append((hex(entry),name,hex(reg),hex(slot),hex(d),ranges,nbytes,len(local),operations,
                       *(stats_by_kind[k] for k in ('next','BRANCH','CBRANCH','CALL','CALLIND','RETURN')),
                       hex(fence[0]),hex(fence[1]-1),digest(raw),'hold' if holds else 'ceiling',';'.join(holds)))
        for pc in sorted(local):
            site = local[pc]
            kind,target,succ = links[pc]
            allsites.append((hex(entry),hex(pc),hex(image.offset(pc,len(site.raw))),site.raw.hex(),site.mnemonic,
                             len(site.ops),kind,hex(target) if target else '',','.join(map(hex,succ)),
                             site.ledger[5],site.ledger[7],site.line_sha))
        if not holds:
            proposed[entry] = f'{entry:#x}\t{name}\t{reg:#x}\t{slot:#x}\t{d:#x}\t{ranges}\n'.encode('ascii')
            eligible[entry] = (local,nbytes,ranges,operations)
    files = {
        'proposed.tsv':HEADER+b''.join(proposed.values()),
        'bodies.tsv':table('entry name registration slot destination ranges bytes sites ops next jmp jcc call callind ret fence_lo fence_hi body_sha256 status holds',bodies),
        'instructions.tsv':table('entry pc file_offset bytes mnemonic ops flow operand structural_successors W38_kind W38_reason W22_line_sha256',allsites),
        'gaps.tsv':table('entry first last bytes preceding_pc preceding_bytes preceding_flow target following_pc',holes),
        'references.tsv':table('entry channel source file_offset value role detail bytes W22_line_sha256',references),
    }
    stats.update(image=IMAGE,w1=W1,w22=OLD,w22_listing=LIST,w38_sites=SITES,w38_catalog=CAT,w38_index=INDEX,w39_labels=LABELS,
                 bodies=len(bodies),body_sites=len(allsites),ceiling_sites=sum(len(v[0]) for v in eligible.values()),
                 ceiling=[hex(e) for e in proposed],held=[hex(e) for e in root if e not in proposed],
                 files={k:digest(v) for k,v in files.items()})
    files['evidence.json'] = (json.dumps(stats,sort_keys=True,indent=2)+'\n').encode('ascii')
    return files,proposed,eligible,old,functions,sites


def authorization(raw,proposed):
    selected = [e for e,row in proposed.items() if row in raw]
    need(raw==HEADER+b''.join(proposed[e] for e in selected),'approval not an exact sorted subset')
    return selected


def insert_rows(original,new):
    header,*rows = original.splitlines(keepends=True)
    return header+b''.join(sorted(rows+new,key=lambda x:x[:8]))


def projection(chosen,eligible,old,functions,sites):
    additions,generated,updates = [],[],[]
    for e in chosen:
        local,size,ranges,ops = eligible[e]
        base = f'{e:08x}\tFUN_{e:08x}\t0\tDEFAULT\t{size}\t{ranges}'
        additions.append((base+'\n').encode('ascii'))
        generated.append((base+f'\t{len(local)}\t{ops}\t0\n').encode('ascii'))
        for pc,site in local.items():
            fields = site.ledger.copy()
            fields[3] = hex(e)
            if fields[5]=='stop':
                need(fields[7]=='call-unowned-resume','not an ordinary call')
                fields[5],fields[7] = 'call',''
            updates.append((pc,('\t'.join(site.ledger)+'\n').encode(),('\t'.join(fields)+'\n').encode()))
    h = hashlib.sha256()
    view = memoryview(sites)
    current = 0
    for _,before,after in sorted(updates):
        offset = sites.index(before,current)
        need(sites[offset-1]==10,'site replacement off row')
        h.update(view[current:offset])
        h.update(after)
        current = offset+len(before)
    h.update(view[current:])
    return digest(insert_rows(old,additions)),digest(insert_rows(functions,generated)),h.hexdigest()


def controls():
    tests = []
    def veto(name,fn,*args):
        try:
            fn(*args)
        except ValueError:
            tests.append(name)
            return
        raise ValueError('unexpected acceptance: '+name)
    a,b = b'root1\tx\n',b'root2\ty\n'
    options = {16:a,32:b}
    need(authorization(HEADER,options)==[] and authorization(HEADER+b,options)==[32],'subset or empty approval')
    for name,raw in [('unsorted',HEADER+b+a),('duplicate',HEADER+a+a),('clipped',HEADER+a[:-1]),
                     ('foreign',HEADER+b'root3\tz\n'),('crlf',HEADER.replace(b'\n',b'\r\n')),('blank',b'')]:
        veto(name,authorization,raw,options)
    need(components([(9,11),(1,5),(5,6)])==[(1,6),(9,11)],'gap preservation')
    veto('overlap',components,[(5,9),(8,10)])
    veto('offcut',reachable,16,{16:('BRANCH',3,(3,)),2:('RETURN',None,())})
    veto('nonexiting arm',reachable,16,{16:('CBRANCH',3,(3,20)),3:('RETURN',None,()),20:('BRANCH',20,(20,))})
    need(reachable(16,{16:('BRANCH',3,(3,)),3:('CBRANCH',3,(3,8)),8:('RETURN',None,())})=={3,8,16},'backedge')
    test = b'\x8b\x54\x24\x08\xe9'+struct.pack('<i',-41)
    need(wrapper_dest(0x260,test)==0x240,'signed rel32')
    veto('wrong MOV displacement',wrapper_dest,0x260,test[:3]+b'\x0c'+test[4:])
    veto('forward tail',wrapper_dest,0x260,test[:5]+struct.pack('<i',7))
    veto('unaligned target',wrapper_dest,0x260,test[:5]+struct.pack('<i',-42))
    for i in range(4):
        need(sorted(raw_words(b'X'*i+b'\x55'*5,{0x55555555}))==[(i,0x55555555),(i+1,0x55555555)],'overlap phases')
    site = Site(0x271,b'\xd9\x04\x24','FLD',[],'',[])
    proper = ['COPY',['register',0x10ac,4],[['const',site.pc,4]]]
    need(fip_metadata(site,0,proper,'in0'),'typed FIP')
    for bad in [['COPY',['register',0x284,4],proper[2]],['COPY',proper[1],[['const',site.pc+1,4]]],
                ['COPY',proper[1],[['ram',site.pc,4]]],['COPY',['register',0x10ac,2],proper[2]]]:
        need(not fip_metadata(site,0,bad,'in0'),'bad self value accepted')
    need(not fip_metadata(site,1,proper,'in0') and not fip_metadata(site,0,proper,'out'),'bad FIP ordinal or operand')
    # Invented ledger fields only; no instruction or operation behavior is modeled.
    initial = b'owner-header\n00000050\tlegacy\n'
    ledger = b'heading\n0x50\t1\t2\t0x50\told\tstop\t\theld\n'
    case = b'0x120\t1\t1\t\tRecord\tstop\t0x50\tcall-unowned-resume\n'
    site = Site(0x120,b'','Record',[],'',case.decode().strip().split('\t'))
    invented = {0x120:({0x120:site},1,'00000120-00000120',1)}
    need(projection([],invented,initial,initial,ledger+case)==(digest(initial),digest(initial),digest(ledger+case)),'empty projection')
    addition = b'00000120\tFUN_00000120\t0\tDEFAULT\t1\t00000120-00000120'
    expect = (initial+addition+b'\n',initial+addition+b'\t1\t1\t0\n',ledger+b'0x120\t1\t1\t0x120\tRecord\tcall\t0x50\t\n')
    need(projection([0x120],invented,initial,initial,ledger+case)==tuple(map(digest,expect)),'nonempty projection')
    site.ledger[7]='not-near-direct-call'
    veto('indirect cannot promote',projection,[0x120],invented,initial,initial,ledger+case)
    return {'refusals':tests,'fip_negatives':6,'raw_overlap_phases':4,'projection_positives':2}


def main():
    ap = argparse.ArgumentParser(allow_abbrev=False)
    ap.add_argument('--controls',action='store_true')
    ap.add_argument('--emit',action='store_true',help='write independent evidence, without approval')
    ap.add_argument('--root',type=Path,default=Path('.'))
    for flag in ('baseline','approved','post','owners'):
        ap.add_argument('--'+flag,type=Path)
    for flag in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha'):
        ap.add_argument('--'+flag)
    args = ap.parse_args()
    if args.controls:
        need(not any(v for k,v in vars(args).items() if k not in ('controls','root')),'standalone controls only')
        print(json.dumps(controls()))
        return
    need(args.baseline is not None,'missing baseline')
    for field in ('baseline','approved','post','owners'):
        value = getattr(args,field)
        if value is not None:
            setattr(args,field,args.root/value)
    post = (args.post,args.owners,args.owners_sha)
    need(all(post) or not any(post),'incomplete post options')
    if args.emit:
        need(not any(post) and not args.approved and not args.approved_sha,'emit is not authorization')
    else:
        need(args.approved and args.approved_sha,'missing external approval pin')
        raw = pin(args.approved,args.approved_sha)
    files,proposed,eligible,old,functions,sites = evidence(args)
    if args.emit:
        for name,data in files.items():
            (OUT/name).write_bytes(data)
        print(files['evidence.json'].decode(),end='')
        return
    chosen = authorization(raw,proposed)
    owners_sha,functions_sha,sites_sha = projection(chosen,eligible,old,functions,sites)
    if args.post:
        need(args.owners_sha==owners_sha,'external owners pin is not exact projection')
        pin(args.owners,owners_sha)
        pin(args.post/'functions.tsv',functions_sha)
        pin(args.post/'sites.tsv',sites_sha)
        receipt = json.loads((args.post/'generated.json').read_bytes())
        need(receipt['inputs']['functions']==owners_sha and receipt['inputs']['listing']==LIST and receipt['inputs']['client']==IMAGE,'post inputs')
        need(receipt['files']['functions.tsv']==functions_sha and receipt['files']['sites.tsv']==sites_sha,'post receipt')
    print(json.dumps(dict(selected=list(map(hex,chosen)),post=bool(args.post),owners=owners_sha,functions=functions_sha,
                          sites=sites_sha,evidence=digest(files['evidence.json']),dispatch_authorized=False),sort_keys=True))


if __name__=='__main__':
    main()
