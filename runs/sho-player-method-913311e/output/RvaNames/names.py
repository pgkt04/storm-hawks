"""W41 inert record crosswalk. No loader, control semantics or approvals."""
import argparse
from collections import Counter, defaultdict
from gzip import GzipFile
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import re
from struct import pack, unpack_from, iter_unpack

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FUN = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W38 = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
W40 = 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'
SEALS = {W38: ('808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5', '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'),
         W40: ('83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356', '096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66')}
W40_OWNERS = 'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
OWNER = b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438\n'
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
PLAYER = b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
PAIR = {0x994348:0x43d3c9, 0x99434c:0x43d3f9, 0x994350:0x43d429, 0x9956a8:0x44fe40, 0x9956ac:0x44fe6b}
DIRECT = (0x687338,0x43d3e8)
C = 0x694b8e
J = 0x694b9e
B = 0x400000
START = bytes.fromhex('8b542408')
OTHER = bytes.fromhex('ff742410') * 4
NEIGHBOR = bytes.fromhex('64a10000000050')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(s):
    return sha256(s).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    require(digest(data) == expected, f'pin: {path}')
    return data


def selected(data):
    require(data in (HEADER, HEADER + PLAYER), 'noncanonical selection')
    return data != HEADER


def u32(data, at):
    return unpack_from('<I', data, at)[0]


def backed(sections, va, length, name=None):
    matches = [(n, off + va - start) for n,start,extent,off in sections if start <= va and va + length <= start + extent]
    require(length > 0 and len(matches) == 1 and (name is None or name == matches[0][0]), f'backing: {va:#x}/{length}')
    return matches[0][1]


def image(data):
    nt = u32(data,60)
    opt = nt + 24
    word = lambda at: unpack_from('<H',data,at)[0]
    require(data[:2] == b'MZ' and data[nt:nt+4] == b'PE\0\0' and word(nt+4) == 332 and word(opt) == 267, 'image format')
    require(u32(data,opt+28) == B and u32(data,opt+92) >= 11 and word(nt+20) >= 96+11*8, 'image base/directories')
    sections = []
    for i in range(word(nt+6)):
        rec = opt + word(nt+20) + i*40
        name = data[rec:rec+8].rstrip(b'\0').decode('ascii')
        vs, rva, rs, off = unpack_from('<IIII',data,rec+8)
        require(off+rs <= len(data) and rva+vs <= u32(data,opt+56), 'section extent')
        for _,start,size,raw in sections:
            require((B+rva+min(vs,rs) <= start or B+rva >= start+size) and (off+rs <= raw or off >= raw+size), 'ambiguous section')
        sections.append((name,B+rva,min(vs,rs),off))
    directory, size = unpack_from('<II',data,opt+96+8*10)
    va = B + directory
    require(size == 64, 'directory extent')
    short = backed(sections,va,size,'.rdata')
    declared = u32(data[short:short+size],0)
    require(declared == 72, 'independent internal size')
    # Re-resolve the whole separate structure and only then its trailing fields.
    full = backed(sections,va,declared,'.rdata')
    tail = backed(sections,va+64,8,'.rdata')
    require(tail == full + size, 'noncontiguous extension')
    return sections, (va,short,size,declared,tail)


def target(row, tag, va):
    return row[3][-1] == [tag,None,[['ram',va,4]]]


def copy32(row):
    op, _, args = row[3][0]
    require(op == 'COPY' and len(args) == 1 and args[0][0] == 'const' and args[0][2] == 4, 'not a typed const32')
    return args[0][1]


def role(rows):
    shape = ' '.join(m+str(n) for _,n,m,_ in rows)
    if re.fullmatch(r'MOV4 LEA[236] MOV[36] XOR2 CALL5 (?:(?:ADD3 )?MOV[36] XOR2 CALL5 )?MOV5 JMP5',shape):
        if target(rows[-1], 'BRANCH', J) and all(target(r,'CALL',C) for r in rows if r[2]=='CALL'):
            return 'common', copy32(rows[-2])
    if shape == 'PUSH4 PUSH4 PUSH4 PUSH4 PUSH5 PUSH5 CALL5 ADD3 RET1':
        if target(rows[6],'CALL',0x6958ca) and copy32(rows[4]) == C:
            return 'other', copy32(rows[5])
    return None


