"""Static provenance joins only. Does not import the lifter, decode/run instructions or follow paths."""
import argparse
import csv
import hashlib
import io
import json
import re
import struct
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
OWN = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
R43 = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
M43 = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
P42 = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
R44 = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
P44 = 'add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'
M44 = '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
P2 = '3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681'
SEEDS = '32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c'
SECOND = '6017ec3a5e51d863f14b8384c63ebc81832b1c3d6832b826a9a6a7bfdba0fefa'
LABEL_KEYS = 'source line scope name role target witness'.split()
ORIGIN_KEYS = 'layer entry pc target'.split()

def require(ok, message):
    if not ok:
        raise ValueError(message)

def digest(data):
    return hashlib.sha256(data).hexdigest()

def blob(path, pin):
    data = path.read_bytes()
    require(digest(data) == pin, f'digest mismatch: {path.name}')
    return data

def file_pin(path, pin):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for chunk in iter(lambda: f.read(1024*1024), b''):
            h.update(chunk)
    require(h.hexdigest() == pin, f'digest mismatch: {path.name}')

def table(data, headers):
    reader = csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')
    require(reader.fieldnames == headers, f'wrong columns: {reader.fieldnames}')
    return list(reader)

def render(headers, rows):
    buf = io.StringIO()
    writer = csv.writer(buf, delimiter='\t', lineterminator='\n')
    writer.writerow(headers)
    writer.writerows(rows)
    return buf.getvalue().encode('ascii')

def spans(data):
    out = {}
    for row in table(data, ['entry', 'ranges']):
        e = int(row['entry'], 16)
        slices = [tuple(int(val,16) for val in s.split('-')) for s in row['ranges'].split(';')]
        require(e not in out and slices and slices[0][0] == e, 'duplicate or noninitial entry')
        out[e] = slices
    return out

@dataclass(frozen=True)
class Record:
    entry: int
    pc: int
    size: int
    name: str
    ops: list
    raw: bytes
    tape: str
    line: int

def tape_rows(path, pin, tape, roster):
    out = {}
    for ln, line in enumerate(blob(path, pin).splitlines(),1):
        e, (p,n,m,o), _, h = json.loads(line)
        if e not in roster:
            continue
        rec = Record(e,p,n,m,o,bytes.fromhex(h),tape,ln)
        require(len(rec.raw) == n and p not in out and any(a<=p<=p+n-1<=b for a,b in roster[e]), 'overlap/extent mismatch')
        out[p] = rec
    return out

def direct(r):
    """Compare literal E8 displacement with an already exported typed RAM operand. Not instruction execution."""
    if r.name != 'CALL' or not r.raw.startswith(b'\xe8'):
        return None
    require(r.size == len(r.raw) == 5, 'E8 width mismatch')
    require(len(r.ops) and r.ops[-1][:2] == ['CALL',None], 'no terminal typed CALL')
    args = r.ops[-1][2]
    require(len(args) == 1 and len(args[0]) == 3 and args[0][0] == 'ram' and args[0][2] == 4,
            'non-literal/incorrectly sized CALL operand')
    target = args[0][1]
    require(type(target) is int and target == r.pc + 5 + int.from_bytes(r.raw[1:], 'little', signed=True),
            'literal displacement/typed target disagreement')
    return target

def discover(layer, records, destinations):
    return sorted((layer,r.entry,r.pc,t) for r in records.values() if (t:=direct(r)) is not None and t in destinations)

def declared(data):
    claims = []
    for x in table(data, 'entry limit gap end cells'.split()):
        claims.extend((int(k,16),int(x['entry'],16)) for k in x['cells'].split(','))
    return sorted(claims)

def owner_rows(data):
    rows = table(data, 'entry_va name thunk name_source body_byte_count inclusive_ranges'.split())
    return {int(r['entry_va'],16): r['thunk'] for r in rows}

