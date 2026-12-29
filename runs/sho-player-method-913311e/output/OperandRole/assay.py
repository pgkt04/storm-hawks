"""Inert W41 method reference assay. No loader, guest execution or control authority."""
import argparse
import gzip
import hashlib
import io
import json
import re
import struct
from collections import Counter
from pathlib import Path

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W22 = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W40 = 'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
PLAYER = b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
# entry, body, registration, slot, maximal fences around body and registration (exclusive end)
METHODS = [(0x43d430,0x43d3b0,0x88f750,0x8a4ee8,0x43d3a6,0x43d440,0x88f74c,0x88f780),
           (0x44ff10,0x44fe20,0x890070,0x8a5018,0x44fe18,0x44ff20,0x890065,0x8900a0)]
# W40 observations, not assertions that these words are absolute targets.
AUX = [(0x89d390,0xa55830,0x8abd94,b'player\0'),(0x89d750,0xa56188,0x8accc4,b'cancelCallback\0')]
OBSERVED = {0x687338:0x43d3e8, 0x994348:0x43d3c9, 0x99434c:0x43d3f9,
            0x994350:0x43d429, 0x9956a8:0x44fe40, 0x9956ac:0x44fe6b}
PUSHES = {0x994348:0x4a1602, 0x99434c:0x4a1662, 0x994350:0x4a16c2,
          0x9956a8:0x5462c2, 0x9956ac:0x546372}
RVA_SHAPES = {0x657756:0x3d434, 0x6577bf:0x3d3cb, 0x4473d7:0x4fec5, 0x52fe85:0x4fee9,
              0x9aa7e4:0x48f754, 0x696132:0x49008c, 0x941a66:0x490075,
              0xa38e92:0x490076, 0xa38ffa:0x490076, 0xa3915a:0x490076, 0xa503ce:0x49007a,
              0xa78700:0x490065, 0xa789f2:0x490065}


def need(ok, detail):
    if not ok:
        raise ValueError(detail)


def pinned(path, expected):
    b = path.read_bytes()
    need(hashlib.sha256(b).hexdigest() == expected, str(path))
    return b


def selected(packet):
    need(packet in (HEADER, HEADER + PLAYER), 'proposal must be canonical zero or player only')
    return bool(packet[len(HEADER):])


def u32(b, i):
    return struct.unpack_from('<I', b, i)[0]


class Image:
    def __init__(self, b):
        self.data = b
        pe = u32(b, 60)
        need(b[pe:pe+4] == b'PE\0\0' and u32(b, pe+52) == BASE, 'image')
        n, osize = struct.unpack_from('<H12xH', b, pe+6)
        self.sections = {}
        self.virtual = {}
        for i in range(n):
            name, vs, rva, size, pos = struct.unpack_from('<8sIIII', b, pe+24+osize+i*40)
            need(pos+size <= len(b), name)
            self.sections[name.rstrip(b'\0').decode()] = (BASE+rva, pos, min(size, vs))
            self.virtual[name.rstrip(b'\0').decode()] = (BASE+rva,vs)

    def at(self, addr, width):
        # Require exactly one backed section for the full interval.
        offset, = [pos+addr-start for start,pos,n in self.sections.values()
                   if start <= addr and addr+width <= start+n]
        return self.data[offset:offset+width]

    def origin(self, off):
        pair, = [(name,start+off-pos) for name,(start,pos,n) in self.sections.items()
                 if pos <= off and off+4 <= pos+n]
        return pair

    def words(self, addr, count):
        return struct.unpack('<'+'I'*count, self.at(addr, 4*count))


