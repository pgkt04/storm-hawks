"""Static W26 selected-cell/readback gate. Does not interpret any guest records."""
import argparse
import bisect
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
import struct
import sys

OUT = Path(__file__).resolve().parent
W13 = Path('runs/sho-methods-913311e/output/TableEvidence')
W22 = Path('runs/sho-script-owners-913311e/export')
W23 = Path('runs/sho-data-ops-913311e')
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
ARCH = W22 / 'indexed/sho.text.jsonl.gz'
SITES = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
LAYOUT = 'bf7b95ae70479679006599c6627a3d6967d21f5155d0c7b3df0bd7ccc0d11251'
PINS = {PE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    ARCH:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    Path(str(ARCH)+'.widths'):'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W22/'functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    W23/'INDEX.json':'6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    W13/'confidence.tsv':'746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649',
    W13/'cells.tsv':'f61cb8bc59dd051d7dc8c97ff4d387a308ac73d1389d87d4782ccc95ac74d7ac',
    W13/'ranked.tsv':'34fafe040f5b191f271f2473b6f6984c5ddebd53d370d3f90c2b407527c55be0',
    W13/'installers.tsv':'2437a5cfe364c69ff7dff003f457fc2eedbe866b4fdcd374391e077425ba6e9e'}
AHEADER = 'entry cell run_start run_end'
PHEADER = 'entry end_exclusive cell run_start run_end'
U32 = struct.Struct('<I')
REG = 'eax ecx edx ebx esp ebp esi edi'.split()
HEX = re.compile(rb'0x(?:0|[1-9a-f][0-9a-f]{0,7})\Z')


def require(x, msg):
    if not x:
        raise ValueError(msg)


def check(data, expected, name):
    require(re.fullmatch('[0-9a-f]{64}', expected or '') and data == expected, 'digest: '+str(name))


def pin(path, expected):
    with path.open('rb') as f:
        h = sha256()
        while c := f.read(1 << 20):
            h.update(c)
    check(h.hexdigest(), expected, path)


def tsv(path):
    with path.open(encoding='ascii', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))


def tup(r, keys):
    return tuple(int(r[k], 16) for k in keys.split())


def encode(cols, rows):
    return ('\t'.join(cols.split())+'\n'+''.join('\t'.join(map(str,r))+'\n' for r in rows)).encode('ascii')


@dataclass(frozen=True)
class Sec:
    lo: int
    end: int
    fp: int
    flags: int

    def has(self, a, n=1):
        return self.lo <= a <= a+n <= self.end

    def off(self, a):
        return self.fp + a-self.lo


def ro_rights(s):
    return (s.flags & 0xe00000e0) == 0x40000040


class Image:
    def __init__(self, raw):
        self.raw = raw
        require(raw[:2] == b'MZ', 'MZ')
        p = U32.unpack_from(raw,60)[0]; o=p+24
        machine, count = struct.unpack_from('<HH',raw,p+4)
        osz = struct.unpack_from('<H',raw,p+20)[0]
        require(raw[p:p+4] == b'PE\0\0' and machine == 0x14c and struct.unpack_from('<H',raw,o)[0] == 0x10b, 'PE32')
        img = U32.unpack_from(raw,o+28)[0]; self.sec={}
        for n in range(count):
            name, vs, rva, rs, fp, flags = struct.unpack_from('<8s4I12xI',raw,o+osz+40*n)
            s = Sec(img+rva,img+rva+min(vs,rs),fp,flags)
            require(fp+rs <= len(raw), 'PE section raw extent')
            self.sec[name.rstrip(b'\0')] = s
        self.text = self.sec[b'.text']; self.ro=self.sec[b'.rdata']
        require(ro_rights(self.ro) and self.text.flags & 0xe00000e0 == 0x60000020, 'section permissions')
        dirs = U32.unpack_from(raw,o+92)[0]
        require(96+8*dirs <= osz, 'data directory size')
        self.directories=[]
        for i in range(dirs):
            v, n = struct.unpack_from('<II',raw,o+96+8*i)
            if i != 4 and v and n:
                self.directories.append((img+v,img+v+n))
        # W13's reserved initialized ranges, read only as exclusion values.
        self.reserved = {self.word(a) for lo,z in ((0x8a4a48,0x8a68d0),(0x8a68d4,0x8a68e0)) for a in range(lo,z,4)}-{0}
        require(len(self.reserved)==1303, 'reserved value count')

    def word(self, a):
        require(self.ro.has(a,4), 'word not wholly inside initialized rdata')
        return U32.unpack_from(self.raw,self.ro.off(a))[0]

    def code(self,a,n):
        require(self.text.has(a,n),'bytes outside initialized text')
        p=self.text.off(a)
        return self.raw[p:p+n]