def relevant_slots(image, records):
    """Resolve only literal COPY/ram references within the PE32 import-address directory. No instruction decoding."""
    def u32(off):return struct.unpack_from('<I',image,off)[0]
    def u16(off):return struct.unpack_from('<H',image,off)[0]
    pe=u32(0x3c);opt=pe+24
    require(image[:2]==b'MZ' and image[pe:pe+4]==b'PE\0\0' and u16(opt)==0x10b,'not the pinned PE32 layout')
    first=opt+u16(pe+20);sections=[]
    for i in range(u16(pe+6)):
        sec=first+40*i;sections.append((u32(sec+12),u32(sec+16),u32(sec+20)))
    def offset(rva):
        hits=[raw+rva-va for va,size,raw in sections if va<=rva<va+size]
        require(len(hits)==1,'unbacked metadata RVA');return hits[0]
    def string(rva):
        off=offset(rva);return image[off:image.index(b'\0',off)].decode('ascii')
    base=u32(opt+28);directory=opt+96
    imports=u32(directory+8);iat=base+u32(directory+8*12);end=iat+u32(directory+8*12+4)
    wanted={arg[1] for r in records for op,_,args in r.ops if op=='COPY' for arg in args
            if arg[0]=='ram' and arg[2]==4 and iat<=arg[1]<end}
    slots={};i=0
    while True:
        desc=offset(imports+20*i);orig,_,_,name,ft=struct.unpack_from('<5I',image,desc);i+=1
        if not ft:break
        # Only inspect names actually referenced by these signed rows. Address-table metadata is not callable here.
        start=orig or ft
        for slot in wanted:
            delta=slot-base-ft
            if delta<0 or delta%4:continue
            span=offset(start)
            if any(not u32(span+k) for k in range(0,delta+4,4)):continue
            thunk=u32(span+delta)
            require(thunk<0x80000000 and slot not in slots,'ambiguous or ordinal-only import label')
            slots[slot]=string(name)+'!'+string(thunk+2)
    require(slots.keys()==wanted,'unresolved IAT metadata record')
    return slots

def terminal_cut(r, owners, slots):
    hits=[(out,slots[src[1]]) for op,out,args in r.ops if op=='COPY' for src in args
          if src[0]=='ram' and src[2]==4 and src[1] in slots]
    if hits:
        require(len(hits)==1,'ambiguous static import reference')
        dest,label=hits[0]
        if r.name=='CALL':
            require(r.ops[-1]==['CALLIND',None,[dest]],'wrong import CALL operand')
            return ('import:'+label,'')
        require(r.name=='MOV' and len(r.ops)==1 and dest[0]=='register','unexpected import-value shape')
        return ('import-value:'+label,'')
    return call_cut(r,owners)

def call_cut(r, owners):
    if r.name != 'CALL':
        return None
    t = direct(r)
    if t is None:
        require(r.ops[-1][0]=='CALLIND','indirect CALL tag missing')
        return ('not-near-direct-call','')
    return ('call-unresolved-entry' if t not in owners else 'call-thunk' if owners[t]=='1' else 'call-unowned-resume',hex(t))

def parse_native(source, ledger, locations, roster, recs):
    """Resolve physical orphan/case coordinates independently of locations.tsv. Never examine values at runtime."""
    lines = source.decode('ascii').splitlines()
    openers = {lo: e for e,ss in roster.items() for lo,_ in ss}
    last_band = None
    for p,r in sorted(recs.items()):
        if p >> 16 != last_band:
            openers[p] = r.entry
            last_band = p >> 16
    native,seen_openers = {}, set()
    current = None
    for n,s in enumerate(lines,1):
        m = re.fullmatch(r'Transfer orphan_([0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{',s)
        if m:
            lo = int(m[1],16)
            require(lo in openers and lo not in seen_openers and current is None, 'unexpected native orphan')
            seen_openers.add(lo); current = openers[lo]
        elif s == 'default: return stop(pc,"dispatch","unaligned instruction");':
            require(current is not None,'unpaired orphan boundary'); current = None
        elif (m := re.fullmatch(r'case (0x[0-9a-f]+):',s)):
            p = int(m[1],16)
            require(current is not None and p in recs and recs[p].entry==current and p not in native, 'wrong orphan or duplicate case')
            native[p] = n
    require(set(openers)==seen_openers and set(native)==set(recs), 'incomplete native case set')
    loc = table(locations, 'entry end pc line'.split())
    sites = table(ledger,'va size ops owner mnemonic kind target reason'.split())
    require(len(loc)==len(sites)==len(native), 'native/ledger counts mismatch')
    verified = {}
    for r,s in zip(loc,sites):
        p = int(r['pc'],16); e = int(r['entry'],16); n = int(r['line']); rec = recs[p]
        require(p not in verified and e==rec.entry and n==native[p] and r['end']==hex(roster[e][-1][1]+1), 'wrong native location')
        require(s['va']==r['pc']==hex(p) and not s['owner'] and s['mnemonic']==rec.name and s['size']==str(rec.size)
                and s['ops']==str(len(rec.ops)), 'wrong ledger row')
        require(lines[n] == f'// guest {p:#x} size={rec.size} ops={len(rec.ops)} kind={s["kind"]}', 'case/ledger mismatch')
        require(rec.name!='CALL' or s['kind']=='stop','nonterminal CALL in inspection')
        if s['kind']=='stop':
            statement,sep,comment = lines[n+1].partition(' // ')
            require(statement==f'return stop({p:#x},"{rec.name}","{s["reason"]}");' and sep and json.loads(comment)==rec.ops,'stop record mismatch')
        verified[p] = (n,s)
    return verified