def ranges(im):
    labels = {}
    def add(lo, end, name):
        for v in range(lo, end):
            need(v not in labels, 'overlap')
            labels[v] = name
    for entry,body,reg,slot,lo,end,rlo,rend in METHODS:
        for a,b,c,d,k in [(lo,body,entry+9,end,'body'),(rlo,reg,reg+37,rend,'registration')]:
            need(im.at(a-1,1) != b'\xcc' and im.at(d,1) != b'\xcc', 'fence truncation')
            for x,y in ((a,b),(c,d)):
                need(im.at(x,y-x) == b'\xcc'*(y-x), 'not CC')
                add(x,y,hex(entry)+'.'+k+'.pad')
            add(b,c,hex(entry)+'.'+k)
        add(slot,slot+4,hex(entry)+'.slot')
    for cell in (*OBSERVED,0x696532):
        add(cell,cell+(5 if cell==0x687338 else 4),'cell.'+hex(cell))
    for clean,desc,name,text in AUX:
        add(clean,clean+10,'aux.cleanup')
        add(desc,desc+44,'aux.descriptor')
        add(name,name+len(text),'aux.name')
        need(im.at(name,len(text))==text, 'method name')
        start,vs = im.virtual['.data']
        need(start+im.sections['.data'][2]<=desc and desc+44<=start+vs, 'descriptor virtual tail')
    return labels


def raw_hits(b, domain):
    for i in range(len(b)-3):
        v = struct.unpack_from('<I',b,i)[0]
        if v in domain:
            yield i,v


def relative_hits(b, start, domain):
    # Unaligned byte-window comparison only. A match is not an instruction.
    pattern = rb'(?=[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f[\x80-\x8f])'
    for match in re.finditer(pattern,b):
        i = match.start()
        w = 6 if b[i]==15 else 5 if b[i] in (232,233) else 2
        if i+w > len(b):
            continue
        value = start+i+w+int.from_bytes(b[i+(2 if w==6 else 1):i+w],'little',signed=True)
        if value in domain:
            yield start+i, w, value