def verify_ro_projection(image, baseline, index):
    # Bind the raw file to the W23 sealed static guest-image readback. Its only
    # initialized .rdata difference is the zeroed IAT, outside every W13 run.
    rpath = W23/'checks/guest-image.json'
    pin(rpath, index['integrity']['checks/guest-image.json'])
    cert = json.loads(rpath.read_bytes())
    meta_path = baseline/'image_data.json'; pin(meta_path,cert['metadata_sha256'])
    meta = json.loads(meta_path.read_bytes())
    require(cert['ok'] is True and cert['image_sha256']==meta['image_sha256']==PINS[PE], 'image receipt identity')
    [r] = [s for s in cert['sections'] if s['name']=='.rdata']; [m] = [s for s in meta['sections'] if s['name']=='.rdata']
    ro=image.ro; n=ro.end-ro.lo; data=memoryview(image.raw)[ro.fp:ro.fp+n]; iat=meta['iat']
    require(r['rights']==m['rights']=='read' and int(m['va'],16)==int(r['va'],16)==ro.lo and m['initialized_bytes']==n, 'read-only section metadata')
    require(iat['policy']=='zeroed, read-only' and int(iat['va'],16)==ro.lo and ro.lo+iat['bytes']==0x8a4a48, 'reserved prefix projection')
    check(sha256(data).hexdigest(),r['file_initialized_sha256'],'file .rdata')
    h=sha256(bytes(iat['bytes'])); h.update(data[iat['bytes']:]); check(h.hexdigest(),r['guest_initialized_sha256'],'read-only mapped .rdata')
    check(m['initialized_sha256'],h.hexdigest(),'read-only section metadata digest')


def prior_majority(values, peers):
    # Count distinct owners independently of cells; later W22 owners never vote.
    return sum(v in peers for v in values)*2>len(values) and len(peers)*2>len(set(values))


def full_run(image, lo, z, words):
    if not ro_rights(image.ro) or (lo|z)&3 or lo>=z or not image.ro.has(lo-4,z-lo+8):
        return 'incomplete-readonly-run'
    if lo<0x8a68e0 or any(a<z and lo<b for a,b in image.directories):
        return 'reserved-table-range'
    if set(words) != set(range(lo,z,4)) or any(image.word(c)!=x or not image.text.has(x) for c,x in words.items()):
        return 'run-cells-not-exact'
    left,right=image.text.has(image.word(lo-4)),image.text.has(image.word(z))
    if left or right:
        return 'text-valued-'+('both-delimiters' if left and right else 'left-delimiter' if left else 'right-delimiter')
    return ''


def string_word(value):
    a,b,c,d = value.to_bytes(4,'little')
    printable=lambda ch:32<=ch<127
    return d==0 and printable(a) and printable(c) and (b==0 or printable(b))