def kind_post(manifest, layer):
    scope = 'detached-source-only' if layer==43 else 'detached-helpers-only'
    require(manifest['schema']==1 and manifest['scope']==scope and manifest['runtime_authority'] is False and manifest['linked'] is False,
            'unexpected inspection authority')
    expect = {'predecessor_index':INDEX,'owners':OWN,'roster':R43 if layer==43 else R44,'trial':P42 if layer==43 else P44}
    if layer==44:
        expect.update(parent_manifest=M43,second=P2)
    require(all(manifest[k]==v for k,v in expect.items()),'wrong inspection predecessor or trial')

def native_files(directory, layer, roster, recs, origins=None):
    manifest = json.loads(blob(directory/'manifest.json',M43 if layer==43 else M44))
    kind_post(manifest,layer)
    keys = {'review.cpp','sites.tsv','locations.tsv'}
    if layer==44:
        keys.add('origins.tsv')
    require(set(manifest['files'])==keys,'unexpected inspection filenames')
    f = {k:blob(directory/k,manifest['files'][k]) for k in keys}
    if layer==44:
        require(f['origins.tsv']==origins,'nonidentical origins.tsv')
    return parse_native(f['review.cpp'], f['sites.tsv'], f['locations.tsv'], roster,recs)

def collect(labels, caller_spans, parent_edges, children):
    """Multimap lookup on exact W39 target. A second hop retains the original W43 use; no role/name fallbacks."""
    roots,chains = [],[]
    for label_line, lbl in enumerate(labels,2):
        e = int(lbl['target'],16); uses = parent_edges.get(e,())
        state = 'no-W43-packet' if e not in caller_spans else 'no-W44-origin' if not uses else 'has-W44-origin'
        roots.append((label_line,lbl,e,state))
        for parent_pc, child in uses:
            chains.append((label_line,lbl,e,parent_pc,child,None,None))
            for nested_pc,leaf in children.get(child,()):
                chains.append((label_line,lbl,e,parent_pc,child,nested_pc,leaf))
    return roots,chains