def reverse(data,sections,listing):
    # Build this entirely from the listing and .text. No use of any putative table,
    # table extent, entry, or numeric overlap to pick candidate labels.
    _, start, length, off = next(s for s in sections if s[0]=='.text')
    delta = start - off
    labels = {}
    sources = defaultdict(list)
    shapes = Counter()
    tails = set()
    selected_rows = {}
    sequences = []
    candidates = count = 0
    triplet = []
    prev = start
    label = b'["BRANCH",null,[["ram",' + str(J).encode() + b',4]]]'
    for line in GzipFile(fileobj=BytesIO(listing)):
        a,n,m,_ = line.split(b',',3)
        va = int(a[1:]); size = int(n); pos = va-delta
        require(va >= prev and va+size <= start+length and size > 0, 'listing extent/order')
        if va != prev:
            sequences.clear(); triplet.clear()
        count += 1
        prev = va+size
        if m == b'"JMP"' and label in line:
            tails.add(va)
        if size==4 and ((m==b'"MOV"' and data.startswith(START,pos)) or (m==b'"PUSH"' and data.startswith(OTHER,pos))):
            sequences.append([]); candidates += 1
        if size==5 and m==b'"PUSH"' and data.startswith(NEIGHBOR,pos+5):
            triplet = [json.loads(line)]
        elif triplet:
            triplet.append(json.loads(line))
            if len(triplet)==3:
                if [(r[1],r[2]) for r in triplet] == [(5,'PUSH'),(6,'MOV'),(1,'PUSH')]:
                    v = copy32(triplet[0]); site = triplet[0][0]
                    require(data[site-delta:site-delta+5] == b'\x68'+pack('<I',v), 'source field')
                    sources[v].append(site)
                    for r in triplet:
                        selected_rows[r[0]] = (r[1],r[2],len(r[3]),False)
                triplet = []
        if not sequences:
            continue
        row = json.loads(line)
        for seq in sequences:
            seq.append(row)
        if m not in (b'"RET"',b'"JMP"'):
            if len(sequences[0]) >= 11:
                sequences.pop(0)
            continue
        for seq in sequences:
            result = role(seq)
            if result is None:
                continue
            name, marker = result
            first = seq[0][0]
            field = (seq[-2] if name=='common' else seq[5])[0] - delta + 1
            require(u32(data,field)==marker and first not in labels, 'label marker or duplicate')
            backed(sections,marker,4,'.rdata' if name=='common' else '.data')
            labels[first] = (name,marker,va,tuple(r[0] for r in seq))
            shapes[' '.join(r[2]+str(r[1]) for r in seq)] += 1
            for r in seq:
                selected_rows[r[0]] = (r[1],r[2],len(r[3]),True)
        sequences.clear()
    require({v[2] for v in labels.values() if v[0]=='common'} == tails, 'unpaired branch labels')
    require(len(labels)==6870 and len(tails)==6869 and candidates==7427, 'reverse coverage')
    require(set(labels)-set(sources)=={0x85d80b} and not set(sources)-set(labels) and all(len(x)==1 for x in sources.values()), 'unexpected source exceptions')
    return labels,sources,selected_rows,dict(shapes),candidates,count


def unique_run(data,sequence,sections):
    raw = data.find(sequence)
    require(raw >= 0 and data.find(sequence,raw+1)<0, 'missing or duplicate run')
    va, = (s+raw-o for n,s,l,o in sections if n=='.rdata' and o<=raw and raw+len(sequence)<=o+l)
    require(va%4==0 and backed(sections,va,len(sequence),'.rdata')==raw, 'table bounds')
    return raw,va


def compare(data,sections,config,labels):
    sequence = b''.join(pack('<I',x-B) for x in sorted(labels))
    raw,va = unique_run(data,sequence,sections)
    before = backed(sections,va-4,len(sequence)+8,'.rdata')
    require(u32(data,before)==u32(data,raw+len(sequence))==0,'unresolved boundary')
    require(unpack_from('<II',data,config[-1]) == (va,len(labels)), 'typed record pair mismatch')
    require(all(va <= k < va+len(sequence) and (k-va)%4==0 and u32(data,raw+k-va)==x and x+B in labels for k,x in PAIR.items()),'lost collision')
    require(u32(data,backed(sections,DIRECT[0],5,'.text'))==DIRECT[1], 'sixth alias')
    return va,raw,len(sequence),digest(sequence)