class Owners:
    def __init__(self, rows):
        ranges=[]; self.entries={}; self.thunk=set()
        for r in rows:
            e=int(r['entry_va'],16); require(e not in self.entries,'duplicate owner')
            rr=[tuple(int(s,16) for s in v.split('-')) for v in r['inclusive_ranges'].split(';')]
            require(all(a<=b for a,b in rr) and any(a<=e<=b for a,b in rr) and sum(b-a+1 for a,b in rr)==int(r['body_byte_count']),'owner bounds')
            self.entries[e]=rr
            if r['thunk']=='1': self.thunk.add(e)
            ranges.extend((a,b+1,e) for a,b in rr)
        self.ranges=sorted(ranges); self.starts=[r[0] for r in self.ranges]
        require(all(b<=a for (_,b,_),(a,_,_) in zip(self.ranges,self.ranges[1:])),'overlapping declared owners')

    def covering(self, a, n):
        i=bisect.bisect_left(self.starts,a+n)-1
        if i<0 or self.ranges[i][1]<=a: return None
        x,z,e=self.ranges[i]
        return e if x<=a and a+n<=z else -1


@dataclass(frozen=True)
class Site:
    n:int
    count:int
    owner:int|None
    m:str
    kind:str
    target:bytes
    reason:bytes


def store_shape(raw, base, graph):
    # Non-SIB, non-frame C7 /0, little-endian exact imm32 and displacement.
    if not raw or raw[0]!=0xc7 or len(raw) not in (6,7,10) or int.from_bytes(raw[-4:],'little')!=base:
        return None
    mod, group, reg = raw[1]>>6, raw[1]&0x38, raw[1]&7
    if group or mod>2 or reg in (4,5) or len(raw)!=(6,7,10)[mod]: return None
    off=int.from_bytes(raw[2:-4],'little',signed=True)
    if off<0 or off%4: return None
    dest=['register',reg*4,4]
    temp=lambda n: isinstance(n,list) and len(n)==3 and n[0]=='unique' and type(n[1]) is int and n[2]==4
    if len(graph)==3:
        op,new,ins=graph[0]; const=['const',off,4]
        if op!='INT_ADD' or not temp(new) or ins not in ([dest,const],[const,dest]): return None
        dest=new
    elif len(graph)!=2 or off:
        return None
    copy,store=graph[-2:]; tmp=copy[1]
    if not temp(tmp) or not (dest[0]!='unique' or abs(tmp[1]-dest[1])>=4): return None
    if copy!=['COPY',tmp,[['const',base,4]]] or store!=['STORE',None,[['space','ram',0],dest,tmp]]: return None
    return REG[reg],off


def count_votes(records):
    by_off=defaultdict(set)
    for pc,owner,reg,off,raw in records: by_off[off].add(owner)
    return max(map(len,by_off.values()),default=0)