def synthetic():
    def call(pc,target):
        return Record(0x100,pc,5,'CALL',[['CALL',None,[['ram',target,4]]]],b'\xe8'+(target-(pc+5)).to_bytes(4,'little',signed=True),'toy',1)
    a = call(0x110,0xe0); b = call(0x11a,0xe0)
    require(discover(43,{a.pc:a,b.pc:b},{0xe0})==[(43,0x100,0x110,0xe0),(43,0x100,0x11a,0xe0)],'toy fan-in dropped')
    bad = [Record(a.entry,a.pc,a.size,a.name,[['CALL',None,[['ram',0xe1,4]]]],a.raw,'toy',1),
           Record(a.entry,a.pc,a.size,a.name,[['CALL',None,[['register',0xe0,4]]]],a.raw,'toy',1),
           Record(a.entry,a.pc,a.size,a.name,[['CALL',None,[['ram',0xe0,2]]]],a.raw,'toy',1)]
    for r in bad:
        try: direct(r)
        except ValueError: pass
        else: raise ValueError('invalid synthetic origin accepted')
    labs=[{'target':'0x100','role':'method'},{'target':'0x100','role':'alias'},{'target':'0x101','role':'getter'},{'target':'0x300','role':'f'}]
    roots,chs = collect(labs,{0x100:[],0x300:[]},{0x100:[(0x110,0xe0),(0x11a,0xe0)]},{0xe0:[(0xe5,0xa0)]})
    require([r[3] for r in roots]==['has-W44-origin']*2+['no-W43-packet','no-W44-origin'] and
            {(c[0],c[3],c[6]) for c in chs}=={(l,p,k) for l in (2,3) for p in (0x110,0x11a) for k in (None,0xa0)} and len(chs)==8,
            'synthetic alias, distinct arm, nested path or unresolved handling failed')
    fixture=b'''Transfer orphan_00000110([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x110:
// guest 0x110 size=5 ops=1 kind=stop
return stop(0x110,"CALL","call-unresolved-entry"); // [["CALL",null,[["ram",224,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
'''
    rec=call(0x110,0xe0)
    rec=Record(0x110,rec.pc,rec.size,rec.name,rec.ops,rec.raw,rec.tape,1)
    site=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n0x110\t5\t1\t\tCALL\tstop\t0xe0\tcall-unresolved-entry\n'
    location=b'entry\tend\tpc\tline\n0x110\t0x115\t0x110\t3\n'
    geometry={0x110:[(0x110,0x114)]}
    require(parse_native(fixture,site,location,geometry,{0x110:rec})[0x110][0]==3,'toy source line mismatch')
    for src,st,lc in [(fixture,site,location.replace(b'\t3\n',b'\t4\n')),
                      (fixture.replace(b'00000110',b'00000111'),site,location),
                      (fixture.replace(b'224,4',b'225,4'),site,location),
                      (fixture.replace(b'return stop',b'return call',1),site,location)]:
        try: parse_native(src,st,lc,geometry,{0x110:rec})
        except ValueError: pass
        else: raise ValueError('incorrect synthetic native case/statement accepted')
    return ['backward-E8-and-two-arms','bad-displacement-rejected','bad-space-rejected','bad-width-rejected',
            'distinct-label-rows-same-target','missing-role-no-fallback','packet-without-origin','both-arms-to-sole-secondary',
            'neighbor-source-line-rejected','wrong-orphan-rejected','altered-record-rejected','active-statement-rejected']

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,required=True)
    ap.add_argument('--baseline',type=Path,required=True); ap.add_argument('--baseline-sha',required=True)
    ap.add_argument('--baseline-catalog-sha',required=True); ap.add_argument('--baseline-index-sha',required=True)
    ap.add_argument('--roster',type=Path,required=True); ap.add_argument('--roster-sha',required=True)
    ap.add_argument('--post',type=Path,help='independently inspect physical W44 case lines')
    ap.add_argument('--out',type=Path,help='write evidence tables (otherwise read-only)')
    a=ap.parse_args(); root=a.root.resolve(); base=root/a.baseline; rr=root/a.roster
    require((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==(SITES,CAT,INDEX,R44),'pin disagreement')
    controls=synthetic()
    b42=base.parent;b43=root/'runs/sho-detached-methods-913311e';b44=rr.parent
    idx=json.loads(blob(b42/'INDEX.json',INDEX));cat=json.loads(blob(base/'generated.json',CAT));file_pin(base/'sites.tsv',SITES)
    require(idx['integrity']['generated/generated.json']==CAT and cat['files']['sites.tsv']==SITES and cat['inputs']['functions']==OWN and
            idx['live_clearance'] is False and idx['observed_gameplay'] is False,'baseline provenance mismatch')
    owners=owner_rows(blob(b42/'export/functions.tsv',OWN));r43=spans(blob(b43/'inspection.tsv',R43));r44=spans(blob(rr,R44))
    w43=tape_rows(b42/'trial/packets.jsonl',P42,'W42/trial',r43)
    w44a=tape_rows(b44/'trial/packets.jsonl',P44,'W44/trial',r44);w44b=tape_rows(b44/'second/packets.jsonl',P2,'W44/second',r44)
    require(w44a.keys().isdisjoint(w44b) and w43.keys().isdisjoint(w44a) and w43.keys().isdisjoint(w44b),'overlapping corpora')
    w44=w44a|w44b
    require((len(r43),len(w43),len(r44),len(w44))==(95,3318,27,1440),'signed corpus sizes changed')
    origins=sorted(discover(43,w43,r44)+discover(44,w44,r44),key=lambda x:(x[0],x[2]))
    require(Counter(x[0] for x in origins)=={43:45,44:1} and {x[3] for x in origins}==set(r44),'wrong discovered origins')
    require([(p,t) for l,_,p,t in origins if l==43]==declared(blob(b44/'seeds.tsv',SEEDS)) and
            [(p,t) for l,_,p,t in origins if l==44]==declared(blob(b44/'secondary.tsv',SECOND)), 'seed cell disagreement')
    origin_blob=render(ORIGIN_KEYS,[(l,hex(e),hex(p),hex(t)) for l,e,p,t in origins]);out={'origins.tsv':origin_blob}
    require(idx['input_sha256']==cat['inputs']['client']==IMAGE,'wrong inert image')
    slots=relevant_slots(blob(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE),w44.values())
    require(len(slots)==2,'unexpected referenced IAT slot count')
    all_unowned=[(l,r.entry,r.pc,t) for l,recs in ((43,w43),(44,w44)) for r in recs.values()
                 if (t:=direct(r)) is not None and t not in owners]
    require(sorted(all_unowned,key=lambda x:(x[0],x[2]))==origins,'unreported unowned literal CALL')
    c43=native_files(b43/'sources',43,r43,w43)
    c44=native_files(root/a.post,44,r44,w44,origin_blob) if a.post is not None else {}
    allcuts={43:defaultdict(list),44:defaultdict(list)}
    for p,(ln,s) in c43.items():
        if s['kind']=='stop':
            allcuts[43][w43[p].entry].append((p,s['target'],s['reason']))
        cc=call_cut(w43[p],owners)
        if cc:
            require(cc==(s['reason'],s['target']),'W43 CALL cutoff mismatch')
    for p,r in w44.items():
        cc=terminal_cut(r,owners,slots)
        if cc:
            allcuts[44][r.entry].append((p,cc[1],cc[0]))
        # Every actual non-CALL branch in these 27 signed bodies targets an exact packet row of the same body.
        tn,_,oper=r.ops[-1]
        if tn in ('BRANCH','CBRANCH','BRANCHIND'):
            require(tn!='BRANCHIND' and oper[0][0]=='ram' and oper[0][1] in w44 and w44[oper[0][1]].entry==r.entry, 'extra W44 structural branch cut')
        if c44:
            s=c44[p][1]
            require((s['kind']=='stop')==bool(cc) and (not cc or cc==(s['reason'],s['target'])), 'different W44 terminal record')
    for dd in allcuts.values():
        for vals in dd.values():vals.sort()
    for l,e,p,t in origins:
        cuts=allcuts[l][e]
        require((p,hex(t),'call-unresolved-entry') in cuts,'origin does not preserve original cutoff')
    parent,children=defaultdict(list),defaultdict(list)
    for l,e,p,t in origins: (parent if l==43 else children)[e].append((p,t))
    labels=table(blob(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS),LABEL_KEYS)
    roots,chains=collect(labels,r43,parent,children)
    require({e for _,_,e,_ in roots if e in r43}==set(r43) and len(chains)==47,'unlabeled packet or lost nested context')
    def loc(layer,pc):
        mp=c43 if layer==43 else c44
        return mp[pc][0] if pc in mp else ''
    def cut(layer,e):
        lst=allcuts[layer].get(e,())
        if not lst:
            return ['','','','','']
        p,t,reason=lst[0]; tape=w43 if layer==43 else w44
        return [hex(p),t,reason,tape[p].line,loc(layer,p)]
    lh=['labels_row']+LABEL_KEYS
    root_fields=lh+['context','w43_entry_case','first_w43_stop','first_target','first_reason','first_packet_line','first_case','origin_count']
    out['role-contexts.tsv']=render(root_fields,
        ([i,*[lbl[k] for k in LABEL_KEYS],st,loc(43,e),*cut(43,e),len(parent.get(e,()))] for i,lbl,e,st in roots))
    arc_rows=[];nested_rows=[]
    for i,lbl,e,pc,child,npc,leaf in chains:
        d=child if leaf is None else leaf; depth=1 if leaf is None else 2
        prefix=[i,*[lbl[k] for k in LABEL_KEYS],depth,loc(43,e),hex(pc),loc(43,pc),w43[pc].line,hex(child),loc(44,child),
                '' if npc is None else hex(npc),'' if npc is None else loc(44,npc),'' if npc is None else w44[npc].line,
                hex(d),w44[d].tape,w44[d].line,loc(44,d)]
        arc_rows.append([*prefix,*cut(43,e),*cut(44,d)])
    chain_fields=lh+['depth','w43_entry_case','w43_origin','w43_origin_case','w42_origin_packet_line','w44_primary','w44_primary_case',
                'w44_origin','w44_origin_case','w44_origin_trial_line','destination','dest_tape','dest_packet_line','dest_case',
                'first_w43_stop','first_w43_target','first_w43_reason','first_w42_packet_line','first_w43_case',
                'first_dest_stop','first_dest_target','first_dest_reason','first_dest_packet_line','first_dest_case']
    out['chains.tsv']=render(chain_fields,arc_rows)
    by_entry=defaultdict(list)
    for p,r in sorted(w44.items()):by_entry[r.entry].append((p,r))
    for n,(i,lbl,e,pc,child,npc,leaf) in enumerate(chains,2):
        d=child if leaf is None else leaf
        nested_rows.extend([n,hex(d),hex(p),r.tape,r.line,loc(44,p),r.size,r.name] for p,r in by_entry[d])
    out['nested-lines.tsv']=render(['chains_row','entry','pc','tape','packet_line','case','size','mnemonic'],nested_rows)
    stop_rows=[]
    for layer,dd in sorted(allcuts.items()):
        mp=w43 if layer==43 else w44
        for e,ss in sorted(dd.items()):
            for j,(p,t,reason) in enumerate(ss,1):
                rr0=mp[p];stop_rows.append([layer,hex(e),j,hex(p),t,reason,rr0.tape,rr0.line,loc(layer,p)])
    out['stop-contexts.tsv']=render('layer entry address_order pc target reason tape packet_line case'.split(),stop_rows)
    mapped=[]
    for l,e,p,t in origins:
        rec=(w43 if l==43 else w44)[p]
        mapped.append([l,hex(e),hex(p),hex(t),loc(l,e),rec.tape,rec.line,loc(l,p),w44[t].tape,w44[t].line,loc(44,t)])
    out['native-origins.tsv']=render(ORIGIN_KEYS+'caller_case caller_tape origin_packet_line origin_case target_tape target_packet_line target_case'.split(),mapped)
    state=Counter(row[-1] for row in roots)
    result=dict(inspection_only=True,post=bool(c44),origins_by_layer=dict(Counter(x[0] for x in origins)),contexts=dict(state),
            distinct_W43_callers=len(parent),w39_root_rows=len(roots),paths_by_depth=dict(Counter(r[8] for r in arc_rows)),
            signed_record_line_occurrences=len(nested_rows),lexical_stops_by_layer={l:sum(map(len,dd.values())) for l,dd in allcuts.items()},
            literal_IAT_metadata={hex(k):v for k,v in sorted(slots.items())},
            controls=controls,artifacts={k:digest(v) for k,v in out.items()})
    if a.out:
        a.out.mkdir(exist_ok=True,parents=True)
        for k,data in out.items():
            dest=a.out/k
            if not dest.exists() or dest.read_bytes()!=data:
                dest.write_bytes(data)
    print(json.dumps(result,sort_keys=True,indent=2))
    if c44 and not a.out:
        print(out['native-origins.tsv'].decode('ascii'),end='')
        print(out['chains.tsv'].decode('ascii'),end='')

if __name__=='__main__':main()