def provenance(data, sections, listing, run, labels, sources):
    va,raw,length,_ = run
    words = defaultdict(list)
    refs = defaultdict(list)
    raw_into = []
    fields_into = []
    for shift in range(4):
        view = memoryview(data)[shift:shift+((len(data)-shift)//4)*4]
        for i,(v,) in enumerate(iter_unpack('<I',view)):
            if v in labels:
                words[v].append(4*i+shift)
            if va <= v < va+length or va-B <= v < va+length-B:
                src = 4*i+shift
                origin = next((s+src-o for _,s,l,o in sections if o<=src and src+4<=o+l),None)
                raw_into.append([src,origin,v,'absolute' if v>=va else 'relative-shape'])
    # Pinned exporter uses compact, decimal integer nodes. Filter to relevant
    # field values before parsing each complete row; include all operand widths.
    nodes = re.compile(rb'\["(?:const|ram)",([0-9]{7,8}),[0-9]+\]')
    for line in GzipFile(fileobj=BytesIO(listing)):
        for number in nodes.findall(line):
            v = int(number)
            if v in labels or va<=v<va+length or va-B<=v<va-B+length:
                break
        else:
            continue
        pc,_,m,ops = json.loads(line)
        for k,(op,out,args) in enumerate(ops):
            for j,node in enumerate([out,*args],-1):
                if not node or node[0] not in ('const','ram'):
                    continue
                space,v,width = node
                rec = [pc,m,k,op,j,space,width]
                if v in labels:
                    refs[v].append(rec)
                if va<=v<va+length or va-B<=v<va-B+length:
                    fields_into.append([*rec,v])
    require(not any(t[-1]>=va for t in fields_into),'typed table reference')
    require(len(raw_into)==128 and sum(t[3]=='absolute' for t in raw_into)==47,'contact inventory')
    require(set(refs)==set(sources) and len(refs[0x6955d5])==2 and sum(map(len,refs.values()))==6870,'typed exceptions')
    require(sum(map(len,words.values()))==6972,'raw reference count')
    for v,sites in sources.items():
        field = backed(sections,sites[0],5,'.text')+1
        require(field in words[v] and [sites[0],'PUSH',0,'COPY',0,'const',4] in refs[v], 'missing absolute/typed pair')
    widened = []
    for cell,rva in PAIR.items():
        v = B+rva
        require(words[v]==[backed(sections,sources[v][0],5,'.text')+1] and len(refs[v])==1, 'ambiguous focal producer')
        for _,_,number,domain in raw_into:
            dest = number + (B if domain=='relative-shape' else 0)
            require(not cell<=dest<cell+4, 'raw focal storage reference')
        for rec in fields_into:
            span = rec[-2] if rec[-3]=='ram' else 1
            require(rec[-1] >= cell+4 or rec[-1]+span <= cell, 'absolute focal storage reference')
            if rec[-1]<cell-B+4 and rec[-1]+span>cell-B:
                require(is_label_overlap(rec,cell-B), 'unexplained lower-number width overlap')
                widened.append([cell,*rec])
    require(len(widened)==3 and {r[1] for r in widened}=={0x595687,0x5956c8,0x5956dd}, 'width overlap inventory')
    return words,refs,sorted(raw_into),fields_into,widened


def is_label_overlap(rec, edge):
    # A target field at a different, lower absolute label is not a storage span.
    return rec[3:7]==['CBRANCH',0,'ram',4] and rec[-1]<edge<rec[-1]+4


def table_sites(data, rows, labels, picked, widened):
    ledger = {}
    player = []
    pending = set(rows) | {DIRECT[0],C,J,0x6958ca}
    pending.update(v for r in widened for v in [r[1],r[-1]])
    low_starts = set()
    low = set(PAIR.values()) | {DIRECT[1]}
    stream = BytesIO(data)
    require(stream.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites header')
    counts = Counter()
    for line in stream:
        pc = int(line.partition(b'\t')[0],16)
        if pc in low:
            low_starts.add(pc)
        if 0x43d3b0 <= pc <= 0x43d438:
            player.append(line)
        if pc not in pending:
            continue
        pending.remove(pc)
        _,size,ops,owner,m,kind,tgt,why = line.decode('ascii').rstrip('\n').split('\t')
        ledger[pc] = (owner,m,kind,tgt,why)
        if pc in rows:
            n,name,k,resolved = rows[pc]
            require((int(size),m,int(ops))==(n,name,k),'disagrees with W22')
            counts[(resolved,kind,why)] += 1
            if resolved:
                require(not owner, 'new ownership of resolved row')
    require(not pending and len(player)==48,'missing rows')
    for cell,src,m,_,_,_,_,_,tgt in widened:
        require(ledger[src]==('0x595620',m,'branch',hex(tgt),'') and ledger[tgt]==('0x595620','MOV','native','',''), 'unqualified lower branch')
    require(low_starts=={0x43d429}, 'W40 listed alias facts')
    require(sum(len(r[-1]) for r in labels.values())==49942 and len(rows)==70549, 'non-disjoint role footprints')
    require(counts[True,'stop','call-unowned-resume']==7341 and counts[True,'stop','call-thunk']==1,'stop coverage')
    require(ledger[DIRECT[0]]==('0x686f30','CALL','call','0x68b710',''),'direct alias')
    require(ledger[J][2:]==('stop','','indirect-or-local-branch') and ledger[0x6958ca][2:]==('stop','','indirect-or-local-branch'),'lost held role')
    for rva in PAIR.values():
        first = B+rva
        require(ledger[first+12]==('','CALL','stop',hex(C),'call-unowned-resume') and ledger[first+22]==('','JMP','branch',hex(J),''), 'lost local refusal')
    prior = b''.join(player)
    start = data.index(prior)
    require(prior.count(b'\tcall-unowned-resume\n')==7,'ordinary site count')
    edited = []
    for line in player:
        cols = line.rstrip(b'\n').split(b'\t')
        require(cols[3]==b'', 'unexpected baseline owner')
        cols[3] = b'0x43d430'
        if cols[4]==b'CALL':
            require(cols[5]==b'stop' and cols[7]==b'call-unowned-resume','unknown transition')
            cols[5],cols[7] = b'call',b''
        edited.append(b'\t'.join(cols)+b'\n')
    h = sha256(memoryview(data)[:start]); h.update(b''.join(edited) if picked else prior); h.update(memoryview(data)[start+len(prior):])
    return ledger,{str(k):n for k,n in counts.items()},h.hexdigest()


def owner_projection(data, picked):
    seen = 0
    offset = 0
    first = None
    last = -1
    for i,line in enumerate(BytesIO(data)):
        if i:
            entry = int(line[:8],16)
            require(entry>last and entry not in (0x43d430,0x44ff10), 'predecessor scope')
            if first is None and entry>0x43d430:
                first = offset
            seen += 1
            last = entry
        offset += len(line)
    require(seen==34247 and first is not None, 'W40 owner domain')
    buf = memoryview(data)
    h = sha256(buf[:first])
    if picked:
        h.update(OWNER)
    h.update(buf[first:])
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser(allow_abbrev=False)
    for p in ('root','baseline','baseline-sha','baseline-catalog-sha','baseline-index-sha','approved','approved-sha','post','owners','owners-sha'):
        ap.add_argument('--'+p,required=p not in ('post','owners','owners-sha'))
    a = ap.parse_args()
    root = Path(a.root)
    base = root/a.baseline
    picked = selected(pinned(root/a.approved,a.approved_sha))
    require(SEALS.get(a.baseline_sha)==(a.baseline_index_sha,a.baseline_catalog_sha),'baseline seal tuple')
    if a.post or a.owners or a.owners_sha:
        require(a.post and a.owners and a.owners_sha and a.baseline_sha==W40,'incomplete physical records or wrong predecessor')
        named = root / ('runs/sho-player-method-913311e' if picked else 'runs/sho-backward-methods-913311e')
        require((root/a.post).resolve()==(named/'generated').resolve() and (root/a.owners).resolve()==(named/'export/functions.tsv').resolve(), 'wrong post path')
    index = json.loads(pinned(base.parent/'INDEX.json',a.baseline_index_sha))
    catalog = json.loads(pinned(base/'generated.json',a.baseline_catalog_sha))
    require(index['integrity']['generated/generated.json']==a.baseline_catalog_sha and index['integrity']['generated/sites.tsv']==catalog['files']['sites.tsv']==a.baseline_sha,'external baseline binding')
    export = root/'runs/sho-script-owners-913311e/export'
    listing = pinned(export/'indexed/sho.text.jsonl.gz',LIST)
    funcs = pinned(export/'functions.tsv',FUN)
    data = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    sections,config = image(data)
    labels,sources,rows,shapes,candidates,count = reverse(data,sections,listing)
    require(not any(int(line[:8],16) in labels for line in funcs.splitlines()[1:]), 'W22 entry')
    run = compare(data,sections,config,labels)
    aliases = []
    for src,v in sorted({**PAIR,DIRECT[0]:DIRECT[1],0x88f751:0x43d430,0x890071:0x44ff10}.items()):
        off = backed(sections,src,4)
        require(u32(data,off)==v, 'old observation')
        aliases.append([src,off,v,data[off:off+4].hex(),v in (0x43d429,0x43d430,0x44ff10)])
    words,refs,raw_into,fields_into,widened = provenance(data,sections,listing,run,labels,sources)
    sites = pinned(base/'sites.tsv',a.baseline_sha)
    ledger,counts,forecast = table_sites(sites,rows,labels,picked,widened)
    post = 'absent'
    projected = None
    if a.baseline_sha==W40:
        owners = pinned(base.parent/'export/functions.tsv',W40_OWNERS)
        projected = owner_projection(owners,picked)
    if a.post:
        require(a.owners_sha==projected,'owner scope')
        pinned(root/a.owners,projected)
        pinned(root/a.post/'sites.tsv',forecast)
        post = 'W41 exact site forecast and scoped owner delta' if picked else 'W40 empty identity only'
    records = []
    for i,(label,(family,marker,tail,pcs)) in enumerate(sorted(labels.items())):
        slot = run[0]+4*i
        records.append([i,slot,label-B,label,family,marker,tail,len(pcs),sources.get(label,[]),sorted(words[label]),refs[label],
                        [p for p in pcs if ledger[p][2]=='stop']])
    print(json.dumps(dict(author='RvaNames',authority='none; metadata only; retain address-taken and all refusals',
        pins=dict(image=IMAGE,W22_listing=LIST,W22_functions=FUN,sites=a.baseline_sha,catalog=a.baseline_catalog_sha,index=a.baseline_index_sha,selection=a.approved_sha),
        picked=picked,forecast_sites=forecast,forecast_owners=projected,post=post,sections=sections,
        original_source_offset_number_word_listed=aliases,
        config={'va_offset_directoryLength_internalLength_externalOffset':config,'directoryContainsTrailingPair':False,'loaderSemantics':'not inferred'},
        reverse=dict(listed=count,candidates=candidates,excluded=candidates-len(labels),accepted_shapes=shapes,tableVA_offset_bytes_sha256=run),
        sites=counts,roles={hex(k):ledger[k] for k in (C,J,0x6958ca,DIRECT[0])},
        direct_window=[*DIRECT,data[backed(sections,DIRECT[0],5):backed(sections,DIRECT[0],5)+5].hex()],
        storage_raw_offset_source_value_domain=raw_into,storage_typed=fields_into,
        lower_numeric_width_overlaps_branch_labels_not_data=widened,
        typed_counts=dict(Counter(len(refs[x]) for x in labels)),absolute_counts=dict(Counter(len(words[x]) for x in labels)),
        focal=[r for r in records if r[1] in PAIR],
        record_keys='index slot recorded resolved family marker final count listed_Push raw_LE32_file_offsets typed_refs explicit_stops'.split(),
        records=records),separators=(',',':')))


if __name__ == '__main__':
    main()