def listed_call(addr, width, mnemonic, ops, encoding, target):
    need((width,mnemonic)==(5,'CALL') and encoding==b'\xe8'+struct.pack('<i',target-addr-5),
         'call field geometry')
    need(ops == [['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
                 ['STORE',None,[['space','ram',0],['register',16,4],['const',addr+5,4]]],
                 ['CALL',None,[['ram',target,4]]]], 'not exact direct call')


def listed_push(row, encoding, target):
    _, w, m, ops = row
    need((w,m)==(5,'PUSH') and encoding==b'\x68'+struct.pack('<I',target), 'push field geometry')
    need(ops == [['COPY',['unique',544512,4],[['const',target,4]]],
                 ['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
                 ['STORE',None,[['space','ram',0],['register',16,4],['unique',544512,4]]]],
         'not exact PUSH immediate')


def repeated_data(im):
    # Independent descriptor embeds width 16, two 256 counts, and the first record VA.
    width,_,n,count,base = im.words(0x8cd618,5)
    need((width,n,count,base)==(16,256,256,0x695ca0), 'array descriptor')
    for i in range(n):
        need(im.words(base+i*width,4)==(0x8c9d74,i,0x8000000c+i*256,0), 'array field mismatch')
    for pos in (0x696532,0x696132):
        ordinal, shift = divmod(pos-base,width)
        need(shift==2 and im.words(pos,1)[0]==ordinal*65536+0x8c, 'cross-field position')
    return dict(base=hex(base), count=n, width=width, descriptor='0x8cd618',
                split_ordinals=['0x89','0x49'], other_listed_INT3_in_run='0x696969')


def split_shape(im, pos):
    # The five optional cancel registration RVA number matches are unaligned halves.
    # Verify neighbors by storage layout only; the .text fields need not be listed entries.
    start,_,length = im.sections['.text']
    if pos==0x941a66:
        stride, fields = 16, [0x1004a,0x10049,0x200c0]
    else:
        stride, fields = (16 if pos==0xa503ce else 20), [0x69,0x49,0x6c]
    records = []
    for i, field in enumerate(fields):
        p = pos+2+(i-1)*stride
        val, = im.words(p,1)
        need(val==field, 'unaligned record tag')
        a,b = im.words(p-8,2)
        need(start<=a<start+length and start<=b<start+length, 'paired fields')
        records.append([hex(a),hex(b),hex(field)])
    return records


def census(im, labels):
    resolved = {OBSERVED[p]+BASE: addr for p,addr in PUSHES.items()}
    shapes = {a-BASE for a,name in labels.items() if not name.startswith('aux.')}
    watch = set(labels) | shapes | set(resolved)
    need(len(watch)==len(labels)+len(shapes)+len(resolved), 'domain collision')
    expected = dict(OBSERVED)
    expected[0x696532] = 0x89008c
    for entry,_,reg,slot,*_ in METHODS:
        expected[slot] = reg
        expected[reg+1] = entry
    for (_,_,reg,*_), (clean,desc,name,_) in zip(METHODS,AUX,strict=True):
        expected.update({reg+6:name,reg+16:desc,reg+26:clean,clean+1:desc})
    expected.update(RVA_SHAPES)
    expected.update({a+1:t for t,a in resolved.items()})
    raw = {}
    for off,value in raw_hits(im.data, watch):
        section,addr = im.origin(off)
        need(addr not in raw, 'duplicate backing')
        raw[addr] = dict(file_offset=hex(off),section=section,bytes=im.data[off:off+4].hex(),
                         numeral=hex(value),destination=labels.get(value) or labels.get(value+BASE) or 'resolved',
                         domain='RVA-shape-only' if addr in RVA_SHAPES else 'resolved-VA' if value in resolved else 'VA-shape')
    need({a:int(row['numeral'],16) for a,row in raw.items()}==expected, 'new, changed or missing raw contact')
    start,off,n = im.sections['.text']
    relative = list(relative_hits(memoryview(im.data)[off:off+n],start,set(labels)|set(resolved)))
    return raw, relative, resolved, watch


def typed_role(labels, source, target, op, out, index, space, size, width, resolved):
    if target in resolved:
        need((source,op,out,index,space,size)==(resolved[target],'COPY',False,0,'const',4), 'installer role')
        return 'retained-address-taken'
    if target not in labels:
        need(space=='ram' and op in ('CALL','CBRANCH','BRANCH') and index==0 and not out and size==4 or
             space=='const' and op=='STORE' and index==2 and not out and size==4 and target==source+width,
             'unexplained typed RVA numeral')
        return 'separate-VA-not-RVA'
    need(not out and size==4, 'untyped width or output')
    if labels[target].startswith('aux.'):
        need((op,index,space)==('COPY',0,'const') and any((source,target) in (
            (reg+5,name),(reg+15,desc),(reg+25,clean),(clean,desc))
            for (_,_,reg,*_),(clean,desc,name,_) in zip(METHODS,AUX,strict=True)), 'extra metadata contact')
        return 'aux-literal'
    if any(source==reg and target==entry for entry,_,reg,*_ in METHODS):
        need((op,index,space)==('COPY',0,'const'), 'registration literal role')
        return 'entry-address-taken'
    name = labels[target]
    need(name==labels.get(source) and name.endswith(('.body','.registration')), 'foreign, pad or cell contact')
    if (op,index,space)==('STORE',2,'const') and target==source+width:
        return 'continuation'
    need(op in ('BRANCH','CBRANCH') and index==0 and space=='ram', 'unexplained literal')
    return 'internal-edge'


def scan(im, labels, raw, relative, resolved, watch, listing, sites, packet):
    # One ordered zip ensures that a site or varnode cannot be omitted, substituted or duplicated.
    keep = set(labels) | set(raw) | {a for a,w,t in relative} | set(PUSHES.values()) | set(resolved)
    keep.update([0x696969,0x68b710,0x68733d,0x48f754,0x48f7df,0x687333,0x686f30])
    for a in (*PUSHES.values(),*resolved):
        keep.update(range(a,a+17))
    for p in (0x941a66,0xa38e92,0xa38ffa,0xa3915a,0xa503ce):
        keep.add(im.words(p-2,1)[0])
    for *_,lo,end,rlo,rend in METHODS:
        keep.update((lo-1,rlo-1))
    candidates = {v-d for v in keep for d in range(15)}
    old = io.BytesIO(sites)
    header = old.readline()
    need(header==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites header')
    projection = hashlib.sha256(header)
    controls = []
    retained,cover,contacts,generated_targets = {},{},{},[]
    n,stop,changed,count_ops = 0,0,0,0
    spaces, nonaddresses = Counter(),Counter()
    ram_widths = Counter()
    interior = set(labels)|set(resolved)
    near = {a-i for a in interior for i in range(1,33)} - interior
    with gzip.GzipFile(fileobj=io.BytesIO(listing)) as rows:
        for line,s in zip(rows,old,strict=True):
            row = json.loads(line)
            a,w,m,ops = row
            n += 1
            count_ops += len(ops)
            need(stop<=a and 0<w<=15, 'listing overlap')
            stop = a+w
            aa,ww,nn,owner,mm,kind,dest,reason = s.rstrip(b'\r\n').split(b'\t')
            need(int(aa,16)==a and int(ww)==w and int(nn)==len(ops) and mm.decode()==m, 'listing to site')
            if dest and int(dest,16) in labels:
                generated_targets.append((a,int(dest,16)))
            if a in candidates and any(v in keep for v in range(a,stop)):
                retained[a] = (row,owner.decode(),kind.decode(),int(dest,16) if dest else None,reason.decode())
                for k in range(a,stop):
                    cover[k] = a
            for j,(op,out,ins) in enumerate(ops):
                if op=='CALLIND' and a in labels:
                    controls.append(a)
                for index in range(-1 if out else 0,len(ins)):
                    space,t,size = out if index==-1 else ins[index]
                    spaces[space] += 1
                    if space=='ram':
                        ram_widths[size] += 1
                        need(0<size<=32,'RAM width coverage')
                        if t in near:
                            need(all(k not in interior for k in range(t+1,t+size)), 'cross-boundary RAM contact')
                    if t not in watch:
                        continue
                    if space not in ('const','ram'):
                        nonaddresses[f'{space}:{hex(t)}'] += 1
                        continue
                    role = typed_role(labels,a,t,op,index<0,index,space,size,w,resolved)
                    if role=='continuation':
                        need(m=='CALL' and ops[-1][0] in ('CALL','CALLIND'), 'continuation without CALL')
                        role = 'stored-coordinate-only' if ops[-1][0]=='CALLIND' else 'stored-return-label'
                    if role=='internal-edge':
                        need(kind==b'branch' and dest and int(dest,16)==t, 'branch to site')
                    contacts.setdefault(a,[]).append(dict(value=hex(t),mnemonic=m,op=op,op_index=j,
                            varnode=index,space=space,width=size,role=role))
            if 0x43d3b0<=a<=0x43d438 and packet:
                need(not owner,'existing player owner')
                if mm==b'CALL':
                    need(kind==b'stop' and reason==b'call-unowned-resume' and bool(dest),'old CALL')
                    kind,reason = b'call',b''
                s = b'\t'.join((aa,ww,nn,b'0x43d430',mm,kind,dest,reason))+b'\n'
                changed += 1
            projection.update(s)
    need(n==1422697 and changed==48*packet,'count')
    need(controls==[0x44fe97,0x44feb1], 'preserve two computed calls')
    for a in controls:
        need(retained[a][1:]==('','stop',None,'not-near-direct-call'),'computed stop')
    edges = [(a,int(r['value'],16)) for a,rs in contacts.items() for r in rs if r['role']=='internal-edge']
    need(edges==generated_targets and all(t in retained for a,t in edges),'contact edges')
    for entry,body,reg,slot,first,_,rfirst,_ in METHODS:
        need([(a,t) for a,t in edges if t in (entry,body)]==[(entry+4,body)], 'only lower-body wrapper')
        need(all(retained[addr-1][0][2]=='RET' for addr in (first,rfirst)), 'preceding RET')
        for lo,end,owner in [(body,entry+9,''),(reg,reg+37,hex(reg))]:
            need(cover[lo]==lo and cover[end-1]+retained[cover[end-1]][0][1]==end,'listed envelope')
            need(all(retained[cover[v]][1]==owner for v in range(lo,end)),'owner')
        listed_push(retained[reg][0],im.at(reg,5),entry)
        raw[reg+1]['role'] = 'named entry PUSH immediate'
        raw[slot]['role'] = 'retained registration slot'
    for v,name in labels.items():
        if name.endswith(('.pad','.slot')):
            need(v not in cover,'listed pad/slot')
    summary = dict(rows=n,ops=count_ops,spaces=spaces,ram_widths=ram_widths,nonaddress_coincidences=nonaddresses,
                   computed_stops=list(map(hex,controls)),projection_sites=projection.hexdigest(),changed=changed)
    return retained,cover,contacts,edges,summary


def role_proof(im, labels, raw, relative, retained, cover, contacts, edges, owners):
    def call(a):
        row,owner,kind,target,reason = retained[a]
        need(kind in ('call','stop') and target is not None,'call site')
        listed_call(*row,im.at(a,5),target)
        return dict(site=hex(a),bytes=im.at(a,5).hex(),owner=owner,target=hex(target),
                    resume=hex(a+5),kind=kind,reason=reason)

    raw[0x687338].update(role='opcode + low three rel32 bytes',envelope=call(0x687338))
    need(retained[0x687338][1:]==('0x686f30','call',0x68b710,''),'named call')
    need(retained[0x687333][0][1:3]==[5,'MOV'] and retained[0x68733d][0][1:3]==[5,'PUSH'] and
         retained[0x68733d][1]=='0x686f30' and retained[0x68b710][1]=='0x68b710','call neighbors')
    need(b'00686f30\tFUN_00686f30\t0\tDEFAULT\t4386\t00686f30-00688051\n' in owners,'call owner')
    for p in (0x657756,0x6577bf,0x4473d7):
        raw[p].update(role='complete rel32 field, not an RVA',envelope=call(p-1))
    a = 0x52fe85
    row,owner,kind,target,reason = retained[a]
    need(row[1:]==[5,'JMP',[['BRANCH',None,[['ram',target,4]]]]] and kind=='branch' and
         im.at(a,5)==b'\xe9'+struct.pack('<i',target-a-5),'branch envelope')
    raw[a].update(role='opcode + low three rel32 bytes',target=hex(target),owner=owner)
    for p in (0x696532,0x696132):
        need(all(i not in cover for i in range(p,p+4)),'array window listed')
        raw[p].update(role='field[0] high half + field[1] ordinal low half',record=im.at(p-2,16).hex())
    need(retained[0x696969][1:]==('','stop',None,'instruction:INT3'),'independent run stop')
    for p,key in ((0xa78700,'StringFileInfo'),(0xa789f2,'VarFileInfo')):
        seq = (key+'\0').encode('utf-16le')
        need(im.at(p-key.index('eI')*2,len(seq))==seq and raw[p]['section']=='.rsrc','resource')
        raw[p].update(role='UTF16LE eI split',key=key)
    for p in (0x941a66,0xa38e92,0xa38ffa,0xa3915a,0xa503ce):
        fields = split_shape(im,p)
        need(int(fields[1][1],16) not in cover,'table pair marked unlisted')
        raw[p].update(role='unaligned cross-field data, no named entry asserted; held',fields=fields)
    need(im.words(0x9aa7c8,8)==(64,0,0,0x48f7df,64,0,0,0x48f754),'paired exception labels')
    need(im.words(0x9aa81c,1)==(0x9aa7d8,) and im.words(0x9aa830,1)==(0x9aa7c8,), 'pair references')
    for t in (0x48f7df,0x48f754):
        need(retained[t][1]==hex(t) and f'{t:08x}\tCatch_All@{t:08x}\t'.encode() in owners,'retained Catch_All')
    raw[0x9aa7e4].update(role='separate named Catch_All VA address-taken, not registration+4',
                         peer='0x48f7df')
    for p,a in PUSHES.items():
        t = BASE+OBSERVED[p]
        listed_push(retained[a][0],im.at(a,5),t)
        need(im.at(a+5,7)==bytes.fromhex('64a10000000050') and retained[a+5][0][1:3]==[6,'MOV']
             and retained[a+11][0][1:3]==[1,'PUSH'],'paired producer')
        need(retained[t][1]=='' and retained[t][0][1:3]==[4,'MOV'] and
             retained[t+12][1:]==('','stop',0x694b8e,'call-unowned-resume'),'preserve address-taken nonowner and stop')
        raw[p].update(role='RVA record witness; table identity requires separate verification',
                      resolved=hex(t),installer=hex(a),retained_stop=call(t+12))
        raw[a+1].update(role='separate retained address-taken PUSH',cell=hex(p))
    for (_,_,reg,*_), (clean,desc,name,_) in zip(METHODS,AUX,strict=True):
        for at,t in ((reg+5,name),(reg+25,clean)):
            listed_push(retained[at][0],im.at(at,5),t)
            raw[at+1].update(role='supplemental PUSH literal')
        for at in (clean,reg+15):
            need(retained[at][0]==[at,5,'MOV',[['COPY',['register',4,4],[['const',desc,4]]]]] and
                 im.at(at,5)==b'\xb9'+struct.pack('<I',desc),'paired metadata MOV')
            raw[at+1].update(role='supplemental MOV literal; descriptor virtual only')
    for p,r in raw.items():
        t = int(r['numeral'],16)
        if p in RVA_SHAPES:
            t += BASE
        r['destination_tile'] = hex(cover[t]) if t in cover else None
        r['listed_start'] = t in retained
        need('role' in r,'missing classification')
    windows = []
    typed = []
    for p,w,t in relative:
        a = cover[p]
        row,owner,kind,target,reason = retained[a]
        need(p+w<=a+row[1], 'relative window crosses envelope')
        r = dict(source=hex(p),value=hex(t),bytes=im.at(p,w).hex(),container=hex(a),
                 container_bytes=im.at(a,row[1]).hex(),mnemonic=row[2],offset=p-a,owner=owner)
        if p==a:
            need((p,t) in edges and kind=='branch' and target==t and w==row[1],'unexplained relative')
            r['role'] = 'typed-internal-edge'
            typed.append((p,t))
        elif row[2]=='CALL':
            r.update(role='inside rel32 field',call=call(a))
        elif row[2]=='JMP':
            need(kind=='branch' and ((a,target) in edges or (a,target)==(0x89d3f5,0x657370)) and
                 row[3]==[['BRANCH',None,[['ram',target,4]]]] and
                 im.at(a,5)==b'\xe9'+struct.pack('<i',target-a-5),'JMP source')
            r.update(role='inside branch field',target=hex(target))
        else:
            need(row==[0x44fe37,6,'MOV',[['COPY',['register',8,4],[['ram',0xa16b7c,4]]]]] and
                 im.at(a,6)==bytes.fromhex('8b157c6ba100'),'MOV source')
            r.update(role='inside separate MOV literal',field='0xa16b7c')
        windows.append(r)
    need(typed==edges,'two-way branch equality')
    return windows


def projection(owners, packet):
    if not packet:
        return hashlib.sha256(owners).hexdigest()
    new = b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438\n'
    digest = hashlib.sha256()
    source = io.BytesIO(owners)
    digest.update(source.readline())
    inserted = False
    for line in source:
        need(line[:8] not in (b'0043d430',b'0044ff10'), 'already owned')
        if not inserted and line[:8]>new[:8]:
            digest.update(new)
            inserted = True
        digest.update(line)
    need(inserted,'no insertion point')
    return digest.hexdigest()


def main():
    p = argparse.ArgumentParser(allow_abbrev=False)
    for key in ('root','baseline','approved'):
        p.add_argument('--'+key,type=Path,required=True)
    for key in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):
        p.add_argument('--'+key,required=True)
    p.add_argument('--post',type=Path)
    p.add_argument('--owners',type=Path)
    p.add_argument('--owners-sha')
    a = p.parse_args()
    need((a.post is None)==(a.owners is None)==(a.owners_sha is None),'partial post')
    base = (a.root/a.baseline).resolve()
    oldsha = {'8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26':W22,
              'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d':W40}[a.baseline_sha]
    if oldsha==W22:
        identity = ('sho-string-sentinels-913311e','6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64',
                    '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5')
        need(not a.post,'W38 preview only')
    else:
        identity = ('sho-backward-methods-913311e','096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66',
                    '83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356')
    need(base==(a.root/'runs'/identity[0]/'generated').resolve() and
         (a.baseline_catalog_sha,a.baseline_index_sha)==identity[1:],'unrecognized baseline')
    packet = selected(pinned(a.approved,a.approved_sha))
    if a.post:
        run = (a.root/'runs/sho-player-method-913311e').resolve() if packet else base.parent
        need(a.post.resolve()==run/'generated' and a.owners.resolve()==run/'export/functions.tsv','post paths')
    index = json.loads(pinned(base.parent/'INDEX.json',a.baseline_index_sha))
    cat = json.loads(pinned(base/'generated.json',a.baseline_catalog_sha))
    need(index['integrity']['generated/generated.json']==a.baseline_catalog_sha and
         index['integrity']['generated/sites.tsv']==cat['files']['sites.tsv']==a.baseline_sha and
         index['input_sha256']==cat['inputs']['client']==IMAGE and cat['inputs']['listing']==LIST and
         cat['inputs']['functions']==oldsha,'baseline chain')
    export = a.root/'runs/sho-script-owners-913311e/export'
    owner_dir = export if oldsha==W22 else a.root/'runs/sho-backward-methods-913311e/export'
    owners = pinned(owner_dir/'functions.tsv',oldsha)
    im = Image(pinned(a.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE))
    labels = ranges(im)
    raw,relative,resolved,watch = census(im,labels)
    array = repeated_data(im)
    ledger,cover,contacts,edges,summary = scan(im,labels,raw,relative,resolved,watch,
        pinned(export/'indexed/sho.text.jsonl.gz',LIST),pinned(base/'sites.tsv',a.baseline_sha),packet)
    windows = role_proof(im,labels,raw,relative,ledger,cover,contacts,edges,owners)
    owner_sha = projection(owners,packet)
    if a.post:
        need(a.owners_sha==owner_sha,'post owner anchor')
        pinned(a.owners,owner_sha)
        pinned(a.post/'sites.tsv',summary['projection_sites'])
    summary.update(player_proposed=packet,post_verified=bool(a.post),projection_owners=owner_sha,
                   body_cells=6,relative_windows=len(windows),raw_windows=len(im.data)-3,
                   typed_count=sum(map(len,contacts.values())),labels=Counter(labels.values()),
                   authority=False,cancel='HOLD',table_identity='independent mandatory gate',
                   seals=dict(image=IMAGE,listing=LIST,owners=oldsha,sites=a.baseline_sha,
                       index=a.baseline_index_sha,catalog=a.baseline_catalog_sha,approved=a.approved_sha))
    print(json.dumps(dict(summary=summary,array=array,raw={hex(k):v for k,v in raw.items()},
          typed={hex(k):v for k,v in contacts.items()},relative=windows),indent=2,sort_keys=True))


if __name__=='__main__':
    main()