def doc(root, z, facts, confidence, ranked):
    require(len(facts)==(z-root)//4 and set(facts)==set(range(root,z,4)), 'missing W13 cell')
    known=[int(r['entry'],16) for r in facts.values() if r['status']=='known']
    for r in facts.values():
        require(tup(r,'run_start run_end')==(root,z) and (int(r['known']),int(r['distinct']))==(len(known),len(set(known))),'W13 table peer identities')
    for cf in confidence:
        e,c,b,z0=tup(cf,AHEADER); chosen=facts[c]
        require(z0==z and b==root and ranked[e]==chosen and tup(chosen,AHEADER)==(e,c,b,z) and
                chosen['status']=='anchored' and chosen['listing']=='listed' and int(cf['known'])==len(known) and
                cf['source']==chosen['installer'] and cf['owner']==chosen['installer_owner'] and
                cf['printable_triple']=='0' and not cf['frozen_cell'],'W13 selected tuple')
    return set(known)


def scan(image, sites_path, expected_sha, interesting, target_words, store_pcs, projection):
    """Inspect literal byte occurrences within actual site bounds; never treat raw hits as votes."""
    sites={}; raw_hits={}; layout=sha256(b'va\tsize\towner\n'); actual=sha256(); prev=image.text.lo
    ix=0; body_rows={}
    with sites_path.open('rb') as f:
        hdr=next(f); actual.update(hdr)
        require(hdr.rstrip(b'\r\n')==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','sites schema')
        for line in f:
            actual.update(line)
            v,n,k,o,m,kind,t,why=line.rstrip(b'\r\n').split(b'\t')
            layout.update(v+b'\t'+n+b'\t'+o+b'\n')
            a=int(v,16); n=int(n); require(prev<=a and 1<=n<=15 and image.text.has(a,n),'site order/bounds');prev=a+n
            p=image.text.off(a); hits=None
            for q in range(p,p+n-3):
                target=U32.unpack_from(image.raw,q)[0]
                if target in interesting:
                    if hits is None: hits={}
                    hits[target]=hits.get(target,False) or q==p+n-4
            if hits: raw_hits[a]=hits
            while ix<len(projection) and a>=projection[ix][1]: ix+=1
            if ix<len(projection) and projection[ix][0]<=a<projection[ix][1]: body_rows[a]=line
            if a in body_rows or hits or a in store_pcs or a in target_words:
                sites[a]=Site(n,int(k),int(o,16) if o else None,m.decode('ascii'),kind.decode('ascii'),t,why)
    check(actual.hexdigest(),expected_sha,sites_path)
    check(layout.hexdigest(),LAYOUT,'all-site layout va/size/owner')
    graphs={}; literal_refs=defaultdict(set); needed=set(sites)
    with gzip.open(ARCH,'rb') as f:
        for line in f:
            a=int(line[1:line.index(b',')]);
            if a not in needed: continue
            needed.remove(a); va,n,m,ops=json.loads(line); s=sites[a]
            require((a,n,m,len(ops))==(va,s.n,s.m,s.count),'archive/site disagreement at '+hex(a))
            if a in store_pcs or (a in raw_hits and image.raw[image.text.off(a)]==0xc7): graphs[a]=ops
            hit=raw_hits.get(a)
            if hit:
                # A whole LE32 field AND matching literal operand; W13's trailing-immediate cuts conservatively included, too.
                refs={node[1] for _,out,inp in ops for node in ([out]+inp) if node and node[0] in ('ram','const')}
                for x,trailing in hit.items():
                    if trailing or x in refs: literal_refs[x].add(a)
    require(not needed,'missing exported sites')
    static_refs=defaultdict(set)
    for s in image.sec.values():
        if s==image.text: continue
        for a in range((s.lo+3)&~3,s.end-3,4):
            w=U32.unpack_from(image.raw,s.off(a))[0]
            if w in interesting: static_refs[w].add(a)
    return sites,graphs,literal_refs,static_refs,body_rows


def shape_pc(image, owners, sites, graphs, addr, base):
    s=sites.get(addr)
    if not s or not s.owner or s.owner in owners.thunk or owners.covering(addr,s.n)!=s.owner or (s.m,s.kind,s.target,s.reason)!=('MOV','native',b'',b''):
        return None
    code=image.code(addr,s.n); shape=store_shape(code,base,graphs.get(addr,[]))
    return (addr,s.owner,*shape,code.hex()) if shape else None


def cell_state(image, owners, sites, entry):
    s=sites.get(entry)
    if not s: return 'unlisted'
    if s.kind=='data' or entry in image.reserved or entry in owners.thunk or image.code(entry,min(s.n,2))==b'\xff\x25': return 'non-method-word'
    declared=owners.covering(entry,s.n)
    if declared==entry and s.owner==entry and entry in owners.entries: return 'known'
    if declared is not None or s.owner is not None: return 'owned-interior'
    if entry%16 or image.code(entry,1) in (b'\x00',b'\xcc'): return 'not-method-start'
    return 'vacant'


def table_check(image, owners, sites, base, z, facts, peers, votes, refs, data_refs, records):
    words={c:int(r['entry'],16) for c,r in facts.items()}
    reason=full_run(image,base,z,words)
    if reason: return reason
    if len(peers)<2: return 'fewer-than-two-original-peer-owners'
    if any(cell_state(image,owners,sites,e)!='known' for e in peers): return 'original-peer-not-exact-self-owner'
    if any(cell_state(image,owners,sites,e) not in ('known','vacant') for e in words.values()): return 'unqualified-word-in-full-run'
    if any(string_word(e) and e not in peers for e in words.values()): return 'string-shaped-nonpeer-word'
    if any(refs.get(c) or data_refs.get(c) for c in range(base+1,z)): return 'independent-interior-address'
    if set(refs.get(base,()))!={r[0] for r in records}: return 'competing-code-reference-to-base'
    if count_votes(records)<2 or count_votes(records)!=votes: return 'incomplete-same-offset-distinct-owner-witness'
    return ''


def proposed_bytes(raw, expected):
    check(sha256(raw).hexdigest(),expected,'proposed.tsv'); hdr='\t'.join(PHEADER.split()).encode(); lines=raw.split(b'\n')
    require(lines[0]==hdr and lines[-1:]==[b''] and raw.endswith(b'\n'),'exact five-column LF proposed header/framing')
    rows=[]; prior=0
    for line in lines[1:-1]:
        v=line.split(b'\t'); require(len(v)==5 and all(HEX.fullmatch(i) for i in v),'noncanonical proposed row')
        e,z,c,b,t=(int(i,16) for i in v)
        require(0<e<z and prior<=e and b<=c<t and (b|c|t)&3==0,'proposed span/order/tuple geometry')
        rows.append((e,z,c,b,t));prior=z
    return rows


def proposal_projection(rows, anchors):
    for e,z,c,b,t in rows:
        require((e,c,b,t) in anchors,'not a qualified exact W13 anchor: '+hex(e))


def span_envelope(rows, sites, raw_rows, image):
    # Scope is still only cell identity. Refuse obviously impossible body
    # claims; complete RET/fence/graph/exposure proof remains independent.
    for e,z,_,_,_ in rows:
        pc=e; branches=[]
        while pc<z:
            s=sites.get(pc)
            require(pc in raw_rows and s and not s.owner and not s.reason and s.kind in ('native','branch','ret'), 'proposal gap/owner/stop/active transfer at '+hex(pc))
            require(s.m!='CALL' and pc+s.n<=z and (s.kind=='ret')==(pc+s.n==z), 'proposal terminal/span at '+hex(pc))
            if s.kind=='ret':
                code=image.code(pc,s.n)
                require(s.m=='RET' and (code==b'\xc3' or (len(code)==3 and code[0]==0xc2)), 'not exact near RET')
            if s.kind=='branch':
                require(bool(s.target),'proposal computed branch'); branches.append(int(s.target,16))
            else: require(not s.target,'unexpected proposal target')
            pc+=s.n
        require(all(e<=t<z and t in raw_rows for t in branches),'proposal branch leaves span or lands inside a site')


def derive(baseline, site_pin, projection=()):
    for p,h in PINS.items(): pin(p,h)
    idx=json.loads((W23/'INDEX.json').read_bytes());require(idx['integrity']['generated/sites.tsv']==SITES and idx['input_sha256']==PINS[PE],'W23 provenance')
    image=Image(PE.read_bytes()); verify_ro_projection(image,baseline,idx); owners=Owners(tsv(W22/'functions.tsv'))
    selected=defaultdict(list); ranked={int(r['entry'],16):r for r in tsv(W13/'ranked.tsv')}
    for r in tsv(W13/'confidence.tsv'):
        if r['tier']=='2-repeated-store': selected[int(r['run_start'],16)].append(r)
    require(len(selected)==117 and sum(map(len,selected.values()))==260,'W13 selected population')
    regions={b:int(rr[0]['run_end'],16) for b,rr in selected.items()}
    if projection:
        # Do not even collect proposed-body rows for novel entries, plausible
        # aliases or fake bounds into neighboring prior owners.
        proposal_projection(projection,{tup(r,AHEADER) for rr in selected.values() for r in rr})
        for e,z,_,_,_ in projection:
            require(image.text.has(e,z-e) and owners.covering(e,z-e) is None,'proposed interval outside vacant initialized text')
    cells=defaultdict(dict)
    for r in tsv(W13/'cells.tsv'):
        b,c=tup(r,'run_start cell')
        if b in selected:
            require(c not in cells[b],'duplicate W13 cell');cells[b][c]=r
    peers={b:doc(b,regions[b],cells[b],rr,ranked) for b,rr in selected.items()}
    hints=defaultdict(dict); relevant_bases=set(selected)|set(regions.values())
    for r in tsv(W13/'installers.tsv'):
        b,pc=tup(r,'base source')
        if b in relevant_bases and r['source_kind'] in ('field','head') and r['owner']:
            require(pc not in hints[b], 'duplicate W13 installer');hints[b][pc]=r
    interesting={x for b,z in regions.items() for x in range(b,z+1)}
    words={int(r['entry'],16) for cc in cells.values() for r in cc.values()}
    stores={pc for group in hints.values() for pc in group}
    sites,graphs,refs,static,body_rows=scan(image,baseline/'sites.tsv',site_pin,interesting,words,stores,projection)
    current={}; store_drift=set()
    for b in sorted(relevant_bases):
        cur=[]
        for pc in sorted(set(hints[b])|refs[b]):
            rec=shape_pc(image,owners,sites,graphs,pc,b); r=hints[b].get(pc)
            if rec is None:
                if r: store_drift.add(b)
                continue
            pc,o,reg,off,_=rec
            if not r or int(r['owner'],16)!=o or r['destination']!=f'{reg}+{hex(off)}' or r['source_kind']!=('head' if off==0 else 'field'):
                store_drift.add(b); continue
            cur.append(rec)
        current[b]=cur
    anchors=set();holds={}; evidence=[]; word_rows=[]; installer_rows=[];diag=[]; methods={}; majority=set()
    for b,rr in sorted(selected.items()):
        z=regions[b];cc=cells[b]; votes={int(r['max_same_offset_owners']) for r in rr}; require(len(votes)==1,'W13 votes conflict')
        votes=votes.pop(); recs=current[b]; ps=peers[b]
        why=table_check(image,owners,sites,b,z,cc,ps,votes,refs,static,recs)
        if not why and b in store_drift: why='installer-record-drift'
        admissible=set(); joined={w for w in (int(c['entry'],16) for c in cc.values()) if cell_state(image,owners,sites,w)=='known'}
        values=[int(c['entry'],16) for c in cc.values()]; both=prior_majority(values,ps)
        for r in rr:
            e,c,base,end=tup(r,AHEADER);olds=r['source']; target_status=cell_state(image,owners,sites,e)
            reason=why or ('selected-entry-not-vacant' if target_status!='vacant' else '')
            if not reason and not any(pc==int(olds,16) and owner==int(r['owner'],16) for pc,owner,reg,off,raw in recs): reason='selected-source-not-corroborated'
            if reason: holds[e]=reason
            else:
                anchors.add((e,c,b,z));admissible.add(e)
                if both: majority.add((e,c,b,z))
        left=image.word(b-4);right=image.word(z);full=not image.text.has(left) and not image.text.has(right)
        evidence.append((hex(b),hex(z),hex(left),hex(right),int(full),len(cc),len(set(values)),sum(v in ps for v in values),len(ps),int(both),len(joined-ps),len(recs),count_votes(recs),len(admissible),why or 'ok'))
        if not full:
            # Diagnostic only: a stored next base cannot replace a physical delimiter.
            diag.append((hex(b),hex(z),int(image.text.has(left)),int(image.text.has(right)),len(refs.get(z,())),len(static.get(z,())),count_votes(current.get(z,()))))
        for pc,o,reg,d,raw in recs: installer_rows.append((hex(b),hex(pc),hex(o),reg,hex(d),raw))
        if admissible:
            methods[b]=admissible
            for c,r in sorted(cc.items()):
                x=int(r['entry'],16); word_rows.append((hex(b),hex(c),hex(x),'original-peer' if x in ps else 'later-owned-nonvote' if x in joined else 'vacant',int(string_word(x))))
    require(len(holds)+len(anchors)==260,'classification not a partition')
    arts={'anchors.tsv':encode(AHEADER,[map(hex,row) for row in sorted(anchors)]),
          'holds.tsv':encode('entry reason',[(hex(e),r) for e,r in sorted(holds.items())]),
          'tables.tsv':encode('run_start run_end preceding_word following_word maximal cells distinct_words original_peer_cells original_distinct_peers strict_original_majorities later_distinct_nonvoters stores same_offset_owners accepted outcome',evidence),
          'stores.tsv':encode('base pc owner register field_offset instruction_bytes',installer_rows),
          'words.tsv':encode('base cell word role string_shape',word_rows),
          'cuts.tsv':encode('run_start run_end preceding_text following_text code_refs_at_end static_refs_at_end same_offset_store_owners_at_end',diag)}
    summary={'scope':'static-selected-cell-identity-only','authorization':'none','baseline_sites_sha256':site_pin,'layout_sha256':LAYOUT,'rows':len(anchors),'tables':len(methods),'original_peer_votes_only':True,'holds':dict(Counter(holds.values())),'files':{k:sha256(v).hexdigest() for k,v in arts.items()}}
    summary['both_original_majorities_after_anchor_gate']=len(majority)
    if projection:
        proposal_projection(projection,anchors)
        for e,z,c,b,t in projection:
            require((e,c,b,t) in majority,'proposal lacks BOTH strict original peer majorities: '+hex(e))
        span_envelope(projection,sites,body_rows,image)
        if site_pin!=SITES:
            # Later effects elsewhere cannot substitute for reviewed body rows.
            baseline_site=W23/'generated/sites.tsv'; pin(baseline_site,SITES)
            with baseline_site.open('rb') as f:
                next(f); remaining=set(body_rows)
                for line in f:
                    a=int(line.split(b'\t',1)[0],16)
                    if a in remaining:
                        require(line==body_rows[a],'later proposed-site effect drift: '+hex(a)); remaining.remove(a)
            require(not remaining,'missing W23 proposed site')
    return arts,summary


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--baseline',type=Path);ap.add_argument('--baseline-sha');ap.add_argument('--proposed',type=Path);ap.add_argument('--proposal-sha256');ap.add_argument('--emit',action='store_true');a=ap.parse_args()
    require(bool(a.baseline)==bool(a.baseline_sha),'pass BOTH --baseline GENERATED_DIR and --baseline-sha SITES_SHA')
    require(bool(a.proposed)==bool(a.proposal_sha256),'pass BOTH --proposed FILE and --proposal-sha256 SHA')
    require(not (a.emit and (a.baseline or a.proposed)), 'sealed W23 artifacts only')
    base=a.baseline or W23/'generated';h=a.baseline_sha or SITES
    if base.resolve()==(W23/'generated').resolve(): check(h,SITES,'sealed W23 sites pin')
    projection=proposed_bytes(a.proposed.read_bytes(),a.proposal_sha256) if a.proposed else None
    arts,summary=derive(base,h,projection or ())
    if projection is not None:
        summary.update(checked_proposal_rows=len(projection),projection='entry,cell,run_start,run_end + original majorities and listed RET envelope; NOT a full extent or exposure receipt',proposal_sha256=a.proposal_sha256)
    if a.emit:
        for name,data in arts.items(): (OUT/name).write_bytes(data)
    print(json.dumps(summary,sort_keys=True,indent=2))


if __name__=='__main__':
    try: main()
    except (ValueError,OSError) as exc:
        print('REFUSE: '+str(exc),file=sys.stderr);sys.exit(1)
